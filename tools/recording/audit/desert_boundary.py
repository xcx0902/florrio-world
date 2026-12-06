#!/usr/bin/env python3
"""Diagnose Desert sparse candidates that collide with native full records.

This reproduces the deliberately permissive physics candidate reader, then
removes proven full-span overlaps before merging state a second time. It is a
diagnostic of that reader, not a complete world replay. Use boundary_rows for
new trajectory extraction, with every known full layout as an anchor.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
from pathlib import Path
import pickle
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.desert_input import CONNECTIONS, digest
from tools.recording.entities import _following_header, scan_records
from tools.recording.protocol import DecodeError
from tools.recording.audit.sewers_physics import SPARSE_HEADERS
from tools.recording.audit.sewers_wire import sparse_with_extra, stamp
from tools.recording.versions import DEC04, BUILD_2026_12_04

OWNER = 37791491
FIELDS = {'8': 'radius', '11': 'health', '27': 'layer', '28': 'renderFlags',
          '29': 'x', '31': 'y', '32': 'angle', '44': 'attachedSource'}


def apply(state, row):
    value = state.setdefault(row['handle'], {})
    if 'fields' in row:
        value.update({name: row['fields'][tag] for tag, name in FIELDS.items()
                      if tag in row['fields']})
        if row['handle'] == OWNER:
            value.update({f'field{tag}': row['fields'][tag]
                          for tag in ('15', '20', '21', '22') if tag in row['fields']})
    else:
        value.update({name: row[name] for name in (
            'x', 'y', 'angle', 'radius', 'petal', 'mob', 'petalOwner', 'attachedSource')
                      if name in row})
        value.update(health=row['healthBytes'][0], renderFlags=row['styleBytes'][1],
                     layer=row['styleBytes'][0])
    return value


def compact(ticks):
    result = []
    for tick in ticks:
        if result and tick == result[-1][1] + 1:
            result[-1][1] = tick
        else:
            result.append([tick, tick])
    return result


def role(descriptor):
    return ('owner' if descriptor.get('handle') == OWNER else
            'ownerPetal' if descriptor.get('petalOwner') == OWNER else 'mob')


def extract_checked(frames, full_cache=None):
    """Return corrected physics history, native clocks and the diagnostic report.

    Exact-handle sparse search is retained to avoid losing valid observations
    after an unsupported full layout. Every candidate must terminate, have a
    valid following header, and avoid all descriptor-full spans in its frame.
    Unsupported schemas remain a limitation; this is not a complete replay.
    """
    frames = sorted((frame for frame in frames if frame.get('world', {}).get('epoch') == 1
                     and frame.get('connection') in CONNECTIONS),
                    key=lambda frame: (frame['world']['tick'], frame['sequence']))
    # Keep unrelated petals and projectile fulls too: an owner handle can appear
    # as data inside their record bodies, and must never start a sparse record.
    candidates = full_cache if full_cache is not None else {
        frame['sequence']: scan_records(frame['logical'], build=BUILD_2026_12_04)[1]
        for frame in frames}
    # Geometry-only scanning can match two adjacent sparse position records.
    # It cannot independently establish a full anchor. Descriptor layouts have
    # native field validation, a checked following boundary and world parent.
    full_cache = {sequence: [row for row in rows if row.get('parent') == 32779 and
                            any(name in row for name in ('mob', 'petal', 'projectile'))]
                  for sequence, rows in candidates.items()}
    descriptors = {OWNER: {'handle': OWNER}, 32776: {'handle': 32776}}
    for frame in frames:
        for row in full_cache.get(frame['sequence'], []):
            if row.get('parent') == 32779 and (
                    'mob' in row or row.get('petalOwner') == OWNER and 'petal' in row):
                descriptors[row['handle']] = row
    known = set(descriptors)
    state, clean, last, dirty = {}, {}, {}, set()
    history, clocks = defaultdict(dict), {}
    overlaps, conflicts = [], []
    taint = defaultdict(lambda: defaultdict(list))
    counts = Counter()
    tick = None

    def finish_tick():
        if tick is None:
            return
        for handle in dirty:
            original, corrected = state.get(handle, {}), clean.get(handle, {})
            if not {'x', 'y'} <= original.keys() or not {'x', 'y'} <= corrected.keys():
                continue
            for name in FIELDS.values():
                if original.get(name) != corrected.get(name):
                    taint[handle][name].append(tick)
        dirty.clear()

    for frame in frames:
        current_tick = frame['world']['tick']
        if current_tick != tick:
            finish_tick()
            tick = current_tick
            last.clear()
        full = sorted(full_cache.get(frame['sequence'], []), key=lambda row: row['offset'])
        starts = [row['offset'] for row in full]
        rows = [stamp(frame, row) for row in full
                if row.get('parent') == 32779 and (
                    'mob' in row or row.get('petalOwner') == OWNER and 'petal' in row)]
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for offset in range(frame['world']['entityOffset'], len(data) - 5):
            if data[offset + 4] not in SPARSE_HEADERS:
                continue
            if struct.unpack_from('<I', data, offset)[0] not in known:
                continue
            try:
                row = sparse_with_extra(data, offset, build=DEC04)
                if row.get('error'):
                    continue
                _following_header(data, row['endOffset'], DEC04)
            except DecodeError:
                continue
            counts['permissiveSparseCandidates'] += 1
            row = stamp(frame, row)
            index = max(0, bisect_right(starts, offset) - 1)
            enclosing = [value for value in full[index:index + 2]
                         if value['offset'] < row['endOffset'] and offset < value['endOffset']]
            if enclosing:
                row['rejectedOverlap'] = [dict(
                    handle=value['handle'], offset=value['offset'], endOffset=value['endOffset'],
                    kind='projectile' if 'projectile' in value else
                         'petal' if 'petal' in value else 'mob',
                    descriptor=value.get('projectile', value.get('petal', value.get('mob'))))
                    for value in enclosing]
                overlaps.append(row | {'role': role(descriptors[row['handle']])})
            rows.append(row)
        for row in sorted(rows, key=lambda row: row['offset']):
            handle = row['handle']
            current = apply(state, row)
            if not row.get('rejectedOverlap'):
                corrected = apply(clean, row)
                if handle == 32776 and '85' in row.get('fields', {}):
                    clocks[tick] = row['fields']['85']
                if {'x', 'y'} <= corrected.keys():
                    history[handle][tick] = corrected.copy() | {
                        key: row[key] for key in (
                            'tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset')}
            dirty.add(handle)
            if not {'x', 'y'} <= current.keys():
                continue
            sample = {name: current.get(name) for name in ('x', 'y', 'health')}
            if handle in last and any(last[handle]['state'].get(name) != sample.get(name)
                                      for name in sample):
                conflicts.append(dict(handle=handle, tick=tick, previous=last[handle],
                                      current=dict(state=sample, record=row)))
            last[handle] = dict(state=sample, record=row)
    finish_tick()
    tainted = [dict(handle=handle, mob=descriptors[handle].get('mob'),
                    fields={name: dict(affectedTicks=len(ticks), ranges=compact(ticks))
                            for name, ticks in fields.items()})
               for handle, fields in sorted(taint.items())]
    counts.update(fullSpanOverlaps=len(overlaps), sameTickConflicts=len(conflicts),
                  overlapHandles=len({row['handle'] for row in overlaps}),
                  ownerOverlaps=sum(row['role'] == 'owner' for row in overlaps),
                  ownerPetalOverlaps=sum(row['role'] == 'ownerPetal' for row in overlaps),
                  taintedStateTicks=sum(len(set(tick for ticks in fields.values() for tick in ticks))
                                        for fields in taint.values()),
                  taintedPositionTicks=sum(len(set(fields.get('x', [])) | set(fields.get('y', [])))
                                           for fields in taint.values()))
    owner_ticks = sorted(history[OWNER])
    owner_points = [[history[OWNER][value]['x'], history[OWNER][value]['y']]
                    for value in owner_ticks]
    for values in history.values():
        for sample_tick, sample in values.items():
            index = bisect_right(owner_ticks, sample_tick) - 1
            if index >= 0:
                sample['ownerPoint'] = owner_points[index]
    report = dict(schema='world.desert-boundary-diagnostic/1', buildHash=BUILD_2026_12_04,
                session=dict(epoch=1, connections=sorted(CONNECTIONS), owner=OWNER),
                counts=dict(counts), enclosingKinds=dict(Counter(
                    span['kind'] for row in overlaps for span in row['rejectedOverlap'])),
                overlaps=overlaps, conflicts=conflicts, taintedStateRanges=tainted,
                strictExtraction='Keep every validated world-parent mob/petal/projectile '
                                 'descriptor full as a protected span before filtering kinds. '
                                 'Reject overlapping sparse candidates before carrying state. '
                                 'Geometry-only scan candidates do not establish anchors.',
                limitations=[
                    'This diagnoses permissive exact-handle scanning; it does not make that '
                    'reader a complete world replay.',
                    'Zero proven owner/petal overlaps is bounded negative evidence for the '
                    'known full layouts; unknown full layouts can still hide unsupported data.',
                    'Deleting only the conflict tick is insufficient: bad sparse fields can '
                    'persist until a later genuine update or full baseline replaces them.',
                    'Petal-Attraction-2 is excluded.'])
    return dict(history), clocks, report


def audit(frames, full_cache=None):
    return extract_checked(frames, full_cache)[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Desert')
    parser.add_argument('--world-cache', type=Path,
                        help='Optional trusted local cache containing only decoded world frames.')
    parser.add_argument('--history-cache', type=Path,
                        help='Write (history, clocks, counts) for sewers_physics consumers.')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    frames = (pickle.load(args.world_cache.open('rb')) if args.world_cache else
              [frame for frame in decoded_frames(read_events(args.recording), build=BUILD_2026_12_04)
               if frame.get('world')])
    history, clocks, report = extract_checked(frames)
    report.update(recording='data/local/recording/Desert',
                  eventsSha256=digest(args.recording / 'events.ndjson'))
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    if args.history_cache:
        args.history_cache.write_bytes(pickle.dumps((history, clocks, report['counts'])))
    print(json.dumps(dict(counts=report['counts'], enclosingKinds=report['enclosingKinds']), indent=2))


if __name__ == '__main__':
    main()

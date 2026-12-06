#!/usr/bin/env python3
"""Bounded 2026-12-04 Garden census and movement measurements.

This is an observation tool, not a complete world replay. Full records use the
independently recovered layouts in entities.py; sparse records are accepted
only for known full handles and only with a checked following record boundary.
Visibility restarts, deletes, epochs and physical connections stay separate.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import (
    _following_header, scan_records, sparse_record,
)
from tools.recording.protocol import DecodeError
from tools.recording.versions import BUILD_2026_12_04, get_version

PRIMARY = {'Garden-2': 'page:89064.58', 'Garden-AntHole': 'page:89064.78'}
CLOCK_HANDLE = 32776


def checked_sparse(data, handle, start):
    """Yield exact-handle records, never prefixes of an unknown sparse layout."""
    needle = handle.to_bytes(4, 'little')
    offset = data.find(needle, start)
    while offset >= 0:
        try:
            row = sparse_record(data, offset, build=BUILD_2026_12_04)
            if 'error' not in row:
                _following_header(data, row['endOffset'], get_version(BUILD_2026_12_04))
                yield row
        except DecodeError:
            pass
        offset = data.find(needle, offset + 4)


def quantiles(values):
    values = sorted(values)
    if not values:
        return None
    def at(fraction):
        position = (len(values) - 1) * fraction
        lower, upper = math.floor(position), math.ceil(position)
        return values[lower] + (values[upper] - values[lower]) * (position - lower)
    return dict(count=len(values), minimum=values[0],
                median=at(.5), p95=at(.95), p99=at(.99), maximum=values[-1])


def audit(path):
    path = Path(path)
    catalog = json.loads((ROOT/'data/catalog/catalog.json').read_text())
    names = {row['id']: row['sid'] for row in catalog['mobs']}
    selected = PRIMARY[path.name]
    census, motions, plateaus = {}, defaultdict(list), defaultdict(list)
    state, epoch, last_tick, previous_clock = {}, None, None, None
    diagnostics = Counter()
    clocks, transitions = [], []
    snapshots = 0
    for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04):
        if frame.get('connection') != selected:
            continue
        if frame.get('error'):
            diagnostics[frame['error']] += 1
        if 'world' not in frame:
            continue
        snapshots += 1
        world = frame['world']
        if world['epoch'] != epoch or (last_tick is not None and world['tick'] <= last_tick):
            state, previous_clock = {}, None
            epoch = world['epoch']
        last_tick = world['tick']
        meta = dict(sequence=frame['sequence'], epoch=epoch, tick=world['tick'],
                    connection=selected, relativeMs=frame.get('relativeMs'))
        data = frame['logical'][:world['entityEndOffset']]
        clock_rows = list(checked_sparse(data, CLOCK_HANDLE, world['entityOffset']))
        clock = next((r['fields']['85']/1000 for r in clock_rows if '85' in r['fields']), None)
        if clock is not None:
            clocks.append(dict(**meta, seconds=clock))
        for handle in world['deleted']:
            state.pop(handle, None)
        full = scan_records(frame['logical'], build=BUILD_2026_12_04)[1]
        restarted = set()
        for row in full:
            mob = row.get('mob', {})
            if not mob.get('type'):
                continue
            key = mob['type'], mob['rarity']
            group = census.setdefault(key, dict(handles=set(), radii=set(), observations=0, samples=[]))
            group['handles'].add((epoch, row['handle']))
            group['radii'].add(row['radius'])
            group['observations'] += 1
            if len(group['samples']) < 2:
                group['samples'].append(meta | row)
            state[row['handle']] = dict(type=mob['type'], rarity=mob['rarity'],
                x=row['x'], y=row['y'], state=row.get('mobState', 0), radius=row['radius'],
                health=row.get('healthBytes', [255])[0], speeds=[])
            restarted.add(row['handle'])
        dt = clock - previous_clock if clock is not None and previous_clock is not None else None
        for handle, entity in state.items():
            previous = entity.copy()
            for row in checked_sparse(data, handle, world['entityOffset']):
                fields = row['fields']
                for field, name in (('29','x'), ('31','y'), ('35','state'), ('11','health')):
                    if field in fields:
                        entity[name] = fields[field]
            if (handle in restarted or entity['health'] == 0 or previous['health'] == 0 or
                    dt is None or not .005 <= dt <= .15):
                entity['speeds'] = []
                continue
            speed = math.hypot(entity['x'] - previous['x'], entity['y'] - previous['y']) / dt
            key = entity['type'], entity['rarity'], entity['state']
            motions[key].append(speed)
            recent = entity['speeds']
            recent.append(speed)
            del recent[:-4]
            if len(recent) == 4 and min(recent) > 5 and max(recent)/min(recent) < 1.02:
                plateaus[key].append(dict(**meta, handle=handle, speed=sum(recent)/4,
                                         x=entity['x'], y=entity['y']))
            if previous['state'] != entity['state']:
                transitions.append(dict(**meta, handle=handle, type=entity['type'],
                    rarity=entity['rarity'], before=previous['state'], after=entity['state'],
                    x=entity['x'], y=entity['y']))
        previous_clock = clock
    groups = []
    for (kind, rarity), group in sorted(census.items()):
        movement = []
        for key in sorted(motions):
            if key[:2] != (kind, rarity):
                continue
            stable = plateaus[key]
            movement.append(dict(mobState=key[2], allIntervals=quantiles(motions[key]),
                stableFourIntervals=quantiles([r['speed'] for r in stable]),
                stableExamples=sorted(stable, key=lambda r:r['speed'], reverse=True)[:2]))
        groups.append(dict(type=kind, sid=names.get(kind, 'unknown'), rarity=rarity,
            distinctEpochHandles=len(group['handles']), fullObservations=group['observations'],
            radii=sorted(group['radii']), fullExamples=group['samples'], movement=movement))
    return dict(recording=str(path.relative_to(ROOT)), connection=selected,
        eventsSha256=hashlib.sha256((path/'events.ndjson').read_bytes()).hexdigest(),
        snapshots=snapshots, clockSamples=len(clocks),
        clockExamples=clocks[:2] + clocks[-2:], diagnostics=dict(diagnostics),
        mobs=groups, stateTransitions=transitions,
        limitations=[
            'One primary physical connection per recording; census is observed entities, not total population.',
            'Only independently recovered full layouts and boundary-checked known-handle sparse records.',
            'Timing uses current field85 on clock handle32776, not a fixed tick rate or network arrival times.',
            'Zero-health full/sparse intervals and the first interval after death are excluded.',
            'Speeds are observed displacements, including collisions, knockback, slowing and target changes.',
            'Four near-equal intervals identify a measured plateau, not a proof of a maximum or an AI constant.',
            'State mask1 (bit0) marks aggression; no camera distance is substituted for the unknown actual target.',
        ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=ROOT/'docs/protocol/evidence/garden2-mob-audit.json')
    args = parser.parse_args()
    report = dict(schema='world.garden-mob-audit/1', clientBuild=BUILD_2026_12_04,
        recordings=[audit(ROOT/'data/local/recording'/name) for name in PRIMARY])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, ensure_ascii=False, indent=2)+'\n')
    for recording in report['recordings']:
        print(recording['recording'], recording['snapshots'], 'snapshots', recording['clockSamples'], 'clocks')
        for row in recording['mobs']:
            print(row['sid'], row['rarity'], row['distinctEpochHandles'],
                [(m['mobState'], m['stableFourIntervals']) for m in row['movement']])


if __name__ == '__main__':
    main()

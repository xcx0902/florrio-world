#!/usr/bin/env python3
"""Audit recorded Worm cycles using sparse field 96, without exporting credentials.

Frozen 2026-11-30 recording audit; other client builds are rejected.
"""

import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import statistics
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from tools.recording.analyze import BUILD_HASH, read_events
from tools.recording.audit.support import nov30_frames as decoded_frames
from tools.recording.entities import sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.audit.scene import FOLLOWING_HEADERS, records


from tools.recording.versions import NOV30


def provenance(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'wallTimeMs', 'relativeMs')
            if key in frame} | {key: frame['world'][key] for key in ('epoch', 'tick')}


def checked_sparse(data, offset):
    record = sparse_record(data, offset, build=NOV30)
    end = record['endOffset']
    if record.get('error') or end + 4 > len(data):
        raise DecodeError('incomplete sparse record')
    handle = int.from_bytes(data[end:end + 4], 'little')
    if handle and (end + 5 > len(data) or data[end + 4] not in FOLLOWING_HEADERS):
        raise DecodeError('unconfirmed following record boundary')
    return record | {'boundary': 'following-record-checked',
                     'recordHex': data[offset:end].hex()}


def local_tick_ms(clock, epoch, middle):
    points = [(tick, statistics.median(times)) for (e, tick), times in clock.items()
              if e == epoch and abs(tick - middle) <= 150]
    if len(points) < 10:
        raise ValueError('insufficient local clock observations')
    x = statistics.mean(tick for tick, _ in points)
    y = statistics.mean(time for _, time in points)
    return sum((tick - x) * (time - y) for tick, time in points) / sum(
        (tick - x) ** 2 for tick, _ in points)


def audit(capture):
    frames, full = [], []
    clock = defaultdict(list)
    for frame in decoded_frames(read_events(capture)):
        if not frame.get('decoded') or 'world' not in frame:
            continue
        frames.append(frame)
        meta = provenance(frame)
        if 'wallTimeMs' in meta:
            clock[meta['epoch'], meta['tick']].append(meta['wallTimeMs'])
        for record in records(frame):
            if record['kind'] == 'mob' and record['type'] == 68:
                full.append(meta | record | {'recordHex': frame['logical'][
                    record['offset']:record['endOffset']].hex()})
    handles = {record['handle'] for record in full}
    sparse = []
    for frame in frames:
        data, meta = frame['logical'], provenance(frame)
        for handle in sorted(handles):
            offset = data.find(handle.to_bytes(4, 'little'), frame['world']['entityOffset'])
            while offset >= 0:
                if offset + 5 < len(data) and data[offset + 4] in (10, 24, 26, 58):
                    try:
                        sparse.append(meta | checked_sparse(data, offset))
                    except DecodeError:
                        pass
                offset = data.find(handle.to_bytes(4, 'little'), offset + 4)

    # Different sockets repeat the same transitions at later arrival times.
    # Full records restart observation; never time across re-entry into view.
    observations = defaultdict(list)
    for record in full:
        observations[record['epoch'], record['handle']].append(('full', record))
    for record in sparse:
        if '96' in record['fields']:
            observations[record['epoch'], record['handle']].append(('sparse', record))
    intervals = []
    for (epoch, handle), entries in sorted(observations.items()):
        previous, confirmed = None, False
        for kind, record in sorted(entries, key=lambda item: (
                item[1]['tick'], item[0] != 'full', item[1]['sequence'])):
            if kind == 'full':
                previous, confirmed = None, False
                continue
            if previous is not None and (record['fields']['96'] & 8) == (
                    previous['fields']['96'] & 8):
                continue
            if previous is not None and confirmed:
                ticks = record['tick'] - previous['tick']
                scale = local_tick_ms(clock, epoch, (record['tick'] + previous['tick']) / 2)
                intervals.append({'epoch': epoch, 'handle': handle,
                    'state': 'underground' if previous['fields']['96'] & 8 else 'surface',
                    'ticks': ticks, 'localMsPerTick': round(scale, 4),
                    'estimatedSeconds': round(ticks * scale / 1000, 4),
                    'begin': previous, 'end': record})
            confirmed = previous is not None
            previous = record

    motion = []
    for handle, begin, end in ((0x1d10d9d2, 45674715, 45674761),
                               (0x38d75441, 45680341, 45680423)):
        by_tick = {}
        for record in sorted(sparse, key=lambda row: row['sequence']):
            if record['handle'] == handle and begin <= record['tick'] <= end and all(
                    field in record['fields'] for field in ('23', '24')):
                by_tick.setdefault(record['tick'], record)
        if by_tick:
            motion.append({'handle': handle, 'beginTick': begin, 'endTick': end,
                           'positions': [by_tick[tick] for tick in sorted(by_tick)]})
    source = capture / 'events.ndjson' if capture.is_dir() else capture
    with source.open('rb') as stream:
        digest = hashlib.file_digest(stream, 'sha256').hexdigest()
    return {'schema': 'world.worm-recording-audit/1', 'build': BUILD_HASH,
        'recording': capture.name, 'eventsSha256': digest,
        'method': {
            'state': 'Sparse 96 is u16; bit 8 is underground. Field 86 is independent aggro.',
            'boundaries': 'Known full layout plus following boundary; complete sparse records for confirmed Worm handles plus following boundary.',
            'ordering': 'Epoch/tick order; deduplicate repeated socket states; reset at full records; both timed endpoints must be observed changes.',
            'clock': 'Local linear fit to median frame arrival wall time per epoch/tick within +/-150 ticks; network arrival is not the simulation clock.',
            'limits': 'Partial field schemas and view coverage; approximate durations, not recovered official constants. Motion tails include position smoothing.'},
        'counts': {'worldSnapshots': len(frames), 'wormHandles': len(handles),
                   'fullObservations': len(full), 'checkedSparseRecords': len(sparse)},
        'timing': {state: {'samples': len(values), 'minSeconds': min(values),
                          'medianSeconds': round(statistics.median(values), 4),
                          'maxSeconds': max(values)}
                   for state in ('surface', 'underground')
                   if (values := [row['estimatedSeconds'] for row in intervals if row['state'] == state])},
        'implementationFit': {'surfaceSeconds': 1.5, 'minimumBurrowSeconds': 2.0,
            'arrivalWindupSeconds': 1.0, 'surfaceRangeLocalUnits': 12,
            'status': 'Recording fit. The minimum underground period and roughly one-second committed windup explain short and long pursuit cycles; exact trigger distance remains a local choice.'},
        'nativeRenderer': {'factory': 'f6313, Worm ID 68, vtable 4293276',
            'body': 'f1430 skips the body when entity+108 effect bit 8 is set; otherwise vtable+32 calls f6133.',
            'trail': 'f1967 calls vtable+36/f6132, which resets the body timer and mouth while buried and retains up to nine position samples.',
            'animation': 'f6133 uses time since the last buried draw and a 1050ms mouth-animation threshold; the server must cycle field 96.'},
        'fullExamples': full[:2], 'intervals': intervals, 'motionWindows': motion}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('capture', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    source, output = args.capture.resolve(), args.output.resolve()
    if output == source or (source.is_dir() and output.is_relative_to(source)):
        parser.error('output must not overwrite the original recording')
    result = audit(args.capture)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps({'counts': result['counts'], 'timing': result['timing']}))

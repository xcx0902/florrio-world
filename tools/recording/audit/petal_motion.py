#!/usr/bin/env python3
"""Recheck a small set of same-snapshot Garden petal/owner coordinate pairs.

This is a geometry audit, not an input/physics replay or a server-formula fit.
Only existing known full petal layouts establish species and ownership. Sparse
coordinate prefixes are useful even if a later field has an unknown layout.


Frozen 2026-11-30 recording audit; other client builds are rejected.
"""

import argparse
import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import BUILD_HASH, read_events
from tools.recording.audit.support import nov30_frames as decoded_frames
from tools.recording.entities import sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.audit.scene import file_sha256, records


OWNER = 0x1CA2478F
WING = 264656883
TICKS = sorted(set(range(51943500, 51943591, 10)) |
               {51943505, 51943523, 51943540, 51943558, 51943576, 51943594})


from tools.recording.versions import NOV30


def coordinates(frame, handle):
    """Return an unambiguous known x/y prefix from this exact snapshot."""
    data = frame['logical']
    needle = handle.to_bytes(4, 'little')
    offset = data.find(needle, frame['world']['entityOffset'])
    candidates = []
    while offset >= 0:
        if offset + 5 < len(data) and data[offset + 4] in (10, 24, 26, 58, 74, 106):
            try:
                row = sparse_record(data, offset, build=NOV30)
                fields = row['fields']
                if '23' in fields and '24' in fields:
                    x, y = fields['24'], fields['23']
                    if all(math.isfinite(v) and abs(v) < 1000000 for v in (x, y)):
                        candidates.append(dict(
                            handle=handle, x=x, y=y, offset=offset,
                            header=data[offset + 4], endOffset=row['endOffset'],
                            prefixFields=fields,
                            partial=bool(row.get('error')),
                            prefixError=row.get('error')))
            except DecodeError:
                pass
        offset = data.find(needle, offset + 4)
    if len(candidates) == 1:
        return candidates[0]
    return None


def audit(recording):
    full = {}
    frames = []
    for frame in decoded_frames(read_events(recording)):
        if not (frame.get('decoded') and frame.get('opcode') == 1 and
                frame.get('direction') == 'server-to-client' and frame.get('world')):
            continue
        for row in records(frame):
            if row['kind'] == 'petal' and row['ownerHandle'] == OWNER:
                if row['type'] == 50 or (row['type'] == 8 and row['handle'] == WING):
                    full.setdefault(row['handle'], dict(
                        sequence=frame['sequence'], connection=frame['connection'],
                        epoch=frame['world']['epoch'], tick=frame['world']['tick'],
                        relativeMs=frame.get('relativeMs'), **row))
        if frame['world']['epoch'] == 1 and frame['world']['tick'] in TICKS:
            frames.append(frame)
    samples = []
    for frame in sorted(frames, key=lambda f: (f['world']['tick'], f['sequence'])):
        owner = coordinates(frame, OWNER)
        if not owner:
            continue
        petals = []
        for handle, descriptor in full.items():
            point = coordinates(frame, handle)
            if point:
                point.update(type=descriptor['type'], rarity=descriptor['rarity'],
                             ownerHandle=OWNER,
                             radiusFromOwner=math.hypot(point['x'] - owner['x'],
                                                       point['y'] - owner['y']))
                petals.append(point)
        if not petals:
            continue
        sample = dict(sequence=frame['sequence'], connection=frame['connection'],
                      epoch=frame['world']['epoch'], tick=frame['world']['tick'],
                      relativeMs=frame.get('relativeMs'), wallTimeMs=frame.get('wallTimeMs'),
                      owner=owner, petals=sorted(petals, key=lambda p: p['handle']))
        oranges = [p for p in petals if p['type'] == 50]
        if len(oranges) == 3:
            cx = sum(p['x'] for p in oranges) / 3
            cy = sum(p['y'] for p in oranges) / 3
            sample['orangeTriangle'] = dict(
                centroid=[cx, cy],
                centroidRadiusFromOwner=math.hypot(cx - owner['x'], cy - owner['y']),
                partRadiiFromCentroid=[math.hypot(p['x'] - cx, p['y'] - cy) for p in oranges])
        samples.append(sample)
    used_handles = {petal['handle'] for sample in samples for petal in sample['petals']}
    return dict(
        schema='world.petal-motion-samples/1', buildHash=BUILD_HASH,
        recording=str(recording.relative_to(ROOT)),
        eventsSha256=file_sha256(recording / 'events.ndjson'),
        method=[
            'Decode physical connections independently and establish petal descriptors/owners with scene known full layouts.',
            'Search only the world entity section for confirmed handles.',
            'Use owner and petal x/y from the same exact snapshot; do not interpolate or reuse a stale owner centre.',
            'Retain known coordinate prefix fields even when a later sparse field is unknown; mark such samples partial.',
            'Select fixed epoch/ticks, ordered by world tick; event arrival order can differ across physical sockets.'
        ], limitations=[
            'A coordinate pair is observed geometry, not an exact orbit target or collision shape.',
            'Inputs, talents, attraction, recoil, movement and spring state can alter the apparent radius.',
            'Capture/arrival clocks and tick frequency vary; these samples do not establish a constant official tick rate.',
            'The local Wing sinusoid and Orange triangle/spin defaults are approximations, not recovered official formulas.',
            'Sparse records remain explicitly labelled scan candidates; this is not a complete sequential entity replay.'
        ], fullDescriptorEvidence=[full[handle] for handle in sorted(used_handles)], samples=samples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Garden')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    text = json.dumps(audit(args.recording.resolve()), indent=2) + '\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')


if __name__ == '__main__':
    main()

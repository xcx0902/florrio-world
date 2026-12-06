#!/usr/bin/env python3
"""Inventory known, boundary-checked mob/petal full records in saved recordings.

This deliberately does not attempt a complete world replay. Unknown component
layouts are skipped, never assigned a guessed length. Authentication messages
are decoded by the shared codec but no authentication bytes enter the report.


Frozen 2026-11-30 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys

if __package__:
    from ..analyze import BUILD_HASH, ROOT, read_events
    from .support import nov30_frames as decoded_frames
    from ..entities import RARITIES, read_value
    from ..protocol import DecodeError, Reader
else:
    sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
    from tools.recording.analyze import BUILD_HASH, ROOT, read_events
    from tools.recording.audit.support import nov30_frames as decoded_frames
    from tools.recording.entities import RARITIES, read_value
    from tools.recording.protocol import DecodeError, Reader


FULL_HEADERS = (73, 89, 105, 121)
FOLLOWING_HEADERS = (9, 10, 24, 25, 26, 41, 57, 58, 73, 89, 105, 121)
MOB_SUFFIXES = {0x024080EA: 10, 0x0240806A: 10,
                0x02C0806A: 11, 0x02C0C06A: 11}
PETAL_MASK = 0x0040007A


from tools.recording.versions import NOV30


def known_full(data, offset):
    reader = Reader(data, offset)
    handle = reader.number('I')
    header = reader.number('B')
    if not handle or header not in FULL_HEADERS:
        raise DecodeError('not a supported fixed-mask full record')
    mask = reader.number('I') & 0x3FFFFFFF
    if mask != PETAL_MASK and mask not in MOB_SUFFIXES:
        raise DecodeError('unknown full layout')
    radius_offset = reader.offset + 1
    radius_byte, radius = reader.number('B'), reader.number('f')
    parent, y, x, angle = (reader.number(fmt) for fmt in ('I', 'f', 'f', 'H'))
    if not (radius_byte == 0 and 0 < radius < 100000 and parent and
            abs(x) < 1000000 and abs(y) < 1000000):
        raise DecodeError('invalid geometry')
    result = dict(handle=handle, header=header, componentMask=f'0x{mask:08x}',
                  radius=radius, radiusOffset=radius_offset,
                  radiusHex=data[radius_offset:radius_offset + 4].hex(),
                  parent=parent, x=x, y=y, angle=angle, offset=offset)
    if mask == PETAL_MASK:
        descriptor = read_value(reader, 'descriptor')
        if not 1 <= descriptor['type'] <= 118 or descriptor.get('rarity', 10) >= 10:
            raise DecodeError('invalid petal descriptor')
        result.update(kind='petal', type=descriptor['type'], rarity=descriptor['rarity'],
                      flags=reader.number('B'))
    if mask & 0x20:
        result['healthBytes'] = list(reader.take(3))
    if mask & 0x40:
        result['styleBytes'] = list(reader.take(2))
    if mask == PETAL_MASK:
        # The final component has two links. The second is sparse field 85's
        # owner link; preserve the first without assigning gameplay semantics.
        result['link84'] = reader.number('I')
        result['ownerHandle'] = reader.number('I')
    else:
        if mask & 0x4000:
            result['linkedEntity'] = reader.number('I')
        descriptor = read_value(reader, 'descriptor')
        if not 1 <= descriptor['type'] <= 84 or descriptor.get('rarity', 10) >= 10:
            raise DecodeError('invalid mob descriptor')
        result.update(kind='mob', type=descriptor['type'], rarity=descriptor['rarity'],
                      flags=reader.number('B'))
        reader.take(MOB_SUFFIXES[mask])
    result['endOffset'] = reader.offset
    next_handle = reader.number('I')
    if next_handle and reader.number('B') not in FOLLOWING_HEADERS:
        raise DecodeError('no supported following record boundary')
    return result


def records(frame):
    from tools.recording.audit.support import require_build
    require_build(frame, NOV30)
    data = frame['logical']
    start = frame['world']['entityOffset']
    for offset in range(start, len(data) - 8):
        if data[offset + 4] not in FULL_HEADERS:
            continue
        try:
            yield known_full(data, offset)
        except (DecodeError, KeyError):
            continue


def file_sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def audit(recording, catalog):
    metadata = json.loads((recording / 'metadata.json').read_text())
    grouped = {}
    diagnostics = []
    snapshots = 0
    ticks = set()
    for frame in decoded_frames(read_events(recording)):
        if frame.get('error') or frame.get('warning'):
            diagnostics.append({key: frame[key] for key in
                                ('sequence', 'connection', 'error', 'warning') if key in frame})
        if 'world' not in frame:
            continue
        snapshots += 1
        ticks.add((frame['world']['epoch'], frame['world']['tick']))
        for record in records(frame):
            key = record['kind'], record['type'], record['rarity'], record['flags']
            group = grouped.setdefault(key, dict(count=0, handles=set(), headers=Counter(),
                                                 radii=Counter(), owners=Counter(), samples=[]))
            group['count'] += 1
            first_handle = record['handle'] not in group['handles']
            group['handles'].add(record['handle'])
            group['headers'][str(record['header'])] += 1
            group['radii'][record['radius']] += 1
            if record['kind'] == 'petal':
                group['owners'][str(record['ownerHandle'])] += 1
            if first_handle and len(group['samples']) < 3:
                sample = {key: frame[key] for key in
                          ('sequence', 'connection', 'relativeMs', 'wallTimeMs') if key in frame}
                sample.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'], **record)
                group['samples'].append(sample)
    entities = []
    for (kind, type_id, rarity, flags), group in sorted(grouped.items()):
        item = dict(kind=kind, type=type_id, sid=catalog[kind].get(type_id, 'unknown'),
                    rarity=rarity, raritySid=RARITIES[rarity], flags=flags,
                    fullRecordObservations=group['count'], distinctHandles=len(group['handles']),
                    headers=dict(sorted(group['headers'].items())),
                    radii=sorted(group['radii']), samples=group['samples'])
        if group['owners']:
            item['owners'] = dict(group['owners'].most_common())
        entities.append(item)
    return dict(recording=str(recording.relative_to(ROOT)),
                eventsSha256=file_sha256(recording / 'events.ndjson'),
                worldSnapshots=snapshots, distinctEpochTicks=len(ticks),
                diagnostics=diagnostics, entities=entities,
                canvasSegments=[dict(file=v['file'],
                                     fromMs=v['wallTimeMs'] - metadata['startedAt'],
                                     toMs=v.get('stoppedAt', v['wallTimeMs']) - metadata['startedAt'],
                                     complete=v.get('complete', False))
                                for v in metadata['videos'].values() if v.get('bytes')])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recordings', nargs='+', type=Path)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    raw_catalog = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
    catalog = {kind: {row['id']: row['sid'] for row in raw_catalog[kind + 's']}
               for kind in ('mob', 'petal')}
    report = dict(schema='world.recorded-scene-inventory/1', buildHash=BUILD_HASH,
                  method=[
                      'Sequential shared codec decoding; independent physical-connection state.',
                      'Only frozen known full masks, bounded geometry/descriptors and checked next boundaries.',
                      'Accept main-player full headers 73/105 as well as 89/121; retain their exact values.',
                      'Petal component 23 contains two u32 links; the second agrees with sparse owner field 85.',
                      'No credential, reliable-message body or arbitrary packet payload is retained.'
                  ], limitations=[
                      'A supported full-record inventory is not a complete world replay or proof of absence.',
                      'Skipped layouts, sparse-only descriptors, equipped passives and loot icons are not enumerated.',
                      'Petals belonging to other flowers are retained, with owner handles; do not treat all as the followed loadout.',
                      'Wire radius is observed geometry. It does not by itself measure a species sprite bounding box.',
                      'Header bit 16 semantics remain unassigned; accepting its layout does not assign its behavior.',
                      'World tick rate varies: this inventory does not infer speed by multiplying tick displacement by a fixed rate.'
                  ], recordings=[audit(path.resolve(), catalog) for path in args.recordings])
    text = json.dumps(report, indent=2) + '\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')


if __name__ == '__main__':
    main()

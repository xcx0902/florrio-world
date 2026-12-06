#!/usr/bin/env python3
"""Audit native projectile/web layouts, Dandelion attachments and Lightning.

Only decoded world snapshots are inspected. This is an evidence inventory, not
a complete replay: first sight of an entity can be later than its creation.


Frozen 2026-11-30 recording audit; other client builds are rejected.
"""

import argparse
from collections import defaultdict
import json
import math
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from tools.recording.analyze import BUILD_HASH, ROOT, read_events
from tools.recording.audit.support import nov30_frames as decoded_frames
from tools.recording.entities import sparse_record
from tools.recording.protocol import DecodeError, Reader
from tools.recording.audit.scene import (FOLLOWING_HEADERS, FULL_HEADERS,
                                        file_sha256, records)


NATIVE_MASKS = {0x0040026A: 'projectile', 0x0840006A: 'web'}


from tools.recording.versions import NOV30


def native_full(data, offset):
    reader = Reader(data, offset)
    handle, header, mask = reader.number('I'), reader.number('B'), reader.number('I') & 0x3FFFFFFF
    if not handle or header not in FULL_HEADERS or mask not in NATIVE_MASKS:
        raise DecodeError('not a supported native visual record')
    radius_byte, radius = reader.number('B'), reader.number('f')
    parent, y, x, angle = (reader.number(fmt) for fmt in ('I', 'f', 'f', 'H'))
    if not (radius_byte == 0 and 0 < radius < 100000 and parent and
            abs(x) < 1000000 and abs(y) < 1000000):
        raise DecodeError('invalid native visual geometry')
    health, style = list(reader.take(3)), list(reader.take(2))
    result = dict(kind=NATIVE_MASKS[mask], handle=handle, header=header,
                  componentMask=f'0x{mask:08x}', offset=offset, radius=radius,
                  radiusHex=struct.pack('<f', radius).hex(), parent=parent,
                  x=x, y=y, angle=angle, healthBytes=health, styleBytes=style)
    if result['kind'] == 'projectile':
        result['component10Bytes'] = list(reader.take(2))
    result['link84'], result['owner85'] = reader.number('I'), reader.number('I')
    if result['kind'] == 'web':
        result['component28Byte'] = reader.number('B')
    result['endOffset'] = reader.offset
    next_handle = reader.number('I')
    if next_handle and reader.number('B') not in FOLLOWING_HEADERS:
        raise DecodeError('no supported following native record boundary')
    return result


def native_records(frame):
    from tools.recording.audit.support import require_build
    require_build(frame, NOV30)
    data = frame['logical']
    for offset in range(frame['world']['entityOffset'], len(data) - 8):
        if data[offset + 4] not in FULL_HEADERS:
            continue
        try:
            yield native_full(data, offset)
        except DecodeError:
            continue


def lightning_suffix(frame):
    """Match only complete tag1/cmd73 records immediately before a known trailer.

    This does not locate the entity terminator or enumerate earlier commands.
    The terminal four bytes are zero tag, two uninterpreted skips, zero integer.
    """
    from tools.recording.audit.support import require_build
    require_build(frame, NOV30)
    data = frame['logical']
    if len(data) < 22 or data[-4] != 0 or data[-1] != 0:
        return []
    cursor, arcs = len(data) - 4, []
    while cursor - 18 >= frame['world']['entityOffset']:
        start = cursor - 18
        if data[start:start + 2] != b'\x01\x49':
            break
        xy = struct.unpack_from('<ffff', data, start + 2)
        if not all(math.isfinite(value) and abs(value) < 1000000 for value in xy):
            break
        arcs.append(dict(offset=start, tag=1, command=73,
                         source=list(xy[:2]), target=list(xy[2:]),
                         commandHex=data[start + 1:cursor].hex()))
        cursor = start
    return list(reversed(arcs))


def stamp(frame, record):
    return dict(sequence=frame['sequence'], connection=frame['connection'],
                relativeMs=frame['relativeMs'],
                epoch=frame['world']['epoch'], tick=frame['world']['tick'], **record)


def dandelion_attachments(frames, native_first, mob_first):
    """Join complete attached seeds to known Dandelions and verify detach deltas.

    Field 84 is a separate follow link from transform field 22. This scan does
    not infer an attachment from small coordinates alone, and accepts a detach
    only when the same known handle changes 84 to zero alongside x/y/angle in
    a complete sparse record with a checked following boundary.
    """
    frame_by_sequence = {frame['sequence']: frame for frame in frames}
    seeds, owners = {}, defaultdict(list)

    def with_bytes(row):
        data = frame_by_sequence[row['sequence']]['logical']
        return dict(row, recordHex=data[row['offset']:row['endOffset']].hex(),
                    followingBoundaryChecked=True)

    for key, row in native_first.items():
        owner = mob_first.get((row['epoch'], row['owner85']))
        if (row.get('component10Bytes') != [0, 1] or not owner or
                owner['type'] != 36 or row['link84'] != row['owner85']):
            continue
        seeds[key] = with_bytes(row)
        owners[(row['epoch'], row['owner85'])].append(seeds[key])

    sparse, by_epoch = [], defaultdict(set)
    for epoch, handle in seeds:
        by_epoch[epoch].add(handle)
    for frame in frames:
        data = frame['logical']
        for handle in sorted(by_epoch[frame['world']['epoch']]):
            needle, offset = struct.pack('<I', handle), frame['world']['entityOffset']
            while (offset := data.find(needle, offset)) >= 0:
                if offset + 5 < len(data) and data[offset + 4] in (10, 24, 26, 58):
                    try:
                        row = sparse_record(data, offset, build=NOV30)
                        end = row['endOffset']
                        next_handle = struct.unpack_from('<I', data, end)[0]
                        boundary = (not next_handle or
                                    end + 4 < len(data) and data[end + 4] in FOLLOWING_HEADERS)
                        fields = row['fields']
                        coordinates = [fields[name] for name in ('23', '24') if name in fields]
                        if ('error' not in row and boundary and
                                all(math.isfinite(value) and abs(value) < 1000000
                                    for value in coordinates) and
                                ('84' in fields or '85' in fields)):
                            sparse.append(with_bytes(stamp(frame, row)))
                    except (DecodeError, struct.error):
                        pass
                offset += 4

    first_detach, source_changes = {}, {}
    for row in sorted(sparse, key=lambda value: (value['epoch'], value['tick'], value['sequence'],
                                               value['offset'])):
        key = row['epoch'], row['handle']
        fields = row['fields']
        if (fields.get('84') == 0 and {'23', '24', '25'} <= fields.keys() and
                row['tick'] > seeds[key]['tick']):
            first_detach.setdefault(key, row)
        if (key in first_detach and row['tick'] >= first_detach[key]['tick'] and
                '85' in fields and fields['85'] != seeds[key]['owner85']):
            source_changes.setdefault((key, fields['85']), row)

    attachments = []
    for key, rows in sorted(owners.items()):
        owner = mob_first[key]
        radius = owner['radius']
        rows.sort(key=lambda row: (round(math.degrees(math.atan2(row['y'], row['x'])) % 360, 3),
                                  row['handle']))
        attachments.append(dict(
            epoch=key[0], ownerHandle=key[1], ownerMobDescriptor=[owner['type'], owner['rarity'], owner['flags']],
            ownerRadius=radius, ownerFullSample=owner,
            distinctAttachedHandles=len(rows),
            slotAnglesDegrees=sorted({round(math.degrees(math.atan2(row['y'], row['x'])) % 360, 3)
                                     for row in rows}),
            localDistanceOverOwnerRadius=sorted({round(math.hypot(row['x'], row['y']) / radius, 7)
                                                for row in rows}),
            seedRadiusOverOwnerRadius=sorted({round(row['radius'] / radius, 7) for row in rows}),
            transformParents=sorted({row['parent'] for row in rows}),
            attachedSeeds=rows))
    return dict(
        attachedOwnerCount=len(attachments), distinctAttachedSeedHandles=len(seeds),
        attachments=attachments,
        distinctDetachedSeedHandles=len(first_detach),
        firstDetachByHandle=sorted(first_detach.values(),
                                 key=lambda row: (row['epoch'], row['tick'], row['handle'])),
        sourceLinkChangesAfterDetach=sorted(source_changes.values(),
                                            key=lambda row: (row['epoch'], row['tick'], row['handle'])),
        limitations=[
            'Counts are distinct observed attached handles per owner, not inferred creation times.',
            'Field22 remains the region transform parent; field84 supplies the rotating follow relationship.',
            'A detach reuses a previously observed seed handle and sends fields23/24/25 plus field84=0.',
            'Field85 is retained when absent from a detach delta; later value32802 is observed but its semantics are unknown.',
            'This inventories complete supported records only; missing detach records do not prove a seed never fired.'
        ])


def audit(path):
    frames = [frame for frame in decoded_frames(read_events(path)) if 'world' in frame]
    owners, mob_first, worms = {}, {}, []
    worm_handles = set()
    for frame in frames:
        for record in records(frame):
            if record['kind'] != 'mob':
                continue
            owners[(frame['world']['epoch'], record['handle'])] = [
                record['type'], record['rarity'], record['flags']]
            key = frame['world']['epoch'], record['handle']
            if key not in mob_first or frame['world']['tick'] < mob_first[key]['tick']:
                mob_first[key] = stamp(frame, record)
            if record['type'] == 68:
                worm_handles.add(record['handle'])
                worms.append(stamp(frame, record))
    native, arcs, worm_states = [], [], []
    for frame in frames:
        for record in native_records(frame):
            record['ownerMobDescriptor'] = owners.get((frame['world']['epoch'], record['owner85']))
            native.append(stamp(frame, record))
        suffix = lightning_suffix(frame)
        if suffix:
            arcs.append(stamp(frame, dict(segments=suffix)))
        data = frame['logical']
        for handle in worm_handles:
            needle, offset = struct.pack('<I', handle), frame['world']['entityOffset']
            while (offset := data.find(needle, offset)) >= 0:
                if offset + 5 < len(data) and data[offset + 4] in (10, 24, 26, 58):
                    try:
                        row = sparse_record(data, offset, build=NOV30)
                        if row['fields'].get('86') in (0, 1):
                            worm_states.append(stamp(frame, dict(
                                handle=handle, offset=offset, fields=row['fields'],
                                partial='error' in row)))
                    except DecodeError:
                        pass
                offset += 4
    groups = defaultdict(list)
    first = {}
    for row in native:
        discriminator = (row['component10Bytes'][1] if row['kind'] == 'projectile'
                         else row['component28Byte'])
        key = row['kind'], discriminator, row['radius'], tuple(row['ownerMobDescriptor'] or [])
        groups[key].append(row)
        entity = (row['epoch'], row['handle'])
        if entity not in first or row['tick'] < first[entity]['tick']:
            first[entity] = row
    summaries = []
    for (kind, discriminator, radius, owner), rows in sorted(groups.items()):
        samples = list({row['handle']: row for row in reversed(rows)}.values())[:3]
        summary = dict(kind=kind, nativeDiscriminator=discriminator,
                       radius=radius, ownerMobDescriptor=list(owner) or None,
                       observations=len(rows), distinctHandles=len({r['handle'] for r in rows}),
                       styleBytePairs=sorted({tuple(row['styleBytes']) for row in rows}),
                       samples=samples)
        if kind == 'projectile':
            summary['component10FlagValues'] = sorted({row['component10Bytes'][0] for row in rows})
        summaries.append(summary)
    return dict(recording=str(path.relative_to(ROOT)),
                eventsSha256=file_sha256(path / 'events.ndjson'),
                worldSnapshots=len(frames), nativeVisualGroups=summaries,
                firstSightByHandle=sorted(first.values(), key=lambda row: (row['epoch'], row['tick'], row['handle'])),
                lightningTerminalFrames=arcs,
                dandelion=dandelion_attachments(frames, first, mob_first),
                worm=dict(fullObservations=len(worms), handles=sorted(worm_handles),
                          mobFlagValues=sorted({row['flags'] for row in worms}),
                          styleBytePairs=sorted({tuple(row['styleBytes']) for row in worms}),
                          sparse86Observations=worm_states))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recordings', nargs='+', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    report = dict(schema='world.recorded-native-visual-audit/1', buildHash=BUILD_HASH,
                  method=[
                      'Sequential shared transport codec; only logical world snapshots are scanned.',
                      'Frozen full masks 0x0040026a and 0x0840006a have exact lengths and checked following boundaries.',
                      'Owner descriptors are joined only against supported boundary-checked mob full records.',
                      'Dandelion attachments require a known mob36 owner, native projectile bytes[0,1], and equal field84/85 links.',
                      'Dandelion detach samples require the same known handle, fields23/24/25, field84=0, and a checked following boundary.',
                      'Command73 is four f32le world coordinates in f2108 lines29797-30312.',
                      'Lightning matching is limited to complete tag1/cmd73 suffixes with a recognized final trailer.',
                      'No authentication, whole-packet body, or unknown component payload is retained.'
                  ], limitations=[
                      'First sight is affected by interest boundaries and transport ordering; it is not necessarily creation time.',
                      'Repeated full records are retained as observations, not counted as distinct creations.',
                      'Native discriminators are wire values; semantic names require owner, wiki and renderer evidence.',
                      'Sparse86 is reported as observed state, not asserted to be a burrow/render toggle.',
                      'This is not a complete entity/event replay or browser acceptance test.'
                  ], recordings=[audit(path.resolve()) for path in args.recordings])
    args.output.write_text(json.dumps(report, indent=2) + '\n')


if __name__ == '__main__':
    main()

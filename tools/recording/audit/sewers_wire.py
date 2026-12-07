#!/usr/bin/env python3
"""Bounded native-display evidence reader for the Sewers recording.

Reuses the frozen 2026-12-04 codec and known full layouts. Unknown commands
or sparse fields stop that record; no scanning of authentication payloads and
no guess at the length of an unknown command. See the accompanying evidence
report for the original-Wasm sources of the additional field types.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import bisect
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import struct
import sys

if __package__:
    from ..analyze import read_events
    from .support import dec04_frames as decoded_frames
    from ..entities import _following_header, full_record, read_tags, read_value, scan_records, sparse_record
    from ..protocol import DecodeError, Reader
    from ..versions import DEC04, get_version
else:
    sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
    from tools.recording.analyze import read_events
    from tools.recording.audit.support import dec04_frames as decoded_frames
    from tools.recording.entities import _following_header, full_record, read_tags, read_value, scan_records, sparse_record
    from tools.recording.protocol import DecodeError, Reader
    from tools.recording.versions import DEC04, get_version

ROOT = Path(__file__).resolve().parents[3]
# 2026-12-04 f1434, function-local branch bounds in agent-wire-world-fields.json.
# 6/36 are delta-indexed entity-handle arrays, not a counted byte blob.
EXTRA_TYPES = {
    6: 'handles', 7: 'B', 16: 'B', 17: 'varuint', 18: 'varuint',
    19: 'f', 20: 'f', 21: 'B', 23: 'varuint', 24: 'B',
    36: 'handles', 37: 'varuint', 38: 'varuint', 39: 'varuint',
    41: 'B', 45: 'B', 46: 'varuint', 48: 'B', 49: 'varuint',
    51: 'f', 52: 'rgb', 53: 'f', 54: 'effect_labels', 55: 'd',
    65: 'native_death_source', 66: 'varuint', 69: 'B', 87: 'I',
}
FIELD_TYPES = dict(DEC04.field_types) | EXTRA_TYPES


def indexed_values(reader, kind, maximum=20):
    values, index = {}, 0
    while True:
        delta = reader.varuint() ^ 1
        if not delta:
            return values
        index += delta
        if not 1 <= index <= maximum:
            raise DecodeError(f'array index {index} exceeds {maximum}')
        if kind == 'handles':
            values[str(index)] = reader.number('I')
        else:
            presence = reader.number('B')
            if presence & ~1:
                raise DecodeError('unknown optional label flag')
            values[str(index)] = effect_label(reader) if presence else None


def effect_label(reader):
    """f1967: variant, payload, format byte, zigzag signed integer."""
    variant = reader.varuint()
    if variant in (0, 1):
        payload = read_value(reader, 'descriptor')
    elif variant in (2, 3):
        payload = reader.varuint()
        if variant == 2:
            payload &= 255  # f1967 stores this discriminator with i32.store8.
    else:
        raise DecodeError(f'unknown effect-label variant {variant}')
    flags = reader.number('B')
    integer = reader.varuint()
    return {'variant': variant, 'value': payload, 'flags': flags,
            'number': (integer >> 1) ^ -(integer & 1)}


def native_death_source(reader):
    """f1963: name, mob descriptor, or u8-truncated special cause varuint."""
    variant = reader.varuint()
    if variant == 0:
        return {'variant': variant, 'name': reader.string()}
    if variant == 1:
        return {'variant': variant, 'descriptor': read_value(reader, 'descriptor')}
    if variant == 2:
        return {'variant': variant, 'value': reader.varuint() & 255}
    raise DecodeError(f'unknown native death-source variant {variant}')


def sparse_with_extra(data, offset, build=None):
    """Select frozen sparse fields; extra Dec04 fields never leak into other builds."""
    spec = get_version(build)
    if spec is not DEC04:
        return sparse_record(data, offset, build=spec)
    reader = Reader(data, offset)
    row = {'offset': offset, 'handle': reader.number('I'), 'fields': {}}
    row['header'] = reader.number('B')
    flags = row['header'] ^ DEC04.header_xor
    row['flags'] = flags
    if flags & DEC04.full_flag or flags & ~(2 | 8 | 64 | 128):
        raise DecodeError('not a known 2026-12-04 sparse header')
    if not flags & DEC04.skip_components_flag:
        if flags & DEC04.component_bitmask_flag:
            row['componentMask'] = reader.number('I') & 0x3fffffff
        else:
            row['components'] = read_tags(reader, 30)
    field = 0
    try:
        while (delta := reader.varuint() ^ 1):
            field += delta
            if field not in FIELD_TYPES:
                raise DecodeError(f'unknown sparse field {field}')
            kind = FIELD_TYPES[field]
            row['fields'][str(field)] = (
                indexed_values(reader, kind) if kind in ('handles', 'effect_labels')
                else native_death_source(reader) if kind == 'native_death_source'
                else read_value(reader, kind))
            if field in (17, 18):
                row['fields'][str(field)] &= 65535 if field == 17 else 255
    except DecodeError as error:
        row['error'] = str(error)
    row['endOffset'] = reader.offset
    return row


def stamp(frame, row):
    spec = get_version(frame.get('buildHash'))
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | {
        'buildHash': spec.build_hash,
        'epoch': frame['world']['epoch'], 'tick': frame['world']['tick']} | row


def world_commands(frame):
    """Read verified world-tail commands by frame build; stop at unknown boundaries."""
    spec = get_version(frame.get('buildHash'))
    names = spec.command_names('server-to-client')
    reader = Reader(frame['logical'], frame['world']['entityEndOffset'] +
                    spec.transport['snapshot_trailer_bytes'])
    result = []
    try:
        while (sequence := reader.varuint()):
            offset = reader.offset
            command = reader.varuint()
            name = names.get(command)
            row = {'offset': offset, 'command': command, 'commandName': name,
                   'commandSequence': sequence}
            if name == 'hit_flash':
                row.update(handle=reader.number('I'), amount=reader.number('B'))
            elif name == 'combat_number':
                row.update(handle=reader.number('I'), kind=reader.number('B'),
                           amount=reader.number('f'))
            elif name == 'lightning_arc':
                row.update(source=[reader.number('f'), reader.number('f')],
                           target=[reader.number('f'), reader.number('f')])
            elif name in ('warp_end', 'warp_start', 'passkey_failed'):
                pass
            elif name in ('settings', 'profile', 'passkey_challenge', 'passkey_unknown'):
                length = reader.varuint()
                reader.take(length)
                row['opaqueBytes'] = length
            elif spec is DEC04 and command in (5, 49):
                # Verified Dec04-only unnamed handle commands. Other builds
                # must not inherit these IDs through coincidental numbers.
                row['handle'] = reader.number('I')
            elif spec is DEC04 and command == 55:
                length = reader.varuint()
                reader.take(length)
                row['opaqueBytes'] = length
            else:
                row.update(stopped='unknown command length', opaqueTailOffset=reader.offset,
                           opaqueTailHex=frame['logical'][reader.offset:].hex())
                result.append(stamp(frame, row))
                break
            row['endOffset'] = reader.offset
            result.append(stamp(frame, row))
    except DecodeError as error:
        result.append(stamp(frame, {'error': str(error), 'offset': reader.offset}))
    return result


def sparse_for_handles(frame, handles):
    """Exact-handle lookup; retain only records with a complete tag terminator."""
    spec = get_version(frame.get('buildHash'))
    data = frame['logical'][:frame['world']['entityEndOffset']]
    for handle in handles:
        needle = struct.pack('<I', handle)
        offset = data.find(needle, frame['world']['entityOffset'])
        while offset >= 0:
            try:
                row = sparse_with_extra(data, offset, build=spec)
                if 'error' not in row and row['handle']:
                    _following_header(data, row['endOffset'], spec)
                    yield stamp(frame, row)
            except DecodeError:
                pass
            offset = data.find(needle, offset + 4)


def boundary_rows(frame, full_records):
    """Walk established boundaries; do not search arbitrary sparse headers.

    Known complete full layouts establish new anchors after unsupported full
    components. Non-overlapping spans prevent a header-like float or string
    inside one accepted record from becoming a second record. Geometry-only
    full candidates lack descriptor validation and can match position floats;
    read them only when the established boundary walk reaches their offset.
    """
    from tools.recording.audit.support import require_build
    require_build(frame, DEC04)
    data = frame['logical'][:frame['world']['entityEndOffset']]
    spans, full, diagnostics = [], {}, Counter()
    for row in sorted(full_records, key=lambda item: item['offset']):
        if row.get('componentMask') == DEC04.full_geometry_mask:
            diagnostics['geometryFullCandidatesDeferred'] += 1
            continue
        start, end = row['offset'], row['endOffset']
        if spans and start < spans[-1][1]:
            diagnostics['overlappingFullCandidatesRejected'] += 1
            continue
        try:
            _following_header(data, end, DEC04)
        except DecodeError:
            diagnostics['fullCandidatesWithoutFollowingBoundaryRejected'] += 1
            continue
        spans.append((start, end))
        full[start] = row
    starts = {frame['world']['entityOffset']} | {row['endOffset'] for row in full.values()}
    rows, visited = {}, set()
    for start in sorted(starts):
        offset = start
        while offset + 5 <= len(data) and offset not in visited:
            visited.add(offset)
            if offset in full:
                offset = full[offset]['endOffset']
                continue
            index = bisect.bisect_right(spans, (offset, len(data) + 1)) - 1
            if index >= 0 and offset < spans[index][1]:
                break
            if not struct.unpack_from('<I', data, offset)[0]:
                break
            try:
                if (data[offset + 4] ^ DEC04.header_xor) & DEC04.full_flag:
                    row = full_record(data, offset, DEC04)
                    end = row['endOffset']
                    index = bisect.bisect_left(spans, (offset, 0))
                    if index < len(spans) and spans[index][0] < end:
                        diagnostics['overlappingFullCandidatesRejected'] += 1
                        break
                    _following_header(data, end, DEC04)
                    row['boundary'] = 'established-with-following-header'
                    full[offset] = row
                    bisect.insort(spans, (offset, end))
                    offset = end
                    continue
                row = sparse_with_extra(data, offset, build=DEC04)
                if 'error' in row:
                    diagnostics[row['error']] += 1
                    break
                end = row['endOffset']
                index = bisect.bisect_left(spans, (offset, 0))
                if index < len(spans) and spans[index][0] < end:
                    diagnostics['overlappingSparseCandidatesRejected'] += 1
                    break
                _following_header(data, end, DEC04)
            except DecodeError:
                diagnostics['unsupportedOrInvalidBoundaryStopped'] += 1
                break
            row['boundary'] = 'established-with-following-header'
            rows[offset] = stamp(frame, row)
            bisect.insort(spans, (offset, end))
            offset = end
    return list(full.values()), list(rows.values()), diagnostics


def audit(frames):
    # This file's scope is display evidence. Mob/petal mechanics have separate
    # audits. A scan candidate is never promoted into a complete world replay.
    commands, full, flower_rows, view_rows, slot_rows = [], [], [], [], []
    diagnostics, owners = Counter(), set()
    for frame in frames:
        commands.extend(world_commands(frame))
        _, records = scan_records(frame['logical'], build=DEC04)
        records, sparse, stopped = boundary_rows(frame, records)
        diagnostics.update(stopped)
        for row in records:
            if 'petal' in row or 'mob' in row:
                full.append(stamp(frame, row))
            if row.get('petalOwner'):
                owners.add(row['petalOwner'])
        for row in sparse:
            fields = row['fields']
            if {'62', '63', '65', '67', '68', '85'} & fields.keys():
                view_rows.append(row)
            if {'1', '2', '3', '4', '5', '6', '7'} & fields.keys():
                slot_rows.append(row)
            if row['handle'] in owners or {'15', '20', '21', '22', '54'} & fields.keys():
                flower_rows.append(row)
    return {'schema': 'world.sewers-native-display-audit/2',
            'buildHash': DEC04.build_hash, 'worldSnapshots': len(frames),
            'commands': commands, 'entityFullCandidates': full,
            'flowerStateCandidates': flower_rows, 'viewStateCandidates': view_rows,
            'petalSlotCandidates': slot_rows, 'extractionDiagnostics': dict(diagnostics),
            'limitations': ['Known full schemas only; unsupported layouts remain unparsed.',
                            'Command parsing stops at each unknown-length command.',
                            'Connection/shard identity is retained; epoch/tick alone is not globally unique.',
                            'Flowers in owner links include other players; filter by view-follow evidence.']}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recording', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--connection', action='append', default=[],
                        help='Retain only this physical socket (repeatable); shard identity matters.')
    args = parser.parse_args()
    frames, diagnostics = [], []
    for frame in decoded_frames(read_events(args.recording)):
        if frame.get('error') or frame.get('warning'):
            diagnostics.append({k: frame[k] for k in ('sequence', 'connection', 'error', 'warning') if k in frame})
        if ('world' in frame and frame.get('buildHash') == DEC04.build_hash and
                (not args.connection or frame['connection'] in args.connection)):
            frames.append(frame)
    result = audit(frames)
    source = args.recording / 'events.ndjson' if args.recording.is_dir() else args.recording
    digest = hashlib.sha256()
    with source.open('rb') as input_file:
        for chunk in iter(lambda: input_file.read(1024 * 1024), b''):
            digest.update(chunk)
    result.update(eventsSha256=digest.hexdigest(), diagnostics=diagnostics)
    args.output.write_text(json.dumps(result, indent=2) + '\n')


if __name__ == '__main__':
    main()

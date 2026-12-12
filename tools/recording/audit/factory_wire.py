"""Export bounded, sanitized Factory observations using an explicit Wasm spec."""

import argparse
from bisect import bisect_right
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import struct
import sys

if __package__:
    from ..analyze import decoded_frames, read_events
    from ..entities import _following_header, full_record, sparse_record, walk_records
    from ..protocol import DecodeError
    from ..specification import load_recording_spec
else:
    sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
    from tools.recording.analyze import decoded_frames, read_events
    from tools.recording.entities import _following_header, full_record, sparse_record, walk_records
    from tools.recording.protocol import DecodeError
    from tools.recording.specification import load_recording_spec


SAFE_COMMANDS = frozenset((
    'input', 'ready', 'equip_from_inventory', 'unequip_to_inventory', 'swap_equipment',
    'assign_secondary', 'select_loadout', 'buy_talent', 'refund_talent', 'reset_talents',
    'continue_after_death', 'leave_run', 'world_loaded', 'select_map', 'lightning_arc',
    'hit_flash', 'warp_start', 'warp_end', 'pickup_notice', 'renderer_state',
))
PROVENANCE = ('sequence', 'connection', 'relativeMs', 'wallTimeMs', 'buildHash')
PRIVATE_FIELDS = frozenset((
    'name', 'name_metadata', 'death_source', 'squad_inviter', 'guild_inviter',
))
ROOT = Path(__file__).resolve().parents[3]


def valid_geometry(row, registries):
    for name in ('x', 'y', 'radius'):
        value = row.get(name)
        if value is not None and (not math.isfinite(value) or abs(value) >= 1e6):
            return False
    if row.get('radius', 1) <= 0:
        return False
    for name in ('mob', 'petal'):
        value = row.get(name)
        if value and value.get('type') and (
                value['type'] not in registries[name] or
                not 0 <= value.get('rarity', -1) < 10):
            return False
    return True


def sanitized(value):
    if isinstance(value, dict):
        return {key: sanitized(item) for key, item in value.items()
                if not key.endswith('Hex') and key not in PRIVATE_FIELDS and key != 'profile'}
    if isinstance(value, list):
        return [sanitized(item) for item in value]
    return value


def contains_text(value):
    if isinstance(value, str):
        return True
    if isinstance(value, dict):
        return any(contains_text(item) for item in value.values())
    if isinstance(value, list):
        return any(contains_text(item) for item in value)
    return False


def sanitized_entity(row):
    result = sanitized(row)
    for name in ('fields', 'namedFields'):
        if name in result:
            result[name] = {key: value for key, value in result[name].items()
                            if not contains_text(value)}
    return result


def observations(frame, spec, known, registries=None):
    """Recover only complete records with corroborated, nonoverlapping boundaries."""
    data = frame['logical'][:frame['world']['entityEndOffset']]
    start = frame['world']['entityOffset']
    rows, stops, discarded = {}, [], 0
    if registries is None:
        catalog = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
        registries = {name: {row['id'] for row in catalog[name + 's']}
                      for name in ('mob', 'petal')}
    for row in walk_records(frame['logical'], build=spec):
        if 'error' in row:
            stops.append(row)
        else:
            rows[row['offset']] = row
    full_headers = {
        spec.header_xor ^ (spec.full_flag | arriving | bitmask | extended)
        for arriving in (0, spec.arriving_flag)
        for bitmask in (0, spec.component_bitmask_flag)
        for extended in (0, spec.extended_header_flag)
    }
    spans = sorted((row['offset'], row['endOffset']) for row in rows.values())
    starts = [left for left, _ in spans]
    for offset in range(start, len(data) - 8):
        if offset in rows or data[offset + 4] not in full_headers:
            continue
        previous = bisect_right(starts, offset) - 1
        if previous >= 0 and spans[previous][1] > offset:
            continue
        try:
            row = full_record(data, offset, spec)
            if 'endOffset' in row:
                following = bisect_right(starts, offset)
                if following < len(spans) and spans[following][0] < row['endOffset']:
                    continue
                if not valid_geometry(row, registries):
                    discarded += 1
                    continue
                _following_header(data, row['endOffset'], spec)
                row['boundary'] = 'validated-full-candidate'
                rows[offset] = row
                starts.insert(following, offset)
                spans.insert(following, (offset, row['endOffset']))
        except DecodeError:
            pass
    for row in rows.values():
        known.add(row['handle'])
        for name in ('parent', 'petal_owner', 'attached_source', 'segment_leader', 'view_follow'):
            value = row.get('namedFields', {}).get(name, row.get(name))
            if isinstance(value, int) and value:
                known.add(value)
    spans = sorted((row['offset'], row['endOffset']) for row in rows.values())
    starts = [left for left, _ in spans]
    sparse_headers = {
        spec.header_xor ^ (arriving | skip | bitmask | extended)
        for arriving in (0, spec.arriving_flag)
        for skip in (0, spec.skip_components_flag)
        for bitmask in (0, spec.component_bitmask_flag)
        for extended in (0, spec.extended_header_flag)
    }
    for offset in range(start, len(data) - 5):
        previous = bisect_right(starts, offset) - 1
        if previous >= 0 and spans[previous][1] > offset:
            continue
        if data[offset + 4] not in sparse_headers:
            continue
        handle = spec.decode_u32(struct.unpack_from('<I', data, offset)[0])
        if handle not in known:
            continue
        try:
            row = sparse_record(data, offset, build=spec)
            if 'error' in row:
                continue
            _following_header(data, row['endOffset'], spec)
            following = bisect_right(starts, offset)
            if following < len(spans) and spans[following][0] < row['endOffset']:
                continue
            row.update(boundary='known-handle-candidate', followingBoundaryChecked=True)
            rows[offset] = row
        except DecodeError:
            pass
    result, end = [], start
    for row in sorted(rows.values(), key=lambda item: item['offset']):
        if row['offset'] < end:
            continue
        result.append(row)
        end = row['endOffset']
    return result, stops, discarded


def export(recording, spec_path, prefix):
    spec = load_recording_spec(spec_path)
    frame_path = Path(str(prefix) + '-frames.ndjson')
    entity_path = Path(str(prefix) + '-entities.ndjson')
    summary_path = Path(str(prefix) + '-wire.json')
    diagnostics, known, seen_ticks = Counter(), {}, set()
    mob_types, petal_types = Counter(), Counter()
    stops = Counter()
    catalog = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
    registries = {name: {row['id'] for row in catalog[name + 's']}
                  for name in ('mob', 'petal')}
    with frame_path.open('w') as frame_output, entity_path.open('w') as entity_output:
        for frame in decoded_frames(read_events(recording), build=spec):
            diagnostics['frames'] += 1
            if frame.get('error') or frame.get('warning'):
                diagnostics['frameErrors'] += 1
            stamp = {name: frame[name] for name in PROVENANCE if name in frame}
            out = stamp | {name: frame[name] for name in (
                'direction', 'opcodeName', 'error', 'warning', 'recordedProtocolIdentifier',
                'recordedBuildHash') if name in frame}
            if 'world' in frame:
                out['world'] = frame['world']
                world = frame['world']
                group = frame['connection'].rsplit('.', 1)[0] + (
                    ':garden' if int(frame['connection'].rsplit('.', 1)[1]) < 38 else ':factory')
                identity = group, world['epoch'], world['tick']
                if identity in seen_ticks:
                    diagnostics['duplicateWorldTicks'] += 1
                seen_ticks.add(identity)
                key = group, world['epoch']
                rows, errors, discarded = observations(
                    frame, spec, known.setdefault(key, set()), registries)
                diagnostics['discardedFullCandidates'] += discarded
                diagnostics['worldFrames'] += 1
                diagnostics['entityRows'] += len(rows)
                for error in errors:
                    stops[error['error']] += 1
                for row in rows:
                    observed = stamp | {
                        'group': group, 'epoch': world['epoch'], 'tick': world['tick'],
                    } | sanitized_entity(row)
                    entity_output.write(json.dumps(observed, separators=(',', ':')) + '\n')
                    for name, counts in (('mob', mob_types), ('petal', petal_types)):
                        descriptor = row.get(name)
                        if descriptor:
                            counts[f"{descriptor['type']}:{descriptor.get('rarity')}"] += 1
            for key in ('reliable', 'worldCommands'):
                if key in frame:
                    commands = frame[key]
                    out[key] = {
                        'complete': commands.get('complete', False),
                        'epoch': commands.get('epoch'),
                        'records': [sanitized(row) for row in commands.get('records', ())
                                    if row.get('commandName') in SAFE_COMMANDS],
                    }
                    diagnostics[f'{key}Incomplete'] += not commands.get('complete', False)
            frame_output.write(json.dumps(sanitized(out), separators=(',', ':')) + '\n')
    source = recording / 'events.ndjson' if recording.is_dir() else recording
    with source.open('rb') as stream:
        digest = hashlib.file_digest(stream, 'sha256').hexdigest()
    summary = dict(
        recording=str(recording), eventsSha256=digest, buildHash=spec.build_hash,
        diagnostics=dict(diagnostics), entityStops=dict(stops),
        fullMobDescriptors=dict(mob_types), fullPetalDescriptors=dict(petal_types),
        limitations=[
            'Known-handle recovery is a bounded candidate search, not a complete replay.',
            'Independent world groups and epochs remain separate; socket duplicates retain provenance.',
            'Unknown full layouts stop walking; later candidates require a complete known layout and following header.',
            'No authentication frames, profile payloads, raw bytes, names, or combat-number values are exported.',
        ],
    )
    summary_path.write_text(json.dumps(summary, indent=2) + '\n')
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recording', type=Path)
    parser.add_argument('--spec', type=Path, required=True)
    parser.add_argument('--prefix', type=Path, default=Path('/tmp/factory'))
    args = parser.parse_args()
    print(json.dumps(export(args.recording, args.spec, args.prefix), indent=2))


if __name__ == '__main__':
    main()

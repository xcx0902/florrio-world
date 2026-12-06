#!/usr/bin/env python3
"""Audit same-packet mob geometry, source links and Fly radii in two recordings.

Original events are the default input. --cache accepts only a trusted local
decoded-frame pickle for performance; it is not a portable evidence format.
Known full schemas establish boundaries. Additional scalar sparse candidates
for established mob handles retain their weaker provenance. Attributes are
merged in shard tick order; deletes remove an observer,
and the last observer leaving clears the state. A measured pair requires both
entities' position fields in the same world packet; no cross-packet carried
coordinate is presented as a simultaneous sample.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
import argparse
import bisect
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import pickle
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import full_record, scan_records, _following_header
from tools.recording.audit.sewers_wire import boundary_rows, sparse_with_extra, stamp
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04

SOCKETS = {
    'Sewers': {f'page:28257.{suffix}' for suffix in range(38, 43)},
    'Sewers-Battery': {f'page:68090.{suffix}' for suffix in (58, 59, 61, 62, 63)},
}
NAMES = {21: 'Spider', 42: 'Fly', 52: 'Roach', 53: 'Moth', 80: 'Silverfish', 81: 'Garbage'}
FIELDS = {'8': 'radius', '11': 'health', '27': 'layer', '28': 'renderFlags',
          '29': 'x', '31': 'y', '32': 'angle', '43': 'source', '44': 'attachedSource',
          '57': 'mob'}
SCALAR_FIELDS = {str(field) for field in (8, 11, 12, 13, 27, 28, 29, 30, 31, 32,
                                         35, 43, 44, 50, 57)}
SPARSE_HEADERS = {DEC04.header_xor ^ (arriving | skip | mask | extended)
                  for arriving in (0, 2) for skip in (0, 8)
                  for mask in (0, 64) for extended in (0, 128)}


def recover_scalar_rows(frame, accepted, known, diagnostics):
    """Independent known-handle candidates after an unsupported record.

    These are not promoted to walked boundaries: their provenance explicitly
    retains the weaker start. Both end boundaries, full schema-derived handles,
    scalar mob-only fields and non-overlap are checked before they affect state.
    """
    data = frame['logical'][:frame['world']['entityEndOffset']]
    spans = sorted((row['offset'], row['endOffset']) for row in accepted)
    recovered = []
    for offset in range(frame['world']['entityOffset'], len(data) - 5):
        if data[offset + 4] not in SPARSE_HEADERS:
            continue
        index = bisect.bisect_right(spans, (offset, len(data) + 1)) - 1
        if index >= 0 and offset < spans[index][1]:
            continue
        handle = struct.unpack_from('<I', data, offset)[0]
        if handle not in known:
            continue
        try:
            row = sparse_with_extra(data, offset, build=DEC04)
            fields, end = row['fields'], row['endOffset']
            if row.get('error') or not fields or not fields.keys() <= SCALAR_FIELDS:
                continue
            _following_header(data, end, DEC04)
            index = bisect.bisect_left(spans, (offset, 0))
            if index < len(spans) and spans[index][0] < end:
                continue
            for field in ('8', '29', '31'):
                if field in fields and not math.isfinite(fields[field]):
                    raise DecodeError('non-finite scalar')
            if '8' in fields and not 0 < fields['8'] < 1e6:
                continue
        except DecodeError:
            continue
        row['boundary'] = 'known-full-handle-scalar-candidate-with-following-boundary'
        recovered.append(row)
        bisect.insort(spans, (offset, end))
    diagnostics['recoveredKnownHandleScalarRows'] += len(recovered)
    return recovered


def live(value):
    return value['health'] > 0 and not value['renderFlags'] & 1


def envelope(value):
    return {key: value[key] for key in ('handle', 'mob', 'radius', 'x', 'y', 'health',
            'renderFlags', 'layer', 'source', 'attachedSource', 'record', 'sourceRecord',
            'healthRecord', 'flagsRecord')
            if key in value}


def relation(a, b, source_kinds):
    ta, tb = a['mob']['type'], b['mob']['type']
    if (ta == 42 and tb == 81 and a.get('source') == b['handle'] or
            tb == 42 and ta == 81 and b.get('source') == a['handle']):
        return 'Fly-own-Garbage'
    if ta == tb == 42:
        return ('Fly-siblings' if source_kinds.get(a.get('source')) == 81 and
                a.get('source') == b.get('source')
                else 'Fly-different-source')
    return '-'.join(NAMES.get(kind, str(kind)) for kind in sorted((ta, tb)))


def quantiles(values):
    values = sorted(values)
    if not values:
        return {}
    return {name: values[round((len(values) - 1) * fraction)]
            for name, fraction in (('min', 0), ('p10', .1), ('median', .5), ('p90', .9), ('max', 1))}


def verify_raw_witnesses(result, recording):
    """Re-decode cited offsets directly from original events, without scanning.

    This checks explicit bytes and provenance, not completeness of inherited
    state. A missing unparsed HP update remains a limitation of the audit.
    """
    checks = defaultdict(dict)

    def visit(value):
        if isinstance(value, list):
            for item in value:
                visit(item)
        elif isinstance(value, dict):
            if 'handle' in value and 'record' in value:
                for role, names in (('record', ('x', 'y', 'radius')),
                                    ('sourceRecord', ('source',)),
                                    ('healthRecord', ('health',)),
                                    ('flagsRecord', ('renderFlags',))):
                    if role not in value:
                        continue
                    ref = value[role]
                    key = ref['sequence'], ref['offset']
                    entry = checks[key[0]].setdefault(key[1], {
                        'ref': ref, 'handle': value['handle'], 'roles': {}})
                    entry['roles'][role] = {name: value[name] for name in names if name in value}
            else:
                for item in value.values():
                    visit(item)

    visit(result['longestConsecutiveRuns'])
    visit(result['deadGarbageSamePositionFlyExamples'])
    counts = Counter()
    for frame in decoded_frames(read_events(recording), build=DEC04):
        expected = checks.pop(frame['sequence'], None)
        if expected is None:
            continue
        if 'world' not in frame:
            raise ValueError('cited witness is not a world frame')
        counts['worldFrames'] += 1
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for offset, check in expected.items():
            ref = check['ref']
            for key in ('connection', 'relativeMs'):
                if frame[key] != ref[key]:
                    raise ValueError(f'witness {key} mismatch: {ref}')
            for key in ('epoch', 'tick'):
                if frame['world'][key] != ref[key]:
                    raise ValueError(f'witness {key} mismatch: {ref}')
            is_full = bool((data[offset + 4] ^ DEC04.header_xor) & DEC04.full_flag)
            row = full_record(data, offset, DEC04) if is_full else sparse_with_extra(data, offset, build=DEC04)
            if row.get('error') or row['handle'] != check['handle'] or row['endOffset'] != ref['endOffset']:
                raise ValueError(f'witness layout mismatch: {ref}')
            _following_header(data, row['endOffset'], DEC04)
            if is_full:
                fields = {name: row[name] for name in ('x', 'y', 'radius') if name in row}
                fields.update(source=row.get('petalOwner', 0),
                              health=row.get('healthBytes', [0])[0],
                              renderFlags=row.get('styleBytes', [0, 0])[1])
            else:
                fields = {name: row['fields'][field] for field, name in FIELDS.items()
                          if field in row['fields']}
            for role, values in check['roles'].items():
                if role != 'record' and not values.keys() <= fields.keys():
                    raise ValueError(f'witness lacks explicit {role}: {ref}')
                for name, value in values.items():
                    if name not in fields:
                        continue  # An unchanged coordinate is not explicit evidence.
                    if fields[name] != value:
                        raise ValueError(f'witness {name} mismatch: {ref}')
                    counts['explicitFields'] += 1
            counts['fullRecords' if is_full else 'sparseRecords'] += 1
    if checks:
        raise ValueError('cited witness sequences missing from raw events')
    return dict(counts)


def audit(frames, recording):
    frames = sorted((frame for frame in frames if 'world' in frame and
                     frame['connection'] in SOCKETS[recording]),
                    key=lambda frame: (frame['world']['epoch'], frame['world']['tick'], frame['sequence']))
    states, observers, source_kinds = defaultdict(dict), defaultdict(set), defaultdict(dict)
    diagnostics, census, ratios = Counter(), {}, defaultdict(list)
    runs, longest, counters, dead_births = {}, {}, defaultdict(Counter), []
    source_links = {}
    seen_ticks = set()

    def record_run(label, a, b, frame, distance, ratio):
        key = label, frame['world']['epoch'], *sorted((a['handle'], b['handle']))
        tick = frame['world']['tick']
        previous = runs.get(key)
        sample = {'tick': tick, 'distance': distance, 'radiusSum': a['radius'] + b['radius'],
                  'ratio': ratio, 'a': envelope(a), 'b': envelope(b)}
        if previous and previous['lastTick'] == tick:
            return  # A duplicate observer is not another consecutive tick.
        if not previous or previous['lastTick'] + 1 != tick:
            previous = {'firstTick': tick, 'lastTick': tick, 'ticks': 0, 'samples': []}
            runs[key] = previous
        previous['lastTick'] = tick
        previous['ticks'] += 1
        if len(previous['samples']) < 6:
            previous['samples'].append(sample)
        previous['lastSample'] = sample
        if 'minimumRatioSample' not in previous or ratio < previous['minimumRatioSample']['ratio']:
            previous['minimumRatioSample'] = sample
        if label not in longest or previous['ticks'] > longest[label]['ticks']:
            longest[label] = json.loads(json.dumps(previous))

    for frame in frames:
        world, connection = frame['world'], frame['connection']
        epoch, tick = world['epoch'], world['tick']
        seen_ticks.add((epoch, tick))
        state = states[epoch]
        for handle in world['deleted']:
            watchers = observers[epoch, handle]
            watchers.discard(connection)
            if not watchers and state.pop(handle, None) is not None:
                diagnostics['lastObserverDeletesApplied'] += 1
        data = frame['logical'][:world['entityEndOffset']]
        candidates = scan_records(data, build=DEC04)[1]
        full, sparse, errors = boundary_rows(frame, candidates)
        diagnostics.update(errors)
        diagnostics['fullRows'] += len(full)
        diagnostics['sparseRows'] += len(sparse)
        known = {handle for handle, value in state.items() if value.get('mob')} | {
            row['handle'] for row in full if row.get('mob')}
        sparse += recover_scalar_rows(frame, full + sparse, known, diagnostics)
        if any(key.startswith('unknown ') for key in errors):
            starts = {world['entityOffset']} | {row['endOffset'] for row in full + sparse}
            parsed = {row['offset'] for row in full + sparse}
            for start in starts - parsed:
                if start + 5 > len(data):
                    continue
                try:
                    unknown = sparse_with_extra(data, start, build=DEC04)
                except DecodeError:
                    continue
                if unknown.get('error') and state.pop(unknown['handle'], None) is not None:
                    diagnostics['unknownSparseEntityStateInvalidated'] += 1
        updated = {}
        for row in sorted(full + sparse, key=lambda value: value['offset']):
            handle = row['handle']
            ref = {key: value for key, value in stamp(frame, row).items()
                   if key in ('sequence', 'connection', 'relativeMs', 'epoch', 'tick', 'offset', 'endOffset', 'boundary')}
            if 'fields' not in row:
                # The full snapshot is authoritative at this shard tick.
                value = {key: row[key] for key in ('handle', 'x', 'y', 'angle', 'radius', 'parent',
                         'mob', 'attachedSource') if key in row}
                value.update(health=row.get('healthBytes', [0])[0],
                    layer=row.get('styleBytes', [0, 0])[0],
                    renderFlags=row.get('styleBytes', [0, 0])[1],
                    source=row.get('petalOwner', 0))
                value['sourceRecord'] = ref
                value['healthRecord'] = value['flagsRecord'] = ref
                state[handle] = value
                position_updated = True
                if 'mob' in value and value['mob']['type'] in NAMES:
                    source_kinds[epoch][handle] = value['mob']['type']
                    key = epoch, value['mob']['type'], value['mob']['rarity']
                    entry = census.setdefault(key, {'handles': set(), 'radii': Counter(), 'layers': Counter()})
                    entry['handles'].add(handle)
                    entry['radii'][value['radius']] += 1
                    entry['layers'][value['layer']] += 1
                    if value['mob']['type'] == 42:
                        source_links.setdefault((epoch, handle), envelope(value) | {'record': ref})
            else:
                fields = row['fields']
                if handle not in state:
                    diagnostics['sparseWithoutShardFullIgnored'] += 1
                    continue
                value = state[handle]
                value.update({name: fields[field] for field, name in FIELDS.items() if field in fields})
                if '43' in fields:
                    value['sourceRecord'] = ref
                if '11' in fields:
                    value['healthRecord'] = ref
                if '28' in fields:
                    value['flagsRecord'] = ref
                position_updated = '29' in fields or '31' in fields
            observers[epoch, handle].add(connection)
            if 'mob' not in value or value.get('parent') != 32779:
                continue
            if not {'health', 'renderFlags', 'x', 'y', 'radius'} <= value.keys():
                continue
            if position_updated:
                value['record'] = ref
                updated[handle] = value.copy()
        for handle in updated:
            updated[handle] = state[handle].copy()
        diagnostics['samePacketPositionRows'] += len(updated)
        active = [value for value in updated.values() if live(value) and
                  not value.get('attachedSource') and value['mob']['type'] in NAMES]
        # Near pairs only; large enough cells for the largest observed Sewers body.
        width = max([1] + [2.2 * value['radius'] for value in active])
        cells = defaultdict(list)
        for a in active:
            cell = math.floor(a['x'] / width), math.floor(a['y'] / width)
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    for b in cells[cell[0] + dx, cell[1] + dy]:
                        distance = math.hypot(a['x'] - b['x'], a['y'] - b['y'])
                        reach = a['radius'] + b['radius']
                        if distance > 1.1 * reach:
                            continue
                        label, ratio = relation(a, b, source_kinds[epoch]), distance / reach
                        ratios[label].append(ratio)
                        counters[label]['nearSamples'] += 1
                        counters[label]['tangentWithin0.01'] += abs(distance - reach) < .01
                        counters[label]['ratioBelow0.9'] += ratio < .9
                        counters[label]['ratioBelow0.5'] += ratio < .5
                        counters[label]['ratioBelow0.1'] += ratio < .1
                        if abs(distance - reach) < .01:
                            record_run(label + ':tangent', a, b, frame, distance, ratio)
                        if ratio < .5:
                            record_run(label + ':deep-overlap', a, b, frame, distance, ratio)
            cells[cell].append(a)
        # Death animations are outside the physical-contact census.
        if len(dead_births) < 8:
            for fly in updated.values():
                parent = updated.get(fly.get('source'))
                if (fly.get('mob', {}).get('type') == 42 and live(fly) and parent and
                        parent.get('mob', {}).get('type') == 81 and not live(parent) and
                        math.hypot(fly['x'] - parent['x'], fly['y'] - parent['y']) < .01):
                    dead_births.append({'tick': tick, 'fly': envelope(fly), 'garbage': envelope(parent)})
        if len(runs) > 10000:
            runs = {key: value for key, value in runs.items() if value['lastTick'] >= tick - 1}

    return {'recording': recording, 'connections': sorted(SOCKETS[recording]),
        'scope': {'worldFrames': len(frames), 'worldTicks': len(seen_ticks),
                  'tickMin': min(tick for _, tick in seen_ticks),
                  'tickMax': max(tick for _, tick in seen_ticks)},
        'selection': 'Both position records in the same packet; alive HP/flags; unattached; distance <= 1.1 radius sum',
        'diagnostics': dict(diagnostics),
        'census': [{'epoch': key[0], 'mob': NAMES[key[1]], 'type': key[1], 'rarity': key[2],
                    'handles': len(value['handles']),
                    'radiusFullRows': [{'radius': r, 'rows': n} for r, n in sorted(value['radii'].items())],
                    'layers': dict(value['layers'])} for key, value in sorted(census.items())],
        'nearPairStatistics': {key: dict(counters[key]) | {'ratio': quantiles(values)}
                               for key, values in sorted(ratios.items())},
        'longestConsecutiveRuns': dict(sorted(longest.items())),
        'sourceLinkCount': len(source_links), 'deadGarbageSamePositionFlyExamples': dead_births}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', choices=list(SOCKETS), action='append')
    parser.add_argument('--cache', action='append', default=[], metavar='NAME=PATH',
                        help='Trusted local decoded-frame pickle; names Sewers / Sewers-Battery')
    parser.add_argument('--out', type=Path,
                        default=ROOT / 'docs/recording/evidence/sewers-overlap.json')
    parser.add_argument('--verify-raw', action='store_true',
                        help='Independently decode every cited witness offset from original events')
    args = parser.parse_args()
    caches = dict(item.split('=', 1) for item in args.cache)
    results = []
    for name in args.recording or SOCKETS:
        recording = ROOT / 'data/local/recording' / name
        if name in caches:
            with open(caches[name], 'rb') as stream:
                frames = pickle.load(stream)
        else:
            frames = decoded_frames(read_events(recording), build=DEC04)
        result = audit(frames, name)
        digest = hashlib.sha256()
        with (recording / 'events.ndjson').open('rb') as source:
            for chunk in iter(lambda: source.read(1024 * 1024), b''):
                digest.update(chunk)
        result['eventsSha256'] = digest.hexdigest()
        if args.verify_raw:
            result['rawWitnessValidation'] = verify_raw_witnesses(result, recording)
        results.append(result)
    evidence = {'schema': 'world.sewers-overlap/1', 'build': DEC04.build_hash,
        'nativeRenderEvidence': 'docs/recording/evidence/sewers-fly-native-render.json',
        'limits': ['Near-pair statistics are conditional, not a complete contact-event census.',
          'Unknown schemas stop boundary walking; independently verified full layouts may resume it.',
          'Scalar mob rows after unsupported records are recovered only for full-established handles, with validated following boundaries and non-overlap; their weaker start is marked.',
          'Source is native field43, not player AccountId; attachedSource field44 uses local coordinates.',
          'Shard attributes merge in server tick order; deletes remove only that observer until the last leaves.',
          'Shared native root32795 is not a Garbage parent and does not establish Fly siblings.',
          'Unknown sparse entity state is invalidated until a verified full re-entry; unobserved coordinates are excluded.',
          'Several-tick contact platforms support radii; a single overlap cannot establish a collision filter.'],
        'recordings': results}
    args.out.write_text(json.dumps(evidence, ensure_ascii=False, indent=2) + '\n')
    print(json.dumps({'output': str(args.out), 'recordings': [dict(recording=value['recording'],
                      **value['scope']) for value in results]}, ensure_ascii=False))


if __name__ == '__main__':
    main()

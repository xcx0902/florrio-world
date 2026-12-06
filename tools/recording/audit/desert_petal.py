#!/usr/bin/env python3
"""Sanitized Desert equipment, petal and sequential Stick evidence.

Only established full/sparse layouts are accepted. The narrow additional full
layout is justified by f1434's extended effect component and rejects every
optional nested value/label instead of assuming an unknown suffix is empty.
No account names, tokens, URLs, transport bytes or codec states are exported.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import pickle
import statistics
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import _following_header, read_value, scan_records
from tools.recording.protocol import DecodeError, Reader
from tools.recording.audit.sewers_wire import boundary_rows, stamp
from tools.recording.versions import DEC04, BUILD_2026_12_04

HERO = 37791491
CLOCK = 32776
EPOCH = 1


def digest(path):
    result = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            result.update(block)
    return result.hexdigest()


def extended_sandstorm_full(data, offset):
    """f1434 full mask0x556a, extended effect with all optionals absent.

    f1434 lines13229..13618: u16 effect flags; f32; one bit-packed optional
    f1432 value; aligned f32; sixteen bit-packed optional f1967 labels. The
    absent nested value occupies one byte before the aligned f32, and sixteen
    absent labels occupy two bytes. Nonempty optionals remain unsupported.
    """
    reader = Reader(data, offset)
    handle, header = reader.number('I'), reader.number('B')
    flags = header ^ DEC04.header_xor
    if not handle or flags != (1 | 2 | 64 | 128) or reader.number('I') != 0x556a:
        raise DecodeError('not the narrow extended Sandstorm full layout')
    row = dict(offset=offset, handle=handle, header=header, flags=flags,
               componentMask=0x556a, boundary='scan-candidate')
    row['radiusByte'] = reader.number('B')
    row['radiusOffset'] = reader.offset
    row['radius'] = reader.number('f')
    row['healthBytes'] = list(reader.take(3))
    row['styleBytes'] = list(reader.take(2))
    row['x'], row['parent'], row['y'], row['angle'] = (
        reader.number(fmt) for fmt in ('f', 'I', 'f', 'H'))
    row['mobState'] = reader.number('B')
    row['petalOwner'], row['attachedSource'] = reader.number('I'), reader.number('I')
    row['effectFlags'] = reader.number('H')
    first = reader.number('f')
    if reader.number('B') != 0:
        raise DecodeError('extended effect nested value is present or noncanonical')
    second = reader.number('f')
    if reader.number('H') != 0:
        raise DecodeError('extended effect label is present')
    row['extendedEffect'] = dict(scalar1=first, nestedPresent=False,
                                 scalar2=second, labelPresenceMask=0)
    row['mob'] = read_value(reader, 'descriptor')
    row['mob']['flags'] = reader.number('B')
    if row['mob']['type'] != 25 or row['mob']['rarity'] >= 10 or row['mob']['flags'] != 1:
        raise DecodeError('not an allied Sandstorm descriptor')
    if not (0 < row['radius'] < 1e6 and all(math.isfinite(row[key])
            for key in ('radius', 'x', 'y')) and math.isfinite(first) and math.isfinite(second)):
        raise DecodeError('invalid extended full geometry/effect')
    row['endOffset'] = row['prefixEndOffset'] = reader.offset
    row['following'] = _following_header(data, reader.offset, DEC04)
    row['followingBoundaryChecked'] = True
    return row


def extended_candidates(data, diagnostics):
    marker = bytes.fromhex('876a550000')
    offset = data.find(marker)
    while offset >= 0:
        if offset >= 4:
            try:
                yield extended_sandstorm_full(data, offset - 4)
            except (DecodeError, IndexError, ValueError) as error:
                diagnostics[str(error)] += 1
        offset = data.find(marker, offset + len(marker))


def safe_ref(row):
    return {key: row[key] for key in ('sequence', 'connection', 'relativeMs',
            'epoch', 'tick', 'offset', 'endOffset', 'handle') if key in row}


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(samples=0)
    return dict(samples=len(values), minimum=values[0], median=statistics.median(values),
                maximum=values[-1])


def exports():
    result = {}
    for line in (ROOT / 'reference/2026-12-04/exports/petals.jsonl').read_text().splitlines():
        item = json.loads(line)
        inherited = {}
        for rarity, changes in enumerate(item['rarities']):
            inherited.update(changes)
            result[item['id'], rarity] = dict(sid=item['sid'], **inherited)
    return result


def audit(frames, recording):
    physical, summon_fulls, summon_sparse = [], [], []
    equipment_rows, talent_rows, follow_rows, hero_states = [], [], [], []
    deleted = defaultdict(list)
    clocks, diagnostics, extra_diagnostics = {}, Counter(), Counter()
    frame_count = 0
    for frame in frames:
        if 'world' not in frame or frame['world']['epoch'] != EPOCH:
            continue
        frame_count += 1
        data = frame['logical'][:frame['world']['entityEndOffset']]
        full = scan_records(data, build=BUILD_2026_12_04)[1]
        extra = list(extended_candidates(data, extra_diagnostics))
        full, sparse, stopped = boundary_rows(frame, full + extra)
        diagnostics.update(stopped)
        for row in full:
            if row.get('petalOwner') != HERO:
                continue
            if 'petal' in row:
                physical.append(stamp(frame, row))
            if row.get('mob', {}).get('type') == 25:
                stamped = stamp(frame, row)
                stamped['recordHex'] = data[row['offset']:row['endOffset']].hex()
                summon_fulls.append(stamped)
        for row in sparse:
            fields = row['fields']
            if row['handle'] == CLOCK and '85' in fields:
                clocks[row['tick']] = fields['85']
            if fields.get('67') == HERO:
                follow_rows.append(safe_ref(row) | dict(follow=HERO))
            if row['handle'] == HERO:
                if '22' in fields:
                    equipment_rows.append(safe_ref(row) | dict(equipment=fields['22']))
                if '25' in fields:
                    talent_rows.append(safe_ref(row) | dict(bits=fields['25']))
                if '50' in fields:
                    hero_states.append(safe_ref(row) | dict(flags=fields['50']))
            # Only these extended full layouts carry allied Sandstorms in this
            # audit. Filter by their complete known set after the first pass.
            if {'11', '28', '29', '31', '32'} & fields.keys():
                summon_sparse.append(row)
        for handle in frame['world']['deleted']:
            deleted[handle].append(dict(sequence=frame['sequence'],
                connection=frame['connection'], tick=frame['world']['tick'],
                relativeMs=frame['relativeMs']))

    equipment, changes, active_pairs, reserve_pairs = {}, [], set(), set()
    for row in sorted(equipment_rows, key=lambda row: (row['tick'], row['sequence'])):
        delta = {slot: item for slot, item in row['equipment'].items()
                 if equipment.get(slot) != item}
        equipment.update(row['equipment'])
        for slot, item in equipment.items():
            if item['type']:
                (active_pairs if int(slot) <= 10 else reserve_pairs).add((item['type'], item['rarity']))
        if delta:
            changes.append(safe_ref(row) | dict(changes=delta,
                active={key: value for key, value in equipment.items() if int(key) <= 10}))

    talent_changes, seen_talents = [], set()
    for row in sorted(talent_rows, key=lambda row: (row['tick'], row['sequence'])):
        if row['bits'] in seen_talents:
            continue
        seen_talents.add(row['bits'])
        bits = bytes.fromhex(row['bits'])
        talent_changes.append(row | dict(ids=[i for i in range(len(bits) * 8)
                                              if bits[i // 8] & (1 << (i % 8))]))

    counts, physical_pairs, first_physical = defaultdict(set), set(), {}
    last_physical, radii = {}, defaultdict(Counter)
    for row in sorted(physical, key=lambda row: (row['tick'], row['sequence'])):
        pair = row['petal']['type'], row['petal']['rarity']
        counts[pair].add(row['handle'])
        physical_pairs.add(pair)
        first_physical.setdefault(pair, row)
        last_physical[pair] = row
        radii[pair][str(row['radius'])] += 1
    used = active_pairs | physical_pairs
    original = exports()
    petals = []
    for pair in sorted(used):
        exported = original[pair]
        row = dict(type=pair[0], rarity=pair[1], sid=exported['sid'],
                   physicalHandles=len(counts[pair]), fullObservationRadii=dict(radii[pair]),
                   confirmedActiveEquipment=pair in active_pairs,
                   inheritedClientExport={key: exported[key] for key in
                       ('tooltip', 'numCopies', 'reloadTime', 'activationTime') if key in exported})
        if pair in first_physical:
            row.update(firstFull=safe_ref(first_physical[pair]), lastFull=safe_ref(last_physical[pair]))
        petals.append(row)

    by_handle = defaultdict(list)
    for row in summon_fulls:
        by_handle[row['handle']].append(row)
    tracks = defaultdict(list)
    for row in summon_sparse:
        if row['handle'] in by_handle:
            tracks[row['handle']].append(row)
    births, lives, expiry_examples = [], [], []
    for handle, rows in by_handle.items():
        first = min(rows, key=lambda row: (row['tick'], row['sequence']))
        if first['tick'] not in clocks:
            continue
        birth_ms = clocks[first['tick']]
        births.append(safe_ref(first) | dict(serverTimeMs=birth_ms))
        hp = sorted((row for row in tracks[handle] if '11' in row['fields']),
                    key=lambda row: (row['tick'], row['sequence']))
        zero = next((row for row in hp if row['fields']['11'] == 0), None)
        life = dict(handle=handle, firstFull=safe_ref(first),
                    observedHpBeforeZero=[row['fields']['11'] for row in hp
                                          if not zero or row['tick'] < zero['tick']])
        if zero and zero['tick'] in clocks:
            life.update(firstZeroHp=safe_ref(zero),
                        firstZeroHpAgeSeconds=(clocks[zero['tick']] - birth_ms) / 1000)
            if not life['observedHpBeforeZero'] and 19.9 < life['firstZeroHpAgeSeconds'] < 20.1:
                expiry_examples.append(dict(firstFull=first,
                    zeroHp=safe_ref(zero) | dict(fields=zero['fields']),
                    firstZeroHpAgeSeconds=life['firstZeroHpAgeSeconds']))
        later_deleted = [row for row in deleted[handle] if row['tick'] >= first['tick']]
        if later_deleted:
            life['firstDeleted'] = min(later_deleted, key=lambda row: row['tick'])
        lives.append(life)
    births.sort(key=lambda row: row['serverTimeMs'])
    intervals = [(after['serverTimeMs'] - before['serverTimeMs']) / 1000
                 for before, after in zip(births, births[1:])]
    regular = [value for value in intervals if 0 < value < 6]
    first_stick_equipment = next((row for row in changes if any(
        int(slot) <= 10 and item['type'] == 45
        for slot, item in row['changes'].items())), None)
    first_activation = None
    if first_stick_equipment and first_stick_equipment['tick'] in clocks and births:
        first_birth = next((row for row in births
                            if row['tick'] >= first_stick_equipment['tick']), None)
        if first_birth:
            first_activation = dict(equipment=safe_ref(first_stick_equipment),
                firstSummon=first_birth,
                nativeClockDurationSeconds=(first_birth['serverTimeMs'] -
                    clocks[first_stick_equipment['tick']]) / 1000)
    # f1434 flower-state bit3 is the native underground flag. A complete
    # interval requires an observed outside -> underground -> outside chain;
    # the first state, missing boundaries and browser-delivery delays are not
    # sufficient to establish a duration.
    underground, underground_start, burrows = None, None, []
    for row in sorted(hero_states, key=lambda row: (row['tick'], row['sequence'])):
        value = bool(row['flags'] & 8)
        if value == underground:
            continue
        if value and underground is not None:
            underground_start = row
        elif not value and underground_start:
            if underground_start['tick'] in clocks and row['tick'] in clocks:
                burrows.append(dict(start=underground_start, end=row,
                    nativeClockDurationSeconds=(clocks[row['tick']] -
                        clocks[underground_start['tick']]) / 1000))
            underground_start = None
        underground = value
    burrow_cadences = [(clocks[after['start']['tick']] - clocks[before['start']['tick']]) / 1000
                      for before, after in zip(burrows, burrows[1:])]
    return dict(schema='recording.desert-petals/1', clientBuild=BUILD_2026_12_04,
        source='data/local/recording/Desert', eventsSha256=digest(recording / 'events.ndjson'),
        hero=dict(handle=HERO, viewFollowWitnesses=follow_rows[:10]),
        decodedEpochOneFrames=frame_count,
        usedPetalTypes=len({kind for kind, rarity in used}), usedPetalTypeRarities=len(used),
        usedPetals=petals, reserveOnly=[dict(type=kind, rarity=rarity, sid=original[kind, rarity]['sid'])
                                      for kind, rarity in sorted(reserve_pairs - used)],
        equipmentChanges=changes, talentChanges=talent_changes,
        shovel=dict(nativeUndergroundBit=8, completeObservedIntervals=burrows,
            undergroundDurationSeconds=distribution([row['nativeClockDurationSeconds']
                                                     for row in burrows]),
            consecutiveActivationIntervalSeconds=distribution([value for value in burrow_cadences
                                                                 if 0 < value < 10])),
        stick=dict(fullObservations=len(summon_fulls), uniqueHandles=len(by_handle),
            firstEquipmentToFirstSummon=first_activation,
            fullObservationRadius=distribution([row['radius'] for row in summon_fulls]),
            firstFullExamples=sorted(summon_fulls, key=lambda row: row['tick'])[:10],
            regularBirthIntervalSeconds=distribution(regular),
            longerBirthIntervalsSeconds=[value for value in intervals if value >= 6],
            firstBirths=births[:12], noObservedHpLossExpiryExamples=expiry_examples,
            lifetimes=lives),
        extractionDiagnostics=dict(diagnostics), narrowFullDiagnostics=dict(extra_diagnostics),
        limitations=[
            'Known layouts and following boundaries only; unsupported components/fields remain unparsed.',
            'Physical full counts are visibility observations, not a complete death/spawn census.',
            'Equipment field22 is incremental; first decoded active array need not be the initial loadout.',
            'Reserve slots11..20 do not establish use; physical owner links and slots1..10 do.',
            'Native field85 milliseconds define elapsed time; browser delivery timestamps are provenance only.',
            'Five sockets observe neighboring ticks; birth uses the earliest complete full record.',
            'No observed HP decrement does not prove absence of unobserved damage; the20s examples also agree with the client export.',
            'Deleted handles can leave interest before death; only HP0 establishes observed death.',
            'The additional full reader accepts allied Sandstorm mask0x556a with absent optional effects only.',
            'Shovel intervals use the first observed state transition across sockets and include network-tick quantization or gaps.',
            'The scalar effect fields are decoded structurally without assigning unsupported gameplay semantics.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Desert')
    parser.add_argument('--world-cache', type=Path, help='trusted private decoded-frame pickle')
    parser.add_argument('--output', type=Path, default=ROOT / 'docs/protocol/evidence/desert-petal-audit.json')
    args = parser.parse_args()
    frames = (pickle.load(args.world_cache.open('rb')) if args.world_cache else
              decoded_frames(read_events(args.recording), build=BUILD_2026_12_04))
    result = audit(frames, args.recording)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2) + '\n')
    print(f"wrote {args.output}: {result['usedPetalTypes']} petal types; "
          f"{result['stick']['uniqueHandles']} allied Sandstorms")


if __name__ == '__main__':
    main()

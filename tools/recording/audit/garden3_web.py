#!/usr/bin/env python3
"""Boundary-checked Garden-3 Web observations, independent of server constants.

Only world entity records and explicit, complete client input records enter the
audit. Full schemas are frozen in entities.py and spider_dandelion.py;
unknown layouts are never assigned guessed lengths. All five physical sockets
are decoded independently before their observations are ordered by epoch/tick.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

from __future__ import annotations

import argparse
import bisect
from collections import defaultdict
import hashlib
import json
import math
from pathlib import Path
import statistics
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import (
    _following_header, scan_records, sparse_record,
)
from tools.recording.protocol import DecodeError, Reader
from tools.recording.audit.spider_dandelion import native_web_full, provenance
from tools.recording.versions import DEC04, BUILD_2026_12_04

OWNER = 52303023
CLOCK = 32776


def collect(path):
    """Return (decoded world frames, full/sparse rows with provenance).

    The result is a bounded observation set, not a complete replay. Unknown
    full layouts stop sequential walking; known handles may anchor additional
    sparse records only after their entire layout and following header pass.
    No authentication or reliable-message frame is retained in ``frames``.
    """
    frames, full_sets, known = [], [], set()
    for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04):
        if not frame.get('world'):
            continue
        frames.append(frame)
        data = frame['logical'][:frame['world']['entityEndOffset']]
        full = scan_records(frame['logical'], build=BUILD_2026_12_04)[1]
        for offset in range(frame['world']['entityOffset'], len(data) - 9):
            if (data[offset + 4] in (5, 7, 133, 135) and
                    data[offset + 5:offset + 9] == b'\x6a\x84\x00\x00'):
                try:
                    full.append(native_web_full(data, offset))
                except DecodeError:
                    pass
        known.update(row['handle'] for row in full)
        full_sets.append(full)
    result = []
    sparse_headers = {flags ^ DEC04.header_xor for flags in range(256)
                      if not flags & ~(2 | 8 | 64 | 128)}
    for frame, full in zip(frames, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        starts = {frame['world']['entityOffset']} | {row['endOffset'] for row in full}
        # One byte walk avoids rescanning every frame once for every known
        # handle. The same known-handle and legal-header conditions still apply.
        for offset in range(frame['world']['entityOffset'], len(data)-4):
            if (data[offset+4] in sparse_headers and
                    struct.unpack_from('<I', data, offset)[0] in known):
                starts.add(offset)
        rows, visited = {row['offset']: row for row in full}, set()
        # A known handle also occurs inside owner/attachment fields. Such bytes
        # cannot start another entity, even if their suffix happens to parse.
        spans = sorted((row['offset'], row['endOffset']) for row in full)

        def overlaps(start, end):
            index = bisect.bisect_left(spans, (start, -1))
            return ((index > 0 and spans[index - 1][1] > start) or
                    (index < len(spans) and spans[index][0] < end))

        for start in sorted(starts):
            offset = start
            while offset + 5 <= len(data) and offset not in visited:
                visited.add(offset)
                if overlaps(offset, offset + 1):
                    break
                handle = struct.unpack_from('<I', data, offset)[0]
                flags = data[offset + 4] ^ DEC04.header_xor
                if not handle or flags & ~(2 | 8 | 64 | 128):
                    break
                try:
                    row = sparse_record(data, offset, build=BUILD_2026_12_04)
                    if row.get('error'):
                        break
                    _following_header(data, row['endOffset'], DEC04)
                except DecodeError:
                    break
                if overlaps(offset, row['endOffset']):
                    break
                rows[offset] = row
                bisect.insort(spans, (offset, row['endOffset']))
                offset = row['endOffset']
        result.extend(provenance(frame) | row for row in rows.values())
    return frames, sorted(result, key=lambda row: (
        row['epoch'], row['tick'], row['sequence'], row['offset']))


def timelines(rows):
    """Materialize known fields; callers must retain visibility/clock limits."""
    changes, descriptors, clock = defaultdict(dict), {}, {}
    for row in rows:
        key, tick = (row['epoch'], row['handle']), row['tick']
        fields = row.get('fields', {}).copy()
        if row['handle'] == CLOCK and '85' in fields:
            clock[key[0], tick] = fields['85']
        if 'fields' not in row:
            descriptors.setdefault(key, row)
            fields.update({'29': row['x'], '31': row['y'], '32': row['angle'],
                           '8': row['radius']})
            if 'healthBytes' in row:
                fields['11'] = row['healthBytes'][0]
            if 'styleBytes' in row:
                fields['16'], fields['28'] = row['styleBytes']
            if 'mobState' in row:
                fields['35'] = row['mobState']
            for name, tag in (('petalOwner', '43'), ('attachedSource', '44'),
                              ('webFlags', '59')):
                if name in row:
                    fields[tag] = row[name]
        change = changes[key].setdefault(tick, dict(fields={}, record=row))
        change['fields'].update(fields)
        change['record'] = row
    states, ticks = {}, {}
    for key, history in changes.items():
        value, snapshots = {}, {}
        for tick, change in sorted(history.items()):
            value.update(change['fields'])
            snapshots[tick] = value.copy()
        states[key], ticks[key] = snapshots, sorted(snapshots)
    return changes, descriptors, clock, states, ticks


def at(states, ticks, key, tick):
    index = bisect.bisect_right(ticks.get(key, ()), tick) - 1
    if index < 0:
        return None, {}
    observed_tick = ticks[key][index]
    return observed_tick, states[key][observed_tick]


def point(value):
    return value['29'], value['31']


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(count=0)
    return dict(count=len(values), minimum=values[0], median=statistics.median(values),
                p95=values[int((len(values) - 1) * .95)], maximum=values[-1])


def requests(path):
    """Decode complete input/equipment commands; stop at any unknown command.

    Reliable messages repeat earlier records across five connections. The first
    transmitted witness of each reliable sequence is retained. Input is f1976;
    equipment layouts are f2034/f2033/f2389/f1463. Only the exact consumed record
    slice can be emitted, never an opaque body or an authentication command.
    """
    result = {}
    for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04):
        reliable = frame.get('reliable', {})
        if frame.get('direction') != 'client-to-server' or not reliable:
            continue
        reader = Reader(bytes.fromhex(reliable['bodyHex']))
        while reader.offset < len(reader.data):
            start = reader.offset
            try:
                sequence, command = reader.varuint(), reader.varuint()

                def descriptor():
                    kind = reader.varuint()
                    return dict(type=kind, rarity=reader.number('B') if kind else None)

                if command == 2:
                    payload = dict(buttons=reader.varuint(), angle=reader.number('f'),
                        distance=reader.number('f'), control=reader.number('B'),
                        zoom=reader.number('f'))
                elif command == 42:
                    payload = dict(slots=[dict(slot=reader.number('B'),
                        descriptor=descriptor()) for _ in range(2)])
                elif command in (32, 27, 88):
                    payload = dict(slot=reader.number('B'), descriptor=descriptor())
                elif command == 53:
                    payload = dict(loadout=reader.number('B'),
                        descriptors=[descriptor() for _ in range(20)])
                elif command == 9:
                    payload = dict(renderer=reader.number('I'), flags=reader.number('B'))
                else:
                    break
            except DecodeError:
                break
            key = reliable['epoch'], sequence
            result.setdefault(key, {name: frame[name] for name in (
                'sequence', 'connection', 'relativeMs', 'wallTimeMs')} | dict(
                    epoch=key[0], reliableSequence=sequence, command=command,
                    payload=payload, recordHex=reader.data[start:reader.offset].hex()))
    return sorted(result.values(), key=lambda row: (
        row['epoch'], row['reliableSequence']))


def inputs(path):
    return [({name: value for name, value in row.items()
              if name not in ('command', 'payload', 'recordHex')} | row['payload'])
            for row in requests(path) if row['command'] == 2]


def evidence(frame_by_sequence, row):
    frame = frame_by_sequence[row['sequence']]
    return {name: value for name, value in row.items() if name != 'following'} | {
        'recordHex': frame['logical'][row['offset']:row['endOffset']].hex()}


def audit(path, observations=None, request_observations=None):
    frames, rows = observations if observations is not None else collect(path)
    changes, descriptors, clock, states, ticks = timelines(rows)
    by_sequence = {frame['sequence']: frame for frame in frames}
    request_rows = requests(path) if request_observations is None else request_observations

    def snapshot(key, tick):
        value = states[key][tick]
        return dict(tick=tick, serverTimeMs=clock.get((key[0], tick)),
            x=value.get('29'), y=value.get('31'), health=value.get('11'),
            mobState=value.get('35'), record=evidence(by_sequence, changes[key][tick]['record']))

    def speed(key, tick):
        before, after = states[key].get(tick-1), states[key].get(tick)
        if not before or not after or (key[0], tick-1) not in clock or (key[0], tick) not in clock:
            return None
        seconds = (clock[key[0], tick]-clock[key[0], tick-1])/1000
        if not .015 < seconds < .05:
            return None
        return math.dist(point(before), point(after))/seconds

    webs = []
    for key, row in descriptors.items():
        if 'webFlags' not in row:
            continue
        death = next((tick for tick in ticks[key]
                      if changes[key][tick]['fields'].get('11') == 0), None)
        webs.append(dict(key=key, start=row['tick'], end=death, x=row['x'], y=row['y'],
            radius=row['radius'], owner=row['petalOwner'], flag=row['webFlags']))

    def active_overlaps(key, tick):
        value = states[key][tick]
        result = []
        for web in webs:
            if web['key'][0] != key[0] or tick < web['start'] or (
                    web['end'] is not None and tick >= web['end']):
                continue
            if (key[0], web['start']) not in clock or (
                    clock[key[0], tick]-clock[key[0], web['start']] > 10050):
                continue
            distance = math.dist(point(value), (web['x'], web['y']))
            if distance < web['radius'] + value['8']:
                result.append(dict(handle=web['key'][1], webFlags=web['flag'],
                    distance=distance, radius=web['radius'], owner=web['owner']))
        return result

    groundings, flights, fixture_cases = [], [], []
    rate = -1000 * math.log(.992)
    for web in webs:
        if web['key'][0] != 1 or web['owner'] != OWNER or web['flag'] != 1:
            continue
        tick = web['start']
        sources = []
        for key, source in descriptors.items():
            if key[0] != 1 or source.get('petal', {}).get('type') != 20 or source.get('petalOwner') != OWNER:
                continue
            before, after = states[key].get(tick-1), states[key].get(tick)
            if (before and after and before.get('11') == 255 and
                    changes[key][tick]['fields'].get('11') == 0 and
                    math.dist(point(before), (web['x'], web['y'])) < .01):
                sources.append(key)
        if len(sources) != 1:
            continue
        key = sources[0]
        source, ground = descriptors[key], descriptors[web['key']]
        nearby_requests = [row for row in request_rows if row['epoch'] == key[0] and
            row['command'] in (42, 32, 27, 88, 53) and
            0 <= ground['relativeMs']-row['relativeMs'] <= 850]
        sample = dict(sourceHandle=key[1], groundHandle=web['key'][1], tick=tick,
            source=evidence(by_sequence, source),
            before=snapshot(key, tick-1), death=snapshot(key, tick),
            groundBirth=evidence(by_sequence, ground),
            groundFromPriorPositionDistance=math.dist(point(states[key][tick-1]), (web['x'], web['y'])),
            groundFromDeathPositionDistance=math.dist(point(states[key][tick]), (web['x'], web['y'])),
            precedingEquipmentRequests=nearby_requests)
        if web['end'] is not None and (1, web['end']) in clock:
            sample['groundDeath'] = snapshot(web['key'], web['end'])
            sample['groundLifetimeSeconds'] = (clock[1, web['end']]-clock[1, tick])/1000
        candidates = [(speed(key, candidate), candidate) for candidate in range(tick-40, tick)]
        candidates = [(value, candidate) for value, candidate in candidates if value is not None]
        launch_speed, launch_tick = max(candidates, default=(0, None))
        if launch_speed < 1200:
            sample['mode'] = 'ordinary-orbit equipment removal'
            sample['priorIntervalSpeeds'] = [dict(tick=t, speed=speed(key, t))
                                             for t in range(tick-2, tick+1)]
            groundings.append(sample)
            continue
        sample['mode'] = 'outward damped flight'
        groundings.append(sample)
        origin_tick = launch_tick-1
        origin = point(states[key][origin_tick])
        observations = [snapshot(key, t) for t in range(origin_tick, tick+1)]
        seconds = [(clock[1, t]-clock[1, origin_tick])/1000 for t in range(origin_tick, tick+1)]
        positions = [point(states[key][t]) for t in range(origin_tick, tick+1)]

        def fit(k):
            factors = [1-math.exp(-k*t) for t in seconds]
            denominator = sum(value*value for value in factors)
            amplitude = tuple(sum(f*(p[axis]-origin[axis]) for f, p in
                                  zip(factors, positions))/denominator for axis in range(2))
            residuals = [math.dist(p, tuple(origin[axis]+amplitude[axis]*factor
                          for axis in range(2))) for factor, p in zip(factors, positions)]
            return math.sqrt(sum(value*value for value in residuals)/len(residuals)), amplitude

        # One-dimensional bounded minimization; x/y amplitudes are solved exactly
        # at each k. The fit does not read reconstruction/server constants.
        lo, hi = 7., 9.
        for _ in range(75):
            left, right = lo+(hi-lo)/3, hi-(hi-lo)/3
            if fit(left)[0] < fit(right)[0]:
                hi = right
            else:
                lo = left
        best_rate = (lo+hi)/2
        rms, amplitude = fit(rate)
        native_velocity = tuple(8*value for value in amplitude)
        heading = math.atan2(native_velocity[1], native_velocity[0])
        _, flower = at(states, ticks, (1, OWNER), origin_tick)
        radial = tuple(origin[axis]-point(flower)[axis] for axis in range(2))
        preceding = states[key].get(origin_tick-1)
        prior_ms = clock[1, origin_tick]-clock[1, origin_tick-1]
        prior_velocity = tuple((origin[axis]-point(preceding)[axis]) /
            (.125*(1-.992**prior_ms)) * .992**prior_ms for axis in range(2))
        delta = tuple(native_velocity[axis]-prior_velocity[axis] for axis in range(2))
        input_witnesses = [row for row in request_rows if row['epoch'] == 1 and row['command'] == 2 and
            0 <= observations[1]['record']['relativeMs']-row['relativeMs'] < 1200 and
            row['payload']['buttons'] & 3]
        attack = next((row for row in input_witnesses if row['reliableSequence'] in (869, 1028)), None)
        result = dict(sourceHandle=key[1], groundHandle=web['key'][1],
            originTick=origin_tick, launchTick=launch_tick, landingTick=tick,
            durationSeconds=seconds[-1], firstIntervalSpeed=launch_speed,
            fittedRatePerSecond=best_rate, nativeRatePerSecond=rate,
            nativeRateRmsPositionError=rms, rate8RmsPositionError=fit(8.)[0],
            fittedNativeVelocity=dict(x=native_velocity[0], y=native_velocity[1],
                magnitude=math.hypot(*native_velocity)),
            flightHeadingRadians=heading, priorRadialHeadingRadians=math.atan2(radial[1], radial[0]),
            launchImpulseAfterPriorRetainedOrbitVelocity=dict(x=delta[0], y=delta[1], magnitude=math.hypot(*delta)),
            finalAverageSpeed=speed(key, tick),
            inferredPreviousEndSpeed=math.hypot(*native_velocity)*.992**(
                clock[1, tick-1]-clock[1, origin_tick]),
            inferredLandingEndSpeed=math.hypot(*native_velocity)*.992**(
                clock[1, tick]-clock[1, origin_tick]))
        if attack:
            result['attackInputCounterexample'] = attack
            result['cursorVsFlightAngleDifference'] = abs(math.remainder(
                attack['payload']['angle']-heading, math.tau))
        next_body = sorted((d for candidate, d in descriptors.items()
            if candidate[0] == 1 and d.get('petal', {}).get('type') == 20 and
            d.get('petalOwner') == OWNER and tick < d['tick'] < tick+45),
            key=lambda d: d['tick'])
        if next_body and (1, next_body[0]['tick']) in clock:
            result['nextObservedOrbitBody'] = dict(handle=next_body[0]['handle'],
                tick=next_body[0]['tick'], secondsAfterLanding=(
                    clock[1, next_body[0]['tick']]-clock[1, tick])/1000,
                limitation='Visibility plus player reload modifiers do not independently identify base reload timing.')
        flights.append(result)
        fixture_cases.append(dict(sourceHandle=key[1], groundHandle=web['key'][1],
            sourceFull=evidence(by_sequence, source), observations=observations,
            groundBirth=evidence(by_sequence, ground)))

    slow_cases = []
    # Explicit intervals make selection auditable. No expected formula is used
    # to accept/reject a sample. HP changes, missing adjacent observations, and
    # loss of aggro are reported as exclusions, not converted into zero speeds.
    slow_ranges = [
        (56102042, 37565393, 3712970, 3713235),
        (54991858, 58041666, 3721740, 3721767),
        (56238336, 13384724, 3718600, 3718700),
        (14728623, 13384724, 3718795, 3718810),
    ]
    for handle, web_handle, start, end in slow_ranges:
        key = 1, handle
        source = descriptors[key]
        samples, excluded = [], []
        for tick in range(start, end+1):
            before, value = states[key].get(tick-1), states[key].get(tick)
            velocity = speed(key, tick)
            if velocity is None or not before or not value:
                excluded.append(dict(tick=tick, reason='missing adjacent clock/position'))
                continue
            if before.get('11') != value.get('11') or not value.get('11') or not value.get('35', 0) & 1:
                excluded.append(dict(tick=tick, reason='damage/death/not aggro'))
                continue
            overlaps = active_overlaps(key, tick)
            samples.append(dict(tick=tick, speed=velocity, overlaps=overlaps,
                sequence=changes[key][tick]['record']['sequence']))
        gap = 6-source['mob']['rarity']
        slow_cases.append(dict(handle=handle, mob=source['mob'], webHandle=web_handle,
            webRarity=6, rarityGap=gap, startTick=start, endTick=end,
            measuredSpeeds=distribution([s['speed'] for s in samples]),
            formulaFactor=.7**(1.5**gap), formulaSpeedAtBase300=300*.7**(1.5**gap),
            samples=samples, excluded=excluded,
            first=snapshot(key, start-1), last=snapshot(key, end),
            limitation='Hornet recoil and movement inertia can perturb a steady target speed.' if handle == 14728623 else None))

    expiry_key, expiry_tick = (1, 56102042), 3713236
    expiry = dict(targetHandle=expiry_key[1], webHandle=37565393, webDeathTick=expiry_tick,
        webDeath=snapshot((1, 37565393), expiry_tick),
        samples=[dict(speed=speed(expiry_key, t), **snapshot(expiry_key, t))
                 for t in range(expiry_tick-2, expiry_tick+21)])
    entry_key, entry_tick = (1, 54991858), 3721706
    entry = dict(targetHandle=entry_key[1], webHandle=58041666,
        firstClearlySlowedTick=entry_tick,
        samples=[dict(speed=speed(entry_key, t), overlaps=active_overlaps(entry_key, t),
                      **snapshot(entry_key, t)) for t in range(entry_tick-3, entry_tick+10)])
    immunity = []
    for handle, web_handle, start, end in [
            (36450689, 37565393, 3713014, 3713030),
            (12600299, 13384724, 3718552, 3718566),
            (36484559, 58041666, 3721784, 3721793)]:
        key = 1, handle
        samples = [dict(tick=t, speed=speed(key, t), overlaps=active_overlaps(key, t),
            sequence=changes[key][t]['record']['sequence']) for t in range(start, end+1)
            if speed(key, t) is not None]
        immunity.append(dict(handle=handle, mob=descriptors[key]['mob'],
            webHandle=web_handle, startTick=start, endTick=end,
            measuredSpeeds=distribution([s['speed'] for s in samples]), samples=samples,
            first=snapshot(key, start-1), last=snapshot(key, end)))

    report = dict(schema='world.garden3-web-audit/1', clientBuild=BUILD_2026_12_04,
        recording=str(path.relative_to(ROOT)),
        eventsSha256=hashlib.sha256((path / 'events.ndjson').read_bytes()).hexdigest(),
        snapshots=len(frames), recordObservations=len(rows),
        connections=sorted({frame['connection'] for frame in frames}),
        nativeWebDescriptor=dict(componentMask='0x846a', webFlags=1, styleBytes=[2, 8],
            owner=OWNER, radius=200, petalType=20, petalRarity=6),
        groundings=groundings, flights=flights,
        slowing=dict(localFit='pow(0.7, pow(1.5, webRarity - targetRarity))',
            supportedGaps=[4, 5, 6], cases=slow_cases, expiryRecovery=expiry,
            entryRecovery=entry, immunityWitnesses=immunity),
        equipmentRequests=[row for row in request_rows if row['epoch'] == 1 and
            row['reliableSequence'] in (771, 2043, 5499, 5679, 7839, 7903)],
        limitations=[
            'Boundary-checked supported records are not a complete world replay.',
            'First full visibility is not automatically an entity birth.',
            'Physics fits infer trajectories; they do not recover server source.',
            'Only exact adjacent tick samples with recorded server clocks measure speed.',
            'Other flowers, terrain, recoil, contact and equipped petals can confound slowing.',
            'Approximate 2200 outward launch impulse is a local fit; retain current orbit velocity.',
            'Slow-factor law is an empirical fit at rarity gaps 4–6, not recovered original server code.',
            'Exact collision/effect boundary and update phase were not uniquely recovered.',
            'Recording reload/respawn intervals include player modifiers; base stats come from export/wiki.',
        ])
    fixture = dict(schema='world.recorded-web-flight/1', recording=report['recording'],
        eventsSha256=report['eventsSha256'], clientBuild=BUILD_2026_12_04,
        description='Native observations only; expected positions are not generated from reconstruction constants.',
        cases=fixture_cases)
    return report, fixture


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Garden-3')
    parser.add_argument('--output', type=Path, default=ROOT / 'docs/protocol/evidence/garden3-web-audit.json')
    parser.add_argument('--fixture', type=Path, default=ROOT / 'tests/recording/fixtures/garden3-web-flight-records.json')
    args = parser.parse_args()
    report, fixture = audit(args.recording.resolve())
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.fixture.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n')
    args.fixture.write_text(json.dumps(fixture, ensure_ascii=False, indent=2) + '\n')
    print(args.output)
    print(args.fixture)


if __name__ == '__main__':
    main()

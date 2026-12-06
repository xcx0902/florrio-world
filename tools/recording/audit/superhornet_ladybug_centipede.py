#!/usr/bin/env python3
"""Bounded Ladybug / Garden Centipede evidence from Garden-SuperHornet.

This reads original files without modifying them. It is not a complete world
replay; initial full records and following-header-checked sparse records keep
visibility censoring and uncertain target attribution explicit.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import statistics
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import _following_header, scan_records, sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04, BUILD_2026_12_04

KINDS = (3, 12, 13)  # Ladybug, Garden Centipede head, Garden Centipede body.


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(count=0)
    return dict(count=len(values), minimum=values[0], median=statistics.median(values),
                p90=values[int((len(values) - 1) * .9)],
                p95=values[int((len(values) - 1) * .95)], maximum=values[-1])


def stamp(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs', 'wallTimeMs')} | {
        key: frame['world'][key] for key in ('epoch', 'tick')}


def least_squares_four(columns, values):
    """Small normal-equation solve; keeps this audit standard-library only."""
    matrix = [[sum(row[i] * row[j] for row in columns) for j in range(4)] +
              [sum(row[i] * value for row, value in zip(columns, values))]
              for i in range(4)]
    for index in range(4):
        pivot = max(range(index, 4), key=lambda row: abs(matrix[row][index]))
        matrix[index], matrix[pivot] = matrix[pivot], matrix[index]
        divisor = matrix[index][index]
        if abs(divisor) < 1e-14:
            raise ValueError('singular curve window')
        matrix[index] = [value / divisor for value in matrix[index]]
        for row in range(4):
            if row == index:
                continue
            factor = matrix[row][index]
            matrix[row] = [left - factor * right for left, right in zip(matrix[row], matrix[index])]
    return [matrix[row][4] for row in range(4)]


def curve_window(key, first_tick, last_tick, states, clock, changes):
    ticks = [tick for tick in states[key] if first_tick <= tick <= last_tick
             and states[key][tick]['11'] > 0 and (key[0], tick) in clock]
    times = [clock[key[0], tick] - clock[key[0], ticks[0]] for tick in ticks]
    raw = [states[key][tick]['32'] * math.tau / 65536 for tick in ticks]
    angles = [raw[0]]
    for previous, current in zip(raw, raw[1:]):
        angles.append(angles[-1] + math.remainder(current - previous, math.tau))
    fits = []
    for frequency in (.09, .1, .11):
        columns = [[1, time, math.cos(frequency * time), math.sin(frequency * time)] for time in times]
        coefficients = least_squares_four(columns, angles)
        residuals = [angle - sum(value * coefficient for value, coefficient in zip(row, coefficients))
                     for angle, row in zip(angles, columns)]
        fits.append(dict(angularFrequency=frequency, offset=coefficients[0], drift=coefficients[1],
            sineAmplitude=math.hypot(coefficients[2], coefficients[3]),
            phaseAtStart=math.atan2(coefficients[2], coefficients[3]),
            rmsErrorDegrees=math.degrees(math.sqrt(statistics.mean(value * value for value in residuals))),
            maximumErrorDegrees=math.degrees(max(abs(value) for value in residuals))))
    return dict(handle=key[1], fromTick=ticks[0], toTick=ticks[-1], samples=len(ticks),
        seconds=times[-1], allTicksAdjacent=all(b == a + 1 for a, b in zip(ticks, ticks[1:])),
        model='angle(t) = offset + drift*t + sineAmplitude*sin(angularFrequency*t + phaseAtStart)',
        fits=fits, samplesDegrees=[dict(tick=tick, seconds=time, angle16=states[key][tick]['32'],
                                       angleDegrees=math.degrees(angle))
                                 for tick, time, angle in zip(ticks, times, angles)],
        boundaryRecords=[changes[key][ticks[index]]['records'][-1] for index in (0, -1)])


def collect(path):
    frames = [frame for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04)
              if frame.get('world')]
    known, full_sets = {32776}, []
    for frame in frames:
        full = [row for row in scan_records(frame['logical'], build=BUILD_2026_12_04)[1]
                if row.get('mob', {}).get('type') in KINDS]
        known.update(row['handle'] for row in full)
        full_sets.append(full)
    result = []
    for frame, full in zip(frames, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        start = frame['world']['entityOffset']
        starts = {start} | {row['endOffset'] for row in full}
        for handle in known:
            needle = handle.to_bytes(4, 'little')
            offset = data.find(needle, start)
            while offset >= 0:
                starts.add(offset)
                offset = data.find(needle, offset + 4)
        rows, visited = {row['offset']: row for row in full}, set()
        for offset in sorted(starts):
            while offset + 5 <= len(data) and offset not in visited:
                visited.add(offset)
                try:
                    row = sparse_record(data, offset, build=BUILD_2026_12_04)
                    if row.get('error'):
                        break
                    _following_header(data, row['endOffset'], DEC04)
                except DecodeError:
                    break
                rows[offset] = row
                offset = row['endOffset']
        for row in rows.values():
            if row['handle'] not in known and not ({'62', '68'} & row.get('fields', {}).keys()):
                continue
            result.append(stamp(frame) | row | {
                'recordHex': data[row['offset']:row['endOffset']].hex()})
    return frames, sorted(result, key=lambda row: (
        row['epoch'], row['tick'], row['sequence'], row['offset']))


def audit(path):
    frames, rows = collect(path)
    clock, clock_records, cameras, entities, changes = {}, {}, defaultdict(dict), {}, defaultdict(dict)
    for row in rows:
        key, tick = (row['epoch'], row['handle']), row['tick']
        fields = row.get('fields', {}).copy()
        if row['handle'] == 32776 and '85' in fields:
            clock[key[0], tick] = fields['85'] / 1000
            clock_records[key[0], tick] = row
        for field in ('62', '68'):
            if field in fields:
                cameras[key[0], tick][field] = fields[field]
        if row.get('mob'):
            entities.setdefault(key, row)
            fields.update({'29': row['x'], '31': row['y'], '32': row['angle'],
                           '35': row.get('mobState', 0), '11': row['healthBytes'][0]})
        if key not in entities:
            continue
        update = changes[key].setdefault(tick, dict(fields={}, records=[]))
        update['fields'].update(fields)
        update['records'].append(row)

    def state_record(key, tick, field):
        update = changes[key][tick]
        candidates = [row for row in update['records'] if field in row.get('fields', {})]
        return (candidates or update['records'])[-1]

    def seconds(epoch, tick):
        return clock.get((epoch, tick))

    states, motions, stable, transitions, damages = {}, defaultdict(list), defaultdict(list), [], []
    for key, timeline in changes.items():
        entity, value, snapshots, previous, recent = entities[key], {}, {}, None, []
        for tick, update in sorted(timeline.items()):
            value.update(update['fields'])
            current = value.copy()
            snapshots[tick] = current
            if previous:
                last_tick, last = previous
                now_time, last_time = seconds(key[0], tick), seconds(key[0], last_tick)
                dt = now_time - last_time if now_time is not None and last_time is not None else None
                meta = dict(epoch=key[0], handle=key[1], type=entity['mob']['type'],
                    rarity=entity['mob']['rarity'], previousTick=last_tick, tick=tick,
                    previousHealthByte=last['11'], healthByte=current['11'],
                    previousState=last['35'], state=current['35'], serverSeconds=now_time)
                if current['35'] != last['35']:
                    transitions.append(meta | dict(adjacent=tick == last_tick + 1,
                        record=state_record(key, tick, '35')))
                if current['11'] < last['11']:
                    damages.append(meta | dict(record=state_record(key, tick, '11')))
                if (tick == last_tick + 1 and dt is not None and .005 <= dt <= .15
                        and current['11'] > 0 and last['11'] > 0):
                    speed = math.hypot(current['29'] - last['29'], current['31'] - last['31']) / dt
                    angle_delta = math.remainder((current['32'] - last['32']) * math.tau / 65536, math.tau)
                    group = entity['mob']['type'], entity['mob']['rarity'], current['35']
                    sample = meta | dict(seconds=dt, speed=speed,
                        angleRadians=current['32'] * math.tau / 65536,
                        angleDeltaRadians=angle_delta,
                        record=update['records'][-1])
                    motions[group].append(sample)
                    recent.append(speed)
                    recent = recent[-4:]
                    if len(recent) == 4 and min(recent) > 5 and max(recent) / min(recent) < 1.02:
                        stable[group].append(meta | dict(speed=statistics.mean(recent)))
                else:
                    recent = []
            previous = tick, current
        states[key] = snapshots

    movement = []
    for group, samples in sorted(motions.items()):
        movement.append(dict(type=group[0], rarity=group[1], state=group[2],
            allAliveIntervals=distribution(row['speed'] for row in samples),
            stableFourIntervals=distribution(row['speed'] for row in stable[group]),
            examples=stable[group][:2]))

    clear_ladybug_edges = []
    for edge in transitions:
        if not (edge['type'] == 3 and edge['previousState'] == 0 and edge['state'] == 1
                and edge['adjacent'] and edge['healthByte'] > 0):
            continue
        key, tick = (edge['epoch'], edge['handle']), edge['tick']
        prior = next((row for row in reversed(damages)
                      if row['handle'] == key[1] and row['epoch'] == key[0]
                      and row['tick'] <= tick), None)
        clear_ladybug_edges.append(edge | dict(priorDamage=prior,
            delaySeconds=None if prior is None or prior['serverSeconds'] is None else
                edge['serverSeconds'] - prior['serverSeconds']))

    deaths = {}
    for row in damages:
        if row['healthByte'] == 0:
            deaths.setdefault((row['epoch'], row['handle']), row)

    successors = []
    for key, entity in entities.items():
        leader = entity.get('segmentLeader', 0)
        parent_death = deaths.get((key[0], leader))
        if entity['mob']['type'] != 13 or parent_death is None:
            continue
        begin = parent_death['tick']
        ending = deaths.get(key, {}).get('tick', max(states[key]))
        if ending <= begin:
            continue
        selected = [row for group, group_rows in motions.items()
                    if group[:2] == (13, entity['mob']['rarity'])
                    for row in group_rows if row['handle'] == key[1] and row['epoch'] == key[0]
                    and begin < row['tick'] < ending]
        edges = [row for row in transitions if row['handle'] == key[1] and row['epoch'] == key[0]
                 and begin < row['tick'] <= ending and row['state'] == 1]
        end_time, start_time = seconds(key[0], ending), seconds(key[0], begin)
        successors.append(dict(epoch=key[0], handle=key[1], rarity=entity['mob']['rarity'],
            originalLeader=leader, predecessorDeath=parent_death,
            endTick=ending, observedSecondsAfterParentDeath=None if None in (start_time, end_time)
                else end_time - start_time,
            movementByState=[dict(state=state, speeds=distribution(
                row['speed'] for row in selected if row['state'] == state)) for state in (0, 1)],
            aggressionTransitions=edges))

    headings = []
    for handle in (11413029, 12850156, 12426536, 12359392, 13078946, 14491393):
        key = next((key for key in entities if key[1] == handle), None)
        if key is None:
            continue
        entity = entities[key]
        samples = [row for row in motions[(entity['mob']['type'], entity['mob']['rarity'], 1)]
                   if row['handle'] == handle and row['epoch'] == key[0]]
        errors, examples = [], []
        for row in samples:
            tick = row['tick']
            previous = states[key].get(tick - 1)
            camera = cameras.get((key[0], tick - 1), {})
            if previous is None or set(camera) != {'62', '68'}:
                continue
            expected = math.atan2(camera['68'] - previous['31'], camera['62'] - previous['29'])
            error = abs(math.remainder(row['angleRadians'] - expected, math.tau))
            errors.append(math.degrees(error))
            if len(examples) < 3:
                examples.append(dict(tick=tick, previousTick=tick - 1,
                    angleRadians=row['angleRadians'], expectedRadians=expected,
                    errorDegrees=math.degrees(error), record=row['record']))
        headings.append(dict(handle=handle, type=entity['mob']['type'], rarity=entity['mob']['rarity'],
            previousTickTargetBearingErrorDegrees=distribution(errors), examples=examples,
            maximumObservedAngleChangeRadiansPerSecond=max(
                (abs(row['angleDeltaRadians']) / row['seconds'] for row in samples), default=None)))

    low_ladybugs = [row for row in damages if row['type'] == 3 and row['rarity'] < 2
                   and row['healthByte'] > 0]
    first_motion = [row for group in ((3, 2, 1), (13, 3, 1)) for row in motions[group]
                    if (row['handle'] == 12850156 and 1149006 <= row['tick'] <= 1149026)
                    or (row['handle'] == 12359392 and 1146005 <= row['tick'] <= 1146025)]
    follower = [row for row in motions[(13, 3, 0)] if row['handle'] == 15925333
                and 1146050 <= row['tick'] <= 1146300]
    curve_cases = ((13081502, 1138147, 1138676), (10824091, 1138995, 1139480),
                   (13934855, 1139291, 1139866), (11843333, 1140750, 1141166),
                   (17499062, 1145288, 1146050), (12496106, 1145288, 1146462),
                   (11218537, 1145109, 1145979), (14916929, 1151240, 1152088),
                   (16157067, 1146680, 1147145), (12205474, 1138695, 1138860))
    curves = [curve_window((1, handle), begin, end, states, clock, changes)
              for handle, begin, end in curve_cases]
    for curve in curves:
        entity = entities[1, curve['handle']]
        curve.update(type=entity['mob']['type'], rarity=entity['mob']['rarity'],
                     originalLeader=entity.get('segmentLeader', 0))
    clock_ticks = {tick for curve in curves for tick in (curve['fromTick'], curve['toTick'])}
    clock_ticks.update((1139489, 1139490, 1142621, 1142622, 1145980, 1145985,
                        1146000, 1146005, 1146461, 1146662, 1147145, 1149005, 1149006))
    metadata = json.loads((path / 'metadata.json').read_text())
    video_cases = []
    for label, time_list in (
            ('Ladybug damage/retaliation', (113.8, 114.6, 115.5, 118, 124.5, 127, 221.1, 226, 233)),
            ('Epic Centipede head destruction and successor pursuit', (332.8, 333.7, 334.3, 340, 345)),
            ('Rare Centipede passive successors', (350.4, 357.8, 365, 375))):
        for relative in time_list:
            wall = metadata['startedAt'] + relative * 1000
            video = next((value for value in metadata['videos'].values()
                          if value['wallTimeMs'] <= wall <= value['stoppedAt']), None)
            if video:
                video_cases.append(dict(case=label, recordingSeconds=relative,
                    file=video['file'], segmentSeconds=(wall - video['wallTimeMs']) / 1000))
    census = Counter((row['mob']['type'], row['mob']['rarity']) for row in entities.values())
    return dict(recording=str(path.relative_to(ROOT)),
        eventsSha256=hashlib.sha256((path / 'events.ndjson').read_bytes()).hexdigest(),
        worldSnapshots=len(frames), logicalTicks=len({(row['world']['epoch'], row['world']['tick']) for row in frames}),
        clockObservations=len(clock), cameraObservations=sum(set(value) == {'62', '68'} for value in cameras.values()),
        selectedClockRecords=[clock_records[1, tick] for tick in sorted(clock_ticks) if (1, tick) in clock_records],
        connections=dict(Counter(frame['connection'] for frame in frames)),
        census=[dict(type=kind, rarity=rarity, handles=count)
                for (kind, rarity), count in sorted(census.items())], movement=movement,
        firstFullEntities=list(entities.values()), stateTransitions=transitions,
        damageEvents=damages, clearLadybugAggressionEdges=clear_ladybug_edges,
        nonlethalLowLadybugDamage=low_ladybugs, centipedeSuccessors=successors,
        chaseHeadings=headings, firstChaseMotion=first_motion, idleCurveFits=curves,
        videoWindows=video_cases,
        followerWithStateZeroDuringChase=dict(handle=15925333, initialLeader=12359392,
            fromTick=1146050, toTick=1146300, speed=distribution(row['speed'] for row in follower),
            examples=follower[:2]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    path = ROOT / 'data/local/recording/Garden-SuperHornet'
    output = args.output.resolve()
    if output == path or output.is_relative_to(path):
        parser.error('output must not overwrite the recording')
    result = dict(schema='world.garden-superhornet-ladybug-centipede-audit/1', buildHash=BUILD_2026_12_04,
        timing='Monotonic server milliseconds: sparse field85 on handle32776; variable actual tick duration.',
        method=[
            'Frozen 2026-12-04 layouts and checked following record headers; explicitly include resume sockets.',
            'Merge observations by epoch, exact handle and logical tick; never use network receipt order as simulation order.',
            'Alive adjacent-tick displacement divided by field85 elapsed time; exclude zero-health intervals.',
            'A stable plateau requires four speeds above5 with maximum/minimum below1.02.',
            'Centipede ancestry uses the original full-record segmentLeader; unchanged links are not treated as an observed sparse relink.',
            'Chase angle compares current angle32 against atan2 of the previous tick camera and previous tick mob positions.'
        ], limitations=[
            'A checked-record scan is not a complete replay; view entry, exit and unavailable intervals remain censored.',
            'Only mob IDs3,12,13 are included; Jungle/Desert/Hel variants are outside this audit.',
            'Camera is a candidate local target, not proof of the attacker or target identity for every mob.',
            'One Epic Centipede chain supplies measured promoted-head pursuit; recorded damage to its parts is lethal.',
            'Ordinary nonlethal damage to an Epic head/body was not isolated, so exact retaliation propagation is not directly established.',
            'Rare promoted heads retain slow state0 for15–26 seconds after a predecessor death, contradicting the local wiki Rare+ threshold.',
            'No Legendary+ Centipede pursuit appears; Ladybug Epic/Legendary surviving aggression windows are too short for a cruise plateau.',
            'No uninterrupted pursuit-to-idle edge isolates a disengagement timer or distance.',
            'Velocity quantiles include turns, collision and knockback; nominal120/300/25 are calibration fits to stable platforms.'
        ], recording=audit(path))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, ensure_ascii=False, indent=2, allow_nan=False) + '\n')
    row = result['recording']
    print(json.dumps(dict(snapshots=row['worldSnapshots'], ticks=row['logicalTicks'],
        clearLadybugAggressionEdges=len(row['clearLadybugAggressionEdges']),
        successorCases=len(row['centipedeSuccessors'])), ensure_ascii=False))


if __name__ == '__main__':
    main()

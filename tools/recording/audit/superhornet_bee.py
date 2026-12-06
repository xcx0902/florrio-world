#!/usr/bin/env python3
"""Audit Bee/Bumble Bee motion in Garden-SuperHornet with the frozen codec.

Only checked entity layouts and established sparse handles are used. The JSON
contains geometry and provenance, never credentials or arbitrary packet bodies.
All fits use Python's standard library and the server's field85 clock.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import defaultdict
import hashlib
import json
import math
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.ecology import is_sparse
from tools.recording.entities import scan_records, sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04


def relevant(entity):
    return (entity.get('mob', {}).get('type') in (4, 27)
            or entity.get('projectile', {}).get('type') == 5)


def extract(name, connection):
    root = ROOT / 'data/local/recording' / name
    states, frames, full = {}, [], []
    for frame in decoded_frames(read_events(root), build=DEC04):
        if 'world' not in frame or frame['connection'] != connection:
            continue
        world = frame['world']
        identity = (connection, world['epoch'])
        state = states.setdefault(identity, dict(entities={}, camera={}))
        entities, camera = state['entities'], state['camera']
        data = frame['logical'][:world['entityEndOffset']]
        starts, visited, updates = {world['entityOffset']}, set(), {}
        for handle in world['deleted']:
            entities.pop(handle, None)
        for row in scan_records(frame['logical'], build=DEC04)[1]:
            if not row.get('followingBoundaryChecked'):
                continue
            starts.add(row['endOffset'])
            entities[row['handle']] = row.copy()
            updates[row['handle']] = {'full': True}
            if relevant(row):
                full.append(dict(sequence=frame['sequence'], connection=connection,
                                 epoch=world['epoch'], tick=world['tick'],
                                 relativeMs=frame.get('relativeMs'), **row))

        def observe(offset):
            while offset + 5 < len(data) and offset not in visited:
                visited.add(offset)
                if (not struct.unpack_from('<I', data, offset)[0]
                        or not is_sparse(data[offset + 4], DEC04)):
                    break
                try:
                    row = sparse_record(data, offset, build=DEC04)
                except DecodeError:
                    break
                fields, handle = row['fields'], row['handle']
                for field, key in [('62', 'x'), ('68', 'y'), ('67', 'follow'), ('85', 'clock')]:
                    if field in fields:
                        camera[key] = fields[field]
                if handle == camera.get('follow'):
                    for field, key in [('29', 'px'), ('31', 'py')]:
                        if field in fields:
                            camera[key] = fields[field]
                if handle in entities:
                    entity = entities[handle]
                    updates.setdefault(handle, {}).update(fields)
                    for field, key in [('29', 'x'), ('31', 'y'), ('32', 'angle'),
                                       ('35', 'mobState'), ('11', 'health'),
                                       ('43', 'petalOwner'), ('44', 'attachedSource')]:
                        if field in fields:
                            entity[key] = fields[field]
                if 'error' in row:
                    break
                offset = row['endOffset']

        for offset in sorted(starts):
            observe(offset)
        handles = [h for h, entity in entities.items() if relevant(entity)]
        if camera.get('follow'):
            handles.append(camera['follow'])
        for handle in handles:
            needle = handle.to_bytes(4, 'little')
            offset = data.find(needle, world['entityOffset'])
            while offset >= 0:
                observe(offset)
                offset = data.find(needle, offset + 4)
        kept = ('handle', 'mob', 'projectile', 'x', 'y', 'angle', 'radius',
                'mobState', 'petalOwner', 'attachedSource', 'healthBytes',
                'health', 'styleBytes')
        frames.append(dict(sequence=frame['sequence'], connection=connection,
                           epoch=world['epoch'], tick=world['tick'],
                           relativeMs=frame.get('relativeMs'),
                           wallTimeMs=frame.get('wallTimeMs'), camera=camera.copy(),
                           deleted=world['deleted'], entities=[
                               {k: v for k, v in entity.items() if k in kept}
                               | {'updates': updates.get(h, {})}
                               for h, entity in entities.items() if relevant(entity)]))
    metadata = json.loads((root / 'metadata.json').read_text())
    return dict(name=name, connection=connection, frames=frames, full=full,
                metadata=metadata,
                eventsSha256=hashlib.sha256((root / 'events.ndjson').read_bytes()).hexdigest())


def health(entity):
    return entity.get('health', entity.get('healthBytes', [255])[0])


def wrap(angle):
    return math.atan2(math.sin(angle), math.cos(angle))


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(samples=0)
    return dict(samples=len(values), minimum=values[0], maximum=values[-1],
                percentiles={str(q): values[int((len(values) - 1) * q / 100)]
                             for q in (10, 25, 50, 75, 90, 99)})


def stamp(data, frame):
    result = {key: frame[key] for key in ('sequence', 'connection', 'epoch', 'tick', 'relativeMs')}
    result['serverClockMs'] = frame['camera'].get('clock')
    wall = frame.get('wallTimeMs')
    if wall:
        for video in data['metadata']['videos'].values():
            if video['wallTimeMs'] <= wall <= video.get('stoppedAt', video['wallTimeMs']):
                result['video'] = dict(file=video['file'], seconds=(wall - video['wallTimeMs']) / 1000)
                break
    return result


def tracks(data):
    result = defaultdict(list)
    for frame in data['frames']:
        for entity in frame['entities']:
            if 'mob' in entity:
                result[(frame['epoch'], entity['handle'])].append((frame, entity))
    return result


def interval(a, b):
    return (b['camera'].get('clock', 0) - a['camera'].get('clock', 0)) / 1000


def valid_pair(a, ae, b, be):
    return (.01 < interval(a, b) < .3 and not be['updates'].get('full')
            and health(ae) > 0 and health(be) > 0)


def least_squares(rows, values):
    """Small dense normal equations with pivoting; no optional packages."""
    count = len(rows[0])
    matrix = [[sum(row[i] * row[j] for row in rows) for j in range(count)]
              + [sum(row[i] * value for row, value in zip(rows, values))]
              for i in range(count)]
    for i in range(count):
        pivot = max(range(i, count), key=lambda j: abs(matrix[j][i]))
        matrix[i], matrix[pivot] = matrix[pivot], matrix[i]
        divisor = matrix[i][i]
        if abs(divisor) < 1e-12:
            return None
        matrix[i] = [value / divisor for value in matrix[i]]
        for j in range(count):
            if j != i:
                factor = matrix[j][i]
                matrix[j] = [a - factor * b for a, b in zip(matrix[j], matrix[i])]
    coefficients = [row[-1] for row in matrix]
    residuals = [sum(a * b for a, b in zip(row, coefficients)) - value
                 for row, value in zip(rows, values)]
    return coefficients, math.sqrt(sum(value * value for value in residuals) / len(values))


def sinusoid(times, angles, omega, offset=True):
    rows = [[math.sin(omega * t), math.cos(omega * t)] + ([1] if offset else [])
            for t in times]
    fitted = least_squares(rows, angles)
    if fitted is None:
        return None
    coefficients, rmse = fitted
    return dict(omega=omega, amplitude=math.hypot(*coefficients[:2]),
                phase=math.atan2(coefficients[1], coefficients[0]),
                offset=coefficients[2] if offset else 0, angularRmseRadians=rmse)


def chase_rows(data, track):
    rows = []
    for i, (frame, entity) in enumerate(track):
        camera = frame['camera']
        heading = entity['angle'] / 65536 * math.tau
        row = stamp(data, frame) | dict(handle=entity['handle'], rarity=entity['mob']['rarity'],
            x=entity['x'], y=entity['y'], headRadians=heading,
            healthByte=health(entity), mobState=entity.get('mobState'))
        if 'px' in camera and 'py' in camera:
            dx, dy = camera['px'] - entity['x'], camera['py'] - entity['y']
            bearing = math.atan2(dy, dx)
            row.update(targetX=camera['px'], targetY=camera['py'],
                       distanceToFollowedFlower=math.hypot(dx, dy),
                       headMinusTargetRadians=wrap(heading - bearing))
        if 0 < i < len(track) - 1:
            before, previous = track[i - 1]
            after, following = track[i + 1]
            dt = interval(before, after)
            vx, vy = (following['x'] - previous['x']) / dt, (following['y'] - previous['y']) / dt
            row.update(centralVelocityX=vx, centralVelocityY=vy,
                       headMinusCentralVelocityRadians=wrap(heading - math.atan2(vy, vx)))
        rows.append(row)
    return rows


def summarize(data):
    speeds, turns, segments, pursuits, transitions = defaultdict(list), [], [], [], []
    damaged_passive = []
    for identity, track in tracks(data).items():
        kind, rarity = track[0][1]['mob']['type'], track[0][1]['mob']['rarity']
        passive = [(frame, entity) for frame, entity in track
                   if kind == 4 and rarity < 2 and 0 < health(entity) < 255
                   and not entity.get('mobState', 0)]
        if passive:
            damaged_passive.append(dict(handle=identity[1], rarity=rarity,
                observations=len(passive), start=stamp(data, passive[0][0]),
                end=stamp(data, passive[-1][0]),
                firstHealthByte=health(passive[0][1]), lastHealthByte=health(passive[-1][1])))
        segment, pursuit = [track[0]], []
        for (a, ae), (b, be) in zip(track, track[1:]):
            valid = valid_pair(a, ae, b, be)
            dt = interval(a, b)
            if valid:
                speed = math.hypot(be['x'] - ae['x'], be['y'] - ae['y']) / dt
                if any(key in be['updates'] for key in ('29', '31')):
                    speeds[(kind, rarity, be.get('mobState', 0))].append(speed)
                if be.get('mobState', 0) != ae.get('mobState', 0):
                    transitions.append(stamp(data, b) | dict(handle=be['handle'],
                        rarity=rarity, previousHealthByte=health(ae), healthByte=health(be),
                        previousState=ae.get('mobState', 0), state=be.get('mobState', 0)))
            if kind == 4:
                aggressive = be.get('mobState', 0) and health(be) > 0
                if aggressive and (valid or not pursuit):
                    if not pursuit and ae.get('mobState', 0) and health(ae) > 0 and valid:
                        pursuit.append((a, ae))
                    pursuit.append((b, be))
                    continue
                if pursuit:
                    pursuits.append(chase_rows(data, pursuit))
                    pursuit = []
            elif kind == 27:
                change = wrap((be['angle'] - ae['angle']) / 65536 * math.tau)
                if valid and abs(change / dt) <= 3:
                    segment.append((b, be))
                    continue
                if valid:
                    turns.append(stamp(data, b) | dict(handle=be['handle'], rarity=rarity,
                                 headChangeRadians=change, meanSpeed=speed))
                if len(segment) >= 10 and interval(segment[0][0], segment[-1][0]) >= 1.8:
                    segments.append(segment)
                segment = [(b, be)]
        if pursuit:
            pursuits.append(chase_rows(data, pursuit))
        if kind == 27 and len(segment) >= 10 and interval(segment[0][0], segment[-1][0]) >= 1.8:
            segments.append(segment)
    fits = []
    for segment in segments:
        first = segment[0][0]
        times = [interval(first, frame) for frame, _ in segment]
        angles = [segment[0][1]['angle'] / 65536 * math.tau]
        for _, entity in segment[1:]:
            angles.append(angles[-1] + wrap(entity['angle'] / 65536 * math.tau - angles[-1]))
        best = min((sinusoid(times, angles, i / 100) for i in range(230, 411)),
                   key=lambda row: row['angularRmseRadians'])
        fits.append(dict(handle=segment[0][1]['handle'], rarity=segment[0][1]['mob']['rarity'],
                         start=stamp(data, first), end=stamp(data, segment[-1][0]),
                         seconds=times[-1], samples=len(times), **best))
    clean = [row for row in fits if row['seconds'] >= 3.5 and row['angularRmseRadians'] < .03]
    turn_intervals = []
    by_owner = defaultdict(list)
    for turn in turns:
        by_owner[turn['handle']].append(turn)
    for owner_turns in by_owner.values():
        for a, b in zip(owner_turns, owner_turns[1:]):
            dt = (b['serverClockMs'] - a['serverClockMs']) / 1000
            if 0 < dt < 15:
                turn_intervals.append(dt)
    full_mobs = [row for row in data['full'] if 'mob' in row]
    owners = {row['handle']: row for row in full_mobs if row['mob']['type'] == 27}
    frame_by_sequence = {frame['sequence']: frame for frame in data['frames']}
    pollen, observed = [], set()
    for row in data['full']:
        if row.get('projectile', {}).get('type') != 5 or row.get('petalOwner') not in owners:
            continue
        if row['handle'] in observed:
            continue
        observed.add(row['handle'])
        owner = owners[row['petalOwner']]
        pollen.append(stamp(data, frame_by_sequence[row['sequence']]) | dict(
            handle=row['handle'], owner=row['petalOwner'], rarity=owner['mob']['rarity'],
            radius=row['radius'], radiusRatio=row['radius'] / owner['radius'],
            projectileType=5, style=row.get('styleBytes'),
            attachedSource=row.get('attachedSource'), x=row['x'], y=row['y']))
    pollen_intervals = defaultdict(list)
    pollen_by_owner = defaultdict(list)
    for row in pollen:
        pollen_by_owner[row['owner']].append(row)
    for rows in pollen_by_owner.values():
        for a, b in zip(rows, rows[1:]):
            dt = (b['serverClockMs'] - a['serverClockMs']) / 1000
            if .05 < dt < 1:
                pollen_intervals[a['rarity']].append(dt)
    return dict(recording='data/local/recording/' + data['name'],
        eventsSha256=data['eventsSha256'], connection=data['connection'], snapshots=len(data['frames']),
        observedMobHandlesByTypeAndRarity=[dict(mob=kind, rarity=rarity, handles=len({
            row['handle'] for row in full_mobs
            if row['mob']['type'] == kind and row['mob']['rarity'] == rarity}))
            for kind, rarity in sorted({(row['mob']['type'], row['mob']['rarity']) for row in full_mobs})],
        liveSpeedDistributions=[dict(mob=kind, rarity=rarity, state=state, **distribution(values))
                                for (kind, rarity, state), values in sorted(speeds.items())],
        beeTransitions=transitions, beeLivePursuits=pursuits,
        beeDamagedPassiveLowRarityExamples=damaged_passive,
        bumbleContinuousHeadingFits=fits,
        bumbleCleanFitDefinition='duration>=3.5s, angular RMSE<0.03rad; heading jumps>3rad/s split segments',
        bumbleCleanAmplitude=distribution([row['amplitude'] for row in clean]),
        bumbleCleanOmega=distribution([row['omega'] for row in clean]),
        bumbleAbruptHeadingChanges=turns,
        bumbleObservedTurnIntervalsSeconds=distribution(turn_intervals),
        pollenObservedFullIntervalsByRarity={str(r): distribution(values) for r, values in pollen_intervals.items()},
        pollenRadiusByRarity={str(r): sorted({row['radius'] for row in pollen if row['rarity'] == r})
                              for r in sorted({row['rarity'] for row in pollen})},
        pollenRadiusRatio=distribution([row['radiusRatio'] for row in pollen]),
        pollenExamples=pollen[:8])


def bee_wave_comparison(pursuits):
    selected = [rows for rows in pursuits if rows and rows[0]['handle'] in
                (13177978, 14649245, 11867967) and len(rows) >= 5]
    def trial(omega, offset):
        fits = []
        for rows in selected:
            times = [(row['serverClockMs'] - rows[0]['serverClockMs']) / 1000 for row in rows]
            angles = [row['headMinusTargetRadians'] for row in rows]
            fit = sinusoid(times, angles, omega, offset)
            fits.append(dict(handle=rows[0]['handle'], samples=len(rows), **fit))
        rmse = math.sqrt(sum(fit['samples'] * fit['angularRmseRadians'] ** 2 for fit in fits)
                         / sum(fit['samples'] for fit in fits))
        return dict(omega=omega, freeOffset=offset, angularRmseRadians=rmse, fits=fits)
    fixed_models = []
    for amplitude in (.85, 1.3):
        errors, fits = [], []
        for rows in selected:
            times = [(row['serverClockMs'] - rows[0]['serverClockMs']) / 1000 for row in rows]
            angles = [row['headMinusTargetRadians'] for row in rows]
            def phase_error(phase):
                return sum((amplitude * math.sin(3.2 * t + phase) - angle) ** 2
                           for t, angle in zip(times, angles))
            phase = min((i * math.tau / 2000 for i in range(2000)), key=phase_error)
            errors.append(phase_error(phase))
            fits.append(dict(handle=rows[0]['handle'], phase=phase,
                             angularRmseRadians=math.sqrt(errors[-1] / len(rows))))
        fixed_models.append(dict(amplitude=amplitude, omega=3.2, fits=fits,
            angularRmseRadians=math.sqrt(sum(errors) / sum(len(rows) for rows in selected))))
    return dict(selectedHandles=[rows[0]['handle'] for rows in selected],
        fixedAmplitudeComparisons=fixed_models,
        zeroOffsetComparisons=[trial(omega, False) for omega in (3.0, 3.2, 3.5, 4.0, 5.0, 6.4)],
        bestZeroOffset=min((trial(i / 100, False) for i in range(200, 801)),
                           key=lambda row: row['angularRmseRadians']),
        bestFreeOffset=min((trial(i / 100, True) for i in range(200, 801)),
                           key=lambda row: row['angularRmseRadians']))


def bee_inertia_comparison(pursuits):
    selected = [rows for rows in pursuits if rows and rows[0]['handle'] in
                (13177978, 14649245, 11867967) and len(rows) >= 5]
    def trial(response):
        design, observed = [], []
        for ordinal, track in enumerate(selected):
            unit_position, unit_velocity = [0., 0.], [0., 0.]
            initial = track[0]
            for a, b in zip(track, track[1:]):
                dt = (b['serverClockMs'] - a['serverClockMs']) / 1000
                steps = max(1, math.ceil(dt / .005))
                step = dt / steps
                change = wrap(b['headRadians'] - a['headRadians'])
                for index in range(steps):
                    angle = a['headRadians'] + change * (index + .5) / steps
                    desired = [math.cos(angle), math.sin(angle)]
                    decay = math.exp(-response * step)
                    for axis in range(2):
                        unit_position[axis] += (desired[axis] * step
                            + (unit_velocity[axis] - desired[axis]) * (1 - decay) / response)
                        unit_velocity[axis] = desired[axis] + (unit_velocity[axis] - desired[axis]) * decay
                t = (b['serverClockMs'] - initial['serverClockMs']) / 1000
                initial_coefficient = -math.expm1(-response * t) / response
                for axis, key in enumerate(('x', 'y')):
                    row = [unit_position[axis]] + [0.] * (2 * len(selected))
                    row[1 + ordinal * 2 + axis] = initial_coefficient
                    design.append(row)
                    observed.append(b[key] - initial[key])
        coefficients, rmse = least_squares(design, observed)
        return dict(response=response, fittedSpeed=coefficients[0],
                    coordinateRmse=rmse, initialVelocities=coefficients[1:])
    comparisons = [trial(value) for value in (4, 6, 8, 10, 12, 16, 24, 40)]
    best = min((trial(i / 4) for i in range(4, 161)), key=lambda row: row['coordinateRmse'])
    return dict(model='head angle is desired drive; linear heading interpolation, exponential velocity response',
                warning='Finite snapshots, hits and inferred target confound exact speed; not a server constant extraction.',
                comparisons=comparisons, best=best)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    current = summarize(extract('Garden-SuperHornet', 'page:16590.32'))
    previous = summarize(extract('Garden-2', 'page:89064.58'))
    pursuits = current['beeLivePursuits'] + previous['beeLivePursuits']
    report = dict(schema='world.garden-superhornet-bee-audit/1', clientBuild=DEC04.build_hash,
        method=[
            'One explicitly selected connection per recording; no duplicated cross-socket motion samples.',
            'Known complete full schemas require followingBoundaryChecked; sparse prefixes need known boundaries or full handles.',
            'Durations use sparse85 monotonic milliseconds; target geometry uses followed flower29/31.',
            'Zero health motion is excluded; state35 alone does not establish living pursuit.',
            'Head angle and central-difference velocity are reported separately.',
            'Bumble continuous head angle is fit to base+A*sin(omega*t+phase), splitting abrupt>3rad/s turns.'
        ],
        limitations=[
            'Checked layouts do not establish absence of unrecognized entities.',
            'Garden-SuperHornet confirms C..L Bee/Bumble; M+ Bee movement uses prior Garden-2 evidence.',
            'New Rare/Epic living chases end in under1.2s; no complete sustained chase cycle or death-triggered disengagement is measured.',
            'The followed flower is an inferred target; Uranium, friendly units and delayed transforms can confound it.',
            'Bee1.3rad/3.2rad-per-sec is a minimal local zero-offset sine model, not uniquely recovered AI.',
            'Bumble.6rad/3rad-per-sec is a strong heading fit; base-turn5..8s remains a local model.',
            'Low Bumble speeds cannot all be assigned to natural pauses; slowing, collision and sparse updates are not fully isolated.',
            'Pollen full appearance is snapshot-quantized; lifetime and damage are not measured here.'
        ],
        recordings=[current, previous],
        beeZeroOffsetSineComparison=bee_wave_comparison(pursuits),
        beeHeadAsDriveInertiaComparison=bee_inertia_comparison(pursuits))
    encoded = json.dumps(report, ensure_ascii=False, indent=2) + '\n'
    if args.output:
        args.output.write_text(encoded)
    else:
        print(encoded, end='')


if __name__ == '__main__':
    main()

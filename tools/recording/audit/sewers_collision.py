#!/usr/bin/env python3
"""Audit bounded Sewers collision endpoints without assuming server velocities.

The default path decodes the original recording with the established physics
extractor. Optional pickle files are trusted local performance caches, never
portable evidence inputs. The JSON contains geometry and event provenance only.
No simulation or production parameter is changed by this audit.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
import argparse
from collections import defaultdict
import hashlib
import json
import math
from pathlib import Path
import pickle
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.sewers_physics import OWNER, SOCKETS, extract
from tools.recording.versions import BUILD_2026_12_04

FLOWER_RADIUS = 25.0  # Corroborated by corrected contact separations, below.
BASE = .992
TAIL_WINDOWS = ((3681201, 3681206), (3681202, 3681206), (3681202, 3681208),
                (3680035, 3680041), (3683225, 3683231))
SCENES = ((3681195, 3681211, 43141415), (3680030, 3680041, 39793090),
          (3680503, 3680513, 45758064), (3683220, 3683231, 47626143))


def point(row):
    return [row['x'], row['y']]


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def subtract(a, b):
    return [x - y for x, y in zip(a, b)]


def length(vector):
    return math.hypot(*vector)


def alive(row):
    return row.get('health', 255) > 0 and not row.get('renderFlags', 0) & 1


def solve(rows, values):
    """Tiny pivoted normal-equation solve for two/three regression columns."""
    size = len(rows[0])
    matrix = [[sum(row[i] * row[j] for row in rows) for j in range(size)] +
              [sum(row[i] * value for row, value in zip(rows, values))]
              for i in range(size)]
    for column in range(size):
        pivot = max(range(column, size), key=lambda i: abs(matrix[i][column]))
        matrix[column], matrix[pivot] = matrix[pivot], matrix[column]
        divisor = matrix[column][column]
        if abs(divisor) < 1e-14:
            raise ValueError('singular trajectory fit')
        matrix[column] = [value / divisor for value in matrix[column]]
        for row in range(size):
            if row == column:
                continue
            factor = matrix[row][column]
            matrix[row] = [x - factor * y for x, y in zip(matrix[row], matrix[column])]
    return [row[-1] for row in matrix]


def fit(history, clocks, handle, low, high, base=BASE, free_intercept=False,
        reference=None, include_residuals=False):
    reference = low if reference is None else reference
    origin, t0 = point(history[handle][reference]), clocks[reference]
    ticks = list(range(low, high + 1))
    times = [(clocks[tick] - t0) / 1000 for tick in ticks]
    design = [[time, 1 - base ** (time * 1000)] for time in times]
    if free_intercept:
        design = [[1] + row for row in design]
    coords = [[history[handle][tick][axis] - origin[i] for tick in ticks]
              for i, axis in enumerate(('x', 'y'))]
    coefficients = [solve(design, values) for values in coords]
    residuals = [[dot(row, coefficients[i]) - values[j] for i, values in enumerate(coords)]
                 for j, row in enumerate(design)]
    error = math.sqrt(sum(dot(row, row) for row in residuals) / (2 * len(ticks)))
    index = 1 if free_intercept else 0
    result = dict(handle=handle, low=low, high=high, reference=reference,
        referenceTimeMs=t0, origin=origin, basePerMillisecond=base,
        intercept=[coef[0] for coef in coefficients] if free_intercept else [0, 0],
        steadyVelocity=[coef[index] for coef in coefficients],
        asymptoticDisplacement=[coef[index + 1] for coef in coefficients],
        coordinateRmse=error, samples=len(ticks), durationMs=clocks[high] - clocks[low])
    # This conversion adopts the reconstruction's integrated drag convention;
    # it is not a directly transmitted or independently observed velocity.
    result['modelKnockbackAtReference'] = [
        value * 1000 * (1 - base) for value in result['asymptoticDisplacement']]
    if include_residuals:
        result['residuals'] = [dict(tick=tick, xy=row) for tick, row in zip(ticks, residuals)]
    return result


def evaluate(model, server_time_ms):
    ms = server_time_ms - model['referenceTimeMs']
    retention = model['basePerMillisecond'] ** ms
    position = [model['origin'][i] + model['intercept'][i] +
                model['steadyVelocity'][i] * ms / 1000 +
                model['asymptoticDisplacement'][i] * (1 - retention) for i in range(2)]
    velocity = [model['steadyVelocity'][i] + model['modelKnockbackAtReference'][i] * retention
                for i in range(2)]
    return position, velocity


def best_base(history, clocks, owner, low, high):
    # One bounded scalar search; the linear coefficients are solved at each q.
    left, right = .98, .999
    ratio = (math.sqrt(5) - 1) / 2
    x1, x2 = right - ratio * (right - left), left + ratio * (right - left)
    objective = lambda value: fit(history, clocks, owner, low, high, value)['coordinateRmse']
    y1, y2 = objective(x1), objective(x2)
    for _ in range(80):
        if y1 < y2:
            right, x2, y2 = x2, x1, y1
            x1 = right - ratio * (right - left)
            y1 = objective(x1)
        else:
            left, x1, y1 = x1, x2, y2
            x2 = left + ratio * (right - left)
            y2 = objective(x2)
    return fit(history, clocks, owner, low, high, (left + right) / 2)


def witness(row, clocks, handle):
    result = {key: row[key] for key in ('tick', 'sequence', 'connection', 'relativeMs',
              'offset', 'endOffset', 'health', 'renderFlags', 'radius', 'mob', 'petal',
              'petalOwner', 'attachedSource') if key in row}
    result.update(handle=handle, position=point(row), serverTimeMs=clocks[row['tick']])
    return result


def candidate(history, clocks, owner, tick, handle):
    flower, mob = history[owner][tick], history[handle][tick]
    normal = subtract(point(mob), point(flower))
    distance = length(normal)
    normal = [value / distance for value in normal]
    responses = []
    for body in (owner, handle):
        model = fit(history, clocks, body, tick - 5, tick - 1,
                    free_intercept=True, reference=tick - 1)
        position, velocity = evaluate(model, clocks[tick])
        correction = subtract(point(history[body][tick]), position)
        projection = dot(correction, normal)
        tangent = length([correction[i] - projection * normal[i] for i in range(2)])
        responses.append(dict(handle=body, preFitRmse=model['coordinateRmse'],
            forecastPosition=position, forecastVelocity=velocity,
            observedMinusForecast=correction, normalCorrection=projection,
            tangentCorrection=tangent))
    first, second = responses
    return dict(tick=tick, mobHandle=handle, mob=mob['mob'], mobRadius=mob['radius'],
        contactDistance=distance, inferredFlowerRadius=distance - mob['radius'],
        normal=normal, responses=responses,
        correctionRatio=-first['normalCorrection'] / second['normalCorrection'],
        areaMassRatio=mob['radius'] ** 2 / FLOWER_RADIUS ** 2,
        radiusMassRatio=mob['radius'] / FLOWER_RADIUS,
        equalMassRatio=1)


def overlapping(history_by_tick, history, owner, low, high, pair, margin=.01):
    result = []
    for tick in range(low, high + 1):
        for target in (owner, pair):
            p = history[target][tick]
            radius = FLOWER_RADIUS if target == owner else p['radius']
            for handle, row in history_by_tick.get(tick, []):
                if handle in (owner, pair) or (target == owner and 'petal' in row):
                    continue
                gap = math.dist(point(p), point(row)) - radius - row['radius']
                if gap < margin:
                    result.append(dict(tick=tick, target=target, other=handle,
                        kind=row.get('mob') or row.get('petal'), surfaceGap=gap))
    return result


def contacts(history, clocks, owner):
    by_tick = defaultdict(list)
    for handle, rows in history.items():
        for tick, row in rows.items():
            if ('mob' in row or 'petal' in row) and alive(row):
                by_tick[tick].append((handle, row))
    counts, accepted = defaultdict(int), []
    for tick, flower in history[owner].items():
        for handle, row in by_tick[tick]:
            if 'mob' not in row:
                continue
            gap = math.dist(point(flower), point(row)) - FLOWER_RADIUS - row['radius']
            if abs(gap) > .03:
                continue
            counts['surfaceCandidates'] += 1
            ticks = range(tick - 5, tick + 1)
            if any(t not in history[owner] or t not in history[handle] or t not in clocks
                   for t in ticks):
                continue
            if any(not alive(history[handle][t]) for t in ticks):
                continue
            if any(not 10 < clocks[t] - clocks[t - 1] < 100 for t in range(tick - 4, tick + 1)):
                continue
            counts['completeLiveWindows'] += 1
            try:
                sample = candidate(history, clocks, owner, tick, handle)
            except ValueError:
                continue
            a, b = sample['responses']
            if (a['normalCorrection'] >= -.3 or b['normalCorrection'] <= .2 or
                    max(a['preFitRmse'], b['preFitRmse']) > .2 or
                    max(a['tangentCorrection'], b['tangentCorrection']) > 1):
                continue
            sample['otherObservedOverlaps'] = overlapping(
                by_tick, history, owner, tick - 5, tick, handle)
            accepted.append(sample)
    counts['acceptedGeometricForecasts'] = len(accepted)
    counts['withoutOtherObservedOverlaps'] = sum(not row['otherObservedOverlaps'] for row in accepted)
    return dict(selection='surface gap abs<=.03; six adjacent live points; clock dt10..100ms; '
                'pre-five-point free-intercept fixed-q fit RMSE<=.2 on both bodies; '
                'flower normal correction<-.3, mob normal correction>.2; '
                'both tangent corrections<=1. No threshold uses a mass-model residual.',
                counts=dict(counts), samples=accepted), by_tick


def scene(history, clocks, owner, low, high, mob, by_tick):
    rows = []
    for tick in range(low, high + 1):
        flower, other = history[owner][tick], history[mob][tick]
        near = []
        for handle, row in by_tick.get(tick, []):
            if handle in (owner, mob):
                continue
            gap = math.dist(point(other), point(row)) - other['radius'] - row['radius']
            if gap < 5:
                near.append(dict(handle=handle, surfaceGap=gap, kind=row.get('mob') or row.get('petal')))
        rows.append(dict(flower=witness(flower, clocks, owner), mob=witness(other, clocks, mob),
            bodySurfaceGap=math.dist(point(flower), point(other)) - FLOWER_RADIUS - other['radius'],
            otherLiveEndpointsNearMob=near))
    return dict(low=low, high=high, mobHandle=mob, endpoints=rows)


def audit(history, clocks, counts, owner=OWNER):
    tails = []
    for low, high in TAIL_WINDOWS:
        fixed = fit(history, clocks, owner, low, high, include_residuals=True)
        tails.append(dict(fixed=fixed, best=best_base(history, clocks, owner, low, high),
            fixedWithFreeIntercept=fit(history, clocks, owner, low, high, free_intercept=True),
            baseComparison=[dict(basePerMillisecond=q,
                coordinateRmse=fit(history, clocks, owner, low, high, q)['coordinateRmse'])
                for q in (.98, .99, .992, .995, .999)]))
    geometry, by_tick = contacts(history, clocks, owner)
    early = candidate(history, clocks, owner, 3680035, 39793090)
    post = fit(history, clocks, owner, 3680035, 3680040, free_intercept=True)
    _, after = evaluate(post, clocks[3680035])
    before = early['responses'][0]['forecastVelocity']
    impulse = subtract(after, before)
    rel = dot(subtract(before, early['responses'][1]['forecastVelocity']), early['normal'])
    elastic = 2 * early['areaMassRatio'] / (1 + early['areaMassRatio']) * rel
    inferred = -dot(impulse, early['normal'])
    return dict(schema='recording.sewers-collision-audit/1', clientBuild=BUILD_2026_12_04,
        owner=owner, extractorCounts=counts, flowerRadiusAssumption=FLOWER_RADIUS,
        model='p(t)=p(reference)+B+u*tSeconds+A*(1-q**elapsedMs); '
              'anchored fits use B=0. Coordinate RMSE averages both axes and every point. '
              'Converted K=1000*(1-q)*A adopts the reconstruction drag convention.',
        tailWindows=tails, contactGeometry=geometry,
        conditionalImpulseComparison=dict(tick=3680035, mobHandle=39793090,
            normal=early['normal'], preVelocity=before, postVelocity=after,
            fittedVelocityChange=impulse, fittedAwayNormalImpulse=inferred,
            fittedTangentImpulse=impulse[0] * early['normal'][1] - impulse[1] * early['normal'][0],
            relativeNormalVelocity=rel, areaElasticPrediction=elastic,
            areaElasticPlus200=elastic + 200, extraNeededWithUnitRubberMultiplier=inferred - elastic,
            warning='Conditional extrapolation, not a recovered impulse. '
                'The initial full active loadout is not parsed, so absence of Rubber is not proved. '
                'Fly control velocity, phase and contact integration ordering are unobserved.'),
        rubberReloadWitnesses=[witness(history[48205325][tick], clocks, 48205325)
                               for tick in (3683220, 3683221, 3683225)],
        scenes=[scene(history, clocks, owner, *window, by_tick) for window in SCENES],
        limitations=[
            'The physics extractor is a bounded known-layout audit, not a complete world replay. '
            'Other players, unparsed fields, missing stationary updates and contacts between endpoints may be absent.',
            'Only live endpoints are treated as possible contacts; death animations overlap freely.',
            'A small post-contact fit error measures a free tail and does not identify the preceding collision impulse.',
            'Five pre-contact points estimate counterfactual motion. Fly sine steering and a changed input can bias '
            'the forecast even when residuals inside that short fit are small.',
            'All geometric candidates passing the stated filters are retained, including mass-model outliers.',
            'Rubber field22+1.5 is a tooltip/wiki parameter. This audit does not independently recover the 2.5 multiplier, '
            'stacking law, player-player exception or Undead exception from controlled paired collisions.',
            'No production collision formula is changed: radius-squared masses and an extra flower impulse200 remain '
            'hypotheses inherited from legacy until current-client controlled evidence isolates them.'])


def digest(path):
    sha = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            sha.update(chunk)
    return sha.hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers')
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--decoded-cache', type=Path)
    parser.add_argument('--output', type=Path,
        default=ROOT / 'docs/recording/evidence/sewers-collision.json')
    args = parser.parse_args()
    if args.history_cache:
        history, clocks, counts = pickle.load(args.history_cache.open('rb'))
    else:
        frames = (pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else
                  decoded_frames(read_events(args.recording), build=BUILD_2026_12_04))
        selected = [frame for frame in frames if frame.get('connection') in SOCKETS and
                    3679411 <= frame.get('world', {}).get('tick', -1) < 3691610]
        history, clocks, counts = extract(selected)
    result = audit(history, clocks, counts)
    result.update(source='data/local/recording/Sewers',
                  eventsSha256=digest(args.recording / 'events.ndjson'),
                  connections=sorted(SOCKETS), tickRange=[3679411, 3691610])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(dict(output=str(args.output),
        tailFits=[dict(low=row['fixed']['low'], high=row['fixed']['high'],
            q=row['best']['basePerMillisecond'], rmse=row['fixed']['coordinateRmse'])
            for row in result['tailWindows']], contactCounts=result['contactGeometry']['counts']), indent=2))


if __name__ == '__main__':
    main()

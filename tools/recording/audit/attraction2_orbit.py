#!/usr/bin/env python3
"""Verify and optionally fit the Petal-Attraction-2 orbit spring.

``measure(history, clocks, owner)`` and ``fixture(history, clocks, owner)``
consume checked, merged entity endpoints from petal_attraction2.py. They do
not decode packets or read files. Default verification needs only the Python
standard library. The optional fit imports NumPy and SciPy when requested.

The CLI verifies the checked-in, sanitized fixture by default. An explicitly
supplied --history-cache is a trusted private pickle containing the extracted
``history``, ``clocks`` and ``owner``; raw packet caches are not accepted.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import statistics
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.audit.sewers_attraction import spring
from tools.recording.audit.sewers_physics import invert, point, triplets
from tools.recording.versions import BUILD_2026_12_06

OWNER = 1223863
SOURCE = 'data/local/recording/Petal-Attraction-2'
EVENTS_SHA256 = 'a635e65c481dbdbb2bff56ee598b4a0084474ccb4713cf078ff8c170d182ee0f'
FIXTURE_PATH = ROOT/'tests/recording/fixtures/petal-attraction2-orbit.json'
FREE_TYPES = {25, 40, 69, 105, 113}
RADII = (40, 65, 280)
SPEED = 2.5
DAMPING = .992
DRAG_SCALE = 125
PHASE_TOLERANCE = .0004
REPLAY_TOLERANCE = .004
CASES = (
    ('corn-defend-orbit', 1618928, 40, 165573, 165585),
    ('corn-attack-orbit', 2984089, 280, 169595, 169607),
    ('corn-moving-neutral-orbit', 2366892, 65, 168795, 168807),
    ('leaf-neutral-orbit', 3344365, 65, 169494, 169506),
    ('talisman-neutral-orbit', 1520893, 65, 169948, 169960),
    ('native-step-over-45ms', 2886184, 65, 169278, 169279),
)


def phase_delta(a, b):
    return (a - b + math.pi) % math.tau - math.pi


def mean_phase(values):
    return math.atan2(sum(math.sin(v) for v in values),
                      sum(math.cos(v) for v in values))


def quantile(values, fraction):
    values = sorted(values)
    if not values:
        return None
    index = (len(values) - 1) * fraction
    lower = int(index)
    upper = min(lower + 1, len(values) - 1)
    return values[lower] + (values[upper] - values[lower]) * (index - lower)


def distribution(values):
    if not values:
        return dict(count=0)
    return dict(count=len(values), median=statistics.median(values),
                p90=quantile(values, .9), p99=quantile(values, .99),
                maximum=max(values),
                rms=math.sqrt(sum(v*v for v in values) / len(values)))


def velocity_from_previous(a, b, dt):
    damping = DAMPING ** dt
    return [(b[k] - a[k]) * damping / (DRAG_SCALE * (1 - damping))
            for k in range(2)]


def step(position, velocity, target, dt):
    """One native millisecond timestep, preserving acceleration before drag."""
    acceleration = spring(position, target)
    before_drag = [velocity[k] + acceleration[k] * dt for k in range(2)]
    damping = DAMPING ** dt
    return ([position[k] + before_drag[k] * DRAG_SCALE * (1 - damping)
             for k in range(2)], [v * damping for v in before_drag])


def orbit_target(owner_point, radius, phase):
    return [owner_point[0] + radius * math.cos(phase),
            owner_point[1] + radius * math.sin(phase)]


def observations(history, clocks, owner=OWNER):
    """Select free samples using radius and independent surrounding phases.

    This is conditional validation of free-orbit segments, not proof that no
    other motion model can explain the recording. No candidate supplies its
    own validation phase: anchors exclude its surrounding two ticks.
    """
    rows, groups = [], defaultdict(list)
    for handle, a, b, c, dt0, dt1 in triplets(history, clocks, owner):
        if b['petal']['type'] not in FREE_TYPES:
            continue
        _, _, _, target = invert(a, b, c, dt0, dt1)
        if target is None:
            continue
        radius = math.dist(target, b['ownerPoint'])
        nearest = min(RADII, key=lambda r: abs(r - radius))
        if abs(radius - nearest) > .025:
            continue
        theta = math.atan2(target[1] - b['ownerPoint'][1],
                           target[0] - b['ownerPoint'][0])
        row = dict(handle=handle, tick=b['tick'], type=b['petal']['type'],
                   R=nearest, phi=theta - SPEED * clocks[c['tick']] / 1000,
                   theta=theta, target=target, radiusResidual=radius - nearest,
                   dt0=dt0, dt1=dt1, a=a, b=b, c=c)
        rows.append(row)
        groups[handle, nearest].append(row)
    selected = []
    for values in groups.values():
        for row in values:
            nearby = [v for v in values if 3 <= abs(v['tick'] - row['tick']) <= 25]
            if len(nearby) < 4:
                continue
            phase = mean_phase([v['phi'] for v in nearby])
            if max(abs(phase_delta(v['phi'], phase)) for v in nearby) > PHASE_TOLERANCE:
                continue
            if abs(phase_delta(row['phi'], phase)) > PHASE_TOLERANCE:
                continue
            selected.append(row | dict(independentPhi=phase,
                independentTarget=orbit_target(row['b']['ownerPoint'], row['R'],
                    phase + SPEED * clocks[row['c']['tick']] / 1000)))
    return dict(rows=rows, selected=selected, groups=dict(groups))


def stable_runs(selected, clocks):
    groups, result = defaultdict(list), []
    for row in selected:
        groups[row['handle'], row['R']].append(row)
    for rows in groups.values():
        run = []
        for row in rows + [None]:
            if row is None or run and row['tick'] != run[-1]['tick'] + 1:
                if (len(run) >= 30 and
                        clocks[run[-1]['c']['tick']] - clocks[run[0]['c']['tick']] > 1000):
                    result.append(run)
                run = []
            if row is not None:
                run.append(row)
    return result


def angular_speed(runs, clocks):
    slopes = []
    for run in runs:
        times = [(clocks[r['c']['tick']] - clocks[run[0]['c']['tick']]) / 1000
                 for r in run]
        phases = [run[0]['theta']]
        for previous, row in zip(run, run[1:]):
            phases.append(phases[-1] + phase_delta(row['theta'], previous['theta']))
        mean_time, mean_angle = statistics.mean(times), statistics.mean(phases)
        slope = sum((t - mean_time) * (p - mean_angle) for t, p in zip(times, phases))
        slope /= sum((t - mean_time) ** 2 for t in times)
        slopes.append(slope)
    return dict(stableRuns=len(slopes), **(dict(median=statistics.median(slopes),
        minimum=min(slopes), maximum=max(slopes)) if slopes else {}))


def fit_coefficients(selected, clocks):
    """Jointly fit drag, spring strength, speed and unconstrained run phases.

    Positions constrain dragScale*acceleration; fixing the velocity convention
    dragScale=125 is required to quote a separate acceleration coefficient.
    """
    import numpy as np
    from scipy.optimize import least_squares
    from scipy.sparse import lil_matrix

    runs = sorted(stable_runs(selected, clocks), key=len, reverse=True)[:20]
    if not runs:
        raise ValueError('no sufficiently long free runs for the optional fit')
    rows = [(group, row) for group, run in enumerate(runs) for row in run]
    group = np.array([g for g, _ in rows])
    samples = [row for _, row in rows]
    position = np.array([point(r['b']) for r in samples])
    previous_delta = np.array([[r['b'][k] - r['a'][k] for k in ('x', 'y')]
                               for r in samples])
    next_delta = np.array([[r['c'][k] - r['b'][k] for k in ('x', 'y')]
                           for r in samples])
    owner = np.array([r['b']['ownerPoint'] for r in samples])
    radius = np.array([r['R'] for r in samples])
    dt0 = np.array([r['dt0'] for r in samples])
    dt1 = np.array([r['dt1'] for r in samples])
    origin = [clocks[run[0]['c']['tick']] for run in runs]
    times = np.array([(clocks[row['c']['tick']] - origin[g]) / 1000 for g, row in rows])

    def residual(parameters):
        beta, strength, speed = parameters[:3]
        phase = parameters[3:][group] + speed * times
        target = owner + radius[:, None] * np.stack((np.cos(phase), np.sin(phase)), axis=1)
        delta = target - position
        distance = np.linalg.norm(delta, axis=1)
        unit = delta / distance[:, None]
        q0, q1 = np.exp(beta * dt0), np.exp(beta * dt1)
        force = strength * np.clip(distance ** 2 / 900, .01, 5)
        expected = (previous_delta * (q0 * (1 - q1) / (1 - q0))[:, None] +
                    unit * (dt1 * (1 - q1) * force)[:, None])
        return (expected - next_delta).ravel()

    sparsity = lil_matrix((len(rows) * 2, 3 + len(runs)), dtype=int)
    sparsity[:, :3] = 1
    for i, g in enumerate(group):
        sparsity[i*2:i*2 + 2, 3 + g] = 1
    initial = [math.log(.99), DRAG_SCALE * .008, 2.49]
    initial += [run[0]['theta'] + .03 for run in runs]
    fitted = least_squares(residual, initial, jac_sparsity=sparsity.tocsr(),
        xtol=1e-12, ftol=1e-12, gtol=1e-12, max_nfev=2000,
        x_scale='jac', tr_options=dict(atol=1e-12, btol=1e-12, maxiter=1000))
    if not fitted.success:
        raise ValueError('optional orbit fit did not converge: ' + fitted.message)
    return dict(sampleCount=len(rows), independentPhases=len(runs),
        dampingPerMs=math.exp(fitted.x[0]),
        dragScaleTimesAcceleration=float(fitted.x[1]),
        accelerationIfDragScale125=float(fitted.x[1] / DRAG_SCALE),
        angularSpeed=float(fitted.x[2]), evaluations=fitted.nfev,
        errors=distribution(np.linalg.norm(fitted.fun.reshape(-1, 2), axis=1).tolist()),
        method='Joint position recurrence fit; no anchor phase fixed. Initial values '
               'damping .99, acceleration .008, speed2.49 and phase perturbation +.03rad.')


def reference(row, clocks):
    keys = ('tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset',
            'health', 'renderFlags', 'writtenFields', 'recordKind', 'ownerPoint')
    return {key: row[key] for key in keys if key in row} | dict(
        position=list(point(row)), serverTimeMs=clocks[row['tick']])


def build_case(name, handle, radius, start, end, history, clocks, groups):
    anchors = [r for r in groups.get((handle, radius), [])
               if start - 50 <= r['tick'] <= end + 50 and
               not start - 2 <= r['tick'] <= end + 2]
    if len(anchors) < 8:
        raise ValueError(f'insufficient external phase anchors for {name}')
    intercept = mean_phase([r['phi'] for r in anchors])
    spread = max(abs(phase_delta(r['phi'], intercept)) for r in anchors)
    if spread > PHASE_TOLERANCE:
        raise ValueError(f'inconsistent external phase anchors for {name}')
    track = history[handle]
    a, b = track[start - 1], track[start]
    velocity = velocity_from_previous(point(a), point(b), clocks[start] - clocks[start - 1])
    result = dict(name=name, handle=handle, petalType=b['petal']['type'],
        rarity=b['petal']['rarity'], petalRadius=b['radius'], orbitRadius=radius,
        orbitSpeed=SPEED, initialVelocity=velocity,
        initialPhase=(intercept + SPEED * clocks[start] / 1000) % math.tau,
        phaseIntercept=intercept, phaseAnchorSpread=spread,
        precedingEndpoint=reference(a, clocks),
        phaseAnchors=[{k: r['b'][k] for k in
            ('tick', 'sequence', 'connection', 'offset', 'endOffset')} |
            dict(ownerPoint=r['b']['ownerPoint'], nextTick=r['c']['tick'],
                 nextServerTimeMs=clocks[r['c']['tick']], inferredTarget=r['target'],
                 radiusResidual=r['radiusResidual']) for r in anchors],
        samples=[reference(track[tick], clocks) for tick in range(start, end + 1)])
    errors = replay_case(result)
    if max(errors) > REPLAY_TOLERANCE:
        raise ValueError(f'{name} replay residual exceeds {REPLAY_TOLERANCE}')
    result.update(maximumReplayPositionError=max(errors),
                  rmsReplayPositionError=math.sqrt(sum(v*v for v in errors) / len(errors)))
    return result


def replay_case(case, *, next_owner=False):
    position = case['samples'][0]['position'].copy()
    velocity = case['initialVelocity'].copy()
    errors = []
    for a, b in zip(case['samples'], case['samples'][1:]):
        dt = b['serverTimeMs'] - a['serverTimeMs']
        phase = case['phaseIntercept'] + case['orbitSpeed'] * b['serverTimeMs'] / 1000
        target = orbit_target((b if next_owner else a)['ownerPoint'], case['orbitRadius'], phase)
        position, velocity = step(position, velocity, target, dt)
        errors.append(math.dist(position, b['position']))
    return errors


def native_step_witness(case):
    a, b = case['samples']
    dt = b['serverTimeMs'] - a['serverTimeMs']
    phase = case['phaseIntercept'] + case['orbitSpeed'] * b['serverTimeMs'] / 1000
    target = orbit_target(a['ownerPoint'], case['orbitRadius'], phase)
    position, velocity = a['position'].copy(), case['initialVelocity'].copy()
    for _ in range(2):
        position, velocity = step(position, velocity, target, dt / 2)
    return dict(handle=case['handle'], tick=a['tick'], dtMs=dt,
                oneStepError=max(replay_case(case)),
                sameTargetTwoHalfStepsError=math.dist(position, b['position']))


def fixture(history, clocks, owner=OWNER, *, digest=EVENTS_SHA256):
    if owner != OWNER:
        raise ValueError('Petal-Attraction-2 fixture requires its recorded owner')
    observed = observations(history, clocks, owner)
    return dict(schema='recording.petal-attraction-2-orbit/1',
        buildHash=BUILD_2026_12_06, source=SOURCE, eventsSha256=digest, owner=owner,
        method='Checked merged endpoints and server monotonic field52. Initial velocity '
               'uses the preceding displacement. Phase anchors exclude the entire replay '
               'interval plus two ticks on either side. Replay preserves position and '
               'velocity continuously; it uses the preceding owner endpoint and next phase. '
               'Unknown compound layouts are rejected, so extraction is bounded.',
        cases=[build_case(*case, history, clocks, observed['groups']) for case in CASES])


def measure(history, clocks, owner=OWNER, *, fit_parameters=False):
    observed = observations(history, clocks, owner)
    selected = observed['selected']
    errors, next_errors, distances = [], [], []
    for row in selected:
        velocity = velocity_from_previous(point(row['a']), point(row['b']), row['dt0'])
        target = row['independentTarget']
        predicted, _ = step(point(row['b']), velocity, target, row['dt1'])
        errors.append(math.dist(predicted, point(row['c'])))
        distances.append(math.dist(target, point(row['b'])))
        shifted = [target[k] + row['c']['ownerPoint'][k] - row['b']['ownerPoint'][k]
                   for k in range(2)]
        predicted, _ = step(point(row['b']), velocity, shifted, row['dt1'])
        next_errors.append(math.dist(predicted, point(row['c'])))
    result = dict(schema='recording.petal-attraction-2-orbit-calibration/1', owner=owner,
        freeAnchors=len(observed['rows']), phaseConsistentFreeSamples=len(selected),
        groups={f'{kind}:{radius}': count for (kind, radius), count in
                sorted(Counter((r['type'], r['R']) for r in selected).items())},
        currentOwnerEndpointErrors=distribution(errors),
        nextOwnerEndpointErrors=distribution(next_errors),
        angularSpeed=angular_speed(stable_runs(selected, clocks), clocks),
        targetDistanceRange=[min(distances), max(distances)] if distances else [],
        model=dict(dampingPerMs=DAMPING, dragScale=DRAG_SCALE, acceleration=.007,
                   distanceScaleSquared=900, minimumFactor=.01, maximumFactor=5,
                   orbitSpeed=SPEED, radii=list(RADII),
                   targetOwnerEndpoint='preceding', targetPhaseEndpoint='next'),
        limitations=[
            'Free-segment selection uses the baseline inversion and external phase checks; '
            'the fit remains conditional on that classification.',
            'Position observations constrain dragScale*acceleration. Values125 and.007 '
            'are individually non-unique under a change in velocity units.',
            'Selected free samples do not reach either clamp threshold '
            '(distance3 and sqrt4500), so they do not independently isolate the clamps.',
            'Health is the captured byte, not a reconstructed durability value.'])
    if CASES[-1][1] in history:
        witness = build_case(*CASES[-1], history, clocks, observed['groups'])
        result['nativeOver45msWitness'] = native_step_witness(witness)
    if fit_parameters:
        result['conditionalParameterFit'] = fit_coefficients(selected, clocks)
    return result


def verify_fixture(motion):
    if motion.get('buildHash') != BUILD_2026_12_06 or motion.get('owner') != OWNER:
        raise ValueError('unexpected recording build or owner')
    report = []
    for case in motion['cases']:
        samples = case['samples']
        start, end = samples[0]['tick'], samples[-1]['tick']
        for a, b in zip(samples, samples[1:]):
            if b['tick'] != a['tick'] + 1 or not 10 < b['serverTimeMs'] - a['serverTimeMs'] < 100:
                raise ValueError(f'nonadjacent or invalid timestep in {case["name"]}')
        for anchor in case['phaseAnchors']:
            if start - 2 <= anchor['tick'] <= end + 2:
                raise ValueError('phase anchor overlaps the replay interval')
        if abs(phase_delta(case['initialPhase'], case['phaseIntercept'] +
                case['orbitSpeed'] * samples[0]['serverTimeMs'] / 1000)) > 1e-10:
            raise ValueError('initial phase disagrees with the independently fitted intercept')
        prior = case['precedingEndpoint']
        velocity = velocity_from_previous(prior['position'], samples[0]['position'],
                                         samples[0]['serverTimeMs'] - prior['serverTimeMs'])
        if math.dist(velocity, case['initialVelocity']) > 1e-10:
            raise ValueError('initial velocity disagrees with the preceding observed endpoint')
        errors = replay_case(case)
        if max(errors) > REPLAY_TOLERANCE:
            raise ValueError(f'{case["name"]} replay residual exceeds {REPLAY_TOLERANCE}')
        report.append(dict(name=case['name'], handle=case['handle'],
            firstTick=start, lastTick=end, steps=len(samples) - 1,
            maximumReplayPositionError=max(errors)))
    result = dict(cases=report, caseCount=len(report), steps=sum(r['steps'] for r in report),
                  maximumReplayPositionError=max(r['maximumReplayPositionError'] for r in report))
    native = next((c for c in motion['cases'] if c['name'] == CASES[-1][0]), None)
    if native:
        result['nativeOver45msWitness'] = native_step_witness(native)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--fixture', type=Path, default=FIXTURE_PATH)
    parser.add_argument('--history-cache', type=Path,
                        help='trusted private extracted-history pickle, never raw packets')
    parser.add_argument('--fit', action='store_true', help='optional NumPy/SciPy joint parameter fit')
    parser.add_argument('--output', type=Path)
    parser.add_argument('--fixture-output', type=Path)
    args = parser.parse_args()
    if args.history_cache:
        import pickle
        with args.history_cache.open('rb') as stream:
            cached = pickle.load(stream)
        history, clocks, owner = cached['history'], cached['clocks'], cached['owner']
        report = measure(history, clocks, owner, fit_parameters=args.fit)
        if args.fixture_output:
            motion = fixture(history, clocks, owner)
            args.fixture_output.write_text(json.dumps(motion, indent=2, allow_nan=False) + '\n')
    else:
        if args.fit or args.fixture_output:
            parser.error('--fit and --fixture-output require --history-cache')
        report = verify_fixture(json.loads(args.fixture.read_text()))
    text = json.dumps(report, indent=2, allow_nan=False) + '\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')


if __name__ == '__main__':
    main()

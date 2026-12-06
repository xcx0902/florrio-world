#!/usr/bin/env python3
"""Measure Sewers attraction boundaries and export small raw motion witnesses.

The optional history cache only saves decoding time. The default reads the original
events.ndjson and reconstructs the same first-life entity histories.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
import bisect
from collections import Counter, defaultdict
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
from tools.recording.audit.sewers_physics import (
    OWNER, SOCKETS, extract, invert, point, triplets,
)
from tools.recording.versions import BUILD_2026_12_04

FREE_TYPES = {40, 49, 55, 62, 68, 69, 105}
START_TICK, END_TICK = 3679411, 3691610
FORCE_TOLERANCE = .000015
CONTACT_TOLERANCE = .05


def alive(row):
    return row and row.get('health', 0) > 0 and not row.get('renderFlags', 0) & 1


def spring(position, target):
    distance = math.dist(position, target)
    if distance == 0:
        return [0., 0.]
    magnitude = .007 * min(5, max(.01, distance * distance / 900))
    return [(target[k] - position[k]) / distance * magnitude for k in range(2)]


def phase_delta(a, b):
    return (a - b + math.pi) % math.tau - math.pi


def provenance(row, clocks):
    return {k: row[k] for k in (
        'tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset',
        'health', 'renderFlags', 'ownerPoint',
    )} | dict(position=point(row), serverTimeMs=clocks[row['tick']])


def observations(history, clocks):
    triples = list(triplets(history, clocks))
    mob_histories = {i: rows for i, rows in history.items()
                     if 'mob' in next(iter(rows.values()), {})}
    anchors = defaultdict(list)
    for handle, a, b, c, dt0, dt1 in triples:
        if b['petal']['type'] not in FREE_TYPES:
            continue
        _, _, _, target = invert(a, b, c, dt0, dt1)
        if target is None:
            continue
        radius = math.dist(target, b['ownerPoint'])
        nominal = min((40, 65), key=lambda r: abs(r - radius))
        if abs(radius - nominal) > .04:
            continue
        phi = math.atan2(target[1] - b['ownerPoint'][1],
                         target[0] - b['ownerPoint'][0]) - 2.5 * clocks[c['tick']] / 1000
        anchors[handle].append(dict(tick=b['tick'], radius=nominal, phi=phi,
                                    radiusResidual=radius - nominal))

    # A mob can omit a sparse update while still present. Candidate discovery uses
    # at most three ticks of state carry, but formal boundary witnesses below
    # additionally require exact live records at both force-evaluation endpoints.
    by_tick, live_exact = {}, defaultdict(list)
    indexed_mobs = [(i, sorted(rows), rows) for i, rows in mob_histories.items()]
    for i, rows in mob_histories.items():
        for tick, row in rows.items():
            if alive(row):
                live_exact[tick].append((i, row))
    for tick in clocks:
        candidates = []
        for handle, ticks, rows in indexed_mobs:
            index = bisect.bisect_right(ticks, tick) - 1
            if index >= 0 and tick - ticks[index] <= 3 and alive(rows[ticks[index]]):
                candidates.append((handle, rows[ticks[index]]))
        by_tick[tick] = candidates

    rows = []
    for handle, a, b, c, dt0, dt1 in triples:
        free = anchors.get(handle)
        if not free:
            continue
        ticks = [r['tick'] for r in free]
        index = bisect.bisect_left(ticks, b['tick'])
        nearest = min(free[max(0, index - 1):index + 1],
                      key=lambda r: abs(r['tick'] - b['tick']))
        phase_distance = abs(nearest['tick'] - b['tick'])
        if phase_distance > 30:
            continue
        phase = nearest['phi'] + 2.5 * clocks[c['tick']] / 1000
        orbit = [b['ownerPoint'][k] + nearest['radius'] * f(phase)
                 for k, f in enumerate((math.cos, math.sin))]
        velocity, acceleration, magnitude, _ = invert(a, b, c, dt0, dt1)
        free_residual = math.dist(spring(point(b), orbit), acceleration)
        candidates = []
        for mob_handle, mob in by_tick[b['tick']]:
            owner_edge = math.dist(b['ownerPoint'], point(mob)) - mob['radius']
            if owner_edge > 250 or math.dist(point(b), point(mob)) < 1:
                continue
            candidates.append(dict(handle=mob_handle, type=mob['mob']['type'],
                radius=mob['radius'], ownerEdge=owner_edge,
                orbitEdge=math.dist(orbit, point(mob)) - mob['radius'],
                petalEdge=math.dist(point(b), point(mob)) - mob['radius'],
                residual=math.dist(spring(point(b), point(mob)), acceleration),
                point=point(mob)))
        if not candidates:
            continue
        best = min(candidates, key=lambda r: r['residual'])
        mode = 'free' if free_residual < FORCE_TOLERANCE else 'unknown'
        if best['residual'] < FORCE_TOLERANCE and best['residual'] * 2 < free_residual:
            mode = 'mob'
        minimum_gap = min((math.dist(point(p), point(m)) - p['radius'] - m['radius']
                           for p in (a, b, c) for _, m in live_exact[p['tick']]),
                          default=None)
        rows.append(dict(handle=handle, tick=b['tick'], type=b['petal']['type'],
            mode=mode, freeResidual=free_residual, acceleration=acceleration,
            magnitude=magnitude, initialVelocity=velocity, orbitRadius=nearest['radius'],
            orbit=orbit, phaseDistance=phase_distance, phaseAnchorTick=nearest['tick'],
            mob=best, candidates=candidates, triplet=(a, b, c),
            minimumLiveMobGap=minimum_gap))
    return rows, anchors


def exact_live_target(history, candidate, row):
    target = history[candidate['handle']]
    return all(alive(target.get(tick)) for tick in (row['tick'], row['tick'] + 1))


def witness(row, candidate, history, clocks):
    return dict(handle=row['handle'], tick=row['tick'], mode=row['mode'],
        orbitRadius=row['orbitRadius'], phaseDistanceTicks=row['phaseDistance'],
        phaseAnchorTick=row['phaseAnchorTick'], freeForceResidual=row['freeResidual'],
        target=candidate, minimumLiveMobGap=row['minimumLiveMobGap'],
        samples=[provenance(q, clocks) | {
            'target': provenance(history[candidate['handle']][q['tick']], clocks)
                if q['tick'] in history[candidate['handle']] else None,
        } for q in row['triplet']])


def boundaries(rows, history, clocks):
    groups = defaultdict(dict)
    for row in rows:
        groups[row['handle']][row['tick']] = row
    acquisitions = [r for values in groups.values() for tick, r in values.items()
                    if r['mode'] == 'mob' and values.get(tick - 1, {}).get('mode') == 'free']
    result = []
    for radius in (40, 65):
        eligible = [r for r in rows if r['type'] == 68 and r['phaseDistance'] <= 4
                    and r['orbitRadius'] == radius]
        acquired = [r for r in acquisitions if r in eligible
                    and exact_live_target(history, r['mob'], r)]
        free = [(r, candidate) for r in eligible if r['mode'] == 'free'
                for candidate in r['candidates'] if exact_live_target(history, candidate, r)]
        clean_acquired = [r for r in acquired if r['minimumLiveMobGap'] is not None
                          and r['minimumLiveMobGap'] > CONTACT_TOLERANCE]
        clean_free = [(r, c) for r, c in free if r['minimumLiveMobGap'] is not None
                      and r['minimumLiveMobGap'] > CONTACT_TOLERANCE]
        lower = max(clean_acquired, key=lambda r: r['mob']['orbitEdge'])
        upper, upper_candidate = min(clean_free, key=lambda pair: pair[1]['orbitEdge'])
        result.append(dict(orbitRadius=radius,
            formalAcquisitions=len(acquired), formalFreeCandidateObservations=len(free),
            contactScreenedAcquisitions=len(clean_acquired),
            contactScreenedFreeCandidateObservations=len(clean_free),
            maxAcquiredOrbitEdge=lower['mob']['orbitEdge'],
            minFreeOrbitEdge=upper_candidate['orbitEdge'],
            supportedConvenientConstant=27 if radius == 40 else 34.5,
            acquiredWitness=witness(lower, lower['mob'], history, clocks),
            freeWitness=witness(upper, upper_candidate, history, clocks)))
    return result, groups


def local_phase(handle, radius, start, end, anchors):
    nearby = [r for r in anchors[handle] if r['radius'] == radius
              and start - 12 <= r['tick'] <= end + 12]
    mean = math.atan2(sum(math.sin(r['phi']) for r in nearby),
                      sum(math.cos(r['phi']) for r in nearby))
    spread = max(abs(phase_delta(r['phi'], mean)) for r in nearby)
    if len(nearby) < 2 or spread > .001:
        raise ValueError(f'unstable local orbit phase for {handle}: {nearby}')
    return mean, dict(maxResidualRadians=spread, anchors=[dict(
        tick=r['tick'], interceptRadians=r['phi'] % math.tau,
        inferredRadiusResidual=r['radiusResidual']) for r in nearby])


def replay_case(name, handle, start, end, target_handle, radius, groups, history, clocks, anchors,
                initial_acquisition_tick=None):
    values, track, target = groups[handle], history[handle], history[target_handle]
    intercept, phase_fit = local_phase(handle, radius, start, end, anchors)
    a, b = track[start - 1], track[start]
    dt0 = clocks[start] - clocks[start - 1]
    damping = .992 ** dt0
    velocity = [(b[k] - a[k]) * damping / (125 * (1 - damping)) for k in ('x', 'y')]
    position, replay_velocity, maximum_error = list(point(b)), velocity.copy(), 0.
    samples = []
    for tick in range(start, end + 1):
        row = track[tick]
        sample = provenance(row, clocks) | dict(target=provenance(target[tick], clocks))
        if tick < end:
            observed = values[tick]
            if observed['mode'] not in ('free', 'mob'):
                raise ValueError(f'unclear force in fixture: {handle}/{tick}')
            if observed['minimumLiveMobGap'] <= CONTACT_TOLERANCE:
                raise ValueError(f'contact in fixture: {handle}/{tick}')
            if observed['mode'] == 'mob' and observed['mob']['handle'] != target_handle:
                raise ValueError(f'unexpected target in fixture: {handle}/{tick}')
            phase = intercept + 2.5 * clocks[tick + 1] / 1000
            orbit = [row['ownerPoint'][k] + radius * f(phase)
                     for k, f in enumerate((math.cos, math.sin))]
            destination = point(target[tick]) if observed['mode'] == 'mob' else orbit
            expected_force = spring(point(row), destination)
            sample.update(expectedMode=observed['mode'],
                expectedTarget=target_handle if observed['mode'] == 'mob' else None,
                orbitTarget=orbit, acceleration=observed['acceleration'],
                forceResidual=math.dist(expected_force, observed['acceleration']),
                ownerEdge=math.dist(row['ownerPoint'], point(target[tick])) - target[tick]['radius'],
                orbitEdge=math.dist(orbit, point(target[tick])) - target[tick]['radius'],
                minimumLiveMobGap=observed['minimumLiveMobGap'])
            dt = clocks[tick + 1] - clocks[tick]
            z = .992 ** dt
            acceleration = spring(position, destination)
            replay_velocity = [replay_velocity[k] + acceleration[k] * dt for k in range(2)]
            position = [position[k] + replay_velocity[k] * 125 * (1 - z) for k in range(2)]
            replay_velocity = [v * z for v in replay_velocity]
            maximum_error = max(maximum_error, math.dist(position, point(track[tick + 1])))
        samples.append(sample)
    return dict(name=name, handle=handle, petalType=b['petal']['type'],
        rarity=b['petal']['rarity'], petalRadius=b['radius'], orbitRadius=radius,
        targetHandle=target_handle, targetType=target[start]['mob']['type'],
        targetRadius=target[start]['radius'], initialVelocity=velocity,
        initialPhase=(intercept + 2.5 * clocks[start] / 1000) % math.tau,
        initialTarget=target_handle if values[start]['mode'] == 'mob' else None,
        initialAcquisitionTick=initial_acquisition_tick,
        initialHoldRemainingMs=(200 - (clocks[start] - clocks[initial_acquisition_tick + 1])
                                if initial_acquisition_tick is not None else 0),
        precedingEndpoint=provenance(a, clocks), phaseFit=phase_fit,
        maximumReplayPositionError=maximum_error, samples=samples)


def audit(history, clocks, counts, digest):
    rows, anchors = observations(history, clocks)
    gates, groups = boundaries(rows, history, clocks)
    cases = [replay_case(*spec[:6], groups, history, clocks, anchors,
                        initial_acquisition_tick=spec[6]) for spec in (
        ('defend-free-acquire-hold', 44960981, 3681930, 3681934, 48733010, 40, None),
        ('neutral-free-acquire', 46994522, 3684272, 3684275, 43893497, 65, None),
        ('held-target-release', 45027361, 3684493, 3684496, 38576173, 65, 3684487),
    )]
    retention = []
    for handle, target, ticks in ((45027361, 38576173, (3684493, 3684494, 3684495)),
                                   (45856638, 49254088, (3682256, 3682257, 3682258))):
        for tick in ticks:
            row = groups[handle][tick]
            mob = history[target][tick]
            candidate = dict(handle=target, type=mob['mob']['type'], radius=mob['radius'],
                point=point(mob), ownerEdge=math.dist(history[handle][tick]['ownerPoint'], point(mob)) - mob['radius'],
                orbitEdge=math.dist(row['orbit'], point(mob)) - mob['radius'],
                petalEdge=math.dist(point(history[handle][tick]), point(mob)) - mob['radius'],
                residual=math.dist(spring(point(history[handle][tick]), point(mob)), row['acceleration']))
            retention.append(witness(row, candidate, history, clocks))
    report = dict(schema='world.sewers-attraction-audit/1', buildHash=BUILD_2026_12_04,
        recording='data/local/recording/Sewers', eventsSha256=digest, owner=OWNER,
        tickRange=[START_TICK, END_TICK], decoderCounts=counts,
        classifiedTriplets=len(rows), modes=dict(Counter(r['mode'] for r in rows)),
        forceToleranceUnitsPerMillisecondSquared=FORCE_TOLERANCE,
        boundaryMaximumPhaseAnchorDistanceTicks=4,
        contactMinimumEndpointGapUnits=CONTACT_TOLERANCE,
        acquisitionBoundaries=gates,
        historicalOwnerDistanceCoincidence=dict(lowerExclusive=191.69738251546647,
            upperInclusive=203.7983688312282,
            supersededBy='Desert timed-hold audit; this is not a universal distance gate'),
        retentionAndExceptionWitnesses=retention,
        fixtureReplayErrors={case['name']: case['maximumReplayPositionError'] for case in cases},
        limitations=[
            'Acquisition boundaries concern Ultra Talisman in this Sewers loadout only.',
            'No attack orbit or arbitrary-radius interpolation is identified.',
            'Nearest free phase anchors are limited to four ticks for formal boundaries; fixtures use short local phase fits.',
            'Contact screening checks all known live mob endpoint positions; unseen state and between-endpoint impacts remain possible.',
            'The old 200-unit owner-distance interpretation is superseded by docs/recording/desert-physics.md: release occurs about200ms after acquisition.',
            '45856638 releases living Fly49254088 about221ms after its first observed acquisition, at owner edge79.3146, then reacquires it; this is compatible with the timed hold.',
            'Lentil release bonuses and multi-target ranking are not isolated here.',
            'The existing Garden three-Mythic-Lentil defend cutoff171 is separate evidence and remains valid.',
        ])
    fixture = dict(schema='recording.sewers-attraction-motion/1', buildHash=BUILD_2026_12_04,
        source='data/local/recording/Sewers', eventsSha256=digest,
        units=dict(position='world units', velocity='world units/ms', time='ms'),
        method='Raw merged endpoints and server clocks. Initial velocity is inferred from the preceding endpoint. '
               'Each case uses a short local fit of free-orbit phase, omega2.5rad/s, and the measured .992/ms spring. '
               'expectedTarget describes the force during the step from this endpoint to the next. '
               'The owner center and moving target position are sampled at the current endpoint; orbit phase advances to the next clock. '
               'Cases stop before ambiguous/contact forces. The initial held case includes the remaining time since '
               'its observed acquisition, rather than manufacturing a fresh lock at the fixture boundary.',
        cases=cases)
    return report, fixture


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers')
    parser.add_argument('--history-cache', type=Path, help='Optional trusted local decode cache')
    parser.add_argument('--decoded-cache', type=Path, help='Optional trusted local world frame cache')
    parser.add_argument('--output', type=Path, default=ROOT / 'docs/recording/evidence/sewers-attraction.json')
    parser.add_argument('--fixture-output', type=Path, default=ROOT / 'tests/recording/fixtures/sewers-attraction-motion.json')
    args = parser.parse_args()
    digest = hashlib.sha256((args.recording / 'events.ndjson').read_bytes()).hexdigest()
    if args.history_cache:
        history, clocks, counts = pickle.load(args.history_cache.open('rb'))
    else:
        frames = pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else decoded_frames(
            read_events(args.recording), build=BUILD_2026_12_04)
        frames = [f for f in frames if f.get('connection') in SOCKETS
                  and START_TICK <= f.get('world', {}).get('tick', -1) < END_TICK]
        history, clocks, counts = extract(frames)
    report, fixture = audit(history, clocks, counts, digest)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.fixture_output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    args.fixture_output.write_text(json.dumps(fixture, indent=2) + '\n')
    print(json.dumps(dict(boundaries=[{k: r[k] for k in (
        'orbitRadius', 'contactScreenedAcquisitions', 'contactScreenedFreeCandidateObservations',
        'maxAcquiredOrbitEdge', 'minFreeOrbitEdge')} for r in report['acquisitionBoundaries']],
        fixtureReplayErrors=report['fixtureReplayErrors']), indent=2))


if __name__ == '__main__':
    main()

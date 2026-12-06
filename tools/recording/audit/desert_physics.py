#!/usr/bin/env python3
"""Audit Desert orbit/attraction using checked records and native server clocks.

Caches are optional private pickle files, never evidence in their own right.
Run desert_petal.py first: its hashed equipment/talent timeline is an
explicit input. Petal-Attraction-2 is deliberately outside this investigation.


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
import statistics
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.desert_boundary import OWNER, extract_checked
from tools.recording.audit.desert_mob import CONNECTIONS
from tools.recording.audit.desert_petal import exports
from tools.recording.audit.sewers_attraction import alive, phase_delta, spring
from tools.recording.audit.sewers_physics import invert, point, triplets
from tools.recording.versions import BUILD_2026_12_04

# Ordinary, single-target spring petals actually present in this recording.
FREE_TYPES = {2, 22, 28, 40, 49, 55, 62, 64, 68, 105, 113}
FORCE_TOLERANCE = .000015
CONTACT_GAP = .1
TIMED_CASES = (
    # Stop after the first free step. Later endpoints would overlap a frozen
    # target substitute, although the real Scorpion has already moved away.
    ('attack-retract-held-release', 38276177, 3758990, 3759001, 38801815, 3758992, 3759000),
    ('third-eye-held-release-a', 39005371, 3764808, 3764821, 37981213, 3764810, 3764818),
    ('third-eye-held-release-b', 32094235, 3764972, 3764985, 11813853, 3764974, 3764982),
)


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(samples=0)
    return dict(samples=len(values), minimum=values[0], median=statistics.median(values),
                p90=values[int((len(values) - 1) * .9)], maximum=values[-1])


def reference(row, clocks):
    return {key: row[key] for key in ('tick', 'sequence', 'connection', 'relativeMs',
            'offset', 'endOffset', 'health', 'renderFlags') if key in row} | dict(
                position=point(row), serverTimeMs=clocks[row['tick']])


class Equipment:
    def __init__(self, report):
        self.client = exports()
        self.rows = report['equipmentChanges']
        self.ticks = [r['tick'] for r in self.rows]
        self.talents = report['talentChanges']
        self.talent_ticks = [r['tick'] for r in self.talents]

    def at(self, tick):
        index = bisect.bisect_right(self.ticks, tick) - 1
        return self.rows[index]['active'] if index >= 0 else {}

    def bonus(self, tick):
        return sum(self.attribute(p, 'PetalAttractionRange')
                   for p in self.at(tick).values() if p['type'] == 113)

    def attribute(self, petal, name):
        tooltip = self.client[petal['type'], petal['rarity']].get('tooltip', [])
        return next((value for key, value in tooltip if key == 'Petal/Attribute/' + name), 0)

    def radius(self, row, owner):
        flags, tick = owner.get('field15', 0) & 3, row['tick']
        if flags & 2:
            return 40
        if not flags & 1:
            return 65
        # Native nonextending petals still retract but do not extend on attack.
        if row['petal']['type'] in {13, 17, 52, 65}:
            return 65
        ti = bisect.bisect_right(self.talent_ticks, tick) - 1
        ids = self.talents[ti]['ids'] if ti >= 0 else []
        reach = 50 * sum(i in ids for i in (65, 66, 67))
        eye = max((self.attribute(p, 'AttackRange') for p in self.at(tick).values()
                   if p['type'] == 43), default=0)
        return 130 + reach + eye + {2: 15, 64: 10}.get(row['petal']['type'], 0)


def live_mobs(history, clocks, frames):
    updates, deleted = defaultdict(list), defaultdict(set)
    for handle, values in history.items():
        for tick, row in values.items():
            if 'mob' in row:
                updates[tick].append((handle, row))
    for frame in frames:
        if frame.get('world', {}).get('epoch') == 1 and frame.get('connection') in CONNECTIONS:
            deleted[frame['world']['tick']].update(frame['world']['deleted'])
    live, by_tick = {}, {}
    for tick in sorted(clocks):
        # A full baseline in a new visibility life supersedes a deletion from
        # an earlier socket snapshot at this same native tick.
        for handle in deleted[tick]:
            live.pop(handle, None)
        for handle, row in updates[tick]:
            live[handle] = row
        by_tick[tick] = {h: r for h, r in live.items() if alive(r) and
                         not r['mob'].get('flags', 0) & 1}
    return by_tick


def free_anchors(history, clocks, equipment):
    anchors = defaultdict(list)
    owners = history[OWNER]
    for handle, a, b, c, dt0, dt1 in triplets(history, clocks, OWNER):
        if b['petal']['type'] not in FREE_TYPES or b['tick'] not in owners:
            continue
        _, _, _, target = invert(a, b, c, dt0, dt1)
        if target is None:
            continue
        radius = equipment.radius(b, owners[b['tick']])
        distance = math.dist(target, b['ownerPoint'])
        if abs(distance - radius) > .035:
            continue
        theta = math.atan2(target[1] - b['ownerPoint'][1], target[0] - b['ownerPoint'][0])
        anchors[handle].append(dict(tick=b['tick'], time=clocks[c['tick']], radius=radius,
            theta=theta, radiusResidual=distance - radius,
            nextOwnerResidual=math.dist(target, c['ownerPoint']) - radius))
    return dict(anchors)


def local_phase(anchors, tick, clocks, radius=None, window=20, independent=True):
    values = [a for a in anchors if abs(a['tick'] - tick) <= window and
              (radius is None or a['radius'] == radius) and
              (not independent or abs(a['tick'] - tick) > 2)]
    if len(values) < 4:
        return None
    fits = []
    for speed in (2.5, .75):
        phases = [a['theta'] - speed * a['time'] / 1000 for a in values]
        phase = math.atan2(sum(map(math.sin, phases)), sum(map(math.cos, phases)))
        spread = max(abs(phase_delta(p, phase)) for p in phases)
        fits.append(dict(phase=phase, speed=speed, spread=spread,
                         anchors=[a['tick'] for a in values]))
    best = min(fits, key=lambda f: f['spread'])
    return best if best['spread'] <= .0004 else None


def orbit_point(row, radius, fit, next_time):
    phase = fit['phase'] + fit['speed'] * next_time / 1000
    return [row['ownerPoint'][k] + radius * f(phase)
            for k, f in enumerate((math.cos, math.sin))]


def classify(history, clocks, equipment, anchors, mobs):
    result = defaultdict(dict)
    # Pre-index local anchor windows; do not linearly scan long petal lives.
    anchor_ticks = {h: [a['tick'] for a in rows] for h, rows in anchors.items()}
    for handle, a, b, c, dt0, dt1 in triplets(history, clocks, OWNER):
        tick = b['tick']
        if handle not in anchors or tick < 3732258 or b['petal']['type'] not in {2, 22, 64, 113}:
            continue
        owner = history[OWNER].get(tick)
        if owner is None:
            continue
        radius = equipment.radius(b, owner)
        ats = anchor_ticks[handle]
        nearby = anchors[handle][bisect.bisect_left(ats, tick - 20):
                                 bisect.bisect_right(ats, tick + 20)]
        fit = local_phase(nearby, tick, clocks, radius)
        if fit is None:
            continue
        orbit = orbit_point(b, radius, fit, clocks[c['tick']])
        velocity, acceleration, magnitude, _ = invert(a, b, c, dt0, dt1)
        free_residual = math.dist(spring(point(b), orbit), acceleration)
        candidates = []
        for mh, mob in mobs[tick].items():
            if math.dist(point(b), point(mob)) > 1000 + mob['radius']:
                continue
            candidates.append(dict(handle=mh, type=mob['mob']['type'], point=point(mob),
                radius=mob['radius'], age=tick - mob['tick'],
                ownerEdge=math.dist(b['ownerPoint'], point(mob)) - mob['radius'],
                orbitEdge=math.dist(orbit, point(mob)) - mob['radius'],
                petalEdge=math.dist(point(b), point(mob)) - mob['radius'],
                residual=math.dist(spring(point(b), point(mob)), acceleration)))
        candidates.sort(key=lambda v: v['residual'])
        matching = [v for v in candidates if v['residual'] < FORCE_TOLERANCE * 3]
        mode = ('ambiguous-free-mob' if matching else 'free') \
            if free_residual < FORCE_TOLERANCE else 'unknown'
        if free_residual >= FORCE_TOLERANCE and candidates and candidates[0]['residual'] < FORCE_TOLERANCE and \
                candidates[0]['residual'] * 2 < free_residual:
            mode = 'mob' if len(matching) == 1 else 'ambiguous-mob'
        gap = min((math.dist(point(p), point(m)) - p['radius'] - m['radius']
                   for p in (a, b, c) for m in mobs[p['tick']].values()), default=10000)
        result[handle][tick] = dict(handle=handle, tick=tick, type=b['petal']['type'],
            radius=radius, bonus=equipment.bonus(tick), orbit=orbit, phaseFit=fit,
            mode=mode, freeResidual=free_residual, matchingMobCount=len(matching),
            candidates=candidates, gap=gap, velocity=velocity, acceleration=acceleration,
            dt0=dt0, dt1=dt1)
    return dict(result)


def stable_target(candidate, tick, mobs):
    rows = [mobs.get(t, {}).get(candidate['handle']) for t in range(tick - 1, tick + 3)]
    return all(rows) and len({r.get('health') for r in rows}) == 1 and \
        all(r['mob']['type'] in {2, 10, 22} for r in rows)


def compact_witness(row, candidate, history, clocks):
    tick, handle = row['tick'], row['handle']
    return dict(handle=handle, tick=tick, mode=row['mode'], radius=row['radius'],
        lentilBonus=row['bonus'], baseEdge=candidate['orbitEdge'] - row['bonus'],
        target=candidate, phaseFit=row['phaseFit'], minimumLiveMobGap=row['gap'],
        freeResidual=row['freeResidual'], matchingMobCount=row['matchingMobCount'],
        samples=[reference(history[handle][t], clocks) for t in (tick - 1, tick, tick + 1)])


def boundaries(groups, history, clocks, mobs, equipment):
    output = []
    for radius in (40, 65, 280, 295, 370, 385):
        acquired, free = [], []
        for handle, values in groups.items():
            for tick, row in values.items():
                if row['radius'] != radius or row['gap'] <= CONTACT_GAP or \
                        row['phaseFit']['speed'] != 2.5 or \
                        min(abs(tick - t) for t in equipment.ticks) < 70:
                    continue
                if row['mode'] == 'mob' and values.get(tick - 1, {}).get('mode') == 'free':
                    candidate = row['candidates'][0]
                    if stable_target(candidate, tick, mobs):
                        acquired.append((candidate['orbitEdge'] - row['bonus'], row, candidate))
                if row['mode'] == 'free':
                    for candidate in row['candidates']:
                        if stable_target(candidate, tick, mobs):
                            free.append((candidate['orbitEdge'] - row['bonus'], row, candidate))
        formula = 27 * math.sqrt(radius / 40)
        # Preserve every counterexample. These are conditional witnesses, not
        # an assertion that the threshold alone explains every classified step.
        contradictory = [p for p in acquired if p[0] > formula] + \
                        [p for p in free if p[0] < formula]
        outside_tolerance = [p for p in contradictory if abs(p[0] - formula) > .15]
        lower = max(acquired, key=lambda p: p[0], default=None)
        upper = min(free, key=lambda p: p[0], default=None)
        output.append(dict(orbitRadius=radius, fittedBaseRange=formula,
            acquiredSamples=len(acquired), freeCandidateSamples=len(free),
            maximumAcquiredWitness=compact_witness(lower[1], lower[2], history, clocks) if lower else None,
            minimumFreeWitness=compact_witness(upper[1], upper[2], history, clocks) if upper else None,
            exactFormulaViolationCount=len(contradictory),
            formulaViolationOverPoint15Count=len(outside_tolerance),
            counterexamples=[compact_witness(p[1], p[2], history, clocks)
                             for p in sorted(contradictory, key=lambda p: abs(p[0] - formula),
                                             reverse=True)[:8]]))
    return output


def advance(position, velocity, target, dt):
    force, z = spring(position, target), .992 ** dt
    pre = [velocity[k] + force[k] * dt for k in range(2)]
    return ([position[k] + pre[k] * 125 * (1 - z) for k in range(2)],
            [v * z for v in pre])


def replay_case(name, handle, start, end, history, clocks, equipment, anchors,
                mobs, target_handle=None, acquire=None, release=None):
    track = history[handle]
    nearby = [a for a in anchors[handle] if start - 30 <= a['tick'] <= end + 30 and
              not start - 2 <= a['tick'] <= end + 2]
    fit = local_phase(nearby, (start + end) // 2, clocks, window=60, independent=False)
    if fit is None:
        raise ValueError(f'No independent stable phase for {name}')
    a, b = track[start - 1], track[start]
    z = .992 ** (clocks[start] - clocks[start - 1])
    velocity = [(b[k] - a[k]) * z / (125 * (1 - z)) for k in ('x', 'y')]
    position, replay_velocity, error = list(point(b)), velocity.copy(), 0.
    samples = []
    for tick in range(start, end + 1):
        row = track[tick]
        radius = equipment.radius(row, history[OWNER][tick])
        sample = reference(row, clocks) | dict(ownerPoint=row['ownerPoint'],
            actions=history[OWNER][tick].get('field15', 0) & 3, orbitRadius=radius)
        target = mobs[tick].get(target_handle) if target_handle else None
        if target_handle and target is None:
            raise ValueError(f'Target absent for {name}/{tick}')
        if target:
            sample['target'] = reference(target, clocks) | dict(stateCarriedToTick=tick)
        if tick < end:
            orbit = orbit_point(row, radius, fit, clocks[tick + 1])
            held = target_handle is not None and acquire <= tick < release
            destination = point(target) if held else orbit
            previous = track[tick - 1]
            _, acceleration, _, _ = invert(previous, row, track[tick + 1],
                clocks[tick] - clocks[tick - 1], clocks[tick + 1] - clocks[tick])
            residual = math.dist(spring(point(row), destination), acceleration)
            gap = min((math.dist(point(p), point(m)) - p['radius'] - m['radius']
                       for p in (previous, row, track[tick + 1])
                       for m in mobs[p['tick']].values()), default=10000)
            if residual >= FORCE_TOLERANCE or gap <= CONTACT_GAP:
                raise ValueError(f'Unclear/contact force for {name}/{tick}: {residual}, {gap}')
            position, replay_velocity = advance(position, replay_velocity, destination,
                                                clocks[tick + 1] - clocks[tick])
            error = max(error, math.dist(position, point(track[tick + 1])))
            sample.update(expectedTarget=target_handle if held else None,
                orbitTarget=orbit, forceResidual=residual, minimumLiveMobGap=gap,
                targetDistance=math.dist(point(row), destination))
            if target:
                alternatives = [(mh, math.dist(spring(point(row), point(mob)), acceleration))
                    for mh, mob in mobs[tick].items() if mh != target_handle and
                    math.dist(point(row), point(mob)) < 1000 + mob['radius']]
                sample.update(ownerEdge=math.dist(row['ownerPoint'], point(target)) - target['radius'],
                    orbitEdge=math.dist(orbit, point(target)) - target['radius'],
                    freeForceResidual=math.dist(spring(point(row), orbit), acceleration),
                    targetForceResidual=math.dist(spring(point(row), point(target)), acceleration),
                    nearestAlternativeForceResidual=min((v for _, v in alternatives), default=None))
        samples.append(sample)
    result = dict(name=name, handle=handle, petalType=b['petal']['type'],
        rarity=b['petal']['rarity'], petalRadius=b['radius'],
        initialVelocity=velocity,
        initialPhase=(fit['phase'] + fit['speed'] * clocks[start] / 1000) % math.tau,
        angularSpeed=fit['speed'], lentilBonus=equipment.bonus(start),
        phaseFit=fit, precedingEndpoint=reference(a, clocks), samples=samples,
        maximumReplayPositionError=error, targetHandle=target_handle)
    if target_handle is None and end == start + 1:
        destination, dt = samples[0]['orbitTarget'], clocks[end] - clocks[start]
        n = math.ceil(dt / 45)
        subdivided, sub_velocity = list(point(b)), velocity.copy()
        for _ in range(n):
            subdivided, sub_velocity = advance(subdivided, sub_velocity, destination, dt / n)
        snapped = list(point(b))
        gap = math.dist(snapped, destination)
        if gap > 400:
            fraction = (gap - 160) * -math.expm1(-20 * dt / 1000) / gap
            snapped = [snapped[k] + (destination[k] - snapped[k]) * fraction for k in range(2)]
        legacy_velocity = velocity.copy()
        for _ in range(n):
            snapped, legacy_velocity = advance(snapped, legacy_velocity, destination, dt / n)
        result['counterfactuals'] = dict(dtMs=dt, substeps=n,
            oldSubdivisionPositionError=math.dist(subdivided, point(track[end])),
            oldSnapAndSubdivisionPositionError=math.dist(snapped, point(track[end])))
    if target_handle:
        target = mobs[start][target_handle]
        result.update(targetType=target['mob']['type'], targetRadius=target['radius'],
            acquireTick=acquire, releaseTick=release,
            lastHeldElapsedMs=clocks[release] - clocks[acquire + 1],
            firstFreeElapsedMs=clocks[release + 1] - clocks[acquire + 1])
    return result


def audit(history, clocks, counts, frames, equipment_report, digest):
    equipment = Equipment(equipment_report)
    mobs = live_mobs(history, clocks, frames)
    anchors = free_anchors(history, clocks, equipment)
    groups = classify(history, clocks, equipment, anchors, mobs)
    cases = [replay_case(*spec[:4], history, clocks, equipment, anchors, mobs,
                         target_handle=spec[4], acquire=spec[5], release=spec[6])
             for spec in TIMED_CASES]
    # Independent local phase fits predict the held-out middle update. Choose
    # explicit counterfactuals to the old dt subdivision and stretched snap.
    selected = set()
    for name, predicate in (
        ('native-step-over-45ms', lambda r: r['dt1'] > 45),
        ('stretched-orbit-return', lambda r: math.dist(
            point(history[r['handle']][r['tick']]), r['orbit']) > 400),
        ('slow-orbit-control', lambda r: r['phaseFit']['speed'] == .75),
    ):
        choices = [r for values in groups.values() for r in values.values()
                   if r['mode'] == 'free' and r['gap'] > CONTACT_GAP and predicate(r)]
        choices.sort(key=lambda r: r['freeResidual'])
        for row in choices:
            key = row['handle'], row['tick']
            if key in selected:
                continue
            try:
                case = replay_case(name, row['handle'], row['tick'], row['tick'] + 1,
                    history, clocks, equipment, anchors, mobs)
            except (ValueError, KeyError):
                continue
            # The long local fit and the independent short fit must agree.
            if abs(case['angularSpeed'] - row['phaseFit']['speed']) > .001:
                continue
            cases.append(case)
            selected.add(key)
            break
        else:
            raise ValueError(f'No clean counterfactual witness for {name}')
    radii = defaultdict(list)
    for values in anchors.values():
        for row in values:
            radii[row['radius']].append(row)
    report = dict(schema='world.desert-physics-audit/1', buildHash=BUILD_2026_12_04,
        source='data/local/recording/Desert', eventsSha256=digest, owner=OWNER,
        epoch=1, connections=sorted(CONNECTIONS), decoderCounts=counts,
        clocks=dict(samples=len(clocks), firstTick=min(clocks), lastTick=max(clocks),
            consecutiveDtMs=distribution([clocks[t] - clocks[t - 1] for t in clocks if t - 1 in clocks])),
        spring=dict(acceleration=.007, distanceSquaredDivisor=900, minimumFactor=.01,
            maximumFactor=5, dampingPerMs=.992, dragScale=125,
            ownerEndpoint='current', orbitPhaseEndpoint='next',
            velocityUnits='world units/ms', positionUnits='world units'),
        freeRadiusAnchors={str(r): dict(inferredCurrentOwnerResidual=distribution(
            [a['radiusResidual'] for a in values]), inferredNextOwnerResidual=distribution(
            [a['nextOwnerResidual'] for a in values])) for r, values in sorted(radii.items())},
        classification=dict(samples=sum(map(len, groups.values())),
            modes=dict(Counter(r['mode'] for values in groups.values() for r in values.values())),
            independentPhaseExclusionTicks=2, minimumLocalPhaseAnchors=4,
            maximumLocalPhaseSpreadRadians=.0004, forceTolerance=FORCE_TOLERANCE,
            uniqueMobRunnerUpMinimumResidual=FORCE_TOLERANCE * 3),
        acquisition=dict(formula='27*sqrt(orbitRadius/40)+sum(equipped Lentil export)',
            status='LOCAL-FIT; all screened extrema and counted counterexamples are retained',
            boundaries=boundaries(groups, history, clocks, mobs, equipment)),
        timedHoldWitnesses=[{key: case[key] for key in ('name', 'handle', 'targetHandle',
            'acquireTick', 'releaseTick', 'lastHeldElapsedMs', 'firstFreeElapsedMs',
            'maximumReplayPositionError')} for case in cases if case.get('targetHandle')],
        fixtureReplayErrors={case['name']: case['maximumReplayPositionError'] for case in cases},
        limitations=[
            'No Petal-Attraction-2 data is read or decoded.',
            'Spring constants, radius offsets, acquisition interpolation and hold duration are fits, not recovered server source.',
            'A saturated spring identifies force direction, not a unique target distance. Multiple near-collinear force matches are marked ambiguous.',
            'Acquisition witnesses require unchanged live target health across four ticks and exclude known endpoint contacts and nearby swaps. This does not exclude all between-tick contacts or other hidden state.',
            'Exact and >0.15-unit formula violation counts are both reported. Screened extrema are conditional witnesses, never universal bounds.',
            'The 200ms timer is constrained by discrete release intervals; exact off-by-one scheduling and alternative timer policies remain underdetermined.',
            'Nearest-current-petal-edge ranking among eligible targets remains a local policy.',
            'Carried mob state ends on native deletion; unsupported full layouts and unknown mobs can still limit contact screening.',
            'Lentil bonuses are read from equipped slots, including reloading slots; the recording does not isolate every petal eligibility exception.',
        ])
    fixture = dict(schema='recording.desert-physics-motion/1', source=report['source'],
        buildHash=BUILD_2026_12_04, eventsSha256=digest,
        method='Checked endpoint records; native field85 clocks; preceding-endpoint initial velocity; '
               'independently fitted free phase. expectedTarget refers to the next integration step. '
               'Owner and mob use the current endpoint, phase uses the next clock. '
               'Each full trajectory is replayed without resetting petal position or velocity.',
        cases=cases)
    return report, fixture


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Desert')
    parser.add_argument('--world-cache', type=Path)
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--equipment-evidence', type=Path,
        default=ROOT / 'docs/protocol/evidence/desert-petal-audit.json')
    parser.add_argument('--output', type=Path,
        default=ROOT / 'docs/recording/evidence/desert-physics.json')
    parser.add_argument('--fixture-output', type=Path,
        default=ROOT / 'tests/recording/fixtures/desert-physics-motion.json')
    args = parser.parse_args()
    digest = hashlib.sha256((args.recording / 'events.ndjson').read_bytes()).hexdigest()
    equipment = json.loads(args.equipment_evidence.read_text())
    if equipment['eventsSha256'] != digest:
        raise ValueError('Equipment evidence belongs to different recording bytes')
    frames = pickle.load(args.world_cache.open('rb')) if args.world_cache else decoded_frames(
        read_events(args.recording), build=BUILD_2026_12_04)
    if args.history_cache:
        history, clocks, counts = pickle.load(args.history_cache.open('rb'))
    else:
        history, clocks, diagnostic = extract_checked(frames)
        counts = diagnostic['counts']
    report, fixture = audit(history, clocks, counts, frames, equipment, digest)
    for path, value in ((args.output, report), (args.fixture_output, fixture)):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n')
    print(json.dumps(dict(classification=report['classification'],
        gates=[dict(radius=r['orbitRadius'], acquired=r['acquiredSamples'],
            free=r['freeCandidateSamples'], counterexamples=r['exactFormulaViolationCount'],
            overPoint15=r['formulaViolationOverPoint15Count'],
            lower=r['maximumAcquiredWitness']['baseEdge'] if r['maximumAcquiredWitness'] else None,
            upper=r['minimumFreeWitness']['baseEdge'] if r['minimumFreeWitness'] else None)
            for r in report['acquisition']['boundaries']],
        timers=report['timedHoldWitnesses'], replay=report['fixtureReplayErrors']), indent=2))


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Rebuild Petal-Attraction-2 orbit, attraction and native slot-health evidence.

Decode each socket from its start with the frozen 8446a535 codec, then merge
world records by server tick. Output contains gameplay observations and record
locators only. Unknown entity layouts and opaque reliable bodies are excluded.
"""

from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from copy import deepcopy
import hashlib
import json
import math
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit import attraction2_orbit as orbit
from tools.recording.audit.attraction2_slots import extract_slots
from tools.recording.audit.support import checked_frames
from tools.recording.entities import _following_header, read_value, scan_records, sparse_record
from tools.recording.protocol import DecodeError, Reader
from tools.recording.versions import DEC06

OWNER, CLOCK, DUMMY = 1223863, 32776, 34165
SOURCE = ROOT / orbit.SOURCE
ALIASES = dict(position_x='x', position_y='y', render_flags='renderFlags',
               render_layer='layer', petal_owner='petalOwner', attached_source='attachedSource',
               petal_descriptor='petal', mob_descriptor='mob', flower_flags='flowerFlags')
FIELD_NAMES = {str(number): ALIASES.get(name, name)
               for name, (number, _) in DEC06.entity_fields.items()}
ATTRACTION_CASES = (
    ('corn-long-contact-slot1', 1192001, 165728, 165759, .35),
    ('corn-long-contact-slot0', 1618928, 165735, 165766, .12),
    ('corn-release-and-reacquire', 3253918, 165725, 165792, .12),
    ('corn-long-contact-slot3', 1322961, 165760, 165794, .12),
    ('corn-acquisition-later-life', 3843690, 166690, 166729, .05),
    ('corn-attack-release-slot1', 1323518, 166960, 167000, .12),
    ('corn-attack-release-slot3', 2331056, 167000, 167041, .12),
)


def collect(recording):
    worlds, requests, seen, counts = [], [], set(), Counter()
    names = DEC06.command_names('client-to-server')
    for frame in checked_frames(read_events(recording), build=DEC06, supported=(DEC06,)):
        counts['frames'] += 1
        if frame.get('error') or frame.get('warning'):
            raise DecodeError(f"frame {frame['sequence']}: {frame.get('error', frame.get('warning'))}")
        counts['decoded'] += bool(frame.get('decoded'))
        if 'world' in frame:
            counts['world'] += 1
            if frame['world']['epoch'] == 1:
                worlds.append(frame)
        reliable = frame.get('reliable', {})
        if frame.get('direction') != 'client-to-server' or reliable.get('epoch') != 1:
            continue
        # command_records already checks all preceding payload boundaries.
        # Select only these known gameplay payloads, never authentication.
        for record in reliable.get('records', ()):
            name = names.get(record['command'])
            key = reliable['epoch'], record['sequence']
            if name not in ('input', 'select_loadout', 'equip_from_inventory',
                            'unequip_to_inventory', 'swap_equipment') or \
                    key in seen or 'endOffset' not in record:
                continue
            reader = Reader(bytes.fromhex(reliable['bodyHex']), record['payloadOffset'])
            if name == 'input':
                payload = dict(buttons=reader.varuint(), angle=reader.number('f'),
                    distance=reader.number('f'), control=reader.number('B'), zoom=reader.number('f'))
            else:
                payload = dict(values=[read_value(reader, kind)
                    for kind in DEC06.client_payloads[name]])
            if reader.offset != record['endOffset']:
                raise DecodeError('gameplay command did not consume its checked boundary')
            seen.add(key)
            requests.append(dict(sequence=frame['sequence'], connection=frame['connection'],
                relativeMs=frame['relativeMs'], reliableSequence=record['sequence'],
                command=name, payload=payload))
    return sorted(worlds, key=lambda f: (f['world']['tick'], f['sequence'])), \
        sorted(requests, key=lambda r: r['reliableSequence']), dict(counts)


def extract(frames):
    """Bounded full records plus exact-known-handle sparse records, one epoch."""
    candidates, known = [], {OWNER, CLOCK}
    for frame in frames:
        _, fulls = scan_records(frame['logical'], build=DEC06)
        # All checked full spans protect their embedded owner/reference handles.
        fulls = [r for r in fulls if r.get('followingBoundaryChecked')]
        for row in fulls:
            if row.get('petalOwner') == OWNER or 'mob' in row:
                known.add(row['handle'])
        candidates.append((frame, fulls))
    states, history, clocks = {}, defaultdict(dict), {}
    rows, conflicts, counts = [], [], Counter()
    for frame, fulls in candidates:
        header = frame['world']
        data = frame['logical'][:header['entityEndOffset']]
        spans = sorted((r['offset'], r['endOffset']) for r in fulls)
        starts = [a for a, _ in spans]
        updates = [r | {'kind': 'full'} for r in fulls if r['handle'] in known and
                   any(k in r for k in ('petal', 'mob', 'projectile'))]
        for handle in sorted(known):
            needle = struct.pack('<I', handle)
            offset = data.find(needle, header['entityOffset'])
            while offset >= 0:
                index = bisect_right(starts, offset) - 1
                if index >= 0 and offset < spans[index][1]:
                    offset = data.find(needle, offset + 4)
                    continue
                try:
                    row = sparse_record(data, offset, build=DEC06)
                    if row.get('error'):
                        raise DecodeError(row['error'])
                    _following_header(data, row['endOffset'], DEC06)
                    if any(a < row['endOffset'] and offset < b
                           for a, b in spans[max(0, index):index + 3]):
                        raise DecodeError('sparse record overlaps checked full record')
                    updates.append(row | {'kind': 'sparse'})
                except DecodeError:
                    pass
                offset = data.find(needle, offset + 4)
        for row in sorted(updates, key=lambda r: r['offset']):
            handle, tick = row['handle'], header['tick']
            state = states.setdefault(handle, {})
            locator = {k: frame[k] for k in ('sequence', 'connection', 'relativeMs')}
            row = row | locator | dict(tick=tick)
            rows.append(row)
            if row['kind'] == 'full':
                state.update({k: row[k] for k in ('x', 'y', 'angle', 'radius', 'petal', 'mob',
                    'petalOwner', 'attachedSource') if k in row})
                if 'healthBytes' in row:
                    state['health'] = row['healthBytes'][0]
                if 'styleBytes' in row:
                    state['layer'], state['renderFlags'] = row['styleBytes']
            else:
                for tag, value in row['fields'].items():
                    name = FIELD_NAMES.get(tag, f'field{tag}')
                    if name == 'equipment':
                        state[name] = state.get(name, {}) | value
                    else:
                        state[name] = value
                if handle == CLOCK and '52' in row['fields']:
                    prior = clocks.get(tick)
                    if prior is not None and prior != row['fields']['52']:
                        raise DecodeError('same-tick monotonic clock conflict')
                    clocks[tick] = row['fields']['52']
            counts[row['kind']] += 1
            if 'x' not in state or 'y' not in state:
                continue
            sample = deepcopy(state) | locator | dict(tick=tick, offset=row['offset'],
                endOffset=row['endOffset'], writtenFields=sorted(row.get('fields', {}), key=int),
                recordKind=row['kind'])
            prior = history[handle].get(tick)
            if prior and any(prior.get(k) != sample.get(k)
                             for k in ('x', 'y', 'health', 'renderFlags')):
                conflicts.append(dict(handle=handle, tick=tick))
            history[handle][tick] = sample
    owner_ticks = sorted(history[OWNER])
    for track in history.values():
        for tick, row in track.items():
            index = bisect_right(owner_ticks, tick) - 1
            if index >= 0:
                owner = history[OWNER][owner_ticks[index]]
                row['ownerPoint'] = [owner['x'], owner['y']]
                row['ownerFlags'] = owner.get('flowerFlags', 0)
    if conflicts:
        raise DecodeError('same-tick gameplay coordinate/health conflicts')
    return dict(history=dict(history), clocks=clocks, rows=rows, counts=dict(counts),
                conflicts=conflicts, owner=OWNER)


def replay(case, *, zero_switch_velocity=False, zero_collision_velocity=False, trace=False):
    position, velocity = case['samples'][0]['position'][:], case['initialVelocity'][:]
    target = case['target']['position']
    contact_radius = case['petalRadius'] + case['target']['radius']
    held, until, errors, transitions = False, 0, [], []
    trajectory = [position[:]]
    for previous, current in zip(case['samples'], case['samples'][1:]):
        now = current['serverTimeMs']
        radius = previous['orbitRadius']
        angle = case['phaseIntercept'] + 2.5 * now / 1000
        orbit_point = orbit.orbit_target(previous['ownerPoint'], radius, angle)
        edge = math.dist(orbit_point, target) - case['target']['radius']
        eligible = edge < 27 * math.sqrt(radius / 40) + case['lentilBonus']
        if eligible and (not held or until <= now):
            until = now + 200
        active = eligible or until > now
        if active != held:
            transitions.append(dict(tick=current['tick'], attracted=active, orbitEdge=edge,
                                    holdUntilMs=until, serverTimeMs=now))
            if zero_switch_velocity:
                velocity = [0., 0.]
        held = active
        position, velocity = orbit.step(position, velocity, target if active else orbit_point,
                                       now - previous['serverTimeMs'])
        distance = math.dist(position, target)
        if distance < contact_radius:
            position = [target[k] + (position[k] - target[k]) * contact_radius / distance
                        for k in range(2)]
            if zero_collision_velocity:
                velocity = [0., 0.]
        errors.append(math.dist(position, current['position']))
        trajectory.append(position[:])
    result = dict(maximumPositionError=max(errors), finalPositionError=errors[-1],
                  transitions=transitions)
    if trace:
        result['trajectory'] = trajectory
    return result


def attraction_fixture(history, clocks, selected):
    cases = []
    for name, handle, start, end, tolerance in ATTRACTION_CASES:
        # Free-force phase is measured completely outside the tested interval.
        anchors = [r for r in selected if r['handle'] == handle
                   if not start - 2 <= r['tick'] <= end + 2]
        if len(anchors) < 8:
            raise ValueError(f'not enough independent phase anchors for {name}')
        intercept = orbit.mean_phase([r['phi'] for r in anchors])
        spread = max(abs(orbit.phase_delta(r['phi'], intercept)) for r in anchors)
        if spread > orbit.PHASE_TOLERANCE:
            raise ValueError(f'phase changes outside {name}')
        track, dummy = history[handle], history[DUMMY]
        mob = dummy[min(dummy)]
        samples = []
        for tick in range(start, end + 1):
            row = track[tick]
            flags = row['ownerFlags']
            radius = 40 if flags & 2 else 280 if flags & 1 else 65
            samples.append(orbit.reference(row, clocks) | dict(orbitRadius=radius))
        case = dict(name=name, handle=handle, petalType=25, rarity=6, petalRadius=17,
            lentilBonus=96, orbitSpeed=2.5, initialPhase=(intercept + 2.5 * clocks[start]/1000) % math.tau,
            phaseIntercept=intercept, phaseAnchorSpread=spread,
            phaseAnchors=[dict(tick=r['tick'], sequence=r['b']['sequence'],
                connection=r['b']['connection'], offset=r['b']['offset'],
                endOffset=r['b']['endOffset'], inferredTarget=r['target']) for r in anchors],
            initialVelocity=orbit.velocity_from_previous(orbit.point(track[start - 1]),
                orbit.point(track[start]), clocks[start] - clocks[start - 1]),
            precedingEndpoint=orbit.reference(track[start - 1], clocks),
            target=dict(handle=DUMMY, type=57, rarity=4, radius=75,
                        position=[mob['x'], mob['y']]),
            positionTolerance=tolerance, samples=samples)
        case['replay'] = replay(case)
        if case['replay']['maximumPositionError'] > tolerance:
            raise ValueError(f'{name}: attraction motion exceeds tolerance: {case["replay"]}')
        cases.append(case)
    return dict(schema='recording.petal-attraction-2-attraction/1',
        buildHash=DEC06.build_hash, owner=OWNER, source=orbit.SOURCE,
        eventsSha256=orbit.EVENTS_SHA256, cases=cases)


def sustained_motion(case):
    """Measure captured late-contact endpoints, independently of replay velocity."""
    target = case['target']['position']
    radius = case['petalRadius'] + case['target']['radius']
    transitions = case['replay']['transitions']
    runs = []
    for i, transition in enumerate(transitions):
        if not transition['attracted']:
            continue
        end = transitions[i + 1]['tick'] - 1 if i + 1 < len(transitions) else case['samples'][-1]['tick']
        samples = [r for r in case['samples'] if transition['tick'] <= r['tick'] <= end]
        contacts = [r for r in samples if abs(math.dist(r['position'], target) - radius) < .003]
        if not contacts:
            continue
        late = samples[-8:]
        angles = [math.atan2(r['position'][1] - target[1], r['position'][0] - target[0]) for r in late]
        changes = [orbit.phase_delta(b, a) for a, b in zip(angles, angles[1:])]
        runs.append(dict(acquiredTick=transition['tick'], lastTick=end,
            firstContactTick=contacts[0]['tick'], contactEndpoints=len(contacts),
            attractionDurationMs=samples[-1]['serverTimeMs'] - transition['serverTimeMs'],
            maximumSurfaceGapAfterFirstContact=max(math.dist(r['position'], target) - radius
                for r in samples if r['tick'] >= contacts[0]['tick']),
            lateTickRange=[late[0]['tick'], late[-1]['tick']],
            lateSurfaceGaps=[math.dist(r['position'], target) - radius for r in late],
            lateAngularStepsDegrees=[d * 180 / math.pi for d in changes],
            lateAngularTravelDegrees=sum(changes) * 180 / math.pi))
    return runs


def plot_trajectories(fixture, output):
    """Optional offline plot of captured endpoints and continuous model replay."""
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    from matplotlib.patches import Circle

    cases = {c['handle']: c for c in fixture['cases']}
    colors = {1618928: '#1768ac', 1192001: '#d35b26', 1322961: '#238663'}
    figure, axes = plt.subplots(2, 2, figsize=(12, 10), constrained_layout=True)
    figure.suptitle('Petal-Attraction-2: captured endpoints and shared spring replay', fontsize=15)

    def relative(points, target):
        return [[p[k] - target[k] for k in range(2)] for p in points]

    def xy(axis, case, start_tick, color, label):
        points = [r['position'] for r in case['samples'] if r['tick'] >= start_tick]
        predicted = replay(case, trace=True)['trajectory'][-len(points):]
        observed = relative(points, case['target']['position'])
        predicted = relative(predicted, case['target']['position'])
        axis.plot(*zip(*predicted), color=color, linewidth=1, alpha=.6)
        axis.scatter(*zip(*observed), color=color, s=20, label=label, zorder=3)
        for before, after in zip(observed, observed[1:]):
            axis.annotate('', after, before,
                          arrowprops=dict(arrowstyle='->', color=color, alpha=.5, lw=.7))
        return observed

    def surface(axis, case):
        axis.add_patch(Circle((0, 0), case['target']['radius'], color='#e5e7eb', zorder=0))
        radius = case['target']['radius'] + case['petalRadius']
        axis.add_patch(Circle((0, 0), radius, fill=False, color='#777777', linestyle='--'))
        axis.set_aspect('equal')
        axis.invert_yaxis()
        axis.set_xlabel('x relative to Dummy (world units)')
        axis.set_ylabel('y relative to Dummy (screen direction)')

    axis = axes[0, 0]
    for handle, start in ((1618928, 165759), (1192001, 165752)):
        case = cases[handle]
        xy(axis, case, start, colors[handle], f'Corn {handle}: ticks {start}-{case["samples"][-1]["tick"]}')
    surface(axis, cases[1618928])
    axis.set_title('A. Sustained surface circulation in opposite directions')
    axis.legend(fontsize=8, loc='upper left')
    axis.set_xlim(-140, 140)
    axis.set_ylim(140, -140)

    axis = axes[0, 1]
    for handle in (1618928, 1192001):
        case = cases[handle]
        first = sustained_motion(case)[0]['firstContactTick']
        samples = case['samples']
        predicted = replay(case, trace=True)['trajectory']
        start_time = next(r['serverTimeMs'] for r in samples if r['tick'] == first)
        selected = [(r, p) for r, p in zip(samples, predicted) if r['tick'] >= first]
        times = [r['serverTimeMs'] - start_time for r, _ in selected]
        radius = case['target']['radius'] + case['petalRadius']
        gap = lambda p: math.dist(p, case['target']['position']) - radius
        axis.plot(times, [gap(p) for _, p in selected], color=colors[handle], alpha=.7, lw=1)
        axis.scatter(times, [gap(r['position']) for r, _ in selected], color=colors[handle],
                     s=20, label=f'Corn {handle}')
    axis.axhline(0, color='#777777', linestyle='--', lw=1)
    axis.set_title('B. Lift away from the surface, then recontact')
    axis.set_xlabel('Milliseconds after first contact')
    axis.set_ylabel('Centre distance minus contact radius 92')
    axis.legend(fontsize=8)
    axis.grid(alpha=.2)

    axis = axes[1, 0]
    for handle in (1618928, 1192001, 1322961):
        case = cases[handle]
        late = case['samples'][-8:]
        target = case['target']['position']
        angles = [math.atan2(r['position'][1] - target[1], r['position'][0] - target[0]) for r in late]
        cumulative = [0]
        for a, b in zip(angles, angles[1:]):
            cumulative.append(cumulative[-1] + orbit.phase_delta(b, a) * 180 / math.pi)
        axis.plot(range(8), cumulative, 'o-', color=colors[handle], lw=1,
                  label=f'{handle}: {cumulative[-1]:+.2f} deg / 7 intervals')
    axis.set_title('C. Late contact: about 42 degrees per native interval')
    axis.set_xlabel('Native interval index (each petal uses its own late window)')
    axis.set_ylabel('Unwrapped angular travel (degrees, screen coordinates)')
    axis.legend(fontsize=8)
    axis.grid(alpha=.2)

    case = cases[1323518]
    axis = axes[1, 1]
    points = xy(axis, case, case['samples'][0]['tick'], '#7254a1', 'Captured Corn 1323518 endpoints')
    surface(axis, case)
    for transition in case['replay']['transitions']:
        index = next(i for i, r in enumerate(case['samples']) if r['tick'] == transition['tick'])
        axis.annotate('acquire' if transition['attracted'] else 'release', points[index],
                      xytext=(12, 12), textcoords='offset points', fontsize=9,
                      arrowprops=dict(arrowstyle='->', color='#444444'))
    axis.set_title('D. Acquisition and release retain momentum')
    axis.legend(fontsize=8)
    figure.supxlabel('Dots: websocket positions. Lines/arrows: model endpoints and sample order; '
                      'no sub-tick path is observed.', fontsize=9)
    figure.savefig(output, dpi=160)
    plt.close(figure)


def durability(history, clocks, slots):
    output = []
    for index, slot_handle, handle in ((0, 1487227, 1618928), (1, 2296356, 1192001),
                                     (2, 3483762, 3253918), (3, 1193925, 1322961)):
        track = history[handle]
        death = next(t for t, row in sorted(track.items()) if row.get('health') == 0)
        linked = [row for _, row in sorted(slots['histories'][slot_handle].items())
                  if handle in row['petals']]
        baseline = next(row for row in reversed(linked) if row['health'] == 255 and row['tick'] < death)
        samples = [row for tick, row in sorted(slots['histories'][slot_handle].items())
                   if baseline['tick'] < tick <= death + 1]
        first_damage = next(row for row in samples if row['health'] < 255)
        decreases = [a['health'] - b['health'] for a, b in zip([baseline] + samples, samples)
                     if a['health'] > b['health'] > 0]
        output.append(dict(index=index, slotHandle=slot_handle, petalHandle=handle,
            entityDeathTick=death, firstDamagedSlotTick=first_damage['tick'],
            firstZeroSlotTick=next(row['tick'] for row in samples if row['health'] == 0),
            baseline=baseline, samples=samples, positiveNonterminalByteDrops=dict(Counter(decreases)),
            entityDisplayHealthWhileSlotDamaged=sorted({track[row['tick']]['health']
                for row in samples if row['tick'] in track and 0 < row['health'] < 255 and row['tick'] < death}),
            elapsedFirstDamagedSlotToEntityDeathMs=clocks[death] - clocks[first_damage['tick']]))
    return dict(healthField=11, petalReferencesField=12, slotDecodeCounts=slots['counts'],
        sameTickConflicts=len(slots['conflicts']), cornHealth=145800, dummyDamage=810,
        expectedByteDropOneHit=255*810/145800,
        expectedByteDropTenHits=255*10*810/145800, cases=output,
        interpretation='Slot durability decreases on successive contact ticks. Entity field4 '
            'stays255 until the dead/render transition. Slot zero is observed one tick later. '
            'Drops of14/15 support ten exchanges per contact tick; byte quantization and '
            'small residual differences do not establish exact unquantized health or hit counts.')


def audit(recording, *, fit_orbit=False):
    digest = hashlib.sha256((recording / 'events.ndjson').read_bytes()).hexdigest()
    if digest != orbit.EVENTS_SHA256:
        raise ValueError('this audit requires the checked Petal-Attraction-2 capture')
    frames, requests, decode = collect(recording)
    extracted = extract(frames)
    history, clocks = extracted['history'], extracted['clocks']
    slots = extract_slots(frames)
    motion = attraction_fixture(history, clocks, orbit.observations(history, clocks)['selected'])
    inputs = [r for r in requests if r['command'] == 'input']
    controls, stances = [], []
    for row in inputs:
        if not controls or row['payload']['control'] != controls[-1]['payload']['control']:
            controls.append(row)
        if not stances or row['payload']['buttons'] & 3 != stances[-1]['payload']['buttons'] & 3:
            stances.append(row)
    report = dict(schema='world.petal-attraction-2-calibration/1', buildHash=DEC06.build_hash,
        recording=orbit.SOURCE, eventsSha256=digest, epoch=1, owner=OWNER,
        decoding=decode | dict(selectedWorldFrames=len(frames), clocks=len(clocks),
            entityCounts=extracted['counts'], sameTickConflicts=len(extracted['conflicts'])),
        gameplayRequests=dict(inputCount=len(inputs), rotationChanges=controls,
            stanceChanges=stances, equipmentChanges=[r for r in requests if r['command'] != 'input']),
        orbit=orbit.measure(history, clocks, fit_parameters=fit_orbit),
        attraction=dict(baseRange='27*sqrt(orbitRadius/40)', lentilBonus=96, holdMs=200,
            eligibleDistance='orbit target to mob edge', forceTarget='mob centre',
            velocityRetainedOnAcquisitionReleaseAndContact=True,
            cases=[{k: c[k] for k in ('name', 'handle', 'phaseAnchorSpread', 'replay')} |
                   dict(zeroSwitchVelocity=replay(c, zero_switch_velocity=True),
                        zeroCollisionVelocity=replay(c, zero_collision_velocity=True),
                        sustainedMotion=sustained_motion(c))
                   for c in motion['cases']]),
        durability=durability(history, clocks, slots),
        limitations=[
            'Known full layouts and exact-handle sparse records form a bounded observation set, '
            'not a complete entity-block decoder. No inference is made from unknown bytes.',
            'The range formula,200ms hold renewal and target ranking remain a local server model. '
            'These isolated Dummy windows validate its motion; multi-mob priority is not isolated.',
            'Motion cases stop at the last alive endpoint; durability/death uses separate slot evidence.',
            'Ten exchanges are applied per detected petal/mob contact pair. This single-Dummy '
            'capture does not isolate a shared per-petal budget across multiple mobs.',
            'No weakening,forced lifetime or attraction-specific self-destruction is required '
            'to explain the selected sustained-contact tracks.'])
    return report, motion, orbit.fixture(history, clocks, digest=digest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=SOURCE)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--attraction-fixture-output', type=Path)
    parser.add_argument('--orbit-fixture-output', type=Path)
    parser.add_argument('--plot-output', type=Path, help='optional offline trajectory plot (Matplotlib)')
    parser.add_argument('--fit-orbit', action='store_true', help='optional NumPy/SciPy joint fit')
    args = parser.parse_args()
    report, attraction, free_orbit = audit(args.recording, fit_orbit=args.fit_orbit)
    if args.plot_output:
        plot_trajectories(attraction, args.plot_output)
    for path, value in ((args.output, report), (args.attraction_fixture_output, attraction),
                        (args.orbit_fixture_output, free_orbit)):
        if path:
            path.write_text(json.dumps(value, indent=2, allow_nan=False) + '\n')
    print(json.dumps(dict(decoding=report['decoding'], orbitSamples=report['orbit'][
        'phaseConsistentFreeSamples'], attractionCases=len(attraction['cases'])), indent=2))


if __name__ == '__main__':
    main()

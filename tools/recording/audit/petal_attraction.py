#!/usr/bin/env python3
"""Bounded 2026-12-04 Petal-Attraction geometry/force audit.

Scans established layouts and confirmed handles, not a complete entity replay.
Exports coordinates/provenance only; never exports reliable commands or frames.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
import argparse
import collections
import hashlib
import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import (full_record, sparse_record,
                                      _following_header)
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04, BUILD_2026_12_04

OWNER, CLOCK = 369005, 32776
DUMMIES = (34271, 1022266, 852058, 885050)
CASES = (
    ('legendary-contact', 1050514, 151785, 151789, 34271),
    ('epic-overshoot', 1018908, 152922, 152929, 1022266),
    ('rare-bone-bounces', 1474695, 153623, 153639, 852058),
    ('rare-return', 892144, 153750, 153760, 852058),
    ('unusual-lentil', 467731, 154709, 154719, 885050),
)


def point(row):
    return row['x'], row['y']


def sub(a, b):
    return a[0] - b[0], a[1] - b[1]


def add(a, b):
    return a[0] + b[0], a[1] + b[1]


def mul(a, scale):
    return a[0] * scale, a[1] * scale


def unit(a):
    return mul(a, 1 / math.hypot(*a))


def provenance(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | {
        'tick': frame['world']['tick']}


def extract(frames):
    rows = []
    known = {OWNER, CLOCK}
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for offset in range(frame['world']['entityOffset'], len(data) - 8):
            if data[offset + 4] ^ 68 not in (1, 3, 65, 67, 129, 131, 193, 195):
                continue
            try:
                row = full_record(data, offset, BUILD_2026_12_04)
            except DecodeError:
                continue
            if row['componentMask'] == 0x42 or row['parent'] != 32779:
                continue
            if 'petal' in row and row['petalOwner'] != OWNER:
                continue
            known.add(row['handle'])
            rows.append(row | provenance(frame) | {'kind': 'full'})
    full_count = len(rows)
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for handle in known:
            needle = handle.to_bytes(4, 'little')
            offset = data.find(needle, frame['world']['entityOffset'])
            while offset >= 0:
                try:
                    row = sparse_record(data, offset, build=BUILD_2026_12_04)
                    if row.get('error'):
                        raise DecodeError('incomplete sparse record')
                    _following_header(data, row['endOffset'], DEC04)
                    rows.append(row | provenance(frame) | {'kind': 'sparse'})
                except DecodeError:
                    pass
                offset = data.find(needle, offset + 4)
    state, histories, clock = {}, collections.defaultdict(dict), {}
    conflicts = 0
    for row in sorted(rows, key=lambda r: (r['tick'], r['sequence'], r['offset'])):
        handle, tick = row['handle'], row['tick']
        value = state.setdefault(handle, {})
        if row['kind'] == 'full':
            value.update({key: row[key] for key in ('x', 'y', 'radius', 'petal', 'mob', 'petalOwner')
                          if key in row})
            value.update(health=row['healthBytes'][0], renderFlags=row['styleBytes'][1])
        else:
            for tag, name in (('29', 'x'), ('31', 'y'), ('8', 'radius'),
                              ('11', 'health'), ('28', 'renderFlags')):
                if tag in row['fields']:
                    value[name] = row['fields'][tag]
            if handle == CLOCK and '85' in row['fields']:
                clock[tick] = row['fields']['85']
        if 'x' not in value or 'y' not in value:
            continue
        sample = value.copy() | {key: row[key] for key in (
            'tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset')}
        old = histories[handle].get(tick)
        if old and any(old.get(key) != sample.get(key) for key in ('x', 'y', 'health', 'renderFlags')):
            conflicts += 1
        histories[handle][tick] = sample
    last_owner = None
    for tick in range(min(clock), max(clock) + 1):
        if tick in histories[OWNER]:
            last_owner = point(histories[OWNER][tick])
        if last_owner:
            for history in histories.values():
                if tick in history:
                    history[tick]['ownerPoint'] = last_owner
    return histories, clock, dict(fullRecords=full_count, sparseRecords=len(rows) - full_count,
                                  conflictingSameTickStates=conflicts)


def forces(histories, clock):
    targets = [(handle, histories[handle][min(histories[handle])]) for handle in DUMMIES]
    result = []
    for handle, history in histories.items():
        points = sorted(history.values(), key=lambda row: row['tick'])
        if not points or points[0].get('petal', {}).get('type') not in (113, 58):
            continue
        for a, b, c in zip(points, points[1:], points[2:]):
            if not a['tick'] + 1 == b['tick'] == c['tick'] - 1:
                continue
            if any(q.get('health', 0) == 0 or q.get('renderFlags', 0) & 1 or
                   q['tick'] not in clock for q in (a, b, c)):
                continue
            dt0, dt1 = clock[b['tick']] - clock[a['tick']], clock[c['tick']] - clock[b['tick']]
            if not 10 < dt0 < 100 or not 10 < dt1 < 100:
                continue
            damping0, damping1 = .992 ** dt0, .992 ** dt1
            velocity = mul(sub(point(b), point(a)), damping0 / (125 * (1 - damping0)))
            acceleration = mul(sub(mul(sub(point(c), point(b)), 1 / (125 * (1 - damping1))),
                                   velocity), 1 / dt1)
            dummy_handle, dummy = min(targets, key=lambda pair:
                math.dist(point(b), point(pair[1])) - pair[1]['radius'])
            normal = unit(sub(point(dummy), point(b)))
            result.append(dict(handle=handle, tick=b['tick'], type=b['petal']['type'],
                dummy=dummy_handle, dummyRadius=dummy['radius'], dummyCenter=point(dummy),
                acceleration=acceleration, dtMs=[dt0, dt1], ownerPoint=b.get('ownerPoint'),
                position=point(b), edge=math.dist(point(b), point(dummy)) - dummy['radius'],
                radial=sum(x*y for x, y in zip(acceleration, normal)),
                tangent=acceleration[1]*normal[0] - acceleration[0]*normal[1],
                collision=any(abs(math.dist(point(q), point(dummy)) - dummy['radius'] -
                                  q['radius']) < .005 for q in (a, b, c))))
    return result


def fit_phases(samples, clock):
    phases = collections.defaultdict(list)
    for row in samples:
        magnitude = math.hypot(*row['acceleration'])
        if row['tick'] < 151750 or row['collision'] or not .00015 < magnitude < .01:
            continue
        target = add(row['position'], mul(row['acceleration'],
                     math.sqrt(magnitude / (.007 / 900)) / magnitude))
        offset = sub(target, row['ownerPoint'])
        if abs(math.hypot(*offset) - 40) > .05:
            continue
        phases[row['handle']].append(math.atan2(offset[1], offset[0]) -
                                    2.5 * clock[row['tick'] + 1] / 1000)
    models = {}
    for handle, values in phases.items():
        mean = math.atan2(sum(map(math.sin, values)), sum(map(math.cos, values)))
        spread = max(abs((value - mean + math.pi) % math.tau - math.pi) for value in values)
        if len(values) >= 2 and spread <= .01:
            models[handle] = dict(intercept=mean, maxResidualRadians=spread, samples=len(values))
    return models


def fixture(histories, clock, models, digest):
    cases = []
    for name, handle, start, end, dummy_handle in CASES:
        history = histories[handle]
        a, b = history[start - 1], history[start]
        dt = clock[start] - clock[start - 1]
        damping = .992 ** dt
        velocity = mul(sub(point(b), point(a)), damping / (125 * (1 - damping)))
        dummy = histories[dummy_handle][min(histories[dummy_handle])]
        samples = []
        for tick in range(start, end + 1):
            row = history[tick]
            samples.append({key: row[key] for key in (
                'tick', 'sequence', 'connection', 'offset', 'endOffset', 'health', 'renderFlags',
                'ownerPoint')} | dict(position=point(row), serverTimeMs=clock[tick]))
        cases.append(dict(name=name, handle=handle, petalType=b['petal']['type'],
            rarity=b['petal']['rarity'], petalRadius=b['radius'], dummyHandle=dummy_handle,
            dummyCenter=point(dummy), dummyRadius=dummy['radius'],
            initialVelocity=velocity,
            initialPhase=(models[handle]['intercept'] + 2.5*clock[start]/1000) % math.tau,
            samples=samples))
    return dict(schema='recording.petal-attraction-motion/1', clientBuild=BUILD_2026_12_04,
        eventsSha256=digest, source='data/local/recording/Petal-Attraction',
        method='Observed positions and server clocks; initial velocity inferred from two preceding free endpoints. '
               'Initial phase fitted from ordinary flight, radius40, speed2.5. Tests preserve HP to isolate motion; '
               'each case stops at or before the first observed death. Raw input buttons=2.', cases=cases)


def audit(recording):
    frames = [frame for frame in decoded_frames(read_events(recording), build=BUILD_2026_12_04)
              if frame.get('world', {}).get('epoch') == 1]
    histories, clock, counts = extract(frames)
    samples = forces(histories, clock)
    models = fit_phases(samples, clock)
    classified = []
    for row in samples:
        if row['handle'] not in models or row['collision'] or row['tick'] < 151750 or row['edge'] > 300:
            continue
        theta = models[row['handle']]['intercept'] + 2.5*clock[row['tick'] + 1]/1000
        target = add(row['ownerPoint'], mul((math.cos(theta), math.sin(theta)), 40))
        distance = row['edge'] + row['dummyRadius']
        expected = .007 * min(5, max(.01, distance*distance/900))
        row = row | dict(orbitEdge=math.dist(target, row['dummyCenter']) - row['dummyRadius'],
            attracted=abs(row['radial'] - expected) < .00001 and abs(row['tangent']) < .00001)
        classified.append(row)
    digest = hashlib.sha256((recording/'events.ndjson').read_bytes()).hexdigest()
    wrong = [row for row in classified if (row['orbitEdge'] < 171) != row['attracted']]
    clean = [row for row in classified if row['dummy'] in (34271, 1022266)]
    saturated = [row['radial'] for row in classified if row['attracted'] and
                 row['edge'] + row['dummyRadius'] > math.sqrt(4500)]
    report = dict(schema='world.petal-attraction-audit/1', clientBuild=BUILD_2026_12_04,
        recording='data/local/recording/Petal-Attraction', eventsSha256=digest,
        snapshots=len(frames), connections=sorted({frame['connection'] for frame in frames}),
        counts=counts, phaseModels=len(models), forceSamples=len(classified),
        saturatedAccelerationMedian=sorted(saturated)[len(saturated)//2],
        isolatedCutoff=dict(maxAttractedOrbitEdge=max(row['orbitEdge'] for row in clean if row['attracted']),
            minUnattractedOrbitEdge=min(row['orbitEdge'] for row in clean if not row['attracted'])),
        cutoff171Exceptions=wrong,
        limitations=['Bounded scan with complete known record layouts and following-header checks; not a full world parser.',
            'One fixed three-Mythic-Lentil loadout identifies an effective cutoff, not the independent no-Lentil base.',
            'Rare scene has other moving mobs: three exceptions target another mob, two outgoing samples remain unexplained.',
            'Nearest-target ranking, mobile-mob response, exact death drift and knockback are not isolated by this audit.'])
    return report, fixture(histories, clock, models, digest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT/'data/local/recording/Petal-Attraction')
    parser.add_argument('--output', type=Path)
    parser.add_argument('--fixture-output', type=Path)
    args = parser.parse_args()
    report, motion = audit(args.recording)
    text = json.dumps(report, indent=2) + '\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')
    if args.fixture_output:
        args.fixture_output.write_text(json.dumps(motion, indent=2) + '\n')


if __name__ == '__main__':
    main()

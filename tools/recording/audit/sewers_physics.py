#!/usr/bin/env python3
"""Measure Sewers orbit/attraction from bounded, 2026-12-04 world records.

Merge all five Sewers sockets, never the overlapping Garden shard. Only known
full layouts establish identity; sparse candidates require an exact known
handle, a complete payload, and a valid following record boundary.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import bisect
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import pickle
import statistics
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import full_record, _following_header
from tools.recording.protocol import DecodeError
from tools.recording.audit.sewers_wire import sparse_with_extra
from tools.recording.versions import DEC04, BUILD_2026_12_04

OWNER = 51941168
SOCKETS = {f'page:28257.{suffix}' for suffix in range(38, 43)}
FULL_HEADERS = {DEC04.header_xor ^ (1 | arriving | mask | extended)
                for arriving in (0, 2) for mask in (0, 64) for extended in (0, 128)}
SPARSE_HEADERS = {DEC04.header_xor ^ (arriving | skip | mask | extended)
                  for arriving in (0, 2) for skip in (0, 8)
                  for mask in (0, 64) for extended in (0, 128)}
FREE_TYPES = {2, 40, 49, 55, 62, 68, 69, 105}


def point(row):
    return row['x'], row['y']


def stamp(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | {
        'tick': frame['world']['tick']}


def extract(frames, owner=OWNER):
    full, known, counts = [], {owner, 32776}, Counter()
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for offset in range(frame['world']['entityOffset'], len(data) - 8):
            if data[offset + 4] not in FULL_HEADERS:
                continue
            try:
                row = full_record(data, offset, BUILD_2026_12_04)
            except DecodeError:
                continue
            if row.get('parent') != 32779 or not ('mob' in row or
                    ('petal' in row and row.get('petalOwner') == owner)):
                continue
            known.add(row['handle'])
            full.append(row | stamp(frame) | {'kind': 'full'})
    rows = full.copy()
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        start = frame['world']['entityOffset']
        for offset in range(start, len(data) - 5):
            if data[offset + 4] not in SPARSE_HEADERS:
                continue
            if struct.unpack_from('<I', data, offset)[0] not in known:
                continue
            try:
                row = sparse_with_extra(data, offset, build=DEC04)
                if row.get('error'):
                    counts['incompleteSparseCandidates'] += 1
                    continue
                _following_header(data, row['endOffset'], DEC04)
            except DecodeError:
                continue
            rows.append(row | stamp(frame) | {'kind': 'sparse'})
    state, history, clocks = {}, defaultdict(dict), {}
    names = {'8': 'radius', '11': 'health', '27': 'layer', '28': 'renderFlags',
             '29': 'x', '31': 'y', '32': 'angle', '44': 'attachedSource'}
    for row in sorted(rows, key=lambda r: (r['tick'], r['sequence'], r['offset'])):
        handle, tick = row['handle'], row['tick']
        value = state.setdefault(handle, {})
        if row['kind'] == 'full':
            value.update({k: row[k] for k in ('x', 'y', 'angle', 'radius', 'petal', 'mob',
                         'petalOwner', 'attachedSource') if k in row})
            value.update(health=row['healthBytes'][0], renderFlags=row['styleBytes'][1],
                         layer=row['styleBytes'][0])
        else:
            fields = row['fields']
            value.update({name: fields[tag] for tag, name in names.items() if tag in fields})
            if handle == 32776 and '85' in fields:
                clocks[tick] = fields['85']
            if handle == owner:
                value.update({f'field{tag}': fields[tag] for tag in ('15', '20', '21', '22')
                              if tag in fields})
        if 'x' not in value or 'y' not in value:
            continue
        sample = value.copy() | {k: row[k] for k in (
            'tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset')}
        previous = history[handle].get(tick)
        if previous and any(previous.get(k) != sample.get(k) for k in ('x', 'y', 'health')):
            counts['conflictingSameTickStates'] += 1
        history[handle][tick] = sample
    last_owner = None
    for tick in sorted({t for values in history.values() for t in values}):
        if tick in history[owner]:
            last_owner = point(history[owner][tick])
        if last_owner:
            for values in history.values():
                if tick in values:
                    values[tick]['ownerPoint'] = last_owner
    counts.update(fullRecords=len(full), sparseRecords=len(rows) - len(full))
    return history, clocks, dict(counts)


def triplets(history, clocks, owner=OWNER):
    for handle, values in history.items():
        points = sorted(values.values(), key=lambda r: r['tick'])
        if not points or points[0].get('petalOwner') != owner:
            continue
        for a, b, c in zip(points, points[1:], points[2:]):
            if b['tick'] != a['tick'] + 1 or c['tick'] != b['tick'] + 1:
                continue
            if any(q.get('health', 0) == 0 or q.get('renderFlags', 0) & 1 or
                   q['tick'] not in clocks or 'ownerPoint' not in q for q in (a, b, c)):
                continue
            dt0 = clocks[b['tick']] - clocks[a['tick']]
            dt1 = clocks[c['tick']] - clocks[b['tick']]
            if 10 < dt0 < 100 and 10 < dt1 < 100:
                yield handle, a, b, c, dt0, dt1


def invert(a, b, c, dt0, dt1, damping=.992, coefficient=.007):
    z0, z1 = damping ** dt0, damping ** dt1
    velocity = [(b[k] - a[k]) * z0 / (125 * (1 - z0)) for k in ('x', 'y')]
    acceleration = [((c[k] - b[k]) / (125 * (1 - z1)) - velocity[i]) / dt1
                    for i, k in enumerate(('x', 'y'))]
    magnitude = math.hypot(*acceleration)
    target = None
    if .0001 < magnitude < coefficient * 4.98:
        distance = math.sqrt(magnitude * 900 / coefficient)
        target = [b[k] + acceleration[i] / magnitude * distance
                  for i, k in enumerate(('x', 'y'))]
    return velocity, acceleration, magnitude, target


def quantiles(values):
    values = sorted(values)
    return [values[int((len(values) - 1) * p)] for p in (.1, .5, .9, .99)] if values else []


def fixture(history, clocks):
    cases = []
    triples = list(triplets(history, clocks))
    for petal_type in (40, 49, 69):
        groups = defaultdict(list)
        for handle, a, b, c, dt0, dt1 in triples:
            if b['petal']['type'] != petal_type:
                continue
            velocity, _, _, target = invert(a, b, c, dt0, dt1)
            if not target or abs(math.dist(target, b['ownerPoint']) - 65) > .02:
                continue
            theta = math.atan2(target[1] - b['ownerPoint'][1],
                               target[0] - b['ownerPoint'][0])
            intercept = theta - 2.5 * clocks[c['tick']] / 1000
            groups[handle].append((a, b, c, velocity, intercept))
        chosen = None
        for handle, rows in groups.items():
            for index in range(len(rows) - 8):
                run = rows[index:index + 9]
                if any(y[1]['tick'] != x[1]['tick'] + 1 for x, y in zip(run, run[1:])):
                    continue
                intercept = math.atan2(sum(math.sin(r[4]) for r in run),
                                       sum(math.cos(r[4]) for r in run))
                if max(abs((r[4] - intercept + math.pi) % math.tau - math.pi) for r in run) > .001:
                    continue
                if sum(math.dist(r[1]['ownerPoint'], r[2]['ownerPoint']) for r in run) < 50:
                    continue
                samples = [run[0][1]] + [r[2] for r in run]
                chosen = dict(handle=handle, petalType=petal_type,
                    rarity=run[0][1]['petal']['rarity'], radius=run[0][1]['radius'],
                    initialVelocity=run[0][3],
                    initialPhase=(intercept + 2.5 * clocks[samples[0]['tick']] / 1000) % math.tau,
                    samples=[{k: r[k] for k in ('tick', 'sequence', 'connection', 'relativeMs',
                              'offset', 'endOffset', 'ownerPoint')} |
                             dict(position=point(r), serverTimeMs=clocks[r['tick']]) for r in samples])
                break
            if chosen:
                break
        if chosen:
            cases.append(chosen)
    return dict(schema='recording.sewers-moving-orbit/1', buildHash=BUILD_2026_12_04,
                source='data/local/recording/Sewers', cases=cases,
                method='Actual merged endpoints; initial velocity from preceding displacement. '
                       'Phase intercept fitted across the nine observed updates, radius65, omega2.5.')


def measure(history, clocks, counts, owner=OWNER):
    triples = list(triplets(history, clocks, owner))
    free, snapshots = [], []
    for handle, a, b, c, dt0, dt1 in triples:
        velocity, acceleration, magnitude, target = invert(a, b, c, dt0, dt1)
        if target and b['petal']['type'] in FREE_TYPES:
            radius = math.dist(target, b['ownerPoint'])
            nominal = min((40, 65), key=lambda r: abs(r - radius))
            if abs(radius - nominal) < .04:
                offset = [target[i] - b['ownerPoint'][i] for i in range(2)]
                free.append(dict(handle=handle, tick=b['tick'], radius=radius, nominal=nominal,
                    theta=math.atan2(offset[1], offset[0]), time=clocks[c['tick']] / 1000,
                    type=b['petal']['type'], ownerTravel=math.dist(b['ownerPoint'], c['ownerPoint']),
                    nextOwnerRadius=math.dist(target, c['ownerPoint'])))
                if len(snapshots) < 12 and math.dist(b['ownerPoint'], c['ownerPoint']) > 8:
                    snapshots.append(dict(handle=handle, petalType=b['petal']['type'],
                        inferredTarget=target, initialVelocity=velocity, dtMs=[dt0, dt1],
                        samples=[q | {'serverTimeMs': clocks[q['tick']]} for q in (a, b, c)]))
    groups = defaultdict(list)
    for row in free:
        groups[row['handle']].append(row)
    rates = []
    for rows in groups.values():
        for a, b in zip(rows, rows[1:]):
            if b['tick'] == a['tick'] + 1 and a['nominal'] == b['nominal']:
                angle = (b['theta'] - a['theta'] + math.pi) % math.tau - math.pi
                rate = angle / (b['time'] - a['time'])
                if 1 < rate < 4:
                    rates.append(rate)
    return dict(schema='world.sewers-physics-audit/1', buildHash=BUILD_2026_12_04, owner=owner,
        counts=counts, consecutiveLiveTriplets=len(triples), freeOrbitSamples=len(free),
        freeRadiusCounts=dict(Counter(row['nominal'] for row in free)),
        radiusResidualQuantiles=quantiles(abs(r['radius'] - r['nominal']) for r in free),
        angularSpeedSamples=len(rates), angularSpeedQuantiles=quantiles(rates),
        previousOwnerRadiusResidualMedian=statistics.median(
            abs(r['radius'] - r['nominal']) for r in free),
        nextOwnerRadiusResidualMedian=statistics.median(
            abs(r['nextOwnerRadius'] - r['nominal']) for r in free),
        movingOwnerExamples=snapshots,
        limitations=['A bounded trajectory audit, not a complete world replay.',
            'Inverse spring parameters are corroborated against nominal radii and angular motion; '
            'they are server behavior inferred from traffic, not recovered client prediction.',
            'Collisions, reloads, launch effects, and unknown record schemas are excluded or remain unclassified.',
            'The first loadout window predominantly defends. Attack extension, multi-target ranking '
            'and attraction release hysteresis need separate samples.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers')
    parser.add_argument('--decoded-cache', type=Path,
                        help='Optional local sanitized decoded world-frame cache')
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--fixture-output', type=Path)
    parser.add_argument('--owner', type=int, default=OWNER)
    parser.add_argument('--start-tick', type=int, default=3679411)
    parser.add_argument('--end-tick', type=int, default=3691610)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    source = args.recording / 'events.ndjson'
    digest = hashlib.sha256(source.read_bytes()).hexdigest()
    frames = pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else list(
        decoded_frames(read_events(args.recording), build=BUILD_2026_12_04))
    frames = [f for f in frames if f.get('connection') in SOCKETS and
              args.start_tick <= f.get('world', {}).get('tick', -1) < args.end_tick]
    history, clocks, counts = extract(frames, args.owner)
    if args.history_cache:
        pickle.dump((history, clocks, counts), args.history_cache.open('wb'))
    report = measure(history, clocks, counts, args.owner)
    report.update(recording='data/local/recording/Sewers', eventsSha256=digest,
                  tickRange=[args.start_tick, args.end_tick], worldSnapshots=len(frames),
                  connections=sorted({f['connection'] for f in frames}))
    if args.fixture_output:
        args.fixture_output.write_text(json.dumps(fixture(history, clocks) | {
            'eventsSha256': digest}, indent=2) + '\n')
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({k: v for k, v in report.items() if k != 'movingOwnerExamples'}, indent=2))


if __name__ == '__main__':
    main()

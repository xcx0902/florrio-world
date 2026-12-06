#!/usr/bin/env python3
"""Measure Bubble's velocity impulse from consecutive Sewers native endpoints.

Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import pickle
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.sewers_physics import OWNER, SOCKETS, extract
from tools.recording.versions import BUILD_2026_12_04

BURSTS = (3679619, 3679639, 3679660, 3679680, 3679700, 3679720, 3679739,
          3679759, 3679779)
DAMPING = .992
INTEGRAL_SECONDS = .125
IMPULSE_SPEED = 1400
SAMPLES = 10


def witness(row, clock):
    return {key: row[key] for key in ('tick', 'sequence', 'connection', 'relativeMs',
                                     'offset', 'endOffset')} | {
        'position': [row['x'], row['y']], 'serverTimeMs': clock}


def two_term_fit(first, second, values):
    aa = sum(a * a for a in first)
    ab = sum(a * b for a, b in zip(first, second))
    bb = sum(b * b for b in second)
    av = sum(a * v for a, v in zip(first, values))
    bv = sum(b * v for b, v in zip(second, values))
    determinant = aa * bb - ab * ab
    return ((bb * av - ab * bv) / determinant, (aa * bv - ab * av) / determinant)


def curve_fit(owner, clocks, tick, damping=DAMPING, instantaneous=False):
    before = owner[tick - 1]
    ticks = range(tick, tick + SAMPLES)
    times = [(clocks[t] - clocks[tick - 1]) / 1000 for t in ticks]
    integrals = ([1.0] * SAMPLES if instantaneous else
                 [INTEGRAL_SECONDS * (1 - damping ** (t * 1000)) for t in times])
    fits = [two_term_fit(times, integrals,
                        [owner[t][key] - before[key] for t in ticks])
            for key in ('x', 'y')]
    residuals = [owner[t][key] - before[key] - times[index] * fits[axis][0] -
                 integrals[index] * fits[axis][1]
                 for index, t in enumerate(ticks) for axis, key in enumerate(('x', 'y'))]
    return dict(driftVelocity=[row[0] for row in fits],
                inertialVelocity=[row[1] for row in fits],
                positionRmse=math.sqrt(statistics.mean(r * r for r in residuals)))


def measure(history, clocks, recording):
    owner = history[OWNER]
    cases = []
    for tick in BURSTS:
        bubble_rows = []
        direction_sum = [0.0, 0.0]
        for handle, rows in history.items():
            before, after = rows.get(tick - 1), rows.get(tick)
            if not before or not after or before.get('petal', {}).get('type') != 13 or \
                    not before.get('health') or after.get('health') != 0:
                continue
            direction = [owner[tick - 1][key] - before[key] for key in ('x', 'y')]
            length = math.hypot(*direction)
            direction = [value / length for value in direction]
            direction_sum = [a + b for a, b in zip(direction_sum, direction)]
            bubble_rows.append(dict(handle=handle, petal=before['petal'],
                before=witness(before, clocks[tick - 1]),
                popped=witness(after, clocks[tick]), oppositeUnitDirection=direction))
        if len(bubble_rows) != 4:
            raise ValueError(f'{tick}: expected four confirmed Bubble deaths, got {len(bubble_rows)}')
        fit = curve_fit(owner, clocks, tick)
        dt_previous = (clocks[tick - 1] - clocks[tick - 2]) / 1000
        previous_retention = DAMPING ** (dt_previous * 1000)
        previous_integral = INTEGRAL_SECONDS * (1 - previous_retention)
        old_velocity = [(owner[tick - 1][key] - owner[tick - 2][key] -
                         fit['driftVelocity'][axis] * dt_previous) *
                        previous_retention / previous_integral
                        for axis, key in enumerate(('x', 'y'))]
        new_velocity = [a - b for a, b in zip(fit['inertialVelocity'], old_velocity)]
        per_bubble = sum(a * b for a, b in zip(new_velocity, direction_sum)) / \
            sum(value * value for value in direction_sum)
        cosine = sum(a * b for a, b in zip(new_velocity, direction_sum)) / \
            (math.hypot(*new_velocity) * math.hypot(*direction_sum))
        dt = (clocks[tick] - clocks[tick - 1]) / 1000
        retention = DAMPING ** (dt * 1000)
        integral = INTEGRAL_SECONDS * (1 - retention)
        impulse = [IMPULSE_SPEED * value for value in direction_sum]
        actual = [owner[tick][key] - owner[tick - 1][key] for key in ('x', 'y')]
        predicted = [fit['driftVelocity'][axis] * dt +
                     (old_velocity[axis] + impulse[axis]) * integral for axis in range(2)]
        cases.append(dict(tick=tick, bubbles=bubble_rows,
            ownerEndpoints=[witness(owner[t], clocks[t])
                            for t in range(tick - 2, tick + SAMPLES)],
            decayFit=fit, instantaneousJumpFit=curve_fit(owner, clocks, tick, instantaneous=True),
            retainedVelocityBeforePop=old_velocity,
            fittedAddedVelocity=new_velocity, oppositeUnitDirectionSum=direction_sum,
            fittedSpeedPerBubble=per_bubble, directionCosine=cosine,
            firstTick=dict(dtSeconds=dt, retention=retention, integralSeconds=integral,
                addedVelocity1400=impulse,
                addedDisplacement1400=[value * integral for value in impulse],
                retainedAddedVelocity1400=[value * retention for value in impulse],
                actualDisplacement=actual, predictedDisplacement=predicted,
                predictionError=math.dist(actual, predicted))))
    drag_fit = min((curve_fit(owner, clocks, BURSTS[2], .988 + index * .00002)['positionRmse'],
                    .988 + index * .00002) for index in range(401))
    source = recording / 'events.ndjson'
    return dict(schema='recording.sewers-bubble-impulse/1', clientBuild=BUILD_2026_12_04,
        source='data/local/recording/Sewers', eventsSha256=hashlib.sha256(source.read_bytes()).hexdigest(),
        owner=OWNER, bubbleType=13, rarity=5,
        model='P(t)=P0+U*t+V*0.125*(1-0.992^(1000*t)); t in seconds, V in units/second.',
        timing='Velocity is added after endpoint tick-1 and integrated/damped within the pop tick.',
        velocityBeforePop='Subtract prior interval residual velocity using fitted constant input U.',
        calibratedSpeedPerBubble=IMPULSE_SPEED, dampingPerMillisecond=DAMPING,
        fittedSpeedPerBubbleRange=[min(r['fittedSpeedPerBubble'] for r in cases),
                                  max(r['fittedSpeedPerBubble'] for r in cases)],
        fittedSpeedPerBubbleMedian=statistics.median(r['fittedSpeedPerBubble'] for r in cases),
        independentDecayScan=dict(tick=BURSTS[2], lower=.988, upper=.996, step=.00002,
                                 bestRetention=drag_fit[1], positionRmse=drag_fit[0]),
        cases=cases, limitations=[
            'Bounded nine-burst window of one player using Mythic Bubble; other rarities and Magic Bubble are not measured.',
            'Input is fitted as constant over the first ten post-pop endpoints. Small steering changes are residual error.',
            'Known-layout native full/sparse states are merged by server tick across observer sockets, not video arrival time.',
            '1400 units/second and 0.992/millisecond are traffic fits; they are not server constants recovered from client code.',
            'The first pop has slight input steering; subsequent clean bursts agree on direction to cosine above 0.999993.',
        ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers')
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--decoded-cache', type=Path)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    if args.history_cache:
        history, clocks, _ = pickle.load(args.history_cache.open('rb'))
    else:
        frames = (pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else
                  decoded_frames(read_events(args.recording), build=BUILD_2026_12_04))
        frames = [frame for frame in frames if frame.get('connection') in SOCKETS and
                  3679411 <= frame.get('world', {}).get('tick', -1) < 3679790]
        history, clocks, _ = extract(frames)
    result = json.dumps(measure(history, clocks, args.recording), indent=2) + '\n'
    if args.output:
        args.output.write_text(result)
    else:
        print(result, end='')


if __name__ == '__main__':
    main()

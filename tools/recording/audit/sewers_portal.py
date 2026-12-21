#!/usr/bin/env python3
"""Reproduce Sewers portal state witnesses from original events, per shard tick.

Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import gzip
import hashlib
import json
import math
from pathlib import Path
import pickle
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.protocol import DecodeError, Reader
from tools.recording.audit.sewers_wire import sparse_for_handles, stamp, world_commands
from tools.recording.versions import DEC04, BUILD_2026_12_04

CLOCK = 32776
CASES = (
    dict(name='Sewers', sourcePlayer=12895085, sourceView=49098740,
         sourceSockets=[f'page:28257.{n}' for n in range(32, 37)],
         destinationSockets=['page:28257.38', 'page:28257.39'],
         sourceTicks=[3755100, 3755262], relativeMs=[125000, 142000],
         boundaryTicks=[3755197, 3755198, 3755200, 3755201, 3755202, 3755203],
         uninterruptedSpinTick=3755203, departureTick=3755237,
         destinationPlayer=51941168, destinationView=48344378,
         videoSamples=[.1, .6, 1.1, 1.6, 2.1],
         video='canvas/358d207c-021e-4425-962a-ae14ce3859d9.webm'),
    dict(name='Sewers-Battery', sourcePlayer=17776315, sourceView=69665529,
         sourceSockets=[f'page:68090.{n}' for n in range(52, 57)],
         destinationSockets=['page:68090.58', 'page:68090.59'],
         sourceTicks=[4054970, 4055142], relativeMs=[329000, 344000],
         boundaryTicks=[4055072, 4055073, 4055074],
         uninterruptedSpinTick=4055074, departureTick=4055110,
         destinationPlayer=50503564, destinationView=51979397,
         videoSamples=[8., 8.5, 9., 9.5, 10., 15.5],
         video='canvas/a3f5160c-d9e2-4aa6-8d49-45337cac95b8.webm'),
)


def digest(path):
    value = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            value.update(block)
    return value.hexdigest()


def witness(frame, row):
    value = dict(row)
    value['recordHex'] = frame['logical'][row['offset']:row['endOffset']].hex()
    return value


def flower_prefix(frame, handle):
    """Read only the proven full flower prefix, never infer its unknown suffix."""
    data = frame['logical'][:frame['world']['entityEndOffset']]
    needle = struct.pack('<I', handle)
    offset = data.find(needle, frame['world']['entityOffset'])
    while offset >= 0:
        reader = Reader(data, offset)
        try:
            if reader.number('I') != handle:
                raise DecodeError('handle changed')
            header = reader.number('B')
            flags = header ^ DEC04.header_xor
            if not flags & DEC04.full_flag or not flags & DEC04.component_bitmask_flag:
                raise DecodeError('not the established full flower')
            mask = reader.number('I') & 0x3fffffff
            if mask != 0x20147a:
                raise DecodeError('unverified full flower prefix')
            radius_byte, radius = reader.number('B'), reader.number('f')
            health = list(reader.take(3))
            gaze, flower_flags = reader.number('B'), reader.varuint()
            return stamp(frame, dict(offset=offset, prefixEndOffset=reader.offset,
                handle=handle, header=header, componentMask=mask,
                radiusByte=radius_byte, radius=radius, healthBytes=health,
                gaze=gaze, flowerFlags=flower_flags,
                prefixHex=data[offset:reader.offset].hex(),
                validation='Exact known flower handle and mask; native field-order prefix only. '
                           'Unknown suffix is not consumed or advertised as a full record.'))
        except DecodeError:
            offset = data.find(needle, offset + 4)
    return None


def native_evidence():
    path = ROOT / 'reference/367f7f58/evidence/client-update/new.wat.gz'
    source = gzip.decompress(path.read_bytes()).decode()
    def function(index):
        begin = source.index(f'(func (;{index};)')
        end = source.find('\n  (func (;', begin + 10)
        return source[begin:end]
    flower, renderer, easing = function(1434), function(636), function(388)
    assert 'call 653' in flower and 'i32.store offset=16' in flower
    assert 'i32.const 96\n' in renderer and 'f32.const 0x1.4p+3' in renderer
    # expm1(large negative) == -1, which rules out exp here.
    assert 'f64.const -0x1p+0 (;=-1;)\n                  return' in easing
    return dict(wasm='reference/367f7f58/client.wasm',
        wasmSha256=digest(ROOT / 'reference/367f7f58/client.wasm'),
        wat='reference/367f7f58/evidence/client-update/new.wat.gz',
        watSha256=digest(path),
        lineNumberConvention='One-based function-local lines, starting at (func (;N;).',
        consumers=[
            dict(function=1434, lines=[28018, 28024],
                 meaning='Sparse cumulative field tag minus2 selects br_table; field15 jumps to @132.'),
            dict(function=1434, lines=[29949, 30341],
                 meaning='Field15 calls installer f653 and writes decoded u32 varuint to flower+16.'),
            dict(function=653, lines=[1, 7],
                 meaning='Flower component is entity+76; an existing component is returned unchanged.'),
            dict(function=1434, lines=[4418, 4935],
                 meaning='Full flower: gaze byte→+12, flags varuint→+16, next byte→+20.'),
            dict(function=879, lines=[8, 10],
                 meaning='Reads flower+16; local lines105..107 copy it to render-input+8.'),
            dict(function=636, lines=[922, 927],
                 meaning='Spin target is bool(render-input flags &96); flags32 and64 both sustain rotation.'),
            dict(function=636, lines=[1035, 1094],
                 meaning='s += (target-s)*(1-exp(-k*dtMs)); theta += s*10*dtMs/1000.'),
            dict(function=636, lines=[1141, 1164],
                 meaning='Without flags&96, wrapped self-angle separately eases back toward zero.'),
            dict(function=636, lines=[1285, 1291],
                 meaning='Self-angle changes the flower render transform, independently from wire angle32.'),
        ],
        rotation=dict(object='source flower renderer, around its own center',
            maximumAngularSpeedRadiansPerSecond=10,
            strengthRatePerMs=-float.fromhex('-0x1.9e4b5e24748fcp-8'),
            returnToUprightRatePerMs=-float.fromhex('-0x1.b6b7d3a7ff01ep-7'),
            timing='Native per-render-frame update; dt comes from render-input, not websocket arrival gaps.'),
        originalDrawingOnly=True)


def vortex_evidence(trajectory, center):
    """Invert adjacent endpoints; do not fit a circle to a moving flower."""
    def sub(a, b):
        return [x-y for x, y in zip(a, b)]

    def scaled(a, factor):
        return [x*factor for x in a]

    samples = []
    for a, b, c in zip(trajectory, trajectory[1:], trajectory[2:]):
        if not a['tick'] + 1 == b['tick'] == c['tick'] - 1:
            continue
        h0, h1 = b['serverTimeMs']-a['serverTimeMs'], c['serverTimeMs']-b['serverTimeMs']
        q0, q1 = .992**h0, .992**h1
        velocity = scaled(sub(b['position'], a['position']), q0/(125*(1-q0)))
        impulse = sub(scaled(sub(c['position'], b['position']), 1/(125*(1-q1))), velocity)
        inward = sub(center, b['position'])
        radius = math.hypot(*inward)
        angle = math.atan2(impulse[1], impulse[0])-math.atan2(inward[1], inward[0])
        angle = (angle+math.pi) % math.tau-math.pi
        heading = math.atan2(inward[1], inward[0])+math.pi/5
        strength = .3*max(0, 1-radius*radius/10000)
        expected = [strength*math.cos(heading), strength*math.sin(heading)]
        samples.append(dict(tick=b['tick'], nextTick=c['tick'], dtMs=[h0, h1],
            radius=radius, impulseUnitsPerMs=impulse,
            angleFromInwardDegrees=math.degrees(angle),
            hypothesisImpulseUnitsPerMs=expected,
            residualUnitsPerMs=sub(impulse, expected)))
    result = dict(samples=samples,
        method='v_b=(p_b-p_a)*q0/[125*(1-q0)]; kick=(p_c-p_b)/[125*(1-q1)]-v_b; '
               'q=.992^h, h in server-clock milliseconds. Includes control/collision unless isolated.',
        hypothesis=dict(radius=100, maximumKickUnitsPerSecondPerTick=300,
            directionOffsetFromInwardRadians=math.pi/5, dampingPerMs=.992,
            strength='300*max(0, 1-distanceSquared/10000)',
            source='Recording fit, not recovered server source.'))
    if trajectory[0]['tick'] != 4055074:
        return result
    clean = [row for row in samples if 4055092 <= row['tick'] <= 4055109]
    assert len(clean) == 18
    # Free slope/intercept of kick magnitude versus r^2: recover the convenient
    # 0.3 and 100 values from the observations, not from the hypothesis above.
    xs = [row['radius']**2 for row in clean]
    ys = [math.hypot(*row['impulseUnitsPerMs']) for row in clean]
    mx, my = sum(xs)/len(xs), sum(ys)/len(ys)
    slope = sum((x-mx)*(y-my) for x, y in zip(xs, ys))/sum((x-mx)**2 for x in xs)
    intercept = my-slope*mx
    angles = [math.radians(row['angleFromInwardDegrees']) for row in clean]
    average_angle = math.atan2(sum(map(math.sin, angles)), sum(map(math.cos, angles)))
    initial = next(i for i, row in enumerate(trajectory) if row['tick'] == 4055092)
    previous, first = trajectory[initial-1:initial+1]
    h0 = first['serverTimeMs']-previous['serverTimeMs']
    velocity = scaled(sub(first['position'], previous['position']), .992**h0/(125*(1-.992**h0)))
    initial_velocity = velocity[:]
    position, errors = first['position'][:], []
    for before, after in zip(trajectory[initial:], trajectory[initial+1:]):
        inward = sub(center, position)
        radius = math.hypot(*inward)
        heading = math.atan2(inward[1], inward[0])+math.pi/5
        magnitude = .3*max(0, 1-radius*radius/10000)
        velocity = [v+magnitude*f(heading) for v, f in zip(velocity, (math.cos, math.sin))]
        q = .992**(after['serverTimeMs']-before['serverTimeMs'])
        position = [p+v*125*(1-q) for p, v in zip(position, velocity)]
        velocity = scaled(velocity, q)
        errors.append(dict(tick=after['tick'], distance=math.dist(position, after['position'])))
    result['isolatedTail'] = dict(ticks=[4055092, 4055110], impulseSamples=len(clean),
        reason='After t4055092 the additional impulse residual vanishes; zero-distance inputs '
               'also persist in the video/command stream. Earlier endpoints retain a small external component.',
        fittedMaximumKickUnitsPerSecondPerTick=intercept*1000,
        fittedZeroForceRadius=math.sqrt(-intercept/slope),
        fittedDirectionOffsetDegrees=math.degrees(average_angle),
        largestImpulseResidualUnitsPerSecond=max(math.hypot(*s['residualUnitsPerMs'])*1000 for s in clean),
        initialVelocityUnitsPerSecond=scaled(initial_velocity, 1000),
        continuousPrediction=dict(updates=len(errors), maximumPositionError=max(s['distance'] for s in errors),
            rmsPositionError=math.sqrt(sum(s['distance']**2 for s in errors)/len(errors)), errors=errors),
        limitation='Initial velocity is inferred from the preceding interval. This is a continuous '
                   '18-update validation of the isolated tail, not a full replay of every input/collision.')
    return result


def input_evidence(recording, case):
    """Retain only complete native cmd2 slices, never authentication bodies."""
    seen, inputs = set(), []
    low, high = case['relativeMs']
    for frame in decoded_frames(read_events(recording), build=BUILD_2026_12_04):
        if frame.get('relativeMs', 0) > high:
            break
        reliable = frame.get('reliable')
        if (frame.get('relativeMs', -1) < low or not reliable or
                frame['connection'] not in case['sourceSockets'] or
                frame['direction'] != 'client-to-server'):
            continue
        reader = Reader(bytes.fromhex(reliable['bodyHex']))
        while reader.offset < len(reader.data):
            start = reader.offset
            try:
                sequence, command = reader.varuint(), reader.varuint()
                if command != 2:
                    break
                payload = dict(buttons=reader.varuint(), angle=reader.number('f'),
                    distance=reader.number('f'), control=reader.number('B'), zoom=reader.number('f'))
            except DecodeError:
                break
            key = reliable['epoch'], sequence
            if key in seen:
                continue
            seen.add(key)
            inputs.append({k: frame[k] for k in ('sequence', 'connection', 'relativeMs', 'wallTimeMs')} |
                dict(reliableSequence=sequence, payload=payload,
                     recordHex=reader.data[start:reader.offset].hex()))
    # Keep the complete last stationary run's bounds and witnesses. Sending a
    # zero-distance request cannot produce a sustained orbit by user steering.
    stationary = []
    for row in reversed(inputs):
        if row['payload']['distance'] != 0:
            break
        stationary.append(row)
    stationary.reverse()
    return dict(totalInputCommands=len(inputs),
        lastStationaryRun=dict(count=len(stationary),
            first=stationary[0] if stationary else None, last=stationary[-1] if stationary else None),
        nearbyInputs=inputs[-5:],
        limitation='Recorded send/arrival times do not uniquely assign an input to a server tick. '
                   'This only establishes whether sustained movement requests were being sent.')


def audit(frames, case, recording):
    source, destination, clocks, by_tick = [], [], {}, {}
    commands = []
    for frame in frames:
        if 'world' not in frame:
            continue
        if frame['connection'] in case['sourceSockets']:
            low, high = case['sourceTicks']
            if not low <= frame['world']['tick'] <= high:
                continue
            for row in sparse_for_handles(frame, [CLOCK, case['sourcePlayer'], case['sourceView']]):
                row = witness(frame, row)
                if row['handle'] == CLOCK and '85' in row['fields']:
                    clocks[row['tick']] = row
                else:
                    source.append(row)
            by_tick[frame['world']['tick']] = frame
        elif frame['connection'] in case['destinationSockets']:
            selected = [r for r in world_commands(frame) if r.get('command') == 14]
            if not selected:
                continue
            prefix = flower_prefix(frame, case['destinationPlayer'])
            view = list(sparse_for_handles(frame, [case['destinationView']]))
            destination.append(dict(command=selected, flowerPrefix=prefix,
                                    view=[witness(frame, row) for row in view]))
        else:
            continue
        commands += [row for row in world_commands(frame) if row.get('command') in (14, 96)]
    source.sort(key=lambda r: (r['tick'], r['sequence'], r['offset']))
    changed, previous = [], None
    for row in source:
        if row['handle'] != case['sourcePlayer'] or '15' not in row['fields']:
            continue
        flags = row['fields']['15']
        if flags != previous:
            changed.append(row)
            previous = flags
    start = case['uninterruptedSpinTick']
    end = case['departureTick']
    departure = next(r for r in changed if r['tick'] == end)
    settled = next(r for r in changed if r['tick'] == end + 1)
    assert departure['fields']['15'] == 356 and settled['fields']['15'] == 324
    assert departure['fields']['11'] == 0 and departure['fields']['27'] == 6
    assert departure['fields']['28'] == 1
    elapsed = clocks[end]['fields']['85'] - clocks[start]['fields']['85']
    last_visible = clocks[end - 1]['fields']['85'] - clocks[start]['fields']['85']
    camera = next(r for r in source if r['tick'] == end and r['handle'] == case['sourceView'])
    assert camera['fields']['67'] == 0
    assert all(d['flowerPrefix'] and d['flowerPrefix']['flowerFlags'] == 260 for d in destination)
    map_data = json.loads((ROOT / 'data/maps/world/garden.compiled.json').read_text())
    portal = next(w for w in map_data['warps'] if w['name'] == 'to_sewers')
    boundary, current_flags, flag_witness = [], None, None
    for row in source:
        if row['handle'] != case['sourcePlayer']:
            continue
        f = row['fields']
        if '15' in f:
            current_flags, flag_witness = f['15'], row
        if row['tick'] in case['boundaryTicks'] and '29' in f and '31' in f:
            boundary.append(dict(tick=row['tick'], positionWitness=row,
                currentFlowerFlags=current_flags, flagStateWitness=flag_witness,
                distanceFromMapPortal=math.dist([f['29'], f['31']], [portal['x'], portal['y']])))
    trajectory = []
    for row in source:
        if row['handle'] != case['sourcePlayer'] or not start <= row['tick'] <= end:
            continue
        f = row['fields']
        if '29' in f and '31' in f:
            trajectory.append(dict(tick=row['tick'], sequence=row['sequence'],
                connection=row['connection'], offset=row['offset'], endOffset=row['endOffset'],
                serverTimeMs=clocks[row['tick']]['fields']['85'], position=[f['29'], f['31']],
                recordHex=row['recordHex'], clockWitness=clocks[row['tick']],
                distanceFromMapPortal=math.dist([f['29'], f['31']], [portal['x'], portal['y']])))
    metadata = json.loads((recording / 'metadata.json').read_text())
    video = next(v for v in metadata['videos'].values() if v['file'] == case['video'])
    return dict(recording=f'data/local/recording/{case["name"]}',
        eventsSha256=digest(recording / 'events.ndjson'), case=case,
        flagTransitions=changed, sourceViewAtDeparture=camera,
        clocks=[clocks[tick] for tick in (start, end - 1, end, end + 1)],
        observedUninterruptedSpinMs=elapsed,
        thresholdBracketMs=dict(exclusiveLower=last_visible, inclusiveUpper=elapsed,
                                convenientConstant=1000),
        warpCommands=sorted(commands, key=lambda r: (r['relativeMs'], r['sequence'])),
        destination=destination,
        mapPortalReference=dict(path='data/maps/world/garden.compiled.json', portal=portal,
            status='Map extract coordinate reference; flower orbit is not native self-rotation.'),
        entranceBoundary=dict(endpoints=boundary, localRadius=100,
            interpretation='Battery previous endpoints bracket a radius100 gate: '
                           'outside100.6149 then inside99.1293; bit32 appears at the next endpoint. '
                           'Pre-step sampling and the exact continuous boundary are not uniquely recovered.'),
        sourceTrajectory=trajectory,
        vortex=vortex_evidence(trajectory, [portal['x'], portal['y']]),
        inputEvidence=input_evidence(recording, case),
        video=dict(file=case['video'], wallTimeMs=video['wallTimeMs'],
                   inspectedSeconds=case['videoSamples'],
                   observation='White flower rotates at the mouth of the sewer pipe, then the '
                               'native circular iris closes. No death/Continue screen appears.'))


def selected_frames(case, recording, cache):
    frames = pickle.load(cache.open('rb')) if cache else decoded_frames(
        read_events(recording), build=BUILD_2026_12_04)
    low, high = case['relativeMs']
    for frame in frames:
        if frame.get('relativeMs', 0) > high:
            # Original event order is monotonic in recording-relative time.
            break
        if low <= frame.get('relativeMs', -1) and 'world' in frame:
            yield frame


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sewers-cache', type=Path, help='Optional trusted decoded frame cache')
    parser.add_argument('--battery-cache', type=Path, help='Optional trusted decoded frame cache')
    parser.add_argument('--output', type=Path,
                        default=ROOT / 'docs/recording/evidence/sewers-portals.json')
    parser.add_argument('--motion-fixture-output', type=Path,
                        default=ROOT / 'tests/recording/fixtures/sewers-portal-motion.json')
    args = parser.parse_args()
    cases = []
    for case, cache in zip(CASES, (args.sewers_cache, args.battery_cache)):
        recording = ROOT / 'data/local/recording' / case['name']
        cases.append(audit(selected_frames(case, recording, cache), case, recording))
    report = dict(schema='recording.sewers-portals/1', clientBuild=BUILD_2026_12_04,
        native=native_evidence(), cases=cases,
        limitations=[
            'Each source shard is sorted by world tick; cross-shard ticks and socket arrival gaps are not subtracted.',
            'The destination reader proves only a native full flower prefix, not its unsupported full suffix.',
            '1000ms lies inside both current recordings\' uninterrupted spin brackets; exact server scheduling is quantized.',
            'The 1040ms local closing wait is retained from earlier acceptance, not recovered from cross-shard network latency.',
            'The portal kick is a recording fit, not decompiled official server code. The isolated Battery tail validates 18 updates.',
            'Control and collision still perturb the Sewers trajectory; the isolated model is not claimed to replay that whole run.',
            'The native kick is per source tick. Local intervals outside15..45ms use a30ms reference and bounded substeps; this cadence conversion is an engineering choice.',
        ])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    battery = cases[1]
    tail = battery['vortex']['isolatedTail']
    args.motion_fixture_output.parent.mkdir(parents=True, exist_ok=True)
    args.motion_fixture_output.write_text(json.dumps(dict(
        schema='recording.sewers-portal-motion/1', clientBuild=BUILD_2026_12_04,
        source=battery['recording'], eventsSha256=battery['eventsSha256'],
        portalCenter=[17408, 38600], initialVelocityUnitsPerSecond=tail['initialVelocityUnitsPerSecond'],
        samples=[row for row in battery['sourceTrajectory'] if 4055092 <= row['tick'] <= 4055110],
        limitation=tail['limitation']), indent=2) + '\n')
    print(json.dumps([dict(recording=r['recording'], threshold=r['thresholdBracketMs'])
                      for r in cases], indent=2))


if __name__ == '__main__':
    main()

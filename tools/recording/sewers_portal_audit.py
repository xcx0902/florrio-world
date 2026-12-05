#!/usr/bin/env python3
"""Reproduce Sewers portal state witnesses from original events, per shard tick."""

import argparse
import gzip
import hashlib
import json
import math
from pathlib import Path
import pickle
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import decoded_frames, read_events
from tools.recording.protocol import DecodeError, Reader
from tools.recording.sewers_wire_audit import sparse_for_handles, stamp, world_commands
from tools.recording.versions import CURRENT, CURRENT_BUILD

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
            flags = header ^ CURRENT.header_xor
            if not flags & CURRENT.full_flag or not flags & CURRENT.component_bitmask_flag:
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
    path = ROOT / 'reference/2026-12-04/evidence/client-update/new.wat.gz'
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
    return dict(wasm='reference/2026-12-04/client.wasm',
        wasmSha256=digest(ROOT / 'reference/2026-12-04/client.wasm'),
        wat='reference/2026-12-04/evidence/client-update/new.wat.gz',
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
    map_data = json.loads((ROOT / 'data/maps/garden.compiled.json').read_text())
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
        mapPortalReference=dict(path='data/maps/garden.compiled.json', portal=portal,
            status='Map extract coordinate reference; flower orbit is not native self-rotation.'),
        entranceBoundary=dict(endpoints=boundary, localRadius=100,
            interpretation='Battery previous endpoints bracket a radius100 gate: '
                           'outside100.6149 then inside99.1293; bit32 appears at the next endpoint. '
                           'Pre-step sampling and the exact continuous boundary are not uniquely recovered.'),
        sourceTrajectory=trajectory,
        video=dict(file=case['video'], wallTimeMs=video['wallTimeMs'],
                   inspectedSeconds=case['videoSamples'],
                   observation='White flower rotates at the mouth of the sewer pipe, then the '
                               'native circular iris closes. No death/Continue screen appears.'))


def selected_frames(case, recording, cache):
    frames = pickle.load(cache.open('rb')) if cache else decoded_frames(
        read_events(recording), build=CURRENT_BUILD)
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
    args = parser.parse_args()
    cases = []
    for case, cache in zip(CASES, (args.sewers_cache, args.battery_cache)):
        recording = ROOT / 'data/local/recording' / case['name']
        cases.append(audit(selected_frames(case, recording, cache), case, recording))
    report = dict(schema='recording.sewers-portals/1', clientBuild=CURRENT_BUILD,
        native=native_evidence(), cases=cases,
        limitations=[
            'Each source shard is sorted by world tick; cross-shard ticks and socket arrival gaps are not subtracted.',
            'The destination reader proves only a native full flower prefix, not its unsupported full suffix.',
            '1000ms lies inside both current recordings\' uninterrupted spin brackets; exact server scheduling is quantized.',
            'The 1040ms local closing wait is retained from earlier acceptance, not recovered from cross-shard network latency.',
            'The local router now keeps source authority for a cancelable one-second charge; exact original portal force remains unresolved.',
            'A single circular presentation trajectory does not fit all Sewers endpoints; portal spring forces remain unresolved.',
        ])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps([dict(recording=r['recording'], threshold=r['thresholdBracketMs'])
                      for r in cases], indent=2))


if __name__ == '__main__':
    main()

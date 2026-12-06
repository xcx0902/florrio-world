#!/usr/bin/env python3
"""Measure Spider/Dandelion behavior in the two 2026-12-04 Garden captures.

This is a bounded, checked-record audit, not a complete entity replay. Full
records use the frozen reader. Sparse walks start at a checked boundary or at
an exact handle established by a full record. No credentials are exported.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import statistics
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from tools.recording.analyze import ROOT, read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import (_following_header, scan_records,
                                      sparse_record)
from tools.recording.protocol import DecodeError, Reader
from tools.recording.versions import DEC04, BUILD_2026_12_04


def native_web_full(data, offset):
    """Current full component mask 0x846a, including field59's web byte.

    f1434/f1968 install geometry, health, style, transform, owner links and
    the web component. This local extension deliberately accepts only the
    recorded fixed mask; it does not loosen the shared full-schema reader.
    """
    reader = Reader(data, offset)
    handle, header = reader.number('I'), reader.number('B')
    mask = reader.number('I') & 0x3fffffff
    if not handle or header not in (5, 7, 133, 135) or mask != 0x846a:
        raise DecodeError('not the recorded current web schema')
    radius_byte, radius = reader.number('B'), reader.number('f')
    health, style = list(reader.take(3)), list(reader.take(2))
    x, parent, y, angle = (reader.number(fmt) for fmt in ('f', 'I', 'f', 'H'))
    owner, attached, web_flags = reader.number('I'), reader.number('I'), reader.number('B')
    if radius_byte or not (0 < radius < 10000 and parent and
                           math.isfinite(x + y) and abs(x) < 1000000 and abs(y) < 1000000):
        raise DecodeError('invalid web geometry')
    _following_header(data, reader.offset, DEC04)
    return dict(handle=handle, header=header, componentMask=mask, radius=radius,
                healthBytes=health, styleBytes=style, x=x, y=y, parent=parent,
                angle=angle, petalOwner=owner, attachedSource=attached,
                webFlags=web_flags, offset=offset, endOffset=reader.offset,
                followingBoundaryChecked=True)


def provenance(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'wallTimeMs', 'relativeMs')} | {
        key: frame['world'][key] for key in ('epoch', 'tick')}


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(count=0)
    return dict(count=len(values), minimum=values[0], median=statistics.median(values),
                p90=values[int((len(values) - 1) * .9)],
                p95=values[int((len(values) - 1) * .95)], maximum=values[-1])


def collect(path):
    frames = [frame for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04)
              if frame.get('world')]
    known, full_sets = set(), []
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        full = scan_records(frame['logical'], build=BUILD_2026_12_04)[1]
        for offset in range(frame['world']['entityOffset'], len(data) - 9):
            if (data[offset + 4] in (5, 7, 133, 135) and
                    data[offset + 5:offset + 9] == b'\x6a\x84\x00\x00'):
                try:
                    full.append(native_web_full(data, offset))
                except DecodeError:
                    pass
        full = [row for row in full if row.get('mob') or row.get('projectile') or 'webFlags' in row]
        known.update(row['handle'] for row in full)
        full_sets.append(full)
    result = []
    for frame, full in zip(frames, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        starts = {frame['world']['entityOffset']} | {row['endOffset'] for row in full}
        for handle in known:
            needle = handle.to_bytes(4, 'little')
            offset = data.find(needle, frame['world']['entityOffset'])
            while offset >= 0:
                starts.add(offset)
                offset = data.find(needle, offset + 4)
        rows, visited = {row['offset']: row for row in full}, set()
        for start in sorted(starts):
            offset = start
            while offset + 5 <= len(data) and offset not in visited:
                visited.add(offset)
                handle = struct.unpack_from('<I', data, offset)[0]
                flags = data[offset + 4] ^ DEC04.header_xor
                if not handle or flags & ~(2 | 8 | 64 | 128):
                    break
                try:
                    row = sparse_record(data, offset, build=BUILD_2026_12_04)
                    if row.get('error'):
                        break
                    _following_header(data, row['endOffset'], DEC04)
                except DecodeError:
                    break
                rows[offset] = row
                offset = row['endOffset']
        for row in rows.values():
            result.append(provenance(frame) | row)
    return frames, sorted(result, key=lambda row: (row['epoch'], row['tick'], row['sequence']))


def audit(path):
    frames, rows = collect(path)
    frame_by_sequence = {frame['sequence']: frame for frame in frames}
    clock, mobs, seeds, webs, changes = {}, {}, {}, {}, defaultdict(dict)
    cameras = defaultdict(dict)
    for row in rows:
        key, tick = (row['epoch'], row['handle']), row['tick']
        fields = row.get('fields', {})
        if row['handle'] == 32776 and '85' in fields:
            clock[row['epoch'], tick] = fields['85']
        if '62' in fields:
            cameras[row['epoch'], tick]['x'] = fields['62']
        if '68' in fields:
            cameras[row['epoch'], tick]['y'] = fields['68']
        if row.get('mob'):
            mobs.setdefault(key, row)
        if row.get('projectile', {}).get('type') == 1:
            seeds.setdefault(key, row)
        if 'webFlags' in row:
            webs.setdefault(key, row)
        value = changes[key].setdefault(tick, dict(tick=tick, sequence=row['sequence'],
                                                  relativeMs=row['relativeMs'], fields={}))
        value['fields'].update(fields)
        value['lastRecord'] = row
        if 'fields' not in row:
            value['fields'].update({'29': row['x'], '31': row['y'], '32': row['angle']})
            if 'healthBytes' in row:
                value['fields']['11'] = row['healthBytes'][0]
            if 'mobState' in row:
                value['fields']['35'] = row['mobState']
            if 'attachedSource' in row:
                value['fields'].update({'43': row['petalOwner'], '44': row['attachedSource']})
    states = {}
    for key, timeline in changes.items():
        value, snapshots = {}, {}
        for tick, change in sorted(timeline.items()):
            value.update(change['fields'])
            snapshots[tick] = value.copy()
        states[key] = snapshots

    def evidence(row):
        frame = frame_by_sequence[row['sequence']]
        return {key: value for key, value in row.items() if key not in ('following',)} | {
            'recordHex': frame['logical'][row['offset']:row['endOffset']].hex()}

    def seconds(epoch, tick):
        return clock.get((epoch, tick), float('nan')) / 1000

    def at(key, tick):
        timeline = states.get(key, {})
        if tick in timeline:
            return timeline[tick]
        previous = max((value for value in timeline if value <= tick), default=None)
        return timeline.get(previous, {})

    speed_samples = defaultdict(list)
    for key, mob in mobs.items():
        if mob['mob']['type'] != 21:
            continue
        previous = None
        for tick, value in sorted(states[key].items()):
            if previous:
                last_tick, last = previous
                dt = seconds(key[0], tick) - seconds(key[0], last_tick)
                if tick == last_tick + 1 and 0 < dt < .1:
                    speed = math.hypot(value['29'] - last['29'], value['31'] - last['31']) / dt
                    speed_samples[mob['mob']['rarity'], value.get('35')].append(speed)
            previous = tick, value

    new_webs, web_lifetimes, web_intervals = [], [], []
    by_spider = defaultdict(list)
    for key, web in webs.items():
        owner, tick = (key[0], web['petalOwner']), web['tick']
        mob = mobs.get(owner, {}).get('mob', {})
        source = states.get(owner, {}).get(tick)
        previous = states.get(owner, {}).get(tick - 1)
        if mob.get('type') != 21 or not source or not previous:
            continue
        distance = math.hypot(source['29'] - web['x'], source['31'] - web['y'])
        if distance >= 15:
            continue  # First appearance of an old trail web is not its birth.
        event = evidence(web) | dict(ownerRarity=mob['rarity'], ownerState=source.get('35'),
                                    ownerCenterDistance=distance,
                                    serverMilliseconds=clock.get((key[0], tick)))
        new_webs.append(event)
        by_spider[owner].append(event)
        for end_tick, change in sorted(changes[key].items()):
            if change['fields'].get('11') == 0 and (key[0], end_tick) in clock:
                web_lifetimes.append(dict(handle=key[1], owner=owner[1], birthTick=tick,
                    deathTick=end_tick, seconds=seconds(key[0], end_tick) - seconds(key[0], tick),
                    death=evidence(change['lastRecord'])))
                break
    for owner, trail in by_spider.items():
        trail.sort(key=lambda row: row['tick'])
        for first, last in zip(trail, trail[1:]):
            web_intervals.append(dict(owner=owner[1], fromTick=first['tick'], toTick=last['tick'],
                seconds=seconds(owner[0], last['tick']) - seconds(owner[0], first['tick'])))

    aggro_edges = []
    for key, mob in mobs.items():
        if mob['mob']['type'] != 21:
            continue
        previous = None
        for tick, value in sorted(states[key].items()):
            if previous:
                last_tick, last = previous
                if last.get('35') == 0 and value.get('35') == 1 and tick == last_tick + 1:
                    camera, last_camera = cameras[key[0], tick], cameras[key[0], last_tick]
                    edge = dict(owner=key[1], rarity=mob['mob']['rarity'], radius=mob['radius'],
                        previousTick=last_tick, tick=tick, healthByte=value.get('11'),
                        firstWebSameTick=any(row['tick'] == tick for row in by_spider[key]),
                        stateRecord=evidence(changes[key][tick]['lastRecord']))
                    if set(camera) == set(last_camera) == {'x', 'y'}:
                        angle = math.atan2(camera['y'] - value['31'], camera['x'] - value['29'])
                        edge.update(cameraDistance=math.hypot(camera['x'] - value['29'], camera['y'] - value['31']),
                            previousCameraDistance=math.hypot(last_camera['x'] - last['29'], last_camera['y'] - last['31']),
                            facingErrorRadians=math.remainder(value['32'] * math.tau / 65536 - angle, math.tau))
                    aggro_edges.append(edge)
            previous = tick, value

    by_plant, releases, missile_speeds = defaultdict(list), [], []
    for key, seed in seeds.items():
        owner = key[0], seed['petalOwner']
        by_plant[owner].append(seed)
        attached, release = False, None
        for tick, change in sorted(changes[key].items()):
            if change['fields'].get('44') == seed['petalOwner']:
                attached = True
            if attached and change['fields'].get('44') == 0:
                release = tick
                angle = math.atan2(seed['y'], seed['x']) % math.tau
                body, previous_body = at(owner, tick), at(owner, tick - 1)
                event = dict(epoch=key[0], handle=key[1], owner=owner[1], tick=tick,
                    slot=round(angle * 10 / math.tau) % 10,
                    ownerHealthByte=body.get('11'), ownerAngle=body.get('32'),
                    serverMilliseconds=clock.get((key[0], tick)),
                    attachment=evidence(seed), detachment=evidence(change['lastRecord']))
                previous_seed, launched = at(key, tick - 1), at(key, tick)
                dt = seconds(key[0], tick) - seconds(key[0], tick - 1)
                if (previous_seed.get('44') == owner[1] and 0 < dt < .1 and
                        all(field in previous_body for field in ('29', '31', '32')) and
                        all(field in previous_seed and field in launched for field in ('29', '31'))):
                    rotation = previous_body['32'] * math.tau / 65536
                    x = (previous_body['29'] + previous_seed['29'] * math.cos(rotation)
                         - previous_seed['31'] * math.sin(rotation))
                    y = (previous_body['31'] + previous_seed['29'] * math.sin(rotation)
                         + previous_seed['31'] * math.cos(rotation))
                    event['firstTickTravel'] = dict(seconds=dt, startWorldX=x, startWorldY=y,
                        meanSpeed=math.hypot(launched['29'] - x, launched['31'] - y) / dt)
                camera = cameras.get((key[0], tick), {})
                if set(camera) == {'x', 'y'} and all(field in body for field in ('29', '31')):
                    event['cameraBearingRadians'] = math.atan2(camera['y'] - body['31'],
                                                               camera['x'] - body['29'])
                    event['cameraDistance'] = math.hypot(camera['x'] - body['29'], camera['y'] - body['31'])
                releases.append(event)
                break
        if release is None:
            continue
        previous = None
        for tick, value in sorted(states[key].items()):
            if tick < release:
                continue
            if previous:
                last_tick, last = previous
                dt = seconds(key[0], tick) - seconds(key[0], last_tick)
                if tick == last_tick + 1 and 0 < dt < .1 and value.get('11', 255) > 0:
                    missile_speeds.append(dict(handle=key[1], tick=tick,
                        ageSeconds=seconds(key[0], tick) - seconds(key[0], release),
                        speed=math.hypot(value['29'] - last['29'], value['31'] - last['31']) / dt))
            previous = tick, value
    plants = []
    for key, plant in mobs.items():
        if plant['mob']['type'] != 36:
            continue
        volley = sorted((row for row in releases if (row['epoch'], row['owner']) == key),
                        key=lambda row: row['tick'])
        destroyed = []
        for seed in by_plant[key]:
            seed_key = key[0], seed['handle']
            for tick, change in sorted(changes[seed_key].items()):
                if change['fields'].get('11') == 0 and at(seed_key, tick).get('44') == key[1]:
                    destroyed.append(dict(handle=seed['handle'], tick=tick,
                        record=evidence(change['lastRecord'])))
                    break
        plants.append(dict(owner=key[1], epoch=key[0], rarity=plant['mob']['rarity'],
            body=evidence(plant), observedSeeds=len(by_plant[key]),
            bodyHealthUpdates=[dict(tick=tick, healthByte=change['fields']['11'],
                                    record=evidence(change['lastRecord']))
                               for tick, change in sorted(changes[key].items())
                               if '11' in change['fields']],
            seedRadii=sorted({row['radius'] for row in by_plant[key]}),
            attachedRadiusRatios=distribution(math.hypot(row['x'], row['y']) / plant['radius']
                                             for row in by_plant[key]),
            destroyedWhileAttached=destroyed, releases=volley,
            releaseIntervalsSeconds=[seconds(key[0], last['tick']) - seconds(key[0], first['tick'])
                                     for first, last in zip(volley, volley[1:])]))

    return dict(recording=str(path.relative_to(ROOT)),
        eventsSha256=hashlib.sha256((path / 'events.ndjson').read_bytes()).hexdigest(),
        worldSnapshots=len(frames), clockObservations=len(clock),
        spider=dict(observedOwners=sum(row['mob']['type'] == 21 for row in mobs.values()),
            webFullObservations=sum('webFlags' in row for row in rows),
            distinctWebHandles=len(webs), centerCheckedBirths=len(new_webs),
            birthStateCounts=dict(Counter(str(row['ownerState']) for row in new_webs)),
            movementSpeedByRarityState=[dict(rarity=rarity, state=state, **distribution(values))
                                      for (rarity, state), values in sorted(speed_samples.items())],
            sustainedIntervals=distribution(row['seconds'] for row in web_intervals
                                             if .55 < row['seconds'] < .7),
            lifetime=distribution(row['seconds'] for row in web_lifetimes),
            aggroEdges=aggro_edges, webBirths=new_webs, webIntervals=web_intervals,
            webLifetimes=web_lifetimes),
        dandelion=dict(observedOwners=len(plants), observedSeedHandles=len(seeds),
            releaseCount=len(releases), plants=plants,
            movingMissileSpeed=distribution(row['speed'] for row in missile_speeds),
            cruiseSpeedAfterOneSecond=distribution(row['speed'] for row in missile_speeds
                                                    if row['ageSeconds'] >= 1),
            firstSeedAcceleration=[row for row in missile_speeds if
                                   row['handle'] == 11798044 and row['ageSeconds'] < .5]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    captures = [(ROOT / 'data/local/recording' / name).resolve()
                for name in ('Garden-2', 'Garden-AntHole')]
    output = args.output.resolve()
    if any(output == path or output.is_relative_to(path) for path in captures):
        parser.error('output must not overwrite an original recording')
    result = dict(schema='world.garden-spider-dandelion-audit/1', buildHash=BUILD_2026_12_04,
        timing='Server monotonic milliseconds: checked sparse field85 on handle32776; never assume a fixed tick rate.',
        method=[
            'Decode each physical connection independently, explicitly selecting the frozen current build for resume sockets.',
            'Known full records plus the checked current Web full mask0x846a; bounded sparse records with a checked following header.',
            'Merge repeated physical-connection observations by epoch, exact handle and logical tick.',
            'Web birth proxy requires an owner coordinate in both this tick and its predecessor and a center separation below15.',
            'Dandelion launches require prior attachment followed by sparse field44=0 on the same seed handle.'
        ], limitations=[
            'A checked-record scan is not a complete world replay or proof of absence.',
            'First visibility is not creation: initial old webs and incomplete seed rings remain censored.',
            'Web lifetimes can be upper-censored when their first observed death update is delayed by visibility.',
            'Camera distance and facing support inferred targets; other players, Poo, target switching and scan cadence prevent exact aggression-radius recovery.',
            'Velocity quantiles include acceleration, turns, contact, knockback and possible debuffs; stable upper plateaus identify movement scales.',
            'No Super Spider appears in these captures; its special timing and size remain unmeasured.',
            'Only one surviving damaged Dandelion supplies a complete ordinary spiral cadence; death volleys supply independent lifecycle checks.',
            'Projectile position samples support an acceleration fit, but do not uniquely identify the server integration scheme.'
        ], recordings=[audit(path) for path in captures])
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, indent=2, allow_nan=False) + '\n')
    print(json.dumps([dict(recording=row['recording'], snapshots=row['worldSnapshots'],
        spiderBirths=row['spider']['centerCheckedBirths'],
        dandelionReleases=row['dandelion']['releaseCount']) for row in result['recordings']]))


if __name__ == '__main__':
    main()

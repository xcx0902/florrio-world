#!/usr/bin/env python3
"""Reproduce Hornet/Bee observations from Garden-2 and Garden-AntHole.

Uses the frozen 2026-12-04 reader, server field85 clock and existing native
entity schema. Never exports authentication messages or arbitrary packet bodies.
This is a checked-layout trajectory audit, not a complete world replay.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
import argparse, hashlib, statistics
import json,sys,struct,math
from pathlib import Path
from collections import defaultdict,Counter
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import scan_records,sparse_record
from tools.recording.versions import DEC04
from tools.recording.protocol import DecodeError
from tools.recording.audit.ecology import is_sparse

def extract(name,selected=None):
    root=ROOT/'data/local/recording'/name
    states={}; out=[]; all_full=[]; counts=Counter()
    for f in decoded_frames(read_events(root),build=DEC04):
        if 'world' not in f or (selected and f['connection']!=selected):continue
        c=f['connection']; w=f['world']; key=(c,w['epoch']); counts[c]+=1
        s=states.setdefault(key,{'entities':{},'camera':{}}); entities=s['entities']; cam=s['camera']
        data=f['logical'][:w['entityEndOffset']]; starts={w['entityOffset']}; visited=set(); updates={}
        for h in w['deleted']:entities.pop(h,None)
        for r in scan_records(f['logical'],build=DEC04)[1]:
            if not r.get('followingBoundaryChecked'):continue
            starts.add(r['endOffset']);entities[r['handle']]=r.copy(); updates[r['handle']]={'full':True};
            all_full.append(dict(sequence=f['sequence'],connection=c,epoch=w['epoch'],tick=w['tick'],wallTimeMs=f.get('wallTimeMs'),relativeMs=f.get('relativeMs'),**r))
        def observe(pos):
            while pos+5<len(data) and pos not in visited:
                visited.add(pos)
                if not struct.unpack_from('<I',data,pos)[0] or not is_sparse(data[pos+4],DEC04):break
                try:r=sparse_record(data,pos,build=DEC04)
                except DecodeError:break
                fields=r['fields'];h=r['handle']
                for k,axis in [('62','x'),('68','y'),('67','follow'),('85','clock'),('83','unix')]:
                    if k in fields:cam[axis]=fields[k]
                if h==cam.get('follow'):
                    for k,axis in [('29','px'),('31','py')]:
                        if k in fields:cam[axis]=fields[k]
                if h in entities:
                    e=entities[h]; updates.setdefault(h,{}).update(fields)
                    for k,axis in [('29','x'),('31','y'),('32','angle'),('35','mobState'),('43','petalOwner'),('44','attachedSource'),('11','health')]:
                        if k in fields:e[axis]=fields[k]
                if 'error' in r:break
                pos=r['endOffset']
        for start in sorted(starts):observe(start)
        if cam.get('follow'):
            h=cam['follow'];pos=data.find(h.to_bytes(4,'little'),w['entityOffset'])
            while pos>=0:
                observe(pos);pos=data.find(h.to_bytes(4,'little'),pos+4)
        for h,e in list(entities.items()):
            if not (e.get('mob',{}).get('type') in (4,11) or e.get('projectile',{}).get('type')==2):continue
            pos=data.find(h.to_bytes(4,'little'),w['entityOffset'])
            while pos>=0:
                observe(pos);pos=data.find(h.to_bytes(4,'little'),pos+4)
        frame=dict(sequence=f['sequence'],connection=c,epoch=w['epoch'],tick=w['tick'],wallTimeMs=f.get('wallTimeMs'),relativeMs=f.get('relativeMs'),camera=cam.copy(),deleted=w['deleted'],entities=[])
        for h,e in entities.items():
            if not (e.get('mob',{}).get('type') in (4,11) or e.get('projectile',{}).get('type')==2):continue
            frame['entities'].append({k:v for k,v in e.items() if k in ('handle','mob','projectile','x','y','angle','radius','mobState','petalOwner','attachedSource','healthBytes','health','styleBytes')}|{'updates':updates.get(h,{})})
        out.append(frame)
    return dict(name=name,counts=dict(counts),frames=out,full=all_full)


def distribution(values):
    values = sorted(values)
    if not values:
        return dict(samples=0)
    return dict(samples=len(values), minimum=values[0], maximum=values[-1],
                percentiles={str(p): values[int((len(values)-1)*p/100)]
                             for p in (10, 25, 50, 75, 90, 99)})


def timestamp(frame):
    return {key: frame[key] for key in
            ('sequence', 'connection', 'epoch', 'tick', 'relativeMs')}


def angle_error(angle, x, y):
    delta = math.atan2(y, x) - angle
    return abs(math.atan2(math.sin(delta), math.cos(delta))) * 180 / math.pi


def intercept_time(dx, dy, vx, vy, speed):
    a, b, c = vx*vx + vy*vy - speed*speed, 2*(dx*vx+dy*vy), dx*dx+dy*dy
    if abs(a) < 1e-9:
        return -c/b if b < -1e-9 else 0
    discriminant = b*b - 4*a*c
    if discriminant < 0:
        return 0
    roots = [t for t in ((-b+math.sqrt(discriminant))/(2*a),
                         (-b-math.sqrt(discriminant))/(2*a)) if t > 0]
    return min(roots, default=0)


def hornet_tracking_example(data):
    """A bounded approach/windup/recoil case; this is not a population fit."""
    if data['name'] != 'Garden-2':
        return []
    metadata = json.loads((ROOT/'data/local/recording'/data['name']/'metadata.json').read_text())
    result, previous = [], {}
    for frame in data['frames']:
        entity = next((row for row in frame['entities'] if row['handle'] == 11019986), None)
        cam = frame['camera']
        if not entity or not all(axis in cam for axis in ('px', 'py', 'clock')):
            continue
        identity = frame['connection'], frame['epoch'], entity['handle']
        before = previous.get(identity)
        previous[identity] = frame, entity
        if not 954542 <= frame['tick'] <= 954612:
            continue
        dx, dy = cam['px']-entity['x'], cam['py']-entity['y']
        distance = math.hypot(dx, dy)
        angle = entity['angle']/65536*math.tau
        row = timestamp(frame) | dict(
            handle=entity['handle'], serverClockMs=cam['clock'],
            healthByte=entity.get('health', entity['healthBytes'][0]),
            followedFlower=cam.get('follow'), x=entity['x'], y=entity['y'],
            flowerX=cam['px'], flowerY=cam['py'], distance=distance,
            headDegrees=math.degrees(angle), bearingDegrees=math.degrees(math.atan2(dy, dx)),
            headErrorDegrees=angle_error(angle, dx, dy))
        if before and distance > 0:
            af, ae = before
            dt = (cam['clock']-af['camera']['clock'])/1000
            if .01 < dt < .25 and 0 < frame['tick']-af['tick'] < 10:
                vx, vy = (entity['x']-ae['x'])/dt, (entity['y']-ae['y'])/dt
                row.update(radialSpeed=(vx*dx+vy*dy)/distance,
                           tangentialSpeed=(-vx*dy+vy*dx)/distance)
        wall = frame.get('wallTimeMs')
        for video in metadata['videos'].values():
            if wall and video['wallTimeMs'] <= wall <= video.get('stoppedAt', 0):
                row.update(video=video['file'],
                           videoWallOffsetSeconds=(wall-video['wallTimeMs'])/1000)
                break
        result.append(row)
    return result


def summarize(data):
    frames, full = data['frames'], data['full']
    indices = {frame['sequence']: i for i, frame in enumerate(frames)}
    tracks = defaultdict(list)
    for frame in frames:
        for entity in frame['entities']:
            tracks[(frame['connection'], frame['epoch'], entity['handle'])].append((frame, entity))
    owners = {(row['connection'], row['epoch'], row['handle']): row for row in full
              if row.get('mob', {}).get('type') == 11}
    shots, mounted = defaultdict(list), defaultdict(list)
    movement, stable_missiles, launch_speeds, friction = defaultdict(list), [], [], []
    transitions, windups, aim_rows, bee_windows, launch_examples = [], [], [], [], []
    first_attached = set()
    for identity, track in tracks.items():
        mob_type = track[0][1].get('mob', {}).get('type')
        for i, (frame, entity) in enumerate(track):
            clock = frame['camera'].get('clock')
            owner_key = (identity[0], identity[1], entity.get('petalOwner'))
            is_missile = entity.get('projectile', {}).get('type') == 2
            if is_missile and entity.get('attachedSource') and identity not in first_attached:
                mounted[owner_key].append((frame, entity))
                first_attached.add(identity)
            if is_missile and entity['updates'].get('44') == 0:
                shots[owner_key].append((frame, entity))
                owner = owners.get(owner_key)
                frame_index = indices[frame['sequence']]
                angle = entity['angle'] / 65536 * math.tau
                # A fixed backward facing marks the observed firing windup.
                k = frame_index
                while k >= 0 and frame_index-k <= 6:
                    before = frames[k]
                    if (before['connection'], before['epoch']) != identity[:2]:
                        break
                    source = next((row for row in before['entities']
                                   if row['handle'] == entity['petalOwner']), None)
                    if not source or angle_error(angle+math.pi,
                            math.cos(source['angle']/65536*math.tau),
                            math.sin(source['angle']/65536*math.tau)) > .03:
                        break
                    k -= 1
                k += 1
                if owner and 0 <= k <= frame_index and clock:
                    lock = frames[k]
                    if lock['camera'].get('clock'):
                        source = next(row for row in lock['entities']
                                      if row['handle'] == entity['petalOwner'])
                        cam = lock['camera']
                        row = timestamp(frame) | dict(
                            owner=entity['petalOwner'], missile=entity['handle'],
                            rarity=owner['mob']['rarity'], lockSequence=lock['sequence'],
                            lockTick=lock['tick'], observedWindupSeconds=(clock-cam['clock'])/1000)
                        if all(axis in cam for axis in ('px', 'py')):
                            row['lockDistanceToFollowedFlower'] = math.hypot(
                                cam['px']-source['x'], cam['py']-source['y'])
                        windups.append(row)
                        if k >= 2:
                            ca, cp = frames[k-1]['camera'], frames[k-2]['camera']
                            if all(all(axis in c for axis in ('px', 'py', 'clock'))
                                   for c in (cam, ca, cp)):
                                dt, dt0 = (cam['clock']-ca['clock'])/1000, (ca['clock']-cp['clock'])/1000
                                if .02 < dt < .25 and .02 < dt0 < .25:
                                    vx, vy = (cam['px']-ca['px'])/dt, (cam['py']-ca['py'])/dt
                                    px, py = (ca['px']-cp['px'])/dt0, (ca['py']-cp['py'])/dt0
                                    speed = math.hypot(vx, vy)
                                    if 280 < speed < 325 and math.hypot(vx-px, vy-py) < 30:
                                        dx, dy = cam['px']-source['x'], cam['py']-source['y']
                                        distance = math.hypot(dx, dy)
                                        if distance < 2000:
                                            errors = dict(direct=angle_error(angle, dx, dy))
                                            for shot_speed in (600, 800, 1000):
                                                lead = intercept_time(dx, dy, vx, vy, shot_speed)
                                                errors['intercept'+str(shot_speed)] = angle_error(
                                                    angle, dx+vx*lead, dy+vy*lead)
                                            errors['distanceOver600'] = angle_error(
                                                angle, dx+vx*distance/600, dy+vy*distance/600)
                                            aim_rows.append(row | dict(
                                                targetSpeed=speed, angularErrorsDegrees=errors))
                speeds = []
                for (af, ae), (bf, be) in zip(track[i:i+6], track[i+1:i+7]):
                    dt = (bf['camera'].get('clock', 0)-af['camera'].get('clock', 0))/1000
                    ticks = bf['tick']-af['tick']
                    if not .01 < dt < .25 or not 0 < ticks < 10 or be['updates'].get('full'):
                        break
                    speed = math.hypot(be['x']-ae['x'], be['y']-ae['y'])/dt
                    speeds.append((ticks, dt, speed, bf['sequence'], bf['tick']))
                if speeds and 500 < speeds[0][2] < 1800:
                    launch_speeds.append(speeds[0][2])
                    if len(launch_examples) < 8:
                        launch_examples.append(timestamp(frame) | dict(
                            missile=entity['handle'], owner=entity['petalOwner'], windows=[
                                dict(deltaTicks=n, seconds=dt, meanSpeed=v, sequence=seq, tick=t)
                                for n, dt, v, seq, t in speeds]))
                for a, b in zip(speeds, speeds[1:]):
                    if a[0] == b[0] and a[2] > 650 and b[2] > 610:
                        friction.append(((b[2]-600)/(a[2]-600))**(1/a[0]))
            if i == 0:
                continue
            before, previous = track[i-1]
            dt = (clock or 0) - before['camera'].get('clock', 0)
            dt /= 1000
            if not .01 < dt < .25 or entity['updates'].get('full'):
                continue
            if not any(field in entity['updates'] for field in ('29', '31')):
                continue
            speed = math.hypot(entity['x']-previous['x'], entity['y']-previous['y'])/dt
            if is_missile and not entity.get('attachedSource') and not previous.get('attachedSource'):
                stable_missiles.append(speed)
            if mob_type:
                health = entity.get('health', entity['healthBytes'][0])
                if health > 0:
                    key = (mob_type, entity['mob']['rarity'], entity.get('mobState'))
                    movement[key].append(speed)
                    if mob_type == 4 and entity.get('mobState') and previous.get('mobState'):
                        bee_windows.append(timestamp(frame) | dict(
                            handle=entity['handle'], rarity=entity['mob']['rarity'],
                            seconds=dt, speed=speed, healthByte=health,
                            x=entity['x'], y=entity['y'], angle=entity['angle']))
                if (mob_type == 11 and not previous.get('mobState') and
                        entity.get('mobState') and health == 255):
                    ca, cb = before['camera'], frame['camera']
                    if all(all(axis in cam for axis in ('px', 'py')) for cam in (ca, cb)):
                        transitions.append(timestamp(frame) | dict(
                            handle=entity['handle'], rarity=entity['mob']['rarity'],
                            radius=entity['radius'], distance=math.hypot(
                                entity['x']-cb['px'], entity['y']-cb['py']),
                            previousDistance=math.hypot(
                                previous['x']-ca['px'], previous['y']-ca['py'])))
    intervals, reloads = defaultdict(list), defaultdict(list)
    for identity, entries in shots.items():
        owner = owners.get(identity)
        if not owner:
            continue
        rarity = owner['mob']['rarity']
        for (af, _), (bf, _) in zip(entries, entries[1:]):
            dt = (bf['camera']['clock']-af['camera']['clock'])/1000
            if 0 < dt < 4:
                intervals[rarity].append(dt)
        for frame, entity in entries:
            later = [(row['camera']['clock'], row) for row, value in mounted[identity]
                     if row['camera'].get('clock', 0) > frame['camera']['clock']
                     and value['handle'] != entity['handle']]
            if later:
                dt = (min(later, key=lambda item: item[0])[0]-frame['camera']['clock'])/1000
                if 0 < dt < 2:
                    reloads[rarity].append(dt)
    mounted_full = [row for row in full if row.get('projectile', {}).get('type') == 2
                    and row.get('attachedSource')]
    geometry = defaultdict(list)
    for row in mounted_full:
        owner = owners.get((row['connection'], row['epoch'], row['petalOwner']))
        if owner:
            geometry[owner['mob']['rarity']].append(dict(
                missileRadius=row['radius'], ownerRadius=owner['radius'],
                localX=row['x'], localY=row['y'], angle=row['angle']))
    result = dict(
        recording='data/local/recording/'+data['name'],
        eventsSha256=hashlib.sha256((ROOT/'data/local/recording'/data['name']/'events.ndjson').read_bytes()).hexdigest(),
        snapshotsByConnection=data['counts'],
        observedMobHandlesByType={str(kind): len({
            (row['connection'], row['epoch'], row['handle']) for row in full
            if row.get('mob', {}).get('type') == kind}) for kind in (4, 11)},
        observedMobRawHandlesByType={str(kind): len({
            row['handle'] for row in full
            if row.get('mob', {}).get('type') == kind}) for kind in (4, 11)},
        hornetMissileHandles=len({identity for identity, track in tracks.items()
                                 if track[0][1].get('projectile', {}).get('type') == 2}),
        detachObservations=sum(map(len, shots.values())),
        mountedGeometryByRarity={str(rarity): dict(
            observations=len(rows),
            uniqueGeometry=[dict(zip(('missileRadius','ownerRadius','localX','localY','angle'), values))
                            for values in sorted({tuple(row.values()) for row in rows})])
            for rarity, rows in geometry.items()},
        fullMountedSamples=mounted_full[:4],
        liveMobSpeedDistributions=[dict(mob=kind, rarity=rarity, mobState=state,
                                       **distribution(values))
                                  for (kind, rarity, state), values in sorted(movement.items())],
        freeMissileSpeed=distribution(stable_missiles),
        firstPostDetachMeanSpeed=distribution(launch_speeds),
        excessSpeedRetentionPerOfficialTick=distribution(friction),
        launchExamples=launch_examples,
        interShotSecondsByRarity={str(r): distribution(v) for r,v in intervals.items()},
        shotToNextMountedFullSecondsByRarity={str(r): distribution(v) for r,v in reloads.items()},
        windupSecondsByRarity={str(r): distribution([
            row['observedWindupSeconds'] for row in windups if row['rarity'] == r])
            for r in sorted({row['rarity'] for row in windups})},
        lockDistanceToFollowedFlowerByRarity={str(r): distribution([
            row['lockDistanceToFollowedFlower'] for row in windups if row['rarity'] == r
            and 'lockDistanceToFollowedFlower' in row])
            for r in sorted({row['rarity'] for row in windups})},
        predictionModelAngularErrorByRarity={str(r): {
            model: distribution([row['angularErrorsDegrees'][model] for row in aim_rows
                                 if row['rarity'] == r])
            for model in ('direct','distanceOver600','intercept600','intercept800','intercept1000')}
            for r in sorted({row['rarity'] for row in aim_rows})},
        alertTransitions=transitions, windupAndAimSamples=aim_rows,
        hornetTrackingExample=hornet_tracking_example(data),
        beeLiveAggressiveWindows=bee_windows)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    report = dict(
        schema='world.garden-hornet-bee-audit/1', clientBuild=DEC04.build_hash,
        method=[
            'Sequential frozen codec; connection/epoch/complete handle identity are kept separate.',
            'Full entities require known complete layouts and a checked following record boundary.',
            'Sparse coordinate prefixes are read only from known boundaries or established complete handles.',
            'Durations use 2026-12-04 sparse field85 server monotonic milliseconds, never assumed tick Hz.',
            'Dead health-byte-zero motion is excluded from living mob speed distributions.',
            'A fixed backward facing within 0.03 degrees identifies observed windup; no guessed missing frames.',
            'Prediction comparison uses followed flower transform fields29/31, speed280..325 and consecutive velocity change<30.',
            'A bounded owner11019986 example compares head bearing with actual radial/tangential displacement through approach, firing and recoil.',
            'Projectile identity is preserved when attachment44 clears; source43 remains independent.'
        ],
        limitations=[
            'Checked known layouts are not a complete world replay or proof of absence.',
            'State35 alone does not distinguish living pursuit from a dead body; health is checked separately.',
            'Poo, Bubble movement, pet damage/knockback, summoned friendly targets and view reentry confound naked alert radii.',
            'Windup start and detach may fall between 4/5-tick snapshots; reported values are observation intervals.',
            'Target is inferred from the followed flower, not an explicit server target-handle field.',
            'Video wall offsets locate received snapshots approximately; network/display latency is not removed.',
            'Prediction speed800, windup0.3s, shot cycles1.75/1.55/1.25s and impulse1600/drag8 are reconstruction fits.',
            'Finite Bee pursuit samples do not uniquely identify a 500 drive speed or sine amplitude/frequency.',
            'Reload-on-destruction and full missile lifetime are not isolated by these recordings.'
        ],
        recordings=[summarize(extract('Garden-2', 'page:89064.58')),
                    summarize(extract('Garden-AntHole'))])
    text = json.dumps(report, indent=2)+'\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')


if __name__ == '__main__':
    main()


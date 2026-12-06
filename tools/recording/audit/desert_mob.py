#!/usr/bin/env python3
"""Measure Desert mobs from checked native entity records, without transport output.

The five parallel physical sockets belong to one shard. Decode them independently
before ordering their snapshots by native epoch/tick; never use arrival time as a
simulation clock. Unsupported records stop a boundary walk and remain explicit.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from array import array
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
from tools.recording.entities import scan_records
from tools.recording.audit.sewers_wire import boundary_rows
from tools.recording.audit.sewers_mob import motions, distribution, STRIDE
from tools.recording.versions import DEC04

CONNECTIONS = {f'page:28257.{i}' for i in (69, 70, 71, 72, 74)}


def stamp(frame, row=None):
    result = {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')}
    result.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'])
    if row:
        result.update(offset=row['offset'], endOffset=row['endOffset'])
    return result


def extract(frames):
    selected = sorted((f for f in frames if f['connection'] in CONNECTIONS and f['world']['epoch']==1),
                      key=lambda f: (f['world']['epoch'], f['world']['tick'], f['sequence']))
    meta, current, tracks, clocks, refs, census = {}, {}, {}, {}, {}, {}
    changes, fulls, flowers = defaultdict(list), [], {}
    errors, bad_ticks, transitions = Counter(), defaultdict(list), []
    for frame in selected:
        ep, tick = frame['world']['epoch'], frame['world']['tick']
        refs[ep, tick] = stamp(frame)
        raw_full = scan_records(frame['logical'], build=DEC04)[1]
        full, sparse, stopped = boundary_rows(frame, raw_full)
        errors.update(stopped)
        if stopped:
            bad_ticks[ep].append(tick)
        rows = sorted(full + sparse, key=lambda r: r['offset'])
        for row in rows:
            key = ep, row['handle']
            fields = row.get('fields', {})
            if row['handle'] == 32776 and '85' in fields:
                clocks[ep, tick] = fields['85'] / 1000
            old = current.get(key, {}).copy()
            if row.get('mob'):
                group = row['mob']['type'], row['mob']['rarity']
                value = census.setdefault(group, dict(handles=set(), radii=set(), styles=Counter()))
                value['handles'].add(key)
                value['radii'].add(row['radius'])
                value['styles'][tuple(row.get('styleBytes', []))] += 1
                meta[key] = row | stamp(frame, row)
                current[key] = {'29': row['x'], '31': row['y'], '32': row['angle'],
                                '11': row['healthBytes'][0], '35': row.get('mobState', 0),
                                '44': row.get('attachedSource', 0), 'full': tick}
                fulls.append(stamp(frame, row) | row)
            elif fields:
                current.setdefault(key, {}).update(fields)
            if key not in meta:
                if {'29', '31'} <= current.get(key, {}).keys():
                    flowers.setdefault(key, {})[tick] = dict(current[key])
                continue
            state = current[key]
            values = (tick, state['29'], state['31'], state['32'], state['11'],
                      state['35'], state['44'], state['full'], row['offset'])
            track = tracks.setdefault(key, array('d'))
            if track and track[-STRIDE] == tick:
                track[-STRIDE:] = array('d', values)
            else:
                track.extend(values)
            if fields:
                changes[key].append(stamp(frame, row) | dict(fields=fields))
            if old and state['35'] != old.get('35'):
                transitions.append(stamp(frame, row) | dict(handle=row['handle'],
                    mob=meta[key]['mob'], previousState=old.get('35'), state=state['35'],
                    health=state['11'], position=[state['29'], state['31']],
                    fields=fields))
    return dict(tracks=tracks, entities=meta, clocks=clocks, refs=refs, census=census,
                parseErrors=dict(errors), badTicks=dict(bad_ticks), frames=len(selected),
                fulls=fulls, changes=dict(changes), flowers=flowers, transitions=transitions)


def evidence(row):
    return {k: row[k] for k in ('epoch', 'tick', 'sequence', 'connection', 'relativeMs',
                                'offset', 'endOffset', 'handle') if k in row}


def clock(data, row):
    return data['clocks'].get((row['epoch'], row['tick']))


def effect_transitions(data, key):
    rows = [(r['tick'], r['sequence'], r['effectFlags'] & 8, r)
            for r in data['fulls'] if (r['epoch'], r['handle']) == key]
    rows += [(r['tick'], r['sequence'], r['fields']['50'] & 8, r)
             for r in data['changes'].get(key, []) if '50' in r['fields']]
    previous, result = None, []
    for _, _, state, row in sorted(rows,key=lambda r:r[:2]):
        if previous != state:
            result.append(evidence(row) | dict(buried=bool(state), nativeSeconds=clock(data, row),
                boundary='sparse-change' if '50' in row.get('fields',{}) else 'full-snapshot'))
            previous = state
    return result


def centipede_report(data):
    # This long-lived Mythic chain gives several complete cycles. Avoid calling
    # a visibility gap or a full-reset position jump a measured movement phase.
    head = (1, 30159874)
    transitions = effect_transitions(data, head)
    intervals = [dict(buried=a['buried'], seconds=b['nativeSeconds']-a['nativeSeconds'],
                      start=a, end=b)
                 for a, b in zip(transitions, transitions[1:])
                 if a['nativeSeconds'] is not None and b['nativeSeconds'] is not None
                 and a['boundary']==b['boundary']=='sparse-change'
                 and 0 < b['nativeSeconds']-a['nativeSeconds'] < 12]
    chain = [30159874, 38382439, 36543403, 37726250, 35653422,
             31984597, 37293143, 37654989, 37162114, 43717156]
    waves = []
    for tick, buried in [(3743129, True), (3743238, False)]:
        wave = []
        start = data['clocks'][1, tick]
        for index, handle in enumerate(chain):
            found = next((r for r in effect_transitions(data, (1, handle))
                          if r['buried'] == buried and tick <= r['tick'] <= tick+30), None)
            if found and found['nativeSeconds'] is not None:
                wave.append(dict(segment=index, delaySeconds=found['nativeSeconds']-start) |
                            found | dict(handle=handle))
        waves.append(dict(headTick=tick, buried=buried, segments=wave))
    return dict(headHandle=head[1], headTransitions=transitions,
                completePhaseIntervals=intervals, segmentWaves=waves)


def fire_burrow_report(data):
    births = {}
    for row in data['fulls']:
        if row['mob']['type'] != 23 or row['flags'] != 67:
            continue
        key = row['epoch'], row['handle']
        if key not in births or row['tick'] < births[key]['tick']:
            births[key] = row
    groups = defaultdict(list)
    for row in births.values():
        # Native full petalOwner links every ant to its spawning burrow.
        groups[row['epoch'], row.get('petalOwner', 0)].append(row)
    bursts = []
    for key, rows in sorted(groups.items()):
        parent = data['entities'].get(key)
        if not parent or parent['mob']['type'] != 24:
            continue
        rows.sort(key=lambda r:r['tick'])
        first, last = rows[0], rows[-1]
        initial_radius = max(r['radius'] for r in data['fulls']
                             if (r['epoch'], r['handle']) == key)
        shrink = next((r for r in data['changes'].get(key, [])
                       if '8' in r['fields'] and r['fields']['8'] < initial_radius*.75), None)
        start, end = clock(data, first), clock(data, last)
        intervals = [clock(data, b)-clock(data, a) for a, b in zip(rows, rows[1:])
                     if clock(data, a) is not None and clock(data, b) is not None]
        bursts.append(dict(epoch=key[0], parentHandle=key[1], rarity=parent['mob']['rarity'],
            soldierCount=len(rows), rarityCounts=dict(sorted(Counter(r['mob']['rarity'] for r in rows).items())),
            firstBirth=evidence(first), lastBirth=evidence(last),
            firstToLastSeconds=end-start if start is not None and end is not None else None,
            intervals=distribution(intervals), originalRadius=initial_radius,
            shrink=evidence(shrink)|dict(radius=shrink['fields']['8']) if shrink else None))
    return dict(association='checked full petalOwner equals burrow handle; first flags67 full per ant',
                complete30SoldierBursts=sum(b['soldierCount']==30 for b in bursts), bursts=bursts)


def scorpion_report(data, projectiles):
    releases, owners, fits, expirations = [], defaultdict(list), [], []
    for key, states in projectiles['tracks'].items():
        rows = [r for _, r in sorted(states.items())]
        release = next((b for a, b in zip(rows, rows[1:])
                        if a['attached'] and not b['attached'] and b['updates'].get('44') == 0), None)
        if not release:
            continue
        t0 = clock(data, release)
        parent = data['entities'].get((key[0], release['owner']))
        sample = evidence(release)|dict(handle=key[1],owner=release['owner'],
                                        rarity=parent['mob']['rarity'] if parent else None)
        releases.append(sample)
        if t0 is None:
            continue
        owners[key[0], release['owner']].append((t0, sample))
        death = next((r for r in rows if r['tick'] > release['tick'] and r['health'] == 0), None)
        if death and clock(data, death) is not None:
            age = clock(data, death)-t0
            if 2.95 < age < 3.05:
                expirations.append(dict(seconds=age,release=sample,death=evidence(death)))
        for a, b in zip(rows, rows[1:]):
            ta, tb = clock(data, a), clock(data, b)
            if (ta is None or tb is None or b['tick'] != a['tick']+1
                    or not .005 < tb-ta < .1 or a['attached'] or b['attached']
                    or a['health'] <= 0 or b['health'] <= 0):
                continue
            age = tb-t0
            speed = math.hypot(b['x']-a['x'], b['y']-a['y'])/(tb-ta)
            if .03 < age < .45 and 1005 < speed < 2500:
                fits.append((age, math.log(speed-1000)))
    repeat_intervals = []
    for rows in owners.values():
        rows.sort()
        repeat_intervals += [dict(seconds=tb-ta,start=a,end=b)
                             for (ta,a),(tb,b) in zip(rows, rows[1:]) if tb-ta < 10]
    fit = {}
    if fits:
        mean_t = statistics.mean(t for t,_ in fits)
        mean_y = statistics.mean(y for _,y in fits)
        slope = sum((t-mean_t)*(y-mean_y) for t,y in fits)/sum((t-mean_t)**2 for t,_ in fits)
        fit = dict(samples=len(fits), cruiseAssumption=1000,
                   responsePerSecond=-slope, inferredLaunchSpeed=1000+math.exp(mean_y-slope*mean_t),
                   model='log(intervalSpeed-1000) versus interval-end native age; publication-phase uncertainty remains')
    attached = [r for r in projectiles['fulls'] if r.get('attachedSource')]
    return dict(releaseCount=len(releases),attachedFullCount=len(attached),
        attachedFullAngles=dict(Counter(r['angle'] for r in attached)),
        attachedExample=evidence(attached[0])|{k:attached[0][k] for k in ('radius','x','y','angle','attachedSource','petalOwner')},
        ownersWithRepeatedRelease=sum(len(rows)>1 for rows in owners.values()),
        lowRarityOwnersWithRepeatedRelease=sum(len(rows)>1 and rows[0][1]['rarity'] is not None
                                              and rows[0][1]['rarity']<4 for rows in owners.values()),
        releaseIntervals=distribution(r['seconds'] for r in repeat_intervals),
        releaseIntervalExamples=repeat_intervals[:5],launchFit=fit,
        completeLifetimeExamples=expirations[:5])


def heading_report(data):
    key = (1, 39984163)
    values = data['tracks'][key]
    rows = [values[i:i+STRIDE] for i in range(0,len(values),STRIDE)]
    t0 = data['clocks'][key[0],int(rows[0][0])]
    samples = []
    for a,b in zip(rows,rows[1:]):
        ta = data['clocks'].get((key[0],int(a[0])))
        tb = data['clocks'].get((key[0],int(b[0])))
        if (ta is None or tb is None or b[0] != a[0]+1 or not .005 < tb-ta < .1
                or tb-t0 > 4 or min(a[4],b[4]) <= 0):
            continue
        omega=math.remainder((b[3]-a[3])/65536*math.tau,math.tau)/(tb-ta)
        if abs(omega)>4:
            continue  # Separately exclude discrete base-heading changes.
        samples.append(((ta+tb)/2-t0,omega))
    # A sin(wt) + B cos(wt) has two unknowns, solved directly.
    def trial(frequency):
        s=[math.sin(frequency*t) for t,_ in samples]
        c=[math.cos(frequency*t) for t,_ in samples]
        ss=sum(v*v for v in s); cc=sum(v*v for v in c); sc=sum(a*b for a,b in zip(s,c))
        sy=sum(a*y for a,(_,y) in zip(s,samples)); cy=sum(a*y for a,(_,y) in zip(c,samples))
        determinant=ss*cc-sc*sc
        a,b=(sy*cc-cy*sc)/determinant,(cy*ss-sy*sc)/determinant
        mse=statistics.mean((y-a*si-b*ci)**2 for (_,y),si,ci in zip(samples,s,c))
        return dict(frequencyRadiansPerSecond=frequency,headingAmplitudeRadians=math.hypot(a,b)/frequency,
                    angularVelocityAmplitude=math.hypot(a,b),angularVelocityMse=mse)
    fitted = min((trial(i/100) for i in range(50,1501)),key=lambda v:v['angularVelocityMse'])
    turns=[]
    for key,values in data['tracks'].items():
        if data['entities'][key]['mob']['type'] != 10:
            continue
        for i in range(STRIDE,len(values),STRIDE):
            a,b=values[i-STRIDE:i],values[i:i+STRIDE]
            ta=data['clocks'].get((key[0],int(a[0]))); tb=data['clocks'].get((key[0],int(b[0])))
            if (ta is None or tb is None or b[0]!=a[0]+1 or not .005<tb-ta<.1
                    or min(a[4],b[4])<=0 or a[5]!=1 or b[5]!=1 or a[7]!=b[7]):
                continue
            turn=abs(math.remainder((b[3]-a[3])/65536*math.tau,math.tau)/(tb-ta))
            if 1.38<turn<1.6:
                turns.append(turn)
    return dict(sandstorm=dict(handle=39984163,epoch=1,samples=len(samples),windowSeconds=4,
                    fit=fitted,method='adjacent native-angle derivatives with abs(omega)<=4; frequency grid0.5..15 step0.01; discrete base-heading changes excluded; no transport time'),
                beetleTurningPlateau=distribution(turns))


def summarize(data, projectiles):
    names = {m['id']: m['sid'] for m in json.loads((ROOT/'data/catalog/catalog.json').read_text())['mobs']}
    all_rows, stable, clean = motions(data)
    census = []
    for (kind, rarity), value in sorted(data['census'].items()):
        census.append(dict(type=kind, sid=names.get(kind, str(kind)), rarity=rarity,
            handles=len(value['handles']), radii=sorted(value['radii']),
            styles=[dict(style=list(style), observations=count) for style,count in sorted(value['styles'].items())]))
    speeds = [dict(type=kind,sid=names.get(kind,str(kind)),rarity=rarity,state=state,
                   **distribution(r['speed'] for r in rows), examples=rows[:2])
              for (kind,rarity,state),rows in sorted(stable.items())]
    strict = [dict(type=kind,sid=names.get(kind,str(kind)),rarity=rarity,state=state,
                   **distribution(r['speed'] for r in rows))
              for (kind,rarity,state),rows in sorted(clean.items())]
    return dict(schema='world.desert-mob-audit/1',clientBuild=DEC04.build_hash,
        source='data/local/recording/Desert/events.ndjson',
        eventsSha256=hashlib.sha256((ROOT/'data/local/recording/Desert/events.ndjson').read_bytes()).hexdigest(),
        scope=dict(worldFrames=data['frames'],nativeClockSamples=len(data['clocks']),
                   connections=sorted(CONNECTIONS),mobEpochHandles=len(data['entities'])),
        census=census, stableSpeeds=speeds, strictStableSpeeds=strict,
        stateTransitionCount=len(data['transitions']),stateTransitionExamples=data['transitions'][:10],
        parseDiagnostics=data['parseErrors'],
        fireBurrow=fire_burrow_report(data),desertCentipede=centipede_report(data),
        scorpion=scorpion_report(data,projectiles),headings=heading_report(data),
        stableDefinition='8 consecutive ticks; native field85 interval5..100ms; positive health; '
                         'speed>5; max/min speed<1.02; full resets excluded',
        limitations=['Known full layouts and established sparse boundaries only; not complete replay.',
                     'Native tick/epoch is shard-local. Garden intro is excluded from Desert measurements.',
                     'Steady speed does not alone exclude turning, collision, debuffs or recoil.',
                     'Camera-follow distance is not a unique aggression threshold: other flowers or summons may provoke.',
                     'Strict samples require no unknown record since the last full and age<=300 ticks.'])


def projectile_tracks(frames):
    """Type3 is Scorpion's original-client projectile, not an Iris petal."""
    current, result, fulls = {}, defaultdict(dict), []
    for frame in sorted((f for f in frames if f['connection'] in CONNECTIONS and f['world']['epoch']==1),
                        key=lambda f:(f['world']['epoch'],f['world']['tick'],f['sequence'])):
        full, sparse, _ = boundary_rows(frame, scan_records(frame['logical'],build=DEC04)[1])
        ep,tick=frame['world']['epoch'],frame['world']['tick']
        for row in sorted(full+sparse,key=lambda r:r['offset']):
            key=ep,row['handle']
            if row.get('projectile',{}).get('type')==3:
                current[key]=dict(x=row['x'],y=row['y'],angle=row['angle'],radius=row['radius'],
                    attached=row['attachedSource'],owner=row['petalOwner'],health=row['healthBytes'][0],
                    full=tick)
                fulls.append(stamp(frame,row)|row)
            elif key in current:
                for field,name in [('29','x'),('31','y'),('32','angle'),('44','attached'),('11','health')]:
                    if field in row.get('fields',{}):current[key][name]=row['fields'][field]
            else:continue
            result[key][tick]=current[key]|stamp(frame,row)|dict(updates=row.get('fields',{}))
    return dict(tracks=dict(result),fulls=fulls)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--world-cache',type=Path)
    parser.add_argument('--track-cache',type=Path)
    parser.add_argument('--projectile-cache',type=Path)
    parser.add_argument('--output',type=Path,default=ROOT/'docs/protocol/evidence/desert-mob-audit.json')
    args=parser.parse_args()
    frames=(pickle.load(args.world_cache.open('rb')) if args.world_cache else
            [f for f in decoded_frames(read_events(ROOT/'data/local/recording/Desert'),build=DEC04) if 'world' in f])
    data=extract(frames)
    if args.track_cache:
        args.track_cache.write_bytes(pickle.dumps(data))
    projectiles=projectile_tracks(frames)
    if args.projectile_cache:
        args.projectile_cache.write_bytes(pickle.dumps(projectiles))
    report=summarize(data,projectiles)
    args.output.write_text(json.dumps(report,indent=2,ensure_ascii=False)+'\n')
    print(json.dumps(report['scope']))
    print('diagnostics',report['parseDiagnostics'])
    for row in report['census']:
        print(row['sid'],row['rarity'],row['handles'])
    for row in report['stableSpeeds']:
        print(row['sid'],row['rarity'],row['state'],row['samples'],row.get('percentiles',{}).get('50'),row.get('percentiles',{}).get('90'))


if __name__=='__main__':
    main()

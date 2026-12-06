#!/usr/bin/env python3
"""Garden-3 mob census, adjacent-tick motion and Ant Hole contacts.

Only frozen full layouts and boundary-checked sparse records are admitted.
The five physical sockets are decoded separately, then merged by epoch/tick.
No authentication or opaque reliable-message payload is exported.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import scan_records, sparse_record, _following_header
from tools.recording.audit.garden_mob import checked_sparse, quantiles
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04, BUILD_2026_12_04


def stamp(frame, row=None):
    result = {k: frame[k] for k in ('sequence', 'connection', 'relativeMs', 'wallTimeMs')}
    result.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'])
    if row:
        result.update(handle=row['handle'], offset=row['offset'], endOffset=row['endOffset'])
    return result


def collect(path):
    frames = [f for f in decoded_frames(read_events(path), build=BUILD_2026_12_04) if 'world' in f]
    full_sets = [scan_records(f['logical'], build=BUILD_2026_12_04)[1] for f in frames]
    known = {32776}
    for rows in full_sets:
        known.update(r['handle'] for r in rows if r.get('mob'))
    rows_by_frame, follows = [], set()
    for frame, full in zip(frames, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        rows = {r['offset']: r for r in full if r.get('mob')}
        starts = {frame['world']['entityOffset']} | {r['endOffset'] for r in full}
        visited = set()
        for offset in sorted(starts):
            while offset + 5 < len(data) and offset not in visited:
                visited.add(offset)
                try:
                    row = sparse_record(data, offset, build=DEC04)
                    if row.get('error'):
                        break
                    _following_header(data, row['endOffset'], DEC04)
                except DecodeError:
                    break
                rows[offset] = row
                if '67' in row['fields']:
                    follows.add(row['fields']['67'])
                    known.add(row['handle'])
                offset = row['endOffset']
        rows_by_frame.append(rows)
    known.update(follows)
    result = []
    for frame, rows, full in zip(frames, rows_by_frame, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        # A known handle also occurs inside owner/segment links. Such an inner
        # offset can accidentally parse through the following genuine record.
        # Boundary validation alone does not establish that it starts a record.
        occupied = [(r['offset'], r['endOffset']) for r in full]
        occupied.extend((r['offset'], r['endOffset']) for r in rows.values())
        for handle in known:
            for row in checked_sparse(data, handle, frame['world']['entityOffset']):
                if any(start < row['offset'] < end for start,end in occupied):
                    continue
                rows[row['offset']] = row
        for row in rows.values():
            if row['handle'] in known or {'62', '68', '67'} & row.get('fields', {}).keys():
                result.append(stamp(frame, row) | row)
    result.sort(key=lambda r: (r['epoch'], r['tick'], r['sequence'], r['offset']))
    return frames, result, follows


def analyze(frames, rows, follows):
    names = {m['id']: m['sid'] for m in json.loads((ROOT/'data/catalog/catalog.json').read_text())['mobs']}
    changes, clock, entities, census = defaultdict(dict), {}, {}, {}
    cameras, full_examples = defaultdict(dict), []
    conflicts = []
    for row in rows:
        epoch, tick, handle = row['epoch'], row['tick'], row['handle']
        if row.get('mob'):
            key = row['mob']['type'], row['mob']['rarity']
            group = census.setdefault(key, dict(handles=set(), radii=set(), observations=0, examples=[]))
            group['handles'].add((epoch, handle)); group['radii'].add(row['radius']); group['observations'] += 1
            if len(group['examples']) < 2:
                group['examples'].append(row)
            entities[epoch, handle] = row
            fields = {'29': row['x'], '31': row['y'], '32': row['angle'],
                      '35': row.get('mobState', 0), '11': row.get('healthBytes', [255])[0],
                      '43': row.get('petalOwner', 0), '44': row.get('attachedSource', 0)}
        else:
            fields = row['fields']
        if handle == 32776 and '85' in fields:
            clock[epoch, tick] = fields['85']/1000
        if {'62', '68', '67'} & fields.keys():
            cameras[epoch].setdefault(tick, {}).update(fields)
        if (epoch, handle) not in entities and handle not in follows:
            continue
        update = changes[epoch, handle].setdefault(tick, dict(fields={}, records=[], full=False))
        for field, value in fields.items():
            previous = update['fields'].get(field)
            if previous is not None and previous != value:
                conflicts.append(dict(epoch=epoch, tick=tick, handle=handle, field=field,
                                      before=previous, after=value, sequence=row['sequence']))
            update['fields'][field] = value
        update['records'].append({k: row[k] for k in ('sequence', 'connection', 'relativeMs',
                                                     'wallTimeMs', 'offset', 'endOffset')})
        update['full'] |= bool(row.get('mob'))
    tracks, motions, stable, transitions = {}, defaultdict(list), defaultdict(list), []
    for key, timeline in changes.items():
        current, previous, recent = {}, None, []
        track = {}
        for tick, update in sorted(timeline.items()):
            current = current | update['fields']
            if not {'29', '31'} <= current.keys():
                continue
            track[tick] = current
            if previous and key in entities:
                pt, old = previous
                dt = clock.get((key[0], tick), 0)-clock.get((key[0], pt), 0)
                mob = entities[key]['mob']
                group = mob['type'], mob['rarity'], current.get('35', 0)
                ref = update['records'][-1]
                meta = dict(epoch=key[0], tick=tick, previousTick=pt, handle=key[1],
                            type=mob['type'], rarity=mob['rarity'], state=current.get('35', 0),
                            x=current['29'], y=current['31'], **ref)
                if current.get('35', 0) != old.get('35', 0):
                    transitions.append(meta | dict(previousState=old.get('35', 0),
                        healthBefore=old.get('11',255),healthAfter=current.get('11',255)))
                if (tick == pt+1 and .005 <= dt <= .15 and not update['full']
                        and current.get('11', 255)>0 and old.get('11', 255)>0):
                    speed = math.hypot(current['29']-old['29'],current['31']-old['31'])/dt
                    sample = meta | dict(speed=speed, seconds=dt)
                    motions[group].append(sample)
                    recent.append(speed); recent = recent[-4:]
                    if len(recent)==4 and min(recent)>5 and max(recent)/min(recent)<1.02:
                        stable[group].append(sample)
                else:
                    recent = []
            previous = tick, current
        tracks[key] = track
    result = []
    for group, c in sorted(census.items()):
        movements = [dict(state=k[2], aliveAdjacentSpeeds=quantiles(s['speed'] for s in motions[k]),
                         stableFourSpeeds=quantiles(s['speed'] for s in stable[k]),
                         stableExamples=stable[k][:2]) for k in sorted(motions) if k[:2]==group]
        result.append(dict(type=group[0],sid=names[group[0]],rarity=group[1],
            distinctEpochHandles=len(c['handles']), fullObservations=c['observations'],
            radii=sorted(c['radii']),fullExamples=c['examples'],movement=movements))
    return dict(mobs=result, stateTransitions=transitions, fieldConflicts=conflicts,
                followedHandles=sorted(follows)), tracks, entities, changes, clock, cameras


def mechanics(tracks, entities, changes, clock, transitions):
    flower_key = (1, 52303023)
    flower = tracks.get(flower_key, {})
    contacts = []
    for key, hole in entities.items():
        if hole['mob']['type'] != 9:
            continue
        ticks = sorted(tracks[key])
        first_death = next((t for t in ticks if tracks[key][t].get('11',255)==0), ticks[-1]+1)
        def distance(state):
            return math.hypot(state['29']-hole['x'], state['31']-hole['y'])
        near = [(distance(state), tick) for tick,state in flower.items()
                if ticks[0] <= tick < first_death and distance(state)<hole['radius']+175]
        contact = dict(holeHandle=key[1],rarity=hole['mob']['rarity'],radius=hole['radius'],
            center=[hole['x'],hole['y']],firstObservedTick=ticks[0],
            firstZeroHealthTick=first_death if first_death<=ticks[-1] else None,
            holeFullReference={k:hole[k] for k in ('sequence','connection','relativeMs','offset','endOffset')})
        if near:
            minimum,tick = min(near)
            contact['flowerMinimum'] = dict(handle=flower_key[1],assumedAndIndependentlyMatchedRadius=25,
                centerDistance=minimum, sumOfRadii=hole['radius']+25,tick=tick,
                position=[flower[tick]['29'],flower[tick]['31']],
                reference=changes[flower_key][tick]['records'][-1],
                nearCircleSamples=sum(abs(d-hole['radius']-25)<.002 for d,_ in near),
                surrounding=[dict(tick=t,x=flower[t]['29'],y=flower[t]['31'],distance=distance(flower[t]),
                                  reference=changes[flower_key][t]['records'][-1])
                             for t in range(tick-4,tick+5) if t in flower])
        passages=[]
        for mkey,mob in entities.items():
            if mkey==key or mkey[0]!=key[0] or mob.get('petalOwner')!=32806:
                continue
            reach=hole['radius']+mob['radius']
            near_mob=[(distance(s),t) for t,s in tracks[mkey].items()
                      if ticks[0]<=t<first_death and s.get('11',255)>0 and distance(s)<reach-5]
            if not near_mob:
                continue
            minimum,tick=min(near_mob)
            passages.append(dict(handle=mkey[1],type=mob['mob']['type'],rarity=mob['mob']['rarity'],
                radius=mob['radius'],sumOfRadii=reach,minimumDistance=minimum,tick=tick,
                reference=changes[mkey][tick]['records'][-1],
                surrounding=[dict(tick=t,x=tracks[mkey][t]['29'],y=tracks[mkey][t]['31'],
                    distance=distance(tracks[mkey][t]),reference=changes[mkey][t]['records'][-1])
                    for t in range(tick-4,tick+5) if t in tracks[mkey]]))
        contact['unrelatedWildMobPassages']=sorted(passages,key=lambda p:p['minimumDistance'])[:4]
        contacts.append(contact)
    queens=[]
    for key,queen in entities.items():
        if queen['mob']['type']!=8:
            continue
        edges=[e for e in transitions if (e['epoch'],e['handle'])==key]
        pauses=[]
        for edge in edges:
            if edge['previousState']&2 or not edge['state']&2:
                continue
            end=next((e for e in edges if e['tick']>edge['tick'] and not e['state']&2),None)
            if not end:
                continue
            eggs=[]
            for ek,egg in entities.items():
                if egg['mob']['type']!=40 or egg.get('petalOwner')!=key[1]:
                    continue
                born=min(tracks[ek])
                if abs(born-end['tick'])>1:
                    continue
                offspring=[]
                for sk,soldier in entities.items():
                    if soldier['mob']['type']!=7 or soldier.get('petalOwner')!=ek[1]:
                        continue
                    hatch=min(tracks[sk]); ep=tracks[ek][born]; sp=tracks[sk][hatch]
                    offspring.append(dict(handle=sk[1],rarity=soldier['mob']['rarity'],
                        firstTick=hatch,secondsAfterEgg=clock[sk[0],hatch]-clock[ek[0],born],
                        firstPositionDistanceFromEgg=math.hypot(sp['29']-ep['29'],sp['31']-ep['31']),
                        reference=changes[sk][hatch]['records'][-1]))
                eggs.append(dict(handle=ek[1],rarity=egg['mob']['rarity'],firstTick=born,
                    position=[tracks[ek][born]['29'],tracks[ek][born]['31']],
                    reference=changes[ek][born]['records'][-1],offspring=offspring))
            pauses.append(dict(start=edge,end=end,durationSeconds=clock[key[0],end['tick']]-clock[key[0],edge['tick']],
                               alertedDuringLaying=bool(edge['state']&1),eggs=eggs))
        if pauses:
            queens.append(dict(handle=key[1],rarity=queen['mob']['rarity'],owner=queen.get('petalOwner'),
                               layingPauses=pauses))
    aggression=[]
    for edge in transitions:
        if edge['type'] not in (7,21) or edge['previousState']!=0 or edge['state']!=1:
            continue
        key=edge['epoch'],edge['handle']; tick=edge['tick']; track=tracks[key]; mob=entities[key]
        if (edge['healthBefore']<255 or edge['healthAfter']<255 or mob.get('petalOwner')!=32806
                or any(t not in track or t not in flower for t in (tick-1,tick))):
            continue
        previous,current=track[tick-1],track[tick]
        target=flower[tick-1]
        bearing=math.atan2(target['31']-previous['31'],target['29']-previous['29'])
        error=abs(math.remainder(current['32']/65536*math.tau-bearing,math.tau))
        if error>math.radians(.02):
            continue
        aggression.append(edge | dict(radius=mob['radius'],
            previousDistanceToFollowedFlower=math.hypot(previous['29']-target['29'],previous['31']-target['31']),
            firstAggressiveDistanceToFollowedFlower=math.hypot(current['29']-flower[tick]['29'],current['31']-flower[tick]['31']),
            facingErrorDegrees=math.degrees(error)))
    return dict(antHoleContacts=contacts,queenLaying=queens,cleanAggressionCandidates=aggression,
        aggressionLimitations=['Facing agrees with the previous-tick followed flower within0.02 degrees and HP stays255.',
            'Initial full equipment is not decoded; an earlier Poo and later Light Bulb can affect some windows.',
            'State transitions are sampled server decisions; the last passive distance need not be a failed range test.',
            '16*Soldier radius+25 and60*Spider radius+25 are candidate local scale fits, not recovered official formulas.',
            'No aggression parameter is changed based only on these candidates.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=ROOT/'docs/protocol/evidence/garden3-mob-audit.json')
    args = parser.parse_args()
    path = ROOT/'data/local/recording/Garden-3'
    frames, rows, follows = collect(path)
    report, tracks, entities, changes, clock, cameras = analyze(frames, rows, follows)
    report.update(mechanics(tracks,entities,changes,clock,report['stateTransitions']))
    # Private optional working cache is intentionally not a deliverable. Only
    # already-decoded entity data is retained, never transport/authentication.
    import pickle
    Path('/tmp/garden3-mob-tracks.pkl').write_bytes(pickle.dumps((tracks, entities, changes, clock, cameras)))
    report.update(schema='world.garden3-mob-audit/1', clientBuild=BUILD_2026_12_04,
        recording=str(path.relative_to(ROOT)),
        eventsSha256=hashlib.sha256((path/'events.ndjson').read_bytes()).hexdigest(),
        snapshots=len(frames), logicalEpochTicks=len({(f['world']['epoch'],f['world']['tick']) for f in frames}),
        connections=dict(Counter(f['connection'] for f in frames)),
        limitations=['Only independently recovered full schemas and checked known-handle sparse fields.',
                     'Merge by epoch/tick after per-connection decode; arrival time is not simulation time.',
                     'Adjacent alive intervals use native clock field85, excluding full resets.',
                     'Observed speeds can include turning, collision, slowing and recoil; stable is not a proof of maximum.',
                     'Census is visible known-layout entities, not total population; camera/follow is not every mob target.'])
    args.output.write_text(json.dumps(report,indent=2,ensure_ascii=False)+'\n')
    print(json.dumps({k:report[k] for k in ('snapshots','logicalEpochTicks','connections','followedHandles')}))
    print('conflicts',len(report['fieldConflicts']))
    for m in report['mobs']:
        print(m['sid'],m['rarity'],m['distinctEpochHandles'],[(x['state'],x['stableFourSpeeds']) for x in m['movement']])


if __name__ == '__main__':
    main()

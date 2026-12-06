#!/usr/bin/env python3
"""Reproduce Sewers mob geometry and motion measurements from checked records.

The recording changes shards: sockets32..36 are Garden; sockets38..42 are
Sewers. Within each shard, merge the five sockets by epoch/tick before carrying
state forward. A resumed socket may lack a hello, so DEC04 is explicit.
The optional pickle is a private world-frame cache produced by the same frozen
decoder. JSON output contains geometry/provenance, never raw protocol payloads.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from array import array
from bisect import bisect_right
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
from tools.recording import entities
from tools.recording.protocol import DecodeError
from tools.recording.audit.sewers_wire import sparse_with_extra
from tools.recording.versions import DEC04

NAMES = {21: 'Spider', 42: 'Fly', 52: 'Roach', 53: 'Moth', 80: 'Silverfish', 81: 'Garbage'}
STRIDE = 9  # tick,x,y,angle,health,state,attachedSource,lastFullTick,recordOffset


def distribution(values):
    ordered = sorted(values)
    if not ordered:
        return {'samples': 0}
    return dict(samples=len(ordered), minimum=ordered[0], maximum=ordered[-1],
                percentiles={str(p): ordered[int((len(ordered) - 1) * p / 100)]
                             for p in (10, 25, 50, 75, 90, 99)})


def stamp(frame, row=None):
    result = {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')}
    result.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'])
    if row:
        result.update(offset=row['offset'], endOffset=row['endOffset'])
    return result


def extract(frames):
    selected = sorted((f for f in frames if f['connection'] in
                       {f'page:28257.{i}' for i in range(38, 43)}),
                      key=lambda f: (f['world']['epoch'], f['world']['tick'], f['sequence']))
    meta, current, tracks, clocks, refs, census = {}, {}, {}, {}, {}, {}
    fields44, errors, bad_ticks = [], Counter(), defaultdict(list)
    for frame in selected:
        ep, tick = frame['world']['epoch'], frame['world']['tick']
        refs[ep, tick] = stamp(frame)
        data = frame['logical'][:frame['world']['entityEndOffset']]
        full = entities.scan_records(data, build=DEC04)[1]
        rows, visited = {row['offset']: row for row in full}, set()
        starts = {frame['world']['entityOffset']} | {row['endOffset'] for row in full}
        for start in sorted(starts):
            offset = start
            while offset + 5 < len(data) and offset not in visited:
                visited.add(offset)
                if offset in rows:
                    offset = rows[offset]['endOffset']
                    continue
                try:
                    row = sparse_with_extra(data, offset, build=DEC04)
                    if row.get('error'):
                        errors[row['error']] += 1
                        bad_ticks[ep].append(tick)
                        break
                    entities._following_header(data, row['endOffset'], DEC04)
                except DecodeError:
                    break
                rows[offset] = row
                offset = row['endOffset']
        for offset, row in sorted(rows.items()):
            handle, fields = row['handle'], row.get('fields', {})
            key = ep, handle
            if handle == 32776 and '85' in fields:
                clocks[ep, tick] = fields['85'] / 1000
            if row.get('mob'):
                mob = row['mob']
                group = mob['type'], mob['rarity']
                count = census.setdefault(group, dict(handles=set(), radii=set(), layers=Counter()))
                count['handles'].add(key)
                count['radii'].add(row['radius'])
                count['layers'][tuple(row.get('styleBytes', []))] += 1
                meta[key] = row | stamp(frame, row)
                current[key] = {'29': row['x'], '31': row['y'], '32': row['angle'],
                                '11': row['healthBytes'][0], '35': row.get('mobState', 0),
                                '44': row.get('attachedSource', 0), 'full': tick}
            elif key in current:
                current[key].update(fields)
            if key not in meta:
                continue
            state = current[key]
            values = (tick, state['29'], state['31'], state['32'], state['11'],
                      state['35'], state['44'], state['full'], offset)
            track = tracks.setdefault(key, array('d'))
            if track and track[-STRIDE] == tick:
                track[-STRIDE:] = array('d', values)
            else:
                track.extend(values)
            if '44' in fields:
                fields44.append(stamp(frame, row) | dict(handle=handle, fields=fields))
    return dict(tracks=tracks, entities=meta, clocks=clocks, refs=refs, census=census,
                fields44=fields44, parseErrors=dict(errors), badTicks=dict(bad_ticks),
                frames=len(selected))


def intro_census(frames):
    """Garden is a different shard, even when its epoch/tick matches Sewers."""
    groups, count = {}, 0
    names = {row['id']: row['name'] for row in json.loads(
        (ROOT / 'data/catalog/catalog.json').read_text())['mobs']}
    for frame in frames:
        if frame['connection'] not in {f'page:28257.{i}' for i in range(32, 37)}:
            continue
        count += 1
        data = frame['logical'][:frame['world']['entityEndOffset']]
        for row in entities.scan_records(data, build=DEC04)[1]:
            if not row.get('mob'):
                continue
            mob = row['mob']
            group = groups.setdefault((mob['type'], mob['rarity']),
                                      dict(handles=set(), radii=set(), styles=set()))
            group['handles'].add((frame['world']['epoch'], row['handle']))
            group['radii'].add(row['radius'])
            group['styles'].add(tuple(row.get('styleBytes', [])))
    return dict(worldFrames=count,
                connections=[f'page:28257.{i}' for i in range(32, 37)],
                census=[dict(type=kind, mob=names.get(kind, str(kind)), rarity=rarity,
                             handles=len(value['handles']), radii=sorted(value['radii']),
                             styles=[list(style) for style in sorted(value['styles'])])
                        for (kind, rarity), value in sorted(groups.items())])


def motions(data):
    all_rows, stable = defaultdict(list), defaultdict(list)
    clean_stable = defaultdict(list)
    for key, track in data['tracks'].items():
        previous, recent = None, []
        bad = sorted(set(data['badTicks'].get(key[0], [])))
        for offset in range(0, len(track), STRIDE):
            row = track[offset:offset + STRIDE]
            tick, x, y, angle, hp, state, attached, full, record_offset = row
            tick = int(tick)
            if previous:
                pt, px, py, pa, ph, ps, patt, pfull, _ = previous
                pt = int(pt)
                dt = data['clocks'].get((key[0], tick), 0) - data['clocks'].get((key[0], pt), 0)
                if tick == pt + 1 and .005 < dt < .1 and tick != full and min(hp, ph) > 0:
                    speed = math.hypot(x - px, y - py) / dt
                    omega = math.remainder((angle - pa) * math.tau / 65536, math.tau) / dt
                    sample = dict(epoch=key[0], handle=key[1], tick=tick, speed=speed,
                                  dt=dt, omega=omega, health=hp, state=state,
                                  fullTick=int(full), offset=int(record_offset),
                                  reference=data['refs'][key[0], tick])
                    group = (*[data['entities'][key]['mob'][k] for k in ('type', 'rarity')],
                             int(state))
                    all_rows[group].append(sample)
                    recent.append(sample)
                    recent = recent[-8:]
                    speeds = [item['speed'] for item in recent]
                    if len(recent) == 8 and min(speeds) > 5 and max(speeds) / min(speeds) < 1.02:
                        stable[group].append(sample)
                        # Unknown-record intervals cannot silently supply stale HP.
                        error_index = bisect_right(bad, tick) - 1
                        last_error = bad[error_index] if error_index >= 0 else -1
                        if (last_error < min(item['fullTick'] for item in recent) and
                                tick - full <= 300 and
                                all(item['health'] == hp and item['state'] == state for item in recent)):
                            clean_stable[group].append(sample)
                else:
                    recent = []
            previous = row
    return all_rows, stable, clean_stable


def attachment_intervals(data):
    result = defaultdict(list)
    for key, track in data['tracks'].items():
        if data['entities'][key]['mob']['type'] != 81:
            continue
        carrier, start = 0, 0
        for offset in range(0, len(track), STRIDE):
            tick, linked = int(track[offset]), int(track[offset + 6])
            if linked != carrier:
                if carrier:
                    result[key[0], carrier].append((start, tick))
                carrier, start = linked, tick
        if carrier:
            result[key[0], carrier].append((start, int(track[-STRIDE]) + 1))
    return result


def pickup_examples(data):
    result, tracks = [], data['tracks']
    ticks = {key: track[::STRIDE] for key, track in tracks.items()}
    for key, track in tracks.items():
        if data['entities'][key]['mob']['type'] != 81:
            continue
        for offset in range(STRIDE, len(track), STRIDE):
            before, row = track[offset - STRIDE:offset], track[offset:offset + STRIDE]
            carrier, tick = (key[0], int(row[6])), int(row[0])
            if (before[6] or not row[6] or row[0] != before[0] + 1 or carrier not in tracks or
                    data['entities'][carrier]['mob']['type'] != 80):
                continue
            index = bisect_right(ticks[carrier], tick) - 1
            if index < 0 or tracks[carrier][index * STRIDE] != tick:
                continue
            fish = tracks[carrier][index * STRIDE:(index + 1) * STRIDE]
            radius = data['entities'][key]['radius'] + data['entities'][carrier]['radius']
            distance = math.hypot(before[1] - fish[1], before[2] - fish[2])
            result.append(data['refs'][key[0], tick] | dict(
                garbage=key[1], silverfish=carrier[1], radiusSum=radius,
                distanceBeforeLink=distance, distanceToRadiusRatio=distance / radius,
                sameRarity=(data['entities'][key]['mob']['rarity'] ==
                            data['entities'][carrier]['mob']['rarity']),
                localOffset=[row[1], row[2]], recordOffset=int(row[8])))
    return result


def roach_fit(clean):
    samples = [item for group, rows in clean.items() if group[0] == 52 and group[2] == 1
               for item in rows]
    cohorts = []
    for health in sorted({item['health'] for item in samples}):
        rows = [item for item in samples if item['health'] == health]
        if len(rows) < 5:
            continue
        observed = statistics.median(item['speed'] for item in rows)
        predicted = 250 + 500 * math.sqrt(health / 255)
        cohorts.append(dict(healthByte=health, samples=len(rows), medianSpeed=observed,
                            modelSpeed=predicted, residual=observed - predicted,
                            example=rows[0]))
    # Fit all accepted cohorts with equal weight, so full-health observations
    # cannot overwhelm the damaged cohorts. Do not select samples by model error.
    xs = [math.sqrt(row['healthByte'] / 255) for row in cohorts]
    ys = [row['medianSpeed'] for row in cohorts]
    if len(xs) > 1:
        mx, my = statistics.mean(xs), statistics.mean(ys)
        slope = sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / sum((x - mx) ** 2 for x in xs)
        fitted = dict(offset=my - slope * mx, sqrtCoefficient=slope)
        slopes = [(ys[j] - ys[i]) / (xs[j] - xs[i])
                  for i in range(len(xs)) for j in range(i + 1, len(xs))]
        robust_slope = statistics.median(slopes)
        robust_fit = dict(offset=statistics.median(y - robust_slope * x for x, y in zip(xs, ys)),
                          sqrtCoefficient=robust_slope,
                          method='Theil-Sen across all accepted health-cohort medians; no error-based sample rejection')
    else:
        fitted, robust_fit = {}, {}
    return dict(model='250 + 500 * sqrt(healthByte/255)', provenance='recording fit, not a recovered constant',
                selection='eight consecutive ticks; speed ratio<1.02; unchanged health/state; '
                          'within300 ticks of full; no unknown sparse record since full',
                cohorts=cohorts, equalCohortLeastSquares=fitted, robustCohortFit=robust_fit,
                absoluteCohortResidual=distribution(abs(row['residual']) for row in cohorts),
                warning='Stable speed alone does not rule out collision, wall sliding or slowing effects. '
                        'All accepted cohort medians, including outliers, are retained. The square-root '
                        'model describes the dominant unimpeded trend and is a reconstruction default.',
                cohortMedianRmse=math.sqrt(statistics.mean(row['residual'] ** 2 for row in cohorts))
                    if cohorts else None)


def summarize(data):
    all_rows, stable, clean = motions(data)
    intervals = attachment_intervals(data)
    carrying = lambda item: any(a <= item['tick'] < b
                                for a, b in intervals[item['epoch'], item['handle']])
    silver = [item for group, rows in stable.items() if group[0] == 80 and group[2] == 1
              for item in rows]
    turns = [item for group, rows in all_rows.items() if group[0] == 80 and group[2] == 1
             for item in rows if 1.98 < abs(item['omega']) < 2.02]
    attachments = []
    for row in data['fields44']:
        key, carrier = (row['epoch'], row['handle']), (row['epoch'], row['fields']['44'])
        if (key not in data['entities'] or carrier not in data['entities'] or
                data['entities'][key]['mob']['type'] != 81 or
                data['entities'][carrier]['mob']['type'] != 80):
            continue
        attachments.append(row | dict(
            radiusSum=data['entities'][key]['radius'] + data['entities'][carrier]['radius']))
    return dict(schema='world.sewers-mob-audit/1', build=DEC04.build_hash,
        scope=dict(worldFrames=data['frames'], mobHandles=len(data['entities']),
                   mobSamples=sum(len(track) // STRIDE for track in data['tracks'].values()),
                   serverClocks=len(data['clocks']), connections=[f'page:28257.{i}' for i in range(38, 43)]),
        parseErrors=data['parseErrors'],
        census=[dict(type=kind, mob=NAMES.get(kind, str(kind)), rarity=rarity,
                     handles=len(value['handles']), radii=sorted(value['radii']),
                     styles=[dict(layer=style[0], flags=style[1], observations=count)
                             for style, count in sorted(value['layers'].items())])
                for (kind, rarity), value in sorted(data['census'].items())],
        stableDefinition='eight adjacent ticks, native field85 time interval5..100ms, positive health, '
                         'speed>5 units/s, max/min speed<1.02; full records excluded from velocity differences',
        stableSpeeds=[dict(type=kind, mob=NAMES.get(kind, str(kind)), rarity=rarity, state=state,
                           **distribution(item['speed'] for item in rows))
                      for (kind, rarity, state), rows in sorted(stable.items())],
        strictStableSpeeds=[dict(type=kind, rarity=rarity, state=state,
                                 **distribution(item['speed'] for item in rows))
                            for (kind, rarity, state), rows in sorted(clean.items())],
        silverfish=dict(carryingSpeed=distribution(item['speed'] for item in silver if carrying(item)),
                        angularCapPlateau=distribution(abs(item['omega']) for item in turns),
                        angularCapSelection='observed active angular velocities in1.98..2.02rad/s; '
                                            'reports plateau quantization, not an unbiased turn distribution',
                        turnExamples=turns[:6], attachmentExamples=attachments[:20],
                        pickups=pickup_examples(data)),
        roach=roach_fit(clean),
        unknowns=['No Super+ mob was observed in the Sewers shard; Super behavior uses current English wiki.',
                  'Unknown field intervals are excluded from the strict health fit.',
                  'Other flowers and friendly units can trigger aggro; followed-player distance alone is not an aggro constant.',
                  'Fly/Moth drive, inertia, sine shape and home leash are reconstruction fits, not uniquely identified server constants.',
                  'Off-screen deletion is not a death; visibility-limited spawn samples cannot estimate ordinary Garbage death probability.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--world-cache', type=Path, help='trusted local frozen-decoder world-frame pickle')
    parser.add_argument('--track-cache', type=Path, help='write extracted private compact tracks for follow-up analysis')
    parser.add_argument('--output', type=Path, default=ROOT / 'docs/protocol/evidence/sewers-mob-audit.json')
    args = parser.parse_args()
    recording = ROOT / 'data/local/recording/Sewers'
    frames = (pickle.load(args.world_cache.open('rb')) if args.world_cache else
              [frame for frame in decoded_frames(read_events(recording), build=DEC04) if 'world' in frame])
    data = extract(frames)
    if args.track_cache:
        with args.track_cache.open('wb') as stream:
            pickle.dump(data, stream)
    result = summarize(data)
    result['gardenIntro'] = intro_census(frames)
    metadata = json.loads((recording / 'metadata.json').read_text())
    result['recording'] = {key: metadata[key] for key in ('id', 'startedAt', 'stoppedAt', 'eventCount', 'frameCount')}
    with (recording / 'events.ndjson').open('rb') as stream:
        result['eventsSha256'] = hashlib.file_digest(stream, 'sha256').hexdigest()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, ensure_ascii=False) + '\n')
    print(f"wrote {args.output}: {data['frames']} frames, {len(data['entities'])} mob handles")


if __name__ == '__main__':
    main()

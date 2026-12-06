#!/usr/bin/env python3
"""Measure Ant Hole release batches from the two 2026-12-04 Garden captures.

Only boundary-checked known full records identify ants. Sparse reads are
restricted to exact handles already identified as holes. This is an evidence
audit, not a complete world replay; an absent record never proves absence.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
import statistics
from pathlib import Path
import sys

if __package__:
    from ..analyze import ROOT, read_events
    from .support import dec04_frames as decoded_frames
    from ..entities import scan_records, sparse_record
    from ..protocol import DecodeError
    from ..versions import BUILD_2026_12_04
else:
    sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
    from tools.recording.analyze import ROOT, read_events
    from tools.recording.audit.support import dec04_frames as decoded_frames
    from tools.recording.entities import scan_records, sparse_record
    from tools.recording.protocol import DecodeError
    from tools.recording.versions import BUILD_2026_12_04


ANT_NAMES = {5: 'ant_baby', 6: 'ant_worker', 7: 'ant_soldier', 8: 'ant_queen', 32: 'digger'}
RARITIES = ('common', 'unusual', 'rare', 'epic', 'legendary', 'mythic', 'ultra', 'super')


def stamp(frame, row):
    result = {key: frame[key] for key in
              ('sequence', 'connection', 'relativeMs', 'wallTimeMs') if key in frame}
    result.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'])
    result.update({key: row[key] for key in
                   ('handle', 'offset', 'endOffset', 'header', 'flags', 'componentMask',
                    'x', 'y', 'radius', 'healthBytes', 'mob') if key in row})
    if 'fields' in row:
        result['fields'] = row['fields']
    return result


def count_types(rows):
    counts = Counter(ANT_NAMES[row['mob']['type']] for row in rows)
    return dict(sorted(counts.items()))


def count_rarities(rows):
    counts = Counter((ANT_NAMES[row['mob']['type']], row['mob']['rarity']) for row in rows)
    return {kind: {RARITIES[rarity]: count for (name, rarity), count in sorted(counts.items())
                   if name == kind} for kind in sorted({key[0] for key in counts})}


def motion_cases(frames, holes, first):
    # These cases are selected by their observed full identities, not a guess
    # from arbitrary sparse bytes. The windows retain the leash transitions,
    # an isolated baby and two overlapping/dead birth transients.
    cases = [
        ('worker_home_return', 14715419, 11241916, 972370, 972426),
        ('baby_home_return', 11277214, 11241916, 972380, 972470),
        ('isolated_new_baby', 12915764, 12197980, 972039, 972181),
        ('crowded_new_baby', 8563266, 12197980, 972190, 972226),
        ('dead_new_baby_drift', 11835733, 11241916, 972495, 972531),
    ]
    wanted = {handle for _, handle, _, _, _ in cases} | {9256822}
    state, previous = {}, {}
    tracks = defaultdict(list)
    for frame in sorted(frames, key=lambda frame: (frame['world']['epoch'], frame['world']['tick'])):
        for handle in frame['world']['deleted']:
            state.pop(handle, None)
            previous.pop(handle, None)
        try:
            # The time entity is the first checked sparse record. Field85 is
            # the client-consumed monotonic millisecond clock, not capture time.
            clock_row = sparse_record(frame['logical'], frame['world']['entityOffset'],
                                      build=BUILD_2026_12_04)
            clock = clock_row['fields'].get('85')
        except DecodeError:
            continue
        if clock is None:
            continue
        for row in scan_records(frame['logical'], wanted, build=BUILD_2026_12_04)[1]:
            handle = row['handle']
            if handle not in wanted:
                continue
            if 'mob' in row:
                state[handle] = {key: row[key] for key in ('x', 'y', 'radius', 'mobState')
                                 if key in row}
                state[handle]['healthByte'] = row['healthBytes'][0]
            elif handle in state:
                for field, key in [('29', 'x'), ('31', 'y'), ('35', 'mobState'),
                                   ('11', 'healthByte')]:
                    if field in row.get('fields', {}):
                        state[handle][key] = row['fields'][field]
            else:
                continue
            current = dict(tick=frame['world']['tick'], sequence=frame['sequence'],
                           connection=frame['connection'], monotonicMilliseconds=clock,
                           **state[handle])
            old = previous.get(handle)
            if old:
                seconds = (clock - old['monotonicMilliseconds']) / 1000
                if 0 < seconds <= .2:
                    current['deltaSeconds'] = seconds
                    current['speed'] = math.dist((current['x'], current['y']),
                                                 (old['x'], old['y'])) / seconds
            previous[handle] = current
            tracks[handle].append(current)
    result = []
    for label, handle, hole_handle, start, end in cases:
        hole = holes.get((1, hole_handle))
        if not hole:
            continue
        trace = []
        for row in tracks[handle]:
            tick = row['tick']
            if not start <= tick <= end:
                continue
            # Keep every tick at the two outward threshold crossings and
            # otherwise every fifth tick, plus the window endpoints.
            crossing = (label == 'worker_home_return' and 972374 <= tick <= 972383 or
                        label == 'baby_home_return' and 972384 <= tick <= 972393)
            if not crossing and tick % 5 != 1 and tick not in (start, end):
                continue
            distance = math.dist((row['x'], row['y']), (hole['x'], hole['y']))
            trace.append(row | dict(centerDistance=distance,
                                    surfaceGap=distance - hole['radius'] - row['radius']))
        result.append(dict(case=label, handle=handle, holeHandle=hole_handle,
                           units='world units/second; native field85 milliseconds', trace=trace))
    queen = tracks[9256822]
    starts, ends = [], []
    previous_state = 0
    for row in queen:
        laying = row.get('mobState', 0) & 2
        if laying and not previous_state & 2:
            starts.append(row)
        elif not laying and previous_state & 2:
            ends.append(row)
        previous_state = row.get('mobState', 0)
    windows = []
    eggs = [row for row in first.values() if row['mob']['type'] == 40]
    soldiers = [row for row in first.values() if row['mob']['type'] == 7 and row['tick'] > 972500]
    all_clock = {}
    for frame in frames:
        try:
            row = sparse_record(frame['logical'], frame['world']['entityOffset'], build=BUILD_2026_12_04)
            if '85' in row['fields']:
                all_clock[frame['world']['tick']] = row['fields']['85']
        except DecodeError:
            pass
    for start, end in zip(starts, ends):
        egg = next((egg for egg in eggs if egg['tick'] == end['tick']), None)
        item = dict(start=start, end=end,
                    pauseSeconds=(end['monotonicMilliseconds'] - start['monotonicMilliseconds']) / 1000)
        if egg:
            item['eggFirstFull'] = egg
            matching = [soldier for soldier in soldiers if soldier['tick'] > egg['tick'] and
                        math.dist((egg['x'], egg['y']), (soldier['x'], soldier['y'])) < .0001]
            if matching:
                soldier = min(matching, key=lambda row: row['tick'])
                item['soldierFirstFull'] = soldier
                item['hatchSeconds'] = (all_clock[soldier['tick']] - all_clock[egg['tick']]) / 1000
        windows.append(item)
    chase = [row for row in queen if 972550 <= row['tick'] <= 972565 and 'speed' in row]
    queen_result = dict(handle=9256822,
        layingIntervalsSeconds=[(b['monotonicMilliseconds'] - a['monotonicMilliseconds']) / 1000
                                for a, b in zip(starts, starts[1:])],
        layingWindows=windows,
        chasePlateau=dict(fromTick=972550, toTick=972565, samples=chase,
                          minimum=min(row['speed'] for row in chase),
                          median=statistics.median(row['speed'] for row in chase),
                          maximum=max(row['speed'] for row in chase)),
        limitation='One Unusual hole-spawned Queen; exact egg interval randomization and other rarities are not isolated.')
    return result, queen_result


def audit(name):
    path = ROOT / 'data/local/recording' / name
    frames = [frame for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04)
              if 'world' in frame]
    full = []
    holes = {}
    for frame in frames:
        for row in scan_records(frame['logical'], build=BUILD_2026_12_04)[1]:
            mob = row.get('mob', {})
            if 5 <= mob.get('type', 0) <= 9 or mob.get('type') in (32, 40):
                item = stamp(frame, row)
                full.append(item)
                if mob['type'] == 9:
                    key = item['epoch'], item['handle']
                    if key not in holes or item['tick'] < holes[key]['tick']:
                        holes[key] = item
    first = {}
    for row in sorted(full, key=lambda row: (row['epoch'], row['tick'], row['sequence'])):
        first.setdefault((row['epoch'], row['handle']), row)

    # A handle is never treated as a hole solely because its bytes appear in a
    # float or string. Its identity above comes from a complete known full.
    handles = {handle for _, handle in holes}
    changes = defaultdict(list)
    for frame in frames:
        for row in scan_records(frame['logical'], handles, build=BUILD_2026_12_04)[1]:
            key = frame['world']['epoch'], row['handle']
            if key not in holes:
                continue
            health = row.get('fields', {}).get('11')
            if health is None and 'healthBytes' in row:
                health = row['healthBytes'][0]
            if health is not None:
                item = stamp(frame, row)
                item['healthByte'] = health
                changes[key].append(item)

    results = []
    for key, hole in sorted(holes.items()):
        timeline, previous = [], None
        for row in sorted(changes[key], key=lambda row: (row['tick'], row['sequence'])):
            if row['healthByte'] != previous:
                timeline.append(row)
                previous = row['healthByte']
        origin = hole['x'], hole['y']
        centered = [row for (epoch, _), row in first.items()
                    if epoch == key[0] and row['mob']['type'] in ANT_NAMES and
                    row['tick'] >= hole['tick'] and
                    math.dist(origin, (row['x'], row['y'])) < 0.0001]
        batches = []
        grouped = defaultdict(list)
        for row in centered:
            grouped[row['tick']].append(row)
        for tick, rows in sorted(grouped.items()):
            before = [row for row in timeline if row['tick'] < tick]
            after = [row for row in timeline if tick <= row['tick'] <= tick + 4]
            batches.append(dict(tick=tick, counts=count_types(rows), rarities=count_rarities(rows),
                                previousHealthByte=before[-1]['healthByte'] if before else None,
                                currentHealthByte=after[0]['healthByte'] if after else
                                    (before[-1]['healthByte'] if before else None),
                                maximumCenterOffset=max(math.dist(origin, (r['x'], r['y']))
                                                        for r in rows),
                                entities=sorted(rows, key=lambda row: row['handle'])))
        initial_candidates = [row for (epoch, _), row in first.items()
                              if epoch == key[0] and row['mob']['type'] in ANT_NAMES and
                              row['tick'] == hole['tick'] and
                              math.dist(origin, (row['x'], row['y'])) <= 60]
        results.append(dict(handle=key[1], firstObserved=hole,
                            healthChanges=timeline,
                            exactCenterReleaseCounts=count_types(centered),
                            exactCenterReleaseRarities=count_rarities(centered),
                            batches=batches,
                            nearbyOnFirstView=dict(radius=60, counts=count_types(initial_candidates),
                                entities=sorted(initial_candidates, key=lambda row: row['handle']),
                                limitation='Same-view proximity and arriving flags do not establish birth or summoner identity.')))
    metadata = json.loads((path / 'metadata.json').read_text())
    motion, queen = motion_cases(frames, holes, first) if name == 'Garden-AntHole' else ([], None)
    return dict(recording=str(path.relative_to(ROOT)),
                eventsSha256=hashlib.sha256((path / 'events.ndjson').read_bytes()).hexdigest(),
                worldSnapshots=len(frames),
                connections=dict(sorted(Counter(frame['connection'] for frame in frames).items())),
                firstAntTypeCounts=count_rarities([row for row in first.values()
                                                  if row['mob']['type'] in ANT_NAMES]),
                holes=results,
                motionCases=motion,
                queen=queen,
                canvasSegments=[dict(file=v['file'],
                    fromMs=v['wallTimeMs'] - metadata['startedAt'],
                    toMs=v.get('stoppedAt', v['wallTimeMs']) - metadata['startedAt'])
                    for v in metadata['videos'].values() if v.get('bytes')])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path,
                        default=ROOT / 'docs/protocol/evidence/garden-ant-hole-audit.json')
    args = parser.parse_args()
    report = dict(schema='world.garden-ant-hole-audit/1', clientBuild=BUILD_2026_12_04,
        method=['Use the explicitly frozen current codec independently for every physical socket.',
                'Identify mobs through supported full component masks and checked following boundaries.',
                'Order same-epoch records by server tick; deduplicate full identities across sockets.',
                'Read health only through exact already-identified hole handles (current sparse field11).',
                'Associate a first ant full at precisely the stationary hole center with that release batch.',
                'Selected motion windows use native monotonic milliseconds field85 and update mob_state35.',
                'Preserve normalized health bytes and source locations; do not infer exact real HP.'],
        limitations=['Known-layout scanning does not recover all entities or prove a missing entity never existed.',
                     'Arriving header flags signify entry into projection, which may be view entry rather than birth.',
                     'The initial 3/2/1 ant attribution comes from wiki and matching nearby observed composition.',
                     'A sudden health jump crosses many release thresholds, preventing independent threshold fits.',
                     'Unusual samples show same-rarity and one-lower ants; a 50% rarity split is only a local fit.',
                     'Server tick is retained for ordering; receive-time delay must not be used as a fixed simulation clock.',
                     'This capture sees 24 additional Soldiers per hole versus 25 implied by the English lifetime total26.'],
        recordings=[audit(name) for name in ('Garden-2', 'Garden-AntHole')])
    args.output.write_text(json.dumps(report, indent=2, ensure_ascii=False) + '\n')
    print(f'Wrote {args.output}')


if __name__ == '__main__':
    main()

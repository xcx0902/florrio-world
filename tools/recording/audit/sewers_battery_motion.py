#!/usr/bin/env python3
"""Compare captured Battery arcs with surviving mobs' server-clock motion.

The two shards are deliberately measured separately. Optional pickle inputs
are trusted local decode/history caches, never recording-supplied pickle data.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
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
from tools.recording.audit.sewers_battery import Samples, point, provenance
from tools.recording.audit.sewers_physics import extract
from tools.recording.audit.sewers_wire import sparse_for_handles, world_commands
from tools.recording.versions import BUILD_2026_12_04

SOURCES = {
    'sewers': dict(name='Sewers', owner=51941168, start=3679411, end=3691610,
                   sockets={f'page:28257.{i}' for i in range(38, 43)}),
    'battery': dict(name='Sewers-Battery', owner=50503564, start=3954140, end=3962105,
                    sockets={f'page:68090.{i}' for i in (58, 59, 61, 62, 63)}),
}
SELECTED = {(3690495, 6642942), (3690552, 48567468), (3690900, 46869942),
            (3959099, 34525950), (3959282, 50340802),
            (3960499, 35311210), (3960499, 51225988)}


def speed(a, b, clocks):
    return math.dist(point(a), point(b)) * 1000 / (clocks[b['tick']] - clocks[a['tick']])


def roots(arc, arcs, visited=frozenset()):
    source = tuple(arc['source'])
    if source in visited:
        return []
    preceding = [other for other in arcs if other['target'] == arc['source']]
    return ([arc] if not preceding else
            [root for other in preceding for root in roots(other, arcs, visited | {source})])


def measure(frames, history, clocks, owner):
    samples = Samples(history)
    unique, diagnostics = {}, Counter()
    for frame in frames:
        for row in world_commands(frame):
            diagnostics['unknownCommandStops'] += 'stopped' in row
            if row.get('command') == 75 and 'target' in row:
                unique.setdefault((row['tick'], tuple(row['source']), tuple(row['target'])), row)
    arcs_by_tick, hits = defaultdict(list), {}
    for arc in unique.values():
        tick = arc['tick']
        arcs_by_tick[tick].append(arc)
        match = samples.match(tick, arc['target'])
        if match and match[0] < .01 and tick in clocks:
            hits.setdefault((tick, match[1]), dict(arc=arc, row=match[2]))
    hit_ticks = defaultdict(set)
    for tick, handle in hits:
        hit_ticks[handle].add(tick)
    cohort, selected = [], []
    for (tick, handle), hit in sorted(hits.items()):
        time = clocks[tick]
        rows = [row for key, row in sorted(history[handle].items())
                if key in clocks and -250 <= clocks[key] - time <= 800]
        before = [row for row in rows if row['tick'] < tick]
        late = [row for row in rows if 400 <= clocks[row['tick']] - time <= 800]
        if len(before) < 3 or len(late) < 3:
            continue
        if any(row.get('health', 255) <= 0 or row.get('renderFlags', 0) & 1 for row in rows):
            continue
        pairs = list(zip(rows, rows[1:]))
        if any(b['tick'] != a['tick'] + 1 or
               not 10 < clocks[b['tick']] - clocks[a['tick']] < 100 for a, b in pairs):
            continue
        if speed(before[0], before[-1], clocks) <= 30:
            continue
        if any(key != tick and abs(clocks[key] - time) < 1500 for key in hit_ticks[handle]):
            continue
        root_arcs = roots(hit['arc'], arcs_by_tick[tick])
        flower = samples.at(owner, tick)
        if not flower or not root_arcs:
            continue
        root_distance = min(math.dist(arc['source'], point(flower)) for arc in root_arcs)
        # Contact-phase positions may precede the published flower position.
        # This gate excludes unrelated flowers, rather than fitting that phase.
        if root_distance > 32:
            continue
        pre = [speed(a, b, clocks) for a, b in pairs if b['tick'] <= tick]
        post = [(a, b, speed(a, b, clocks)) for a, b in pairs
                if a['tick'] >= tick and clocks[b['tick']] - time <= 500]
        if not post:
            continue
        entry = dict(tick=tick, handle=handle, mob=hit['row']['mob'],
                     preMedianSpeed=statistics.median(pre),
                     firstPostMs=clocks[post[0][1]['tick']] - time,
                     firstPostDisplacement=math.dist(point(post[0][0]), point(post[0][1])),
                     firstPostSpeed=post[0][2], postMinSpeed=min(row[2] for row in post),
                     postMaxSpeed=max(row[2] for row in post),
                     postTravel=sum(math.dist(point(a), point(b)) for a, b, _ in post),
                     rootDistanceToFlower=root_distance)
        cohort.append(entry)
        if (tick, handle) in SELECTED:
            selected.append(entry | dict(arc=hit['arc'], rootArcs=root_arcs, rows=rows))
    return dict(geometricArcs=len(unique), matchedTargetTicks=len(hits),
                diagnostics=dict(diagnostics), cohortCount=len(cohort),
                cohortByMob=dict(Counter(row['mob']['type'] for row in cohort)),
                cohort=cohort), selected


def raw_examples(selected, frames, clocks, source):
    by_sequence = {frame['sequence']: frame for frame in frames}

    def raw(row):
        frame = by_sequence[row['sequence']]
        end = row['endOffset']
        following = frame['logical'][end:end + 64]
        if following[:4] == b'\0' * 4:
            following = following[:4]
        return provenance(row) | dict(recordHex=frame['logical'][
            row['offset']:end].hex(), followingHex=following.hex())

    result = []
    for entry in selected:
        rows = entry.pop('rows')
        trace = []
        for row in rows:
            frame = by_sequence[row['sequence']]
            clock = next(clock for clock in sparse_for_handles(frame, {32776})
                         if '85' in clock['fields'])
            trace.append(raw(row) | dict(position=point(row), health=row.get('health', 255),
                renderFlags=row.get('renderFlags', 0), serverTimeMs=clocks[row['tick']],
                clock=raw(clock)))
        arc, root_arcs = entry.pop('arc'), entry.pop('rootArcs')
        frame = by_sequence[arc['sequence']]
        video = max((video for video in source['videos'].values()
                     if video['bytes'] and video['wallTimeMs'] <= frame['wallTimeMs']),
                    key=lambda video: video['wallTimeMs'])
        result.append(entry | dict(arc=arc | raw(arc),
            rootArcs=[root | raw(root) for root in root_arcs],
            video=dict(file=video['file'],
                       eventSeconds=(frame['wallTimeMs'] - video['wallTimeMs']) / 1000),
            trace=trace))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in SOURCES:
        parser.add_argument(f'--{key}-decoded-cache', type=Path)
        parser.add_argument(f'--{key}-history-cache', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    reports = []
    for key, source in SOURCES.items():
        recording = ROOT / 'data/local/recording' / source['name']
        cache = getattr(args, f'{key}_decoded_cache')
        history_cache = getattr(args, f'{key}_history_cache')
        decoded = (pickle.load(cache.open('rb')) if cache else
                   decoded_frames(read_events(recording), build=BUILD_2026_12_04))
        frames = [frame for frame in decoded if frame.get('connection') in source['sockets'] and
                  source['start'] <= frame.get('world', {}).get('tick', -1) < source['end']]
        history, clocks, _ = (pickle.load(history_cache.open('rb')) if history_cache else
                              extract(frames, source['owner']))
        report, selected = measure(frames, history, clocks, source['owner'])
        report.update(recording=str(recording.relative_to(ROOT)), owner=source['owner'],
            eventsSha256=hashlib.sha256((recording / 'events.ndjson').read_bytes()).hexdigest(),
            tickRange=[source['start'], source['end']], connections=sorted(source['sockets']),
            worldSnapshots=len(frames), examples=raw_examples(selected, frames, clocks,
                json.loads((recording / 'metadata.json').read_text())))
        reports.append(report)
        print(source['name'], report['cohortCount'], report['cohortByMob'])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(dict(schema='world.sewers-battery-motion/1',
        buildHash=BUILD_2026_12_04, sources=reports, limitations=[
            'Sewers uses its first life only; this is a bounded motion audit, not a complete replay.',
            'Only known arc commands and exactly matched live target positions are measured.',
            'Cohorts require continuous adjacent ticks, live health, pre-hit movement and no other '
            'decoded hit within 1.5 seconds. Unknown command tails may hide additional hits.',
            'Root proximity identifies the recorded flower; contact-phase flower coordinates '
            'can differ slightly from that tick\'s published coordinates.',
            'World displacement includes inertia, collisions, steering and health-dependent speed. '
            'These observations reject a fixed immobilization, but do not uniquely recover any '
            'instantaneous change to a hidden movement input.',
            'Video eventSeconds marks packet arrival relative to canvas start, not exact rendering time.'
        ]), indent=2) + '\n')


if __name__ == '__main__':
    main()

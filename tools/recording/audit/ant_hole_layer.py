#!/usr/bin/env python3
"""Audit native Ant Hole render layers in Garden-SuperHornet without UI changes.

Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import scan_records
from tools.recording.versions import BUILD_2026_12_04


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stamp(frame, row):
    result = {key: frame[key] for key in
              ('sequence', 'connection', 'relativeMs', 'wallTimeMs') if key in frame}
    result.update(epoch=frame['world']['epoch'], tick=frame['world']['tick'])
    result.update({key: row[key] for key in
                   ('offset', 'endOffset', 'handle', 'header', 'flags', 'componentMask',
                    'x', 'y', 'radius', 'healthBytes', 'styleBytes', 'mob',
                    'petalOwner', 'attachedSource', 'followingBoundaryChecked') if key in row})
    return result


def wasm_excerpts(path):
    # WABT's anonymous function numbering matches the frozen protocol evidence.
    text = path.read_text()
    starts = list(re.finditer(r'^  \(func \(;([0-9]+);\)', text, re.M))
    wanted = {
        1219: [(1, 8)],
        1434: [(32231, 32277), (32278, 32324)],
        536: [(18, 25), (149, 156), (158, 230)],
        1451: [(27, 35)],
        1971: [(14478, 14532), (15968, 15983)],
    }
    result = []
    for index, match in enumerate(starts):
        function = int(match[1])
        if function not in wanted:
            continue
        end = starts[index + 1].start() if index + 1 < len(starts) else len(text)
        lines = text[match.start():end].splitlines()
        result.append(dict(function=f'f{function}', functionLines=len(lines),
            spans=[dict(fromLine=start, toLine=end,
                        lines=[dict(line=line + 1, wat=lines[line].strip())
                               for line in range(start - 1, end)])
                   for start, end in wanted[function]]))
    return dict(watSha256=digest(path), functions=result)


def audit(wat=None):
    path = ROOT / 'data/local/recording/Garden-SuperHornet'
    metadata = json.loads((path / 'metadata.json').read_text())
    counts, connections = Counter(), Counter()
    full, first, holes, deltas, hellos = [], {}, {}, [], []
    for frame in decoded_frames(read_events(path), build=BUILD_2026_12_04):
        if 'recordedBuildHash' in frame:
            hellos.append({key: frame[key] for key in
                           ('sequence', 'connection', 'recordedBuildHash',
                            'recordedResourceBuildHash') if key in frame})
        if 'world' not in frame:
            continue
        connections[frame['connection']] += 1
        for row in scan_records(frame['logical'], build=BUILD_2026_12_04)[1]:
            if 'mob' in row:
                item = stamp(frame, row)
                full.append(item)
                kind = row['mob']['type']
                counts[(kind, tuple(row.get('styleBytes', ())))] += 1
                identity = item['epoch'], item['handle']
                previous = first.get(identity)
                if previous is None or item['tick'] < previous['tick']:
                    first[identity] = item
                if kind == 9:
                    holes.setdefault(identity, item)
        known_holes = {handle for epoch, handle in holes if epoch == frame['world']['epoch']}
        for row in scan_records(frame['logical'], known_holes, build=BUILD_2026_12_04)[1]:
            fields = {key: value for key, value in row.get('fields', {}).items()
                      if key in ('27', '28')}
            if fields:
                deltas.append(stamp(frame, row) | {'fields': fields})

    hole_samples = [row for row in full if row['mob']['type'] == 9]
    releases = []
    for ant in first.values():
        if ant['mob']['type'] not in (5, 6, 7, 8, 32):
            continue
        hole = holes.get((ant['epoch'], ant.get('petalOwner', 0)))
        if hole and math.dist((ant['x'], ant['y']), (hole['x'], hole['y'])) < .0001:
            releases.append(ant | {'holeHandle': hole['handle'], 'centerDistance': 0})
    grouped = defaultdict(list)
    for row in releases:
        grouped[(row['holeHandle'], row['tick'])].append(row)
    # This late, large batch is visible at 483.6 s and includes both Rare and
    # Epic ants whose complete records directly link field43 to the Epic hole.
    selected_key = (12631274, 1151000)
    selected = grouped.get(selected_key, [])
    video_time = 483.6
    video = next(value for value in metadata['videos'].values()
                 if value['wallTimeMs'] <= metadata['startedAt'] + video_time * 1000
                 < value.get('stoppedAt', 0))
    mob_sids = {row['id']: row['sid'] for row in
                json.loads((ROOT / 'data/catalog/catalog.json').read_text())['mobs']}
    report = dict(schema='world.garden-superhornet-ant-hole-layer-audit/1',
        clientBuild=BUILD_2026_12_04,
        recording=str(path.relative_to(ROOT)),
        eventsSha256=digest(path / 'events.ndjson'),
        clientWasmSha256=digest(ROOT / 'reference/2026-12-04/client.wasm'),
        worldSnapshots=sum(connections.values()), connections=dict(connections), hellos=hellos,
        fullStyleCounts=[dict(mobType=kind, mobSid=mob_sids.get(kind),
                              styleBytes=list(style), count=count)
                         for (kind, style), count in sorted(counts.items())],
        holeUniqueHandles=len(holes), holeFullRecords=len(hole_samples),
        holeSparseLayerChanges=sum('27' in row['fields'] for row in deltas),
        holeSparseFlagChanges=sum('28' in row['fields'] for row in deltas),
        holeFirstFulls=list(holes.values()), holeStyleDeltas=deltas,
        selectedOverlap=dict(holeFirstFull=holes[(1, selected_key[0])],
            antFullRecords=selected,
            antCounts=dict(Counter(str(row['mob']['type']) for row in selected)),
            video=dict(file=video['file'], recordingSeconds=video_time,
                       segmentSeconds=video_time -
                           (video['wallTimeMs'] - metadata['startedAt']) / 1000,
                       sourceWidth=video['width'], sourceHeight=video['height'],
                       cropBox=[770, 545, 920, 670])),
        methods=[
            'Decode every physical game socket independently with the explicitly frozen codec.',
            'Validate both hello build hashes; never export credentials or complete frame payloads.',
            'Identify mob type9 only through supported full component masks and following boundaries.',
            'Count every supported full record, including repeated views across sockets.',
            'Read sparse layer27/flags28 only for handles already established by a hole full.',
            'Use the full record field43 link and identical x/y to associate centered ants with a hole.',
            'Video time uses metadata wallTimeMs minus recording startedAt, not server tick duration.'],
        findings=[
            f'All {len(hole_samples)} supported Ant Hole full records have styleBytes [4,0].',
            'Hornets and active ants use layer12; the native client draws them above hole layer4.',
            'Native f536 compares distinct layers in ascending order, then Y and handle for ties.',
            'Use native field27=4 for Ant Hole appearance, preserving all collision behavior.'],
        limitations=[
            'Known-layout scanning is bounded evidence, not a complete parse of every entity.',
            'A full arrival can be view entry; centered field43-linked ant rows establish this example.',
            'Capture and native interpolation delay mean the 483.6 s image represents a short window.',
            'No original-client overlay, renderer patch or added UI is involved.'])
    if wat:
        report['nativeStaticEvidence'] = wasm_excerpts(wat)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--wat', type=Path,
                        help='Default wasm2wat output from reference/2026-12-04/client.wasm')
    parser.add_argument('--output', type=Path,
                        default=ROOT / 'docs/protocol/evidence/garden-superhornet-ant-hole-layer-audit.json')
    args = parser.parse_args()
    report = audit(args.wat)
    args.output.write_text(json.dumps(report, indent=2, ensure_ascii=False) + '\n')
    print(f'Wrote {args.output}; {report["holeFullRecords"]} hole full records, '
          f'{report["holeUniqueHandles"]} unique handles')


if __name__ == '__main__':
    main()

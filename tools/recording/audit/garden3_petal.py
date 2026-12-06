#!/usr/bin/env python3
"""Boundary-checked Garden-3 petal census and original-client attributes.

Only world snapshots enter this report. Full-record sightings are not equated
with loadout slots, kills, respawns or a complete replay of unknown layouts.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import RARITIES, scan_records
from tools.recording.versions import BUILD_2026_12_04

FOLLOWED_FLOWER = 52303023


def inventory(frames, catalog, behaviors):
    groups = {}
    snapshots = Counter()
    epoch_ticks = set()
    for frame in frames:
        world = frame.get('world')
        if not world:
            continue
        snapshots[frame['connection']] += 1
        epoch_ticks.add((world['epoch'], world['tick']))
        if world['epoch'] != 1:
            continue  # Epoch zero is the lobby's independent scene.
        for row in scan_records(frame['logical'], build=BUILD_2026_12_04)[1]:
            petal = row.get('petal', {})
            if not petal.get('type') or not row.get('followingBoundaryChecked'):
                continue
            key = petal['type'], petal['rarity'], row['petalOwner']
            group = groups.setdefault(key, dict(handles=set(), radii=set(), first=None,
                                                last=None, observations=0))
            group['handles'].add(row['handle'])
            group['radii'].add(row['radius'])
            group['observations'] += 1
            witness = {k: frame[k] for k in ('sequence', 'connection', 'relativeMs')}
            witness.update(tick=world['tick'], handle=row['handle'], offset=row['offset'],
                           endOffset=row['endOffset'], radius=row['radius'])
            if group['first'] is None or witness['tick'] < group['first']['tick']:
                group['first'] = witness
            if group['last'] is None or witness['tick'] > group['last']['tick']:
                group['last'] = witness
    by_id = {row['id']: row for row in catalog['petals']}
    result = []
    for (type_id, rarity, owner), group in sorted(groups.items()):
        definition = by_id[type_id]
        behavior = behaviors['petals'][definition['sid']]
        # Activation/reload/copy values inherit from lower rarity exports;
        # attributes in the matching rarity are retained without rounding.
        inherited = {}
        attributes = {}
        for row in definition['rarities']:
            if row['rarity'] > rarity:
                break
            derived = row.get('derived', {})
            for name in ('reloadMs', 'activationMs', 'numCopies'):
                if name in derived:
                    inherited[name] = derived[name]
            if row['rarity'] == rarity:
                attributes = derived.get('attributes', {})
        result.append(dict(type=type_id, sid=definition['sid'], rarity=rarity,
                           raritySid=RARITIES[rarity], owner=owner,
                           followedFlower=owner == FOLLOWED_FLOWER,
                           distinctHandles=len(group['handles']),
                           fullRecordObservations=group['observations'],
                           observedRadii=sorted(group['radii']),
                           firstFullWitness=group['first'], lastFullWitness=group['last'],
                           exportedAttributes=attributes, inheritedTiming=inherited,
                           ability=behavior.get('ability'), activation=behavior.get('activation'),
                           wikiEvidence=behavior.get('evidence', [])))
    return dict(worldSnapshots=sum(snapshots.values()), connections=dict(sorted(snapshots.items())),
                distinctEpochTicks=len(epoch_ticks), followedFlower=FOLLOWED_FLOWER,
                distinctPetalTypes=len({row['type'] for row in result}),
                followedPetalTypes=len({row['type'] for row in result if row['followedFlower']}),
                petals=result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Garden-3')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    report = dict(schema='world.garden3-petal-audit/1', clientBuild=BUILD_2026_12_04,
                  recording=str(args.recording.relative_to(ROOT)),
                  eventsSha256=hashlib.sha256((args.recording / 'events.ndjson').read_bytes()).hexdigest(),
                  limitations=[
                      'Known complete full layouts and following boundaries only; no absence claims.',
                      'Physical sockets decode independently; sightings are grouped by epoch and full handle.',
                      'Epoch zero is the lobby scene; the inventory describes epoch one only.',
                      'First/last full sightings are not spawn/death times or equip/unequip edges.',
                      'Distinct handles are not the simultaneous number of copies or equipped slots.',
                      'Exported tooltip attributes are independent static evidence, not measurements of damage.',
                      'No authentication, account identifiers or reliable-message bytes are retained.',
                  ])
    report.update(inventory(decoded_frames(read_events(args.recording), build=BUILD_2026_12_04),
                            json.loads((ROOT / 'data/catalog/catalog.json').read_text()),
                            json.loads((ROOT / 'data/behaviors/behaviors.json').read_text())))
    args.output.write_text(json.dumps(report, indent=2, ensure_ascii=False) + '\n')


if __name__ == '__main__':
    main()

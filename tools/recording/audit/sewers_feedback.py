#!/usr/bin/env python3
"""Reproduce Sewers damage feedback and native Second Chance HUD evidence.

Only selected shards and verified view-follow handles are considered. Command
parsing stops at unknown payload lengths; absence counts are bounded by those
successfully parsed tails. The short poison window additionally retains every
raw command tail, so its complete coverage can be checked independently.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.sewers_wire import sparse_for_handles, world_commands
from tools.recording.versions import DEC04


SEWERS_SOCKETS = {f'page:28257.{n}' for n in range(38, 43)}
BATTERY_SOCKETS = {f'page:68090.{n}' for n in (58, 59, 61, 62, 63)}
MAIN = 51941168


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def record_sample(frame, row):
    return row | {'recordHex': frame['logical'][row['offset']:row['endOffset']].hex()}


def command_sample(frame, row):
    return row | {'commandHex': frame['logical'][row['offset']:row['endOffset']].hex()}


def collect(frames, sockets, lives, sewers=False):
    counts = {life['handle']: Counter() for life in lives}
    tail_stops, snapshots, selected_commands = Counter(), 0, []
    second_chance, poison, clocks = [], [], {}
    for frame in frames:
        if (frame.get('connection') not in sockets or 'world' not in frame or
                frame.get('buildHash', DEC04.build_hash) != DEC04.build_hash):
            continue
        world = frame['world']
        if world['epoch'] != 1:
            continue
        snapshots += 1
        commands = world_commands(frame)
        for command in commands:
            if command.get('stopped'):
                tail_stops[str(command.get('command'))] += 1
            elif command.get('error'):
                tail_stops['decode-error'] += 1
            for life in lives:
                if (command.get('handle') == life['handle'] and
                        life['firstTick'] <= world['tick'] < life['lastExclusiveTick']):
                    if command.get('command') == 99:
                        counts[life['handle']][f"99-kind{command['kind']}"] += 1
                    elif command.get('command') == 58:
                        counts[life['handle']]['58'] += 1
            if (frame['sequence'] == 15164 and command.get('command') == 99 and
                    command.get('kind') == 2 and command.get('handle') == 8904033):
                selected_commands.append(command_sample(frame, command))

        if not sewers or not (3680877 <= world['tick'] <= 3680924 or
                              3691518 <= world['tick'] <= 3691536):
            continue
        rows = list(sparse_for_handles(frame, {MAIN, 32776}))
        for row in rows:
            if row['handle'] == 32776 and '85' in row['fields']:
                clocks[str(world['tick'])] = row['fields']['85']
            if row['handle'] != MAIN:
                continue
            if 3680878 <= world['tick'] <= 3680924 and '54' in row['fields']:
                second_chance.append(record_sample(frame, row))
            if 3691518 <= world['tick'] <= 3691536:
                tail_start = world['entityEndOffset'] + 1
                # The next command sequence after the last known command is0.
                end = commands[-1].get('endOffset') if commands else tail_start
                complete = (not any('error' in c or 'stopped' in c for c in commands) and
                            end is not None and frame['logical'][end:end + 1] == b'\0')
                poison.append(record_sample(frame, row) | {
                    'commandTailHex': frame['logical'][tail_start:].hex(),
                    'commandTailComplete': complete,
                    'mainHitFlashes': [c for c in commands if c.get('command') == 58 and
                                      c.get('handle') == MAIN],
                    'nativeCommands': [c for c in commands if c.get('command') in (58, 75, 99)],
                })
    second_chance.sort(key=lambda row: (row['tick'], row['sequence']))
    poison.sort(key=lambda row: (row['tick'], row['sequence']))
    return {'worldSnapshots': snapshots, 'unknownCommandTailStops': dict(sorted(tail_stops.items())),
            'mainLives': [life | {'parsedFeedbackCounts': dict(counts[life['handle']])}
                          for life in lives],
            'selectedCommands': selected_commands, 'secondChanceRecords': second_chance,
            'poisonWindow': poison, 'nativeClocksMs': clocks}


def second_chance_progress(rows, clocks):
    """Check the producer quantization against the recorded activation clock."""
    start = clocks[str(3680877)]
    observations = []
    for row in rows:
        for label in row['fields']['54'].values():
            if not label or label['variant'] != 2 or label['value'] not in (68, 84):
                continue
            active = label['value'] == 68
            duration = 1500 if active else 30000
            remaining = max(0, duration - (clocks[str(row['tick'])] - start))
            packed = min(127, math.floor(remaining / duration * 255) // 2)
            if not active:
                packed |= 128
            observations.append({'tick': row['tick'], 'sequence': row['sequence'],
                'talent': label['value'], 'recordedPackedByte': label['flags'],
                'reconstructedPackedByte': packed})
    return {'activationClockMs': start,
            'formula': 'min(127, floor(clamp(remaining/duration,0,1)*255)//2) | (cooldown?128:0)',
            'observations': observations}


def report(sewers_frames, battery_frames):
    source = json.loads((ROOT / 'docs/protocol/evidence/sewers-native-display.json').read_text())
    sewers = collect(sewers_frames, SEWERS_SOCKETS, source['followedFlowerIntervals'], True)
    battery = collect(battery_frames, BATTERY_SOCKETS, [
        {'handle': 50503564, 'firstTick': 3954182, 'lastExclusiveTick': 3961998}])
    return {'schema': 'world.sewers-native-feedback/1', 'buildHash': DEC04.build_hash,
            'recordings': {
                'Sewers': {'eventsSha256': sha256(ROOT / 'data/local/recording/Sewers/events.ndjson'),
                           'sockets': sorted(SEWERS_SOCKETS), **sewers},
                'Sewers-Battery': {
                    'eventsSha256': sha256(ROOT / 'data/local/recording/Sewers-Battery/events.ndjson'),
                    'sockets': sorted(BATTERY_SOCKETS), **battery}},
            'secondChanceProgress': second_chance_progress(
                sewers['secondChanceRecords'], sewers['nativeClocksMs']),
            'originalConsumers': {
                'numberColor': {'function': 1969, 'functionLocalLines': [37117, 37167],
                    'rgbByKind': {'0': [255, 85, 85], '1': [206, 118, 219],
                                  '2': [54, 255, 231], '3': [255, 148, 201]}},
                'hitFlashAndFollowedFlowerShake': {
                    'function': 1969, 'functionLocalLines': [19956, 20154]},
                'statusLabelPackedByte': {'function': 1967, 'functionLocalLines': [846, 867]},
                'statusLabelArray': {'function': 1434, 'functionLocalLines': [39083, 39590]},
                'nativeHudProgress': {'function': 2389, 'functionLocalLines': [5357, 5423]}},
            'limitations': [
                'Counts include cumulative reliable/socket repetition; they are not event rates.',
                'Unknown command lengths stop a tail; global numeric-flower absence is bounded by parsed tails.',
                'View-follow handles identify flowers; generic petalOwner handles also include hostile sources.',
                'The poison window proves health-change is not an impact event; its two hit flashes can include concurrent contacts.',
                'Only Mythic Second Chance was observed; the active68/cooldown84 native display is preserved.',
                'This audit does not establish radiation damage color or its camera feedback.',
            ]}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    result = report(*(decoded_frames(read_events(ROOT / 'data/local/recording' / name), build=DEC04)
                      for name in ('Sewers', 'Sewers-Battery')))
    args.output.write_text(json.dumps(result, indent=2) + '\n')


if __name__ == '__main__':
    main()

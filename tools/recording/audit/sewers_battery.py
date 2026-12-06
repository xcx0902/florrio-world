#!/usr/bin/env python3
"""Measure Battery charges and lightning geometry in the Sewers-Battery capture.

Optional pickle caches are local, trusted analysis artifacts, never recording
inputs. Without caches all evidence is decoded from events.ndjson. Distinct
arcs describe geometry only: identical arcs from simultaneous Batteries cannot
be used to count charge expenditure.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import bisect
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import pickle
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import scan_records
from tools.recording.audit.sewers_physics import extract
from tools.recording.audit.sewers_wire import boundary_rows, sparse_for_handles, stamp, world_commands
from tools.recording.versions import DEC04, BUILD_2026_12_04

OWNER = 50503564
SOCKETS = {f'page:68090.{suffix}' for suffix in (58, 59, 61, 62, 63)}
START, END = 3954140, 3962105


def point(row):
    return [row['x'], row['y']]


def provenance(row):
    return {k: row[k] for k in ('tick', 'sequence', 'connection', 'relativeMs',
                               'offset', 'endOffset') if k in row}


class Samples:
    def __init__(self, history):
        self.history = history
        self.keys = {handle: sorted(rows) for handle, rows in history.items()}

    def at(self, handle, tick, *, before=False):
        keys = self.keys.get(handle, [])
        index = (bisect.bisect_left if before else bisect.bisect_right)(keys, tick) - 1
        return self.history[handle][keys[index]] if index >= 0 else None

    def match(self, tick, position):
        candidates = [(math.dist(position, point(row)), handle, row)
                      for handle in self.history
                      if (row := self.at(handle, tick)) and 'mob' in row]
        return min(candidates, default=None, key=lambda item: item[0])

    def remaining(self, tick, arcs):
        for handle in self.history:
            row, previous = self.at(handle, tick), self.at(handle, tick, before=True)
            if not row or not previous or 'mob' not in row:
                continue
            if row.get('health', 255) == 0 or row.get('renderFlags', 0) & 1:
                continue
            if previous.get('health', 255) == 0:
                continue
            # Garbage is stationary and need not publish its position every tick.
            if row['mob']['type'] != 81 and row['tick'] < tick - 2:
                continue
            if any(math.dist(arc['target'], point(row)) < 2 for arc in arcs):
                continue
            yield handle, row


def mob_evidence(handle, row):
    return dict(handle=handle, descriptor=row['mob'], position=point(row),
                radius=row['radius'], health=row.get('health'),
                state=provenance(row))


def collect(frames):
    arcs, slots, full, diagnostics = [], [], [], Counter()
    for frame in frames:
        commands = world_commands(frame)
        diagnostics['unknownCommandStops'] += sum('stopped' in row for row in commands)
        diagnostics['commandErrors'] += sum('error' in row for row in commands)
        arcs.extend(row for row in commands if row.get('command') == 75 and 'target' in row)
        _, candidates = scan_records(frame['logical'], build=DEC04)
        records, sparse, stopped = boundary_rows(frame, candidates)
        diagnostics.update(stopped)
        full.extend(stamp(frame, row) for row in records
                    if row.get('petal', {}).get('type') == 69)
        slots.extend(row for row in sparse
                     if {'1', '2', '3', '4', '5', '6', '7'} & row['fields'].keys())
    batteries = {row['handle'] for row in full if row.get('petalOwner') == OWNER}
    known_slots = {row['handle'] for row in slots
                   if batteries & set(row['fields'].get('6', {}).values())}
    # Unsupported full components can stop boundary walking before the hotbar.
    # Search only slot handles established above, require a complete record and
    # a valid following header, and reject fields outside the slot schema.
    targeted = [row | {'recordHex': frame['logical'][row['offset']:row['endOffset']].hex()}
                for frame in frames for row in sparse_for_handles(frame, known_slots)
                if row['fields'] and set(row['fields']) <= set('1234567')]
    diagnostics['targetedSlotRecords'] = len(targeted)
    slots = list({(row['sequence'], row['offset']): row for row in slots + targeted}.values())
    return arcs, slots, full, dict(diagnostics)


def measure(history, arcs, slot_rows, battery_full):
    samples = Samples(history)
    unique = {(row['tick'], tuple(row['source']), tuple(row['target'])): row for row in arcs}
    by_tick = defaultdict(list)
    for row in unique.values():
        by_tick[row['tick']].append(row)
    batteries = {row['handle'] for row in battery_full if row.get('petalOwner') == OWNER}
    slots = {row['handle'] for row in slot_rows
             if batteries & set(row['fields'].get('6', {}).values())}
    own_rows = sorted((row for row in slot_rows if row['handle'] in slots),
                      key=lambda row: (row['tick'], row['sequence'], row['offset']))
    hits, stops, selection = [], [], []
    slot_changes = defaultdict(list)
    for row in own_rows:
        if '6' in row['fields']:
            slot_changes[row['handle']].append(row)

    for tick, tick_arcs in sorted(by_tick.items()):
        roots = [arc for arc in tick_arcs
                 if not any(other['target'] == arc['source'] for other in tick_arcs)]
        remaining = list(samples.remaining(tick, tick_arcs))
        for arc in tick_arcs:
            chain = any(other['target'] == arc['source'] for other in tick_arcs)
            target = samples.match(tick, arc['target'])
            source = samples.match(tick, arc['source']) if chain else None
            if not target or target[0] > .01 or (chain and (not source or source[0] > .01)):
                continue
            origin_radius = source[2]['radius'] if chain else 0
            distance = math.dist(arc['source'], arc['target'])
            gap = distance - origin_radius - target[2]['radius']
            hit = dict(arc=arc, chain=chain, centerDistance=distance, surfaceDistance=gap,
                       target=mob_evidence(target[1], target[2]))
            if chain:
                hit['source'] = mob_evidence(source[1], source[2])
            hits.append(hit)
            for handle, row in remaining:
                other_distance = math.dist(arc['source'], point(row))
                other_gap = other_distance - origin_radius - row['radius']
                if other_distance < distance - 4 and other_gap > gap + 4:
                    selection.append(hit | dict(alternative=mob_evidence(handle, row),
                                               alternativeCenterDistance=other_distance,
                                               alternativeSurfaceDistance=other_gap))

            if any(other['source'] == arc['target'] for other in tick_arcs):
                continue

            def depth(position, seen=frozenset()):
                key = tuple(position)
                if key in seen:
                    return 99
                preceding = [other for other in tick_arcs if other['target'] == position]
                return 0 if not preceding else 1 + max(
                    depth(other['source'], seen | {key}) for other in preceding)

            length = depth(arc['target'])
            if length >= 7:
                continue  # Mythic Battery can stop simply because it hit seven targets.
            candidates = [(math.dist(arc['target'], point(row)) - target[2]['radius'] -
                           row['radius'], handle, row) for handle, row in remaining]
            if candidates:
                nearest_gap, handle, row = min(candidates, key=lambda item: item[0])
                stops.append(dict(kind='chain', arc=arc, targetsInPath=length,
                                  source=mob_evidence(target[1], target[2]),
                                  nearest=mob_evidence(handle, row), surfaceDistance=nearest_gap))

        if not roots:
            continue
        live_slots = []
        for slot, changes in slot_changes.items():
            previous = [row for row in changes if row['tick'] < tick]
            if not previous:
                continue
            handle = previous[-1]['fields']['6'].get('1', 0)
            row = samples.at(handle, tick, before=True)
            if handle in batteries and row and row.get('health', 255) > 0:
                live_slots.append(slot)
        updates = [row for row in own_rows if tick <= row['tick'] <= tick + 5 and
                   ('4' in row['fields'] or '6' in row['fields'])]
        unchanged = [slot for slot in live_slots if not any(
            row['handle'] == slot for row in updates)]
        # Distinct roots undercount simultaneous identical arcs. A stop candidate
        # also needs an active slot without a charge/reload update in the usual
        # four-tick projection window. Keep that window as reviewable evidence.
        if len(live_slots) > len(roots) and unchanged and remaining:
            position = roots[0]['source']
            gap, handle, row = min((math.dist(position, point(row)) - row['radius'],
                                    handle, row) for handle, row in remaining)
            stops.append(dict(kind='initial', arc=roots[0], liveSlots=live_slots,
                              slotsWithoutChargeUpdate=unchanged,
                              distinctRootArcs=len(roots), nearest=mob_evidence(handle, row),
                              surfaceDistance=gap,
                              slotUpdates=updates))

    def maximum_hit(chain):
        return max((row for row in hits if row['chain'] == chain),
                   key=lambda row: row['surfaceDistance'])

    def minimum_stop(kind):
        return min((row for row in stops if row['kind'] == kind),
                   key=lambda row: row['surfaceDistance'])

    charge_window = [row for row in own_rows if row['handle'] == 50835393 and
                     3954591 <= row['tick'] <= 3955948 and
                     ('4' in row['fields'] or '6' in row['fields'])]
    return dict(rawArcCommands=len(arcs), distinctGeometricArcs=len(unique),
                owner=OWNER, ownerSlots=sorted(slots),
                chargeHealthSequence=charge_window,
                firstDischarge=dict(tick=3955649,
                    arcs=[row for row in arcs if row['tick'] == 3955649],
                    slots=[row for row in own_rows if 3955649 <= row['tick'] <= 3955653
                           and '4' in row['fields']]),
                geometry=dict(initialHit=maximum_hit(False), initialStop=minimum_stop('initial'),
                              chainHit=maximum_hit(True), chainStop=minimum_stop('chain'),
                              edgeSelectionExamples=selection),
                fittedParameters=dict(initialCenterToTargetEdge=600, chainEdgeToEdge=300,
                                      charges=3, chargesPerSuccessfulDischarge=1),
                limitations=[
                    '600/300 are fitted constants bracketed by observed hits/stops, not recovered server source.',
                    'Only the named connections belong to the protagonist shard; ticks are not globally unique.',
                    'Mob positions use latest known state; moving alternatives must have a state within two ticks.',
                    'Candidates must exist before the discharge and survive it; all same-tick arc targets are excluded.',
                    'Initial stop evidence additionally requires inspecting the included slot updates.',
                    'Distinct arcs cannot count charges when simultaneous discharges have identical endpoints.',
                    'Unsupported entity layouts and unknown command lengths remain outside decoder coverage.',
                    'A follow-up motion audit rejects the local 0.4-second Battery freeze; any '
                    'instantaneous input change and the precise order of simultaneous body contacts remain unresolved.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers-Battery')
    parser.add_argument('--decoded-cache', type=Path)
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    frames = pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else list(
        decoded_frames(read_events(args.recording), build=BUILD_2026_12_04))
    frames = [frame for frame in frames if frame.get('connection') in SOCKETS and
              START <= frame.get('world', {}).get('tick', -1) < END]
    history, _, counts = (pickle.load(args.history_cache.open('rb')) if args.history_cache
                           else extract(frames, OWNER))
    arcs, slots, full, diagnostics = collect(frames)
    report = dict(schema='world.sewers-battery-audit/1', buildHash=BUILD_2026_12_04,
                  recording='data/local/recording/Sewers-Battery',
                  eventsSha256=hashlib.sha256((args.recording / 'events.ndjson').read_bytes()).hexdigest(),
                  tickRange=[START, END], connections=sorted(SOCKETS), worldSnapshots=len(frames),
                  historyCounts=counts, extractionDiagnostics=diagnostics,
                  **measure(history, arcs, slots, full))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({key: report[key] for key in ('worldSnapshots', 'rawArcCommands',
          'distinctGeometricArcs', 'ownerSlots', 'fittedParameters')}, indent=2))
    print(json.dumps({key: value['surfaceDistance'] for key, value in report['geometry'].items()
                      if key != 'edgeSelectionExamples'}, indent=2))


if __name__ == '__main__':
    main()

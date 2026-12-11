#!/usr/bin/env python3
"""Reproduce healthy Ant-Hell Queen/Worm alert-distance brackets (2026-11-30 build)."""

import argparse
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.scene import known_full, records
from tools.recording.audit.support import nov30_frames
from tools.recording.entities import _following_header, sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.versions import NOV30

CASES = (
    dict(name='queen-common', recording='Ant-Hell', mob=0x3F310028,
         target=1041344743, tick=45058660, type=8, rarity=0),
    dict(name='queen-legendary', recording='Ant-Hell-2', mob=0x3EB7B0D7,
         target=1049865698, tick=45680496, type=8, rarity=4),
    dict(name='worm-common', recording='Ant-Hell', mob=0x3EFA0643,
         target=1041344743, tick=45059458, type=68, rarity=0),
    dict(name='worm-legendary', recording='Ant-Hell-2', mob=0x38D75441,
         target=1049865698, tick=45680178, type=68, rarity=4),
)
FITS = {
    8: dict(sid='ant_queen', intercept=150, perRadius=7.5),
    68: dict(sid='worm', intercept=425, perRadius=9.25),
}


def full_state(row, data):
    """f2095 mask bit23 installs f1477; f1412 reads its byte before effects."""
    mask = int(row['componentMask'], 16)
    return data[row['endOffset'] - 3] if mask & 0x800000 else 0


def checked_rows(frame, handles):
    data = frame['logical'][:frame['world']['entityEndOffset']]
    rows = {}
    for handle in handles:
        offset = data.find(handle.to_bytes(4, 'little'), frame['world']['entityOffset'])
        while offset >= 0:
            try:
                row = known_full(data, offset)
                if row['kind'] != 'mob':
                    raise DecodeError('not a mob')
                row['mobState'] = full_state(row, data)
            except DecodeError:
                try:
                    row = sparse_record(data, offset, build=NOV30)
                    if 'error' in row:
                        raise DecodeError(row['error'])
                    _following_header(data, row['endOffset'], NOV30)
                except DecodeError:
                    offset = data.find(handle.to_bytes(4, 'little'), offset + 4)
                    continue
            row['recordHex'] = data[offset:row['endOffset']].hex()
            row['followingHeaderHex'] = data[row['endOffset']:row['endOffset'] + 5].hex()
            rows[offset] = row
            offset = data.find(handle.to_bytes(4, 'little'), row['endOffset'])
    return sorted(rows.values(), key=lambda row: row['offset'])


def reference(frame, row):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | {
        key: frame['world'][key] for key in ('epoch', 'tick')} | {
        key: row[key] for key in
        ('handle', 'offset', 'endOffset', 'recordHex', 'followingHeaderHex')} | {
        'boundary': 'following-record-checked'}


def apply_row(state, row, observation):
    if row.get('kind') == 'mob':
        state.clear()
        state.update(type=row['type'], rarity=row['rarity'], radius=row['radius'],
                     health=row['healthBytes'][0], mobState=row['mobState'],
                     x=row['x'], y=row['y'], full=observation,
                     stateObservation=observation, healthObservation=observation,
                     xObservation=observation, yObservation=observation)
    else:
        for field, key in (('23', 'y'), ('24', 'x'), ('28', 'health'), ('86', 'mobState')):
            if field in row['fields']:
                state[key] = row['fields'][field]
                state[{'mobState': 'state', 'health': 'health'}.get(key, key) +
                      'Observation'] = observation


def snapshot(state, tick, *, mob=False):
    if not all(key in state for key in ('x', 'y')):
        raise ValueError('missing position')
    result = dict(position=[state['x'], state['y']],
                  xObservation=state['xObservation'], yObservation=state['yObservation'])
    if any(result[key]['tick'] != tick for key in ('xObservation', 'yObservation')):
        raise ValueError('bracket endpoint must have fresh coordinates')
    if mob:
        result.update({key: state[key] for key in ('type', 'rarity', 'radius', 'health', 'mobState')})
        result.update(full=state['full'], stateObservation=state['stateObservation'],
                      healthObservation=state['healthObservation'])
    return result


def measure(case, frames):
    state, samples = {}, []
    ordered = sorted((f for f in frames if f['world']['epoch'] == 1 and
                      f['world']['tick'] <= case['tick']),
                     key=lambda f: (f['world']['tick'], f['sequence']))
    for frame in ordered:
        tick = frame['world']['tick']
        for handle in frame['world']['deleted']:
            state.pop(handle, None)
        for row in checked_rows(frame, (case['mob'], case['target'])):
            apply_row(state.setdefault(row['handle'], {}), row, reference(frame, row))
        if tick not in (case['tick'] - 1, case['tick']):
            continue
        mob = snapshot(state[case['mob']], tick, mob=True)
        target = snapshot(state[case['target']], tick)
        samples.append(dict(tick=tick, sequence=frame['sequence'], mob=mob, target=target,
                            centerDistance=math.dist(mob['position'], target['position'])))
    if len(samples) != 2:
        raise ValueError(f"{case['name']}: missing or duplicated endpoints")
    before, after = samples
    if (before['mob']['mobState'] & 1 or not after['mob']['mobState'] & 1 or
            any(sample['mob']['health'] != 255 or sample['mob']['type'] != case['type'] or
                sample['mob']['rarity'] != case['rarity'] for sample in samples)):
        raise ValueError(f"{case['name']}: not a healthy alert transition")
    fit = FITS[case['type']]
    predicted = fit['intercept'] + fit['perRadius'] * after['mob']['radius']
    if not after['centerDistance'] < predicted < before['centerDistance']:
        raise ValueError(f"{case['name']}: fit outside observed bracket")
    return dict(name=case['name'], recording=case['recording'], sid=fit['sid'],
                mobHandle=case['mob'], targetHandle=case['target'], samples=samples,
                centerDistanceBracket=[after['centerDistance'], before['centerDistance']],
                fittedCenterDistance=predicted,
                targetIdentity='Petal owner body; cross-checked against the living canvas flower')


def canvas_location(case, directory):
    metadata = json.loads((directory / 'metadata.json').read_text())
    time = case['samples'][1]['mob']['stateObservation']['relativeMs']
    for video in metadata['videos'].values():
        start = video['wallTimeMs'] - metadata['startedAt']
        end = video.get('stoppedAt', video['wallTimeMs']) - metadata['startedAt']
        if start <= time <= end:
            return dict(file=video['file'], relativeMs=time, segmentSeconds=(time - start) / 1000)
    raise ValueError('no corresponding canvas segment')


def audit(root):
    result, sources = [], []
    for name in dict.fromkeys(case['recording'] for case in CASES):
        directory = root / name
        frames = [f for f in nov30_frames(read_events(directory)) if 'world' in f]
        with (directory / 'events.ndjson').open('rb') as source:
            digest = hashlib.file_digest(source, 'sha256').hexdigest()
        sources.append(dict(recording=name, eventsSha256=digest, worldSnapshots=len(frames)))
        targets = {case['target'] for case in CASES if case['recording'] == name}
        identities = {}
        for frame in frames:
            if frame['world']['epoch'] != 1:
                continue
            for row in records(frame):
                if row['kind'] != 'petal' or row['ownerHandle'] not in targets:
                    continue
                data = frame['logical']
                row.update(recordHex=data[row['offset']:row['endOffset']].hex(),
                           followingHeaderHex=data[row['endOffset']:row['endOffset'] + 5].hex())
                identities.setdefault(row['ownerHandle'], reference(frame, row))
            if targets <= identities.keys():
                break
        if targets != identities.keys():
            raise ValueError('missing independent petal-owner identity')
        for case in CASES:
            if case['recording'] != name:
                continue
            measured = measure(case, frames)
            measured['targetIdentityObservation'] = identities[case['target']]
            measured['canvas'] = canvas_location(measured, directory)
            result.append(measured)
    return dict(schema='world.ant-hell-alert-brackets/1', build=NOV30.build_hash,
                protocolEvidence=dict(
                    reaEvidenceId='ev_5556cc457298582c32e25dc016da723b22da43b2520c24cd81f701cb4c88c951',
                    wasmSha256='5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633',
                    watSha256='054a6009322a9144f62c7bbd35edc00676ad674c1e7c9e3b782ee3fc3efb61b9',
                    reader='f2095 mask bit23 installs f1477; f1412 lines22657-22827 '
                           'read its u8 before effects. Sparse86 writes the same component+12.'),
                sources=sources, fits=list(FITS.values()), cases=result,
                method=[
                    'Exact known handles; complete full/sparse records and checked following boundaries.',
                    'Same-world epoch1 snapshots in logical tick order, with independent source offsets.',
                    'Both positions are refreshed at each endpoint; health stays255 and alert bit0 changes0->1.',
                    'The full state byte is independent of effect field96 mask8 (underground).',
                    'Canvas checks establish the living target and absence of equipped Poo.',
                    'Distances are between centers; target-radius dependence is not measured.',
                ],
                limitations=[
                    'Four selected crossings, Common and Legendary only; not an exhaustive target replay.',
                    'Health bytes are quantized and cannot rule out damage below their resolution.',
                    'Other targets outside decoded coverage cannot be globally ruled out.',
                    'Snapshot positions follow simulation integration; intervals are observational brackets, '
                    'not a proof of the exact server comparison or scan cadence.',
                    'Fits interpolate by collision radius; other rarities are local extrapolations.',
                    'Reacquisition, injured Worms, first-visible alerted records and death-camera distances '
                    'are excluded from fitting; disengagement timing is not measured.',
                ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording-root', type=Path, default=ROOT / 'data/local/recording')
    parser.add_argument('--output', type=Path,
                        default=ROOT / 'docs/recording/evidence/ant-hell-aggro.json')
    args = parser.parse_args()
    if args.output.resolve().is_relative_to(args.recording_root.resolve()):
        parser.error('output must not overwrite the original recordings')
    report = audit(args.recording_root)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    for case in report['cases']:
        print(case['name'], case['centerDistanceBracket'], 'fit', case['fittedCenterDistance'])


if __name__ == '__main__':
    main()

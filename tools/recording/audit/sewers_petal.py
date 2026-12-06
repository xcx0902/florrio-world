#!/usr/bin/env python3
"""Reproduce bounded native Totem/Sponge counter witnesses from Sewers.

The optional pickle is an ephemeral cache of decoded_frames(), not an evidence
input. The default path decodes the original recording. Only established slot
handles and the original server clock are inspected; this is not a full replay.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
import pickle
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.entities import full_record, scan_records, _following_header
from tools.recording.protocol import DecodeError
from tools.recording.audit.sewers_wire import sparse_with_extra
from tools.recording.versions import DEC04, BUILD_2026_12_04

CLOCK = 32776
CONNECTION = 'page:28257.38'
CASES = (
    dict(name='root-stacks-before-slot-swap', slot=7199320, low=3679510, high=3679700,
         physical=5529695),
    dict(name='totem-stacks-after-slot-swap', slot=7199320, low=3680890, high=3681740,
         physical=49481956),
    dict(name='sponge-linear-repayment', slot=51944010, low=3745800, high=3748200,
         fitLow=3747530, fitHigh=3748150, physical=43950618),
)
RADIUS_KINDS = {40: 'sponge', 55: 'bulb', 62: 'rubber', 64: 'bur', 69: 'battery',
                92: 'nazar', 105: 'totem', 111: 'dust'}


def digest(path):
    result = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            result.update(chunk)
    return result.hexdigest()


def provenance(frame):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | {
        key: frame['world'][key] for key in ('epoch', 'tick')}


def checked_sparse(data, handle, start):
    offset = data.find(handle.to_bytes(4, 'little'), start)
    while offset >= 0:
        try:
            row = sparse_with_extra(data, offset, build=DEC04)
            if not row.get('error'):
                _following_header(data, row['endOffset'], DEC04)
                yield row
        except (DecodeError, ValueError, IndexError, KeyError):
            pass
        offset = data.find(handle.to_bytes(4, 'little'), offset + 4)


def regression(times, values):
    mean_time, mean_value = statistics.mean(times), statistics.mean(values)
    denominator = sum((time - mean_time) ** 2 for time in times)
    slope = sum((time - mean_time) * (value - mean_value)
                for time, value in zip(times, values)) / denominator
    intercept = mean_value - slope * mean_time
    return intercept, slope


def fit(rows, clocks, low, high):
    selected = [row for row in rows if low <= row['tick'] <= high and
                row['tick'] in clocks and row['fields']['1'] > 1]
    selected.sort(key=lambda row: row['tick'])
    times = [(clocks[row['tick']] - clocks[selected[0]['tick']]) / 1000
             for row in selected]
    values = [row['fields']['1'] - 1 for row in selected]
    intercept, slope = regression(times, values)
    log_intercept, log_slope = regression(times, list(map(math.log, values)))
    linear_error = math.sqrt(statistics.mean(
        (value - intercept - slope * time) ** 2 for time, value in zip(times, values)))
    exponential_error = math.sqrt(statistics.mean(
        (value - math.exp(log_intercept + log_slope * time)) ** 2
        for time, value in zip(times, values)))
    return dict(samples=len(selected), durationSeconds=times[-1],
                firstDisplay=values[0], lastDisplay=values[-1],
                linear=dict(intercept=intercept, perSecond=slope, rmse=linear_error),
                exponential=dict(intercept=math.exp(log_intercept), perSecond=log_slope,
                                 rmse=exponential_error),
                witnesses=[row | dict(serverTimeMs=clocks[row['tick']])
                           for row in (selected[0], selected[len(selected) // 2], selected[-1])])


def audit(frames, recording):
    outputs = {case['name']: dict(case=case, counters=[], links=[], physical=[]) for case in CASES}
    clocks = {}
    for frame in frames:
        world = frame.get('world')
        if not world or world['epoch'] != 1 or frame['connection'] != CONNECTION:
            continue
        for case in CASES:
            if not case['low'] <= world['tick'] <= case['high']:
                continue
            output = outputs[case['name']]
            data = frame['logical'][:world['entityEndOffset']]
            for row in checked_sparse(data, CLOCK, world['entityOffset']):
                if '85' in row['fields']:
                    clocks[world['tick']] = row['fields']['85']
            for row in checked_sparse(data, case['slot'], world['entityOffset']):
                witness = provenance(frame) | row | dict(
                    recordHex=data[row['offset']:row['endOffset']].hex())
                if '1' in row['fields']:
                    witness['display'] = row['fields']['1'] - 1 if row['fields']['1'] else None
                    output['counters'].append(witness)
                if '6' in row['fields']:
                    output['links'].append(witness)
            if 'physical' in case and not output['physical']:
                offset = data.find(case['physical'].to_bytes(4, 'little'), world['entityOffset'])
                while offset >= 0:
                    try:
                        row = full_record(data, offset, BUILD_2026_12_04)
                        _following_header(data, row['endOffset'], DEC04)
                        output['physical'].append(provenance(frame) | row)
                        break
                    except (DecodeError, ValueError, IndexError, KeyError):
                        offset = data.find(case['physical'].to_bytes(4, 'little'), offset + 4)
    for output in outputs.values():
        case = output['case']
        for row in output['counters']:
            if row['tick'] in clocks:
                row['serverTimeMs'] = clocks[row['tick']]
        if 'fitLow' in case:
            output['fit'] = fit(output['counters'], clocks, case['fitLow'], case['fitHigh'])
    return dict(schema='recording.sewers-petal-counters/1', clientBuild=BUILD_2026_12_04,
                source='data/local/recording/Sewers', eventsSha256=digest(recording / 'events.ndjson'),
                nativeCounter='Loadout slot field1 varuint: 0 hidden, n>0 displays n-1.',
                serverClock='Singleton handle32776 field85, milliseconds; not browser arrival time.',
                cases=list(outputs.values()),
                limitations=[
                    'Bounded established-handle scan with following-boundary checks; not a full world replay.',
                    'A counter only exposes integer remaining debt, not the original hit identity or exact rounding.',
                    'No increasing counter in the fit window is consistent with no new hit; fully masked tiny hits cannot be excluded.',
                    'Piecewise linear repayment and hit expiry can change slope. The regression does not measure a fresh hit period by itself.',
                    'Slot7199320 initially links Root65M, then Totem105M: a slot identity alone cannot establish a petal type.',
                    'The Totem witness records stacks; kill attribution and independent ten-second expiry use the current English wiki.',
                ])


def radii_audit(frames, recording):
    full, examples = {}, {}
    for frame in frames:
        _, records = scan_records(frame['logical'], build=BUILD_2026_12_04)
        for row in records:
            descriptor = row.get('petal', {})
            if descriptor.get('type') not in RADIUS_KINDS:
                continue
            full[(frame['world']['epoch'], row['handle'])] = row
            key = ('petal', descriptor['type'], descriptor['rarity'])
            examples.setdefault(key, provenance(frame) | row)
    counts = defaultdict(Counter)
    for row in full.values():
        descriptor = row.get('petal', {})
        if descriptor.get('type') in RADIUS_KINDS:
            counts[(descriptor['type'], descriptor['rarity'])][row['radius']] += 1
    by_sequence = {frame['sequence']: frame for frame in frames}
    observations = []
    for (kind, rarity), values in sorted(counts.items()):
        witness = examples[('petal', kind, rarity)]
        frame = by_sequence[witness['sequence']]
        witness = provenance(frame) | witness | dict(recordHex=
            frame['logical'][witness['offset']:witness['endOffset']].hex())
        observations.append(dict(type=kind, sid=RADIUS_KINDS[kind], rarity=rarity,
                                 radii={str(radius): count for radius, count in values.items()},
                                 witness=witness))
    return dict(schema='recording.sewers-petal-radii/1', clientBuild=BUILD_2026_12_04,
                source='data/local/recording/Sewers', eventsSha256=digest(recording / 'events.ndjson'),
                observations=observations,
                limitations=[
                    'Known-layout full candidates, deduplicated by epoch and physical handle across observer sockets.',
                    'These observations include other visible players, not only the followed flower.',
                    'Counts are candidate identities, not spawn counts: handle reuse and the same epoch on different shards are not disambiguated.',
                    'All observed tiers of each listed kind have the same radius. Unobserved tiers are an explicit extrapolation.',
                    'The native radius is the transmitted physical/display radius, not the Bulb effect radius or sprite pixel size.',
                ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Sewers')
    parser.add_argument('--frames-cache', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--radii-output', type=Path)
    args = parser.parse_args()
    if args.frames_cache:
        with args.frames_cache.open('rb') as stream:
            frames = pickle.load(stream)
    else:
        frames = decoded_frames(read_events(args.recording), build=BUILD_2026_12_04)
    if args.radii_output:
        frames = list(frames)
        args.radii_output.write_text(json.dumps(
            radii_audit(frames, args.recording), indent=2) + '\n')
    report = json.dumps(audit(frames, args.recording), indent=2) + '\n'
    if args.output:
        args.output.write_text(report)
    else:
        print(report, end='')


if __name__ == '__main__':
    main()

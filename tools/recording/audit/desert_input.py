#!/usr/bin/env python3
"""Audit Desert's native rotation input without retaining opaque reliable bodies.

The input/equipment reader stops at unknown commands. This report describes the
known decoded witnesses and the selected world session, not every request in
the recording. Petal-Attraction-2 is deliberately outside this audit.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

from __future__ import annotations

import argparse
from collections import Counter
import gzip
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.audit.garden3_web import requests
from tools.recording.versions import BUILD_2026_12_04

CONNECTIONS = {f'page:28257.{suffix}' for suffix in (69, 70, 71, 72, 74)}
NATIVE = ROOT / 'reference/2026-12-04/evidence/client-update/new.wat.gz'


def digest(path):
    result = hashlib.sha256()
    with path.open('rb') as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b''):
            result.update(chunk)
    return result.hexdigest()


def native_rotation_evidence():
    text = gzip.decompress(NATIVE.read_bytes()).decode()
    lines = text.splitlines()
    sections = [
        ('f586 default float32(1)', 126208, 126210),
        ('f1360 setting setter', 418290, 418298),
        ('f1976 clamp and quantize setting', 811811, 811840),
        ('f1976 input byte writer', 814729, 814733),
        ('f2389 restore loadout rotation', 1078199, 1078201),
        ('f2389 adjust setting by signed elapsedMs/1000', 1088882, 1088903),
    ]
    return dict(source=str(NATIVE.relative_to(ROOT)),
                compressedSha256=digest(NATIVE),
                watSha256=hashlib.sha256(text.encode()).hexdigest(),
                excerpts=[dict(label=label, firstLine=first, lastLine=last,
                               source='\n'.join(lines[first - 1:last]))
                          for label, first, last in sections],
                limitation='Native excerpts establish setting storage and encoding; '
                           'the server rotation multiplier is corroborated by wiki and traffic.')


def audit(recording):
    rows = [row for row in requests(recording)
            if row['epoch'] == 1 and row['connection'] in CONNECTIONS]
    inputs = [row for row in rows if row['command'] == 2]
    changes = []
    previous = None
    for row in inputs:
        value = row['payload']['control']
        if value != previous:
            changes.append(row)
        previous = value
    return dict(
        schema='world.desert-native-input-audit/1', buildHash=BUILD_2026_12_04,
        recording='data/local/recording/Desert',
        eventsSha256=digest(recording / 'events.ndjson'),
        session=dict(epoch=1, connections=sorted(CONNECTIONS), followedOwner=37791491,
                     viewHandle=34024627),
        knownRequestCounts=dict(Counter(row['command'] for row in rows)),
        inputCount=len(inputs),
        rotationByteCounts=dict(sorted(Counter(row['payload']['control'] for row in inputs).items())),
        rotationControlChanges=changes,
        loadoutChanges=[row for row in rows if row['command'] == 53],
        interpretation=dict(
            inputEncoding='floor(clamp(clientRotationSetting, 0, 1) * 255)',
            orbitMultiplier='0.3 + 0.7 * rotationByte / 255',
            nativeDefaultByte=255,
            minimumMultiplier=.3,
            sourceOfMultiplier='English wiki Chat /rot-speed and Desert orbit inverse fitting; '
                               'not a recovered client-side orbit integration formula.'),
        native=native_rotation_evidence(),
        limitations=[
            'Only complete known input/equipment/render commands are retained. '
            'Unknown command lengths stop the reliable-body reader; absence of a command '
            'from this report does not prove it was not sent.',
            'Five physical connections duplicate reliable requests. First transmitted '
            'witness of each (epoch, reliableSequence) is retained.',
            'Epoch/tick alone is not globally unique. The selected physical socket set '
            'separates the main Desert world from earlier connections.',
            'Native loadout restoration and signed elapsed-time adjustment explain the '
            'observed setting ramp; the exact user gesture is not established by traffic alone.',
            'Petal-Attraction-2 uses an unresearched codec and is excluded.',
        ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT / 'data/local/recording/Desert')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    report = audit(args.recording)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({key: report[key] for key in (
        'schema', 'buildHash', 'knownRequestCounts', 'inputCount', 'rotationByteCounts')}, indent=2))


if __name__ == '__main__':
    main()

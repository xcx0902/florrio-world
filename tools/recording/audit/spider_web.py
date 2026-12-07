"""Measure Spider-Web's native trails against flower movement (4b854d78 only).

Only the final Garden epoch is joined. Earlier page instances and epochs are
decoded independently, then excluded. Output contains gameplay records only.
"""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import statistics
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import checked_frames
from tools.recording.entities import (
    _following_header, read_value, scan_records, sparse_record,
)
from tools.recording.protocol import DecodeError, Reader
from tools.recording.versions import get_version

BUILD = get_version('4b854d78ea869acd61008ade02181ecdd4f72866')
SOURCE = 'data/local/recording/Spider-Web'
EVENTS_SHA256 = '2c4937acaf7e66fe64556d80987ab366edfc86b874e881539070d6fc77087efc'
CONNECTIONS = {f'page:29145.{i}' for i in range(35, 40)}
FLOWER, CLOCK = 13240676, 32776
WEB_MASK, MOB_MASK = 0x0800204d, 0x08000d4d
# Fixed windows, selected from sustained movement through the visible trails.
# Every adjacent interval in a window is retained, without filtering by speed.
CASES = (
    ('normal-before-legendary', 713931, 713942, ()),
    ('normal-before-mythic', 719829, 719836, ()),
    ('legendary-single', 713975, 713990, (14556986,)),
    ('legendary-with-overlap', 714240, 714260, (15016760, 12621775)),
    ('mythic-first-patch', 719915, 719935, (13632918,)),
    ('mythic-second-patch', 719970, 719980, (17370318,)),
)


def native_full(data, offset):
    """Two observed fixed layouts; do not relax the shared full-mask registry.

    The trail's byte between style and links is kept as an opaque native byte.
    Semantic source identification additionally requires a Spider descriptor.
    """
    reader = Reader(data, offset)
    handle, header = reader.number('I'), reader.number('B')
    flags = header ^ BUILD.header_xor
    if not handle or flags not in (65, 73):
        raise DecodeError('not a recorded fixed full header')
    mask = reader.number('I') & 0x3fffffff
    if mask not in (WEB_MASK, MOB_MASK):
        raise DecodeError('not a recorded trail/Spider layout')
    radius_flags, radius = reader.number('B'), reader.number('f')
    health_flags, health, shield = reader.take(3)
    parent, x, y, angle = (reader.number(kind) for kind in ('I', 'f', 'f', 'H'))
    render_flags, layer, native_byte = reader.take(3)
    result = dict(handle=handle, componentMask=mask, radius=radius,
                  radiusFlags=radius_flags, health=health, healthFlags=health_flags,
                  shield=shield, parent=parent, x=x, y=y, angle=angle,
                  renderFlags=render_flags, layer=layer, nativeByte=native_byte)
    if mask == MOB_MASK:
        result['mob'] = read_value(reader, 'descriptor')
        result['mob']['flags'] = reader.number('B')
        result['effectFlags'] = reader.number('H')
        if not 1 <= result['mob']['type'] <= 84 or not 0 <= result['mob']['rarity'] < 10:
            raise DecodeError('invalid mob descriptor')
    elif (layer, render_flags & ~1) != (2, 8):
        raise DecodeError('not native ground-Web style')
    result['attachedSource'], result['sourceHandle'] = reader.number('I'), reader.number('I')
    if not parent or not 0 < radius < 10000 or not all(map(math.isfinite, (radius, x, y))):
        raise DecodeError('invalid native geometry')
    _following_header(data, reader.offset, BUILD)
    return result | dict(offset=offset, endOffset=reader.offset, followingBoundaryChecked=True)


def record_reference(frame, row):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs')} | dict(
        tick=frame['world']['tick'], offset=row['offset'], endOffset=row['endOffset'],
        recordHex=frame['logical'][row['offset']:row['endOffset']].hex(),
        recordAndFollowingHex=frame['logical'][row['offset']:min(
            row['endOffset'] + 24, frame['world']['entityEndOffset'])].hex())


def collect(recording):
    frames, inputs, counts = [], {}, Counter()
    for frame in checked_frames(read_events(recording), build=BUILD, supported=(BUILD,)):
        if frame.get('connection') not in CONNECTIONS:
            continue
        if frame.get('error'):
            raise DecodeError(f"frame {frame['sequence']}: {frame['error']}")
        if 'world' in frame and frame['world']['epoch'] == 1:
            frames.append(frame)
        reliable = frame.get('reliable', {})
        if frame.get('direction') != 'client-to-server' or reliable.get('epoch') != 1:
            continue
        names = BUILD.command_names('client-to-server')
        for record in reliable.get('records', ()):
            if names.get(record['command']) != 'input' or 'endOffset' not in record:
                continue
            reader = Reader(bytes.fromhex(reliable['bodyHex']), record['payloadOffset'])
            payload = dict(buttons=reader.varuint(), angle=reader.number('f'),
                           distance=reader.number('f'), control=reader.number('B'),
                           zoom=reader.number('f'))
            if reader.offset != record['endOffset']:
                raise DecodeError('input exceeds its checked command boundary')
            key = record['sequence']
            if key in inputs and inputs[key]['payload'] != payload:
                raise DecodeError('conflicting retransmitted input')
            inputs.setdefault(key, dict(reliableSequence=key, payload=payload,
                sequence=frame['sequence'], connection=frame['connection'],
                relativeMs=frame['relativeMs'],
                recordHex=bytes.fromhex(reliable['bodyHex'])[
                    record['offset']:record['endOffset']].hex()))
    frames.sort(key=lambda frame: (frame['world']['tick'], frame['sequence']))
    counts['worldFrames'] = len(frames)
    counts['uniqueTicks'] = len({frame['world']['tick'] for frame in frames})
    counts['inputCommands'] = len(inputs)
    return frames, inputs, dict(counts)


def extract(frames):
    full_sets, first_full = [], {}
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        fulls = [r for r in scan_records(data, build=BUILD)[1]
                 if r.get('followingBoundaryChecked')]
        for offset in range(frame['world']['entityOffset'], len(data) - 9):
            if data[offset + 4] not in (163, 171):
                continue
            if struct.unpack_from('<I', data, offset + 5)[0] & 0x3fffffff not in (WEB_MASK, MOB_MASK):
                continue
            try:
                row = native_full(data, offset)
            except DecodeError:
                continue
            fulls.append(row)
            first_full.setdefault(row['handle'], row | record_reference(frame, row))
        full_sets.append(fulls)

    web_handles = {h for _, _, _, handles in CASES for h in handles}
    wanted = {FLOWER, CLOCK} | web_handles
    wanted.update(first_full[h]['sourceHandle'] for h in web_handles)
    history, states = defaultdict(dict), {}
    for frame, fulls in zip(frames, full_sets):
        data = frame['logical'][:frame['world']['entityEndOffset']]
        spans = sorted((r['offset'], r['endOffset']) for r in fulls)
        starts = [a for a, _ in spans]
        updates = []
        for handle in sorted(wanted):
            offset = data.find(struct.pack('<I', handle), frame['world']['entityOffset'])
            while offset >= 0:
                index = bisect_right(starts, offset) - 1
                if index < 0 or offset >= spans[index][1]:
                    try:
                        row = sparse_record(data, offset, build=BUILD)
                        if row.get('error'):
                            raise DecodeError(row['error'])
                        _following_header(data, row['endOffset'], BUILD)
                        if any(a < row['endOffset'] and offset < b
                               for a, b in spans[max(0, index):index + 3]):
                            raise DecodeError('sparse overlaps a checked full record')
                        updates.append(row)
                    except DecodeError:
                        pass
                offset = data.find(struct.pack('<I', handle), offset + 4)
        for row in sorted(updates, key=lambda item: item['offset']):
            state = states.setdefault(row['handle'], {})
            state.update(row['fields'])
            tick = frame['world']['tick']
            sample = dict(fields=state.copy(), writtenFields=row['fields'],
                          ack=frame['world']['ack']) | record_reference(frame, row)
            prior = history[row['handle']].get(tick)
            if prior and any(prior['fields'].get(k) != state.get(k)
                             for k in ('20', '21', '17', '63')):
                raise DecodeError('same-tick coordinate/health/clock conflict')
            history[row['handle']][tick] = sample
    return dict(history), first_full


def statistics_for(case):
    speeds = [math.dist(a['position'], b['position']) * 1000 /
              (b['serverTimeMs'] - a['serverTimeMs'])
              for a, b in zip(case['samples'], case['samples'][1:])]
    return dict(intervals=len(speeds), medianSpeed=statistics.median(speeds),
                minimumSpeed=min(speeds), maximumSpeed=max(speeds),
                nominalSpeedRatio=statistics.median(speeds) / 312.5)


def flower_geometry_prefix(frames):
    """Read only the radius prefix, without pretending to decode the full flower."""
    for frame in frames:
        data = frame['logical'][:frame['world']['entityEndOffset']]
        offset = data.find(struct.pack('<I', FLOWER), frame['world']['entityOffset'])
        while offset >= 0:
            if offset + 14 <= len(data) and data[offset + 4] in (139, 131) and \
                    struct.unpack_from('<I', data, offset + 5)[0] == 0x0800184f:
                radius = struct.unpack_from('<f', data, offset + 10)[0]
                if not 0 < radius < 100:
                    raise DecodeError('invalid flower radius prefix')
                return dict(radius=radius, prefixHex=data[offset:offset + 14].hex(),
                    sequence=frame['sequence'], connection=frame['connection'],
                    tick=frame['world']['tick'], offset=offset,
                    boundary='radius prefix only; remaining flower layout is not decoded')
            offset = data.find(struct.pack('<I', FLOWER), offset + 4)
    raise ValueError('recorded flower radius prefix is missing')


def audit(recording):
    digest = hashlib.sha256((recording / 'events.ndjson').read_bytes()).hexdigest()
    if digest != EVENTS_SHA256:
        raise ValueError('this audit requires the checked Spider-Web capture')
    frames, inputs, counts = collect(recording)
    history, fulls = extract(frames)
    sequences = sorted(inputs)
    cases = []
    for name, start, end, handles in CASES:
        webs = []
        for handle in handles:
            web = fulls[handle]
            source = fulls[web['sourceHandle']]
            if source.get('mob', {}).get('type') != 21:
                raise ValueError('trail source is not a captured Spider')
            webs.append(dict(handle=handle, sourceHandle=web['sourceHandle'],
                sourceRarity=source['mob']['rarity'], radius=web['radius'],
                position=[web['x'], web['y']],
                fullRecord=web, sourceFullRecord=source))
        samples = []
        for tick in range(start - 1, end + 1):
            player, clock = history[FLOWER][tick], history[CLOCK][tick]
            if not {'20', '21'} <= player['writtenFields'].keys():
                raise ValueError('sample does not contain both observed coordinates')
            index = bisect_right(sequences, player['ack']) - 1
            if index < 0:
                raise ValueError('sample has no acknowledged input')
            input_record = inputs[sequences[index]]
            if input_record['payload']['distance'] < 100:
                raise ValueError('sample is not a saturated movement input')
            if handles and player['fields'].get('17') != 255:
                raise ValueError('slowed sample includes a damaged flower')
            samples.append(dict(tick=tick, serverTimeMs=clock['fields']['63'],
                position=[player['fields']['20'], player['fields']['21']],
                health=player['fields'].get('17'), playerRecord=player,
                clockRecord=clock, inputRecord=input_record))
        case = dict(name=name, tickRange=[start, end], webs=webs, samples=samples)
        case['measurement'] = statistics_for(case)
        cases.append(case)
    fixture = dict(schema='recording.spider-web-motion/1', buildHash=BUILD.build_hash,
        source=SOURCE, eventsSha256=digest, epoch=1, flower=FLOWER, clock=CLOCK,
        connections=sorted(CONNECTIONS), flowerGeometry=flower_geometry_prefix(frames), cases=cases)
    baseline = statistics.median([
        math.dist(a['position'], b['position']) * 1000 / (b['serverTimeMs'] - a['serverTimeMs'])
        for case in cases if not case['webs']
        for a, b in zip(case['samples'], case['samples'][1:])])
    report = {key: value for key, value in fixture.items() if key != 'cases'} | dict(
        extraction=counts, measuredNormalSpeed=baseline, selectedHostileWebFactor=.3,
        method='Adjacent observed flower coordinates / field63 server monotonic time. '
               'Fixed windows retain every interval; input distance >=100. Slowed windows '
               'have health255; the second normal baseline includes gradual regeneration. '
               'Five physical connections decoded separately and joined only in final Garden epoch1. '
               'Exact-handle sparse records exclude checked full spans and require a following header.',
        cases=[dict(name=case['name'], tickRange=case['tickRange'],
            **case['measurement'], ratioToMeasuredNormal=case['measurement']['medianSpeed']/baseline,
            webHandles=[web['handle'] for web in case['webs']],
            spiderRarities=sorted({web['sourceRarity'] for web in case['webs']})) for case in cases],
        limitations=[
            'Only Legendary and Mythic Spider trails slowing a flower are isolated here; '
            'other hostile ordinary webs retain this as a reconstruction assumption.',
            'The server-side constant is inferred from speed platforms, not recovered source.',
            'Turning, movement inertia, tick timing and float32 positions explain small speed spread.',
            'Earlier connections/pages and epoch0 are excluded. Video before160.8s has a gap; '
            'the selected complete clips start358.992s and541.981s.',
            'This is bounded entity extraction, not complete world replay. First visibility '
            'alone is not treated as a web birth or a death.',
        ])
    metadata = json.loads((recording / 'metadata.json').read_text())
    report['videoWitnesses'] = [dict(file=value['file'], complete=value['complete'],
        startRelativeSeconds=(value['wallTimeMs'] - metadata['startedAt']) / 1000,
        inspectedOffsetSeconds=offset)
        for video_id, offset in (
            ('6b1cbddc-c575-44f5-b44f-ad32dd5e1b0b', 12.2),
            ('2fdae58d-babf-4ce3-822b-c1932ba0fd42', 27.9))
        for value in (metadata['videos'][video_id],)]
    return fixture, report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recording', nargs='?', type=Path, default=ROOT / SOURCE)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--fixture', type=Path)
    args = parser.parse_args()
    fixture, report = audit(args.recording)
    if args.fixture:
        args.fixture.write_text(json.dumps(fixture, indent=2) + '\n')
    text = json.dumps(report, indent=2) + '\n'
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end='')


if __name__ == '__main__':
    main()

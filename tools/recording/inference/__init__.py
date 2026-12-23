"""Learn an explicit offline reader without importing the target's business tables."""

from collections import Counter, defaultdict
import hashlib
from pathlib import Path
import re

from ..analyze import decoded_frames, read_events
from ..entities import walk_records
from ..specification import recording_spec
from .commands import infer_commands
from .entities import infer_entities
from .framing import indexed_header, stripped


def _measure(frames, spec, *, skip=0):
    counts, stops, fields, masks = Counter(frameErrors=0), Counter(), Counter(), Counter()
    commands = {'client': Counter(), 'server': Counter()}
    identities = defaultdict(dict)
    for f in frames:
        rows = None
        if 'world' in f and 'error' not in f and spec.header_xor is not None:
            table = identities[f['connection'], f['world']['epoch']]
            rows = list(walk_records(f['logical'], build=spec, identities=table))
        if skip:
            if 'world' in f or 'reliable' in f:
                skip -= 1
            continue
        if f.get('decoded'):
            counts['decodedFrames'] += 1
            if 'opcodeName' not in f:
                counts['unnamedTransportFrames'] += 1
        if 'warning' in f:
            counts['warnings'] += 1
        if 'error' in f:
            counts['frameErrors'] += 1
            continue
        if 'world' in f:
            counts['worldSnapshots'] += 1
            if rows is not None:
                if rows and 'error' in rows[-1]:
                    stops[re.sub(r' at byte .*', '', rows[-1]['error'])] += 1
                else:
                    counts['completeEntityBlocks'] += 1
                    for row in rows:
                        if 'fields' in row:
                            counts['sparseRecords'] += 1
                            if row['handle'] is None:
                                counts['indexOnlyRecords'] += 1
                            else:
                                counts['identifiedSparseRecords'] += 1
                            fields.update(row['fields'].keys())
                        else:
                            counts['fullRecords'] += 1
                            masks[hex(row['componentMask'])] += 1
        section = f.get('worldCommands') or f.get('reliable')
        if not section:
            continue
        side = 'client' if f['direction'] == 'client-to-server' else 'server'
        label = 'worldCommands' if 'worldCommands' in f else side + 'Reliable'
        counts[label] += 1
        if section['complete']:
            counts['complete' + label[0].upper() + label[1:]] += 1
            for row in section['records']:
                commands[side][str(row['command'])] += 1
        else:
            last = section['records'][-1] if section['records'] else {}
            stops[f"{label}.{last.get('command', 'boundary')}"] += 1
    return dict(counts=counts, stops=stops, sparseFields=fields, fullMasks=masks, commands=commands)


def _digest(path):
    digest = hashlib.sha256()
    path = Path(path)
    with (path / 'events.ndjson' if path.is_dir() else path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def infer(path, source, *, holdout=0):
    """A nonzero holdout reserves the final fraction of captured frames for replay."""
    if not 0 <= holdout < 1:
        raise ValueError('holdout must be in [0, 1)')
    raw = stripped(source)
    spec = recording_spec(raw)
    frames = []
    matched = 0
    for frame in decoded_frames(read_events(path), build=spec):
        if 'recordedResourceBuildHash' in frame:
            if (frame['recordedResourceBuildHash'] != spec.build_hash or
                    frame['recordedProtocolIdentifier'] != spec.handshake_protocol_identifier):
                raise ValueError('recording guest hello does not match the supplied build')
            matched += 1
        if 'world' in frame or 'reliable' in frame:
            frames.append({k: frame[k] for k in ('world', 'worldCommands', 'reliable', 'connection',
                           'direction', 'wallTimeMs', 'relativeMs', 'error') if k in frame})
            if 'world' in frame:
                frames[-1]['logical'] = frame['logical']
    if not matched or not frames:
        raise ValueError('recording inference requires a matching guest hello and application frames')
    split = int(len(frames) * (1 - holdout))
    if not split:
        raise ValueError('empty training split')
    train = frames[:split]
    patch, commands = infer_commands(train, spec)
    raw.update(patch)
    framing = indexed_header(train, spec)
    method = 'recording' if framing else 'unresolved'
    agreement = None
    if framing and source.get('entityHeader') and source.get('tags'):
        agreement = all(framing[key] == source[key] for key in framing)
        if not agreement:
            raise ValueError('recording header conflicts with the supplied framing')
    if not framing and source.get('entityHeader') and source.get('tags'):
        framing = {key: source[key] for key in ('entityHeader', 'tags')}
        method = 'supplied framing'
    entities = {}
    if framing:
        raw.pop('target')
        raw.update(**framing, entityFields={}, unnamedFieldTypes={}, entityComponents={}, fullGeometry={})
        patch, entities = infer_entities(train, raw)
        raw.update(patch)
        entities['fullMaskReaders'] = patch['fullMaskReaders']
    raw['evidence'].update(eventsSha256=_digest(path), trainingSections=split, framingSource=method)
    spec = recording_spec(raw)
    # Repeat the actual decoder with the exported reader, including state
    # progression from the beginning of the capture before the held-out tail.
    report = dict(schema='world.recording-inference/1', buildHash=spec.build_hash,
                  wasmSha256=raw['evidence']['wasmSha256'], matchingHellos=matched,
                  eventsSha256=raw['evidence']['eventsSha256'],
                  framingSource=method, framing=framing, framingAgreement=agreement, trainingSections=split,
                  heldOutSections=len(frames)-split, entities=entities, commands=commands,
                  coverage=_measure(decoded_frames(read_events(path), build=spec), spec))
    if holdout:
        report['heldOutCoverage'] = _measure(decoded_frames(read_events(path), build=spec), spec, skip=split)
    return raw, report

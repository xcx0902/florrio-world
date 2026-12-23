"""Validate Wasm-derived reader proposals on bounded, sequential recording data."""

from collections import Counter, defaultdict
from pathlib import Path
import re
import subprocess

from .commands import client_candidates, server_cases
from .native import server_candidates
from ...recording.analyze import decoded_frames, read_events
from ...recording.commands import command_records
from ...recording.entities import walk_records
from ...recording.protocol import Reader
from ...recording.specification import recording_spec

CLIENT = 'client-to-server'
SERVER = 'server-to-client'


def _frames(path, spec, trace=False):
    hello = False
    for frame in decoded_frames(read_events(path), build=spec, trace=trace):
        if 'recordedResourceBuildHash' in frame:
            if (frame['recordedResourceBuildHash'] != spec.build_hash or
                    frame['recordedProtocolIdentifier'] != spec.handshake_protocol_identifier):
                raise ValueError(f'{path}: guest hello does not match the supplied Wasm')
            hello = True
        yield frame
    if not hello:
        raise ValueError(f'{path}: recording recognition requires a matching guest hello')


def _collect(paths, spec, proposals, cases):
    """A tentative reader contributes evidence only after its enclosing block closes."""
    samples, client, sparse, full = defaultdict(dict), Counter(), Counter(), Counter()
    for path in paths:
        for frame in _frames(path, spec):
            if 'world' in frame and (proposals.get('sparse') or proposals['componentIds']):
                fields, masks = set(), 0
                for row in walk_records(frame['logical'], build=spec):
                    if 'error' in row:
                        break
                    if 'fields' in row:
                        fields.update(row['fields'])
                    else:
                        masks |= row['componentMask']
                else:
                    sparse.update(fields.intersection(proposals['sparse']))
                    full.update(identity for identity in proposals['componentIds'] if masks & (1 << (identity-1)))
            section = frame.get('worldCommands') or frame.get('reliable')
            if not section or not section['records']:
                continue
            if frame['direction'] == CLIENT:
                if section['complete']:
                    client.update({str(row['command']) for row in section['records']
                                   if str(row['command']) in proposals['client']})
                continue
            row = section['records'][-1]
            op = row.get('command')
            if ('stopped' not in row or op not in cases or len(samples.get(op, ())) >= 12
                    or op not in samples and len(samples) >= 64):
                continue
            world = 'worldCommands' in frame
            data = frame['logical'] if world else bytes.fromhex(section['bodyHex'])
            reader = Reader(data, row['offset'])
            reader.varuint()
            if len(data) - reader.offset <= 65504:
                samples[op][data[reader.offset:]] = world
    return samples, client, sparse, full


def _server_plans(module, dispatcher, raw, samples, trace):
    try:
        plans, stats, cursors = server_candidates(module, dispatcher, samples, trace)
    except (OSError, subprocess.SubprocessError, ValueError) as error:
        raise ValueError(f'could not trace Wasm command readers: {error}') from error
    spec = recording_spec(raw | _server_updates(raw, plans))
    # A native trace measures one command. Independently require the recording
    # decoder to reach the reliable boundary or the world terminator and footer.
    supported, rejected = [], set()
    for op, examples in samples.items():
        if str(op) not in plans:
            continue
        for data, world in examples.items():
            result = command_records(b'\x01' + data, spec, SERVER, terminated=world)
            end = cursors.get((op, data))
            if end is not None and result['records'][0].get('endOffset') != end+1:
                rejected.add(str(op))
            if result['complete'] and end is not None:
                supported.append({str(row['command']) for row in result['records']
                                  if str(row['command']) in plans})
    accepted = {op for group in supported if group.isdisjoint(rejected) for op in group}
    return {key: plans[key] for key in accepted}, stats


def _server_updates(raw, plans):
    names = {str(opcode): name for name, opcode in raw['serverCommands'].items()}
    named = dict(raw['serverPayloads'])
    numeric = dict(raw.get('unnamedServerPayloads', {}))
    for op, plan in plans.items():
        if op in names:
            named[names[op]] = plan
        else:
            numeric[op] = plan
    return dict(serverPayloads=named, unnamedServerPayloads=numeric)


def _coverage(path, spec, trace, index):
    counts, stops = Counter(), Counter()
    commands = {CLIENT: Counter(), SERVER: Counter()}
    fields, masks, seen = Counter(), Counter(), set()

    def record(key, row, source):
        if trace is None or key in seen or len(seen) >= 512:
            return
        seen.add(key)
        entry = {name: row[name] for name in ('offset', 'endOffset', 'command', 'componentMask', 'fieldTrace')
                 if name in row}
        trace.append(dict(recording=index, source=source, direction=frame['direction'],
                          sequence=frame['sequence'], **entry))

    for frame in _frames(path, spec, trace=trace is not None):
        if frame.get('decoded'):
            counts['decodedFrames'] += 1
        if 'error' in frame:
            counts['frameErrors'] += 1
            stops[frame.get('opcodeName', 'frame')] += 1
        if 'warning' in frame:
            counts['warnings'] += 1
        if 'world' in frame and spec.header_xor is not None:
            counts['entityBlocks'] += 1
            for row in walk_records(frame['logical'], build=spec, trace=trace is not None):
                if 'error' in row:
                    stops[re.sub(r' at byte \d+.*', '', row['error'])] += 1
                    break
                counts['entityRecords'] += 1
                if 'fields' in row:
                    fields.update(row['fields'].keys())
                    if trace is not None:
                        for field in row['fields']:
                            record(('sparse', field), row, 'sparse')
                else:
                    mask = row['componentMask']
                    masks[hex(mask)] += 1
                    record(('full', mask), row, 'full')
            else:
                counts['completeEntityBlocks'] += 1
        section = frame.get('worldCommands') or frame.get('reliable')
        if not section:
            continue
        direction = frame['direction']
        name = 'worldCommands' if 'worldCommands' in frame else ('clientReliable' if direction == CLIENT
                                                              else 'serverReliable')
        counts[name] += 1
        if section['complete']:
            counts['complete' + name[0].upper() + name[1:]] += 1
        else:
            last = section['records'][-1] if section['records'] else {}
            stops[f"{name}.{last.get('command', 'boundary')}"] += 1
        for row in section['records']:
            if 'endOffset' in row:
                commands[direction][str(row['command'])] += 1
                record((direction, row['command']), row, name)
    return dict(recording=path.name if path.is_dir() else path.parent.name, counts=counts,
                commands=commands, sparseFields=fields, fullMasks=masks, stops=stops)


def learn_recordings(module, raw, proposals, recordings, trace):
    paths = list(dict.fromkeys(Path(path) for path in recordings))
    dispatcher = raw['evidence'].get('dispatcher')
    cases = server_cases(module.functions.get(dispatcher, ()))[0]
    proposals['client'] = client_candidates(module, raw['clientCommands'])
    trial = raw | {'unnamedClientPayloads': proposals['client']}
    known = {row['id'] for row in raw.get('fullComponentReaders', [])}
    if proposals.get('full'):
        trial['fullComponentReaders'] = proposals['full']
    proposals['componentIds'] = {row['id'] for row in proposals.get('full', [])} - known
    if proposals.get('sparse'):
        trial['unnamedFieldTypes'] = raw['unnamedFieldTypes'] | proposals['sparse']
    samples, client, sparse, full = _collect(paths, recording_spec(trial), proposals, cases)
    raw['unnamedClientPayloads'] = {key: proposals['client'][key] for key in client}
    if sparse:
        raw['unnamedFieldTypes'].update({key: proposals['sparse'][key] for key in sparse})
    if full:
        raw['fullComponentReaders'] = [row for row in proposals['full'] if row['id'] in known or row['id'] in full]
    server, stats = _server_plans(module, dispatcher, raw, samples, trace)
    raw.update(_server_updates(raw, server))
    unresolved = raw['recognition']['unresolved']
    if 'serverPayloads' in unresolved:
        missing = sorted(set(unresolved.pop('serverPayloads')) - raw['serverPayloads'].keys())
        if missing:
            unresolved['serverPayloads'] = missing
    raw['evidence']['method'] = 'static Wasm and recording replay'
    raw['evidence']['nativeDispatcher'] = stats
    raw['recognition']['learned'] = dict(clientPayloads=sorted(map(int, client)),
                                         serverPayloads=sorted(map(int, server)),
                                         sparseFields=sorted(map(int, sparse)), fullComponents=sorted(full))
    spec = recording_spec(raw)
    raw['recognition']['recordings'] = [_coverage(path, spec, trace, index) for index, path in enumerate(paths)]

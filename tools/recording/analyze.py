#!/usr/bin/env python3
"""Inspect recorder-extension exports offline. Run with --help for subcommands."""

import argparse
import base64
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re
import sys

if __package__:
    from .commands import command_records
    from .entities import RARITIES, scan_records, walk_records, world_header
    from .protocol import Codec, DecodeError, Reader, reliable_body, unpack_server
    from .versions import BUILDS, LEGACY_BUILD, get_version, load_recording_spec
else:
    from commands import command_records
    from entities import RARITIES, scan_records, walk_records, world_header
    from protocol import Codec, DecodeError, Reader, reliable_body, unpack_server
    from versions import BUILDS, LEGACY_BUILD, get_version, load_recording_spec

ROOT = Path(__file__).resolve().parents[2]
BUILD_HASH = LEGACY_BUILD  # Compatibility for scripts importing the old constant.
PROVENANCE = ('sequence', 'connection', 'direction', 'relativeMs', 'receivedAt',
              'wallTimeMs', 'cdpTimestamp', 'url', 'source')
RECORD_PROVENANCE = PROVENANCE + ('buildHash',)
GUEST_OPCODES = frozenset(spec.transport['guest_hello'] for spec in BUILDS.values())


def read_events(path):
    path = Path(path)
    path = path / 'events.ndjson' if path.is_dir() else path
    previous = 0
    with path.open(encoding='utf-8') as stream:
        for line_number, line in enumerate(stream, 1):
            if not line.strip():
                continue
            try:
                event = json.loads(line)
            except ValueError as error:
                raise DecodeError(f"{path}:{line_number}: {error}") from error
            sequence = event.get('sequence', line_number)
            if sequence <= previous:
                raise DecodeError(f"{path}:{line_number}: non-increasing sequence")
            previous = sequence
            yield event | {'sequence': sequence}


def payload(value, encoding):
    try:
        if encoding == 'utf8':
            return value.encode('utf-8')
        return base64.b64decode(value, validate=True)
    except (ValueError, TypeError) as error:
        raise DecodeError(f"invalid {encoding} payload: {error}") from error


def cdp_frames(events):
    connections = {}
    clocks = {}
    for event in events:
        if event.get('kind') in ('gap', 'error'):
            yield {'warning': event.get('message', event['kind']),
                   'sequence': event['sequence']}
        if event.get('kind') != 'websocket':
            continue
        params = event.get('params', {})
        connection = event.get('connection', f"{event.get('target', 'page')}:{params.get('requestId')}")
        method = event.get('method')
        if method == 'Network.webSocketCreated':
            connections[connection] = params['url']
        elif method == 'Network.webSocketWillSendHandshakeRequest':
            if 'wallTime' in params and 'timestamp' in params:
                clocks[connection] = params['wallTime'] - params['timestamp']
        elif method in ('Network.webSocketFrameReceived', 'Network.webSocketFrameSent'):
            response = params['response']
            opcode = response['opcode']
            result = {key: event[key] for key in PROVENANCE if key in event}
            result.update(connection=connection, source='cdp', wsOpcode=opcode,
                          direction='client-to-server' if method.endswith('Sent') else 'server-to-client',
                          url=connections.get(connection), cdpTimestamp=params.get('timestamp'))
            if connection in clocks and 'timestamp' in params:
                result['wallTimeMs'] = (clocks[connection] + params['timestamp']) * 1000
            try:
                result['data'] = payload(response['payloadData'], 'utf8' if opcode == 1 else 'base64')
            except DecodeError as error:
                result['error'] = str(error)
            yield result


def api_frames(events):
    """Keep API sockets separate from CDP sockets; do not count two copies as sends.

    Blob conversion may complete out of send order. Buffer complete messages until
    their preceding sendOrdinal has arrived; never advance a codec across a gap.
    """
    pending = {}
    completed = defaultdict(dict)
    next_ordinal = defaultdict(lambda: 1)
    buffered_bytes = 0
    max_buffered_bytes = 64 * 1024 * 1024
    for event in events:
        if event.get('kind') in ('gap', 'error'):
            yield {'warning': event.get('message', event['kind']),
                   'sequence': event['sequence']}
        if event.get('kind') != 'websocket-api-send':
            continue
        connection = ':'.join(str(event.get(key, ''))
                              for key in ('target', 'executionContextId', 'apiSocketId'))
        ordinal = event['sendOrdinal']
        if not (ordinal >= next_ordinal[connection] and 0 < event['parts'] <= 65536
                and 0 <= event['totalByteLength'] <= max_buffered_bytes):
            raise DecodeError(f"invalid API size, ordinal or part count at sequence {event['sequence']}")
        if ordinal in completed[connection]:
            raise DecodeError(f"duplicate completed API message at sequence {event['sequence']}")
        identity = connection, ordinal
        item = pending.setdefault(identity, {'event': event, 'parts': {}, 'count': event['parts'],
                                             'size': event['totalByteLength']})
        part = event['part']
        if (event['parts'] != item['count'] or event['totalByteLength'] != item['size']
                or not 0 <= part < item['count'] or part in item['parts']):
            raise DecodeError(f"inconsistent API parts at sequence {event['sequence']}")
        item['parts'][part] = payload(event['payloadData'], 'base64')
        buffered_bytes += len(item['parts'][part])
        if buffered_bytes > max_buffered_bytes or len(pending) > 100000:
            raise DecodeError('API reassembly exceeds 64 MiB / 100000 pending messages')
        if len(item['parts']) != item['count']:
            continue
        data = b''.join(item['parts'][index] for index in range(item['count']))
        if len(data) != item['size']:
            raise DecodeError(f"API payload size mismatch at sequence {event['sequence']}")
        del pending[identity]
        result = {key: item['event'][key] for key in PROVENANCE if key in item['event']}
        result.update(connection=connection, source='api', direction='client-to-server',
                      sendOrdinal=ordinal, wsOpcode=1 if event['dataType'] == 'string' else 2, data=data)
        completed[connection][ordinal] = result
        while next_ordinal[connection] in completed[connection]:
            complete = completed[connection].pop(next_ordinal[connection])
            buffered_bytes -= len(complete['data'])
            yield complete
            next_ordinal[connection] += 1
    for connection, ordinal in pending:
        yield {'warning': f"incomplete API message {connection}, ordinal {ordinal}",
               'sequence': pending[connection, ordinal]['event']['sequence']}
    for connection, messages in completed.items():
        if messages:
            yield {'warning': f"API ordinal gap on {connection}: missing {next_ordinal[connection]}; "
                   f"{len(messages)} later messages not decoded"}


def game_url(url):
    # The recorder captures Discord and other page traffic too. Those sockets
    # are exportable, but must never be fed to this build's game codec.
    return bool(url and re.match(r'^wss?://[^/]+\.s\.m28n\.net(?::\d+)?/', url)) or bool(
        url and '/world/socket/' in url)


def decoded_frames(events, source='cdp', build=None, *, trace=False):
    """Select a resource build and verify its guest-hello protocol identifier.

    A missing hello never selects the server's current format. Selecting a build
    after an earlier encoded frame cannot recover that direction's lost state.
    """
    codecs = {}
    broken = set()
    try:
        explicit = get_version(build) if build is not None else None
    except ValueError as error:
        raise DecodeError(str(error)) from error
    sides = ('client-to-server', 'server-to-client')
    frames = api_frames(events) if source == 'api' else cdp_frames(events)
    for frame in frames:
        if 'warning' in frame:
            yield frame
            continue
        frame['wireByteLength'] = len(frame.get('data', b''))
        if not game_url(frame.get('url')) or frame['wsOpcode'] != 2:
            frame['decoded'] = False
            yield frame
            continue
        connection = frame['connection']
        direction = frame['direction']
        codec = codecs.get(connection)
        spec = codec.spec if codec else explicit
        if spec:
            frame['buildHash'] = spec.build_hash
        try:
            # Guest hello bypasses the permutation. Verify both identity strings
            # before consuming any PRNG state.
            hello_opcodes = (spec.transport['guest_hello'],) if spec else GUEST_OPCODES
            if (direction == 'client-to-server' and frame.get('data')
                    and frame['data'][0] in hello_opcodes):
                try:
                    hello = Reader(frame['data'], 1)
                    protocol_build = hello.string()
                    hello.string()  # Never copy the account credential into metadata.
                    resource_build = hello.string()
                    frame.update(recordedBuildHash=resource_build,
                                 recordedResourceBuildHash=resource_build,
                                 recordedProtocolIdentifier=protocol_build)
                    if spec is None:
                        spec = BUILDS.get(resource_build)
                        if spec is None:
                            raise DecodeError('recorded client build does not match a registered codec; specify --spec')
                        if frame['data'][0] != spec.transport['guest_hello']:
                            raise DecodeError('guest hello opcode does not match the recorded build')
                    if protocol_build != spec.handshake_protocol_identifier:
                        raise DecodeError('recorded client protocol identifier does not match its resource build')
                    if resource_build != spec.build_hash:
                        raise DecodeError('recorded client build does not match the selected codec')
                    frame['buildHash'] = spec.build_hash
                except DecodeError:
                    broken.update((connection, side) for side in sides)
                    raise
            if spec is None:
                if (connection, direction) in broken:
                    raise DecodeError('codec state unavailable after an earlier missing/invalid frame')
                # The unchanged reserved opcodes consume no state in any
                # supported build; an earlier encoded frame does consume state.
                slot = 0 if direction == 'client-to-server' else 1
                reserved = set.intersection(*(set(item.reserved_opcodes[slot])
                                              for item in BUILDS.values()))
                if not frame.get('data') or frame['data'][0] not in reserved:
                    broken.add((connection, direction))
                raise DecodeError('client build unavailable; capture the guest hello or specify --build')
            if codec is None:
                codec = codecs[connection] = Codec(build=spec)
            frame['codecBefore'] = codec.states.copy()
            if (connection, direction) in broken:
                raise DecodeError('codec state unavailable after an earlier missing/invalid frame')
            if 'error' in frame:
                raise DecodeError(frame['error'])
            data = codec.transform(frame['data'], direction)
        except DecodeError as error:
            if spec is not None:
                broken.add((connection, direction))
            frame.update(decoded=False, error=str(error))
            yield frame
            continue
        frame['codecAfter'] = codec.states.copy()
        # Decompression/application errors do not invalidate the outer codec.
        try:
            server = direction == 'server-to-client'
            opcodes = spec.transport
            data, layers = unpack_server(data, build=spec) if server else (data, 0)
            frame.update(decoded=True, opcode=data[0], compressionLayers=layers,
                         logicalByteLength=len(data), logical=data)
            transport_name = next((name for name in (
                ('world_snapshot', 'server_reliable', 'connection_token', 'disconnect') if server
                else ('client_reliable', 'guest_hello', 'resume_hello', 'client_world_receipt',
                      'client_reliable_receipt')
            ) if data[0] == opcodes[name]), None)
            if transport_name:
                frame['opcodeName'] = transport_name
            if transport_name == 'world_snapshot':
                frame['world'] = world_header(data, spec)
                start = frame['world']['commandOffset']
                if start <= len(data):
                    frame['worldCommands'] = command_records(data, spec, direction, start, terminated=True,
                                                             trace=trace)
            elif transport_name in ('client_reliable', 'server_reliable'):
                receipt = server and spec.transport.get('server_reliable_receipt')
                epoch, body = reliable_body(data, spec.reliable_key, receipt=receipt)
                reader = Reader(body)
                # Retain the first-header compatibility fields and every complete
                # verified boundary. Unknown payloads stop the command walk.
                sequence, command = reader.varuint(), reader.varuint()
                frame['reliable'] = {'epoch': epoch, 'sequence': sequence,
                                     'command': command,
                                     'commandName': spec.command_names(direction).get(command),
                                     'bodyHex': body.hex(),
                                     **command_records(body, spec, direction, trace=trace)}
                if receipt:
                    header = Reader(data, 1)
                    header.varuint()
                    frame['reliable']['receipt'] = header.varuint()
            elif transport_name in ('client_world_receipt', 'client_reliable_receipt', 'disconnect'):
                reader = Reader(data, 1)
                if transport_name == 'disconnect':
                    if reader.offset < len(data):
                        frame['transport'] = {'reason': reader.varuint()}
                else:
                    frame['transport'] = {'epoch': reader.varuint(), (
                        'tick' if transport_name == 'client_world_receipt' else 'opaqueReceipt'
                    ): reader.varuint()}
        except DecodeError as error:
            frame['error'] = str(error)
        yield frame


def public_frame(frame, include_hex=False):
    result = {key: value for key, value in frame.items() if key not in ('data', 'logical')}
    if include_hex:
        if 'data' in frame:
            result['wireHex'] = frame['data'].hex()
        if 'logical' in frame:
            result['logicalHex'] = frame['logical'].hex()
    else:
        for name in ('reliable', 'worldCommands'):
            if name in result:
                result[name] = {key: value for key, value in result[name].items() if not key.endswith('Hex')}
    return result


def selected(frame, args):
    return ((not args.connection or frame.get('connection') in args.connection)
            and (not args.direction or frame.get('direction') == args.direction)
            and (args.from_ms is None or frame.get('relativeMs', -1) >= args.from_ms)
            and (args.to_ms is None or frame.get('relativeMs', float('inf')) <= args.to_ms)
            and (args.sequence is None or frame.get('sequence') == args.sequence))


def summarize(frames):
    connections = {}
    warnings = []
    builds = set()
    for frame in frames:
        if 'warning' in frame:
            warnings.append(frame)
            continue
        connection = connections.setdefault(frame['connection'], {
            'url': frame.get('url'), 'frames': 0, 'wireBytes': 0,
            'directions': Counter(), 'opcodes': Counter(), 'decodeErrors': [],
            'tickRange': None, 'outOfOrderTicks': 0, '_lastTick': None,
            'buildHashes': []})
        if frame.get('buildHash'):
            builds.add(frame['buildHash'])
            if frame['buildHash'] not in connection['buildHashes']:
                connection['buildHashes'].append(frame['buildHash'])
        connection['frames'] += 1
        connection['wireBytes'] += frame['wireByteLength']
        connection['directions'][frame['direction']] += 1
        if 'opcode' in frame:
            connection['opcodes'][f"{frame['direction']}:{frame['opcode']}"] += 1
        if 'world' in frame:
            tick = frame['world']['tick']
            if connection['tickRange'] is None:
                connection['tickRange'] = [tick, tick]
            else:
                connection['tickRange'][0] = min(connection['tickRange'][0], tick)
                connection['tickRange'][1] = max(connection['tickRange'][1], tick)
            if connection['_lastTick'] is not None and tick < connection['_lastTick']:
                connection['outOfOrderTicks'] += 1
            connection['_lastTick'] = tick
        if 'error' in frame:
            connection['decodeErrors'].append({'sequence': frame['sequence'], 'error': frame['error']})
    for connection in connections.values():
        connection.pop('_lastTick')
    return {'schema': 'world.recording-summary/1',
            'buildHash': next(iter(builds)) if len(builds) == 1 else None,
            'buildHashes': sorted(builds),
            'connections': connections, 'warnings': warnings}


def entity_rows(frames, handles=(), field_types=None, build=None, *, walk=False, include_hex=False):
    explicit = get_version(build) if build is not None else None
    identities = defaultdict(dict)
    for frame in frames:
        if 'warning' in frame or 'error' in frame:
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'diagnostic': frame.get('warning', frame.get('error'))})
        if 'world' not in frame:
            continue
        try:
            identity = frame.get('buildHash')
            spec = explicit if explicit and explicit.build_hash == identity else get_version(identity)
        except ValueError as error:
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'diagnostic': str(error)})
            continue
        header = frame['world']
        data = frame['logical']
        table = identities[frame.get('connection'), identity, header['epoch']]
        records = (walk_records(data, handles, field_types, spec, identities=table)
                   if walk or spec.index_delta_end is not None else
                   scan_records(data, handles, field_types, spec)[1])
        for record in records:
            if include_hex and 'opaqueTailOffset' in record:
                record = record | {'opaqueTailHex': data[record['opaqueTailOffset']:header['entityEndOffset']].hex()}
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'epoch': header['epoch'], 'tick': header['tick']} | record)


def _behavior_payload(record):
    values = record['values']
    name = record['commandName']
    if name == 'input' and len(values) == 5:
        return dict(zip(('buttons', 'angle', 'distance', 'control', 'zoom'), values))
    if name in ('equip_from_inventory', 'unequip_to_inventory', 'assign_secondary') and len(values) == 2:
        return dict(slot=values[0], descriptor=values[1])
    if name == 'swap_equipment' and len(values) == 4:
        return dict(slots=[dict(slot=values[i], descriptor=values[i+1]) for i in (0, 2)])
    if name == 'combat_number' and len(values) == 3:
        return dict(handle=values[0], flags=values[1], value=values[2])
    if name == 'pickup_notice' and len(values) == 2:
        return dict(descriptor=values[0], count=values[1])
    return values


def behavior_rows(frames, build=None, handles=()):
    """Emit observed commands once per reliable sequence, alongside sequential entity changes."""
    explicit = get_version(build) if build is not None else None
    seen = {}
    identities = defaultdict(dict)
    for frame in frames:
        context = {key: frame[key] for key in ('connection', 'sequence', 'relativeMs', 'direction', 'buildHash')
                   if key in frame}
        if 'error' in frame or 'warning' in frame:
            yield context | dict(event='diagnostic', reason=frame.get('error', frame.get('warning')))
        if 'world' in frame:
            spec = explicit or get_version(frame['buildHash'])
            world = frame['world']
            context.update(epoch=world['epoch'], tick=world['tick'], ack=world['ack'])
            for handle in world['deleted']:
                if not handles or handle in handles:
                    yield context | dict(event='delete', handle=handle)
            if spec.header_xor is not None:
                table = identities[frame.get('connection'), spec.build_hash, world['epoch']]
                for row in walk_records(frame['logical'], handles, build=spec, identities=table):
                    if 'error' in row:
                        yield context | dict(event='diagnostic', reason=row['error'], offset=row['offset'])
                        break
                    members = dict(row.get('namedFields', {}))
                    for name in ('x', 'y', 'parent', 'angle', 'radius', 'mob', 'petal'):
                        if name in row:
                            members[name] = row[name]
                    change = dict(event='sparse' if 'fields' in row else 'full',
                                  handle=row['handle'], offset=row['offset'], namedFields=members)
                    if 'entityIndex' in row:
                        change['entityIndex'] = row['entityIndex']
                    if 'fields' in row:
                        change['fields'] = row['fields']
                    else:
                        change['componentMask'] = row['componentMask']
                    yield context | change
        section = frame.get('reliable') or frame.get('worldCommands')
        if not section:
            continue
        if 'reliable' in frame:
            context['epoch'] = section['epoch']
        for row in section['records']:
            if 'endOffset' not in row:
                break
            if 'reliable' in frame:
                key = (frame['connection'], frame['direction'], section['epoch'],
                       section.get('receipt'), row['sequence'])
                signature = hash(section['bodyHex'][2*row['offset']:2*row['endOffset']])
                if key in seen:
                    if seen[key] != signature:
                        yield context | dict(event='diagnostic', reason='conflicting reliable retransmission',
                                             commandSequence=row['sequence'])
                    continue
                seen[key] = signature
            yield context | dict(event='command', command=row['command'], commandName=row['commandName'],
                                 commandSequence=row['sequence'], offset=row['offset'],
                                 payload=_behavior_payload(row))
        if not section['complete']:
            last = section['records'][-1] if section['records'] else {}
            yield context | dict(event='diagnostic', offset=section.get('opaqueTailOffset'),
                                 command=last.get('command'), reason=last.get('stopped') or last.get('error')
                                 or section.get('error') or 'incomplete command section')


def radii_report(rows, mob_type):
    groups = defaultdict(list)
    diagnostics = []
    builds = set()
    for row in rows:
        if row.get('buildHash'):
            builds.add(row['buildHash'])
        if 'diagnostic' in row:
            diagnostics.append(row)
        mob = row.get('mob', {})
        rarity = mob.get('rarity')
        if (mob.get('type') == mob_type and row.get('followingBoundaryChecked')
                and 'radius' in row and rarity in range(len(RARITIES))):
            groups[rarity].append(row)
    tiers = []
    for rarity, samples in sorted(groups.items()):
        values = sorted(set(row['radius'] for row in samples))
        tiers.append({'rarity': rarity, 'sid': RARITIES[rarity], 'radii': values,
                      'observationCount': len(samples),
                      'handles': sorted(set(row['handle'] for row in samples)),
                      'samples': [{key: row[key] for key in
                                   ('sequence', 'connection', 'relativeMs', 'epoch', 'tick',
                                    'handle', 'offset', 'radiusOffset', 'radiusHex', 'radius',
                                    'componentMask', 'prefixEndOffset', 'endOffset', 'opaqueSuffixHex',
                                    'buildHash') if key in row}
                                  for row in samples]})
    common = next((tier['radii'][0] for tier in tiers if tier['rarity'] == 0 and len(tier['radii']) == 1), None)
    for tier in tiers:
        if common:
            tier['ratiosToCommon'] = [radius / common for radius in tier['radii']]
    report = {'schema': 'world.recorded-radii/1', 'mobType': mob_type, 'tiers': tiers,
            'buildHash': next(iter(builds)) if len(builds) == 1 else None,
            'buildHashes': sorted(builds),
            'unobservedRarities': [sid for index, sid in enumerate(RARITIES) if index not in groups],
            'limitations': [
                'Full-record scanning matches a known component prefix and checks the following boundary; it is not a complete world parser.',
                'Unknown suffix bytes are retained opaquely. Sparse records require an explicit handle and stop at unknown fields.',
                'Wire radius is observed; generalizing its rarity ratios to other species is a simulation policy, not a measurement of those species.',
                'Sort trajectories by logical epoch/tick; sequence and extension time describe physical arrival order.',
            ]}
    if diagnostics:
        report['diagnostics'] = diagnostics
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('summary', 'frames', 'entities', 'radii', 'behavior'))
    parser.add_argument('recording', type=Path, help='export directory or events.ndjson')
    parser.add_argument('--source', choices=('cdp', 'api'), default='cdp',
                        help='API provides independent outbound evidence; never mixed with CDP sends')
    versions = parser.add_mutually_exclusive_group()
    versions.add_argument('--build', choices=tuple(BUILDS),
                          help='frozen build for captures without a guest hello; otherwise verify both hello hashes')
    versions.add_argument('--spec', type=Path, help='offline specification generated from the original Wasm')
    parser.add_argument('--connection', action='append')
    parser.add_argument('--direction', choices=('client-to-server', 'server-to-client'))
    parser.add_argument('--from-ms', type=float)
    parser.add_argument('--to-ms', type=float)
    parser.add_argument('--sequence', type=int)
    parser.add_argument('--handle', type=lambda value: int(value, 0), action='append', default=[])
    parser.add_argument('--mob-type', type=int, default=57)
    parser.add_argument('--field-types', type=Path, help='JSON mapping sparse field IDs to known wire types')
    parser.add_argument('--hex', action='store_true', help='include raw/logical bytes, potentially including credentials')
    parser.add_argument('--order', choices=('arrival', 'tick'), default='arrival', help='entity rows only')
    parser.add_argument('--walk', action='store_true',
                        help='read entities sequentially, stopping at the first unknown record boundary')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args(argv)
    source_path = (args.recording / 'events.ndjson'
                   if args.recording.is_dir() else args.recording)
    if args.output and any(args.output.resolve() == path.resolve()
                           for path in (source_path, args.spec, args.field_types) if path):
        raise DecodeError('output must not overwrite an analysis input')
    build = load_recording_spec(args.spec) if args.spec else args.build
    if args.spec and build.header_xor is None and args.command in ('entities', 'radii'):
        raise DecodeError('entity analysis requires a specification with entity layouts')
    output = args.output.open('w', encoding='utf-8') if args.output else sys.stdout
    try:
        frames = decoded_frames(read_events(args.recording), args.source, build)
        # Indexed deltas and retransmissions can refer to records before the
        # requested window. In those modes filter the output, not the input.
        filter_rows = (args.command == 'behavior' or
                       (args.command in ('entities', 'radii') and args.spec and build.index_delta_end is not None))
        if not filter_rows:
            frames = (frame for frame in frames if selected(frame, args))
        if args.command == 'summary':
            json.dump(summarize(frames), output, indent=2)
            output.write('\n')
        elif args.command == 'frames':
            for frame in frames:
                output.write(json.dumps(public_frame(frame, args.hex)) + '\n')
        elif args.command == 'behavior':
            for row in behavior_rows(frames, build, args.handle):
                if selected(row, args):
                    output.write(json.dumps(row) + '\n')
        else:
            types = ({int(key): value for key, value in json.loads(args.field_types.read_text()).items()}
                     if args.field_types else None)
            rows = entity_rows(frames, args.handle, types, build, walk=args.walk, include_hex=args.hex)
            if filter_rows:
                rows = (row for row in rows if selected(row, args))
            if args.command == 'radii':
                report = radii_report(rows, args.mob_type)
                path = args.recording / 'events.ndjson' if args.recording.is_dir() else args.recording
                digest = hashlib.sha256()
                with path.open('rb') as stream:
                    for block in iter(lambda: stream.read(1024 * 1024), b''):
                        digest.update(block)
                report['eventsSha256'] = digest.hexdigest()
                report['recording'] = args.recording.as_posix()
                json.dump(report, output, indent=2)
                output.write('\n')
                if not report['tiers']:
                    raise DecodeError('no supported full records found for the requested mob type')
            else:
                if args.order == 'tick':
                    rows = sorted(rows, key=lambda row: (
                        row.get('epoch', -1), row.get('tick', -1),
                        row.get('sequence', -1), row.get('offset', -1)))
                for row in rows:
                    output.write(json.dumps(row) + '\n')
    finally:
        if args.output:
            output.close()


if __name__ == '__main__':
    try:
        main()
    except (DecodeError, OSError, KeyError, TypeError, ValueError) as error:
        print(f"recording analysis: {error}", file=sys.stderr)
        sys.exit(1)

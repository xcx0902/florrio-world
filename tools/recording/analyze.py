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
    from .entities import RARITIES, scan_records, world_header
    from .protocol import Codec, DecodeError, Reader, reliable_body, unpack_server
    from .versions import (BUILDS, CLIENT_RELIABLE, GUEST_HELLO, LEGACY_BUILD,
                           SERVER_RELIABLE, WORLD_SNAPSHOT, get_version)
else:
    from commands import command_records
    from entities import RARITIES, scan_records, world_header
    from protocol import Codec, DecodeError, Reader, reliable_body, unpack_server
    from versions import (BUILDS, CLIENT_RELIABLE, GUEST_HELLO, LEGACY_BUILD,
                          SERVER_RELIABLE, WORLD_SNAPSHOT, get_version)

ROOT = Path(__file__).resolve().parents[2]
BUILD_HASH = LEGACY_BUILD  # Compatibility for scripts importing the old constant.
PROVENANCE = ('sequence', 'connection', 'direction', 'relativeMs', 'receivedAt',
              'wallTimeMs', 'cdpTimestamp', 'url', 'source')
RECORD_PROVENANCE = PROVENANCE + ('buildHash',)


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


def decoded_frames(events, source='cdp', build=None):
    """Select each connection from both guest-hello hashes or an explicit build.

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
            # Guest hello is reserved in every frozen codec, so its two NUL-terminated
            # build strings can be verified before consuming any PRNG state.
            if (direction == 'client-to-server' and frame.get('data')
                    and frame['data'][0] == GUEST_HELLO):
                try:
                    hello = Reader(frame['data'], 1)
                    protocol_build = hello.string()
                    hello.string()  # Never copy the account credential into metadata.
                    resource_build = hello.string()
                    frame.update(recordedBuildHash=protocol_build,
                                 recordedResourceBuildHash=resource_build)
                    if protocol_build != resource_build:
                        raise DecodeError('recorded client build does not match its resource build')
                    if protocol_build not in BUILDS:
                        raise DecodeError('recorded client build does not match a supported frozen codec')
                    if spec and protocol_build != spec.build_hash:
                        raise DecodeError('recorded client build does not match the selected frozen codec')
                    spec = get_version(protocol_build)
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
            data, layers = unpack_server(data) if direction == 'server-to-client' else (data, 0)
            frame.update(decoded=True, opcode=data[0], compressionLayers=layers,
                         logicalByteLength=len(data), logical=data)
            if direction == 'server-to-client' and data[0] == WORLD_SNAPSHOT:
                frame['world'] = world_header(data, spec)
            elif (direction == 'client-to-server' and data[0] == CLIENT_RELIABLE) or (
                    direction == 'server-to-client' and data[0] == SERVER_RELIABLE):
                epoch, body = reliable_body(data, spec.reliable_key)
                reader = Reader(body)
                # Retain the first-header compatibility fields and every complete
                # verified boundary. Unknown payloads stop the command walk.
                sequence, command = reader.varuint(), reader.varuint()
                frame['reliable'] = {'epoch': epoch, 'sequence': sequence,
                                     'command': command,
                                     'commandName': spec.command_names(direction).get(command),
                                     'bodyHex': body.hex(),
                                     **command_records(body, spec, direction)}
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
    elif 'reliable' in result:
        result['reliable'] = {key: value for key, value in result['reliable'].items() if not key.endswith('Hex')}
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


def entity_rows(frames, handles=(), field_types=None):
    for frame in frames:
        if 'warning' in frame or 'error' in frame:
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'diagnostic': frame.get('warning', frame.get('error'))})
        if 'world' not in frame:
            continue
        try:
            spec = get_version(frame.get('buildHash'))
        except ValueError as error:
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'diagnostic': str(error)})
            continue
        header, records = scan_records(frame['logical'], handles, field_types, spec)
        for record in records:
            yield ({key: frame[key] for key in RECORD_PROVENANCE if key in frame}
                   | {'epoch': header['epoch'], 'tick': header['tick']} | record)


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
        if mob.get('type') == mob_type and row.get('followingBoundaryChecked'):
            groups[mob['rarity']].append(row)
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
    parser.add_argument('command', choices=('summary', 'frames', 'entities', 'radii'))
    parser.add_argument('recording', type=Path, help='export directory or events.ndjson')
    parser.add_argument('--source', choices=('cdp', 'api'), default='cdp',
                        help='API provides independent outbound evidence; never mixed with CDP sends')
    parser.add_argument('--build', choices=tuple(BUILDS),
                        help='frozen build for captures without a guest hello; otherwise verify both hello hashes')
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
    parser.add_argument('--output', type=Path)
    args = parser.parse_args(argv)
    source_path = (args.recording / 'events.ndjson'
                   if args.recording.is_dir() else args.recording)
    if args.output and args.output.resolve() == source_path.resolve():
        raise DecodeError('output must not overwrite the source events.ndjson')
    output = args.output.open('w', encoding='utf-8') if args.output else sys.stdout
    try:
        # Always decode from the start, then filter. A time window must not reset codec state.
        frames = (frame for frame in decoded_frames(read_events(args.recording), args.source, args.build)
                  if selected(frame, args))
        if args.command == 'summary':
            json.dump(summarize(frames), output, indent=2)
            output.write('\n')
        elif args.command == 'frames':
            for frame in frames:
                output.write(json.dumps(public_frame(frame, args.hex)) + '\n')
        else:
            types = ({int(key): value for key, value in json.loads(args.field_types.read_text()).items()}
                     if args.field_types else None)
            rows = entity_rows(frames, args.handle, types)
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

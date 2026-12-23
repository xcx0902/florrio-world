"""Bounded command records selected by an immutable recording build.

Command IDs are unrelated to outer opcodes and sparse fields. A missing payload
schema stops at the complete header and preserves the rest opaquely. No byte scan
is allowed to turn an unknown payload into guessed following commands.
"""

if __package__:
    from .entities import read_value
    from .profile import read_profile
    from .protocol import DecodeError, Reader
    from .versions import get_version
else:
    from entities import read_value
    from profile import read_profile
    from protocol import DecodeError, Reader
    from versions import get_version


def _opaque_tail(reader, result, offset):
    result.update(opaqueTailOffset=offset, opaqueTailBytes=len(reader.data) - offset,
                  opaqueTailHex=reader.data[offset:].hex(), endOffset=reader.offset)


def _read_world_footer(reader, result, start):
    result.update(terminated=True, terminatorOffset=start)
    footer = reader.spec.transport.get('snapshot_command_footer_prefix_bytes')
    if footer is not None:
        try:
            result['footerPrefix'] = list(reader.take(footer))
            result['footerValue'] = reader.varuint()
        except DecodeError as error:
            result['error'] = str(error)
    result.update(complete='error' not in result and reader.offset == len(reader.data),
                  endOffset=reader.offset)
    if not result['complete']:
        _opaque_tail(reader, result, reader.offset)


def command_records(data, build=None, direction=None, offset=0, terminated=False, *, trace=False):
    spec = get_version(build)
    names = spec.command_names(direction)
    schemas = spec.client_payloads if direction == 'client-to-server' else spec.server_payloads
    numeric = spec.unnamed_server_payloads if direction == 'server-to-client' else spec.unnamed_client_payloads
    reader = Reader(data, offset, build=spec)
    result = {'records': [], 'complete': False}
    while reader.offset < len(data):
        start = reader.offset
        row = {'offset': start}
        try:
            sequence = reader.varuint()
            if terminated and sequence == 0:
                _read_world_footer(reader, result, start)
                return result
            row.update(sequence=sequence, command=reader.varuint())
            name = names.get(row['command'])
            row['commandName'] = name
            row['payloadOffset'] = reader.offset
            schema = schemas.get(name) if name is not None else numeric.get(row['command'])
            if schema is None:
                row['stopped'] = 'unknown command payload boundary'
                result['records'].append(row)
                _opaque_tail(reader, result, reader.offset)
                return result
            values = []
            packed_byte, packed_bit = 0, 0
            for kind in schema:
                field_start = reader.offset
                if kind == 'packed_bool':
                    if packed_bit == 0:
                        packed_byte = reader.number('B')
                    if trace:
                        row.setdefault('fieldTrace', []).append(dict(
                            type=kind, offset=reader.offset-1, endOffset=reader.offset, bit=packed_bit))
                    values.append(bool(packed_byte & (1 << packed_bit)))
                    packed_bit = (packed_bit + 1) & 7
                    continue
                packed_bit = 0
                if kind == 'optional_u16':
                    present = reader.number('B') & 1
                    values.append(reader.number('H') if present else None)
                elif kind == 'blob':
                    length = reader.varuint()
                    values.append({'offset': reader.offset, 'byteLength': length})
                    payload = reader.take(length)
                    if name == 'profile' and direction == 'server-to-client':
                        row['profile'] = read_profile(payload, spec)
                else:
                    value = read_value(reader, kind)
                    # Unnamed string commands expose their wire boundaries.
                    # Their text can include account data with unknown meaning.
                    redact = kind == 'string' and name in (None, 'identity')
                    values.append(None if redact else value)
                if trace:
                    row.setdefault('fieldTrace', []).append(dict(
                        type=kind, offset=field_start, endOffset=reader.offset))
            row.update(endOffset=reader.offset, payloadBytes=reader.offset - row['payloadOffset'],
                       values=values)
            result['records'].append(row)
        except DecodeError as error:
            row['error'] = str(error)
            result['records'].append(row)
            _opaque_tail(reader, result, start)
            return result
    result.update(complete=not terminated, endOffset=reader.offset)
    return result

"""Bounded command records selected by an immutable recording build.

Command IDs are unrelated to outer opcodes and sparse fields. A missing payload
schema stops at the complete header and preserves the rest opaquely. No byte scan
is allowed to turn an unknown payload into guessed following commands.
"""

if __package__:
    from .entities import read_value
    from .protocol import DecodeError, Reader
    from .versions import get_version
else:
    from entities import read_value
    from protocol import DecodeError, Reader
    from versions import get_version


def command_records(data, build=None, direction=None, offset=0, terminated=False):
    spec = get_version(build)
    names = spec.command_names(direction)
    schemas = spec.client_payloads if direction == 'client-to-server' else spec.server_payloads
    reader = Reader(data, offset)
    result = {'records': [], 'complete': False}
    while reader.offset < len(data):
        start = reader.offset
        row = {'offset': start}
        try:
            sequence = reader.varuint()
            if terminated and sequence == 0:
                result.update(complete=True, endOffset=reader.offset, terminated=True)
                return result
            row.update(sequence=sequence, command=reader.varuint())
            name = names.get(row['command'])
            row['commandName'] = name
            row['payloadOffset'] = reader.offset
            if name not in schemas:
                row['stopped'] = 'unknown command payload boundary'
                result['records'].append(row)
                result.update(opaqueTailOffset=reader.offset,
                              opaqueTailBytes=len(data) - reader.offset,
                              opaqueTailHex=data[reader.offset:].hex(), endOffset=reader.offset)
                return result
            for kind in schemas[name]:
                if kind == 'blob':
                    reader.take(reader.varuint())
                else:
                    read_value(reader, kind)
            row.update(endOffset=reader.offset, payloadBytes=reader.offset - row['payloadOffset'])
            result['records'].append(row)
        except DecodeError as error:
            row['error'] = str(error)
            result['records'].append(row)
            result.update(opaqueTailOffset=start, opaqueTailBytes=len(data) - start,
                          opaqueTailHex=data[start:].hex(), endOffset=reader.offset)
            return result
    result.update(complete=not terminated, endOffset=reader.offset)
    return result

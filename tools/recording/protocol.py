"""Versioned offline codecs. No browser or third-party packages."""

import struct

if __package__:
    from .versions import LEGACY, get_version
else:
    from versions import LEGACY, get_version


class DecodeError(ValueError):
    pass


class Reader:
    def __init__(self, data, offset=0, *, build=None):
        self.data = data
        self.offset = offset
        self.spec = get_version(build) if build is not None else None

    def take(self, size):
        if size < 0 or self.offset + size > len(self.data):
            raise DecodeError(f"truncated data at byte {self.offset}, need {size} bytes")
        start = self.offset
        self.offset += size
        return self.data[start:self.offset]

    def number(self, fmt):
        value = struct.unpack('<' + fmt, self.take(struct.calcsize('<' + fmt)))[0]
        return self.spec.decode_u32(value) if fmt == 'I' and self.spec else value

    def raw_u32(self):
        """Raw blobs (component masks/compression sizes) do not rotate."""
        return struct.unpack('<I', self.take(4))[0]

    def varuint(self):
        return self._varuint(32)

    def varuint64(self):
        return self._varuint(64)

    def _varuint(self, bits):
        start = self.offset
        value = 0
        try:
            for shift in range(0, bits, 7):
                byte = self.number('B')
                if bits - shift < 7 and byte >= 1 << (bits - shift):
                    raise DecodeError(f"u{bits} varuint overflow at byte {start}")
                value |= (byte & 127) << shift
                if byte < 128:
                    return value
        except DecodeError:
            self.offset = start
            raise
        raise DecodeError(f"invalid varuint at byte {start}")

    def string(self):
        raw = self.cstring_bytes()
        try:
            return raw.decode('utf-8')
        except UnicodeDecodeError as error:
            self.offset -= len(raw) + 1
            raise DecodeError(str(error)) from error

    def cstring_bytes(self):
        end = self.data.find(b'\0', self.offset)
        if end < 0:
            raise DecodeError(f"unterminated string at byte {self.offset}")
        return self.take(end - self.offset + 1)[:-1]


def next_state(state, build=None):
    spec = get_version(build)
    return (state * spec.multiplier + spec.increment) % spec.modulus


def permutation(state, reserved, build=None):
    table = list(range(100))
    for index in range(99, 0, -1):
        state = next_state(state, build)
        other = state % (index + 1)
        table[index], table[other] = table[other], table[index]
    for index in reserved:
        other = table.index(index)
        table[index], table[other] = table[other], table[index]
    return table


CLIENT_RESERVED, SERVER_RESERVED = LEGACY.reserved_opcodes
CLIENT_TABLE, SERVER_TABLE = (
    permutation(seed, reserved, LEGACY)
    for seed, reserved in zip(LEGACY.permutation_seeds, LEGACY.permutation_reserved))


class Codec:
    """Create one instance for each physical connection, never each game session."""

    def __init__(self, states=None, build=None):
        try:
            self.spec = get_version(build)
        except ValueError as error:
            raise DecodeError(str(error)) from error
        self.states = list(self.spec.initial_states if states is None else states)
        if len(self.states) != 2:
            raise DecodeError('codec requires independent client and server states')
        self.tables = [permutation(seed, reserved, self.spec)
                       for seed, reserved in zip(self.spec.permutation_seeds,
                                                 self.spec.permutation_reserved)]
        self.inverse_tables = [[table.index(index) for index in range(100)]
                               for table in self.tables]

    def transform(self, frame, direction, inverse=True):
        client = direction == 'client-to-server'
        if direction not in ('client-to-server', 'server-to-client'):
            raise DecodeError(f"unknown direction {direction!r}")
        if not frame or frame[0] >= 100:
            raise DecodeError('empty frame or opcode outside current permutation')
        slot = 0 if client else 1
        table = self.inverse_tables[slot] if inverse else self.tables[slot]
        reserved = self.spec.reserved_opcodes[slot]
        data = bytearray(frame)
        if data[0] in reserved:
            return bytes(data)
        state = next_state(self.states[slot], self.spec)
        count = state % self.spec.round_moduli[slot] + 1
        for _ in range(count):
            data[0] = table[data[0]]
        key = []
        for _ in range(self.spec.body_key_bytes):
            state = next_state(state, self.spec)
            key.append(state & 255)
        for index in range(1, len(data)):
            data[index] ^= key[index % len(key)]
        self.states[slot] = state
        return bytes(data)


def decompress_lz4(data, expected_size, max_bytes=16 * 1024 * 1024):
    """Raw block, including overlapping matches; reject truncated/oversized blocks."""
    if not 0 < expected_size <= max_bytes:
        raise DecodeError(f"invalid decompressed size {expected_size}")
    reader = Reader(data)
    output = bytearray()

    def length(value):
        if value == 15:
            while True:
                extra = reader.number('B')
                value += extra
                if extra != 255:
                    break
        return value

    while reader.offset < len(data):
        token = reader.number('B')
        literals = length(token >> 4)
        if len(output) + literals > expected_size:
            raise DecodeError('LZ4 literals exceed declared output size')
        output.extend(reader.take(literals))
        if reader.offset == len(data):
            break
        distance = reader.number('H')
        if not 0 < distance <= len(output):
            raise DecodeError('invalid LZ4 match distance')
        count = length(token & 15) + 4
        if len(output) + count > expected_size:
            raise DecodeError('LZ4 match exceeds declared output size')
        for _ in range(count):
            output.append(output[-distance])
    if len(output) != expected_size:
        raise DecodeError(f"LZ4 output size {len(output)} != {expected_size}")
    return bytes(output)


def unpack_server(frame, max_bytes=16 * 1024 * 1024, *, build=None):
    spec = LEGACY if build is None else get_version(build)
    layers = 0
    while frame and frame[0] == spec.server_compressed_opcode:
        if layers >= 4:
            raise DecodeError('too many nested compressed frames')
        reader = Reader(frame, 1)
        size = reader.number('I')
        frame = decompress_lz4(reader.take(len(frame) - 5), size, max_bytes)
        layers += 1
    if not frame:
        raise DecodeError('empty logical frame')
    return frame, layers


def reliable_body(frame, key, *, receipt=False):
    reader = Reader(frame, 1)
    epoch = reader.varuint()
    if receipt:
        reader.varuint()
    body = bytes(byte ^ key[index & 255]
                 for index, byte in enumerate(frame[reader.offset:]))
    return epoch, body

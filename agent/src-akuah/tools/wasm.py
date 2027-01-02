"""Small, bounds-checked reader for the core Wasm sections used by this build."""

from dataclasses import dataclass


def require(condition, message):
    if not condition:
        raise ValueError(message)


def leb(value, signed=False):
    require(signed or value >= 0, "Unsigned LEB128 cannot encode a negative value")
    result = bytearray()
    while True:
        byte = value & 127
        value >>= 7
        done = (value == 0 and not byte & 64) or (signed and value == -1 and byte & 64)
        if not signed:
            done = value == 0
        result.append(byte if done else byte | 128)
        if done:
            return bytes(result)


def vector(items):
    items = list(items)
    return leb(len(items)) + b"".join(items)


def string(value):
    data = value.encode("utf-8")
    return leb(len(data)) + data


class Reader:
    def __init__(self, data):
        self.data = data
        self.pos = 0

    def take(self, size):
        end = self.pos + size
        require(0 <= size and end <= len(self.data), "Truncated Wasm input")
        result = self.data[self.pos:end]
        self.pos = end
        return result

    def byte(self):
        return self.take(1)[0]

    def integer(self, signed=False):
        value = shift = 0
        while shift < 70:
            byte = self.byte()
            value |= (byte & 127) << shift
            shift += 7
            if byte < 128:
                return value - (1 << shift) if signed and byte & 64 else value
        raise ValueError("Oversized LEB128")

    def string(self):
        return self.take(self.integer()).decode("utf-8")

    def finish(self):
        require(self.pos == len(self.data), "Unexpected trailing Wasm bytes")

    def offset(self):
        require(self.byte() == 0x41, "Expected i32.const initializer")
        value = self.integer(True)
        require(self.byte() == 0x0B, "Expected initializer end")
        return value


@dataclass
class Section:
    id: int
    data: bytes

    def encode(self):
        return bytes([self.id]) + leb(len(self.data)) + self.data


class Module:
    def __init__(self, data):
        reader = Reader(data)
        require(reader.take(8) == b"\0asm\1\0\0\0", "Expected core Wasm v1")
        self.sections = []
        while reader.pos < len(data):
            kind = reader.byte()
            self.sections.append(Section(kind, reader.take(reader.integer())))
        for kind in range(1, 13):
            require(sum(s.id == kind for s in self.sections) <= 1, "Duplicate core section")

    def section(self, kind):
        matches = [s.data for s in self.sections if s.id == kind]
        require(len(matches) == 1, f"Expected section {kind}")
        return matches[0]

    def types(self):
        reader = Reader(self.section(1))
        result = []
        for _ in range(reader.integer()):
            require(reader.byte() == 0x60, "Unsupported non-function type")
            args = tuple(reader.take(reader.integer()))
            returns = tuple(reader.take(reader.integer()))
            result.append((args, returns))
        reader.finish()
        return result

    def imports(self):
        reader = Reader(self.section(2))
        result = []
        for _ in range(reader.integer()):
            module, name, kind = reader.string(), reader.string(), reader.byte()
            require(kind == 0, "Only function imports are supported")
            result.append((module, name, reader.integer()))
        reader.finish()
        return result

    def functions(self):
        reader = Reader(self.section(3))
        result = [entry[2] for entry in self.imports()]
        result.extend(reader.integer() for _ in range(reader.integer()))
        reader.finish()
        return result

    def signatures(self):
        types = self.types()
        return [types[index] for index in self.functions()]

    def exports(self):
        reader = Reader(self.section(7))
        result = [(reader.string(), reader.byte(), reader.integer())
                  for _ in range(reader.integer())]
        reader.finish()
        return result

    def elements(self):
        reader = Reader(self.section(9))
        require(reader.integer() == 1 and reader.integer() == 0,
                "Expected one active MVP element segment")
        offset = reader.offset()
        functions = [reader.integer() for _ in range(reader.integer())]
        reader.finish()
        return offset, functions

    def stack(self):
        reader = Reader(self.section(6))
        require(reader.integer() == 1 and reader.take(2) == b"\x7f\x01",
                "Expected a single mutable i32 stack global")
        value = reader.offset()
        reader.finish()
        return value

    def memory(self):
        reader = Reader(self.section(5))
        require(reader.integer() == 1 and reader.integer() == 1,
                "Expected bounded non-shared memory")
        limits = reader.integer(), reader.integer()
        reader.finish()
        return limits

    def bodies(self):
        reader = Reader(self.section(10))
        result = [reader.take(reader.integer()) for _ in range(reader.integer())]
        reader.finish()
        return result

    def data_segments(self):
        reader = Reader(self.section(11))
        result = []
        for _ in range(reader.integer()):
            require(reader.integer() == 0, "Expected active MVP data segment")
            offset = reader.offset()
            result.append((offset, reader.take(reader.integer())))
        reader.finish()
        return result

    def encode(self, replacements):
        sections = {section.id: section.data for section in self.sections if section.id}
        sections.update(replacements)
        require(set(sections) <= set(range(1, 12)), "Unsupported section ordering")
        return b"\0asm\1\0\0\0" + b"".join(
            Section(kind, data).encode() for kind, data in sorted(sections.items())
            if data is not None
        )

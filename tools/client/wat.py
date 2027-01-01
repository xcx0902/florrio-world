"""Standalone assembler for the flat WAT modules under client/wasm/.

Reads either a single .wat file or a directory of sorted .wat files, resolves
identifiers, and encodes a standard WebAssembly binary module.
"""
import io
import re
import struct
import sys
from functools import lru_cache
from pathlib import Path


def inventory():
    mnemonics = {}

    def put(pos, words, prefix=''):
        for n, word in enumerate(words.split()):
            if word != '-':
                mnemonics[n + pos] = prefix + word

    put(0, 'unreachable nop block loop if else')
    put(11, 'end br br_if br_table return call call_indirect')
    put(26, 'drop select')
    put(32, 'local.get local.set local.tee global.get global.set')
    put(
        40,
        'i32.load i64.load f32.load f64.load i32.load8_s i32.load8_u i32.load16_s i32.load16_u '
        'i64.load8_s i64.load8_u i64.load16_s i64.load16_u i64.load32_s i64.load32_u',
    )
    put(
        54,
        'i32.store i64.store f32.store f64.store i32.store8 i32.store16 i64.store8 i64.store16 '
        'i64.store32 memory.size memory.grow',
    )
    put(65, 'i32.const i64.const f32.const f64.const')
    for n, t in [(69, 'i32.'), (80, 'i64.')]:
        put(n, 'eqz eq ne lt_s lt_u gt_s gt_u le_s le_u ge_s ge_u', t)
    for n, t in [(91, 'f32.'), (97, 'f64.')]:
        put(n, 'eq ne lt gt le ge', t)
    for n, t in [(103, 'i32.'), (121, 'i64.')]:
        put(
            n,
            'clz ctz popcnt add sub mul div_s div_u rem_s rem_u and or xor shl shr_s shr_u rotl rotr',
            t,
        )
    for n, t in [(139, 'f32.'), (153, 'f64.')]:
        put(n, 'abs neg ceil floor trunc nearest sqrt add sub mul div min max copysign', t)
    put(167, 'i32.wrap_i64 i32.trunc_f32_s i32.trunc_f32_u i32.trunc_f64_s i32.trunc_f64_u')
    put(172, 'i64.extend_i32_s i64.extend_i32_u i64.trunc_f32_s i64.trunc_f32_u i64.trunc_f64_s i64.trunc_f64_u')
    put(178, 'f32.convert_i32_s f32.convert_i32_u f32.convert_i64_s f32.convert_i64_u f32.demote_f64')
    put(183, 'f64.convert_i32_s f64.convert_i32_u f64.convert_i64_s f64.convert_i64_u f64.promote_f32')
    put(188, 'i32.reinterpret_f32 i64.reinterpret_f64 f32.reinterpret_i32 f64.reinterpret_i64')
    return {k: v.encode('ascii') for k, v in mnemonics.items()}


OP = {v: k for k, v in inventory().items()}
T = {b'i32': 127, b'i64': 126, b'f32': 125, b'f64': 124}
ALIGN = (2, 3, 2, 3, 0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 2, 3, 2, 3, 0, 1, 0, 1, 2)
ESCAPES = {b'\\' + format(i, '02x').encode(): bytes([i]) for i in range(256)}
ESCAPE = re.compile(rb'\\[0-9a-f]{2}')


def check(ok, detail):
    if not ok:
        raise ValueError(detail)


@lru_cache(32768)
def unsigned(n):
    if n < 0:
        raise ValueError(n)
    parts = bytearray()
    while n >= 128:
        parts.append(128 | (n & 127))
        n >>= 7
    parts.append(n)
    return bytes(parts)


@lru_cache(32768)
def signed(n):
    parts = bytearray()
    while not -64 <= n <= 63:
        parts.append(128 | (n & 127))
        n >>= 7
    parts.append(n & 127)
    return bytes(parts)


def sized(data):
    return unsigned(len(data)) + data


def vector(items):
    return unsigned(len(items)) + b''.join(items)


def expr(value):
    return b'\x41' + signed(int(value)) + b'\x0b'


def signature(line, field):
    match = re.search(rb'\(' + field + rb' ([^()]+)\)', line)
    return bytes(T[name] for name in match[1].split()) if match else b''


def parse_float(tok):
    s = tok.decode('ascii')
    if s.startswith(('0x', '-0x', '+0x')):
        return float.fromhex(s)
    return float(s)


class Body:
    """Consume a single WABT flat function, resolving lexical branch depths."""

    def __init__(self, line, functions, types, globals_, table):
        self.functions = functions
        self.types = types
        self.globals = globals_
        self.table = table
        self.block = {}
        self.nest = []
        self.vars = {}
        self.groups = []
        self.code = bytearray()
        self.params = []
        for name, kind in re.findall(rb'\(param (\$\w+) (\w+)\)', line):
            self.register(name, kind)
            self.params.append(T[kind])

    def register(self, name, kind):
        check(name not in self.vars, name)
        self.vars[name] = unsigned(len(self.vars))

    def local(self, line):
        for name, kind in re.findall(rb'\(local (\$\w+) (\w+)\)', line):
            self.register(name, kind)
            if self.groups and self.groups[-1][1] == T[kind]:
                self.groups[-1][0] += 1
            else:
                self.groups.append([1, T[kind]])

    def level(self, name):
        return unsigned(len(self.nest) - 1 - self.block[name])

    def step(self, line):
        # Strip inline ;; comments (outside data strings, never present inside bodies).
        if b';;' in line:
            line = line.split(b';;', 1)[0].rstrip()
        if not line:
            return False
        # Strip only the extra right parenthesis closing the function.
        last = False
        if line.endswith(b')') and line.count(b')') > line.count(b'('):
            last = True
            line = line[:-1].rstrip()
            if not line:
                return True
        tokens = line.split()
        c = OP[tokens[0]]
        out = self.code
        out.append(c)
        if c in (2, 3, 4):
            name = tokens[1]
            check(name not in self.block, name)
            self.block[name] = len(self.nest)
            self.nest.append(name)
            out.append(0x40 if len(tokens) == 2 else T[tokens[3].rstrip(b')')])
        elif c == 11:
            del self.block[self.nest.pop()]
        elif c in (12, 13):
            out.extend(self.level(tokens[1]))
        elif c == 14:
            out.extend(unsigned(len(tokens) - 2))
            for name in tokens[1:]:
                out.extend(self.level(name))
        elif c == 16:
            out.extend(self.functions[tokens[1]])
        elif c == 17:
            check(tokens[1] == self.table and tokens[2] == b'(type', line)
            out.extend(self.types[tokens[3].rstrip(b')')])
            out.append(0)
        elif c in (32, 33, 34):
            out.extend(self.vars[tokens[1]])
        elif c in (35, 36):
            out.extend(self.globals[tokens[1]])
        elif 40 <= c <= 62:
            exponent = ALIGN[c - 40]
            offset = 0
            for attr in tokens[1:]:
                if attr.startswith(b'offset='):
                    offset = int(attr[7:])
                elif attr.startswith(b'align='):
                    size = int(attr[6:])
                    check(size in (1, 2, 4, 8), line)
                    exponent = size.bit_length() - 1
                else:
                    raise ValueError(attr)
            out.append(exponent)
            out.extend(unsigned(offset))
        elif c in (63, 64):
            out.append(0)
        elif c in (65, 66):
            out.extend(signed(int(tokens[1], 0)))
        elif c in (67, 68):
            value = parse_float(tokens[1])
            out.extend(struct.pack('<f' if c == 67 else '<d', value))
        else:
            check(len(tokens) == 1, ('unhandled immediate', line))
        return last

    def encode(self):
        check(not self.nest, 'unterminated block')
        groups = vector([unsigned(n) + bytes([kind]) for n, kind in self.groups])
        return sized(groups + bytes(self.code) + b'\x0b')


def read_wat_sources(source):
    p = Path(source)
    if p.is_dir():
        files = sorted(p.glob('*.wat'))
        check(files, ('no .wat files found in directory', str(p)))
        chunks = []
        for f in files:
            data = f.read_bytes()
            chunks.append(data)
            if data and not data.endswith(b'\n'):
                chunks.append(b'\n')
        return b''.join(chunks)
    return p.read_bytes()


def assemble(source):
    # First pass for forward calls. Preserve declaration order, never use the
    # descriptive number embedded in a function name as the function index.
    text = read_wat_sources(source)
    data_idx = text.find(b'\n  (data ')
    prefix = text[:data_idx] if data_idx >= 0 else text
    symbols = re.findall(rb'(?m)^  (?:\(import "[^"]+" "[^"]+" )?\(func (\$[A-Za-z0-9_]+) ', prefix)
    functions = {k: unsigned(i) for i, k in enumerate(symbols)}
    check(len(symbols) == len(functions), 'duplicate function identifier')
    table = re.search(rb'(?m)^  \(table (\$\w+) ', prefix)[1]
    memory = re.search(rb'(?m)^  \(memory (\$\w+) ', prefix)[1]
    globals_ = {n: unsigned(i) for i, n in enumerate(re.findall(rb'(?m)^  \(global (\$\w+) ', prefix))}
    del prefix
    types = {}
    declared = {}
    fields = {n: [] for n in range(1, 12)}
    body = None
    closed = False
    line_no = 0
    for line_no, raw in enumerate(io.BytesIO(text), 1):
        line = raw.strip()
        try:
            if not line or line.startswith(b';;') or line == b'(module':
                continue
            if body is not None:
                if line.startswith(b'(local '):
                    body.local(line)
                elif body.step(line):
                    fields[10].append(body.encode())
                    body = None
                continue
            if line == b')':
                check(not closed, 'extra closing parenthesis')
                closed = True
                continue
            if line.startswith(b'(type '):
                line = line.split(b';;', 1)[0].rstrip()
                key = line.split()[1]
                check(key not in types, key)
                types[key] = unsigned(len(types))
                args = signature(line, b'param')
                results = signature(line, b'result')
                declared[key] = (args, results)
                fields[1].append(b'\x60' + sized(args) + sized(results))
            elif line.startswith(b'(import '):
                line = line.split(b';;', 1)[0].rstrip()
                mod, field, name, typ = re.fullmatch(
                    rb'\(import "([^"]+)" "([^"]+)" \(func (\$\w+) \(type (\$\w+)\)\)\)', line
                ).groups()
                check(functions[name] == unsigned(len(fields[2])), name)
                fields[2].append(sized(mod) + sized(field) + b'\x00' + types[typ])
            elif line.startswith(b'(func '):
                line = line.split(b';;', 1)[0].rstrip()
                name, typ = re.match(rb'\(func (\$\w+) \(type (\$\w+)\)', line).groups()
                check(functions[name] == unsigned(len(fields[2]) + len(fields[3])), name)
                fields[3].append(types[typ])
                body = Body(line, functions, types, globals_, table)
                check((bytes(body.params), signature(line, b'result')) == declared[typ], ('signature', name))
            elif line.startswith(b'(table '):
                line = line.split(b';;', 1)[0].rstrip()
                _, key, lo, hi, kind = line.split()
                check(key == table and kind == b'funcref)', line)
                fields[4].append(b'\x70\x01' + unsigned(int(lo)) + unsigned(int(hi)))
            elif line.startswith(b'(memory '):
                line = line.split(b';;', 1)[0].rstrip()
                _, key, lo, hi = line.rstrip(b')').split()
                check(key == memory, line)
                fields[5].append(b'\x01' + unsigned(int(lo)) + unsigned(int(hi)))
            elif line.startswith(b'(global '):
                line = line.split(b';;', 1)[0].rstrip()
                key, value = re.fullmatch(
                    rb'\(global (\$\w+) \(mut i32\) \(i32\.const (-?\d+)\)\)', line
                ).groups()
                check(globals_[key] == unsigned(len(fields[6])), key)
                fields[6].append(b'\x7f\x01' + expr(value))
            elif line.startswith(b'(export '):
                line = line.split(b';;', 1)[0].rstrip()
                key, kind, name = re.fullmatch(
                    rb'\(export "([^"]+)" \((\w+) (\$\w+)\)\)', line
                ).groups()
                if kind == b'func':
                    slot = b'\x00' + functions[name]
                elif kind == b'table' and name == table:
                    slot = b'\x01\x00'
                elif kind == b'memory' and name == memory:
                    slot = b'\x02\x00'
                elif kind == b'global':
                    slot = b'\x03' + globals_[name]
                else:
                    raise ValueError(('export', kind, name))
                fields[7].append(sized(key) + slot)
            elif line.startswith(b'(elem '):
                tokens = line.rstrip(b')').split()
                check(tokens[2] == b'(i32.const' and tokens[4] == b'func', 'element')
                slots = [functions[name] for name in tokens[5:]]
                fields[9].append(b'\x00' + expr(tokens[3].rstrip(b')')) + vector(slots))
            elif line.startswith(b'(data '):
                if line.endswith(b'))'):
                    check(not closed, 'extra closing parenthesis')
                    line = line[:-1]
                    closed = True
                begin, payload = re.fullmatch(
                    rb'\(data \$\w+ \(i32\.const (-?[0-9]+)\) "([^"]*)"\)', line
                ).groups()
                check(not re.search(rb'\\(?![0-9a-f]{2})', payload), 'string escape')
                data = ESCAPE.sub(lambda m: ESCAPES[m[0]], payload)
                fields[11].append(b'\x00' + expr(begin) + sized(data))
            else:
                raise ValueError('unknown module field')
        except Exception as e:
            raise ValueError(('line', line_no, line[:150], str(e))) from e
    check(body is None and closed and len(fields[3]) == len(fields[10]), 'unfinished module')
    return b'\0asm\1\0\0\0' + b''.join(
        bytes([n]) + sized(vector(parts)) for n, parts in fields.items() if parts
    )


if __name__ == '__main__':
    if len(sys.argv) != 3:
        print('Usage: wat.py <input.wat|wasm_dir> <output.wasm>', file=sys.stderr)
        sys.exit(2)
    wasm = assemble(sys.argv[1])
    out = Path(sys.argv[2])
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(wasm)
    import hashlib
    print(f'Assembled {out} ({len(wasm)} bytes, sha256={hashlib.sha256(wasm).hexdigest()})')

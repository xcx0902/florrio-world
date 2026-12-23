"""Trace loads from the original server command stream in an offline Wasm instance."""

import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

from .commands import server_cases
from .instructions import calls
from ...recording.protocol import DecodeError, Reader

# Keep original function, table and global indices. The appended helper observes
# the effective address and leaves the address operand on the Wasm value stack.
_OBSERVER = b'''
  (global $base (export "traceBase") (mut i32) (i32.const 0))
  (global $limit (export "traceEnd") (mut i32) (i32.const 0))
  (global $next (export "traceNext") (mut i32) (i32.const 0))
  (func $observe (param $address i32) (param $kind i32) (result i32)
    local.get $address global.get $base i32.ge_u
    local.get $address global.get $limit i32.lt_u i32.and
    global.get $next memory.size i32.const 16 i32.shl i32.lt_u i32.and
    if
      global.get $next
      local.get $address global.get $base i32.sub
      local.get $kind i32.const 16 i32.shl i32.or i32.store
      global.get $next i32.const 4 i32.add global.set $next
    end
    local.get $address)
'''
_LOAD = re.compile(rb'(?m)^ +(i32\.load8_[su]|i32\.load16_u|f32\.load|f64\.load|i32\.load)\b(?! offset=)')
_FUNCTION = re.compile(rb'(?m)^  \(func \(;(\d+);\)')


def _instrument(code):
    def trace(match):
        op = match[1]
        kind = {b'i32.load8_u': 1, b'i32.load16_u': 2, b'i32.load': 3,
                b'f32.load': 4, b'f64.load': 5, b'i32.load8_s': 6}[op]
        if op == b'i32.load8_u':
            tail = code[match.end():match.end()+768].splitlines()[1:5]
            first = tail[0].strip() if tail else b''
            if first == b'i32.eqz':
                kind = 7
            elif first == b'i32.const 24' and len(tail) > 2 and tail[1].strip() == b'i32.shl' and tail[2].strip() == b'i32.or':
                kind = 8
            elif first == b'i32.const 127':
                kind = 6
        return b'    i32.const %d\n    call $observe\n' % kind + match[0]
    return _LOAD.sub(trace, code)


def _compile(module, dispatcher, output):
    targets = {dispatcher, *calls(module.functions[dispatcher])}
    # Instrument outlined readers too. A helper's loads are logged only when
    # their actual addresses fall inside this command's input buffer.
    for fn in tuple(targets):
        if len(module.functions.get(fn, ())) < 2048:
            targets.update(calls(module.functions.get(fn, ())))
    wat = subprocess.run(['wasm2wat', '--no-debug-names', '-'], input=module.wasm,
                         capture_output=True, check=True, timeout=45).stdout.rstrip()
    if b'\n  (start ' in wat:
        raise ValueError('native tracing requires a module without a start function')
    # A fixed-size Emscripten memory needs two extra pages for the isolated
    # stream and trace. The original data and stack addresses stay intact.
    memory = re.search(rb'\n  \(memory \(;0;\) (\d+)(?: (\d+))?\)', wat)
    if not memory or int(memory[1]) > 8192:
        raise ValueError('unsupported Wasm memory for native tracing')
    limit = str(int(memory[1]) + 2).encode()
    wat = wat[:memory.end(1)] + b' ' + limit + wat[memory.end()-1:]
    with tempfile.TemporaryFile() as source:
        start = 0
        for match in _FUNCTION.finditer(wat):
            if int(match[1]) not in targets:
                continue
            end = wat.find(b'\n  (', match.end())
            if end == -1:
                end = len(wat)-1
            source.write(wat[start:match.start()])
            source.write(_instrument(wat[match.start():end]))
            start = end
        source.write(wat[start:-1])
        source.write(b'\n  (export "traceDispatch" (func %d))' % dispatcher)
        source.write(_OBSERVER + b')')
        source.seek(0)
        subprocess.run(['wat2wasm', '-', '-o', output], stdin=source, capture_output=True,
                       check=True, timeout=45)


def trace_dispatch(module, dispatcher, samples):
    if not samples:
        return []
    if dispatcher not in module.functions or '(param i32 i32 i32)' not in module.decls[dispatcher]:
        raise ValueError('unrecognized command dispatcher signature')
    script = Path(__file__).with_name('trace.mjs')
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory, 'reader.wasm')
        _compile(module, dispatcher, path)
        inputs = [base64.b64encode(sample).decode('ascii') for sample in samples]
        proc = subprocess.run(['node', '--max-old-space-size=256', script, path],
                              input=json.dumps(inputs).encode(), capture_output=True,
                              check=True, timeout=30)
    return json.loads(proc.stdout)


def _read_plan(sample, result, *, blob, optional):
    """Translate actual reads, collapsing continuation bytes and duplicate string copies."""
    end = result['offset']
    bits = result['bits']
    loads = {}
    for item in result['reads']:
        loads.setdefault(item & 0xffff, item >> 16)
    if loads.get(0) != 6:
        return None
    reader = Reader(sample[:end])
    reader.varuint()
    if blob:
        if loads.get(reader.offset) != 6:
            return None
        size = reader.varuint()
        if size == end-reader.offset and not bits and all(loads.get(i) == 1 for i in range(reader.offset, end)):
            return ('blob',)
        return None
    kinds = {1: ('B', 1), 2: ('H', 2), 4: ('f', 4), 5: ('d', 8)}
    plan = []
    while reader.offset < end:
        at = reader.offset
        kind = loads.get(at)
        if kind == 6:
            reader.varuint()
            plan.append('varuint')
        elif kind == 7:
            reader.cstring_bytes()
            if any(loads.get(i) != 7 for i in range(at, reader.offset)):
                return None
            plan.append('string')
        elif [loads.get(at+i) for i in range(4)] == [1, 1, 1, 8]:
            reader.take(4)
            plan.append('I')
        elif optional and kind == 1 and plan == ['varuint']:
            if reader.number('B') & 1:
                if loads.get(reader.offset) != 2:
                    return None
                reader.take(2)
            plan.append('optional_u16')
        elif kind in kinds:
            name, size = kinds[kind]
            reader.take(size)
            plan.append(name)
        else:
            return None
        if len(plan) > 32:
            return None
    if bits:
        if loads.get(end) != 1:
            return None
        plan.extend(['packed_bool']*bits)
    # Mixed string/number traces often describe just one arm of a tagged union.
    if 'string' in plan and len(set(plan)) > 1:
        return None
    return tuple(plan)


def server_candidates(module, dispatcher, samples, trace):
    """Require an explicit switch case and consistent native cursor observations."""
    body = module.functions.get(dispatcher, ())
    cases = server_cases(body)[0]
    inputs = [(op, sample) for op in sorted(samples) if op in cases for sample in samples[op]]
    results = trace_dispatch(module, dispatcher, [sample for _, sample in inputs])
    candidates, stats, cursors = {}, {}, {}
    for (op, sample), result in zip(inputs, results, strict=True):
        summary = stats.setdefault(str(op), {'attempts': 0, 'completed': 0})
        summary['attempts'] += 1
        if result is None:
            continue
        summary['completed'] += 1
        cursors[op, sample] = result['offset'] + bool(result['bits'])
        branch = body[slice(*cases[op])]
        if 'local.get 2' in branch:
            branch = branch[:branch.index('local.get 2')]
        helpers = [module.functions.get(fn, ()) for fn in calls(branch)]
        blob = any('loop' in fn and 'i32.store8' in fn and fn.count('i32.const 127') >= 3
                   and 'i32.load8_u' in fn[-24:] for fn in helpers)
        optional = branch.count('i32.load16_u align=1') == 1 and 'i32.const 1' in branch
        try:
            plan = _read_plan(sample, result, blob=blob, optional=optional)
        except DecodeError:
            plan = None
        if trace is not None:
            trace.append(dict(source='wasm', direction='server-to-client', command=op,
                              byteCursor=result['offset'], bitCursor=result['bits'],
                              loadCount=len(result['reads']), plan=plan,
                              loads=[[n & 0xffff, n >> 16] for n in result['reads'][:64]]))
        if plan != candidates.setdefault(op, plan):
            candidates[op] = None
    return {str(op): list(plan) for op, plan in candidates.items() if plan is not None}, stats, cursors

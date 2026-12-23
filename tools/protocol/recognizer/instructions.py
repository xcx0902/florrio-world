"""Helpers for reading validated, unfolded WAT instructions."""

from collections import Counter, defaultdict
import re


def _control(body):
    """Index structured branches and the predecessors of each instruction."""
    stack, bounds, alternate, branches = [], {}, {}, {}
    for index, op in enumerate(body):
        kind = op.split(' ', 1)[0]
        if kind in ('try', 'try_table', 'delegate', 'throw', 'throw_ref', 'rethrow') or kind.startswith('br_on_'):
            return None
        if kind in ('block', 'loop', 'if'):
            stack.append(index)
        elif kind == 'end':
            if not stack:
                return None
            start = stack.pop()
            bounds[start] = index
        elif kind == 'else':
            if not stack:
                return None
            alternate[stack[-1]] = index
        elif kind in ('br', 'br_if', 'br_table'):
            branches[index] = [stack[-label-1] if label < len(stack) else None
                               for label in map(int, op.split()[1:])]
    if stack:
        return None

    successors = defaultdict(list)
    for index, op in enumerate(body):
        kind = op.split(' ', 1)[0]
        if kind in ('br', 'br_if', 'br_table'):
            for start in branches[index]:
                if start is not None:
                    destination = start if body[start].startswith('loop') else bounds[start]
                    successors[index].append(destination + 1)
        if kind == 'if':
            successors[index].append(alternate.get(index, bounds[index]) + 1)
        if kind not in ('br', 'br_table', 'return', 'unreachable', 'else') and not kind.startswith('return_call'):
            successors[index].append(index + 1)
    for start, index in alternate.items():
        successors[index].append(bounds[start] + 1)
    reachable = set()
    pending = [0]
    while pending:
        point = pending.pop()
        if point not in reachable:
            reachable.add(point)
            pending.extend(successors[point])
    predecessors = defaultdict(set)
    for index, destinations in successors.items():
        if index in reachable:
            for destination in destinations:
                predecessors[destination].add(index)
    return bounds, alternate, branches, predecessors


def immediate(instruction, operation):
    prefix = operation + ' '
    if instruction.startswith(prefix):
        operand = instruction[len(prefix):]
        if operand.lstrip('-').isdigit():
            return int(operand)
    return None


def memory_offset(instruction, operation):
    if instruction.split(' ', 1)[0] != operation:
        return None
    match = re.search(r'\boffset=(\d+)', instruction)
    return int(match[1]) if match else 0


def calls(body):
    return [int(op[5:]) for op in body if op.startswith('call ')]


def only(values):
    rows = set(values)
    return next(iter(rows)) if len(rows) == 1 else None


def narrow_varuint(code, store):
    """Verify a varuint truncated to a native byte or halfword at the sink."""
    bits = {'i32.store8': 8, 'i32.store16': 16}.get(store.split(' ', 1)[0])
    if bits is None or code.count('i32.load8_s') + code.count('i32.load8_u') != 4:
        return False
    # High continuation bytes can be skipped after the last significant
    # group. The compiler omits the mask on that group before truncation.
    if code.count('i32.const 127') != bits // 7:
        return False
    first = ('i32.load8_s', None, 'i32.const 127', 'i32.and', None, None,
             'i32.const 0', 'i32.ge_s', None)
    return (any(row[1].startswith('local.tee ') and row[5] == row[1].replace('.tee ', '.get ')
                and row[8].startswith('br_if ') for _, row in section_match(code, first))
            and all(any(section_match(code, (f'i32.const {shift}', 'i32.shl', None, 'i32.or')))
                    for shift in range(7, bits, 7)))


def descriptor_bounds(code):
    """Type and rarity bounds of an inlined, packed two-byte descriptor."""
    check = (None, 'i32.sub', 'i32.const 255', 'i32.and', None, 'i32.lt_u', 'br_if 0',
             None, 'i32.const 255', 'i32.and', None, 'i32.lt_u', 'br_if 1')
    return only((count, rarity) for _, row in section_match(code, check)
                if (count := immediate(row[0], 'i32.const')) and (rarity := immediate(row[10], 'i32.const'))
                and immediate(row[4], 'i32.const') == 257-count)


def if_ranges(body, index):
    """Return the two arms of one structured if, excluding else/end."""
    if index >= len(body) or not body[index].startswith('if'):
        return None
    depth, alternate = 1, None
    for end in range(index+1, len(body)):
        op = body[end].split(' ', 1)[0]
        if op in ('block', 'loop', 'if', 'try', 'try_table'):
            depth += 1
        elif op == 'else' and depth == 1:
            alternate = end
        elif op == 'end':
            depth -= 1
            if depth == 0:
                return ((index+1, alternate if alternate is not None else end),
                        (alternate+1, end) if alternate is not None else (end, end))
    return None


def component_load(code):
    """Find the entity's component pointer, even after a getter prologue."""
    if len(code) == 2 and code[0] == 'local.get 0' and memory_offset(code[1], 'i32.load'):
        return code[1]
    if 'local.set 0' in code or 'local.tee 0' in code:
        return None
    # A cache hit yields the tested pointer; a miss installs a pointer on
    # the same entity and returns it by reloading that same member.
    pattern = ('local.get 0', None, None, 'if (result i32)', None, 'else')
    candidates = set()
    # A void cache-miss arm can refresh the cached local and return it
    # after the conditional instead of yielding a value from both arms.
    for at, row in section_match(code, ('local.get 0', None, None, 'i32.eqz', 'if')):
        slot = memory_offset(row[1], 'i32.load')
        if not slot or not row[2].startswith('local.tee '):
            continue
        arms = if_ranges(code, at+4)
        if not arms or arms[1][0] != arms[0][1]:
            continue
        left, right = arms[0]
        cached = row[2].replace('.tee ', '.get ')
        if code[right+1:right+2] != (cached,):
            continue
        writes = [store for _, store in section_match(code[left:right], ('local.get 0', None, None))
                  if memory_offset(store[2], 'i32.store') == slot]
        refresh = cached.replace('.get ', '.set ')
        if (len(writes) == 1 and writes[0][1].startswith('local.get ')
                and any(code[i-2:i] == row[:2] or code[i-3:i] == (*row[:2], 'end')
                        for i in range(left, right) if code[i] == refresh)):
            candidates.add(row[1])
    for at, row in section_match(code, pattern):
        slot = memory_offset(row[1], 'i32.load')
        if (not slot or not row[2].startswith('local.tee ')
                or row[4] != row[2].replace('.tee ', '.get ')):
            continue
        arms = if_ranges(code, at+3)
        if not arms:
            continue
        left, right = arms[1]
        if code[right-2:right] != row[:2]:
            continue
        writes = [store for _, store in section_match(code[left:right-2], ('local.get 0', None, None))
                  if memory_offset(store[2], 'i32.store') == slot]
        if len(writes) == 1 and writes[0][1].startswith('local.get '):
            candidates.add(row[1])
    return only(candidates)


def switches(body):
    """Yield a br_table's typed labels and the code after each target block.

    Branch numbers count structured labels, not the order of cases in source.
    Consecutive function blocks may have empty continuations.
    """
    stack, open_tables, ends = [], [], {}
    for index, instruction in enumerate(body):
        operator = instruction.split(' ', 1)[0]
        if operator in ('block', 'loop', 'if', 'try', 'try_table'):
            stack.append((index, operator))
        elif operator == 'end' and stack:
            opening, _ = stack.pop()
            ends[opening] = index
        elif operator == 'br_table':
            labels = list(map(int, instruction.split()[1:]))
            targets = [stack[-label-1] if label < len(stack) else (-1, 'return')
                       for label in labels]
            open_tables.append((index, labels, targets))
    for index, labels, targets in open_tables:
        landings = {label: ends[opening] + 1 for label, (opening, kind) in zip(labels, targets)
                    if kind == 'block' and opening in ends}
        ordered = sorted(set(landings.values()))
        stops = dict(zip(ordered, ordered[1:] + [len(body)]))
        for start, limit in stops.items():
            # A later target can sit outside this case's enclosing scope.
            # Keep nested scopes, but exclude a sibling arm or following code.
            depth = 0
            for end in range(start, limit):
                operator = body[end].split(' ', 1)[0]
                if depth == 0 and operator in ('else', 'end'):
                    stops[start] = end + (operator == 'end')
                    break
                if operator in ('block', 'loop', 'if', 'try', 'try_table'):
                    depth += 1
                elif operator == 'end':
                    depth -= 1
        yield index, labels, {label: (start, stops[start]) for label, start in landings.items()}


def delta_mask(body, index):
    """Match the same raw tag in the termination guard and delta expression."""
    tee = index >= 4 and body[index-3].startswith('local.tee ')
    start = index - 7 - tee
    if start < 0 or body[index-1] != 'i32.sub' or body[start+4] != 'i32.add':
        return None
    delta, mask, operation, previous = body[start:start+4]
    if (operation != 'i32.xor' or not delta.startswith('local.get ')
            or not previous.startswith('local.get ') or delta == previous
            or tee and body[index-3] != previous.replace('.get ', '.tee ')):
        return None
    # The terminator is tested before the XOR. Only block boundaries
    # separate that check from the selector.
    guard = start
    while guard and body[guard-1] in ('block', 'end'):
        guard -= 1
    if (guard < 4 or body[guard-4:guard-1] != (delta, mask, 'i32.eq')
            or not body[guard-1].startswith('br_if ')):
        return None
    return immediate(mask, 'i32.const')


def _case_values(body, load, fields):
    """Follow reaching definitions to the *next* dispatch, ignoring exits."""
    control = _control(body)
    if not control:
        return False
    successors = defaultdict(list)
    for target, sources in control[3].items():
        for source in sources:
            successors[source].append(target)
    writes = {body[load].replace('.get ', suffix) for suffix in ('.set ', '.tee ')}
    for number, (start, _) in fields.items():
        pending = [(start, None)]
        visited = set()
        returned = False
        while pending:
            point, value = pending.pop()
            if point == load:
                if value != number:
                    return False
                returned = True
                continue
            if point >= len(body) or (point, value) in visited:
                continue
            visited.add((point, value))
            if body[point] in writes:
                value = immediate(body[point-1], 'i32.const')
            pending.extend((target, value) for target in successors[point])
        if not returned:
            return False
    return True


def accumulated_cases(body, index, labels, ranges):
    """Recognize delta dispatch with the new absolute tag saved in each arm."""
    if (index < 7 or body[index-3] != 'i32.add' or delta_mask(body, index) is None
            or len(set(labels)) != len(labels) or not set(labels) <= ranges.keys()):
        return None
    base = immediate(body[index-2], 'i32.const')
    if base is None or base < 1:
        return None
    # Label depths can run in either direction and skip enclosing blocks.
    # Table position gives the ID. Verify it against every continuation.
    save = body[index-4].replace('.get ', '.set ')
    fields = {number: ranges[label] for number, label in enumerate(labels[:-1], base)}
    for number, label in enumerate(labels[:-1], base):
        start, end = ranges[label]
        # A branch can reuse the accumulator for scratch values, but it
        # must restore the absolute ID before resuming the loop.
        writes = [body[j-1] for j in range(start+1, end) if body[j] == save]
        if not writes or writes[-1] != f'i32.const {number}':
            return fields if _case_values(body, index-4, fields) else None
    return fields


def sparse_switch(body):
    """Find the accumulating sparse-tag switch and derive its integer case IDs."""
    for index, labels, ranges in switches(body):
        if len(labels) < 64 or index < 4:
            continue
        if fields := accumulated_cases(body, index, labels, ranges):
            return index, fields
        subtract = immediate(body[index-2], 'i32.const')
        if subtract is None or body[index-1] != 'i32.sub' or body[index-4] != 'i32.add':
            continue
        if not all(label in ranges for label in labels):
            continue
        old_layout = labels == list(range(1, len(labels))) + [0]
        new_layout = labels == list(range(len(labels)))
        if not (old_layout or new_layout):
            continue
        # Older builds put the default case before the explicit cases; newer
        # builds append it after the zero-based explicit labels.
        explicit = [ranges[label] for label in labels[:-1]]
        if (old_layout and ranges[labels[-1]][1] != ranges[labels[0]][0]
                or new_layout and max(end for _, end in explicit) != ranges[labels[-1]][0]):
            continue
        if old_layout:
            if subtract <= 1:
                continue
            fields = {number + subtract: ranges[label] for number, label in enumerate(labels[:-1])}
            fields[subtract-1] = ranges[labels[-1]]
        else:
            if subtract != 1:
                continue
            fields = {number + subtract: ranges[label] for number, label in enumerate(labels[:-1])}
            fields[0] = ranges[labels[-1]]
        return index, fields


def _installer(body):
    pattern = (
        'local.get 2', None, 'i32.and', 'i32.eqz', 'if',
        'local.get 0', 'local.get 1', 'local.get 2', None, 'end')
    return only((fn, mask) for _, row in section_match(body[:90], pattern)
                if (fn := immediate(row[8], 'call')) is not None
                and (mask := immediate(row[1], 'i32.const')) is not None)


def entity_readers(module, world):
    """Find sibling full and sparse readers sharing the guarded installer."""
    body = module.functions[world]
    if any(op.startswith('br_table ') and op.count(' ') >= 64 for op in body) and sparse_switch(body):
        return world, world
    candidates = {}
    for fn in set(calls(body)):
        if fn in module.functions and (installer := _installer(module.functions[fn])) is not None:
            candidates[fn] = installer
    pairs = [(sparse, full) for sparse, installer in candidates.items()
             if sparse_switch(module.functions[sparse])
             for full, other in candidates.items() if installer == other and full != sparse]
    return only(pairs) or (world, world)


def world_function(module):
    possible = [(fn, body) for fn, body in module.functions.items()
                if any(op.startswith('br_table ') and op.count(' ') >= 64 for op in body)
                and len(body) > 1000]
    sparse = only(fn for fn, body in possible if sparse_switch(body))
    if sparse is None or _installer(module.functions[sparse]) is None:
        return sparse
    return only(fn for fn, body in module.functions.items() if f'call {sparse}' in body
                and entity_readers(module, fn)[0] == sparse)


def section_match(body, pattern):
    """Yield matches where None represents a single arbitrary instruction."""
    head = pattern[0]
    for index, instruction in enumerate(body):
        if (head is None or instruction == head) and index + len(pattern) <= len(body):
            window = body[index:index+len(pattern)]
            if all(expected is None or expected == actual
                   for expected, actual in zip(pattern, window)):
                yield index, window


def function_refs(body):
    return Counter(calls(body))

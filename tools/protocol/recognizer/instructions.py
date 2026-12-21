"""Helpers for reading validated, unfolded WAT instructions."""

from collections import Counter
import re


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


def sparse_switch(body):
    """Find the accumulating sparse-tag switch and derive its integer case IDs."""
    for index, labels, ranges in switches(body):
        if len(labels) < 64:
            continue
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


def world_function(module):
    possible = [(fn, body) for fn, body in module.functions.items()
                if any(op.startswith('br_table ') and op.count(' ') >= 64 for op in body)
                and len(body) > 1000]
    return only(fn for fn, body in possible if sparse_switch(body))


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

"""Recover snapshot headers, field consumers and the minimal full entity layout."""

from collections import Counter, defaultdict
import math

from .commands import server_branch
from .consumers import byte_destination, consumer_roles
from .full import (
    _control, _guards, component_storage, full_sections, paired_reader_roles, presence_key,
    recognize_full, recording_layouts, reference_slot,
)
from .instructions import (
    accumulated_cases, calls, component_load, descriptor_bounds, entity_readers, if_ranges,
    immediate, memory_offset, narrow_varuint, only, section_match, sparse_switch, switches,
)
from .signatures import describe, match_roles


def _single_bit(value):
    return value is not None and 0 < value < 256 and not value & (value-1)


def _const(body, index):
    return immediate(body[index], 'i32.const')


def _component_switch(body):
    for index, labels, ranges in switches(body):
        if not 20 <= len(labels) <= 32:
            continue
        if index < 3 or body[index-1] != 'i32.sub' or not all(label in ranges for label in labels):
            continue
        if body[index-3] == 'i32.add':
            if fields := accumulated_cases(body, index, labels, ranges):
                return fields
            continue
        first = _const(body, index-2)
        old_layout = labels == list(range(1, len(labels))) + [0]
        new_layout = labels == list(range(len(labels)))
        explicit = [ranges[label] for label in labels[:-1]]
        if (first is None or not (old_layout or new_layout)
                or (old_layout and ranges[labels[-1]][1] != ranges[labels[0]][0])
                or (new_layout and max(end for _, end in explicit) != ranges[labels[-1]][0])):
            continue
        if old_layout:
            if first < 2:
                continue
            return {first - 1: ranges[labels[-1]],
                    **{i: ranges[label] for i, label in enumerate(labels[:-1], first)}}
        if first != 1:
            continue
        return {0: ranges[labels[-1]],
                **{i: ranges[label] for i, label in enumerate(labels[:-1], first)}}
    return {}


def _branch_code(body, ranges, dispatch=None):
    """Keep the payload separate from a per-case delta accumulator update."""
    if dispatch is None:
        dispatch = next((i for i, labels, targets in switches(body)
                         if len(labels) == len(ranges) + 1
                         and accumulated_cases(body, i, labels, targets) == ranges), None)
    save = None
    if dispatch is not None and body[dispatch-3] == 'i32.add':
        save = body[dispatch-4].replace('.get ', '.set ')
    branches = {}
    for identity, (left, right) in ranges.items():
        code = body[left:right]
        if save:
            updates = (f'i32.const {identity}', save)
            skip = {j for i, _ in section_match(code, updates) for j in (i, i+1)}
            code = tuple(op for i, op in enumerate(code) if i not in skip)
        branches[identity] = code
    return branches


def _bitmask(installer):
    choices = set()
    for _, row in section_match(installer[:36], ('local.get 2', None, None, None, None)):
        value = _const(row, 1)
        if row[2:] == ('i32.and', 'i32.eqz', 'if'):
            choices.add(value)
        elif row[1:4] == ('i32.const 127', 'i32.le_u', 'if'):
            # The flags parameter is a zero-extended byte.
            choices.add(128)
    return only(choices)


def _hoisted_full(body, arriving, readers):
    """A cached full test can precede entity lookup and the arriving flag."""
    if not readers or readers[0] == readers[1]:
        return
    guard = arriving + 7
    if body[guard-2:guard+1:2] != ('block', 'if') or not body[guard-1].startswith('local.get '):
        return
    cached = body[guard-1].replace('.get ', '.tee ')
    flags = body[arriving-6]
    pattern = (flags, None, 'i32.and', cached)
    for index, row in section_match(body[:arriving], pattern):
        bit = _const(row, 1)
        if not _single_bit(bit):
            continue
        writes = {local.replace('.get ', op) for local in (flags, body[guard-1])
                  for op in ('.set ', '.tee ')}
        if not writes.intersection(body[index+4:guard]):
            yield bit, guard, flags, True


def _indexed_header(body, readers):
    """Header first: a signed byte chooses fixed full handles or sparse index deltas."""
    if not readers or readers[0] == readers[1]:
        return
    sparse, full = readers
    prefix = ('i32.load8_s', None, None, 'i32.xor', None, None, 'i32.and', None,
              None, 'i32.const 255', 'i32.and', None, None, 'i32.const 0', 'i32.lt_s', None)
    for at, row in section_match(body, prefix):
        xor, end = _const(row, 2), _const(row, 5)
        if (xor is None or not xor & 128 or not _single_bit(end)
                or not row[7].startswith('br_if ') or not row[15].startswith('br_if ')
                or row[1] != row[12].replace('.get ', '.tee ')
                or row[4] != row[8].replace('.get ', '.tee ') or not row[11].startswith('local.set ')):
            continue
        flags = row[11].replace('.set ', '.get ')
        mark = (flags, None, 'i32.and', 'if', None, None, None, 'i32.const 1',
                'i32.or', None, 'end', 'block', None, 'i32.eqz', 'if')
        for offset, arm in section_match(body[at:], mark):
            member = memory_offset(arm[6], 'i32.load8_u')
            if (member is None or memory_offset(arm[9], 'i32.store8') != member
                    or arm[4] != arm[5] or not arm[12].startswith('local.get ')):
                continue
            # The cached boolean is assigned separately on the two handle paths.
            assignments = arm[12].replace('.get ', '.set ')
            code = body[at:at+offset]
            if (not all((f'i32.const {n}', assignments) in zip(code, code[1:]) for n in (0, 1))
                    or 'i32.const 32767' not in code or 'i32.const 28' not in code):
                continue
            tail = body[at+offset+len(arm):at+offset+len(arm)+30]
            for i, _ in section_match(tail, (flags, f'call {full}', 'br 1', 'end')):
                if i and tail[:i+1] == tail[i+4:2*i+5] and tail[2*i+5:2*i+6] == (f'call {sparse}',):
                    yield xor & 255, end, _const(arm, 1)


def _header(module, body, *, readers=None):
    indexed = only(_indexed_header(body, readers))
    if indexed:
        xor, end, arriving = indexed
        return _installer_header(module, module.functions[readers[1]], 0,
                                 len(module.functions[readers[1]]), xor, 128, arriving, end)
    arriving_signature = (None, 'i32.const 1', 'i32.or', None, 'end')
    for arriving_at, mark in section_match(body, arriving_signature):
        member = memory_offset(mark[0], 'i32.load8_u')
        if (arriving_at < 6 or member is None or memory_offset(mark[3], 'i32.store8') != member
                or body[arriving_at-1] != body[arriving_at-2]):
            continue
        following = body[arriving_at+5:arriving_at+22]
        fulls = [(_const(following, i), arriving_at+5+i+2, following[i-1], True)
                 for i in range(1, min(10, len(following)-2))
                 if following[i+1:i+3] == ('i32.and', 'if') and _single_bit(_const(following, i))]
        fulls.extend((128, arriving_at+5+i+6, following[i-1], row[5] == 'i32.lt_s')
                     for i, row in section_match(
                         following, ('i32.const 24', 'i32.shl', 'i32.const 24', 'i32.shr_s',
                                     'i32.const 0', None, 'if'))
                     if i > 0 and row[5] in ('i32.lt_s', 'i32.ge_s'))
        if not fulls:
            fulls.extend(_hoisted_full(body, arriving_at, readers))
        if len(fulls) != 1:
            continue
        full, guard, tested, positive = fulls[0]
        decoded = body[arriving_at+5:arriving_at+12]
        xor, raw = None, None
        for j, _ in section_match(decoded, (None, 'i32.xor', 'i32.const 255', 'i32.and')):
            if (value := _const(decoded, j)) is not None:
                xor, raw = value & 255, decoded[j-1] if j else None
        if xor is None:
            source_local = tested if decoded[0] == 'block' else decoded[0]
            local = source_local.replace('.get ', '.set ') if source_local.startswith('local.get ') else None
            assignments = {local, local.replace('.set ', '.tee ')
                           if local is not None else None}
            source = only((value & 255, body[j-1])
                          for j in range(max(1, arriving_at-950), arriving_at-1)
                          if body[j+1] == 'i32.xor' and body[j+2] in assignments
                          and (value := _const(body, j)) is not None)
            if source:
                xor, raw = source
        if xor is None:
            # Recent builds fold the wire XOR immediately before the arriving
            # mask and keep the transformed value in a tee before masking it.
            for _, row in section_match(
                    body[max(0, arriving_at-64):arriving_at],
                    (None, None, 'i32.xor', None, 'i32.const 255', 'i32.and', None)):
                value = _const(row, 1)
                if (value is not None and row[0].startswith('local.get ')
                        and row[3].startswith('local.tee ') and row[6] == tested.replace('.get ', '.set ')):
                    xor, raw = value & 255, row[0]
                    break
        if xor is None:
            continue
        # LLVM can test the raw sign bit and put the full reader in the else
        # arm when the wire XOR inverts it. Follow that arm before selecting
        # an installer; sparse records call the same installer too.
        if tested == raw:
            positive ^= bool(xor & full)
        arms = if_ranges(body, guard)
        if arms is None:
            continue
        full_start, full_end = arms[0 if positive else 1]
        if body[arriving_at-4] == 'if' and body[arriving_at-5] == 'i32.and':
            arriving = _const(body, arriving_at-6)
        elif body[arriving_at-4] == 'i32.and':
            arriving = _const(body, arriving_at-5)
        elif body[arriving_at-9:arriving_at-2] == ('i32.const 24', 'i32.shl', 'i32.const 24',
                                                  'i32.shr_s', 'i32.const 0', 'i32.ge_s', 'if'):
            arriving = 128  # xor below confirms the sign bit is inverted on the wire
        else:
            continue
        reader = body
        if readers is not None and readers[0] != readers[1]:
            sparse_fn, full_fn = readers
            # LLVM may branch past the second call instead of using `else`.
            (start, stop), (other, end) = arms
            first = body[start:stop]
            if other == end and first[-1:] == ('br 1',):
                first = first[:-1]
                other, end = stop+1, stop+1+len(first)
            second = body[other:end]
            expected = (f'call {full_fn}', f'call {sparse_fn}')
            if (len(first) < 4 or first[:-1] != second[:-1] or not second
                    or first[0] != body[arriving_at-1] or first[-2] != tested
                    or (first[-1], second[-1]) != (expected if positive else expected[::-1])):
                continue
            reader = module.functions[full_fn]
            full_start, full_end = 0, len(reader)
        result = _installer_header(module, reader, full_start, full_end, xor, full, arriving)
        if result[0]:
            return result
    return {}, None, None, None, {}


def _installer_header(module, reader, full_start, full_end, xor, full, arriving, end=None):
    for index in range(max(7, full_start), min(full_end, full_start+90)):
        function = immediate(reader[index], 'call')
        if function not in module.functions or reader[index-6:index-3] != ('i32.and', 'i32.eqz', 'if'):
            continue
        installer = module.functions[function]
        components = _component_switch(installer)
        if not components:
            continue
        skip = _const(reader, index-7)
        flags_local = reader[index-1]
        bitmask = _bitmask(installer)
        masks = {full, arriving, skip, bitmask}
        if not all(_single_bit(mask) for mask in masks) or len(masks) != 4 or end in masks:
            continue
        assignments = {flags_local.replace('.get ', f'.{operation} ') for operation in ('set', 'tee')}
        limit = next((i for i in range(index+1, full_end) if reader[i] in assignments), full_end)
        extended = only(value for i, op in enumerate(reader[index+1:limit], index+1)
                        if op == flags_local and reader[i+2:i+5] == ('i32.and', 'i32.eqz', 'br_if 0')
                        and _single_bit(value := _const(reader, i+1)) and value not in masks)
        if extended is None or extended == end:
            continue
        header = dict(xor_mask=xor, full=full, arriving=arriving, skip_component_list=skip,
                      component_bitmask=bitmask, extended=extended)
        if end is not None:
            header['index_delta_end'] = end
        return header, function, index, flags_local, components
    return {}, None, None, None, {}


def _angle(branch):
    return any(op.startswith('f64.const ') and
               math.isclose(float.fromhex(op.split()[1]), math.tau / 65535, rel_tol=1e-12)
               and branch[i+1] == 'f64.mul'
               for i, op in enumerate(branch[:-1])) and {'i32.load8_u', 'i32.or'} <= set(branch)


def _interpolated_axes(module, cache):
    """Follow cached coordinates through the interpolator to the returned vector."""
    for fn, body in module.functions.items():
        if ('(param i32 i32)' not in module.decls[fn] or '(result' in module.decls[fn]
                or not all(f'f64.load offset={slot}' in body for slot in cache)):
            continue
        targets = {}
        for _, row in section_match(body, ('local.get 1', None, None, 'local.get 1', None, None)):
            base = _const(row, 1)
            slot = memory_offset(row[4], 'f64.load')
            helper = module.functions.get(immediate(row[5], 'call'), ())
            if (slot in cache and base is not None and row[2] in ('i32.add', 'i32.sub')
                    and any(section_match(helper, ('local.get 0', 'local.get 1', 'f64.store offset=8')))):
                targets[(base if row[2] == 'i32.add' else -base) + 8] = cache[slot]
        if len(targets) != 2 or not (control := _control(body)):
            continue
        outputs = {}
        for start, end in control[0].items():
            if (body[start] != 'block (result f64)' or end+1 >= len(body)
                    or not body[end+1].startswith('local.set ')):
                continue
            field = only(targets[slot] for _, row in section_match(
                body[start+1:end], ('local.get 1', None, 'br 1'))
                if (slot := memory_offset(row[1], 'f64.load')) in targets)
            if field is None:
                continue
            local = body[end+1].replace('.set ', '.get ')
            for i, row in section_match(body[end+2:], ('local.get 0', local, None)):
                offset = memory_offset(row[2], 'f64.store')
                if offset not in (0, 8):
                    continue
                # A camera translation may add to the interpolated value.
                if all(body[j-1] == 'f64.add' and local in body[j-7:j]
                       for j in range(end+2, end+2+i) if body[j] in (
                           body[end+1], local.replace('.get ', '.tee '))):
                    outputs[offset] = field
        if len(set(outputs.values())) == 2:
            yield outputs[0], outputs[8]


def _transform_roles(module, branches):
    angle = only(identity for identity, branch in branches.items() if _angle(branch))
    if angle is None:
        return {}, {}
    getter = calls(branches[angle])[0]
    targets = {}
    for field, branch in branches.items():
        if not calls(branch) or calls(branch)[0] != getter:
            continue
        cache = only(memory_offset(branch[i+1], 'f64.store') for i, op in enumerate(branch[1:-1], 1)
                     if op == 'f64.promote_f32' and memory_offset(branch[i-1], 'f32.load') is not None
                     and memory_offset(branch[i+1], 'f64.store') is not None)
        if cache is not None:
            targets[field] = cache
    roles, slots = {'angle': angle}, {}
    if len(targets) != 2 or len(set(targets.values())) != 2:
        return roles, slots
    # Follow interpolated destinations to the native two-component return value.
    snaps = {}
    for fn, body in module.functions.items():
        if len(body) > 1500 or not all(f'f64.load offset={offset}' in body for offset in targets.values()):
            continue
        destinations = {}
        for field, target in targets.items():
            for index, window in section_match(body, ('local.get 0', f'f64.load offset={target}', None)):
                local = window[2].replace('local.set ', 'local.get ')
                if local == window[2]:
                    continue
                stores = set()
                for j in range(index+3, len(body)-1):
                    if body[j-1:j+1] == ('local.get 0', local):
                        offset = memory_offset(body[j+1], 'f64.store')
                        if offset is not None:
                            stores.add(offset)
                    if body[j] in (window[2], local.replace('.get ', '.tee ')):
                        break
                if len(stores) == 1:
                    destinations[field] = stores.pop()
        if len(set(destinations.values())) == 2:
            snaps[fn] = destinations
    witnesses = set()
    for fn, body in module.functions.items():
        if '(param i32 i32)' not in module.decls[fn] or '(result' in module.decls[fn] or len(body) > 3500:
            continue
        for snap in set(calls(body)) & snaps.keys():
            start = body.index(f'call {snap}')
            outputs = {}
            for field, offset in snaps[snap].items():
                for index, window in section_match(body[start+1:], ('local.get 1', f'f64.load offset={offset}', None)):
                    if not window[2].startswith('br '):
                        continue
                    landing = start+index+3
                    local = next((body[j+1].replace('.set ', '.get ')
                                  for j in range(landing+1, min(landing+90, len(body)-1))
                                  if body[j] == 'end' and body[j+1].startswith('local.set ')), None)
                    if local:
                        result = only(memory_offset(store[-1], 'f64.store')
                                      for _, store in section_match(body[landing:], ('local.get 0', local, None))
                                      if memory_offset(store[-1], 'f64.store') in (0, 8))
                        if result is not None:
                            outputs[result] = field
                    break
            if set(outputs) == {0, 8}:
                witnesses.add((outputs[0], outputs[8]))
    if not witnesses:
        witnesses.update(_interpolated_axes(module, {slot: key for key, slot in targets.items()}))
    if xy := only(witnesses):
        roles.update(position_x=xy[0], position_y=xy[1])
        slots = {'x': targets[xy[0]], 'y': targets[xy[1]]}
    return roles, slots


def _getter(body, installer_calls):
    for fn in calls(body[:14]):
        if fn in installer_calls:
            return fn
    return None


def component_getter(branch):
    if len(branch) >= 3 and branch[0] == 'local.get 0' and branch[2] == 'drop':
        return immediate(branch[1], 'call')
    return None


def component_signature(module, branch):
    return describe(module.functions.get(component_getter(branch), branch))


def _branch_presence(branch):
    """Join an inline component's guard to its installer case."""
    return only(key for i, op in enumerate(branch[:6]) if op.startswith('i32.load8_')
                and (key := presence_key(branch, i)))


def _transform_sources(module, transform, byte, bit):
    """Follow a guarded reference through the recursive transform update."""
    guards = [(f'i32.load8_u offset={byte}', f'i32.const {bit}', 'i32.and', 'i32.eqz')]
    if bit == 128:
        guards.append((f'i32.load8_s offset={byte}', 'i32.const 0', 'i32.ge_s'))
    link = (None, None, None, 'i32.eqz', 'br_if 0', 'drop', None, transform)
    for fn, body in module.functions.items():
        recurse = f'call {fn}'
        if transform not in body or recurse not in body:
            continue
        update = (None, None, 'i32.eqz', 'if', None, recurse)
        for at, row in section_match(body, link + update):
            entity, ref, linked, _, _, _, base, _ = row[:len(link)]
            cache, flag, _, _, arg, _ = row[len(link):]
            if (not entity.startswith('local.get ') or not linked.startswith('local.tee ')
                    or base != linked.replace('.tee ', '.get ') or not cache.startswith('local.tee ')
                    or arg != cache.replace('.tee ', '.get ') or memory_offset(flag, 'i32.load8_u') is None):
                continue
            # The absent-component arm exits with zero, before loading the
            # reference from the very entity whose presence bit was tested.
            absent = ('if', 'f64.const 0x0p+0', 'br 1', 'end', 'f64.const 0x0p+0')
            for guard in guards:
                start = at - len(absent) - len(guard)
                if (start > 0 and body[start:at] == guard + absent
                        and body[start-1] in (entity, entity.replace('.get ', '.tee '))):
                    yield memory_offset(ref, 'i32.load')


def _link_roles(module, branches, transform_getter):
    transform = component_load(module.functions.get(transform_getter, ()))
    if transform is None:
        return {}
    link_groups = defaultdict(dict)
    for field, branch in branches.items():
        if branch[:1] != ('block',) or not any(section_match(
                branch, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or'))):
            continue
        presence = _branch_presence(branch)
        if not presence:
            continue
        if (offset := reference_slot(branch)) is not None:
            link_groups[presence][field] = offset
    choices = set()
    for (byte, bit), fields in link_groups.items():
        if len(fields) != 2 or len(set(fields.values())) != 2:
            continue
        # Transform composition follows only the source link. The other
        # reference in the pair is independent of the transform.
        by_slot = {slot: field for field, slot in fields.items()}
        source = only(_transform_sources(module, transform, byte, bit))
        if source in by_slot:
            field = by_slot[source]
            choices.add((field, next(iter(fields.keys() - {field}))))
    pair = only(choices)
    return dict(zip(('attached_source', 'petal_owner'), pair)) if pair else {}


def _component_ids(component_matches, getters, named, field_getters, definitions):
    votes = defaultdict(set)
    for name, identity in named.items():
        role = definitions[name].get('component')
        getter = field_getters.get(identity)
        if role and getter is not None:
            votes[role].add(getters[getter])
    distinct = {role: key for role, keys in votes.items() if (key := only(keys)) is not None}
    counts = Counter(distinct.values())
    result = {role: key for role, key in distinct.items() if counts[key] == 1}
    result.update({role: key for role, key in component_matches.items()
                   if role not in votes and key not in distinct.values()})
    return result


def _descriptor_roles(module, branches, fields, field_getters):
    """Join descriptor wrappers to independently recognized semantic readers."""
    readers = defaultdict(set)
    for identity, branch in branches.items():
        if (len(branch) != 14 or field_getters[identity] is None
                or not branch[0].startswith('local.get ')
                or not branch[2].startswith('local.set ')
                or branch[5] != 'i32.add' or not branch[6].startswith('local.get ')
                or branch[8] != branch[2].replace('.set ', '.get ')
                or branch[9] != branch[3] or not branch[3].startswith('local.get ')
                or not branch[12].startswith('br ') or branch[13] != 'end'):
            continue
        stack = _const(branch, 4)
        reader = immediate(branch[7], 'call')
        if (stack is not None and reader in module.functions
                and branch[1] == f'call {field_getters[identity]}'
                and memory_offset(branch[10], 'i32.load16_u') == stack
                and memory_offset(branch[11], 'i32.store16') is not None):
            readers[reader].add(identity)
    candidates = {}
    equipment = fields.get('equipment')
    if equipment is not None:
        candidates['petal_descriptor'] = set(calls(branches[equipment])) & readers.keys()
    source = fields.get('death_source')
    if source is not None:
        helpers = set(calls(branches[source])) - {field_getters[source]}
        if len(helpers) == 1:
            helper = module.functions.get(next(iter(helpers)), ())
            candidates['mob_descriptor'] = set(calls(helper)) & readers.keys()
    chosen = {name: reader for name, options in candidates.items()
              if (reader := only(options)) is not None}
    counts = Counter(chosen.values())
    assigned = set(fields.values())
    return {name: identity for name, reader in chosen.items()
            if name not in fields and counts[reader] == 1
            and (identity := only(readers[reader])) is not None and identity not in assigned}


def _inline_roles(module, branches, field_getters, fields, tag):
    """Identify inlined readers by their wire operations and component peers."""
    groups = defaultdict(list)
    for field, getter in field_getters.items():
        if getter is not None:
            groups[getter].append(field)
    choices = defaultdict(set)
    descriptors = {}
    for getter, group in groups.items():
        members = set(group)
        player = {fields.get('flower_flags'), fields.get('gaze')} <= members
        view = {fields.get('camera_x'), fields.get('camera_y')} <= members
        slot = {fields.get('slot_health'), fields.get('slot_index')} <= members
        bytes_ = [key for key in group if byte_destination(branches[key]) is not None]
        for key in group:
            code = branches[key]
            if len(code) < 6:
                continue
            helpers = calls(code)[1:]
            helper = module.functions.get(helpers[0], ()) if len(helpers) == 1 else ()
            target = code[-3]
            tagged = tag is not None and any(section_match(
                code, (f'i32.const {tag}', 'i32.xor', None, 'i32.add')))
            reference = (code.count('i32.load8_u') == 4 and reference_slot(code) is not None
                         and any(section_match(code, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or'))))
            varint = not helpers and 'i32.const 127' in code and 'i32.const 7' in code and 'i32.shl' in code
            if view:
                if reference:
                    choices['view_follow'].add(key)
                if ('f32.load align=1' in code and 'i32.reinterpret_f32' in code
                        and target.startswith('f32.store') and not helpers):
                    choices['view_zoom'].add(key)
                if helper and descriptor_bounds(helper) and any(
                        len(labels) == 3 for _, labels, _ in switches(helper)):
                    choices['death_source'].add(key)
            elif slot and varint:
                if target.startswith('i32.store16 ') and 'i32.const 14' in code:
                    choices['slot_recharge'].add(key)
                if target.startswith('i32.store ') and 'i32.const 28' in code:
                    choices['slot_counter'].add(key)
            elif player and tagged:
                if 'i32.store16' in code and descriptor_bounds(code):
                    choices['equipment'].add(key)
                if helper and 'loop' in code and any(len(labels) >= 4 for _, labels, _ in switches(helper)):
                    choices['status_labels'].add(key)
            elif len(group) == 1:
                if reference:
                    choices['segment_leader'].add(key)
                stores = [memory_offset(op, 'i32.store8') for op in code if op.startswith('i32.store8')]
                if (not helpers and len(stores) == code.count('i32.load8_u') == 3
                        and max(stores)-min(stores) == 2 and len(set(stores)) == 3):
                    choices['portal_color'].add(key)
            elif len(group) == 2:
                if target.startswith('i32.store16 ') and (bounds := descriptor_bounds(code)):
                    descriptors[key] = bounds
                if (varint and target.startswith('i32.store8 ') and len(bytes_) == 1
                        and key not in bytes_ and narrow_varuint(code, target)):
                    choices['projectile_type'].add(key)
                    choices['projectile_flags'].add(bytes_[0])
            elif (len(group) == 3 and len(bytes_) == 1 and helper and descriptor_bounds(helper)
                  and 'i32.store16 align=1' in helper and 'i32.store8 offset=2' in helper
                  and 'i32.const 28' in code):
                other = only(members - {key, bytes_[0]})
                if other is not None and branches[other][-3].startswith('i32.store ') and (
                        'i32.const 28' in branches[other]):
                    choices['loot_descriptor'].add(key)
                    choices['loot_flags'].add(bytes_[0])
                    choices['loot_count'].add(other)
            if (helper and helper.count('i32.const 127') >= 4 and 'i32.const 28' in helper
                    and helper[-1:] == ('i32.store16',) and 'i32.store offset=4' in helper[-8:]
                    and any(op.startswith('i64.store') for op in code[:14])):
                choices['map_resource'].add(key)

    # The two packed descriptors share a shape. Their bounds must agree
    # with the independent equipment or death-source variant, respectively.
    for role, witness in (('petal', 'equipment'), ('mob', 'death_source')):
        key = only(choices[witness])
        if key is None:
            continue
        source = branches[key]
        if role == 'mob':
            source = module.functions[calls(source)[-1]]
        bounds = descriptor_bounds(source)
        field = only(key for key, pair in descriptors.items() if pair == bounds)
        if field is not None:
            choices[f'{role}_descriptor'].add(field)
            if role == 'petal':
                choices['petal_flags'].update(key for key in groups[field_getters[field]]
                                              if byte_destination(branches[key]) is not None)
    result = {name: field for name, values in choices.items() if (field := only(values)) is not None}
    counts = Counter(result.values())
    return {name: value for name, value in result.items() if counts[value] == 1}


def _field_type(name, definition, branch):
    if name == 'projectile_type':
        # The result is stored as u8. The preceding continuation/mask
        # machinery determines the wire width.
        return 'varuint' if (branch.count('i32.const 127') >= 2 or narrow_varuint(branch, 'i32.store8')) else 'B'
    return definition['type']


def _indexed_type(branch, tag):
    if tag is None or branch[-4:] != ('br 0', 'end', 'unreachable', 'end'):
        return None
    for index, _ in section_match(branch, (f'i32.const {tag}', 'i32.xor', None, 'i32.eqz')):
        tail = branch[index+4:]
        if len(tail) < 20 or not tail[0].startswith('br_if '):
            continue
        # The indexed string reader walks the source to its NUL, advances the
        # packet cursor, then copies the bytes into a 12-byte native string.
        string_scan = ('i32.load8_u', 'i32.eqz', 'br_if 1', None, 'i32.const 1',
                       'i32.add', None, None, None, None, 'i32.ne', 'br_if 0')
        string_store = ('i64.load offset=8', 'i64.store align=4', None, None,
                        'i32.load offset=16', 'i32.store offset=8')
        if (branch.count('loop') == 4 and tail.count('i32.store offset=8') == 3
                and any(section_match(tail[-10:-4], string_store))
                and any(section_match(tail, string_scan))):
            return 'indexed_string'
        if branch.count('loop') != 1:
            continue
        if tail[-5:-3] == ('i32.store8', 'br 0') and tail.count('i32.load8_u') == 1:
            return 'indexed_bytes'
        stride = ('i32.const 2', 'i32.shl', None, 'i32.add', 'i32.const 4', 'i32.sub')
        # Handles in reference nodes use a 12-byte native stride and update
        # backlinks after the same four-byte little-endian load.
        links = ('i32.const 12', 'i32.mul', None, 'i32.add', 'i32.const 12', 'i32.sub')
        if (any(section_match(tail[:22], links)) and tail.count('i32.load8_u') == 4
                and any(section_match(tail, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or')))):
            return 'indexed_u32'
        if not any(section_match(tail[:20], stride)) or tail[-5:-3] != ('i32.store', 'br 0'):
            continue
        if any(section_match(tail, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or'))):
            return 'indexed_u32'
        if any(section_match(tail, ('i32.const 28', 'i32.shl', None, 'i32.or'))):
            return 'indexed_varuint'
    return None


def _recording_type(module, code, tag):
    """Identify delta arrays by their element reads after the zero-delta branch."""
    targets = calls(code)
    helper = module.functions.get(targets[-1], ()) if targets else ()
    if ('loop' not in code and len(targets) == 2 and code.count('i32.load8_u') == 1
            and helper.count('i32.const 127') == 4
            and any((slot := memory_offset(row[0], 'i32.store16')) is not None
                    and memory_offset(row[3], 'i32.store8') == slot+2
                    for _, row in section_match(code, (None, None, 'i32.const 1', None)))
            and helper[-1:] == ('i32.store8 offset=1',)):
        return 'assembler_offer'
    if 'loop' not in code or code[-2:] != ('unreachable', 'end'):
        return None
    guard = (f'i32.const {tag}', 'i32.xor', None, 'i32.eqz', None)
    point = only(index for index, row in section_match(code, guard) if row[-1].startswith('br_if '))
    if point is None:
        return None
    tail = code[point+len(guard):]
    if ('i64.store' in tail and 'i64.shl' in tail and 'loop' in tail
            and 'i32.const 3' in tail[-16:]):
        return 'indexed_varuint64'
    if (targets and tail[-5:-4] == (f'call {targets[-1]}',) and 'i32.const 16' in tail[-10:]
            and 'i32.load8_u offset=12' in helper and 'i32.store8 offset=12' in helper
            and 'i32.shl' in helper and 'i64.store align=4' in helper):
        return 'indexed_optional_string'
    bounds = ('i32.const 1', 'i32.sub', None, 'i32.const 100', 'i32.ge_u', 'if')
    bounded = any(section_match(tail, bounds))
    if (tail.count('i32.load8_u') == 4 and
            any(section_match(tail, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or')))):
        return 'indexed_u32_100' if bounded else 'indexed_u32'
    if 'i32.store16' in tail and tail.count('i32.const 127') >= 2:
        return 'indexed_varuint100' if bounded else 'indexed_varuint'
    if 'i32.store8' in tail and tail.count('i32.load8_u') == 1:
        return 'indexed_u8_100' if bounded else 'indexed_bytes'
    if ('i64.store align=4' in tail and 'loop' in tail
            and any(section_match(tail, ('i32.load8_u', 'i32.eqz')))):
        return 'indexed_strings100' if bounded else 'indexed_string'


def _numeric_types(witnesses, branches, definitions, catalog, assigned, tag):
    by_signature = defaultdict(set)
    by_shape = defaultdict(set)
    # A short wrapper often only calls a helper. Its code alone cannot prove
    # whether it reads a string, a tagged union, or something else.
    for row in definitions.values():
        for example in row['examples']:
            by_signature[tuple(example['detail'])].add(row['type'])
    for kind, examples in catalog.items():
        for example in examples:
            by_signature[tuple(example['detail'])].add(kind)
            if kind in ('B', 'H', 'I', 'f', 'd', 'varuint'):
                by_shape[tuple(example['shape'])].add(kind)
    result = {}
    for field, witness in witnesses.items():
        if field in assigned:
            continue
        branch = branches[field]
        if byte_destination(branch) is not None:
            kind = 'B'
        elif (indexed := _indexed_type(branch, tag)) is not None:
            kind = indexed
        elif ('f32.load align=1' in branch and branch.count('f32.load align=1') == 1
              and any(op.startswith('f32.store') for op in branch[-4:]) and 'loop' not in branch
              and branch.count('i32.load offset=8') <= 2):
            kind = 'f'
        elif len(branch) >= 24:
            options = by_signature[witness['detail']] | by_shape[witness['shape']]
            if ((branch.count('i32.const 127') >= 3 or narrow_varuint(branch, branch[-3]))
                    and 'loop' not in branch
                    and not any(op.startswith('call ') for op in branch[6:])
                    and branch[-3].startswith(('i32.store8', 'i32.store16', 'i32.store '))
                    and 'i32.shl' in branch and 'i32.or' in branch):
                options = options | {'varuint'}
            kind = only(options)
        else:
            kind = None
        if kind is not None:
            result[str(field)] = kind
    return result


def _token_witness(module, branch, installer_calls):
    fn = _getter(branch, installer_calls)
    getter = module.functions.get(fn, ())
    # Allocation width and getter instruction count disambiguate short readers.
    # The binary frequently permutes entity pointer slots.
    if fn is not None:
        sizes = [_const(getter, i-1) for i, op in enumerate(getter[1:], 1)
                 if op.startswith('call ') and _const(getter, i-1) is not None
                 and 8192 <= _const(getter, i-1) <= 0x100000]
        return f'{len(getter)//8}:{Counter(sizes).most_common(1)[0][0] if sizes else 0}'
    return None


def _full_geometry(module, body, installation, branches, fields, slots, component_ids, build,
                   component_code, *, sections=None):
    required = {'radius', 'position_x', 'position_y', 'angle'}
    if installation is None or not required <= fields.keys() or set(slots) != {'x', 'y'}:
        return {}
    radius, transform = (component_ids.get(name) for name in ('radius', 'transform'))
    if radius is None or transform is None or radius == transform:
        return {}
    if sections is None:
        sections = full_sections(module, body, installation, component_code)
    if not sections:
        return {}
    full, _, _, _, ranges = sections
    geometry_ranges = [(identity, left, right) for identity, left, right in ranges
                       if identity in (radius, transform)]
    bounds = {identity: (left, right) for identity, left, right in geometry_ranges}
    if len(geometry_ranges) != 2 or set(bounds) != {radius, transform}:
        return {}
    wire_order = {}
    left, right = bounds[transform]
    code = full[left:right]
    for name, offset in slots.items():
        raw = only(memory_offset(code[i-2], 'f32.load')
                   for i, op in enumerate(code) if i >= 4
                   and memory_offset(op, 'f64.store') == offset
                   and code[i-1] == 'f64.promote_f32' and code[i-4] == code[i-3]
                   and code[i-4].startswith('local.get '))
        wire_order[name] = only(left+i for i, op in enumerate(code)
                                if raw is not None and memory_offset(op, 'f32.store') == raw)
    wire_order['angle'] = only(left+i for i, op in enumerate(code) if op.startswith('f64.const ')
                              and math.isclose(float.fromhex(op.split()[1]),
                                               math.tau/65535, rel_tol=1e-12))
    wire_order['parent'] = only(left+i for i, _ in section_match(
        code, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or')))
    left, right = bounds[radius]
    code = full[left:right]
    radius_branch = branches[fields['radius']]
    raw_radius = only(memory_offset(op, 'f32.store') for op in radius_branch[-5:]
                      if memory_offset(op, 'f32.store') is not None)
    wire_order['radius'] = only(left+i for i, op in enumerate(code)
                                if raw_radius is not None and memory_offset(op, 'f32.store') == raw_radius)
    wire_order['radius_flags'] = only(
        left+i for i, op in enumerate(code) if i >= 4 and op.startswith('i32.store8 offset=')
        and code[i-4:i] == ('i32.load8_u', 'else', 'i32.const 0', 'end'))
    if any(index is None for index in wire_order.values()):
        return {}
    types = dict(radius='f', radius_flags='B', parent='I', x='f', y='f', angle='H')
    components = sorted((radius, transform))
    mask = sum(1 << (value-1) for value in components)
    return dict(components=components, componentMask=mask, layout=build[:8] if build else None,
                acceptedMasks=[mask],
                members=[dict(name=name, type=types[name]) for name in sorted(wire_order, key=wire_order.get)])


def _damage_marker(module, component_code, dispatcher, combat_number):
    """Follow the guarded damage accumulator through its per-second calculation."""
    if dispatcher is None or combat_number is None:
        return None
    branch = server_branch(module.functions[dispatcher], combat_number)
    if branch[-1:] == ('end',):
        branch = branch[:-1]  # Closing block of the enclosing switch.
    storage = component_storage(module, component_code)
    entities = {row[0] for _, row in section_match(branch, (None, None, None, 'i32.and', 'i32.eqz'))
                if row[0].startswith('local.get ')
                and (memory_offset(row[1], 'i32.load8_u'), _const(row, 2)) in storage}
    matches = set()
    add = (None, None, None, None, None, 'f64.promote_f32', 'f64.add', None)
    for entity in entities:
        for identity, left, right in _guards(branch, entity, storage):
            code = branch[left:right]
            for at, row in section_match(code, add):
                total = memory_offset(row[2], 'f64.load')
                if (total is None or row[0] != row[1] or not row[0].startswith('local.get ')
                        or memory_offset(row[4], 'f32.load') is None
                        or memory_offset(row[7], 'f64.store') != total):
                    continue
                rate = (row[0], row[2], None, None, None, row[0], None, 'f64.sub', None,
                        'f64.const 0x1.f4p+9', 'f64.le', 'i32.eqz', 'if', None, None,
                        'f64.const 0x1.f4p+9', 'f64.div', 'f64.div')
                for _, calc in section_match(code[at+len(add):], rate):
                    if (calc[2].startswith('local.set ') and calc[8].startswith('local.tee ')
                            and calc[13] == calc[2].replace('.set ', '.get ')
                            and calc[14] == calc[8].replace('.tee ', '.get ')):
                        matches.add(identity)
    return only(matches)


def _tag_mask(delta, dispatch):
    if delta[dispatch-3] == 'i32.add':
        return _const(delta, dispatch-6)
    return only(_const(window, 0) for _, window in section_match(
        delta[max(0, dispatch-240):dispatch], (None, 'i32.xor', None, 'i32.eqz'))
        if _const(window, 0) is not None and window[2].startswith('local.tee '))


def entity_framing(module, world):
    """Recover only the header and tag grammar for older recording formats."""
    readers = entity_readers(module, world)
    delta = module.functions[readers[0]]
    switch = sparse_switch(delta)
    if not switch:
        return {}
    header = _header(module, module.functions[world], readers=readers)[0]
    tag = _tag_mask(delta, switch[0])
    if not header or tag is None:
        return {}
    return dict(entityHeader=header, tags=dict(xor_mask=tag, end=tag))


def recognize_entities(module, world, catalog, build, rotation=0, ready_opcode=None, *,
                       dispatcher=None, combat_number=None, proposals=None):
    if world is None:
        return {}, {}
    sparse, full = entity_readers(module, world)
    body = module.functions[full]
    delta = module.functions[sparse]
    switch = sparse_switch(delta)
    if not switch:
        return {}, {'worldReader': world}
    dispatch, ranges = switch
    header, installer, installation, _, components = _header(module, module.functions[world], readers=(sparse, full))
    if not header:
        return {}, {'worldReader': world}
    installer_body = module.functions[installer]
    component_code = _branch_code(installer_body, components)
    getters = {getter: key for key, branch in component_code.items()
               if (getter := component_getter(branch)) is not None}
    branches = _branch_code(delta, ranges, dispatch)
    field_getters = {key: _getter(branch, getters) for key, branch in branches.items()}
    tag = _tag_mask(delta, dispatch)
    definitions = catalog['entities']
    fields, slots = _transform_roles(module, branches)
    direct_roles = {
        'camera_x', 'camera_y', 'health', 'shield', 'health_flags', 'name', 'name_metadata',
        'slot_index', 'slot_health', 'unix_seconds', 'monotonic_milliseconds',
        'attached_source', 'petal_owner',
        'mana', 'orbit_speed',
    }
    fields.update(consumer_roles(module, world, branches, field_getters, tag, ready_opcode))
    fields.update(_link_roles(module, branches, field_getters.get(fields.get('angle'))))
    inferred = _inline_roles(module, branches, field_getters, fields, tag)
    labels = inferred.pop('status_labels', None)
    fields.update((name, value) for name, value in inferred.items()
                  if name in definitions and name not in fields and value not in fields.values())
    if 'camera_x' in fields and 'camera_y' in fields:
        # The radius reader uses the same interpolation template as each axis.
        # Its different component and its use as one scalar distinguish it.
        radius = only(key for key, branch in branches.items() if key not in fields.values()
                      and field_getters[key] in getters and
                      branch[:1] == ('block (result f32)',) and 'f32.load align=1' in branch
                      and 'f64.store offset=24' in branch)
        if radius is not None:
            fields['radius'] = radius
    component_matches = match_roles(
        {name: examples for name, examples in catalog['components'].items() if name != 'attachment'},
        {key: component_signature(module, branch) for key, branch in component_code.items()},
        cutoff=0.90, margin=0.015)
    component_ids = _component_ids(component_matches, getters, fields, field_getters, definitions)
    witnesses = {key: describe(branch, _token_witness(module, branch, getters))
                 for key, branch in branches.items()}

    def eligible(name, identity):
        role = definitions[name].get('component')
        owner = component_ids.get(role)
        getter = field_getters[identity]
        return owner is None or getter is None or getters[getter] == owner

    choices = match_roles({name: row['examples'] for name, row in definitions.items()
                           if name not in fields and name not in direct_roles},
                          {key: row for key, row in witnesses.items() if key not in fields.values()},
                          cutoff=0.88, margin=0.018, eligible=eligible)
    fields.update(choices)
    # Pool allocation widths and getter lengths change independently of wire
    # semantics. Long readers can establish an owner, then constrain short
    # readers to the same component without those historical size witnesses.
    while True:
        fields.update(_descriptor_roles(module, branches, fields, field_getters))
        component_ids = _component_ids(component_matches, getters, fields, field_getters, definitions)

        def contextual(name, identity):
            owner = component_ids.get(definitions[name].get('component'))
            getter = field_getters[identity]
            # An unnamed owner cannot borrow another component's established
            # fields, including as a reciprocal competitor for that role.
            if owner is None and getter is not None and getters[getter] in component_ids.values():
                return False
            return (eligible(name, identity)
                    and not (owner in getters.values() and getter is None)
                    and (owner is not None or len(branches[identity]) >= 64))

        choices = match_roles(
            {name: row['examples'] for name, row in definitions.items()
             if name not in fields and name not in direct_roles},
            {key: row for key, row in witnesses.items() if key not in fields.values()},
            cutoff=0.94, margin=0.035, eligible=contextual, use_witness=False)
        if not choices:
            break
        fields.update(choices)
    sections = full_sections(module, body, installation, component_code)
    paired = paired_reader_roles(sections, branches, fields, getters, field_getters,
                                 component_ids, header['extended'])
    fields.update((name, field) for name, field in paired.items() if name in definitions)
    component_ids = _component_ids(component_matches, getters, fields, field_getters, definitions)
    if 'marker' in catalog['components'] and 'marker' not in component_ids:
        marker = _damage_marker(module, component_code, dispatcher, combat_number)
        if marker is not None and marker not in component_ids.values():
            component_ids['marker'] = marker
    # Labels can move to the player while effect_flags stays on effects.
    # Match the optional variant reader after voting so it cannot move the owner.
    if ('status_labels' in definitions and 'status_labels' not in fields and labels is not None
            and labels not in fields.values() and 'player' in component_ids
            and getters.get(field_getters[labels]) == component_ids['player']):
        fields['status_labels'] = labels
    if 'status_labels' in definitions and 'status_labels' not in fields and 'player' in component_ids:
        candidates = {}
        for key, branch in branches.items():
            if key in fields.values() or getters.get(field_getters[key]) != component_ids['player']:
                continue
            targets = calls(branch)
            if len(targets) == 2 and any(len(labels) == 5 for _, labels, _ in
                                         switches(module.functions.get(targets[1], ()))):
                candidates[key] = witnesses[key]
        fields.update(match_roles({'status_labels': definitions['status_labels']['examples']},
                                  candidates, cutoff=0.94, margin=0.035, use_witness=False))
    named = {name: {'id': identity, 'type': _field_type(name, definitions[name], branches[identity])}
             for name, identity in fields.items()}
    inline_votes = defaultdict(set)
    for name, identity in fields.items():
        role = definitions[name].get('component')
        if not role or field_getters[identity] is not None:
            continue
        presence = _branch_presence(branches[identity])
        if presence:
            inline_votes[role].update(key for key, branch in component_code.items()
                                      if _branch_presence(branch) == presence)
    for role, identities in inline_votes.items():
        if (identity := only(identities)) is not None and identity not in component_ids.values():
            component_ids.setdefault(role, identity)
    if 'attached_source' in fields and 'petal_owner' in fields:
        presence = _branch_presence(branches[fields['attached_source']])
        # This guard is shared by both sparse fields and the reference-pair
        # installer path. A separately installed attachment collection can
        # have a different ID even though its audited name is similar.
        if (key := only(key for key, branch in component_code.items()
                        if presence and _branch_presence(branch) == presence)) is not None:
            component_ids.setdefault('attachment', key)
    assigned = {row['id'] for row in named.values()}
    unnamed = _numeric_types(witnesses, branches, definitions, catalog['numericFields'], assigned, tag)
    field_types = {row['id']: row['type'] for row in named.values()}
    field_types.update((int(identity), kind) for identity, kind in unnamed.items())
    geometry = _full_geometry(module, body, installation, branches, fields, slots, component_ids, build,
                              component_code, sections=sections)
    full_readers = recognize_full(module, body, installation, component_code, component_ids,
                                  branches, fields, geometry, rotation, header['extended'], field_types,
                                  sections=sections)
    result = dict(entityHeader=header, entityFields=named, unnamedFieldTypes=unnamed,
                  entityComponents=component_ids, fullGeometry=geometry)
    if full_readers:
        result['fullComponentReaders'] = full_readers
    if proposals is not None:
        proposals['sparse'] = {str(key): kind for key, code in branches.items()
                               if key not in field_types and (kind := _recording_type(module, code, tag))}
        proposals['full'] = recording_layouts(module, sections, full_readers, component_ids, branches, fields)
    if tag is not None:
        result['tags'] = {'xor_mask': tag, 'end': tag}
    evidence = {'worldReader': world, 'componentInstaller': installer,
                'sparseDispatchInstruction': dispatch, 'sparseBranches': len(ranges)}
    if sparse != world:
        evidence.update(sparseReader=sparse, fullReader=full)
    return result, evidence

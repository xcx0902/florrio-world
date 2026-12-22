"""Trace same-width sparse values to their native consumers."""

from collections import defaultdict

from .commands import client_write_sites, ready_flag_slot
from .full import _control
from .instructions import calls, component_load, immediate, memory_offset, only, section_match, switches

NORMALIZE_BYTE = ('f64.convert_i32_u', 'f64.const 0x1.fep+7', 'f64.div', 'f32.demote_f64')
BYTE_SCALES = (NORMALIZE_BYTE, ('f32.convert_i32_u', 'f32.const 0x1.fep+7', 'f32.div'))


def _store(branch, operation):
    if len(branch) >= 3 and branch[-2].startswith('br ') and branch[-1] == 'end':
        return memory_offset(branch[-3], operation)
    return None


def byte_destination(branch):
    if branch[-7:-3] == ('i32.load8_u', 'else', 'i32.const 0', 'end'):
        return _store(branch, 'i32.store8')
    return None


def _from_slot(slots, offset):
    return only(field for field, destination in slots.items() if destination == offset)


def _string_destination(branch):
    # libc++ copies the pointer/capacity pair, then the size/short-string tag.
    offset = _store(branch, 'i32.store')
    if offset is not None and offset >= 8 and any(
            memory_offset(op, 'i64.store') == offset - 8 for op in branch[-12:]):
        if f'i32.load8_s offset={offset + 3}' in branch[-24:]:
            return offset - 8
    offset = _store(branch, 'i64.store')
    if (offset is not None and f'i32.store offset={offset+8}' in branch[-12:]
            and f'i32.load8_s offset={offset+11}' in branch[-28:]):
        return offset
    return None


def _display_slots(body):
    slots = {}
    for index, window in section_match(body, ('local.get 0', None, None, None, 'i32.add',
                                              None, 'select', None)):
        output = memory_offset(window[-1], 'i32.store')
        offset = immediate(window[3], 'i32.const')
        if (output is not None and offset is not None
                and body[index-1:index] == (f'i32.store offset={output+4}',)
                and any(f'i32.load8_{sign} offset={offset+11}' in body[max(0, index-20):index]
                        for sign in ('u', 's'))):
            slots[output] = offset
    return only((slot, slots[out+12]) for out, slot in slots.items() if out+12 in slots)


def _appearance_roles(branches, by_getter, appearance):
    if appearance is None:
        return {}
    hud, (display, metadata) = appearance
    name_pairs = set()
    for fields in by_getter.values():
        slots = {field: _string_destination(branches[field]) for field in fields}
        left, right = (_from_slot(slots, offset) for offset in (display, metadata))
        if left is not None and right is not None and left != right:
            name_pairs.add((left, right))
    result = {}
    if pair := only(name_pairs):
        result.update(zip(('name', 'name_metadata'), pair))
    # The first two appearance values are normalized health and shield. Resolve
    # both through the same native component rather than their storage order.
    health_pairs = set()
    for scale in BYTE_SCALES:
        load = ('local.get 0', None, None, *scale)
        for _, window in section_match(hud, (*load, 'f32.store', *load, 'f32.store offset=4')):
            if window[1] == window[len(load)+2]:
                health_pairs.add((memory_offset(window[2], 'i32.load8_u'),
                                  memory_offset(window[len(load)+3], 'i32.load8_u')))
    if pair := only(health_pairs):
        choices = set()
        for fields in by_getter.values():
            slots = {field: offset for field in fields
                     if (offset := byte_destination(branches[field])) is not None}
            if len(slots) != 3 or len(fields) != 3:
                continue
            health, shield = (_from_slot(slots, offset) for offset in pair)
            if health is not None and shield is not None and health != shield:
                choices.add((health, shield, next(iter(slots.keys() - {health, shield}))))
        if match := only(choices):
            result.update(zip(('health', 'shield', 'health_flags'), match))
    return result


def _camera_roles(by_getter, branches, functions):
    candidates = {}
    for getter, ids in by_getter.items():
        fields = {field: _store(branches[field], 'f32.store') for field in ids
                  if branches[field][:1] == ('block (result f32)',)
                  and 'f32.load align=1' in branches[field]}
        if len(fields) == 2 and None not in fields.values():
            candidates[getter] = fields
    found = set()
    for body in functions:
        if 'f32.store offset=4' not in body or 'f32.store offset=8' not in body:
            continue
        for fields in candidates.values():
            for x, y in (tuple(fields), tuple(reversed(fields))):
                a, b = fields[x], fields[y]
                pattern = (None, None, f'f32.load offset={a}', f'f32.store offset={a+4}',
                           None, None, f'f32.load offset={b}', f'f32.store offset={b+4}')
                if f'f32.load offset={a}' not in body or f'f32.load offset={b}' not in body:
                    continue
                if any(row[0] == row[1] == row[4] == row[5] and row[0].startswith('local.get ')
                       for _, row in section_match(body, pattern)):
                    # Native view reset seeds the camera X then Y interpolators.
                    found.add((x, y))
    pair = only(found)
    return dict(zip(('camera_x', 'camera_y'), pair)) if pair else {}


def _slot_roles(fields, functions):
    choices = set()
    for body in functions:
        if not any(scale[1] in body for scale in BYTE_SCALES):
            continue
        for index, row in section_match(body, (None, None, 'i32.eq', 'br_if 1')):
            if not row[0].startswith('local.tee '):
                continue
            slot = _from_slot(fields, memory_offset(row[1], 'i32.load8_u'))
            if slot is None:
                continue
            local = row[0].replace('.tee ', '.get ')
            for scale in BYTE_SCALES:
                for _, amount in section_match(body[index+4:index+42], (local, None, *scale)):
                    health = _from_slot(fields, memory_offset(amount[1], 'i32.load8_u'))
                    if health is not None and slot != health:
                        choices.add((slot, health))
    pair = only(choices)
    return dict(zip(('slot_index', 'slot_health'), pair)) if pair else {}


def _player_roles(fields, byte_fields, branches, functions):
    flag_fields = {field: _store(branches[field], 'i32.store') for field in fields
                   if 'i32.const 127' in branches[field]}
    choices = set()
    for body in functions:
        if 'f64.const 0x1.921fb54442d18p+2' not in body:
            continue
        for at, row in section_match(body, ('local.get 0', 'local.get 1', None, 'f64.convert_i32_u',
                                           'f64.const 0x1.921fb54442d18p+2', 'f64.mul',
                                           'f64.const 0x1.fep+7', 'f64.div',
                                           'f32.demote_f64', 'f32.store offset=20')):
            gaze = _from_slot(byte_fields, memory_offset(row[2], 'i32.load8_u'))
            if gaze is None:
                continue
            start = next((i+1 for i, op in enumerate(body[:at]) if op == 'global.set 0'), 0)
            flags = only(field for _, load in section_match(body[start:start+16], ('local.get 1', None))
                         if (offset := memory_offset(load[1], 'i32.load')) is not None
                         and (field := _from_slot(flag_fields, offset)) is not None)
            if flags is not None:
                choices.add((gaze, flags))
    pair = only(choices)
    return dict(zip(('gaze', 'flower_flags'), pair)) if pair else {}


def _local_value(body, index, predecessors, source):
    """Require every reaching definition to have the same accepted source."""
    if not body[index].startswith('local.get '):
        return False
    todo, visited, found = [(index, body[index])], set(), False
    while todo:
        point, local = todo.pop()
        if (point, local) in visited:
            continue
        visited.add((point, local))
        if not predecessors[point]:
            return False
        writes = {local.replace('.get ', '.set '), local.replace('.get ', '.tee ')}
        for previous in predecessors[point]:
            if body[previous] not in writes:
                todo.append((previous, local))
            elif previous and source(previous):
                found = True
            elif previous and body[previous-1].startswith('local.get '):
                todo.append((previous-1, body[previous-1]))
            else:
                return False
    return found


def _component_pointer(body, index, native, getter, predecessors):
    return _local_value(body, index, predecessors,
                        lambda at: body[at-1] in (native, f'call {getter}'))


def _mana_role(body, byte_fields, native, getter):
    if body is None or (control := _control(body)) is None:
        return None
    found = set()
    # The health/name appearance builder normalizes a player byte into the
    # extra resource bar. Its native and temporary destinations can both move.
    for scale in BYTE_SCALES:
        for at, row in section_match(body, (None, None, None, *scale, None)):
            field = _from_slot(byte_fields, memory_offset(row[2], 'i32.load8_u'))
            if (field is not None and row[0].startswith('local.get ')
                    and memory_offset(row[-1], 'f32.store') is not None
                    and _component_pointer(body, at+1, native, getter, control[3])):
                found.add(field)
    return only(found)


def _orbit_dial(body, start, address, initial, control):
    angles = ('0x0p+0', '0x1.41b2f769cf0ep+0', '0x1.41b2f769cf0ep+1',
              '0x1.e28c731eb695p+1', '0x1.41b2f769cf0ep+2')
    dial = body[start:start+350]

    def phase(at):
        return _local_value(body, at, control[3], lambda point: point == initial or
                            point >= 2 and body[point-2:point] == (address, 'f64.load'))

    if all(any(phase(start+at) for at, _ in section_match(
            dial, (None, f'f64.const {angle}', 'f64.add', 'f32.demote_f64'))) for angle in angles):
        return True
    # Older compilers retain the five-dot loop instead of unrolling its angles.
    for at, row in section_match(dial, (None, 'f64.convert_i32_u',
                                       'f64.const 0x1.41b2f769cf0ep+0', 'f64.mul')):
        tail = dial[at+4:at+8]
        if (not row[0].startswith('local.get ') or not (
                tail == (address, 'f64.load', 'f64.add', 'f32.demote_f64')
                or (at and tail[:2] == ('f64.add', 'f32.demote_f64') and phase(start+at-1)))):
            continue
        loop = max((begin for begin, end in control[0].items()
                    if body[begin] == 'loop' and begin < start+at < end), default=-1)
        if loop < 2:
            continue
        counter = row[0]
        end = control[0][loop]
        if (body[loop-2:loop] == ('i32.const 0', counter.replace('.get ', '.set '))
                and body[end-7:end] == (counter, 'i32.const 1', 'i32.add',
                                        counter.replace('.get ', '.tee '),
                                        'i32.const 5', 'i32.ne', 'br_if 0')
                and not any(op in (counter.replace('.get ', '.set '), counter.replace('.get ', '.tee '))
                            for op in body[loop+1:end-7])):
            return True
    return False


def _orbit_role(functions, float_fields, native, getter):
    found = set()
    integration = ('f64.const 0x1.f4p+9', 'f64.div', 'f64.mul', None, 'f64.load', 'f64.add')
    for body in functions:
        if 'f64.const 0x1.41b2f769cf0ep+0' not in body:
            continue
        control = None
        for moment, tail in section_match(body, integration):
            at = moment - 4 - (body[moment-1] == 'f64.promote_f32')
            row = body[at:at+4] + tail
            if (at < 10 or row[2] != 'f64.promote_f32'
                    or row[0] != row[7] or not row[0].startswith('i32.const ')
                    or not row[1].startswith('local.get ') or not row[3].startswith('local.get ')):
                continue
            end = moment + len(tail)
            if end >= len(body):
                continue
            initial = end if body[end].startswith('local.tee ') else None
            end += initial is not None
            if end >= len(body) or body[end] != 'f64.store':
                continue
            smooth = body[at-4]
            if (body[at-3] != 'f32.demote_f64'
                    or body[at-2] != row[1].replace('.get ', '.tee ')
                    or body[at-1] != 'f32.store' or not smooth.startswith('local.get ')
                    or body[at-7] != smooth.replace('.get ', '.set ')
                    or not body[at-8].startswith('call ')):
                continue
            if control is None:
                control = _control(body)
            if control is None or not _orbit_dial(body, end+1, row[0], initial, control):
                continue
            raw = body[at-9]
            for promote in range(max(3, at-80), at-10):
                if body[promote] != 'f64.promote_f32':
                    continue
                start = promote - 2 - body[promote-1].startswith('local.tee ')
                field = _from_slot(float_fields, memory_offset(body[start+1], 'f32.load'))
                writes = (raw.replace('.get ', '.tee '), raw.replace('.get ', '.set '))
                if (field is None or not raw.startswith('local.get ')
                        or body[promote+1] not in writes
                        or any(op in writes for op in body[promote+2:at-9])):
                    continue
                if _component_pointer(body, start, native, getter, control[3]):
                    found.add(field)
                elif (slot := memory_offset(body[start], 'i32.load')) is not None and start:
                    # The renderer may cache the player pointer on its own
                    # object. Require one producer and a stable receiver.
                    base = body[start-1]
                    writes = [i for i, op in enumerate(body) if memory_offset(op, 'i32.store') == slot]
                    if (len(writes) == 1 and 3 <= writes[0] < start and base.startswith('local.get ')
                            and body[writes[0]-3] == base and body[writes[0]-1] == native
                            and all(base.replace('.get ', write) not in body[writes[0]:start]
                                    for write in ('.set ', '.tee '))):
                        found.add(field)
    return only(found)


def _player_resource_roles(module, branches, fields, getter, appearance, functions):
    native = component_load(module.functions.get(getter, ()))
    if native is None:
        return {}
    byte_fields = {field: offset for field in fields
                   if (offset := byte_destination(branches[field])) is not None}
    float_fields = {field: offset for field in fields
                    if 'f32.load align=1' in branches[field]
                    and ('f32.const inf' in branches[field] or 'i32.reinterpret_f32' in branches[field])
                    and (offset := _store(branches[field], 'f32.store')) is not None}
    result = {}
    if (field := _mana_role(appearance[0] if appearance else None, byte_fields, native, getter)) is not None:
        result['mana'] = field
    if (field := _orbit_role(functions, float_fields, native, getter)) is not None:
        result['orbit_speed'] = field
    return result


def _style_roles(getter, byte_fields, functions):
    if len(byte_fields) != 2 or len(set(byte_fields.values())) != 2:
        return {}
    native = component_load(getter)
    if native is None:
        return {}
    layer = set()
    for body in functions:
        if native not in body:
            continue
        # A direct layer comparison can follow a separate visibility test.
        for at, row in section_match(body, (native, None)):
            if not row[1].startswith('local.tee '):
                continue
            local = row[1].replace('.tee ', '.get ')
            for i, op in enumerate(body[at+2:at+34], at+2):
                if op in (row[1], local.replace('.get ', '.set ')):
                    break
                if (op == local and body[i+3:i+4] == ('i32.eq',)
                        and immediate(body[i+2], 'i32.const') is not None
                        and (field := _from_slot(byte_fields, memory_offset(body[i+1], 'i32.load8_u')))
                        is not None):
                    layer.add(field)
        pattern = (None, 'end', 'i32.const 255', 'i32.and', None, 'i32.eq')
        for index, row in section_match(body, pattern):
            field = _from_slot(byte_fields, memory_offset(row[0], 'i32.load8_u'))
            if field is None:
                continue
            local = body[index-1]
            if local.startswith('local.get ') and any(
                    any(op == local.replace('.get ', f'.{store} ') for store in ('set', 'tee'))
                    for _, (_, op) in section_match(body[max(0, index-24):index-1], (native, None))):
                layer.add(field)
    if (match := only(layer)) is not None:
        return {'render_layer': match, 'render_flags': next(iter(byte_fields.keys() - {match}))}
    return {}


def _clock_destination(branch):
    width = _store(branch, 'f64.store')
    if (width is None or 'f64.load align=1' not in branch
            or branch[1] != 'i32.load' or branch[3] != 'block'):
        return None
    load = memory_offset(branch[10], 'i32.load')
    if (load is None or branch[8] != 'if'
            or not branch[5].startswith(('i32.load8_u offset=', 'i32.load8_s offset='))):
        return None
    displacement = immediate(branch[11], 'i32.const')
    if displacement is not None:
        if branch[12] not in ('i32.add', 'i32.sub'):
            return None
        width += displacement if branch[12] == 'i32.add' else -displacement
    return (load, branch[5], branch[6]), width


def clock_roles(branches, functions):
    groups = defaultdict(dict)
    for field, branch in branches.items():
        if len(branch) >= 15 and (location := _clock_destination(branch)):
            group, slot = location
            groups[group][field] = slot
    found = set()
    for (owner, _, _), fields in groups.items():
        if len(fields) != 2:
            continue
        for body in functions:
            if 'f64.const -0x1.518p+15' not in body:
                continue
            for i, row in section_match(body, (None, None, None, None, None)):
                if memory_offset(row[0], 'i32.load') not in (owner, owner+8):
                    continue
                offset = memory_offset(row[1], 'f64.load')
                cursor = 2
                if offset is None and (base := immediate(row[1], 'i32.const')) is not None:
                    offset = memory_offset(row[3], 'f64.load')
                    cursor = 4
                    if offset is not None and row[2] in ('i32.add', 'i32.sub'):
                        offset += base if row[2] == 'i32.add' else -base
                unix = _from_slot(fields, offset)
                if unix is None or not row[cursor].startswith('local.set '):
                    continue
                # Match the same local used in a 43,200-second availability cycle.
                pattern = (row[cursor].replace('.set ', '.get '), None, 'f64.load', 'f64.sub',
                           'f64.const -0x1.518p+15', 'f64.div')
                if any(section_match(body[i+cursor+1:i+67], pattern)):
                    found.add((unix, next(iter(fields.keys() - {unix}))))
    pair = only(found)
    return dict(zip(('unix_seconds', 'monotonic_milliseconds'), pair)) if pair else {}


def _view_variant(module, branches, field_getters, getter):
    candidates = []
    for field, branch in branches.items():
        if field_getters[field] != getter or len(branch) > 20:
            continue
        helpers = calls(branch)
        if len(helpers) != 2 or helpers[0] != getter:
            continue
        code = module.functions.get(helpers[1], ())
        if ('i32.load8_u' in code and 'i32.const 127' in code
                and any(labels == [0, 1, 2] for _, labels, _ in switches(code))):
            candidates.append(field)
    return only(candidates)


def _view_ready_flags(byte_fields, functions, opcode, helpers=None):
    """Follow the ready-state comparison back to the view's flags byte."""
    if opcode is None:
        return None
    found = set()
    for body in functions:
        sites = [point for point, value in client_write_sites(body) if value == opcode]
        for point in sites:
            payload = body[point-4:point]
            if (len(payload) != 4 or payload[0] != payload[3]
                    or not payload[0].startswith('local.get ')
                    or not payload[1].startswith('local.get ')
                    or payload[2] != 'i32.store8 offset=1'):
                continue
            requested = payload[1]
            if helpers is not None:
                if (field := _from_slot(byte_fields, ready_flag_slot(helpers, body, point))) is not None:
                    found.add(field)
            stack, targets, endings = [], {}, {}
            for index, op in enumerate(body[:point]):
                if op.split(' ', 1)[0] in ('block', 'loop', 'if'):
                    stack.append(index)
                elif op == 'end':
                    if stack:
                        endings[stack.pop()] = index
                elif (depth := immediate(op, 'br')) is not None and 0 <= depth < len(stack):
                    targets[index] = stack[-1-depth]
            for branch, target in targets.items():
                end = endings.get(target)
                if (end is None or body[target] != 'block (result i32)'
                        or body[end+1:end+7] != ('i32.const 255', 'i32.and', 'i32.const 0',
                                                'i32.ne', requested, 'i32.eq')
                        or not body[end+7:end+8] or not body[end+7].startswith('br_if ')
                        or branch < 4 or not body[branch-4].startswith('local.get ')
                        or body[branch-2:branch] != ('i32.const 2', 'i32.and')):
                    continue
                field = _from_slot(byte_fields, memory_offset(body[branch-3], 'i32.load8_u'))
                if field is not None:
                    # The block's result is compared with the same boolean
                    # written into the ready packet, before deciding to queue it.
                    found.add(field)
    return only(found)


def _indexed_slot_handles(branches, fields, tag):
    if tag is None:
        return None
    # A positive-delta tag selects an entry with a 12-byte native link stride.
    return only(field for field in fields
                if 'i32.xor' in branches[field] and 'i32.const 24' in branches[field]
                and any(section_match(branches[field], ('i32.const 12', 'i32.mul')))
                and (any(section_match(branches[field], (f'i32.const {tag}', 'i32.xor', None, 'i32.eqz')))
                     or any(section_match(branches[field], (
                         f'i32.const {tag}', 'i32.xor', None, 'i32.add', None, 'i32.const 1',
                         'i32.sub', None, 'i32.const 8', 'i32.ge_u')))))


def _animation_roles(module, by_getter, branches):
    """Separate the animated mob flag from the web flag by initialized state."""
    choices = defaultdict(set)
    for getter, fields in by_getter.items():
        if len(fields) != 1 or byte_destination(branches[fields[0]]) is None:
            continue
        body = module.functions[getter]
        for index, row in section_match(body, ('i32.const 0', None, None, None, 'i32.store offset=8')):
            offset = memory_offset(row[1], 'i32.store8')
            if offset != byte_destination(branches[fields[0]]) or offset != 12:
                continue
            if body[index+5:index+10] == (
                    row[2], 'i64.const 0', 'i64.store offset=16 align=4',
                    row[2], 'i64.const 0') and body[index+10:index+11] == ('i64.store offset=21 align=1',):
                choices['web_flags'].add(fields[0])
            if body[index-4:index] == (row[2], 'i32.const 0', 'i32.store offset=16', row[2]):
                choices['mob_state'].add(fields[0])
    return {role: field for role, fields in choices.items() if (field := only(fields)) is not None}


def consumer_roles(module, world, branches, field_getters, tag, ready_opcode=None):
    by_getter = defaultdict(list)
    for field, getter in field_getters.items():
        if getter is not None:
            by_getter[getter].append(field)
    functions = [body for fn, body in module.functions.items() if fn != world]
    appearance = only((body, slots) for body in functions if 'f32.store offset=4' in body
                      and any(scale[1] in body for scale in BYTE_SCALES)
                      and (slots := _display_slots(body)))
    result = _appearance_roles(branches, by_getter, appearance)
    result.update(_camera_roles(by_getter, branches, functions))
    result.update(clock_roles(branches, functions))
    result.update(_animation_roles(module, by_getter, branches))
    if (view := field_getters.get(result.get('camera_x'))) is not None:
        if (field := _view_variant(module, branches, field_getters, view)) is not None:
            result['death_source'] = field
        byte_fields = {field: offset for field in by_getter[view]
                       if (offset := byte_destination(branches[field])) is not None}
        if (field := _view_ready_flags(byte_fields, functions, ready_opcode, module.functions)) is not None:
            result['view_flags'] = field
    choices = defaultdict(set)
    for getter, fields in by_getter.items():
        byte_fields = {field: offset for field in fields
                       if (offset := byte_destination(branches[field])) is not None}
        if not byte_fields:
            continue
        found = _style_roles(module.functions[getter], byte_fields, functions)
        if len(fields) == 2:
            for role, field in found.items():
                choices[role].add(field)
        if len(fields) >= 4:
            slot = _slot_roles(byte_fields, functions)
            if slot and (petals := _indexed_slot_handles(branches, fields, tag)) is not None:
                slot['slot_petals'] = petals
            if slot and len(fields) <= 6:
                for role, field in slot.items():
                    choices[role].add(field)
            if len(fields) >= 8:
                for role, field in _player_roles(fields, byte_fields, branches, functions).items():
                    choices[role].add(field)
    result.update({role: field for role, fields in choices.items() if (field := only(fields)) is not None})
    player = field_getters.get(result.get('flower_flags'))
    if player is not None and player == field_getters.get(result.get('gaze')):
        result.update(_player_resource_roles(module, branches, by_getter[player], player,
                                             appearance, functions))
    return result

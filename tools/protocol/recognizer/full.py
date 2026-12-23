"""Recover compound full layouts from guarded reads of the packet cursor."""

from collections import defaultdict
from functools import lru_cache

from .instructions import (
    _control, calls, component_load, descriptor_bounds, immediate, memory_offset, narrow_varuint, only, section_match,
)


def _guards(body, entity, storage):
    control = _control(body)
    if control is None:
        return
    bounds, alternate, branches, predecessors = control
    openings = {end: start for start, end in bounds.items()}

    @lru_cache(maxsize=None)
    def flag_at(index):
        if index < 1:
            return None
        op = body[index]
        if op.startswith('local.tee '):
            return flag_at(index-1)
        for load in ('i32.load8_u', 'i32.load8_s'):
            if body[index-1] == entity and (offset := memory_offset(op, load)) is not None:
                return offset
        if op == 'end' and (start := openings.get(index)) in alternate:
            if body[start] == 'if (result i32)':
                true, false = flag_at(alternate[start]-1), flag_at(index-1)
                return true if true == false else None
        if not op.startswith('local.get '):
            return None
        # A cached flag byte must have the same source on all reaching paths.
        # Loop backedges are included so a clobber cannot look like a refresh.
        number = op.split()[-1]
        writes = {f'local.set {number}', f'local.tee {number}'}
        todo, visited, sources = [index], set(), set()
        while todo:
            point = todo.pop()
            if point in visited:
                continue
            visited.add(point)
            if not predecessors[point]:
                return None
            for previous in predecessors[point]:
                if body[previous] in writes:
                    # Direct loads are the only assignments used to cache a
                    # flag. This also bounds the recursion on cyclic graphs.
                    if previous < 2 or body[previous-2] != entity:
                        return None
                    sources.add(flag_at(previous-1))
                else:
                    todo.append(previous)
        return only(sources)

    stop = 0
    for index, op in enumerate(body):
        if index < stop or not (op.startswith('if') or op.startswith('br_if ')):
            continue
        condition = index-1
        if op.startswith('br_if '):
            target = branches[index][0]
            if target is None or not body[target].startswith('block'):
                continue
            end = bounds[target]
            if body[condition] == 'i32.eqz':
                condition -= 1
            elif body[condition] != 'i32.ge_s':
                continue
        else:
            end = bounds[index]
        if body[condition] == 'i32.and':
            bit = immediate(body[condition-1], 'i32.const')
            key = flag_at(condition-2), bit
        elif body[condition-1:condition+1] == (
                'i32.const 0', 'i32.ge_s' if op.startswith('br_if ') else 'i32.lt_s'):
            extends = body[condition-5:condition-1] == (
                'i32.const 24', 'i32.shl', 'i32.const 24', 'i32.shr_s')
            source = condition - (6 if extends else 2)
            if body[source] == 'i32.extend8_s':
                source -= 1
            key = flag_at(source), 128
        else:
            load = condition-1 if body[condition].startswith('local.tee ') else condition
            if body[load-1] != entity:
                continue
            key = (memory_offset(body[load], 'i32.load'), None)
        identity = storage.get(key)
        if identity is not None:
            stop = end
            yield identity, index+1, end


def presence_key(code, load):
    """Read a single-bit presence test, including a cached signed high bit."""
    test = load + 1
    if test < len(code) and code[test].startswith('local.tee '):
        test += 1
    branch = test + 2
    if branch < len(code) and code[branch] == 'i32.eqz':
        branch += 1
    if branch >= len(code) or not (code[branch] == 'if' or code[branch].startswith('br_if ')):
        return None
    offset = memory_offset(code[load], 'i32.load8_u')
    if offset is not None and code[test+1] == 'i32.and':
        bit = immediate(code[test], 'i32.const')
        if bit is not None and 0 < bit < 256 and not bit & (bit - 1):
            return offset, bit
    offset = memory_offset(code[load], 'i32.load8_s')
    if offset is not None and code[test] == 'i32.const 0' and code[test+1] in ('i32.lt_s', 'i32.ge_s'):
        return offset, 128
    return None


def component_storage(module, component_code):
    keys = defaultdict(set)
    for identity, branch in component_code.items():
        probe = branch
        if branch[:1] == ('local.get 0',) and len(branch) > 2:
            probe = module.functions.get(immediate(branch[1], 'call'), branch)
        if pointer := component_load(probe):
            keys[memory_offset(pointer, 'i32.load'), None].add(identity)
            continue
        # The installer may inline a cache miss or initialize and return
        # the allocated pointer directly, without reloading the entity slot.
        if len(probe) > 5 and probe[0] == 'local.get 0':
            slot = memory_offset(probe[1], 'i32.load')
            inline = probe[2].startswith('br_if ')
            getter = (probe[2].startswith('local.tee ') and probe[3:5] == ('i32.eqz', 'if')
                      and probe[-1] == probe[2].replace('.tee ', '.get '))
            if slot and (inline or getter):
                stores = [at for at, row in section_match(probe, ('local.get 0', None, None))
                          if row[1].startswith('local.get ') and memory_offset(row[2], 'i32.store') == slot]
                if inline:
                    stores.extend(at for at, row in section_match(
                        probe, ('local.get 0', 'local.get 0', 'i32.load', None, 'i32.add', None, None, None))
                        if row[5].startswith('call ') and row[6].startswith('local.tee ')
                        and memory_offset(row[7], 'i32.store') == slot)
                if len(stores) == 1:
                    keys[slot, None].add(identity)
                    continue
        # A long getter prologue may itself read the entity. For a non-entry
        # test require the installer to set that very bit on the same entity.
        installs = {(slot, bit): at for at, row in section_match(probe, (
                        'local.get 0', 'local.get 0', None, None, 'i32.or', None))
                    if (slot := memory_offset(row[2], 'i32.load8_u')) is not None
                    and (bit := immediate(row[3], 'i32.const')) is not None
                    and memory_offset(row[5], 'i32.store8') == slot}
        candidates = set()
        for index, _ in section_match(probe, ('local.get 0', None)):
            key = presence_key(probe, index+1)
            if key and (index == 0 or installs.get(key, -1) > index):
                candidates.add(key)
        if key := only(candidates):
            keys[key].add(identity)
    return {key: identity for key, owners in keys.items() if (identity := only(owners)) is not None}


def _payload(code, stream, name, branches, fields, geometry, rotation):
    if name in ('radius', 'transform'):
        members = [row for row in geometry['members']
                   if row['name'].startswith('radius') == (name == 'radius')]
        return members
    if name == 'name':
        return _name_payload(code, stream, branches, fields)
    if name == 'loot':
        return _loot_payload(code, stream, branches, fields)
    if name == 'recharge':
        return _slot_payload(code, stream, branches, fields, rotation)

    # The compiler aligns the bit cursor before each fixed read. Count these
    # reads by the reader pointer, so stores in the native component cannot
    # be mistaken for packet operations.
    aligned = sum(1 for _ in section_match(code, (stream, 'i32.load offset=12')))
    byte_loads = code.count('i32.load8_u')
    typed = sum(1 for i, _ in section_match(code, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or'))
                if any(code[j:j+2] in ((f'i32.const {rotation}', 'i32.rotr'),
                                       (f'i32.const {(-rotation) % 32}', 'i32.rotl'))
                       for j in (i+4, i+7))
                or (rotation == 0 and not {'i32.rotl', 'i32.rotr'} & set(code[i+4:i+11])))
    known_helpers = [i for i, op in enumerate(code[:-1]) if op == stream and code[i+1].startswith('call ')]
    if 'loop' in code and name not in ('web', 'mob_state'):
        return None

    byte_roles = {
        'health': ('health', 'shield', 'health_flags'),
        'style': ('render_layer', 'render_flags'),
        'web': ('web_flags',), 'mob_state': ('mob_state',),
    }
    types = None
    if name in byte_roles and aligned == byte_loads == len(byte_roles[name]) and not known_helpers:
        types = [(role, 'B') for role in byte_roles[name]]
    if name in ('attachment', 'segment'):
        roles = ('attached_source', 'petal_owner') if name == 'attachment' else ('segment_leader',)
        if aligned == typed == len(roles) and 4 * typed == byte_loads and not known_helpers:
            destinations = {role: reference_slot(branches.get(fields.get(role), ())) for role in roles}
            if len(roles) == 1:
                types = [(roles[0], 'I')]
            elif None not in destinations.values() and len(set(destinations.values())) == 2:
                stores = {offset: only(i for i, op in enumerate(code)
                                       if op == f'i32.store offset={offset}')
                          for offset in destinations.values()}
                if None not in stores.values():
                    types = [(role, 'I') for role in sorted(roles, key=lambda role: stores[destinations[role]])]
    if name in ('petal', 'mob') and aligned == byte_loads == len(known_helpers) == 1:
        role = f'{name}_descriptor'
        helpers = set(calls(branches.get(fields.get(role), ())))
        site = known_helpers[0]
        if immediate(code[site+1], 'call') in helpers:
            types = [(role, 'descriptor'), (f'{name}_flags', 'B')]
            if site > code.index('i32.load8_u'):
                types.reverse()
    if name in ('petal', 'mob', 'projectile') and not calls(code):
        value, kind = ('projectile_type', 'varuint') if name == 'projectile' else (f'{name}_descriptor', 'descriptor')
        flags = f'{name}_flags'
        offsets = _field_stores(code, stream, branches, fields, (value, flags))
        if offsets is None:
            return None
        first = min(offsets.values())+1
        payload, flag = code[:first], code[first:]
        if offsets[flags] < offsets[value]:
            flag, payload = payload, flag
        if name == 'projectile':
            if (aligned in (1, 2) and code.count('i32.const 127') == 4 and code.count('i32.load8_s') == 6
                    and byte_loads == 3 and len(list(section_match(code, ('i32.const 7', 'i32.shl')))) == 2):
                types = [(value, kind), (flags, 'B')]
            elif aligned == 2 and byte_loads == 1 and narrow_varuint(payload, 'i32.store8'):
                types = [(value, kind), (flags, 'B')]
        elif (aligned == byte_loads == 2 and flag.count('i32.load8_u') == 1
              and (bounds := descriptor_bounds(payload))
              and bounds == descriptor_bounds(branches[fields[value]])):
            types = [(value, kind), (flags, 'B')]
        if types and offsets[flags] < offsets[value]:
            types.reverse()
    if types is None:
        return None
    # A full reader's order can differ from the sparse order. The simple byte
    # fields are tied to the same native destinations as the sparse readers.
    if name in ('health', 'style'):
        destinations = {}
        for role, _ in types:
            branch = branches.get(fields.get(role), ())
            offsets = [memory_offset(op, 'i32.store8') for op in branch if op.startswith('i32.store8')]
            if len(offsets) != 1:
                return None
            destinations[role] = offsets[0]
        stores = [memory_offset(op, 'i32.store8') for op in code if op.startswith('i32.store8')]
        if sorted(stores) != sorted(destinations.values()) or len(set(stores)) != len(stores):
            return None
        types.sort(key=lambda field: stores.index(destinations[field[0]]))
    return [dict(name=role, type=kind) for role, kind in types]


def _name_payload(code, stream, branches, fields):
    alignment = ('block', stream, 'i32.load offset=12')
    starts = [at for at, _ in section_match(code, alignment)]
    if len(starts) != 2 or stream in code[:starts[0]]:
        return None
    result = []
    for start, end in zip(starts, [starts[1], len(code)]):
        reader = code[start:end]
        sinks = []
        for _, chunk in section_match(reader, (None,) * 8):
            if chunk[:2] != chunk[4:6]:
                continue
            wide, narrow = chunk[2:4], chunk[6:8]
            if wide[0].startswith('i32.load '):
                wide, narrow = narrow, wide
            left = memory_offset(wide[0], 'i64.load')
            if (left is not None and memory_offset(narrow[0], 'i32.load') == left + 8
                    and wide[1].startswith('i64.store') and narrow[1].startswith('i32.store')):
                sinks.append((wide[1], narrow[1]))
        if len(sinks) != 1 or len(calls(reader)) != 2:
            return None
        span = ('i32.load8_u', 'i32.eqz', 'br_if 1')
        if len(list(section_match(reader, span))) != 1:
            return None
        name = only(role for role in ('name', 'name_metadata')
                    if all(op in branches.get(fields.get(role), ()) for op in sinks[0]))
        if name is None or any(entry['name'] == name for entry in result):
            return None
        result.append(dict(name=name, type='string'))
    return result


def _loot_payload(code, stream, branches, fields):
    descriptor = branches.get(fields.get('loot_descriptor'), ())
    helper = calls(descriptor)[1:]
    if (len(helper) != 1 or calls(code) != helper or 'loop' in code
            or len(list(section_match(code, (stream, 'i32.load offset=12')))) != 3):
        return None
    dispatch = code.index(f'call {helper[0]}')
    comparisons = len(list(section_match(code[:dispatch], ('i32.const 1', 'i32.gt_u'))))
    high_byte = ('i32.const 28', 'i32.shl')
    # LLVM may emit separate varuint paths for byte-aligned and bit-aligned
    # cursors. Confirm both reads use the same continuation pattern.
    if (comparisons != 1 or any(len(list(section_match(part, high_byte))) not in (1, 2)
                               for part in (code[:dispatch], code[dispatch:]))):
        return None
    flags = branches.get(fields.get('loot_flags'), ())
    flag_store = only(op for op in flags if op.startswith('i32.store8 offset='))
    count_store = branches.get(fields.get('loot_count'), ())[-3:-2]
    if (not flag_store or code[:dispatch].count(flag_store) != 1 or
            code[-1:] != count_store or not code[-1].startswith('i32.store ')):
        return None
    return [dict(name='loot_flags', type='B'), dict(name='loot_descriptor', type='loot_descriptor'),
            dict(name='loot_count', type='varuint')]


def recording_layouts(module, sections, readers, component_ids, branches, fields):
    """Propose additional full readers in guard order for replay validation."""
    if not sections or not readers:
        return []
    full, stream, _, _, ranges = sections
    established = {row['id']: row for row in readers}
    ordered = []
    for identity, left, right in ranges:
        if identity in established:
            ordered.append(established.pop(identity))
            continue
        code = full[left:right]
        helper = only(calls(code))
        reader = module.functions.get(helper, ())
        if (len(calls(code)) == 1 and code.count('f64.load align=1') == 1
                and 'i32.store16 align=1' in reader and 'i32.store8 offset=2' in reader
                and any(section_match(reader, ('i32.const 10', 'i32.ne', 'br_if 0')))):
            offers = dict(name='shop_offers', type='shop_offers')
            rotation = dict(name='shop_next_rotation', type='d')
            members = [offers, rotation]
            if code.index('f64.load align=1') < code.index(f'call {helper}'):
                members.reverse()
            ordered.append(dict(id=identity, members=members))
            continue
        if (identity == component_ids.get('portal') and 'portal_color' in fields
                and code.count('i32.load8_u') == 3 and not calls(code)
                and {memory_offset(op, 'i32.store8') for op in code
                     if op.startswith('i32.store8')} == {12, 13, 14}):
            ordered.append(dict(id=identity, members=[dict(name='portal_color', type='rgb')]))
        if identity != component_ids.get('loot') or 'loop' in code:
            continue
        # A descriptor helper and two scalar stores may move independently.
        # Use destinations, since a count below 128 has the same size as flags.
        if (len(calls(code)) != 1 or 'loot_descriptor' not in fields or code.count('i32.const 127') not in (12, 16)
                or code.count('i32.load8_u') != code.count('i32.const 127') + 1):
            continue
        stores = _field_stores(code, stream, branches, fields, ('loot_count', 'loot_flags'))
        if not stores:
            # A folded address may turn `store8 offset=N` into `base + N; store8`.
            flags = branches.get(fields.get('loot_flags'), ())
            offset = memory_offset(flags[-3], 'i32.store8') if len(flags) >= 3 else None
            stores = _field_stores(code, stream, branches, fields, ('loot_count',))
            if (not stores or offset is None or code.count('i32.store8') != 1 or
                    not any(section_match(code, (f'i32.const {offset}', 'i32.add')))):
                continue
            stores['loot_flags'] = code.index('i32.store8')
        stores['loot_descriptor'] = code.index(f'call {helper}')
        types = {'loot_descriptor': 'loot_descriptor', 'loot_count': 'varuint', 'loot_flags': 'B'}
        members = [dict(name=name, type=types[name]) for name in sorted(stores, key=stores.get)]
        ordered.append(dict(id=identity, members=members))
    ordered.extend(established.values())
    return ordered


def _slot_payload(code, stream, branches, fields, rotation):
    # The slot stores a fixed array of references in full records. Sparse
    # records use a separate delta-tag reader for the same array.
    control = _control(code)
    if control is None:
        return None
    loops = [(start, end) for start, end in control[0].items()
             if code[start] == 'loop' and stream in code[start:end]]
    if len(loops) != 1:
        return None
    start, end = loops[0]
    width = immediate(code[end-3], 'i32.const')
    counter = immediate(code[end-4], 'local.tee')
    if (width is None or not 1 <= width <= 32 or counter is None
            or code[:start].count(f'local.set {counter}') == 0
            or code[end-6:end-4] != ('i32.const 1', 'i32.add')
            or code[end-2:end] != ('i32.ne', 'br_if 0')):
        return None
    setter = max(i for i in range(start) if code[i] in (f'local.set {counter}', f'local.tee {counter}'))
    if setter == 0 or code[setter-1] != 'i32.const 0':
        return None
    handle = code[start:end]
    decode32 = ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or')
    if len(list(section_match(handle, decode32))) != 1 or handle.count('i32.load8_u') != 4:
        return None
    rotations = ((f'i32.const {rotation}', 'i32.rotr'),
                 (f'i32.const {(-rotation) % 32}', 'i32.rotl'))
    if rotation and not any(any(section_match(handle, pair)) for pair in rotations):
        return None
    lengths = {'slot_counter': 'varuint', 'slot_recharge': 'varuint',
               'slot_flags': 'B', 'slot_health': 'B', 'slot_index': 'B'}
    offsets = _field_stores(code, stream, branches, fields, lengths, exclude=range(start, end+1))
    if offsets is None or len(calls(code)) != 1:
        return None
    high_byte = ('i32.const 28', 'i32.shl')
    if len(list(section_match(code, high_byte))) not in (1, 2):
        return None
    sites = {index: dict(name=name, type=lengths[name]) for name, index in offsets.items()}
    sites[start] = dict(name='slot_petals', type='I', count=width)
    return [sites[index] for index in sorted(sites)]


def _field_stores(code, stream, branches, fields, roles, *, exclude=()):
    """Locate full stores to the same component members used by sparse reads."""
    targets = {}
    for role in roles:
        sparse = branches.get(fields.get(role), ())
        if len(sparse) < 5 or not sparse[-3].startswith(('i32.store ', 'i32.store8 ', 'i32.store16 ')):
            return None
        # The two sites can give different alignment hints for the same member.
        targets[role] = sparse[-3].partition(' align=')[0]
    stores = {role: [at for at, op in enumerate(code)
                     if op.partition(' align=')[0] == target and at not in exclude and stream not in code[at-3:at]]
              for role, target in targets.items()}
    if all(len(positions) == 1 for positions in stores.values()):
        return {role: positions[0] for role, positions in stores.items()}
    # The native scratch structure can share a store offset with the
    # component's integer members. Resolve those duplicates by their receiver.
    receivers = {code[at-2] for positions in stores.values() if len(positions) == 1
                 for at in positions if at >= 2 and code[at-2].startswith('local.get ')}
    receiver = only(receivers)
    if receiver is None:
        return None
    for role, positions in stores.items():
        if len(positions) > 1:
            stores[role] = [at for at in positions if at >= 2 and code[at-2] == receiver]
    if all(len(positions) == 1 for positions in stores.values()):
        return {role: positions[0] for role, positions in stores.items()}
    return None


def reference_slot(branch):
    offsets = []
    for _, row in section_match(branch[-100:], (None, None, None, None, None)):
        left = memory_offset(row[1], 'i32.load')
        right = memory_offset(row[4], 'i32.load')
        if (left is not None and right == left + 4 and row[0] == row[3]
                and row[2].startswith('local.set ') and f'i32.store offset={left}' in branch[-100:]):
            offsets.append(left - 4)
    if not offsets and len(branch) >= 5:
        # A direct move repairs both links, then commits the handle last.
        slot = memory_offset(branch[-3], 'i32.store')
        if (slot and branch[-5].startswith('local.get ') and branch[-2].startswith('br ')
                and all(f'i32.store offset={slot+step}' in branch[-50:] for step in (4, 8))
                and 'i32.store offset=4' in branch[-50:] and 'i32.store offset=8' in branch[-50:]):
            return slot
    return only(offsets)


def _effects_prefix(code, stream, flags, extended):
    test = (flags, f'i32.const {extended}', 'i32.and', 'i32.eqz', 'br_if 0')
    at = only(index for index, _ in section_match(code, test))
    if at is None:
        return None
    before = code[:at]
    if (before.count('i32.load16_u align=1') == 1 and before.count('i32.store offset=8') == 2
            and before.count('i32.const 2') == 2 and 'loop' not in before
            and len(list(section_match(before, (stream, 'i32.load offset=12')))) == 1):
        return [dict(name='effect_flags', type='H')]
    return None


def _last_write(code, local, before):
    writes = {local.replace('.get ', op) for op in ('.set ', '.tee ')}
    return next((i for i in range(before-1, -1, -1) if code[i] in writes), None)


def _masked_byte(code):
    """Find the two-bit value written to a slot or mob, not a cursor update."""
    pattern = ('i32.add', 'i32.load8_u', 'i32.const 3', 'i32.and', None)
    for at, row in section_match(code, pattern):
        if not row[-1].startswith('local.set '):
            continue
        value = row[-1].replace('.set ', '.get ')
        init = _last_write(code, value, at)
        if not init or code[init-1] != 'i32.const 0':
            continue
        for i in range(at + len(pattern), len(code)):
            op = code[i]
            if op in (row[-1], value.replace('.get ', '.tee ')) or op.startswith('call '):
                break
            if (offset := memory_offset(op, 'i32.store8')) is not None:
                if code[i-1] == value and code[i-2].startswith('local.get '):
                    yield i, code[i-2], offset
                break


def _masked_word(code):
    """The effects reader keeps the low byte and two bits of the high byte."""
    for at, _ in section_match(code, ('i32.const 3', 'i32.and')):
        if at < 2 or at+7 > len(code):
            continue
        frame, high = code[at-2:at]
        mask, receiver, base, reload, write = code[at+2:at+7]
        scratch = memory_offset(reload, 'i32.load16_u')
        target = memory_offset(write, 'i32.store16')
        if (scratch is None or target is None or frame != base or not high.startswith('local.get ')
                or memory_offset(mask, 'i32.store8') != scratch + 1):
            continue
        # The high byte can be a block result or assigned inside the arm.
        assign = _last_write(code, high, at)
        if not assign:
            continue
        end = assign - (code[assign-1] == 'end')
        if end < 3 or code[end-2:end] != ('i32.const 8', 'i32.shr_u'):
            continue
        word = code[end-3]
        origin = _last_write(code, word, end-3)
        if (origin and word.startswith('local.get ') and code[origin].startswith('local.tee ')
                and code[origin-1] == 'i32.load16_u align=1'
                and memory_offset(code[origin+1], 'i32.store16') == scratch):
            yield at + 6, receiver, target


def _talent_copy(code):
    # bytes14 is copied as two overlapping 8-byte words. Check both the
    # packet-to-scratch and scratch-to-player spans, regardless of stack base.
    stride = 14 - 8
    for at, row in section_match(code, (None, None, None, None, None, None, None, None)):
        if not row[3].startswith('i64.store') or row[0:2] != row[4:6]:
            continue
        scratch, dest = memory_offset(row[6], 'i64.load'), memory_offset(row[7], 'i64.store')
        if (scratch is None or dest is None or memory_offset(row[2], 'i64.load') != scratch+stride
                or memory_offset(row[3], 'i64.store') != dest+stride):
            continue
        prefix = code[max(0, at-64):at]
        if ('memory.copy' in prefix and 'memory.fill' in prefix and 'i32.const 14' in prefix
                and any(section_match(prefix, (row[1], f'i32.const {scratch}', 'i32.add')))):
            yield at+7, row[0], dest
    pair = (None, 'i64.load align=1', None, None, None, None, None, 'i32.const 14')
    for at, row in section_match(code, pair):
        scratch = memory_offset(row[2], 'i64.store')
        if (scratch is None or not row[0].startswith('local.tee ')
                or row[4] != row[0].replace('.tee ', '.get ')
                or memory_offset(row[5], 'i64.load') != stride
                or memory_offset(row[6], 'i64.store') != scratch + stride):
            continue
        start = at + len(pair)
        words = (None, row[3], None, None, None, row[3], None, None)
        for end, copy in section_match(code[start:], words):
            dest = memory_offset(copy[7], 'i64.store')
            if (dest is not None and copy[0] == copy[4]
                    and memory_offset(copy[2], 'i64.load') == scratch + stride
                    and memory_offset(copy[3], 'i64.store') == dest + stride
                    and memory_offset(copy[6], 'i64.load') == scratch):
                yield start + end + 7, copy[0], dest


def _member_offset(code, detect, *, sparse=False):
    if sparse and len(code) > 6 and code[1].startswith('call ') and not code[2].startswith('local.set '):
        # The getter result stays on the operand stack until the last store.
        if detect == _masked_byte and len(list(section_match(
                code, ('i32.load8_u', 'i32.const 3', 'i32.and', code[-4].replace('.get ', '.set '))))) == 1:
            return memory_offset(code[-3], 'i32.store8')
        if (detect == _masked_word and 'i32.load16_u align=1' in code
                and code[-8:-6] == ('i32.const 3', 'i32.and')
                and (scratch := memory_offset(code[-4], 'i32.load16_u')) is not None
                and memory_offset(code[-6], 'i32.store8') == scratch+1):
            return memory_offset(code[-3], 'i32.store16')
        return None
    match = only(detect(code))
    if not match:
        return None
    store, receiver, offset = match
    if not receiver.startswith('local.get '):
        return None
    origin = _last_write(code, receiver, store)
    # A member address may be materialized separately from the final store.
    if origin is not None and origin >= 3:
        base, amount, op = code[origin-3:origin]
        delta = immediate(amount, 'i32.const')
        if base.startswith('local.get ') and delta is not None and op in ('i32.add', 'i32.sub'):
            offset += delta if op == 'i32.add' else -delta
            origin = _last_write(code, base, origin-3)
    if sparse and (origin != 2 or store != len(code)-3):
        return None
    return offset


def paired_reader_roles(sections, branches, fields, getters, field_getters, components, extended):
    """Corroborate sparse members against independent, guarded full reads."""
    if not sections:
        return {}
    full, stream, flags, _, ranges = sections
    by_component = defaultdict(list)
    for identity, left, right in ranges:
        by_component[identity].append((left, right))
    candidates = defaultdict(list)
    for field, getter in field_getters.items():
        if getter in getters:
            candidates[getters[getter]].append(field)
    result = {}
    for name, owner, detect in (
        ('slot_flags', 'recharge', _masked_byte), ('mob_flags', 'mob', _masked_byte),
        ('talents', 'player', _talent_copy), ('effect_flags', 'effects', _masked_word),
    ):
        if name in fields:
            continue
        choices = []
        for identity, bounds in by_component.items():
            if len(bounds) != 1:
                continue
            if components.get(owner) != identity:
                # The non-extended effects prefix can establish its own owner.
                if owner != 'effects' or owner in components or identity in components.values():
                    continue
            left, right = bounds[0]
            code = full[left:right]
            if owner == 'effects' and not _effects_prefix(code, stream, flags, extended):
                continue
            target = _member_offset(code, detect)
            if target is None:
                continue
            for field in candidates[identity]:
                branch = branches[field]
                if len(branch) < 6 or branch[1] != f'call {field_getters[field]}':
                    continue
                if _member_offset(branch, detect, sparse=True) == target:
                    choices.append(field)
        if (choice := only(choices)) is not None and choice not in fields.values():
            result[name] = choice
    return result


def _player_prefix(code, stream, flags, extended, branches, fields, field_types):
    test = (flags, f'i32.const {extended}', 'i32.and', 'i32.eqz', 'br_if 0')
    boundary = only(index for index, _ in section_match(code, test))
    if boundary is None or not field_types:
        return None
    prefix = code[:boundary]
    if calls(prefix) or 'loop' in prefix:
        return None
    getters = {only(calls(branches.get(fields.get(role), ())[:14]))
               for role in ('flower_flags', 'gaze')}
    if len(getters) != 1 or None in getters:
        return None
    getter = next(iter(getters))
    names = {identity: name for name, identity in fields.items()}
    destinations = defaultdict(list)
    for identity, branch in branches.items():
        if (only(calls(branch[:14])) != getter or len(branch) < 3
                or not branch[-3].startswith(('i32.store ', 'i32.store8 ', 'i32.store16 '))):
            continue
        destinations[branch[-3]].append(identity)
    positions = []
    for target, identities in destinations.items():
        sites = [index for index, op in enumerate(prefix) if op == target]
        if not sites:
            continue
        if len(sites) != 1 or len(identities) != 1:
            return None
        identity = identities[0]
        kind = field_types.get(identity)
        if kind not in ('B', 'varuint'):
            return None
        positions.append((sites[0], identity, kind))
    positions.sort()
    if not {fields.get('flower_flags'), fields.get('gaze')} <= {row[1] for row in positions}:
        return None
    # Cursor stores are the only writes that may precede a component sink.
    sinks = {index for index, op in enumerate(prefix)
             if op.startswith(('i32.store', 'i64.store', 'f32.store', 'f64.store'))
             and op not in ('i32.store offset=8', 'i32.store offset=12')}
    if sinks != {row[0] for row in positions}:
        return None
    result, previous = [], 0
    for index, identity, kind in positions:
        span = prefix[previous:index]
        target = prefix[index]
        high_shift = (7 if target.startswith('i32.store8 ') else
                      14 if target.startswith('i32.store16 ') else 28)
        if kind == 'B':
            if span.count('i32.load8_u') != 1 or 'i32.load8_s' in span:
                return None
        elif not narrow_varuint(span, target) and (
                span.count('i32.const 127') < 2 or 'i32.load8_s' not in span
                or not any(section_match(span, ('i32.const 7', 'i32.shl')))
                or not any(section_match(span, (f'i32.const {high_shift}', 'i32.shl')))):
            return None
        result.append(dict(name=names.get(identity, f'field_{identity}'), type=kind))
        previous = index + 1
    if any(op == stream or op.startswith(('i32.load8', 'i32.load16', 'f32.load', 'f64.load'))
           for op in prefix[previous:]):
        return None
    return result


def full_sections(module, body, installation, component_code):
    """Partition the full reader by current component storage and guards."""
    if installation is None:
        return None
    entity, stream, flags = body[installation-3:installation]
    start = installation + 2  # After the component-installation conditional.
    depth = 0
    for end in range(start, len(body)):
        op = body[end]
        if depth == 0 and op in ('else', 'end'):
            break
        if op.startswith(('block', 'loop', 'if')):
            depth += 1
        elif op == 'end':
            depth -= 1
            if depth < 0:
                return None
    else:
        # A separate reader ends at the function boundary. WABT omits
        # that implicit `end`, unlike the enclosing arm of an inline reader.
        if depth:
            return None
        end = len(body)
    full = body[start:end]
    if not full or not entity.startswith('local.get ') or not stream.startswith('local.get '):
        return None
    if any(stream.replace('.get ', operation) in full for operation in ('.set ', '.tee ')):
        return None
    owners = component_storage(module, component_code)
    entity_writes = {entity.replace('.get ', operation) for operation in ('.set ', '.tee ')}
    first_change = next((index for index, op in enumerate(full) if op in entity_writes), len(full))
    ranges = [(identity, left, right) for identity, left, right in _guards(full, entity, owners)
              if left <= first_change]
    return full, stream, flags, owners, ranges


def recognize_full(module, body, installation, component_code, component_ids,
                   branches, fields, geometry, rotation, extended, field_types=None, *, sections=None):
    if not geometry:
        return []
    if sections is None:
        sections = full_sections(module, body, installation, component_code)
    if not sections:
        return []
    full, stream, flags, owners, ranges = sections
    # Every use of the packet cursor must be inside an owned guard. If the
    # compiler introduces a shared payload or an unfamiliar branch, retain
    # the independent minimal geometry reader.
    remaining = {i for i, op in enumerate(full) if op == stream}
    result = []
    roles = {identity: name for name, identity in component_ids.items()}
    for identity, left, right in ranges:
        remaining.difference_update(range(left, right))
        name, code = roles.get(identity), full[left:right]
        if name == 'effects':
            if members := _effects_prefix(code, stream, flags, extended):
                result.append(dict(id=identity, members=members, withoutExtended=True))
            continue
        if name == 'player':
            if members := _player_prefix(code, stream, flags, extended, branches, fields, field_types):
                result.append(dict(id=identity, members=members, withoutExtended=True))
            continue
        members = _payload(code, stream, name, branches, fields, geometry, rotation)
        if members is not None:
            result.append(dict(id=identity, members=members))
    if remaining or len({row['id'] for row in result}) != len(result):
        return []
    marker = component_ids.get('marker')
    if marker in owners.values() and all(identity != marker for identity, _, _ in ranges):
        # Every stream access belongs to another component's guard.
        result.append(dict(id=marker, members=[]))
    return result

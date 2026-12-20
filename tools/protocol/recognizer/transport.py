"""Recover the transport facts from the original codec and packet readers."""

from collections import Counter
from hashlib import sha256
import re

from .instructions import immediate, memory_offset, only, section_match, switches


def _constant(body, index, op='i32.const'):
    if 0 <= index < len(body):
        return immediate(body[index], op)
    return None


def _period(value, instruction):
    if value is not None and value > 0:
        if instruction == 'i32.rem_u':
            return value
        if instruction == 'i32.and' and value & (value + 1) == 0:
            return value + 1
    return None


def _generators(module):
    motifs = {}
    permutations = []
    for fn, body in module.functions.items():
        if 'i64.rem_u' not in body:
            continue
        for index, window in section_match(body, (None, 'i64.mul', None, 'i64.add', None, 'i64.rem_u')):
            parameters = tuple(immediate(window[i], 'i64.const') for i in (0, 2, 4))
            if not all(value and 0 < value <= 0xffffffff for value in parameters):
                continue
            motifs.setdefault(fn, []).append((index, parameters))
            # Loop starts with n-1, then seeds Fisher–Yates before the first swap.
            previous = body[max(0, index-17):index]
            if 'i32.const 99' not in previous or 'loop' not in previous:
                continue
            loop = max(i for i, op in enumerate(previous) if op == 'loop')
            seed = _constant(previous, loop-2, 'i64.const')
            base = _constant(previous, loop+2)
            if (seed is not None and base and previous[loop+3:loop+4] == ('i32.add',)
                    and 'i32.rem_u' in body[index+6:index+14]):
                permutations.append((fn, seed & 0xffffffff, base, parameters))
    return motifs, set(permutations)


def _pin_order(body, base):
    return tuple(dict.fromkeys(value for index, op in enumerate(body) if op == 'i32.store8'
                              and (value := _constant(body, index-1)) is not None
                              and 0 <= value < 100 and _constant(body, index-2) == base + value))


def _rounds(body, arithmetic):
    tail = body[arithmetic+6:arithmetic+21]
    for index, _ in section_match(tail, (None, None, 'i32.const 1', 'i32.add')):
        if period := _period(_constant(tail, index), tail[index+1]):
            return period
    if len(tail) >= 2 and memory_offset(tail[0], 'i64.store32') in (0, 4) and tail[1] == 'end':
        # Optimized single rounds still update the selected direction's LCG.
        return 1
    return None


def _reserved_client(body):
    for index, window in section_match(body[:38], ('i32.load8_u', None, None, 'i32.sub', None, None,
                                                   'i32.le_u', 'i32.const 0', 'i32.const 1', None,
                                                   'i32.shl', None, 'i32.and', 'select', 'br_if 0',
                                                   None, None, 'i32.eq', 'br_if 0')):
        start, limit, mask, extra = (_constant(window, i) for i in (2, 5, 11, 16))
        if all(value is not None for value in (start, limit, mask, extra)) and 0 <= limit < 32:
            return {extra} | {start + bit for bit in range(limit+1) if (mask >> bit) & 1}
    return set()


def _reserved_server(body):
    for index, labels, _ in switches(body[:100]):
        if index+6 >= len(body) or len(set(labels)) != 3:
            continue
        extra = _constant(body, index+3)
        if extra is None or body[index+4:index+6] != ('i32.eq', 'br_if 1'):
            continue
        # The outer block exits before the receive-state advance. Its next
        # inner block lands at the check for the extra bypassed opcode.
        bypass = max(labels)
        return {extra} | {value for value, label in enumerate(labels[:-1]) if label == bypass}
    return set()


def _initial_states(module):
    pairs = []
    for body in module.functions.values():
        for index, op in enumerate(body[:-6]):
            if memory_offset(op, 'i32.store8') is None:
                continue
            window = body[index:index+7]
            packed_offset = memory_offset(window[6], 'i64.store')
            rx_offset = memory_offset(window[3], 'i32.store')
            flag_offset = memory_offset(window[0], 'i32.store8')
            if (packed_offset is None or rx_offset != packed_offset + 8
                    or flag_offset <= rx_offset + 8
                    or not window[1].startswith('local.get ') or window[1] != window[4]):
                continue
            rx = _constant(window, 2)
            packed = _constant(window, 5, 'i64.const')
            if rx is not None and packed is not None and (packed & 0xffffffff) == 0:
                pairs.append(((packed >> 32) & 0xffffffff, rx & 0xffffffff))
    # Zeroed native storage also contains adjacent words and a distant flag.
    # It is not evidence of a codec initializer without a seed assignment.
    return only(pair for pair in pairs if any(pair))


def recognize_codec(module):
    motifs, permutations = _generators(module)
    server = only(row for row in permutations if len(motifs[row[0]]) > 1)
    client = only(row for row in permutations if len(motifs[row[0]]) == 1)
    if not client or not server or client[3] != server[3]:
        return {}, {}
    client_fn, client_seed, client_base, (mul, incr, modulus) = client
    server_fn, server_seed, server_base, _ = server
    client_header = only(fn for fn in motifs if f'call {client_fn}' in module.functions[fn]
                         and _reserved_client(module.functions[fn]))
    if client_header is None:
        return {}, {}
    tx, rx = module.functions[client_header], module.functions[server_fn]
    client_order, server_order = _pin_order(module.functions[client_fn], client_base), _pin_order(rx, server_base)
    if set(client_order) != _reserved_client(tx) or set(server_order) != _reserved_server(rx):
        return {}, {}
    xor_pattern = (None, None, 'i32.add', 'i32.load8_u', 'i32.xor', 'i32.store8')
    key_period = only(_period(_constant(window, 0), window[1]) for body in module.functions.values()
                      if 15 < len(body) < 120 and 'i32.xor' in body and 'i32.load offset=4' in body
                      for _, window in section_match(body, xor_pattern))
    states = _initial_states(module)
    rounds = (_rounds(tx, motifs[client_header][0][0]), _rounds(rx, motifs[server_fn][0][0]))
    schedules = {(memory_offset(body[index-1], 'i64.load32_u'), len(rows))
                 for fn, rows in motifs.items() if (body := module.functions[fn])
                 for index, _ in rows[:1] if len(rows) > 1 and
                 all(i+11 < len(body) and body[i+6].startswith('local.tee ') and
                     body[i+10] == body[i+6].replace('tee', 'get') and
                     memory_offset(body[i+11], 'i64.store8') == step
                     for step, (i, _) in enumerate(rows))}
    if not states or not all(rounds) or not key_period or not {(0, key_period), (4, key_period)} <= schedules:
        return {}, {}
    return (dict(multiplier=mul, increment=incr, modulus=modulus,
                 client_tx_initial=states[0], client_rx_initial=states[1],
                 client_permutation_seed=client_seed, server_permutation_seed=server_seed,
                 client_rounds_modulus=rounds[0], server_rounds_modulus=rounds[1],
                 body_key_bytes=key_period),
            dict(client_reserved=sorted(client_order), server_reserved=sorted(server_order),
                 client_reserved_permutation_order=list(client_order),
                 server_reserved_permutation_order=list(server_order)))


def _packet_call_opcodes(body):
    return [(index, value) for index, instruction in enumerate(body)
            if index >= 4 and instruction.startswith('call_indirect ')
            and body[index-2:index] == ('i32.load', 'i32.load offset=28')
            and (value := _constant(body, index-4)) is not None and 0 <= value <= 255]


def identify_handshake(module):
    strings = {address + entry.start(): entry[0].decode('ascii')
               for address, data in module.segments
               for entry in re.finditer(rb'(?<![0-9a-f])[0-9a-f]{40}(?=\0)', data)}
    hits = []
    for fn, body in module.functions.items():
        references = Counter(_constant(body, index) for index, op in enumerate(body[:-1])
                             if op.startswith('i32.const ') and body[index+1] == 'i64.load align=1')
        for address in references.keys() & strings.keys():
            if not {address + offset for offset in range(0, 40, 8)} <= references.keys():
                continue
            calls = _packet_call_opcodes(body)
            if len(calls) == 2:
                hits.append((strings[address], calls[0][1], calls[1][1], fn))
    return only(hits)


def handshake_protocol_identifier(module, handshake):
    """Identify the first complete literal copied into the guest hello."""
    if handshake is None:
        return None
    body = module.functions[handshake[3]]
    guest = _packet_call_opcodes(body)[0][0]
    candidates = []
    for base, data in module.segments:
        for match in re.finditer(rb'(?<![0-9a-zA-Z_-])(?:[0-9]+-)?[0-9a-f]{40}(?=\0)', data):
            address = base + match.start()
            covered, first = set(), None
            for index in range(guest + 1, len(body) - 2):
                source = _constant(body, index)
                if source is None or not address <= source <= address + len(match[0]):
                    continue
                width = next((size for op, size in (
                    ('i64.load', 8), ('i32.load', 4), ('i32.load16_u', 2),
                    ('i32.load8_u', 1)) if body[index + 1].split()[0] == op), None)
                if width is None or not body[index + 2].startswith(
                        'i64.store' if width == 8 else
                        'i32.store' if width == 4 else
                        'i32.store16' if width == 2 else 'i32.store8'):
                    continue
                destination = memory_offset(body[index + 2], body[index + 2].split()[0])
                if destination != source - address:
                    continue
                first = index if first is None else first
                covered.update(range(source - address, source - address + width))
            if set(range(len(match[0]) + 1)) <= covered:
                candidates.append((first, match[0].decode('ascii')))
    if not candidates:
        return None
    first = min(index for index, _ in candidates)
    return only(value for index, value in candidates if index == first)


def _reliable_key_sites(module, world):
    pattern = ('i32.const 254', 'i32.and', None, 'i32.add', 'i32.load8_u', 'i32.xor', 'i32.store8')
    sites = {}
    for fn, body in module.functions.items():
        if 'i32.const 254' not in body or 'i32.xor' not in body:
            continue
        for index, window in section_match(body, pattern):
            address = _constant(window, 2)
            if address is not None and address >= 0:
                sites.setdefault(address, {}).setdefault(fn, []).append(index)
    address = only(address for address, functions in sites.items()
                   if world in functions and len(functions) >= 3)
    return (address, sites[address]) if address is not None else (None, {})


def _snapshot_framing(body):
    result = {}
    clamped = []
    for index, op in enumerate(body):
        if op != 'i32.store offset=8':
            continue
        # Newer compilers clamp a fixed cursor advance to the bytes remaining
        # before adding it. The same lowered form is used at two snapshot
        # boundaries, so a repeated value identifies all framing widths.
        for start in (index-6, index-7):
            if (start < 0 or body[start] != body[start+2]
                    or not body[start].startswith('i32.const ')
                    or not body[start+1].startswith('local.get ')
                    or body[start+3:start+6] != ('i32.lt_u', 'select', 'i32.add')):
                continue
            if start + 6 == index or (start + 7 == index and body[start+6].startswith('local.tee ')):
                number = _constant(body, start)
                if number is not None and 0 <= number < 256:
                    clamped.append((index, number))
                break
        if body[index-1] == 'i32.add':
            number = _constant(body, index-2)
            if number is None or not 0 <= number < 256 or not body[index-3].startswith('local.get '):
                continue
            if body[index+1:index+3] == ('loop', 'block (result i32)'):
                following = body[index+3:index+6]
                if following == (body[index-4], 'i32.load offset=12', 'i32.eqz'):
                    result.setdefault('snapshot_entity_prefix_bytes', []).append((index, number))
            if body[index+1:index+4] == ('i32.const 0', 'local.set 1', 'loop'):
                result.setdefault('snapshot_trailer_bytes', []).append((index, number))
        elif body[index-1].startswith('local.tee ') and body[index-2] == 'i32.add':
            number = _constant(body, index-3)
            if number is not None and 0 <= number < 256 and body[index+6:index+9] == ('i32.eqz', 'br_if 2', 'loop'):
                result.setdefault('snapshot_deletion_prefix_bytes', []).append((index, number))
    framing = {name: rows[0][1] for name, rows in result.items() if len(rows) == 1}
    clamped_values = {number for _, number in clamped}
    if len(clamped) >= 2 and len(clamped_values) == 1:
        number = next(iter(clamped_values))
        framing.update(snapshot_trailer_bytes=number,
                      snapshot_entity_prefix_bytes=number,
                      snapshot_deletion_prefix_bytes=number)
    entity_starts = result.get('snapshot_entity_prefix_bytes', [])
    if len(entity_starts) != 1:
        rotation = None
    else:
        start = entity_starts[0][0]
        # Handle reconstruction tests all four wire bytes for zero before
        # extracting the entity index. A typed rotation, if any, occurs there.
        window = body[start:start+160]
        rotation = None
        for index, _ in section_match(window, ('i32.const 24', 'i32.shl', 'i32.or', None, 'i32.eqz')):
            for cursor, _ in section_match(window[index:index+54], (None, 'i32.shl', None, None,
                                                                    'i32.shr_u', 'i32.or')):
                left = _constant(window, index+cursor)
                right = _constant(window, index+cursor+3)
                if left is not None and right is not None and left+right == 32:
                    rotation = right
            if rotation is None and 'i32.const 32767' in window[index:index+55]:
                rotation = 0
    if rotation is None:
        rotations = []
        for _, window in section_match(body, ('i32.const 15', 'i32.shl', None, None,
                                               'i32.shr_u', 'i32.or')):
            right = _constant(window, 3)
            if right is not None and 15 + right == 32:
                rotations.append(right)
        if len(set(rotations)) == 1:
            rotation = rotations[0]
    return framing, rotation


def recognize_transport(module, world, handshake):
    codec, reserved = recognize_codec(module)
    result = {'codec': codec, 'reserved': reserved, 'transport': {}}
    transport = result['transport']
    if handshake:
        transport.update(guest_hello=handshake[1], resume_hello=handshake[2])
    if world is None:
        return result, {}
    world_body = module.functions[world]
    framing, rotation = _snapshot_framing(world_body)
    transport.update(framing)
    if rotation is not None:
        result['fixedInteger'] = {'u32DecodeRotateRight': rotation}
    address, sites = _reliable_key_sites(module, world)
    if address is None:
        return result, {}
    key = module.data_at(address, 256)
    if len(set(key)) > 100:
        result.update(reliableKeyHex=key.hex(), reliableKeySha256=sha256(key).hexdigest())
    router = only(fn for fn in sites if f'call {world}' in module.functions[fn])
    sender = only(fn for fn in sites if fn not in (world, router)
                  and len(_packet_call_opcodes(module.functions[fn])) == 1)
    dispatcher = None
    if sender is not None:
        transport['client_reliable'] = _packet_call_opcodes(module.functions[sender])[0][1]
    if router is not None:
        body = module.functions[router]
        for index, labels, ranges in switches(body):
            base = _constant(body, index-2)
            if base is None or body[index-1] != 'i32.sub' or len(labels) > 20:
                continue
            world_ids, reliable_ids = [], []
            for offset, label in enumerate(labels[:-1]):
                if label == labels[-1] or label not in ranges:
                    continue
                start, end = ranges[label]
                block = body[start:end]
                if f'call {world}' in block:
                    world_ids.append(offset + base)
                if any(start <= point < end for point in sites[router]):
                    reliable_ids.append(offset + base)
                    functions = [int(op[5:]) for op in block if op.startswith('call ')]
                    dispatcher = only(fn for fn in functions if len(module.functions.get(fn, ())) > 4000)
            if len(world_ids) == len(reliable_ids) == 1:
                transport.update(world_snapshot=world_ids[0], server_reliable=reliable_ids[0])
                break
        for _, labels, _ in switches(body[:100]):
            if len(labels) <= 16 and {transport.get('world_snapshot'), transport.get('server_reliable')} <= set(range(len(labels)-1)):
                accepted = labels[transport['world_snapshot']]
                if labels[transport['server_reliable']] == accepted:
                    value = only(i for i, label in enumerate(labels[:-1]) if label not in (accepted, labels[-1]))
                    if value is not None and (not reserved or value in reserved['server_reserved']):
                        transport['disconnect'] = value
    receipt_candidates = []
    token_candidates = []
    for fn, body in module.functions.items():
        if 'i32.load8_s offset=1' in body and 'i32.load offset=28' in body:
            ops = _packet_call_opcodes(body)
            if len(ops) == 2 and body.count('i32.const 127') > 10:
                compression = only(_constant(window, 2) for _, window in
                                   section_match(body[:100], ('i32.load8_u', None, None, 'i32.ne', 'if')))
                if compression is not None:
                    receipt_candidates.append((ops[0][1], ops[1][1], compression))
        # The token is an owned native string. Its destination moves when the
        # connection object grows; the pointer/capacity and length stores still
        # refer to the same source and adjacent destinations.
        string_copy = (None, None, 'i64.load', None, None, None, 'i32.load offset=8', None)
        owns_token = any(
            (offset := memory_offset(row[3], 'i64.store')) is not None
            and memory_offset(row[7], 'i32.store') == offset + 8
            and row[0] == row[4] and row[1] == row[5]
            and row[0].startswith('local.get ') and row[1].startswith('local.get ')
            and f'i32.load8_s offset={offset+11}' in body[max(0, index-20):index]
            for index, row in section_match(body, string_copy))
        if owns_token:
            token_candidates.extend(_constant(window, 1) for _, window in section_match(
                body[:60], ('i32.load8_u', None, 'i32.ne', 'br_if 0', 'block (result i32)',
                            None, None, 'i32.le_u', 'if')))
    if receipt := only(receipt_candidates):
        transport.update(client_world_receipt=receipt[0], client_reliable_receipt=receipt[1],
                         server_compressed=receipt[2])
    if (token := only(token_candidates)) is not None:
        transport['connection_token'] = token
    if dispatcher is not None:
        # On the zero command tag path the reader skips a versioned prefix,
        # then reads a final varuint. The increment immediately before the
        # varuint is one greater than the skip alone.
        for point, _ in section_match(world_body, (f'call {dispatcher}', None, 'i32.load offset=12')):
            footer = ('br 1', 'end', 'end', None, None, None, 'i32.add', None,
                      'i32.store offset=8', 'block', None, None, 'i32.add', None,
                      None, 'i32.gt_u', 'br_if 0')
            prefix = only(size for _, row in section_match(world_body[point+1:point+60], footer)
                          if row[4] == row[10] and
                          (size := _constant(row, 5)) is not None and 0 <= size < 256
                          and _constant(row, 11) == size + 1)
            if prefix is not None:
                transport['snapshot_command_footer_prefix_bytes'] = prefix
    return result, {'router': router, 'dispatcher': dispatcher, 'sender': sender,
                    'keyAddress': address}

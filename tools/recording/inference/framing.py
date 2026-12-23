"""Transport-only bootstrap. No command dispatcher or entity field catalog."""

from collections import Counter
from struct import Struct

from ...protocol.recognizer.module import Module
from ...protocol.recognizer.transport import (
    handshake_protocol_identifier, identify_handshake, recognize_transport, snapshot_reader,
)

U32 = Struct('<I')
BITS = tuple(1 << i for i in range(8))


def frame_spec(path):
    module = Module(path)
    handshake = identify_handshake(module)
    if not handshake:
        raise ValueError('unrecognized Wasm handshake')
    world = snapshot_reader(module)
    if world is None:
        from ...protocol.recognizer.instructions import world_function
        world = world_function(module)
    transport, _ = recognize_transport(module, world, handshake)
    identity = handshake_protocol_identifier(module, handshake) or handshake[0]
    result = dict(schemaVersion=1, buildHash=handshake[0], handshakeProtocolIdentifier=identity,
                  evidence=dict(wasmSha256=module.sha256), **transport)
    if world is not None:
        from ...protocol.recognizer.entity import entity_framing
        result.update(entity_framing(module, world))
    return result


def stripped(raw):
    result = {k: raw[k] for k in ('schemaVersion', 'buildHash', 'handshakeProtocolIdentifier',
                                  'snapshotDate', 'codec', 'reserved', 'fixedInteger', 'transport',
                                  'reliableKeyHex', 'reliableKeySha256') if k in raw}
    result.update(target='frames', profile={}, clientCommands={}, clientPayloads={},
                  serverCommands={}, serverPayloads={},
                  evidence=dict(method='recording inference', wasmSha256=raw.get('evidence', {}).get('wasmSha256')))
    return result


def indexed_header(frames, spec):
    """Solve the flag differences, using deleted handles to recognize full records."""
    blocks, deleted = [], set()
    for frame in frames:
        if 'world' in frame and 'error' not in frame:
            world = frame['world']
            block = frame['logical'][world['entityOffset']:world['entityEndOffset']]
            if len(block) >= 3:
                blocks.append(block)
            deleted.update(world['deleted'])
    if len(blocks) < 32 or len(deleted) < 8:
        return
    (end, n), = Counter(b[-1] for b in blocks).most_common(1)
    (sparse, ns), = Counter(b[0] for b in blocks).most_common(1)
    (tag, nt), = Counter(b[-2] for b in blocks).most_common(1)
    if (n < .99 * len(blocks) or ns < len(blocks)/2 or nt < len(blocks)/2
            or (sparse ^ end).bit_count() != 2 or tag >= 128):
        return
    known = {spec.encode_u32(h) for h in deleted if h}
    limit = max(deleted) >> 15
    masks, lists, after = Counter(), Counter(), Counter()
    for block in blocks:
        for i in range(len(block)-6):
            byte = block[i]
            if i and block[i-1] == tag:
                after[byte] += 1
            handle = U32.unpack_from(block, i+1)[0]
            if handle in known and i + 9 < len(block):
                mask = U32.unpack_from(block, i+5)[0]
                if 0 < mask < 1 << 30 and 2 <= mask.bit_count() <= 12:
                    masks[byte] += 1
            if (block[i+6] == tag and 1 <= block[i+5] ^ tag <= 30
                    and 0 < spec.decode_u32(handle) >> 15 <= limit):
                lists[byte] += 1
    choices = []
    for skip in BITS:
        xor = sparse ^ skip
        if xor ^ end not in BITS:
            continue
        for wire, count in masks.most_common(8):
            if count < 16 or (xor ^ wire).bit_count() != 2:
                continue
            for bitmask in BITS:
                full = wire ^ bitmask ^ xor
                if full not in BITS:
                    continue
                for arriving in BITS:
                    if len({full, bitmask, arriving, skip, xor ^ end}) != 5:
                        continue
                    support = min(count, masks[wire ^ arriving])
                    listed = min(lists[xor ^ full], lists[xor ^ full ^ arriving])
                    if support < 16 or listed < 4:
                        continue
                    others = sorted((after[sparse ^ b], b) for b in BITS
                                    if b not in (full, bitmask, arriving, skip, xor ^ end))
                    extended = others[-1][1] if others[-1][0] >= max(16, 3 * others[-2][0]) else 0
                    choices.append(dict(xor_mask=xor, index_delta_end=xor ^ end, full=full,
                                        component_bitmask=bitmask, arriving=arriving,
                                        skip_component_list=skip, extended=extended))
    if len(choices) == 1:
        return dict(entityHeader=choices[0], tags=dict(xor_mask=tag, end=tag))

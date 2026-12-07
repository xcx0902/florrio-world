"""Bounded readers for known world fields and explicitly marked record candidates.

Full schemas are incomplete. Never skip an unknown field or guess the next record.
Scanning is a separate operation, and its results retain their candidate status.
"""

import math

if __package__:
    from .protocol import DecodeError, Reader
    from .versions import LEGACY, TAG_XOR_MASK, WORLD_SNAPSHOT, get_version
else:
    from protocol import DecodeError, Reader
    from versions import LEGACY, TAG_XOR_MASK, WORLD_SNAPSHOT, get_version

RARITIES = ('common', 'unusual', 'rare', 'epic', 'legendary', 'mythic', 'ultra',
            'super', 'eternal', 'unique')

# Sparse field IDs, not full-component mask bit positions. See projection-fields.json
# and combat_projection.hpp. No unknown payload is assumed to have zero length.
FIELD_TYPES = dict(LEGACY.field_types)


def read_tags(reader, maximum):
    result = []
    value = 0
    while True:
        delta = reader.varuint() ^ TAG_XOR_MASK
        if delta == 0:
            return result
        value += delta
        if value > maximum:
            raise DecodeError(f"tag {value} exceeds {maximum} at byte {reader.offset}")
        result.append(value)


def read_value(reader, kind):
    if kind == 'varuint':
        return reader.varuint()
    if kind == 'string':
        return reader.string()
    if kind == 'descriptor':
        value = reader.varuint()
        return {'type': value, 'rarity': reader.number('B')} if value else {'type': 0}
    if kind == 'pair':
        return [reader.varuint(), reader.varuint()]
    if kind == 'rgb':
        return list(reader.take(3))
    if kind == 'bytes14':
        return reader.take(14).hex()
    if kind == 'equipment':
        equipment = {}
        index = 0
        while True:
            delta = reader.varuint() ^ TAG_XOR_MASK
            if not delta:
                return equipment
            index += delta
            if not 1 <= index <= 20:
                raise DecodeError(f'equipment index {index} exceeds 1..20 at byte {reader.offset}')
            equipment[str(index)] = read_value(reader, 'descriptor')
    if kind == 'indexed_handles8':
        handles, index = {}, 0
        while True:
            delta = reader.varuint() ^ TAG_XOR_MASK
            if not delta:
                return handles
            index += delta
            if not 1 <= index <= 8:
                raise DecodeError(f'slot petal index {index} exceeds 1..8')
            handles[str(index)] = reader.number('I')
    if kind == 'status_labels':
        values, index = {}, 0
        while True:
            delta = reader.varuint() ^ TAG_XOR_MASK
            if not delta:
                return values
            index += delta
            if not 1 <= index <= 20:
                raise DecodeError(f'status label index {index} exceeds 1..20')
            present = reader.number('B')
            if present & ~1:
                raise DecodeError('unknown optional status label flag')
            if not present:
                values[str(index)] = None
                continue
            variant = reader.varuint()
            if variant in (0, 1):
                payload = read_value(reader, 'descriptor')
            elif variant in (2, 3):
                payload = reader.varuint()
                if variant == 2:
                    payload &= 255
            else:
                raise DecodeError(f'unknown status label variant {variant}')
            flags = reader.number('B')
            integer = reader.varuint()
            values[str(index)] = {'variant': variant, 'value': payload, 'flags': flags,
                                  'number': (integer >> 1) ^ -(integer & 1)}
    if kind == 'death_source':
        variant = reader.varuint()
        if variant == 0:
            return {'variant': variant, 'name': reader.string()}
        if variant == 1:
            return {'variant': variant, 'descriptor': read_value(reader, 'descriptor')}
        if variant == 2:
            return {'variant': variant, 'value': reader.varuint() & 255}
        raise DecodeError(f'unknown death-source variant {variant} at byte {reader.offset}')
    if kind == 'loot_descriptor':
        variant = reader.varuint()
        if variant == 0:
            return {'variant': variant, **read_value(reader, 'descriptor')}
        if variant == 1:
            return {'variant': variant, 'value': reader.varuint()}
        raise DecodeError(f'unknown loot-descriptor variant {variant} at byte {reader.offset}')
    if kind not in ('B', 'H', 'I', 'f', 'd'):
        raise DecodeError(f"unsupported field type {kind!r}")
    value = reader.number(kind)
    if isinstance(value, float) and not math.isfinite(value):
        raise DecodeError(f"non-finite field at byte {reader.offset}")
    return value


def world_header(data, build=None):
    reader = Reader(data)
    if reader.number('B') != WORLD_SNAPSHOT:
        raise DecodeError('not a world snapshot')
    epoch, tick, ack = (reader.varuint() for _ in range(3))
    block_bytes = reader.varuint()
    entity_end = reader.offset + block_bytes
    if entity_end > len(data):
        raise DecodeError('entity block exceeds frame')
    # Recorded official packets use this length for a larger block, not simply
    # deletedCount * 4. Do not seek over it as a deletion-section length.
    deleted_count = reader.varuint()
    skip = reader.number('B')
    if deleted_count > (entity_end - reader.offset) // 4:
        raise DecodeError('deleted handle count exceeds frame')
    deleted = [reader.number('I') for _ in range(deleted_count)]
    entity_skip = reader.number('B')
    if reader.offset > entity_end:
        raise DecodeError('entity header exceeds block')
    result = {'epoch': epoch, 'tick': tick, 'ack': ack, 'blockBytes': block_bytes,
            'deleted': deleted, 'skipBytes': [skip, entity_skip],
            'entityOffset': reader.offset, 'entityEndOffset': entity_end}
    if build is not None:
        spec = get_version(build)
        result['commandOffset'] = entity_end + spec.transport['snapshot_trailer_bytes']
    return result


def sparse_record(data, offset, field_types=None, build=None):
    spec = get_version(build)
    types = dict(spec.field_types) | (field_types or {})
    reader = Reader(data, offset)
    result = {'offset': offset, 'handle': reader.number('I'), 'fields': {},
              'boundary': 'scan-candidate'}
    result['header'] = reader.number('B')
    flags = result['header'] ^ spec.header_xor
    result['flags'] = flags
    if flags & spec.full_flag:
        raise DecodeError('not a sparse entity record')
    if flags & ~(
            spec.arriving_flag | spec.skip_components_flag | spec.component_bitmask_flag |
            spec.extended_header_flag):
        raise DecodeError('unknown sparse entity header flags')
    if not flags & spec.skip_components_flag:
        if flags & spec.component_bitmask_flag:
            result['componentMask'] = reader.number('I') & 0x3fffffff
        else:
            result['components'] = read_tags(reader, 30)
    field = 0
    try:
        while True:
            delta = reader.varuint() ^ TAG_XOR_MASK
            if not delta:
                break
            field += delta
            if field not in types:
                raise DecodeError(f"unknown sparse field {field} at byte {reader.offset}")
            result['fields'][str(field)] = read_value(reader, types[field])
    except DecodeError as error:
        result['error'] = str(error)
    result['endOffset'] = reader.offset
    return result


def _following_header(data, offset, spec):
    """Check the next header in an already bounded entity block, not its body."""
    reader = Reader(data, offset)
    handle = reader.number('I')
    result = {'offset': offset, 'handle': handle}
    if not handle:
        if reader.offset != len(data):
            raise DecodeError('entity terminator is not at the end of the bounded block')
        return result
    result['header'] = reader.number('B')
    flags = result['header'] ^ spec.header_xor
    result['flags'] = flags
    known = (spec.full_flag | spec.arriving_flag | spec.skip_components_flag |
             spec.component_bitmask_flag | spec.extended_header_flag)
    if flags & ~known or (flags & spec.full_flag and flags & spec.skip_components_flag):
        raise DecodeError('known full layout has no following record boundary')
    if not flags & spec.skip_components_flag:
        if flags & spec.component_bitmask_flag:
            result['componentMask'] = reader.number('I') & 0x3fffffff
        else:
            result['components'] = read_tags(reader, 30)
        if flags & spec.full_flag and not (result.get('componentMask') or result.get('components')):
            raise DecodeError('following full record has no components')
    if not flags & spec.full_flag:
        # A sparse header must at least have its first field tag or terminator.
        reader.varuint()
    return result


def _dec06_compound_full(data, reader, result, spec):
    """Read the confirmed f1554 compound layouts, in installation-mask order."""
    mask = result['componentMask']
    if mask & 0x8000000 and result['flags'] & spec.extended_header_flag:
        # f1554 reads optional nested values after the effect flags when header
        # bit 16 is set. Core petals use that header bit without any extra tail.
        raise DecodeError('unknown extended full effect-component schema')
    if mask & 1:
        result['styleBytes'] = list(reader.take(2))
    if mask & 2:
        flags, health, shield = reader.take(3)
        # Keep the established healthBytes contract across recording builds.
        result['healthBytes'] = [health, shield, flags]
    if mask & 4:
        radius_byte = reader.number('B')
        radius_offset = reader.offset
        radius = reader.number('f')
        if not math.isfinite(radius) or not 0 < radius < 1e6:
            raise DecodeError('invalid geometry')
        result.update(radiusOffset=radius_offset, radius=radius,
                      radiusHex=data[radius_offset:radius_offset + 4].hex(),
                      radiusByte=radius_byte)
    if mask & 8:
        # f1554 installs f849's slot separately from the visible petal entity.
        # Full updates contain all eight references; sparse field 12 updates
        # selected references using the positive-delta tag stream.
        slot = dict(counter=reader.varuint(), recharge=reader.varuint(),
                    index=reader.number('B'), health=reader.number('B'),
                    petals=[reader.number('I') for _ in range(8)],
                    flags=reader.number('B'))
        if slot['index'] >= 20 or slot['recharge'] > 65535 or slot['flags'] & ~3:
            raise DecodeError('invalid slot component')
        result['slot'] = slot
    if mask & 16:
        geometry = {name: reader.number(kind) for name, kind in spec.full_geometry
                    if name not in ('radius_flags', 'radius')}
        if not all(math.isfinite(geometry[name]) for name in ('x', 'y')):
            raise DecodeError('invalid geometry')
        result.update(geometry)
    if mask & 0x20:
        flags = reader.number('B')
        result['petal'] = read_value(reader, 'descriptor')
        result['petal']['flags'] = flags
        if result['petal']['type'] and not (
                1 <= result['petal']['type'] <= 118 and result['petal']['rarity'] < 10):
            raise DecodeError('invalid petal descriptor')
    if mask & 0x80:
        result['component8Present'] = True
    if mask & 0x100:
        result['webFlags'] = reader.number('B')
    if mask & 0x40000:
        flags = reader.number('B')
        result['mob'] = read_value(reader, 'descriptor')
        result['mob']['flags'] = flags
        if result['mob']['type'] and not (
                1 <= result['mob']['type'] <= 84 and result['mob']['rarity'] < 10):
            raise DecodeError('invalid mob descriptor')
    if mask & 0x100000:
        result['mobState'] = reader.number('B')
    if mask & 0x400000:
        result['attachedSource'] = reader.number('I')
        result['petalOwner'] = reader.number('I')
    if mask & 0x8000000:
        result['effectFlags'] = reader.number('H')
    result.update(prefixEndOffset=reader.offset, endOffset=reader.offset,
                  following=_following_header(data, reader.offset, spec),
                  followingBoundaryChecked=True)
    return result


def _4b854d78_compound_full(data, reader, result, spec):
    """Read the reviewed f1437 full layouts in the new component order."""
    mask = result['componentMask']
    if mask & (1 << 11) and result['flags'] & spec.extended_header_flag:
        raise DecodeError('unknown extended full effect-component schema')
    if mask & 1:
        radius_byte = reader.number('B')
        radius_offset = reader.offset
        radius = reader.number('f')
        if not math.isfinite(radius) or not 0 < radius < 1e6:
            raise DecodeError('invalid geometry')
        result.update(radiusOffset=radius_offset, radius=radius,
                      radiusHex=data[radius_offset:radius_offset + 4].hex(),
                      radiusByte=radius_byte)
    if mask & (1 << 2):
        flags, health, shield = reader.take(3)
        result['healthBytes'] = [health, shield, flags]
    if mask & (1 << 3):
        geometry = {name: reader.number(kind) for name, kind in spec.full_geometry
                    if name not in ('radius_flags', 'radius')}
        if not all(math.isfinite(geometry[name]) for name in ('x', 'y')):
            raise DecodeError('invalid geometry')
        result.update(geometry)
    if mask & (1 << 4):
        result['petal'] = read_value(reader, 'descriptor')
        result['petal']['flags'] = reader.number('B')
        if result['petal']['type'] and not (
                1 <= result['petal']['type'] <= 118 and result['petal']['rarity'] < 10):
            raise DecodeError('invalid petal descriptor')
    if mask & (1 << 5):
        slot = dict(index=reader.number('B'), recharge=reader.varuint(),
                    health=reader.number('B'),
                    petals=[reader.number('I') for _ in range(8)],
                    counter=reader.varuint(), flags=reader.number('B'))
        if slot['index'] >= 20 or slot['recharge'] > 65535 or slot['flags'] & ~3:
            raise DecodeError('invalid slot component')
        result['slot'] = slot
    if mask & (1 << 6):
        flags, layer = reader.take(2)
        # The public reader contract is [layer, flags] across builds.
        result['styleBytes'] = [layer, flags]
    if mask & (1 << 8):
        result['mobState'] = reader.number('B')
    if mask & (1 << 10):
        result['mob'] = read_value(reader, 'descriptor')
        result['mob']['flags'] = reader.number('B')
        if result['mob']['type'] and not (
                1 <= result['mob']['type'] <= 84 and result['mob']['rarity'] < 10):
            raise DecodeError('invalid mob descriptor')
    if mask & (1 << 11):
        result['effectFlags'] = reader.number('H')
    if mask & (1 << 13):
        result['webFlags'] = reader.number('B')
    if mask & (1 << 18):
        result['component19Present'] = True
    if mask & (1 << 27):
        result['attachedSource'] = reader.number('I')
        result['petalOwner'] = reader.number('I')
    result.update(prefixEndOffset=reader.offset, endOffset=reader.offset,
                  following=_following_header(data, reader.offset, spec),
                  followingBoundaryChecked=True)
    return result


def full_record(data, offset, build=None):
    """Read known full layouts/prefixes; retain exact offsets.

    The fixed installation mask and delta installation IDs are recorded separately.
    In f2095 the mob installer f1234 is mask bit 15; it is called component 14
    by the sparse field documentation. These numbering schemes must not be mixed.
    Confirmed compound layouts require a following header or final zero handle;
    callers must bound data to the entity block before invoking this reader.
    """
    spec = get_version(build)
    reader = Reader(data, offset)
    handle = reader.number('I')
    header = reader.number('B')
    flags = header ^ spec.header_xor
    if not flags & spec.full_flag or flags & spec.skip_components_flag or not handle:
        raise DecodeError('not an independently readable full record')
    dec04 = spec.full_layout == 'dec04'
    if flags & ~(spec.full_flag | spec.arriving_flag | spec.component_bitmask_flag |
                             spec.extended_header_flag):
        raise DecodeError('unknown full entity header flags')
    if flags & spec.component_bitmask_flag:
        mask = reader.number('I') & 0x3fffffff
        if spec.full_layout != 'nov30' and mask not in spec.full_masks:
            raise DecodeError('unknown full component bitmask schema')
        # Only a known prefix with no unknown earlier component is readable.
        if spec.full_layout == 'nov30' and mask & 0xffff not in spec.full_masks:
            raise DecodeError('unknown full component prefix')
    else:
        components = read_tags(reader, 30)
        if spec.full_layout != 'nov30':
            mask = sum(1 << (value - 1) for value in components)
            if mask not in spec.full_masks:
                raise DecodeError('unknown full delta-component schema')
        elif tuple(components) != spec.full_components:
            raise DecodeError('unknown full delta-component schema')
        else:
            mask = spec.full_geometry_mask
    if dec04 and mask & 0x1000 and flags & spec.extended_header_flag:
        # The effect component's extended full payload includes optional nested
        # values. Its basic two-byte form must not silently consume that layout.
        raise DecodeError('unknown extended full effect-component schema')
    result = {'offset': offset, 'handle': handle, 'header': header, 'flags': flags,
              'componentMask': mask, 'boundary': 'scan-candidate'}
    if spec.full_layout == 'dec06' and mask != spec.full_geometry_mask:
        return _dec06_compound_full(data, reader, result, spec)
    if spec.full_layout == '4b854d78' and mask != spec.full_geometry_mask:
        return _4b854d78_compound_full(data, reader, result, spec)
    if mask == spec.full_geometry_mask:
        geometry = {}
        for name, kind in spec.full_geometry:
            if name == 'radius':
                radius_offset = reader.offset
            geometry[name] = reader.number(kind)
        radius_byte, radius = geometry['radius_flags'], geometry['radius']
    else:
        radius_offset = reader.offset + 1
        radius_byte, radius = reader.number('B'), reader.number('f')
    if dec04 and mask != spec.full_geometry_mask:
        # f1434 full order differs from the legacy reader: descriptor, health
        # and style precede the transform. Sparse field IDs are not mask bits.
        if mask & 4:
            result['petal'] = read_value(reader, 'descriptor')
            result['petal']['flags'] = reader.number('B')
            if result['petal']['type'] and not (
                    1 <= result['petal']['type'] <= 118 and result['petal']['rarity'] < 10):
                raise DecodeError('invalid petal descriptor')
        if mask & 8:
            result['healthBytes'] = list(reader.take(3))
        if mask & 0x20:
            result['styleBytes'] = list(reader.take(2))
    if mask != spec.full_geometry_mask:
        # Historical compound layouts insert other components between radius
        # and transform. Their bounded readers above remain build-specific.
        geometry = {name: reader.number(kind) for name, kind in spec.full_geometry
                    if name not in ('radius_flags', 'radius')}
    parent, x, y, angle = (geometry[name] for name in ('parent', 'x', 'y', 'angle'))
    if not (0 < radius < 1e6 and all(math.isfinite(v) for v in (radius, x, y))):
        raise DecodeError('invalid geometry')
    result.update(radiusOffset=radius_offset, radius=radius,
                  radiusHex=data[radius_offset:radius_offset + 4].hex(),
                  radiusByte=radius_byte, parent=parent, x=x, y=y, angle=angle)
    if mask == spec.full_geometry_mask:
        result.update(prefixEndOffset=reader.offset, endOffset=reader.offset)
        return result
    if dec04:
        if mask & 0x80:
            # f1968 installs f1218 at entity+88; f1434 reads its flags byte
            # and varuint discriminator after the transform, before owner links.
            result['projectile'] = {'flags': reader.number('B'), 'type': reader.varuint()}
        if mask & 0x100:
            result['mobState'] = reader.number('B')
        if mask & 0x400:
            result['petalOwner'] = reader.number('I')
            result['attachedSource'] = reader.number('I')
        if mask & 0x1000:
            result['effectFlags'] = reader.number('H')
        if mask & 0x4000:
            result['mob'] = read_value(reader, 'descriptor')
            result['mob']['flags'] = reader.number('B')
            if result['mob']['type'] and not (
                    1 <= result['mob']['type'] <= 84 and result['mob']['rarity'] < 10):
                raise DecodeError('invalid mob descriptor')
        if mask & 0x800000:
            # f1429 installs entity+104. f1434 reads one handle after the mob
            # descriptor; observed segmented bodies link to the preceding part.
            result['segmentLeader'] = reader.number('I')
        result.update(prefixEndOffset=reader.offset, endOffset=reader.offset)
        if mask != spec.full_geometry_mask:
            result['following'] = _following_header(data, reader.offset, spec)
            result['followingBoundaryChecked'] = True
        return result
    if mask & 0x20:
        # f1068's full reader consumes three bytes (unlike sparse fields 28/29).
        result['healthBytes'] = list(reader.take(3))
    if mask & 0x40:
        result['styleBytes'] = list(reader.take(2))
    if mask & 0x80:
        # f2085 installs a marker only; it has no serialized full payload.
        result['component8Present'] = True
    if mask & 0x4000:
        result['linkedEntity'] = reader.number('I')
    if mask & 0x8000:
        result['mob'] = read_value(reader, 'descriptor')
        result['mob']['flags'] = reader.number('B')
        if not (1 <= result['mob']['type'] <= 84 and result['mob']['rarity'] < 10):
            raise DecodeError('invalid mob descriptor')
    result['prefixEndOffset'] = reader.offset
    # Recorded mob full layouts. Retain the tail opaquely; its length is checked
    # against the following record rather than assigning unconfirmed semantics.
    suffix_bytes = {0x024080ea: 10, 0x0240806a: 10,
                    0x02c0806a: 11, 0x02c0c06a: 11}.get(mask)
    if suffix_bytes is not None:
        result['opaqueSuffixHex'] = reader.take(suffix_bytes).hex()
        result['endOffset'] = reader.offset
        following = Reader(data, reader.offset)
        next_handle = following.number('I')
        if next_handle and following.number('B') not in (10, 24, 25, 26, 57, 58, 89, 121):
            raise DecodeError('known mob layout has no following record boundary')
        result['followingBoundaryChecked'] = True
    elif mask == 0x000a:
        result['endOffset'] = reader.offset
    return result


def scan_records(data, handles=(), field_types=None, build=None):
    """Search only the snapshot entity area; never scan compressed or auth bytes."""
    spec = get_version(build)
    header = world_header(data, spec)
    data = data[:header['entityEndOffset']]
    wanted = set(handles)
    records = []
    start = header['entityOffset']
    if spec.full_layout != 'nov30':
        full_headers = {spec.header_xor ^ (spec.full_flag | arriving | bitmask | extended)
                        for arriving in (0, spec.arriving_flag)
                        for bitmask in (0, spec.component_bitmask_flag)
                        for extended in (0, spec.extended_header_flag)}
        sparse_headers = {spec.header_xor ^ (arriving | skip | bitmask | extended)
                          for arriving in (0, spec.arriving_flag)
                          for skip in (0, spec.skip_components_flag)
                          for bitmask in (0, spec.component_bitmask_flag)
                          for extended in (0, spec.extended_header_flag)}
    else:
        full_headers = (25, 57, 89, 121)
        sparse_headers = (10, 24, 26, 58)
    for offset in range(start, len(data) - 8):
        wire_header = data[offset + 4]
        if wire_header not in full_headers:
            continue
        try:
            record = full_record(data, offset, spec)
            if not wanted or record['handle'] in wanted:
                records.append(record)
        except DecodeError:
            pass
    # Sparse search requires an explicit full handle; do not scan for arbitrary
    # headers in floats/strings and present the resulting coincidences as records.
    for handle in wanted:
        needle = handle.to_bytes(4, 'little')
        offset = data.find(needle, start)
        while offset >= 0:
            if offset + 5 < len(data) and data[offset + 4] in sparse_headers:
                try:
                    records.append(sparse_record(data, offset, field_types, spec))
                except DecodeError:
                    pass
            offset = data.find(needle, offset + 4)
    return header, sorted(records, key=lambda record: record['offset'])

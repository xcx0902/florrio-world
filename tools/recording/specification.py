"""Validated, immutable recording specifications independently of the archive."""

from dataclasses import dataclass
import hashlib
import json
import re
import struct
from types import MappingProxyType
from weakref import WeakValueDictionary

_external_specs = WeakValueDictionary()
WIRE_TYPES = frozenset({
    'B', 'H', 'I', 'f', 'd', 'varuint', 'string', 'descriptor', 'rgb', 'pair',
    'bytes4', 'bytes14', 'equipment', 'indexed_handles8', 'death_source', 'loot_descriptor',
    'status_labels', 'indexed_bytes', 'indexed_u32', 'indexed_varuint', 'indexed_string',
    'indexed_varuint64', 'indexed_optional_string',
    'indexed_strings100', 'indexed_u32_100', 'indexed_u8_100', 'indexed_varuint100',
    'indexed_strings4', 'indexed_u32_4', 'indexed_u8_4',
    'optional_string', 'optional_string_pair',
    'assembler_offer', 'indexed_u64_119', 'shop_offers',
})
GEOMETRY_TYPES = {'radius_flags': 'B', 'radius': 'f', 'parent': 'I',
                  'x': 'f', 'y': 'f', 'angle': 'H'}
CODEC_MEMBERS = (
    'multiplier', 'increment', 'modulus', 'client_tx_initial', 'client_rx_initial',
    'client_permutation_seed', 'server_permutation_seed', 'client_rounds_modulus',
    'server_rounds_modulus', 'body_key_bytes',
)
TRANSPORT_MEMBERS = (
    'world_snapshot', 'server_reliable', 'server_compressed', 'client_reliable',
    'guest_hello', 'resume_hello', 'connection_token', 'disconnect',
    'client_world_receipt', 'client_reliable_receipt', 'snapshot_trailer_bytes',
    'snapshot_entity_prefix_bytes', 'snapshot_deletion_prefix_bytes',
)
HEADER_MEMBERS = ('xor_mask', 'full', 'arriving', 'skip_component_list',
                  'component_bitmask', 'extended')
COMMAND_WIRE_TYPES = WIRE_TYPES | {'blob', 'packed_bool', 'optional_u16'}


def _freeze(value):
    if isinstance(value, dict):
        return MappingProxyType({key: _freeze(item) for key, item in value.items()})
    if isinstance(value, list):
        return tuple(_freeze(item) for item in value)
    return value


@dataclass(frozen=True)
class BuildSpec:
    build_hash: str
    handshake_protocol_identifier: str
    snapshot_date: str | None
    multiplier: int
    increment: int
    modulus: int
    initial_states: tuple
    permutation_seeds: tuple
    permutation_reserved: tuple
    reserved_opcodes: tuple
    round_moduli: tuple
    body_key_bytes: int
    u32_decode_rotate_right: int
    reliable_key: bytes
    header_xor: int | None
    full_flag: int | None
    arriving_flag: int | None
    skip_components_flag: int | None
    component_bitmask_flag: int | None
    extended_header_flag: int | None
    index_delta_end: int | None
    full_components: tuple
    full_geometry_mask: int
    full_layout: str
    full_masks: frozenset
    full_geometry: tuple
    full_component_readers: tuple
    full_mask_readers: object
    transport: object
    server_compressed_opcode: int
    tags: object
    profile: object
    field_types: object
    field_names: object
    entity_fields: object
    client_commands: object
    server_commands: object
    client_payloads: object
    server_payloads: object
    unnamed_client_payloads: object
    unnamed_server_payloads: object

    def encode_u32(self, value):
        shift = self.u32_decode_rotate_right
        return ((value << shift) | (value >> ((32 - shift) % 32))) & 0xffffffff

    def decode_u32(self, value):
        shift = self.u32_decode_rotate_right
        return ((value >> shift) | (value << ((32 - shift) % 32))) & 0xffffffff

    def command_names(self, direction):
        if direction == 'client-to-server':
            return {number: name for name, number in self.client_commands.items()}
        if direction == 'server-to-client':
            return {number: name for name, number in self.server_commands.items()}
        raise ValueError(f'unknown direction {direction!r}')


def parse_build_spec(raw, path):
    codec, reserved = raw['codec'], raw['reserved']
    header = raw.get('entityHeader', {})
    full = raw.get('fullGeometry', {})
    key = bytes.fromhex(raw['reliableKeyHex'])
    if len(key) != 256 or hashlib.sha256(key).hexdigest() != raw['reliableKeySha256']:
        raise ValueError(f'invalid reliable key in {path}')
    fields = {name: (field['id'], field['type'])
              for name, field in raw.get('entityFields', {}).items()}
    types = {int(identity): kind
             for identity, kind in raw.get('unnamedFieldTypes', {}).items()}
    if set(types).intersection(identity for identity, _ in fields.values()):
        raise ValueError(f'duplicate protocol field ID in {path}')
    types.update(fields.values())
    for name in ('clientCommands', 'serverCommands'):
        ids = list(raw[name].values())
        if len(set(ids)) != len(ids):
            raise ValueError(f'duplicate protocol command ID in {path}')
    if len({identity for identity, _ in fields.values()}) != len(fields):
        raise ValueError(f'duplicate protocol field ID in {path}')
    transport = dict(raw['transport'])
    # Frozen historical specifications predate this explicit byte count.
    transport.setdefault('snapshot_trailer_bytes', 1)
    transport.setdefault('snapshot_entity_prefix_bytes', 1)
    transport.setdefault('snapshot_deletion_prefix_bytes', 1)
    compressed_opcode = transport.pop('server_compressed', 2)
    rotation = raw.get('fixedInteger', {}).get('u32DecodeRotateRight', 0)
    if type(rotation) is not int or not 0 <= rotation < 32:
        raise ValueError(f'invalid fixed u32 rotation in {path}')
    return BuildSpec(
        build_hash=raw['buildHash'], snapshot_date=raw['snapshotDate'],
        handshake_protocol_identifier=raw.get('handshakeProtocolIdentifier', raw['buildHash']),
        multiplier=codec['multiplier'], increment=codec['increment'], modulus=codec['modulus'],
        initial_states=(codec['client_tx_initial'], codec['client_rx_initial']),
        permutation_seeds=(codec['client_permutation_seed'], codec['server_permutation_seed']),
        permutation_reserved=tuple(tuple(reserved[f'{side}_reserved_permutation_order'])
                                   for side in ('client', 'server')),
        reserved_opcodes=tuple(tuple(reserved[f'{side}_reserved']) for side in ('client', 'server')),
        round_moduli=(codec['client_rounds_modulus'], codec['server_rounds_modulus']),
        body_key_bytes=codec['body_key_bytes'], reliable_key=key,
        u32_decode_rotate_right=rotation,
        header_xor=header.get('xor_mask'), full_flag=header.get('full'), arriving_flag=header.get('arriving'),
        skip_components_flag=header.get('skip_component_list'),
        component_bitmask_flag=header.get('component_bitmask'), extended_header_flag=header.get('extended'),
        index_delta_end=header.get('index_delta_end'),
        full_components=tuple(full.get('components', ())),
        full_geometry_mask=full.get('componentMask', 0),
        full_layout=full.get('layout', raw['buildHash'][:8]),
        full_masks=frozenset(full.get('acceptedMasks', ())),
        full_geometry=tuple((member['name'], member['type'])
                            for member in full.get('members', ())),
        full_component_readers=_freeze(raw.get('fullComponentReaders', [])),
        full_mask_readers=_freeze({(row['mask'], row['extended']): row
                                   for row in raw.get('fullMaskReaders', [])}),
        transport=_freeze(transport), server_compressed_opcode=compressed_opcode,
        tags=_freeze(raw.get('tags', {})), profile=_freeze(raw['profile']),
        field_types=_freeze(types), entity_fields=_freeze(fields),
        field_names=_freeze({identity: name for name, (identity, _) in fields.items()}),
        client_commands=_freeze(raw['clientCommands']), server_commands=_freeze(raw['serverCommands']),
        client_payloads=_freeze(raw['clientPayloads']), server_payloads=_freeze(raw['serverPayloads']),
        unnamed_client_payloads=_freeze({int(key): value
                                         for key, value in raw.get('unnamedClientPayloads', {}).items()}),
        unnamed_server_payloads=_freeze({int(key): value
                                         for key, value in raw.get('unnamedServerPayloads', {}).items()}),
    )


def _validate_recording_spec(raw):
    def object_at(value, label):
        if not isinstance(value, dict):
            raise ValueError(f'{label} must be an object')
        return value

    def integer(value, label, minimum=0, maximum=0xffffffff):
        if type(value) is not int or not minimum <= value <= maximum:
            raise ValueError(f'{label} must be an integer within {minimum}..{maximum}')

    def members(group, keys, minimum=0, maximum=0xffffffff):
        values = object_at(raw.get(group), group)
        for key in keys:
            integer(values.get(key), f'{group}.{key}', minimum, maximum)
        return values

    def numeric_key(value, label, minimum=0):
        if not isinstance(value, str) or not re.fullmatch('0|[1-9][0-9]{0,9}', value):
            raise ValueError(f'invalid numeric key {label}.{value}')
        integer(int(value), f'{label}.{value}', minimum)

    def payload_types(value, label):
        if not isinstance(value, list) or any(
                not isinstance(kind, str) or kind not in COMMAND_WIRE_TYPES for kind in value):
            raise ValueError(f'invalid {label}')

    object_at(raw, 'protocol specification')
    integer(raw.get('schemaVersion'), 'schemaVersion', 1, 1)
    identity = raw.get('buildHash')
    if not isinstance(identity, str) or not re.fullmatch('[a-f0-9]{40}', identity):
        raise ValueError('buildHash must contain 40 lowercase hexadecimal digits')
    protocol_identifier = raw.get('handshakeProtocolIdentifier', identity)
    if (not isinstance(protocol_identifier, str) or
            not re.fullmatch('[A-Za-z0-9_-]{1,128}', protocol_identifier)):
        raise ValueError('handshakeProtocolIdentifier must be a bounded ASCII identifier')
    codec = members('codec', CODEC_MEMBERS)
    integer(codec['modulus'], 'codec.modulus', 2)
    for key in ('client_rounds_modulus', 'server_rounds_modulus', 'body_key_bytes'):
        integer(codec[key], f'codec.{key}', 1, 255)
    transport = members('transport', TRANSPORT_MEMBERS[:-3], 0, 99)
    members('transport', TRANSPORT_MEMBERS[-3:], 0, 255)
    if 'snapshot_command_footer_prefix_bytes' in transport:
        integer(transport['snapshot_command_footer_prefix_bytes'],
                'transport.snapshot_command_footer_prefix_bytes', 0, 255)
    if type(transport.get('server_reliable_receipt', False)) is not bool:
        raise ValueError('transport.server_reliable_receipt must be a boolean')
    reserved = object_at(raw.get('reserved'), 'reserved')
    for side in ('client', 'server'):
        keys = f'{side}_reserved', f'{side}_reserved_permutation_order'
        for key in keys:
            values = reserved.get(key)
            if not isinstance(values, list):
                raise ValueError(f'reserved.{key} must be an array')
            for value in values:
                integer(value, f'reserved.{key}', 0, 99)
            if len(set(values)) != len(values):
                raise ValueError(f'reserved.{key} has duplicate opcodes')
        if set(reserved[keys[0]]) != set(reserved[keys[1]]):
            raise ValueError(f'{side} permutation pins and reserved opcodes differ')
    if transport['guest_hello'] not in reserved['client_reserved']:
        raise ValueError('guest hello opcode must bypass the client permutation')
    for opcodes in (('world_snapshot', 'server_reliable', 'server_compressed',
                     'connection_token', 'disconnect'),
                    ('client_reliable', 'guest_hello', 'resume_hello',
                     'client_world_receipt', 'client_reliable_receipt')):
        if len({transport[key] for key in opcodes}) != len(opcodes):
            raise ValueError(f'duplicate transport opcodes among {", ".join(opcodes)}')
    members('fixedInteger', ('u32DecodeRotateRight',), 0, 31)
    if raw.get('target', 'all') not in ('all', 'frames'):
        raise ValueError('invalid recognition target')
    for side in ('client', 'server'):
        names = object_at(raw.get(f'{side}Commands'), f'{side}Commands')
        for name, value in names.items():
            integer(value, f'{side}Commands.{name}')
        for name, payload in object_at(raw.get(f'{side}Payloads'), f'{side}Payloads').items():
            if name not in names:
                raise ValueError(f'invalid {side}Payloads.{name}')
            payload_types(payload, f'{side}Payloads.{name}')
        numeric = f'unnamed{side.title()}Payloads'
        for key, payload in object_at(raw.get(numeric, {}), numeric).items():
            numeric_key(key, numeric)
            if int(key) in names.values():
                raise ValueError(f'duplicate {side} command ID {key}')
            payload_types(payload, f'{numeric}.{key}')
    for name, value in object_at(raw.get('profile'), 'profile').items():
        integer(value, f'profile.{name}')
    if raw.get('target') == 'frames':
        if any(group in raw for group in ('entityFields', 'unnamedFieldTypes', 'entityHeader',
                                           'entityComponents', 'fullComponentReaders', 'fullMaskReaders',
                                           'fullGeometry', 'tags')):
            raise ValueError('frames target cannot include entity layouts')
        return
    tags = members('tags', ('xor_mask', 'end'))
    if tags['xor_mask'] != tags['end']:
        raise ValueError('tags.end must decode to zero delta')
    header = members('entityHeader', HEADER_MEMBERS, 0, 255)
    flags = [header[name] for name in HEADER_MEMBERS[1:] if header[name]]
    if 'index_delta_end' in header:
        integer(header['index_delta_end'], 'entityHeader.index_delta_end', 1, 255)
        flags.append(header['index_delta_end'])
    if (not all(header[name] for name in HEADER_MEMBERS[1:-1]) or len(set(flags)) != len(flags)
            or any(flag & (flag - 1) for flag in flags)):
        raise ValueError('entityHeader flags must be distinct single bits')
    fields = object_at(raw.get('entityFields'), 'entityFields')
    for name, value in fields.items():
        field = object_at(value, f'entityFields.{name}')
        integer(field.get('id'), f'entityFields.{name}.id', 1)
        if not isinstance(field.get('type'), str) or field['type'] not in WIRE_TYPES:
            raise ValueError(f'invalid entityFields.{name}.type')
    for field, kind in object_at(raw.get('unnamedFieldTypes'), 'unnamedFieldTypes').items():
        numeric_key(field, 'unnamedFieldTypes', 1)
        if not isinstance(kind, str) or kind not in WIRE_TYPES:
            raise ValueError(f'invalid unnamedFieldTypes.{field}')
    components = object_at(raw.get('entityComponents'), 'entityComponents')
    for name, value in components.items():
        integer(value, f'entityComponents.{name}', 1, 30)
    if len(set(components.values())) != len(components):
        raise ValueError('duplicate entity component ID')
    full = object_at(raw.get('fullGeometry'), 'fullGeometry')
    if full:
        ids = full.get('components')
        if (not isinstance(ids, list) or len(ids) != 2
                or any(type(value) is not int or not 1 <= value <= 30 for value in ids)
                or ids[0] >= ids[1] or set(ids) != {components.get('radius'), components.get('transform')}):
            raise ValueError('invalid fullGeometry.components')
        mask = sum(1 << (value - 1) for value in ids)
        if (full.get('componentMask') != mask or full.get('acceptedMasks') != [mask]
                or full.get('layout') != identity[:8]):
            raise ValueError('invalid fullGeometry mask or layout for an extracted specification')
        entries = full.get('members')
        if (not isinstance(entries, list) or len(entries) != len(GEOMETRY_TYPES)
                or not all(isinstance(row, dict) and isinstance(row.get('name'), str) for row in entries)
                or {row.get('name'): row.get('type') for row in entries} != GEOMETRY_TYPES):
            raise ValueError('invalid fullGeometry.members')
    masks = raw.get('fullMaskReaders', [])
    if not isinstance(masks, list):
        raise ValueError('fullMaskReaders must be an array')
    keys = set()
    kinds = GEOMETRY_TYPES | {'position_0': 'f', 'position_1': 'f'}
    for row in masks:
        object_at(row, 'fullMaskReaders entry')
        integer(row.get('mask'), 'fullMaskReaders.mask', 1, (1 << 30) - 1)
        integer(row.get('byteLength'), 'fullMaskReaders.byteLength', 1, 128)
        if type(row.get('extended')) is not bool or not isinstance(row.get('members'), list):
            raise ValueError('invalid fullMaskReaders entry')
        key = row['mask'], row['extended']
        if key in keys:
            raise ValueError('duplicate full mask reader')
        keys.add(key)
        names, occupied = set(), set()
        for entry in row['members']:
            member = object_at(entry, 'fullMaskReaders member')
            name, kind, offset = member.get('name'), member.get('type'), member.get('offset')
            if not isinstance(name, str) or name in names or name not in kinds or kinds[name] != kind:
                raise ValueError('invalid full mask member')
            names.add(name)
            size = struct.calcsize('<' + kind)
            integer(offset, 'full mask offset', 0, row['byteLength'] - size)
            span = range(offset, offset + size)
            if occupied.intersection(span):
                raise ValueError('overlapping full mask members')
            occupied.update(span)
    readers = raw.get('fullComponentReaders', [])
    if not isinstance(readers, list):
        raise ValueError('fullComponentReaders must be an array')
    seen_components, seen_members = set(), set()
    for value in readers:
        row = object_at(value, 'fullComponentReaders entry')
        identity = row.get('id')
        integer(identity, 'fullComponentReaders.id', 1, 30)
        if identity in seen_components:
            raise ValueError(f'duplicate full component reader ID {identity}')
        seen_components.add(identity)
        if type(row.get('withoutExtended', False)) is not bool:
            raise ValueError('fullComponentReaders.withoutExtended must be a boolean')
        entries = row.get('members')
        if not isinstance(entries, list) or (not entries and identity != components.get('marker')):
            raise ValueError('only a recognized marker may have an empty full component layout')
        for entry in entries:
            member = object_at(entry, 'fullComponentReaders member')
            name, kind = member.get('name'), member.get('type')
            if not isinstance(name, str) or not name or name in seen_members:
                raise ValueError('invalid or repeated full component member name')
            seen_members.add(name)
            if not isinstance(kind, str) or kind not in WIRE_TYPES:
                raise ValueError(f'invalid full member type for {name}')
            if name in GEOMETRY_TYPES and (kind != GEOMETRY_TYPES[name] or 'count' in member):
                raise ValueError(f'invalid full geometry member {name}')
            if 'count' in member:
                integer(member['count'], f'full component member {name}.count', 1, 255)
    if ('radius' in seen_members) != ('radius_flags' in seen_members):
        raise ValueError('full component layout must pair radius with radius_flags')
    for descriptor in ('petal', 'mob'):
        if f'{descriptor}_descriptor' in seen_members and f'{descriptor}_flags' not in seen_members:
            raise ValueError(f'full component layout is missing {descriptor}_flags')


def recording_spec(raw, source='<Wasm recognition>'):
    """Admit an explicit offline spec without registering its hash globally."""
    _validate_recording_spec(raw)
    normalized = dict(raw)
    normalized.setdefault('snapshotDate', None)
    if raw.get('target') == 'frames':
        normalized.update(entityFields={}, unnamedFieldTypes={}, entityHeader={}, tags={}, fullGeometry={})
    if not normalized['fullGeometry']:
        normalized['fullGeometry'] = dict(components=[], componentMask=0,
                                          layout=raw['buildHash'][:8], acceptedMasks=[], members=[])
    spec = parse_build_spec(normalized, source)
    _external_specs[id(spec)] = spec
    return spec


def load_recording_spec(path):
    return recording_spec(json.loads(path.read_text()), path)


def is_recording_spec(spec):
    return _external_specs.get(id(spec)) is spec

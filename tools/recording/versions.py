"""Immutable recording build views over the shared protocol specifications.

No codec/key/opcode/layout numbers belong here. The application, native wire
binding and recording readers all select facts from protocol/builds/*.json.
Low-level readers still require an explicit registered build.
"""
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
from types import MappingProxyType

ROOT = Path(__file__).resolve().parents[2]


def _freeze(value):
    if isinstance(value, dict):
        return MappingProxyType({key: _freeze(item) for key, item in value.items()})
    if isinstance(value, list):
        return tuple(_freeze(item) for item in value)
    return value


@dataclass(frozen=True)
class BuildSpec:
    build_hash: str
    snapshot_date: str
    multiplier: int
    increment: int
    modulus: int
    initial_states: tuple
    permutation_seeds: tuple
    permutation_reserved: tuple
    reserved_opcodes: tuple
    round_moduli: tuple
    body_key_bytes: int
    reliable_key: bytes
    header_xor: int
    full_flag: int
    arriving_flag: int
    skip_components_flag: int
    component_bitmask_flag: int
    extended_header_flag: int
    full_components: tuple
    full_geometry_mask: int
    full_layout: str
    full_masks: frozenset
    full_geometry: tuple
    transport: object
    tags: object
    profile: object
    field_types: object
    entity_fields: object
    client_commands: object
    server_commands: object
    client_payloads: object
    server_payloads: object

    def command_names(self, direction):
        if direction == 'client-to-server':
            return {number: name for name, number in self.client_commands.items()}
        if direction == 'server-to-client':
            return {number: name for name, number in self.server_commands.items()}
        raise ValueError(f'unknown direction {direction!r}')



def _load(path):
    raw = json.loads(path.read_text())
    if raw['schemaVersion'] != 1 or path.stem != raw['buildHash'][:8]:
        raise ValueError(f'invalid protocol specification {path}')
    codec, reserved, header, full = (raw[name] for name in
                                    ('codec', 'reserved', 'entityHeader', 'fullGeometry'))
    key = bytes.fromhex(raw['reliableKeyHex'])
    if len(key) != 256 or hashlib.sha256(key).hexdigest() != raw['reliableKeySha256']:
        raise ValueError(f'invalid reliable key in {path}')
    fields = {name: (field['id'], field['type']) for name, field in raw['entityFields'].items()}
    types = {int(identity): kind for identity, kind in raw['unnamedFieldTypes'].items()}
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
    return BuildSpec(
        build_hash=raw['buildHash'], snapshot_date=raw['snapshotDate'],
        multiplier=codec['multiplier'], increment=codec['increment'], modulus=codec['modulus'],
        initial_states=(codec['client_tx_initial'], codec['client_rx_initial']),
        permutation_seeds=(codec['client_permutation_seed'], codec['server_permutation_seed']),
        permutation_reserved=tuple(tuple(reserved[f'{side}_reserved_permutation_order'])
                                   for side in ('client', 'server')),
        reserved_opcodes=tuple(tuple(reserved[f'{side}_reserved']) for side in ('client', 'server')),
        round_moduli=(codec['client_rounds_modulus'], codec['server_rounds_modulus']),
        body_key_bytes=codec['body_key_bytes'], reliable_key=key,
        header_xor=header['xor_mask'], full_flag=header['full'], arriving_flag=header['arriving'],
        skip_components_flag=header['skip_component_list'],
        component_bitmask_flag=header['component_bitmask'], extended_header_flag=header['extended'],
        full_components=tuple(full['components']), full_geometry_mask=full['componentMask'],
        full_layout=full['layout'], full_masks=frozenset(full['acceptedMasks']),
        full_geometry=tuple((member['name'], member['type']) for member in full['members']),
        transport=_freeze(transport), tags=_freeze(raw['tags']), profile=_freeze(raw['profile']),
        field_types=_freeze(types), entity_fields=_freeze(fields),
        client_commands=_freeze(raw['clientCommands']), server_commands=_freeze(raw['serverCommands']),
        client_payloads=_freeze(raw['clientPayloads']), server_payloads=_freeze(raw['serverPayloads']),
    )


_specs = tuple(_load(path) for path in sorted((ROOT / 'protocol/builds').glob('*.json')))
BUILDS = MappingProxyType({spec.build_hash: spec for spec in _specs})
if len(BUILDS) != len(_specs):
    raise ValueError('duplicate protocol build hash')
# Historical names identify exact frozen builds, including when another build
# is observed on the same date.
NOV30, DEC04, DEC06 = (BUILDS[build] for build in (
    'b7216fcfdce20df7d438dec9bec4a7284e66f6f3',
    '367f7f58cf1d58cdab9c5375804f83d84adb471f',
    '8446a53529c8f53465a40f7f69c48cf565c97db0'))
BUILD_2026_11_30, BUILD_2026_12_04, BUILD_2026_12_06 = (spec.build_hash for spec in (NOV30, DEC04, DEC06))
LEGACY, LEGACY_BUILD = NOV30, NOV30.build_hash
CURRENT_BUILD = json.loads((ROOT / 'data/client.json').read_text())['build']
CURRENT = BUILDS[CURRENT_BUILD]

# Compatibility exports: views, never independent copies of version facts.
LEGACY_FIELD_TYPES = NOV30.field_types
NOV30_ENTITY_FIELDS = NOV30.entity_fields
DEC04_ENTITY_FIELDS, DEC04_FIELD_TYPES = DEC04.entity_fields, DEC04.field_types
DEC06_ENTITY_FIELDS, DEC06_FIELD_TYPES = DEC06.entity_fields, DEC06.field_types
CURRENT_ENTITY_FIELDS, CURRENT_FIELD_TYPES = CURRENT.entity_fields, CURRENT.field_types
NOV30_CLIENT_COMMANDS, NOV30_SERVER_COMMANDS = NOV30.client_commands, NOV30.server_commands
DEC04_CLIENT_COMMANDS, DEC04_SERVER_COMMANDS = DEC04.client_commands, DEC04.server_commands
DEC06_CLIENT_COMMANDS, DEC06_SERVER_COMMANDS = DEC06.client_commands, DEC06.server_commands
CLIENT_PAYLOADS, SERVER_PAYLOADS = CURRENT.client_payloads, CURRENT.server_payloads
GUEST_HELLO = CURRENT.transport['guest_hello']
WORLD_SNAPSHOT = CURRENT.transport['world_snapshot']
CLIENT_RELIABLE = CURRENT.transport['client_reliable']
SERVER_RELIABLE = CURRENT.transport['server_reliable']
TAG_XOR_MASK = CURRENT.tags['xor_mask']


def get_version(build=None):
    if isinstance(build, BuildSpec):
        if BUILDS.get(build.build_hash) is build:
            return build
        raise ValueError(f'unregistered recording build {build.build_hash!r}')
    try:
        return BUILDS[build]
    except (KeyError, TypeError) as error:
        raise ValueError(f'unsupported recording build {build!r}; specify one of {", ".join(BUILDS)}') from error

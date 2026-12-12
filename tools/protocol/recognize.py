"""Extract an offline recording specification from one original client.wasm."""

import argparse
from datetime import date
import json
from pathlib import Path
import sys

from .recognizer.commands import recognize_commands
from .recognizer.entity import recognize_entities
from .recognizer.instructions import world_function
from .recognizer.module import Module
from .recognizer.signatures import load_catalog, semantic_catalog
from .recognizer.transport import (
    handshake_protocol_identifier, identify_handshake, recognize_transport,
)
from ..recording.specification import CODEC_MEMBERS, HEADER_MEMBERS, TRANSPORT_MEMBERS, recording_spec

PROFILE_MEMBERS = (
    'version', 'talents', 'gallery', 'visited_maps', 'tag_xor', 'tag_end', 'inventory_count',
    'progress_bytes', 'gallery_species', 'talent_bytes', 'equipment_slots',
    'bonus_activated_at', 'bonus_streak',
)


def recognize(module, *, snapshot_date=None, catalog=None):
    """Derive the current IDs from the module and return coverage alongside facts."""
    if catalog is None:
        catalog = load_catalog()
    else:
        catalog = semantic_catalog(catalog)
    handshake = identify_handshake(module)
    build = handshake[0] if handshake else None
    world = world_function(module)
    transport, links = recognize_transport(module, world, handshake)
    commands = recognize_commands(module, links, world, catalog)
    rotation = transport.get('fixedInteger', {}).get('u32DecodeRotateRight', 0)
    entities, readers = recognize_entities(module, world, catalog, build, rotation,
                                          commands.get('clientCommands', {}).get('ready'))
    spec = {
        'schemaVersion': 1, 'buildHash': build, 'snapshotDate': snapshot_date,
        'evidence': {'snapshot': str(module.path), 'wasmSha256': module.sha256,
                     'method': 'static Wasm', **readers,
                     **{name: value for name, value in links.items() if value is not None}},
        **transport, **commands, **entities,
    }
    protocol_identifier = handshake_protocol_identifier(module, handshake)
    if protocol_identifier is not None and protocol_identifier != build:
        spec['handshakeProtocolIdentifier'] = protocol_identifier
    required = {
        'codec': CODEC_MEMBERS, 'transport': TRANSPORT_MEMBERS,
        'reserved': [f'{side}_reserved{suffix}' for side in ('client', 'server')
                     for suffix in ('', '_permutation_order')],
        'fixedInteger': ('u32DecodeRotateRight',),
        'entityHeader': HEADER_MEMBERS, 'tags': ('xor_mask', 'end'),
    }
    missing = [name for name in ('buildHash', 'reliableKeyHex', 'reliableKeySha256')
               if spec.get(name) is None]
    missing.extend(f'{group}.{name}' for group, names in required.items()
                   for name in names if name not in spec.get(group, {}))
    missing.extend(group for group in ('entityFields', 'unnamedFieldTypes', 'entityComponents',
                                       'fullGeometry') if group not in spec)
    unresolved = {}
    for group, category in (('clientCommands', 'client'), ('serverCommands', 'server'),
                            ('entityComponents', 'components'), ('entityFields', 'entities')):
        unresolved[group] = sorted(catalog[category].keys() - spec.get(group, {}).keys())
    for side in ('client', 'server'):
        expected_payloads = {name for name in spec[f'{side}Commands']
                             if 'payload' in catalog[side][name]}
        unresolved[f'{side}Payloads'] = sorted(expected_payloads - spec[f'{side}Payloads'].keys())
    unresolved['profile'] = sorted(set(PROFILE_MEMBERS if spec['profile'].get('version') != 11
                                       else ('version',)) - spec['profile'].keys())
    if not spec.get('fullGeometry'):
        unresolved['fullGeometry'] = ['members']
    spec['recognition'] = {
        'missingRequired': missing,
        'unresolved': {group: items for group, items in unresolved.items() if items},
    }
    return spec


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('wasm', type=Path)
    parser.add_argument('--output', type=Path, help='write the extracted JSON here instead of standard output')
    parser.add_argument('--snapshot-date', type=date.fromisoformat, metavar='YYYY-MM-DD',
                        help='date this copy was observed')
    parser.add_argument('--strict', action='store_true', help='fail if any catalog roles remain unresolved')
    args = parser.parse_args(argv)
    if args.output and args.output.resolve() == args.wasm.resolve():
        parser.error('output must not overwrite the original Wasm')
    try:
        spec = recognize(Module(args.wasm),
                         snapshot_date=args.snapshot_date.isoformat() if args.snapshot_date else None)
        recognition = spec['recognition']
        if recognition['missingRequired']:
            raise ValueError('missing required facts: ' + ', '.join(recognition['missingRequired']))
        recording_spec(spec)
        if args.strict and recognition['unresolved']:
            missing = [f'{group}.{name}' for group, names in recognition['unresolved'].items()
                       for name in names]
            raise ValueError('unresolved facts: ' + ', '.join(missing))
        encoded = json.dumps(spec, indent=2, sort_keys=True) + '\n'
        if args.output:
            args.output.write_text(encoded, encoding='utf-8')
        else:
            sys.stdout.write(encoded)
        return 0
    except (OSError, ValueError) as error:
        print(f'protocol recognition: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())

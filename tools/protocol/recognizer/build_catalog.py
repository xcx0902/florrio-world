"""Regenerate the recognizer's labeled examples from reviewed archive sites."""

import argparse
import gzip
import json
from pathlib import Path

from .commands import client_windows, server_cases
from .entity import _branch_code, _header, _token_witness, component_getter, component_signature
from .instructions import entity_readers, sparse_switch, world_function
from .module import Module
from .signatures import describe, semantic_catalog
from .transport import identify_handshake, recognize_transport

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
TRAINING = ('b7216fcf', '367f7f58', '8446a535', '4b854d78', 'c9b02d71', '8dc46ade')
INVENTORY_TYPES = {'cstring': 'string', 'f32le': 'f', 'u32le': 'I',
                   'varuint': 'varuint', 'blob': 'blob', 'descriptor': 'descriptor'}


def _load(path):
    return json.loads(path.read_text(encoding='utf-8'))


def _append(roles, role, example, **facts):
    entry = roles.setdefault(role, {'examples': []})
    for key, value in facts.items():
        if entry.setdefault(key, value) != value:
            raise ValueError(f'conflicting reviewed definition for {role}')
    entry['examples'].append(example)


def build_catalog(builds):
    sources = _load(HERE / 'catalog_sources.json')
    catalog = {section: {} for section in ('client', 'server', 'entities', 'numericFields',
                                           'components', 'numericServer')}
    for build in builds:
        spec = _load(ROOT / 'protocol/builds' / f'{build}.json')
        module = Module(ROOT / 'reference' / build / 'client.wasm')
        source = sources['archives'].get(build, {})
        handshake = identify_handshake(module)
        if (not handshake or handshake[0] != spec['buildHash']
                or source and source['wasmSha256'] != module.sha256):
            raise ValueError(f'archived Wasm identity mismatch for {build}')
        world = world_function(module)
        if world is None:
            raise ValueError(f'world reader missing in {build}')
        readers = entity_readers(module, world)
        _, installer, _, _, component_ranges = _header(module, module.functions[world], readers=readers)
        sparse = module.functions[readers[0]]
        dispatch, ranges = sparse_switch(sparse)
        branches = _branch_code(sparse, ranges, dispatch)
        component_code = _branch_code(module.functions[installer], component_ranges)
        getters = {fn: key for key, code in component_code.items()
                   if (fn := component_getter(code)) is not None}
        for role, field in spec['entityFields'].items():
            # Two older archives label the narrow native storage as B. The wire
            # reader reconstructs a varuint before truncating it to one byte.
            kind = 'varuint' if role == 'projectile_type' else field['type']
            code = branches[field['id']]
            _append(catalog['entities'], role, describe(code, _token_witness(module, code, getters)),
                    type=kind, component=sources['entityGroups'].get(role))
        for identity, kind in spec['unnamedFieldTypes'].items():
            code = branches[int(identity)]
            catalog['numericFields'].setdefault(kind, []).append(describe(code))
        for role, identity in spec['entityComponents'].items():
            code = component_code[identity]
            catalog['components'].setdefault(role, []).append(component_signature(module, code))
        _, links = recognize_transport(module, world, handshake)
        dispatch = module.functions[links['dispatcher']]
        cases, default, _ = server_cases(dispatch)
        for name, identity in spec['serverCommands'].items():
            bounds = cases.get(identity, default)
            if bounds is None:
                continue
            # Some historical maps label the command without exposing a reader.
            schema = spec['serverPayloads'].get(name)
            _append(catalog['server'], name, describe(dispatch[slice(*bounds)]),
                    **({'payload': schema} if schema is not None else {}))

        inventory = ROOT / 'protocol/inventory' / f'{build}.json'
        if inventory.exists():
            for row in _load(inventory)['commands']:
                identity = row['id']
                if row['status'] != 'known-boundary' or identity not in cases:
                    continue
                if any(kind not in INVENTORY_TYPES for kind in row['payload']):
                    continue
                schema = [INVENTORY_TYPES[kind] for kind in row['payload']]
                key = ','.join(schema)
                _append(catalog['numericServer'], key, describe(dispatch[slice(*cases[identity])]),
                        payload=schema)

        for name, (function, instruction) in source.get('sites', {}).items():
            body = module.functions[function]
            opcode = spec['clientCommands'][name]
            if body[instruction:instruction+2] != (f'i32.const {opcode}', 'i32.store8'):
                raise ValueError(f'{build}: unexpected {name} writer at {function}:{instruction}')
            _append(catalog['client'], name, client_windows(body, instruction),
                    payload=spec['clientPayloads'][name])

    for section in catalog.values():
        for entry in section.values():
            examples = entry['examples'] if isinstance(entry, dict) else entry
            examples[:] = list({json.dumps(example, sort_keys=True): example
                                for example in examples}.values())
    return semantic_catalog(catalog)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exclude', action='append', choices=TRAINING, default=[],
                        help='omit a training archive for leave-one-version-out evaluations')
    parser.add_argument('--output', type=Path, default=HERE / 'roles.json.gz')
    args = parser.parse_args()
    catalog = build_catalog(build for build in TRAINING if build not in args.exclude)
    content = json.dumps(catalog, separators=(',', ':'), sort_keys=True).encode()
    args.output.write_bytes(gzip.compress(content, mtime=0))


if __name__ == '__main__':
    main()

import test from 'node:test';
import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { specifications, currentSpec, validateSpec, repositoryRoot } from '../tools/protocol/spec.mjs';
import { checkBinding, cppBinding } from '../tools/protocol/generate.mjs';
import * as protocol from '../tools/client/protocol.mjs';

test('native binding is current and JS exposes immutable shared facts', () => {
  assert.ok(checkBinding(), 'run npm run protocol:generate');
  assert.equal(protocol.specification, currentSpec);
  assert.equal(protocol.client_command, currentSpec.clientCommands);
  assert.equal(protocol.fullGeometry, currentSpec.fullGeometry);
  assert.throws(() => { protocol.client_command.ready = 0; }, TypeError);
  assert.throws(() => { protocol.fullGeometry.members.reverse(); }, TypeError);
});

test('selected fields agree with the independently reviewed original Wasm consumers', () => {
  const audit = JSON.parse(readFileSync(new URL(
    '../docs/protocol/projection-fields.json', import.meta.url)));
  assert.equal(currentSpec.buildHash, audit.buildHash);
  assert.deepEqual(Object.fromEntries(audit.fields.map(field => [field.name, field.id])), protocol.entity_field);
  assert.equal(currentSpec.entityFields.petal_owner.id, 82);
  assert.equal(currentSpec.entityFields.attached_source.id, 81);
  assert.equal(currentSpec.entityFields.health_flags.id, 3);
  assert.equal(currentSpec.entityFields.health.id, 4);
  assert.equal(currentSpec.entityFields.shield.id, 5);
});

test('Python recording readers select the same codec, keys, commands and layouts for every build', () => {
  const script = `
import json
from tools.recording.versions import BUILDS, CURRENT_BUILD
print(json.dumps({'selected': CURRENT_BUILD, 'builds': {build: {
    'initialStates': spec.initial_states, 'permutationSeeds': spec.permutation_seeds,
    'roundModuli': spec.round_moduli, 'bodyKeyBytes': spec.body_key_bytes,
    'reliableKeyHex': spec.reliable_key.hex(),
    'clientCommands': dict(spec.client_commands), 'serverCommands': dict(spec.server_commands),
    'clientPayloads': dict(spec.client_payloads), 'serverPayloads': dict(spec.server_payloads),
    'entityFields': dict(spec.entity_fields), 'fieldTypes': dict(spec.field_types),
    'geometryMembers': spec.full_geometry, 'componentMask': spec.full_geometry_mask,
    'acceptedMasks': sorted(spec.full_masks), 'transport': dict(spec.transport),
    'tags': dict(spec.tags), 'profile': dict(spec.profile),
} for build, spec in BUILDS.items()}}))
`;
  const child = spawnSync('python3', ['-c', script], { cwd: repositoryRoot, encoding: 'utf8',
    env: { ...process.env, PYTHONDONTWRITEBYTECODE: '1' } });
  assert.equal(child.status, 0, child.stderr);
  const actual = JSON.parse(child.stdout);
  assert.equal(actual.selected, currentSpec.buildHash);
  assert.deepEqual(Object.keys(actual.builds).sort(), Object.keys(specifications).sort());
  for (const spec of Object.values(specifications)) {
    const c = spec.codec;
    assert.deepEqual(actual.builds[spec.buildHash], {
      initialStates: [c.client_tx_initial, c.client_rx_initial],
      permutationSeeds: [c.client_permutation_seed, c.server_permutation_seed],
      roundModuli: [c.client_rounds_modulus, c.server_rounds_modulus], bodyKeyBytes: c.body_key_bytes,
      reliableKeyHex: spec.reliableKeyHex, clientCommands: spec.clientCommands, serverCommands: spec.serverCommands,
      clientPayloads: spec.clientPayloads, serverPayloads: spec.serverPayloads,
      entityFields: Object.fromEntries(Object.entries(spec.entityFields).map(([name, f]) => [name, [f.id, f.type]])),
      fieldTypes: { ...spec.unnamedFieldTypes, ...Object.fromEntries(Object.values(spec.entityFields).map(f => [f.id, f.type])) },
      geometryMembers: spec.fullGeometry.members.map(m => [m.name, m.type]),
      componentMask: spec.fullGeometry.componentMask, acceptedMasks: [...spec.fullGeometry.acceptedMasks].sort((a, b) => a - b),
      transport: spec.transport, tags: spec.tags, profile: spec.profile,
    }, spec.snapshotDate);
    assert.ok(cppBinding(spec).includes(`std::string_view build = "${spec.buildHash}"`));
  }
});

for (const [description, mutate, error] of [
  ['duplicate command IDs', s => { s.clientCommands.ready = s.clientCommands.input; }, /Duplicate client command/],
  ['duplicate entity IDs', s => { s.entityFields.radius.id = s.entityFields.angle.id; }, /Duplicate entity/],
  ['unknown payload commands', s => { s.clientPayloads.unknown = []; }, /Unknown client payload/],
  ['overlapping header bits', s => { s.entityHeader.full = s.entityHeader.arriving; }, /Duplicate header/],
  ['incorrect full mask', s => { s.fullGeometry.componentMask ^= 1; }, /strictly equal/],
  ['incorrect geometry type', s => { s.fullGeometry.members[0].type = 'I'; }, /Unsupported geometry type/],
  ['corrupt reliable keys', s => { s.reliableKeyHex = '00'.repeat(256); }, /Reliable key hash mismatch/],
]) {
  test(`protocol schema rejects ${description}`, () => {
    const spec = structuredClone(currentSpec);
    mutate(spec);
    assert.throws(() => validateSpec(spec), error);
  });
}

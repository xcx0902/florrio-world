import test from 'node:test';
import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { gunzipSync } from 'node:zlib';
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
  assert.equal(currentSpec.entityFields.petal_owner.id, 102);
  assert.equal(currentSpec.entityFields.attached_source.id, 101);
  assert.equal(currentSpec.entityFields.health_flags.id, 16);
  assert.equal(currentSpec.entityFields.health.id, 17);
  assert.equal(currentSpec.entityFields.shield.id, 18);
  assert.equal(currentSpec.entityFields.name.id, 54);
  assert.equal(currentSpec.entityFields.name_metadata.id, 53);
});

test('display names follow the HUD consumer instead of the previous string-slot offsets', () => {
  const read = path => JSON.parse(readFileSync(new URL(`../${path}`, import.meta.url)));
  const audit = read('reference/4b854d78/evidence/migration/entity-schema-audit.json');
  const summary = read('reference/4b854d78/evidence/migration/protocol-summary.json');
  for (const [name, oldField, newField, destination] of [
    ['name', 48, 54, 'i64.store offset=24'],
    ['name_metadata', 49, 53, 'i64.store offset=12'],
  ]) {
    const field = audit.fields.find(field => field.name === name);
    assert.deepEqual([field.old, field.new, field.type], [oldField, newField, 'string']);
    assert.equal(field.destination, destination);
    assert.equal(currentSpec.entityFields[name].id, newField);
  }
  const display = summary.entity.displayName;
  assert.equal(display.field, 54);
  assert.equal(display.metadataField, 53);
  assert.equal(currentSpec.evidence.nameDisplay, display.evidence);
  const evidence = read(display.evidence);
  const inventory = read(summary.dispatcherInventory);
  const slices = JSON.parse(gunzipSync(readFileSync(new URL(
    `../${inventory.source.slices}`, import.meta.url))));
  for (const [side, functionId, componentOffset, globalAddress, primaryField, secondaryField] of [
    ['old', 2068, 12, 5032716, 48, 49],
    ['new', 2346, 24, 5323004, 54, 53],
  ]) {
    const original = evidence[side];
    assert.deepEqual([original.function, original.componentOffset, original.globalAddress,
      original.primaryField, original.secondaryField],
    [functionId, componentOffset, globalAddress, primaryField, secondaryField]);
    const consumer = display.consumers[side];
    assert.deepEqual([consumer.function, consumer.componentOffset, consumer.globalAddress],
      [functionId, componentOffset, globalAddress]);
    for (const [name, source] of Object.entries(consumer.sources)) {
      const slice = slices[source.sliceKey];
      assert.equal(createHash('sha256').update(slice.source).digest('hex'), source.sha256);
      const cleaned = slice.source.split('\n')
        .map(line => line.split(';;')[0].replace(/\(;.*?;\)/g, '').trim());
      assert.deepEqual(cleaned, name === 'decoder' ? original.decoder.tailInstructions : original[name].instructions);
    }
    assert.equal(original.emptyNameFallback.function, 902);
    assert.equal(original.emptyNameFallback.displayFormat, 'Player #%d');
    assert.deepEqual(original.worldNameInput.primaryOutput, [36, 40]);
  }
  const previous = specifications['8446a53529c8f53465a40f7f69c48cf565c97db0'];
  assert.equal(previous.entityFields.name.id, 48);
  assert.equal(previous.entityFields.name_metadata.id, 49);
});

test('mob animation and Web retain their independently reviewed native consumers', () => {
  const read = path => JSON.parse(readFileSync(new URL(`../${path}`, import.meta.url)));
  const audit = read('reference/4b854d78/evidence/migration/entity-schema-audit.json');
  const inventory = read('docs/protocol/entity-components.json');
  for (const [name, componentName, oldField, newField, oldGetter, newGetter, componentId] of [
    ['mob_state', 'mob_state', 78, 36, 1548, 1419, 9],
    ['web_flags', 'web', 33, 55, 1550, 1418, 14],
  ]) {
    const field = audit.fields.find(field => field.name === name);
    assert.deepEqual([field.old, field.new, ...field.getter],
      [oldField, newField, oldGetter, newGetter]);
    assert.equal(currentSpec.entityFields[name].id, field.new);
    const component = inventory.components.find(component => component.name === componentName);
    assert.equal(component.getter, newGetter);
    assert.equal(component.id, componentId);
    assert.equal(currentSpec.entityComponents[componentName], component.id);
    assert.deepEqual(component.members.map(member => member.id), [newField]);
  }
  const unresolved = inventory.components.find(component => component.id === 21);
  assert.equal(unresolved.semanticStatus, 'numeric-only');
  assert.equal(unresolved.name, null);
  assert.ok(!Object.hasOwn(currentSpec.entityComponents, 'animation'));
});

test('snapshot command starts follow the original build-specific trailer lengths', () => {
  const read = path => readFileSync(new URL(`../${path}`, import.meta.url));
  const audit = JSON.parse(read('reference/4b854d78/evidence/migration/protocol-summary.json'));
  const evidence = JSON.parse(read(audit.snapshotTrailer.evidence));
  const inventory = JSON.parse(read(audit.dispatcherInventory));
  const slices = JSON.parse(gunzipSync(read(inventory.source.slices)));
  assert.equal(audit.snapshotTrailer.countedInBlockBytes, false);
  assert.equal(audit.snapshotTrailer.oldBytes, 1);
  assert.equal(audit.snapshotTrailer.newBytes, 2);
  assert.equal(currentSpec.transport.snapshot_trailer_bytes, audit.snapshotTrailer.newBytes);
  for (const side of ['old', 'new']) {
    const source = audit.snapshotTrailer[`${side}Source`];
    const original = evidence.sourceSlices[side];
    const instructions = slices[source.sliceKey].source.split('\n').map(line => line.trim());
    assert.equal(source.function, original.function);
    assert.equal(source.lines[0], original.localFunctionLine);
    assert.deepEqual(instructions, original.instructions.map(line => line.trim()));
    assert.equal(instructions[2], `i32.const ${audit.snapshotTrailer[`${side}Bytes`]}`);
    assert.equal(instructions[3], 'i32.add');
    assert.equal(instructions[4], 'i32.store offset=8');
  }
  for (const spec of Object.values(specifications).filter(spec => spec !== currentSpec)) {
    const original = JSON.parse(read(`protocol/builds/${spec.buildHash.slice(0, 8)}.json`));
    assert.ok(!Object.hasOwn(original.transport, 'snapshot_trailer_bytes'));
    assert.equal(validateSpec(original).transport.snapshot_trailer_bytes, 1);
    assert.equal(spec.transport.snapshot_trailer_bytes, 1);
    assert.match(cppBinding(original), /snapshot_trailer_bytes = 1U;/);
  }
});

test('complete native command inventory preserves unsupported boundaries and evidence identity', () => {
  const read = path => readFileSync(new URL(`../${path}`, import.meta.url));
  const inventory = JSON.parse(read('protocol/inventory/4b854d78.json'));
  const runtime = JSON.parse(read(inventory.source.runtime));
  const compressed = read(inventory.source.slices);
  const hash = bytes => createHash('sha256').update(bytes).digest('hex');
  const slices = JSON.parse(gunzipSync(compressed));
  assert.equal(inventory.buildHash, currentSpec.buildHash);
  assert.equal(inventory.source.wasmSha256, runtime.wasmSha256);
  assert.equal(hash(read(inventory.source.wasm)), runtime.wasmSha256);
  assert.equal(hash(compressed), inventory.source.slicesSha256);
  assert.deepEqual(inventory.counts, { implemented: 15, 'known-boundary': 15, opaque: 8 });
  const explicit = inventory.commands.filter(command => command.route === 'explicit');
  assert.equal(explicit.length, 37);
  assert.deepEqual([...explicit.map(command => command.id), ...inventory.dispatcher.unreachableAliases]
    .sort((a, b) => a - b), Array.from({ length: 98 }, (_, i) => i + 1));
  const table = slices['dispatcher-table.new'].source.match(/br_table[^\n]+/)[0];
  const depths = [...table.matchAll(/(\d+) \(;@\d+;\)/g)].map(match => Number(match[1]));
  assert.equal(depths.length, 99);
  assert.deepEqual(depths.slice(0, -1).flatMap((depth, i) => depth === 39 ? [i + 1] : []),
    inventory.dispatcher.unreachableAliases);
  const implemented = Object.fromEntries(inventory.commands.filter(command =>
    command.status === 'implemented').map(command => [command.name, command.id]));
  assert.deepEqual(implemented, currentSpec.serverCommands);
  for (const command of inventory.commands) {
    for (const source of [command.oldSource, command.newSource]) {
      assert.equal(hash(slices[source.sliceKey].source), source.sha256);
      assert.deepEqual(slices[source.sliceKey].lines, source.lines);
    }
    if (command.status === 'implemented') {
      assert.deepEqual(command.payload, currentSpec.serverPayloads[command.name]);
      assert.equal(command.runtimeSamples.length, 1);
    } else {
      assert.equal(command.locallyEmitted, false);
      assert.match(command.decoderPolicy, /opaque tail and stop/);
      assert.ok(!Object.values(currentSpec.serverCommands).includes(command.id));
      if (command.status === 'opaque') assert.equal(command.payload, null);
      else assert.equal(command.runtimeSamples.length, 2);
    }
  }
  const fallback = inventory.commands.find(command => command.route === 'default');
  assert.equal(fallback.id, null);
  assert.equal(fallback.previousId, 99);
  assert.match(fallback.unresolvedCorrespondence, /not proven/);
  assert.equal(runtime.passed, true);
  assert.equal(runtime.samples.length, 15);
  assert.equal(runtime.boundarySamples.length, 60);
  for (const sample of [...runtime.samples, ...runtime.boundarySamples, ...runtime.profileSamples]) {
    assert.equal(sample.passed, true);
    assert.equal(sample.error, null);
    assert.equal(sample.consumed, sample.expectedConsumed);
    assert.equal(sample.bitOffset, sample.expectedBitOffset ?? 0);
  }
  assert.equal(runtime.profileSamples[0].consumed, 1476);
  assert.equal(runtime.profileSamples[0].values.experience, '123456');
  assert.deepEqual(runtime.chainSamples.map(chain => chain.records), [15, 288]);
  for (const chain of runtime.chainSamples) {
    assert.equal(chain.passed, true);
    assert.equal(chain.steps.length, chain.records);
    for (const step of chain.steps) {
      assert.equal(step.passed, true);
      assert.equal(step.consumed, step.expectedConsumed);
      assert.equal(step.bitOffset, 0);
    }
  }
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
  ['zero snapshot trailer', s => { s.transport.snapshot_trailer_bytes = 0; }, /Invalid transport.snapshot_trailer_bytes/],
  ['fractional snapshot trailer', s => { s.transport.snapshot_trailer_bytes = 1.5; }, /Invalid transport.snapshot_trailer_bytes/],
  ['oversized snapshot trailer', s => { s.transport.snapshot_trailer_bytes = 256; }, /Invalid transport.snapshot_trailer_bytes/],
]) {
  test(`protocol schema rejects ${description}`, () => {
    const spec = structuredClone(currentSpec);
    mutate(spec);
    assert.throws(() => validateSpec(spec), error);
  });
}

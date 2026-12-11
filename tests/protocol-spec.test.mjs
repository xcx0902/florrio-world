import test from 'node:test';
import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { gunzipSync } from 'node:zlib';
import { specifications, currentSpec, validateSpec, repositoryRoot } from '../tools/protocol/spec.mjs';
import { checkBinding, cppBinding } from '../tools/protocol/generate.mjs';
import * as protocol from '../tools/client/protocol.mjs';

const build4b854d78 = specifications['4b854d78ea869acd61008ade02181ecdd4f72866'];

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
  const social = JSON.parse(readFileSync(new URL(
    '../docs/protocol/social-52618cae.json', import.meta.url)));
  assert.deepEqual({ ...Object.fromEntries(audit.fields.map(field => [field.name, field.id])),
    ...Object.fromEntries(Object.entries(social.entityFields).map(([name, field]) => [name, field.id])) },
  protocol.entity_field);
});

test('c9b02d71 retains its original codec, reordered geometry and consumer roles', async () => {
  const spec = specifications['c9b02d71bd011d0b9e33907249e177901f06351b'];
  const audit = JSON.parse(readFileSync(new URL(
    '../reference/c9b02d71/evidence/protocol/projection-fields.json', import.meta.url)));
  const earlier = Object.values(specifications).filter(s =>
    ['b7216fcf', '367f7f58', '8446a535', '4b854d78'].includes(s.buildHash.slice(0, 8)));
  assert.equal(spec.codec.multiplier, 106321);
  assert.equal(spec.codec.increment, 966);
  assert.equal(spec.codec.modulus, 2147483513);
  assert.equal(spec.codec.body_key_bytes, 4);
  assert.deepEqual(spec.fixedInteger, { u32DecodeRotateRight: 17 });
  for (const historical of earlier)
    assert.equal(historical.fixedInteger.u32DecodeRotateRight, 0);
  for (const [logical, encoded] of [[0, 0], [1, 0x20000], [32769, 0x20001],
    [65537, 0x20002], [0x12345678, 0xacf02468], [0xffffffff, 0xffffffff]]) {
    assert.equal(protocol.encodeFixedU32(logical), encoded);
    assert.equal(protocol.decodeFixedU32(encoded), logical);
  }
  assert.deepEqual([spec.codec.client_rounds_modulus, spec.codec.server_rounds_modulus], [14, 1]);
  assert.deepEqual(spec.entityHeader, { xor_mask: 243, full: 32, arriving: 64,
    skip_component_list: 1, component_bitmask: 8, extended: 4 });
  assert.deepEqual(spec.fullGeometry.components, [1, 6]);
  assert.equal(spec.transport.snapshot_entity_prefix_bytes, 2);
  for (const historical of earlier)
    assert.equal(historical.transport.snapshot_entity_prefix_bytes, 1);
  assert.deepEqual(spec.fullGeometry.members.map(member => member.name),
    ['radius', 'radius_flags', 'y', 'parent', 'angle', 'x']);
  assert.deepEqual(spec.fullGeometry.acceptedMasks, [33]);
  assert.deepEqual(Object.fromEntries(audit.fields.map(field => [field.name, field.new])), spec.entityFields);
  for (const [name, identity] of Object.entries({ render_layer: 3, render_flags: 4,
    slot_health: 8, slot_index: 9, position_y: 27, position_x: 30,
    camera_y: 45, camera_x: 50, name: 92, name_metadata: 93,
    attached_source: 98, petal_owner: 99 })) assert.equal(spec.entityFields[name].id, identity);
  assert.equal(spec.clientCommands.reset_talents, 61);
  assert.equal(spec.serverCommands.craft_result, 6);
  assert.equal(spec.serverCommands.warp_start, 0);
  assert.match(spec.compatibilityNotes.warp_start, /does not identify an official unique/);

  // The frozen Wasm's active data segment is an independent witness for the
  // inner reliable key. No constructor, UI or imported function is executed.
  const bytes = readFileSync(new URL('../reference/c9b02d71/client.wasm', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),
    'e6378379734262f2f264a5174fb98682aad96ae79ee98b687af23cd353e4b079');
  const module = new WebAssembly.Module(bytes);
  const imports = {};
  for (const entry of WebAssembly.Module.imports(module)) {
    assert.equal(entry.kind, 'function');
    imports[entry.module] ??= {};
    imports[entry.module][entry.name] = () => { throw new Error('Unexpected original import'); };
  }
  const instance = await WebAssembly.instantiate(module, imports);
  const key = Buffer.from(instance.exports.Nf.buffer, 4417200, 256);
  assert.equal(key.toString('hex'), spec.reliableKeyHex);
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
    assert.equal(build4b854d78.entityFields[name].id, newField);
  }
  const display = summary.entity.displayName;
  assert.equal(display.field, 54);
  assert.equal(display.metadataField, 53);
  assert.equal(build4b854d78.evidence.nameDisplay, display.evidence);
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

test('8dc46ade uses its original codec, deletion prefix and explicit transition branch', async () => {
  const read = path => readFileSync(new URL(`../${path}`, import.meta.url));
  const json = path => JSON.parse(read(path));
  const spec = specifications['8dc46ade67d906996cddb2913fa0dda2966e98be'];
  const codec = json('reference/8dc46ade/evidence/codec/codec-facts.json');
  const commands = json('reference/8dc46ade/evidence/commands/command-facts.json');
  const entity = json('reference/8dc46ade/evidence/entity/entity-spec-fragment.json');
  const runtime = json('reference/8dc46ade/evidence/commands/protocol-runtime-samples.json');
  const world = json('reference/8dc46ade/evidence/entity/world-runtime-samples.json');
  assert.deepEqual(spec.codec, codec.codec);
  assert.deepEqual(spec.reserved, codec.reserved);
  assert.deepEqual(spec.clientCommands, commands.clientCommands);
  assert.deepEqual(spec.serverCommands, commands.serverCommands);
  assert.deepEqual(spec.entityFields, entity.entityFields);
  assert.deepEqual(spec.entityHeader, { xor_mask: 237, full: 32, arriving: 64,
    skip_component_list: 8, component_bitmask: 4, extended: 16 });
  assert.equal(Object.keys(spec.entityFields).length, 47);
  assert.equal(Object.keys(spec.entityComponents).length, 21);
  assert.deepEqual(spec.fullGeometry.components, [1, 7]);
  assert.deepEqual(spec.fullGeometry.acceptedMasks, [65]);
  assert.equal(spec.transport.snapshot_deletion_prefix_bytes, 2);
  assert.equal(spec.transport.snapshot_entity_prefix_bytes, 2);
  assert.equal(spec.transport.snapshot_trailer_bytes, 2);
  for (const historical of Object.values(specifications).filter(s => s !== spec))
    assert.equal(historical.transport.snapshot_deletion_prefix_bytes, 1);
  for (const [name, identity] of Object.entries({ render_layer: 14, render_flags: 15,
    health_flags: 3, health: 4, shield: 5, slot_index: 10, slot_health: 8,
    camera_x: 55, camera_y: 63, position_x: 29, position_y: 32,
    name: 52, name_metadata: 51, attached_source: 101, petal_owner: 102 }))
    assert.equal(spec.entityFields[name].id, identity, name);
  assert.equal(runtime.passed, true);
  assert.equal(runtime.samples.length, 15);
  assert.equal(runtime.boundarySamples.length, 30);
  assert.deepEqual(runtime.chainSamples.map(s => s.records), [15, 288]);
  for (const sample of [...runtime.samples, ...runtime.boundarySamples,
    ...runtime.fixedIntegerSamples, ...runtime.profileSamples]) {
    assert.equal(sample.passed, true);
    assert.equal(sample.error, null);
    assert.equal(sample.consumed, sample.expectedConsumed);
  }
  assert.equal(spec.serverCommands.warp_start, 78);
  assert.equal(runtime.defaultRouteSamples.find(s => s.opcode === 78).consumed, 1);
  assert.equal(runtime.defaultRouteSamples.find(s => s.opcode === 0).consumed, 14);
  assert.ok(!Object.values(spec.serverCommands).includes(0));
  assert.equal(world.passed, true);
  assert.ok(world.samples.every(s => s.passed));
  assert.equal(world.snapshotLayout.deletionPrefixBytes, 2);
  assert.equal(world.snapshotLayout.entityPrefixBytes, 2);
  const axes = world.samples.find(s => s.name === 'native-transform-axis-consumers');
  assert.deepEqual([axes.fullValues.world360, axes.fullValues.world368], [-456.75, 123.25]);
  assert.deepEqual([axes.sparseValues.world360, axes.sparseValues.world368], [111.25, -222.75]);
  const hud = world.samples.find(s => s.name === 'native-hud-name-consumer');
  assert.deepEqual(hud.values, { field51Raw12: 'Metadata-原始', field52Raw24: 'Display-中文',
    hudName: 'Display-中文', hudMetadata: 'Metadata-原始' });

  const bytes = read('reference/8dc46ade/client.wasm');
  assert.equal(createHash('sha256').update(bytes).digest('hex'), codec.wasmSha256);
  const module = new WebAssembly.Module(bytes), imports = {};
  for (const entry of WebAssembly.Module.imports(module)) {
    assert.equal(entry.kind, 'function');
    imports[entry.module] ??= {};
    imports[entry.module][entry.name] = () => { throw new Error('Unexpected original import'); };
  }
  const instance = await WebAssembly.instantiate(module, imports);
  assert.equal(Buffer.from(instance.exports.Nf.buffer, codec.reliableKeyMemoryAddress, 256)
    .toString('hex'), spec.reliableKeyHex);
});

test('52618caec8c835bda88ce34c17aa6214ef3f7f84 rebuilds its own codec, fields and framing', async () => {
  const read = path => readFileSync(new URL(`../${path}`, import.meta.url));
  const json = path => JSON.parse(read(path));
  const spec = specifications['52618caec8c835bda88ce34c17aa6214ef3f7f84'];
  const codec = json('reference/52618cae/evidence/codec/codec-facts.json');
  const client = json('reference/52618cae/evidence/commands/client-commands-spec-fragment.json');
  const server = json('reference/52618cae/evidence/commands/server-commands-spec-fragment.json');
  const entity = json('reference/52618cae/evidence/entity/entity-spec-fragment.json');
  const components = json('docs/protocol/entity-components.json');
  const social = json('docs/protocol/social-52618cae.json');
  const bonus = json('docs/protocol/bonus-52618cae.json');
  const rotation = json('docs/protocol/orbit-speed-52618cae.json');
  assert.equal(rotation.buildHash, spec.buildHash);
  assert.equal(rotation.wasmSha256, social.wasmSha256);
  assert.equal(rotation.decoder.destinationOffset, 48);
  assert.equal(rotation.consumer.dotAngles.length, 5);
  assert.equal(social.buildHash, spec.buildHash);
  assert.equal(social.wasmSha256, codec.wasmSha256 ?? social.source.wasmSha256);
  assert.deepEqual(spec.codec, codec.codec);
  assert.deepEqual(spec.reserved, codec.reserved);
  assert.equal(bonus.buildHash, spec.buildHash);
  assert.equal(bonus.wasmSha256, social.wasmSha256);
  assert.deepEqual(spec.clientCommands, { ...client.clientCommands, ...social.clientCommands,
    ...bonus.clientCommands });
  for (const name of Object.keys(spec.clientCommands))
    assert.deepEqual(spec.clientPayloads[name],
      bonus.clientPayloads[name] ?? social.clientPayloads[name] ?? client.clientPayloads[name], name);
  for (const [name, id] of Object.entries(bonus.profile)) assert.equal(spec.profile[name], id);
  assert.deepEqual(spec.serverCommands, { ...server.serverCommands, ...social.serverCommands });
  for (const name of Object.keys(spec.serverCommands))
    assert.deepEqual(spec.serverPayloads[name], server.serverPayloads[name], name);
  assert.deepEqual(spec.entityFields, {
    ...entity.entityFields, mana: { id: 11, type: 'B' }, ...rotation.entityFields,
    ...social.entityFields,
  });
  assert.equal(components.buildHash, spec.buildHash);
  assert.deepEqual(spec.entityComponents, { ...Object.fromEntries(components.components
    .filter(({ name }) => name !== null).map(({ name, id }) => [name, id])), ...social.entityComponents });
  assert.equal(Object.keys(spec.entityFields).length, 49 + Object.keys(social.entityFields).length);
  assert.equal(Object.keys(spec.entityComponents).length, 23);
  assert.deepEqual(spec.entityHeader, { xor_mask: 203, full: 1, arriving: 128,
    skip_component_list: 64, component_bitmask: 16, extended: 2 });
  assert.deepEqual(spec.fullGeometry.components, [4, 7]);
  assert.deepEqual(spec.fullGeometry.members.map(member => member.name),
    ['radius_flags', 'radius', 'x', 'y', 'parent', 'angle']);
  assert.equal(spec.transport.snapshot_deletion_prefix_bytes, 1);
  assert.equal(spec.transport.snapshot_entity_prefix_bytes, 1);
  assert.equal(spec.transport.snapshot_trailer_bytes, 2);
  // 8dc46ade reserved two bytes before and after the deleted handles; this build
  // keeps the older single-byte prefixes while retaining the two-byte trailer.
  const previous = specifications['8dc46ade67d906996cddb2913fa0dda2966e98be'];
  assert.deepEqual([previous.transport.snapshot_deletion_prefix_bytes,
    previous.transport.snapshot_entity_prefix_bytes], [2, 2]);
  for (const [name, identity] of Object.entries({ health: 1, shield: 2, health_flags: 3, render_layer: 27, render_flags: 28,
    gaze: 6, flower_flags: 8, mana: 11, position_x: 29, position_y: 30, angle: 32,
    camera_x: 47, camera_y: 50, view_zoom: 51, view_flags: 52, view_follow: 44,
    name: 58, name_metadata: 59, unix_seconds: 92, monotonic_milliseconds: 94,
    attached_source: 100, petal_owner: 101, web_flags: 60, mob_state: 38 }))
    assert.equal(spec.entityFields[name].id, identity, name);
  // The permutation tables were read back from the original builder, so the
  // frozen constants, seeds and reserved orders must regenerate them exactly.
  const next = state => Number((BigInt(state) * BigInt(spec.codec.multiplier) +
    BigInt(spec.codec.increment)) % BigInt(spec.codec.modulus));
  const permutation = (seed, reserved) => {
    const table = Array.from({ length: 100 }, (_, i) => i);
    let state = seed;
    for (let i = 99; i > 0; i -= 1) {
      state = next(state);
      const j = state % (i + 1);
      [table[i], table[j]] = [table[j], table[i]];
    }
    for (const value of reserved) {
      const at = table.indexOf(value);
      [table[at], table[value]] = [table[value], table[at]];
    }
    return table;
  };
  assert.deepEqual(permutation(spec.codec.client_permutation_seed,
    spec.reserved.client_reserved_permutation_order), codec.observed.clientPermutation);
  assert.deepEqual(permutation(spec.codec.server_permutation_seed,
    spec.reserved.server_reserved_permutation_order), codec.observed.serverPermutation);

  const bytes = read('reference/52618cae/client.wasm');
  assert.equal(createHash('sha256').update(bytes).digest('hex'), codec.wasmSha256);
  const module = new WebAssembly.Module(bytes), imports = {};
  for (const entry of WebAssembly.Module.imports(module)) {
    assert.equal(entry.kind, 'function');
    imports[entry.module] ??= {};
    imports[entry.module][entry.name] = () => { throw new Error('Unexpected original import'); };
  }
  const instance = await WebAssembly.instantiate(module, imports);
  assert.equal(Buffer.from(instance.exports.Nf.buffer, codec.reliableKeyMemoryAddress, 256)
    .toString('hex'), spec.reliableKeyHex);
  assert.equal(createHash('sha256').update(Buffer.from(spec.reliableKeyHex, 'hex')).digest('hex'),
    spec.reliableKeySha256);
});

test('mob animation and Web retain their independently reviewed native consumers', () => {
  const read = path => JSON.parse(readFileSync(new URL(`../${path}`, import.meta.url)));
  const audit = read('reference/4b854d78/evidence/migration/entity-schema-audit.json');
  const inventory = read('reference/c9b02d71/evidence/client-update/baseline-entity-components.json');
  for (const [name, componentName, oldField, newField, oldGetter, newGetter, componentId] of [
    ['mob_state', 'mob_state', 78, 36, 1548, 1419, 9],
    ['web_flags', 'web', 33, 55, 1550, 1418, 14],
  ]) {
    const field = audit.fields.find(field => field.name === name);
    assert.deepEqual([field.old, field.new, ...field.getter],
      [oldField, newField, oldGetter, newGetter]);
    assert.equal(build4b854d78.entityFields[name].id, field.new);
    const component = inventory.components.find(component => component.name === componentName);
    assert.equal(component.getter, newGetter);
    assert.equal(component.id, componentId);
    assert.equal(build4b854d78.entityComponents[componentName], component.id);
    assert.deepEqual(component.members.map(member => member.id), [newField]);
  }
  const unresolved = inventory.components.find(component => component.id === 21);
  assert.equal(unresolved.semanticStatus, 'numeric-only');
  assert.equal(unresolved.name, null);
  assert.ok(!Object.hasOwn(build4b854d78.entityComponents, 'animation'));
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
  assert.equal(build4b854d78.transport.snapshot_trailer_bytes, audit.snapshotTrailer.newBytes);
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
  for (const spec of Object.values(specifications).filter(spec => !Object.hasOwn(JSON.parse(read(`protocol/builds/${spec.buildHash.slice(0, 8)}.json`)).transport, 'snapshot_trailer_bytes'))) {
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
  assert.equal(inventory.buildHash, build4b854d78.buildHash);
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
  assert.deepEqual(implemented, build4b854d78.serverCommands);
  for (const command of inventory.commands) {
    for (const source of [command.oldSource, command.newSource]) {
      assert.equal(hash(slices[source.sliceKey].source), source.sha256);
      assert.deepEqual(slices[source.sliceKey].lines, source.lines);
    }
    if (command.status === 'implemented') {
      assert.deepEqual(command.payload, build4b854d78.serverPayloads[command.name]);
      assert.equal(command.runtimeSamples.length, 1);
    } else {
      assert.equal(command.locallyEmitted, false);
      assert.match(command.decoderPolicy, /opaque tail and stop/);
      assert.ok(!Object.values(build4b854d78.serverCommands).includes(command.id));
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
    'u32DecodeRotateRight': spec.u32_decode_rotate_right,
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
      u32DecodeRotateRight: spec.fixedInteger.u32DecodeRotateRight,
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
  ['zero entity prefix', s => { s.transport.snapshot_entity_prefix_bytes = 0; }, /Invalid transport.snapshot_entity_prefix_bytes/],
  ['zero deletion prefix', s => { s.transport.snapshot_deletion_prefix_bytes = 0; }, /Invalid transport.snapshot_deletion_prefix_bytes/],
  ['fractional deletion prefix', s => { s.transport.snapshot_deletion_prefix_bytes = 1.5; }, /Invalid transport.snapshot_deletion_prefix_bytes/],
]) {
  test(`protocol schema rejects ${description}`, () => {
    const spec = structuredClone(currentSpec);
    mutate(spec);
    assert.throws(() => validateSpec(spec), error);
  });
}

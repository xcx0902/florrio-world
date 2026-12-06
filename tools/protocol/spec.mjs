import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync, readdirSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

export const repositoryRoot = fileURLToPath(new URL('../../', import.meta.url));
const directory = new URL('../../protocol/builds/', import.meta.url);
const integer = (value, label, min = 0, max = 0xffffffff) =>
  assert.ok(Number.isInteger(value) && value >= min && value <= max, `Invalid ${label}`);
const unique = (values, label) => assert.equal(new Set(values).size, values.length, `Duplicate ${label}`);
const geometryTypes = { radius_flags: 'B', radius: 'f', parent: 'I', x: 'f', y: 'f', angle: 'H' };
const types = new Set(['B', 'H', 'I', 'f', 'd', 'varuint', 'string', 'blob', 'descriptor',
  'rgb', 'pair', 'bytes14', 'equipment', 'indexed_handles8', 'death_source',
  'loot_descriptor', 'status_labels']);

export function validateSpec(spec) {
  // The three archived schemaVersion1 specifications predate an explicit
  // snapshot trailer length. Normalize in memory without rewriting originals.
  spec = { ...spec, transport: { snapshot_trailer_bytes: 1, ...spec.transport } };
  assert.equal(spec.schemaVersion, 1, 'Unsupported protocol specification');
  assert.match(spec.buildHash, /^[a-f0-9]{40}$/);
  assert.match(spec.snapshotDate, /^\d{4}-\d{2}-\d{2}$/);
  for (const [name, value] of Object.entries(spec.codec)) integer(value, `codec.${name}`, 1);
  for (const [name, values] of Object.entries(spec.reserved)) {
    unique(values, name);
    values.forEach(value => integer(value, name, 0, 99));
  }
  for (const direction of ['client', 'server']) {
    assert.deepEqual([...spec.reserved[`${direction}_reserved`]].sort((a, b) => a - b),
      [...spec.reserved[`${direction}_reserved_permutation_order`]].sort((a, b) => a - b));
    const commands = spec[`${direction}Commands`];
    unique(Object.values(commands), `${direction} command ID`);
    for (const [name, id] of Object.entries(commands)) integer(id, `${direction}.${name}`);
    for (const name of Object.keys(spec[`${direction}Payloads`]))
      assert.ok(Object.hasOwn(commands, name), `Unknown ${direction} payload ${name}`);
    for (const payload of Object.values(spec[`${direction}Payloads`]))
      for (const type of payload) assert.ok(types.has(type), `Unsupported payload type ${type}`);
  }
  assert.match(spec.reliableKeyHex, /^(?:[a-f0-9]{2}){256}$/);
  assert.equal(createHash('sha256').update(Buffer.from(spec.reliableKeyHex, 'hex')).digest('hex'),
    spec.reliableKeySha256, 'Reliable key hash mismatch');
  unique(Object.values(spec.entityFields).map(field => field.id), 'entity field ID');
  const ids = new Set();
  for (const [name, field] of Object.entries(spec.entityFields)) {
    integer(field.id, `field.${name}`, 1);
    assert.ok(types.has(field.type), `Unsupported field type ${field.type}`);
    ids.add(field.id);
  }
  for (const [id, type] of Object.entries(spec.unnamedFieldTypes)) {
    integer(Number(id), 'unnamed field', 1);
    assert.ok(!ids.has(Number(id)), `Duplicate unnamed field ${id}`);
    assert.ok(types.has(type), `Unsupported field type ${type}`);
  }
  const { xor_mask: xor, ...flags } = spec.entityHeader;
  integer(xor, 'header XOR', 0, 255);
  const bits = Object.values(flags).filter(Boolean);
  unique(bits, 'header bit');
  for (const bit of bits) {
    integer(bit, 'header bit', 1, 128);
    assert.equal(bit & (bit - 1), 0, 'Header flags must be single bits');
  }
  const full = spec.fullGeometry;
  assert.deepEqual([...full.components].sort((a, b) => a - b), full.components);
  unique(full.components, 'full component');
  full.components.forEach(id => integer(id, 'component', 1, 30));
  assert.equal(full.componentMask, full.components.reduce((mask, id) => mask | (1 << (id - 1)), 0));
  assert.deepEqual(full.components, [spec.entityComponents.radius, spec.entityComponents.transform]);
  assert.ok(full.acceptedMasks.includes(full.componentMask), 'Missing minimal full layout');
  unique(full.members.map(member => member.name), 'geometry member');
  assert.deepEqual(full.members.map(member => member.name).sort(), Object.keys(geometryTypes).sort());
  for (const member of full.members)
    assert.equal(member.type, geometryTypes[member.name], `Unsupported geometry type ${member.name}`);
  for (const group of ['tags', 'profile', 'transport', 'entityComponents'])
    for (const [name, value] of Object.entries(spec[group])) integer(value, `${group}.${name}`);
  integer(spec.transport.snapshot_trailer_bytes, 'transport.snapshot_trailer_bytes', 1, 255);
  assert.equal(spec.tags.end, spec.tags.xor_mask, 'Tag terminator must decode to zero delta');
  return spec;
}

export function deepFreeze(value) {
  if (value && typeof value === 'object') {
    Object.values(value).forEach(deepFreeze);
    Object.freeze(value);
  }
  return value;
}

const entries = readdirSync(directory)
  .filter(name => name.endsWith('.json')).map(name => {
    const spec = validateSpec(JSON.parse(readFileSync(new URL(name, directory), 'utf8')));
    assert.equal(name, `${spec.buildHash.slice(0, 8)}.json`, 'Protocol file build mismatch');
    return [spec.buildHash, spec];
  });
unique(entries.map(([hash]) => hash), 'protocol build hash');
export const specifications = deepFreeze(Object.fromEntries(entries));

export function getBuildSpec(build) {
  const spec = specifications[build];
  if (!spec) throw new Error(`Unsupported protocol build ${build}`);
  return spec;
}

const selected = JSON.parse(readFileSync(new URL('../../data/client.json', import.meta.url), 'utf8'));
export const currentSpec = getBuildSpec(selected.build);

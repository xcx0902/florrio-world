// Feed C++ Rift projections through the original client's world reader.
// Only the export section changes; original code/data/import/table bytes remain intact.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { createHash } from 'node:crypto';
import { execFileSync } from 'node:child_process';
import { runtimeLayout as layout } from './runtime-layout.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const program = path.resolve(process.argv[2] ??
  path.join(root, 'build/world/native/world_rift_world_test'));
const output = path.resolve(process.argv[3] ?? path.join(root, 'reports/local/rift/protocol.json'));
const fixtures = JSON.parse(execFileSync(program, ['--emit-fixtures'], { encoding: 'utf8' }));
const sha = bytes => createHash('sha256').update(bytes).digest('hex');
const original = fs.readFileSync(path.join(root, layout.source));
assert.equal(layout.buildHash, '52618caec8c835bda88ce34c17aa6214ef3f7f84');
assert.equal(sha(original), layout.wasmSha256);

function leb(value) {
  const bytes = [];
  do {
    const byte = value & 127;
    value = Math.floor(value / 128);
    bytes.push(byte | (value ? 128 : 0));
  } while (value);
  return Buffer.from(bytes);
}
function readLeb(bytes, cursor) {
  let value = 0, shift = 0, byte;
  do {
    byte = bytes[cursor.value++];
    value += (byte & 127) * 2 ** shift;
    shift += 7;
  } while (byte & 128);
  return value;
}
function sections(bytes) {
  const result = [];
  for (const cursor = { value: 8 }; cursor.value < bytes.length;) {
    const start = cursor.value, id = bytes[cursor.value++], size = readLeb(bytes, cursor);
    const body = bytes.subarray(cursor.value, cursor.value + size);
    cursor.value += size;
    result.push({ id, body, whole: bytes.subarray(start, cursor.value) });
  }
  return result;
}
const exportsAdded = { ctor: 1514, world: 1568 };
const unchangedSections = [];
const harness = Buffer.concat([original.subarray(0, 8), ...sections(original).map(section => {
  if (section.id !== 7) {
    unchangedSections.push({ section: section.id, sha256: sha(section.body) });
    return section.whole;
  }
  const cursor = { value: 0 }, count = readLeb(section.body, cursor);
  const added = Object.entries(exportsAdded).map(([name, index]) => {
    const text = Buffer.from('probe_' + name);
    return Buffer.concat([leb(text.length), text, Buffer.from([0]), leb(index)]);
  });
  const body = Buffer.concat([leb(count + added.length), section.body.subarray(cursor.value), ...added]);
  return Buffer.concat([Buffer.from([7]), leb(body.length), body]);
})]);
assert.deepEqual(sections(harness).filter(s => s.id !== 7).map(s =>
  ({ section: s.id, sha256: sha(s.body) })), unchangedSections);
const module = await WebAssembly.compile(harness);
let e;
const importsInvoked = [];
const inert = new Set([4614215, 4614309, 4632807, 4624956, 4625006,
  4626668, 4626717, 4626764, 4626812]);
const imports = {};
for (const item of WebAssembly.Module.imports(module)) {
  assert.equal(item.kind, 'function');
  imports[item.module] ??= {};
  imports[item.module][item.name] = (...args) => {
    importsInvoked.push({ name: item.module + '.' + item.name, args });
    if (item.module === 'a' && item.name === 'Ka') {
      new Uint8Array(e.Nf.buffer).copyWithin(args[0], args[1], args[1] + args[2]);
      return 0;
    }
    if (item.module === 'a' && ['a', 'c'].includes(item.name) && inert.has(args[0])) return 0;
    throw Error('Unexpected original import ' + item.module + '.' + item.name + ' ' +
      JSON.stringify(args));
  };
}
({ exports: e } = await WebAssembly.instantiate(module, imports));
const world = e.Qf(65536);
new Uint8Array(e.Nf.buffer).fill(0, world, world + 65536);
e.probe_ctor(world + 8);
const view = () => new DataView(e.Nf.buffer);
const get = at => view().getUint32(at, true);
function entity(handle) {
  const chunk = get(world + 1512 + ((handle >>> 7) & 252));
  return chunk ? chunk + (handle & 511) * 408 : 0;
}
function enqueue(name) {
  const packet = Buffer.from(fixtures[name], 'hex'), body = packet.subarray(2);
  const queue = e.Qf(12), input = e.Qf(body.length + 1);
  const bytes = new Uint8Array(e.Nf.buffer), data = view();
  bytes.set(body, input);
  bytes[input + body.length] = 0;
  data.setUint32(queue, input, true);
  data.setUint32(queue + 4, body.length, true);
  data.setUint32(queue + 8, 0x80000000 | (body.length + 1), true);
  data.setUint32(world + 1840, 1, true);
  data.setUint32(world + 1844, 1, true);
  data.setUint32(world + 1848, queue, true);
  data.setUint8(world + 1864, 0);
  e.probe_world(world);
  assert.equal(get(world + 1840), 0, 'Original world reader consumed the entire fixture');
}
const samples = [];
enqueue('enabled');
const singletonRoot = get(entity(32775));
const singleton = get(singletonRoot + 1388);
assert.equal(view().getUint8(singletonRoot + 3), 1, 'Native Rift singleton is present');
assert.equal(get(singletonRoot + 960), 1, 'Native component20 registry installed');
assert.equal(view().getUint8(singleton + 492), 1, 'Native Rift mode flag enabled');
samples.push({ name: 'enabled', passed: true });
for (const [name, remaining] of [['timer', 3599], ['timerUpdated', 59], ['timerEnded', 0]]) {
  enqueue(name);
  assert.equal(get(singletonRoot + 812), 1, 'Native scoreboard singleton is installed once');
  assert.equal(get(singleton + 104 + 92), remaining, 'Native remaining seconds decode exactly');
  assert.equal(get(singleton + 104 + 180), 3600, 'Native match duration is one hour');
  samples.push({ name, remaining, duration: 3600, passed: true });
}
enqueue('disabled');
assert.equal(view().getUint8(singleton + 492), 0, 'Native Rift mode flag updates in place');
assert.equal(get(singletonRoot + 960), 1, 'Updating the mode does not duplicate components');
samples.push({ name: 'disabled', passed: true });
enqueue('deleted');
assert.equal(get(singletonRoot + 960), 0, 'Deletion removes the native Rift component');
assert.equal(get(singletonRoot + 812), 0, 'Deletion removes the native timer component');
samples.push({ name: 'deleted', passed: true });
const bytes = Buffer.from(e.Nf.buffer);
const maps = Array.from({ length: 8 }, (_, index) => {
  const kind = index + 22, pointer = bytes.readUInt32LE(4611024 + kind * 4);
  return { kind, name: bytes.subarray(pointer, bytes.indexOf(0, pointer)).toString() };
});
assert.deepEqual(maps.map(item => item.name), [
  'br/main', 'br/ant_hell', 'br/factory', 'br/hel', 'br/ocean', 'br/sewers',
  'br/pyramid', 'br/victory',
]);
const report = {
  buildHash: layout.buildHash, wasmSha256: sha(original),
  method: 'Export-section-only harness executes unchanged f1568 on C++ Rift flag and field64/67 countdown snapshot fixtures.',
  limitations: [
    'HUD/death-screen drawing was not executed. Revive UI gating is supported by static f2240 evidence.',
    'The native resource-name table establishes map IDs; this probe does not render those maps.',
  ],
  exportsAdded, unchangedSections, importsInvoked, maps, samples, passed: true,
};
fs.mkdirSync(path.dirname(output), { recursive: true });
fs.writeFileSync(output, JSON.stringify(report, null, 2) + '\n');
console.log('Original Rift world flag, countdown, lifecycle and map-name table: passed');

// Execute the frozen client's original outer entity renderer and Fly renderer.
// Only the in-memory export section changes; no function body, UI or network.
// Usage: node tools/client/fly-render-audit.mjs [output.json]
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';

const rootPath = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const source = 'reference/2026-12-04/client.wasm';
const wasm = fs.readFileSync(path.join(rootPath, source));
const sha256 = createHash('sha256').update(wasm).digest('hex');
assert.equal(sha256, '0eac9565f03db5cb53bd4efb5eeef9625d5ce96ea39e13d19e122f1ab4d31d10');

function readLeb(bytes, cursor) {
  let value = 0, shift = 0;
  for (;;) {
    const byte = bytes[cursor++];
    value += (byte & 127) * 2 ** shift;
    if (!(byte & 128)) return [value, cursor];
    shift += 7;
  }
}
function leb(value) {
  const bytes = [];
  do {
    let byte = value & 127;
    value = Math.floor(value / 128);
    if (value) byte |= 128;
    bytes.push(byte);
  } while (value);
  return Buffer.from(bytes);
}
function addExports(binary, exports) {
  for (let cursor = 8; cursor < binary.length;) {
    const start = cursor, id = binary[cursor++];
    const [size, payload] = readLeb(binary, cursor), end = payload + size;
    if (id === 7) {
      const [count, entries] = readLeb(binary, payload);
      const additions = Object.entries(exports).map(([name, index]) => {
        const bytes = Buffer.from(name);
        return Buffer.concat([leb(bytes.length), bytes, Buffer.from([0]), leb(index)]);
      });
      const updated = Buffer.concat([leb(count + additions.length), binary.subarray(entries, end), ...additions]);
      return Buffer.concat([binary.subarray(0, start), Buffer.from([7]), leb(updated.length), updated, binary.subarray(end)]);
    }
    cursor = end;
  }
  throw new Error('Frozen module has no export section');
}

const module = await WebAssembly.compile(addExports(wasm, { auditMobDef: 490, auditDrawEntity: 1450 }));
let instance;
const imports = {}, observedImports = new Set();
for (const entry of WebAssembly.Module.imports(module)) {
  assert.equal(entry.kind, 'function');
  imports[entry.module] ??= {};
  imports[entry.module][entry.name] = (...args) => {
    observedImports.add(entry.name);
    const memory = instance && new DataView(instance.exports.Nf.buffer);
    if (entry.name === 'Ia') {
      memory.setUint32(args[0], 0, true); memory.setUint32(args[1], 0, true); return 0;
    }
    if (entry.name === 'Ha') { memory.setUint32(args[0], 0, true); return 0; }
    if (entry.name === 'Pa') {
      new Uint8Array(instance.exports.Nf.buffer).copyWithin(args[0], args[1], args[1] + args[2]); return;
    }
    if (entry.name === 'Fa') {
      new Uint8Array(instance.exports.Nf.buffer).fill(7, args[0], args[0] + args[1]); return 0;
    }
    if (entry.name === 'c') return 1700000000000;
    if (entry.name === 'a') return 0;
    throw new Error(`Unstubbed import ${entry.module}.${entry.name}`);
  };
}
instance = await WebAssembly.instantiate(module, imports);
instance.exports.Of(); // Original global constructors; do not invoke main/startup.
const memory = new DataView(instance.exports.Nf.buffer);
const u32 = address => memory.getUint32(address, true);
const put = (address, value) => memory.setUint32(address, value, true);
const f32 = (address, value) => memory.setFloat32(address, value, true);
const alloc = size => {
  const pointer = instance.exports.Qf(size);
  new Uint8Array(instance.exports.Nf.buffer).fill(0, pointer, pointer + size);
  return pointer;
};
const world = alloc(31000), system = world + 28296, context = alloc(200);
const entity = alloc(128), effects = alloc(96), transform = alloc(400);
const radiusComponent = alloc(96), mob = alloc(48), control = alloc(16);
const animationEntries = alloc(16), animation = alloc(24), handle = 45135868;
put(world + 1388, world);
put(entity, world); put(entity + 28, handle); put(entity + 64, radiusComponent);
put(entity + 80, effects); put(entity + 84, transform); put(entity + 96, mob);
for (const component of [radiusComponent, effects, transform, mob]) put(component, entity);
memory.setUint8(transform + 352, 1); // Cached world transform: origin, angle zero.
memory.setUint8(mob + 12, 42);
put(world + 416, control); put(world + 420, animationEntries); put(world + 428, 0);
put(animationEntries, handle); put(animationEntries + 4, animation);
const product = BigInt((handle & 32767) ^ (handle >>> 15)) * 3432918353n;
const fingerprint = Number((product ^ (product >> 32n)) & 127n);
new Uint8Array(instance.exports.Nf.buffer).fill(fingerprint, control, control + 16);
f32(system + 32, -10000); f32(system + 36, -10000);
f32(system + 40, 20000); f32(system + 44, 20000);

// The opcode meanings and lengths come from frozen client.js wd(), lines 5–12.
const lengths = {3: 5, 4: 5, 6: 29, 8: 5, 9: 5, 14: 5, 15: 5,
  21: 8, 22: 8, 25: 9, 31: 26, 32: 34, 33: 9, 44: 6, 45: 6};
function primitives(bytes) {
  let matrix = [1, 0, 0, 1, 0, 0], lineWidth = 1;
  const shapes = [];
  for (let offset = 0; offset < bytes.length;) {
    const opcode = bytes[offset], length = lengths[opcode];
    assert.ok(length, `Unexpected opcode ${opcode} at ${offset}`);
    assert.ok(offset + length <= bytes.length);
    const floats = count => Array.from({ length: count }, (_, i) => bytes.readFloatLE(offset + 5 + 4 * i));
    if (opcode === 6) matrix = floats(6);
    if (opcode === 33) [lineWidth] = floats(1);
    if (opcode === 31 || opcode === 32) {
      shapes.push({ offset, shape: opcode === 31 ? 'arc' : 'ellipse',
        parameters: floats(opcode === 31 ? 5 : 7), matrix: [...matrix], lineWidth });
    }
    offset += length;
  }
  return shapes;
}

const rarityResults = [];
for (let rarity = 0; rarity <= 8; ++rarity) {
  const variants = [];
  for (const radius of [7, 14, 28, 70, 140]) {
    new Uint8Array(instance.exports.Nf.buffer).fill(0, context, context + 200);
    f32(context, 1); f32(context + 12, 1); f32(context + 24, 1); f32(context + 36, 1);
    memory.setFloat64(context + 96, 1, true);
    f32(radiusComponent + 16, radius); f32(radiusComponent + 20, radius);
    memory.setUint8(radiusComponent + 48, 0); // Recompute bounds for each changed radius.
    memory.setUint8(mob + 13, rarity); put(mob + 32, 0); // Fresh original factory instance.
    put(5044328, 0);
    instance.exports.auditDrawEntity(system, context, entity, 0);
    const bytes = Buffer.from(instance.exports.Nf.buffer, u32(5044336), u32(5044328));
    variants.push({ radius, bytes: bytes.length, sha256: createHash('sha256').update(bytes).digest('hex'),
      primitives: primitives(bytes) });
  }
  assert.equal(new Set(variants.map(value => value.sha256)).size, 1);
  const shapes = variants[0].primitives, body = shapes.find(value => value.shape === 'arc');
  assert.equal(body.parameters[2], 14);
  assert.equal(body.lineWidth, 7);
  assert.equal(shapes.filter(value => value.shape === 'ellipse').length, 2);
  rarityResults.push({ rarity, wireRadiusVariants: variants.map(value => value.radius),
    identicalCommandsAcrossWireRadii: true, commandBytes: variants[0].bytes,
    commandSha256: variants[0].sha256, bodyWorldRadius: 14 * Math.hypot(body.matrix[0], body.matrix[1]),
    primitives: shapes });
}
const definition = instance.exports.auditMobDef(42);
const output = { schema: 'world.sewers-fly-native-render/1', source, sha256,
  probe: 'Original f1450 outer renderer, original mob factory, original f6385 drawing; memory-only extra exports',
  javascriptConsumer: 'reference/2026-12-04/client.js:5 (setTransform), :9 (arc/ellipse), :10 (lineWidth)',
  definition, factoryTableSlot: u32(definition + 144), rendererFunction: 6385,
  rarityScaleTable: Array.from({ length: 10 }, (_, i) => memory.getFloat32(4456564 + i * 4, true)),
  observedImports: [...observedImports].sort(), rarityResults };
const encoded = JSON.stringify(output, null, 2) + '\n';
if (process.argv[2]) fs.writeFileSync(process.argv[2], encoded);
else process.stdout.write(encoded);

// Execute the frozen client's original outer entity renderer and Fly renderer.
// Only the in-memory export section changes; no function body, UI or network.
// Usage: node tools/client/fly-render-audit.mjs [output.json]
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { runtimeLayout } from './runtime-layout.mjs';

const rootPath = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const source = runtimeLayout.source;
const wasm = fs.readFileSync(path.join(rootPath, source));
const sha256 = createHash('sha256').update(wasm).digest('hex');
assert.equal(sha256, runtimeLayout.wasmSha256);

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

const module = await WebAssembly.compile(addExports(wasm, {
  auditMobDef: runtimeLayout.functions.mobDefinition, auditDrawEntity: runtimeLayout.functions.drawEntity,
}));
assert.equal(WebAssembly.Module.imports(module).length, runtimeLayout.importFunctionCount);
let instance;
const imports = {}, observedImports = new Set();
for (const entry of WebAssembly.Module.imports(module)) {
  assert.equal(entry.kind, 'function');
  imports[entry.module] ??= {};
  imports[entry.module][entry.name] = (...args) => {
    observedImports.add(entry.name);
    const memory = instance && new DataView(instance.exports[runtimeLayout.exports.memory].buffer);
    if (entry.name === 'Ja') {
      memory.setUint32(args[0], 0, true); memory.setUint32(args[1], 0, true); return 0;
    }
    if (entry.name === 'Ia') { memory.setUint32(args[0], 0, true); return 0; }
    if (entry.name === 'Qa') {
      new Uint8Array(memory.buffer).copyWithin(args[0], args[1], args[1] + args[2]); return;
    }
    if (entry.name === 'Ga') {
      new Uint8Array(memory.buffer).fill(7, args[0], args[0] + args[1]); return 0;
    }
    if (entry.name === 'c' && args[0] === 4590974) return 1796515200000;
    if (entry.name === 'a') {
      if ([4606279, 4597504, 4606490, 4606563, 4590880].includes(args[0])) return 0;
      if (args[0] === 4606424) {
        const bytes = Buffer.from('en-US\0');
        const pointer = instance.exports[runtimeLayout.exports.allocate](bytes.length);
        new Uint8Array(memory.buffer).set(bytes, pointer);
        return pointer;
      }
    }
    throw new Error(`Unstubbed import ${entry.module}.${entry.name}`);
  };
}
instance = await WebAssembly.instantiate(module, imports);
instance.exports[runtimeLayout.exports.constructors](); // Original global constructors; do not invoke main/startup.
const memory = new DataView(instance.exports[runtimeLayout.exports.memory].buffer);
const u32 = address => memory.getUint32(address, true);
const put = (address, value) => memory.setUint32(address, value, true);
const f32 = (address, value) => memory.setFloat32(address, value, true);
const alloc = size => {
  const pointer = instance.exports[runtimeLayout.exports.allocate](size);
  new Uint8Array(memory.buffer).fill(0, pointer, pointer + size);
  return pointer;
};
const world = alloc(runtimeLayout.renderer.ownerOffset + 1024);
const system = world + runtimeLayout.renderer.ownerOffset, context = alloc(200);
const entity = alloc(runtimeLayout.entity.bytes), style = alloc(96), transform = alloc(400);
const radiusComponent = alloc(96), mob = alloc(48), control = alloc(16);
const animationEntries = alloc(16), animation = alloc(24), handle = 45135868;
put(world + runtimeLayout.world.componentOwner, world);
put(entity, world); put(entity + runtimeLayout.entity.handle, handle);
put(entity + runtimeLayout.entity.radius, radiusComponent);
put(entity + runtimeLayout.entity.style, style);
put(entity + runtimeLayout.entity.transform, transform); put(entity + runtimeLayout.entity.mob, mob);
for (const component of [radiusComponent, style, transform, mob]) put(component, entity);
memory.setUint8(transform + runtimeLayout.transform.worldValid, 1); // Cached world transform: origin, angle zero.
memory.setUint8(mob + runtimeLayout.mob.type, 42);
put(world + runtimeLayout.ecs.animationControl, control);
put(world + runtimeLayout.ecs.animationEntries, animationEntries);
put(world + runtimeLayout.ecs.animationMask, 0);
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
    new Uint8Array(memory.buffer).fill(0, context, context + 200);
    f32(context, 1); f32(context + 12, 1); f32(context + 24, 1); f32(context + 36, 1);
    memory.setFloat64(context + 96, 1, true);
    f32(radiusComponent + runtimeLayout.radius.value, radius); f32(radiusComponent + 20, radius);
    memory.setUint8(radiusComponent + 48, 0); // Recompute bounds for each changed radius.
    memory.setUint8(mob + runtimeLayout.mob.rarity, rarity);
    put(mob + runtimeLayout.mob.renderer, 0); // Fresh original factory instance.
    put(runtimeLayout.globals.canvasCommandBytes, 0);
    instance.exports.auditDrawEntity(system, context, entity, 0);
    const bytes = Buffer.from(memory.buffer, u32(runtimeLayout.globals.canvasCommands),
      u32(runtimeLayout.globals.canvasCommandBytes));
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
  probe: `Original f${runtimeLayout.functions.drawEntity} outer renderer, original mob factory, original f${runtimeLayout.functions.drawFly} drawing; memory-only extra exports`,
  javascriptConsumer: source.replace(/wasm$/, 'js') + ' (native canvas command consumer)',
  definition, factoryTableSlot: u32(definition + 144), rendererFunction: runtimeLayout.functions.drawFly,
  rarityScaleTable: Array.from({ length: 10 }, (_, i) => memory.getFloat32(runtimeLayout.globals.mobRarityScale + i * 4, true)),
  observedImports: [...observedImports].sort(), rarityResults };
const encoded = JSON.stringify(output, null, 2) + '\n';
if (process.argv[2]) fs.writeFileSync(process.argv[2], encoded);
else process.stdout.write(encoded);

// Offline dispatcher probe. Only the command reader runs, with effects disabled.
import fs from 'node:fs';

const module = new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const imports = Object.create(null);
for (const entry of WebAssembly.Module.imports(module)) {
  if (entry.kind !== 'function') throw new Error('unsupported Wasm import');
  imports[entry.module] ??= Object.create(null);
  imports[entry.module][entry.name] = () => {
    throw new Error('reader requires a host call');
  };
}

function createReader() {
  const e = new WebAssembly.Instance(module, imports).exports;
  const memory = Object.values(e).find((value) => value instanceof WebAssembly.Memory);
  if (!memory) throw new Error('missing exported memory');
  const reader = memory.grow(2) * 65536;
  const data = reader + 32;
  const log = reader + 65536;
  return (sample) => {
    const bytes = Buffer.from(sample, 'base64');
    if (bytes.length > log - data) return null;
    const view = new DataView(memory.buffer);
    new Uint8Array(memory.buffer, reader, 32).fill(0);
    new Uint8Array(memory.buffer, data, bytes.length).set(bytes);
    view.setUint32(reader, data, true);
    view.setUint32(reader + 4, bytes.length, true);
    e.traceBase.value = data;
    e.traceEnd.value = data + bytes.length;
    e.traceNext.value = log;
    e.traceDispatch(0, reader, 1);
    const offset = view.getUint32(reader + 8, true);
    const bits = view.getUint32(reader + 12, true);
    const stop = e.traceNext.value;
    if (view.getUint8(reader + 16) || offset > bytes.length || bits > 7 ||
        stop < log || stop >= log + 65536 || (stop - log) % 4) return null;
    return { offset, bits, reads: Array.from(new Uint32Array(memory.buffer, log, (stop - log) / 4)) };
  };
}

const samples = JSON.parse(fs.readFileSync(0, 'utf8'));
let read = createReader();
const results = samples.map((sample) => {
  try {
    return read(sample);
  } catch {
    // A trap may leave the stack pointer or allocator in an intermediate state.
    read = createReader();
    return null;
  }
});
process.stdout.write(JSON.stringify(results));

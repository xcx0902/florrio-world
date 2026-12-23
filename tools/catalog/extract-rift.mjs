import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('../../', import.meta.url));
const build = JSON.parse(fs.readFileSync(path.join(root, 'data/client.json'))).build;
const snapshot = path.join(root, 'reference', build.slice(0, 8));
const provenance = JSON.parse(fs.readFileSync(path.join(snapshot, 'exports/provenance.json')));
const original = fs.readFileSync(path.join(snapshot, 'client.wasm'));
const digest = (bytes) => createHash('sha256').update(bytes).digest('hex');
assert.equal(build, '52618caec8c835bda88ce34c17aa6214ef3f7f84',
  'Rift descriptor selectors must be re-established for a new client build');
assert.equal(digest(original), provenance.wasmSha256);
assert.equal(digest(fs.readFileSync(path.join(snapshot, 'client.js'))), provenance.jsSha256);

const temporary = fs.mkdtempSync(path.join(os.tmpdir(), 'world-rift-catalog-'));
const output = path.join(root, 'data/catalog/rift-exports');
const patches = [
  { function: 7000, field: 'PetalDescriptor.mode (+24)', offset: 104, store: 'i32.store8' },
  { function: 7002, field: 'MobDescriptor.mode (+2)', offset: 90, store: 'i32.store8' },
  { function: 7007, field: 'DropContext.mode (+16)', offset: 40, store: 'i32.store8', local: 3 },
];
const functions = provenance.files.filter((file) =>
  ['_Util_GetPetals', '_Util_GetMobs'].includes(file.function));
const normalize = (bytes) => bytes.at(-1) === 10 ? bytes : Buffer.concat([bytes, Buffer.from('\n')]);

async function extract(wasm) {
  const module = await WebAssembly.compile(wasm);
  let instance;
  const bytes = () => new Uint8Array(instance.exports[provenance.memoryExport].buffer);
  const view = () => new DataView(bytes().buffer);
  const imports = {};
  for (const entry of WebAssembly.Module.imports(module)) {
    imports[entry.module] ??= {};
    imports[entry.module][entry.name] = (...args) => {
      const role = provenance.allowlist.imports[entry.name];
      if (role === 'environSizesGet') {
        view().setUint32(args[0], 0, true);
        view().setUint32(args[1], 0, true);
        return 0;
      }
      if (role === 'environGet') {
        view().setUint32(args[0], 0, true);
        return 0;
      }
      if (role === 'memoryCopy') return void bytes().copyWithin(args[0], args[1], args[1] + args[2]);
      if (role === 'entropyFill') {
        bytes().fill(provenance.environment.entropyFillByte, args[0], args[0] + args[1]);
        return 0;
      }
      if (role === 'selectorDispatch') {
        const behavior = provenance.allowlist.selectors[args[0]];
        if (behavior === 'preferredLanguages') {
          const value = Buffer.from(`${provenance.environment.language}\0`);
          const pointer = instance.exports[provenance.allocate.wasmExport](value.length);
          bytes().set(value, pointer);
          return pointer;
        }
        if (behavior === 'dateNow') return provenance.environment.fixedUnixMilliseconds;
        if (['localStorageUnavailable', 'localStorageGet', 'setDocumentLanguage',
          'registerCustomLanguageUpload', 'performanceClockAvailable'].includes(behavior)) return 0;
      }
      throw new Error(`Unexpected import ${entry.module}.${entry.name}: ${JSON.stringify(args)}`);
    };
  }
  instance = await WebAssembly.instantiate(module, imports);
  instance.exports[provenance.constructor.wasmExport]();
  const files = new Map();
  files.tables = Object.fromEntries([
    ['riftDropThresholds', 442984], ['worldDropThresholds', 443064],
    ['riftMobWeights', 4423056], ['worldMobWeights', 4423136],
    ['riftPetalMultipliers', 4422848], ['worldPetalMultipliers', 4422688],
  ].map(([name, address]) =>
    [name, Array.from({ length: 10 }, (_, index) => view().getFloat64(address + index * 8, true))]));
  files.dropWitness = Array.from({ length: 10 }, (_, mob) =>
    Array.from({ length: 10 }, (_, rarity) => instance.exports.fg(0.25, mob, rarity)));
  if (instance.exports.__rift_drop) {
    const context = instance.exports[provenance.allocate.wasmExport](40);
    bytes().fill(0, context, context + 40);
    view().setFloat64(context, 1, true);
    bytes()[context + 12] = 10;
    bytes()[context + 13] = 10;
    bytes()[context + 16] = 1;
    files.petalDropWitness = [
      { mob: 3, petal: 2, baseChance: .25 },
      { mob: 1, petal: 3, baseChance: .15 },
      { mob: 1, petal: 18, baseChance: .05 },
      { mob: 1, petal: 77, baseChance: .005 },
      { mob: 18, petal: 4, baseChance: 1 },
      { mob: 63, petal: 80, baseChance: 1 },
      { mob: 70, petal: 93, baseChance: .002 },
      { mob: 78, petal: 104, baseChance: 1 },
    ].map((entry) => ({
      ...entry,
      chances: Array.from({ length: 10 }, (_, mob) => Array.from({ length: 10 }, (_, rarity) => {
        bytes()[context + 24] = entry.petal;
        bytes()[context + 25] = rarity;
        return instance.exports.__rift_drop(entry.mob, mob, context, context + 24, entry.baseChance);
      })),
    }));
  }
  for (const entry of functions) {
    const passes = [];
    for (let pass = 0; pass < 2; pass++) {
      const pointer = instance.exports[entry.wasmExport]();
      assert(pointer > 0 && pointer < bytes().length);
      const end = bytes().indexOf(0, pointer);
      assert(end >= pointer && end - pointer < 8 * 1024 * 1024);
      passes.push(normalize(Buffer.from(bytes().slice(pointer, end))));
    }
    assert.deepEqual(passes[0], passes[1], `${entry.function}: repeated extraction`);
    files.set(path.basename(entry.path), passes[0]);
  }
  return files;
}

try {
  const version = execFileSync('wasm2wat', ['--version'], { encoding: 'utf8' }).trim();
  assert.equal(version, '1.0.42', 'Use the evidence-matched WABT version');
  const watPath = path.join(temporary, 'client.wat');
  execFileSync('wasm2wat', [path.join(snapshot, 'client.wasm'), '-o', watPath]);
  const wat = fs.readFileSync(watPath, 'utf8');
  let modified = wat;
  for (const patch of patches) {
    const start = modified.indexOf(`  (func (;${patch.function};) `);
    const end = modified.indexOf('\n  (func ', start + 1);
    assert(start >= 0 && end > start, `Function ${patch.function}`);
    const source = modified.slice(start, end);
    const expression = new RegExp(
      `(local\\.get ${patch.local ?? 0}\\n[ ]+i32\\.const )0(\\n[ ]+${patch.store.replace('.', '\\.')}` +
      ` offset=${patch.offset}\\n)`, 'g');
    const matches = [...source.matchAll(expression)];
    assert.equal(matches.length, 1, `One explicit zero initialization for ${patch.field}`);
    const replacement = source.replace(expression, (_, before, after) => `${before}1${after}`);
    modified = modified.slice(0, start) + replacement + modified.slice(end);
  }
  modified = modified.replace('\n  (export "fg" (func 7007))',
    '\n  (export "fg" (func 7007))\n  (export "__rift_drop" (func 1262))');
  assert(modified.includes('(export "__rift_drop" (func 1262))'));
  const modifiedWat = path.join(temporary, 'rift.wat');
  const modifiedWasm = path.join(temporary, 'rift.wasm');
  fs.writeFileSync(modifiedWat, modified);
  execFileSync('wat2wasm', [modifiedWat, '-o', modifiedWasm]);
  const patched = fs.readFileSync(modifiedWasm);
  const baseline = await extract(original);
  for (const [name, bytes] of baseline)
    assert.deepEqual(bytes, fs.readFileSync(path.join(snapshot, 'exports', name)),
      `Original ${name}: exact world export replay`);
  const first = await extract(patched);
  const second = await extract(patched);
  assert.deepEqual(first.tables, second.tables, 'Tables: independent Rift runs');
  assert.deepEqual(first.dropWitness, second.dropWitness, 'Drop utility: independent Rift runs');
  assert.deepEqual(first.petalDropWitness, second.petalDropWitness,
    'Petal-specific drop calculator: independent Rift runs');
  fs.mkdirSync(output, { recursive: true });
  const files = [];
  for (const [name, bytes] of first) {
    assert.deepEqual(bytes, second.get(name), `${name}: independent Rift runs`);
    assert.notDeepEqual(bytes, baseline.get(name), `${name}: mode-specific data`);
    const records = bytes.toString('utf8').trimEnd().split('\n').map(JSON.parse);
    fs.writeFileSync(path.join(output, name), bytes);
    files.push({ path: name, sha256: digest(bytes), bytes: bytes.length, records: records.length });
  }
  const evidence = {
    schema: 'world.rift-catalog-extraction/1', clientBuild: build,
    originalWasmSha256: digest(original), originalWatSha256: digest(wat),
    extractionWasmSha256: digest(patched), extractionWatSha256: digest(modified),
    wabtVersion: version, constructor: provenance.constructor,
    functions: functions.map(({ function: name, wasmExport }) => ({ function: name, wasmExport })),
    patches, worldExportsReplayedExactly: true, repeatedCallsIdentical: true,
    independentRiftRunsIdentical: true,
    reproduction: 'node tools/catalog/extract-rift.mjs',
    method: 'Set three utility scaffolds\' descriptor/context mode constants from 0 to 1; ' +
      'execute unchanged original petal/mob constructors, tooltips, serialization and drop logic. ' +
      'Expose original function 1262 to collect petal-specific drop witnesses.',
    limitations: [
      'The extraction utility scaffolds are modified in the recorded mode constants; ' +
        'this is not an unmodified _Util_GetPetals/_Util_GetMobs return value.',
      'Client tooltip and base-drop data do not establish official server AI or spawn schedules.',
      'World simulation radii and behavior logic are shared; no Rift recording calibrated them.',
    ], tables: first.tables, dropWitness: first.dropWitness,
    petalDropWitness: first.petalDropWitness, files,
  };
  fs.writeFileSync(path.join(output, 'provenance.json'), JSON.stringify(evidence, null, 2) + '\n');
  console.log(JSON.stringify({ clientBuild: build, files,
    worldExportsReplayedExactly: true, independentRiftRunsIdentical: true,
    petalDropWitnesses: first.petalDropWitness.length }, null, 2));
} finally {
  fs.rmSync(temporary, { recursive: true, force: true });
}

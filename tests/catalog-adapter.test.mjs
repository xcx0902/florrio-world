import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import vm from 'node:vm';

const source = readFileSync(new URL('../web/catalog.js', import.meta.url), 'utf8');
const snapshot = new URL('../reference/52618cae/', import.meta.url);
const wasm = readFileSync(new URL('client.wasm', snapshot));
const provenance = JSON.parse(readFileSync(new URL('exports/provenance.json', snapshot)));
const catalog = (name) => JSON.parse(readFileSync(new URL(`../data/catalog/${name}.json`, import.meta.url)));
const rows = (text) => text.trim().split('\n').map(JSON.parse);
const keyOf = (key) => key.replace(/^(Petal|Mob)\/Attribute\//, '').replaceAll('/', '_')
  .replace(/([a-z0-9])([A-Z])/g, '$1_$2').replace(/([A-Z])([A-Z][a-z])/g, '$1_$2').toLowerCase();

function growableFixture() {
  const bytes = new Uint8Array(wasm), cursor = { at: 8 };
  const read = () => {
    let value = 0, shift = 0, byte;
    do { byte = bytes[cursor.at++]; value += (byte & 127) * 2 ** shift; shift += 7; } while (byte & 128);
    return value;
  };
  while (cursor.at < bytes.length) {
    const id = bytes[cursor.at++], size = read(), end = cursor.at + size;
    if (id === 5) {
      assert.equal(read(), 1);
      assert.equal(read(), 1);
      const initial = read(), at = cursor.at, maximum = read();
      assert.equal(initial, maximum);
      assert.notEqual(maximum % 128, 127);
      // This frozen client fixes memory at 256 MiB. Only this fixture raises
      // its maximum by one page; production retains the original memory limits.
      ++bytes[at];
      return bytes;
    }
    cursor.at = end;
  }
  throw new Error('Missing native memory section');
}

async function client(policy, { growable = false, hooks = {} } = {}) {
  let native;
  const heap = () => new Uint8Array(native.Nf.buffer);
  const view = () => new DataView(native.Nf.buffer);
  const runtime = { ...hooks };
  const window = { __worldPolicy: policy, async fetch() {
    const bytes = growable ? growableFixture() : new Uint8Array(wasm);
    return { ok: true, arrayBuffer: async () => bytes.buffer };
  } };
  const testSource = source.replace('      captures.clear();', '      window.__worldCatalogAnalysis = analysis;\n      captures.clear();');
  vm.runInNewContext(testSource, { window, WebAssembly, TextEncoder, TextDecoder, performance });
  window.__worldInstallCatalog(runtime);
  const imports = { a: {} };
  const module = new WebAssembly.Module(wasm);
  for (const entry of WebAssembly.Module.imports(module)) imports.a[entry.name] = (...args) => {
    const [a, b, c] = args, role = provenance.allowlist.imports[entry.name];
    if (role === 'environSizesGet') { view().setUint32(a, 0, true); view().setUint32(b, 0, true); return 0; }
    if (role === 'environGet') { view().setUint32(a, 0, true); return 0; }
    if (role === 'memoryCopy') return void heap().copyWithin(a, b, b + c);
    if (role === 'entropyFill') { heap().fill(7, a, a + b); return 0; }
    if (role === 'selectorDispatch') {
      const behavior = provenance.allowlist.selectors[a];
      if (behavior === 'preferredLanguages') {
        const bytes = Buffer.from('en-US\0'), at = native.Qf(bytes.length);
        heap().set(bytes, at); return at;
      }
      if (behavior === 'dateNow') return provenance.environment.fixedUnixMilliseconds;
      if (['performanceClockAvailable', 'localStorageGet', 'localStorageUnavailable',
        'setDocumentLanguage', 'registerCustomLanguageUpload'].includes(behavior)) return 0;
    }
    throw new Error(`Unexpected import ${entry.name}: ${args}`);
  };
  native = (await new Promise((resolve, reject) => {
    runtime.onAbort = reject;
    runtime.instantiateWasm(imports, resolve);
  })).exports;
  runtime.asm = native;
  native.Of();
  runtime.onRuntimeInitialized?.();
  const text = (fn) => { const at = fn(), bytes = heap(); return Buffer.from(bytes.subarray(at, bytes.indexOf(0, at))).toString(); };
  const resolved = (records, sid, rarity) => Object.assign({}, ...records.find((r) => r.sid === sid).rarities.slice(0, rarity + 1));
  const panel = (kind, id, rarity, configure = () => {}) => {
    const binding = window.__worldCatalog.bindings.find((b) => b.kind === kind && b.id === id && b.rarities.includes(rarity));
    const table = native.yg, descriptor = native.Qf(32), output = native.Qf(16);
    heap().fill(0, descriptor, descriptor + 32);
    heap()[descriptor] = id;
    heap()[descriptor + 1] = rarity;
    heap()[descriptor + (kind === 1 ? 24 : 2)] = policy.rift ? 1 : 0;
    configure(descriptor);
    const object = table.get(binding.factory)(descriptor);
    table.get(view().getUint32(binding.vtable + binding.tooltipOffset, true))(output, object, 0);
    const lines = [];
    const count = view().getUint32(output + 4, true), start = view().getUint32(output + 12, true);
    assert.ok(count < 1000);
    for (let i = 0; i < count; ++i) {
      const row = start + i * 32, spans = view().getUint32(row, true), at = view().getUint32(row + 8, true);
      let line = '';
      for (let j = 0; j < spans; ++j) {
        const span = at + j * 56;
        if (heap()[span + 52] !== 0) continue;
        const string = span + 24, long = !!(heap()[string + 11] & 128);
        const offset = long ? view().getUint32(string, true) : string;
        const size = long ? view().getUint32(string + 4, true) : heap()[string + 11];
        line += Buffer.from(heap().subarray(offset, offset + size)).toString();
      }
      lines.push(line);
    }
    table.get(view().getUint32(binding.vtable + 4, true))(object);
    native.Pf(descriptor);
    native.Pf(output);
    return lines;
  };
  return { native, runtime, window, heap, view, text, resolved, panel,
    petals: () => rows(text(native.dg)), mobs: () => rows(text(native.cg)),
    petalNumCopies(id, rarity) {
      const binding = window.__worldCatalog.bindings.find((b) => b.kind === 1 && b.id === id && b.rarities.includes(rarity));
      const descriptor = native.Qf(32); heap().fill(0, descriptor, descriptor + 32);
      heap()[descriptor] = id; heap()[descriptor + 1] = rarity;
      const object = native.yg.get(binding.factory)(descriptor);
      const offset = window.__worldCatalogAnalysis.plans[0].getters.find((g) => g.field === 'numCopies').offset;
      const value = native.yg.get(view().getUint32(binding.vtable + offset, true))(object);
      native.yg.get(view().getUint32(binding.vtable + 4, true))(object); native.Pf(descriptor);
      return value;
    },
  };
}

test('default catalog preserves every native petal and mob export byte for byte', async () => {
  const c = await client({ catalog: catalog('catalog') });
  for (const [fn, file] of [[c.native.dg, 'petals'], [c.native.cg, 'mobs']]) {
    const actual = c.text(fn).split('\n'), expected = readFileSync(new URL(`exports/${file}.jsonl`, snapshot), 'utf8').split('\n');
    assert.equal(actual.length, expected.length);
    actual.forEach((line, i) => assert.equal(line, expected[i], `${file} record ${i}`));
  }
  assert.equal(c.window.__worldCatalog.descriptors, 191);
  assert.equal(c.window.__worldCatalog.changedTiers, 0);
});

for (const name of ['summon-buff', 'balance', 'rift']) {
  test(`${name} catalog covers all native attribute values and timing fields`, async () => {
    const selected = catalog(name), c = await client({ catalog: selected, rift: name === 'rift' });
    for (const [kind, records] of [['petals', c.petals()], ['mobs', c.mobs()]]) {
      for (const entry of selected[kind]) {
        if (!records.some((r) => r.id === entry.id)) continue;
        let derived = {};
        for (let rarity = 0; rarity < 10; ++rarity) {
          Object.assign(derived, entry.rarities[rarity].derived);
          const displayed = c.resolved(records, entry.sid, rarity);
          for (const [key, ...values] of displayed.tooltip || []) {
            const attribute = keyOf(key);
            const expected = derived.attributes?.[attribute];
            if (typeof expected === 'number') assert.ok(Math.abs(values[0] - expected) < Math.max(1e-5, Math.abs(expected) * 1e-6),
              `${name}/${entry.sid}/${rarity}/${attribute}: ${values[0]} != ${expected}`);
          }
          if (kind === 'petals' && derived.reloadMs !== undefined && displayed.reloadTime !== undefined)
            assert.equal(displayed.reloadTime, derived.reloadMs);
        }
      }
    }
  });
}

test('every native class and rarity accepts independent attribute and getter changes', async () => {
  const selected = catalog('catalog');
  for (const kind of ['petals', 'mobs']) {
    for (const entry of selected[kind]) {
      for (const row of entry.rarities) {
        if (!row.derived) continue;
        const old = row.derived, next = {};
        if (old.attributes) next.attributes = JSON.parse(JSON.stringify(old.attributes), (_, value) =>
          typeof value === 'number' ? value + 17 + row.rarity : value);
        for (const field of ['reloadMs', 'activationMs', 'numCopies', 'spawnManaCost']) {
          if (old[field] !== undefined) next[field] = old[field] + 17 + row.rarity;
        }
        row.derived = next;
      }
    }
  }
  const c = await client({ catalog: selected });
  for (const [kind, records] of [['petals', c.petals()], ['mobs', c.mobs()]]) {
    for (const entry of selected[kind]) {
      if (!records.some((r) => r.id === entry.id)) continue;
      const derived = {};
      for (let rarity = 0; rarity < 10; ++rarity) {
        Object.assign(derived, entry.rarities[rarity].derived);
        const raw = c.resolved(records, entry.sid, rarity);
        for (const [key, ...values] of raw.tooltip || []) {
          const value = derived.attributes[keyOf(key)];
          const expected = value === true && values.length === 0 ? []
            : Array.isArray(value) && typeof value[0] !== 'string' ? value : [value];
          assert.equal(values.length, expected.length);
          values.forEach((value, i) => {
            if (typeof value === 'number') assert.ok(Math.abs(value - expected[i]) <= Math.max(1e-5, Math.abs(expected[i]) * 1e-6),
              `${kind}/${entry.sid}/${rarity}/${key}: ${value} != ${expected[i]}`);
            else assert.deepEqual(value, expected[i]);
          });
        }
        if (kind === 'petals') {
          for (const [key, field] of [['reloadTime', 'reloadMs'], ['activationTime', 'activationMs'],
            ['numCopies', 'numCopies'], ['spawnManaCost', 'spawnManaCost']]) {
            if (derived[field] !== undefined) assert.ok(Math.abs(raw[key] - derived[field]) <= Math.max(1e-5, Math.abs(derived[field]) * 1e-6),
              `${entry.sid}/${rarity}/${field}: ${raw[key]} != ${derived[field]}`);
          }
        }
      }
    }
  }
});

test('nonuniform arbitrary petal and mob rules use native virtual tooltips and getters', async () => {
  const selected = catalog('catalog');
  const basic = selected.petals.find((p) => p.sid === 'basic');
  for (let rarity = 0; rarity < 9; ++rarity) {
    const d = basic.rarities[rarity].derived;
    d.health = d.attributes.health = 101 + rarity * 17;
    d.damage = d.attributes.damage = 203 + rarity * 19;
    d.reloadMs = 1234 + rarity * 121;
    d.activationMs = 345 + rarity * 13;
    d.numCopies = 2 + rarity;
  }
  const mob = selected.mobs.find((m) => m.sid === 'bee');
  for (let rarity = 0; rarity < 9; ++rarity) {
    const d = mob.rarities[rarity].derived;
    d.health = d.attributes.health = 307 + rarity * 29;
    d.damage = d.attributes.damage = 409 + rarity * 31;
    d.armor = d.attributes.armor = 11 + rarity;
  }
  const c = await client({ catalog: selected }, { growable: true });
  const petals = c.petals(), mobs = c.mobs();
  for (let rarity = 0; rarity < 10; ++rarity) {
    const tier = Math.min(rarity, 8), p = c.resolved(petals, 'basic', rarity), m = c.resolved(mobs, 'bee', rarity);
    assert.deepEqual(p.tooltip.map((row) => row[1]), [101 + tier * 17, 203 + tier * 19]);
    assert.equal(p.reloadTime, 1234 + tier * 121);
    assert.equal(p.activationTime, 345 + tier * 13);
    assert.equal(p.numCopies, 2 + tier);
    assert.deepEqual(m.tooltip.map((row) => row[1]), [307 + tier * 29, 409 + tier * 31, 11 + tier]);
  }
  c.native.Nf.grow(1);
  assert.match(c.panel(1, basic.id, 8).join('\n'), /Health: 237[\s\S]*Damage: 355/);
});

test('Mark cancellation removes only its confinement attribute through the shared appender', async () => {
  const c = await client({ catalog: catalog('balance'), cancelMarkConfinement: true });
  const petals = c.petals();
  for (let rarity = 0; rarity < 10; ++rarity) {
    const tooltip = c.resolved(petals, 'mark', rarity).tooltip;
    assert.ok(tooltip.some(([key]) => key === 'Petal/Attribute/Health'));
    assert.ok(tooltip.every(([key]) => key !== 'Petal/Attribute/LockInHel'));
  }
});

test('native panels format arbitrary changes without calling utility exports', async () => {
  const selected = catalog('catalog');
  const basic = selected.petals.find((p) => p.sid === 'basic');
  basic.rarities[0].derived.health = 101;
  basic.rarities[0].derived.attributes.damage = 203;
  basic.rarities[0].derived.attributes.radius = 12.5;
  const bee = selected.mobs.find((m) => m.sid === 'bee');
  bee.rarities[0].derived.health = 307;
  bee.rarities[0].derived.attributes.damage = 409;
  const c = await client({ catalog: selected });
  assert.match(c.panel(1, basic.id, 0).join('\n'), /Health: 101[\s\S]*Damage: 203[\s\S]*Radius: 12\.5/);
  assert.match(c.panel(2, bee.id, 0).join('\n'), /Health: 307[\s\S]*Damage: 409/);
});

test('compound values, new rows, removed rows and typed entity references use native formatting', async () => {
  const selected = catalog('catalog');
  const basic = selected.petals.find((p) => p.sid === 'basic');
  Object.assign(basic.rarities[0].derived.attributes, { damage: null, poison: [99, 3], contents_no_rarity: [2, ['mb', 'bee']] });
  const iris = selected.petals.find((p) => p.sid === 'iris');
  iris.rarities[0].derived.attributes.poison_per_second = 7;
  const triangle = selected.petals.find((p) => p.sid === 'triangle');
  triangle.rarities[0].derived.attributes.damage_plus_per_petal = [17, 23, ['p', 'rose', 'super']];
  const rock = selected.mobs.find((m) => m.sid === 'rock');
  rock.rarities[0].derived.attributes.health_range = [100, 140];
  const c = await client({ catalog: selected });
  const petals = c.petals();
  const tooltip = c.resolved(petals, 'basic', 0).tooltip;
  assert.ok(tooltip.every(([key]) => key !== 'Petal/Attribute/Damage'));
  assert.deepEqual(tooltip.find(([key]) => key === 'Petal/Attribute/Poison').slice(1), [99, 3]);
  assert.deepEqual(tooltip.find(([key]) => key === 'Petal/Attribute/ContentsNoRarity').slice(1), [2, ['mb', 'bee']]);
  assert.deepEqual(c.resolved(petals, 'iris', 0).tooltip.find(([key]) => key === 'Petal/Attribute/Poison').slice(1), [70, 7]);
  assert.deepEqual(c.resolved(petals, 'triangle', 0).tooltip.find(([key]) => key === 'Petal/Attribute/DamagePlusPerPetal').slice(1),
    [17, 23, ['p', 'rose', 'super']]);
  assert.deepEqual(c.resolved(c.mobs(), 'rock', 0).tooltip.find(([key]) => key === 'Mob/Attribute/HealthRange').slice(1), [100, 140]);
  assert.match(c.panel(1, basic.id, 0).join('\n'), /Poison[\s\S]*Bee/);
});

test('unsupported catalog identities fail before client startup', async () => {
  const selected = catalog('catalog');
  selected.clientBuild = 'unknown';
  await assert.rejects(client({ catalog: selected }), /unsupported catalog identity/);
});

test('existing initialization callbacks observe catalog changes before the client starts', async () => {
  let called = 0;
  await client({ catalog: catalog('balance') }, { hooks: { onRuntimeInitialized() {
    ++called;
    const start = this.asm.dg(), heap = new Uint8Array(this.asm.Nf.buffer);
    const records = rows(Buffer.from(heap.subarray(start, heap.indexOf(0, start))).toString());
    const stick = records.find((r) => r.sid === 'stick').rarities[0];
    assert.equal(stick.tooltip.find(([key]) => key === 'Petal/Attribute/MobHealth')[1], 60);
  } } });
  assert.equal(called, 1);
});

test('without a policy catalog the streaming fallback runs the original native module', async () => {
  const c = await client({});
  assert.equal(c.window.__worldCatalog, undefined);
  assert.equal(c.text(c.native.dg), readFileSync(new URL('exports/petals.jsonl', snapshot), 'utf8'));
});

test('malformed attribute arguments and getter values fail during initialization', async () => {
  for (const field of ['poison', 'reloadMs', 'numCopies']) {
    const selected = catalog('catalog'), d = selected.petals.find((p) => p.sid === 'iris').rarities[0].derived;
    if (field === 'poison') d.attributes.poison = [1];
    else d[field] = -1;
    await assert.rejects(client({ catalog: selected }), /catalog (attribute arity changed|getter)/);
  }
});


test('Unique Mjolnir retains its rarity-specific one-copy native default in every catalog', async () => {
  for (const name of ['catalog', 'summon-buff', 'balance', 'rift']) {
    const c = await client({ catalog: catalog(name), rift: name === 'rift' });
    const mjolnir = c.petals().find((p) => p.id === 94);
    assert.equal(c.petalNumCopies(94, 9), 1, `${name} Unique Mjolnir`);
    assert.equal(mjolnir.rarities[9].numCopies ?? 1, 1, `${name} Unique Mjolnir export`);
    assert.equal(c.petalNumCopies(94, 7), 3, `${name} Fragment (Mjolnir Super) regression`);
  }
});

test('explicit Unique Mjolnir copies are adjustable while an omitted count retains its native default', async () => {
  const selected = catalog('summon-buff');
  const mjolnir = selected.petals.find((p) => p.id === 94);
  mjolnir.rarities[9].derived.numCopies = 2;
  const explicit = await client({ catalog: selected });
  assert.equal(explicit.petalNumCopies(94, 9), 2);
  assert.equal(explicit.petalNumCopies(94, 8), 3);
});

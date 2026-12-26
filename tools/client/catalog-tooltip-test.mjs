import assert from 'node:assert/strict';
import { mkdtemp, mkdir, readFile, rm, symlink, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { root } from './verify.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readCombatScene } from './combat-observation.mjs';

const output = path.join(root, 'reports/local/catalog-tooltips');
const temporary = await mkdtemp(path.join(tmpdir(), 'world-catalog-tooltips-'));
await mkdir(output, { recursive: true });
const report = { status: 'failed', catalogs: [] };
const keyOf = (key) => key.replace(/^(Petal|Mob)\/Attribute\//, '').replaceAll('/', '_')
  .replace(/([a-z0-9])([A-Z])/g, '$1_$2').replace(/([A-Z])([A-Z][a-z])/g, '$1_$2').toLowerCase();
function equal(actual, expected, label) {
  if (typeof expected === 'number') {
    assert.equal(typeof actual, 'number', label);
    assert.ok(Math.abs(actual - expected) <= Math.max(1e-5, Math.abs(expected) * 1e-6), `${label}: ${actual} != ${expected}`);
  } else if (Array.isArray(expected)) {
    assert.equal(actual.length, expected.length, label);
    expected.forEach((value, i) => equal(actual[i], value, label));
  } else assert.equal(actual, expected, label);
}
let browser;
try {
  browser = await launchBrowser();
  for (const name of ['catalog', 'summon-buff', 'balance', 'rift', 'custom']) {
    let catalogPath = path.join(root, `data/catalog/${name === 'custom' ? 'catalog' : name}.json`);
    const catalog = JSON.parse(await readFile(catalogPath, 'utf8'));
    if (name === 'custom') {
      const basic = catalog.petals.find((p) => p.sid === 'basic');
      const bee = catalog.mobs.find((m) => m.sid === 'bee');
      for (let rarity = 0; rarity < 9; ++rarity) {
        const p = basic.rarities[rarity].derived, m = bee.rarities[rarity].derived;
        p.health = p.attributes.health = 101 + rarity * 17;
        p.damage = p.attributes.damage = 203 + rarity * 19;
        p.reloadMs = 1234 + rarity * 121;
        p.numCopies = 2 + rarity;
        p.attributes.poison = [99 + rarity, 3 + rarity];
        m.health = m.attributes.health = 307 + rarity * 29;
        m.damage = m.attributes.damage = 409 + rarity * 31;
      }
      await mkdir(path.join(temporary, 'catalog'));
      await symlink(path.join(root, 'data/behaviors'), path.join(temporary, 'behaviors'));
      catalogPath = path.join(temporary, 'catalog/custom.json');
      await writeFile(catalogPath, JSON.stringify(catalog));
    }
    const host = await startWorldHost({
      ...(name === 'rift' ? { rift: true } : { catalog: catalogPath }),
      database: path.join(temporary, `${name}.sqlite`),
      worldThreads: 1,
    });
    let observed;
    try {
      observed = await observedPage(browser, host.url);
      const { page, errors, external } = observed;
      await page.locator('#server-guide-close').click();
      const actual = await page.evaluate(() => {
        const read = (fn) => {
          const start = fn(), heap = Module.HEAPU8, end = heap.indexOf(0, start);
          if (!start || end < start || end - start > 8 * 1024 * 1024) throw new Error('Invalid native catalog export');
          return new TextDecoder().decode(heap.subarray(start, end)).trim().split('\n').map(JSON.parse);
        };
        return { policy: window.__worldPolicy, petals: read(Module._Util_GetPetals), mobs: read(Module._Util_GetMobs),
          adapter: { status: __worldCatalog.status, descriptors: __worldCatalog.descriptors,
            classes: __worldCatalog.classes, changedTiers: __worldCatalog.changedTiers, initializationMs: __worldCatalog.initializationMs } };
      });
      assert.deepEqual(actual.policy.catalog, catalog);
      assert.equal(actual.adapter.status, 'ready');
      assert.equal(actual.adapter.descriptors, 191);
      let checked = 0;
      for (const kind of ['petals', 'mobs']) {
        for (const displayed of actual[kind]) {
          const expected = catalog[kind].find((e) => e.id === displayed.id);
          const raw = {}, derived = {};
          for (let rarity = 0; rarity < 10; ++rarity) {
            Object.assign(raw, displayed.rarities[rarity]);
            Object.assign(derived, expected.rarities[rarity].derived);
            for (const [key, ...values] of raw.tooltip || []) {
              const value = derived.attributes[keyOf(key)];
              const expectedValues = value === true && values.length === 0 ? []
                : Array.isArray(value) && typeof value[0] !== 'string' ? value : [value];
              equal(values, expectedValues, `${name}/${kind}/${displayed.sid}/${rarity}/${key}`);
              ++checked;
            }
            if (kind === 'petals') {
              for (const [key, field, fallback] of [['reloadTime', 'reloadMs', 0], ['activationTime', 'activationMs', 0],
                ['numCopies', 'numCopies', 1], ['spawnManaCost', 'spawnManaCost', 0]]) {
                if (derived[field] === undefined) continue;
                equal(raw[key] ?? fallback, derived[field], `${name}/${displayed.sid}/${rarity}/${field}`);
                ++checked;
              }
            }
          }
        }
      }
      assert.deepEqual(errors, []);
      assert.deepEqual(external, []);
      let panel;
      if (name === 'custom') {
        const until = async (read, predicate, label) => {
          const deadline = Date.now() + 15000;
          let value;
          do {
            value = await read();
            if (predicate(value)) return value;
            await page.waitForTimeout(50);
          } while (Date.now() < deadline);
          throw new Error(`${label}: ${JSON.stringify(value)}`);
        };
        const clickLabel = async (text) => {
          const labels = await until(() => readNativeUi(page), (labels) => labels.some((l) => l.text === text), text);
          const label = labels.find((l) => l.text === text);
          await page.mouse.move(label.x, label.y);
          await page.mouse.click(label.x, label.y, { delay: 80 });
        };
        await clickLabel('Play as guest');
        await clickLabel('Ready');
        await until(() => readCombatScene(page), (s) => s.entities.some((e) => e.player), 'native flower');
        await page.mouse.click(33, 742, { delay: 80 });
        await until(() => readNativeUi(page), (labels) => labels.some((l) => l.text === 'Inventory'), 'native inventory');
        await page.waitForTimeout(400);
        await page.mouse.move(506, 801, { steps: 4 });
        panel = await until(() => readNativeUi(page), (labels) =>
          ['101', '203', '99 (3/s)', '1.2s'].every((number) => labels.some((l) => l.text.trim() === number)), 'custom native tooltip');
        panel = panel.map((label) => label.text);
        assert.deepEqual(errors, []);
      }
      await page.screenshot({ path: path.join(output, `${name}.png`) });
      report.catalogs.push({ name, checked, adapter: actual.adapter, ...(panel ? { panel } : {}), status: 'passed' });
      console.log(`${name}: ${checked} native catalog values passed`);
    } finally {
      await observed?.context.close();
      await host.close();
    }
  }
  report.status = 'passed';
} catch (error) {
  report.failure = { message: error.message, stack: error.stack };
  process.exitCode = 1;
} finally {
  await browser?.close();
  await rm(temporary, { recursive: true, force: true });
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  console.log(`${report.status}: ${path.join(output, 'report.json')}`);
}

import assert from 'node:assert/strict';
import { mkdtemp, mkdir, readFile, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { root } from './verify.mjs';

const output = path.join(root, 'reports/local/catalog-tooltips');
const temporary = await mkdtemp(path.join(tmpdir(), 'world-catalog-tooltips-'));
await mkdir(output, { recursive: true });
const report = { status: 'failed', catalogs: [] };
let browser;
try {
  browser = await launchBrowser();
  for (const name of ['catalog', 'summon-buff', 'balance']) {
    const catalogPath = path.join(root, `data/catalog/${name}.json`);
    const catalog = JSON.parse(await readFile(catalogPath, 'utf8'));
    const host = await startWorldHost({
      catalog: catalogPath,
      database: path.join(temporary, `${name}.sqlite`),
      worldThreads: 1,
    });
    let observed;
    try {
      observed = await observedPage(browser, host.url);
      const { page, errors } = observed;
      const actual = await page.evaluate(() => {
        const start = Module._Util_GetPetals();
        let end = start;
        const limit = Math.min(Module.HEAPU8.length, start + 8 * 1024 * 1024);
        while (end < limit && Module.HEAPU8[end]) ++end;
        if (!start || end === limit) throw new Error('Invalid native petal export');
        const text = new TextDecoder().decode(Module.HEAPU8.subarray(start, end));
        return { policy: window.__worldPolicy, petals: text.trim().split('\n').map(JSON.parse) };
      });
      assert.deepEqual(actual.policy.catalog, catalog);
      let checked = 0;
      for (const sid of ['stick', 'magic_stick', 'beetle_egg', 'ant_egg', 'jelly', 'mark']) {
        const expected = catalog.petals.find((petal) => petal.sid === sid);
        const displayed = actual.petals.find((petal) => petal.sid === sid);
        let tooltip = [];
        let attributes = {};
        let reloadMs;
        let displayedReload;
        for (let tier = 0; tier < 10; ++tier) {
          const derived = expected.rarities[tier].derived;
          if (derived?.attributes) attributes = derived.attributes;
          if (derived?.reloadMs !== undefined) reloadMs = derived.reloadMs;
          const row = displayed.rarities[tier];
          if (row.tooltip) tooltip = row.tooltip;
          if (row.reloadTime !== undefined) displayedReload = row.reloadTime;
          const fields = sid === 'jelly' ? [['Knockback', 'knockback']]
            : sid === 'mark' ? [['LockInHel', 'lock_in_hel']]
              : [['MobHealth', 'mob_health'], ['MobDamage', 'mob_damage']];
          for (const [label, attribute] of fields) {
            const value = tooltip.find(([key]) => key === `Petal/Attribute/${label}`)?.[1];
            const expectedValue = attributes[attribute];
            assert.equal(typeof value, 'number', `${name}/${sid}/${tier}/${label} missing`);
            assert.ok(Math.abs(value - expectedValue) <= Math.max(1e-5, Math.abs(expectedValue) * 1e-6),
              `${name}/${sid}/${tier}/${label}: ${value} != ${expectedValue}`);
            ++checked;
          }
          if (sid === 'jelly') assert.equal(displayedReload, reloadMs);
        }
      }
      assert.deepEqual(errors, []);
      await page.screenshot({ path: path.join(output, `${name}.png`) });
      report.catalogs.push({ name, checked, status: 'passed' });
      console.log(`${name}: ${checked} native tooltip values passed`);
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

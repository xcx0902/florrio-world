import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from './native-ui.mjs';

// All talent operations use the frozen client's controls. SQLite only seeds
// experience in the isolated fixture and observes committed account state.
const temporary = await mkdtemp(path.join(os.tmpdir(), 'world-talents-browser-'));
const database = path.join(temporary, 'guests.sqlite');
const output = path.resolve(process.env.WORLD_TALENTS_OUTPUT || 'reports/local/talents');
await mkdir(output, { recursive: true });
const sql = (query, parameters = []) => JSON.parse(execFileSync('python3', [
  '-c',
  'import sqlite3,json,sys\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' rows=db.execute(sys.argv[2],json.loads(sys.argv[3])).fetchall()\n' +
    ' print(json.dumps(rows))',
  database, query, JSON.stringify(parameters),
], { encoding: 'utf8' }));
const host = await startWorldHost({
  nativeBinary: path.resolve('build/world/native/world_host_dev'), database,
});
const browser = await launchBrowser();
try {
  const observed = await observedPage(browser, host.url);
  const { page } = observed;
  await observeNativeUi(page);
  const until = async (read, predicate, description) => {
    const deadline = Date.now() + 15000;
    while (Date.now() < deadline) {
      const value = await read();
      if (predicate(value)) return value;
      await page.waitForTimeout(50);
    }
    throw new Error(`Timed out: ${description}`);
  };
  const state = async () => (await (await fetch(host.url + 'world/test/state')).json())
    .connections.map(c => c.session).filter(s => s?.identified && s.currentController);
  const labels = () => page.evaluate(() => Object.entries(window.__worldProbe.labelLastSeen)
    .filter(([, seen]) => performance.now() - seen < 200).map(([label]) => label));
  const click = (x, y) => page.mouse.click(x, y, { delay: 80 });
  const hold = async (x, y) => {
    await page.mouse.move(x, y);
    await page.mouse.down();
    await page.waitForTimeout(1600);
    await page.mouse.up();
  };
  const drag = async (from, to) => {
    await page.mouse.move(...from);
    await page.mouse.down();
    await page.mouse.move(...to, { steps: 20 });
    await page.mouse.up();
    await page.waitForTimeout(400);
  };
  const enter = async () => {
    await until(labels, values => values.includes('Play as guest'), 'guest login');
    await click(640, 397);
    await skipNativePasskey(page);
    const title = await until(labels, values => values.includes('Ready') ||
      values.includes('This pretty little flower is called...'), 'Ready or nickname view');
    if (title.includes('This pretty little flower is called...')) {
      await page.keyboard.type('Talent_Test');
      await click(798, 440);
      await skipNativePasskey(page);
    }
    for (let attempt = 0; attempt < 5; ++attempt) {
      if ((await state()).some(s => s.playing && s.life)) break;
      const ready = (await readNativeUi(page)).find(label => label.text === 'Ready');
      if (ready) {
        await page.mouse.move(ready.x, ready.y);
        await page.evaluate(() => new Promise(resolve =>
          requestAnimationFrame(() => requestAnimationFrame(resolve))));
        await click(ready.x, ready.y);
      }
      await page.waitForTimeout(400);
    }
    await until(state, values => values.some(s => s.playing && s.life), 'Ready spawn');
    await page.waitForTimeout(1500);
  };
  await enter();
  const token = await page.evaluate(() => localStorage.cp6_player_id);
  const equipment = () => sql('SELECT slot,type,rarity FROM equipment WHERE account=? ORDER BY slot', [token]);
  await click(33, 742);
  await until(labels, values => values.includes('Inventory'), 'inventory panel');
  await page.waitForTimeout(500);
  await drag([239, 846], [545, 858]);
  assert.deepEqual(equipment().at(-1), [5, 5, 0]);
  await click(33, 742);
  await page.waitForTimeout(500);
  const talents = () => sql('SELECT id FROM talents WHERE account=? ORDER BY id', [token]).flat();
  const bits = () => page.evaluate(layout => Array.from({ length: layout.talents.count }, (_, id) => id)
    .filter(id => Module.HEAPU8[layout.globals.talents + (id >>> 3)] & (1 << (id & 7))), runtimeLayout);
  const playerBits = async () => {
    const scene = await readCombatScene(page);
    const pointer = scene.entities.find(entity => entity.player)?.player;
    if (!pointer) return null;
    return page.evaluate(({ pointer, layout }) => Array.from({ length: layout.talents.count }, (_, id) => id)
      .filter(id => Module.HEAPU8[pointer + layout.player.talents + (id >>> 3)] & (1 << (id & 7))),
    { pointer, layout: runtimeLayout });
  };
  const expectTalents = async (expected, description) => {
    await until(talents, value => JSON.stringify(value) === JSON.stringify(expected), description);
    await until(bits, value => JSON.stringify(value) === JSON.stringify(expected), description + ' native bitset');
    await until(playerBits, value => JSON.stringify(value) === JSON.stringify(expected), description + ' in-world bitset');
  };
  // Keep unrelated Garden kills from adding XP during the exact Reset check.
  const fixture = await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
  assert.equal(fixture.status, 200);
  await until(() => readCombatScene(page), value => !value.entities.some(entity => entity.mob),
    'empty talent fixture');
  sql('UPDATE profiles SET experience=1000000000000,version=version+1 WHERE account=?', [token]);
  // A normal login initializes authoritative level stats from persisted XP.
  await page.reload();
  await enter();
  assert.equal(await page.evaluate(() => localStorage.cp6_player_id), token);
  assert.deepEqual(equipment().at(-1), [5, 5, 0]);
  await click(33, 804);
  await until(labels, values => values.includes('Talents') && values.includes('322'), 'talent points');
  await page.waitForTimeout(500);
  await expectTalents([], 'initial talents');
  assert.ok((await labels()).includes(' 11.6k'));
  assert.ok((await labels()).includes(' 1.5k'));

  await click(188, 675);
  await page.waitForTimeout(400);
  assert.deepEqual(talents(), [], 'short click must not purchase a talent');
  const reload = [32, 33, 34, 35, 36, 37, 38, 72, 93];
  await hold(188, 675);
  await expectTalents(reload, 'automatic Reload prerequisites');
  await until(labels, values => values.includes('172'), 'Reload TP cost');
  await page.screenshot({ path: path.join(output, 'reload.png') });
  await hold(188, 843);
  await expectTalents([], 'refund removes reverse dependencies');
  await until(labels, values => values.includes('322'), 'refunded TP');

  const health = [12, 13, 14, 15, 16, 69, 70, 71, 99];
  await hold(607, 485);
  await expectTalents(health, 'automatic Health prerequisites');
  await until(labels, values => values.includes(' 123k'), 'original health stat label');
  await page.screenshot({ path: path.join(output, 'health.png') });
  await click(581, 864);
  await expectTalents([], 'free Reset');
  await until(labels, values => values.includes(' 11.6k') && values.includes('322'), 'Reset stats and TP');
  assert.equal(sql('SELECT experience FROM profiles WHERE account=?', [token])[0][0], 1000000000000);

  // Drag the native tree horizontally to reveal the Loadout branch.
  await page.mouse.move(400, 800);
  await page.mouse.down();
  await page.mouse.move(550, 550, {steps:20});
  await page.mouse.up();
  await page.waitForTimeout(500);
  const loadoutPoint = await page.evaluate(layout => {
    const x = Module.HEAPF32[(layout.globals.talentTreeX + layout.talents.treeStride * 11) >>> 2];
    const y = Module.HEAPF32[(layout.globals.talentTreeY + layout.talents.treeStride * 11) >>> 2];
    const delta = x - Module.HEAPF32[layout.globals.talentTreePan >>> 2];
    return [350 + delta * 65 * (1 + y / 4) * 5 / 6,
      423.5 + (delta * 65 * Math.tanh(delta * 0.325) + (5.5 - y) * 65) * 5 / 6];
  }, runtimeLayout);
  await hold(...loadoutPoint);
  await expectTalents([7, 8, 9, 10, 11], 'all Loadout slots');
  await until(labels, values => values.includes('277'), 'Loadout TP cost');
  assert.deepEqual(equipment().at(-1), [10, 5, 0], 'reserve item follows expanded main slots');
  await until(labels, value => value.includes('[0]') && value.includes('[9]'), 'ten original loadout slots');
  await page.screenshot({ path: path.join(output, 'loadout.png') });
  await page.reload();
  await enter();
  assert.equal(await page.evaluate(() => localStorage.cp6_player_id), token);
  await expectTalents([7, 8, 9, 10, 11], 'reload persists Loadout talents');
  assert.deepEqual(equipment().at(-1), [10, 5, 0]);
  await until(labels, value => value.includes('[0]') && value.includes('[9]'), 'ten slots after reload');
  await page.screenshot({ path: path.join(output, 'restored.png') });
  await click(33, 804);
  await until(labels, values => values.includes('Talents'), 'restored talent panel');
  await page.waitForTimeout(500);
  await click(581, 864);
  await expectTalents([], 'Reset after reload');
  assert.deepEqual(equipment().at(-1), [5, 5, 0], 'reserve item follows reset main slots');
  await until(labels, value => value.includes('[5]') && !value.includes('[0]'), 'five slots after Reset');
  const sessions = await state();
  assert.ok(sessions.every(s => s.unsupportedTypes === 0));
  assert.deepEqual(observed.errors, []);
  await page.screenshot({ path: path.join(output, 'reset.png') });
  await writeFile(path.join(output, 'report.json'), JSON.stringify({
    passed: true, reloadPrerequisites: reload, healthPrerequisites: health,
    restoredTalents: [7, 8, 9, 10, 11], finalTalents: talents(),
    reserveRemap: [5, 10, 5], resetExperience: 1000000000000,
    errors: observed.errors,
  }, null, 2) + '\n');
  await Promise.all(['failure.png', 'failure.json', 'probe.png', 'reload-probe.png', 'pan-probe.png']
    .map(file => rm(path.join(output, file), { force: true })));
  console.log('Original browser: held purchase, prerequisites, refund cascade, Health, Reset and persistence passed');
  await observed.context.close();
} catch (error) {
  const page = browser.contexts().flatMap(context => context.pages())[0];
  if (page) {
    await page.screenshot({ path: path.join(output, 'failure.png') });
    await writeFile(path.join(output, 'failure.json'), JSON.stringify(await page.evaluate(() => ({
      labels: window.__worldProbe?.labels,
      events: window.__worldProbe?.events.filter(e => e.event !== 'frame'),
    })), null, 2));
  }
  throw error;
} finally {
  await browser.close();
  await host.close();
  await rm(temporary, { recursive: true, force: true });
}

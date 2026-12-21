import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from './native-ui.mjs';

// Real frozen-client controls; SQLite is used only to seed/read the isolated fixture.
const temporary = await mkdtemp(path.join(os.tmpdir(), 'world-economy-browser-'));
const database = path.join(temporary, 'guests.sqlite');
const output = path.resolve(process.env.WORLD_ECONOMY_OUTPUT || 'reports/local/economy');
await mkdir(output, { recursive: true });
const sql = (query, parameters = []) =>
  JSON.parse(
    execFileSync(
      'python3',
      [
        '-c',
        'import sqlite3,json,sys\n' +
          'with sqlite3.connect(sys.argv[1]) as db:\n' +
          ' rows=db.execute(sys.argv[2],json.loads(sys.argv[3])).fetchall()\n' +
          ' print(json.dumps(rows))',
        database,
        query,
        JSON.stringify(parameters),
      ],
      { encoding: 'utf8' },
    ),
  );
const host = await startWorldHost({
  nativeBinary: path.resolve('build/world/native/world_host_dev'),
  database,
  transport: {},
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
  const state = async () =>
    (await (await fetch(host.url + 'world/test/state')).json()).connections
      .map((c) => c.session)
      .filter((s) => s?.identified && s.currentController);
  const click = (x, y) => page.mouse.click(x, y, { delay: 80 });
  const enter = async () => {
    await until(
      () => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')),
      Boolean,
      'guest login',
    );
    await click(640, 397);
    await skipNativePasskey(page);
    await until(
      () => page.evaluate(() => window.__worldProbe.labels.includes('Ready')),
      Boolean,
      'Ready view',
    );
    // Frozen Ready hit testing races its first canvas resize, including reloads.
    for (let attempt = 0; attempt < 5; ++attempt) {
      await click(709, 464);
      await page.waitForTimeout(400);
      if ((await state()).some((s) => s.playing && s.life)) break;
    }
    await until(state, (sessions) => sessions.some((s) => s.playing && s.life), 'Ready spawn');
    // Ambient drops change the inventory grid and can mask a craft's balance delta.
    const fixture = await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
    assert.ok(fixture.ok);
    await page.waitForTimeout(1500);
  };
  const drag = async (from, to) => {
    await page.mouse.move(...from);
    await page.mouse.down();
    await page.mouse.move(...to, { steps: 15 });
    await page.mouse.up();
    await page.waitForTimeout(400);
  };
  await enter();
  assert.equal(await page.evaluate(() => localStorage.florrio_tutorial), 'complete');
  const token = await page.evaluate(() => localStorage.cp6_player_id);
  const equipment = () =>
    sql('SELECT slot,type,rarity FROM equipment WHERE account=? ORDER BY slot', [token]);
  const count = (rarity) =>
    sql('SELECT count FROM inventory WHERE account=? AND type=5 AND rarity=?', [
      token,
      rarity,
    ])[0]?.[0] ?? 0;
  await click(33, 742);
  await until(
    () => page.evaluate(() => window.__worldProbe.labels.includes('Inventory')),
    Boolean,
    'inventory panel',
  );
  await page.waitForTimeout(400);
  await drag([239, 846], [506, 801]);
  await until(equipment, items => JSON.stringify(items[0]) === JSON.stringify([0, 5, 0]),
    'inventory drag commits the primary Rose');
  assert.equal(count(0), 1);
  await drag([506, 801], [545, 858]);
  assert.deepEqual(equipment().at(-1), [5, 5, 0]);
  await click(640, 450);
  await page.keyboard.press('1');
  await until(equipment, (items) => items[0]?.[1] === 5, 'reserve hotkey swap');
  const readRecharge = async () => {
    const scene = await readCombatScene(page);
    const brightFraction = await page.evaluate(() => {
      const context = document.getElementById('canvas').getContext('2d');
      // Compare the first slot's background with the adjacent ready slot at
      // the edges of the icons, outside their labels and central artwork.
      const width = 3;
      const height = 44;
      const charging = context.getImageData(486, 778, width, height).data;
      const ready = context.getImageData(553, 778, width, height).data;
      let bright = 0;
      for (let i = 1; i < charging.length; i += 4) {
        if (Math.abs(charging[i] - ready[i]) <= 2) ++bright;
      }
      return bright / (width * height);
    });
    return {
      server: scene.recharge.find(item => item.slot === 0)?.progress,
      health: scene.rechargeWidgets.find(item => item.slot === 0)?.health,
      rotation: scene.rechargeWidgets.find(item => item.slot === 0)?.progress,
      brightFraction,
    };
  };
  const early = await until(readRecharge,
    value => value.server > 4096 && value.server < 24576 && value.rotation < 0.35 &&
      value.health > 0.9999 && value.brightFraction < 0.45,
    'recharge starts with the health mask clear');
  await until(readRecharge,
    value => value.server > 32768 && value.server < 63000 && value.rotation > early.rotation + 0.25 &&
      value.health > 0.9999 && value.brightFraction > early.brightFraction + 0.25 && value.brightFraction < 0.95,
    'the original slot visibly rotates without a health mask');
  await until(readRecharge, value => value.server === 65535 && value.brightFraction > 0.98,
    'the original slot returns to the ready color');

  await click(33, 742);
  await drag([506, 801], [245, 730]);
  assert.equal(
    equipment().some(([slot]) => slot === 0),
    false,
  );
  assert.equal(count(0), 1);
  await page.screenshot({ path: path.join(output, 'unequipped.png') });

  // A real profile update exposes enough free Rose for the original craft control.
  sql('UPDATE inventory SET count=30 WHERE account=? AND type=5 AND rarity=0', [token]);
  sql('UPDATE profiles SET version=version+1 WHERE account=?', [token]);
  await page.waitForTimeout(500);
  await click(33, 866);
  await until(
    () => page.evaluate(() => window.__worldProbe.labels.includes('?% success chance')),
    Boolean,
    'craft panel',
  );
  await page.waitForTimeout(400);
  await drag([123, 842], [250, 525]);
  await until(
    () => page.evaluate(() => window.__worldProbe.labels.includes('64% success chance')),
    Boolean,
    'craft materials',
  );
  const chance = await until(async () => (await readNativeUi(page)).find(
    label => label.text === '64% success chance'), Boolean, 'visible Rose craft button');
  await click(chance.x, chance.y - 20);
  const remaining = await until(() => count(0), value => value < 30, 'craft commit');
  const producedRose = count(1);
  const result = [Number(producedRose > 0), producedRose, 30 - remaining];
  assert.equal(count(0), 30 - result[2]);
  assert.equal(count(1), result[1]);
  assert.equal(result[1], result[0] ? 1 : 0);
  assert.ok(result[0] ? result[2] === 5 : result[2] >= 1 && result[2] <= 4);
  await page.waitForTimeout(1500);
  await page.screenshot({ path: path.join(output, 'craft-result.png') });
  await click(565, 474);
  await page.waitForTimeout(300);
  await click(33, 742);
  await page.waitForTimeout(400);
  await drag([269, 846], [545, 858]);
  await until(
    equipment,
    (items) => items.at(-1)?.[0] === 5 && items.at(-1)?.[1] === 5,
    'saved reserve equipment',
  );
  const saved = equipment();
  await page.reload();
  await enter();
  assert.equal(await page.evaluate(() => localStorage.cp6_player_id), token);
  assert.deepEqual(equipment(), saved);
  assert.equal(count(0), 30 - result[2]);
  assert.equal(count(1), result[1]);
  await page.screenshot({ path: path.join(output, 'restored.png') });

  // Air sorts first in the original craft grid. Exercise real selection and
  // modifier keys without changing the frozen client's UI or Wasm memory.
  sql('INSERT INTO inventory(account,type,rarity,count) VALUES(?,48,0,40),(?,48,2,200)', [
    token,
    token,
  ]);
  sql('UPDATE profiles SET version=version+1 WHERE account=?', [token]);
  await page.waitForTimeout(500);
  await click(640, 450);
  await page.keyboard.press('c');
  await page.waitForTimeout(500);
  const airCount = (rarity) =>
    sql('SELECT count FROM inventory WHERE account=? AND type=48 AND rarity=?', [
      token,
      rarity,
    ])[0]?.[0] ?? 0;
  const batches = [];
  let lostCraftRecovered = false;
  const craftAir = async (rarity, selected, action) => {
    const source = airCount(rarity);
    const target = airCount(rarity + 1);
    const loseResult = batches.length === 0;
    if (loseResult) host.transport.set({ serverToClient: { latencyMs: 5000 } });
    await action();
    const remaining = await until(
      () => airCount(rarity),
      value => value < source,
      `Air batch rarity ${rarity}, selected ${selected}`,
    );
    if (loseResult) {
      // The native request committed, but its completion is still queued in
      // the delayed TCP stream. Discard that stream before it reaches Wasm.
      const pending = await page.evaluate(() => ({
        waiting: Module.HEAPU8[5634672], received: Module.HEAPU8[5634668],
      }));
      assert.deepEqual(pending, { waiting: 1, received: 0 });
      const version = sql('SELECT version FROM profiles WHERE account=?', [token])[0][0];
      host.transport.reset('lost-craft-result');
      host.transport.set({ serverToClient: { latencyMs: 0 } });
      await until(() => page.evaluate(() => Module.HEAPU8[5634672]), value => value === 0,
        'original craft control finishes after its result is lost and the socket resumes');
      assert.equal(airCount(rarity), remaining, 'Recovery must not spend materials twice');
      assert.equal(sql('SELECT version FROM profiles WHERE account=?', [token])[0][0], version);
      lostCraftRecovered = true;
    }
    const consumed = source - remaining;
    const produced = airCount(rarity + 1) - target;
    assert.ok(consumed <= selected && selected - consumed < 5);
    assert.ok(produced * 5 <= consumed);
    assert.ok(produced >= 0);
    assert.equal(airCount(rarity), source - consumed);
    assert.equal(airCount(rarity + 1), target + produced);
    assert.deepEqual(equipment(), saved);
    batches.push({ rarity, selected, source, produced, consumed });
    await page.waitForTimeout(1500);
    await page.screenshot({ path: path.join(output, `batch-${batches.length}.png`) });
  };
  const modifiedClick = async (keys, x, y) => {
    for (const key of keys) await page.keyboard.down(key);
    try {
      await click(x, y);
    } finally {
      for (const key of keys.toReversed()) await page.keyboard.up(key);
    }
  };
  const airControls = async (rarity) => {
    // The original craft panel changes height to fit its inventory. Anchor the
    // fixture's first row and button to its currently drawn instruction label.
    const instruction = await until(async () => (await readNativeUi(page)).find(label =>
      label.text === 'Combine 5 of the same petal to craft an upgrade'), Boolean,
    'visible original craft controls');
    return {
      item: [instruction.x - 210 + rarity * 60, instruction.y + 70],
      craft: [instruction.x + 109, instruction.y - 113],
    };
  };
  await craftAir(0, 10, async () => {
    await click(...(await airControls(0)).item);
    await page.waitForTimeout(150);
    await click(...(await airControls(0)).item);
    await page.waitForTimeout(150);
    await page.screenshot({ path: path.join(output, 'batch-selected.png') });
    await click(...(await airControls(0)).craft);
  });
  await craftAir(0, airCount(0), async () => {
    await modifiedClick(['Shift'], ...(await airControls(0)).item);
    await page.waitForTimeout(150);
    await page.screenshot({ path: path.join(output, 'all-selected.png') });
    await click(...(await airControls(0)).craft);
  });
  assert.ok(airCount(0) < 5);
  await craftAir(2, 5, async () => modifiedClick(['Alt'], ...(await airControls(2)).item));
  await craftAir(2, airCount(2), async () =>
    modifiedClick(['Alt', 'Shift'], ...(await airControls(2)).item));
  assert.ok(airCount(2) < 5);
  const persisted = [0, 1, 2, 3].map(airCount);
  await page.reload();
  await enter();
  assert.deepEqual([0, 1, 2, 3].map(airCount), persisted);
  assert.deepEqual(equipment(), saved);
  const sessions = await state();
  assert.ok(sessions.every((s) => s.unsupportedTypes === 0));
  assert.deepEqual(observed.errors, []);
  await page.screenshot({ path: path.join(output, 'batch-restored.png') });
  await writeFile(
    path.join(output, 'report.json'),
    JSON.stringify(
      {
        passed: true,
        tutorial: 'complete',
        craft: result,
        batches,
        lostCraftRecovered,
        equipment: saved,
        errors: observed.errors,
      },
      null,
      2,
    ) + '\n',
  );
  console.log('Original browser: equipment, lost craft recovery, subsequent crafts and refresh passed');
  await observed.context.close();
} catch (error) {
  const page = browser.contexts().flatMap((context) => context.pages())[0];
  if (page) {
    await page.screenshot({ path: path.join(output, 'failure.png') });
    await writeFile(
      path.join(output, 'failure.json'),
      JSON.stringify(
        await page.evaluate(() => ({
          labels: window.__worldProbe?.labels,
          events: window.__worldProbe?.events.filter((e) => e.event !== 'frame'),
        })),
        null,
        2,
      ),
    );
  }
  throw error;
} finally {
  await browser.close();
  await host.close();
  await rm(temporary, { recursive: true, force: true });
}

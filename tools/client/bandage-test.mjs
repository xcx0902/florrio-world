import assert from 'node:assert/strict';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { readNativeUi } from './native-ui.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

// Only the isolated account fixture is seeded. All equipment actions use native UI.
const output = path.resolve(process.env.WORLD_BANDAGE_OUTPUT || 'reports/local/bandage');
const temporary = await mkdtemp(path.join(tmpdir(), 'world-bandage-'));
const database = path.join(temporary, 'guests.sqlite');
await mkdir(output, { recursive: true });
let host, browser, observed;
const samples = [];
const sql = query => {
  const db = new DatabaseSync(database);
  try {
    db.exec('PRAGMA busy_timeout=2500');
    return db.prepare(query).all();
  } finally {
    db.close();
  }
};
const until = async (read, predicate, description, timeout = 12000) => {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  const compact = value?.entities ? {
    flowers: value.entities.filter(entity => entity.player),
    recharge: value.recharge,
  } : value;
  throw new Error(`${description}: ${JSON.stringify(compact)}`);
};
try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database,
  });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const player = async () => (await scene()).entities.find(entity => entity.player);
  const state = async () => (await (await fetch(host.url + 'world/test/state')).json())
    .connections.map(connection => connection.session).find(session => session?.currentController);
  const clickLabel = async text => {
    const label = await until(async () => (await readNativeUi(page)).find(item => item.text === text),
      Boolean, `native ${text}`);
    await page.mouse.move(label.x, label.y);
    await page.waitForTimeout(100);
    await page.mouse.click(label.x, label.y, { delay: 60 });
  };
  const enter = async () => {
    await clickLabel('Play as guest');
    await clickLabel('Ready');
    await until(player, Boolean, 'native flower');
    await page.mouse.move(640, 450);
  };
  const drag = async (from, to) => {
    await page.mouse.move(...from);
    await page.waitForTimeout(100);
    await page.mouse.down();
    await page.waitForTimeout(100);
    await page.mouse.move(...to, { steps: 12 });
    await page.waitForTimeout(100);
    await page.mouse.up();
    await page.waitForTimeout(350);
  };
  const inventory = async open => {
    await page.waitForTimeout(550);
    const shown = (await readNativeUi(page, 100)).some(label => label.text === 'Inventory');
    if (shown !== open) {
      const target = open ? [33, 742] : [390, 702];
      await page.mouse.move(...target);
      await page.waitForTimeout(100);
      await page.mouse.click(...target, { delay: 80 });
    }
    await until(async () => (await readNativeUi(page, 100))
      .some(label => label.text === 'Inventory'), value => value === open, 'native Inventory state');
    await page.waitForTimeout(400);
  };
  await enter();
  {
    const db = new DatabaseSync(database);
    try {
      db.exec(`PRAGMA busy_timeout=2500;
        BEGIN;
        INSERT INTO inventory(account,type,rarity,count)
          SELECT account,103,8,1 FROM profiles;
        UPDATE inventory SET count=2 WHERE type=5 AND rarity=0;
        UPDATE equipment SET type=103,rarity=8 WHERE slot=0;
        INSERT INTO equipment(account,slot,type,rarity)
          SELECT account,5,5,0 FROM profiles;
        UPDATE profiles SET version=version+1;
        COMMIT;`);
    } finally {
      db.close();
    }
  }
  await page.reload();
  await enter();
  await until(player, value => value?.equipment[0].type === 103, 'saved Bandage');
  await inventory(true);
  await drag([573, 801], [245, 730]);
  await until(async () => sql('SELECT slot FROM equipment WHERE slot=1'),
    rows => rows.length === 0, 'unlocked petal removal control');
  await inventory(true);
  await drag([209, 846], [573, 801]);
  await until(async () => sql('SELECT type FROM equipment WHERE slot=1'),
    rows => rows[0]?.type === 1, 'unlocked petal replacement control');
  await inventory(false);
  await page.mouse.move(640, 450);
  const post = async name => {
    const result = await fetch(host.url + 'world/test/fixture?name=' + name, { method: 'POST' });
    assert.equal(result.status, 200);
  };
  await post('bandage-undead');
  await until(scene, value => value.recharge.some(slot => slot.slot === 0 && slot.flags === 1) &&
    value.entities.some(entity => entity.player && (entity.effectFlags & 20) === 20), 'native lock');
  const expected = sql('SELECT slot,type,rarity FROM equipment ORDER BY slot');
  const snapshot = async (name, slotFlags = 1) => {
    const value = await scene();
    assert.deepEqual(sql('SELECT slot,type,rarity FROM equipment ORDER BY slot'), expected);
    const flower = value.entities.find(entity => entity.player);
    assert.equal(flower.equipment[0].type, 103);
    assert.equal(flower.equipment[5].type, 5);
    assert.equal(value.recharge.find(slot => slot.slot === 0)?.flags, slotFlags);
    assert.equal(Object.keys(value.labels).some(text => text.startsWith('Action rejected:')), false,
      'the native client must block the gesture before the server rejects it');
    samples.push({ name, equipment: flower.equipment, slot: value.recharge.find(slot => slot.slot === 0) });
    await page.screenshot({ path: path.join(output, name + '.png') });
  };
  await page.keyboard.press('1');
  await page.waitForTimeout(350);
  await snapshot('hotkey-locked');
  await inventory(true);
  await drag([506, 801], [245, 730]);
  await snapshot('remove-locked');
  await inventory(true);
  await drag([269, 846], [506, 801]);
  await snapshot('replace-locked');
  await inventory(false);
  await page.mouse.move(640, 450);
  await post('disabled-petals');
  const burrowed = await until(scene, value => value.recharge.some(slot => slot.slot === 0 &&
    slot.flags === 1 && slot.progress === 65535) &&
    value.recharge.some(slot => slot.slot === 1 && slot.progress === 0) &&
    value.entities.some(entity => entity.player && (entity.effectFlags & 28) === 28),
  'burrowing preserves decorative Bandage while suppressing ordinary petals');
  assert.equal(burrowed.entities.find(entity => entity.player).effectFlags & 20, 20);
  await snapshot('burrow-locked');
  await until(player, value => value && !(value.effectFlags & 8), 'Shovel emergence');
  await post('disabled-bandage');
  const disabled = await until(scene, value => value.recharge.some(slot => slot.slot === 0 &&
    slot.flags === 3 && slot.progress === 0), 'disabled but locked Bandage');
  const flower = disabled.entities.find(entity => entity.player);
  const flags = await page.evaluate(({ pointer, layout }) =>
    Module.HEAPU32[(pointer + layout.player.flags) >>> 2],
  { pointer: flower.player, layout: runtimeLayout });
  assert.ok(flags & 32768, 'native face retains Bandage decoration while disabled');
  assert.equal(flower.effectFlags & 20, 20);
  await snapshot('disabled-locked', 3);
  await until(player, value => value?.health === 0, 'Bandage expiration', 30000);
  await page.screenshot({ path: path.join(output, 'expired.png') });
  for (let attempt = 0; attempt < 5 && (await state())?.playing; ++attempt) {
    await page.waitForTimeout(500);
    await clickLabel('Continue');
  }
  await until(state, value => value && !value.playing, 'Continue leaves the run');
  await clickLabel('Ready');
  await until(player, value => value?.health > 0, 'next run');
  assert.deepEqual(observed.errors, []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', samples }, null, 2));
  for (const name of ['failure.json', 'failure.png']) {
    await rm(path.join(output, name), { force: true });
  }
  console.log(JSON.stringify({ result: 'pass', output, states: samples.length }));
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  const diagnostic = host ? await (await fetch(host.url + 'world/test/state')).json() : null;
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({
    error: String(error), samples, diagnostic, hostLog: host?.nativeLog,
    labels: observed ? await readNativeUi(observed.page) : [],
  }, null, 2));
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

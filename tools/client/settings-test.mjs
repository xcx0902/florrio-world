import assert from 'node:assert/strict';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { readWorld } from './world-observation.mjs';
import { startWorldHost } from './serve.mjs';

const output = path.resolve(process.env.WORLD_SETTINGS_OUTPUT || 'reports/local/settings');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-settings-browser-'));
const database = path.join(temporary, 'guests.sqlite');
let host, browser, observed, other;

const until = async (read, predicate, description, timeout = 18000) => {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 60));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)?.slice(0, 2000)}`);
};

const readFields = account => {
  const db = new DatabaseSync(database, { readOnly: true });
  try {
    db.exec('PRAGMA busy_timeout=2500');
    return db.prepare(
      'SELECT tag,hex(value) AS value FROM player_setting_fields WHERE account=? ORDER BY tag',
    ).all(account);
  } finally {
    db.close();
  }
};

const clickPoint = async (page, x, y) => {
  await page.mouse.move(x, y);
  await page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await page.mouse.click(x, y, { delay: 70 });
};

const clickLabel = async (page, text) => {
  const labels = await until(
    () => readNativeUi(page),
    values => values.find(value => value.text === text),
    `native ${text} control`,
  );
  const label = labels.find(value => value.text === text);
  await clickPoint(page, label.x, label.y);
};

const clickCheckbox = async (page, text) => {
  const labels = await until(
    () => readNativeUi(page),
    values => values.some(value => value.text === text && value.alpha > .999),
    `native ${text} checkbox`,
  );
  await clickPoint(page, 54, labels.find(value => value.text === text).y);
};

const enterWorld = async page => {
  for (let attempt = 0; attempt < 5; ++attempt) {
    await clickLabel(page, 'Ready');
    try {
      return await until(() => readWorld(page),
        world => world.followedHandle && world.viewFlags === 0,
        'original Ready transition', 1200);
    } catch (error) {
      const world = await readWorld(page);
      if (world.viewFlags !== 4 || world.followedHandle) throw error;
    }
  }
  throw new Error('Original Ready button did not enter the world');
};

try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database,
  });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const readyPage = () => until(
    () => readNativeUi(page),
    labels => labels.some(label => label.text === 'Ready'),
    'original Ready page',
  );

  await clickLabel(page, 'Play as guest');
  await readyPage();
  const account = await page.evaluate(() => localStorage.getItem('cp6_player_id'));
  assert.match(account, /^[a-f0-9]{64}$/);

  await clickPoint(page, 27, 27);
  await until(
    () => readNativeUi(page, 500),
    values => values.some(value => value.text === 'Hide other petals'),
    'original Game settings');

  await clickCheckbox(page, 'Hide other petals');
  await until(() => readFields(account), rows => rows.some(row => row.tag === 11 && row.value === '01'),
    'Hide other petals enabled persistence');
  const enabled = await page.evaluate(() => ({
    hide: Module.HEAPU8[6245052],
    equipDrops: Module.HEAPU8[6245024],
  }));
  assert.equal(enabled.hide, 1, 'Native Hide other petals memory flag enabled');

  await clickCheckbox(page, 'Hide other petals');
  await until(() => readFields(account), rows => rows.some(row => row.tag === 11 && row.value === '00'),
    'Hide other petals disabled persistence');
  const disabled = await page.evaluate(() => Module.HEAPU8[6245052]);
  assert.equal(disabled, 0, 'Native Hide other petals memory flag disabled');

  const equipDrops = enabled.equipDrops ? 0 : 1;
  await clickCheckbox(page, 'Equip drops');
  await until(() => readFields(account),
    rows => rows.some(row => row.tag === 3 && row.value === (equipDrops ? '01' : '00')),
    'Equip drops persistence');
  assert.equal(await page.evaluate(() => Module.HEAPU8[6245024]), equipDrops,
    'Native Equip drops memory flag changed');

  await clickCheckbox(page, 'Hide other petals');
  await until(() => readFields(account), rows => rows.some(row => row.tag === 11 && row.value === '01'),
    'Hide other petals enabled before refresh');

  await clickLabel(page, 'Graphics');
  await clickCheckbox(page, 'Live icons');
  await until(() => readFields(account), rows => rows.some(row => row.tag === 19 && row.value === '01'),
    'Live icons enabled before refresh');

  await page.reload();
  await clickLabel(page, 'Play as guest');
  await readyPage();
  const restored = await page.evaluate(() => ({
    hide: Module.HEAPU8[6245052],
    equipDrops: Module.HEAPU8[6245024],
    liveIcons: Module.HEAPU8[6245068],
  }));
  assert.deepEqual(restored, { hide: 1, equipDrops, liveIcons: 1 },
    'Native settings survive a full browser refresh');

  await enterWorld(page);
  const state = () => fetch(host.url + 'world/test/state').then(response => response.json());
  const current = await until(state,
    value => value.connections.some(connection => connection.session?.playing),
    'first player entered the world');
  const group = current.connections.find(connection => connection.session?.playing).session.group;
  const fixture = await fetch(host.url + `world/test/fixture?name=empty&group=${group}`,
    { method: 'POST' });
  assert.equal(fixture.status, 200, 'empty multiplayer fixture');
  await page.mouse.move(640, 450);

  other = await observedPage(browser, host.url);
  await clickLabel(other.page, 'Play as guest');
  await until(() => readWorld(other.page),
    value => value.mapInitialized && value.viewFlags === 4,
    'second player Ready background');
  await other.page.waitForTimeout(500);
  await enterWorld(other.page);
  await other.page.mouse.move(640, 450);
  await until(state, value => new Set(value.connections
    .filter(connection => connection.session?.playing)
    .map(connection => connection.session.group)).size === 2,
  'both players entered the world');
  const arranged = await fetch(host.url + `world/test/fixture?name=empty&group=${group}`,
    { method: 'POST' });
  assert.equal(arranged.status, 200);
  const petals = async playerPage => {
    const world = await readWorld(playerPage);
    const scene = await readCombatScene(playerPage);
    const visible = scene.entities.filter(entity => entity.petal?.renderer);
    return {
      own: visible.filter(entity => entity.petal.owner === world.followedHandle).length,
      other: visible.filter(entity => entity.petal.owner !== world.followedHandle).length,
      flowers: scene.entities.filter(entity => entity.player).length,
    };
  };
  const hidden = await until(() => petals(page),
    value => value.own === 5 && value.other === 0 && value.flowers === 2,
    'saved Hide setting preserves only own petals');
  const unaffected = await until(() => petals(other.page),
    value => value.own === 5 && value.other === 5 && value.flowers === 2,
    'other viewer retains both players petals');

  const followed = (await readWorld(page)).followedHandle;
  await until(() => readCombatScene(page), scene => {
    const flower = scene.entities.find(entity => entity.handle === followed);
    const linked = scene.recharge.map(slot => slot.petals[0]);
    return new Set(linked).size === 5 && scene.recharge.every(slot =>
      scene.entities.some(entity => entity.handle === slot.petals[0] &&
        entity.petal?.owner === followed && entity.petal.renderer &&
        entity.petal.type === flower?.equipment[slot.slot].type));
  }, 'Live icons resolves each slot to its own native petal renderer');

  await clickPoint(page, 27, 27);
  await clickCheckbox(page, 'Hide other petals');
  const shown = await until(() => petals(page),
    value => value.own === 5 && value.other === 5,
    'disabling Hide restores other petals live');
  await clickCheckbox(page, 'Hide other petals');
  const hiddenAgain = await until(() => petals(page),
    value => value.own === 5 && value.other === 0,
    'enabling Hide removes other petals live');
  await page.screenshot({ path: path.join(output, 'hidden.png') });

  assert.deepEqual(observed.errors, []);
  assert.deepEqual(other.errors, []);
  const report = {
    passed: true,
    account,
    fields: readFields(account),
    enabled,
    disabled,
    restored,
    hidden,
    unaffected,
    shown,
    hiddenAgain,
    errors: observed.errors,
  };
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  console.log('Original Settings UI: Live icons, Hide other petals and Equip drops passed');
} catch (error) {
  if (observed?.page) {
    await observed.page.screenshot({ path: path.join(output, 'failure.png') });
    await writeFile(path.join(output, 'failure.json'), JSON.stringify({
      labels: await readNativeUi(observed.page),
      errors: observed.errors,
      native: await fetch(host.url + 'world/test/state').then(response => response.json()),
      world: await readWorld(observed.page),
      scene: await readCombatScene(observed.page),
      other: other ? {
        labels: await readNativeUi(other.page),
        world: await readWorld(other.page),
      } : null,
    }, null, 2) + '\n');
  }
  throw error;
} finally {
  await observed?.context.close();
  await other?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

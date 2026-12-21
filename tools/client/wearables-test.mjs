import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { readNativeUi } from './native-ui.mjs';

const temporary = await mkdtemp(path.join(tmpdir(), 'world-wearables-'));
const database = path.join(temporary, 'guests.sqlite');
const output = path.resolve(process.env.WORLD_WEARABLES_OUTPUT || 'reports/local/wearables');
await mkdir(output, { recursive: true });
let host, browser, observed;
const samples = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 20000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
try {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'), database });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const enter = async () => {
    await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')), Boolean, 'guest login');
    await page.mouse.click(640, 397);
    await until(scene, s => Boolean(s.labels.Ready), 'Ready');
    for (let attempt = 0; attempt < 6; ++attempt) {
      await page.mouse.click(709, 464);
      if ((await scene()).entities.some(entity => entity.player)) break;
      await page.waitForTimeout(300);
    }
    await until(scene, s => s.entities.some(entity => entity.player), 'flower');
    await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
    await page.mouse.move(640, 450);
    await page.waitForTimeout(400);
  };
  await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')), Boolean, 'guest login');
  await page.mouse.click(640, 397);
  await until(scene, s => Boolean(s.labels.Ready), 'Ready before seeding equipment');
  const identity = await page.evaluate(() => localStorage.cp6_player_id);
  const seed = equipment => execFileSync('python3', ['-c',
    'import sqlite3,sys\n' +
    'import json\n' +
    'equipment=json.loads(sys.argv[3])\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' db.execute("DELETE FROM equipment WHERE account=?",(sys.argv[2],))\n' +
    ' db.executemany("INSERT INTO equipment(account,slot,type,rarity) VALUES(?,?,?,?)",[(sys.argv[2],i,t,r) for i,(t,r) in enumerate(equipment)])\n' +
    ' db.executemany("INSERT INTO inventory(account,type,rarity,count) VALUES(?,?,?,1) ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,1)",[(sys.argv[2],t,r) for t,r in equipment])\n' +
    ' db.execute("UPDATE profiles SET version=version+1 WHERE account=?",(sys.argv[2],))',
    database, identity, JSON.stringify(equipment)]);
  seed([[17, 2], [37, 0], [43, 4], [72, 0], [1, 0]]);
  await page.reload();
  await enter();
  const expected = 4 | 8 | 16 | 256;
  const read = async () => {
    const state = await scene();
    const players = state.entities.filter(entity => entity.player);
    const appearance = await page.evaluate(({ pointers, flags }) =>
      pointers.map(pointer => Module.HEAPU32[(pointer + flags) >>> 2]),
    { pointers: players.map(entity => entity.player), flags: runtimeLayout.player.flags });
    return { appearance, petals: state.entities.filter(entity => entity.petal).map(entity => entity.petal.type) };
  };
  samples.push(await until(read, s => s.appearance.includes(expected) && s.petals.length === 1 && s.petals[0] === 1, 'native decorations with one orbiting Basic'));
  await page.waitForTimeout(600);
  await page.screenshot({ path: path.join(output, 'equipped.png') });
  await page.mouse.move(690, 450, { steps: 4 });
  await page.mouse.down();
  samples.push(await until(read, s => s.appearance.includes(expected | 1), 'decorations survive attack'));
  await page.mouse.up();
  await page.mouse.down({ button: 'right' });
  samples.push(await until(read, s => s.appearance.includes(expected | 2), 'decorations survive defend'));
  await page.mouse.up({ button: 'right' });
  await until(read, s => s.appearance.includes(expected), 'decorations survive release');
  await page.mouse.click(27, 27);
  await page.waitForTimeout(500);
  const settingsTabs = await until(() => readNativeUi(page),
    labels => labels.some(label => label.text === 'Controls'), 'native Settings tabs');
  const controlsTab = settingsTabs.find(label => label.text === 'Controls');
  await page.mouse.click(controlsTab.x, controlsTab.y, { delay: 60 });
  await page.waitForTimeout(300);
  const settings = await until(() => readNativeUi(page),
    labels => labels.some(label => label.text === 'Keyboard movement'), 'native movement settings');
  const keyboardSetting = settings.find(label => label.text === 'Keyboard movement');
  await page.mouse.click(54, keyboardSetting.y, { delay: 60 });
  await page.waitForTimeout(200);
  await page.screenshot({ path: path.join(output, 'keyboard-settings.png') });
  await page.mouse.click(27, 27);
  const flowerPosition = async () => {
    const state = await (await fetch(host.url + 'world/test/state')).json();
    const flower = state.world.entities.find(entity => entity.kind === 'player' && entity.health > 0);
    assert.ok(flower, 'authoritative flower exists');
    const session = state.connections.find(connection => connection.session?.playing)?.session;
    return { x: flower.x, y: flower.y, angle: session?.aimAngle,
      distance: session?.aimDistance, tick: session?.tick, inputs: session?.inputRequests };
  };
  await page.mouse.move(640, 450);
  const keyboard = [await flowerPosition()];
  await page.keyboard.down('d');
  await until(flowerPosition, value => value.distance === 1000, 'native held keyboard input');
  for (let interval = 0; interval < 3; ++interval) {
    await page.waitForTimeout(350);
    keyboard.push(await flowerPosition());
  }
  await page.keyboard.up('d');
  samples.push({ keyboard });
  for (let interval = 1; interval < keyboard.length; ++interval) {
    assert.ok(keyboard[interval].x > keyboard[interval - 1].x + 30,
      'a held native keyboard direction continues across multiple server ticks');
  }
  await page.waitForTimeout(250);
  const released = await flowerPosition();
  await page.waitForTimeout(350);
  const stopped = await flowerPosition();
  assert.ok(Math.hypot(stopped.x - released.x, stopped.y - released.y) < 1,
    'native key release stops movement');
  samples.push({ keyboard, released, stopped });
  // Original inventory drag unequips Antennae without a reconnect/full rebuild.
  await page.mouse.click(33, 742);
  await page.waitForTimeout(400);
  await page.mouse.move(506, 801);
  await page.mouse.down();
  await page.mouse.move(545, 858, { steps: 15 });
  await page.mouse.up();
  samples.push(await until(read, s => s.appearance.includes(expected & ~4), 'unequip clears the native attachment'));
  await page.screenshot({ path: path.join(output, 'unequipped.png') });
  await fetch(host.url + 'world/test/kill', { method: 'POST' });
  samples.push(await until(read,
    s => s.appearance.includes(expected & ~4) && s.petals.length === 0,
    'death retains native decorations after removing orbiting petals'));
  await until(scene, s => Boolean(s.labels.Continue), 'native Continue after death');
  await page.screenshot({ path: path.join(output, 'dead-decorations.png') });
  seed([[87, 0], [53, 0], [76, 0]]);
  await page.reload();
  await enter();
  samples.push(await until(read,
    s => s.appearance.includes(1024 | 128) && s.petals.length === 1 && s.petals[0] === 76,
    'native Magic Eye eyes, orange Relic body and Card sprite'));
  await page.screenshot({ path: path.join(output, 'magic-eye-relic-card.png') });
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(await page.evaluate(() => window.__worldProbe.events.filter(e => ['error', 'rejection'].includes(e.event))), []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', samples }, null, 2));
  await Promise.all(['failure.png', 'failure.json'].map(name => rm(path.join(output, name), { force: true })));
  console.log(JSON.stringify({ result: 'pass', output }));
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  const state = host ? await (await fetch(host.url + 'world/test/state')).json() : null;
  const diagnostic = state && { connections: state.connections, transport: state.transport };
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({ error: String(error), samples, diagnostic }, null, 2));
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

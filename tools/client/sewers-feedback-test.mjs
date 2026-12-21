import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';

// Only fixture world state and the disposable account database are arranged.
// Original-client controls, WebSocket decoding and rendering remain unchanged.
const temporary = await mkdtemp(path.join(tmpdir(), 'world-sewers-feedback-'));
const database = path.join(temporary, 'guests.sqlite');
const output = path.resolve('reports/local/sewers-feedback');
await mkdir(output, { recursive: true });
let host, browser, observed;
const samples = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 15000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 35));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};

try {
  host = await startWorldHost({ nativeBinary: process.env.WORLD_TEST_NATIVE_BINARY ||
    path.resolve('build/world/native/world_host_dev'), database });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const post = async route => {
    const response = await fetch(host.url + 'world/test/' + route, { method: 'POST' });
    assert.equal(response.status, 200, `${route}: ${host.nativeLog}`);
    const result = await response.json();
    assert.ok(!result.error, JSON.stringify(result));
    return result;
  };
  const native = async () => (await (await fetch(host.url + 'world/test/state')).json());
  const login = async () => {
    await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')),
      Boolean, 'guest button');
    await page.mouse.click(640, 397);
    await until(scene, value => Boolean(value.labels.Ready), 'Ready menu');
  };
  await login();
  const identity = await page.evaluate(() => localStorage.cp6_player_id);
  execFileSync('python3', ['-c',
    'import sqlite3,sys\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' db.execute("DELETE FROM equipment WHERE account=?",(sys.argv[2],))\n' +
    ' db.execute("INSERT INTO equipment(account,slot,type,rarity) VALUES(?,0,69,0)",(sys.argv[2],))\n' +
    ' db.execute("UPDATE profiles SET version=version+1 WHERE account=?",(sys.argv[2],))\n',
    database, identity]);
  await page.reload();
  await login();
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if ((await scene()).entities.some(entity => entity.player)) break;
    await page.waitForTimeout(250);
  }
  await until(scene, value => value.entities.some(entity => entity.player), 'native flower');
  await page.mouse.move(640, 450);
  await post('clock?mode=manual');
  await post('fixture?name=recorded-sewers-battery');
  await post('clock?mode=step&steps=120');
  const initial = await until(scene, value => value.entities.some(entity => entity.mob?.type === 42) &&
    value.entities.some(entity => entity.petal?.type === 69) &&
    value.rechargeWidgets.some(slot => slot.slot === 0 && slot.health === 1), 'Battery and Fly baseline');
  assert.equal(initial.entities.find(entity => entity.mob?.type === 42).radius, 14);
  await page.evaluate(() => {
    window.__sewersTexts = [];
    const original = CanvasRenderingContext2D.prototype.fillText;
    CanvasRenderingContext2D.prototype.fillText = function(text, ...args) {
      window.__sewersTexts.push({ text: String(text), color: this.fillStyle, at: performance.now() });
      if (window.__sewersTexts.length > 2000) window.__sewersTexts.shift();
      return original.call(this, text, ...args);
    };
  });
  const chargeHealth = [255];
  let previous = 255, blueObserved = false;
  samples.push({ stage: 'initial', scene: initial });
  for (let step = 0; step < 120 && previous !== 0; ++step) {
    const state = await native();
    const player = state.world.entities.find(entity => entity.kind === 'player' && entity.health > 0);
    const fly = state.world.entities.find(entity => entity.kind === 'mob' && entity.type === 42);
    assert.ok(player && fly);
    const dx = fly.x - player.x, dy = fly.y - player.y;
    const length = Math.hypot(dx, dy) || 1;
    await page.mouse.move(640 + dx / length * 350, 450 + dy / length * 350);
    await page.waitForTimeout(25);
    await post('clock?mode=step&steps=1');
    await page.waitForTimeout(25);
    const value = await scene();
    const health = value.recharge.find(slot => slot.slot === 0)?.health;
    const texts = await page.evaluate(() => window.__sewersTexts);
    blueObserved ||= texts.some(row => row.color === '#36ffe7' ||
      /^rgba?\(54,\s*255,\s*231(?:,\s*1)?\)$/.test(row.color));
    if (health !== undefined && health !== previous) {
      chargeHealth.push(health);
      previous = health;
      samples.push({ stage: `health-${health}`, scene: value, native: await native(), texts });
      await page.screenshot({ path: path.join(output, `battery-${health}.png`) });
    }
  }
  await page.mouse.move(640, 450);
  assert.deepEqual(chargeHealth, [255, 170, 85, 0], 'original slot health shows individual charges');
  const drained = await scene();
  assert.ok(drained.recharge.find(slot => slot.slot === 0).progress < 65535,
    'empty Battery enters native recharge');
  assert.ok(!drained.entities.some(entity => entity.petal?.type === 69 && entity.health > 0));
  assert.ok(samples.slice(1).some(sample => sample.scene.lightningEffects.length),
    'native lightning effects were created');
  assert.ok(blueObserved, 'original numeric renderer uses lightning blue RGB(54,255,231)');
  await post('clock?mode=step&steps=100');
  const restored = await until(scene, value => value.recharge.some(slot => slot.slot === 0 &&
    slot.health === 255 && slot.progress === 65535), 'Battery recharge completion');
  samples.push({ stage: 'restored', scene: restored });
  assert.deepEqual(observed.errors, []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({
    passed: true, chargeHealth, blueObserved, samples, errors: observed.errors,
  }, null, 2) + '\n');
  await Promise.all(['failure.png', 'failure.json'].map(name => rm(path.join(output, name), { force: true })));
  console.log(JSON.stringify({ passed: true, chargeHealth, blueObserved, output }));
} catch (error) {
  if (observed) {
    await observed.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
    await writeFile(path.join(output, 'failure.json'), JSON.stringify({
      error: String(error), nativeLog: host?.nativeLog, samples, scene: await readCombatScene(observed.page),
      texts: await observed.page.evaluate(() => window.__sewersTexts ?? []),
    }, null, 2));
  }
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

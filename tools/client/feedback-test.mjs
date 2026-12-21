import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

// Exercise the immutable client through its ordinary UI and server socket.
// Heap observations below never write memory or invoke private handlers.
const output = path.resolve(process.env.WORLD_FEEDBACK_OUTPUT || 'reports/local/feedback');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-feedback-'));
const host = await startWorldHost({
  nativeBinary: path.resolve('build/world/native/world_host_dev'),
  database: path.join(temporary, 'guests.sqlite'),
});
const browser = await launchBrowser();
let observed;
const samples = [];
const until = async (read, predicate, description, timeout = 12000) => {
  const end = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 35));
  } while (Date.now() < end);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const post = async route => {
  const response = await fetch(host.url + `world/test/${route}`, { method: 'POST' });
  assert.equal(response.status, 200, route);
  return response.json();
};
const native = async () => (await fetch(host.url + 'world/test/state')).json();
const scene = async () => readCombatScene(observed.page);
try {
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  await page.mouse.click(640, 397);
  await until(scene, s => Boolean(s.labels.Ready), 'original Ready');
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if ((await scene()).entities.some(e => e.player)) break;
    await page.waitForTimeout(250);
  }
  await until(scene, s => s.entities.some(e => e.player), 'original player');
  await page.mouse.move(640, 450);
  await page.waitForTimeout(1200);
  await post('clock?mode=manual');
  await post('fixture?name=orbit');
  await post('clock?mode=step&steps=4');
  const initial = await until(scene, s => s.entities.some(e => e.mob && e.healthFlags === 2), 'mob health presentation');
  const player = initial.entities.find(e => e.player);
  assert.deepEqual(player.equipment.slice(0, 5), Array.from({ length: 5 }, () => ({ type: 1, rarity: 0 })));
  assert.ok(player.equipment.slice(5).every(p => p.type === 0));
  assert.equal(initial.inventory[10], 5);
  assert.equal(initial.inventory[50], 1);
  assert.equal(initial.inventory.reduce((a, b) => a + b, 0), 6);
  await until(scene, s => Object.keys(s.labels).some(t => /Rock/.test(t)) && Object.keys(s.labels).some(t => /Common/.test(t)), 'native mob name and rarity labels');
  await page.screenshot({ path: path.join(output, 'equipment-and-mob.png') });
  samples.push({ stage: 'initial', scene: initial });

  // Native callbacks sample transient state during actual drawing; no server
  // or client state is modified by this observer.
  await page.evaluate(layout => {
    window.__feedbackStates = [];
    window.__feedbackTimer = setInterval(() => {
      const u32 = p => Module.HEAPU32[p >>> 2];
      for (let group = 0; group < layout.entity.chunkCount; ++group) {
        const chunk = u32(layout.globals.world + layout.world.entityChunks + group * 4);
        if (!chunk) continue;
        for (let index = 0; index < layout.entity.chunkSize; ++index) {
          const e = chunk + index * layout.entity.bytes, handle = u32(e + layout.entity.handle);
          if (handle <= layout.entity.indexMask ||
              (handle & layout.entity.indexMask) !== group * layout.entity.chunkSize + index) continue;
          const style = u32(e + layout.entity.style), drop = u32(e + layout.entity.drop);
          if ((style && (Module.HEAPU8[style + layout.style.flags] & 1)) ||
              (drop && Module.HEAPU8[drop + layout.drop.collected])) {
            window.__feedbackStates.push({
              handle, flags: style ? Module.HEAPU8[style + layout.style.flags] : 0,
              collected: drop ? Module.HEAPU8[drop + layout.drop.collected] : 0,
              target: drop ? u32(drop + layout.drop.count) : 0,
            });
            if (window.__feedbackStates.length > 500)
              window.__feedbackStates.splice(0, window.__feedbackStates.length - 500);
          }
        }
      }
    }, 16);
  }, runtimeLayout);
  await post('fixture?name=target');
  await post('clock?mode=step&steps=4');
  await page.mouse.down();
  await post('clock?mode=realtime');
  await until(native, s => s.world.events.some(e => e.type === 'health-change' && e.value < 0), 'actual combat damage');
  await until(native, s => s.world.events.some(e => e.type === 'death' && e.cause === 'petal-contact'),
    'actual monster death');
  await page.mouse.up();
  await post('clock?mode=manual');
  samples.push({ stage: 'combat', scene: await scene(), native: await native() });
  await page.screenshot({ path: path.join(output, 'combat.png') });
  const fading = await page.evaluate(() => window.__feedbackStates);
  assert.ok(fading.some(e => e.flags & 1), 'Native entity disappearance animation was never projected');

  await post('fixture?name=drop');
  await post('clock?mode=step&steps=4');
  await until(scene, s => s.entities.some(e => e.drop && !e.drop.collected), 'new drop');
  await post('clock?mode=realtime');
  for (let attempt = 0; attempt < 6 && (await native()).world.committedPickups === 0; ++attempt) {
    await page.mouse.move(1120, 450, { steps: 4 });
    await page.waitForTimeout(650);
    await page.mouse.move(640, 450, { steps: 4 });
    await page.waitForTimeout(250);
  }
  await until(native, s => s.world.events.some(e => e.type === 'pickup'), 'durable pickup');
  await until(async () => page.evaluate(() => window.__feedbackStates), states => states.some(e => e.collected && e.target), 'native pickup target and animation');
  await page.waitForTimeout(600);
  samples.push({ stage: 'pickup', scene: await scene(), native: await native() });
  await page.screenshot({ path: path.join(output, 'pickup.png') });
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(await page.evaluate(() => window.__worldProbe.events.filter(e => ['error', 'rejection'].includes(e.event))), []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ samples, feedback: await page.evaluate(() => window.__feedbackStates), errors: observed.errors }, null, 2));
  console.log(JSON.stringify({ result: 'pass', output }));
} catch (error) {
  if (observed) {
    await observed.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
    await writeFile(path.join(output, 'failure.json'), JSON.stringify({ error: String(error), samples, scene: await scene(), native: await native(), errors: observed.errors }, null, 2));
  }
  throw error;
} finally {
  await observed?.context.close();
  await browser.close();
  await host.close();
  await rm(temporary, { recursive: true, force: true });
}

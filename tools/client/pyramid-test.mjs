import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readWorld, waitWorld } from './world-observation.mjs';
import { waitMapScene } from './map-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

const root = path.resolve(import.meta.dirname, '../..');
const output = path.join(root, 'reports/local/pyramid');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-pyramid-'));
const host = await startWorldHost({
  nativeBinary: path.join(root, 'build/world/native/world_host_dev'),
  database: path.join(temporary, 'guests.sqlite'),
});
console.log(`Pyramid validation: ${host.url}`);
let browser, observed, group;
const stages = [];
const until = async (read, predicate, description, timeout = 20000) => {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 80));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value).slice(0, 2000)}`);
};
const state = async () => (await fetch(host.url + 'world/test/state')).json();
const current = async () => (await state()).connections.map(value => value.session)
  .find(value => value?.group === group && value.currentController);
const post = async route => {
  const response = await fetch(host.url + 'world/test/' + route, { method: 'POST' });
  assert.equal(response.status, 200);
  const result = await response.json();
  assert.ok(!result.error, JSON.stringify(result));
  return result;
};
const fixture = name => post(`fixture?name=${name}&group=${group}`);
const stop = async () => {
  await observed.page.mouse.move(639, 450);
  await observed.page.mouse.move(640, 450);
  await until(current, value => value?.aimDistance < 1, 'Stationary native flower');
  await observed.page.waitForTimeout(400);
};
const pyramid = async () => observed.page.evaluate(layout => {
  const u32 = p => Module.HEAPU32[p >>> 2];
  const root = layout.globals.world;
  const regions = u32(root + layout.world.regions);
  const region = regions ? u32(regions) : 0;
  const owner = u32(root + layout.world.rendererOwner);
  const seed = region ? u32(region + 28) : 0;
  const regionHandle = region ? u32(u32(region) + 28) : 0;
  const key = owner ? u32(owner + 25040) : 0;
  const present = owner ? Module.HEAPU8[owner + 25044] : 0;
  const controls = u32(5319092), entries = u32(5319096), mask = u32(5319104);
  const lights = [];
  if (controls && entries && mask < 65536) {
    for (let index = 0; index <= mask; ++index) {
      if (Module.HEAPU8[controls + index] >= 128) continue;
      const entry = entries + index * 28;
      lights.push({ handle: u32(entry),
        x: Module.HEAPF32[(entry + 4) >>> 2], y: Module.HEAPF32[(entry + 8) >>> 2],
        radius: Module.HEAPF32[(entry + 12) >>> 2],
        scale: Module.HEAPF32[(entry + 16) >>> 2],
        present: Module.HEAPU8[entry + 20], alpha: Module.HEAPF32[(entry + 24) >>> 2] });
    }
  }
  const canvas = Module.canvas;
  const data = canvas.getContext('2d').getImageData(
    canvas.width / 2 - 300, canvas.height / 2 - 220, 600, 440).data;
  let brightness = 0;
  for (let index = 0; index < data.length; index += 4) {
    brightness += .2126 * data[index] + .7152 * data[index + 1] + .0722 * data[index + 2];
  }
  const minimap = canvas.getContext('2d').getImageData(canvas.width - 100, 16, 84, 84).data;
  let minimapWallPixels = 0;
  for (let index = 0; index < minimap.length; index += 4) {
    if (minimap[index] > 120 && minimap[index + 1] > 120 && minimap[index + 2] > 120) {
      ++minimapWallPixels;
    }
  }
  return { seed, regionHandle, key, present,
    unlocked: Boolean(present && key === regionHandle), lights,
    root, region, owner, componentOwner: u32(root + layout.world.componentOwner),
    brightness: brightness / (data.length / 4), minimapWallPixels };
}, runtimeLayout);
const capture = async name => {
  const value = { name, session: await current(), world: await readWorld(observed.page),
    pyramid: await pyramid(), labels: await readNativeUi(observed.page) };
  stages.push(value);
  await observed.page.screenshot({ path: path.join(output, `${name}.png`) });
  return value;
};
const transfer = async (map, kind, suffix) => {
  const result = await post(`transfer?group=${group}&map=${map}&operation=pyramid-${suffix}`);
  assert.equal(result.status, 'active');
  await until(current, value => value.mapId === map && value.life, `Arrival in ${map}`);
  await waitMapScene(observed.page, kind);
  await stop();
};
const collectMap = async () => {
  await stop();
  await fixture('pyramid-map');
  await observed.page.waitForTimeout(500);
  const before = await pyramid();
  assert.ok(before.lights.some(value => value.radius >= 60 && value.radius < 100),
    'The native Map drop must create its own light');
  await observed.page.screenshot({ path: path.join(output, `map-ground-${stages.length}.png`) });
  await observed.page.mouse.move(640, 320);
  try {
    await until(pyramid, value => value.unlocked, 'Native Map unlock', 8000);
  } finally {
    await stop();
  }
  // Cached native canvases can retain old text labels after being repainted.
  // Inspect the final pixels so the old question mark cannot pass as a maze.
  await until(pyramid, value => value.minimapWallPixels > before.minimapWallPixels + 200,
    'Native minimap reveals the maze');
};
try {
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  await observed.page.waitForTimeout(1000);
  const guest = (await readNativeUi(observed.page)).find(value => value.text === 'Play as guest');
  if (guest) await observed.page.mouse.click(guest.x, guest.y, { delay: 80 });
  await until(() => readNativeUi(observed.page),
    values => values.some(value => value.text === 'Ready'), 'Native Ready');
  for (let attempt = 0; attempt < 5; ++attempt) {
    const ready = (await readNativeUi(observed.page)).find(value => value.text === 'Ready');
    if (ready) await observed.page.mouse.click(ready.x, ready.y, { delay: 80 });
    try {
      await waitWorld(observed.page, value => value.followedHandle && value.viewFlags === 0,
        'Ready transition', 1200);
      break;
    } catch {
      if (attempt === 4) throw new Error('Native Ready did not enter the world');
    }
  }
  const started = await until(state, value => value.connections.some(
    value => value.session?.playing && value.session.currentController), 'Native player');
  group = started.connections.find(value => value.session?.playing &&
    value.session.currentController).session.group;
  await observed.page.mouse.move(640, 450);
  await transfer('desert', 2, 'desert');
  await fixture('empty');
  await observed.page.waitForTimeout(300);
  await post(`fixture?name=warp&group=${group}&object=458`);
  await until(current, value => value.mapId === 'pyramid', 'Natural Desert to Pyramid portal');
  await waitMapScene(observed.page, 20);
  await fixture('empty');
  await stop();
  assert.equal((await pyramid()).unlocked, false);
  const dark = await capture('01-locked');
  assert.ok(dark.labels.some(value => value.text === '?'), 'Original minimap must draw ?');
  await fixture('pyramid-bulb');
  await until(pyramid, value => value.lights.some(light => light.radius > 500),
    'Native Epic Bulb light after reload');
  await observed.page.waitForTimeout(1000);
  const bulb = await capture('02-bulb');
  assert.ok(Math.hypot(bulb.session.bodyX - dark.session.bodyX,
    bulb.session.bodyY - dark.session.bodyY) < 1, 'Brightness comparison must keep the flower still');
  assert.ok(bulb.pyramid.brightness > dark.pyramid.brightness + 2,
    `Bulb must illuminate more native canvas: ${JSON.stringify([dark.pyramid, bulb.pyramid])}`);
  await fixture('pyramid-light');
  await until(pyramid, value => value.lights.every(light => light.radius <= 500),
    'Native Bulb light removal');
  await observed.page.waitForTimeout(500);
  await collectMap();
  await capture('03-map');
  await transfer('desert', 2, 'out');
  await transfer('pyramid', 20, 'reenter');
  await fixture('empty');
  await observed.page.waitForTimeout(500);
  assert.equal((await pyramid()).seed, dark.pyramid.seed, 'Reentry should keep the same maze');
  assert.equal((await pyramid()).unlocked, true, 'Reentry must retain the Map until the maze shifts');
  const before = await current(), oldSeed = (await pyramid()).seed;
  await fixture('pyramid-shift');
  await until(() => readNativeUi(observed.page),
    values => values.some(value => /sands.*shift/i.test(value.text)), 'Native sand warning');
  await capture('04-warning');
  await until(pyramid, value => value.seed !== oldSeed, 'Native maze regeneration');
  // At the south boundary the original camera clamps, then mouse movement
  // resumes toward the cursor. Check the actual arrival before that new input.
  const arrival = await current();
  assert.ok(Math.hypot(arrival.bodyX - 16384, arrival.bodyY - 32128) <= 257);
  const reset = await capture('05-reset');
  assert.equal(reset.session.life, before.life, 'Shift must keep the same life');
  assert.equal(reset.session.mapId, 'pyramid', 'Shift entrance must not immediately exit');
  assert.equal(reset.pyramid.unlocked, false, 'Shift must revoke the native Map');
  await stop();
  await observed.page.waitForTimeout(2500);
  assert.equal((await current()).mapId, 'pyramid', 'Shift must disarm the entrance portal');
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(observed.external, []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({
    passed: true, pageErrors: observed.errors, externalRequests: observed.external, arrival, stages,
  }, null, 2) + '\n');
  console.log(JSON.stringify({ passed: true, output, stages: stages.map(value => value.name) }));
} catch (error) {
  if (observed) {
    await observed.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
    await writeFile(path.join(output, 'failure.json'), JSON.stringify({
      error: error.stack, nativeLog: host.nativeLog, stages,
      state: await state().catch(error => ({ error: String(error) })),
      world: await readWorld(observed.page),
      pyramid: await pyramid(), labels: await readNativeUi(observed.page),
      pageErrors: observed.errors,
    }, null, 2) + '\n');
  }
  throw error;
} finally {
  await browser?.close();
  await host.close();
}

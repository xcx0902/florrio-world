import assert from 'node:assert/strict';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

const output = path.resolve('reports/local/worm');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-worm-'));
let host, browser, observed;
const samples = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 12000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 40));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
try {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'),
    tickMs: 50, publishMs: 50,
    database: path.join(temporary, 'guests.sqlite') });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  await page.mouse.click(640, 397);
  await until(scene, value => Boolean(value.labels.Ready), 'native Ready page');
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if ((await scene()).entities.some(entity => entity.player)) break;
    await page.waitForTimeout(250);
  }
  await until(scene, value => value.entities.some(entity => entity.player), 'native flower');
  await page.mouse.move(640, 450);
  const post = async route => {
    const response = await fetch(host.url + route, { method: 'POST', headers: { Connection: 'close' } });
    const body = await response.text();
    assert.equal(response.status, 200, `${route}: ${body}`);
    const value = JSON.parse(body);
    assert.ok(!value.error, value.error);
    return value;
  };
  await post('world/test/clock?mode=manual');
  await post('world/test/fixture?name=recorded-worm');
  const step = async count => {
    await post(`world/test/clock?mode=step&steps=${count}`);
    await page.waitForTimeout(180);
  };
  const worm = async () => {
    const entity = (await scene()).entities.find(entity => entity.mob?.type === 68);
    if (!entity) return null;
    return page.evaluate(({ entity, layout }) => {
      const heap = Module.HEAPU8;
      const f32 = offset => Module.HEAPF32[offset >>> 2];
      const renderer = entity.mob.renderer;
      return { ...entity, native: { mouth: f32(renderer + layout.wormRenderer.mouth),
        trailPoints: heap[renderer + layout.wormRenderer.trailPoints],
        fade: f32(renderer + layout.wormRenderer.fade) } };
    }, { entity, layout: runtimeLayout });
  };
  const checkShadow = async phase => {
    const buried = await worm();
    assert.equal(buried.effectFlags, 8);
    assert.ok(buried.native.trailPoints > 0 && buried.native.fade < 0.1);
    const flower = (await scene()).entities.find(entity => entity.player);
    // Sample the centre of the horizontal track, above the name and HP bar.
    // f7503 darkens the terrain by 20% with the native round stroke.
    const contrast = await page.evaluate(distance => {
      const canvas = Module.canvas;
      const context = canvas.getContext('2d');
      const scale = canvas.height / 1080;
      const x = canvas.width / 2 + distance * scale;
      const green = offset => {
        const pixels = context.getImageData(x - 8, canvas.height / 2 + offset - 8, 16, 16).data;
        let total = 0;
        for (let i = 1; i < pixels.length; i += 4) total += pixels[i];
        return total / 256;
      };
      return green(0) / green(-90 * scale);
    }, buried.worldTransform.x - flower.worldTransform.x);
    samples.push({ phase, worm: buried, contrast, flower: flower.worldTransform });
    await page.screenshot({ path: path.join(output, `${phase}.png`) });
    assert.ok(contrast > 0.65 && contrast < 0.92, `${phase} shadow contrast ${contrast}`);
  };
  await step(2);
  await until(worm, value => value?.effectFlags === 8, 'buried Worm baseline');
  await page.waitForTimeout(300);
  await checkShadow('underground');
  // Move the flower away after the Worm commits to its underground windup.
  await step(14);
  await page.mouse.move(1000, 450);
  await page.waitForTimeout(150);
  await step(10);
  await page.mouse.move(640, 450);
  await page.waitForTimeout(300);
  await checkShadow('windup');
  for (let index = 0; index < 40 && (await worm())?.effectFlags & 8; ++index) await step(1);
  await until(worm, value => value?.effectFlags === 0, 'surface transition');
  await page.waitForTimeout(350);
  const surfaced = await worm();
  samples.push({ phase: 'surface', worm: surfaced });
  await page.screenshot({ path: path.join(output, 'surface.png') });
  assert.ok(surfaced.native.mouth > 0.5, 'native Worm mouth opens above ground');
  await step(20);
  assert.equal((await worm()).effectFlags, 0, 'Worm remains surfaced for one second');
  await step(12);
  await until(worm, value => value?.effectFlags === 8, 'second burrow transition');
  await page.waitForTimeout(300);
  await checkShadow('burrow-again');
  for (let index = 0; index < 50 && (await worm())?.effectFlags & 8; ++index) await step(2);
  await until(worm, value => value?.effectFlags === 0 && value.native.mouth > 0.5,
    'native body opens again on the second surface cycle');

  await post('world/test/clock?mode=realtime');
  await until(worm, value => value?.effectFlags === 8, 'realtime burrow transition');
  const realtime = await until(worm, value => value?.effectFlags === 0 && value.native.mouth > 0.5,
    'native body reappears under the ordinary realtime clock');
  samples.push({ phase: 'realtime-surface', worm: realtime });
  await page.screenshot({ path: path.join(output, 'realtime-surface.png') });
  await post('world/test/clock?mode=manual');

  await post('world/test/fixture?name=disabled-petals');
  await step(2);
  await step(40);
  const disabled = await until(scene, value => value.recharge.length >= 5 &&
    value.recharge.every(slot => slot.flags === 0 && slot.progress === 0) &&
    value.rechargeWidgets.filter(widget => widget.slot >= 0 && widget.slot < 5)
      .every(widget => widget.progress < 0.01), 'native fully dark petal slots without crosses');
  samples.push({ phase: 'disabled-petals', recharge: disabled.recharge,
    widgets: disabled.rechargeWidgets });
  await page.screenshot({ path: path.join(output, 'disabled-petals.png') });
  await step(22);
  assert.ok((await scene()).recharge.some(slot => slot.progress > 0 && slot.progress < 65535),
    're-enabled petals start their ordinary recharge');
  assert.deepEqual(observed.errors, [], 'original client renders without errors');
  assert.deepEqual(observed.external, [], 'test stays on the local host');
  console.log(JSON.stringify({ output, samples }));
} finally {
  await writeFile(path.join(output, 'summary.json'), JSON.stringify({ samples,
    errors: observed?.errors, external: observed?.external, nativeLog: host?.nativeLog }, null, 2));
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

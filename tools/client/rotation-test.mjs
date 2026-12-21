import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { readNativeUi } from './native-ui.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

// Original UI input, ordinary server projection, and read-only native observations.
const output = path.resolve(process.env.WORLD_ROTATION_OUTPUT || 'reports/local/rotation');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-rotation-'));
let host, browser, observed;
const samples = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 12000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const dotPhase = ({ blobs }) => {
  const step = 2 * Math.PI / 5;
  let best;
  const choose = (start, selected) => {
    if (selected.length < 5) {
      for (let i = start; i <= blobs.length - (5 - selected.length); ++i) {
        choose(i + 1, [...selected, blobs[i]]);
      }
      return;
    }
    const angles = selected.map(dot => dot.angle).sort((a, b) => a - b);
    const gaps = angles.map((angle, i) =>
      (angles[(i + 1) % 5] - angle + 2 * Math.PI) % (2 * Math.PI));
    const error = Math.max(...gaps.map(gap => Math.abs(gap - step)));
    const phase = Math.atan2(
      angles.reduce((sum, angle) => sum + Math.sin(5 * angle), 0),
      angles.reduce((sum, angle) => sum + Math.cos(5 * angle), 0)) / 5;
    if (!best || error < best.error) best = { error, phase, dots: selected };
  };
  // The Speed label can contribute an extra white fragment beside a dot.
  assert.ok(blobs.length >= 5 && blobs.length <= 10, `native dot candidates: ${blobs.length}`);
  choose(0, []);
  assert.ok(best.error < .25, `five original dots are evenly spaced: ${best.error}`);
  return best;
};
try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database: path.join(temporary, 'guests.sqlite'),
  });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const player = async () => (await scene()).entities.find(e => e.player);
  await page.mouse.click(640, 397);
  await until(scene, s => Boolean(s.labels.Ready), 'original Ready');
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if (await player()) break;
    await page.waitForTimeout(250);
  }
  await until(player, Boolean, 'original player');
  assert.equal((await fetch(host.url + 'world/test/fixture?name=empty',
    { method: 'POST' })).status, 200);
  await page.mouse.move(640, 450);
  await until(player, p => p?.orbitSpeed === 2.5, 'initial projected speed');
  await page.waitForTimeout(1200);
  const dial = () => page.evaluate(layout => ({
    now: performance.now(),
    speed: Module.HEAPF32[layout.globals.orbitDialSpeed >>> 2],
    phase: Module.HEAPF64[layout.globals.orbitDialPhase >>> 3],
    labels: window.__worldProbe.labels,
  }), runtimeLayout);
  const initial = await dial();
  await page.waitForTimeout(600);
  const later = await dial();
  const measured = (later.phase - initial.phase) / ((later.now - initial.now) / 1000);
  assert.ok(Math.abs(measured - 2.5) < .15, `native dial rate ${measured}`);
  const label = (await readNativeUi(page)).find(label => label.text === 'Speed');
  assert.ok(label, 'original Speed label locates the native dial');
  const dots = () => page.evaluate(({ x, y }) => {
    const canvas = Module.canvas, rect = canvas.getBoundingClientRect();
    const cx = (x - rect.x) * canvas.width / rect.width;
    const cy = (y - rect.y) * canvas.height / rect.height;
    const left = Math.round(cx) - 25, top = Math.round(cy) - 25, size = 51;
    const pixels = canvas.getContext('2d').getImageData(left, top, size, size).data;
    const bright = new Set();
    for (let py = 0; py < size; ++py) for (let px = 0; px < size; ++px) {
      const radius = Math.hypot(left + px - cx, top + py - cy);
      const offset = (py * size + px) * 4;
      const rgb = Array.from(pixels.subarray(offset, offset + 3));
      if (radius > 10 && radius < 22 && Math.min(...rgb) > 170 &&
          Math.max(...rgb) - Math.min(...rgb) < 45) bright.add(py * size + px);
    }
    const blobs = [];
    while (bright.size) {
      const queue = [bright.values().next().value], points = [];
      bright.delete(queue[0]);
      for (let index = 0; index < queue.length; ++index) {
        const p = queue[index], px = p % size, py = Math.floor(p / size);
        points.push([left + px, top + py]);
        for (const n of [p - 1, p + 1, p - size, p + size]) {
          if (bright.delete(n)) queue.push(n);
        }
      }
      if (points.length < 15) continue;
      const bx = points.reduce((sum, p) => sum + p[0], 0) / points.length;
      const by = points.reduce((sum, p) => sum + p[1], 0) / points.length;
      blobs.push({ x: bx, y: by, pixels: points.length, angle: Math.atan2(by - cy, bx - cx) });
    }
    return { now: performance.now(), center: [cx, cy], blobs };
  }, label);
  const firstDots = await dots();
  await page.waitForTimeout(150);
  const secondDots = await dots();
  const firstPattern = dotPhase(firstDots), secondPattern = dotPhase(secondDots);
  const phaseDifference = 5 * (secondPattern.phase - firstPattern.phase);
  const visualAdvance = Math.atan2(Math.sin(phaseDifference), Math.cos(phaseDifference)) / 5;
  const visualRate = visualAdvance / ((secondDots.now - firstDots.now) / 1000);
  assert.ok(Math.abs(visualRate - 2.5) < .65, `five visible dots rotate at ${visualRate} rad/s`);
  samples.push({ initial, later, measured, label, firstDots, secondDots, visualRate });
  await page.screenshot({ path: path.join(output, 'initial.png') });
  await page.keyboard.down('q');
  await page.waitForTimeout(700);
  await page.keyboard.up('q');
  await page.waitForTimeout(300);
  const adjusted = await player(), adjustedDial = await dial();
  assert.ok(adjusted.orbitSpeed < 2.5 && adjusted.orbitSpeed >= .75);
  assert.ok(Math.abs(adjustedDial.speed - adjusted.orbitSpeed) < .12);
  const numericLabels = (await readNativeUi(page)).filter(label => /^\d+\.\d\d$/.test(label.text));
  assert.ok(numericLabels.some(label => Math.abs(Number(label.text) - adjustedDial.speed) < .06),
    'original readout displays the current radians per second');
  await page.waitForTimeout(600);
  const slowerDial = await dial();
  const slowerRate = (slowerDial.phase - adjustedDial.phase) /
    ((slowerDial.now - adjustedDial.now) / 1000);
  assert.ok(Math.abs(slowerRate - adjusted.orbitSpeed) < .15,
    `adjusted native dial rate ${slowerRate} follows ${adjusted.orbitSpeed} rad/s`);
  samples.push({ adjusted, adjustedDial, slowerDial, slowerRate });
  await page.screenshot({ path: path.join(output, 'adjusted.png') });
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ samples }, null, 2) + '\n');
  assert.deepEqual(observed.errors, []);
  console.log(JSON.stringify({ result: 'pass', output, measured }));
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  await writeFile(path.join(output, 'failure.json'),
    JSON.stringify({ error: String(error), samples }, null, 2) + '\n');
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

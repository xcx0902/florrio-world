import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import { startWorldHost } from '../serve.mjs';
import { launchBrowser, installServerGuideDismissal } from '../browser.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from '../native-ui.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../../..');
const { values } = parseArgs({ options: {
  native: { type: 'string', default: 'build/world/native/world_host_dev' },
  out: { type: 'string', default: 'reports/client/ui-corrections-original-20270102' },
} });
const output = path.resolve(root, values.out);
await fs.mkdir(output, { recursive: true });
const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'florr-original-ui-'));
const result = {
  viewport: { width: 1280, height: 720 }, deviceScaleFactor: 1,
  boundary: 'Frozen original Wasm with the existing local-host JS endpoint/account adapter. Native input only; Canvas wrappers call original methods unchanged; heap observations are read-only. No rendered overlay or memory write.',
  errors: [], external: [], transitions: [],
};
let host;
let browser;
let context;
let page;
let failure;

function observeCanvas() {
  const records = [];
  const paths = new WeakMap();
  const cached = new WeakMap();
  const prototype = CanvasRenderingContext2D.prototype;
  const point = (m, x, y) => ({ x: m.a * x + m.c * y + m.e,
    y: m.b * x + m.d * y + m.f });
  const store = (canvas, record) => {
    if (canvas.id === 'canvas') {
      records.push({ ...record, at: performance.now() });
      if (records.length > 20000) records.splice(0, 10000);
    } else {
      const shapes = cached.get(canvas) ?? new Map();
      const key = JSON.stringify([record.kind, record.fill, record.stroke, record.path, record.text]);
      shapes.set(key, record);
      cached.set(canvas, shapes);
    }
  };
  const record = (context, kind, extra) => {
    const m = context.getTransform();
    const points = extra.path.flatMap(item => item.method === 'rect'
      ? [[item.args[0], item.args[1]],
        [item.args[0] + item.args[2], item.args[1] + item.args[3]]]
      : [[item.args[0], item.args[1]]]).map(([x, y]) => point(m, x, y));
    store(context.canvas, { kind, fill: context.fillStyle,
      stroke: context.strokeStyle, alpha: context.globalAlpha,
      width: context.lineWidth, cap: context.lineCap,
      matrix: { a: m.a, b: m.b, c: m.c, d: m.d, e: m.e, f: m.f },
      points, renderedWidth: Math.hypot(m.a, m.b) * context.lineWidth, ...extra });
  };
  const beginPath = prototype.beginPath;
  prototype.beginPath = function(...args) {
    paths.set(this, []);
    return beginPath.apply(this, args);
  };
  for (const method of ['moveTo', 'lineTo', 'rect']) {
    const original = prototype[method];
    prototype[method] = function(...args) {
      const current = paths.get(this) ?? [];
      current.push({ method, args });
      paths.set(this, current);
      return original.apply(this, args);
    };
  }
  for (const method of ['stroke', 'fill', 'clip']) {
    const original = prototype[method];
    prototype[method] = function(...args) {
      record(this, method, { path: (paths.get(this) ?? []).map(value => ({
        method: value.method, args: [...value.args],
      })) });
      return original.apply(this, args);
    };
  }
  const fillText = prototype.fillText;
  prototype.fillText = function(text, x, y, ...rest) {
    record(this, 'text', { text: String(text), font: this.font,
      path: [{ method: 'moveTo', args: [x, y] }] });
    return fillText.call(this, text, x, y, ...rest);
  };
  for (const method of ['fillRect', 'strokeRect']) {
    const original = prototype[method];
    prototype[method] = function(...args) {
      record(this, method === 'fillRect' ? 'fill' : 'stroke',
        { path: [{ method: 'rect', args }] });
      return original.apply(this, args);
    };
  }
  const drawImage = prototype.drawImage;
  prototype.drawImage = function(source, ...args) {
    const result = drawImage.call(this, source, ...args);
    const shapes = cached.get(source);
    if (!shapes) return result;
    const [sx, sy, sw, sh, dx, dy, dw, dh] = args.length === 8 ? args
      : [0, 0, source.width, source.height, args[0], args[1],
        args.length === 4 ? args[2] : source.width,
        args.length === 4 ? args[3] : source.height];
    const m = this.getTransform();
    for (const shape of shapes.values()) {
      const points = shape.points.map(value => point(m,
        dx + (value.x - sx) * dw / sw, dy + (value.y - sy) * dh / sh));
      store(this.canvas, { ...shape, points, alpha: shape.alpha * this.globalAlpha,
        renderedWidth: shape.renderedWidth * dw / sw * Math.hypot(m.a, m.b) });
    }
    return result;
  };
  globalThis.__originalUiCanvas = records;
}

async function state() {
  const observed = await page.evaluate(() => {
    const heap = globalThis.Module?.HEAPU32;
    if (!heap) return null;
    const floats = [];
    for (let address = 5666736; address <= 5666816; address += 4) {
      floats.push({ address, float: Module.HEAPF32[address / 4],
        unsigned: Module.HEAPU32[address / 4] });
    }
    return {
      page: heap[4643876 / 4], scale: Module.HEAPF32[5189056 / 4],
      gearAngle: Module.HEAPF64[6370800 / 8],
      focusedTarget: heap[5438096 / 4],
      scrollScale: Module.HEAPF32[(5666824 + 180 * 4) / 4],
      scrollPosition: Module.HEAPF32[(5666824 + 177 * 4) / 4],
      scrollTarget: Module.HEAPF32[(5666824 + 188 * 4) / 4],
      scrollLayout: floats,
      canvas: { width: Module.canvas.width, height: Module.canvas.height },
      strokes: __originalUiCanvas.filter(record =>
        performance.now() - record.at < 100 && record.kind === 'stroke' &&
        record.path.length === 2 && record.path[0].method === 'moveTo' &&
        record.path[1].method === 'lineTo' &&
        record.path[0].args[0] === record.path[1].args[0] &&
        Math.abs(record.path[0].args[1] - record.path[1].args[1]) > 0),
      panels: __originalUiCanvas.filter(record =>
        performance.now() - record.at < 100 && record.kind === 'fill' &&
        record.path.some(item => item.method === 'rect' &&
          item.args[2] > 100 && item.args[3] > 100)),
      clips: __originalUiCanvas.filter(record =>
        performance.now() - record.at < 100 && record.kind === 'clip'),
      text: __originalUiCanvas.filter(record =>
        performance.now() - record.at < 100 && record.kind === 'text' &&
        record.points.some(value => value.x < 360 && value.y > 90 && value.y < 320)),
      separators: __originalUiCanvas.filter(record =>
        performance.now() - record.at < 100 && record.kind === 'stroke' &&
        record.path.length === 2 && record.path[0].method === 'moveTo' &&
        record.path[1].method === 'lineTo' &&
        record.path[0].args[1] === record.path[1].args[1] &&
        Math.abs(record.path[0].args[0] - record.path[1].args[0]) > 100),
    };
  });
  return observed && { ...observed, labels: await readNativeUi(page, 100) };
}

async function waitPage(expected) {
  const deadline = Date.now() + 10000;
  while (!(await page.evaluate(expected =>
    globalThis.Module?.HEAPU32[4643876 / 4] === expected, expected))) {
    if (Date.now() >= deadline) throw new Error(`Original page ${expected} did not open`);
    await page.waitForTimeout(50);
  }
  await page.waitForTimeout(650);
  return state();
}

async function toolbar(x, expected, label) {
  // Native CSS coordinates inside the observed original 1280×720 toolbar.
  const position = { x, y: 23 };
  await page.mouse.click(position.x, position.y, { delay: 60 });
  const current = await waitPage(expected);
  result.transitions.push({ action: label, pointer: position, page: current.page });
  return current;
}

function scrollbar(current) {
  const bar = current.strokes.findLast(value => value.stroke === '#000000' &&
    value.cap === 'round' && value.points[0]?.x > 340 && value.points[0]?.x < 355);
  assert(bar, 'Original Changelog scrollbar stroke');
  return { x: bar.points[0].x, top: bar.points[0].y, bottom: bar.points[1].y,
    width: bar.renderedWidth, alpha: bar.alpha, cap: bar.cap, color: bar.stroke };
}

try {
  host = await startWorldHost({
    nativeBinary: path.resolve(root, values.native),
    database: path.join(temporary, 'guests.sqlite'),
  });
  result.reference = host.manifest;
  result.adaptation = host.adaptation;
  browser = await launchBrowser();
  context = await browser.newContext({ viewport: result.viewport,
    deviceScaleFactor: 1, locale: 'en-US', serviceWorkers: 'block' });
  await context.addInitScript(installServerGuideDismissal);
  await context.addInitScript(observeCanvas);
  await context.route('**/*', async route => {
    if (new URL(route.request().url()).origin === new URL(host.url).origin)
      await route.continue();
    else {
      result.external.push(new URL(route.request().url()).origin);
      await route.abort('blockedbyclient');
    }
  });
  page = await context.newPage();
  page.on('pageerror', error => result.errors.push(String(error)));
  await observeNativeUi(page);
  await page.goto(host.url, { waitUntil: 'load' });
  const startupDeadline = Date.now() + 20000;
  while (!(await page.evaluate(() => globalThis.Module?.calledRun &&
    __worldNativeUi.rendered.has('Play as guest')))) {
    if (Date.now() >= startupDeadline) throw new Error('Original guest label did not render');
    await page.waitForTimeout(50);
  }
  const guest = (await readNativeUi(page)).find(label => label.text === 'Play as guest');
  assert(guest, 'Original Play as guest label');
  await page.mouse.click(guest.x, guest.y, { delay: 60 });
  result.passkey = await skipNativePasskey(page);
  await page.waitForTimeout(800);
  result.home = await state();
  await page.screenshot({ path: path.join(output, 'home.png') });

  result.settings = await toolbar(22, 1, 'Home → Settings');
  await page.screenshot({ path: path.join(output, 'settings.png') });
  result.account = await toolbar(61, 2, 'Settings → Account');
  await page.mouse.move(700, 600);
  await page.waitForTimeout(450);
  result.account = await state();
  result.accountPalette = result.account.panels.filter(panel => panel.fill === '#8e6bb5');
  assert(result.accountPalette.length > 0, 'Original Account purple panel');
  assert(result.accountPalette.every(panel => panel.stroke === '#735793'));
  await page.screenshot({ path: path.join(output, 'account.png') });

  result.changelogBefore = await toolbar(100, 3, 'Account → Changelog');
  await page.mouse.move(300, 300);
  await page.waitForTimeout(300);
  result.changelogBefore = await state();
  await page.screenshot({ path: path.join(output, 'changelog-before.png') });
  await page.mouse.wheel(0, 175);
  await page.waitForTimeout(700);
  result.changelogAfter = await state();
  result.wheel = { deltaY: 175, labelDisplacements: [] };
  for (const before of result.changelogBefore.labels) {
    const after = result.changelogAfter.labels.find(value => value.text === before.text);
    if (after && Math.abs(after.y - before.y) > 0.01)
      result.wheel.labelDisplacements.push({ text: before.text,
        beforeY: before.y, afterY: after.y, deltaY: after.y - before.y });
  }
  assert(result.wheel.labelDisplacements.length > 0, 'Native wheel changes original text positions');
  assert.equal(result.changelogAfter.scrollTarget, 52.5);
  assert(Math.abs(result.changelogAfter.scrollPosition - 52.5) < 0.03);
  result.scrollbar = { before: scrollbar(result.changelogBefore),
    after: scrollbar(result.changelogAfter) };
  await page.screenshot({ path: path.join(output, 'changelog-after-wheel175.png') });
  result.closed = await toolbar(100, 0, 'Changelog → Home (repeat click)');
  await page.screenshot({ path: path.join(output, 'closed.png') });
  result.settingsReopened = await toolbar(22, 1, 'Home → Settings');
  await page.mouse.move(22, 23);
  await page.waitForTimeout(300);
  result.gearHovered = await state();
  await page.mouse.move(700, 600);
  await page.waitForTimeout(700);
  result.gearAfterLeave = await state();
  await page.mouse.click(700, 600, { delay: 60 });
  await page.waitForTimeout(700);
  result.gearAfterBlur = await state();
  assert.equal(result.gearAfterBlur.page, 0);
  assert.equal(result.gearAfterBlur.focusedTarget, 0);
  assert(Math.abs(result.gearAfterBlur.gearAngle) < Math.abs(result.gearAfterLeave.gearAngle),
    'Original settings gear approaches zero after focus leaves');
  result.transitions.push({ action: 'Settings → Home (blank click clears focus)',
    pointer: { x: 700, y: 600 }, page: result.gearAfterBlur.page });
  await toolbar(22, 1, 'Home → Settings');
  result.settingsClosed = await toolbar(22, 0, 'Settings → Home (repeat click)');
  await page.mouse.click(700, 600, { delay: 60 });
  await page.mouse.move(22, 23);
  await page.waitForTimeout(300);
  result.gearHoverWithoutFocus = await state();
  await page.mouse.move(700, 600);
  await page.waitForTimeout(700);
  result.gearLeaveWithoutFocus = await state();
  assert.equal(result.gearHoverWithoutFocus.focusedTarget, 0);
  assert.equal(result.gearLeaveWithoutFocus.focusedTarget, 0);
  assert(Math.abs(result.gearLeaveWithoutFocus.gearAngle) <
    Math.abs(result.gearHoverWithoutFocus.gearAngle),
  'Original unfocused gear approaches zero when pointer leaves');
  assert.deepEqual(result.errors, []);
  await fs.rm(path.join(output, 'failure.png'), { force: true });
} catch (error) {
  failure = error;
  result.failure = String(error.stack ?? error);
  if (page) {
    result.lastState = await state().catch(() => null);
    await page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  }
} finally {
  await context?.close();
  await browser?.close();
  await host?.close();
  await fs.rm(temporary, { recursive: true, force: true });
  await fs.writeFile(path.join(output, 'report.json'), JSON.stringify(result, null, 2) + '\n');
}
if (failure) throw failure;
console.log(JSON.stringify({ output, transitions: result.transitions,
  accountPalette: { fill: result.accountPalette[0].fill, stroke: result.accountPalette[0].stroke },
  wheel: result.wheel, scrollbar: result.scrollbar, gear: { hovered: result.gearHovered.gearAngle,
    afterLeave: result.gearAfterLeave.gearAngle,
    afterBlur: result.gearAfterBlur.gearAngle } }, null, 2));

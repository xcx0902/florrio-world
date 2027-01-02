import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { startWorldHost } from '../serve.mjs';
import { launchBrowser, installServerGuideDismissal } from '../browser.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from '../native-ui.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../../..');
const output = path.resolve(root, process.argv[2] ??
  'reports/client/changelog-layout-original-20270102.json');
const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'florr-changelog-layout-'));
const fixtures = [
  { name: 'one-line', source: 'A\n\tBody\n', height: 117.19999694824219 },
  { name: 'two-lines', source: 'A\n\tFirst\n\tSecond\n', height: 136.79998779296875 },
  { name: 'empty-body', source: 'A\n\t\n', height: 97.5999984741211 },
  { name: 'two-entries', source: 'A\n\tFirst\nB\n\tSecond\n', height: 204.8000030517578 },
  { name: 'wrapped-body', source: `A\n\t${'word '.repeat(35)}\n`, height: 156.40000915527344 },
  { name: 'empty', source: '# empty\n', height: 29.600000381469727 },
  { name: 'full-english', height: 14997.9970703125 },
];
const report = {
  viewport: { width: 1280, height: 720 }, deviceScaleFactor: 1,
  boundary: 'Original Wasm, existing local-host endpoint adapter, natural custom-changelog storage input and native pointer. Read-only heap and pass-through Canvas observation; no rendered overlay or memory writes.',
  fixtures: [], errors: [],
};
let host, browser;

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
      shapes.set(JSON.stringify([record.kind, record.path, record.text]), record);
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
      stroke: context.strokeStyle, width: context.lineWidth,
      matrix: { a: m.a, b: m.b, c: m.c, d: m.d, e: m.e, f: m.f },
      points, ...extra });
  };
  const begin = prototype.beginPath;
  prototype.beginPath = function(...args) {
    paths.set(this, []);
    return begin.apply(this, args);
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
  for (const method of ['stroke', 'clip']) {
    const original = prototype[method];
    prototype[method] = function(...args) {
      record(this, method, { path: paths.get(this) ?? [] });
      return original.apply(this, args);
    };
  }
  const fillText = prototype.fillText;
  prototype.fillText = function(text, x, y, ...rest) {
    record(this, 'text', { text: String(text), font: this.font,
      path: [{ method: 'moveTo', args: [x, y] }] });
    return fillText.call(this, text, x, y, ...rest);
  };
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
      store(this.canvas, { ...shape, points });
    }
    return result;
  };
  globalThis.__changelogCanvas = records;
}

async function until(page, predicate) {
  const deadline = Date.now() + 20000;
  while (!(await page.evaluate(predicate))) {
    if (Date.now() >= deadline) throw new Error('Original UI wait timed out');
    await page.waitForTimeout(50);
  }
}

try {
  host = await startWorldHost({
    nativeBinary: path.join(root, 'build/world/native/world_host_dev'),
    database: path.join(temporary, 'guests.sqlite'),
  });
  report.reference = host.manifest;
  browser = await launchBrowser();
  for (const fixture of fixtures) {
    const context = await browser.newContext({ viewport: report.viewport,
      deviceScaleFactor: 1, locale: 'en-US', serviceWorkers: 'block' });
    try {
      await context.addInitScript(installServerGuideDismissal);
      await context.addInitScript(observeCanvas);
      if (fixture.source !== undefined) {
        await context.addInitScript(source => {
          localStorage.setItem('florrio_custom_changelog', source);
        }, fixture.source);
      }
      await context.route('**/*', async route => {
        if (new URL(route.request().url()).origin === new URL(host.url).origin)
          await route.continue();
        else await route.abort('blockedbyclient');
      });
      const page = await context.newPage();
      page.on('pageerror', error => report.errors.push(String(error)));
      await observeNativeUi(page);
      await page.goto(host.url, { waitUntil: 'load' });
      await until(page, () => globalThis.Module?.calledRun &&
        __worldNativeUi.rendered.has('Play as guest'));
      const guest = (await readNativeUi(page)).find(label => label.text === 'Play as guest');
      assert(guest);
      await page.mouse.click(guest.x, guest.y, { delay: 60 });
      await skipNativePasskey(page);
      await page.waitForTimeout(800);
      await page.mouse.click(100, 23, { delay: 60 });
      await until(page, () => Module.HEAPU32[4643876 / 4] === 3);
      await page.mouse.move(700, 600);
      await page.waitForTimeout(700);
      const observed = await page.evaluate(() => {
        const recent = __changelogCanvas.filter(row => performance.now() - row.at < 100);
        const text = recent.filter(row => row.kind === 'text' &&
          row.points.some(point => point.x < 365 && point.y > 90 && point.y < 325));
        const separators = recent.filter(row => row.kind === 'stroke' &&
          row.path.length === 2 && row.path[0].method === 'moveTo' &&
          row.path[1].method === 'lineTo' &&
          row.path[0].args[1] === row.path[1].args[1] &&
          Math.abs(row.path[1].args[0] - row.path[0].args[0]) > 100);
        const stack = Module.HEAPU32[5666524 / 4];
        const begin = Module.HEAPU32[(stack + 8) / 4];
        const entries = Array.from({ length: Module.HEAPU32[stack / 4] }, (_, index) => {
          const entry = begin + index * 268;
          const paragraphs = Module.HEAPU32[(entry + 52) / 4];
          const paragraphBegin = Module.HEAPU32[(entry + 60) / 4];
          return {
            bodyHeight: Module.HEAPF32[(entry + 72) / 4],
            minWidth: Module.HEAPF32[(entry + 184) / 4],
            maxWidth: Module.HEAPF32[(entry + 192) / 4],
            height: Module.HEAPF32[(entry + 124) / 4],
            lineCounts: Array.from({ length: paragraphs }, (_, paragraph) =>
              Module.HEAPU32[(paragraphBegin + paragraph * 32 + 20) / 4]),
          };
        });
        return {
          scale: Module.HEAPF32[5189056 / 4],
          content: {
            width: Module.HEAPF32[5666776 / 4],
            height: Module.HEAPF32[5666780 / 4],
          },
          entries,
          text: [...new Map(text.map(row => [
            JSON.stringify([row.text, row.points]), row])).values()],
          separators: [...new Map(separators.map(row => [
            JSON.stringify(row.points), row])).values()],
          clips: recent.filter(row => row.kind === 'clip'),
        };
      });
      if (fixture.name === 'full-english') {
        await page.mouse.move(250, 250);
        await page.mouse.wheel(0, 50000);
        await page.waitForTimeout(1500);
        observed.bottom = await page.evaluate(() => ({
          position: Module.HEAPF32[(5666824 + 177 * 4) / 4],
          target: Module.HEAPF32[(5666824 + 188 * 4) / 4],
          ownerWidth: Module.HEAPF32[5666588 / 4],
          footer: __changelogCanvas.findLast(row =>
            performance.now() - row.at < 100 && row.kind === 'text' &&
            row.text === 'Older changelog entries not available'),
        }));
      }
      assert.equal(observed.content.height, fixture.height, fixture.name);
      report.fixtures.push({ ...fixture, observed });
    } finally {
      await context.close();
    }
  }
  assert.equal(report.errors.length, 0);
} finally {
  await browser?.close();
  await host?.close();
  await fs.rm(temporary, { recursive: true, force: true });
  await fs.mkdir(path.dirname(output), { recursive: true });
  await fs.writeFile(output, JSON.stringify(report, null, 2) + '\n');
}
console.log(JSON.stringify({ output,
  fixtures: report.fixtures.map(row => ({
    name: row.name, content: row.observed.content,
    entries: row.observed.entries.length,
    bottomOwnerWidth: row.observed.bottom?.ownerWidth,
  })),
}));

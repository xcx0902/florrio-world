import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import path from 'node:path';
import { launchBrowser } from '../browser.mjs';
import { startHomeServer } from './home-server.mjs';

const candidate = path.resolve(process.argv[2]);
const output = path.resolve(process.argv[3] ?? 'reports/client/preferences-debug');
await fs.mkdir(output, { recursive: true });
const host = await startHomeServer({ candidate });
const browser = await launchBrowser();
const results = [];
function observe() {
  globalThis.labels = {};
  const fill = CanvasRenderingContext2D.prototype.fillText;
  CanvasRenderingContext2D.prototype.fillText = function(text, x, y, ...rest) {
    if (this.canvas.id === 'canvas') {
      const metrics = this.measureText(text), matrix = this.getTransform();
      const point = matrix.transformPoint({
        x: x + (this.textAlign === 'left' ? metrics.width * 0.5 : 0),
        y: y + (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) * 0.5,
      });
      globalThis.labels[text] = { x: point.x * this.canvas.clientWidth / this.canvas.width,
        y: point.y * this.canvas.clientHeight / this.canvas.height, at: performance.now() };
    }
    return fill.call(this, text, x, y, ...rest);
  };
}
const snapshot = page => page.evaluate(() => globalThis.homeClient?.snapshot());
async function click(page, text) {
  await page.waitForFunction(text => globalThis.labels?.[text], text);
  const point = await page.evaluate(text => globalThis.labels[text], text);
  await page.mouse.move(point.x, point.y);
  await page.mouse.down();
  await page.waitForTimeout(45);
  await page.mouse.up();
  await page.waitForTimeout(80);
}
async function clickPoint(page, point) {
  await page.mouse.move(point.x, point.y);
  await page.mouse.down();
  await page.waitForTimeout(45);
  await page.mouse.up();
  await page.waitForTimeout(80);
}
async function open(locale, language, quality) {
  const context = await browser.newContext({ viewport: { width: 1280, height: 720 }, locale,
    serviceWorkers: 'block' });
  await context.addInitScript(observe);
  await context.addInitScript(({ language, quality }) => {
    if (language !== null && !sessionStorage.seeded) localStorage.florrio_lang = language;
    if (quality !== null && !sessionStorage.seeded) localStorage.florrio_settings = quality;
    sessionStorage.seeded = '1';
  }, { language: language ?? null, quality: quality ?? null });
  await context.route('**/*', route => new URL(route.request().url()).origin === new URL(host.url).origin
    ? route.continue() : route.abort('blockedbyclient'));
  const page = await context.newPage(), errors = [];
  page.on('pageerror', error => errors.push(String(error)));
  await page.goto(host.url, { waitUntil: 'domcontentloaded' });
  await page.waitForFunction(() => globalThis.homeClient?.snapshot().frames > 5);
  return { context, page, errors };
}
try {
  for (const [locale, language, expected] of [
    ['en-US', undefined, 'en_US'], ['zh-CN', undefined, 'zh_CN'],
    ['en-US', 'ja_JP', 'ja_JP'], ['zh-TW', 'invalid', 'zh_TW'],
  ]) {
    const { context, page, errors } = await open(locale, language);
    const state = await snapshot(page);
    assert.equal(state.locale, expected);
    assert.equal(await page.locator('html').getAttribute('lang'), expected.replace('_', '-'));
    results.push({ test: 'startup-locale', locale, preference: language, active: state.locale,
      labels: await page.evaluate(() => Object.keys(globalThis.labels)), errors });
    await page.screenshot({ path: path.join(output, `locale-${expected}.png`) });
    assert.deepEqual(errors, []);
    await context.close();
  }
  const { context, page, errors } = await open('en-US', undefined, 'AAAAgD8BAA==');
  const low = await snapshot(page);
  assert.equal(low.pixelWidth, 640);
  assert.equal(low.pixelHeight, 360);
  assert.equal(low.renderScale, 0.5);
  assert.equal(low.logicalWidth, 1829);
  await page.keyboard.press(';');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().debugEnabled);
  await page.waitForFunction(() => Object.keys(globalThis.labels).some(text => text.includes('ms (min/avg/max)')));
  const debug = await page.evaluate(() => Object.keys(globalThis.labels).filter(text =>
    text.includes('ms (min/avg/max)') || text.includes('ctxs (') || text.startsWith('entities ') || text.startsWith('Build ')));
  assert(debug.some(text => text.includes('640x360')));
  assert(debug.some(text => /^\d+ ctxs \(\d+m pxls\)$/.test(text)));
  assert(debug.some(text => text.endsWith('new/chg/del/unk/total')));
  assert(debug.includes('Build Dec  6 2026 23:46:04'));
  await page.screenshot({ path: path.join(output, 'low-debug.png') });
  await page.keyboard.press(';');
  await page.waitForFunction(() => !globalThis.homeClient.snapshot().debugEnabled);
  await click(page, 'Play as guest');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().profileReady);
  await page.keyboard.press('Escape');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().settingsPanelAlpha > 0.99);
  await click(page, 'Graphics');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().settingsTab === 1);
  await click(page, 'Low');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().settingsDropdownOpen);
  await click(page, 'High');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().pixelWidth === 1280);
  const high = await snapshot(page);
  assert.equal(high.renderScale, 1);
  assert.equal(high.logicalWidth, low.logicalWidth);
  assert.equal(high.logicalHeight, low.logicalHeight);
  await page.screenshot({ path: path.join(output, 'high-graphics.png') });
  await click(page, 'Game');
  await page.waitForFunction(() => globalThis.homeClient.snapshot().settingsTab === 0);
  const languageLabel = await page.evaluate(() => globalThis.labels.Language);
  await clickPoint(page, { x: languageLabel.x + 80, y: languageLabel.y });
  await page.waitForFunction(() => globalThis.homeClient.snapshot().settingsDropdownOpen);
  await click(page, '中文（简体）');
  await page.waitForFunction(() => localStorage.florrio_lang === 'zh_CN');
  assert.equal((await snapshot(page)).locale, 'en_US');
  await page.screenshot({ path: path.join(output, 'language-awaiting-restart.png') });
  await page.reload({ waitUntil: 'domcontentloaded' });
  await page.waitForFunction(() => globalThis.homeClient?.snapshot().frames > 5);
  const reloaded = await snapshot(page);
  assert.equal(reloaded.pixelWidth, 1280);
  assert.equal(reloaded.settingsPreferencesQuality, 2);
  assert.equal(reloaded.locale, 'zh_CN');
  results.push({ test: 'quality-and-debug', low, high, reloaded, debug, errors });
  assert.deepEqual(errors, []);
  await context.close();
  await fs.writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'passed', candidate, results }, null, 2) + '\n');
  console.log(`Preferences/debug browser checks passed: ${output}`);
} finally { await browser.close(); await host.close(); }

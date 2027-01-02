import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import path from 'node:path';
import { parseArgs } from 'node:util';
import { fileURLToPath } from 'node:url';
import { launchBrowser } from '../browser.mjs';
import { startHomeServer } from './home-server.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../../..');
const { values } = parseArgs({ options: {
  candidate: { type: 'string' },
  native: { type: 'string' },
  out: { type: 'string', default: 'reports/client/home-account' },
} });
assert(values.candidate, '--candidate is required');
const candidate = path.resolve(root, values.candidate);
const output = path.resolve(root, values.out);
await fs.mkdir(output, { recursive: true });
const manifest = JSON.parse(await fs.readFile(path.join(candidate, 'manifest.json'), 'utf8'));
const results = [];
let host;
let browser;
let failure;

function observe() {
  globalThis.accountLabels = {};
  const rect = CanvasRenderingContext2D.prototype.rect;
  CanvasRenderingContext2D.prototype.rect = function(x, y, width, height) {
    if (this.canvas.id === 'canvas' && x === 0 && y === 0 &&
        this.fillStyle === '#8e6bb5' &&
        width > 100 && height > 100) {
      const transform = this.getTransform();
      const origin = transform.transformPoint({ x, y });
      globalThis.accountPanel = {
        x: origin.x / devicePixelRatio, y: origin.y / devicePixelRatio,
        width: width * transform.a / devicePixelRatio,
        height: height * transform.d / devicePixelRatio,
      };
    }
    return rect.call(this, x, y, width, height);
  };
  const fillText = CanvasRenderingContext2D.prototype.fillText;
  CanvasRenderingContext2D.prototype.fillText = function(text, x, y, ...rest) {
    if (this.canvas.id === 'canvas') {
      const metrics = this.measureText(text);
      const align = this.textAlign;
      const center = align === 'center' ? 0
        : align === 'right' || align === 'end' ? -metrics.width / 2 : metrics.width / 2;
      const point = this.getTransform().transformPoint({
        x: x + center,
        y: y + (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) / 2,
      });
      const key = text.startsWith('Support PIN:') && !text.includes('(click to show)')
        ? 'revealed-support-pin' : text;
      globalThis.accountLabels[key] = {
        x: point.x / devicePixelRatio, y: point.y / devicePixelRatio,
        time: performance.now(),
      };
      // The toolbar tooltip has the same label as the 24px panel title.
      if (text === 'Account' && /\b24px\b/.test(this.font)) {
        globalThis.accountHeader = {
          title: globalThis.accountLabels[key],
          panel: globalThis.accountPanel,
        };
      }
    }
    return fillText.call(this, text, x, y, ...rest);
  };
}

async function state(page) {
  return page.evaluate(() => {
    if (globalThis.homeClientError) throw new Error(globalThis.homeClientError);
    const current = globalThis.homeClient?.snapshot();
    return current ? {
      page: current.page, scale: current.scale, profileReady: current.profileReady,
      rendered: current.accountPageRendered, alpha: current.accountPanelAlpha,
      scroll: current.accountScrollY, pinRevealed: current.accountSupportPinRevealed,
      headerHeight: current.accountReservedHeaderHeight,
      readyChecked: current.readyChecked, readyProgress: current.readyVisualProgress,
    } : null;
  });
}

async function until(page, predicate, description) {
  const deadline = Date.now() + 15000;
  let current;
  do {
    current = await state(page);
    if (predicate(current)) return current;
    await page.waitForTimeout(40);
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(current)}`);
}

async function point(page, position) {
  return page.evaluate(position => {
    const canvas = document.getElementById('canvas');
    const bounds = canvas.getBoundingClientRect();
    return canvas.dataset.fakeLandscape === 'true'
      ? { x: bounds.left + bounds.width - position.y, y: bounds.top + position.x }
      : { x: bounds.left + position.x, y: bounds.top + position.y };
  }, position);
}

async function click(page, position) {
  const screen = await point(page, position);
  await page.mouse.move(screen.x, screen.y);
  await page.mouse.down();
  await page.waitForTimeout(50);
  await page.mouse.up();
}

async function check(device) {
  const { name, ...options } = device;
  const context = await browser.newContext({
    ...options, locale: 'en-US', serviceWorkers: 'block',
  });
  const result = { device, errors: [], external: [], scripts: [] };
  results.push(result);
  await context.addInitScript(observe);
  await context.route('**/*', async route => {
    const url = new URL(route.request().url());
    if (url.origin === new URL(host.url).origin) await route.continue();
    else {
      result.external.push(url.origin);
      await route.abort('blockedbyclient');
    }
  });
  const page = await context.newPage();
  page.on('pageerror', error => result.errors.push(String(error)));
  page.on('console', message => {
    if (message.type() === 'error') result.errors.push(message.text());
  });
  page.on('request', request => {
    if (request.resourceType() === 'script')
      result.scripts.push(new URL(request.url()).pathname);
  });
  try {
    await page.goto(host.url, { waitUntil: 'domcontentloaded' });
    await page.waitForFunction(() => globalThis.accountLabels['Play as guest']);
    await click(page, await page.evaluate(() => accountLabels['Play as guest']));
    await until(page, current => current?.profileReady && current.readyProgress > 0.9999,
      'Guest profile and homepage reveal');
    const logical = async (x, y) => {
      const scale = (await state(page)).scale / device.deviceScaleFactor;
      return { x: x * scale, y: y * scale };
    };
    await click(page, await logical(82.5, 32.5));
    result.opened = await until(page, current =>
      current?.page === 2 && current.rendered && current.alpha > 0.99, 'Account reveal');
    assert.equal(result.opened.pinRevealed, false);
    assert(result.opened.headerHeight > 0);
    await page.waitForFunction(() =>
      ['Account', 'Sign in with Discord', 'Sign in with Apple', 'Logout']
        .every(label => accountLabels[label]));
    await page.waitForFunction(() => globalThis.accountHeader &&
      performance.now() - accountHeader.title.time < 150);
    result.headerGeometry = await page.evaluate(() => accountHeader);
    const { panel, title } = result.headerGeometry;
    result.headerWithinPanel =
      Math.abs(title.x - panel.x - panel.width / 2) < 2 &&
      title.y > panel.y && title.y < panel.y + panel.height;
    assert(result.headerWithinPanel, 'Account header escaped its measured panel');
    await page.screenshot({ path: path.join(output, `${name}-opened.png`) });

    const scrollPoint = await point(page, await logical(250, 200));
    await page.mouse.move(scrollPoint.x, scrollPoint.y);
    await page.mouse.wheel(0, 200);
    await page.waitForTimeout(400);
    result.scrolled = await state(page);
    assert(Number.isFinite(result.scrolled.scroll));
    result.scrollChanged = result.scrolled.scroll !== result.opened.scroll;
    assert.equal(result.scrollChanged, false, 'Account has no original scroll owner');
    result.pinAvailable = await page.evaluate(() =>
      Boolean(accountLabels['Support PIN: (click to show)']));
    if (result.pinAvailable) {
      await page.waitForFunction(() => {
        const label = accountLabels['Support PIN: (click to show)'];
        return label && performance.now() - label.time < 150;
      });
      await click(page, await page.evaluate(() => accountLabels['Support PIN: (click to show)']));
      result.revealed = await until(page, current => current?.pinRevealed, 'PIN reveal');
      await page.waitForFunction(() => {
        const label = accountLabels['revealed-support-pin'];
        return label && performance.now() - label.time < 150;
      });
      await click(page, await page.evaluate(() => accountLabels['revealed-support-pin']));
      result.hidden = await until(page, current => current && !current.pinRevealed, 'PIN hide');
    }
    await page.waitForTimeout(60);
    await page.screenshot({ path: path.join(output, `${name}-hidden.png`) });

    const scale = (await state(page)).scale / device.deviceScaleFactor;
    await click(page, await page.evaluate(({ scale, headerHeight, side }) => ({
      x: accountPanel.x + accountPanel.width - (14 + side / 2) * scale,
      y: accountPanel.y + headerHeight * scale / 2,
    }), { scale, headerHeight: result.opened.headerHeight,
      side: device.isMobile ? 50 : 25 }));
    result.closed = await until(page, current =>
      current?.page === 0 && current.alpha < 0.0001, 'Account close');
    await click(page, await logical(82.5, 32.5));
    result.reopened = await until(page, current =>
      current?.page === 2 && current.alpha > 0.99, 'Account reopen');
    assert.equal(result.reopened.pinRevealed, false);
    assert.equal(result.reopened.scroll, 0);
    await page.setViewportSize({
      width: device.viewport.width - 20, height: device.viewport.height,
    });
    await page.waitForTimeout(150);
    result.resized = await state(page);
    assert.equal(result.resized.page, 2);
    assert.equal(result.resized.rendered, true);
    assert.equal(result.resized.headerHeight, result.opened.headerHeight);
    assert.equal(result.resized.readyChecked, false);
    await page.screenshot({ path: path.join(output, `${name}-resized.png`) });
    assert.deepEqual(result.errors, []);
    assert.deepEqual(result.external, []);
    assert.deepEqual([...new Set(result.scripts)], ['/client.mjs']);
    await page.evaluate(() => homeClient.dispose());
  } catch (error) {
    result.lastState = await state(page).catch(() => null);
    // Never retain a screenshot while the temporary account's PIN is revealed.
    if (!result.lastState?.pinRevealed)
      await page.screenshot({ path: path.join(output, `${name}-failure.png`) }).catch(() => {});
    throw error;
  } finally {
    await context.close();
  }
}

try {
  host = await startHomeServer({ candidate,
    ...(values.native ? { nativeBinary: path.resolve(root, values.native) } : {}) });
  browser = await launchBrowser();
  for (const device of [
    { name: 'desktop', viewport: { width: 1280, height: 720 }, deviceScaleFactor: 1 },
    { name: 'desktop-dpr2', viewport: { width: 1280, height: 720 }, deviceScaleFactor: 2 },
    { name: 'short-desktop', viewport: { width: 1280, height: 360 },
      deviceScaleFactor: 1 },
    { name: 'desktop-touch', viewport: { width: 1280, height: 720 },
      deviceScaleFactor: 1, hasTouch: true },
    { name: 'phone', viewport: { width: 390, height: 844 }, deviceScaleFactor: 3,
      isMobile: true, hasTouch: true,
      userAgent: 'Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) Mobile' },
  ]) await check(device);
} catch (error) {
  failure = error;
} finally {
  await browser?.close();
  await host?.close();
  await fs.writeFile(path.join(output, 'report.json'), `${JSON.stringify({
    schema: 'florr.client-home-account-browser-check/1',
    wasmSha256: manifest.wasm.sha256, jsSha256: manifest.js.sha256,
    originalPageEquivalent: false, homepageComplete: false,
    providerNavigationExercised: false, readyClicked: false,
    results, failure: failure?.stack ?? null,
  }, null, 2)}\n`);
}
if (failure) throw failure;
console.log(`Verified natural Account operations: ${results.length} viewports.`);
console.log(`Report: ${path.join(output, 'report.json')}`);

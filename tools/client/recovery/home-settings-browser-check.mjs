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
  out: { type: 'string', default: 'reports/client/home-settings' },
  'native-timeout-ms': { type: 'string', default: '15000' },
} });
assert(values.candidate, '--candidate is required');
const candidate = path.resolve(root, values.candidate);
const output = path.resolve(root, values.out);
await fs.mkdir(output, { recursive: true });
const manifest = JSON.parse(await fs.readFile(
  path.join(candidate, 'manifest.json'), 'utf8'));
const results = [];
const touchPages = new WeakSet();
let browser;
let host;
let failure;

async function until(read, predicate, description) {
  const deadline = Date.now() + 15000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 40));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
}

function observe() {
  globalThis.homeLabels = {};
  globalThis.openedUrls = [];
  globalThis.homeSocketCount = 0;
  const NativeWebSocket = WebSocket;
  globalThis.WebSocket = class ObservedWebSocket extends NativeWebSocket {
    constructor(...args) { super(...args); ++globalThis.homeSocketCount; }
  };
  const fillText = CanvasRenderingContext2D.prototype.fillText;
  CanvasRenderingContext2D.prototype.fillText = function(text, x, y, ...rest) {
    if (this.canvas.id === 'canvas') {
      const transform = this.getTransform();
      const metrics = this.measureText(text);
      const centerX = x + (this.textAlign === 'left' ? metrics.width / 2 : 0);
      const centerY = y +
        (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) / 2;
      const point = transform.transformPoint({ x: centerX, y: centerY });
      globalThis.homeLabels[text] = {
        x: point.x * this.canvas.clientWidth / this.canvas.width,
        y: point.y * this.canvas.clientHeight / this.canvas.height,
        width: metrics.width * Math.hypot(transform.a, transform.b) /
          (this.canvas.width / this.canvas.clientWidth),
      };
    }
    return fillText.call(this, text, x, y, ...rest);
  };
  globalThis.open = url => {
    globalThis.openedUrls.push(String(url));
    return { focus() {} };
  };
}

async function readClient(page) {
  return page.evaluate(() => {
    if (globalThis.homeClientError) throw new Error(globalThis.homeClientError);
    return globalThis.homeClient?.snapshot() ?? null;
  });
}

async function toScreen(page, point) {
  return page.evaluate(point => {
    const canvas = document.getElementById('canvas');
    const bounds = canvas.getBoundingClientRect();
    return canvas.dataset.fakeLandscape === 'true'
      ? { x: bounds.left + bounds.width - point.y, y: bounds.top + point.x }
      : { x: bounds.left + point.x, y: bounds.top + point.y };
  }, point);
}

async function clickVisual(page, point) {
  const screen = await toScreen(page, point);
  if (touchPages.has(page)) {
    const touch = await page.context().newCDPSession(page);
    try {
      await touch.send('Input.dispatchTouchEvent', {
        type: 'touchStart', touchPoints: [{ id: 84, ...screen }],
      });
      await page.waitForTimeout(45);
      await touch.send('Input.dispatchTouchEvent', {
        type: 'touchEnd', touchPoints: [],
      });
    } finally {
      await touch.detach();
    }
    return;
  }
  await page.mouse.move(screen.x, screen.y);
  await page.mouse.down();
  await page.waitForTimeout(45);
  await page.mouse.up();
}

async function labelPoint(page, text) {
  const point = await page.evaluate(text => globalThis.homeLabels?.[text], text);
  assert(point, `Missing rendered label: ${text}`);
  assert(Number.isFinite(point.x) && Number.isFinite(point.y), `Invalid label: ${text}`);
  return point;
}

async function clickLabel(page, text) {
  await clickVisual(page, await labelPoint(page, text));
}

async function scrollVisual(page, start, end, touchInput) {
  const from = await toScreen(page, start);
  const to = await toScreen(page, end);
  if (!touchInput) {
    await page.mouse.move(from.x, from.y);
    await page.mouse.wheel(0, 120);
    return;
  }
  const touch = await page.context().newCDPSession(page);
  try {
    await touch.send('Input.dispatchTouchEvent', {
      type: 'touchStart', touchPoints: [{id: 83, ...from}],
    });
    await page.waitForTimeout(40);
    for (let step = 1; step <= 8; ++step) {
      const amount = step / 8;
      await touch.send('Input.dispatchTouchEvent', {
        type: 'touchMove',
        touchPoints: [{id: 83, x: from.x + (to.x - from.x) * amount,
          y: from.y + (to.y - from.y) * amount}],
      });
      await page.waitForTimeout(24);
    }
    await touch.send('Input.dispatchTouchEvent', {
      type: 'touchEnd', touchPoints: [],
    });
  } finally {
    await touch.detach();
  }
}

async function readPixels(page) {
  const pixels = await page.evaluate(() => {
    const canvas = document.getElementById('canvas');
    const data = canvas.getContext('2d').getImageData(
      0, 0, canvas.width, canvas.height).data;
    let opaque = 0;
    let nonwhite = 0;
    for (let index = 0; index < data.length; index += 4) {
      if (data[index + 3]) ++opaque;
      if (data[index] !== 255 || data[index + 1] !== 255 ||
          data[index + 2] !== 255) ++nonwhite;
    }
    return { opaque, nonwhite, total: canvas.width * canvas.height };
  });
  assert.equal(pixels.opaque, pixels.total);
  assert(pixels.nonwhite > pixels.total / 2);
  return pixels;
}

async function selectGuest(page, label = 'Play as guest') {
  await page.waitForFunction(label => globalThis.homeLabels?.[label], label);
  await clickLabel(page, label);
}

async function checkDevice(device, nativeMode) {
  const { name, ...options } = device;
  const context = await browser.newContext({ ...options, locale: 'en-US',
    serviceWorkers: 'block' });
  const errors = [];
  const external = [];
  const result = { device, nativeMode, errors, external };
  results.push(result);
  await context.addInitScript(observe);
  await context.route('**/*', async route => {
    const url = new URL(route.request().url());
    if (url.origin === new URL(host.url).origin) await route.continue();
    else {
      external.push(url.origin);
      await route.abort('blockedbyclient');
    }
  });
  const page = await context.newPage();
  if (device.hasTouch) touchPages.add(page);
  page.on('pageerror', error => errors.push(String(error)));
  page.on('console', message => {
    if (message.type() === 'error') errors.push(message.text());
  });
  try {
    await page.goto(host.url, { waitUntil: 'domcontentloaded' });
    await until(() => readClient(page),
      state => state?.hasConnectionToken && state.snapshotReceived &&
        state.nativeTick > 0, 'Native Hello');
    await selectGuest(page);
    if (nativeMode) {
      result.selected = await until(() => readClient(page), state =>
        state?.guestSelected && state.hasAccountData && state.profileReady &&
        state.initializeReceived && state.requestAck > 0 &&
        state.settingsInitialized, 'Guest profile and settings initialization');
      result.acceptanceAck = result.selected.requestAck;
    } else {
      result.selected = await until(() => readClient(page), state =>
        state?.identityAction === 3, 'Guest local selection');
    }

    await page.keyboard.press('Escape');
    result.opened = await until(() => readClient(page), state =>
      state?.page === 1 && state.settingsPageRendered &&
      state.settingsPanelAlpha > 0.99, 'Settings reveal');
    await page.waitForTimeout(220);
    result.game = await readClient(page);
    result.pixels = await readPixels(page);
    await page.screenshot({ path: path.join(output, `${name}-game.png`) });

    if (nativeMode) {
      const label = await labelPoint(page, 'Equip drops');
      const before = result.opened.requestAck;
      assert(result.opened.settingsEquipDrops);
      await clickVisual(page, {
        x: label.x - label.width * 0.5 - 22.5,
        y: label.y,
      });
      const changed = await until(() => readClient(page), state =>
        state?.settingsEquipDrops === false && state.settingsDirty === false &&
        state.requestAck > before, 'Settings command round trip');
      result.checkbox = { before, after: changed.requestAck,
        enabled: changed.settingsEquipDrops };
      await clickVisual(page, {
        x: label.x - label.width * 0.5 - 22.5,
        y: label.y,
      });
      const restored = await until(() => readClient(page), state =>
        state?.settingsEquipDrops === true && state.settingsDirty === false &&
        state.requestAck > changed.requestAck, 'Settings restore round trip');
      result.checkbox.restoredAck = restored.requestAck;
    }

    await clickLabel(page, 'Graphics');
    result.graphics = await until(() => readClient(page), state =>
      state?.settingsTab === 1, 'Graphics tab');
    await page.waitForTimeout(120);
    await page.screenshot({ path: path.join(output, `${name}-graphics.png`) });
    await clickLabel(page, 'High');
    result.dropdownOpen = await until(() => readClient(page), state =>
      state?.settingsDropdownOpen === true, 'Quality popup');
    await page.waitForTimeout(100);
    await page.screenshot({ path: path.join(output, `${name}-quality-open.png`) });
    if (!device.hasTouch) {
      await clickLabel(page, 'High');
      result.dropdownToggleClosed = await until(() => readClient(page), state =>
        state?.settingsDropdownOpen === false, 'Repeated control press dismisses popup');
      await clickLabel(page, 'High');
      await until(() => readClient(page), state =>
        state?.settingsDropdownOpen === true, 'Quality popup reopened');
      await page.keyboard.press('ArrowDown');
      const previous = (await readClient(page)).frames;
      await page.waitForFunction(previous =>
        globalThis.homeClient.snapshot().frames >= previous + 2, previous);
      await page.keyboard.press('Enter');
    } else {
      await clickLabel(page, 'Low');
    }
    result.quality = await until(() => readClient(page), state =>
      state?.settingsDropdownOpen === false &&
      state.settingsPreferencesQuality === 0 &&
      state.settingsPreferencesDirty === false, 'Quality preference saved');
    result.qualityInput = device.hasTouch ? 'trusted-touch-row-press' : 'focused-arrow-enter';
    result.localStorage = await page.evaluate(() => localStorage.florrio_settings);
    assert.equal(result.localStorage, 'AAAAgD8BAA==');

    await clickLabel(page, 'Game');
    result.gameAgain = await until(() => readClient(page), state =>
      state?.settingsTab === 0, 'Game tab after popup');
    if (nativeMode) {
      const socketsBefore = await page.evaluate(() => globalThis.homeSocketCount);
      await clickLabel(page, 'Automatic');
      await until(() => readClient(page), state =>
        state?.settingsDropdownOpen === true, 'Realm popup');
      await clickLabel(page, 'Romeo (EU)');
      result.realm = await until(() => readClient(page), state =>
        state?.settingsPreferencesRealm === 'vultr-frankfurt' &&
        state.settingsRealmPrepared === 'vultr-frankfurt' &&
        state.settingsRealmReconnectRequested && state.profileReady &&
        state.settingsInitialized && state.snapshotReceived &&
        state.socketPhase === 2, 'Realm reconnect');
      await page.waitForTimeout(220);
      const socketsAfter = await page.evaluate(() => globalThis.homeSocketCount);
      assert(socketsAfter > socketsBefore,
        `Realm reconnect did not replace socket: ${socketsBefore} -> ${socketsAfter}`);
      result.realmSockets = { before: socketsBefore, after: socketsAfter };
      result.realmStorage = await page.evaluate(() => localStorage.florrio_realm);
      assert.equal(result.realmStorage, 'vultr-frankfurt');
    }

    await clickLabel(page, 'Credits');
    result.credits = await until(() => readClient(page), state =>
      state?.settingsTab === 3, 'Credits tab');
    await page.waitForTimeout(180);
    const scrollAnchor = await labelPoint(page, 'Made by Matheus Valadares');
    for (let attempt = 0; attempt < 10; ++attempt) {
      if (await page.evaluate(() => Boolean(globalThis.homeLabels['Privacy Policy'])))
        break;
      await scrollVisual(page, scrollAnchor,
        { x: scrollAnchor.x, y: scrollAnchor.y - 120 }, device.hasTouch);
      await page.waitForTimeout(220);
    }
    await page.screenshot({ path: path.join(output, `${name}-credits.png`) });
    await clickLabel(page, 'Privacy Policy');
    await page.waitForTimeout(80);
    result.openedUrls = await page.evaluate(() => globalThis.openedUrls);
    assert.deepEqual(result.openedUrls, ['pp.txt']);

    await page.keyboard.press('Escape');
    result.closed = await until(() => readClient(page), state =>
      state?.page === 0 && !state.settingsPageRendered, 'Settings dismiss');
    await page.waitForTimeout(180);
    if (name === 'desktop') {
      await page.evaluate(() => { globalThis.openedUrls = []; });
      await clickVisual(page, { x: 139, y: 20 });
      await page.waitForTimeout(100);
      result.toolbarDiscordUrl = await page.evaluate(() => globalThis.openedUrls);
      assert.deepEqual(result.toolbarDiscordUrl,
        ['https://discord.com/invite/TRMtDSE']);
    }
    assert.deepEqual(errors, []);
    assert.deepEqual(external, []);
  } catch (error) {
    await page.screenshot({
      path: path.join(output, `${name}-failure.png`),
    }).catch(() => {});
    result.lastClient = await readClient(page).catch(() => null);
    throw error;
  } finally {
    await context.close();
  }
}

async function checkChineseToolbarLinks(nativeMode) {
  const context = await browser.newContext({ viewport: { width: 1280, height: 720 },
    locale: 'zh-CN', serviceWorkers: 'block' });
  const errors = [];
  const result = { locale: 'zh-CN', errors };
  await context.addInitScript(observe);
  await context.route('**/*', async route => {
    const url = new URL(route.request().url());
    if (url.origin === new URL(host.url).origin) await route.continue();
    else await route.abort('blockedbyclient');
  });
  const page = await context.newPage();
  page.on('pageerror', error => errors.push(String(error)));
  page.on('console', message => {
    if (message.type() === 'error') errors.push(message.text());
  });
  try {
    await page.goto(host.url, { waitUntil: 'domcontentloaded' });
    await until(() => readClient(page),
      state => state?.hasConnectionToken && state.snapshotReceived &&
        state.nativeTick > 0, 'Chinese locale native Hello');
    await selectGuest(page, '以游客身份游玩');
    if (nativeMode) {
      await until(() => readClient(page), state =>
        state?.guestSelected && state.profileReady && state.requestAck > 0 &&
        state.settingsInitialized, 'Chinese locale profile');
    } else {
      await until(() => readClient(page), state =>
        state?.identityAction === 3, 'Chinese locale Guest selection');
    }
    await page.waitForTimeout(800);
    await clickVisual(page, { x: 139, y: 20 });
    await page.waitForTimeout(80);
    await clickVisual(page, { x: 177, y: 20 });
    await page.waitForTimeout(80);
    result.openedUrls = await page.evaluate(() => globalThis.openedUrls);
    assert.deepEqual(result.openedUrls, [
      'https://discord.com/invite/TRMtDSE',
      'https://qm.qq.com/q/5dMiUwLocg',
    ]);
    assert.deepEqual(errors, []);
  } finally {
    await context.close();
  }
  return result;
}

try {
  host = await startHomeServer({ candidate,
    ...(values.native ? { nativeBinary: path.resolve(root, values.native) } : {}),
    startupTimeoutMs: Number(values['native-timeout-ms']) });
  browser = await launchBrowser();
  const devices = [
    { name: 'desktop', viewport: { width: 1280, height: 720 },
      deviceScaleFactor: 1 },
    { name: 'desktop-dpr2', viewport: { width: 1280, height: 720 },
      deviceScaleFactor: 2 },
    { name: 'phone', viewport: { width: 390, height: 844 },
      deviceScaleFactor: 3, isMobile: true, hasTouch: true,
      userAgent: 'Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) Mobile' },
  ];
  for (const device of devices) await checkDevice(device, Boolean(values.native));
  results.push(await checkChineseToolbarLinks(Boolean(values.native)));
} catch (error) {
  failure = String(error);
  throw error;
} finally {
  await browser?.close();
  await host?.close();
  await fs.writeFile(path.join(output, 'report.json'), `${JSON.stringify({
    schema: 'florr.client-home-settings-browser-check/1',
    homepageComplete: false,
    settingsComplete: false,
    wasmSha256: manifest.wasm.sha256,
    jsSha256: manifest.js.sha256,
    failure,
    results,
  }, null, 2)}\n`);
}
console.log(`Verified Settings route on ${results.length} viewports.`);
console.log(`Report: ${path.join(output, 'report.json')}`);

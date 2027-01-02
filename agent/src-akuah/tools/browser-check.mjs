import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdir, mkdtemp, readFile, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { parseArgs } from 'node:util';
import { fileURLToPath } from 'node:url';
import { startWorldHost } from '../../../tools/client/serve.mjs';
import { launchBrowser, observedPage, readRuntime } from '../../../tools/client/browser.mjs';
import { readNativeUi, skipNativePasskey } from '../../../tools/client/native-ui.mjs';
import {
  readWorld, waitWorld, waitVisibleWorld,
} from '../../../tools/client/world-observation.mjs';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const { values } = parseArgs({
  options: {
    'client-dir': { type: 'string', default: 'agent/src-akuah/build/rebuilt' },
    'output-dir': { type: 'string', default: 'reports/client/akuah-browser' },
    'baseline-report': { type: 'string' },
    'enter-game': { type: 'boolean', default: false },
  },
});
const clientDirectory = path.resolve(root, values['client-dir']);
const output = path.resolve(root, values['output-dir']);
const temporary = await mkdtemp(path.join(os.tmpdir(), 'akuah-browser-'));
await mkdir(output, { recursive: true });

const digest = bytes => createHash('sha256').update(bytes).digest('hex');
const report = {
  schema: 'florr.akuah-browser-check/1',
  passed: false,
  clientDirectory,
  enterGame: values['enter-game'],
  boundary: 'Existing local endpoint adapter with the supplied JS/Wasm. Isolated browser context and temporary server database. Native input and read-only Canvas/memory observers; all nonlocal browser requests are blocked.',
  screenshots: [],
  errors: [],
};
let host;
let browser;
let observed;
let page;

function compactRuntime(runtime) {
  const events = runtime.observer.events;
  return {
    calledRun: runtime.calledRun,
    heapType: runtime.heapType,
    heapBytes: runtime.heapBytes,
    exports: runtime.exports,
    canvas: runtime.canvas,
    loading: runtime.loading,
    errorDialog: runtime.errorDialog,
    canvasDraws: runtime.observer.canvasDraws,
    connections: runtime.observer.connections,
    dropped: runtime.observer.dropped,
    labels: runtime.observer.labels,
    failures: events.filter(event => ['error', 'rejection'].includes(event.event)),
    frames: events.filter(event => event.event === 'frame').map(event => ({
      direction: event.direction, length: event.length, connection: event.connection,
    })),
  };
}

async function capture(name) {
  const runtime = compactRuntime(await readRuntime(page));
  const screenshot = `${name}.png`;
  await page.screenshot({ path: path.join(output, screenshot) });
  report.screenshots.push(screenshot);
  return { runtime, labels: await readNativeUi(page), world: await readWorld(page) };
}

async function waitLabel(text, timeout = 20000) {
  const deadline = Date.now() + timeout;
  do {
    const target = (await readNativeUi(page)).find(label => label.text === text);
    if (target) return target;
    const runtime = compactRuntime(await readRuntime(page));
    assert.deepEqual(runtime.failures, [], 'Browser runtime failed while awaiting a native label');
    await page.waitForTimeout(50);
  } while (Date.now() < deadline);
  throw new Error(`Native label did not render: ${text}`);
}

async function clickLabel(text) {
  const target = await waitLabel(text);
  await page.mouse.move(target.x, target.y);
  await page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await page.mouse.click(target.x, target.y, { delay: 60 });
}

function startupContract(result) {
  const { runtime } = result;
  return {
    calledRun: runtime.calledRun,
    heapType: runtime.heapType,
    heapBytes: runtime.heapBytes,
    exports: runtime.exports,
    canvas: runtime.canvas,
    loading: runtime.loading,
    errorDialog: runtime.errorDialog,
    guestRendered: runtime.labels.includes('Play as guest'),
  };
}

try {
  report.assets = Object.fromEntries(await Promise.all(['client.js', 'client.wasm'].map(async name => {
    const bytes = await readFile(path.join(clientDirectory, name));
    return [name, { bytes: bytes.length, sha256: digest(bytes) }];
  })));
  host = await startWorldHost({
    clientDirectory,
    nativeBinary: path.join(root, 'build/world/native/world_host_dev'),
    database: path.join(temporary, 'guests.sqlite'),
  });
  report.adaptation = host.adaptation;
  browser = await launchBrowser();
  report.browser = browser.version();
  observed = await observedPage(browser, host.url);
  page = observed.page;
  await waitLabel('Play as guest');
  await page.waitForTimeout(300);
  report.startup = await capture('startup');
  const runtime = report.startup.runtime;
  assert.equal(runtime.calledRun, true);
  assert.equal(runtime.loading, false);
  assert.equal(runtime.errorDialog, false);
  assert(runtime.canvasDraws > 0, 'Original canvas did not draw');
  assert.deepEqual(runtime.failures, []);
  assert.deepEqual(observed.errors, []);

  if (values['baseline-report']) {
    const baseline = JSON.parse(await readFile(path.resolve(root, values['baseline-report']), 'utf8'));
    assert.equal(baseline.passed, true, 'Baseline report must be a passing run');
    assert.deepEqual(startupContract(report.startup), startupContract(baseline.startup),
      'Startup ABI/canvas contract differs from baseline');
    report.comparison = {
      baseline: path.resolve(root, values['baseline-report']),
      startupContract: 'equal',
      pixelEquality: 'not asserted: independently timed live browser runs',
    };
  }

  if (values['enter-game']) {
    await clickLabel('Play as guest');
    report.passkey = await skipNativePasskey(page);
    await waitWorld(page, world => world.mapType === 1 && world.mapAsset && world.viewFlags === 4,
      'title map after guest login');
    report.title = await capture('title');
    await clickLabel('Ready');
    await waitWorld(page, world => world.followedHandle === 32769 &&
      world.viewFlags === 0 && world.transform !== 0, 'authoritative player after Ready', 20000);
    const fadeDeadline = Date.now() + 20000;
    while (!(await page.evaluate(() => {
      const seen = window.__worldProbe.labelLastSeen;
      return performance.now() - (seen['florr.io'] ?? 0) > 300 &&
        performance.now() - (seen['Loading...'] ?? 0) > 300;
    }))) {
      assert(Date.now() < fadeDeadline, 'Original title/loading overlay did not finish fading');
      await page.waitForTimeout(50);
    }
    report.scene = await waitVisibleWorld(page, true, 20000);
    report.game = await capture('game');
    const response = await fetch(host.url + 'world/test/state');
    assert.equal(response.status, 200);
    const state = await response.json();
    const session = state.connections.find(item =>
      item.kind === 'game' && item.session.identified)?.session;
    assert(session, 'No identified game session reached the local server');
    report.session = {
      playing: session.playing,
      requestAck: session.requestAck,
      unsupportedTypes: session.unsupportedTypes,
    };
    assert.equal(session.playing, true);
    assert(session.requestAck >= 1, 'Ready request was not acknowledged by the server');
    assert.equal(session.unsupportedTypes, 0);
    assert.deepEqual(report.game.runtime.failures, []);
  }

  report.errors = observed.errors;
  report.blockedExternalRequests = observed.external;
  assert.deepEqual(report.errors, []);
  report.passed = true;
} catch (error) {
  report.failure = { message: error.message, stack: error.stack };
  page ??= browser?.contexts().at(-1)?.pages().at(-1);
  if (page && !page.isClosed()) {
    try {
      report.failureState = await capture('failure');
    } catch (captureError) {
      report.failureCaptureError = captureError.message;
    }
  }
  report.errors = observed?.errors ?? [];
  report.blockedExternalRequests = observed?.external ?? [];
  process.exitCode = 1;
} finally {
  await browser?.close();
  if (host) {
    report.nativeLog = host.nativeLog;
    await host.close();
  }
  await rm(temporary, { recursive: true, force: true });
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
}

console.log(`${report.passed ? 'PASS' : 'FAIL'} ${path.join(output, 'report.json')}`);

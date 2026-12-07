import { buildHash, codec, transport } from './protocol.mjs';
import { codecLayout } from './runtime-layout.mjs';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtemp, mkdir, readFile, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { createHash } from 'node:crypto';
import { parseArgs } from 'node:util';
import { root, verifyReference } from './verify.mjs';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage, readRuntime } from './browser.mjs';
import { runReconnectCase, decodeObservedFrames } from './reconnect-test.mjs';
import { w2Cases } from './w2-cases.mjs';
import { w3Cases } from './w3-cases.mjs';
import { readWorld, readWorldScene, waitWorld, waitVisibleWorld } from './world-observation.mjs';
import { readNativeUi } from './native-ui.mjs';

const { values } = parseArgs({
  options: {
    case: { type: 'string', default: 'W1-*' },
    output: { type: 'string', default: 'reports/local/w1-browser' },
  },
});
const output = path.resolve(root, values.output);
await mkdir(output, { recursive: true });
const manifest = await verifyReference();
const temporary = await mkdtemp(path.join(tmpdir(), 'world-browser-'));
const protocolRegistry = JSON.parse(
  await readFile(path.join(root, 'docs/protocol/messages.json'), 'utf8'),
);
assert.equal(protocolRegistry.buildHash, manifest.buildHash,
  'Browser acceptance registry must match the selected frozen client');
const report = {
  schemaVersion: 1,
  status: 'failed',
  timestamp: new Date().toISOString(),
  buildHash: manifest.buildHash,
  manifestSha256: createHash('sha256')
    .update(await readFile(path.join(root, 'reference/client-manifest.json')))
    .digest('hex'),
  node: process.version,
  cases: [],
  // File identity and the protocol-level acceptance lists come from the frozen
  // snapshot and the registry the implementation cites, so a passing report
  // cannot silently drift from the documented recovery and unknown lists.
  reference: {
    fileCount: manifest.files.length,
    servedFiles: manifest.files.filter((f) => f.serveAt).length,
    wasmSha256: manifest.files.find((f) => f.path.endsWith('client.wasm'))?.sha256 ?? null,
  },
  release: protocolRegistry.releaseStatus,
};
const browser = await launchBrowser();
report.browser = browser.version();
const devBinary = path.join(root, 'build/world/native/world_host_dev');
let host;

async function waitFor(page, predicate, description, timeout = 10000) {
  const deadline = Date.now() + timeout;
  while (!(await page.evaluate(predicate))) {
    if (Date.now() >= deadline) throw new Error(`Timed out: ${description}`);
    await new Promise((resolve) => setTimeout(resolve, 50));
  }
}
async function guest(observed) {
  await observed.page.waitForTimeout(800);
  const connected = await observed.page.evaluate(() =>
    window.__worldProbe.events.some(
      (event) => event.event === 'socket-create' && event.url.endsWith('/world/socket/world-map-0'),
    ),
  );
  if (!connected) await observed.page.mouse.click(640, 397);
  return connected;
}
// The original title layout moves Ready when its map selector or nickname hint
// changes. Click the current label drawn by the native canvas.
async function ready(observed, handle = 32769) {
  await waitFor(
    observed.page,
    () => {
      const seen = window.__worldProbe.labelLastSeen.Ready;
      return Boolean(seen) && performance.now() - seen < 300;
    },
    'original start page Ready',
  );
  // The original start page and the Ready hit target race the canvas resize on
  // a fresh context. Retry the real button click through the original UI.
  for (let attempt = 0; attempt < 5; ++attempt) {
    const target = (await readNativeUi(observed.page)).find((label) => label.text === 'Ready');
    assert.ok(target, 'Original canvas did not draw a Ready target');
    await observed.page.mouse.move(target.x, target.y);
    await observed.page.evaluate(() => new Promise((resolve) =>
      requestAnimationFrame(() => requestAnimationFrame(resolve))));
    await observed.page.mouse.click(target.x, target.y, { delay: 60 });
    try {
      await waitWorld(
        observed.page,
        (world) => world.followedHandle === handle && world.viewFlags === 0,
        'original Ready transition',
        1200,
      );
      return;
    } catch {}
  }
  throw new Error('Original Ready button did not enter the world after 5 clicks');
}
async function nativeSession() {
  const state = await (await fetch(host.url + 'world/test/state')).json();
  const connection = state.connections.find(
    (item) => item.kind === 'game' && item.session.identified,
  );
  return { state, session: connection?.session ?? null };
}
async function pauseProjectionFixtures(name) {
  // These W1 cases commit individual controlled projections. Drain the normal
  // world's pending delta before entering that fixture so its larger entity
  // backlog cannot consume the small fixture replay budget.
  const response = await fetch(host.url + 'world/test/clock?mode=manual', { method: 'POST' });
  assert.equal(response.status, 200, 'Pause the natural world for controlled projections');
  const deadline = Date.now() + 5000;
  let current;
  do {
    current = await nativeSession();
    if (current.session?.pendingProjections === 0 &&
        current.session.confirmedTick >= current.session.lastProjectionTick) {
      await writeFile(path.join(output, `${name}-fixture-preparation.json`),
        JSON.stringify(current, null, 2) + '\n');
      return;
    }
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  assert.fail(`Natural projection did not drain before W1 fixture: ${JSON.stringify(current?.session)}`);
}
async function capture(observed, name) {
  const runtime = await readRuntime(observed.page);
  const screenshot = `${name}.png`;
  await observed.page.screenshot({ path: path.join(output, screenshot) });
  const evidence = {
    runtime,
    external: observed.external,
    errors: observed.errors,
    requests: observed.requests,
    network: await observed.page.evaluate(() => window.__worldNetworkLog ?? []),
    screenshot,
  };
  await writeFile(path.join(output, `${name}.json`), JSON.stringify(evidence, null, 2) + '\n');
  assert.deepEqual(observed.errors, [], 'Original runtime errors');
  assert.deepEqual(
    runtime.observer.events.filter((event) => ['error', 'rejection'].includes(event.event)),
    [],
    'Original runtime reported a swallowed main-loop failure',
  );
  assert.deepEqual(observed.external, [], 'Unexpected external requests');
  assert.equal(runtime.observer.dropped, 0, 'Observation buffer overflow');
  assert.equal(runtime.errorDialog, false, 'Original error dialog is visible');
  return evidence;
}
const cases = {
  ...w3Cases({
    browser,
    output,
    temporary,
    devBinary,
    startHost: startWorldHost,
    setHost: (value) => {
      host = value;
    },
    capture,
    guest,
    ready,
  }),
  ...w2Cases({
    browser,
    output,
    temporary,
    devBinary,
    startHost: startWorldHost,
    setHost: (value) => {
      host = value;
    },
    capture,
    guest,
    ready,
  }),
  async 'W1-boot'() {
    host = await startWorldHost({ staticOnly: true });
    const observed = await observedPage(browser, host.url);
    try {
      await waitFor(
        observed.page,
        () => window.__worldProbe.labels.includes('Play as guest'),
        'original login',
      );
      await observed.page.waitForTimeout(700);
      const evidence = await capture(observed, 'W1-boot');
      assert.equal(evidence.runtime.loading, false);
      assert.equal(evidence.runtime.observer.connections, 0);
    } finally {
      await observed.context.close();
    }
  },
  async 'W1-start'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'start.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    try {
      await guest(observed);
      const start = await waitWorld(
        observed.page,
        (world) => world.mapType === 1 && world.mapAsset && world.viewFlags === 4,
        'original start page',
      );
      assert.equal(start.transform, 0, 'Start page must not install the local player');
      assert.equal(start.followedEntity, 0, 'Start page must not follow a player');
      await waitFor(
        observed.page,
        () => {
          const seen = window.__worldProbe.labelLastSeen.Ready;
          return Boolean(seen) && performance.now() - seen < 300;
        },
        'original start page Ready label',
      );
      await capture(observed, 'W1-start-page');
      const labels = await observed.page.evaluate(() => window.__worldProbe.labelLastSeen);
      assert.ok(labels.Ready && labels.Garden, 'Start page did not draw Ready/Garden');
      await ready(observed);
      const spawned = await waitWorld(
        observed.page,
        (world) =>
          world.handle === 32769 &&
          world.followedHandle === 32769 &&
          world.viewFlags === 0 &&
          world.mapType === 1 &&
          world.now - world.lastDraw < 400,
        'original world after Ready',
      );
      assert.equal(spawned.transform !== 0, true, 'Ready did not install the player transform');
      await waitVisibleWorld(observed.page);
      await waitFor(
        observed.page,
        () => {
          const seen = window.__worldProbe.labelLastSeen;
          return (
            performance.now() - (seen['florr.io'] ?? 0) > 300 &&
            performance.now() - (seen['Loading...'] ?? 0) > 300
          );
        },
        'original title fade after Ready',
      );
      await capture(observed, 'W1-start-spawn');
      const notice = await fetch(host.url + 'world/test/notice', { method: 'POST' });
      assert.equal(notice.status, 200, 'Development notice fixture was not delivered');
      assert.ok((await notice.json()).delivered >= 1, 'Notice reached no publisher');
      await waitFor(
        observed.page,
        () => window.__worldProbe.labels.includes('W1 local notice fixture'),
        'original system-message UI',
      );
      await capture(observed, 'W1-start-notice');
      const native = await (await fetch(host.url + 'world/test/state')).json();
      const session = native.connections.find(
        (item) => item.kind === 'game' && item.session.identified,
      ).session;
      assert.equal(session.playing, true, 'Ready did not enter the authoritative world');
      assert.ok(session.requestAck >= 1, 'Ready request was not acknowledged');
      assert.deepEqual(
        (await readRuntime(observed.page)).observer.events.filter((event) =>
          ['error', 'rejection'].includes(event.event),
        ),
        [],
        'Start/Ready flow reported a client-side error',
      );
    } finally {
      await observed.context.close();
    }
  },
  async 'W1-chat'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'chat.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    try {
      await guest(observed);
      await ready(observed);
      await waitVisibleWorld(observed.page);
      await observed.page.mouse.move(640, 450);
      const before = (await nativeSession()).session;
      await observed.page.keyboard.press('Enter');
      await observed.page.keyboard.type('hello');
      await observed.page.keyboard.press('Enter');
      const deadline = Date.now() + 10000;
      let delivered;
      do {
        delivered = (await nativeSession()).session;
        if (delivered.requestAck > before.requestAck && delivered.unsupportedTypes === 0) break;
        await observed.page.waitForTimeout(80);
      } while (Date.now() < deadline);
      assert.ok(
        delivered.requestAck > before.requestAck,
        `Chat submission was not acknowledged: ${JSON.stringify({ before, delivered })}`,
      );
      assert.equal(delivered.unsupportedTypes, 0, 'Ordinary chat emitted unsupported feedback');
      assert.ok(
        !(await observed.page.evaluate(() =>
          window.__worldProbe.labels.some((label) =>
            label.includes('this action is not available yet'),
          ),
        )),
        'Ordinary chat displayed the unsupported-action notice',
      );

      // Chat used to stop the cumulative reliable ACK at chat command. Real
      // movement after closing the chat box proves later input records
      // continue through the same queue.
      await observed.page.mouse.move(1120, 450);
      const moveDeadline = Date.now() + 10000;
      let moved;
      do {
        moved = (await nativeSession()).session;
        if (moved.bodyX > delivered.bodyX + 5) break;
        await observed.page.waitForTimeout(80);
      } while (Date.now() < moveDeadline);
      assert.ok(moved.bodyX > delivered.bodyX + 5, 'Movement stalled after chat submission');
      assert.equal(moved.unsupportedTypes, 0, 'Post-chat input emitted unsupported feedback');
      await capture(observed, 'W1-chat');
    } finally {
      await observed.context.close();
    }
  },
  async 'W1-idle'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'idle.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    try {
      await guest(observed);
      await ready(observed);
      await waitVisibleWorld(observed.page);
      // This W1 regression measures the long-lived protocol queue. Natural
      // combat is covered by W2/W3 and can correctly kill an idle flower.
      const arranged = await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
      assert.equal(arranged.status, 200);
      await observed.page.waitForTimeout(150);
      await observed.page.mouse.move(640, 450);
      await observed.page.mouse.move(1120, 450);
      await observed.page.waitForTimeout(900);
      await observed.page.mouse.move(640, 450);
      await observed.page.waitForTimeout(900);
      const before = (await nativeSession()).session;
      const deadline = Date.now() + 70000;
      let idle;
      do {
        idle = (await nativeSession()).session;
        if (idle.unsupportedTypes > 0) break;
        await observed.page.waitForTimeout(250);
      } while (Date.now() < deadline);
      assert.equal(idle.playerPhase, 1, 'Protocol idle fixture did not keep an alive flower');
      assert.equal(
        idle.unsupportedTypes,
        0,
        `Stationary rendering emitted unsupported feedback: ${JSON.stringify({
          before,
          idle,
        })}`,
      );
      assert.ok(
        idle.rendererStateRequests > before.rendererStateRequests,
        `Stationary rendering did not emit periodic command 1: ${JSON.stringify({
          before,
          idle,
        })}`,
      );
      assert.ok(
        idle.scaleTelemetryRequests > before.scaleTelemetryRequests,
        `Stationary rendering did not reach periodic telemetry: ${JSON.stringify({ before, idle })}`,
      );
      // The unsupported tail used to stop the cumulative ACK at command 1.
      // Movement after the idle period proves the same reliable queue remains live.
      await observed.page.mouse.move(1120, 450);
      const moveDeadline = Date.now() + 10000;
      let moved;
      do {
        moved = (await nativeSession()).session;
        if (moved.bodyX > idle.bodyX + 5) break;
        await observed.page.waitForTimeout(80);
      } while (Date.now() < moveDeadline);
      await writeFile(
        path.join(output, 'W1-idle-state.json'),
        JSON.stringify({ before, idle, moved, native: (await nativeSession()).state }, null, 2) +
          '\n',
      );
      await capture(observed, 'W1-idle');
      assert.ok(moved.bodyX > idle.bodyX + 5, 'Movement stalled after the idle period');
      assert.equal(moved.unsupportedTypes, 0, 'Post-idle input emitted unsupported feedback');
    } finally {
      await observed.context.close();
    }
  },
  async 'W1-identity'() {
    const database = path.join(temporary, 'identity.sqlite');
    host = await startWorldHost({ database, nativeBinary: devBinary });
    let observed = await observedPage(browser, host.url);
    let token, storageState;
    try {
      await guest(observed);
      await waitFor(
        observed.page,
        () => Boolean(localStorage.getItem('cp6_player_id')),
        'identity command',
      );
      const fresh = await capture(observed, 'W1-identity-new');
      token = fresh.runtime.localPlayerId;
      assert.match(token, /^[0-9a-f]{64}$/);
      storageState = await observed.context.storageState();
    } finally {
      await observed.context.close();
    }
    const port = Number(new URL(host.url).port);
    await host.close();
    host = await startWorldHost({ port, database, nativeBinary: devBinary });
    observed = await observedPage(browser, host.url, { storageState });
    try {
      await guest(observed);
      await waitFor(
        observed.page,
        () =>
          window.__worldProbe.events.some(
            (event) => event.direction === 'server-to-client' && event.length > 100,
          ),
        'restored profile',
      );
      const restored = await capture(observed, 'W1-identity-restored');
      assert.equal(restored.runtime.localPlayerId, token);
      const frames = restored.runtime.observer.events.filter(
        (e) => e.event === 'frame' && e.direction === 'client-to-server',
      );
      assert.ok(
        frames.some(
          (frame) =>
            frame.hex.startsWith('30') &&
            Buffer.from(frame.hex, 'hex').includes(Buffer.from(token)),
        ),
        'Original hello must carry the persisted token',
      );
      const state = await (await fetch(host.url + 'world/test/state')).json();
      // The original client opens more than one physical World socket; all of
      // them resume into one logical group whose single publisher owns the
      // ordered tick stream. Count groups, not sockets.
      const identified = state.connections.filter((c) => c.kind === 'game' && c.session.identified);
      assert.ok(identified.length >= 1, 'Restored client must identify a World session');
      assert.equal(
        new Set(identified.map((c) => c.session.group)).size,
        1,
        'Restored client must resume into exactly one logical World session',
      );
      assert.ok(
        identified.every((c) => c.session.physicalConnections === identified.length),
        'Every restored socket must report the same pooled physical connection count',
      );
    } finally {
      await observed.context.close();
    }
  },
  async 'W1-discovery-failure'() {
    for (const discovery of ['offline', 'empty']) {
      host = await startWorldHost({
        nativeBinary: devBinary,
        database: path.join(temporary, `${discovery}.sqlite`),
        discovery,
      });
      const observed = await observedPage(browser, host.url);
      try {
        await guest(observed);
        await observed.page.waitForTimeout(3500);
        const evidence = await capture(observed, `W1-discovery-${discovery}`);
        const status = await observed.page.locator('#local-network-status').innerText();
        assert.match(
          status,
          /connection unavailable.*retrying/i,
          'Discovery retry must have an understandable local shell status',
        );
        assert.ok(
          !evidence.runtime.observer.events.some((event) =>
            event.url?.endsWith('/world/socket/world-map-0'),
          ),
          'Failed discovery must not open a game socket',
        );
      } finally {
        await observed.context.close();
        await host.close();
      }
    }
  },
  async 'W1-reconnect'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'reconnect.sqlite'),
    });
    await runReconnectCase({ browser, host, output });
  },
  async 'W1-world'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'world.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    let navigations = 0;
    observed.page.on('framenavigated', (frame) => {
      if (frame === observed.page.mainFrame()) ++navigations;
    });
    const stages = [];
    try {
      await guest(observed);
      await ready(observed);
      await waitWorld(
        observed.page,
        (world) =>
          world.handle === 32769 &&
          world.appearance &&
          world.followedHandle === 32769 &&
          world.connectingAlpha < 0.0001 &&
          world.now - world.lastDraw < 400,
        'visible original world full',
      );
      const scene = await waitVisibleWorld(observed.page);
      await pauseProjectionFixtures('W1-world');
      stages.push({
        step: 'full',
        scene,
        world: await readWorld(observed.page),
        evidence: await capture(observed, 'W1-world-full'),
      });
      for (const step of ['delta', 'delete', 'reuse', 'old-delete', 'stale']) {
        const response = await fetch(host.url + `world/test/projection?step=${step}`, {
          method: 'POST',
        });
        assert.equal(response.status, 200, `Native ${step} projection`);
        const expected =
          step === 'delta'
            ? (world) => world.handle === 32769 && world.x === 20896 && world.y === 24400
            : step === 'delete'
              ? (world) => !world.followedEntity && !world.transform
              : (world) =>
                  world.handle === 65537 &&
                  world.x === 20616 &&
                  world.y === 24360 &&
                  world.followedHandle === 65537;
        await waitWorld(observed.page, expected, `original ${step} consumption`);
        await observed.page.waitForTimeout(300);
        const world = await readWorld(observed.page);
        const native = await (await fetch(host.url + 'world/test/state')).json();
        assert.ok(expected(world), `Original ${step} state did not remain stable`);
        const session = native.connections.find(
          (item) => item.kind === 'game' && item.session.identified,
        ).session;
        assert.ok(
          world.maxTick <= session.tick && world.maxTick > 0,
          'Client read a tick the server never sent',
        );
        const scene = await waitVisibleWorld(observed.page, step !== 'delete');
        stages.push({
          step,
          scene,
          world,
          native,
          evidence: await capture(observed, `W1-world-${step}`),
        });
      }
      // Controlled projection steps are complete. Restore the publisher clock
      // before checking that a resumed connection continues advancing ticks.
      const resumedClock = await fetch(host.url + 'world/test/clock?mode=realtime', {
        method: 'POST',
      });
      assert.equal(resumedClock.status, 200, 'Resume the clock after controlled projections');
      const beforeReconnect = await readWorld(observed.page);
      const identity = await observed.page.evaluate(() => localStorage.getItem('cp6_player_id'));
      const marker = await observed.page.evaluate(() => window.__worldProbe.events.length);
      const disconnected = await fetch(host.url + 'world/test/disconnect', { method: 'POST' });
      assert.equal(disconnected.status, 200);
      assert.ok((await disconnected.json()).closed >= 1);
      await waitFor(
        observed.page,
        () =>
          window.__worldProbe.events.some(
            (event) => event.event === 'socket-close' && event.code === 1000,
          ),
        'normal world socket close',
      );
      await waitWorld(
        observed.page,
        (world) =>
          world.maxTick >= beforeReconnect.maxTick + 5 &&
          world.handle === 65537 &&
          world.x === 20616 &&
          world.y === 24360 &&
          world.followedHandle === 65537 &&
          world.now - world.lastDraw < 400,
        'resumed original generation and position',
        20000,
      );
      const recoveredFrames = await decodeObservedFrames(observed.page);
      assert.ok(
        recoveredFrames.some(
          (frame) =>
            frame.sequence > marker &&
            frame.direction === 'client-to-server' &&
            frame.opcode === transport.resume_hello,
        ),
        'World recovery did not use the original resume handshake',
      );
      assert.ok(
        !recoveredFrames.some(
          (frame) =>
            frame.sequence > marker &&
            frame.direction === 'client-to-server' &&
            frame.opcode === transport.guest_hello,
        ),
        'World recovery restarted identification',
      );
      assert.equal(
        await observed.page.evaluate(() => localStorage.getItem('cp6_player_id')),
        identity,
      );
      const recoveredScene = await waitVisibleWorld(observed.page);
      stages.push({
        step: 'reconnect',
        scene: recoveredScene,
        world: await readWorld(observed.page),
        native: await (await fetch(host.url + 'world/test/state')).json(),
        evidence: await capture(observed, 'W1-world-reconnect'),
      });
      const final = stages.at(-1);
      assert.equal(final.world.visibleAmount, 255);
      assert.ok(final.world.now - final.world.lastDraw < 400, 'Original rendering stopped');
      assert.equal(navigations, 0, 'World lifecycle reloaded the original client');
    } finally {
      const finalWorld = await readWorld(observed.page);
      const finalRuntime = await readRuntime(observed.page);
      const frames = await decodeObservedFrames(observed.page);
      await writeFile(
        path.join(output, 'W1-world-stages.json'),
        JSON.stringify(
          { stages, navigations, finalWorld, finalRuntime, frames, nativeLog: host.nativeLog },
          null,
          2,
        ) + '\n',
      );
      await observed.context.close();
    }
  },
  async 'W1-unconfirmed'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'unconfirmed.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    const stages = [];
    let navigations = 0;
    observed.page.on('framenavigated', (frame) => {
      if (frame === observed.page.mainFrame()) ++navigations;
    });
    const readNative = async () => await (await fetch(host.url + 'world/test/state')).json();
    const identified = (native) =>
      native.connections.find((item) => item.kind === 'game' && item.session.identified)?.session;
    try {
      await guest(observed);
      await ready(observed);
      await waitVisibleWorld(observed.page);
      await pauseProjectionFixtures('W1-unconfirmed');
      const identity = await observed.page.evaluate(() => localStorage.getItem('cp6_player_id'));
      for (const step of ['delta', 'delete', 'reuse']) {
        const before = await readNative();
        const marker = await observed.page.evaluate(() => window.__worldProbe.events.length);
        const response = await fetch(
          host.url + `world/test/projection?step=${step}&delivery=disconnect`,
          { method: 'POST' },
        );
        assert.equal(response.status, 200, `Commit but drop ${step} before delivery`);
        const expected =
          step === 'delta'
            ? (world) =>
                world.handle === 32769 &&
                world.x === 20896 &&
                world.y === 24400 &&
                world.followedHandle === 32769
            : step === 'delete'
              ? (world) => !world.transform && !world.followedEntity
              : (world) =>
                  world.handle === 65537 &&
                  world.x === 20616 &&
                  world.y === 24360 &&
                  world.followedHandle === 65537;
        await waitWorld(
          observed.page,
          expected,
          `recover unconfirmed ${step} from the retained original state`,
          20000,
        );
        const scene = await waitVisibleWorld(observed.page, step !== 'delete');
        const after = await readNative(),
          session = identified(after);
        assert.ok(
          session.resyncCount > identified(before).resyncCount,
          'An unconfirmed projection was not resynchronized',
        );
        assert.ok(
          session.requestAck >= identified(before).requestAck,
          'Resume lost the reliable ACK',
        );
        assert.equal(
          session.acceptedRequests - session.inputRequests,
          identified(before).acceptedRequests - identified(before).inputRequests,
          'Resume reapplied a startup side effect',
        );
        const frames = await decodeObservedFrames(observed.page);
        assert.ok(
          frames.some(
            (frame) =>
              frame.sequence > marker &&
              frame.direction === 'client-to-server' &&
              frame.opcode === transport.resume_hello,
          ),
          'Unconfirmed recovery did not use the original resume writer',
        );
        assert.ok(
          !frames.some(
            (frame) =>
              frame.sequence > marker &&
              frame.direction === 'client-to-server' &&
              frame.opcode === transport.guest_hello,
          ),
          'Unconfirmed recovery restarted identity',
        );
        assert.equal(
          await observed.page.evaluate(() => localStorage.getItem('cp6_player_id')),
          identity,
        );
        stages.push({
          step,
          before,
          after,
          scene,
          world: await readWorld(observed.page),
          evidence: await capture(observed, `W1-unconfirmed-${step}`),
        });
      }
      assert.equal(navigations, 0, 'Recovery reloaded the original page');
    } finally {
      await writeFile(
        path.join(output, 'W1-unconfirmed-stages.json'),
        JSON.stringify(
          {
            stages,
            navigations,
            world: await readWorld(observed.page),
            frames: await decodeObservedFrames(observed.page),
            nativeLog: host.nativeLog,
          },
          null,
          2,
        ) + '\n',
      );
      await observed.context.close();
    }
  },
  async 'W1-rebuild'() {
    // A consumer that confirmed no tick may hold no world at all, so the resume
    // rebuilds it: delete every handle this world can own and reinstall the
    // projection. This proves that recovery path against the original renderer,
    // which crashed when a full world was re-added into a retained one.
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'rebuild.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    let navigations = 0;
    observed.page.on('framenavigated', (frame) => {
      if (frame === observed.page.mainFrame()) ++navigations;
    });
    const readNative = async () => await (await fetch(host.url + 'world/test/state')).json();
    const session = (native) =>
      native.connections.find((item) => item.kind === 'game' && item.session.identified)?.session;
    const stages = [];
    try {
      await guest(observed);
      await ready(observed);
      const initial = await waitVisibleWorld(observed.page);
      await pauseProjectionFixtures('W1-rebuild');
      const before = await readNative();
      const marker = await observed.page.evaluate(() => window.__worldProbe.events.length);
      const response = await fetch(
        host.url + 'world/test/projection?step=delta&delivery=disconnect&recovery=rebuild',
        { method: 'POST' },
      );
      assert.equal(
        response.status,
        200,
        'Commit but drop the delta before delivery with no confirmed tick',
      );
      await waitWorld(
        observed.page,
        (world) =>
          world.handle === 32769 &&
          world.x === 20896 &&
          world.y === 24400 &&
          world.followedHandle === 32769,
        'recover a full rebuild from unconfirmed state',
        20000,
      );
      const scene = await waitVisibleWorld(observed.page);
      const after = await readNative();
      assert.ok(
        session(after).fullResyncs > session(before).fullResyncs,
        'Full rebuild recovery was not used',
      );
      assert.ok(
        session(after).resyncCount > session(before).resyncCount,
        'Full rebuild did not resynchronize',
      );
      const frames = await decodeObservedFrames(observed.page);
      assert.ok(
        frames.some(
          (frame) =>
            frame.sequence > marker &&
            frame.direction === 'client-to-server' &&
            frame.opcode === transport.resume_hello,
        ),
        'Full rebuild recovery did not use the original resume writer',
      );
      assert.ok(
        !frames.some(
          (frame) =>
            frame.sequence > marker &&
            frame.direction === 'client-to-server' &&
            frame.opcode === transport.guest_hello,
        ),
        'Full rebuild recovery restarted identity',
      );
      stages.push({
        step: 'rebuild',
        initial,
        scene,
        before,
        after,
        world: await readWorld(observed.page),
        evidence: await capture(observed, 'W1-rebuild'),
      });
      assert.equal(navigations, 0, 'Full rebuild recovery reloaded the original page');
    } finally {
      await writeFile(
        path.join(output, 'W1-rebuild-stages.json'),
        JSON.stringify(
          {
            stages,
            navigations,
            world: await readWorld(observed.page),
            frames: await decodeObservedFrames(observed.page),
            nativeLog: host.nativeLog,
          },
          null,
          2,
        ) + '\n',
      );
      await observed.context.close();
    }
  },
  async 'W1-wrong-build'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'wrong-build.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    try {
      // A controlled peer uses the original codec on owned scratch memory.
      // The frozen client's hello/build and live game state are never changed.
      const result = await observed.page.evaluate(async ({ buildHash, codec, codecLayout, transport }) => {
        const encoder = new TextEncoder(),
          bytes = Uint8Array.from([
            transport.guest_hello,
            ...encoder.encode(
              '0'.repeat(40) + '\0\0' + buildHash + '\0',
            ),
          ]);
        const states = Module._malloc(8),
          argument = Module._malloc(16);
        Module.HEAPU32.set([codec.client_tx_initial, codec.client_rx_initial], states >>> 2);
        const transform = (input, slot, flag) => {
          const payload = Module._malloc(Math.max(1, input.length));
          try {
            Module.HEAPU8.set(input, payload);
            Module.HEAPU32.set([payload, input.length, states, flag], argument >>> 2);
            Module.asm[codecLayout.tableExport].get(slot)(argument);
            return Module.HEAPU8.slice(payload, payload + input.length);
          } finally {
            Module._free(payload);
          }
        };
        try {
          return await new Promise((resolve, reject) => {
            const socket = new WebSocket(
              location.origin.replace('http:', 'ws:') + '/world/socket/world-map-0',
            );
            socket.binaryType = 'arraybuffer';
            const frames = [];
            const timeout = setTimeout(() => {
              socket.close();
              reject(new Error('Wrong-build fixture timed out'));
            }, 5000);
            socket.onopen = () => socket.send(transform(bytes, codecLayout.clientCodecSlot, 0));
            socket.onmessage = (event) =>
              frames.push(Array.from(transform(new Uint8Array(event.data), codecLayout.serverCodecSlot, 1)));
            socket.onerror = () => {
              clearTimeout(timeout);
              reject(new Error('Wrong-build peer socket failed'));
            };
            socket.onclose = (event) => {
              clearTimeout(timeout);
              resolve({ frames, code: event.code, reason: event.reason });
            };
          });
        } finally {
          Module._free(argument);
          Module._free(states);
        }
      }, { buildHash, codec, codecLayout, transport });
      assert.deepEqual(result.frames, [[transport.disconnect, 4]]);
      assert.equal(result.code, 1002);
      assert.match(host.nativeLog, /Unsupported client build/);
      const evidence = await capture(observed, 'W1-wrong-build');
      assert.equal(evidence.runtime.localPlayerId, null);
      await writeFile(
        path.join(output, 'W1-wrong-build-peer.json'),
        JSON.stringify(
          {
            result,
            fixture:
              'Controlled wrong-build peer encoded and decoded by frozen original Wasm codec; original login UI unchanged.',
            nativeLog: host.nativeLog,
          },
          null,
          2,
        ) + '\n',
      );
    } finally {
      await observed.context.close();
    }
  },
  async 'W2-G2'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'g2.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    try {
      await guest(observed);
      await ready(observed);
      const scene = await waitVisibleWorld(observed.page);
      const before = await nativeSession();
      assert.ok(before.session?.bodyX, 'Authoritative player body exists');
      const fixture = await fetch(host.url + 'world/test/fixture', { method: 'POST' });
      assert.equal(fixture.status, 200);
      await observed.page.waitForTimeout(700);
      const handles = await observed.page.evaluate(() => {
        const u = Module.HEAPU32;
        const wanted = [32772, 32773, 32774, 32775, 32776, 32777, 32778];
        return Object.fromEntries(
          wanted.map((handle) => {
            let count = 0;
            for (let index = 0; index < u.length; ++index) if (u[index] === handle) ++count;
            return [handle, count];
          }),
        );
      });
      const installed = Object.values(handles).filter((count) => count > 0).length;
      assert.ok(
        installed >= 4,
        `Original client did not consume the petal/mob fixture: ${JSON.stringify(handles)}`,
      );
      const afterFixtureScene = await readWorldScene(observed.page);
      const native = await nativeSession();
      assert.ok(
        native.session && native.session.bodyX,
        'Native player state survives fixture spawn',
      );
      const evidence = await capture(observed, 'W2-G2');
      await writeFile(
        path.join(output, 'W2-G2-entities.json'),
        JSON.stringify({ scene, afterFixtureScene, before, native, handles, installed }, null, 2) +
          '\n',
      );
    } finally {
      await observed.context.close();
    }
  },
  async 'W2-G3'() {
    host = await startWorldHost({
      nativeBinary: devBinary,
      database: path.join(temporary, 'g3.sqlite'),
    });
    const observed = await observedPage(browser, host.url);
    const stages = [];
    try {
      await guest(observed);
      await ready(observed);
      await waitVisibleWorld(observed.page);
      const start = (await nativeSession()).session;
      stages.push({ step: 'start', session: start });
      assert.ok(start && start.life, 'Player life is active before input');
      const move = async (x, y, ms = 900) => {
        const previous = (await nativeSession()).session;
        await observed.page.mouse.move(x, y, { steps: 8 });
        const expectedAngle = Math.atan2(y - 450, x - 640);
        const deadline = Date.now() + 10000;
        let before, registered = false;
        do {
          before = (await nativeSession()).session;
          const angleError = Math.atan2(
            Math.sin(before.aimAngle - expectedAngle),
            Math.cos(before.aimAngle - expectedAngle),
          );
          registered = before.inputRequests > previous.inputRequests &&
            before.aimDistance > 1 && Math.abs(angleError) < 0.05;
          if (registered) break;
          await observed.page.waitForTimeout(50);
        } while (Date.now() < deadline);
        assert.ok(registered, 'Original client did not deliver the requested input direction');
        stages.push({ step: 'direction-accepted', pointer: { x, y }, session: before });
        await observed.page.waitForTimeout(ms);
        const current = (await nativeSession()).session;
        stages.push({ step: 'move', pointer: { x, y }, session: current });
        return { before, after: current };
      };
      const rightInput = await move(1120, 450), right = rightInput.after;
      assert.ok(
        right.bodyX > rightInput.before.bodyX + 5,
        `Right target did not move east: ${rightInput.before.bodyX} -> ${right.bodyX}`,
      );
      const leftInput = await move(160, 450), left = leftInput.after;
      assert.ok(
        left.bodyX < leftInput.before.bodyX - 5,
        `Left target did not move west: ${leftInput.before.bodyX} -> ${left.bodyX}`,
      );
      const upInput = await move(640, 140), up = upInput.after;
      assert.ok(
        up.bodyY < upInput.before.bodyY - 5,
        `Up target did not move north: ${upInput.before.bodyY} -> ${up.bodyY}`,
      );
      const downInput = await move(640, 780), down = downInput.after;
      assert.ok(
        down.bodyY > downInput.before.bodyY + 5,
        `Down target did not move south: ${downInput.before.bodyY} -> ${down.bodyY}`,
      );
      await observed.page.mouse.down({ button: 'left' });
      await observed.page.waitForTimeout(350);
      const attack = (await nativeSession()).session;
      await observed.page.mouse.up({ button: 'left' });
      assert.equal(attack.attack, true, 'Left button did not set the attack state');
      await observed.page.mouse.down({ button: 'right' });
      await observed.page.waitForTimeout(350);
      const defend = (await nativeSession()).session;
      await observed.page.mouse.up({ button: 'right' });
      assert.equal(defend.defend, true, 'Right button did not set the defend state');
      await observed.page.mouse.move(640, 450);
      await observed.page.waitForTimeout(1200);
      const stoppedA = (await nativeSession()).session;
      await observed.page.waitForTimeout(600);
      const stoppedB = (await nativeSession()).session;
      assert.ok(
        Math.abs(stoppedA.bodyX - stoppedB.bodyX) + Math.abs(stoppedA.bodyY - stoppedB.bodyY) < 2,
        'Center target did not stop the player',
      );
      const beforeKill = stoppedB;
      const killed = await fetch(host.url + 'world/test/kill', { method: 'POST' });
      assert.equal(killed.status, 200);
      await observed.page.waitForTimeout(250);
      const dead = (await nativeSession()).session;
      assert.equal(dead.playerPhase, 2, 'Kill did not reach the dead phase');
      await observed.page.mouse.move(1120, 450);
      await observed.page.waitForTimeout(700);
      const afterDeadInput = (await nativeSession()).session;
      assert.ok(
        Math.abs(afterDeadInput.bodyX - dead.bodyX) + Math.abs(afterDeadInput.bodyY - dead.bodyY) <
          1,
        'Dead life reacted to movement input',
      );
      const respawned = await fetch(host.url + 'world/test/respawn', { method: 'POST' });
      assert.equal(respawned.status, 200);
      await observed.page.waitForTimeout(400);
      const fresh = (await nativeSession()).session;
      assert.equal(fresh.playerPhase, 1, 'Respawn did not return to alive');
      assert.notEqual(fresh.life, beforeKill.life, 'Respawn reused the old LifeId');
      const evidence = await capture(observed, 'W2-G3');
      await writeFile(
        path.join(output, 'W2-G3-life.json'),
        JSON.stringify(
          {
            start,
            right,
            left,
            up,
            down,
            attack,
            defend,
            stoppedA,
            stoppedB,
            beforeKill,
            dead,
            afterDeadInput,
            fresh,
          },
          null,
          2,
        ) + '\n',
      );
    } finally {
      await writeFile(path.join(output, 'W2-G3-diagnostics.json'), JSON.stringify({
        stages,
        native: (await nativeSession()).state,
        world: await readWorld(observed.page),
        frames: await decodeObservedFrames(observed.page),
      }, null, 2) + '\n');
      await observed.context.close();
    }
  },
};

const pattern = new RegExp(
  '^' +
    values.case
      .split('*')
      .map((part) => part.replace(/[.*+?^${}()|[\]\\]/g, '\\$&'))
      .join('.*') +
    '$',
);
const selected = Object.keys(cases).filter((name) => pattern.test(name));
try {
  assert.ok(selected.length, `No browser cases match ${values.case}`);
  for (const name of selected) {
    const result = { name, status: 'failed', started: new Date().toISOString() };
    report.cases.push(result);
    try {
      await cases[name]();
      result.status = 'passed';
    } catch (error) {
      result.failure = { message: error.message, stack: error.stack };
      process.exitCode = 1;
    } finally {
      result.nativeLog = host?.nativeLog ?? '';
      // Connection counts come from the host's own socket log, so the report
      // states how many physical sockets each case really opened and closed.
      const count = (event) =>
        (result.nativeLog.match(new RegExp(`"event":"${event}"`, 'g')) ?? []).length;
      result.connections = {
        opened: count('socket-open'),
        closed: count('socket-close'),
        protocolResults: count('protocol-result'),
      };
      await host?.close();
      host = undefined;
    }
    console.log(`${name}: ${result.status}${result.failure ? ` (${result.failure.message})` : ''}`);
  }
  if (report.cases.every((result) => result.status === 'passed')) report.status = 'passed';
} finally {
  await browser.close();
  await rm(temporary, { recursive: true, force: true });
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
}

import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { codec, transport } from './protocol.mjs';
import { codecLayout } from './runtime-layout.mjs';
import { root } from './verify.mjs';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage, readRuntime } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';

// Decode owned copies with the frozen Wasm's codec functions, using a scratch
// buffer and independent state per observed physical socket. No live socket,
// ECS, request queue, Ready flag or application handler is altered.
export async function decodeObservedFrames(page) {
  return page.evaluate(({ codec, codecLayout }) => {
    const table = Module.asm[codecLayout.tableExport];
    const statesByConnection = new Map();
    const hex = (bytes) => Array.from(bytes, (n) => n.toString(16).padStart(2, '0')).join('');
    const result = [];
    const gameConnections = new Set(
      window.__worldProbe.events
        .filter(
          (event) =>
            event.event === 'socket-create' && event.url.endsWith('/world/socket/world-map-0'),
        )
        .map((event) => event.connection),
    );
    for (const event of window.__worldProbe.events) {
      if (event.event !== 'frame' || !gameConnections.has(event.connection)) continue;
      const input = Uint8Array.from(event.hex.match(/../g) ?? [], (byte) => parseInt(byte, 16));
      const before = statesByConnection.get(event.connection) ?? [codec.client_tx_initial, codec.client_rx_initial];
      const payload = Module._malloc(Math.max(1, input.length));
      const states = Module._malloc(8);
      const argument = Module._malloc(16);
      try {
        Module.HEAPU8.set(input, payload);
        Module.HEAPU32.set(before, states >>> 2);
        Module.HEAPU32.set([payload, input.length, states, 1], argument >>> 2);
        table.get(event.direction === 'client-to-server' ? codecLayout.clientCodecSlot : codecLayout.serverCodecSlot)(argument);
        const after = Array.from(Module.HEAPU32.slice(states >>> 2, (states >>> 2) + 2));
        statesByConnection.set(event.connection, after);
        const logical = Module.HEAPU8.slice(payload, payload + input.length);
        result.push({
          sequence: event.sequence,
          connection: event.connection,
          direction: event.direction,
          relativeMs: event.relativeMs,
          opcode: logical[0],
          logicalHex: hex(logical),
          before,
          after,
        });
      } finally {
        Module._free(argument);
        Module._free(states);
        Module._free(payload);
      }
    }
    return result;
  }, { codec, codecLayout });
}

async function waitUntil(read, predicate, description, timeout = 15000) {
  const deadline = Date.now() + timeout;
  while (true) {
    const value = await read();
    if (predicate(value)) return value;
    if (Date.now() >= deadline) throw new Error(`Timed out: ${description}`);
    await new Promise((resolve) => setTimeout(resolve, 100));
  }
}
const gameSessions = (state) =>
  state.connections.filter((item) => item.kind === 'game' && item.session.identified);
const tokenIn = (frame) => Buffer.from(frame.logicalHex, 'hex').subarray(1, -1).toString('utf8');

export async function runReconnectCase({ browser, host, output }) {
  await mkdir(output, { recursive: true });
  const observed = await observedPage(browser, host.url);
  const { page } = observed;
  let navigations = 0;
  const runtimeErrors = [];
  page.on('framenavigated', (frame) => {
    if (frame === page.mainFrame()) ++navigations;
  });
  page.on('pageerror', (error) => runtimeErrors.push(error.stack ?? error.message));
  const readNative = async () => (await fetch(host.url + 'world/test/state')).json();
  let before, after, closure, frames;
  try {
    await page.waitForTimeout(800);
    const guest = (await readNativeUi(page)).find(label => label.text === 'Play as guest');
    if (guest) await page.mouse.click(guest.x, guest.y, { delay: 80 });
    await waitUntil(
      () => readRuntime(page),
      (value) => Boolean(value.localPlayerId),
      'original identity command',
    );
    await waitUntil(
      () =>
        page.evaluate(() => {
          const seen = window.__worldProbe.labelLastSeen.Ready;
          return Boolean(seen) && performance.now() - seen < 300;
        }),
      (seen) => seen,
      'original start page Ready',
    );
    // 709,464 is the Ready button in the observed 1280x900 viewport. The
    // canvas hit target can race the first resize in a fresh context, so retry
    // the real click rather than failing a valid input path.
    for (let attempt = 0; attempt < 5; ++attempt) {
      const ready = (await readNativeUi(page)).find(label => label.text === 'Ready');
      assert.ok(ready, 'Original canvas did not draw a Ready target');
      await page.mouse.click(ready.x, ready.y, { delay: 80 });
      try {
        before = await waitUntil(
          readNative,
          (value) =>
            gameSessions(value).some(
              ({ session }) =>
                session.playing && session.life && session.wireEntities > 0 &&
                session.confirmedTick >= session.lastProjectionTick,
            ),
          'Original client confirmed an authoritative Ready spawn',
          2000,
        );
        break;
      } catch {}
    }
    if (!before) throw new Error('Original Ready button did not enter the world after 5 clicks');
    assert.deepEqual(observed.errors, [], 'Original runtime errored before physical reconnect');
    assert.deepEqual(
      (await readRuntime(page)).observer.events.filter(
        (event) => event.event === 'error' || event.event === 'rejection',
      ),
      [],
      'Original bridge trapped an error before physical reconnect',
    );
    const token = await page.evaluate(() => localStorage.getItem('cp6_player_id'));
    const marker = await page.evaluate(() => window.__worldProbe.events.length);
    const beforeSession = gameSessions(before).find(
      ({ session }) => session.playing && session.life,
    ).session;
    const response = await fetch(host.url + 'world/test/disconnect', { method: 'POST' });
    assert.equal(response.status, 200);
    closure = await response.json();
    assert.ok(closure.closed >= 1, 'No physical game socket was closed');
    await waitUntil(
      () => readRuntime(page),
      (value) =>
        value.observer.events.some(
          (event) =>
            event.sequence > marker && event.event === 'socket-close' && event.code === 1000,
        ),
      'normal original socket close',
    );
    const oldConnections = new Set(gameSessions(before).map((item) => item.id));
    await waitUntil(
      readNative,
      (value) =>
        gameSessions(value).some(
          (item) =>
            !oldConnections.has(item.id) &&
            item.session.playing &&
            item.session.requestAck >= beforeSession.requestAck &&
            item.session.tick > beforeSession.tick &&
            item.session.received >= 1,
        ),
      'resumed logical session ticks and ACK',
      20000,
    );
    after = await waitUntil(
      readNative,
      (value) =>
        gameSessions(value).some(
          (item) =>
            !oldConnections.has(item.id) &&
            item.session.requestAck >= beforeSession.requestAck &&
            item.session.tick >= beforeSession.tick + 5 &&
            item.session.confirmedTick > beforeSession.confirmedTick,
        ),
      'sustained resumed ticks and original world receipts',
    );
    frames = await decodeObservedFrames(page);
    const connectionTokens = frames.filter(
      (frame) => frame.direction === 'server-to-client' && frame.opcode === transport.connection_token,
    );
    const resumes = frames.filter(
      (frame) =>
        frame.sequence > marker && frame.direction === 'client-to-server' && frame.opcode === transport.resume_hello,
    );
    assert.ok(connectionTokens.length >= 1, 'Original consumer never received a connection token');
    assert.ok(resumes.length >= 1, 'Original writer did not send op49 after normal physical close');
    assert.ok(
      resumes.every((frame) => tokenIn(frame) === tokenIn(connectionTokens[0])),
      'Resume used a different connection token',
    );
    assert.ok(
      !frames.some(
        (frame) =>
          frame.sequence > marker && frame.direction === 'client-to-server' && frame.opcode === transport.guest_hello,
      ),
      'Physical reconnect recreated an account session instead of resuming the group',
    );
    const runtime = await readRuntime(page);
    assert.equal(
      runtime.localPlayerId,
      token,
      'Physical reconnect changed the persisted account identity',
    );
    assert.equal(navigations, 0, 'Physical reconnect reloaded or navigated the original page');
    assert.deepEqual(observed.errors, [], 'Original runtime errors');
    assert.deepEqual(
      runtime.observer.events.filter(
        (event) => event.event === 'error' || event.event === 'rejection',
      ),
      [],
      'Original bridge trapped an error or unhandled rejection',
    );
    assert.deepEqual(observed.external, [], 'Unexpected external requests');
    assert.equal(runtime.observer.dropped, 0, 'Observation buffer overflow');
    assert.equal(runtime.errorDialog, false, 'Original error dialog became visible');
    const resumed = gameSessions(after).find((item) => !oldConnections.has(item.id)).session;
    assert.equal(resumed.group, beforeSession.group, 'Physical reconnect must retain the logical group');
    assert.equal(resumed.life, beforeSession.life, 'Physical reconnect must retain the life');
    // Periodic input and renderer telemetry may arrive on either side
    // of reconnect; exclude both when checking one-time startup/Ready effects.
    const nonTelemetryRequests = (session) =>
      session.acceptedRequests - session.inputRequests -
      session.scaleTelemetryRequests - session.rendererStateRequests;
    assert.equal(
      nonTelemetryRequests(resumed),
      nonTelemetryRequests(beforeSession),
      'Reconnect repeated an accepted startup side effect',
    );
    await page.screenshot({ path: path.join(output, 'session-reconnect.png') });
    return {
      status: 'passed',
      before,
      after,
      closure,
      runtime,
      frames,
      navigations,
      runtimeErrors,
      limitations: ['This case proves transport recovery; world rendering is covered by the live-world tests.'],
    };
  } finally {
    const runtime = await readRuntime(page).catch(() => null);
    frames ??= await decodeObservedFrames(page).catch(() => []);
    await writeFile(
      path.join(output, 'session-reconnect-evidence.json'),
      JSON.stringify(
        {
          before,
          after,
          closure,
          runtime,
          frames,
          navigations,
          runtimeErrors,
          external: observed.external,
          errors: observed.errors,
          nativeLog: host.nativeLog,
        },
        null,
        2,
      ) + '\n',
    );
    await observed.context.close();
  }
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const output = path.join(root, 'reports/local/session-reconnect');
  const temporary = await mkdtemp(path.join(tmpdir(), 'world-reconnect-'));
  let host, browser;
  const report = { name: 'session-reconnect', status: 'failed', timestamp: new Date().toISOString() };
  try {
    host = await startWorldHost({
      nativeBinary: path.join(root, 'build/world/native/world_host_dev'),
      database: path.join(temporary, 'guests.sqlite'),
    });
    browser = await launchBrowser();
    Object.assign(report, await runReconnectCase({ browser, host, output }));
    console.log('session-reconnect: passed');
  } catch (error) {
    report.failure = { message: error.message, stack: error.stack };
    process.exitCode = 1;
    console.error(`session-reconnect: failed (${error.message})`);
  } finally {
    await browser?.close();
    await host?.close();
    await mkdir(output, { recursive: true });
    await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
    await rm(temporary, { recursive: true, force: true });
  }
}

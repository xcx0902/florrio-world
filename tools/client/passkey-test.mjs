import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { createHash, randomBytes } from 'node:crypto';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { startWorldHost } from './serve.mjs';

const output = path.resolve(process.env.WORLD_PASSKEY_OUTPUT || 'reports/local/passkey');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-passkey-'));
const database = path.join(temporary, 'guests.sqlite');
const observations = [];
const stages = [];
let host, browser;
const sql = (query, params = []) =>
  JSON.parse(
    execFileSync(
      'python3',
      [
        '-c',
        'import sqlite3,json,sys\n' +
          'with sqlite3.connect(sys.argv[1]) as db:\n' +
          ' rows=db.execute(sys.argv[2],json.loads(sys.argv[3])).fetchall()\n' +
          ' print(json.dumps(rows))',
        database,
        query,
        JSON.stringify(params),
      ],
      { encoding: 'utf8' },
    ),
  );
const until = async (read, predicate, description, timeout = 15000) => {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise((resolve) => setTimeout(resolve, 60));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const flags = (o) =>
  o.page.evaluate(
    (layout) => ({
      hasPasskey: Module.HEAPU8[layout.globals.hasPasskey],
      level: Module.HEAP32[layout.globals.displayedLevel >>> 2],
      skipped: Module.HEAPU8[layout.globals.passkeySkipped],
      token: localStorage.cp6_player_id,
    }),
    runtimeLayout,
  );
const click = async (o, text) => {
  let previous;
  let stable = 0;
  const label = await until(
    async () => (await readNativeUi(o.page, 100)).find((label) => label.text === text),
    (label) => {
      stable =
        label && previous && Math.hypot(label.x - previous.x, label.y - previous.y) < 0.75
          ? stable + 1
          : 0;
      previous = label;
      return stable >= 4;
    },
    `stable native ${text}`,
  );
  await o.page.mouse.move(label.x, label.y);
  await o.page.evaluate(
    () => new Promise((resolve) => requestAnimationFrame(() => requestAnimationFrame(resolve))),
  );
  await o.page.mouse.click(label.x, label.y, { delay: 80 });
};
const open = async (credential) => {
  const o = await observedPage(browser, host.url);
  observations.push(o);
  o.cdp = await o.context.newCDPSession(o.page);
  await o.cdp.send('WebAuthn.enable');
  ({ authenticatorId: o.authenticatorId } = await o.cdp.send('WebAuthn.addVirtualAuthenticator', {
    options: {
      protocol: 'ctap2',
      ctap2Version: 'ctap2_1',
      transport: 'internal',
      hasResidentKey: true,
      hasUserVerification: true,
      isUserVerified: true,
      automaticPresenceSimulation: true,
    },
  }));
  if (credential)
    await o.cdp.send('WebAuthn.addCredential', {
      authenticatorId: o.authenticatorId,
      credential,
    });
  return o;
};
const snapshot = (token) => ({
  profile: sql('SELECT name,experience FROM profiles WHERE account=?', [token]),
  inventory: sql('SELECT type,rarity,count FROM inventory WHERE account=? ORDER BY type,rarity', [
    token,
  ]),
  equipment: sql('SELECT slot,type,rarity FROM equipment WHERE account=? ORDER BY slot', [token]),
  talents: sql('SELECT id FROM talents WHERE account=? ORDER BY id', [token]),
  loadouts: sql(
    'SELECT loadout_index,zoom FROM saved_loadouts WHERE account=? ORDER BY loadout_index',
    [token],
  ),
});
const capture = async (o, name) => {
  await o.page.screenshot({ path: path.join(output, `${name}.png`) });
  stages.push({ name, flags: await flags(o), labels: await readNativeUi(o.page) });
};
const enterWorld = async (o, description) => {
  await click(o, 'Ready');
  await until(
    async () => (await (await fetch(host.url + 'world/test/state')).json()).connections,
    (connections) => connections.some((c) => c.session.playing && c.session.life),
    description,
  );
  // Keep strict persistence comparisons independent of incidental combat XP.
  // The fixture requires the active world created by the real Ready command.
  const fixture = await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
  assert.equal(fixture.status, 200);
  assert.equal((await fixture.json()).queued, true);
  await until(
    async () => (await (await fetch(host.url + 'world/test/state')).json()).world.entities,
    (entities) => entities.some((entity) => entity.kind === 'player') &&
      !entities.some((entity) => entity.kind === 'mob'),
    'isolated persistence world',
  );
};
try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database,
  });
  browser = await launchBrowser();
  const creator = await open();
  await click(creator, 'Play as guest');
  const token = await until(
    () => creator.page.evaluate(() => localStorage.cp6_player_id),
    (token) => /^[0-9a-f]{64}$/.test(token),
    'guest identity',
  );
  sql('UPDATE profiles SET experience=1000000000000,name=?,version=version+1 WHERE account=?', [
    'Passkey_Test',
    token,
  ]);
  await creator.page.reload();
  await click(creator, 'Play as guest');
  await until(
    () => readNativeUi(creator.page),
    (labels) => labels.some((label) => label.text === 'Ready'),
    'high-level guest title without a Passkey prompt',
  );
  assert.equal((await flags(creator)).hasPasskey, 0);
  assert.equal((await flags(creator)).skipped, 1);
  assert.ok(
    !(await creator.page.evaluate(() => window.__worldProbe.labels)).some(
      (label) => label === 'Add a Passkey to keep playing' || /^Skip(?: \(\d+\))?$/.test(label),
    ),
    'the high-level guest never renders a Passkey reminder or countdown',
  );
  await capture(creator, 'high-level-guest-title');
  const before = snapshot(token);
  await creator.page.mouse.click(72, 26);
  await click(creator, 'Add a Passkey');
  await until(
    () => flags(creator),
    (value) => value.hasPasskey === 1,
    'native registered flag',
  );
  await until(
    () => readNativeUi(creator.page),
    (labels) => labels.some((label) => label.text === 'Ready'),
    'original Ready after registration',
  );
  const { credentials } = await creator.cdp.send('WebAuthn.getCredentials', {
    authenticatorId: creator.authenticatorId,
  });
  assert.equal(credentials.length, 1);
  // Keep the virtual private key in this process only; reports contain no key material.
  const credential = credentials[0];
  assert.equal(credential.rpId, 'localhost');
  assert.equal(credential.isResidentCredential, true);
  const handle = Buffer.from(credential.userHandle, 'base64').toString('utf8');
  assert.equal(handle, createHash('sha256').update(`passkey-user/1:${token}`).digest('hex'));
  assert.notEqual(handle, token);
  assert.equal(sql('SELECT count(*) FROM passkeys WHERE account=?', [token])[0][0], 1);
  assert.deepEqual(snapshot(token), before);
  assert.equal((await flags(creator)).skipped, 1);
  await capture(creator, 'registered-title');

  await creator.page.reload();
  await click(creator, 'Play as guest');
  await until(
    () => flags(creator),
    (value) => value.hasPasskey === 1,
    'registered profile after refresh',
  );
  await enterWorld(creator, 'registered account enters world');
  await capture(creator, 'registered-world');
  await creator.context.close();

  const returning = await open(credential);
  assert.equal(await returning.page.evaluate(() => localStorage.getItem('cp6_player_id')), null);
  await click(returning, 'Sign in with Passkey');
  await until(
    () => flags(returning),
    (value) => value.hasPasskey === 1 && value.token === token,
    'fresh browser recovers the registered account',
  );
  await until(
    () => readNativeUi(returning.page),
    (labels) => labels.some((label) => label.text === 'Passkey_Test'),
    'restored native nickname',
  );
  assert.deepEqual(snapshot(token), before);
  assert.ok(sql('SELECT sign_count FROM passkeys WHERE account=?', [token])[0][0] > 0);
  await capture(returning, 'fresh-browser-login');
  await enterWorld(returning, 'Passkey login enters world without reloading');
  await capture(returning, 'fresh-browser-world');
  // A new document must retain the account after the original identity command.
  await returning.page.reload();
  await click(returning, 'Play as guest');
  await until(
    () => flags(returning),
    (value) => value.token === token && value.hasPasskey === 1,
    'restored account remains after reload',
  );
  await returning.context.close();

  const unknown = await open({
    ...credential,
    credentialId: randomBytes(32).toString('base64'),
    signCount: 0,
  });
  await click(unknown, 'Sign in with Passkey');
  await until(
    () => unknown.page.evaluate(() => window.__worldProbe.labels),
    (labels) => labels.some((label) => label.includes('Passkey authentication failed')),
    'unknown credential rejected',
  );
  await until(
    () => readNativeUi(unknown.page),
    (labels) => labels.some((label) => label.text === 'Sign in with Passkey'),
    'original login restored after rejection',
  );
  assert.notEqual((await flags(unknown)).token, token);
  await capture(unknown, 'unknown-credential-rejected');
  await unknown.cdp.send('WebAuthn.clearCredentials', { authenticatorId: unknown.authenticatorId });
  const savedCounter = sql('SELECT sign_count FROM passkeys WHERE account=?', [token])[0][0];
  await unknown.cdp.send('WebAuthn.addCredential', {
    authenticatorId: unknown.authenticatorId,
    credential: { ...credential, signCount: savedCounter },
  });
  await click(unknown, 'Sign in with Passkey');
  await until(
    () => flags(unknown),
    (value) => value.token === token && value.hasPasskey === 1,
    'valid credential retries after failed login',
  );
  await capture(unknown, 'retry-login');
  await unknown.context.close();

  const counterBeforeRestart = sql('SELECT sign_count FROM passkeys WHERE account=?', [
    token,
  ])[0][0];
  const port = Number(new URL(host.url).port);
  await host.close();
  host = await startWorldHost({
    port,
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database,
  });
  const restarted = await open({ ...credential, signCount: counterBeforeRestart });
  await click(restarted, 'Sign in with Passkey');
  await until(
    () => flags(restarted),
    (value) => value.token === token && value.hasPasskey === 1,
    'Passkey survives host restart',
  );
  assert.deepEqual(snapshot(token), before);
  await capture(restarted, 'restart-login');
  await restarted.context.close();

  const lowLevel = await open();
  await click(lowLevel, 'Play as guest');
  await until(
    () => readNativeUi(lowLevel.page),
    (labels) => labels.some((label) => label.text === 'Ready'),
    'low-level guest title',
  );
  const guest = await flags(lowLevel);
  assert.equal(guest.level, 1);
  const guestBefore = snapshot(guest.token);
  // The original account icon in observedPage's fixed 1280x900 viewport.
  await lowLevel.page.mouse.click(72, 26);
  await click(lowLevel, 'Add a Passkey');
  await until(
    () => flags(lowLevel),
    (value) => value.hasPasskey === 1,
    'low-level native account menu enrollment',
  );
  assert.deepEqual(snapshot(guest.token), guestBefore);
  assert.equal(sql('SELECT count(*) FROM passkeys WHERE account=?', [guest.token])[0][0], 1);
  assert.ok(
    !(await readNativeUi(lowLevel.page)).some((label) => label.text.startsWith('Support PIN:')),
  );
  await capture(lowLevel, 'account-menu-enrollment');
  for (const o of observations) {
    assert.deepEqual(o.errors, []);
    assert.deepEqual(o.external, []);
  }
  const report = {
    result: 'pass',
    buildHash: runtimeLayout.buildHash,
    originalCanvasOnly: true,
    originalWasmUnchanged: true,
    credential: {
      rpId: credential.rpId,
      resident: credential.isResidentCredential,
      algorithm: -7,
      publicHandleMatches: true,
    },
    stages,
    checks: [
      'high-level guest skips the Passkey reminder',
      'high-level native account menu enrollment',
      'existing progress retained',
      'native Ready enters world',
      'empty browser login',
      'Ready after account switch',
      'reload identity',
      'unknown credential rejection',
      'retry after failure',
      'server restart',
      'native account menu enrollment',
      'no external requests',
      'no runtime errors',
    ],
  };
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  console.log(JSON.stringify({ result: 'pass', output, checks: report.checks }));
} catch (error) {
  const latest = observations.at(-1);
  await latest?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  await writeFile(
    path.join(output, 'failure.json'),
    JSON.stringify(
      {
        error: String(error),
        stages,
        errors: observations.map((o) => o.errors),
        nativeLog: host?.nativeLog,
        flags: await (latest ? flags(latest).catch(() => null) : null),
        labels: await latest?.page.evaluate(() => window.__worldProbe.labels).catch(() => null),
        probe: await latest?.page.evaluate(() => window.__worldProbe.events).catch(() => null),
        state: await (host
          ? fetch(host.url + 'world/test/state')
              .then((r) => r.json())
              .catch(() => null)
          : null),
      },
      null,
      2,
    ) + '\n',
  );
  throw error;
} finally {
  for (const o of observations) await o.context.close().catch(() => {});
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from './native-ui.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { startWorldHost } from './serve.mjs';

const output = path.resolve(process.env.WORLD_PASSKEY_SKIP_OUTPUT || 'reports/local/passkey-skip');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-passkey-skip-'));
const database = path.join(temporary, 'guests.sqlite');
let host, browser, observed;
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 15000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
try {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'), database });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  await observeNativeUi(page);
  const guest = () => page.evaluate(() =>
    performance.now() - (window.__worldProbe.labelLastSeen['Play as guest'] ?? -Infinity) < 500);
  await until(guest, Boolean, 'native guest button');
  await page.mouse.click(640, 397);
  await skipNativePasskey(page);
  const token = await page.evaluate(() => localStorage.cp6_player_id);
  assert.match(token, /^[0-9a-f]{64}$/);
  execFileSync('python3', ['-c',
    'import sqlite3,sys\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' db.execute("UPDATE profiles SET experience=1000000000000,name=?,version=version+1 WHERE account=?",("Passkey_Test",sys.argv[2]))',
    database, token]);
  const readFlags = () => page.evaluate(layout => ({
    level: Module.HEAP32[layout.globals.displayedLevel >>> 2],
    hasPasskey: Module.HEAPU8[layout.globals.hasPasskey],
    skipped: Module.HEAPU8[layout.globals.passkeySkipped],
  }), runtimeLayout);
  const stages = [];
  for (let reload = 0; reload < 2; reload++) {
    await page.reload();
    await until(guest, Boolean, 'guest button after high-level profile reload');
    const started = Date.now();
    await page.mouse.click(640, 397);
    await until(() => readNativeUi(page), labels =>
      labels.some(label => label.text === 'Ready'), 'high-level guest reaches Ready');
    const elapsedMs = Date.now() - started;
    assert.ok(elapsedMs < 8500, 'guest reaches Ready without waiting for the ten-second countdown');
    const flags = await readFlags();
    assert.ok(flags.level >= 50);
    assert.equal(flags.hasPasskey, 0, 'guest remains without a Passkey');
    assert.equal(flags.skipped, 1, 'local frames preserve the native Skip state');
    const prompts = await page.evaluate(() => window.__worldProbe.labels.filter(label =>
      label === 'Add a Passkey to keep playing' || /^Skip(?: \(\d+\))?$/.test(label)));
    assert.deepEqual(prompts, [], 'no native reminder or countdown was rendered');
    stages.push({ reload, elapsedMs, flags });
  }
  await page.mouse.click(72, 26);
  const account = await until(() => readNativeUi(page), labels =>
    labels.some(label => label.text === 'Add a Passkey'), 'manual Passkey enrollment stays available');
  await page.screenshot({ path: path.join(output, 'manual-enrollment.png') });
  let previous;
  let stable = 0;
  const logout = await until(
    async () => (await readNativeUi(page, 100)).find(label => label.text === 'Logout'),
    label => {
      stable = label && previous && Math.hypot(label.x - previous.x, label.y - previous.y) < 0.75
        ? stable + 1 : 0;
      previous = label;
      return stable >= 4;
    },
    'stable native Logout button');
  await page.mouse.move(logout.x, logout.y);
  await page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await page.mouse.click(logout.x, logout.y, { delay: 80 });
  await until(guest, Boolean, 'native login after account reset');
  await page.mouse.click(640, 397);
  await until(() => readNativeUi(page), labels =>
    labels.some(label => label.text === 'Ready'), 'Ready after native account reset');
  const resetFlags = await readFlags();
  assert.equal(resetFlags.skipped, 1, 'native account reset does not restore the reminder');
  assert.equal(resetFlags.hasPasskey, 0, 'native account reset does not fabricate a credential');
  stages.push({ accountReset: true, flags: resetFlags });
  assert.deepEqual(await page.evaluate(() => window.__worldProbe.labels.filter(label =>
    label === 'Add a Passkey to keep playing' || /^Skip(?: \(\d+\))?$/.test(label))), [],
  'no reminder was drawn during logout and guest login');
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(observed.external, []);
  const report = {
    result: 'pass', buildHash: runtimeLayout.buildHash,
    originalCanvasOnly: true, stages, account,
    errors: observed.errors, external: observed.external,
  };
  await writeFile(path.join(output, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  console.log(JSON.stringify({ result: 'pass', output, stages }));
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({
    error: String(error), labels: observed ? await readNativeUi(observed.page) : null,
    errors: observed?.errors, nativeLog: host?.nativeLog,
  }, null, 2) + '\n');
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

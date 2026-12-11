import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { observeNativeUi, readNativeUi, skipNativePasskey } from './native-ui.mjs';

// The original title prompts for a permanent nickname once a guest reaches
// level 10. The level comes from the client's own XP projection, so this test
// seeds only the durable profile XP and then drives the real dialog.
const output = path.resolve(process.env.WORLD_NAME_OUTPUT || 'reports/local/name');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-name-'));
const database = path.join(temporary, 'guests.sqlite');
let host, browser, observed;
const reports = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 12000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise((resolve) => setTimeout(resolve, 40));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const labels = async (observed) => (await readNativeUi(observed.page)).map(label => label.text);
const drawnLabels = (observed) => observed.page.evaluate(() => window.__worldProbe.labels);
// The title's nickname can remain in a cached canvas after entering the world.
// Only recent draws in the original upper-left player HUD prove its actual name.
const hudLabels = async (observed) => (await readNativeUi(observed.page)).filter(label =>
  label.x >= 80 && label.x <= 280 && label.y >= 70 && label.y <= 130);
const hudSummary = values => values.filter(label => label.y < 108 || label.text.startsWith('Lvl '));
const nicknameHud = async (observed, nickname) => until(() => hudLabels(observed), (value) =>
  value.some(label => label.text === nickname && label.y < 108) &&
  value.some(label => label.text.startsWith('Lvl ') && label.y >= 108) &&
  !value.some(label => /^Player #/.test(label.text) && label.y < 108),
  'original upper-left nickname HUD');
const assertClean = (observed) => {
  assert.deepEqual(observed.errors, [], 'original runtime errors');
  assert.deepEqual(observed.external, [], 'unexpected external requests');
};
function withDatabase(action) {
  const db = new DatabaseSync(database);
  try {
    db.exec('PRAGMA busy_timeout=2500');
    return action(db);
  } finally {
    db.close();
  }
}
const storedName = (token) => withDatabase((db) =>
  db.prepare('SELECT name FROM profiles WHERE account=?').get(token)?.name ?? '');
const setExperience = (token) => withDatabase((db) =>
  db.prepare('UPDATE profiles SET experience=20000000 WHERE account=?').run(token));

async function createAccount() {
  observed = await observedPage(browser, host.url);
  await observeNativeUi(observed.page);
  await login(observed);
  const token = await until(() => observed.page.evaluate(() => localStorage.getItem('cp6_player_id')),
    value => /^[0-9a-f]{64}$/.test(value ?? ''), 'guest token persisted');
  assert.match(token, /^[0-9a-f]{64}$/, 'guest token');
  const storageState = await observed.context.storageState();
  await observed.context.close();
  setExperience(token);
  return { token, storageState };
}
async function openTitle(account) {
  observed = await observedPage(browser, host.url, { storageState: account.storageState });
  await observeNativeUi(observed.page);
  await login(observed);
  await skipNativePasskey(observed.page);
  return observed;
}
async function login(observed) {
  const values = await until(() => readNativeUi(observed.page), value =>
    value.some(label => label.text === 'Play as guest'), 'original guest login');
  const guest = values.find(label => label.text === 'Play as guest');
  await observed.page.mouse.move(guest.x, guest.y);
  await observed.page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await observed.page.mouse.click(guest.x, guest.y, { delay: 60 });
  await until(() => labels(observed), value => value.includes('Ready') ||
    value.includes('This pretty little flower is called...') ||
    value.some(label => /^Skip(?: \(\d+\))?$/.test(label)), 'original title after guest login');
}
async function submitName(observed, nickname) {
  await until(() => labels(observed), (value) =>
    value.includes('This pretty little flower is called...'), 'original nickname dialog');
  await observed.page.keyboard.type(nickname);
  await observed.page.waitForTimeout(150);
  await observed.page.mouse.click(798, 440);
}
async function enterWorld(observed) {
  const ready = (await readNativeUi(observed.page)).find(label => label.text === 'Ready');
  if (!ready) return;
  await observed.page.mouse.move(ready.x, ready.y);
  await observed.page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await observed.page.mouse.click(ready.x, ready.y, { delay: 60 });
}
try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database,
  });
  browser = await launchBrowser();

  const first = await createAccount();
  observed = await openTitle(first);
  await submitName(observed, 'Petal_1');
  await skipNativePasskey(observed.page);
  await enterWorld(observed);
  await nicknameHud(observed, 'Petal_1');
  await observed.page.waitForTimeout(2500);
  const acceptedHud = await nicknameHud(observed, 'Petal_1');
  assert.equal(storedName(first.token), 'Petal_1');
  await observed.page.screenshot({ path: path.join(output, 'accepted-ingame.png') });
  assertClean(observed);
  reports.push({ account: 'first', nickname: 'Petal_1', stored: true,
    hud: hudSummary(acceptedHud), rawHud: acceptedHud });
  await observed.context.close();

  // The same profile must reopen on the title with the permanent nickname and
  // no second prompt.
  observed = await openTitle(first);
  const restored = await until(() => labels(observed), (value) =>
    value.includes('Petal_1') && value.includes('Ready'), 'restored title nickname');
  assert.ok(!restored.includes('This pretty little flower is called...'),
    'a committed nickname must not prompt again');
  await observed.page.screenshot({ path: path.join(output, 'restored-title.png') });
  await enterWorld(observed);
  const restoredHud = await nicknameHud(observed, 'Petal_1');
  await observed.page.screenshot({ path: path.join(output, 'restored-ingame.png') });
  assertClean(observed);
  reports.push({ account: 'first', title: 'Petal_1', prompted: false,
    hud: hudSummary(restoredHud), rawHud: restoredHud });
  await observed.context.close();

  // A second account cannot take the same permanent nickname (NOCASE). The
  // original dialog queues Ready optimistically; the host acknowledges it but
  // does not persist the duplicate, and the notice carries the reason.
  const second = await createAccount();
  observed = await openTitle(second);
  await submitName(observed, 'petal_1');
  // Without the Passkey reminder, the queued Ready can enter the world.
  // The rejected nickname must stay unset and the player's HUD must use the
  // authoritative guest name.
  await until(() => drawnLabels(observed), (value) =>
    value.includes('Nickname already taken.'), 'duplicate nickname notice');
  await observed.page.waitForTimeout(2500);
  assert.equal(storedName(second.token), '');
  const rejectedHud = await nicknameHud(observed, 'Local guest');
  assert.ok(!rejectedHud.some(label => label.text.toLowerCase() === 'petal_1' && label.y < 108),
    'a rejected nickname must not appear in the player HUD');
  await observed.page.screenshot({ path: path.join(output, 'duplicate-rejected.png') });
  assertClean(observed);
  reports.push({ account: 'second', nickname: 'petal_1', stored: false, reason: 'name-taken',
    hud: hudSummary(rejectedHud) });
  await observed.context.close();

  // A rejected name leaves the profile unset, so the next title still asks for
  // one instead of silently keeping a name the server did not commit.
  observed = await openTitle(second);
  await until(() => labels(observed), (value) =>
    value.includes('This pretty little flower is called...'), 'second nickname prompt');
  await observed.page.screenshot({ path: path.join(output, 'duplicate-retry-title.png') });
  reports.push({ account: 'second', promptedAgain: true });

  assertClean(observed);
  await writeFile(path.join(output, 'report.json'),
    JSON.stringify({ result: 'pass', reports }, null, 2) + '\n');
  console.log(JSON.stringify({ result: 'pass', output, accounts: reports.length }));
} catch (error) {
  const currentLabels = observed && !observed.page.isClosed()
    ? await readNativeUi(observed.page).catch(() => []) : [];
  if (observed && !observed.page.isClosed()) {
    await observed.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  }
  await writeFile(path.join(output, 'failure.json'),
    JSON.stringify({ error: String(error), reports, labels: currentLabels,
      runtimeErrors: observed?.errors ?? [] }, null, 2) + '\n');
  throw error;
} finally {
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

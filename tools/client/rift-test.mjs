import assert from 'node:assert/strict';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { generateKeyPairSync } from 'node:crypto';
import { tmpdir } from 'node:os';
import { DatabaseSync } from 'node:sqlite';
import path from 'node:path';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readWorld, readWorldScene, waitWorld } from './world-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

const output = path.resolve(process.env.WORLD_RIFT_OUTPUT || 'reports/local/rift/browser');
await mkdir(output, { recursive: true });
let host, mainHost, browser, directory;
const clients = [];
const report = {};
const until = async (read, predicate, description, timeout = 15000) => {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const post = async (route) => {
  const response = await fetch(new URL(route, host.url), { method: 'POST' });
  assert.equal(response.status, 200, route);
  return response.json();
};
const state = async () => {
  const value = await (await fetch(new URL('/world/test/state', host.url))).json();
  return {
    sessions: [...new Map(value.connections.filter(connection => connection.kind === 'game')
      .map(connection => [connection.session.group, connection.session])).values()],
    worlds: value.worlds.map(({ mapId, tick, events }) => ({
      mapId, tick, playerEvents: events.filter(event =>
        /respawn|join|death|leave|transfer/i.test(event.type)).slice(-30),
    })),
    transport: value.transport,
  };
};
const labels = async (client) => (await readNativeUi(client.page)).map(label => label.text);
const matchTimer = async (client) => client.page.evaluate(layout => {
  const u32 = at => Module.HEAPU32[at >>> 2];
  // The live world's ECS root starts eight bytes after its outer World object.
  const owner = u32(layout.globals.world + 8 + layout.world.componentOwner);
  // Original component18 is embedded at owner+104; f2242 draws +92/+180.
  return { remaining: u32(owner + 104 + 92), duration: u32(owner + 104 + 180) };
}, runtimeLayout);
const followed = async (client) => client.page.evaluate((layout) => {
  const u32 = address => Module.HEAPU32[address >>> 2];
  const root = layout.globals.world;
  const views = u32(root + layout.world.views);
  const view = views ? u32(views) : 0;
  const entity = view ? u32(view + layout.view.followedEntity) : 0;
  const player = entity ? u32(entity + layout.entity.player) : 0;
  const health = entity ? u32(entity + layout.entity.health) : 0;
  const equipment = player
    ? Array.from({ length: layout.player.equipmentSlots }, (_, index) => {
        const descriptor = player + layout.player.equipment + index * layout.player.descriptorBytes;
        return { type: Module.HEAPU8[descriptor], rarity: Module.HEAPU8[descriptor + 1] };
      })
    : [];
  return {
    entity, player, health,
    healthAmount: health ? Module.HEAPU8[health + layout.health.amount] : 0,
    healthFlags: health ? Module.HEAPU8[health + layout.health.flags] : 0,
    equipment,
  };
}, runtimeLayout);
const click = async (client, text) => {
  let previous, stableAt = Date.now();
  const values = await until(() => readNativeUi(client.page),
    values => {
      const label = values.find(label => label.text === text && label.alpha >= 0.95);
      if (!label || !previous || Math.abs(label.x - previous.x) > 0.5 ||
          Math.abs(label.y - previous.y) > 0.5) stableAt = Date.now();
      previous = label;
      return label && Date.now() - stableAt >= 300;
    }, `stable native ${text}`);
  const label = values.find(label => label.text === text);
  report.actions ??= [];
  report.actions.push({ text, x: label.x, y: label.y, group: client.group });
  await client.page.screenshot({ path: path.join(output, `click-${report.actions.length}.png`) });
  await client.page.mouse.move(label.x, label.y);
  await client.page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await client.page.mouse.click(label.x, label.y, { delay: 60 });
};
async function open(viewport, storageState) {
  const client = await observedPage(browser, host.url, { storageState });
  clients.push(client);
  if (viewport) await client.page.setViewportSize(viewport);
  await click(client, 'Play as guest');
  await until(() => labels(client), values => values.includes('Ready'), 'native title');
  await click(client, 'Ready');
  const snapshot = await until(() => state(),
    value => value.sessions.some(session =>
    session.playing && !clients.some(other => other !== client && other.group === session.group)),
  'Ready accepted by the authoritative host');
  const groups = snapshot.sessions.filter(session => session.playing).map(session => session.group);
  client.group = groups.find(group => !clients.some(other => other !== client && other.group === group));
  assert.ok(client.group, 'distinct live Rift participant');
  await until(() => state(), value => value.sessions.some(session => session.group === client.group &&
    session.mapId === 'br/main' && session.playerPhase === 1), 'Rift player spawned');
  assert.equal((await post(`/world/test/fixture?name=rift-protect&group=${client.group}`)).queued, true);
  const size = client.page.viewportSize();
  await client.page.mouse.move(size.width / 2, size.height / 2);
  await waitWorld(client.page, value => value.mapType === 22 && value.mapInitialized &&
    value.followedHandle > 0 && value.latestTick >= 10, 'native Rift world');
  await visible(client);
  return client;
}
async function visible(client, { map = 22, alive = true } = {}) {
  return until(async () => ({
    world: await readWorld(client.page), scene: await readWorldScene(client.page),
    labels: await labels(client),
  }), value => value.world.regionCount > 0 && value.world.mapType === map &&
    value.world.mapAsset && value.world.mapInitialized &&
    value.world.renderEntityCapacity > 0 && value.world.now - value.world.lastDraw < 400 &&
    value.world.connectingAlpha === 0 && value.scene.colors > 8 &&
    value.scene.opaquePixels > 70000 && !value.labels.some(text => /^Loading/.test(text)) &&
    (!alive || (value.world.visibleAmount > 0 && value.scene.flowerPixels > 100 &&
      Math.abs(value.scene.flowerOffset.x) < 40 && Math.abs(value.scene.flowerOffset.y) < 40)),
  'rendered native Rift scene');
}
async function capture(client, name, options) {
  const result = await visible(client, options);
  await client.page.screenshot({ path: path.join(output, `${name}.png`) });
  return result;
}
try {
  directory = await mkdtemp(path.join(tmpdir(), 'world-rift-browser-'));
  const database = path.join(directory, 'main.sqlite');
  const { publicKey, privateKey } = generateKeyPairSync('ed25519');
  const publicHex = publicKey.export({ type: 'spki', format: 'der' }).subarray(-32).toString('hex');
  const privateHex = privateKey.export({ type: 'pkcs8', format: 'der' }).subarray(-32).toString('hex');
  const startWithEnvironment = async (options, environment) => {
    const previous = new Map(Object.keys(environment).map(name => [name, process.env[name]]));
    try {
      Object.assign(process.env, environment);
      return await startWorldHost(options);
    } finally {
      for (const [name, value] of previous) {
        if (value === undefined) delete process.env[name];
        else process.env[name] = value;
      }
    }
  };
  mainHost = await startWithEnvironment({ database }, { WORLD_RIFT_PUBLIC_KEYS: publicHex });
  const registered = await fetch(new URL('/world/accounts/register', mainHost.url), {
    method: 'POST', headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ username: 'RiftBrowser', password: 'test-password' }),
  });
  assert.equal(registered.status, 201);
  const mainAccount = await registered.json();
  host = await startWithEnvironment({
    rift: true, nativeBinary: path.resolve('build/world/native/world_host_dev'), worldThreads: 2,
    riftMainUrl: mainHost.url,
  }, { WORLD_RIFT_PRIVATE_KEY: privateHex });
  browser = await launchBrowser();
  const desktop = await open(undefined, { cookies: [], origins: [{
    origin: new URL(mainHost.url).origin,
    localStorage: [{ name: 'cp6_player_id', value: mainAccount.token }],
  }] });
  await desktop.context.route(mainHost.url + '**', route => route.continue());
  const mobile = await open({ width: 390, height: 844 });
  report.desktop = await capture(desktop, 'desktop-main');
  report.mobile = await capture(mobile, 'mobile-main');
  for (const value of [report.desktop, report.mobile]) {
    assert.ok(value.scene.flowerPixels > 100, 'native player pixels');
    assert.ok(Math.abs(value.scene.flowerOffset.x) < 40 &&
      Math.abs(value.scene.flowerOffset.y) < 40, 'native player framing');
  }
  assert.equal(report.desktop.world.viewFlags & 8, 0, 'initial native Revive permission');
  assert.ok(report.desktop.labels.some(text => /^Player #\d{4}$/.test(text)), 'anonymous name');
  assert.ok(!report.desktop.labels.includes('Craft'), 'native Rift hides crafting');
  report.timer = await until(async () => ({
    desktop: await matchTimer(desktop), mobile: await matchTimer(mobile),
    desktopLabels: await labels(desktop), mobileLabels: await labels(mobile),
  }), value => value.desktop.duration === 3600 && value.mobile.duration === 3600 &&
    value.desktop.remaining > 3500 && value.desktop.remaining < 3600 &&
    Math.abs(value.desktop.remaining - value.mobile.remaining) <= 1 &&
    value.desktopLabels.includes('59 minutes') && value.mobileLabels.includes('59 minutes'),
  'native Rift remaining-time labels on desktop and mobile');
  report.timer.updated = await until(() => matchTimer(desktop), value =>
    value.remaining <= report.timer.desktop.remaining - 2,
  'native Rift remaining time counts down');

  const inventory = () => desktop.page.evaluate(() =>
    Module.HEAPU32[(5650824 + (1 * 10 + 1) * 4) >>> 2]);
  const beforePickup = await inventory();
  await post(`/world/test/fixture?name=rift-pickup&group=${desktop.group}`);
  report.pickup = await until(inventory, value => value > beforePickup,
    'picked-up Rift petal reaches the native inventory');
  report.pickupEquipment = await until(() => followed(desktop),
    value => value.equipment.some(item => item.type === 1 && item.rarity === 1),
    'picked-up Rift petal reaches the followed native loadout');
  assert.ok(report.pickupEquipment.equipment.some(item => item.type === 1 && item.rarity === 1),
    'Rift pickup is visible in a native equipment row');
  await desktop.page.screenshot({ path: path.join(output, 'desktop-pickup.png') });

  await post(`/world/test/kill?group=${mobile.group}`);
  await until(() => labels(mobile), values => values.includes('Revive'), 'native yellow Revive');
  const corpse = (await state()).sessions.find(session => session.group === mobile.group);
  report.revivePosition = { death: { x: corpse.bodyX, y: corpse.bodyY } };
  report.death = await capture(mobile, 'mobile-revive', { alive: false });
  await click(mobile, 'Revive');
  report.reviveClick = await mobile.page.evaluate(() => {
    const u32 = at => Module.HEAPU32[at >>> 2], root = u32(6243728);
    return { deathUiState: u32(5471220), views: u32(root + 576),
      outgoing: u32(root + 1408), nextSequence: u32(root + 1420) };
  });
  await until(() => labels(mobile), values => values.some(text => /revived soon/i.test(text)),
    'native pending Revive popup');
  report.reviveAccepted = await until(() => state(), value => value.sessions.some(session =>
    session.group === mobile.group && session.riftRevivePending), 'authoritative Revive accepted', 5000);
  report.pending = await capture(mobile, 'mobile-revive-pending', { alive: false });
  const mobileSize = mobile.page.viewportSize();
  await mobile.page.mouse.move(mobileSize.width / 2, mobileSize.height / 2);
  const revivedState = await until(() => state(), value => value.sessions.some(session => session.group === mobile.group &&
    session.mapId === 'br/main' && session.playerPhase === 1),
  'revived authoritative participant in Rift', 22000);
  const revivedSession = revivedState.sessions.find(session => session.group === mobile.group);
  report.revivePosition.revived = { x: revivedSession.bodyX, y: revivedSession.bodyY };
  assert.ok(Math.hypot(revivedSession.bodyX - corpse.bodyX, revivedSession.bodyY - corpse.bodyY) < 1,
    'Rift Revive returns the flower to its death position');
  const revived = await until(() => followed(mobile), value => value.healthAmount > 0,
    'native followed flower becomes alive after Revive');
  await mobile.page.waitForTimeout(2000);
  const stableRevived = await followed(mobile);
  assert.ok(stableRevived.healthAmount > 0, 'Revived flower remains alive after the respawn tick');
  report.reviveHealth = {
    amount: revived.healthAmount,
    stableAmount: stableRevived.healthAmount,
    flags: stableRevived.healthFlags,
  };
  await mobile.page.mouse.move(mobileSize.width / 2, mobileSize.height / 2);
  await waitWorld(mobile.page, value => (value.viewFlags & 8) !== 0, 'one-use native Revive gate');
  report.revived = await capture(mobile, 'mobile-revived');

  await post(`/world/test/kill?group=${mobile.group}`);
  await waitWorld(desktop.page, value => value.mapType === 29, 'native Victory room');
  await waitWorld(mobile.page, value => value.mapType === 25, 'native Hel');
  report.victory = await capture(desktop, 'desktop-victory', { map: 29 });
  report.hel = await capture(mobile, 'mobile-hel', { map: 25 });
  assert.equal((await matchTimer(desktop)).remaining, 0, 'Victory clears the match timer');
  assert.equal((await matchTimer(mobile)).remaining, 0, 'Hel clears the match timer');
  assert.ok(report.victory.labels.some(text => /winner of the match/.test(text)), 'native winner notice');
  const receiptResponse = desktop.page.waitForResponse(response =>
    response.url() === new URL('/world/rift/reward', host.url).href && response.status() === 200);
  await post(`/world/test/fixture?name=rift-reward-crown&group=${desktop.group}`);
  const { receipt } = await (await receiptResponse).json();
  assert.ok(receipt.startsWith('R2.'), 'native reward pickup delivered a timestamped receipt');
  await desktop.page.waitForURL(url => url.origin === new URL(mainHost.url).origin);
  await desktop.page.waitForSelector('#redeem-form');
  await until(
    () => desktop.page.evaluate(() => ({
      token: document.querySelector('#account-token').value,
      disabled: document.querySelector('#submit').disabled,
    })),
    value => value.token === mainAccount.token && !value.disabled,
    'manual Rift redemption form ready',
  );
  const preRedeem = await desktop.page.evaluate(() => ({
    receipt: document.querySelector('#receipt').value,
    token: document.querySelector('#account-token').value,
    localReward: localStorage.getItem('world_rift_rewards'),
    sessionReward: sessionStorage.getItem('world_rift_rewards'),
    fragment: location.hash,
  }));
  assert.equal(preRedeem.receipt, receipt, 'Rift reward page preserves the receipt for review');
  assert.equal(preRedeem.token, mainAccount.token, 'Rift reward page keeps the main account token');
  assert.equal(preRedeem.localReward, null, 'Reward receipt is not stored in localStorage');
  assert.equal(preRedeem.sessionReward, null, 'Reward receipt is not stored in sessionStorage');
  const connection = new DatabaseSync(database, { readOnly: true });
  try {
    assert.equal(connection.prepare(
      'SELECT count FROM inventory WHERE account=? AND type=118 AND rarity=9',
    ).get(mainAccount.token)?.count ?? 0, 0, 'Reward is not redeemed before manual submission');
  } finally {
    connection.close();
  }
  await desktop.page.click('#submit');
  await until(
    () => desktop.page.evaluate(() => !document.querySelector('#result').hidden),
    Boolean,
    'manual Rift redemption result',
  );
  const redeemed = await desktop.page.evaluate(() => ({
    title: document.querySelector('#result-title').textContent,
    message: document.querySelector('#result-message').textContent,
    receipt: document.querySelector('#receipt').value,
    fragment: location.hash,
    localValues: Object.values(localStorage),
    sessionValues: Object.values(sessionStorage),
  }));
  assert.match(redeemed.title, /兑换成功|已兑换/);
  assert.equal(redeemed.receipt, '', 'Redeemed receipt is cleared from the form');
  assert.equal(redeemed.fragment, '', 'Redeemed receipt is cleared from the URL fragment');
  assert.ok(!redeemed.localValues.includes(receipt) && !redeemed.sessionValues.includes(receipt),
    'Reward receipt is never persisted in browser storage');
  const redeemedConnection = new DatabaseSync(database, { readOnly: true });
  try {
    assert.equal(redeemedConnection.prepare(
      'SELECT count(*) AS count FROM forged_uniques WHERE owner=? AND type=118',
    ).get(mainAccount.token)?.count, 1, 'Crown belongs to the persistent main account');
    assert.equal(redeemedConnection.prepare('SELECT count(*) AS count FROM forged_uniques WHERE type=118')
      .get().count, 1, 'Crown has one unique owner');
  } finally {
    redeemedConnection.close();
  }
  await desktop.page.screenshot({ path: path.join(output, 'desktop-main-redemption.png') });
  report.reward = { delivered: true, redeemed: true, mainAccountPreserved: true, count: 1 };
  await post(`/world/test/kill?group=${mobile.group}`);
  await until(() => labels(mobile), values => values.includes('Continue'),
    'native Hel Continue screen');
  const deathState = await state();
  const deathTick = deathState.worlds.find(world => world.mapId === 'br/hel').tick;
  await until(() => state(), value => value.worlds.some(world =>
    world.mapId === 'br/hel' && world.tick >= deathTick + 20),
  'Rift host keeps running while the last participant is on the death screen');
  assert.ok((await labels(mobile)).includes('Continue'), 'native Continue remains available');
  await mobile.page.screenshot({ path: path.join(output, 'mobile-hel-continue.png') });
  await click(mobile, 'Continue');
  await until(() => labels(mobile), values => values.includes('Ready'),
    'native start page after Continue');
  await mobile.page.screenshot({ path: path.join(output, 'mobile-finished.png') });
  await until(async () => {
    try { await fetch(host.url); return false; } catch { return true; }
  }, Boolean, 'Rift host exits after all players finish');
  report.shutdown = { waitedForContinue: true, returnedToStartPage: true };
  for (const client of clients) {
    assert.deepEqual(client.errors, [], 'original runtime errors');
    assert.deepEqual(client.external, [], 'external requests');
  }
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', ...report }, null, 2));
  console.log(JSON.stringify({ result: 'pass', output, cases: Object.keys(report) }));
} catch (error) {
  for (const [index, client] of clients.entries()) {
    await client.page.screenshot({ path: path.join(output, `failure-${index}.png`) }).catch(() => {});
  }
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({
    message: error.message, report, state: await state().catch(() => null),
    labels: await Promise.all(clients.map(client => labels(client).catch(() => []))),
    clients: await Promise.all(clients.map(async client => ({
      group: client.group, errors: client.errors,
      requests: client.requests.map(({ url, method, type }) =>
        ({ path: new URL(url).pathname, method, type })),
      external: client.external.map(url => new URL(url).origin + new URL(url).pathname),
      world: await readWorld(client.page).catch(() => null),
      traffic: await client.page.evaluate(() => window.__worldProbe.events
        .filter(event => event.event !== 'frame' || event.direction === 'client-to-server')
        .map(({ event, relativeMs, connection, length, direction }) =>
          ({ event, relativeMs, connection, length, direction })).slice(-40)).catch(() => []),
    }))),
    nativeLog: host?.nativeLog,
  }, null, 2));
  throw error;
} finally {
  for (const client of clients) await client.context.close().catch(() => {});
  await browser?.close();
  await host?.close();
  await mainHost?.close();
  if (directory) await rm(directory, { recursive: true, force: true });
}

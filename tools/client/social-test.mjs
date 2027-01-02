import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { decodeObservedFrames } from './reconnect-test.mjs';
import { transport } from './protocol.mjs';

// Only durable fixture accounts are seeded. All social actions use the frozen
// client's keyboard and original canvas controls, with read-only observations.
const output = path.resolve(process.env.WORLD_SOCIAL_OUTPUT || 'reports/local/social');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-social-browser-'));
const database = path.join(temporary, 'guests.sqlite');
let host, browser;
const clients = [];
const retiredClients = [];
const until = async (read, predicate, description, timeout = 12000) => {
  const end = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < end);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
const labels = async client => (await readNativeUi(client.page, 100)).map(label => label.text);
const drawn = client => client.page.evaluate(() => window.__worldProbe.labels);
const serverState = async () => (await fetch(host.url + 'world/test/state')).json();
const connectedGroups = async () => [...new Set((await serverState()).connections
  .filter(item => item.kind === 'game' && item.session.identified)
  .map(item => item.session.group))];
async function socialState(client) {
  const scene = await readCombatScene(client.page);
  return client.page.evaluate(({ layout, scene }) => {
    const u32 = pointer => Module.HEAPU32[pointer >>> 2];
    const text = pointer => {
      const long = Module.HEAP8[pointer + 11] < 0;
      const begin = long ? u32(pointer) : pointer;
      const length = long ? u32(pointer + 4) : Module.HEAPU8[pointer + 11];
      return new TextDecoder().decode(Module.HEAPU8.subarray(begin, begin + length));
    };
    const root = scene.memoryRoots.componentRoot;
    const squadCount = root ? u32(root + 1096) : 0;
    const squad = squadCount === 1 ? u32(u32(root + 1104)) : 0;
    const guildCount = root ? u32(root + 1028) : 0;
    const guild = guildCount === 1 ? u32(u32(root + 1036)) : 0;
    const view = u32(u32(scene.memoryRoots.root + layout.world.views));
    const followed = view ? u32(view + layout.view.followedEntity) : 0;
    return {
      localHandle: followed ? u32(followed + layout.entity.handle) : 0,
      players: scene.entities.filter(entity => entity.player).map(entity => ({
        handle: entity.handle, level: Module.HEAPU16[(entity.player + 12) >>> 1],
        rarity: Module.HEAPU8[entity.player + 14],
        color: Array.from(Module.HEAPU8.subarray(
          4423008 + Module.HEAPU8[entity.player + 14] * 3,
          4423011 + Module.HEAPU8[entity.player + 14] * 3)),
      })),
      guildMembers: guild ? Array.from({ length: 100 }, (_, index) => {
        const entity = u32(guild + 3568 + index * 12);
        return { name: text(guild + 32 + index * 12),
          flower: entity ? u32(entity + layout.entity.handle) : 0,
          online: Boolean(Module.HEAPU8[guild + 2444 + index] & 4),
          canSquad: Boolean(Module.HEAPU8[guild + 2444 + index] & 32),
          occupied: Boolean(Module.HEAPU8[guild + 2444 + index] & 1) };
      }).filter(member => member.occupied) : [],
      squadCount,
      teammates: squad ? Array.from({ length: 4 }, (_, index) => ({
        name: text(squad + 76 + index * 12), flower: u32(squad + 12 + index * 4),
        occupied: Boolean(Module.HEAPU8[squad + 204 + index] & 1),
      })).filter(member => member.occupied) : [],
    };
  }, { layout: runtimeLayout, scene });
}
async function guildPixels(client) {
  return client.page.evaluate(() => {
    const canvas = document.querySelector('#canvas');
    const rect = canvas.getBoundingClientRect(), scale = canvas.width / rect.width;
    const x = Math.round((rect.width - 100) * scale), y = Math.round(10 * scale);
    const width = Math.round(100 * scale), height = Math.round(105 * scale);
    const data = canvas.getContext('2d').getImageData(x, y, width, height).data;
    const color = Array.from(Module.HEAPU8.subarray(442968, 442971));
    let count = 0;
    for (let index = 0; index < data.length; index += 4) {
      // Native minimap scaling and unfocused-window opacity blend edge pixels.
      if (color.every((value, channel) => Math.abs(value - data[index + channel]) < 45) &&
          data[index + 1] > data[index] + 80 && data[index + 2] > data[index] + 80) ++count;
    }
    return { color, count };
  });
}
async function clickPoint(client, x, y) {
  await client.page.mouse.move(x, y);
  await client.page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await client.page.mouse.click(x, y, { delay: 60 });
  await client.page.evaluate(() => new Promise(resolve =>
    requestAnimationFrame(() => requestAnimationFrame(resolve))));
  await client.page.mouse.move(640, 450);
}
async function clickLabel(client, text) {
  await client.page.waitForTimeout(350);  // Let the native menu opening animation settle.
  const values = await until(() => readNativeUi(client.page),
    values => values.some(label => label.text === text), `original ${text} control`);
  const label = values.find(label => label.text === text);
  await clickPoint(client, label.x, label.y);
}
async function account(name, rarity = 0) {
  const previousGroups = new Set((await serverState()).connections.map(value => value.session.group));
  const first = await observedPage(browser, host.url);
  const token = await until(() => first.page.evaluate(() => localStorage.getItem('cp6_player_id')),
    value => /^[a-f0-9]{64}$/.test(value ?? ''), 'fixture guest identity');
  const storageState = await first.context.storageState();
  await first.context.close();
  const db = new DatabaseSync(database);
  try {
    db.exec('PRAGMA busy_timeout=2500');
    db.prepare('UPDATE profiles SET name=?,experience=1000000,version=version+1 WHERE account=?')
      .run(name, token);
    if (rarity) {
      db.prepare('INSERT INTO inventory(account,type,rarity,count) VALUES(?,1,?,1)').run(token, rarity);
      db.prepare('UPDATE equipment SET rarity=? WHERE account=? AND slot=0').run(rarity, token);
    }
  } finally { db.close(); }
  const client = await observedPage(browser, host.url, { storageState });
  client.name = name;
  client.errorStacks = [];
  client.page.on('pageerror', error => client.errorStacks.push(error.stack));
  clients.push(client);
  await client.page.evaluate(() => {
    window.__socialLevelColors = [];
    window.__socialNameColors = [];
    const original = CanvasRenderingContext2D.prototype.fillText;
    CanvasRenderingContext2D.prototype.fillText = function(text, ...args) {
      if (/^Lvl \d+$/.test(String(text))) {
        window.__socialLevelColors.push({ text: String(text), color: this.fillStyle });
        if (window.__socialLevelColors.length > 200) window.__socialLevelColors.shift();
      }
      if (String(text).includes('Social_')) {
        window.__socialNameColors.push({ text: String(text), color: this.fillStyle });
        if (window.__socialNameColors.length > 200) window.__socialNameColors.shift();
      }
      return original.call(this, text, ...args);
    };
  });
  const entered = async () => (await serverState()).connections.some(value =>
    value.session.playing && value.session.identified && !previousGroups.has(value.session.group));
  const deadline = Date.now() + 12000;
  let attempts = 0, nextClick = 0;
  while (Date.now() < deadline) {
    if (await entered()) break;
    const ready = (await readNativeUi(client.page)).find(label => label.text === 'Ready');
    if (ready && attempts < 5 && Date.now() >= nextClick) {
      // The frozen Ready hit target races its first canvas resize. Retry the
      // currently drawn native label until the host reports the new session.
      await clickPoint(client, ready.x, ready.y);
      ++attempts;
      nextClick = Date.now() + 1200;
    }
    await client.page.waitForTimeout(100);
  }
  if (!(await entered())) {
    throw new Error('Ready was not accepted after ' + attempts + ' native clicks');
  }
  await until(() => labels(client), values => values.some(value => value.startsWith('Lvl ')), 'original flower HUD');
  await client.page.mouse.move(640, 450);
  const current = await until(serverState, state => state.connections.some(value =>
    value.session.playing && !previousGroups.has(value.session.group)), 'new playing client group');
  client.group = current.connections.find(value =>
    value.session.playing && !previousGroups.has(value.session.group)).session.group;
  await until(() => labels(client),
    values => values.some(value => value.startsWith('Lvl ')) && !values.includes('Loading...'),
    'visible original game HUD after entry');
  client.entryImmunity = await until(() => readCombatScene(client.page),
    scene => scene.entities.some(entity => entity.player && (entity.effectFlags & 32)),
    'native yellow entry immunity');
  return client;
}
async function say(client, message) {
  await client.page.mouse.move(639, 450);
  await client.page.mouse.move(640, 450);
  await client.page.keyboard.press('Enter');
  await client.page.waitForTimeout(100);
  await client.page.keyboard.insertText(message);
  await client.page.waitForTimeout(100);
  await client.page.keyboard.press('Enter');
  await client.page.waitForTimeout(200);
}
async function inviteGuild(leader, member) {
  // New accounts spawn in Garden; keep the inviter within the real 2500-unit
  // range instead of relying on where earlier menu interactions left it.
  const response = await fetch(host.url + `world/test/fixture?name=empty&group=${leader.group}`,
    { method: 'POST' });
  assert.equal(response.status, 200);
  await until(serverState, state => {
    const sessions = state.connections.map(value => value.session);
    const from = sessions.find(value => value.group === leader.group);
    const to = sessions.find(value => value.group === member.group);
    return from && to && from.mapId === to.mapId &&
      Math.hypot(from.bodyX - to.bodyX, from.bodyY - to.bodyY) < 500;
  }, 'nearby guild invitation fixture applied');
  await say(leader, `/guild-invite ${member.name}`);
  await until(() => drawn(member), values => values.some(value => value.includes('invited to join')),
    'native guild invitation delivered');
  await clickPoint(member, 118, 28);
  await clickLabel(member, 'Accept');
}
try {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'), database });
  browser = await launchBrowser();
  const alice = await account('Social_Alice');
  await alice.page.screenshot({ path: path.join(output, 'entry-immunity.png') });
  const bob = await account('Social_Bob', 4);
  await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
  const playerLevels = await until(() => socialState(bob),
    value => value.players.length === 2 && value.players.every(player => player.level > 1),
    'other player native level');
  assert.equal(new Set(playerLevels.players.map(player => player.level)).size, 1,
    'Both accounts have equal XP and must display equal levels');
  assert.equal(playerLevels.players.find(player => player.handle === playerLevels.localHandle).rarity, 4);
  assert.equal(playerLevels.players.find(player => player.handle !== playerLevels.localHandle).rarity, 0);
  await say(alice, 'Hello flower');
  const yellow = await alice.page.evaluate(() => '#' +
    Array.from(Module.HEAPU8.subarray(4429856, 4429859))
      .map(value => value.toString(16).padStart(2, '0')).join(''));
  const ownNameColors = await until(() => alice.page.evaluate(() => window.__socialNameColors),
    values => values.some(value => value.text.includes('Social_Alice') &&
      value.color.toLowerCase() === yellow), 'native own chat sender yellow');
  await alice.page.screenshot({ path: path.join(output, 'own-chat-yellow.png') });
  await until(() => drawn(bob), values => values.some(value => value.includes('Hello flower')), 'received native local chat');
  const overhead = await until(() => readNativeUi(bob.page),
    values => values.some(label => label.text === 'Hello flower' && label.x > 300 && label.y < 700),
    'native chat text above the flower');
  await bob.page.screenshot({ path: path.join(output, 'chat-overhead.png') });
  await say(bob, '/w Social_Alice 私聊🌸');
  await until(() => drawn(alice), values => values.some(value => value.includes('私聊🌸')), 'received native whisper');
  await say(alice, '/guild-create Flowers FL');
  await until(() => drawn(alice), values => values.includes('Guild created.'), 'guild creation committed');
  await say(alice, '/guild-invite Social_Bob');
  await until(() => drawn(bob), values => values.some(value => value.includes('invited to join')), 'guild invitation');
  // Original Guild castle icon in the 1280x900 toolbar.
  await clickPoint(bob, 118, 28);
  await until(() => labels(bob), values => values.includes('Accept'), 'native guild invitation panel');
  await bob.page.waitForTimeout(350);
  await bob.page.screenshot({ path: path.join(output, 'guild-invitation.png') });
  await clickLabel(bob, 'Accept');
  await until(async () => {
    const db = new DatabaseSync(database, { readOnly: true });
    try { return db.prepare('SELECT count(*) AS members FROM guild_members').get().members; }
    finally { db.close(); }
  }, count => count === 2, 'native guild acceptance committed');
  await bob.page.waitForTimeout(350);
  if (!(await labels(bob)).includes('Flowers')) await clickPoint(bob, 118, 28);
  await until(() => labels(bob), values => values.includes('Flowers'), 'native guild name');
  await bob.page.waitForTimeout(350);
  await until(() => labels(bob), values => values.includes('Garden'), 'native guild member map');
  await until(() => labels(bob), values => values.includes('Squad'), 'native guild squad control');
  await until(() => labels(bob), values => values.includes('[FL]'), 'native flower guild tag');
  await bob.page.screenshot({ path: path.join(output, 'guild-roster.png') });
  await clickPoint(bob, 118, 28);
  await until(() => labels(bob), values => !values.includes('Flowers'), 'closed native guild panel');
  await alice.page.mouse.move(640, 450);
  // Separate the native minimap dots while keeping both flowers nearby for invites.
  await bob.page.mouse.move(1000, 450);
  await bob.page.waitForTimeout(1600);
  await bob.page.mouse.move(640, 450);
  await bob.page.waitForTimeout(600);
  // The viewer's own row never offers a Squad button (a flower cannot squad with itself).
  const guildMarkers = await until(() => socialState(alice),
    value => value.guildMembers.length === 2 && value.guildMembers.every(member => member.flower) &&
              value.guildMembers.some(member => member.name === 'Social_Bob' && member.canSquad),
    'same-map guild flower references');
  const blueDot = await until(() => guildPixels(alice), value => value.count > 0,
    'native blue guild minimap pixels');
  const expectedLevelColor = playerLevels.players.find(player => player.rarity === 4).color;
  const cssColor = '#' + expectedLevelColor.map(value => value.toString(16).padStart(2, '0')).join('');
  const levelColors = await until(() => alice.page.evaluate(() => window.__socialLevelColors),
    values => values.some(value => value.color.toLowerCase() === cssColor), 'native Legendary level label color');
  await alice.page.screenshot({ path: path.join(output, 'guild-blue-dot-and-level-color.png') });
  await say(alice, '/squad-invite Social_Bob');
  await clickLabel(bob, 'Join');
  await until(() => drawn(bob), values => values.includes('Joined squad.'), 'native squad acceptance committed');
  const rosters = [];
  for (const [client, teammate] of [[alice, bob], [bob, alice]]) {
    const roster = await until(() => socialState(client),
      value => value.teammates.length === 1 && value.teammates[0].name === teammate.name,
      'native squad roster contains only the teammate');
    assert.notEqual(roster.teammates[0].flower, roster.localHandle,
      'The native squad roster must exclude the local flower');
    rosters.push({ viewer: client.name, ...roster });
  }
  await say(alice, '/squad squad-only');
  await until(() => drawn(bob), values => values.some(value => value.includes('squad-only')), 'native squad channel');
  await alice.page.screenshot({ path: path.join(output, 'chat-and-squad.png') });
  await clickPoint(alice, 118, 28);
  await until(() => labels(alice), values => values.includes('Flowers'), 'native leader guild panel');
  await alice.page.waitForTimeout(350);
  await until(() => labels(alice), values => values.includes('Kick'), 'native guild leader controls');
  await alice.page.screenshot({ path: path.join(output, 'guild-leader.png') });
  await clickPoint(alice, 118, 28);
  await say(bob, '/squad-leave');
  for (const client of [alice, bob]) {
    await until(() => socialState(client), value => value.squadCount === 0, 'native singleton squad dissolution');
  }
  await say(bob, '/squad-invite Social_Alice');
  await clickLabel(alice, 'Join');
  await until(() => socialState(alice), value => value.teammates.length === 1,
    'former last member accepted a new squad invite');
  const transferResponse = await fetch(host.url +
    `world/test/transfer?group=${bob.group}&map=desert&operation=social-leave-map`, { method: 'POST' });
  assert.equal(transferResponse.status, 200);
  const transfer = await transferResponse.json();
  assert.ok(['active', 'completed'].includes(transfer.status), JSON.stringify(transfer));
  const afterTransfer = await until(() => socialState(alice),
    value => value.squadCount === 0 &&
      value.guildMembers.some(member => member.name === bob.name && member.flower === 0 &&
        member.online && !member.canSquad),
    'map change clears native squad and guild map marker');
  const blueAfterTransfer = await until(() => guildPixels(alice), value => value.count === 0,
    'cross-map guild marker disappears');
  const offline = await account('Social_Aaron');
  await inviteGuild(alice, offline);
  await until(() => socialState(bob), value => value.guildMembers.length === 3,
    'third native guild member');
  const mixedOffline = await account('social_abel');
  const mixedOnline = await account('social_bella');
  for (const member of [mixedOffline, mixedOnline]) {
    await inviteGuild(alice, member);
  }
  await until(() => socialState(bob), value => value.guildMembers.length === 5,
    'mixed-case native guild members');
  await mixedOffline.context.close();
  retiredClients.push(mixedOffline);
  clients.splice(clients.indexOf(mixedOffline), 1);
  await offline.context.close();
  retiredClients.push(offline);
  clients.splice(clients.indexOf(offline), 1);
  // Disconnected sessions remain online until logical session expiry.
  await until(connectedGroups, groups => groups.length === clients.length &&
    clients.every(client => groups.includes(client.group)),
    'closed browser sockets detached from host');
  const expireOffline = await fetch(host.url + 'world/test/expire-sessions', { method: 'POST' });
  assert.equal(expireOffline.status, 200);
  const expectedOrder = [alice.name, mixedOnline.name, bob.name, offline.name, mixedOffline.name];
  const ranked = await until(() => socialState(bob), value =>
    JSON.stringify(value.guildMembers.map(member => member.name)) === JSON.stringify(expectedOrder) &&
      value.guildMembers.slice(0, 3).every(member => member.online) &&
      value.guildMembers.slice(3).every(member => !member.online),
    'guild roster ranks leader, online and offline with case-insensitive names in each tier');
  await alice.context.close();
  retiredClients.push(alice);
  clients.splice(clients.indexOf(alice), 1);
  await until(connectedGroups, groups => groups.length === clients.length &&
    clients.every(client => groups.includes(client.group)),
    'closed leader browser socket detached from host');
  const expireLeader = await fetch(host.url + 'world/test/expire-sessions', { method: 'POST' });
  assert.equal(expireLeader.status, 200);
  const offlineLeader = await until(() => socialState(bob), value =>
    JSON.stringify(value.guildMembers.map(member => member.name)) === JSON.stringify(expectedOrder) &&
      !value.guildMembers[0].online && value.guildMembers[1].online && value.guildMembers[2].online,
    'offline leader remains first before online members');
  for (const client of [...clients, ...retiredClients]) {
    assert.deepEqual(client.errors, [], 'original runtime errors');
    assert.deepEqual(client.external, [], 'external requests');
  }
  await writeFile(path.join(output, 'report.json'), JSON.stringify({
    passed: true, localChat: true, whisper: true, guildMenu: true, squadInvite: true,
    playerLevels, rosters, guildMarkers, blueDot, levelColors, transfer, afterTransfer, blueAfterTransfer,
    ownNameColors, yellow, ranked, offlineLeader,
    entryImmunity: alice.entryImmunity.entities.filter(entity => entity.player),
    singletonReinvite: true, mapChangeLeavesSquad: true,
    overhead: overhead.find(label => label.text === 'Hello flower'),
    runtimeErrors: [...clients, ...retiredClients].flatMap(client => client.errors),
  }, null, 2) + '\n');
  console.log('Original browser social chat, commands, guild menu and squad invitation passed');
} catch (error) {
  for (let index = 0; index < clients.length; ++index) {
    await clients[index].page.screenshot({ path: path.join(output, `failure-${index}.png`) }).catch(() => {});
  }
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({
    error: String(error),
    clients: await Promise.all(clients.map(async client => ({
      name: client.name, labels: await readNativeUi(client.page), drawn: await drawn(client),
      errors: client.errors, errorStacks: client.errorStacks,
      requests: (await decodeObservedFrames(client.page)).filter(frame =>
        frame.direction === 'client-to-server' && frame.opcode === transport.client_reliable),
    }))),
    server: host ? await (await fetch(host.url + 'world/test/state')).json() : undefined,
    hostLog: host?.nativeLog,
  }, null, 2) + '\n');
  throw error;
} finally {
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

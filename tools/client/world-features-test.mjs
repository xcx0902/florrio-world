import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readWorld } from './world-observation.mjs';
import { waitMapScene } from './map-observation.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

// Exercise the frozen client with its original keyboard/mouse handlers. SQLite
// seeds only this test's disposable profile; Wasm inspection is read-only.
const temporary = await mkdtemp(path.join(tmpdir(), 'world-features-'));
const database = path.join(temporary, 'guests.sqlite');
const switchesOnly = process.argv.includes('--antennae-switches');
const realtimeOnly = switchesOnly || process.argv.includes('--antennae-realtime');
const mapsOnly = process.argv.includes('--homepage-maps');
const loadoutsOnly = process.argv.includes('--loadouts');
const output = path.resolve('reports/local/world-features', switchesOnly ? 'antennae-switches' :
  realtimeOnly ? 'antennae-realtime' : mapsOnly ? 'homepage-maps' : loadoutsOnly ? 'loadouts' : '.');
await mkdir(output, { recursive: true });
let host, browser, observed, identity;
const samples = [];
const pageErrors = [];
const sql = (query, parameters = []) => JSON.parse(execFileSync('python3', [
  '-c', 'import sqlite3,json,sys\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' rows=db.execute(sys.argv[2],json.loads(sys.argv[3])).fetchall()\n' +
    ' print(json.dumps(rows))',
  database, query, JSON.stringify(parameters),
], { encoding: 'utf8' }));
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 20000;
  do {
    const value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 50));
  } while (Date.now() < deadline);
  throw new Error(`Timed out: ${description}`);
};

// Follow text through the original cached label canvases so clicks can use
// the native label's actual on-screen position at any viewport size.
function installFeatureUiProbe() {
  const socketClosures = [];
  const close = WebSocket.prototype.close;
  WebSocket.prototype.close = function(...args) {
    socketClosures.push({ connection: this.__worldConnection, now: performance.now(),
      code: args[0] ?? null, stack: new Error('Native WebSocket.close').stack });
    if (socketClosures.length > 100) socketClosures.shift();
    return close.apply(this, args);
  };
  window.__featureSocketClosures = socketClosures;
  const labels = new WeakMap();
  const rendered = new Map();
  const images = [];
  const transformPoint = (matrix, x, y) => ({
    x: matrix.a * x + matrix.c * y + matrix.e,
    y: matrix.b * x + matrix.d * y + matrix.f,
  });
  const record = (canvas, text, x, y) => {
    if (canvas.id === 'canvas') rendered.set(text, { text, x, y, now: performance.now() });
    else {
      const values = labels.get(canvas) ?? new Map();
      values.set(text, { text, x, y });
      labels.set(canvas, values);
    }
  };
  const fillText = CanvasRenderingContext2D.prototype.fillText;
  CanvasRenderingContext2D.prototype.fillText = function(text, x, y, ...rest) {
    const value = String(text);
    const result = fillText.call(this, text, x, y, ...rest);
    const metrics = this.measureText(value);
    const center = transformPoint(this.getTransform(),
      x + (metrics.actualBoundingBoxRight - metrics.actualBoundingBoxLeft) / 2,
      y + (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) / 2);
    record(this.canvas, value, center.x, center.y);
    return result;
  };
  const drawImage = CanvasRenderingContext2D.prototype.drawImage;
  CanvasRenderingContext2D.prototype.drawImage = function(source, ...args) {
    const result = drawImage.call(this, source, ...args);
    if (this.globalAlpha < 0.1) return result;
    const [sx, sy, sw, sh, dx, dy, dw, dh] = args.length === 8 ? args
      : [0, 0, source.width, source.height, args[0], args[1],
        args.length === 4 ? args[2] : source.width, args.length === 4 ? args[3] : source.height];
    const matrix = this.getTransform();
    if (this.canvas.id === 'canvas') {
      const center = transformPoint(matrix, dx + dw / 2, dy + dh / 2);
      images.push({ now: performance.now(), alpha: this.globalAlpha,
        centerX: center.x, centerY: center.y });
      if (images.length > 6000) images.splice(0, images.length - 6000);
    }
    const values = labels.get(source);
    if (!values) return result;
    for (const label of values.values()) {
      if (label.x < sx || label.x > sx + sw || label.y < sy || label.y > sy + sh) continue;
      const point = transformPoint(matrix, dx + (label.x - sx) * dw / sw,
        dy + (label.y - sy) * dh / sh);
      record(this.canvas, label.text, point.x, point.y);
    }
    return result;
  };
  for (const method of ['fill', 'stroke']) {
    const original = CanvasRenderingContext2D.prototype[method];
    CanvasRenderingContext2D.prototype[method] = function(...args) {
      const result = original.apply(this, args);
      if (this.canvas.id === 'canvas' && this.globalAlpha > 0.1) {
        const matrix = this.getTransform();
        images.push({ now: performance.now(), alpha: this.globalAlpha,
          centerX: matrix.e, centerY: matrix.f, method });
        if (images.length > 6000) images.splice(0, images.length - 6000);
      }
      return result;
    };
  }
  window.__featureUiProbe = { rendered, images };
}

const readUiLabels = page => page.evaluate(() => Array.from(window.__featureUiProbe.rendered.values())
  .filter(label => performance.now() - label.now < 500));
const readNativeImages = page => page.evaluate(() => ({ now: performance.now(),
  images: window.__featureUiProbe.images.filter(image => performance.now() - image.now < 500) }));

// The original world reader stores slot_counter; f2385 turns count+1 into
// the native hotbar label. The version-bound offsets live in runtimeLayout.
const readFeatureHud = page => page.evaluate(layout => {
  const root = layout.globals.world;
  const u32 = p => Module.HEAPU32[p >>> 2];
  const f32 = p => Module.HEAPF32[p >>> 2];
  const f64 = p => new DataView(Module.HEAPU8.buffer).getFloat64(p, true);
  const view = u32(root + layout.world.viewCount) ? u32(u32(root + layout.world.views)) : 0;
  const owner = u32(root + layout.world.rendererOwner);
  const renderer = owner ? owner + layout.renderer.ownerOffset : 0;
  const componentRoot = u32(u32(root + layout.world.entityChunks));
  return {
    visitedMaps: Module.HEAPU16[layout.globals.visitedMaps >>> 1],
    homepage: { worldTimeComponentPresent: Module.HEAPU8[root + layout.world.clockPresent],
      connected: Module.HEAPU8[layout.globals.connected],
      restricted: Module.HEAPU8[layout.globals.restricted], restrictedUntil: f64(layout.globals.restrictedUntil),
      monotonicMs: owner ? f64(owner + layout.renderer.monotonicMilliseconds) : null,
      now: owner ? f64(owner + layout.renderer.unixSeconds) : null },
    settings: { initialized: Boolean(Module.HEAPU8[layout.globals.settingsInitialized]),
      autoSave: Boolean(Module.HEAPU8[layout.globals.autoSave]),
      selected: Module.HEAP32[layout.globals.selectedLoadout >>> 2],
      loadouts: Array.from({ length: layout.loadout.count }, (_, index) => ({ index,
        equipment: Array.from({ length: layout.loadout.slots }, (_, slot) => ({ slot,
          type: Module.HEAPU8[layout.globals.loadouts + layout.loadout.bytes * index + slot * layout.loadout.descriptorBytes],
          rarity: Module.HEAPU8[layout.globals.loadouts + layout.loadout.bytes * index + slot * layout.loadout.descriptorBytes + 1] })).filter(item => item.type),
        zoom: f32(layout.globals.loadouts + layout.loadout.bytes * index + layout.loadout.zoom),
      })).filter(item => item.equipment.length) },
    slots: Array.from({ length: Math.min(u32(componentRoot + layout.ecs.rechargeCount), 32) }, (_, index) => {
      const slot = u32(u32(componentRoot + layout.ecs.recharge) + index * 4);
      return { slot: Module.HEAPU8[slot + layout.recharge.index], encoded: u32(slot + layout.recharge.counter) };
    }),
    widgets: Array.from({ length: Math.min(u32(layout.globals.rechargeWidgetCount), 32) }, (_, index) => {
      const widget = u32(layout.globals.rechargeWidgets) + index * layout.rechargeWidget.bytes;
      return { slot: Module.HEAP32[(widget + layout.rechargeWidget.index) >>> 2],
        type: Module.HEAPU8[widget + layout.rechargeWidget.type], rarity: Module.HEAPU8[widget + layout.rechargeWidget.rarity],
        visible: Boolean(Module.HEAPU8[widget + layout.rechargeWidget.visible] & 1),
        counter: u32(widget + layout.rechargeWidget.counter),
        state: Module.HEAPU8[widget + layout.rechargeWidget.state] };
    }),
    view: view ? { zoom: f32(view + layout.view.zoom), x: f32(view + layout.view.cameraX),
      y: f32(view + layout.view.cameraY) } : null,
    camera: renderer ? { x: f32(renderer + layout.renderer.cameraX), y: f32(renderer + layout.renderer.cameraY),
      zoom: f32(renderer + layout.renderer.cameraZoom), width: u32(renderer + layout.renderer.cameraWidth),
      height: u32(renderer + layout.renderer.cameraHeight) } : null,
  };
}, runtimeLayout);
// Match each distant authoritative mob against the original client ECS.
const sameMob = (native, entity) => native.mob?.type === entity.type &&
  native.mob.rarity === entity.rarity && Math.hypot(native.x - entity.x, native.y - entity.y) < 20;
const rootMatches = (hud, selected, counter) => {
  for (const slot of [0, 1, 3]) {
    const encoded = hud.slots.find(item => item.slot === slot)?.encoded ?? 0;
    const widget = hud.widgets.find(item => item.slot === slot);
    if (slot === selected) {
      if (encoded !== counter + 1 || !widget?.visible || widget.counter !== counter) return false;
    } else if (encoded !== 0 || widget?.visible) return false;
  }
  return true;
};

const nativeProtocol = () => (host?.nativeLog ?? '').split('\n').flatMap(line => {
  try {
    const item = JSON.parse(line);
    return ['protocol-result', 'socket-close'].includes(item.event)
      ? [{ event: item.event, connection: item.connection, close: item.close, reason: item.reason }] : [];
  } catch { return []; }
});

const sessionSummary = session => session ? Object.fromEntries([
  'group', 'epoch', 'identified', 'currentController', 'playing', 'mapId', 'worldInstance',
  'life', 'received', 'sent', 'requestAck', 'queuedTick', 'confirmedTick', 'pendingProjections',
  'resyncCount', 'fullResyncs', 'physicalConnections', 'unsupportedTypes',
].map(key => [key, session[key] ?? null])) : null;
const connectionSummary = state => state?.connections.map(connection => ({
  connection: connection.connection ?? connection.id ?? null,
  kind: connection.kind, session: sessionSummary(connection.session),
}));

const run = async () => {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'), database });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  page.on('pageerror', error => {
    if (pageErrors.length < 100) pageErrors.push({ at: Date.now(), name: error.name,
      message: error.message, stack: error.stack });
  });
  await observed.context.addInitScript(installFeatureUiProbe);
  const scene = () => readCombatScene(page);
  const hud = () => readFeatureHud(page);
  const diagnostic = async () => (await fetch(host.url + 'world/test/state')).json();
  const sessions = async () => (await diagnostic()).connections.map(c => c.session)
    .filter(s => s?.identified && s.currentController);
  const post = async route => {
    const response = await fetch(host.url + route, { method: 'POST' });
    assert.equal(response.status, 200);
    const value = await response.json();
    assert.ok(!value.error, value.error);
    return value;
  };
  const step = async steps => {
    for (let remaining = steps; remaining > 0; remaining -= 20) {
      await post(`world/test/clock?mode=step&steps=${Math.min(remaining, 20)}`);
      await page.waitForTimeout(150);
    }
  };
  const login = async () => {
    await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')),
      Boolean, 'guest login');
    await page.mouse.click(640, 397);
    await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Ready')),
      Boolean, 'Ready page');
  };
  const enter = async ({ freeze = false } = {}) => {
    await login();
    // Ready's first native hit test can race the canvas resize after a reload.
    for (let attempt = 0; attempt < 6; ++attempt) {
      await page.mouse.click(709, 464);
      await page.waitForTimeout(350);
      if ((await sessions()).some(s => s.playing && s.life)) break;
    }
    if (freeze) await post('world/test/clock?mode=manual');
    await until(scene, value => value.entities.some(entity => entity.player), 'world entry');
    await page.mouse.move(640, 450);
  };
  const equipment = () => sql('SELECT slot,type,rarity FROM equipment WHERE account=? ORDER BY slot', [identity]);
  const clickLabel = async text => {
    const labels = await until(() => readUiLabels(page), values => values.some(label => label.text === text),
      `visible native label ${text}`);
    const label = labels.find(label => label.text === text);
    // Canvas buttons update their hover hit test during the original draw loop.
    await page.mouse.move(label.x, label.y);
    await page.evaluate(() => new Promise(resolve =>
      requestAnimationFrame(() => requestAnimationFrame(resolve))));
    await page.mouse.click(label.x, label.y, { delay: 60 });
  };
  const swap = async (key, primary, expected) => {
    await page.keyboard.press(key);
    await until(equipment, rows => (rows.find(row => row[0] === primary)?.[1] ?? 0) === expected,
      `original reserve key ${key}`);
    await step(4);
  };

  await login();
  identity = await page.evaluate(() => localStorage.cp6_player_id);
  if (!mapsOnly) {
  if (!loadoutsOnly) {
  sql('DELETE FROM equipment WHERE account=?', [identity]);
  for (const [slot, type, rarity] of [[0, 65, 2], [1, 65, 2], [2, 17, 8], [3, 65, 0], [4, 1, 0]]) {
    sql('INSERT INTO equipment(account,slot,type,rarity) VALUES(?,?,?,?)', [identity, slot, type, rarity]);
    sql('INSERT INTO inventory(account,type,rarity,count) VALUES(?,?,?,3) ' +
      'ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,3)', [identity, type, rarity]);
  }
  sql('UPDATE profiles SET version=version+1 WHERE account=?', [identity]);
  await page.reload();
  if (realtimeOnly) {
    // Keep the ecology and original renderer running continuously. A paused
    // clock would conceal an admission or retained-projection backlog failure.
    await enter();
    await until(hud, value => Math.abs(value.view?.zoom - 0.1) < 0.00001, 'realtime Antennae zoom');
    const initialClock = (await hud()).homepage;
    assert.ok(initialClock.worldTimeComponentPresent && initialClock.monotonicMs > 0,
      'native world clocks are initialized');
    assert.ok(Math.abs(initialClock.now - Date.now() / 1000) < 5, 'native wall clock uses Unix seconds');
    const initial = await diagnostic();
    const controller = initial.connections.map(c => c.session)
      .find(session => session?.identified && session.currentController && session.playing);
    assert.ok(controller, 'realtime Antennae controller connected');
    const initialTick = initial.worlds.find(world => world.worldInstance === controller.worldInstance).tick;
    const start = Date.now();
    for (let second = 1; second <= 10; ++second) {
      await page.waitForTimeout(1000);
      const state = await diagnostic();
      const connected = state.connections.map(c => c.session).find(session =>
        session?.currentController && session.group === controller.group && session.playing);
      const world = connected && state.worlds.find(world => world.worldInstance === connected.worldInstance);
      samples.push({ phase: 'antennae-realtime', second, tick: world?.tick ?? null,
        queuedTick: connected?.queuedTick ?? null, confirmedTick: connected?.confirmedTick ?? null,
        controller: sessionSummary(connected), connections: connectionSummary(state),
        clock: (await hud()).homepage, transport: state.transport });
      assert.ok(connected, `realtime Antennae controller connected after ${second} seconds`);
    }
    const state = await diagnostic();
    assert.ok(state.worlds.find(world => world.worldInstance === controller.worldInstance).tick > initialTick,
      'realtime authoritative simulation advances');
    assert.ok(Date.now() - start >= 10000, 'continuous realtime observation lasts at least ten seconds');
    assert.ok((await hud()).homepage.monotonicMs > initialClock.monotonicMs + 1000,
      'native high resolution clock advances during realtime snapshots');
    assert.ok(samples.at(-1).clock.monotonicMs > samples.at(-2).clock.monotonicMs,
      'native high resolution clock keeps advancing through the final realtime sample');
    if (switchesOnly) {
      for (let cycle = 1; cycle <= 16; ++cycle) {
        for (const equipped of [false, true]) {
          await page.keyboard.press('3');
          await until(equipment, rows => (rows.find(row => row[0] === 2)?.[1] ?? 0) ===
            (equipped ? 17 : 0), `Antennae switch ${cycle}: saved equipment`);
          await until(hud, value => Math.abs(value.view?.zoom - (equipped ? 0.1 : 1)) < 0.00001,
            `Antennae switch ${cycle}: native camera`);
          const state = await diagnostic();
          const connected = state.connections.map(c => c.session).find(session =>
            session?.currentController && session.group === controller.group && session.playing);
          samples.push({ phase: 'antennae-switch', cycle, equipped,
            controller: sessionSummary(connected), transport: state.transport,
            nativeMobs: (await scene()).entities.filter(entity => entity.mob).length });
          assert.ok(connected, `Antennae switch ${cycle}: original controller stays connected`);
          assert.equal(pageErrors[0] ?? null, null, `Antennae switch ${cycle}: original runtime`);
        }
      }
    }
    assert.equal(pageErrors[0] ?? null, null, 'native runtime reports no first error');
    assert.deepEqual(observed.errors, []);
    assert.ok(!nativeProtocol().some(item => item.close), 'realtime host reports no protocol closure');
    await page.screenshot({ path: path.join(output, 'antennae-realtime.png') });
    await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', samples,
      hud: await hud(), nativeProtocol: nativeProtocol() }, null, 2));
    await Promise.all(['failure.png', 'failure.json'].map(name => rm(path.join(output, name), { force: true })));
    console.log(JSON.stringify({ result: 'pass', output }));
    return;
  }
  // Freeze immediately after admission so the original renderer can finish
  // its large initial ecology snapshot without accumulating realtime ticks.
  await enter({ freeze: true });
  await until(hud, value => Math.abs(value.view?.zoom - 0.1) < 0.00001, 'Antennae camera zoom');
  await page.waitForTimeout(600);

  const checkAntennae = async phase => {
    // Freezing can leave authority one unpublished tick ahead of the last
    // acknowledged view. Drain that view, then publish one controlled tick so
    // position checks compare the same authoritative snapshot on both sides.
    const acknowledged = values => values.some(session => session.playing &&
      session.queuedTick === session.confirmedTick);
    await until(sessions, acknowledged, `${phase}: previous projection acknowledged`);
    await step(1);
    await until(sessions, acknowledged, `${phase}: aligned projection acknowledged`);
    const state = await diagnostic();
    const session = state.connections.map(c => c.session).find(s => s?.identified && s.currentController);
    assert.ok(session, `${phase}: authoritative controller remains connected`);
    const world = state.worlds.find(w => w.worldInstance === session.worldInstance);
    const player = world.entities.find(entity => entity.kind === 'player' && entity.life === session.life);
    assert.ok(player, 'authoritative flower exists');
    const initialHud = await hud();
    const camera = initialHud.camera;
    assert.ok(camera?.width > 0 && camera.height > 0 && camera.zoom > 0);
    const scale = Math.max(camera.width / 1920, camera.height / 1080) * camera.zoom;
    const visible = world.entities.filter(entity => entity.kind === 'mob').map(entity => ({ ...entity,
      distance: Math.hypot(entity.x - player.x, entity.y - player.y),
      screenX: camera.width / 2 + (entity.x - camera.x) * scale,
      screenY: camera.height / 2 + (entity.y - camera.y) * scale,
    })).filter(entity => entity.distance > 4096 + entity.radius &&
      entity.screenX > 40 && entity.screenX < camera.width - 40 &&
      entity.screenY > 40 && entity.screenY < camera.height - 140);
    assert.ok(visible.length > 0, 'expanded view contains mobs beyond the previous interest radius');
    const before = await scene();
    samples.push({ phase: `${phase}-selection`, worldTick: world.tick,
      queuedTick: session.queuedTick, confirmedTick: session.confirmedTick, distantVisibleMobs: visible.length,
      nativeMobs: before.entities.filter(entity => entity.mob).length,
      scale, camera, firstCandidates: visible.slice(0, 5).map(entity => ({ type: entity.type,
        x: entity.x, y: entity.y, screenX: entity.screenX, screenY: entity.screenY })),
      missing: visible.filter(entity => !before.entities.some(item => sameMob(item, entity))).slice(0, 5)
        .map(entity => ({ type: entity.type, rarity: entity.rarity, x: entity.x, y: entity.y,
          nearest: before.entities.filter(item => item.mob?.type === entity.type && item.mob.rarity === entity.rarity)
            .map(item => Math.hypot(item.x - entity.x, item.y - entity.y)).sort((a, b) => a - b)[0] })) });
    const native = await until(scene,
      value => visible.every(entity => value.entities.some(item => sameMob(item, entity))),
      `${phase}: every distant mob in the native viewport`);
    const drawing = await until(() => readNativeImages(page), probe => visible.some(entity =>
      probe.images.some(image => image.now > probe.now - 500 && image.alpha > 0.9 &&
        Math.hypot(image.centerX - entity.screenX, image.centerY - entity.screenY) <
          Math.max(3, entity.radius * scale * 0.35))), `${phase}: native Canvas draws a distant mob`);
    const drawn = visible.find(entity => drawing.images.some(image => image.now > drawing.now - 500 &&
      image.alpha > 0.9 && Math.hypot(image.centerX - entity.screenX, image.centerY - entity.screenY) <
        Math.max(3, entity.radius * scale * 0.35)));
    const result = { phase, zoom: initialHud.view.zoom, scale, distantVisibleMobs: visible.length,
      nativeMobs: native.entities.filter(entity => entity.mob).length,
      drawnMob: { type: drawn.type, rarity: drawn.rarity, x: drawn.x, y: drawn.y,
        distance: drawn.distance, screenX: drawn.screenX, screenY: drawn.screenY } };
    samples.push(result);
    await page.screenshot({ path: path.join(output, `${phase}.png`) });
    return visible;
  };

  const distant = await checkAntennae('antennae-baseline');
  await swap('3', 2, 0);
  await until(hud, value => value.view?.zoom === 1, 'unequipping Antennae restores camera zoom');
  await until(scene, value => distant.every(entity => !value.entities.some(item => sameMob(item, entity))),
    'unequipping Antennae removes distant entities');
  samples.push({ phase: 'antennae-unequipped', zoom: (await hud()).view.zoom });
  await page.screenshot({ path: path.join(output, 'antennae-unequipped.png') });
  await swap('3', 2, 17);
  await until(hud, value => Math.abs(value.view?.zoom - 0.1) < 0.00001, 're-equipped Antennae zoom');
  await page.waitForTimeout(1000);
  await checkAntennae('antennae-delta');

  // Reset only the disposable world scene, then advance its authoritative clock.
  await post('world/test/fixture?name=empty');
  await step(2);
  const checkRoot = async (phase, selected, counter) => {
    const value = await until(hud, value => rootMatches(value, selected, counter), phase);
    samples.push({ phase, selected, counter, slots: value.slots, widgets: value.widgets });
    return value;
  };
  await checkRoot('root-zero', 0, 0);
  const duplicateRoots = (await scene()).recharge.filter(slot => [1, 3].includes(slot.slot));
  assert.equal(duplicateRoots.length, 2, 'both redundant Root slots have native recharge records');
  assert.ok(duplicateRoots.every(slot => slot.progress === 0 && slot.flags === 0),
    'redundant Root slots stay fully dark without the special-attack cross');
  await page.screenshot({ path: path.join(output, 'root-zero.png') });
  await step(40);
  await checkRoot('root-one', 0, 1);
  await step(40);
  await checkRoot('root-two', 0, 2);
  await page.screenshot({ path: path.join(output, 'root-two.png') });
  await step(200);
  await step(120);
  await checkRoot('root-cap', 0, 10);
  await step(80);
  await checkRoot('root-stays-capped', 0, 10);
  await page.screenshot({ path: path.join(output, 'root-cap.png') });
  await swap('1', 0, 0);
  await checkRoot('root-next-equal-rarity', 1, 0);
  await swap('2', 1, 0);
  await checkRoot('root-next-lower-rarity', 3, 0);
  await swap('4', 3, 0);
  await checkRoot('root-unequipped', null, 0);
  await page.screenshot({ path: path.join(output, 'root-unequipped.png') });

  } else {
    await enter();
  }
  // Persisted presets must initialize the native settings reader before L/K
  // selects them. L+1..0 addresses slots 0..9, K+1..0 addresses slots 10..19.
  await post('world/test/clock?mode=realtime');
  sql('DELETE FROM equipment WHERE account=?', [identity]);
  sql('INSERT INTO equipment(account,slot,type,rarity) VALUES(?,0,1,0)', [identity]);
  sql('INSERT INTO player_settings(account,auto_save,selected_loadout) VALUES(?,1,0) ' +
    'ON CONFLICT(account) DO UPDATE SET auto_save=1,selected_loadout=0', [identity]);
  const presets = [[0, [[0, 1, 0]]], [1, [[0, 65, 2], [1, 17, 2]]], [10, [[0, 5, 0]]]];
  for (const [index, items] of presets) {
    sql('INSERT INTO saved_loadouts(account,loadout_index,zoom) VALUES(?,?,1) ' +
      'ON CONFLICT(account,loadout_index) DO UPDATE SET zoom=1', [identity, index]);
    sql('DELETE FROM saved_loadout_equipment WHERE account=? AND loadout_index=?', [identity, index]);
    for (const [slot, type, rarity] of items) {
      sql('INSERT INTO saved_loadout_equipment(account,loadout_index,slot,type,rarity) VALUES(?,?,?,?,?)',
        [identity, index, slot, type, rarity]);
      sql('INSERT INTO inventory(account,type,rarity,count) VALUES(?,?,?,3) ' +
        'ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,3)', [identity, type, rarity]);
    }
  }
  sql('UPDATE profiles SET version=version+1 WHERE account=?', [identity]);
  await page.reload();
  await enter();
  await post('world/test/fixture?name=empty');
  await page.waitForTimeout(300);
  await until(hud, value => value.settings.initialized && value.settings.autoSave &&
    value.settings.loadouts.some(item => item.index === 10 && item.equipment[0]?.type === 5),
  'native settings restore persisted presets');
  const checkLoadout = async (phase, index, expected) => {
    await until(equipment, rows => JSON.stringify(rows) === JSON.stringify(expected), `${phase}: durable equipment`);
    const value = await until(scene, value => value.entities.some(entity => entity.player &&
      expected.every(([slot, type, rarity]) => entity.equipment[slot]?.type === type &&
        entity.equipment[slot]?.rarity === rarity) &&
      entity.equipment.every((item, slot) => !item.type || expected.some(row => row[0] === slot))),
    `${phase}: native flower equipment`);
    const settings = await until(hud, value => value.settings.selected === index,
      `${phase}: native selected preset`);
    samples.push({ phase, index, equipment: expected, nativePlayer: value.entities.find(entity => entity.player)?.handle,
      autoSave: settings.settings.autoSave });
  };
  const selectLoadout = async (modifier, digit, index, expected, phase) => {
    await until(hud, value => value.widgets.every(widget => ![1, 3, 6].includes(widget.state)),
      `${phase}: native slot movement finishes before selection`);
    await page.keyboard.down(modifier);
    await page.waitForTimeout(120);
    await page.keyboard.press(digit, { delay: 80 });
    await page.keyboard.up(modifier);
    await checkLoadout(phase, index, expected);
  };
  await checkLoadout('loadout-initial', 0, presets[0][1]);
  await selectLoadout('l', '2', 1, presets[1][1], 'loadout-L');
  await page.screenshot({ path: path.join(output, 'loadout-L.png') });
  await selectLoadout('k', '1', 10, presets[2][1], 'loadout-K');
  await page.keyboard.press('1');
  await until(equipment, rows => JSON.stringify(rows) === JSON.stringify([[5, 5, 0]]),
    'original reserve swap edits current preset');
  await until(hud, value => value.widgets.every(widget => ![1, 3, 6].includes(widget.state)),
    'native slot movement finishes before saving');
  await page.keyboard.press('o', { delay: 80 });
  const savedPreset = () => sql('SELECT slot,type,rarity FROM saved_loadout_equipment ' +
    'WHERE account=? AND loadout_index=10 ORDER BY slot', [identity]);
  await until(savedPreset, rows => JSON.stringify(rows) === JSON.stringify([[5, 5, 0]]),
    'O saves the current preset');
  samples.push({ phase: 'loadout-O-saved', index: 10, equipment: savedPreset() });
  await page.screenshot({ path: path.join(output, 'loadout-saved.png') });
  await selectLoadout('l', '2', 1, presets[1][1], 'loadout-L-after-save');
  await page.reload();
  await enter();
  await post('world/test/fixture?name=empty');
  await checkLoadout('loadout-L-restored-after-reload', 1, presets[1][1]);
  await selectLoadout('k', '1', 10, [[5, 5, 0]], 'loadout-K-restored-after-reload');
  await page.reload();
  await enter();
  await post('world/test/fixture?name=empty');
  await checkLoadout('loadout-K-selected-after-reload', 10, [[5, 5, 0]]);
  await page.keyboard.press('1', { delay: 80 });
  await until(equipment, rows => JSON.stringify(rows) === JSON.stringify([[0, 5, 0]]),
    'reserve swap edits the restored selected K preset');
  await until(hud, value => value.widgets.every(widget => ![1, 3, 6].includes(widget.state)),
    'native slot movement finishes before saving the restored K preset');
  await page.keyboard.press('o', { delay: 80 });
  await until(savedPreset, rows => JSON.stringify(rows) === JSON.stringify([[0, 5, 0]]),
    'O saves the restored selected K preset');
  assert.deepEqual(sql('SELECT slot,type,rarity FROM saved_loadout_equipment ' +
    'WHERE account=? AND loadout_index=0 ORDER BY slot', [identity]), [[0, 1, 0]],
    'Saving the restored K preset preserves L1');
  await page.screenshot({ path: path.join(output, 'loadout-restored.png') });
  } else {
    // addInitScript installs the read-only Canvas probe on navigation.
    await page.reload();
    await enter();
    await post('world/test/fixture?name=empty');
  }

  if (!loadoutsOnly) {
  // Visit Desert through the existing isolated transfer fixture, then use only
  // the original homepage map buttons to select the two visited main maps.
  const current = (await sessions()).find(session => session.playing);
  assert.ok(current);
  await post(`world/test/transfer?group=${current.group}&map=desert&operation=world-features-desert`);
  await until(sessions, values => values.some(value => value.playing && value.mapId === 'desert'),
    'authoritative Desert visit');
  await waitMapScene(page, 2);
  samples.push({ phase: 'homepage-before-leave', hud: await hud() });
  await page.mouse.move(640, 450);
  await page.mouse.click(210, 27);
  await until(() => readWorld(page), value => value.viewFlags === 4 && !value.followedEntity && value.mapType === 2,
    'native leave returns to Desert homepage');
  await until(hud, value => (value.visitedMaps & 31) === 3, 'only Garden and Desert are visited');
  samples.push({ phase: 'homepage-after-leave', hud: await hud() });
  const mapLabels = async () => (await readUiLabels(page)).filter(label =>
    ['Garden', 'Desert', 'Ocean', 'Jungle', 'Hel'].includes(label.text) && label.y > 450);
  await until(mapLabels, labels => labels.some(label => label.text === 'Garden') &&
    labels.some(label => label.text === 'Desert'), 'two visited native homepage buttons');
  assert.deepEqual((await mapLabels()).map(label => label.text).sort(), ['Desert', 'Garden']);
  await page.screenshot({ path: path.join(output, 'homepage-desert.png') });
  await clickLabel('Garden');
  await until(() => readWorld(page), value => value.mapType === 1 && value.viewFlags === 4 && !value.followedEntity,
    'Garden button changes native homepage map');
  await until(sessions, values => values.some(value => !value.playing && value.mapId === 'garden'),
    'Garden selection changes authoritative homepage map');
  samples.push({ phase: 'homepage-garden-selected', visitedMaps: (await hud()).visitedMaps,
    labels: (await mapLabels()).map(label => label.text).sort() });
  await page.screenshot({ path: path.join(output, 'homepage-garden.png') });
  await page.reload();
  await login();
  await until(() => readWorld(page), value => value.mapType === 1 && value.viewFlags === 4,
    'homepage selection survives reload');
  await until(mapLabels, labels => labels.some(label => label.text === 'Garden') &&
    labels.some(label => label.text === 'Desert'), 'restored visited map buttons');
  assert.deepEqual((await mapLabels()).map(label => label.text).sort(), ['Desert', 'Garden']);
  await clickLabel('Desert');
  await until(() => readWorld(page), value => value.mapType === 2 && value.viewFlags === 4,
    'Desert button returns to the visited main map');
  samples.push({ phase: 'homepage-desert-restored', visitedMaps: (await hud()).visitedMaps,
    labels: (await mapLabels()).map(label => label.text).sort() });
  await page.screenshot({ path: path.join(output, 'homepage-restored.png') });
  }
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(await page.evaluate(() => window.__worldProbe.events
    .filter(event => ['error', 'rejection'].includes(event.event))), []);
  assert.ok((await sessions()).every(session => session.unsupportedTypes === 0));
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', samples }, null, 2));
  await Promise.all(['failure.png', 'failure.json'].map(name => rm(path.join(output, name), { force: true })));
  console.log(JSON.stringify({ result: 'pass', output }));
};
try {
  await run();
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  // Never serialize the WebSocket observer or localStorage: they contain the
  // disposable login credentials even though all traffic stays on localhost.
  const hud = observed ? await readFeatureHud(observed.page).catch(() => null) : null;
  const diagnostic = host ? await (await fetch(host.url + 'world/test/state')).json().catch(() => null) : null;
  const sessions = diagnostic?.connections.map(c => c.session).filter(Boolean).map(sessionSummary);
  const runtime = observed ? await observed.page.evaluate(() => window.__worldProbe.events
    .filter(event => ['socket-open', 'socket-close', 'socket-error', 'error', 'rejection'].includes(event.event))
    .map(({ event, connection, relativeMs, code, reason, message }) =>
      ({ event, connection, relativeMs, code, reason, message }))).catch(() => null) : null;
  const labels = observed ? await readUiLabels(observed.page).catch(() => null) : null;
  const transportEvents = observed ? await observed.page.evaluate(() => window.__worldProbe.events
    .filter(event => ['socket-create', 'frame'].includes(event.event)).slice(-100)
    .map(event => ({ event: event.event, connection: event.connection, relativeMs: event.relativeMs,
      path: event.url ? new URL(event.url).pathname : undefined,
      direction: event.direction, length: event.length,
      // Never include authentication or resume frames sent by the client, and
      // always omit at least the final byte of even a tiny server frame.
      hexPrefix: event.direction === 'server-to-client'
        ? event.hex?.slice(0, Math.min(80, Math.max(0, event.hex.length - 2))) : undefined,
    }))).catch(() => null) : null;
  const socketClosures = observed ? await observed.page.evaluate(() =>
    window.__featureSocketClosures).catch(() => null) : null;
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({ error: String(error), samples, hud, sessions,
    connections: connectionSummary(diagnostic), transport: diagnostic?.transport, runtime,
    transportEvents, socketClosures, errors: observed?.errors,
    firstError: pageErrors[0] ?? null, pageErrors, labels,
    nativeProtocol: nativeProtocol(), nativeLog: host?.nativeLog?.slice(-20000) }, null, 2));
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

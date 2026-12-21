import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene, installNativeCanvasProbe, readNativeCanvasProbe } from './combat-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { waitMapScene } from './map-observation.mjs';

// Original f1429 constructor stores. Only read these addresses; all
// entities and links enter the unmodified client through ordinary socket data.
const expectedProjectiles = [
  { type: 6, source: 44, radius: 10.5, vtable: runtimeLayout.projectile.vtables.mantis },
  { type: 7, source: 56, radius: 16.5, vtable: runtimeLayout.projectile.vtables.hornet },
  { type: 8, source: 28, radius: 16.5, vtable: runtimeLayout.projectile.vtables.shell },
];
const output = path.resolve(process.env.WORLD_OCEAN_JUNGLE_OUTPUT || 'reports/local/ocean-jungle');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-ocean-jungle-'));
const report = { build: runtimeLayout.buildHash, status: 'failed', expectedProjectiles, phases: [] };
let host, browser, observed;

async function until(read, predicate, description, timeout = 12000) {
  const deadline = Date.now() + timeout;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 40));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value).slice(0, 2000)}`);
}

// The original f1417 getter installs the segment component; f1437 resolves
// the predecessor into component+12. f1986 registers it for Leech drawing.
async function readSegments(page, entities) {
  return page.evaluate(({ entities, layout }) => {
    const u32 = offset => Module.HEAPU32[offset >>> 2];
    const handle = entity => entity ? u32(entity + layout.entity.handle) : 0;
    return entities.filter(entity => entity.mob && [34, 35].includes(entity.mob.type)).map(entity => {
      const component = u32(entity.entity + layout.entity.segment);
      const leader = component ? u32(component + 12) : 0;
      const linked = Module.HEAPU8[entity.entity + layout.entity.linkedFlags] & layout.entity.linkedMask;
      return { ...entity, segment: { component, leader: handle(leader), leaderPointer: leader },
        animationStatePresent: Boolean(Module.HEAPU8[entity.entity + layout.entity.animationFlags] &
          layout.entity.animationMask),
        owner: linked ? handle(u32(entity.entity + layout.entity.petalOwner)) : 0,
        rendererVtable: entity.mob.renderer ? u32(entity.mob.renderer) : 0 };
    });
  }, { entities, layout: runtimeLayout });
}

function assertNativeDraws(scene, segments, canvas) {
  const flower = scene.entities.find(entity => entity.player);
  const flowerDisc = canvas.discs.findLast(draw => draw.style === '#ffe763' && draw.alpha > 0.99);
  assert.ok(flower && flowerDisc, 'Original flower establishes the current camera transform');
  const screen = entity => ({
    x: flowerDisc.screenX + (entity.worldTransform.x - flower.worldTransform.x) * flowerDisc.matrix[0],
    y: flowerDisc.screenY + (entity.worldTransform.y - flower.worldTransform.y) * flowerDisc.matrix[3],
  });
  const evidence = [];
  for (const entity of scene.entities.filter(entity => entity.nativeProjectile)) {
    const position = screen(entity), type = entity.nativeProjectile.type;
    if (type === 7) {
      const draw = canvas.draws.findLast(draw => draw.method === 'fill' && draw.path &&
        draw.style === '#333333' && draw.count === 4 && draw.alpha > 0.99 &&
        Math.hypot(draw.matrix[4] - position.x, draw.matrix[5] - position.y) < 1.5 &&
        draw.bounds?.minX === -11 && draw.bounds?.maxX === 11 &&
        draw.bounds?.minY === -10 && draw.bounds?.maxY === 10);
      assert.ok(draw, `Original native7 triangle is drawn at ${entity.transformFollow ? 'mounted' : 'free'} position`);
      evidence.push({ handle: entity.handle, type, mounted: Boolean(entity.transformFollow), position, draw });
    } else {
      const style = type === 6 ? '#9acc46' : '#fffcd1';
      const color = type === 6 ? [154, 204, 70, 255] : [255, 252, 209, 255];
      const radius = type === 6 ? 9 : 15;
      const draw = canvas.discs.findLast(draw => draw.style === style && draw.radius === radius &&
        draw.alpha > 0.99 && Math.hypot(draw.screenX - position.x, draw.screenY - position.y) < 1.5 &&
        draw.pixel.every((value, index) => value === color[index]));
      assert.ok(draw, `Original native${type} disc reaches the canvas with its native color and radius`);
      evidence.push({ handle: entity.handle, type, position, draw });
    }
  }
  const xs = segments.map(entity => entity.worldTransform.x);
  const ys = segments.map(entity => entity.worldTransform.y);
  const bounds = { minX: Math.min(...xs), maxX: Math.max(...xs), minY: Math.min(...ys), maxY: Math.max(...ys) };
  const leech = canvas.draws.filter(draw => draw.method === 'stroke' &&
    ['#292929', '#333333'].includes(draw.style) && draw.count === segments.length &&
    draw.bounds && Object.entries(bounds).every(([key, value]) => Math.abs(draw.bounds[key] - value) < 0.01));
  assert.ok(leech.some(draw => draw.style === '#292929') && leech.some(draw => draw.style === '#333333'),
    'Original Leech renderer draws inner and outer paths through all eleven linked entities');
  const head = segments.find(entity => entity.mob.type === 34);
  const headPosition = screen(head);
  // Original Leech drawing: two native mandibles, translated -3 in head-local space.
  // A complete predecessor stroke alone does not prove that the head is drawn.
  const mandibles = [-7, 7].map(y => canvas.draws.findLast(draw =>
    draw.method === 'stroke' && draw.style === '#292929' && !draw.path &&
    draw.alpha > 0.99 && draw.count === 2 && draw.first?.command === 'moveTo' &&
    draw.first.x === 0 && draw.first.y === y && draw.bounds?.maxX === 22 &&
    Math.hypot(draw.matrix[4] + 3 * draw.matrix[0] - headPosition.x,
      draw.matrix[5] + 3 * draw.matrix[1] - headPosition.y) < 1.5));
  assert.ok(mandibles.every(Boolean), 'Original Leech draws both mandibles at its actual head');
  return { projectiles: evidence, leech: leech.slice(-2), head: { handle: head.handle, mandibles } };
}

try {
  host = await startWorldHost({ nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database: path.join(temporary, 'guests.sqlite') });
  browser = await launchBrowser();
  report.browser = browser.version();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const state = async () => (await fetch(host.url + 'world/test/state')).json();
  let group;
  const post = async route => {
    if (group && route.startsWith('fixture?')) route += `&group=${group}`;
    const response = await fetch(host.url + `world/test/${route}`, { method: 'POST',
      headers: { Connection: 'close' } });
    const body = await response.text();
    assert.equal(response.status, 200, `${route}: ${body}`);
    const value = JSON.parse(body);
    assert.ok(!value.error, value.error);
    return value;
  };
  const step = async count => {
    await post(`clock?mode=step&steps=${count}`);
    await page.waitForTimeout(180);
  };
  await page.mouse.click(640, 397);
  await until(scene, value => Boolean(value.labels.Ready), 'original Ready page');
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if ((await scene()).entities.some(entity => entity.player)) break;
    await page.waitForTimeout(250);
  }
  await until(scene, value => value.entities.some(entity => entity.player), 'original flower');
  group = (await state()).connections.find(connection =>
    connection.session.life && connection.session.playing)?.session.group;
  assert.ok(group, 'Fixture must select the playing native session');
  await page.mouse.move(640, 450);
  await page.waitForTimeout(1200);
  await post('clock?mode=manual');
  await post('fixture?name=empty');
  await step(12);
  // Delayed entity retirement uses simulation time while this test has paused
  // the world. Continue stepping until the ordinary deletion reaches the client.
  await until(async () => {
    await step(2);
    return scene();
  }, value => !value.entities.some(entity => entity.mob), 'retired initial ecology');
  await installNativeCanvasProbe(page);
  await post('fixture?name=recorded-ocean-jungle');
  await step(2);
  const early = await until(scene, value => expectedProjectiles.every(expected =>
    value.entities.some(entity => entity.nativeProjectile?.type === expected.type &&
      entity.nativeProjectile.renderer)) && value.entities.some(entity => entity.mob?.type === 34),
  'native Mantis/Wasp/Shell and Leech factories');
  report.phases.push({ name: 'native-factories', scene: early,
    segments: await readSegments(page, early.entities) });
  for (const expected of expectedProjectiles) {
    const projectiles = early.entities.filter(entity => entity.nativeProjectile?.type === expected.type);
    assert.equal(projectiles.length, expected.type === 7 ? 2 : 1,
      `Fixture has the intended native${expected.type} instances`);
    for (const entity of projectiles) {
      assert.equal(entity.petal, null, 'Native mob projectile uses its own component');
      assert.equal(entity.nativeProjectile.flags, 0);
      assert.equal(entity.nativeProjectile.vtable, expected.vtable,
        `Original f1429 selects native${expected.type} renderer`);
      assert.ok(Math.abs(entity.radius - expected.radius) < 0.0001);
      assert.equal(early.entities.find(source => source.handle === entity.nativeProjectile.source)?.mob?.type,
        expected.source, 'Original source link reaches the correct mob');
    }
  }
  const missiles = early.entities.filter(entity => entity.nativeProjectile?.type === 7);
  const mounted = missiles.find(entity => entity.transformFollow);
  const free = missiles.find(entity => !entity.transformFollow);
  assert.ok(mounted && free, 'Both mounted and free Wasp missile states reach the original consumer');
  assert.ok(Math.hypot(free.worldTransform.x - free.x, free.worldTransform.y - free.y) < 0.1,
    'Free Wasp missile keeps absolute coordinates independently of its source');
  const wasp = early.entities.find(entity => entity.handle === mounted.nativeProjectile.source);
  assert.equal(mounted.transformFollow, wasp.handle);
  assert.ok(Math.abs(mounted.x + 70.5) < 0.001 && Math.abs(mounted.y) < 0.001,
    'Mounted missile retains its measured local transform');
  const settled = await until(scene, value => {
    const entity = value.entities.find(entity => entity.handle === mounted.handle);
    return entity?.worldTransform.valid && Math.abs(Math.hypot(entity.worldTransform.x - wasp.worldTransform.x,
      entity.worldTransform.y - wasp.worldTransform.y) - 70.5) < 0.1;
  }, 'original parent transform places mounted Wasp missile');
  assert.ok(settled.now - settled.lastDraw < 500, 'Original renderer continues drawing');
  await page.waitForTimeout(350);
  const visible = await scene();
  const segments = await readSegments(page, visible.entities);
  const canvas = await readNativeCanvasProbe(page);
  report.phases.push({ name: 'settled-native-scene', scene: visible, segments, canvas });
  const head = segments.find(entity => entity.mob.type === 34);
  assert.ok(head?.segment.component, 'Native Leech head receives segment component');
  assert.equal(head.segment.leader, 0, 'Native head terminates the predecessor chain');
  const bodies = segments.filter(entity => entity.mob.type === 35);
  assert.equal(bodies.length, 10, 'Common Leech retains ten native body entities');
  assert.ok(segments.every(entity => Math.abs(entity.radius - 12.5) < .001),
    'Original Leech components receive the recorded equal Common radii');
  assert.equal(head.healthFlags, 2, 'Only the Leech head enables native health and rarity labels');
  assert.ok(bodies.every(entity => entity.healthFlags === 4 && entity.health === head.health),
    'Leech bodies retain recorded health flags and shared HP without individual health bars');
  assert.ok(head.animationStatePresent, 'Native Leech head has the animation-state marker');
  assert.ok(bodies.every(entity => !entity.animationStatePresent),
    'Leech bodies must not become head markers in the original renderer');
  assert.ok(segments.every(entity => entity.mob.renderer && entity.segment.component),
    'Original client installs renderers and predecessor components for the entire Leech');
  assert.ok(segments.every(entity => entity.rendererVtable === runtimeLayout.mob.vtables.leech),
    'Original mob34/35 factories install the native Leech renderer');
  assert.ok(segments.every(entity => entity.owner === 0),
    'Fixture verifies native Leech drawing using its predecessor without an owner link');
  const byHandle = new Map(segments.map(entity => [entity.handle, entity]));
  const successors = new Map();
  for (const entity of bodies) {
    assert.ok(byHandle.has(entity.segment.leader), 'Native segment predecessor is visible');
    const leader = byHandle.get(entity.segment.leader);
    assert.ok(Math.abs(Math.hypot(entity.worldTransform.x - leader.worldTransform.x,
      entity.worldTransform.y - leader.worldTransform.y) - 20) < .1,
    'Original Leech components retain the recorded overlapping 20-unit links');
    assert.notEqual(entity.segment.leader, entity.handle);
    assert.ok(!successors.has(entity.segment.leader), 'Fixture retains one linear Leech chain');
    successors.set(entity.segment.leader, entity.handle);
  }
  const chain = [head.handle];
  while (successors.has(chain.at(-1))) {
    const next = successors.get(chain.at(-1));
    assert.ok(!chain.includes(next), 'Native predecessor graph must be acyclic');
    chain.push(next);
  }
  assert.equal(chain.length, 11, 'Native predecessor field reaches all ten Leech body links');
  report.chain = chain;
  report.drawEvidence = assertNativeDraws(visible, segments, canvas);
  await page.screenshot({ path: path.join(output, 'original-ocean-jungle.png') });
  await step(8);
  const later = await scene();
  report.phases.push({ name: 'later-native-scene', scene: later,
    segments: await readSegments(page, later.entities), canvas: await readNativeCanvasProbe(page) });
  assert.ok(later.now - later.lastDraw < 500, 'Original scene remains active after more snapshots');
  await post('fixture?name=termite-mound');
  await step(4);
  const mound = await waitMapScene(page, 10);
  const entered = await until(async () => {
    await step(2);
    return state();
  }, value => value.transfers.some(operation =>
    operation.destination.startsWith('mound-') && operation.status === 'completed'),
  'original client confirms the mound baseline');
  report.phases.push({ name: 'native-termite-mound', ...mound, authoritative: entered });
  assert.equal(mound.world.regionCount, 1, 'Mound entry must replace the exterior region');
  assert.equal(mound.world.viewCount, 1, 'Mound entry must retain one native camera');
  await page.screenshot({ path: path.join(output, 'original-termite-mound.png') });
  // Removing the fixture population uses the production clear/return path.
  await post('fixture?name=empty');
  await step(4);
  const returned = await waitMapScene(page, 1);
  report.phases.push({ name: 'native-mound-return', ...returned, authoritative: await state() });
  assert.equal(returned.world.regionCount, 1, 'Mound return must replace the private region');
  await page.screenshot({ path: path.join(output, 'original-mound-return.png') });
  await post('fixture?name=recorded-leech');
  await step(8);
  for (let attempt = 0; attempt < 8; ++attempt) {
    const value = await scene();
    const linked = await readSegments(page, value.entities);
    const flower = value.entities.find(entity => entity.player);
    if (linked.find(entity => entity.mob.type === 34)?.segment.leader === flower?.handle) break;
    await step(2);
  }
  const attached = await until(async () => {
    const value = await scene();
    const linked = await readSegments(page, value.entities);
    const head = linked.find(entity => entity.mob.type === 34);
    const flower = value.entities.find(entity => entity.player);
    return { value, linked, head, flower };
  }, value => value.head?.segment.leader === value.flower?.handle,
  'live Leech attaches through native predecessor field87');
  assert.equal(attached.linked.filter(entity => entity.mob.type === 35).length, 10,
    'Attached Leech retains all ten native body segments');
  const attachedDistance = Math.hypot(attached.head.worldTransform.x - attached.flower.worldTransform.x,
    attached.head.worldTransform.y - attached.flower.worldTransform.y);
  assert.ok(Math.abs(attachedDistance - .6 * attached.head.radius - attached.flower.radius) < 0.1,
    'Attached Leech head rests 0.6 head radii outside the flower edge');
  const attachedCanvas = await readNativeCanvasProbe(page);
  report.phases.push({ name: 'live-native-leech-attachment', scene: attached.value,
    segments: attached.linked, canvas: attachedCanvas });
  report.attachedDrawEvidence = assertNativeDraws(attached.value, attached.linked, attachedCanvas);
  await page.screenshot({ path: path.join(output, 'original-leech-attached.png') });
  assert.deepEqual(observed.errors, [], 'Original client runs without errors');
  assert.deepEqual(observed.external, [], 'Native rendering stays on the local test host');
  const events = await page.evaluate(() => window.__worldProbe.events.filter(event =>
    event.event === 'error' || event.event === 'rejection'));
  assert.deepEqual(events, [], 'Original runtime has no uncaught errors or rejections');
  report.status = 'passed';
} catch (error) {
  report.failure = { message: error.message, stack: error.stack };
  report.failure.authoritative = host
    ? await fetch(host.url + 'world/test/state').then(response => response.json()).catch(() => null)
    : null;
  if (observed) {
    report.failure.scene = await readCombatScene(observed.page).catch(() => null);
    report.failure.segments = report.failure.scene
      ? await readSegments(observed.page, report.failure.scene.entities).catch(() => null) : null;
    await observed.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  }
  process.exitCode = 1;
} finally {
  report.errors = observed?.errors;
  report.external = observed?.external;
  report.nativeLog = host?.nativeLog;
  await writeFile(path.join(output, 'summary.json'), JSON.stringify(report, null, 2) + '\n');
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
  console.log(JSON.stringify({ status: report.status, output, failure: report.failure?.message }));
}

import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readCombatScene } from './combat-observation.mjs';

// Real UI input and ordinary server projection into the immutable client.
// The observer only reads memory; screenshots retain the native face rendering.
const output = path.resolve(process.env.WORLD_FACE_OUTPUT || 'reports/local/faces');
await mkdir(output, { recursive: true });
const temporary = await mkdtemp(path.join(tmpdir(), 'world-faces-'));
let host, browser, observed;
const samples = [];
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 12000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise(resolve => setTimeout(resolve, 40));
  } while (Date.now() < deadline);
  throw new Error(`${description}: ${JSON.stringify(value)}`);
};
try {
  host = await startWorldHost({
    nativeBinary: path.resolve('build/world/native/world_host_dev'),
    database: path.join(temporary, 'guests.sqlite'),
  });
  browser = await launchBrowser();
  observed = await observedPage(browser, host.url);
  const { page } = observed;
  const scene = () => readCombatScene(page);
  const player = async () => (await scene()).entities.find(e => e.player);
  await page.mouse.click(640, 397);
  await until(scene, s => Boolean(s.labels.Ready), 'original Ready');
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if (await player()) break;
    await page.waitForTimeout(250);
  }
  await until(player, Boolean, 'original player');
  const response = await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
  assert.equal(response.status, 200);
  await page.mouse.move(640, 450);
  const save = async (name, actions, gaze) => {
    const mouth = (actions & 1) ? -5 : (actions & 2) ? -3 : 5;
    const state = await until(player, p => p && p.actions === actions &&
      (gaze === undefined || Math.abs(p.gaze - gaze) <= 1) &&
      Math.abs(p.faceRender.mouth - mouth) < 0.05 &&
      Math.abs(p.faceRender.expression - ((actions & 1) ? 1 : 0)) < 0.05, name);
    assert.equal(state.angle, 0, 'flower body must remain upright');
    assert.equal(state.faceRender.poison, 0, 'action buttons must not enable the poison tint');
    assert.equal(state.faceRender.dandelion, 0, 'action buttons must not enable the dandelion tint');
    assert.equal(state.faceRender.otherTint, 0, 'action buttons must not enable effect tints');
    await page.waitForTimeout(400);
    await page.screenshot({ path: path.join(output, `${name}.png`) });
    samples.push({ name, player: state });
    return state;
  };
  await save('neutral', 0);
  await page.mouse.down();
  await save('attack', 1);
  await page.mouse.up();
  await save('attack-released', 0);
  await page.mouse.down({ button: 'right' });
  await save('defend', 2);
  await page.mouse.down();
  await save('both-held', 3);
  await page.mouse.up();
  await page.mouse.up({ button: 'right' });
  await save('defend-released', 0);
  for (const [name, x, y, gaze] of [
    ['right', 1000, 450, 0], ['down', 640, 760, 64],
    ['left', 280, 450, 128], ['up', 640, 140, 191],
  ]) {
    await page.mouse.move(x, y, { steps: 4 });
    await save(name, 0, gaze);
    await page.mouse.move(640, 450, { steps: 4 });
  }
  assert.deepEqual(observed.errors, []);
  assert.deepEqual(await page.evaluate(() => window.__worldProbe.events
    .filter(e => ['error', 'rejection'].includes(e.event))), []);
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ result: 'pass', samples }, null, 2));
  console.log(JSON.stringify({ result: 'pass', output, states: samples.length }));
} catch (error) {
  await observed?.page.screenshot({ path: path.join(output, 'failure.png') }).catch(() => {});
  await writeFile(path.join(output, 'failure.json'), JSON.stringify({ error: String(error), samples }, null, 2));
  throw error;
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

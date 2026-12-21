import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { launchBrowser, observedPage } from './browser.mjs';
import { startWorldHost } from './serve.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { readNativeUi } from './native-ui.mjs';

const temporary = await mkdtemp(path.join(tmpdir(), 'world-gallery-fixes-'));
const database = path.join(temporary, 'guests.sqlite');
const output = path.resolve('reports/local/gallery-fixes');
await mkdir(output, { recursive: true });
let host, browser, observed;
const until = async (read, predicate, description) => {
  const deadline = Date.now() + 20000;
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
  const login = async () => {
    await until(() => page.evaluate(() => window.__worldProbe.labels.includes('Play as guest')), Boolean, 'guest login');
    await page.mouse.click(640, 397);
    await until(() => readCombatScene(page), s => Boolean(s.labels.Ready), 'Ready');
  };
  await login();
  const identity = await page.evaluate(() => localStorage.cp6_player_id);
  execFileSync('python3', ['-c',
    'import sqlite3,sys\n' +
    'with sqlite3.connect(sys.argv[1]) as db:\n' +
    ' db.execute("INSERT INTO mob_defeats(account,type,rarity,count) VALUES(?,78,7,1) ON CONFLICT(account,type,rarity) DO UPDATE SET count=1",(sys.argv[2],))\n' +
    ' db.execute("UPDATE profiles SET version=version+1 WHERE account=?",(sys.argv[2],))', database, identity]);
  await page.reload();
  await login();
  for (let attempt = 0; attempt < 6; ++attempt) {
    await page.mouse.click(709, 464);
    if ((await readCombatScene(page)).entities.some(e => e.player)) break;
    await page.waitForTimeout(300);
  }
  await until(() => readCombatScene(page), s => s.entities.some(e => e.player), 'flower');
  await fetch(host.url + 'world/test/fixture?name=empty', { method: 'POST' });
  await page.mouse.move(640, 450);
  await page.mouse.click(165, 27, { delay: 120 });
  await page.waitForTimeout(700);
  const samples = [{ phase: 'open', ui: await readNativeUi(page) }];
  await page.screenshot({ path: path.join(output, 'gallery.png') });
  await page.mouse.move(454, 136);
  // The original client labels type 78 "Beetle"; its flavor and Undead stat identify Pharaoh.
  const hover = await until(() => readNativeUi(page), ui =>
    ui.some(label => label.text === 'Beetle') &&
    ui.some(label => label.text === 'That thing on its head looks valuable... We should steal it.') &&
    ui.some(label => label.text.trim() === '8 seconds'), 'native Pharaoh Beetle tooltip');
  samples.push({ phase: 'hover', ui: hover });
  await page.screenshot({ path: path.join(output, 'gallery-hover.png') });
  await writeFile(path.join(output, 'report.json'), JSON.stringify({ samples }, null, 2));
  assert.deepEqual(observed.errors, []);
  console.log(JSON.stringify({ result: 'passed', output }));
} finally {
  await observed?.context.close();
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

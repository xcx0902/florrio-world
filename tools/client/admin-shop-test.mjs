import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser } from './browser.mjs';

const temporary = await mkdtemp(path.join(tmpdir(), 'world-admin-shop-'));
const database = path.join(temporary, 'accounts.sqlite');
const output = path.resolve('reports/local/admin-shop');
const ids = ['shop-legendary-count', 'shop-mythic-count', 'shop-ultra-count', 'shop-super-count'];
let host, browser;
function query(sql, ...parameters) {
  const db = new DatabaseSync(database);
  try {
    db.exec('PRAGMA busy_timeout=2500');
    return db.prepare(sql).all(...parameters);
  } finally {
    db.close();
  }
}

try {
  host = await startWorldHost({ database });
  const registration = await fetch(host.url + 'world/accounts/register', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ username: 'ShopAdmin', password: 'example-password' }),
  });
  assert.equal(registration.status, 201);
  const { token } = await registration.json();
  query('UPDATE guests SET is_admin=1 WHERE token=?', token);
  browser = await launchBrowser();
  const context = await browser.newContext({ viewport: { width: 1440, height: 980 } });
  await context.addInitScript((value) => localStorage.setItem('cp6_player_id', value), token);
  const page = await context.newPage();
  const errors = [];
  page.on('pageerror', (error) => errors.push(error.message));
  async function openSettings() {
    await page.goto(host.url + 'admin');
    await page.locator('#console:not([hidden])').waitFor();
    await page.locator('#settings-tab').click();
    await page.locator('#settings-fields:not([disabled])').waitFor();
  }
  const counts = () => Promise.all(ids.map((id) => page.locator('#' + id).inputValue()));
  await openSettings();
  assert.deepEqual(await counts(), ['2', '3', '3', '2']);
  assert.equal(await page.locator('#shop-refresh-seconds').inputValue(), '72000');
  const card = page.locator('.settings-card').filter({ has: page.getByRole('heading', { name: '商店', exact: true }) });
  for (const id of [...ids, 'shop-refresh-seconds', 'refresh-shop-now'])
    assert.equal(await card.locator('#' + id).count(), 1);
  for (const [index, value] of ['0', '0', '2', '7'].entries())
    await page.locator('#' + ids[index]).fill(value);
  assert.equal(await page.locator('#shop-count-total').innerText(), '商品数量合计：9 / 10');
  await page.locator('#save-settings').click();
  assert.equal(await page.locator('#shop-legendary-count').evaluate((input) => input.checkValidity()), false);
  assert.equal(query('SELECT shop_super_count AS count FROM world_settings')[0].count, 2);
  await page.locator('#shop-super-count').fill('8');
  await page.locator('#shop-refresh-seconds').fill('3600');
  await page.locator('#save-settings').click();
  await page.locator('#settings-status').filter({ hasText: '全局设置已保存。' }).waitFor();
  await openSettings();
  assert.deepEqual(await counts(), ['0', '0', '2', '8']);
  assert.equal(await page.locator('#shop-refresh-seconds').inputValue(), '3600');
  const before = query('SELECT rotation FROM shop_rotation')[0]?.rotation;
  await page.locator('#refresh-shop-now').click();
  await page.locator('#shop-refresh-status').filter({ hasText: '商店已刷新' }).waitFor();
  assert.deepEqual(query('SELECT rarity,count(*) AS count FROM shop_offers GROUP BY rarity ORDER BY rarity')
    .map((row) => [row.rarity, row.count]), [[6, 2], [7, 8]]);
  assert.equal(query('SELECT shop_refresh_seconds AS seconds FROM world_settings')[0].seconds, 3600);
  const after = query('SELECT rotation,refreshed_at FROM shop_rotation')[0];
  if (before !== undefined) assert.equal(after.rotation, before + 1);
  assert.ok(Math.abs(after.refreshed_at - Date.now() / 1000) < 10);
  assert.equal(query("SELECT count(*) AS count FROM admin_audit_logs WHERE action='shop_refresh'")[0].count, 1);
  await mkdir(output, { recursive: true });
  for (const width of [1440, 390, 360]) {
    await page.setViewportSize({ width, height: 980 });
    await page.locator('#refresh-shop-now').scrollIntoViewIfNeeded();
    const layout = await card.evaluate((element) => ({
      width: innerWidth,
      scrollWidth: document.documentElement.scrollWidth,
      overflow: [...element.querySelectorAll('input,button')].some((control) => {
        const rect = control.getBoundingClientRect();
        return rect.left < 0 || rect.right > innerWidth;
      }),
    }));
    assert.ok(layout.scrollWidth <= layout.width && !layout.overflow, JSON.stringify(layout));
    await page.screenshot({ path: path.join(output, `${width}.png`), fullPage: true });
  }
  assert.deepEqual(errors, []);
  console.log('Admin shop: validation, persistence, immediate refresh, audit and desktop/mobile layout passed.');
} finally {
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

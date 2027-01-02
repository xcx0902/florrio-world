import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { accountFixture } from '../../tests/account-fixture.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';

const output = path.resolve(process.env.WORLD_ADMIN_OUTPUT || 'reports/local/admin');
const temporary = await mkdtemp(path.join(tmpdir(), 'world-admin-browser-'));
const database = path.join(temporary, 'accounts.sqlite');
await mkdir(output, { recursive: true });
const checks = [];
let host, browser, adminPage, observed;

function withDatabase(action) {
  const db = new DatabaseSync(database);
  try {
    db.exec('PRAGMA busy_timeout=2500');
    return action(db);
  } finally {
    db.close();
  }
}
async function until(read, predicate, description) {
  const deadline = Date.now() + 18000;
  let value;
  do {
    value = await read();
    if (predicate(value)) return value;
    await new Promise((resolve) => setTimeout(resolve, 75));
  } while (Date.now() < deadline);
  throw new Error(`Timed out: ${description}: ${JSON.stringify(value)}`);
}
async function clickNative(text) {
  const target = await until(
    async () => (await readNativeUi(observed.page)).find((label) => label.text === text),
    Boolean,
    'Native ' + text,
  );
  await observed.page.mouse.move(target.x, target.y);
  await observed.page.evaluate(
    () => new Promise((resolve) => requestAnimationFrame(() => requestAnimationFrame(resolve))),
  );
  await observed.page.mouse.click(target.x, target.y, { delay: 80 });
}
// Online drops can change the ordering of the player's inventory.
const commonPetal = (kind, type) =>
  adminPage.locator(`#${kind}-inventory .inventory-row[data-type="${type}"][data-rarity="0"]`);
async function editCount(kind, type, value) {
  if (kind === 'user') {
    const toggle = adminPage.locator('#toggle-user-inventory');
    if ((await toggle.getAttribute('aria-expanded')) === 'false') await toggle.click();
  }
  await commonPetal(kind, type).click();
  await adminPage.locator('#item-count').fill(String(value));
  await adminPage.locator('#item-save').click();
}
const inventoryCount = (kind, type) => commonPetal(kind, type).getAttribute('data-count');
async function assertLayout() {
  // ResizeObserver and the map's requestAnimationFrame draw place absolutely
  // positioned rare-mob markers a frame after setViewportSize; wait for that
  // layout to settle before measuring controls.
  await adminPage.evaluate(() => new Promise((resolve) => {
    requestAnimationFrame(() => requestAnimationFrame(() => requestAnimationFrame(resolve)));
  }));
  const layout = await adminPage.evaluate(() => {
    const controls = [
      ...document.querySelectorAll(
        '#user-editor input, #user-editor button, #notices-view input, #notices-view textarea, #notices-view button, #settings-view input, #settings-view button, #spawn-view input, #spawn-view button, #spawn-view select, #item-dialog input, #item-dialog button, .filters input, .roster-footer select, .roster-footer button',
      ),
    ];
    return {
      width: innerWidth,
      scrollWidth: document.documentElement.scrollWidth,
      wide: [...document.querySelectorAll('body *')]
        .filter(
          (element) =>
            element.getClientRects().length &&
            getComputedStyle(element).position !== 'absolute' &&
            element.getBoundingClientRect().right > innerWidth &&
            !element.closest('.table-scroll'),
        )
        .map((element) => ({
          tag: element.tagName,
          id: element.id,
          cls: element.className,
          right: element.getBoundingClientRect().right,
        })),
      overflowing: controls
        .filter((element) => element.getClientRects().length)
        .flatMap((element) => {
          const rect = element.getBoundingClientRect();
          return rect.left >= 0 && rect.right <= innerWidth
            ? []
            : [{
                tag: element.tagName,
                id: element.id,
                cls: element.className,
                text: (element.textContent || '').trim().slice(0, 40),
                left: rect.left,
                right: rect.right,
              }];
        }),
    };
  });
  assert.ok(
    layout.scrollWidth <= layout.width && !layout.overflowing.length,
    'Admin controls must fit the viewport: ' + JSON.stringify(layout),
  );
}
async function register(username) {
  return accountFixture(database, username, 'example-password', 320);
}

try {
  host = await startWorldHost({ database, levelCap: 320 });
  const admin = await register('BrowserAdmin');
  const player = await register('GardenPlayer');
  await register('OceanPlayer');
  withDatabase((db) => {
    db.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token);
    db.exec('BEGIN');
    db.prepare('INSERT INTO guilds(id,name,tag,leader) VALUES(?,?,?,?)').run(
      'flowers',
      'Flowers',
      'FL',
      player.token,
    );
    db.prepare('INSERT INTO guild_members(account,guild_id) VALUES(?,?)').run(
      player.token,
      'flowers',
    );
    db.exec('COMMIT');
  });
  browser = await launchBrowser();
  const context = await browser.newContext({ viewport: { width: 1440, height: 980 } });
  adminPage = await context.newPage();
  const pageErrors = [];
  adminPage.on('pageerror', (error) => pageErrors.push(error.message));
  await adminPage.goto(host.url + 'admin');
  await adminPage.getByText('无法进入管理页', { exact: true }).waitFor();
  assert.ok(await adminPage.locator('#console').isHidden());
  checks.push('missing localStorage identity cannot open the console');
  await context.addInitScript((token) => localStorage.setItem('cp6_player_id', token), admin.token);
  await adminPage.reload();
  await adminPage.locator('#console:not([hidden])').waitFor();
  // The redesigned roster renders the name as <span class="user-name">Name</span> and appends
  // inline badges (e.g. "管理员", "0 击杀") inside that same span (web/admin.js renderUsers),
  // so no element carries the bare name as its exact text. Wait for the roster row instead.
  await adminPage.locator('#users tr', { hasText: 'GardenPlayer' }).first().waitFor();

  // The native HUD animates every level gained online. Start one level below the cap.
  await adminPage.getByRole('button', { name: '编辑 GardenPlayer', exact: true }).click();
  await adminPage.locator('#editor-content:not([hidden])').waitFor();
  await adminPage.locator('#level').fill('319');
  await adminPage.locator('#save-user').click();
  await adminPage.locator('#user-status').filter({ hasText: '已保存，在线玩家已同步。' }).waitFor();

  observed = await observedPage(browser, host.url + '?token=' + player.token);
  await clickNative('Ready');
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text === 'Lvl 319'),
    'Original level HUD',
  );
  const gameViewport = observed.page.viewportSize();
  await observed.page.mouse.move(gameViewport.width / 2, gameViewport.height / 2);
  const denied = await observed.context.newPage();
  await denied.goto(host.url + 'admin');
  await denied.getByText('当前账号没有管理员权限。', { exact: true }).waitFor();
  assert.ok(await denied.locator('#console').isHidden());
  await denied.close();
  checks.push('ordinary original-client account is denied');

  await adminPage.locator('#refresh').click();
  await until(
    () => adminPage.locator('#online-count').innerText(),
    (value) => value === '1',
    'Online roster',
  );
  // Scope to the roster table: the redesigned console also renders hidden <tr> tables (audit/activity).
  const playerRow = adminPage.locator('#users tr').filter({ hasText: 'GardenPlayer' });
  // The redesigned presence cell no longer says 在线: it shows 游戏中 (in a map) or 标题页 (lobby)
  // for connected accounts and 离线 otherwise; map and guild cells follow it.
  assert.match(await playerRow.innerText(), /(游戏中|标题页|在线)[\s\S]*花园[\s\S]*Flowers/);
  await adminPage.getByRole('button', { name: '编辑 GardenPlayer', exact: true }).click();
  await adminPage.locator('#editor-content:not([hidden])').waitFor();
  await adminPage.screenshot({ path: path.join(output, 'users-desktop.png'), fullPage: true });
  await assertLayout();
  checks.push('live original-client presence, current map and guild appear once per user');

  async function checkPerformance() {
    let performanceRequests = 0;
    adminPage.on('request', (request) => {
      if (new URL(request.url()).pathname === '/world/admin/performance') performanceRequests++;
    });
    await adminPage.locator('#performance-tab').click();
    await until(
      () => adminPage.locator('#performance-tick [data-metric="p50Ms"]').innerText(),
      (text) => /^\d+\.\d{3} ms$/.test(text),
      'Live tick timing',
    );
    await until(
      () => adminPage.locator('#performance-cpu-usage').innerText(),
      (text) => /^\d+\.\d%$/.test(text),
      'CPU sample',
    );
    const performanceResponse = await fetch(host.url + 'world/admin/performance', {
      headers: { Authorization: 'Bearer ' + admin.token },
    });
    assert.equal(performanceResponse.status, 200);
    const performance = await performanceResponse.json();
    assert.equal(
      await adminPage.locator('#performance-world-threads').innerText(),
      String(performance.worldThreads),
    );
    assert.equal(
      await adminPage.locator('#performance-cpu-cores .cpu-core').count(),
      performance.cpu.cores.length,
    );
    assert.equal(
      await adminPage.locator('#performance-cpu-model').innerText(),
      performance.cpu.model,
    );
    assert.match(await adminPage.locator('#performance-publish').innerText(), /ms[\s\S]*%/);
    assert.match(await adminPage.locator('#performance-cycle').innerText(), /ms[\s\S]*%/);
    // The redesigned panel prints "actual / target Hz" when the server reports a tick budget,
    // and plain "actual Hz" otherwise.
    assert.match(await adminPage.locator('#performance-tick-rate').innerText(), /^\d+\.\d{2}( \/ \d+\.\d{2})? Hz$/);
    assert.match(
      await adminPage.locator('#performance-tick-interval').innerText(),
      /^\d+\.\d{3} ms$/,
    );
    assert.match(
      await adminPage.locator('#performance-schedule-delay').innerText(),
      /^\d+\.\d{3} ms$/,
    );
    const firstPerformanceRequests = performanceRequests;
    await until(
      () => performanceRequests,
      (count) => count > firstPerformanceRequests,
      'Performance polling',
    );
    for (const width of [1440, 390, 360]) {
      await adminPage.setViewportSize({ width, height: 980 });
      await assertLayout();
      await adminPage.screenshot({
        path: path.join(output, `performance-${width}.png`),
        fullPage: true,
      });
    }
    const emptyTiming = {
      budgetMs: 30,
      samples: 0,
      overBudgetSamples: 0,
      p50Ms: null,
      p95Ms: null,
      p99Ms: null,
      overBudgetPercent: null,
    };
    let performanceFailure = false;
    await adminPage.route('**/world/admin/performance', (route) =>
      route.fulfill({
        status: performanceFailure ? 503 : 200,
        contentType: 'application/json',
        body: JSON.stringify(
          performanceFailure
            ? { error: 'admin-unavailable' }
            : {
                ...performance,
                tick: emptyTiming,
                publish: emptyTiming,
                cpu: {
                  ...performance.cpu,
                  usagePercent: null,
                  sampleWindowMs: null,
                  sampleAgeMs: null,
                  cores: [
                    { id: 0, usagePercent: null },
                    { id: 7, usagePercent: 0 },
                    { id: 12, usagePercent: 100 },
                  ],
                },
              },
        ),
      }),
    );
    await adminPage.locator('#refresh').click();
    await until(
      () => adminPage.locator('#performance-cpu-usage').innerText(),
      (text) => text === '—',
      'Pending CPU sample',
    );
    assert.equal(
      await adminPage.locator('#performance-tick [data-metric="p99Ms"]').innerText(),
      '—',
    );
    assert.equal(await adminPage.locator('#performance-cpu-cores meter:visible').count(), 2);
    assert.match(await adminPage.locator('#performance-cpu-cores').innerText(), /CPU 7\s+0\.0%/);
    assert.match(await adminPage.locator('#performance-cpu-cores').innerText(), /CPU 12\s+100\.0%/);
    await assertLayout();
    performanceFailure = true;
    await adminPage.locator('#refresh').click();
    await adminPage.locator('#performance-status.error').waitFor();
    assert.equal(await adminPage.locator('#performance-cpu-cores .cpu-core').count(), 3);
    await adminPage.unroute('**/world/admin/performance');
    await adminPage.locator('#refresh').click();
    await until(
      () => adminPage.locator('#performance-status').isHidden(),
      Boolean,
      'Performance recovery',
    );
    await adminPage.locator('#users-tab').click();
    const stoppedPerformanceRequests = performanceRequests;
    await new Promise((resolve) => setTimeout(resolve, 2200));
    assert.equal(
      performanceRequests,
      stoppedPerformanceRequests,
      'Inactive performance tab must not poll',
    );
    await adminPage.setViewportSize({ width: 1440, height: 980 });
    checks.push(
      'performance shows live thread/CPU/timing data, polls only while active, fits desktop/mobile, preserves unknown versus zero, and recovers from errors',
    );
  }

  await adminPage.locator('#level').fill('320');
  assert.equal(await adminPage.locator('#stars').inputValue(), '0');
  await adminPage.locator('#stars').fill('12345');
  await editCount('user', 1, 2);
  await editCount('user', 5, 7);
  assert.equal(await adminPage.locator('#user-inventory select').count(), 0);
  assert.equal(await commonPetal('user', 5).locator('.game-icon-count').innerText(), '\u00d77');
  await adminPage.locator('#save-user').click();
  await adminPage.locator('#user-status').filter({ hasText: '已保存，在线玩家已同步。' }).waitFor();
  assert.equal(await adminPage.locator('#stars').inputValue(), '12345');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT stars FROM profiles WHERE account=?').get(player.token).stars),
    12345,
  );
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text === 'Lvl 320'),
    'Live native profile update',
  );
  assert.equal(
    withDatabase(
      (db) => db.prepare('SELECT count(*) AS n FROM equipment WHERE account=?').get(player.token).n,
    ),
    2,
  );
  await observed.page.screenshot({ path: path.join(output, 'native-level-updated.png') });
  checks.push(
    'admin form updates Stars and inventory, removes surplus equipment and raises the native level from 319 to 320 without reconnecting',
  );

  await editCount('user', 5, 8);
  await adminPage.locator('#stars').fill('77');
  withDatabase((db) =>
    db.prepare('UPDATE profiles SET version=version+1 WHERE account=?').run(player.token),
  );
  await adminPage.locator('#save-user').click();
  await adminPage.locator('#user-status.error').waitFor();
  assert.equal(
    await inventoryCount('user', 5),
    '8',
  );
  assert.equal(await adminPage.locator('#stars').inputValue(), '77');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT stars FROM profiles WHERE account=?').get(player.token).stars),
    12345,
  );
  assert.equal(
    withDatabase(
      (db) =>
        db
          .prepare('SELECT count FROM inventory WHERE account=? AND type=5 AND rarity=0')
          .get(player.token).count,
    ),
    7,
  );
  await adminPage.locator('#reload-user').click();
  await until(
    () => inventoryCount('user', 5),
    (value) => value === '7',
    'Reload conflict',
  );
  assert.equal(await adminPage.locator('#stars').inputValue(), '12345');
  checks.push('version conflict preserves Stars and inventory drafts and leaves stored values untouched');

  for (const width of [1280, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 900 });
    await assertLayout();
    await adminPage.screenshot({ path: path.join(output, `users-${width}.png`), fullPage: true });
  }
  await adminPage.locator('#settings-tab').click();
  await adminPage.locator('#settings-fields:not([disabled])').waitFor();
  const initialLevel = adminPage.locator('#initial-level');
  const dailyLoginStars = adminPage.locator('#daily-login-stars');
  assert.equal(await initialLevel.inputValue(), '0');
  assert.equal(await dailyLoginStars.inputValue(), '0');
  await initialLevel.fill('2');
  await dailyLoginStars.fill('250');
  await adminPage.locator('#save-settings').click();
  await adminPage.locator('#settings-status').filter({ hasText: '全局设置已保存。' }).waitFor();
  assert.equal(await initialLevel.inputValue(), '2');
  assert.equal(await dailyLoginStars.inputValue(), '250');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT daily_login_stars AS amount FROM world_settings WHERE id=1').get().amount),
    250,
  );
  await commonPetal('starter', 5).waitFor();
  await editCount('starter', 5, 4);
  await adminPage.locator('#save-starter').click();
  await adminPage.locator('#starter-status').filter({ hasText: '全局初始花瓣已保存。' }).waitFor();
  const fresh = await register('NewStarter');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT experience FROM profiles WHERE account=?').get(fresh.token).experience),
    224,
  );
  assert.equal(
    withDatabase(
      (db) =>
        db
          .prepare('SELECT count FROM inventory WHERE account=? AND type=5 AND rarity=0')
          .get(fresh.token).count,
    ),
    4,
  );
  await assertLayout();
  await adminPage.screenshot({ path: path.join(output, 'starter-mobile.png'), fullPage: true });
  await adminPage.setViewportSize({ width: 1440, height: 980 });
  await assertLayout();
  await adminPage.screenshot({ path: path.join(output, 'starter-desktop.png'), fullPage: true });
  checks.push('desktop and mobile controls fit; global starter form changes the next registration');

  await adminPage.locator('#add-starter-item').click();
  await adminPage.locator('#item-rarities').getByRole('button', { name: 'Super', exact: true }).click();
  await adminPage.locator('#item-search').fill('Clover');
  await adminPage.locator('#item-catalog .item-picker-tile[data-type="46"]').click();
  // Sprite URLs carry a cache-busting ?v=<hash> query appended by the asset pipeline.
  assert.match(await adminPage.locator('#item-preview .game-icon-sprite').getAttribute('src'), /46_7\.svg(\?.*)?$/);
  for (const width of [1440, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 980 });
    await assertLayout();
    await adminPage.screenshot({ path: path.join(output, `petal-picker-${width}.png`), fullPage: true });
  }
  await adminPage.locator('#item-cancel').click();
  await adminPage.locator('#add-starter-item').click();
  await adminPage.locator('#item-catalog .item-picker-tile[data-type="5"]').click();
  await adminPage.locator('#item-count').fill('2');
  await adminPage.locator('#item-save').click();
  assert.equal(await inventoryCount('starter', 5), '6');
  await commonPetal('starter', 5).click();
  await adminPage.locator('#item-remove').click();
  assert.equal(await adminPage.locator('#starter-inventory [data-type="5"]').count(), 0);
  await adminPage.locator('#reload-starter').click();
  await until(() => inventoryCount('starter', 5), (value) => value === '4', 'Reload icon inventory');
  await until(() => adminPage.locator('#starter-inventory img').evaluateAll((images) =>
    images.every((image) => image.complete && image.naturalWidth > 0)),
  Boolean, 'Original game icons render locally');
  checks.push('original rarity borders and variant sprites render; icon picker searches, cancels, merges quantities and removes items on desktop/mobile');

  await adminPage.setViewportSize({ width: 1440, height: 980 });
  await adminPage.locator('#spawn-tab').click();
  await adminPage.locator('#spawn-map:not([disabled])').waitFor();
  await adminPage.locator('#spawn-map').selectOption('garden');
  await adminPage.locator('#spawn-fields:not([disabled])').waitFor();
  const gardenMap = await (await fetch(host.url + 'world/admin/maps/garden', {
    headers: { Authorization: 'Bearer ' + admin.token },
  })).json();
  await adminPage.locator('#choose-spawn-mob').click();
  await adminPage.locator('#item-rarities').getByRole('button', { name: 'Unusual', exact: true }).click();
  await adminPage.locator('#item-search').fill('#7');
  await adminPage.locator('#item-catalog .item-picker-tile[data-type="7"]').click();
  await adminPage.locator('#item-count').fill('3');
  await adminPage.locator('#item-save').click();
  assert.equal(await adminPage.locator('#spawn-mob .game-icon-count').innerText(), '\u00d73');
  await adminPage.locator('#map-zoom-in').click();
  await until(() => adminPage.locator('#map-scale').innerText(), (value) => value === '150%', 'Map zoom');
  await adminPage.locator('#map-fit').click();
  const mapCanvas = adminPage.locator('#spawn-canvas');
  const rectangle = await mapCanvas.boundingBox();
  const scale = Math.min(
    (rectangle.width - 32) / (gardenMap.bounds.maxX - gardenMap.bounds.minX),
    (rectangle.height - 32) / (gardenMap.bounds.maxY - gardenMap.bounds.minY),
  );
  const targetX = gardenMap.spawn.x + 200;
  const targetY = gardenMap.spawn.y;
  await mapCanvas.click({ position: {
    x: rectangle.width / 2 + (targetX - (gardenMap.bounds.minX + gardenMap.bounds.maxX) / 2) * scale,
    y: rectangle.height / 2 + (targetY - (gardenMap.bounds.minY + gardenMap.bounds.maxY) / 2) * scale,
  } });
  assert.ok(Math.abs(Number(await adminPage.locator('#spawn-x').inputValue()) - targetX) < 2 / scale);
  await adminPage.locator('#spawn-x').fill(String(targetX));
  await adminPage.locator('#spawn-y').fill(String(targetY));
  const canvasColors = await mapCanvas.evaluate((canvas) => {
    const bytes = canvas.getContext('2d').getImageData(0, 0, canvas.width, canvas.height).data;
    const colors = new Set();
    for (let index = 0; index < bytes.length; index += 256)
      colors.add(`${bytes[index]},${bytes[index + 1]},${bytes[index + 2]}`);
    return colors.size;
  });
  assert.ok(canvasColors > 8, 'Actual map geometry and markers must render');
  await adminPage.route('**/world/admin/spawn', (route) => route.fulfill({
    status: 409, contentType: 'application/json', body: '{"error":"map-changed"}',
  }), { times: 1 });
  await adminPage.locator('#spawn-submit').click();
  await adminPage.locator('#spawn-status.error').waitFor();
  assert.equal(await adminPage.locator('#spawn-x').inputValue(), String(targetX));
  await adminPage.locator('#spawn-submit').click();
  await adminPage.locator('#spawn-status').filter({ hasText: /已在 .* 生成 3 \/ 3 个怪物/ }).waitFor();
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text.includes('Soldier Ant')),
    'Admin-spawned mob rendered by the original client',
  );
  await observed.page.screenshot({ path: path.join(output, 'spawn-native-client.png') });
  for (const width of [1440, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 980 });
    await assertLayout();
    await adminPage.screenshot({ path: path.join(output, `spawn-${width}.png`), fullPage: true });
  }
  await adminPage.locator('#spawn-map').selectOption('pyramid');
  await until(() => adminPage.locator('#spawn-map-name').innerText(), (name) => name === '金字塔', 'Actual Pyramid map');
  assert.equal(await adminPage.locator('#spawn-x').inputValue(), '');
  assert.ok(await adminPage.locator('#spawn-submit').isDisabled());
  await adminPage.screenshot({ path: path.join(output, 'spawn-pyramid-mobile.png'), fullPage: true });
  checks.push('map geometry renders; zoom, point selection, rarity/count choice, stale-map drafts, actual spawning and Pyramid switching work on desktop/mobile');

  await adminPage.locator('#notices-tab').click();
  assert.ok(await adminPage.locator('#send-notice').isDisabled());
  // 683 three-byte characters exceed the 2048-byte limit (one line of the 16 allowed).
  await adminPage.locator('#notice-message').fill('中'.repeat(683));
  assert.match(await adminPage.locator('#notice-length').innerText(), /^2049 \/ 2048 字节 · \d+ \/ 16 行/);
  assert.ok(await adminPage.locator('#send-notice').isDisabled());
  const notice = 'Admin notice 中文';
  await adminPage.locator('#notice-message').fill(notice);
  await adminPage.locator('#notice-color').fill('#ff6633');
  assert.equal(await adminPage.locator('#notice-color-hex').inputValue(), '#ff6633');
  await adminPage.locator('#notice-color-hex').fill('#12abef');
  assert.equal(await adminPage.locator('#notice-color').inputValue(), '#12abef');
  assert.equal(
    await adminPage.locator('#notice-preview').evaluate((node) => getComputedStyle(node).color),
    'rgb(18, 171, 239)',
  );
  await observed.page.evaluate((target) => {
    window.__adminNoticeColors = [];
    const fillText = CanvasRenderingContext2D.prototype.fillText;
    CanvasRenderingContext2D.prototype.fillText = function (text, ...args) {
      if (String(text).includes(target)) window.__adminNoticeColors.push(this.fillStyle);
      return fillText.call(this, text, ...args);
    };
  }, notice);
  for (const width of [1440, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 900 });
    await assertLayout();
    await adminPage.screenshot({
      path: path.join(output, `notices-${width}.png`),
      fullPage: true,
    });
  }
  await adminPage.locator('#send-notice').click();
  await adminPage.locator('#notice-status').filter({ hasText: '已发送至 1 位在线玩家。' }).waitFor();
  assert.equal(await adminPage.locator('#notice-message').inputValue(), '');
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text === notice),
    'Native system notice',
  );
  assert.deepEqual(
    await observed.page.evaluate(() => [...new Set(window.__adminNoticeColors)]),
    ['#12abef'],
    'The original canvas must draw the notice in the selected RGB color',
  );
  await observed.page.screenshot({ path: path.join(output, 'native-system-notice.png') });
  await adminPage.locator('#notice-message').fill('保留失败草稿');
  await adminPage.route(
    '**/world/admin/notices',
    (route) =>
      route.fulfill({
        status: 503,
        contentType: 'application/json',
        body: '{"error":"admin-unavailable"}',
      }),
    { times: 1 },
  );
  await adminPage.locator('#send-notice').click();
  await adminPage.locator('#notice-status.error').waitFor();
  assert.equal(await adminPage.locator('#notice-message').inputValue(), '保留失败草稿');
  assert.ok(await adminPage.locator('#send-notice').isEnabled());
  checks.push(
    'global notices validate UTF-8 byte length, sync color controls, fit mobile, preserve failed drafts and render in the selected color in the original client',
  );

  await adminPage.locator('#settings-tab').click();
  await adminPage.locator('#settings-fields:not([disabled])').waitFor();
  assert.ok(await adminPage.locator('#allow-guests').isChecked());
  assert.equal(await adminPage.locator('#cancel-mark-confinement').isChecked(), false);
  await adminPage.locator('#cancel-mark-confinement').check();
  assert.equal(await adminPage.locator('#settings-dirty').innerText(), '有未保存修改');
  const multiplierInput = adminPage.locator('#base-drop-multiplier');
  const areaPerMob = adminPage.locator('#area-per-mob');
  const gardenArea = adminPage.locator('#area-per-mob-overrides input[data-map="garden"]');
  const jungleArea = adminPage.locator('#area-per-mob-overrides input[data-map="jungle"]');
  const oceanArea = adminPage.locator('#area-per-mob-overrides input[data-map="ocean"]');
  assert.equal(await areaPerMob.inputValue(), '1000000');
  assert.equal(await adminPage.locator('.spawn-area-details').getAttribute('open'), null);
  await adminPage.locator('.spawn-area-details summary').click();
  assert.equal(await gardenArea.inputValue(), '1100000');
  assert.equal(await jungleArea.inputValue(), '1050000');
  assert.equal(await oceanArea.inputValue(), '');
  for (const invalid of ['', '0', '-1', '1.5', '4294967296']) {
    await areaPerMob.fill(invalid);
    assert.equal(await areaPerMob.evaluate((input) => input.checkValidity()), false);
  }
  await areaPerMob.fill('2000000');
  for (const invalid of ['0', '-1', '1.5', '4294967296']) {
    await gardenArea.fill(invalid);
    assert.equal(await gardenArea.evaluate((input) => input.checkValidity()), false);
  }
  await gardenArea.fill('1500000');
  await jungleArea.fill('');
  await oceanArea.fill('2500000');
  const superCooldown = adminPage.locator('#super-spawn-cooldown');
  const rockCooldown = adminPage.locator('#super-spawn-overrides input[data-type="1"]');
  assert.equal(await superCooldown.inputValue(), '900');
  await adminPage.locator('.super-cooldown-details summary').click();
  assert.equal(await rockCooldown.inputValue(), '');
  await rockCooldown.fill('0');
  await superCooldown.fill('300');
  const squadLimit = adminPage.locator('#squad-level-limit');
  assert.equal(await squadLimit.inputValue(), '20');
  for (const valid of ['200', '319']) {
    await squadLimit.fill(valid);
    assert.equal(await squadLimit.evaluate((input) => input.checkValidity()), true);
  }
  for (const invalid of ['', '-1', '1.5', '320']) {
    await squadLimit.fill(invalid);
    assert.equal(await squadLimit.evaluate((input) => input.checkValidity()), false);
  }
  await squadLimit.fill('7');
  assert.equal(await multiplierInput.inputValue(), '1');
  for (const invalid of ['', '0', '-1', '1.5', '4294967296']) {
    await multiplierInput.fill(invalid);
    assert.equal(await multiplierInput.evaluate((input) => input.checkValidity()), false);
  }
  await multiplierInput.fill('5');
  assert.equal(await adminPage.locator('#settings-dirty').innerText(), '有未保存修改');
  await adminPage.locator('#allow-guests').uncheck();
  withDatabase((db) => db.exec('UPDATE world_settings SET version=version+1'));
  await adminPage.locator('#save-settings').click();
  await adminPage.locator('#settings-status.error').waitFor();
  assert.equal(await areaPerMob.inputValue(), '2000000');
  assert.equal(await gardenArea.inputValue(), '1500000');
  assert.equal(await jungleArea.inputValue(), '');
  assert.equal(await oceanArea.inputValue(), '2500000');
  assert.equal(await superCooldown.inputValue(), '300');
  assert.equal(await rockCooldown.inputValue(), '0');
  assert.equal(await adminPage.locator('#allow-guests').isChecked(), false);
  assert.equal(await multiplierInput.inputValue(), '5');
  assert.equal(await squadLimit.inputValue(), '7');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT allow_guests FROM world_settings').get().allow_guests),
    1,
  );
  assert.equal(
    withDatabase(
      (db) =>
        db.prepare('SELECT base_drop_multiplier FROM world_settings').get().base_drop_multiplier,
    ),
    1,
  );
  await adminPage.locator('#reload-settings').click();
  await until(
    () => adminPage.locator('#allow-guests').isChecked(),
    Boolean,
    'Reload guest policy conflict',
  );
  assert.equal(await multiplierInput.inputValue(), '1');
  assert.equal(await squadLimit.inputValue(), '20');
  assert.equal(await adminPage.locator('#cancel-mark-confinement').isChecked(), false);
  await adminPage.locator('#cancel-mark-confinement').check();
  assert.equal(await areaPerMob.inputValue(), '1000000');
  assert.equal(await gardenArea.inputValue(), '1100000');
  await areaPerMob.fill('2000000');
  await gardenArea.fill('1500000');
  await jungleArea.fill('');
  await oceanArea.fill('2500000');
  assert.equal(await superCooldown.inputValue(), '900');
  assert.equal(await rockCooldown.inputValue(), '');
  await superCooldown.fill('600');
  await rockCooldown.fill('1200');
  await adminPage.locator('.super-cooldown-details summary').click();
  await adminPage.locator('#allow-guests').uncheck();
  await multiplierInput.fill('5');
  await squadLimit.fill('7');
  await adminPage.locator('#save-settings').click();
  await adminPage.locator('#settings-status').filter({ hasText: '全局设置已保存。' }).waitFor();
  assert.equal(await multiplierInput.inputValue(), '5');
  assert.equal(await adminPage.locator('#cancel-mark-confinement').isChecked(), true);
  assert.equal(withDatabase((db) => db.prepare('SELECT cancel_mark_confinement FROM world_settings').get().cancel_mark_confinement), 1);
  assert.equal(await superCooldown.inputValue(), '600');
  assert.equal(await areaPerMob.inputValue(), '2000000');
  assert.equal(await gardenArea.inputValue(), '1500000');
  assert.equal(await jungleArea.inputValue(), '');
  assert.equal(await oceanArea.inputValue(), '2500000');
  assert.equal(withDatabase((db) => db.prepare('SELECT area_per_mob FROM world_settings').get().area_per_mob), 2000000);
  assert.deepEqual(withDatabase((db) => db.prepare('SELECT map_id,area_per_mob FROM spawn_area_overrides ORDER BY map_id').all()).map((row) => [row.map_id, row.area_per_mob]), [
    ['garden', 1500000], ['ocean', 2500000], ['pyramid', 700000],
  ]);
  assert.equal(await rockCooldown.inputValue(), '1200');
  assert.equal(
    withDatabase((db) => db.prepare('SELECT squad_level_limit FROM world_settings').get().squad_level_limit),
    7,
  );
  assert.equal(
    withDatabase(
      (db) =>
        db.prepare('SELECT base_drop_multiplier FROM world_settings').get().base_drop_multiplier,
    ),
    5,
  );
  for (const width of [1440, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 900 });
    await assertLayout();
    await adminPage.screenshot({
      path: path.join(output, `settings-${width}.png`),
      fullPage: true,
    });
  }
  const accountCount = () =>
    withDatabase((db) => db.prepare('SELECT count(*) AS n FROM guests').get().n);
  const beforeRedirects = accountCount();
  for (const { savedToken, query } of [
    {},
    { savedToken: 'malformed' },
    { savedToken: 'a'.repeat(64) },
    { savedToken: player.token, query: '?token=invalid' },
    { savedToken: player.token, query: '?token=' + 'a'.repeat(64) },
  ]) {
    const visitor = await browser.newContext();
    try {
      if (savedToken) {
        await visitor.addInitScript(
          (token) => localStorage.setItem('cp6_player_id', token),
          savedToken,
        );
      }
      const page = await visitor.newPage();
      const clientRequests = [];
      page.on('request', (request) => {
        if (new URL(request.url()).pathname === '/client.js') clientRequests.push(request.url());
      });
      await page.goto(host.url + (query || ''));
      await page.waitForURL(host.url + 'register');
      assert.deepEqual(clientRequests, [], 'Redirected visits must never load the original client');
    } finally {
      await visitor.close();
    }
  }
  assert.equal(accountCount(), beforeRedirects, 'Redirects must not allocate guest accounts');
  const beforeReload = observed.requests.length;
  await observed.page.reload();
  await until(
    () => observed.page.evaluate(() => Boolean(window.Module?.calledRun)),
    Boolean,
    'Original runtime after policy verification',
  );
  assert.equal(observed.page.url(), host.url);
  const startupPaths = observed.requests
    .slice(beforeReload)
    .map((request) => new URL(request.url).pathname);
  assert.ok(
    startupPaths.indexOf('/world/accounts/policy') < startupPaths.indexOf('/world/accounts/verify'),
  );
  assert.ok(startupPaths.indexOf('/world/accounts/verify') < startupPaths.indexOf('/client.js'));
  checks.push(
    'disabled guests redirect missing, malformed and unknown tokens before client load; valid stored account starts after verification',
  );
  await adminPage.locator('#allow-guests').check();
  await adminPage.locator('#save-settings').click();
  await adminPage.locator('#settings-status').filter({ hasText: '全局设置已保存。' }).waitFor();
  const guest = await observedPage(browser, host.url);
  await guest.context.close();
  checks.push(
    'global settings validate and persist the base drop multiplier, preserve conflicted drafts, fit desktop and mobile, and re-enable anonymous startup',
  );

  await observed.context.close();
  await adminPage.locator('#users-tab').click();
  await adminPage.locator('#refresh').click();
  await until(
    () => adminPage.locator('#online-count').innerText(),
    (value) => value === '0',
    'Offline roster',
  );
  withDatabase((db) => {
    const guest = db.prepare('INSERT INTO guests(token) VALUES(?)');
    const profile = db.prepare('INSERT INTO profiles(account,name) VALUES(?,?)');
    db.exec('BEGIN');
    for (let index = 0; index < 57; index++) {
      const token = (index + 1).toString(16).padStart(64, '0');
      guest.run(token);
      profile.run(token, 'Pager' + String(index).padStart(3, '0'));
    }
    db.exec('COMMIT');
  });
  const rosterResponse = await fetch(host.url + 'world/admin/users', {
    headers: { Authorization: 'Bearer ' + admin.token },
  });
  assert.equal(rosterResponse.status, 200);
  const roster = (await rosterResponse.json()).users.sort((a, b) =>
    Number(b.online) - Number(a.online) ||
    (a.name || '').localeCompare(b.name || '') || a.id.localeCompare(b.id),
  );
  const visibleUsers = () => adminPage.locator('#users tr').evaluateAll((rows) =>
    rows.map((row) => row.dataset.id));
  await adminPage.locator('#refresh').click();
  await until(() => adminPage.locator('#total-count').innerText(),
    (value) => Number(value) === roster.length, 'Expanded user roster');
  assert.equal(await adminPage.locator('#users-page-size').inputValue(), '10');
  for (const size of [10, 20, 50]) {
    await adminPage.locator('#users-page-size').selectOption(String(size));
    assert.ok(await adminPage.locator('#users-previous-page').isDisabled());
    const collected = [];
    for (let page = 0; page < Math.ceil(roster.length / size); page++) {
      const expected = roster.slice(page * size, (page + 1) * size).map((user) => user.id);
      assert.deepEqual(await visibleUsers(), expected);
      collected.push(...expected);
      if ((page + 1) * size < roster.length) await adminPage.locator('#users-next-page').click();
    }
    assert.ok(await adminPage.locator('#users-next-page').isDisabled());
    assert.equal(new Set(collected).size, roster.length);
    await adminPage.locator('#refresh').click();
    const lastPageStart = (Math.ceil(roster.length / size) - 1) * size;
    assert.deepEqual(await visibleUsers(), roster.slice(lastPageStart).map((user) => user.id));
  }
  await adminPage.locator('#search').fill('Pager00');
  // The search matches name, id, map and guild fields (web/admin.js indexUsers);
  // derive the expectation from the roster instead of a fixed count.
  const matchingPager = roster.filter((user) =>
    [user.name, user.id, user.map, user.guild?.name, user.guild?.tag].join('\0').toLowerCase().includes('pager00'))
    .map((user) => user.id).sort();
  // The table re-renders asynchronously after the input event; wait for it to settle.
  await until(() => visibleUsers(), (ids) =>
    ids.length === matchingPager.length &&
    [...ids].sort().every((id, index) => id === matchingPager[index]), 'Search filters the roster');
  assert.deepEqual((await visibleUsers()).sort(), matchingPager, 'search lists the matching roster users: ' +
    JSON.stringify(await adminPage.locator('#users tr').evaluateAll((rows) =>
      rows.map((row) => row.dataset.id + ' ' + row.innerText.replace(/\s+/g, ' ').slice(0, 60)))));
  assert.equal(await adminPage.locator('#users-page-info').innerText(), '第 1 / 1 页');
  await adminPage.locator('#online-only').check();
  assert.ok(await adminPage.locator('#empty-users').isVisible());
  assert.ok(await adminPage.locator('#users-next-page').isDisabled());
  assert.ok(await adminPage.locator('#users-previous-page').isDisabled());
  await adminPage.locator('#online-only').uncheck();
  await adminPage.locator('#search').fill('');
  await adminPage.locator('#users-page-size').selectOption('10');
  await adminPage.getByRole('button', { name: '编辑 GardenPlayer', exact: true }).click();
  await adminPage.locator('#level').fill('6');
  await adminPage.locator('#users-next-page').click();
  assert.equal(await adminPage.locator('#level').inputValue(), '6');
  assert.equal(await adminPage.locator('#user-dirty').innerText(), '有未保存修改');
  await adminPage.locator('#users-previous-page').click();
  assert.equal(await adminPage.locator('#users tr.selected').count(), 1);
  await adminPage.locator('#reload-user').click();
  await until(() => adminPage.locator('#user-dirty').innerText(),
    (value) => value === '', 'Reload paginated editor draft');
  await adminPage.locator('#users-page-size').selectOption('50');
  await adminPage.locator('#users-next-page').click();
  withDatabase((db) => {
    db.exec("DELETE FROM profiles WHERE name LIKE 'Pager%'; DELETE FROM guests WHERE token NOT IN (SELECT account FROM profiles)");
  });
  await adminPage.locator('#refresh').click();
  await until(() => adminPage.locator('#users-page-info').innerText(),
    (value) => value === '第 1 / 1 页', 'Clamp removed final user page');
  assert.ok(await adminPage.locator('#users tr').count() > 0);
  await adminPage.locator('#users-page-size').selectOption('10');
  checks.push('users paginate by 10/20/50 without gaps; filters reset pages, refresh preserves pages, removed final pages clamp, and editor drafts survive navigation');

  await adminPage.setViewportSize({ width: 1440, height: 980 });
  const divider = adminPage.getByRole('separator', { name: '调整用户列表与存档宽度' });
  const rosterWidth = () => adminPage.locator('#users-roster').evaluate((node) => node.getBoundingClientRect().width);
  const beforeResize = await rosterWidth();
  const dividerBox = await divider.boundingBox();
  await adminPage.mouse.move(dividerBox.x + dividerBox.width / 2, dividerBox.y + 50);
  await adminPage.mouse.down();
  await adminPage.mouse.move(dividerBox.x - 150, dividerBox.y + 50, { steps: 5 });
  await adminPage.mouse.up();
  const afterResize = await rosterWidth();
  assert.ok(beforeResize - afterResize > 140);
  assert.equal(await adminPage.locator('body').evaluate((node) => node.classList.contains('resizing-users')), false);
  await adminPage.screenshot({ path: path.join(output, 'users-resized-desktop.png'), fullPage: true });
  await adminPage.reload();
  await adminPage.locator('#console:not([hidden])').waitFor();
  await until(rosterWidth, (width) => Math.abs(width - afterResize) < 2, 'Persisted user split width');
  await adminPage.getByRole('button', { name: '编辑 GardenPlayer', exact: true }).click();
  await adminPage.locator('#editor-content:not([hidden])').waitFor();
  await divider.focus();
  await divider.press('ArrowRight');
  assert.ok(await rosterWidth() > afterResize + 15);
  await divider.press('Home');
  assert.ok(Math.abs(await rosterWidth() - 360) < 2);
  await assertLayout();
  await divider.press('End');
  assert.ok(Math.abs(await adminPage.locator('#user-editor').evaluate((node) => node.offsetWidth) - 340) < 2);
  await assertLayout();
  await divider.dblclick();
  assert.ok(Math.abs(await rosterWidth() - beforeResize) < 2);
  for (const width of [1151, 1150, 800, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 900 });
    assert.equal(await divider.isVisible(), width > 1150);
    await assertLayout();
    if (width <= 1150) {
      const panels = await adminPage.locator('#users-workspace').evaluate((node) => {
        const roster = node.querySelector('.roster').getBoundingClientRect();
        const editor = node.querySelector('#user-editor').getBoundingClientRect();
        return { rosterBottom: roster.bottom, editorTop: editor.top };
      });
      assert.ok(panels.editorTop >= panels.rosterBottom - 1);
    }
    await adminPage.screenshot({ path: path.join(output, `users-pagination-${width}.png`), fullPage: true });
  }
  checks.push('user splitter supports drag and keyboard adjustment, clamps both panels, persists across reload, resets on double-click and stacks on mobile');
  await checkPerformance();
  withDatabase((db) => db.prepare('UPDATE guests SET is_admin=0 WHERE token=?').run(admin.token));
  await adminPage.locator('#refresh').click();
  await adminPage
    .locator('#access-message')
    .filter({ hasText: '当前账号没有管理员权限。' })
    .waitFor();
  assert.ok(await adminPage.locator('#console').isHidden());
  assert.deepEqual(pageErrors, []);
  assert.deepEqual(observed.errors, []);
  checks.push('disconnect updates presence and database revocation locks the console immediately');
  await writeFile(
    path.join(output, 'report.json'),
    JSON.stringify({ result: 'pass', checks }, null, 2) + '\n',
  );
  console.log(JSON.stringify({ result: 'pass', output, checks }));
} catch (error) {
  await adminPage
    ?.screenshot({ path: path.join(output, 'failure-admin.png'), fullPage: true })
    .catch(() => {});
  await observed?.page.screenshot({ path: path.join(output, 'failure-game.png') }).catch(() => {});
  const labels = observed ? await readNativeUi(observed.page).catch(() => []) : [];
  await writeFile(
    path.join(output, 'failure.json'),
    JSON.stringify(
      { error: String(error), checks, labels, errors: observed?.errors ?? [] },
      null,
      2,
    ) + '\n',
  );
  throw error;
} finally {
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';
import { readNativeUi, skipNativePasskey } from './native-ui.mjs';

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
async function assertLayout() {
  const layout = await adminPage.evaluate(() => {
    const controls = [
      ...document.querySelectorAll(
        '#user-editor input, #user-editor select, #user-editor button, #starter-view input, #starter-view select, #starter-view button, #notices-view input, #notices-view textarea, #notices-view button, #settings-view input, #settings-view button, .filters input',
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
            : [{ tag: element.tagName, id: element.id, left: rect.left, right: rect.right }];
        }),
    };
  });
  assert.ok(
    layout.scrollWidth <= layout.width && !layout.overflowing.length,
    'Admin controls must fit the viewport: ' + JSON.stringify(layout),
  );
}
async function register(username) {
  const response = await fetch(host.url + 'world/accounts/register', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ username, password: 'example-password' }),
  });
  assert.equal(response.status, 201);
  return response.json();
}

try {
  host = await startWorldHost({ database });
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
  await adminPage.getByText('GardenPlayer', { exact: true }).waitFor();

  observed = await observedPage(browser, host.url + '?token=' + player.token);
  await clickNative('Play as guest');
  await skipNativePasskey(observed.page);
  await clickNative('Ready');
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text === 'Lvl 1'),
    'Original level HUD',
  );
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
  const playerRow = adminPage.locator('tr').filter({ hasText: 'GardenPlayer' });
  assert.match(await playerRow.innerText(), /在线[\s\S]*garden[\s\S]*Flowers/);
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
    assert.match(await adminPage.locator('#performance-tick-rate').innerText(), /^\d+\.\d{2} Hz$/);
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

  await adminPage.locator('#level').fill('5');
  await adminPage.locator('#user-inventory .inventory-row').nth(0).locator('input').fill('2');
  await adminPage.locator('#user-inventory .inventory-row').nth(1).locator('input').fill('7');
  await adminPage.locator('#save-user').click();
  await adminPage.getByText('已保存，在线玩家已同步。', { exact: true }).waitFor();
  await until(
    () => readNativeUi(observed.page),
    (labels) => labels.some((label) => label.text === 'Lvl 5'),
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
    'admin form updates inventory, removes surplus equipment and updates native level without reconnecting',
  );

  await adminPage.locator('#user-inventory .inventory-row').nth(1).locator('input').fill('8');
  withDatabase((db) =>
    db.prepare('UPDATE profiles SET version=version+1 WHERE account=?').run(player.token),
  );
  await adminPage.locator('#save-user').click();
  await adminPage.locator('#user-status.error').waitFor();
  assert.equal(
    await adminPage.locator('#user-inventory .inventory-row').nth(1).locator('input').inputValue(),
    '8',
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
    () => adminPage.locator('#user-inventory .inventory-row').nth(1).locator('input').inputValue(),
    (value) => value === '7',
    'Reload conflict',
  );
  checks.push('version conflict preserves draft and leaves stored inventory untouched');

  for (const width of [1280, 390, 360]) {
    await adminPage.setViewportSize({ width, height: 900 });
    await assertLayout();
    await adminPage.screenshot({ path: path.join(output, `users-${width}.png`), fullPage: true });
  }
  await adminPage.locator('#starter-tab').click();
  await adminPage.locator('#starter-inventory .inventory-row').nth(1).waitFor();
  await adminPage.locator('#starter-inventory .inventory-row').nth(1).locator('input').fill('4');
  await adminPage.locator('#save-starter').click();
  await adminPage.getByText('全局初始花瓣已保存。', { exact: true }).waitFor();
  const fresh = await register('NewStarter');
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

  await adminPage.locator('#notices-tab').click();
  assert.ok(await adminPage.locator('#send-notice').isDisabled());
  await adminPage.locator('#notice-message').fill('中'.repeat(171));
  assert.equal(await adminPage.locator('#notice-length').innerText(), '513 / 512 字节');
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
  await adminPage.getByText('已发送至 1 位在线玩家。', { exact: true }).waitFor();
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
  const multiplierInput = adminPage.locator('#base-drop-multiplier');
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
  assert.equal(await adminPage.locator('#allow-guests').isChecked(), false);
  assert.equal(await multiplierInput.inputValue(), '5');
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
  await adminPage.locator('#allow-guests').uncheck();
  await multiplierInput.fill('5');
  await adminPage.locator('#save-settings').click();
  await adminPage.getByText('全局设置已保存。', { exact: true }).waitFor();
  assert.equal(await multiplierInput.inputValue(), '5');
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
  await adminPage.getByText('全局设置已保存。', { exact: true }).waitFor();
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

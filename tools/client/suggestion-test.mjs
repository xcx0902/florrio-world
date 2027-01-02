import assert from 'node:assert/strict';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from './serve.mjs';
import { accountFixture } from '../../tests/account-fixture.mjs';
import { launchBrowser } from './browser.mjs';

const output = path.resolve(process.env.WORLD_SUGGESTIONS_OUTPUT || 'reports/local/suggestions');
const temporary = await mkdtemp(path.join(tmpdir(), 'world-suggestions-browser-'));
const database = path.join(temporary, 'accounts.sqlite');
await mkdir(output, { recursive: true });
const checks = [];
const errors = [];
let host, browser;

function db(action) {
  const connection = new DatabaseSync(database);
  try {
    connection.exec('PRAGMA busy_timeout=2500');
    return action(connection);
  } finally {
    connection.close();
  }
}
async function register(username) {
  return accountFixture(database, username);
}
async function pageFor(account) {
  const context = await browser.newContext({ viewport: { width: 1440, height: 1000 } });
  if (account) {
    await context.addInitScript(
      (credential) => localStorage.setItem('cp6_player_id', credential), account.token,
    );
  }
  const page = await context.newPage();
  page.on('pageerror', (error) => errors.push(error.message));
  await page.goto(host.url + 'suggestions');
  await page.locator('#suggestions[aria-busy="false"]').waitFor({ state: 'attached' });
  return page;
}
async function text(page, selector, value) {
  await page.locator(selector).filter({ hasText: value }).waitFor();
}
async function suggestionIds(page) {
  await page.locator('#suggestions[aria-busy="false"]').waitFor({ state: 'attached' });
  return page.locator('.suggestion').evaluateAll((nodes) => nodes.map((node) => node.dataset.id));
}
async function layout(page) {
  const overflow = await page.evaluate(() => {
    const width = innerWidth;
    return {
      page: document.documentElement.scrollWidth > width,
      controls: [...document.querySelectorAll('input, textarea, select, button, h1, h2, h3')]
        .filter((node) => node.getClientRects().length)
        .filter((node) => {
          const rect = node.getBoundingClientRect();
          return rect.left < 0 || rect.right > width + 1;
        })
        .map((node) => node.id || node.tagName),
    };
  });
  assert.deepEqual(overflow, { page: false, controls: [] });
}

try {
  host = await startWorldHost({ database });
  const player = await register('SuggestPlayer');
  const admin = await register('SuggestAdmin');
  db((connection) => {
    connection.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token);
  });
  browser = await launchBrowser();
  const anonymous = await pageFor();
  assert.ok(await anonymous.locator('#empty').isVisible());
  assert.ok(await anonymous.locator('#submit').isDisabled());
  assert.ok(await anonymous.locator('#account-message').isVisible());
  assert.equal(await anonymous.locator('#status-filter').inputValue(), 'pending');
  assert.equal(await anonymous.locator('#sort-filter').inputValue(), 'new');
  assert.equal(await anonymous.locator('#page-size').inputValue(), '10');
  checks.push('anonymous visitors can browse the suggestion board without an identity');

  const reporter = await pageFor(player);
  await text(reporter, '#identity', player.username);
  const title = '<img src=x onerror=alert(1)> 每日任务与连续登录';
  const description = '建议内容：\n1. 每日任务\n2. 连续登录奖励';
  await reporter.locator('#title').fill(title);
  await reporter.locator('#category').selectOption('gameplay');
  await reporter.locator('#description').fill(description);
  await reporter.locator('#submit').click();
  await text(reporter, '#form-message', '已提交');
  await reporter.locator('.suggestion').waitFor();
  assert.equal(await reporter.locator('.suggestion h3').textContent(), title);
  assert.equal(await reporter.locator('.description').textContent(), description);
  assert.equal(await reporter.locator('.suggestion img').count(), 0);
  assert.equal(await reporter.locator('.moderation').count(), 0);
  assert.equal(await reporter.locator('.category').textContent(), '玩法');
  assert.equal(await reporter.locator('.status').textContent(), '待评估');
  const firstId = await reporter.locator('.suggestion').first().getAttribute('data-id');
  await anonymous.locator('#refresh').click();
  await anonymous.locator('.suggestion').waitFor();
  assert.ok(await anonymous.locator('.vote').isDisabled());
  checks.push('players submit with server-recorded names; suggestion HTML renders as plain text');

  await reporter.locator('.vote').click();
  await text(reporter, '.vote', '已投票 · 1');
  assert.equal(await reporter.locator('.vote').getAttribute('aria-pressed'), 'true');
  await reporter.locator('.vote').click();
  await text(reporter, '.vote', '投票 · 0');
  await reporter.locator('.vote').click();
  await text(reporter, '.vote', '已投票 · 1');
  await anonymous.locator('#refresh').click();
  await text(anonymous, '.vote', '投票 · 1');
  checks.push('logged-in players toggle a single vote; anonymous visitors see the count but cannot vote');

  const manager = await pageFor(admin);
  await text(manager, '#identity', '管理员');
  await manager.locator('.moderation select').selectOption('accepted');
  await manager.locator('.moderation input[type="text"]').first().fill('已采纳，计划下个版本实装');
  await manager.getByRole('button', { name: '保存', exact: true }).click();
  await text(manager, '#list-message', '状态已保存');
  await manager.locator('#status-filter').selectOption('');
  await text(manager, '.status', '已采纳');
  await text(manager, '.admin-note', '计划下个版本实装');
  checks.push('admins change status and publish an official reply');

  const second = await (await fetch(host.url + 'world/suggestions', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json', Authorization: 'Bearer ' + player.token },
    body: JSON.stringify({ title: '被合并的建议', category: 'other', description: '内容' }),
  })).json();
  await manager.locator('#refresh').click();
  await manager.locator(`.suggestion[data-id="${second.id}"]`).waitFor();
  const row = manager.locator(`.suggestion[data-id="${firstId}"]`);
  await row.locator('.moderation select').selectOption('merged');
  await row.locator('.moderation input[type="text"]').nth(1).fill(second.id);
  await row.getByRole('button', { name: '保存', exact: true }).click();
  await text(manager, '#list-message', '状态已保存');
  await text(row, '.merged-into', '已合并至建议 #' + second.id);
  assert.equal(await row.locator('.moderation select').inputValue(), 'merged');
  checks.push('admins merge a suggestion into another suggestion');

  const settings = await (await fetch(host.url + 'world/admin/settings', {
    headers: { Authorization: 'Bearer ' + admin.token },
  })).json();
  const pool = [{ type: 5, rarity: 0, count: 1 }];
  assert.equal((await fetch(host.url + 'world/admin/settings', {
    method: 'PUT',
    headers: { 'Content-Type': 'application/json', Authorization: 'Bearer ' + admin.token },
    body: JSON.stringify({ ...settings, bugRewardPool: pool }),
  })).status, 200);
  await manager.locator('#refresh').click();
  const rewardedRow = manager.locator(`.suggestion[data-id="${firstId}"]`);
  await rewardedRow.locator('.moderation').waitFor();
  await rewardedRow.getByRole('button', { name: '发放奖励', exact: true }).click();
  await rewardedRow.locator('.reward').waitFor();
  assert.equal(await rewardedRow.getByRole('button', { name: '发放奖励', exact: true }).count(), 0);
  checks.push('admins award a reward petal from the shared reward pool once per suggestion');

  for (const width of [320, 390, 800, 1440]) {
    await manager.setViewportSize({ width, height: 1000 });
    await layout(manager);
    await manager.screenshot({ path: path.join(output, `admin-${width}.png`), fullPage: true });
  }
  checks.push('suggestion text and admin controls fit 320, 390, 800 and 1440 pixel viewports');

  const targetId = second.id;
  const targetRow = manager.locator(`.suggestion[data-id="${targetId}"]`);
  await targetRow.getByRole('button', { name: '删除建议 #' + targetId, exact: true }).click();
  await manager.getByRole('button', { name: '取消', exact: true }).click();
  assert.equal(await targetRow.count(), 1);
  await targetRow.getByRole('button', { name: '删除建议 #' + targetId, exact: true }).click();
  await manager.locator('#delete-dialog').getByRole('button', { name: '删除建议', exact: true }).click();
  await text(manager, '#list-message', '建议已删除');
  assert.equal(await manager.locator(`.suggestion[data-id="${targetId}"]`).count(), 0);
  checks.push('deletion requires confirmation; cancel retains the suggestion');

  db((connection) => {
    connection.prepare('UPDATE guests SET is_admin=0 WHERE token=?').run(admin.token);
  });
  await manager.locator('#refresh').click();
  await manager.locator('#identity').filter({ hasText: admin.username }).waitFor();
  await manager.locator('.moderation').first().waitFor({ state: 'hidden' });
  assert.ok(await manager.locator('#submit').isEnabled());
  assert.ok(await manager.locator('.vote').first().isEnabled());
  checks.push('revoking admin access hides management controls and retains voting and submission');

  assert.deepEqual(errors, []);
  await writeFile(path.join(output, 'result.json'), JSON.stringify({ passed: true, checks }, null, 2) + '\n');
  console.log(JSON.stringify({ passed: true, checks, output }, null, 2));
} finally {
  await browser?.close();
  await host?.close();
  await rm(temporary, { recursive: true, force: true });
}

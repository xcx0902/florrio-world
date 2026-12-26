import assert from 'node:assert/strict';
import test from 'node:test';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from '../tools/client/serve.mjs';

const legacyPickups =
  'CREATE TABLE pickup_operations(id INTEGER PRIMARY KEY,account TEXT,profile_version INTEGER);' +
  'CREATE TABLE pickup_outbox(operation_id INTEGER PRIMARY KEY,delivered INTEGER);';

test('public bug reports, authenticated authorship, admin moderation and durable migration', {
  timeout: 60000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-bugs-http-'));
  const database = path.join(directory, 'accounts.sqlite');
  let host;
  function db(action) {
    const connection = new DatabaseSync(database);
    try {
      connection.exec('PRAGMA busy_timeout=2500');
      return action(connection);
    } finally {
      connection.close();
    }
  }
  const request = (route = '', { method = 'GET', token, body, type = 'application/json' } = {}) =>
    fetch(host.url + 'world/bugs' + route, {
      method,
      headers: {
        'Content-Type': type,
        ...(token ? { Authorization: 'Bearer ' + token } : {}),
      },
      body: body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
    });
  const listing = async (query = '') => {
    const response = await request(query);
    assert.equal(response.status, 200);
    assert.equal(response.headers.get('cache-control'), 'no-store');
    return response.json();
  };
  const register = async (username) => {
    const response = await fetch(host.url + 'world/accounts/register', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username, password: 'test-password' }),
    });
    assert.equal(response.status, 201);
    return response.json();
  };
  try {
    host = await startWorldHost({ database });
    const player = await register('BugReporter');
    const admin = await register('BugAdmin');
    db((connection) => {
      connection.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token);
    });
    await host.close();
    // Reconstruct the previous production schema to exercise the real upgrade.
    db((connection) => connection.exec(
      legacyPickups +
      'ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;' +
      'ALTER TABLE world_settings DROP COLUMN daily_login_stars;' +
      'ALTER TABLE world_settings DROP COLUMN shop_super_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_legendary_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_mythic_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_ultra_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;' +
      'ALTER TABLE social_settings DROP COLUMN super_craft_chat;' +
      'DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;' +
      'DROP TABLE spawn_area_overrides; ALTER TABLE world_settings DROP COLUMN area_per_mob;' +
      'ALTER TABLE profiles DROP COLUMN equipment_slots;' +
      'ALTER TABLE world_progress DROP COLUMN selected_map;' +
      'DROP TABLE super_spawn_cooldowns; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN forge_max_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN forge_min_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN initial_level;' +
      'ALTER TABLE world_settings DROP COLUMN squad_level_limit;' +
      'DROP TABLE npc_accounts; DROP TABLE forged_uniques;' +
      'DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; ' +
      'DROP TABLE bug_reports; DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=19; PRAGMA user_version=18',
    ));
    host = await startWorldHost({ database });
    assert.equal(db((connection) => connection.prepare('PRAGMA user_version').get().user_version), 45);
    assert.deepEqual(await listing(), { bugs: [], nextBefore: null });
    for (const route of [
      'report-bug', 'report-bug/', 'report-bug.html', 'report-bug.js', 'report-bug.css',
    ]) {
      const response = await fetch(host.url + route);
      assert.equal(response.status, 200);
      assert.equal(response.headers.get('referrer-policy'), 'no-referrer');
      if (route === 'report-bug') assert.match(await response.text(), /id="report-form"/);
    }
    for (const token of [undefined, 'f'.repeat(64)]) {
      assert.equal((await request('/me', { token })).status, 401);
      assert.equal((await request('', { method: 'POST', token, body: {} })).status, 401);
    }
    assert.deepEqual(await (await request('/me', { token: player.token })).json(), {
      username: player.username, isAdmin: false,
    });
    assert.deepEqual(await (await request('/me', { token: admin.token })).json(), {
      username: admin.username, isAdmin: true,
    });
    const report = {
      title: '<img src=x onerror=alert(1)> 地图卡住 "quote"',
      description: '复现步骤：\n1. 进入花园\n2. 穿过传送门\\检查',
      username: 'ForgedName', account: admin.token, status: 'resolved', isAdmin: true,
    };
    const created = await request('', { method: 'POST', token: player.token, body: report });
    assert.equal(created.status, 201);
    const { id } = await created.json();
    let bug = (await listing()).bugs[0];
    assert.deepEqual(Object.keys(bug).sort(), [
      'id', 'username', 'title', 'description', 'status', 'createdAt', 'updatedAt', 'version', 'replyCount', 'reward',
    ].sort());
    assert.equal(bug.username, player.username);
    assert.equal(bug.title, report.title);
    assert.equal(bug.description, report.description);
    assert.equal(bug.status, 'open');
    assert.equal(bug.version, '0');
    assert.ok(Number.isFinite(Date.parse(bug.createdAt.replace(' ', 'T'))));
    assert.ok(!JSON.stringify(bug).includes(player.token));
    assert.ok(!JSON.stringify(bug).includes(admin.token));
    const valid = { title: '标题', description: '问题详情' };
    for (const body of [
      '{', {}, [], { ...valid, title: '' }, { ...valid, title: ' \t' },
      { ...valid, description: '\n \t' }, { ...valid, title: 1 },
      { ...valid, title: 'x'.repeat(301) }, { ...valid, title: '中'.repeat(101) },
      { ...valid, description: 'x'.repeat(12001) }, { ...valid, description: 'x\0y' },
      { ...valid, title: 'a\nb' }, { ...valid, description: 'a\u001bb' },
      { ...valid, description: '\ud800' },
    ]) {
      assert.equal((await request('', { method: 'POST', token: player.token, body })).status, 400);
    }
    assert.equal((await request('', {
      method: 'POST', token: player.token, body: valid, type: 'text/plain',
    })).status, 415);
    assert.equal((await request('', {
      method: 'POST', token: player.token, body: 'x'.repeat(32769),
    })).status, 413);
    // An unregistered game guest has the same reporting rights as a registered player.
    const guest = 'e'.repeat(64);
    db((connection) => connection.exec(
      `INSERT INTO guests(token) VALUES('${guest}');
       INSERT INTO profiles(account,name) VALUES('${guest}','GameGuest')`,
    ));
    assert.equal((await request('', { method: 'POST', token: guest, body: valid })).status, 201);
    assert.equal((await listing()).bugs[0].username, 'GameGuest');
    for (const method of ['PATCH', 'DELETE']) {
      for (const [token, expected] of [[undefined, 401], [player.token, 403], [guest, 403]]) {
        assert.equal((await request('/' + id, {
          method, token, body: { version: '0', status: 'resolved' },
        })).status, expected);
      }
    }
    for (const body of [
      {}, { status: 'resolved', version: 0 }, { status: 'invalid', version: '0' },
      { status: 'resolved', version: '-1' }, { status: 'resolved', version: '1e2' },
      { status: 'resolved', version: '9223372036854775808' },
    ]) {
      assert.equal((await request('/' + id, {
        method: 'PATCH', token: admin.token, body,
      })).status, 400);
    }
    const race = await Promise.all(['in-progress', 'resolved'].map((status) =>
      request('/' + id, { method: 'PATCH', token: admin.token, body: { status, version: '0' } }),
    ));
    assert.deepEqual(race.map((response) => response.status).sort(), [200, 409]);
    bug = (await listing()).bugs.find((item) => item.id === id);
    assert.equal(bug.version, '1');
    assert.equal((await request('/' + id, {
      method: 'DELETE', token: admin.token, body: { version: '0' },
    })).status, 409);
    for (const status of ['in-progress', 'resolved', 'closed', 'open']) {
      assert.equal((await request('/' + id, {
        method: 'PATCH', token: admin.token, body: { status, version: bug.version },
      })).status, 200);
      bug = (await listing('?status=' + status)).bugs.find((item) => item.id === id);
      assert.equal(bug.status, status);
    }
    await host.close();
    host = await startWorldHost({ database });
    assert.deepEqual((await listing()).bugs.find((item) => item.id === id), bug);
    // Paginated browsing never repeats or drops reports, including when filtered.
    db((connection) => {
      const insert = connection.prepare(
        "INSERT INTO bug_reports(account,username,title,description,status) VALUES(?,'BugReporter',?,'details','closed')",
      );
      connection.exec('BEGIN');
      for (let i = 0; i < 55; i++) insert.run(player.token, '分页报告 ' + i);
      connection.exec('COMMIT');
    });
    const first = await listing('?status=closed');
    assert.equal(first.bugs.length, 50);
    const second = await listing('?status=closed&before=' + first.nextBefore);
    assert.equal(second.bugs.length, 5);
    assert.equal(second.nextBefore, null);
    assert.equal(new Set([...first.bugs, ...second.bugs].map((item) => item.id)).size, 55);
    for (const query of [
      '?before=0', '?before=-1', '?before=abc', '?before=9223372036854775808',
      '?status=invalid', '?status=open&status=closed', '?other=1',
    ]) assert.equal((await request(query)).status, 400);
    assert.equal((await request('/' + id, {
      method: 'DELETE', token: admin.token, body: { version: bug.version },
    })).status, 200);
    assert.equal((await request('/' + id, {
      method: 'DELETE', token: admin.token, body: { version: bug.version },
    })).status, 404);
    await host.close();
    host = await startWorldHost({ database });
    assert.ok(!(await listing('?status=open')).bugs.some((item) => item.id === id));
    assert.equal((await fetch(host.url + 'world/health')).status, 200);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('all users reply; admin rewards are random, atomic, once-only and durable', {
  timeout: 60000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-bug-rewards-'));
  const database = path.join(directory, 'accounts.sqlite');
  let host;
  function db(action) {
    const connection = new DatabaseSync(database);
    try {
      connection.exec('PRAGMA busy_timeout=2500');
      return action(connection);
    } finally {
      connection.close();
    }
  }
  const request = (route, token, body, method = body === undefined ? 'GET' : 'POST') =>
    fetch(host.url + 'world/' + route, {
      method,
      headers: { 'Content-Type': 'application/json', ...(token ? { Authorization: 'Bearer ' + token } : {}) },
      body: body === undefined ? undefined : JSON.stringify(body),
    });
  const register = async (username) => {
    const response = await request('accounts/register', undefined, { username, password: 'test-password' });
    assert.equal(response.status, 201);
    return response.json();
  };
  const list = async () => (await (await request('bugs')).json()).bugs;
  const scalar = (sql, ...args) => db((connection) => Object.values(connection.prepare(sql).get(...args))[0]);
  try {
    host = await startWorldHost({ database });
    const reporter = await register('RewardUser');
    const other = await register('OtherUser');
    const admin = await register('RewardAdmin');
    db((connection) => connection.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token));
    const report = await request('bugs', reporter.token, { title: 'Preserved report', description: 'Details' });
    const { id } = await report.json();
    await host.close();
    db((connection) => connection.exec(
      legacyPickups +
      'ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;' +
      'ALTER TABLE world_settings DROP COLUMN daily_login_stars;' +
      'ALTER TABLE world_settings DROP COLUMN shop_super_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_legendary_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_mythic_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_ultra_count;' +
      'ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;' +
      'ALTER TABLE social_settings DROP COLUMN super_craft_chat;' +
      'DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;' +
      'DROP TABLE spawn_area_overrides; ALTER TABLE world_settings DROP COLUMN area_per_mob;' +
      'ALTER TABLE profiles DROP COLUMN equipment_slots;' +
      'ALTER TABLE world_progress DROP COLUMN selected_map;' +
      'DROP TABLE super_spawn_cooldowns; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN forge_max_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN forge_min_seconds;' +
      'ALTER TABLE world_settings DROP COLUMN initial_level;' +
      'ALTER TABLE world_settings DROP COLUMN squad_level_limit;' +
      'DROP TABLE npc_accounts; DROP TABLE forged_uniques;' +
      'DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool;' +
      'DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=20; PRAGMA user_version=19',
    ));
    host = await startWorldHost({ database });
    assert.equal(scalar('PRAGMA user_version'), 45);
    assert.equal((await list())[0].id, id);
    assert.equal((await list())[0].replyCount, 0);
    assert.equal((await list())[0].reward, null);
    const replies = `bugs/${id}/replies`;
    for (const token of [undefined, 'invalid']) {
      assert.equal((await request(replies, token, { content: 'Hello' })).status, 401);
    }
    for (const body of [{}, { content: '' }, { content: '\n \t' }, { content: 4 },
      { content: 'x'.repeat(12001) }, { content: 'x\0y' }, { content: '\ud800' }]) {
      assert.equal((await request(replies, reporter.token, body)).status, 400);
    }
    const content = '<img src=x onerror=alert(1)>\n请检查';
    for (const author of [reporter, other, admin]) {
      const response = await request(replies, author.token, {
        content, username: 'Forged', account: admin.token, isAdmin: true,
      });
      assert.equal(response.status, 201);
    }
    // A game guest without a nickname may also reply.
    const guest = 'd'.repeat(64);
    db((connection) => {
      connection.prepare('INSERT INTO guests(token) VALUES(?)').run(guest);
      connection.prepare('INSERT INTO profiles(account) VALUES(?)').run(guest);
    });
    assert.equal((await request(replies, guest, { content: 'Guest reply' })).status, 201);
    const page = await (await request(replies)).json();
    assert.equal(page.total, 4);
    assert.equal(page.replies[0].username, '');
    assert.deepEqual(page.replies.slice(1).map((reply) => reply.username),
      [admin.username, other.username, reporter.username]);
    assert.equal(page.replies[1].content, content);
    assert.ok(!JSON.stringify(page).includes(reporter.token));
    assert.equal((await list())[0].replyCount, 4);
    assert.equal((await list())[0].version, '0');
    assert.equal((await request('bugs/99999/replies')).status, 404);
    assert.equal((await request('bugs/99999/replies', other.token, { content: 'Missing' })).status, 404);
    assert.equal((await request(replies + '?before=0')).status, 400);
    assert.equal((await request(replies + '?before=1&before=2')).status, 400);
    db((connection) => {
      const insert = connection.prepare(
        'INSERT INTO bug_replies(bug_id,account,username,content) VALUES(?,?,?,?)',
      );
      for (let i = 0; i < 51; i++) insert.run(id, reporter.token, reporter.username, 'Reply ' + i);
    });
    const first = await (await request(replies)).json();
    const second = await (await request(replies + '?before=' + first.nextBefore)).json();
    assert.equal(first.replies.length, 50);
    assert.equal(second.replies.length, 5);
    assert.equal(second.total, 55);
    assert.equal(new Set([...first.replies, ...second.replies].map((reply) => reply.id)).size, 55);
    const rewardRoute = `bugs/${id}/reward`;
    for (const [token, status] of [[undefined, 401], [reporter.token, 403], [guest, 403]]) {
      assert.equal((await request(rewardRoute, token, {})).status, status);
    }
    const empty = await request(rewardRoute, admin.token, {});
    assert.equal(empty.status, 400);
    assert.equal((await empty.json()).error, 'empty-reward-pool');
    const getSettings = async () => (await (await request('admin/settings', admin.token)).json());
    const savePool = async (pool) => request('admin/settings', admin.token,
      { ...await getSettings(), bugRewardPool: pool }, 'PUT');
    const pool = [{ type: 1, rarity: 0, count: 1 }, { type: 5, rarity: 0, count: 1 }];
    assert.deepEqual((await getSettings()).bugRewardPool, []);
    assert.equal((await request('admin/settings', reporter.token, {
      ...await getSettings(), bugRewardPool: pool,
    }, 'PUT')).status, 403);
    for (const invalid of [
      [...pool, pool[0]], [{ type: 9999, rarity: 0, count: 1 }],
      [{ type: 1, rarity: 10, count: 1 }], [{ type: 1, rarity: 0, count: 2 }],
      [{ type: 1, rarity: 0, count: 0 }], null,
    ]) {
      const before = await getSettings();
      assert.equal((await savePool(invalid)).status, 400);
      assert.deepEqual(await getSettings(), before);
    }
    assert.equal((await savePool(pool)).status, 200);
    assert.deepEqual((await getSettings()).bugRewardPool, pool);
    const stale = await getSettings();
    assert.equal((await savePool(pool)).status, 200);
    assert.equal((await request('admin/settings', admin.token, { ...stale, bugRewardPool: [] }, 'PUT')).status, 409);
    const { bugRewardPool, ...legacy } = await getSettings();
    assert.equal((await request('admin/settings', admin.token, legacy, 'PUT')).status, 200);
    assert.deepEqual((await getSettings()).bugRewardPool, pool);
    const beforeInventory = scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token);
    const beforeVersion = scalar('SELECT version FROM profiles WHERE account=?', reporter.token);
    // Force a receipt failure after the balance write; neither write may survive.
    db((connection) => connection.exec(
      "CREATE TRIGGER reject_reward BEFORE INSERT ON bug_rewards BEGIN SELECT RAISE(ABORT,'test'); END",
    ));
    assert.equal((await request(rewardRoute, admin.token, {})).status, 503);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token), beforeInventory);
    assert.equal(scalar('SELECT version FROM profiles WHERE account=?', reporter.token), beforeVersion);
    assert.equal(scalar('SELECT count(*) FROM bug_rewards'), 0);
    db((connection) => connection.exec('DROP TRIGGER reject_reward'));
    const race = await Promise.all(Array.from({ length: 8 }, () =>
      request(rewardRoute, admin.token, { type: 99, rarity: 9, account: other.token })));
    assert.deepEqual(race.map((response) => response.status).sort(), [200, 409, 409, 409, 409, 409, 409, 409]);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token), beforeInventory + 1);
    assert.equal(scalar('SELECT version FROM profiles WHERE account=?', reporter.token), beforeVersion + 1);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', other.token), 6);
    const rewarded = (await list())[0];
    assert.ok(pool.some((item) => item.type === rewarded.reward.type && item.rarity === rewarded.reward.rarity));
    assert.equal(rewarded.reward.count, 1);
    assert.ok(rewarded.reward.name.length);
    assert.ok(Number.isFinite(Date.parse(rewarded.reward.grantedAt.replace(' ', 'T'))));
    assert.ok(!JSON.stringify(rewarded).includes(reporter.token));
    const overflowReport = await (await request('bugs', reporter.token,
      { title: 'Overflow', description: 'Details' })).json();
    assert.equal((await savePool([pool[0]])).status, 200);
    db((connection) => connection.prepare(
      'UPDATE inventory SET count=4294967295 WHERE account=? AND type=1 AND rarity=0',
    ).run(reporter.token));
    const overflow = await request(`bugs/${overflowReport.id}/reward`, admin.token, {});
    assert.equal(overflow.status, 400);
    assert.equal((await overflow.json()).error, 'integer-overflow');
    assert.equal(scalar('SELECT count(*) FROM bug_rewards'), 1);
    await host.close();
    host = await startWorldHost({ database });
    assert.deepEqual((await list()).find((bug) => bug.id === id), rewarded);
    assert.deepEqual((await getSettings()).bugRewardPool, [pool[0]]);
    assert.equal((await request(rewardRoute, admin.token, {})).status, 409);
    assert.equal((await (await request(replies)).json()).total, 55);
    assert.equal((await request(`bugs/${id}`, admin.token, { version: '0' }, 'DELETE')).status, 200);
    assert.equal((await request(replies)).status, 404);
    assert.equal(scalar('SELECT count(*) FROM bug_replies WHERE bug_id=?', id), 0);
    assert.equal(scalar('SELECT count(*) FROM bug_rewards WHERE bug_id=?', id), 1);
    assert.equal((await request(rewardRoute, admin.token, {})).status, 404);
    db((connection) => connection.prepare('UPDATE guests SET is_admin=0 WHERE token=?').run(admin.token));
    assert.equal((await request(`bugs/${overflowReport.id}/reward`, admin.token, {})).status, 403);
    assert.equal((await request(`bugs/${overflowReport.id}/replies`, admin.token,
      { content: 'Still allowed to reply' })).status, 201);
    assert.equal(scalar('SELECT count(*) FROM pragma_foreign_key_check'), 0);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

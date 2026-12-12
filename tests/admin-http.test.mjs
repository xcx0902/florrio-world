import assert from 'node:assert/strict';
import test from 'node:test';
import path from 'node:path';
import { createHash } from 'node:crypto';
import { execFileSync } from 'node:child_process';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { setTimeout as delay } from 'node:timers/promises';
import { startWorldHost } from '../tools/client/serve.mjs';

function sql(database, query, values = []) {
  return JSON.parse(
    execFileSync(
      'python3',
      [
        '-c',
        'import sqlite3,json,sys\n' +
          'with sqlite3.connect(sys.argv[1]) as db:\n' +
          ' result=db.execute(sys.argv[2],json.loads(sys.argv[3]))\n' +
          ' print(json.dumps(result.fetchall()))\n',
        database,
        query,
        JSON.stringify(values),
      ],
      { encoding: 'utf8' },
    ),
  );
}

test(
  'admin HTTP authorization, profile edits, starter grants, guest policy and drop multiplier',
  { timeout: 60000 },
  async () => {
    const directory = await mkdtemp(path.join(tmpdir(), 'world-admin-http-'));
    const database = path.join(directory, 'accounts.sqlite');
    let host;
    let admin;
    const request = (route, { method = 'GET', body, token = admin?.token, headers = {} } = {}) =>
      fetch(host.url + 'world/admin/' + route, {
        method,
        headers: {
          'Content-Type': 'application/json',
          ...(token ? { Authorization: 'Bearer ' + token } : {}),
          ...headers,
        },
        body:
          body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
      });
    const register = async (username) => {
      const response = await fetch(host.url + 'world/accounts/register', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ username, password: 'test-password' }),
      });
      assert.equal(response.status, 201);
      return response.json();
    };
    const profile = async (id) => {
      const response = await request('users/' + id);
      assert.equal(response.status, 200);
      return response.json();
    };
    try {
      host = await startWorldHost({ database });
      const policy = async () => {
        const response = await fetch(host.url + 'world/accounts/policy');
        assert.equal(response.status, 200);
        assert.equal(response.headers.get('cache-control'), 'no-store');
        return response.json();
      };
      assert.deepEqual(await policy(), { allowGuests: true });
      for (const route of ['admin', 'admin/', 'admin.html', 'admin.js', 'admin.css']) {
        const response = await fetch(host.url + route);
        assert.equal(response.status, 200);
        assert.equal(response.headers.get('cache-control'), 'no-store');
        assert.equal(response.headers.get('referrer-policy'), 'no-referrer');
      }
      admin = await register('AdminUser');
      const player = await register('PlayerUser');
      const id = createHash('sha256')
        .update('passkey-user/1:' + player.token)
        .digest('hex');
      for (const route of [
        'users',
        'catalog',
        'starter-grant',
        'settings',
        'performance',
        'performance?fresh=1',
        'users/' + id,
      ]) {
        assert.equal((await request(route, { token: '' })).status, 401);
        assert.equal((await request(route, { token: 'a'.repeat(64) })).status, 401);
        assert.equal((await request(route)).status, 403);
      }
      assert.equal((await request('starter-grant', { method: 'PUT', body: {} })).status, 403);
      assert.equal(
        (await request('settings', { method: 'PUT', body: { version: '0', allowGuests: false } }))
          .status,
        403,
      );
      const notice = { message: '全局通知\nAdmin announcement', color: '#12AbEf' };
      for (const [token, status] of [
        ['', 401],
        ['a'.repeat(64), 401],
        [admin.token, 403],
      ]) {
        assert.equal(
          (await request('notices', { method: 'POST', body: notice, token })).status,
          status,
        );
      }
      sql(database, 'UPDATE guests SET is_admin=1 WHERE token=?', [admin.token]);
      for (const body of [notice, { ...notice, message: 'a'.repeat(512), color: '#000000' }]) {
        const response = await request('notices', { method: 'POST', body });
        assert.equal(response.status, 200);
        assert.deepEqual(await response.json(), { recipients: 0 });
        assert.equal(response.headers.get('cache-control'), 'no-store');
      }
      for (const body of [
        '{',
        {},
        { message: 'missing color' },
        { color: '#ffffff' },
        { ...notice, message: '' },
        { ...notice, message: ' \n ' },
        { ...notice, message: 'a'.repeat(513) },
        { ...notice, message: '中'.repeat(171) },
        { ...notice, message: 'before\0after' },
        { ...notice, message: 'before\u001bafter' },
        { ...notice, message: '\ud800' },
        { ...notice, message: 42 },
        { ...notice, color: '#12345g' },
        { ...notice, color: '#fff' },
        { ...notice, color: '123456' },
        { ...notice, color: '#1234567' },
        { ...notice, color: [18, 171, 239] },
      ]) {
        assert.equal((await request('notices', { method: 'POST', body })).status, 400);
      }
      assert.equal(
        (
          await request('notices', {
            method: 'POST',
            headers: { 'Content-Type': 'text/plain' },
            body: notice,
          })
        ).status,
        415,
      );
      assert.equal((await request('settings', { method: 'POST', body: {} })).status, 405);
      const initialSettings = await (await request('settings')).json();
      assert.deepEqual(initialSettings, {
        version: '0',
        allowGuests: true,
        baseDropMultiplier: 1,
        bugRewardPool: [],
      });
      assert.equal(
        (
          await request('settings', {
            method: 'PUT',
            body: { version: initialSettings.version, allowGuests: false, baseDropMultiplier: 5 },
          })
        ).status,
        200,
      );
      const settings = await (await request('settings')).json();
      assert.deepEqual(settings, { version: '1', allowGuests: false, baseDropMultiplier: 5, bugRewardPool: [] });
      assert.deepEqual(await policy(), { allowGuests: false });
      assert.equal(
        (await request('settings', { method: 'PUT', body: initialSettings })).status,
        409,
      );
      for (const body of [
        '{',
        {},
        { version: settings.version },
        { version: settings.version, allowGuests: 'false' },
        { version: settings.version, allowGuests: 0 },
        { version: settings.version, allowGuests: null },
        { version: 1, allowGuests: true },
        { version: '-1', allowGuests: true },
        { version: '9223372036854775807', allowGuests: true },
        ...[undefined, null, false, '2', 0, -1, 1.5, 4294967296, 1e100, [], {}].map(
          (baseDropMultiplier) => ({ ...settings, allowGuests: true, baseDropMultiplier }),
        ),
      ]) {
        assert.equal((await request('settings', { method: 'PUT', body })).status, 400);
      }
      assert.equal(
        (
          await request('settings', {
            method: 'PUT',
            headers: { 'Content-Type': 'text/plain' },
            body: settings,
          })
        ).status,
        415,
      );
      assert.deepEqual(await (await request('settings')).json(), settings);
      sql(database, 'INSERT INTO guilds(id,name,tag,leader) VALUES(?,?,?,?)', [
        'test-guild',
        'Flowers',
        'FL',
        player.token,
      ]);
      sql(database, 'INSERT INTO guild_members(account,guild_id) VALUES(?,?)', [
        player.token,
        'test-guild',
      ]);
      const listResponse = await request('users');
      assert.equal(listResponse.status, 200);
      const listing = await listResponse.text();
      assert.ok(
        !listing.includes(player.token) && !listing.includes(admin.token),
        'Never expose login tokens',
      );
      const users = JSON.parse(listing).users;
      assert.equal(users.length, 2);
      assert.equal(users.find((user) => user.isAdmin).name, 'AdminUser');
      assert.equal(users.find((user) => user.id === id).online, false);
      assert.equal(users.find((user) => user.id === id).guild.name, 'Flowers');
      const catalog = await (await request('catalog')).json();
      assert.equal(catalog.maxLevel, 200);
      assert.ok(catalog.petals.some((petal) => petal.type === 5 && petal.rarities.includes(0)));
      let user = await profile(id);
      assert.equal(user.level, 1);
      const originalVersion = user.version;
      const update = {
        version: user.version,
        inventory: [{ type: 1, rarity: 0, count: 2 }],
        level: 20,
      };
      assert.equal((await request('users/' + id, { method: 'PATCH', body: update })).status, 200);
      user = await profile(id);
      assert.equal(user.level, 20);
      assert.equal(user.inventory.find((item) => item.type === 1).count, 2);
      assert.equal(
        sql(database, 'SELECT count(*) FROM equipment WHERE account=?', [player.token])[0][0],
        2,
      );
      assert.equal((await request('users/' + id, { method: 'PATCH', body: update })).status, 409);
      assert.notEqual(user.version, originalVersion);
      for (const body of [
        '{',
        { version: user.version, level: 201 },
        { version: user.version, level: 0 },
        { version: user.version, level: 2.5 },
        { version: user.version, inventory: [{ type: 1, rarity: 0, count: -1 }] },
        { version: user.version, inventory: [{ type: 1, rarity: 0, count: 4294967296 }] },
        { version: user.version, inventory: [{ type: 119, rarity: 0, count: 1 }] },
        { version: user.version, inventory: [{ type: 1, rarity: 10, count: 1 }] },
        {
          version: user.version,
          inventory: [
            { type: 1, rarity: 0, count: 1 },
            { type: 1, rarity: 0, count: 3 },
          ],
        },
      ]) {
        assert.equal((await request('users/' + id, { method: 'PATCH', body })).status, 400);
      }
      assert.deepEqual(await profile(id), user, 'Invalid edits must be atomic');
      // Inventory-only edits preserve XP between level thresholds.
      sql(database, 'UPDATE profiles SET experience=experience+1 WHERE account=?', [player.token]);
      user = await profile(id);
      assert.equal(
        (
          await request('users/' + id, {
            method: 'PATCH',
            body: {
              version: user.version,
              inventory: [{ type: 5, rarity: 0, count: 0 }],
            },
          })
        ).status,
        200,
      );
      assert.equal((await profile(id)).experience, user.experience);
      sql(database, 'INSERT INTO talents(account,id) VALUES(?,7)', [player.token]);
      user = await profile(id);
      assert.equal(
        (
          await request('users/' + id, {
            method: 'PATCH',
            body: { version: user.version, level: 1 },
          })
        ).status,
        200,
      );
      assert.equal(
        sql(database, 'SELECT count(*) FROM talents WHERE account=?', [player.token])[0][0],
        0,
      );
      assert.equal((await profile(id)).level, 1);
      let grant = await (await request('starter-grant')).json();
      assert.deepEqual(grant.inventory, [
        { type: 1, rarity: 0, count: 5 },
        { type: 5, rarity: 0, count: 1 },
      ]);
      const updatedGrant = [{ type: 5, rarity: 0, count: 3 }];
      assert.equal(
        (
          await request('starter-grant', {
            method: 'PUT',
            body: { version: grant.version, inventory: updatedGrant },
          })
        ).status,
        200,
      );
      assert.equal((await request('starter-grant', { method: 'PUT', body: grant })).status, 409);
      assert.deepEqual(
        sql(database, 'SELECT type,rarity,count FROM inventory WHERE account=? AND count>0', [
          player.token,
        ]),
        [[1, 0, 2]],
      );
      const fresh = await register('FreshPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type,rarity,count FROM inventory WHERE account=?', [fresh.token]),
        [[5, 0, 3]],
      );
      assert.equal(
        sql(database, 'SELECT count(*) FROM equipment WHERE account=? AND type=5', [
          fresh.token,
        ])[0][0],
        3,
      );
      await host.close();
      host = await startWorldHost({ database });
      assert.deepEqual(await (await request('settings')).json(), settings);
      assert.deepEqual(await policy(), { allowGuests: false });
      grant = await (await request('starter-grant')).json();
      assert.deepEqual(grant.inventory, updatedGrant);
      assert.equal((await profile(id)).level, 1);
      assert.equal(
        (
          await request('starter-grant', {
            method: 'PUT',
            body: { version: grant.version, inventory: [] },
          })
        ).status,
        200,
      );
      const empty = await register('EmptyPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type FROM inventory WHERE account=?', [empty.token]),
        [],
      );
      assert.deepEqual(
        sql(database, 'SELECT type FROM equipment WHERE account=?', [empty.token]),
        [],
      );
      const afterRestart = await register('RestartPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type FROM inventory WHERE account=?', [afterRestart.token]),
        [],
      );
      sql(database, 'UPDATE guests SET is_admin=0 WHERE token=?', [admin.token]);
      assert.equal((await request('users')).status, 403);
      assert.equal((await request('notices', { method: 'POST', body: notice })).status, 403);
      assert.equal((await request('settings', { method: 'PUT', body: settings })).status, 403);
      assert.deepEqual(await policy(), { allowGuests: false });
      assert.equal(
        (await request('users/' + id, { method: 'PATCH', body: { version: '0', level: 2 } }))
          .status,
        403,
      );
      assert.equal(sql(database, 'PRAGMA foreign_key_check').length, 0);
    } finally {
      await host?.close();
      await rm(directory, { recursive: true, force: true });
    }
  },
);

test('admin performance measures actual tick/publish cadences and reuses host CPU samples', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-admin-performance-'));
  const database = path.join(directory, 'accounts.sqlite');
  let host;
  try {
    host = await startWorldHost({
      database,
      nativeBinary: path.resolve('build/world/native/world_host_dev'),
      worldThreads: 3,
      tickMs: 20,
      publishMs: 50,
    });
    const registered = await fetch(host.url + 'world/accounts/register', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: 'PerfAdmin', password: 'test-password' }),
    });
    assert.equal(registered.status, 201);
    const { token } = await registered.json();
    sql(database, 'UPDATE guests SET is_admin=1 WHERE token=?', [token]);
    const headers = { Authorization: 'Bearer ' + token };
    const performance = async () => {
      const response = await fetch(host.url + 'world/admin/performance?fresh=1', { headers });
      assert.equal(response.status, 200);
      assert.equal(response.headers.get('cache-control'), 'no-store');
      return response.json();
    };
    const clock = async (query) => {
      const response = await fetch(host.url + 'world/test/clock?' + query, { method: 'POST' });
      assert.equal(response.status, 200);
      return response.json();
    };
    await clock('mode=manual');
    const before = await performance();
    await clock('mode=step&steps=10');
    let result = await performance();
    assert.equal(result.tick.samples - before.tick.samples, 10);
    assert.equal(result.cycle.samples - before.cycle.samples, 10);
    assert.equal(result.publish.samples - before.publish.samples, 4);
    assert.equal(result.tickInterval.samples, before.tickInterval.samples);
    assert.equal(result.scheduleDelay.samples, before.scheduleDelay.samples);
    assert.equal(result.tickInterval.budgetMs, 20);
    assert.equal(result.scheduleDelay.budgetMs, 20);
    assert.ok(result.cycle.maxMs >= result.tick.maxMs);
    assert.equal(result.windowMs, 60000);
    assert.equal(result.sampleLimit, 65536);
    assert.equal(result.worldThreads, 3);
    assert.equal(result.worldWorkerThreads, 0);
    for (const [name, budget] of [
      ['tick', 20],
      ['publish', 50],
      ['cycle', 20],
    ]) {
      const summary = result[name];
      assert.equal(summary.budgetMs, budget);
      assert.ok(summary.samples > 0 && summary.samples <= result.sampleLimit);
      for (const key of ['meanMs', 'maxMs', 'p50Ms', 'p95Ms', 'p99Ms']) {
        assert.ok(Number.isFinite(summary[key]) && summary[key] >= 0, `${name}.${key}`);
      }
      assert.ok(summary.p50Ms <= summary.p95Ms && summary.p95Ms <= summary.p99Ms);
      assert.ok(summary.p99Ms <= summary.maxMs && summary.meanMs <= summary.maxMs);
      assert.ok(summary.overBudgetSamples >= 0 && summary.overBudgetSamples <= summary.samples);
      assert.ok(
        Math.abs(summary.overBudgetPercent - (100 * summary.overBudgetSamples) / summary.samples) <
          1e-9,
      );
    }
    const deadline = Date.now() + 5000;
    while (result.cpu.usagePercent === null && Date.now() < deadline) {
      await delay(100);
      result = await performance();
    }
    const health = await (await fetch(host.url + 'world/health')).json();
    assert.equal(result.cpu.model, health.cpu.model);
    assert.equal(result.cpu.logicalCores, health.cpu.logicalCores);
    assert.equal(result.cpu.physicalCores, health.cpu.physicalCores);
    assert.deepEqual(
      result.cpu.cores.map((core) => core.id),
      health.cpu.cores.map((core) => core.id),
    );
    assert.ok(Number.isFinite(result.cpu.usagePercent));
    for (const core of result.cpu.cores) {
      assert.ok(core.usagePercent >= 0 && core.usagePercent <= 100);
    }
    assert.ok(result.cpu.sampleWindowMs > 0 && result.cpu.sampleAgeMs >= 0);
    await clock('mode=realtime');
    const dispatchDeadline = Date.now() + 5000;
    while (
      result.tickInterval.samples <= before.tickInterval.samples &&
      Date.now() < dispatchDeadline
    ) {
      await delay(50);
      result = await performance();
    }
    assert.ok(result.tickInterval.samples > before.tickInterval.samples);
    assert.ok(result.tickInterval.meanMs > 0 && result.tickInterval.p99Ms > 0);
    assert.ok(result.scheduleDelay.samples > before.scheduleDelay.samples);
    for (const method of ['POST', 'PUT', 'PATCH']) {
      assert.equal(
        (await fetch(host.url + 'world/admin/performance', { method, headers })).status,
        405,
      );
    }
    sql(database, 'UPDATE guests SET is_admin=0 WHERE token=?', [token]);
    assert.equal((await fetch(host.url + 'world/admin/performance', { headers })).status, 403);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

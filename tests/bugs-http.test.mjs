import assert from 'node:assert/strict';
import test from 'node:test';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from '../tools/client/serve.mjs';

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
      'DROP TABLE bug_reports; DELETE FROM schema_migrations WHERE version=19; PRAGMA user_version=18',
    ));
    host = await startWorldHost({ database });
    assert.equal(db((connection) => connection.prepare('PRAGMA user_version').get().user_version), 19);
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
      'id', 'username', 'title', 'description', 'status', 'createdAt', 'updatedAt', 'version',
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

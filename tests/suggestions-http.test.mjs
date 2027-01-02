import assert from 'node:assert/strict';
import test from 'node:test';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from '../tools/client/serve.mjs';
import { accountFixture } from './account-fixture.mjs';

test('public suggestion board, votes, admin moderation and durable migration', {
  timeout: 60000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-suggestions-http-'));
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
    fetch(host.url + 'world/suggestions' + route, {
      method,
      headers: {
        'Content-Type': type,
        ...(token ? { Authorization: 'Bearer ' + token } : {}),
      },
      body: body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
    });
  const listing = async (query = '', token) => {
    const response = await request(query, { token });
    assert.equal(response.status, 200);
    assert.equal(response.headers.get('cache-control'), 'no-store');
    return response.json();
  };
  const collect = async (query = '', token) => {
    const entries = [];
    let page = await listing(query, token);
    entries.push(...page.suggestions);
    while (page.nextBefore) {
      page = await listing((query ? query + '&' : '?') + 'before=' + page.nextBefore, token);
      entries.push(...page.suggestions);
    }
    return entries;
  };
  const findById = async (id) => (await collect()).find((entry) => entry.id === id);
  const register = (username) => accountFixture(database, username);
  const scalar = (sql, ...args) => db((connection) => {
    const row = connection.prepare(sql).get(...args);
    return row ? Object.values(row)[0] : undefined;
  });
  try {
    host = await startWorldHost({ database });
    const latestSchema = db((connection) => connection.prepare('PRAGMA user_version').get().user_version);
    assert.ok(latestSchema >= 59, 'suggestion vote weight schema must be present');
    assert.equal(scalar('SELECT count(*) FROM pragma_table_info(?) WHERE name=?', 'suggestion_votes', 'weight'), 1);
    const player = await register('SuggestPlayer');
    const other = await register('SuggestOther');
    const admin = await register('SuggestAdmin');
    db((connection) => {
      connection.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token);
    });
    await host.close();
    // Downgrade to the schema before the suggestion tables and re-run the real upgrade.
    db((connection) => connection.exec(
      'DROP TABLE suggestion_votes; DROP TABLE suggestion_rewards; DROP TABLE suggestions;' +
      'DELETE FROM schema_migrations WHERE version>=59; PRAGMA user_version=58',
    ));
    host = await startWorldHost({ database });
    assert.equal(db((connection) => connection.prepare('PRAGMA user_version').get().user_version), latestSchema);
    assert.deepEqual(await listing(), { suggestions: [], nextBefore: null });
    for (const route of [
      'suggestions', 'suggestions/', 'suggestions.html', 'suggestions.js', 'suggestions.css',
    ]) {
      const response = await fetch(host.url + route);
      assert.equal(response.status, 200);
      assert.equal(response.headers.get('referrer-policy'), 'no-referrer');
      if (route === 'suggestions') assert.match(await response.text(), /id="suggestion-form"/);
    }
    for (const token of [undefined, 'f'.repeat(64)]) {
      assert.equal((await request('/me', { token })).status, 401);
      assert.equal((await request('', { method: 'POST', token, body: {} })).status, 401);
      assert.equal((await request('?mine=1', { token })).status, 401);
    }
    assert.deepEqual(await (await request('/me', { token: player.token })).json(), {
      username: player.username, isAdmin: false,
    });
    assert.deepEqual(await (await request('/me', { token: admin.token })).json(), {
      username: admin.username, isAdmin: true,
    });
    const suggestion = {
      title: '<img src=x onerror=alert(1)> 每日任务 "quote"',
      category: 'gameplay',
      description: '建议描述：\n1. 每日任务\n2. 奖励',
      username: 'ForgedName', account: admin.token, status: 'shipped', votes: 99, isAdmin: true,
    };
    const created = await request('', { method: 'POST', token: player.token, body: suggestion });
    assert.equal(created.status, 201);
    const { id } = await created.json();
    let item = (await listing()).suggestions[0];
    assert.deepEqual(Object.keys(item).sort(), [
      'id', 'username', 'title', 'description', 'category', 'status', 'adminNote',
      'mergedInto', 'votes', 'voted', 'version', 'createdAt', 'updatedAt', 'reward',
    ].sort());
    assert.equal(item.username, player.username);
    assert.equal(item.title, suggestion.title);
    assert.equal(item.description, suggestion.description);
    assert.equal(item.category, 'gameplay');
    assert.equal(item.status, 'pending');
    assert.equal(item.adminNote, '');
    assert.equal(item.mergedInto, null);
    assert.equal(item.votes, 0);
    assert.equal(item.voted, false);
    assert.equal(item.version, '0');
    assert.equal(item.reward, null);
    assert.ok(Number.isFinite(Date.parse(item.createdAt.replace(' ', 'T'))));
    assert.ok(!JSON.stringify(item).includes(player.token));
    assert.ok(!JSON.stringify(item).includes(admin.token));
    const valid = { title: '标题', category: 'other', description: '建议详情' };
    for (const body of [
      '{', {}, [], { ...valid, title: '' }, { ...valid, title: ' \t' },
      { ...valid, description: '\n \t' }, { ...valid, title: 1 },
      { ...valid, category: 'bogus' }, { ...valid, category: '' },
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
    // An unregistered game guest has the same submission rights as a registered player.
    const guest = 'd'.repeat(64);
    db((connection) => {
      connection.prepare('INSERT INTO guests(token) VALUES(?)').run(guest);
      connection.prepare('INSERT INTO profiles(account) VALUES(?)').run(guest);
    });
    assert.equal((await request('', { method: 'POST', token: guest, body: valid })).status, 201);
    assert.equal((await listing()).suggestions[0].username, '');
    // Voting.
    for (const token of [undefined, 'invalid']) {
      assert.equal((await request(`/${id}/vote`, { method: 'POST', token })).status, 401);
      assert.equal((await request(`/${id}/vote`, { method: 'DELETE', token })).status, 401);
    }
    assert.equal((await request('/99999/vote', { method: 'POST', token: player.token })).status, 404);
    assert.equal((await request('/99999/vote', { method: 'DELETE', token: player.token })).status, 404);
    let voted = await request(`/${id}/vote`, { method: 'POST', token: player.token });
    assert.equal(voted.status, 200);
    assert.deepEqual(await voted.json(), { voted: true, votes: 1 });
    voted = await request(`/${id}/vote`, { method: 'POST', token: player.token });
    assert.deepEqual(await voted.json(), { voted: true, votes: 1 });
    voted = await request(`/${id}/vote`, { method: 'POST', token: other.token });
    assert.deepEqual(await voted.json(), { voted: true, votes: 2 });
    item = (await listing('', player.token)).suggestions.find((entry) => entry.id === id);
    assert.equal(item.votes, 2);
    assert.equal(item.voted, true);
    item = (await listing('', admin.token)).suggestions.find((entry) => entry.id === id);
    assert.equal(item.voted, false);
    voted = await request(`/${id}/vote`, { method: 'DELETE', token: player.token });
    assert.deepEqual(await voted.json(), { voted: false, votes: 1 });
    voted = await request(`/${id}/vote`, { method: 'DELETE', token: player.token });
    assert.deepEqual(await voted.json(), { voted: false, votes: 1 });
    // Only website accounts may vote: an unregistered game guest is rejected.
    for (const method of ['POST', 'DELETE']) {
      const rejected = await request(`/${id}/vote`, { method, token: guest });
      assert.equal(rejected.status, 403);
      assert.equal((await rejected.json()).error, 'account-required');
    }
    assert.equal(
      scalar('SELECT count(*) FROM suggestion_votes WHERE suggestion_id=? AND account=?', id, guest),
      0,
    );
    // Vote weight is the linked game account's level - 115 (minimum 1) and is snapshotted
    // when the vote is cast; changing level later does not rewrite an existing vote.
    const heavy = await register('SuggestHeavy');
    const setExperience = (experience) => db((connection) => connection.prepare(
      'UPDATE profiles SET experience=? WHERE account=?',
    ).run(experience, heavy.token));
    setExperience(7387795805n); // level 117 -> weight 2
    voted = await request(`/${id}/vote`, { method: 'POST', token: heavy.token });
    assert.deepEqual(await voted.json(), { voted: true, votes: 3 });
    assert.equal(
      scalar('SELECT weight FROM suggestion_votes WHERE suggestion_id=? AND account=?', id, heavy.token),
      2,
    );
    setExperience(29437795805n); // level 130 -> would be weight 15, but snapshot stays 2
    voted = await request(`/${id}/vote`, { method: 'POST', token: heavy.token });
    assert.deepEqual(await voted.json(), { voted: true, votes: 3 });
    voted = await request(`/${id}/vote`, { method: 'DELETE', token: heavy.token });
    assert.deepEqual(await voted.json(), { voted: false, votes: 1 });
    voted = await request(`/${id}/vote`, { method: 'POST', token: heavy.token });
    assert.deepEqual(await voted.json(), { voted: true, votes: 16 });
    voted = await request(`/${id}/vote`, { method: 'DELETE', token: heavy.token });
    assert.deepEqual(await voted.json(), { voted: false, votes: 1 });
    // Filters, sorting and query validation.
    const second = await (await request('', { method: 'POST', token: other.token, body: {
      title: '第二条', category: 'economy', description: '经济建议',
    } })).json();
    await request(`/${second.id}/vote`, { method: 'POST', token: player.token });
    await request(`/${second.id}/vote`, { method: 'POST', token: admin.token });
    const hot = await listing('?sort=hot');
    assert.equal(hot.nextBefore, null);
    assert.equal(hot.suggestions[0].id, second.id);
    assert.equal((await listing('?sort=new')).suggestions[0].id, second.id);
    assert.equal((await listing('?category=economy')).suggestions.length, 1);
    assert.equal((await listing('?category=economy')).suggestions[0].id, second.id);
    assert.equal((await listing('?status=pending')).suggestions.length, 3);
    assert.equal((await listing('?status=shipped')).suggestions.length, 0);
    const mine = await listing('?mine=1', player.token);
    assert.deepEqual(mine.suggestions.map((entry) => entry.id), [id]);
    for (const query of [
      '?before=0', '?before=1&before=2', '?bogus=1', '?sort=bad', '?status=bad',
      '?category=bad', '?mine=0', '?mine=2', '?mine=1&mine=1',
    ]) {
      assert.equal((await request(query, { token: player.token })).status, 400, query);
    }
    // Pagination in newest order.
    db((connection) => {
      const insert = connection.prepare(
        'INSERT INTO suggestions(account,username,title,description,category) VALUES(?,?,?,?,?)',
      );
      for (let i = 0; i < 52; i++) {
        insert.run(player.token, player.username, 'Extra ' + i, 'Details ' + i, 'other');
      }
    });
    const firstPage = await listing();
    assert.equal(firstPage.suggestions.length, 50);
    assert.equal(typeof firstPage.nextBefore, 'string');
    const secondPage = await listing('?before=' + firstPage.nextBefore);
    assert.equal(secondPage.suggestions.length, 5);
    assert.equal(secondPage.nextBefore, null);
    assert.equal(new Set([...firstPage.suggestions, ...secondPage.suggestions]
      .map((entry) => entry.id)).size, 55);
    // Admin moderation.
    for (const token of [undefined, 'invalid']) {
      assert.equal((await request('/' + id, { method: 'PATCH', token,
        body: { version: '0', status: 'accepted' } })).status, 401);
    }
    assert.equal((await request('/' + id, { method: 'PATCH', token: player.token,
      body: { version: '0', status: 'accepted' } })).status, 403);
    assert.equal((await request('/' + id, { method: 'DELETE', token: player.token,
      body: { version: '0' } })).status, 403);
    assert.equal((await request('/99999', { method: 'PATCH', token: admin.token,
      body: { version: '0', status: 'accepted' } })).status, 404);
    for (const body of [
      { version: '0' }, { version: '0', status: 'bogus' }, { version: '0', adminNote: 'x'.repeat(2001) },
      { version: '0', adminNote: 'a\u001bb' }, { version: '0', status: 'merged' },
      { version: '0', status: 'merged', mergedInto: id },
      { version: '0', status: 'merged', mergedInto: '99999' },
      { version: '0', status: 'merged', mergedInto: '0' },
      { version: '0', status: 'merged', mergedInto: 'abc' },
      { version: '0', status: 'accepted', mergedInto: second.id },
      { version: '0', status: 'accepted', mergedInto: null },
      { version: '0', status: 5 },
    ]) {
      assert.equal((await request('/' + id, { method: 'PATCH', token: admin.token, body })).status,
        400, JSON.stringify(body));
    }
    let patched = await request('/' + id, { method: 'PATCH', token: admin.token, body: {
      version: '0', status: 'accepted', adminNote: '已采纳，谢谢建议', username: 'Forged',
    } });
    assert.equal(patched.status, 200);
    item = await findById(id);
    assert.equal(item.status, 'accepted');
    assert.equal(item.adminNote, '已采纳，谢谢建议');
    assert.equal(item.mergedInto, null);
    assert.equal(item.version, '1');
    assert.equal(item.username, player.username);
    assert.equal((await request('/' + id, { method: 'PATCH', token: admin.token, body: {
      version: '0', status: 'shipped',
    } })).status, 409);
    patched = await request('/' + id, { method: 'PATCH', token: admin.token, body: {
      version: '1', status: 'merged', mergedInto: second.id,
    } });
    assert.equal(patched.status, 200);
    item = await findById(id);
    assert.equal(item.status, 'merged');
    assert.equal(item.mergedInto, second.id);
    assert.equal(item.adminNote, '已采纳，谢谢建议');
    assert.equal(item.version, '2');
    patched = await request('/' + id, { method: 'PATCH', token: admin.token, body: {
      version: '2', status: 'shipped',
    } });
    assert.equal(patched.status, 200);
    item = await findById(id);
    assert.equal(item.status, 'shipped');
    assert.equal(item.mergedInto, null);
    assert.equal(item.version, '3');
    assert.equal(scalar('SELECT count(*) FROM suggestion_votes WHERE suggestion_id=?', id), 1);
    // Deletion cascades votes but keeps the suggestion's identity checks intact.
    assert.equal((await request('/' + id, { method: 'DELETE', token: admin.token,
      body: { version: '2' } })).status, 409);
    assert.equal((await request('/' + id, { method: 'DELETE', token: admin.token,
      body: { version: '3' } })).status, 200);
    assert.equal((await request('/' + id, { method: 'DELETE', token: admin.token,
      body: { version: '3' } })).status, 404);
    assert.equal(scalar('SELECT count(*) FROM suggestion_votes WHERE suggestion_id=?', id), 0);
    assert.equal((await collect()).some((entry) => entry.id === id), false);
    // Restart persistence.
    await host.close();
    host = await startWorldHost({ database });
    assert.equal((await collect()).length, 54);
    assert.equal((await listing('?sort=hot')).suggestions[0].id, second.id);
    assert.equal(scalar('SELECT count(*) FROM pragma_foreign_key_check'), 0);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('suggestion rewards reuse the bug reward pool and survive suggestion deletion', {
  timeout: 60000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-suggestions-reward-'));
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
    fetch(host.url + 'world/suggestions' + route, {
      method,
      headers: {
        'Content-Type': type,
        ...(token ? { Authorization: 'Bearer ' + token } : {}),
      },
      body: body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
    });
  const settings = (method = 'GET', token = admin.token, body) =>
    fetch(host.url + 'world/admin/settings', {
      method,
      headers: {
        'Content-Type': 'application/json',
        ...(token ? { Authorization: 'Bearer ' + token } : {}),
      },
      body: body === undefined ? undefined : JSON.stringify(body),
    });
  const scalar = (sql, ...args) => db((connection) => {
    const row = connection.prepare(sql).get(...args);
    return row ? Object.values(row)[0] : undefined;
  });
  const register = (username) => accountFixture(database, username);
  let admin;
  try {
    host = await startWorldHost({ database });
    const reporter = await register('SuggestReward');
    const other = await register('SuggestOther');
    admin = await register('SuggestAdmin');
    db((connection) => {
      connection.prepare('UPDATE guests SET is_admin=1 WHERE token=?').run(admin.token);
    });
    const created = await (await request('', { method: 'POST', token: reporter.token, body: {
      title: '给奖励的建议', category: 'events', description: '活动建议详情',
    } })).json();
    const rewardRoute = `/${created.id}/reward`;
    for (const [token, status] of [[undefined, 401], [reporter.token, 403], [other.token, 403]]) {
      assert.equal((await request(rewardRoute, { method: 'POST', token, body: {} })).status, status);
    }
    const empty = await request(rewardRoute, { method: 'POST', token: admin.token, body: {} });
    assert.equal(empty.status, 400);
    assert.equal((await empty.json()).error, 'empty-reward-pool');
    const current = async () => (await settings()).json();
    const savePool = async (pool) => settings('PUT', admin.token, { ...await current(), bugRewardPool: pool });
    const pool = [{ type: 1, rarity: 0, count: 1 }, { type: 5, rarity: 0, count: 1 }];
    assert.equal((await savePool(pool)).status, 200);
    const beforeInventory = scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token);
    const beforeVersion = scalar('SELECT version FROM profiles WHERE account=?', reporter.token);
    // Force a receipt failure after the balance write; neither write may survive.
    db((connection) => connection.exec(
      "CREATE TRIGGER reject_suggestion_reward BEFORE INSERT ON suggestion_rewards BEGIN SELECT RAISE(ABORT,'test'); END",
    ));
    assert.equal((await request(rewardRoute, { method: 'POST', token: admin.token, body: {} })).status, 503);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token), beforeInventory);
    assert.equal(scalar('SELECT version FROM profiles WHERE account=?', reporter.token), beforeVersion);
    assert.equal(scalar('SELECT count(*) FROM suggestion_rewards'), 0);
    db((connection) => connection.exec('DROP TRIGGER reject_suggestion_reward'));
    const race = await Promise.all(Array.from({ length: 8 }, () =>
      request(rewardRoute, { method: 'POST', token: admin.token, body: { type: 99, rarity: 9, account: other.token } })));
    assert.deepEqual(race.map((response) => response.status).sort(), [200, 409, 409, 409, 409, 409, 409, 409]);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', reporter.token), beforeInventory + 1);
    assert.equal(scalar('SELECT version FROM profiles WHERE account=?', reporter.token), beforeVersion + 1);
    assert.equal(scalar('SELECT sum(count) FROM inventory WHERE account=?', other.token), 6);
    const rewarded = (await (await request('')).json()).suggestions[0];
    assert.ok(pool.some((entry) => entry.type === rewarded.reward.type && entry.rarity === rewarded.reward.rarity));
    assert.equal(rewarded.reward.count, 1);
    assert.ok(rewarded.reward.name.length);
    assert.ok(Number.isFinite(Date.parse(rewarded.reward.grantedAt.replace(' ', 'T'))));
    assert.ok(!JSON.stringify(rewarded).includes(reporter.token));
    const overflowSuggestion = await (await request('', { method: 'POST', token: reporter.token, body: {
      title: 'Overflow', category: 'other', description: 'Details',
    } })).json();
    assert.equal((await savePool([pool[0]])).status, 200);
    db((connection) => connection.prepare(
      'UPDATE inventory SET count=4294967295 WHERE account=? AND type=1 AND rarity=0',
    ).run(reporter.token));
    const overflow = await request(`/${overflowSuggestion.id}/reward`, { method: 'POST', token: admin.token, body: {} });
    assert.equal(overflow.status, 400);
    assert.equal((await overflow.json()).error, 'integer-overflow');
    assert.equal(scalar('SELECT count(*) FROM suggestion_rewards'), 1);
    await host.close();
    host = await startWorldHost({ database });
    assert.deepEqual((await (await request('')).json()).suggestions.find((entry) => entry.id === created.id), rewarded);
    assert.equal((await request(rewardRoute, { method: 'POST', token: admin.token, body: {} })).status, 409);
    assert.equal((await request('/' + created.id, { method: 'DELETE', token: admin.token,
      body: { version: '0' } })).status, 200);
    assert.equal(scalar('SELECT count(*) FROM suggestion_rewards WHERE suggestion_id=?', created.id), 1);
    assert.equal((await request(rewardRoute, { method: 'POST', token: admin.token, body: {} })).status, 404);
    db((connection) => connection.prepare('UPDATE guests SET is_admin=0 WHERE token=?').run(admin.token));
    assert.equal((await request(`/${overflowSuggestion.id}/reward`, { method: 'POST', token: admin.token, body: {} })).status, 403);
    assert.equal(scalar('SELECT count(*) FROM pragma_foreign_key_check'), 0);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

import assert from 'node:assert/strict';
import test from 'node:test';
import path from 'node:path';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { startWorldHost } from '../tools/client/serve.mjs';

test(
  'production account HTTP flow persists credentials and validates token links',
  { timeout: 30000 },
  async () => {
    const directory = await mkdtemp(path.join(tmpdir(), 'world-accounts-http-'));
    const database = path.join(directory, 'accounts.sqlite');
    let host;
    const post = (route, body, headers = {}) =>
      fetch(host.url + 'world/accounts/' + route, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json', ...headers },
        body: typeof body === 'string' ? body : JSON.stringify(body),
      });
    try {
      host = await startWorldHost({ database });
      for (const route of ['register', 'register/', 'register.html']) {
        const page = await fetch(host.url + route);
        assert.equal(page.status, 200);
        assert.equal(page.headers.get('referrer-policy'), 'no-referrer');
        assert.match(await page.text(), /id="account-form"/);
      }
      for (const route of ['register.css', 'register.js', 'bootstrap.js']) {
        assert.equal((await fetch(host.url + route)).status, 200);
      }
      const html = await (await fetch(host.url)).text();
      assert.ok(html.indexOf('/local.js') < html.indexOf('/bootstrap.js'));
      assert.equal((await fetch(host.url + 'world/accounts/register')).status, 405);
      assert.equal((await post('register', {})).status, 400);
      assert.equal((await post('register', '{')).status, 400);
      assert.equal((await post('register', {}, { 'Content-Type': 'text/plain' })).status, 415);
      assert.equal((await post('register', 'x'.repeat(4097))).status, 413);
      assert.equal((await post('register', 'x'.repeat(16384))).status, 413);
      const input = { username: 'HttpPetal', password: 'http-password' };
      const created = await post('register', input);
      assert.equal(created.status, 201);
      assert.equal(created.headers.get('cache-control'), 'no-store');
      const account = await created.json();
      assert.equal(account.username, input.username);
      assert.match(account.token, /^[0-9a-f]{64}$/);
      assert.equal(account.url, '/?token=' + account.token);
      assert.equal((await post('verify', { token: account.token })).status, 204);
      assert.equal((await post('verify', { token: 'f'.repeat(64) })).status, 401);
      assert.equal((await post('register', { ...input, username: 'httpPETAL' })).status, 409);
      const wrong = await post('token', { ...input, password: 'wrong-password' });
      assert.equal(wrong.status, 401);
      assert.deepEqual(await wrong.json(), { error: 'invalid-credentials' });
      const recovered = await post('token', { ...input, username: 'HTTPPETAL' });
      assert.equal(recovered.status, 200);
      assert.deepEqual(await recovered.json(), account);
      const reset = { token: account.token, password: 'updated-password' };
      assert.equal((await post('reset-password', input)).status, 400);
      assert.equal((await post('reset-password', { ...reset, token: 'f'.repeat(64) })).status, 401);
      assert.equal((await post('reset-password', { ...reset, password: 'short' })).status, 400);
      assert.deepEqual(await (await post('token', input)).json(), account);
      const rotated = await (await post('reset-password', reset)).json();
      assert.equal(rotated.username, account.username);
      assert.match(rotated.token, /^[0-9a-f]{64}$/);
      assert.notEqual(rotated.token, account.token);
      assert.equal(rotated.url, '/?token=' + rotated.token);
      assert.equal((await post('verify', { token: account.token })).status, 401);
      assert.equal((await post('reset-password', reset)).status, 401);
      assert.equal((await post('verify', { token: rotated.token })).status, 204);
      assert.equal((await post('token', input)).status, 401);
      const concurrent = await Promise.all([
        post('register', { ...input, username: 'RacePetal' }),
        post('register', { ...input, username: 'racepetal' }),
      ]);
      assert.deepEqual(concurrent.map((response) => response.status).sort(), [201, 409]);
      assert.equal((await fetch(host.url + 'world/health')).status, 200);
      const authHeaders = { Authorization: 'Bearer ' + rotated.token };
      assert.equal(
        (await fetch(host.url + 'world/accounts/chat-preferences', {
          headers: { Authorization: 'Bearer ' + account.token },
        })).status,
        401,
      );
      assert.equal((await fetch(host.url + 'world/accounts/chat-preferences')).status, 401);
      assert.deepEqual(
        await (await fetch(host.url + 'world/accounts/chat-preferences', { headers: authHeaders })).json(),
        { superCraft: true },
      );
      assert.equal((await post('chat-preferences', { superCraft: 'yes' }, authHeaders)).status, 400);
      const updatedPrefs = await post('chat-preferences', { superCraft: false }, authHeaders);
      assert.equal(updatedPrefs.status, 200);
      assert.deepEqual(await updatedPrefs.json(), { superCraft: false });
      await host.close();
      host = await startWorldHost({ database });
      const updated = { ...input, password: reset.password };
      assert.deepEqual(await (await post('token', updated)).json(), rotated);
      assert.equal((await post('verify', { token: rotated.token })).status, 204);
      assert.equal((await post('verify', { token: account.token })).status, 401);
      assert.deepEqual(
        await (await fetch(host.url + 'world/accounts/chat-preferences', { headers: authHeaders })).json(),
        { superCraft: false },
      );
    } finally {
      await host?.close();
      await rm(directory, { recursive: true, force: true });
    }
  },
);

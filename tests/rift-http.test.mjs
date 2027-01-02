import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { generateKeyPairSync, randomBytes, sign } from 'node:crypto';
import { mkdtemp, readdir, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { startWorldHost } from '../tools/client/serve.mjs';
import { accountFixture } from './account-fixture.mjs';

const readCatalog = (name) => JSON.parse(readFileSync(
  new URL(`../data/catalog/${name}.json`, import.meta.url), 'utf8',
));

const nativeBinary = fileURLToPath(new URL('../build/world/native/world_host', import.meta.url));

function signingKey() {
  const { publicKey, privateKey } = generateKeyPairSync('ed25519');
  return {
    publicKey: publicKey.export({ type: 'spki', format: 'der' }).subarray(-32).toString('hex'),
    privateKey: privateKey.export({ type: 'pkcs8', format: 'der' }).subarray(-32).toString('hex'),
    receipt(type, rarity, issuedAt = Date.now()) {
      const message = `R2.${randomBytes(32).toString('hex')}.${type}.${rarity}.${issuedAt}.${this.publicKey}`;
      return message + '.' + sign(null, Buffer.from(message), privateKey).toString('hex');
    },
  };
}

async function startWithEnvironment(options, environment) {
  const previous = new Map(Object.keys(environment).map((name) => [name, process.env[name]]));
  try {
    for (const [name, value] of Object.entries(environment)) {
      if (value === undefined) delete process.env[name];
      else process.env[name] = value;
    }
    return await startWorldHost(options);
  } finally {
    for (const [name, value] of previous) {
      if (value === undefined) delete process.env[name];
      else process.env[name] = value;
    }
  }
}

test('production Rift uses no database and hides persistent-server pages and APIs', {
  timeout: 30000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-rift-http-'));
  const database = path.join(directory, 'not-created', 'guests.sqlite');
  const key = signingKey();
  let host;
  try {
    const rejected = spawnSync(nativeBinary, ['--rift', '--database', database, '--port', '0'], {
      encoding: 'utf8',
      timeout: 10000,
    });
    assert.equal(rejected.error, undefined);
    assert.equal(rejected.status, 1);
    assert.match(rejected.stderr, /--database cannot be used with --rift/);
    host = await startWithEnvironment({
      rift: true,
      database,
      riftMainUrl: 'https://main.example.test/',
    }, { WORLD_RIFT_PRIVATE_KEY: key.privateKey });
    assert.equal((await fetch(host.url)).status, 200);
    const policy = await fetch(host.url + 'world/accounts/policy');
    assert.equal(policy.status, 200);
    assert.equal(policy.headers.get('cache-control'), 'no-store');
    assert.deepEqual(await policy.json(), {
      allowGuests: true,
      levelCap: 200,
      tpMultiplier: 1,
      crownSummonRarity: 6,
      rift: true,
      rewardPublicKey: key.publicKey,
      mainUrl: 'https://main.example.test/',
      catalog: readCatalog('rift'),
    });
    assert.equal(host.riftPublicKey, key.publicKey);
    for (const route of [
      'admin', 'admin/', 'admin.html', 'admin.js', 'admin.css',
      'register', 'register/', 'register.html', 'register.js',
      'report-bug', 'report-bug/', 'report-bug.html', 'report-bug.js', 'report-bug.css',
      'suggestions', 'suggestions/', 'suggestions.html', 'suggestions.js', 'suggestions.css',
      'mobs', 'mobs.html', 'mobs.js', 'unique', 'unique.html', 'unique.js',
      'world/accounts/register', 'world/accounts/token', 'world/accounts/verify',
      'world/accounts/reset-password', 'world/admin/users', 'world/admin/settings',
      'world/bugs', 'world/suggestions', 'world/unique', 'world/mobs', 'world/mobs/basic',
    ]) {
      assert.equal((await fetch(host.url + route)).status, 404, route);
    }
    for (const route of [
      'world/accounts/register', 'world/accounts/token', 'world/accounts/verify',
      'world/accounts/reset-password', 'world/admin/users', 'world/bugs', 'world/suggestions',
    ]) {
      assert.equal((await fetch(host.url + route, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: '{}',
      })).status, 404, route);
    }
    assert.equal((await fetch(host.url + 'world/rift/reward')).status, 401);
    for (const route of ['rift-redeem', 'rift-redeem/', 'rift-redeem.html', 'rift-redeem.js',
      'rift-redeem.css', 'register.css']) {
      assert.equal((await fetch(host.url + route)).status, 200, route);
    }
    const headers = { Authorization: 'Bearer ' + 'a'.repeat(64) };
    assert.equal((await fetch(host.url + 'world/rift/reward', { headers })).status, 204);
    assert.equal((await fetch(host.url + 'world/rift/redeem', { headers })).status, 404);
    await host.close();
    assert.deepEqual(await readdir(directory, { recursive: true }), []);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('main-server Rift redemption is trusted, durable, idempotent and has no Ultra gate', {
  timeout: 60000,
}, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-rift-redemption-'));
  const database = path.join(directory, 'accounts.sqlite');
  const key = signingKey();
  const untrusted = signingKey();
  let host;
  const request = (route, { method = 'GET', token, body, type = 'application/json' } = {}) =>
    fetch(host.url + 'world/' + route, {
      method,
      headers: { 'Content-Type': type, ...(token ? { Authorization: 'Bearer ' + token } : {}) },
      body: body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
    });
  const redeem = (token, receipt) =>
    request('rift/redeem', { method: 'POST', token, body: { receipt } });
  const register = (username) => accountFixture(database, username);
  const db = (action) => {
    const connection = new DatabaseSync(database);
    try {
      connection.exec('PRAGMA busy_timeout=2500');
      return action(connection);
    } finally {
      connection.close();
    }
  };
  const count = (token, type, rarity) => db((connection) =>
    (connection.prepare('SELECT count FROM inventory WHERE account=? AND type=? AND rarity=?')
      .get(token, type, rarity)?.count ?? 0) +
    (rarity === 9 ? connection.prepare('SELECT count(*) AS count FROM forged_uniques WHERE owner=? AND type=?')
      .get(token, type).count : 0));
  const trustedEnvironment = { WORLD_RIFT_PUBLIC_KEYS: untrusted.publicKey + ',' + key.publicKey };
  try {
    host = await startWithEnvironment({ database }, { WORLD_RIFT_PUBLIC_KEYS: undefined });
    assert.deepEqual(await (await request('accounts/policy')).json(), {
      allowGuests: true,
      levelCap: 200,
      tpMultiplier: 1,
      cancelMarkConfinement: false,
      crownSummonRarity: 6,
      catalog: readCatalog('catalog'),
    });
    for (const route of ['register', 'admin', 'report-bug', 'suggestions', 'mobs', 'unique', 'rift-redeem']) {
      assert.equal((await fetch(host.url + route)).status, 200, route);
    }
    assert.equal((await request('admin/users')).status, 401);
    assert.equal((await request('bugs')).status, 200);
    const player = await register('RiftUser');
    const other = await register('RiftOther');
    const crown = key.receipt(118, 9);
    const noTrust = await redeem(player.token, crown);
    assert.equal(noTrust.status, 403);
    assert.deepEqual(await noTrust.json(), { error: 'untrusted-rift-reward' });
    await host.close();
    host = await startWithEnvironment({ database }, trustedEnvironment);
    assert.equal((await redeem(undefined, crown)).status, 401);
    assert.equal((await redeem('f'.repeat(64), crown)).status, 401);
    assert.equal((await request('rift/redeem', { token: player.token })).status, 405);
    assert.equal((await request('rift/redeem', {
      method: 'POST', token: player.token, body: {},
    })).status, 400);
    assert.equal((await request('rift/redeem', {
      method: 'POST', token: player.token, body: '{',
    })).status, 400);
    assert.equal((await request('rift/redeem', {
      method: 'POST', token: player.token, body: { receipt: crown }, type: 'text/plain',
    })).status, 415);
    assert.equal((await request('rift/redeem', {
      method: 'POST', token: player.token, body: 'x'.repeat(1025),
    })).status, 413);
    assert.equal((await redeem(player.token, signingKey().receipt(118, 9))).status, 403);
    assert.equal((await redeem(player.token, key.receipt(5, 7))).status, 403);
    assert.equal((await redeem(player.token, 'invalid')).status, 403);
    for (const issuedAt of [Date.now() - 600000, Date.now() + 60000]) {
      const expired = await redeem(player.token, key.receipt(118, 9, issuedAt));
      assert.equal(expired.status, 403);
      assert.deepEqual(await expired.json(), { error: 'expired-rift-reward' });
    }
    const granted = await redeem(player.token, crown);
    assert.equal(granted.status, 200);
    assert.deepEqual(await granted.json(), { redeemed: true, replayed: false });
    assert.equal(count(player.token, 118, 9), 1);
    assert.equal(db((connection) => connection.prepare('SELECT owner FROM forged_uniques WHERE type=118')
      .get().owner), player.token);
    const replayed = await redeem(player.token, crown);
    assert.equal(replayed.status, 200);
    assert.deepEqual(await replayed.json(), { redeemed: true, replayed: true });
    assert.equal(count(player.token, 118, 9), 1);
    const duplicate = await redeem(other.token, crown);
    assert.equal(duplicate.status, 409);
    assert.deepEqual(await duplicate.json(), { error: 'rift-reward-already-redeemed' });
    assert.equal(count(other.token, 118, 9), 0);
    const basic = key.receipt(1, 7);
    const basicResponse = await redeem(player.token, basic);
    assert.equal(basicResponse.status, 200);
    assert.deepEqual(await basicResponse.json(), { redeemed: true, replayed: false });
    assert.equal(count(player.token, 1, 7), 1);
    assert.equal(count(player.token, 5, 6), 0);
    await host.close();
    host = await startWithEnvironment({ database }, trustedEnvironment);
    assert.equal((await request('accounts/verify', {
      method: 'POST', body: { token: player.token },
    })).status, 204);
    for (const receipt of [crown, basic]) {
      const response = await redeem(player.token, receipt);
      assert.equal(response.status, 200);
      assert.deepEqual(await response.json(), { redeemed: true, replayed: true });
      assert.equal((await redeem(other.token, receipt)).status, 409);
    }
    assert.equal(count(player.token, 118, 9), 1);
    assert.equal(count(player.token, 1, 7), 1);
    assert.equal((await redeem(other.token, key.receipt(118, 9))).status, 200);
    assert.equal(count(other.token, 118, 9), 1);
    assert.equal(count(player.token, 118, 9), 0);
    assert.equal((await redeem(player.token, crown)).status, 200);
    assert.equal(count(player.token, 118, 9), 0, 'old receipt cannot reclaim Crown');
    assert.equal((await request('health')).status, 200);
    assert.deepEqual(await (await request('accounts/policy')).json(), {
      allowGuests: true,
      levelCap: 200,
      tpMultiplier: 1,
      cancelMarkConfinement: false,
      crownSummonRarity: 6,
      catalog: readCatalog('catalog'),
    });
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

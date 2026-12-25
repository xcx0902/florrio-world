import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import vm from 'node:vm';

const source = readFileSync(new URL('../web/bootstrap.js', import.meta.url), 'utf8');
const token = 'a1'.repeat(32);
function boot(
  url,
  {
    fetch = async () => ({ ok: true }),
    allowGuests = true,
    policy = async () => ({ ok: true, json: async () => ({ allowGuests }) }),
    storedToken = 'previous-account',
    blockedStorage = false,
    blockedRead = false,
    resource = async () => { throw new Error('Resource unavailable'); },
    module = {},
    cdn,
  } = {},
) {
  const storage = new Map([['other-setting', 'preserved']]);
  const sessionStorage = new Map();
  if (storedToken !== null) storage.set('cp6_player_id', storedToken);
  const scripts = [];
  const events = [];
  let now = 0;
  let nextTimer = 0;
  const timers = new Map();
  const elements = new Map(
    ['loading', 'loading-step', 'loading-progress', 'loading-percent', 'loading-detail',
      'loading-speed', 'canvas', 'errorDialog'].map((id) => [id, {
      style: {}, textContent: '', removeAttribute(name) { delete this[name]; },
    }]),
  );
  const window = {
    __worldCdn: cdn,
    Module: module,
    performance: { now: () => now },
    setInterval(callback) {
      timers.set(++nextTimer, callback);
      return nextTimer;
    },
    clearInterval(id) { timers.delete(id); },
    location: {
      href: url,
      replace(value) {
        events.push('register');
        window.location.href = new URL(value, window.location.href).href;
      },
    },
    fetch: async (...args) => {
      if (args[0] === '/world/accounts/policy') {
        events.push('policy');
        return policy(...args);
      }
      const route = typeof args[0] === 'string' ? args[0] : args[0].url;
      if (!route.includes('/world/accounts/verify')) return resource(...args);
      events.push('verify');
      return fetch(...args);
    },
    localStorage: {
      setItem(key, value) {
        if (blockedStorage) throw new Error('Storage blocked');
        events.push('store');
        storage.set(key, value);
      },
      getItem(key) {
        if (blockedRead) throw new Error('Storage blocked');
        return storage.get(key);
      },
      removeItem(key) { storage.delete(key); },
    },
    sessionStorage: {
      setItem(key, value) { sessionStorage.set(key, String(value)); },
      getItem(key) { return sessionStorage.get(key) ?? null; },
      removeItem(key) { sessionStorage.delete(key); },
    },
    history: {
      replaceState(_state, _unused, value) {
        events.push('history');
        window.location.href = new URL(value, window.location.href).href;
      },
    },
    document: {
      getElementById: (id) => elements.get(id),
      createElement: () => ({}),
      body: {
        appendChild(script) {
          events.push('client');
          scripts.push({ ...script, tokenAtStartup: storage.get('cp6_player_id') });
        },
      },
    },
  };
  const originalFetch = window.fetch;
  const done = vm.runInNewContext(source, { window, URL, URLSearchParams, Response, ReadableStream });
  return { done, window, scripts, storage, elements, events, timers, originalFetch,
    tick(milliseconds) {
      now += milliseconds;
      for (const callback of timers.values()) callback();
    },
  };
}

test('Rift isolates identity and hands the receipt to the manual redemption page without storage', async () => {
  const receipt = 'R2.' + 'f'.repeat(250);
  let saved;
  const runtime = boot(`http://localhost:8492/?token=${token}`, {
    storedToken: token,
    policy: async () => ({ ok: true, json: async () => ({
      allowGuests: true, rift: true, mainUrl: 'http://localhost:8490/',
    }) }),
    resource: async (route) => {
      if (route === '/world/rift/reward')
        return { status: saved ? 200 : 204, json: async () => ({ receipt }) };
      assert.equal(route, '/world/rift/reward/ack');
      assert.equal(runtime.storage.has('world_rift_rewards'), false);
      return { ok: true };
    },
  });
  await runtime.done;
  assert.equal(runtime.scripts.length, 1);
  assert.equal(runtime.storage.get('cp6_player_id'), token);
  assert.equal(runtime.window.localStorage.getItem('cp6_player_id'), null);
  runtime.window.localStorage.setItem('cp6_player_id', 'b'.repeat(64));
  assert.equal(runtime.storage.get('cp6_player_id'), token);
  saved = true;
  runtime.tick(250);
  await new Promise((resolve) => setImmediate(resolve));
  assert.equal(new URL(runtime.window.location.href).origin, 'http://localhost:8490');
  assert.equal(new URL(runtime.window.location.href).pathname, '/rift-redeem');
  assert.match(runtime.window.location.href, /#riftReward=R2/);
  assert.equal(runtime.storage.has('world_rift_rewards'), false);
});

test('main bootstrap neither stores nor redeems reward fragments', async () => {
  const receipt = 'R2.' + 'e'.repeat(250);
  let claims = 0;
  const runtime = boot('http://localhost:8490/#riftReward=' + receipt, {
    storedToken: token,
    resource: async () => {
      claims++;
      throw new Error('No reward request belongs to bootstrap');
    },
  });
  await runtime.done;
  assert.equal(runtime.storage.get('cp6_player_id'), token);
  assert.equal(runtime.window.location.href, 'http://localhost:8490/#riftReward=' + receipt);
  runtime.tick(5000);
  await new Promise((resolve) => setImmediate(resolve));
  assert.equal(claims, 0);
  assert.equal(runtime.storage.has('world_rift_rewards'), false);
});

test('Rift without a main URL waits to acknowledge until its standalone receipt page loads', async () => {
  const receipt = 'R2.' + 'f'.repeat(250);
  let ready = false;
  const runtime = boot('http://localhost:8492/', {
    policy: async () => ({ ok: true, json: async () => ({ allowGuests: true, rift: true }) }),
    resource: async route => {
      assert.equal(route, '/world/rift/reward');
      return { status: ready ? 200 : 204, json: async () => ({ receipt }) };
    },
  });
  await runtime.done;
  runtime.window.localStorage.setItem('cp6_player_id', 'b'.repeat(64));
  ready = true;
  runtime.tick(250);
  await new Promise(resolve => setImmediate(resolve));
  assert.equal(new URL(runtime.window.location.href).pathname, '/rift-redeem');
  assert.equal(new URLSearchParams(new URL(runtime.window.location.href).hash.slice(1))
    .get('riftReward'), receipt);
  assert.equal(runtime.storage.has('world_rift_rewards'), false);
});

test('a token link verifies and replaces an existing account before any client code starts', async () => {
  let release;
  let verifying;
  const started = new Promise((resolve) => (verifying = resolve));
  const calls = [];
  const runtime = boot(`http://localhost:8490/?other=1&token=${token}#settings`, {
    fetch: (...args) => {
      calls.push(args);
      verifying();
      return new Promise((resolve) => (release = resolve));
    },
  });
  assert.equal(runtime.storage.get('cp6_player_id'), 'previous-account');
  assert.equal(runtime.scripts.length, 0);
  await started;
  assert.equal(calls[0][0], '/world/accounts/verify');
  assert.deepEqual(JSON.parse(calls[0][1].body), { token });
  release({ ok: true });
  await runtime.done;
  assert.equal(runtime.scripts.length, 1);
  assert.equal(runtime.scripts[0].src, '/client.js');
  assert.equal(runtime.scripts[0].tokenAtStartup, token);
  assert.equal(runtime.storage.get('other-setting'), 'preserved');
  assert.equal(runtime.window.location.href, 'http://localhost:8490/?other=1#settings');
  assert.deepEqual(runtime.events, ['policy', 'verify', 'store', 'history', 'client']);
});

test('ordinary visits retain the existing account and startup path', async () => {
  const runtime = boot('http://localhost:8490/?other=1');
  await runtime.done;
  assert.equal(runtime.scripts[0].tokenAtStartup, 'previous-account');
  assert.deepEqual(runtime.events, ['policy', 'client']);
});

test('CDN startup keeps account checks local and monitors the configured Wasm download', async () => {
  const cdn = 'https://static.example/game/release-001/';
  const runtime = boot('http://localhost:8490/', {
    cdn,
    resource: async (url) => {
      assert.equal(url, cdn + 'client.wasm');
      return new Response(new Uint8Array(1024), {
        headers: { 'Content-Type': 'application/wasm', 'Content-Length': '1024' },
      });
    },
  });
  await runtime.done;
  assert.deepEqual(runtime.events, ['policy', 'client']);
  assert.equal(runtime.scripts[0].src, cdn + 'client.js');
  const response = await runtime.window.fetch(cdn + 'client.wasm');
  assert.equal((await response.arrayBuffer()).byteLength, 1024);
  assert.match(runtime.elements.get('loading-step').textContent, /4\/5.*compilation/);
  assert.equal(runtime.elements.get('loading-detail').textContent, 'Downloaded 1.0 KiB');
  runtime.window.Module.onRuntimeInitialized();
  assert.equal(runtime.window.fetch, runtime.originalFetch);
});

test('empty, malformed and ambiguous token links never start a different account', async () => {
  for (const query of ['', 'unknown', 'A'.repeat(64), `${token}&token=${token}`]) {
    const runtime = boot(`http://localhost:8490/?token=${query}`);
    await runtime.done;
    assert.equal(runtime.scripts.length, 0);
    assert.equal(runtime.storage.get('cp6_player_id'), 'previous-account');
    assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
    assert.deepEqual(runtime.events, ['policy']);
  }
});

test('unknown tokens and backend failures stop before storage or client startup', async () => {
  for (const fetch of [
    async () => ({ ok: false, status: 401 }),
    async () => ({ ok: false, status: 503 }),
    async () => {
      throw new Error('Network unavailable');
    },
  ]) {
    const runtime = boot(`http://localhost:8490/?token=${token}`, { fetch });
    await runtime.done;
    assert.equal(runtime.scripts.length, 0);
    assert.equal(runtime.storage.get('cp6_player_id'), 'previous-account');
    assert.equal(runtime.elements.get('canvas').style.display, 'none');
    assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
    assert.deepEqual(runtime.events, ['policy', 'verify']);
  }
});

test('blocked local storage prevents the original client from using the previous account', async () => {
  const runtime = boot(`http://localhost:8490/?token=${token}`, { blockedStorage: true });
  await runtime.done;
  assert.equal(runtime.scripts.length, 0);
  assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
  assert.match(runtime.window.location.href, /token=/);
});

test('the policy must load before the original client starts', async () => {
  let release;
  const runtime = boot('http://localhost:8490/', {
    policy: () => new Promise((resolve) => (release = resolve)),
  });
  assert.deepEqual(runtime.events, ['policy']);
  assert.equal(runtime.scripts.length, 0);
  release({ ok: true, json: async () => ({ allowGuests: true }) });
  await runtime.done;
  assert.equal(runtime.scripts.length, 1);
});

test('disabled guests redirect missing or malformed local identities before loading client code', async () => {
  for (const storedToken of [null, '', 'unknown', 'A'.repeat(64)]) {
    const runtime = boot('http://localhost:8490/', { allowGuests: false, storedToken });
    await runtime.done;
    assert.equal(runtime.window.location.href, 'http://localhost:8490/register');
    assert.equal(runtime.scripts.length, 0);
    assert.deepEqual(runtime.events, ['policy', 'register']);
  }
  const blocked = boot('http://localhost:8490/', { allowGuests: false, blockedRead: true });
  await blocked.done;
  assert.deepEqual(blocked.events, ['policy', 'register']);
});

test('disabled guests verify stored identities and retain a valid account without rewriting it', async () => {
  const runtime = boot('http://localhost:8490/?other=1#settings', {
    allowGuests: false,
    storedToken: token,
    fetch: async (route, options) => {
      assert.equal(route, '/world/accounts/verify');
      assert.deepEqual(JSON.parse(options.body), { token });
      assert.equal(options.cache, 'no-store');
      return { ok: true };
    },
  });
  await runtime.done;
  assert.equal(runtime.scripts[0].tokenAtStartup, token);
  assert.equal(runtime.window.location.href, 'http://localhost:8490/?other=1#settings');
  assert.deepEqual(runtime.events, ['policy', 'verify', 'client']);
});

test('disabled guests accept a verified login link before starting the original client', async () => {
  const runtime = boot(`http://localhost:8490/?token=${token}`, { allowGuests: false });
  await runtime.done;
  assert.equal(runtime.scripts[0].tokenAtStartup, token);
  assert.equal(runtime.window.location.href, 'http://localhost:8490/');
  assert.deepEqual(runtime.events, ['policy', 'verify', 'store', 'history', 'client']);
});

test('disabled guests redirect unknown tokens without replacing a previous account', async () => {
  for (const query of ['', `?token=${'b'.repeat(64)}`]) {
    const runtime = boot('http://localhost:8490/' + query, {
      allowGuests: false,
      storedToken: token,
      fetch: async () => ({ ok: false, status: 401 }),
    });
    await runtime.done;
    assert.equal(runtime.window.location.href, 'http://localhost:8490/register');
    assert.equal(runtime.storage.get('cp6_player_id'), token);
    assert.equal(runtime.scripts.length, 0);
    assert.deepEqual(runtime.events, ['policy', 'verify', 'register']);
  }
});

test('disabled guests redirect malformed login links instead of falling back to a stored account', async () => {
  for (const query of ['', 'unknown', 'A'.repeat(64), `${token}&token=${token}`]) {
    const runtime = boot(`http://localhost:8490/?token=${query}`, {
      allowGuests: false,
      storedToken: token,
    });
    await runtime.done;
    assert.equal(runtime.window.location.href, 'http://localhost:8490/register');
    assert.equal(runtime.scripts.length, 0);
    assert.equal(runtime.storage.get('cp6_player_id'), token);
    assert.deepEqual(runtime.events, ['policy', 'register']);
  }
});

test('policy failures stop startup and allow retry without redirecting to registration', async () => {
  for (const policy of [
    async () => ({ ok: false, status: 503 }),
    async () => ({ ok: true, json: async () => ({ allowGuests: 'false' }) }),
    async () => ({ ok: true, json: async () => ({}) }),
    async () => {
      throw new Error('Network unavailable');
    },
  ]) {
    const runtime = boot('http://localhost:8490/', { policy });
    await runtime.done;
    assert.equal(runtime.scripts.length, 0);
    assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
    assert.deepEqual(runtime.events, ['policy']);
  }
});

test('verification service failures never create a guest or redirect a valid-looking account', async () => {
  for (const fetch of [
    async () => ({ ok: false, status: 429 }),
    async () => ({ ok: false, status: 503 }),
    async () => {
      throw new Error('Network unavailable');
    },
  ]) {
    const runtime = boot('http://localhost:8490/', {
      allowGuests: false,
      storedToken: token,
      fetch,
    });
    await runtime.done;
    assert.equal(runtime.scripts.length, 0);
    assert.equal(runtime.window.location.href, 'http://localhost:8490/');
    assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
    assert.deepEqual(runtime.events, ['policy', 'verify']);
  }
});

test('Wasm download reports real byte progress, rolling speed and initialization steps', async () => {
  let download;
  const body = new ReadableStream({ start(controller) { download = controller; } });
  const runtime = boot('http://localhost:8490/', {
    resource: async () => new Response(body, { headers: {
      'Content-Type': 'application/wasm', 'Content-Length': '2048',
    } }),
  });
  await runtime.done;
  assert.match(runtime.elements.get('loading-step').textContent, /2\/5.*client.js/);
  const response = await runtime.window.fetch('/client.wasm', { credentials: 'same-origin' });
  assert.equal(response.headers.get('content-type'), 'application/wasm');
  const reader = response.body.getReader();
  download.enqueue(new Uint8Array(1024).fill(42));
  assert.equal((await reader.read()).value[0], 42);
  runtime.tick(200);
  assert.match(runtime.elements.get('loading-step').textContent, /3\/5.*client.wasm/);
  assert.equal(runtime.elements.get('loading-progress').value, 50);
  assert.equal(runtime.elements.get('loading-percent').textContent, '50%');
  assert.equal(runtime.elements.get('loading-detail').textContent, '1.0 KiB / 2.0 KiB');
  assert.equal(runtime.elements.get('loading-speed').textContent, '5.0 KiB/s');
  runtime.tick(1200);
  assert.equal(runtime.elements.get('loading-speed').textContent, '0 B/s');
  download.enqueue(new Uint8Array(1024));
  await reader.read();
  runtime.tick(200);
  assert.equal(runtime.elements.get('loading-progress').value, 99, '100% requires end of stream');
  download.close();
  assert.equal((await reader.read()).done, true);
  assert.match(runtime.elements.get('loading-step').textContent, /4\/5.*compilation/);
  assert.equal(runtime.elements.get('loading-detail').textContent, 'Downloaded 2.0 KiB');
  assert.equal(runtime.timers.size, 0);
  runtime.window.Module.monitorRunDependencies(0);
  assert.match(runtime.elements.get('loading-step').textContent, /5\/5.*Initializing/);
  runtime.window.Module.onRuntimeInitialized();
  assert.equal(runtime.elements.get('loading').style.display, 'none');
  assert.equal(runtime.window.fetch, runtime.originalFetch);
});

test('unknown or compressed resource lengths keep the byte count and speed without a false percentage', async () => {
  for (const headers of [{}, { 'Content-Encoding': 'gzip', 'Content-Length': '10' }]) {
    let download;
    const runtime = boot('http://localhost:8490/', {
      resource: async () => new Response(new ReadableStream({
        start(controller) { download = controller; },
      }), { headers }),
    });
    await runtime.done;
    const response = await runtime.window.fetch('/client.wasm');
    const reader = response.body.getReader();
    download.enqueue(new Uint8Array(1024));
    await reader.read();
    runtime.tick(200);
    assert.equal(runtime.elements.get('loading-progress').value, undefined);
    assert.equal(runtime.elements.get('loading-percent').textContent, '…');
    assert.equal(runtime.elements.get('loading-detail').textContent, '1.0 KiB');
    assert.equal(runtime.elements.get('loading-speed').textContent, '5.0 KiB/s');
    download.close();
    await reader.read();
    runtime.window.Module.onRuntimeInitialized();
    assert.equal(runtime.timers.size, 0);
  }
});

test('the loading monitor leaves unrelated requests untouched and preserves runtime callbacks', async () => {
  const calls = [];
  const originalResponse = new Response('unrelated');
  const module = {
    onRuntimeInitialized(...args) { calls.push(['initialized', this === module, ...args]); },
    monitorRunDependencies(...args) { calls.push(['dependencies', this === module, ...args]); },
    setStatus(...args) { calls.push(['status', this === module, ...args]); },
  };
  const input = new Request('http://example.test/client.wasm');
  const options = { cache: 'no-store' };
  const runtime = boot('http://localhost:8490/', {
    module,
    resource: async (request, init) => {
      assert.equal(request, input);
      assert.equal(init, options);
      return originalResponse;
    },
  });
  await runtime.done;
  assert.equal(await runtime.window.fetch(input, options), originalResponse);
  assert.equal(runtime.timers.size, 0);
  module.monitorRunDependencies(0);
  module.setStatus('Running...');
  module.onRuntimeInitialized('ready');
  assert.deepEqual(calls, [
    ['dependencies', true, 0], ['status', true, 'Running...'], ['initialized', true, 'ready'],
  ]);
  assert.equal(runtime.window.fetch, runtime.originalFetch);
});

test('resource and script failures show the existing error dialog and release the monitor', async () => {
  for (const resource of [
    async () => new Response('', { status: 503 }),
    async () => { throw new Error('offline'); },
  ]) {
    const runtime = boot('http://localhost:8490/', { resource });
    await runtime.done;
    await assert.rejects(runtime.window.fetch('/client.wasm'));
    assert.equal(runtime.elements.get('loading').style.display, 'none');
    assert.equal(runtime.elements.get('canvas').style.display, 'none');
    assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
    assert.equal(runtime.window.fetch, runtime.originalFetch);
    assert.equal(runtime.timers.size, 0);
  }
  const runtime = boot('http://localhost:8490/');
  await runtime.done;
  runtime.scripts[0].onerror();
  assert.match(runtime.elements.get('errorDialog').textContent, /Client could not load/);
  assert.equal(runtime.window.fetch, runtime.originalFetch);
});

test('a stream failure permits the original Wasm fallback to retry and cancellation releases the timer', async () => {
  let download;
  let cancelled;
  const runtime = boot('http://localhost:8490/', {
    resource: async () => new Response(new ReadableStream({
      start(controller) { download = controller; },
      cancel(reason) { cancelled = reason; },
    })),
  });
  await runtime.done;
  const failed = await runtime.window.fetch('/client.wasm');
  const reader = failed.body.getReader();
  download.error(new Error('interrupted'));
  await assert.rejects(reader.read(), /interrupted/);
  assert.match(runtime.elements.get('loading-step').textContent, /Retrying/);
  assert.equal(runtime.timers.size, 0);
  const retried = await runtime.window.fetch('/client.wasm');
  assert.equal(runtime.timers.size, 1);
  await retried.body.cancel('compile fallback');
  assert.equal(cancelled, 'compile fallback');
  assert.equal(runtime.timers.size, 0);
  runtime.window.Module.onAbort('cannot initialize');
  assert.equal(runtime.elements.get('errorDialog').style.display, 'block');
  assert.equal(runtime.window.fetch, runtime.originalFetch);
});

test('bootstrap exposes the complete policy catalog before client.js loads', async () => {
  const catalog = { schema: 'world.content-catalog/1', petals: [{ sid: 'future-petal' }], mobs: [] };
  const runtime = boot('http://localhost:8490/', {
    policy: async () => ({
      ok: true,
      json: async () => ({ allowGuests: true, cancelMarkConfinement: true, catalog }),
    }),
  });
  await runtime.done;
  assert.equal(runtime.scripts.length, 1);
  assert.equal(runtime.window.__worldPolicy?.cancelMarkConfinement, true);
  assert.equal(runtime.window.__worldPolicy?.catalog, catalog);
});

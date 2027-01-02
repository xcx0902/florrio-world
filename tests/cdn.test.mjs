import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { mkdtemp, readFile, rm } from 'node:fs/promises';
import http from 'node:http';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { gunzipSync } from 'node:zlib';
import test from 'node:test';
import vm from 'node:vm';
import { adaptClient } from '../tools/client/adapt.mjs';
import { exportCdn } from '../tools/client/export-cdn.mjs';
import { normalizeCdnPrefix } from '../tools/client/resources.mjs';
import { startWorldHost } from '../tools/client/serve.mjs';
import { installVersionWatcher } from '../tools/client/version-watcher.mjs';
import { accountFixture } from './account-fixture.mjs';

test('CDN prefixes retain subdirectories and reject ambiguous or executable URLs', async () => {
  assert.equal(normalizeCdnPrefix(undefined), undefined);
  assert.equal(
    normalizeCdnPrefix('https://static.example/game/v1'),
    'https://static.example/game/v1/',
  );
  assert.equal(normalizeCdnPrefix('http://[::1]:8080/v1/'), 'http://[::1]:8080/v1/');
  for (const cdn of [
    '',
    '/assets/',
    '//static.example/',
    'https:static.example',
    'file:///tmp/',
    'javascript:alert(1)',
    'https://user:password@static.example/',
    'https://static.example/?v=1',
    'https://static.example/#x',
    'https://static.example/?',
    'https://static.example/\n',
    "https://static.example/a'",
    'https://static.example/<script>',
  ]) {
    await assert.rejects(startWorldHost({ cdn }), /--cdn must be an absolute HTTP\(S\) URL/);
  }
});

test('CDN pages use the configured prefix while navigation, accounts and discovery stay local', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-cdn-http-'));
  const cdn = 'https://static.example/game/release-001/';
  let host;
  try {
    host = await startWorldHost({
      cdn: cdn.slice(0, -1),
      database: path.join(directory, 'guests.sqlite'),
    });
    assert.equal(host.cdn, cdn);
    for (const route of [
      '',
      'register',
      'admin',
      'mobs',
      'unique',
      'report-bug',
      'suggestions',
      'register/',
      'admin.html',
    ]) {
      const response = await fetch(host.url + route);
      assert.equal(response.status, 200);
      assert.match(response.headers.get('cache-control') ?? '', /no-store/);
      assert.match(response.headers.get('cache-control') ?? '', /no-cache/);
      const html = await response.text();
      assert.equal(Number(response.headers.get('content-length')), Buffer.byteLength(html));
      assert.ok(html.includes(`window.__worldCdn = ${JSON.stringify(cdn)}`));
      assert.ok(html.includes('data-version-watcher'));
      assert.ok(html.includes(host.clientVersion));
      for (const directive of [
        'script-src',
        'style-src',
        'img-src',
        'font-src',
        'connect-src',
        'manifest-src',
      ]) {
        const policy = response.headers
          .get('content-security-policy')
          .split(';')
          .find((part) => part.trim().startsWith(directive + ' '));
        assert.ok(policy.includes('https://static.example'), directive);
        if (directive === 'script-src') {
          assert.ok(policy.includes("'wasm-unsafe-eval'"), 'script-src keeps wasm-unsafe-eval');
          assert.ok(
            policy.includes("'unsafe-eval'"),
            'script-src includes unsafe-eval for legacy iOS Safari WebAssembly support',
          );
        }
      }
      for (const match of html.matchAll(/(?:src|href)="([^"]+)"/g)) {
        const url = match[1];
        if (/\.(?:js|css|png|json)(?:\?v=[0-9a-f]{12})?$/.test(url)) {
          assert.ok(url.startsWith(cdn), url);
          assert.match(url, /\?v=[0-9a-f]{12}$/, url);
        }
      }
      if (/type=["']module["']/.test(html)) {
        const mapMatch = html.match(/<script type="importmap">([\s\S]*?)<\/script>/);
        assert.ok(mapMatch, route + ' missing importmap');
        const map = JSON.parse(mapMatch[1]);
        assert.match(map.imports['/game-icons.js'], new RegExp(`^${cdn.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}game-icons\\.js\\?v=[0-9a-f]{12}$`));
        assert.equal(map.imports[cdn + 'game-icons.js'], map.imports['/game-icons.js']);
      }
      if (!route) {
        assert.match(html, new RegExp(`src="${cdn.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}catalog\\.js\\?v=[0-9a-f]{12}"`));
        assert.ok(html.indexOf('catalog.js') < html.indexOf('local.js'));
        assert.match(html, new RegExp(`src="${cdn.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}local\\.js\\?v=[0-9a-f]{12}"`));
        assert.ok(html.indexOf('local.js') < html.indexOf('bootstrap.js'));
        const window = {};
        const inline = [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map((match) => match[1]);
        // Recovery itself is exercised in cdn-fallback.test.mjs. Here verify
        // the injected prefix, asset version map, and locateFile contract.
        for (const source of inline)
          vm.runInNewContext(source.split('\n(function installCdnFallback')[0], {
            window,
            URL,
            document: { getElementById: () => ({}) },
          });
        assert.match(
          window.Module.locateFile('client.wasm'),
          new RegExp(`^${cdn.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}client\\.wasm\\?v=[0-9a-f]{12}$`),
        );
      } else {
        assert.ok(html.includes('href="/"'));
      }
    }
    const versionResponse = await fetch(host.url + 'world/client-version');
    assert.equal(versionResponse.status, 200);
    assert.match(versionResponse.headers.get('cache-control') ?? '', /no-store/);
    assert.deepEqual(await versionResponse.json(), { version: host.clientVersion });
    const policy = await fetch(host.url + 'world/accounts/policy');
    assert.equal(policy.status, 200);
    assert.equal(typeof (await policy.json()).allowGuests, 'boolean');
    const discovery = await fetch(host.url + 'world/discovery/server/world-map-0');
    assert.equal((await discovery.json()).id, 'world-map-0');
    const client = await fetch(host.url + 'client.js');
    assert.equal(await client.text(), adaptClient().source);
    for (const route of ['', 'register/', 'admin.html', 'mobs', 'unique', 'report-bug', 'suggestions']) {
      for (const options of [
        { suffix: '?other=1&__world_cdn=off' },
        { suffix: '', headers: { Cookie: 'other=1; world_cdn_fallback=1' } },
      ]) {
        const html = await (
          await fetch(host.url + route + options.suffix, {
            headers: options.headers,
          })
        ).text();
        assert.ok(!html.includes('window.__worldCdn ='), route);
        assert.ok(!html.includes(cdn), route);
        assert.match(html, /(?:src|href)="\/(?:bootstrap\.js|[^"/]+\.(?:js|css))\?v=[0-9a-f]{12}"/);
      }
    }
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('CDN export contains the complete public asset set and the same runtime transformations as the host', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-cdn-export-'));
  let host;
  try {
    const output = path.join(directory, 'upload');
    const bundle = await exportCdn({ output });
    assert.equal(bundle.client, 'adapted');
    assert.equal(bundle.headers['Access-Control-Allow-Origin'], '*');
    assert.equal(bundle.headers['Cache-Control'], 'public, max-age=0, must-revalidate');
    const files = new Map(bundle.files.map((file) => [file.path, file]));
    assert.equal(await readFile(path.join(output, 'client.js'), 'utf8'), adaptClient().source);
    assert.ok((await readFile(path.join(output, 'client.wasm'))).equals(adaptClient().wasm));
    assert.equal(files.get('client.wasm').contentType, 'application/wasm');
    for (const file of bundle.files) {
      assert.ok(!file.path.endsWith('.html') && !file.path.startsWith('world/'));
      const body = await readFile(path.join(output, file.path));
      assert.equal(body.length, file.bytes, file.path);
      assert.equal(createHash('sha256').update(body).digest('hex'), file.sha256, file.path);
    }
    const metadata = JSON.parse(await readFile(path.join(output, 'cdn-manifest.json'), 'utf8'));
    assert.deepEqual(metadata.files, bundle.files);
    assert.deepEqual(metadata.headers, bundle.headers);
    const headers = await readFile(path.join(output, '_headers'), 'utf8');
    assert.match(headers, /^\/\*\n(?:  [^\n]+\n)*  Cache-Control: public, max-age=0, must-revalidate\n/);
    assert.match(headers, /Content-Type: application\/wasm/);
    const app = JSON.parse(await readFile(path.join(output, 'manifest.json'), 'utf8'));
    for (const icon of app.icons) assert.ok(files.has(icon.src.replace(/^\.\//, '')));
    for (const name of ['register.css', 'report-bug.css', 'suggestions.css', 'game-icons.css']) {
      assert.match(await readFile(path.join(output, name), 'utf8'), /url\('\.\/Ubuntu-B.ttf'\)/);
    }
    host = await startWorldHost({ staticOnly: true });
    const html = await (await fetch(host.url)).text();
    assert.ok(!html.includes('__worldCdn =') && !html.includes('src="/local.js"'));
    for (const route of [
      '/catalog.js',
      '/local.js',
      '/bootstrap.js',
      '/admin-map.js',
      '/world-map.js',
      '/assets/catalog/manifest.json',
      '/static/tiles/tileset.tsj',
    ]) {
      const response = await fetch(new URL(route, host.url));
      assert.equal(response.status, 200, route);
      assert.deepEqual(
        Buffer.from(await response.arrayBuffer()),
        await readFile(path.join(output, route.slice(1))),
        route,
      );
    }
    for (const prefix of ['static/maps/', 'static/tiles/']) {
      const file = bundle.files.find(
        (file) => file.path.startsWith(prefix) && !file.path.endsWith('.tsj'),
      );
      const body = await readFile(path.join(output, file.path));
      const response = await fetch(host.url + file.path);
      assert.deepEqual(Buffer.from(await response.arrayBuffer()), body);
      if (prefix === 'static/maps/') {
        const map = JSON.parse(body);
        assert.ok(map.layers.every((layer) => layer.type === 'tilelayer' && layer.visible));
      } else {
        assert.match(body.toString(), /<svg xmlns="http:\/\/www.w3.org\/2000\/svg"/);
      }
    }
    const icons = JSON.parse(
      await readFile(path.join(output, 'assets/catalog/manifest.json'), 'utf8'),
    );
    for (const file of icons.files) assert.ok(files.has('assets/catalog/' + file.path), file.path);
    for (const file of host.manifest.files.filter((file) => file.serveAt)) {
      assert.ok(files.has(file.serveAt.slice(1)), file.serveAt);
    }
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('version watcher strips one-shot ?__v marker and reloads cleanly with loop protection', async () => {
  const storage = new Map();
  let serverVersion = 'v111111111111111';
  const createSession = (href) => {
    const reloads = [];
    const replaces = [];
    const replacedStates = [];
    const window = {
      location: {
        href,
        reload() { reloads.push(true); },
        replace(next) { replaces.push(next); },
      },
      history: {
        replaceState(_s, _t, next) { replacedStates.push(next); },
      },
      sessionStorage: {
        getItem: (k) => (storage.has(k) ? storage.get(k) : null),
        setItem: (k, v) => storage.set(k, String(v)),
      },
      document: {
        visibilityState: 'visible',
        addEventListener() {},
      },
      addEventListener() {},
      setInterval() { return 1; },
      async fetch(url) {
        assert.equal(url, '/world/client-version');
        return { ok: true, json: async () => ({ version: serverVersion }) };
      },
    };
    vm.runInNewContext(`(${installVersionWatcher.toString()})("v111111111111111")`, {
      window,
      URL,
      Date,
    });
    return { window, reloads, replaces, replacedStates };
  };

  // Boot with ?__v strips only __v while preserving other params & hash.
  const boot = createSession('https://game.example/?other=1&__v=v222#top');
  assert.deepEqual(boot.replacedStates, ['/?other=1#top']);
  assert.equal(await boot.window.__worldCheckClientVersion('poll'), false);
  assert.equal(boot.reloads.length, 0);

  // Version changes -> 1st mismatch performs plain location.reload().
  serverVersion = 'v222222222222222';
  assert.equal(await boot.window.__worldCheckClientVersion('poll'), true);
  assert.equal(boot.reloads.length, 1);
  assert.equal(boot.reloads.length + boot.replaces.length, 1);

  // If browser still gets old version within 60s -> 2nd mismatch uses ?__v cache-busting replace().
  const second = createSession('https://game.example/?other=1#top');
  assert.equal(await second.window.__worldCheckClientVersion('reconnect'), true);
  assert.equal(second.reloads.length, 0);
  assert.deepEqual(second.replaces, ['https://game.example/?other=1&__v=v222222222222222#top']);

  // 3rd mismatch for the same version within 5m is suppressed by the reload-loop cap.
  const third = createSession('https://game.example/?other=1#top');
  assert.equal(await third.window.__worldCheckClientVersion('poll'), true);
  assert.equal(third.reloads.length, 0);
  assert.equal(third.replaces.length, 0);
});

test('scheduled restart (exit code 42) reloads client assets, updates /world/client-version and CDN ?v= hashes, and stays resilient to reload errors', { timeout: 30000 }, async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-cdn-restart-'));
  const database = path.join(directory, 'guests.sqlite');
  const cdn = 'https://static.example/game/';
  let loadCalls = 0;
  let initialVersion = '';
  const updatedLocalHash = 'feedface1234';
  const updatedClientVersion = 'a1b2c3d4e5f60708';
  let host;
  try {
    host = await startWorldHost({
      cdn,
      database,
      loadAssets: async (defaultLoad) => {
        loadCalls += 1;
        if (loadCalls === 3) {
          throw new Error('simulated transient asset read failure');
        }
        const base = await defaultLoad();
        if (loadCalls === 1) {
          initialVersion = base.clientVersion;
          return base;
        }
        const nextAssetVersions = new Map(base.assetVersions);
        nextAssetVersions.set('/local.js', updatedLocalHash);
        return {
          ...base,
          assetVersions: nextAssetVersions,
          clientVersion: updatedClientVersion,
        };
      },
    });
    assert.equal(loadCalls, 1);
    assert.equal(host.clientVersion, initialVersion);
    assert.deepEqual(await (await fetch(host.url + 'world/client-version')).json(), {
      version: initialVersion,
    });

    // Verify /world/accounts/policy returns cached gzip + ETag and honors If-None-Match (304).
    const rawPolicyReq = (headers = {}) =>
      new Promise((resolve, reject) => {
        const req = http.get(host.url + 'world/accounts/policy', { headers }, (res) => {
          const chunks = [];
          res.on('data', (chunk) => chunks.push(chunk));
          res.on('end', () =>
            resolve({ status: res.statusCode, headers: res.headers, body: Buffer.concat(chunks) }),
          );
        });
        req.on('error', reject);
      });
    const gzPolicy = await rawPolicyReq({ 'Accept-Encoding': 'gzip' });
    assert.equal(gzPolicy.status, 200);
    assert.equal(gzPolicy.headers['content-encoding'], 'gzip');
    assert.ok(gzPolicy.headers.etag, 'Expected ETag on /world/accounts/policy');
    const plainPolicy = gunzipSync(gzPolicy.body);
    assert.equal(typeof JSON.parse(plainPolicy.toString('utf8')).allowGuests, 'boolean');
    const notModifiedPolicy = await rawPolicyReq({
      'Accept-Encoding': 'gzip',
      'If-None-Match': gzPolicy.headers.etag,
    });
    assert.equal(notModifiedPolicy.status, 304);
    assert.equal(notModifiedPolicy.body.length, 0);

    // Verify origin static assets (/client.wasm and /local.js) serve cached gzip when accepted
    // and raw uncompressed bytes when not accepted.
    const rawStaticReq = (routePath, headers = {}) =>
      new Promise((resolve, reject) => {
        const req = http.get(host.url + routePath, { headers }, (res) => {
          const chunks = [];
          res.on('data', (chunk) => chunks.push(chunk));
          res.on('end', () =>
            resolve({ status: res.statusCode, headers: res.headers, body: Buffer.concat(chunks) }),
          );
        });
        req.on('error', reject);
      });
    const plainWasm = await rawStaticReq('client.wasm', { 'Accept-Encoding': 'identity' });
    const gzWasm = await rawStaticReq('client.wasm', { 'Accept-Encoding': 'gzip' });
    assert.equal(plainWasm.status, 200);
    assert.equal(plainWasm.headers['content-encoding'], undefined);
    assert.equal(plainWasm.headers.vary, 'Accept-Encoding');
    assert.equal(gzWasm.status, 200);
    assert.equal(gzWasm.headers['content-encoding'], 'gzip');
    assert.equal(gzWasm.headers.vary, 'Accept-Encoding');
    assert.ok(gzWasm.body.length < plainWasm.body.length * 0.5, 'Expected /client.wasm gzip to save >50%');
    assert.deepEqual(gunzipSync(gzWasm.body), plainWasm.body);

    const plainLocal = await rawStaticReq('local.js', { 'Accept-Encoding': 'identity' });
    const gzLocal = await rawStaticReq('local.js', { 'Accept-Encoding': 'gzip' });
    assert.equal(gzLocal.status, 200);
    assert.equal(gzLocal.headers['content-encoding'], 'gzip');
    assert.ok(gzLocal.body.length < plainLocal.body.length * 0.5, 'Expected /local.js gzip to save >50%');
    assert.deepEqual(gunzipSync(gzLocal.body), plainLocal.body);

    // Promote an admin user and trigger a real scheduled restart (exit code 42).
    const admin = await accountFixture(database, 'RestartAdmin', 'test-password', 200);
    execFileSync(
      'python3',
      [
        '-c',
        'import sqlite3,sys\nwith sqlite3.connect(sys.argv[1]) as db:\n db.execute("UPDATE guests SET is_admin=1 WHERE token=?", (sys.argv[2],))\n',
        database,
        admin.token,
      ],
      { encoding: 'utf8' },
    );

    // Verify /world/admin/server/update/* enforces authoritative Admin authentication.
    assert.equal((await fetch(host.url + 'world/admin/server/update/status')).status, 401);
    const regular = await accountFixture(database, 'RegularUser', 'test-password', 200);
    assert.equal(
      (await fetch(host.url + 'world/admin/server/update/status', {
        headers: { Authorization: 'Bearer ' + regular.token },
      })).status,
      403,
    );
    const adminStatus = await fetch(host.url + 'world/admin/server/update/status', {
      headers: { Authorization: 'Bearer ' + admin.token },
    });
    assert.equal(adminStatus.status, 200);
    assert.equal((await adminStatus.json()).phase, 'idle');

    const triggerRestart = async (reason) => {
      const res = await fetch(host.url + 'world/admin/server/restart', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
          Authorization: 'Bearer ' + admin.token,
        },
        body: JSON.stringify({ delaySeconds: 0, reason }),
      });
      assert.equal(res.status, 200);
    };

    const waitHealthy = async (expectedCalls) => {
      const deadline = Date.now() + 12000;
      await new Promise((r) => setTimeout(r, 250));
      while (Date.now() < deadline) {
        if (loadCalls >= expectedCalls) {
          try {
            const st = await fetch(host.url + 'world/admin/server/status', {
              headers: { Authorization: 'Bearer ' + admin.token },
            });
            if (st.status === 200) {
              const body = await st.json();
              if (body.scheduled === null) return;
            }
          } catch {
            /* backend restarting */
          }
        }
        await new Promise((r) => setTimeout(r, 120));
      }
      assert.fail(`Expected scheduled restart #${expectedCalls - 1} to complete and respawn world_host`);
    };

    // Restart #1: succeeds, reloads real disk assets via defaultLoad() fast-path, and updates version + ?v= hash.
    await triggerRestart('reload-assets-check');
    await waitHealthy(2);
    assert.equal(loadCalls, 2);
    assert.equal(host.clientVersion, updatedClientVersion);
    assert.deepEqual(await (await fetch(host.url + 'world/client-version')).json(), {
      version: updatedClientVersion,
    });
    const html = await (await fetch(host.url)).text();
    assert.ok(html.includes(`src="${cdn}local.js?v=${updatedLocalHash}"`), 'Expected updated local.js?v= hash in HTML');
    assert.ok(html.includes(updatedClientVersion), 'Expected updated clientVersion in version watcher');

    // Restart #2: transient reload error must NOT block world_host respawn or corrupt the last good version.
    await triggerRestart('reload-error-resilience');
    await waitHealthy(3);
    assert.equal(loadCalls, 3);
    assert.equal(host.clientVersion, updatedClientVersion);
    assert.deepEqual(await (await fetch(host.url + 'world/client-version')).json(), {
      version: updatedClientVersion,
    });
    assert.ok(
      host.nativeLog.includes('Client asset reload failed on scheduled restart: simulated transient asset read failure'),
      'Expected reload error to be recorded in nativeLog',
    );
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

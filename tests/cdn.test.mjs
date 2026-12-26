import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtemp, readFile, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import path from 'node:path';
import test from 'node:test';
import vm from 'node:vm';
import { adaptClient } from '../tools/client/adapt.mjs';
import { exportCdn } from '../tools/client/export-cdn.mjs';
import { normalizeCdnPrefix } from '../tools/client/resources.mjs';
import { startWorldHost } from '../tools/client/serve.mjs';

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
      'register/',
      'admin.html',
    ]) {
      const response = await fetch(host.url + route);
      assert.equal(response.status, 200);
      const html = await response.text();
      assert.equal(Number(response.headers.get('content-length')), Buffer.byteLength(html));
      assert.ok(html.includes(`window.__worldCdn = ${JSON.stringify(cdn)}`));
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
      }
      for (const match of html.matchAll(/(?:src|href)="([^"]+)"/g)) {
        if (/\.(?:js|css|png|json)$/.test(match[1])) assert.ok(match[1].startsWith(cdn), match[1]);
      }
      if (!route) {
        assert.ok(html.includes(`src="${cdn}catalog.js"`));
        assert.ok(html.indexOf('catalog.js') < html.indexOf('local.js'));
        assert.ok(html.includes(`src="${cdn}local.js"`));
        assert.ok(html.indexOf('local.js') < html.indexOf('bootstrap.js'));
        const window = {};
        const inline = [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map((match) => match[1]);
        // Recovery itself is exercised in cdn-fallback.test.mjs. Here verify
        // the injected prefix and the original shell's locateFile contract.
        for (const source of inline)
          vm.runInNewContext(source.split('\n(function installCdnFallback')[0], {
            window,
            URL,
            document: { getElementById: () => ({}) },
          });
        assert.equal(window.Module.locateFile('client.wasm'), cdn + 'client.wasm');
      } else {
        assert.ok(html.includes('href="/"'));
      }
    }
    const policy = await fetch(host.url + 'world/accounts/policy');
    assert.equal(policy.status, 200);
    assert.equal(typeof (await policy.json()).allowGuests, 'boolean');
    const discovery = await fetch(host.url + 'world/discovery/server/world-map-0');
    assert.equal((await discovery.json()).id, 'world-map-0');
    const client = await fetch(host.url + 'client.js');
    assert.equal(await client.text(), adaptClient().source);
    for (const route of ['', 'register/', 'admin.html', 'mobs', 'unique', 'report-bug']) {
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
        assert.match(html, /(?:src|href)="\/(?:bootstrap\.js|[^"/]+\.(?:js|css))"/);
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
    for (const name of ['register.css', 'report-bug.css', 'game-icons.css']) {
      assert.match(await readFile(path.join(output, name), 'utf8'), /url\('\.\/Ubuntu-B.ttf'\)/);
    }
    host = await startWorldHost({ staticOnly: true });
    const html = await (await fetch(host.url)).text();
    assert.ok(!html.includes('__worldCdn =') && !html.includes('src="/local.js"'));
    for (const route of [
      '/client.wasm',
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

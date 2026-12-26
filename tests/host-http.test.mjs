import assert from 'node:assert/strict';
import test from 'node:test';
import net from 'node:net';
import path from 'node:path';
import { mkdtemp, readFile, rm } from 'node:fs/promises';
import { cpus, machine, release, tmpdir, type, version } from 'node:os';
import { createHash } from 'node:crypto';
import { spawnSync } from 'node:child_process';
import { setTimeout as delay } from 'node:timers/promises';
import { resolveCatalogPath, resolveCliCatalog, startWorldHost } from '../tools/client/serve.mjs';
import { root } from '../tools/client/verify.mjs';

test('health exposes embedded build source hashes and the current runtime and CPU', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-health-'));
  let host;
  try {
    host = await startWorldHost({ database: path.join(directory, 'guests.sqlite') });
    const response = await fetch(host.url + 'world/health');
    assert.equal(response.status, 200);
    assert.equal(response.headers.get('cache-control'), 'no-store');
    const health = await response.json();
    assert.equal(health.catalog.sha256, createHash('sha256')
      .update(await readFile(path.join(root, 'data/catalog/catalog.json'))).digest('hex'));
    assert.match(health.buildTime, /^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z$/);
    assert.ok(Number.isFinite(Date.parse(health.buildTime)));
    assert.ok(health.buildType.length > 0);
    assert.ok(health.compiler.length > 0);
    for (const source of [
      'CMakeLists.txt',
      'cmake/BuildIdentity.cmake',
      'cmake/GenerateBuildIdentity.cmake',
      'cmake/dependencies.lock.json',
      'server/app/startup.cpp',
      'server/catalog/build_info.hpp',
      'server/net/host.cpp',
    ]) {
      assert.ok(Object.hasOwn(health.sourceSha256, source), source);
    }
    const sources = Object.keys(health.sourceSha256);
    assert.deepEqual(sources, [...sources].sort());
    for (const [source, digest] of Object.entries(health.sourceSha256)) {
      assert.equal(path.isAbsolute(source), false);
      assert.match(digest, /^[a-f0-9]{64}$/);
      assert.equal(
        digest,
        createHash('sha256')
          .update(await readFile(path.join(root, source)))
          .digest('hex'),
        source,
      );
    }
    assert.deepEqual(health.environment, {
      os: type(),
      osRelease: release(),
      osVersion: version(),
      architecture: machine(),
    });
    assert.ok(health.cpu.model.length > 0);
    assert.equal(health.cpu.logicalCores, cpus().length);
    assert.equal(health.worldThreads, Math.max(1, Math.min(64, cpus().length)));
    // The first HTTP request can arrive before or after Garden's initial
    // population has crossed the threshold for same-map simulation helpers.
    assert.ok(Number.isInteger(health.worldWorkerThreads));
    assert.ok(health.worldWorkerThreads >= 0 && health.worldWorkerThreads <= health.worldThreads);
    if (process.platform === 'darwin') {
      assert.equal(health.cpu.model, cpus()[0].model);
      assert.ok(health.cpu.physicalCores > 0);
    }
    if (health.cpu.physicalCores !== null) {
      assert.ok(health.cpu.physicalCores > 0);
      assert.ok(health.cpu.physicalCores <= health.cpu.logicalCores);
    }
    let sampled = health;
    const deadline = Date.now() + 6000;
    while (sampled.cpu.usagePercent === null && Date.now() < deadline) {
      await delay(100);
      sampled = await (await fetch(host.url + 'world/health')).json();
    }
    const checkPercent = (value) => {
      assert.equal(typeof value, 'number');
      assert.ok(Number.isFinite(value) && value >= 0 && value <= 100, String(value));
    };
    checkPercent(sampled.cpu.usagePercent);
    if (health.worldThreads > 1) {
      assert.ok(sampled.worldWorkerThreads > 0 && sampled.worldWorkerThreads <= health.worldThreads);
    }
    assert.ok(sampled.cpu.sampleWindowMs > 0);
    assert.ok(sampled.cpu.sampleAgeMs >= 0 && sampled.cpu.sampleAgeMs < 6000);
    assert.equal(sampled.cpu.cores.length, cpus().length);
    assert.equal(new Set(sampled.cpu.cores.map((core) => core.id)).size, cpus().length);
    for (const core of sampled.cpu.cores) {
      assert.ok(Number.isInteger(core.id) && core.id >= 0);
      checkPercent(core.usagePercent);
    }
    assert.equal(sampled.buildTime, health.buildTime);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('health reports effective world thread overrides and actual worker counts', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-health-threads-'));
  try {
    for (const worldThreads of [1, 3]) {
      const host = await startWorldHost({
        database: path.join(directory, `${worldThreads}.sqlite`),
        worldThreads,
      });
      try {
        const response = await fetch(host.url + 'world/health');
        assert.equal(response.status, 200);
        let health = await response.json();
        assert.equal(health.worldThreads, worldThreads);
        const deadline = Date.now() + 5000;
        while (health.cpu.usagePercent === null && Date.now() < deadline) {
          await delay(100);
          health = await (await fetch(host.url + 'world/health')).json();
        }
        assert.equal(health.worldWorkerThreads, worldThreads === 1 ? 0 : 3,
          'populated Garden can use helpers up to the configured limit');
      } finally {
        await host.close();
      }
    }
  } finally {
    await rm(directory, { recursive: true, force: true });
  }
});

for (const name of ['catalog', 'summon-buff', 'balance']) {
  test(`World policy returns the entire selected ${name} catalog`, async () => {
    const directory = await mkdtemp(path.join(tmpdir(), 'world-catalog-'));
    const catalog = path.join(root, `data/catalog/${name}.json`);
    let host;
    try {
      host = await startWorldHost({ database: path.join(directory, 'guests.sqlite'), catalog });
      const response = await fetch(host.url + 'world/health');
      assert.equal(response.status, 200);
      const health = await response.json();
      assert.equal(health.catalog.sha256,
        createHash('sha256').update(await readFile(catalog)).digest('hex'));
      const policy = await fetch(host.url + 'world/accounts/policy');
      assert.equal(policy.status, 200);
      assert.equal(policy.headers.get('cache-control'), 'no-store');
      assert.deepEqual(await policy.json(), {
        allowGuests: true,
        cancelMarkConfinement: false,
        catalog: JSON.parse(await readFile(catalog, 'utf8')),
      });
    } finally {
      await host?.close();
      await rm(directory, { recursive: true, force: true });
    }
  });
}

test('catalog overrides reject invalid paths and cannot change Rift', async () => {
  for (const catalog of ['', ' ', null, 1]) {
    await assert.rejects(startWorldHost({ catalog }), /--catalog requires a non-empty path/);
  }
  const catalog = path.join(root, 'data/catalog/summon-buff.json');
  await assert.rejects(startWorldHost({ rift: true, catalog }),
    /--catalog cannot be used with --rift/);
  const rejected = spawnSync(path.join(root, 'build/world/native/world_host'),
    ['--rift', '--catalog', catalog], { encoding: 'utf8', timeout: 3000 });
  assert.equal(rejected.status, 1);
  assert.equal(rejected.stdout, '');
  assert.match(rejected.stderr, /--catalog cannot be used with --rift/);
});

test('catalog shorthand and WORLD_CATALOG CLI environment resolution', async () => {
  assert.equal(resolveCatalogPath(undefined), undefined);
  assert.equal(resolveCatalogPath('default'), path.join(root, 'data/catalog/catalog.json'));
  assert.equal(resolveCatalogPath('catalog'), path.join(root, 'data/catalog/catalog.json'));
  assert.equal(resolveCatalogPath('balance'), path.join(root, 'data/catalog/balance.json'));
  assert.equal(resolveCatalogPath('summon-buff'), path.join(root, 'data/catalog/summon-buff.json'));
  assert.equal(resolveCatalogPath('custom/path.json'), 'custom/path.json');
  assert.throws(() => resolveCatalogPath('   '), /--catalog requires a non-empty path/);

  assert.equal(resolveCliCatalog(undefined, { env: {} }), undefined);
  assert.equal(resolveCliCatalog(undefined, { env: { WORLD_CATALOG: '   ' } }), undefined);
  assert.equal(resolveCliCatalog(undefined, { env: { WORLD_CATALOG: 'balance' } }), 'balance');
  assert.equal(
    resolveCliCatalog('summon-buff', { env: { WORLD_CATALOG: 'balance' } }),
    'summon-buff',
  );
  assert.equal(
    resolveCliCatalog(undefined, { rift: true, env: { WORLD_CATALOG: 'balance' } }),
    undefined,
  );
  assert.equal(
    resolveCliCatalog('balance', { rift: true, env: {} }),
    'balance',
  );

  const directory = await mkdtemp(path.join(tmpdir(), 'world-catalog-balance-'));
  let host;
  try {
    const balanceFile = path.join(root, 'data/catalog/balance.json');
    host = await startWorldHost({
      database: path.join(directory, 'guests.sqlite'),
      catalog: resolveCliCatalog(undefined, { env: { WORLD_CATALOG: 'balance' } }),
    });
    assert.equal(host.catalog, balanceFile);
    const health = await (await fetch(host.url + 'world/health')).json();
    assert.equal(
      health.catalog.sha256,
      createHash('sha256').update(await readFile(balanceFile)).digest('hex'),
    );
    const policy = await (await fetch(host.url + 'world/accounts/policy')).json();
    const mark = policy.catalog.petals.find((p) => p.sid === 'mark');
    assert.equal(mark.rarities[8].derived.attributes.lock_in_hel, 300);
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});

test('World simulation thread limits reject invalid values before starting a host', async () => {
  for (const worldThreads of [-1, 65, 1.5, NaN, '4']) {
    await assert.rejects(startWorldHost({ worldThreads }), /World threads must be in 0\.\.64/);
  }
});

test('World tick/publish pipeline options reject invalid values before starting a host', async () => {
  for (const tickPublishPipeline of [true, false, 0, null, 'auto', 'ON']) {
    await assert.rejects(startWorldHost({ tickPublishPipeline }), /pipeline must be on or off/);
  }
});

test('World runtime cadences reject invalid values before starting a host', async () => {
  for (const option of ['tickMs', 'publishMs']) {
    for (const value of [0, -1, 1.5, 86_400_001, NaN, Infinity, '30', null]) {
      await assert.rejects(
        startWorldHost({ [option]: value }),
        /must be a whole millisecond value in 1\.\.86400000/,
      );
    }
  }
});

test('native host validates runtime cadence arguments before startup', () => {
  for (const option of ['--tick-ms', '--publish-ms']) {
    for (const value of ['0', '-1', '1.5', '86400001', '30ms', '99999999999999999999']) {
      const result = spawnSync(path.join(root, 'build/world/native/world_host'), [option, value], {
        encoding: 'utf8',
        timeout: 3000,
      });
      assert.equal(result.status, 1, `${option} ${value}: ${result.stderr}`);
      assert.equal(result.stdout, '');
      assert.match(result.stderr, /must be a whole millisecond value in 1\.\.86400000/);
    }
  }
});

function maskedFrame(opcode, bytes = Buffer.alloc(0)) {
  assert.ok(bytes.length < 126);
  const key = Buffer.from([0x41, 0x23, 0x85, 0x67]);
  const body = Buffer.from(bytes);
  for (let i = 0; i < body.length; ++i) body[i] ^= key[i & 3];
  return Buffer.concat([Buffer.from([0x80 | opcode, 0x80 | bytes.length]), key, body]);
}

function rawSocket(
  url,
  {
    origin = new URL(url).origin,
    authority = new URL(url).host,
    route = '/world/socket/world-latency',
    early,
  } = {},
) {
  const parsed = new URL(url);
  const hostname =
    parsed.hostname === 'localhost' ? '127.0.0.1' : parsed.hostname.replace(/^\[|\]$/g, '');
  const socket = net.connect(Number(parsed.port), hostname);
  const packets = [];
  let pending = Buffer.alloc(0),
    upgraded = false,
    waiter;
  function emit(packet) {
    packets.push(packet);
    waiter?.();
  }
  socket.on('error', (error) => emit({ error }));
  socket.on('close', () => emit({ ended: true }));
  socket.on('data', (chunk) => {
    pending = Buffer.concat([pending, chunk]);
    if (!upgraded) {
      const boundary = pending.indexOf('\r\n\r\n');
      if (boundary < 0) return;
      const header = pending.subarray(0, boundary).toString();
      pending = pending.subarray(boundary + 4);
      const status = Number(/^HTTP\/1.1 (\d+)/.exec(header)?.[1]);
      emit({ status, header });
      if (status !== 101) return;
      upgraded = true;
    }
    while (pending.length >= 2) {
      const opcode = pending[0] & 15;
      let size = pending[1] & 127,
        offset = 2;
      if (size === 126) {
        if (pending.length < 4) return;
        size = pending.readUInt16BE(2);
        offset = 4;
      }
      assert.notEqual(size, 127, 'Unexpected huge server frame');
      assert.equal(pending[1] & 128, 0, 'Server frames must be unmasked');
      if (pending.length < offset + size) return;
      const bytes = Buffer.from(pending.subarray(offset, offset + size));
      pending = pending.subarray(offset + size);
      emit({ opcode, bytes });
    }
  });
  socket.once('connect', () => {
    const request = Buffer.from(
      `GET ${route} HTTP/1.1\r\nHost: ${authority}\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\nOrigin: ${origin}\r\n\r\n`,
    );
    socket.write(early ? Buffer.concat([request, early]) : request);
  });
  return {
    socket,
    send(opcode, bytes) {
      socket.write(maskedFrame(opcode, bytes));
    },
    async next() {
      if (packets.length) return packets.shift();
      await new Promise((resolve, reject) => {
        const timeout = setTimeout(() => {
          waiter = undefined;
          reject(new Error('Socket fixture timed out'));
        }, 3000);
        waiter = () => {
          clearTimeout(timeout);
          waiter = undefined;
          resolve();
        };
      });
      const packet = packets.shift();
      if (packet.error) throw packet.error;
      return packet;
    },
    close() {
      socket.destroy();
    },
  };
}

test('client.wasm caches by content identity and revalidates without a download', async () => {
  const host = await startWorldHost({ staticOnly: true });
  try {
    const original = host.manifest.files.find((file) => file.serveAt === '/client.wasm');
    const wasm = await fetch(host.url + 'client.wasm');
    assert.equal(wasm.status, 200);
    assert.equal(wasm.headers.get('content-type'), 'application/wasm');
    assert.equal(wasm.headers.get('content-length'), String(original.bytes));
    const policy = wasm.headers.get('cache-control');
    assert.equal(policy, 'public, max-age=0, must-revalidate');
    const etag = wasm.headers.get('etag');
    assert.equal(etag, `"${original.sha256}"`);
    assert.equal(
      createHash('sha256')
        .update(Buffer.from(await wasm.arrayBuffer()))
        .digest('hex'),
      original.sha256,
    );
    for (const method of ['GET', 'HEAD']) {
      for (const validator of [etag, `W/${etag}`, `"old-build", W/${etag}`, '*']) {
        const cached = await fetch(host.url + 'client.wasm', {
          method,
          headers: { 'If-None-Match': validator },
        });
        assert.equal(cached.status, 304);
        assert.equal(cached.headers.get('etag'), etag);
        assert.equal(cached.headers.get('cache-control'), policy);
        assert.equal((await cached.arrayBuffer()).byteLength, 0);
      }
    }
    const outdated = await fetch(host.url + 'client.wasm', {
      headers: { 'If-None-Match': '"old-build"' },
    });
    assert.equal(outdated.status, 200);
    assert.equal(outdated.headers.get('etag'), etag);
    assert.equal(
      createHash('sha256')
        .update(Buffer.from(await outdated.arrayBuffer()))
        .digest('hex'),
      original.sha256,
    );
    for (const route of ['', 'client.js', 'bootstrap.js']) {
      const response = await fetch(host.url + route, {
        headers: { 'If-None-Match': '*' },
      });
      assert.equal(response.status, 200);
      assert.equal(response.headers.get('cache-control'), 'no-store');
      await response.arrayBuffer();
    }
  } finally {
    await host.close();
  }
});

test('World resource host and native socket boundaries', { timeout: 30000 }, async (t) => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-host-test-'));
  const hosts = [];
  try {
    await t.test('static resources use original identities and correct MIME', async () => {
      const host = await startWorldHost({ staticOnly: true });
      hosts.push(host);
      const html = await fetch(host.url);
      assert.equal(html.status, 200);
      assert.match(html.headers.get('content-security-policy'), /connect-src 'self'/);
      assert.ok(!(await html.text()).includes('<script src="/local.js">'));
      const original = host.manifest.files.find((file) => file.serveAt === '/client.js');
      const js = await fetch(host.url + 'client.js');
      assert.equal(
        createHash('sha256')
          .update(Buffer.from(await js.arrayBuffer()))
          .digest('hex'),
        original.sha256,
      );
      const wasm = await fetch(host.url + 'client.wasm', { method: 'HEAD' });
      assert.equal(wasm.headers.get('content-type'), 'application/wasm');
      assert.equal((await wasm.arrayBuffer()).byteLength, 0);
      assert.equal((await fetch(host.url + 'unknown')).status, 404);
      assert.equal((await fetch(host.url, { method: 'POST' })).status, 405);
      const socket = rawSocket(host.url);
      try {
        assert.equal((await socket.next()).status, 503);
      } finally {
        socket.close();
      }
      await Promise.all([host.close(), host.close()]);
    });
    const host = await startWorldHost({ database: path.join(directory, 'production.sqlite') });
    hosts.push(host);
    await t.test('TCP resets during upgrades leave other sockets usable', async () => {
      const survivor = rawSocket(host.url);
      try {
        assert.equal((await survivor.next()).status, 101);
        for (const [options, status] of [
          [{}, 101],
          [{ route: '/world/socket/world-map-0' }, 101],
          [{ origin: 'http://invalid' }, 403],
          [{ route: '/missing' }, 404],
        ]) {
          const peer = rawSocket(host.url, options);
          assert.equal((await peer.next()).status, status);
          peer.socket.resetAndDestroy();
        }
        survivor.send(2, Buffer.from([0]));
        assert.deepEqual(await survivor.next(), { opcode: 2, bytes: Buffer.from([0]) });
        assert.equal((await fetch(host.url + 'world/health')).status, 200);
      } finally {
        survivor.close();
      }
    });
    await t.test('simulation and publishing default to 30 ms', () => {
      const startup = JSON.parse(
        host.nativeLog.split('\n').find((line) => line.startsWith('{"event":"startup"')),
      );
      assert.equal(startup.simulation.stepMs, 30);
      assert.equal(startup.simulation.publishMs, 30);
    });
    await t.test(
      'runtime cadence overrides are forwarded independently to the native host',
      async () => {
        for (const options of [{ tickMs: 20 }, { publishMs: 45 }, { tickMs: 20, publishMs: 50 }]) {
          const configured = await startWorldHost({
            database: path.join(directory, 'cadence.sqlite'),
            ...options,
          });
          hosts.push(configured);
          try {
            const startup = JSON.parse(
              configured.nativeLog
                .split('\n')
                .find((line) => line.startsWith('{"event":"startup"')),
            );
            assert.equal(startup.simulation.stepMs, options.tickMs ?? 30);
            assert.equal(startup.simulation.publishMs, options.publishMs ?? 30);
          } finally {
            await configured.close();
          }
        }
      },
    );
    await t.test(
      'IP aliases retain discovery, health and same-origin WebSocket access',
      async () => {
        const ipUrl = host.url.replace('localhost', '127.0.0.1');
        assert.equal((await fetch(ipUrl + 'world/health')).status, 200);
        const socket = rawSocket(ipUrl, { early: maskedFrame(2, Buffer.from([0])) });
        try {
          assert.equal((await socket.next()).status, 101);
          assert.deepEqual(await socket.next(), { opcode: 2, bytes: Buffer.from([0]) });
        } finally {
          socket.close();
        }
        const mixedOrigin = rawSocket(ipUrl, { origin: new URL(host.url).origin });
        try {
          assert.equal((await mixedOrigin.next()).status, 403);
        } finally {
          mixedOrigin.close();
        }
      },
    );
    await t.test(
      'wildcard and IPv6 listening addresses serve the same client and sockets',
      async () => {
        for (const address of ['0.0.0.0', '::1']) {
          const network = await startWorldHost({
            host: address,
            database: path.join(directory, address === '::1' ? 'ipv6.sqlite' : 'wildcard.sqlite'),
          });
          hosts.push(network);
          const url = network.url.replace('localhost', '127.0.0.1');
          assert.equal(network.host, address);
          if (address === '::1') assert.equal(new URL(url).hostname, '[::1]');
          assert.equal((await fetch(url)).status, 200);
          assert.equal((await fetch(url + 'world/health')).status, 200);
          assert.equal((await fetch(url + 'world/discovery/server/world-map-0')).status, 200);
          const socket = rawSocket(url, { early: maskedFrame(2, Buffer.from([0])) });
          try {
            assert.equal((await socket.next()).status, 101);
            assert.deepEqual(await socket.next(), { opcode: 2, bytes: Buffer.from([0]) });
          } finally {
            socket.close();
          }
          await network.close();
        }
        await assert.rejects(startWorldHost({ host: '192.168.1.999' }), /Invalid World host/);
        await assert.rejects(startWorldHost({ host: '/tmp/world.sock' }), /Invalid World host/);
      },
    );
    await t.test('local discovery and production routes are explicit', async () => {
      const page = await (await fetch(host.url)).text();
      assert.ok(page.indexOf('/local.js') < page.indexOf('/bootstrap.js'));
      const js = await fetch(host.url + 'client.js');
      assert.equal(
        createHash('sha256')
          .update(Buffer.from(await js.arrayBuffer()))
          .digest('hex'),
        host.adaptation.derived.sha256,
      );
      const discovery = await (
        await fetch(host.url + 'world/discovery/endpoint/florrio-map-0-green/findEach/')
      ).json();
      assert.deepEqual(
        Object.values(discovery.servers).map((item) => item.id),
        ['world-map-0', 'world-map-0', 'world-map-0'],
      );
      assert.equal((await fetch(host.url + 'world/health')).status, 200);
      assert.equal((await fetch(host.url + 'world/test/state')).status, 404);
      assert.equal(
        (await fetch(host.url + 'world/test/disconnect', { method: 'POST' })).status,
        404,
      );
      assert.equal(
        (await fetch(host.url + 'world/test/expire-sessions', { method: 'POST' })).status,
        404,
      );
      assert.equal(
        (await fetch(host.url + 'world/test/projection?step=delta', { method: 'POST' })).status,
        405,
      );
      assert.equal((await fetch(host.url + 'world/test/notice', { method: 'POST' })).status, 404);
      assert.equal((await fetch(host.url + 'world/discovery/server/unknown')).status, 404);
      const forbidden = rawSocket(host.url, { origin: 'https://example.invalid' });
      try {
        assert.equal((await forbidden.next()).status, 403);
      } finally {
        forbidden.close();
      }
      const unknown = rawSocket(host.url, { route: '/world/socket/unknown' });
      try {
        assert.equal((await unknown.next()).status, 404);
      } finally {
        unknown.close();
      }
    });
    await t.test('latency echo retains an early frame sent with the HTTP upgrade', async () => {
      const socket = rawSocket(host.url, { early: maskedFrame(2, Buffer.from([0])) });
      try {
        assert.equal((await socket.next()).status, 101);
        assert.deepEqual(await socket.next(), { opcode: 2, bytes: Buffer.from([0]) });
        for (let i = 0; i < 5; ++i) {
          socket.send(2, Buffer.from([0]));
          assert.deepEqual(await socket.next(), { opcode: 2, bytes: Buffer.from([0]) });
        }
        socket.send(8, Buffer.from([3, 232]));
        const closed = await socket.next();
        assert.equal(closed.opcode, 8);
        assert.equal(closed.bytes.readUInt16BE(), 1000);
      } finally {
        socket.close();
      }
    });
    await t.test('latency rejects a game identification without touching its session', async () => {
      const socket = rawSocket(host.url);
      try {
        assert.equal((await socket.next()).status, 101);
        socket.send(2, Buffer.from([48]));
        const closed = await socket.next();
        assert.equal(closed.opcode, 8);
        assert.equal(closed.bytes.readUInt16BE(), 1002);
        socket.send(8, closed.bytes);
      } finally {
        socket.close();
      }
    });
    const dev = await startWorldHost({
      nativeBinary: path.join(root, 'build/world/native/world_host_dev'),
      database: path.join(directory, 'dev.sqlite'),
    });
    hosts.push(dev);
    await t.test('normal latency close releases its native connection', async () => {
      const socket = rawSocket(dev.url);
      assert.equal((await socket.next()).status, 101);
      socket.send(2, Buffer.from([0]));
      await socket.next();
      let state = await (await fetch(dev.url + 'world/test/state')).json();
      assert.equal(state.connections.filter((item) => item.kind === 'latency').length, 1);
      const latency = state.connections.find((item) => item.kind === 'latency');
      assert.equal(latency.session.received, 0);
      socket.send(8, Buffer.from([3, 232]));
      assert.equal((await socket.next()).opcode, 8);
      socket.close();
      state = await (await fetch(dev.url + 'world/test/state')).json();
      assert.equal(state.connections.filter((item) => item.kind === 'latency').length, 0);
    });
    await t.test(
      'development disconnect uses a normal game close and preserves latency sockets',
      async () => {
        const game = rawSocket(dev.url, { route: '/world/socket/world-map-0' });
        const latency = rawSocket(dev.url);
        try {
          assert.equal((await game.next()).status, 101);
          assert.equal((await latency.next()).status, 101);
          const response = await fetch(dev.url + 'world/test/disconnect', { method: 'POST' });
          assert.equal(response.status, 200);
          assert.deepEqual(await response.json(), { closed: 1 });
          const closed = await game.next();
          assert.equal(closed.opcode, 8);
          assert.equal(closed.bytes.readUInt16BE(), 1000);
          game.send(8, closed.bytes);
          latency.send(2, Buffer.from([0]));
          assert.deepEqual(await latency.next(), { opcode: 2, bytes: Buffer.from([0]) });
          const state = await (await fetch(dev.url + 'world/test/state')).json();
          assert.equal(state.connections.filter((item) => item.kind === 'game').length, 0);
        } finally {
          game.close();
          latency.close();
        }
      },
    );
    await t.test(
      'development notice has no recipients and synthetic projection routes are absent',
      async () => {
        const notice = await fetch(dev.url + 'world/test/notice', { method: 'POST' });
        assert.equal(notice.status, 200);
        assert.deepEqual(await notice.json(), { delivered: 0 });
        assert.equal(
          (await fetch(dev.url + 'world/test/projection?step=delta', { method: 'POST' })).status,
          405,
        );
        assert.equal(
          (await fetch(dev.url + 'world/test/projection?step=unknown', { method: 'POST' })).status,
          405,
        );
      },
    );
    await t.test('failed native launch releases the local listener', async () => {
      await assert.rejects(
        startWorldHost({ nativeBinary: path.join(directory, 'missing') }),
        /ENOENT/,
      );
    });
  } finally {
    await Promise.all(hosts.map((host) => host.close()));
    await rm(directory, { recursive: true, force: true });
  }
});

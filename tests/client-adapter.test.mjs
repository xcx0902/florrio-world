import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import vm from 'node:vm';
import test from 'node:test';
import { adaptClient, bridgeIds, buildHash } from '../tools/client/adapt.mjs';
import { discoveryResponse, routes } from '../tools/client/discovery.mjs';
import { runtimeLayout } from '../tools/client/runtime-layout.mjs';

const localSource = readFileSync(new URL('../web/local.js', import.meta.url), 'utf8');
function environment(origin = 'http://localhost:8490/', runtime = {}) {
  const storage = new Map([['florrio_tutorial', 'in-progress']]);
  const window = {
    location: { href: origin },
    localStorage: { setItem: (key, value) => storage.set(key, value) },
    Module: runtime,
  };
  const events = [];
  window.__worldObserve = (event) => events.push(event);
  class CanvasRenderingContext2D {
    fillText() {}
    strokeText() {}
    clearRect() {}
  }
  const document = { getElementById: () => null };
  vm.runInNewContext(localSource, { window, URL, performance, CanvasRenderingContext2D, document });
  return { window, events, storage };
}

test('local startup completes the tutorial before the frozen runtime loads', () => {
  assert.equal(environment().storage.get('florrio_tutorial'), 'complete');
});

test('local frames suppress the Passkey reminder after account resets and heap growth', () => {
  assert.equal(buildHash, runtimeLayout.buildHash);
  const { passkeySkipped, hasPasskey } = runtimeLayout.globals;
  let calls = 0;
  const runtime = {
    preMainLoop(...args) {
      assert.equal(this, runtime);
      assert.deepEqual(args, ['frame']);
      assert.equal(this.HEAPU8[passkeySkipped], 1);
      calls++;
      return false;
    },
  };
  environment('http://localhost:8490/', runtime);
  // The adapter is installed before Wasm provides its first heap view.
  for (const bound of [false, true]) {
    runtime.HEAPU8 = new Uint8Array(hasPasskey + 1).fill(0x55);
    runtime.HEAPU8[passkeySkipped] = 0;
    runtime.HEAPU8[hasPasskey] = Number(bound);
    const expected = runtime.HEAPU8.slice();
    expected[passkeySkipped] = 1;
    assert.equal(runtime.preMainLoop('frame'), false);
    assert.deepEqual(runtime.HEAPU8, expected);
  }
  assert.equal(calls, 2);
});

test('only the frozen JS can produce an auditable network adaptation', () => {
  const { source, audit } = adaptClient();
  assert.equal(audit.changes.length, 3);
  assert.match(source, /new URL\(a\)\)\.hostname!=\s*\(new URL\(b.url\)\)\.hostname/);
  const original = readFileSync(
    new URL(`../reference/${buildHash.slice(0, 8)}/client.js`, import.meta.url),
  );
  original[0] ^= 1;
  assert.throws(() => adaptClient({ source: original }), /Unsupported client build/);
});

test('IP pages use their own origin while only the startup hostname bridge is normalized', () => {
  const { source } = adaptClient();
  const begin = source.indexOf(`${bridgeIds.startupHostname}:`);
  const end = source.indexOf(',', begin);
  for (const origin of [
    'http://127.0.0.1:8490/',
    'http://192.168.1.20:8492/',
    'http://[::1]:8490/',
    'http://[2001:db8::20]:8492/',
    'https://192.168.1.20:8443/',
  ]) {
    const { window } = environment(origin);
    const page = new URL(origin);
    const methods = vm.runInNewContext('({' + source.slice(begin, end) + '})', {
      R: (value) => value,
      location: page,
    });
    assert.equal(methods[bridgeIds.startupHostname](), 'localhost');
    assert.equal(
      window.__worldLocal.http('https://api.n.m28.io/endpoint/florrio-map-0-green/findEach/'),
      new URL('/world/discovery/endpoint/florrio-map-0-green/findEach/', page).href,
    );
    const socket = new URL('/world/socket/world-map-0', page);
    socket.protocol = page.protocol === 'https:' ? 'wss:' : 'ws:';
    assert.equal(window.__worldLocal.socket('ws://127.0.0.1:443/'), socket.href);
    assert.equal(page.href, origin);
  }
  // This separate frozen bridge must keep the actual hostname for Passkey RP selection.
  assert.ok(source.includes('4632611:()=>{var a=location.hostname;'));
  assert.throws(() => environment('file:///tmp/index.html'), /requires HTTP or HTTPS/);
});

test('discovery rewrites retain region/version input and never proxy unrelated APIs', () => {
  const { window, events } = environment();
  const adapter = window.__worldLocal;
  assert.equal(
    adapter.http('https://api.n.m28.io/endpoint/florrio-map-0-green/findEach/'),
    'http://localhost:8490/world/discovery/endpoint/florrio-map-0-green/findEach/',
  );
  assert.equal(
    adapter.http('https://api.n.m28.io/server/world-map-0'),
    'http://localhost:8490/world/discovery/server/world-map-0',
  );
  assert.equal(
    adapter.http('https://api.n.m28.io/endpoint/latency/findEach/'),
    'http://localhost:8490/world/discovery/endpoint/latency/findEach/',
  );
  for (const url of [
    'https://api.n.m28.io/endpoint/florrio-map-0-blue/findEach/',
    'https://api.n.m28.io/account/token',
    'https://example.org/endpoint/florrio-map-0-green/findEach/',
  ]) {
    assert.equal(adapter.http(url), url);
  }
  assert.equal(events.length, 6);
});

test('HTTP IP transport and region probes reach the same configured local service', () => {
  const { window } = environment();
  for (const url of [
    'ws://127.0.0.1:443',
    'ws://world-map-0.s.m28n.net',
    'wss://world-map-0.s.m28n.net:443/',
  ]) {
    assert.equal(window.__worldLocal.socket(url), 'ws://localhost:8490/world/socket/world-map-0');
  }
  assert.equal(
    environment('https://localhost:8443/').window.__worldLocal.socket(
      'wss://world-map-0.s.m28n.net/',
    ),
    'wss://localhost:8443/world/socket/world-map-0',
  );
  for (const url of [
    'ws://198.51.100.1:443/',
    'wss://example.org/',
    'wss://world-map-0.s.m28n.net/private',
    'wss://world-map-0.s.m28n.net/?token=unknown',
  ]) {
    assert.throws(() => window.__worldLocal.socket(url), /Unsupported World socket URL/);
  }
});

test('the actual adapted socket bridge retains hostname validation and message queue semantics', () => {
  const { window } = environment();
  const original = adaptClient().source;
  const begin = original.indexOf(`${bridgeIds.websocketConstruct}:`);
  const end = original.indexOf(`,${bridgeIds.websocketClose}:`, begin);
  const bridge = original.slice(begin, end);
  const buffers = new Uint8Array(64);
  const sockets = [];
  let signals = 0;
  class Socket {
    constructor(url) {
      this.url = url;
      sockets.push(this);
    }
  }
  const document = {
    getElementById() {
      throw new Error('Original hostname guard fired');
    },
  };
  const context = {
    window,
    URL,
    WebSocket: Socket,
    document,
    pa: [],
    y: (v) => v,
    ba: () => 8,
    X: buffers,
    Xa: () => signals++,
  };
  const methods = vm.runInNewContext('({' + bridge + '})', context);
  assert.equal(methods[bridgeIds.websocketConstruct]('ws://127.0.0.1:443'), 0);
  const socket = sockets[0];
  assert.equal(socket.url, 'ws://localhost:8490/world/socket/world-map-0');
  assert.equal(socket.binaryType, 'arraybuffer');
  socket.onopen();
  const input = new Uint8Array([1, 128, 255]);
  socket.onmessage({ data: input.buffer });
  input.fill(0);
  assert.deepEqual([...buffers.subarray(8, 11)], [1, 128, 255]);
  assert.deepEqual(
    Array.from(socket.zh, (row) => Array.from(row)),
    [
      [2, 0, 0],
      [1, 8, 3],
    ],
  );
  assert.equal(signals, 2);
});

test('local routes preserve comma groups and fail closed for unimplemented worlds and invitations', () => {
  assert.deepEqual(routes[0].dungeons, ['training_grounds', 'garden', 'crystal_room']);
  assert.equal(routes[0].sourceTags.dungeon, 'training_grounds,garden,crystal_room');
  const map0 = discoveryResponse('/world/discovery/endpoint/florrio-map-0-green/findEach/');
  assert.deepEqual(Object.keys(map0.body.servers), [
    'vultr-miami',
    'vultr-frankfurt',
    'vultr-tokyo',
  ]);
  assert.equal(new Set(Object.values(map0.body.servers).map((server) => server.id)).size, 1);
  assert.deepEqual(
    discoveryResponse('/world/discovery/endpoint/florrio-map-1-green/findEach/').body,
    { servers: {} },
  );
  assert.equal(discoveryResponse('/world/discovery/server/unknown').status, 404);
  assert.equal(
    discoveryResponse('/world/discovery/endpoint/latency/findEach/').body.servers['vultr-tokyo'].id,
    'world-latency',
  );
  assert.equal(discoveryResponse('/world/discovery/endpoint/florrio-map-0-blue/findEach/'), null);
});

test('preRun patches embedded Corruption petal descriptions without mutating archived assets', () => {
  let priorCalled = false;
  const heapSize = 4600000;
  const buffer = new ArrayBuffer(heapSize);
  const bytes = new Uint8Array(buffer);
  const words = new Uint32Array(buffer);
  let nextAlloc = 4500000;
  const runtime = {
    preRun: () => {
      priorCalled = true;
    },
    HEAPU8: bytes,
    HEAPU32: words,
    asm: {
      Qf(size) {
        const ptr = nextAlloc;
        nextAlloc = (nextAlloc + size + 15) & ~15;
        return ptr;
      },
    },
  };
  const writeBytes = (offset, text) => {
    const encoded = Buffer.from(text, 'utf8');
    bytes.set(encoded, offset);
    return encoded.length;
  };
  const tableStart = 4418320;
  const corruptionTooltipSlot = 4537632 >>> 2;
  words[corruptionTooltipSlot] = 16682;
  const fixtures = [
    {
      index: 0,
      path: 'i18n/zh_CN/petals.txt',
      pathPtr: 368122,
      contentPtr: 1363648,
      body:
        'Petals/corruption/Name=腐化\n' +
        'Petals/corruption/Description=腐蚀花朵的灵魂，堕落的自我让他们与同类为敌。\n' +
        'Petals/corruption/Py=fuhua\n',
      expected: '为了游戏的公平性，我们将不会制作该花瓣及其功能。',
    },
    {
      index: 1,
      path: 'i18n/en_US/petals.txt',
      pathPtr: 368034,
      contentPtr: 523760,
      body:
        'Petals/corruption/Name=Corruption\n' +
        "Petals/corruption/Description=Corrupts one's soul, turning them against their own kind.\n",
      expected: 'For game fairness, we will not implement this petal or its functionality.',
    },
  ];
  for (const item of fixtures) {
    const pathLen = writeBytes(item.pathPtr, item.path);
    const contentLen = writeBytes(item.contentPtr, item.body);
    const entry = (tableStart + item.index * 16) >>> 2;
    words[entry] = item.pathPtr;
    words[entry + 1] = pathLen;
    words[entry + 2] = item.contentPtr;
    words[entry + 3] = contentLen;
  }
  environment('http://localhost:8490/', runtime);
  assert.ok(Array.isArray(runtime.preRun));
  for (const fn of runtime.preRun) fn();
  assert.equal(priorCalled, true);
  assert.equal(words[corruptionTooltipSlot], 1863);
  for (const item of fixtures) {
    const entry = (tableStart + item.index * 16) >>> 2;
    const ptr = words[entry + 2];
    const len = words[entry + 3];
    const updated = Buffer.from(bytes.subarray(ptr, ptr + len)).toString('utf8');
    assert.ok(updated.includes(`Petals/corruption/Description=${item.expected}\n`));
    assert.ok(!updated.includes('腐蚀花朵的灵魂'));
    assert.ok(!updated.includes("Corrupts one's soul"));
  }
});

test('preRun drops Dark Mark confinement tooltip line only when cancelMarkConfinement is enabled', () => {
  const markTooltipSlot = 4533772 >>> 2;
  for (const cancelMarkConfinement of [false, true]) {
    const words = new Uint32Array(markTooltipSlot + 16);
    words[markTooltipSlot] = 16599;
    const runtime = { HEAPU32: words };
    const { window } = environment('http://localhost:8490/', runtime);
    window.__worldPolicy = { allowGuests: true, cancelMarkConfinement };
    assert.ok(Array.isArray(runtime.preRun));
    for (const fn of runtime.preRun) fn();
    assert.equal(words[markTooltipSlot], cancelMarkConfinement ? 16310 : 16599);
  }
});

test('instantiateWasm and preRun patch summon and Jelly tooltip stats to match active catalog', async () => {
  const wasmBytes = readFileSync(
    new URL(`../reference/${buildHash.slice(0, 8)}/client.wasm`, import.meta.url),
  );
  const patchedPayloads = [];
  let streamed = 0;
  const fakeWebAssembly = {
    async instantiate(bytes, imports) {
      patchedPayloads.push(new Uint8Array(bytes));
      return { instance: { exports: { imports } } };
    },
    async instantiateStreaming(response, imports) {
      streamed += 1;
      return { instance: { exports: { response, imports } } };
    },
  };
  const runInstantiate = async (policy) => {
    const storage = new Map();
    const jellyReloadSlot = 4528448 >>> 2;
    const words = new Uint32Array(jellyReloadSlot + 8);
    words[jellyReloadSlot] = 16477;
    const runtime = { locateFile: (name) => '/' + name, HEAPU32: words };
    const window = {
      location: { href: 'http://localhost:8490/' },
      localStorage: { setItem: (key, value) => storage.set(key, value) },
      Module: runtime,
      __worldPolicy: { allowGuests: true, ...policy },
      async fetch(url) {
        assert.equal(url, '/client.wasm');
        const copy = new Uint8Array(wasmBytes);
        return { ok: true, status: 200, arrayBuffer: async () => copy.buffer };
      },
    };
    const document = { getElementById: () => null };
    class CanvasRenderingContext2D {
      fillText() {}
      strokeText() {}
      clearRect() {}
    }
    vm.runInNewContext(localSource, {
      window,
      URL,
      performance,
      CanvasRenderingContext2D,
      document,
      WebAssembly: fakeWebAssembly,
    });
    assert.equal(typeof runtime.instantiateWasm, 'function');
    for (const fn of runtime.preRun) fn();
    await new Promise((resolve, reject) => {
      runtime.onAbort = reject;
      runtime.instantiateWasm({ a: {} }, resolve);
    });
    return { jellyReloadValue: words[jellyReloadSlot] };
  };

  // Without overrides, streaming instantiation and Jelly reload vtable stay untouched.
  const untouched = await runInstantiate({});
  assert.equal(streamed, 1);
  assert.equal(patchedPayloads.length, 0);
  assert.equal(untouched.jellyReloadValue, 16477);

  // With summon-buff, Jelly and Mark overrides, all patched constants and Jelly's reload vtable update cleanly.
  const buffed = await runInstantiate({
    summonStats: {
      stick: [60, 60],
      magic_stick: [60, 60],
      beetle_egg: [650, 9.1],
      ant_egg: [325, 7.8],
    },
    jellyStats: { reloadMs: 5000, knockback: 900 },
    markLockSeconds: 300,
  });
  assert.equal(buffed.jellyReloadValue, 16458);
  assert.equal(patchedPayloads.length, 1);
  const patched = patchedPayloads[0];
  assert.equal(WebAssembly.validate(patched), true);
  const view = new DataView(patched.buffer, patched.byteOffset, patched.byteLength);
  assert.equal(view.getFloat64(5169565 + 1, true), 60);
  assert.equal(view.getFloat64(5169965 + 1, true), 60);
  assert.equal(view.getFloat64(2922494 + 1, true), 60);
  assert.equal(view.getFloat64(2922895 + 1, true), 60);
  assert.equal(view.getFloat64(5105281 + 1, true), 650);
  assert.equal(view.getFloat64(5105681 + 1, true), 9.1);
  assert.equal(view.getFloat64(5185724 + 1, true), 325);
  assert.equal(view.getFloat64(5186124 + 1, true), 7.8);
  assert.equal(view.getFloat64(5145551 + 1, true), 900);
  assert.equal(view.getFloat32(5470435 + 1, true), 300);
});

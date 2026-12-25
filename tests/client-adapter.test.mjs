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

test('complete policy catalog drives native summon, Jelly and Mark tooltip patches', async () => {
  const catalog = (name) => JSON.parse(readFileSync(
    new URL(`../data/catalog/${name}.json`, import.meta.url), 'utf8',
  ));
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
  const buffed = await runInstantiate({ catalog: catalog('balance') });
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
  assert.ok(Math.abs(view.getFloat64(5186124 + 1, true) - 7.8) < 1e-9);
  assert.equal(view.getFloat64(5145551 + 1, true), 900);
  assert.equal(view.getFloat32(5470435 + 1, true), 300);

  const original = await runInstantiate({ catalog: catalog('catalog') });
  assert.equal(streamed, 2);
  assert.equal(original.jellyReloadValue, 16477);
  assert.equal(patchedPayloads.length, 1);

  const summons = await runInstantiate({ catalog: catalog('summon-buff') });
  assert.equal(summons.jellyReloadValue, 16477);
  const summonBytes = patchedPayloads.at(-1);
  assert.equal(WebAssembly.validate(summonBytes), true);
  const summonView = new DataView(summonBytes.buffer);
  assert.equal(summonView.getFloat64(5169565 + 1, true), 39);
  assert.equal(summonView.getFloat64(5105281 + 1, true), 650);
  assert.equal(summonView.getFloat64(5145551 + 1, true), 300);
  assert.equal(summonView.getFloat32(5470435 + 1, true), 3600);

  // The displayed value comes from derived rules, not localSimulation metadata
  // or a separate server-maintained whitelist of policy fields.
  const customCatalog = catalog('balance');
  customCatalog.petals.find((petal) => petal.sid === 'stick')
    .rarities[0].derived.attributes.mob_health = 75;
  await runInstantiate({ catalog: customCatalog });
  const customBytes = patchedPayloads.at(-1);
  assert.equal(WebAssembly.validate(customBytes), true);
  assert.equal(new DataView(customBytes.buffer).getFloat64(5169565 + 1, true), 75);
  const patchedCount = patchedPayloads.length;
  for (const policy of [
    { rift: true, catalog: catalog('balance') },
    { catalog: catalog('rift') },
    { catalog: { ...catalog('balance'), clientBuild: 'different-build' } },
  ]) {
    const untouched = await runInstantiate(policy);
    assert.equal(untouched.jellyReloadValue, 16477);
    assert.equal(patchedPayloads.length, patchedCount);
  }
});

test('Super Craft chat toggle matches native checkbox behavior, filters live chat and locks tab token', async () => {
  const token = 'a'.repeat(64);
  const otherToken = 'b'.repeat(64);
  const storage = new Map([['cp6_player_id', otherToken]]);
  const listeners = new Map();
  const requests = [];
  const drawnTexts = [];
  const pillFills = [];
  const heapBuffer = new ArrayBuffer(5818040 + 1632 * 100 + 8192);
  const heapU8 = new Uint8Array(heapBuffer);
  const heapU32 = new Uint32Array(heapBuffer);
  const runtime = { HEAPU8: heapU8, HEAPU32: heapU32 };

  // Build synthetic chat buffer entries at 5818040 (stride 1632).
  let nextHeap = 5818040 + 1632 * 100 + 64;
  const alloc = (size) => {
    const ptr = nextHeap;
    nextHeap = (nextHeap + size + 15) & ~15;
    return ptr;
  };
  const writeChatEntry = (index, lines, rgb, { localized = 1, channel = 6 } = {}) => {
    const entry = 5818040 + index * 1632;
    const lineList = Array.isArray(lines) ? lines : [lines];
    const linesPtr = alloc(32 * lineList.length);
    heapU8[entry + 17] = 0;
    heapU8[entry + 19] = localized;
    heapU32[(entry + 44) >>> 2] = channel;
    heapU32[(entry + 4) >>> 2] = lineList.length;
    heapU32[(entry + 12) >>> 2] = linesPtr;
    for (let li = 0; li < lineList.length; ++li) {
      const linePtr = linesPtr + li * 32;
      const spansPtr = alloc(56);
      const encoded = Buffer.from(lineList[li], 'utf8');
      const strPtr = alloc(encoded.length + 1);
      heapU8.set(encoded, strPtr);
      heapU32[linePtr >>> 2] = 1;
      heapU32[(linePtr + 8) >>> 2] = spansPtr;
      heapU8[spansPtr + 52] = 0;
      const textSpan = spansPtr + 4;
      heapU32[(textSpan + 20) >>> 2] = strPtr;
      heapU32[(textSpan + 24) >>> 2] = encoded.length;
      heapU8[textSpan + 31] = 0x80;
      heapU8[textSpan + 32] = rgb[0];
      heapU8[textSpan + 33] = rgb[1];
      heapU8[textSpan + 34] = rgb[2];
    }
    return entry;
  };
  const superCraftEn = writeChatEntry(0, ['A Super Wing has', 'been crafted by dev!'], [0x2b, 0xff, 0xa3]);
  const superSpawn = writeChatEntry(1, 'A Super Beetle has spawned somewhere!', [0x2b, 0xff, 0xa3]);
  const superDefeat = writeChatEntry(2, 'A Super Firefly has been defeated by dev!', [0x2b, 0xff, 0xa3]);
  const eternalCraft = writeChatEntry(3, 'An Eternal Wing has been crafted by dev!', [0xee, 0xee, 0xee]);
  const superCraftZh = writeChatEntry(4, 'dev合成了一个超级翅膀！', [0x2b, 0xff, 0xa3]);
  const superCraftJa = writeChatEntry(5, 'スーパーのウイングがdevによってクラフトされた！', [0x2b, 0xff, 0xa3]);
  const playerChatMimic = writeChatEntry(
    6, 'A Super Wing has been crafted by dev!', [0x2b, 0xff, 0xa3], { localized: 0, channel: 0 },
  );
  heapU8[5818032] = 7;

  const mainCanvas = {
    id: 'canvas',
    width: 1280,
    height: 720,
    style: { cursor: '' },
    getBoundingClientRect: () => ({ left: 0, top: 0, width: 1280, height: 720 }),
  };
  class CanvasRenderingContext2D {
    constructor(canvas) {
      this.canvas = canvas;
      this.font = '700 14px Game, Microsoft YaHei, sans-serif';
      this.globalAlpha = 1;
      this.textAlign = 'left';
      this.textBaseline = 'alphabetic';
    }
    save() {}
    restore() {}
    setTransform() {}
    getTransform() { return { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 }; }
    beginPath() {}
    closePath() {}
    moveTo() {}
    lineTo() {}
    quadraticCurveTo() {}
    rect() {}
    fillRect() {}
    roundRect() {}
    fill() {
      if (this.canvas === mainCanvas && String(this.fillStyle).startsWith('rgba(')) {
        pillFills.push(this.fillStyle);
      }
    }
    stroke() {}
    clearRect() {}
    drawImage() {}
    measureText(text) { return { width: String(text).length * 8, actualBoundingBoxAscent: 11, actualBoundingBoxDescent: 3 }; }
    strokeText() {}
    fillText(text, x, y) {
      if (this.canvas === mainCanvas) drawnTexts.push({ text: String(text), x, y, fillStyle: this.fillStyle });
    }
  }
  const window = {
    location: { href: `http://localhost:8490/?token=${token}` },
    localStorage: {
      getItem: (key) => (storage.has(key) ? storage.get(key) : null),
      setItem: (key, value) => storage.set(key, String(value)),
    },
    Module: runtime,
    addEventListener(type, fn) {
      if (!listeners.has(type)) listeners.set(type, []);
      listeners.get(type).push(fn);
    },
    async fetch(url, options = {}) {
      requests.push({ url, method: options.method || 'GET', headers: options.headers, body: options.body });
      return { ok: true, status: 200, json: async () => ({ superCraft: true }) };
    },
  };
  const document = { getElementById: (id) => (id === 'canvas' ? mainCanvas : null) };
  vm.runInNewContext(localSource, { window, URL, performance, CanvasRenderingContext2D, document, TextDecoder });
  await new Promise((resolve) => setTimeout(resolve, 0));

  const mainCtx = new CanvasRenderingContext2D(mainCanvas);
  const drawEnglishRow = () => {
    const labels = [
      { text: 'Local', x: 20, w: 66 },
      { text: 'Squad', x: 94, w: 72 },
      { text: 'Guild', x: 174, w: 64 },
      { text: 'Whisper', x: 246, w: 86 },
    ];
    for (const item of labels) {
      const offCanvas = { id: '', width: 100, height: 24 };
      const offCtx = new CanvasRenderingContext2D(offCanvas);
      offCtx.fillText(item.text, 4, 16);
      mainCtx.roundRect(item.x, 520, item.w, 24, [3, 3, 3, 3]);
      mainCtx.drawImage(offCanvas, item.x + 22, 520);
    }
  };
  drawEnglishRow();
  assert.ok(drawnTexts.some((entry) => entry.text === 'Super Craft' && entry.fillStyle === '#2bffa3'));
  const pillRect = window.__worldSuperCraftChatToggle.getRect();
  const boxRect = window.__worldSuperCraftChatToggle.getBoxRect();
  assert.ok(pillRect && boxRect && boxRect.right < pillRect.right - 20);
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), true);

  // Hovering the pill does NOT highlight the pill background (matches native pills).
  for (const fn of listeners.get('pointermove') || []) {
    fn({ clientX: pillRect.right - 10, clientY: (pillRect.top + pillRect.bottom) / 2 });
  }
  pillFills.length = 0;
  drawEnglishRow();
  assert.deepEqual(pillFills, ['rgba(0, 0, 0, 0.30)']);

  // Clicking the label text (outside the checkbox square) must NOT toggle.
  let labelPrevented = false;
  for (const fn of listeners.get('pointerdown') || []) {
    fn({
      type: 'pointerdown',
      button: 0,
      clientX: pillRect.right - 10,
      clientY: (pillRect.top + pillRect.bottom) / 2,
      preventDefault: () => { labelPrevented = true; },
      stopImmediatePropagation: () => {},
    });
  }
  assert.equal(labelPrevented, false);
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), true);

  // Clicking the checkbox square toggles, hides only Super craft entries live,
  // and posts with this tab's locked URL token (not otherToken in localStorage).
  let prevented = false;
  let stopped = false;
  for (const fn of listeners.get('pointerdown') || []) {
    fn({
      type: 'pointerdown',
      button: 0,
      clientX: (boxRect.left + boxRect.right) / 2,
      clientY: (boxRect.top + boxRect.bottom) / 2,
      preventDefault: () => { prevented = true; },
      stopImmediatePropagation: () => { stopped = true; },
    });
  }
  await new Promise((resolve) => setTimeout(resolve, 0));
  assert.equal(prevented, true);
  assert.equal(stopped, true);
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), false);
  assert.equal(storage.get(`world_chat_super_craft:${token}`), '0');
  assert.equal(heapU32[(superCraftEn + 4) >>> 2], 0);
  assert.equal(heapU32[(superCraftZh + 4) >>> 2], 0);
  assert.equal(heapU32[(superCraftJa + 4) >>> 2], 0);
  assert.equal(heapU32[(superSpawn + 4) >>> 2], 1);
  assert.equal(heapU32[(superDefeat + 4) >>> 2], 1);
  assert.equal(heapU32[(eternalCraft + 4) >>> 2], 1);
  assert.equal(heapU32[(playerChatMimic + 4) >>> 2], 1);
  const postCall = requests.find((entry) => entry.method === 'POST' && entry.url === '/world/accounts/chat-preferences');
  assert.ok(postCall);
  assert.equal(postCall.headers.Authorization, 'Bearer ' + token);
  assert.deepEqual(JSON.parse(postCall.body), { superCraft: false });

  // Re-checking restores previously hidden Super craft entries immediately.
  for (const fn of listeners.get('pointerdown') || []) {
    fn({
      type: 'pointerdown',
      button: 0,
      clientX: (boxRect.left + boxRect.right) / 2,
      clientY: (boxRect.top + boxRect.bottom) / 2,
      preventDefault: () => {},
      stopImmediatePropagation: () => {},
    });
  }
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), true);
  assert.equal(heapU32[(superCraftEn + 4) >>> 2], 2);
  assert.equal(heapU32[(superCraftZh + 4) >>> 2], 1);
  assert.equal(heapU32[(superCraftJa + 4) >>> 2], 1);

  // Localized channel labels render the matching localized Super Craft label.
  drawnTexts.length = 0;
  const zhLabels = [
    { text: '附近', x: 20, w: 66 },
    { text: '小队', x: 94, w: 66 },
    { text: '公会', x: 168, w: 66 },
    { text: '密语', x: 242, w: 66 },
  ];
  for (const item of zhLabels) {
    mainCtx.roundRect(item.x, 520, item.w, 24, [3, 3, 3, 3]);
    mainCtx.fillText(item.text, item.x + 24, 536);
  }
  assert.ok(drawnTexts.some((entry) => entry.text === '超级合成' && entry.fillStyle === '#2bffa3'));
});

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

test('source-built v3 client produces an auditable network and canvas adaptation', () => {
  const { source, audit } = adaptClient();
  assert.equal(audit.changes.length, 5);
  assert.deepEqual(
    audit.changes.map((c) => c.id),
    [
      'http-discovery-url',
      'websocket-url-before-validation',
      'startup-hostname',
      'pooled-offscreen-canvases',
      'pooled-layer-canvases',
    ],
  );
  assert.match(source, /new URL\(urlOrSlot\)\.hostname\s*!=\s*new URL\(socket\.url\)\.hostname/);
  assert.ok(source.includes('window.__worldLocal.acquireCanvas(width0, height0, flags0)'));
  assert.ok(source.includes('window.__worldLocal.releaseCanvas(canvasContexts[ctx1])'));
  assert.ok(source.includes('window.__worldLocal.beginLayer('));
  assert.ok(source.includes('window.__worldLocal.endLayer(canvasContexts[ctx76])'));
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
      allocateStringIfValid: (value) => value,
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
  // This separate bridge must keep the actual hostname for Passkey RP selection.
  assert.match(source, /4632611:\s*\(\)\s*=>\s*\{\s*var normalizedHostname = location\.hostname;/);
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
  const end = original.indexOf(`${bridgeIds.websocketClose}:`, begin);
  const bridge = original.slice(begin, end).replace(/,\s*$/, '');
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
    sockets: [],
    UTF8ToString: (v) => v,
    _malloc: () => 8,
    HEAP8: buffers,
    HEAPU8: buffers,
    _cp6_check_ws: () => signals++,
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
      expected: '仅唯一（Unique）稀有度可腐化周围花朵并允许之间互相 PvP；其他稀有度不可开启 PvP。',
    },
    {
      index: 1,
      path: 'i18n/en_US/petals.txt',
      pathPtr: 368034,
      contentPtr: 523760,
      body:
        'Petals/corruption/Name=Corruption\n' +
        "Petals/corruption/Description=Corrupts one's soul, turning them against their own kind.\n",
      expected: 'Only Unique rarity corrupts nearby flowers and enables mutual PvP; other rarities do not enable PvP.',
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

  // Mobile touch tap on pill label (Android order: pointerdown(touch) + touchstart + mousedown/click)
  // must toggle exactly once (not double-toggle) and swallow compatibility mouse events.
  const labelTapX = pillRect.right - 10;
  const labelTapY = (pillRect.top + pillRect.bottom) / 2;
  let touchPointerPrevented = false;
  let touchStartPrevented = false;
  let compatMousePrevented = false;
  for (const fn of listeners.get('pointerdown') || []) {
    fn({
      type: 'pointerdown',
      pointerType: 'touch',
      button: 0,
      clientX: labelTapX,
      clientY: labelTapY,
      preventDefault: () => { touchPointerPrevented = true; },
      stopImmediatePropagation: () => {},
    });
  }
  for (const fn of listeners.get('touchstart') || []) {
    fn({
      type: 'touchstart',
      touches: [{ clientX: labelTapX, clientY: labelTapY }],
      changedTouches: [{ clientX: labelTapX, clientY: labelTapY }],
      preventDefault: () => { touchStartPrevented = true; },
      stopImmediatePropagation: () => {},
    });
  }
  for (const fn of listeners.get('mousedown') || []) {
    fn({
      type: 'mousedown',
      button: 0,
      clientX: labelTapX,
      clientY: labelTapY,
      preventDefault: () => { compatMousePrevented = true; },
      stopImmediatePropagation: () => {},
    });
  }
  assert.equal(touchPointerPrevented, true);
  assert.equal(touchStartPrevented, true);
  assert.equal(compatMousePrevented, true);
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), false);

  // Mobile touch tap (iOS Safari order: touchstart + pointerdown(touch)) after debounce window
  // toggles back to enabled exactly once.
  await new Promise((resolve) => setTimeout(resolve, 90));
  for (const fn of listeners.get('touchstart') || []) {
    fn({
      type: 'touchstart',
      touches: [{ clientX: labelTapX, clientY: labelTapY }],
      changedTouches: [{ clientX: labelTapX, clientY: labelTapY }],
      preventDefault: () => {},
      stopImmediatePropagation: () => {},
    });
  }
  for (const fn of listeners.get('pointerdown') || []) {
    fn({
      type: 'pointerdown',
      pointerType: 'touch',
      button: 0,
      clientX: labelTapX,
      clientY: labelTapY,
      preventDefault: () => {},
      stopImmediatePropagation: () => {},
    });
  }
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), true);

  // Narrow mobile viewport wraps Super Craft pill neatly above the channel row instead of hiding it.
  mainCanvas.width = 340;
  mainCanvas.height = 600;
  mainCanvas.getBoundingClientRect = () => ({ left: 0, top: 0, width: 340, height: 600 });
  drawnTexts.length = 0;
  const zhLabels = [
    { text: '附近', x: 16, w: 66 },
    { text: '小队', x: 90, w: 66 },
    { text: '公会', x: 164, w: 66 },
    { text: '密语', x: 238, w: 66 },
  ];
  for (const item of zhLabels) {
    mainCtx.roundRect(item.x, 520, item.w, 24, [3, 3, 3, 3]);
    mainCtx.fillText(item.text, item.x + 24, 536);
  }
  assert.ok(drawnTexts.some((entry) => entry.text === '超级合成' && entry.fillStyle === '#2bffa3'));
  const wrappedPill = window.__worldSuperCraftChatToggle.getRect();
  assert.ok(wrappedPill && wrappedPill.bottom < 520 && wrappedPill.left === 16);

  // Squad popup card adapts title/subtitle/button for join requests and merge requests
  // while leaving normal squad invites untouched (both direct text and cached sprite blits).
  const pink = [255, 148, 201];
  writeChatEntry(7, 'BetterGodPig requested to join your squad.', pink);
  heapU8[5818032] = 8;
  drawnTexts.length = 0;
  mainCtx.fillText('Squad Invite', 170, 120);
  mainCtx.fillText('Invited by: BetterGodPig', 170, 145);
  mainCtx.fillText('Join', 135, 180);
  assert.ok(drawnTexts.some((e) => e.text === 'Join Request'));
  assert.ok(drawnTexts.some((e) => e.text === 'Applicant: BetterGodPig'));
  assert.ok(drawnTexts.some((e) => e.text === 'Accept'));

  writeChatEntry(8, 'MergeLead申请合并小队（2+2）。', pink);
  heapU8[5818032] = 9;
  drawnTexts.length = 0;
  mainCtx.fillText('小队邀请', 170, 120);
  mainCtx.fillText('邀请者：MergeLead', 170, 145);
  mainCtx.fillText('加入', 135, 180);
  assert.ok(drawnTexts.some((e) => e.text === '合并小队'));
  assert.ok(drawnTexts.some((e) => e.text === '申请合并：MergeLead（2+2）'));
  assert.ok(drawnTexts.some((e) => e.text === '合并'));

  writeChatEntry(9, 'Invited by: NormalHost', pink);
  heapU8[5818032] = 10;
  drawnTexts.length = 0;
  mainCtx.fillText('Squad Invite', 170, 120);
  mainCtx.fillText('Invited by: NormalHost', 170, 145);
  mainCtx.fillText('Join', 135, 180);
  assert.ok(drawnTexts.some((e) => e.text === 'Squad Invite'));
  assert.ok(drawnTexts.some((e) => e.text === 'Invited by: NormalHost'));
  assert.ok(drawnTexts.some((e) => e.text === 'Join'));
  await new Promise((resolve) => setTimeout(resolve, 90));
  for (const fn of listeners.get('touchstart') || []) {
    fn({
      type: 'touchstart',
      touches: [{ clientX: wrappedPill.right - 8, clientY: (wrappedPill.top + wrappedPill.bottom) / 2 }],
      changedTouches: [{ clientX: wrappedPill.right - 8, clientY: (wrappedPill.top + wrappedPill.bottom) / 2 }],
      preventDefault: () => {},
      stopImmediatePropagation: () => {},
    });
  }
  assert.equal(window.__worldSuperCraftChatToggle.isEnabled(), false);
});

test('shop pricing sync patches native WASM rarity base prices and per-petal multipliers (including Square/Coin)', async () => {
  const heap = new ArrayBuffer(6 * 1024 * 1024);
  const HEAPU8 = new Uint8Array(heap);
  const HEAPU32 = new Uint32Array(heap);
  const HEAPF32 = new Float32Array(heap);
  const HEAPF64 = new Float64Array(heap);
  // Seed vanilla defaults as f429 initializes them (Square=4 and Coin=74 are 0.0f in unmodified client.wasm).
  HEAPF64[(444272 + 4 * 8) >>> 3] = 20;
  HEAPF64[(444272 + 5 * 8) >>> 3] = 400;
  HEAPF64[(444272 + 6 * 8) >>> 3] = 12000;
  HEAPF64[(444272 + 7 * 8) >>> 3] = 600000;
  HEAPF32[(5716272 + 2 * 40) >>> 2] = 4.0;
  HEAPF32[(5716272 + 4 * 40) >>> 2] = 0.0;
  HEAPF32[(5716272 + 74 * 40) >>> 2] = 0.0;
  HEAPU8[5721016] = 0; // f429 not yet initialized
  // Active world with singleton at 6000000
  HEAPU8[5440332] = 1;
  HEAPU32[(5440336 + 1396) >>> 2] = 5800000;

  let currentPricing = {
    version: '10',
    rarityBasePrices: [25, 500, 15000, 750000],
    craftChances: [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.002],
    petalMultipliers: { 2: 8.5, 4: 50, 74: 10 },
  };
  const runtime = { HEAPU8, HEAPU32, HEAPF32, HEAPF64 };
  const window = {
    location: { href: 'http://localhost:8490/' },
    localStorage: { getItem: () => null, setItem: () => {} },
    Module: runtime,
    async fetch(url) {
      if (url === '/world/shop/pricing') {
        return { ok: true, status: 200, json: async () => currentPricing };
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
  };
  vm.runInNewContext(localSource, { window, URL, performance, document: {} });
  await new Promise((resolve) => setTimeout(resolve, 10));

  // Must not overwrite before f429 sets init flag 5721016.
  runtime.preMainLoop();
  assert.equal(HEAPF32[(5716272 + 4 * 40) >>> 2], 0.0);

  // Craft chances table (444544) reflects server craftChances and overrides S->Et to 100% (1.0)
  // only when Super Blood Sacrifice (type=108, rarity=7) is selected in the Craft panel.
  assert.equal(HEAPF64[(444544 + 7 * 8) >>> 3], 0.002);
  HEAPU8[5634568] = 108;
  HEAPU8[5634569] = 7;
  runtime.preMainLoop();
  assert.equal(HEAPF64[(444544 + 7 * 8) >>> 3], 1.0);
  // Switching selected craft petal to another Super petal restores server S->Et chance.
  HEAPU8[5634568] = 5;
  HEAPU8[5634569] = 7;
  runtime.preMainLoop();
  assert.equal(HEAPF64[(444544 + 7 * 8) >>> 3], 0.002);
  // Ultra Blood Sacrifice (rarity=6) keeps normal Ultra->Super chance.
  HEAPU8[5634568] = 108;
  HEAPU8[5634569] = 6;
  runtime.preMainLoop();
  assert.equal(HEAPF64[(444544 + 6 * 8) >>> 3], 0.01);
  assert.equal(HEAPF64[(444544 + 7 * 8) >>> 3], 0.002);

  // Once f429 finishes, preMainLoop snapshots originals and applies server pricing.
  HEAPU8[5721016] = 1;
  runtime.preMainLoop();
  assert.equal(HEAPF64[(444272 + 4 * 8) >>> 3], 25);
  assert.equal(HEAPF64[(444272 + 5 * 8) >>> 3], 500);
  assert.equal(HEAPF64[(444272 + 6 * 8) >>> 3], 15000);
  assert.equal(HEAPF64[(444272 + 7 * 8) >>> 3], 750000);
  assert.equal(HEAPF32[(5716272 + 2 * 40) >>> 2], 8.5);
  assert.equal(HEAPF32[(5716272 + 4 * 40) >>> 2], 50);
  assert.equal(HEAPF32[(5716272 + 74 * 40) >>> 2], 10);

  // When server pushes new shop offers (mutating singleton+20..50) and removes custom Light override,
  // syncShopPricing immediately re-fetches and restores Light back to its snapshotted vanilla 4.0f.
  currentPricing = {
    version: '11',
    rarityBasePrices: [20, 400, 12000, 600000],
    craftChances: [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001],
    petalMultipliers: { 4: 1 },
  };
  HEAPU8[5800000 + 20] = 4;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  runtime.preMainLoop();
  assert.equal(HEAPF64[(444272 + 4 * 8) >>> 3], 20);
  assert.equal(HEAPF32[(5716272 + 2 * 40) >>> 2], 4.0);
  assert.equal(HEAPF32[(5716272 + 4 * 40) >>> 2], 1.0);
  assert.equal(HEAPF32[(5716272 + 74 * 40) >>> 2], 0.0);
  assert.equal(HEAPF64[(444544 + 7 * 8) >>> 3], 0.001);
});

test('shop pricing sync populates per-(petal, rarity) WASM table and patched client.wasm computes custom discounts', async () => {
  const { wasm, audit } = adaptClient();
  assert.equal(audit.wasm.changed, true);
  assert.ok(Buffer.isBuffer(wasm) && wasm.length > 0);
  const compiled = await WebAssembly.compile(wasm);
  const imports = WebAssembly.Module.imports(compiled);
  const importObj = {};
  for (const imp of imports) {
    if (!importObj[imp.module]) importObj[imp.module] = {};
    if (imp.kind === 'function') importObj[imp.module][imp.name] = () => 0;
    else if (imp.kind === 'memory') importObj[imp.module][imp.name] = new WebAssembly.Memory({ initial: 256 });
    else if (imp.kind === 'table') importObj[imp.module][imp.name] = new WebAssembly.Table({ initial: 16, element: 'anyfunc' });
    else if (imp.kind === 'global') importObj[imp.module][imp.name] = new WebAssembly.Global({ value: 'i32', mutable: false }, 0);
  }
  const instance = await WebAssembly.instantiate(compiled, importObj);
  const exp = instance.exports;
  assert.equal(typeof exp.__world_shop_price, 'function');
  assert.equal(typeof exp.__world_shop_discount_pct, 'function');
  assert.ok(exp.__world_shop_table_ptr && 'value' in exp.__world_shop_table_ptr);

  // Discount percent helper: vanilla 0..3 + custom 101..199.
  assert.equal(exp.__world_shop_discount_pct(0), 0);
  assert.equal(exp.__world_shop_discount_pct(1), 10);
  assert.equal(exp.__world_shop_discount_pct(2), 20);
  assert.equal(exp.__world_shop_discount_pct(3), 50);
  assert.equal(exp.__world_shop_discount_pct(135), 35);
  assert.equal(exp.__world_shop_discount_pct(175), 75);
  assert.equal(exp.__world_shop_discount_pct(199), 99);
  assert.equal(exp.__world_shop_discount_pct(100), 0);

  // Wire local.js syncShopPricing with real WASM table global & mock heap.
  const heap = new ArrayBuffer(6 * 1024 * 1024);
  const HEAPU8 = new Uint8Array(heap);
  const HEAPU32 = new Uint32Array(heap);
  const HEAPF32 = new Float32Array(heap);
  const HEAPF64 = new Float64Array(heap);
  HEAPF64[(444272 + 4 * 8) >>> 3] = 20;
  HEAPF64[(444272 + 5 * 8) >>> 3] = 400;
  HEAPF64[(444272 + 6 * 8) >>> 3] = 12000;
  HEAPF64[(444272 + 7 * 8) >>> 3] = 600000;
  HEAPF32[(5716272 + 3 * 40) >>> 2] = 1.0;
  HEAPU8[5721016] = 1;
  const tableGlobal = { value: 0 };
  let nextAlloc = 5900000;
  const runtime = {
    HEAPU8,
    HEAPU32,
    HEAPF32,
    HEAPF64,
    asm: {
      __world_shop_table_ptr: tableGlobal,
      Qf(size) {
        const ptr = nextAlloc;
        nextAlloc = (nextAlloc + size + 15) & ~15;
        return ptr;
      },
    },
  };
  const window = {
    location: { href: 'http://localhost:8490/' },
    localStorage: { getItem: () => null, setItem: () => {} },
    Module: runtime,
    async fetch(url) {
      if (url === '/world/shop/pricing') {
        return {
          ok: true,
          status: 200,
          json: async () => ({
            version: '99',
            rarityBasePrices: [20, 400, 12000, 600000],
            allRarityBasePrices: [1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000],
            craftChances: [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001],
            petalMultipliers: {},
            petalRarityPrices: {
              3: [7, null, null, null, null, 0, 50000, 1000000, 888888, null],
            },
          }),
        };
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
  };
  vm.runInNewContext(localSource, { window, URL, performance, document: {} });
  await new Promise((resolve) => setTimeout(resolve, 10));
  runtime.preMainLoop();
  assert.ok(tableGlobal.value >= 5900000);
  const baseIdx = tableGlobal.value >>> 2;
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 0], 7);           // Common exact
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 4], 0);           // L fallback
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 5], 0xFFFFFFFF);  // M disabled
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 6], 50000);       // U exact
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 7], 1000000);     // S exact
  assert.equal(HEAPU32[baseIdx + 3 * 10 + 8], 888888);      // Et exact

  // Also test the live WASM helper with the exact same 10-rarity table layout inside real WASM memory.
  const mem = Object.values(exp).find((v) => v instanceof WebAssembly.Memory);
  assert.ok(mem);
  const tableOff = 6000000;
  if (mem.buffer.byteLength <= tableOff + 8192) mem.grow(64);
  const u32 = new Uint32Array(mem.buffer);
  u32.fill(0, tableOff >>> 2, (tableOff >>> 2) + 119 * 10);
  u32[(tableOff >>> 2) + 3 * 10 + 0] = 7;
  u32[(tableOff >>> 2) + 3 * 10 + 5] = 0xFFFFFFFF;
  u32[(tableOff >>> 2) + 3 * 10 + 6] = 50000;
  u32[(tableOff >>> 2) + 3 * 10 + 7] = 1000000;
  u32[(tableOff >>> 2) + 3 * 10 + 8] = 888888;
  exp.__world_shop_table_ptr.value = tableOff;
  const desc = (type, rarity) => (rarity << 8) | type;
  assert.equal(exp.__world_shop_price(desc(3, 0), 0), 7n);
  assert.equal(exp.__world_shop_price(desc(3, 5), 0), 0n);
  assert.equal(exp.__world_shop_price(desc(3, 6), 0), 50000n);
  assert.equal(exp.__world_shop_price(desc(3, 6), 135), 32500n);
  assert.equal(exp.__world_shop_price(desc(3, 7), 175), 250000n);
  assert.equal(exp.__world_shop_price(desc(3, 6), 199), 500n);
  assert.equal(exp.__world_shop_price(desc(3, 8), 3), 444444n);
});

test('mobile fake-landscape touch taps hit rotated overlays, checkboxes animate smoothly, and split teammate minimap dots draw both halves', async () => {
  const listeners = new Map();
  const drawnArcs = [];
  const drawnFillRects = [];
  class FakeCanvasRenderingContext2D {
    constructor(canvas) {
      this.canvas = canvas;
      this.font = '14px Game';
      this.fillStyle = '#ffffff';
      this.strokeStyle = '#000000';
      this.lineWidth = 2;
      this.globalAlpha = 1;
      this._m = { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
      this._stack = [];
    }
    save() { this._stack.push({ m: { ...this._m }, fillStyle: this.fillStyle, alpha: this.globalAlpha }); }
    restore() {
      const s = this._stack.pop();
      if (s) { this._m = s.m; this.fillStyle = s.fillStyle; this.globalAlpha = s.alpha; }
    }
    clip() {}
    setTransform(a, b, c, d, e, f) { this._m = { a, b, c, d, e, f }; }
    getTransform() { return { ...this._m }; }
    beginPath() {}
    closePath() {}
    moveTo() {}
    lineTo() {}
    quadraticCurveTo() {}
    rect() {}
    roundRect() {}
    arc(x, y, r, s, e, ccw) { this._lastArc = { x, y, r, s, e, ccw }; }
    fill() {
      if (this._lastArc) {
        drawnArcs.push({ ...this._lastArc, fillStyle: this.fillStyle });
      }
    }
    stroke() {}
    fillRect(x, y, w, h) { drawnFillRects.push({ x, y, w, h, fillStyle: this.fillStyle }); }
    strokeRect() {}
    measureText(text) { return { width: String(text).length * 9 }; }
    fillText() {}
    strokeText() {}
    drawImage() {}
  }

  // Portrait phone fake-landscape: viewport rect is 400w x 800h, canvas backing store is 1600w x 800h (DPR=2).
  // CSS rotates canvas 90° clockwise: canvas (x, y) maps to client (rect.right - y * rect.width / canvas.height, rect.top + x * rect.height / canvas.width).
  const rect = { left: 0, top: 0, right: 400, bottom: 800, width: 400, height: 800 };
  const mainCanvas = {
    id: 'canvas',
    width: 1600,
    height: 800,
    dataset: { fakeLandscape: 'true' },
    style: { cursor: '' },
    getBoundingClientRect: () => rect,
    addEventListener(type, fn) {
      if (!listeners.has(type)) listeners.set(type, []);
      listeners.get(type).push(fn);
    },
    dispatchEvent() {},
  };
  const canvasToFakeLandscapeClient = (x, y) => ({
    clientX: rect.right - (y * rect.width) / mainCanvas.height,
    clientY: rect.top + (x * rect.height) / mainCanvas.width,
  });

  const heap = new ArrayBuffer(6 * 1024 * 1024);
  const HEAPU8 = new Uint8Array(heap);
  const HEAPU32 = new Uint32Array(heap);
  const HEAPF32 = new Float32Array(heap);
  const HEAPF64 = new Float64Array(heap);
  const writeSso = (ptr, str) => {
    const enc = Buffer.from(str);
    HEAPU8.set(enc, ptr);
    HEAPU8[ptr + 11] = enc.length;
  };

  // Seed WASM ECS with active world, a split guildmate (Part 0 skin=9 at (100,200), Part 1 skin=10 at (350,420)).
  HEAPU8[5440332] = 1;
  const ECS = 5440344;
  const ent0 = 5600000, ent1 = 5600500;
  const pc0 = 5601000, pc1 = 5601500;
  const tr0 = 5602000, tr1 = 5602500;
  const nc0 = 5603000, nc1 = 5603500;
  const guild = 5610000, guildList = 5616000;
  const playerList = 5616100, nameList = 5616200;
  const splitBuf = 5616400;

  HEAPU32[(ent0 + 28) >>> 2] = 0x10001;
  HEAPU32[(ent1 + 28) >>> 2] = 0x10002;
  HEAPU32[(ent0 + 68) >>> 2] = pc0; HEAPU32[(ent0 + 84) >>> 2] = tr0;
  HEAPU32[(ent1 + 68) >>> 2] = pc1; HEAPU32[(ent1 + 84) >>> 2] = tr1;
  HEAPU32[pc0 >>> 2] = ent0; HEAPU8[pc0 + 16] = 9;
  HEAPU32[pc1 >>> 2] = ent1; HEAPU8[pc1 + 16] = 10;
  HEAPU8[tr0 + 352] = 1; HEAPF64[(tr0 + 360) >>> 3] = 100; HEAPF64[(tr0 + 368) >>> 3] = 200;
  HEAPU8[tr1 + 352] = 0; HEAPF32[(tr1 + 12) >>> 2] = 350; HEAPF32[(tr1 + 16) >>> 2] = 420;
  HEAPU32[nc0 >>> 2] = ent0; writeSso(nc0 + 12, 'SplitMate');
  HEAPU32[nc1 >>> 2] = ent1; writeSso(nc1 + 12, 'SplitMate');

  HEAPU32[(ECS + 84) >>> 2] = 2; HEAPU32[(ECS + 92) >>> 2] = playerList;
  HEAPU32[playerList >>> 2] = pc0; HEAPU32[(playerList + 4) >>> 2] = pc1;
  HEAPU32[(ECS + 636) >>> 2] = 2; HEAPU32[(ECS + 644) >>> 2] = nameList;
  HEAPU32[nameList >>> 2] = nc0; HEAPU32[(nameList + 4) >>> 2] = nc1;
  HEAPU32[(ECS + 1028) >>> 2] = 1; HEAPU32[(ECS + 1036) >>> 2] = guildList;
  HEAPU32[guildList >>> 2] = guild;
  HEAPU8[guild + 2444] = 1;
  HEAPU32[(guild + 3568) >>> 2] = ent0;
  writeSso(guild + 32, 'SplitMate');

  const uiBridgePtr = 5620000;
  const readBridgeCString = (offset) => {
    let end = offset;
    while (end < HEAPU8.length && HEAPU8[end] !== 0) ++end;
    return Buffer.from(HEAPU8.subarray(offset, end)).toString('utf8');
  };
  const token = 'b'.repeat(64);
  const prefs = { autoSwitchTalents: false, hideLowRarityDrops: false };
  const presets = { activeSlot: -1, slots: Array.from({ length: 5 }, (_, slot) => ({ slot, saved: false, count: 0 })) };
  const prefPosts = [];
  const langPosts = [];
  const presetPosts = [];
  const runtime = {
    HEAPU8,
    HEAPU32,
    HEAPF32,
    HEAPF64,
    asm: { __world_ui_bridge_ptr: () => uiBridgePtr },
  };
  const guildCmdPosts = [];
  const dispatchedWinEvents = [];
  const origArcFn = FakeCanvasRenderingContext2D.prototype.arc;
  const origSaveFn = FakeCanvasRenderingContext2D.prototype.save;
  const origRestoreFn = FakeCanvasRenderingContext2D.prototype.restore;
  const origStrokeRectFn = FakeCanvasRenderingContext2D.prototype.strokeRect;
  const window = {
    devicePixelRatio: 2,
    __worldSplitMinimapBuf: splitBuf,
    location: { href: 'http://localhost:8490/' },
    localStorage: { getItem: (k) => (k === 'cp6_player_id' ? token : null), setItem: () => {} },
    Module: runtime,
    setTimeout,
    clearTimeout,
    dispatchEvent(ev) { dispatchedWinEvents.push(ev); },
    addEventListener(type, fn) {
      if (!listeners.has(type)) listeners.set(type, []);
      listeners.get(type).push(fn);
    },
    async fetch(url, init) {
      if (url === '/world/accounts/guild-ui') {
        if (init?.method === 'POST') {
          guildCmdPosts.push(JSON.parse(init.body));
        }
        return { ok: true, status: 200, json: async () => ({ inGuild: true, isLeader: true }) };
      }
      if (url === '/world/accounts/preferences') {
        if (init?.method === 'POST') {
          const patch = JSON.parse(init.body);
          Object.assign(prefs, patch);
          if (patch.autoSwitchTalents !== undefined || patch.hideLowRarityDrops !== undefined) {
            prefPosts.push(patch);
          }
          if (typeof patch.language === 'string') {
            langPosts.push(patch.language);
          }
        }
        return { ok: true, status: 200, json: async () => ({ ...prefs }) };
      }
      if (url === '/world/accounts/talent-presets') {
        if (init?.method === 'POST') {
          const body = JSON.parse(init.body);
          presetPosts.push(body);
          if (body.action === 'save') {
            presets.slots[body.slot] = { slot: body.slot, saved: true, count: 4 };
            presets.activeSlot = body.slot;
          } else if (body.action === 'load') {
            presets.activeSlot = body.slot;
          } else if (body.action === 'delete') {
            presets.slots[body.slot] = { slot: body.slot, saved: false, count: 0 };
            if (presets.activeSlot === body.slot) presets.activeSlot = -1;
          }
        }
        return { ok: true, status: 200, json: async () => JSON.parse(JSON.stringify(presets)) };
      }
      if (url === '/world/accounts/chat-preferences') {
        return { ok: true, status: 200, json: async () => ({ superCraftChat: true }) };
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
  };
  const document = {
    documentElement: { lang: 'en-US' },
    getElementById: (id) => (id === 'canvas' ? mainCanvas : null),
  };
  vm.runInNewContext(localSource, {
    window,
    document,
    navigator: { language: 'zh-CN' },
    URL,
    Event,
    performance,
    fetch: window.fetch,
    CanvasRenderingContext2D: FakeCanvasRenderingContext2D,
    TextDecoder,
    TextEncoder,
  });
  await new Promise((resolve) => setTimeout(resolve, 15));

  // Native WASM UI controls: save/restore/strokeRect/arc are never wrapped on Canvas2D.
  assert.strictEqual(FakeCanvasRenderingContext2D.prototype.save, origSaveFn);
  assert.strictEqual(FakeCanvasRenderingContext2D.prototype.restore, origRestoreFn);
  assert.strictEqual(FakeCanvasRenderingContext2D.prototype.strokeRect, origStrokeRectFn);
  assert.equal(window.__worldExtendedUi.getBridgePtr(), uiBridgePtr);

  const ctx = new FakeCanvasRenderingContext2D(mainCanvas);
  // First preMainLoop pushes localized en_US Settings checkbox labels into the WASM UI bridge.
  runtime.preMainLoop();
  assert.equal(HEAPU32[(uiBridgePtr + 24) >>> 2], 1, 'Expected initial stringsGen = 1');
  assert.equal(readBridgeCString(uiBridgePtr + 256), 'Auto-switch talents');
  assert.equal(readBridgeCString(uiBridgePtr + 512), 'Hide drops below Legendary');

  // Simulate native WASM Game Settings drawing both checkboxes + user toggling autoSwitchTalents.
  HEAPU8[uiBridgePtr + 23] = 1; // settingsVisibleFlag
  HEAPF32.set([140, 380, 360, 409, 1.0, 140, 425, 420, 454, 1.0], (uiBridgePtr + 64) >>> 2);
  HEAPU8[uiBridgePtr + 8] = 1; // autoSwitchTalents toggled by WASM UiControl
  HEAPU32[(uiBridgePtr + 12) >>> 2] = 1; // settingsDirtySeq++
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 5));
  assert.equal(prefPosts.length, 1);
  assert.equal(prefPosts[0].autoSwitchTalents, true);
  assert.equal(window.__worldExtendedUi.getSettingsRows().length, 2);

  // Simulate native WASM Talents panel drawing 5 preset buttons (left-click only, no hover/right-click):
  // left-click empty slot 0 -> save, left-click active slot 0 -> no-op,
  // left-click empty slot 1 -> save, left-click saved slot 0 -> load, right-click (kind=2) ignored.
  HEAPU8[uiBridgePtr + 22] = 1; // talentsVisibleFlag
  for (let slot = 0; slot < 5; ++slot) {
    HEAPF32.set([1176, 180 + slot * 33, 1201, 205 + slot * 33, 1.0], (uiBridgePtr + 112 + slot * 20) >>> 2);
  }
  HEAPU8[uiBridgePtr + 20] = 1; // kind=1 (left click)
  HEAPU8[uiBridgePtr + 21] = 0; // slot=0 (empty -> save)
  HEAPU32[(uiBridgePtr + 16) >>> 2] = 1;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.equal(presetPosts.length, 1);
  assert.deepEqual(presetPosts[0], { action: 'save', slot: 0 });
  assert.equal(window.__worldExtendedUi.getTalentButtons().length, 5);

  // Next preMainLoop syncs activeSlot=0 and savedMask=0b00001 into WASM bridge.
  runtime.preMainLoop();
  assert.equal(HEAPU8[uiBridgePtr + 10], 0);
  assert.equal(HEAPU8[uiBridgePtr + 11], 1);

  // Clicking already-active slot 0 is a no-op; right-click (kind=2) is ignored;
  // left-click empty slot 1 saves slot 1; left-click saved slot 0 loads slot 0.
  HEAPU8[uiBridgePtr + 20] = 1; HEAPU8[uiBridgePtr + 21] = 0; HEAPU32[(uiBridgePtr + 16) >>> 2] = 2;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  HEAPU8[uiBridgePtr + 20] = 2; HEAPU8[uiBridgePtr + 21] = 1; HEAPU32[(uiBridgePtr + 16) >>> 2] = 3;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  HEAPU8[uiBridgePtr + 20] = 1; HEAPU8[uiBridgePtr + 21] = 1; HEAPU32[(uiBridgePtr + 16) >>> 2] = 4;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  HEAPU8[uiBridgePtr + 20] = 1; HEAPU8[uiBridgePtr + 21] = 0; HEAPU32[(uiBridgePtr + 16) >>> 2] = 5;
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.deepEqual(presetPosts, [
    { action: 'save', slot: 0 },
    { action: 'save', slot: 1 },
    { action: 'load', slot: 0 },
  ]);

  // Minimap dot sync: CanvasRenderingContext2D.prototype.arc must NEVER be wrapped,
  // and preMainLoop writes SplitMate's missing sibling Part 1 handle (0x10002, guild=0)
  // directly into window.__worldSplitMinimapBuf for native Wasm f2242 -> f870 rendering!
  assert.strictEqual(FakeCanvasRenderingContext2D.prototype.arc, origArcFn,
    'CanvasRenderingContext2D.prototype.arc must remain unwrapped at native speed');
  runtime.preMainLoop();
  assert.equal(HEAPU32[splitBuf >>> 2], 1, 'Expected 1 sibling handle in split minimap buffer');
  assert.equal(HEAPU32[(splitBuf + 4) >>> 2], 0x10002, 'Expected sibling Part 1 handle 0x10002');
  assert.equal(HEAPU8[splitBuf + 8], 0, 'Expected guild cyan flag (0) for guildmate sibling');

  // Custom guild slash commands (/guild-merge & /guild-squad): pressing Enter must submit
  // to /world/accounts/guild-ui, clear the input, and NEVER dispatch Escape on window
  // (which previously toggled the Settings menu open).
  dispatchedWinEvents.length = 0;
  guildCmdPosts.length = 0;
  for (const cmd of ['/guild-merge LeaderB', '/guild-squad only']) {
    const inputEvents = [];
    const fakeInput = {
      className: 'textInput',
      value: cmd,
      isConnected: true,
      blur() {},
      dispatchEvent(ev) { inputEvents.push(ev?.type || ''); },
    };
    let prevented = false, stopped = false;
    for (const fn of listeners.get('keydown') || []) {
      fn({
        key: 'Enter',
        keyCode: 13,
        target: fakeInput,
        preventDefault: () => { prevented = true; },
        stopImmediatePropagation: () => { stopped = true; },
      });
    }
    assert.equal(prevented, true, cmd);
    assert.equal(stopped, true, cmd);
    assert.equal(fakeInput.value, '', cmd);
    assert.ok(inputEvents.includes('input'), `Expected input event after clearing ${cmd}`);
  }
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.deepEqual(
    guildCmdPosts.map((p) => p.command),
    ['/guild-merge LeaderB', '/guild-squad only'],
  );
  assert.equal(
    dispatchedWinEvents.some((ev) => ev?.key === 'Escape' || ev?.keyCode === 27),
    false,
    'Guild slash command Enter must NEVER dispatch Escape on window',
  );

  // Authoritative client language sync: despite Chinese navigator.language ('zh-CN')
  // and Chinese chat words drawn on canvas ('公会', '设置'), document.documentElement.lang ('en-US')
  // must govern the reported server language, and switching documentElement.lang to 'zh-CN' updates it.
  runtime.preMainLoop();
  ctx.fillText('公会', 40, 700);
  ctx.fillText('设置', 40, 720);
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.ok(langPosts.length >= 1 && langPosts.every((lang) => lang === 'en_US'),
    `Expected only en_US language posts while documentElement.lang=en-US, got ${JSON.stringify(langPosts)}`);
  document.documentElement.lang = 'zh-CN';
  const genBeforeZh = HEAPU32[(uiBridgePtr + 24) >>> 2];
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.equal(langPosts.at(-1), 'zh_CN',
    `Expected language sync to switch to zh_CN when documentElement.lang updates, got ${JSON.stringify(langPosts)}`);
  assert.ok(HEAPU32[(uiBridgePtr + 24) >>> 2] > genBeforeZh,
    'Expected stringsGen to increment when language switches to zh_CN');
  assert.equal(readBridgeCString(uiBridgePtr + 256), '联动切换天赋');
  assert.equal(readBridgeCString(uiBridgePtr + 512), '隐藏传奇以下花瓣掉落');
});

test('authoritative WASM locale sync retries non-200 & reconnects, and live Antennae world frames incur zero Canvas hook overhead', async () => {
  const counts = {
    getTransform: 0,
    measureText: 0,
    fillStyleGet: 0,
    strokeStyleGet: 0,
    globalAlphaGet: 0,
    getBoundingClientRect: 0,
  };
  const listeners = new Map();
  const drawnFillRects = [];
  const drawnTexts = [];
  class BenchCtx {
    constructor(canvas) {
      this.canvas = canvas;
      this.font = '700 14px Game';
      this._fillStyle = '#ffffff';
      this._strokeStyle = '#000000';
      this.lineWidth = 2;
      this._globalAlpha = 1;
      this._m = { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
    }
    get fillStyle() { counts.fillStyleGet++; return this._fillStyle; }
    set fillStyle(v) { this._fillStyle = v; }
    get strokeStyle() { counts.strokeStyleGet++; return this._strokeStyle; }
    set strokeStyle(v) { this._strokeStyle = v; }
    get globalAlpha() { counts.globalAlphaGet++; return this._globalAlpha; }
    set globalAlpha(v) { this._globalAlpha = v; }
    save() {}
    restore() {}
    clip() {}
    setTransform(a, b, c, d, e, f) { this._m = { a, b, c, d, e, f }; }
    getTransform() { counts.getTransform++; return { ...this._m }; }
    beginPath() {}
    closePath() {}
    moveTo() {}
    lineTo() {}
    quadraticCurveTo() {}
    bezierCurveTo() {}
    arcTo() {}
    rect() {}
    roundRect() {}
    arc() {}
    fill() {}
    stroke() {}
    fillRect(x, y, w, h) { drawnFillRects.push({ x, y, w, h, fillStyle: this._fillStyle }); }
    strokeRect() {}
    clearRect() {}
    measureText(text) { counts.measureText++; return { width: String(text).length * 8 }; }
    fillText(text, x, y) { drawnTexts.push({ kind: 'fill', text: String(text), x, y }); }
    strokeText(text, x, y) { drawnTexts.push({ kind: 'stroke', text: String(text), x, y }); }
    drawImage() {}
  }

  const nativeMethods = {};
  const panelMethodNames = [
    'beginPath', 'moveTo', 'lineTo', 'quadraticCurveTo', 'bezierCurveTo', 'arcTo',
    'rect', 'arc', 'fill', 'stroke', 'fillRect', 'strokeRect', 'save', 'restore', 'clip',
  ];
  const textMethodNames = ['fillText', 'strokeText', 'roundRect', 'drawImage'];
  const allNativeNames = [...panelMethodNames, ...textMethodNames];
  for (const name of allNativeNames) nativeMethods[name] = BenchCtx.prototype[name];

  const mainCanvas = {
    id: 'canvas',
    width: 1280,
    height: 720,
    dataset: {},
    style: { cursor: '' },
    getBoundingClientRect: () => {
      counts.getBoundingClientRect++;
      return { left: 0, top: 0, right: 1280, bottom: 720, width: 1280, height: 720 };
    },
    addEventListener(type, fn) {
      if (!listeners.has(type)) listeners.set(type, []);
      listeners.get(type).push(fn);
    },
    dispatchEvent() {},
  };

  const heap = new ArrayBuffer(6 * 1024 * 1024);
  const HEAPU8 = new Uint8Array(heap);
  const HEAPU32 = new Uint32Array(heap);
  const HEAPF32 = new Float32Array(heap);
  const HEAPF64 = new Float64Array(heap);
  // Seed WASM live locale string at 5989556 ("en_US") with init flag 5989568 = 1,
  // while <html lang="en"> is uninitialized and navigator.language is "zh-CN".
  const encLang = Buffer.from('en_US');
  HEAPU8.set(encLang, 5989556);
  HEAPU8[5989567] = encLang.length;
  HEAPU8[5989568] = 1;
  HEAPU8[5440332] = 1; // worldActive = 1, no squad/guild split teammates.

  const token = 'c'.repeat(64);
  const langPosts = [];
  let failFirstLangPost = true;
  const runtime = { HEAPU8, HEAPU32, HEAPF32, HEAPF64 };
  const window = {
    devicePixelRatio: 1,
    location: { href: 'http://localhost:8490/' },
    localStorage: { getItem: (k) => (k === 'cp6_player_id' ? token : null), setItem: () => {} },
    Module: runtime,
    setTimeout,
    clearTimeout,
    addEventListener(type, fn) {
      if (!listeners.has(type)) listeners.set(type, []);
      listeners.get(type).push(fn);
    },
    async fetch(url, init) {
      if (url === '/world/accounts/preferences') {
        if (init?.method === 'POST') {
          const patch = JSON.parse(init.body);
          if (typeof patch.language === 'string') {
            langPosts.push({ lang: patch.language, failed: failFirstLangPost });
            if (failFirstLangPost) {
              failFirstLangPost = false;
              return { ok: false, status: 401, json: async () => ({ error: 'unauthorized' }) };
            }
          }
        }
        return { ok: true, status: 200, json: async () => ({ autoSwitchTalents: false, hideLowRarityDrops: false }) };
      }
      return { ok: true, status: 200, json: async () => ({}) };
    },
  };
  const document = {
    documentElement: { lang: 'en' },
    getElementById: (id) => (id === 'canvas' ? mainCanvas : null),
  };
  vm.runInNewContext(localSource, {
    window,
    document,
    navigator: { language: 'zh-CN' },
    URL,
    performance,
    fetch: window.fetch,
    CanvasRenderingContext2D: BenchCtx,
    TextDecoder,
  });

  // 1. First preMainLoop reads live WASM 5989556 ("en_US") despite <html lang="en"> and zh-CN browser,
  //    receives HTTP 401, and does NOT stick: reconnecting WebSocket resets cache and immediately retries!
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.equal(langPosts.length, 1);
  assert.deepEqual(langPosts[0], { lang: 'en_US', failed: true });

  window.__worldLocal.socket('wss://world-map-0.s.m28n.net/');
  runtime.preMainLoop();
  await new Promise((resolve) => setTimeout(resolve, 10));
  assert.equal(langPosts.length, 2);
  assert.deepEqual(langPosts[1], { lang: 'en_US', failed: false });

  // 2. Live world frame with no panel, chat bar, or squad popup active must restore
  //    ALL 19 CanvasRenderingContext2D.prototype methods (14 shape/path + arc +
  //    fillText/strokeText/roundRect/drawImage) to exact native functions!
  for (const name of allNativeNames) {
    assert.strictEqual(BenchCtx.prototype[name], nativeMethods[name],
      `Expected ${name} to be restored to exact native method during live world rendering`);
  }

  // 3. Simulate a dense Eternal Antennae frame + playfield combat clicks & mouse moves:
  //    clicking the center/left-center playfield (400, 300) must NOT wake any Canvas hook,
  //    and moving the mouse must incur ZERO getBoundingClientRect calls!
  counts.getTransform = 0;
  counts.measureText = 0;
  counts.fillStyleGet = 0;
  counts.strokeStyleGet = 0;
  counts.globalAlphaGet = 0;
  counts.getBoundingClientRect = 0;
  for (const fn of listeners.get('pointermove') || []) {
    fn({ type: 'pointermove', clientX: 640, clientY: 360 });
  }
  for (const fn of listeners.get('mousemove') || []) {
    fn({ type: 'mousemove', clientX: 640, clientY: 360 });
  }
  assert.equal(counts.getBoundingClientRect, 0,
    `Expected 0 getBoundingClientRect calls on combat mousemove, got ${counts.getBoundingClientRect}`);
  for (const fn of listeners.get('pointerdown') || []) {
    fn({ type: 'pointerdown', clientX: 400, clientY: 300, button: 0 });
  }
  for (const name of allNativeNames) {
    assert.strictEqual(BenchCtx.prototype[name], nativeMethods[name],
      `Combat click at (400, 300) must NOT wake ${name}`);
  }
  const ctx = new BenchCtx(mainCanvas);
  const fakeSprite = { width: 64, height: 64 };
  const mobNames = ['Bee', 'Hornet', 'Ladybug', 'Centipede', 'Spider', 'Common', 'Ultra', 'Super', '12.3k'];
  for (let i = 0; i < 500; ++i) {
    const label = mobNames[i % mobNames.length];
    ctx.strokeText(label, 100 + i, 200);
    ctx.fillText(label, 100 + i, 200);
  }
  for (let i = 0; i < 20; ++i) ctx.roundRect(10 * i, 10, 60, 24, 4);
  for (let i = 0; i < 50; ++i) ctx.drawImage(fakeSprite, 10 * i, 50, 32, 32);
  assert.equal(counts.getTransform, 0, `Expected 0 getTransform calls on Antennae world frame, got ${counts.getTransform}`);
  assert.equal(counts.measureText, 0, `Expected 0 measureText calls on Antennae world frame, got ${counts.measureText}`);
  assert.equal(counts.fillStyleGet, 0, `Expected 0 fillStyle gets on Antennae world frame, got ${counts.fillStyleGet}`);
  assert.equal(counts.strokeStyleGet, 0, `Expected 0 strokeStyle gets on Antennae world frame, got ${counts.strokeStyleGet}`);
  assert.equal(counts.globalAlphaGet, 0, `Expected 0 globalAlpha gets on Antennae world frame, got ${counts.globalAlphaGet}`);

  // 4. Pressing Enter wakes ONLY chat text hooks (fillText/roundRect/drawImage) while keeping
  //    all 14 shape/path methods AND strokeText native, with 0 globalAlpha/getTransform hits on mob labels!
  for (const fn of listeners.get('keydown') || []) {
    fn({ key: 'Enter', code: 'Enter', keyCode: 13 });
  }
  assert.notStrictEqual(BenchCtx.prototype.fillText, nativeMethods.fillText,
    'Enter must wake fillText so Super Craft checkbox can render');
  assert.strictEqual(BenchCtx.prototype.strokeText, nativeMethods.strokeText,
    'Enter must keep strokeText native during combat with chat open');
  for (const name of panelMethodNames) {
    assert.strictEqual(BenchCtx.prototype[name], nativeMethods[name],
      `Enter must keep panel method ${name} native during combat with chat open`);
  }
  counts.getTransform = 0;
  counts.measureText = 0;
  counts.globalAlphaGet = 0;
  for (let i = 0; i < 500; ++i) {
    const label = mobNames[i % mobNames.length];
    ctx.strokeText(label, 100 + i, 200);
    ctx.fillText(label, 100 + i, 200);
  }
  assert.equal(counts.getTransform, 0, `Expected 0 getTransform calls with chat open, got ${counts.getTransform}`);
  assert.equal(counts.measureText, 0, `Expected 0 measureText calls with chat open, got ${counts.measureText}`);
  assert.equal(counts.globalAlphaGet, 0, `Expected 0 globalAlpha gets with chat open, got ${counts.globalAlphaGet}`);

  // 5. Receiving a pink Squad Join Request in WASM chat memory automatically wakes squad popup
  //    translation on the very same preMainLoop while keeping panel shape methods native!
  {
    const text = 'BetterGodPig requested to join your squad.';
    const entry = 5818040;
    const linesPtr = 4096;
    const spansPtr = 4224;
    const textPtr = 4608;
    const encoded = Buffer.from(text, 'utf8');
    HEAPU8.set(encoded, textPtr);
    HEAPU8[entry + 19] = 1;
    HEAPU32[(entry + 44) >>> 2] = 6;
    HEAPU32[(entry + 4) >>> 2] = 1;
    HEAPU32[(entry + 12) >>> 2] = linesPtr;
    HEAPU32[linesPtr >>> 2] = 1;
    HEAPU32[(linesPtr + 8) >>> 2] = spansPtr;
    HEAPU8[spansPtr + 52] = 0;
    const textSpan = spansPtr + 4;
    HEAPU8[textSpan + 32] = 255;
    HEAPU8[textSpan + 33] = 148;
    HEAPU8[textSpan + 34] = 201;
    HEAPU32[(textSpan + 20) >>> 2] = textPtr;
    HEAPU32[(textSpan + 24) >>> 2] = encoded.length;
    HEAPU8[textSpan + 31] = 0x80;
    HEAPU8[5818032] = 1;
    runtime.preMainLoop();
    assert.notStrictEqual(BenchCtx.prototype.strokeText, nativeMethods.strokeText,
      'Squad Join Request chat notice must wake strokeText before Frame 1');
    for (const name of panelMethodNames) {
      assert.strictEqual(BenchCtx.prototype[name], nativeMethods[name],
        `Squad Join Request must keep panel method ${name} native`);
    }
    drawnTexts.length = 0;
    ctx.fillText('Squad Invite', 170, 120);
    ctx.fillText('Invited by: BetterGodPig', 170, 145);
    ctx.fillText('Join', 135, 180);
    assert.ok(drawnTexts.some((e) => e.text === 'Join Request'));
    assert.ok(drawnTexts.some((e) => e.text === 'Applicant: BetterGodPig'));
    assert.ok(drawnTexts.some((e) => e.text === 'Accept'));
  }

  // 6. Clicking the top-left UI corner wakes panel hooks for Guild Officer controls,
  //    while save/restore/strokeRect stay permanently native (Settings & Talents now live in WASM).
  for (const fn of listeners.get('pointerdown') || []) {
    fn({ type: 'pointerdown', clientX: 30, clientY: 30, button: 0 });
  }
  assert.notStrictEqual(BenchCtx.prototype.fillRect, nativeMethods.fillRect,
    'Clicking UI corner must wake panel hooks immediately before Frame 1');
  assert.strictEqual(BenchCtx.prototype.save, nativeMethods.save);
  assert.strictEqual(BenchCtx.prototype.restore, nativeMethods.restore);
  assert.strictEqual(BenchCtx.prototype.strokeRect, nativeMethods.strokeRect);
});

test('Native 200-member Guild UI deduplicates fetches, hides pagination, and resists stale GET overwrites during Officer updates', async () => {
  let nowMs = 10000;
  let getCount = 0;
  const pendingGets = [];
  const pendingPosts = [];
  const guildPayload = (officerNames = []) => ({
    inGuild: true,
    name: 'MainGuild',
    tag: 'MN',
    leaderName: 'Crystal_awa',
    totalMembers: 150,
    ownMembers: 150,
    maxMembers: 200,
    page: 0,
    pageCount: 1,
    pageSize: 200,
    officerCount: officerNames.length,
    maxOfficers: 10,
    isLeader: true,
    isOfficer: false,
    subGuildNames: [],
    leaderNames: ['Crystal_awa'],
    officerNames,
    memberNames: ['Crystal_awa', 'Member101'],
    memberRawNames: ['Crystal_awa', 'Member101'],
  });
  class FakeCtx {
    constructor(canvas) {
      this.canvas = canvas;
      this.font = '700 16px Game';
      this.fillStyle = '#ffffff';
      this.strokeStyle = '#000000';
      this.lineWidth = 2;
      this.globalAlpha = 1;
      this.textAlign = 'center';
      this.textBaseline = 'middle';
    }
    save() {}
    restore() {}
    setTransform() {}
    getTransform() { return { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 }; }
    measureText(text) { return { width: String(text || '').length * 9 }; }
    fillText() {}
    strokeText() {}
    fillRect() {}
    clearRect() {}
    beginPath() {}
    moveTo() {}
    lineTo() {}
    arcTo() {}
    closePath() {}
    fill() {}
    stroke() {}
    clip() {}
    drawImage() {}
  }
  const mainCanvas = { id: 'canvas', width: 1280, height: 720, style: {}, getBoundingClientRect: () => ({ left: 0, top: 0, width: 1280, height: 720 }) };
  const ctx = new FakeCtx(mainCanvas);
  const window = {
    location: { protocol: 'http:', host: '127.0.0.1:8490', href: 'http://127.0.0.1:8490/', origin: 'http://127.0.0.1:8490' },
    Module: {},
    localStorage: { getItem: (k) => (k === 'cp6_player_id' ? 'a'.repeat(64) : null), setItem() {}, removeItem() {} },
    sessionStorage: { getItem: () => null, setItem() {}, removeItem() {} },
    CanvasRenderingContext2D: FakeCtx,
    PointerEvent: function PointerEvent() {},
    addEventListener() {},
    removeEventListener() {},
    dispatchEvent() { return true; },
    fetch: (url, init = {}) => {
      if (String(url).includes('/world/accounts/guild-ui')) {
        const method = String(init.method || 'GET').toUpperCase();
        if (method === 'GET') {
          ++getCount;
          return new Promise((resolve) => { pendingGets.push(resolve); });
        }
        const body = JSON.parse(String(init.body || '{}'));
        return new Promise((resolve) => { pendingPosts.push({ body, resolve }); });
      }
      return Promise.resolve({ ok: true, status: 200, json: async () => ({}), text: async () => '{}' });
    },
  };
  const sandbox = {
    window,
    self: window,
    globalThis: null,
    document: {
      documentElement: { lang: 'en-US' },
      getElementById: (id) => (id === 'canvas' ? mainCanvas : null),
      querySelector: () => null,
      addEventListener() {},
    },
    navigator: { language: 'en-US' },
    performance: { now: () => nowMs },
    CanvasRenderingContext2D: FakeCtx,
    URL,
    setTimeout,
    clearTimeout,
    setInterval: () => 0,
    clearInterval() {},
    requestAnimationFrame: (cb) => setTimeout(cb, 0),
    console,
    Uint8Array,
    Uint32Array,
    Int32Array,
    Float32Array,
    DataView,
    ArrayBuffer,
    TextEncoder,
    TextDecoder,
    Map,
    Set,
    WeakMap,
    WeakSet,
    Promise,
  };
  sandbox.globalThis = sandbox;
  vm.runInNewContext(localSource, sandbox, { filename: 'web/local.js' });

  // 1. Opening Guild panel across 10 consecutive animation frames (each calling clearRect)
  //    must trigger ONLY 1 GET /world/accounts/guild-ui, never hammering every frame!
  ctx.clearRect(0, 0, 1280, 720);
  ctx.fillText('Members (150)', 640, 140);
  assert.equal(getCount, 1, 'First guild header draw should issue 1 GET');
  pendingGets.shift()({ ok: true, json: async () => guildPayload([]) });
  await new Promise((r) => setTimeout(r, 5));
  assert.equal(window.__worldGuildUi.getState().pageSize, 200);
  assert.equal(window.__worldGuildUi.getState().pageCount, 1);
  assert.equal('setPage' in window.__worldGuildUi, false, 'Pagination API must be removed for native 200-member guilds');

  for (let frame = 0; frame < 10; ++frame) {
    nowMs += 16;
    ctx.clearRect(0, 0, 1280, 720);
    ctx.fillText('Members (150)', 640, 140);
  }
  assert.equal(getCount, 1, 'Subsequent frames within 1500ms must NOT re-fire GET after clearRect');

  // 2. Stale in-flight GET returning old officerNames=[] must NOT overwrite optimistic Officer toggle!
  nowMs += 2000;
  ctx.clearRect(0, 0, 1280, 720);
  ctx.fillText('Members (150)', 640, 140);
  assert.equal(getCount, 2, 'Periodic refresh after 2000ms should start a GET');
  const staleGet = pendingGets.shift();

  const promotePromise = window.__worldGuildUi.setOfficer('Member101', true);
  assert.deepEqual([...window.__worldGuildUi.getState().officerNames], ['Member101']);
  staleGet({ ok: true, json: async () => guildPayload([]) });
  await new Promise((r) => setTimeout(r, 5));
  assert.deepEqual([...window.__worldGuildUi.getState().officerNames], ['Member101'], 'Stale GET must NOT clear optimistic officer');
  assert.equal(pendingPosts.length, 1);
  assert.deepEqual(pendingPosts[0].body, { action: 'set-officer', name: 'Member101', officer: true });
  pendingPosts.shift().resolve({ ok: true, json: async () => guildPayload(['Member101']) });
  await promotePromise;
  assert.deepEqual([...window.__worldGuildUi.getState().officerNames], ['Member101']);
});

test('GPU canvas pools reuse case 75/76 layers and case 0/1 offscreens with strict state, clip, and eviction safety', () => {
  for (const withNativeReset of [true, false]) {
    let createdCanvases = 0;
    let createdOffscreens = 0;
    const drawImageCalls = [];
    const mainCanvas = { id: 'canvas', width: 1280, height: 720 };

    class MockCtx {
      constructor(canvas, opts = {}) {
        this.canvas = canvas;
        this.opts = opts;
        this.direction = 'ltr';
        this.fillStyle = '#000000';
        this.strokeStyle = '#000000';
        this.lineWidth = 1;
        this.lineCap = 'butt';
        this.lineJoin = 'miter';
        this.miterLimit = 10;
        this.font = '10px sans-serif';
        this.textAlign = 'start';
        this.textBaseline = 'alphabetic';
        this.globalAlpha = 1;
        this.globalCompositeOperation = 'source-over';
        this.lineDashOffset = 0;
        this.imageSmoothingEnabled = true;
        this._dash = [];
        this._m = { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
        this._stack = [];
        this._pathOps = [];
        this._clips = [];
        this._clearRects = [];
        this._resets = 0;
        this._lost = false;
      }
      save() {
        this._stack.push({
          m: { ...this._m },
          globalAlpha: this.globalAlpha,
          globalCompositeOperation: this.globalCompositeOperation,
          fillStyle: this.fillStyle,
          strokeStyle: this.strokeStyle,
          clipCount: this._clips.length,
        });
      }
      restore() {
        const s = this._stack.pop();
        if (!s) return;
        this._m = s.m;
        this.globalAlpha = s.globalAlpha;
        this.globalCompositeOperation = s.globalCompositeOperation;
        this.fillStyle = s.fillStyle;
        this.strokeStyle = s.strokeStyle;
        this._clips.length = s.clipCount;
      }
      beginPath() { this._pathOps = []; }
      rect(x, y, w, h) { this._pathOps.push({ op: 'rect', x, y, w, h }); }
      clip() { this._clips.push([...this._pathOps]); }
      setTransform(a, b, c, d, e, f) { this._m = { a, b, c, d, e, f }; }
      getTransform() { return { ...this._m }; }
      setLineDash(arr) { this._dash = [...arr]; }
      getLineDash() { return [...this._dash]; }
      clearRect(x, y, w, h) { this._clearRects.push({ x, y, w, h }); }
      fillText() {}
      strokeText() {}
      drawImage(...args) {
        if (this.canvas === mainCanvas) drawImageCalls.push({ alpha: this.globalAlpha, m: { ...this._m }, args });
      }
      isContextLost() { return this._lost; }
    }
    if (withNativeReset) {
      MockCtx.prototype.reset = function () {
        this._resets += 1;
        this._stack.length = 0;
        this._clips.length = 0;
        this._pathOps.length = 0;
        this._m = { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 };
        this.globalAlpha = 1;
        this.globalCompositeOperation = 'source-over';
        this.direction = 'inherit';
        this.fillStyle = '#000000';
        this.strokeStyle = '#000000';
        this.lineWidth = 1;
        this.lineCap = 'butt';
        this.lineJoin = 'miter';
        this.miterLimit = 10;
        this.font = '10px sans-serif';
        this.textAlign = 'start';
        this.textBaseline = 'alphabetic';
        this._dash = [];
        this.lineDashOffset = 0;
        this.imageSmoothingEnabled = true;
      };
    }

    class MockOffscreenCanvas {
      constructor(w, h) {
        createdOffscreens += 1;
        this.width = w;
        this.height = h;
        this._ctx = null;
      }
      getContext(type, opts) {
        if (!this._ctx) this._ctx = new MockCtx(this, opts);
        return this._ctx;
      }
    }

    const document = {
      getElementById: (id) => (id === 'canvas' ? mainCanvas : null),
      createElement: (tag) => {
        assert.equal(tag, 'canvas');
        createdCanvases += 1;
        const c = {
          width: 0,
          height: 0,
          _ctx: null,
          getContext(type, opts) {
            assert.equal(type, '2d');
            if (!this._ctx) this._ctx = new MockCtx(c, opts);
            return this._ctx;
          },
        };
        return c;
      },
    };
    const window = {
      location: { href: 'http://localhost:8490/' },
      localStorage: { getItem: () => null, setItem: () => {} },
      Module: {},
    };
    vm.runInNewContext(localSource, {
      window,
      URL,
      performance,
      CanvasRenderingContext2D: MockCtx,
      OffscreenCanvas: MockOffscreenCanvas,
      document,
    });

    const api = window.__worldLocal;
    const mainCtx = new MockCtx(mainCanvas);
    mainCtx.direction = 'rtl';
    mainCtx.fillStyle = '#ff00aa';
    mainCtx.strokeStyle = '#112233';
    mainCtx.lineWidth = 4;
    mainCtx.lineCap = 'round';
    mainCtx.lineJoin = 'bevel';
    mainCtx.miterLimit = 6;
    mainCtx.font = '700 18px Ubuntu';
    mainCtx.textAlign = 'center';
    mainCtx.setLineDash([5, 3]);
    mainCtx.lineDashOffset = 2;
    mainCtx.imageSmoothingEnabled = false;
    mainCtx.globalAlpha = 0.45;
    mainCtx.setTransform(2, 0, 0, 2, 310, 420);

    // 1. beginLayer / endLayer: 64px bucketing, clip + empty path hygiene, 9-arg blit,
    //    parent alpha preserved while layer alpha stays 1, and 0 extra allocations on reuse.
    const l1 = api.beginLayer(mainCtx, 100, 120, 205, 205);
    assert.equal(createdCanvases, 1);
    assert.equal(l1.canvas.width, 256);
    assert.equal(l1.canvas.height, 256);
    assert.equal(l1.globalAlpha, 1, 'Layer must keep globalAlpha=1 so parent alpha applies once on blit');
    assert.equal(l1.direction, 'rtl');
    assert.equal(l1.fillStyle, '#ff00aa');
    assert.equal(l1.strokeStyle, '#112233');
    assert.equal(l1.lineWidth, 4);
    assert.equal(l1.lineCap, 'round');
    assert.equal(l1.lineJoin, 'bevel');
    assert.equal(l1.miterLimit, 6);
    assert.equal(l1.font, '700 18px Ubuntu');
    assert.equal(l1.textAlign, 'center');
    assert.deepEqual(l1.getLineDash(), [5, 3]);
    assert.equal(l1.lineDashOffset, 2);
    assert.equal(l1.imageSmoothingEnabled, false);
    assert.deepEqual(l1.getTransform(), { a: 2, b: 0, c: 0, d: 2, e: 210, f: 300 });
    assert.deepEqual(l1._clips, [[{ op: 'rect', x: 0, y: 0, w: 205, h: 205 }]]);
    assert.equal(l1._pathOps.length, 0, 'beginPath() must clear clip rect before user drawing');

    // Nested depth-2 layer while l1 is checked out allocates a second surface, then returns cleanly to l1.
    const l2 = api.beginLayer(l1, 10, 20, 203, 207);
    assert.notEqual(l2, l1);
    assert.equal(createdCanvases, 2);
    assert.equal(l2.canvas.width, 256);
    assert.equal(l2.canvas.height, 256);
    assert.equal(api.endLayer(l2), l1);
    assert.equal(api.endLayer(l1), mainCtx);

    assert.equal(drawImageCalls.length, 1);
    assert.equal(drawImageCalls[0].alpha, 0.45);
    assert.deepEqual(drawImageCalls[0].m, { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 });
    assert.deepEqual(drawImageCalls[0].args, [l1.canvas, 0, 0, 205, 205, 100, 120, 205, 205]);
    // Main ctx transform was restored by endLayer.
    assert.deepEqual(mainCtx.getTransform(), { a: 2, b: 0, c: 0, d: 2, e: 310, f: 420 });

    // Reusing slightly varying sizes (201x209 -> still 256x256 bucket) allocates ZERO new canvases!
    for (let i = 0; i < 10; ++i) {
      const reused = api.beginLayer(mainCtx, 50, 60, 200 + (i % 8), 200 + (i % 7));
      assert.equal(api.endLayer(reused), mainCtx);
    }
    assert.equal(createdCanvases, 2, 'Bucketed layer reuse must not allocate new canvases');
    assert.equal(api.getCanvasPoolStats().layerHits, 10);

    // Oversized (>1024) and zero-sized layers are NOT pooled and free backing store immediately.
    const big = api.beginLayer(mainCtx, 0, 0, 1200, 300);
    assert.equal(big.canvas.width, 1200);
    assert.equal(big.canvas.height, 300);
    api.endLayer(big);
    assert.equal(big.canvas.width, 0);
    assert.equal(big.canvas.height, 0);

    const drawCountBeforeZero = drawImageCalls.length;
    const zero = api.beginLayer(mainCtx, 0, 0, 0, 50);
    api.endLayer(zero);
    assert.equal(drawImageCalls.length, drawCountBeforeZero, '0-width layer must skip drawImage');
    assert.equal(zero.canvas.width, 0);
    assert.equal(zero.canvas.height, 0);

    // Context-lost pooled layer is discarded instead of returned.
    const lostLayer = api.beginLayer(mainCtx, 0, 0, 200, 200);
    lostLayer._lost = true;
    api.endLayer(lostLayer);
    assert.equal(lostLayer.canvas.width, 0);

    // 2. acquireCanvas / releaseCanvas: exact size + flags key, OffscreenCanvas bypass,
    //    case 7 resize re-keying, context-lost discard, and LRU eviction cap (96).
    const beforeOff = createdCanvases;
    const cA = api.acquireCanvas(66, 88, 2); // persistent, alpha=true
    assert.equal(createdCanvases, beforeOff + 1);
    assert.equal(cA.canvas.width, 66);
    assert.equal(cA.canvas.height, 88);
    assert.deepEqual({ ...cA.opts }, { storage: 'persistent', alpha: true, willReadFrequently: false });
    cA.canvas.oncontextlost = () => {};
    cA.canvas.oncontextrestored = () => {};
    cA.globalAlpha = 0.2;
    cA.fillStyle = '#123456';
    api.releaseCanvas(cA);
    assert.equal(cA.canvas.oncontextlost, null);
    assert.equal(cA.canvas.oncontextrestored, null);
    assert.equal(cA.canvas.width, 66, 'Pooled offscreen canvas must NOT tear down backing store');

    // Different flags (alpha=false) must NOT reuse alpha=true canvas.
    const cNoAlpha = api.acquireCanvas(66, 88, 0);
    assert.notEqual(cNoAlpha, cA);
    assert.equal(cNoAlpha.opts.alpha, false);
    api.releaseCanvas(cNoAlpha);

    // Matching size + flags reuses cA with clean reset state and zero DOM allocation!
    const cA2 = api.acquireCanvas(66, 88, 2);
    assert.equal(cA2, cA);
    assert.equal(cA2.globalAlpha, 1);
    assert.equal(cA2.fillStyle, '#000000');

    // Simulate case 7 resizing checked-out canvas to 44x44 -> releases into 44x44:2 bucket!
    cA2.canvas.width = 44;
    cA2.canvas.height = 44;
    api.releaseCanvas(cA2);
    const cResized = api.acquireCanvas(44, 44, 2);
    assert.equal(cResized, cA2);
    api.releaseCanvas(cResized);

    // flags & 4 uses OffscreenCanvas untouched and frees on release.
    const off = api.acquireCanvas(64, 64, 6);
    assert.equal(createdOffscreens, 1);
    assert.ok(off.canvas instanceof MockOffscreenCanvas);
    api.releaseCanvas(off);
    assert.equal(off.canvas.width, 0);
    assert.equal(off.canvas.height, 0);

    // LRU cap: pooling > 96 distinct offscreen sizes evicts oldest and frees their backing store.
    const batch = [];
    for (let i = 1; i <= 105; ++i) {
      batch.push(api.acquireCanvas(10 + i, 20, 2));
    }
    for (const item of batch) api.releaseCanvas(item);
    const st = api.getCanvasPoolStats();
    assert.equal(st.offscreenPooled, 96);
    assert.ok(st.offscreenEvictions >= 9);
    assert.equal(batch[0].canvas.width, 0, 'Oldest evicted offscreen canvas must be freed');
    assert.equal(batch[104].canvas.width, 115, 'Newest pooled offscreen canvas must stay warm');

    // 3. Guild/SuperCraft offscreen text cache must survive through endLayer's drawImage blit
    //    and be cleared immediately afterward so reused pooled layers never leak stale text.
    const layerText = api.beginLayer(mainCtx, 20, 30, 120, 28);
    layerText.fillText('Super Craft', 4, 16);
    api.endLayer(layerText);
    const layerText2 = api.beginLayer(mainCtx, 20, 30, 120, 28);
    assert.equal(layerText2, layerText, 'Pooled text layer should be reused');
    api.endLayer(layerText2);
  }
});

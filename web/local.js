// The derived JS calls these two functions at its existing network bridges.
// These functions never fabricate a response or change a message payload.
(() => {
  'use strict';

  // The frozen client draws its account and social controls on the canvas. Keep
  // the original renderer, but remove the Apple/Discord targets from its output
  // and input path before the client can expose them to the player.
  function installSocialUiFilter() {
    const hidden = [];
    let loginBackground;
    let loginBackgroundContext;
    let copying = false;
    const targetText = (value) =>
      /(?:apple|discord|アップル|ディスコード)/i.test(String(value));
    const point = (matrix, x, y) => ({
      x: matrix.a * x + matrix.c * y + matrix.e,
      y: matrix.b * x + matrix.d * y + matrix.f,
    });
    const rememberLoginBackground = (context) => {
      if (copying || !context.canvas || context.canvas.id !== 'canvas') return;
      if (!loginBackground || loginBackground.width !== context.canvas.width ||
          loginBackground.height !== context.canvas.height) {
        loginBackground = document.createElement('canvas');
        loginBackground.width = context.canvas.width;
        loginBackground.height = context.canvas.height;
        loginBackgroundContext = loginBackground.getContext('2d');
      }
      copying = true;
      loginBackgroundContext.setTransform(1, 0, 0, 1, 0, 0);
      loginBackgroundContext.clearRect(0, 0, loginBackground.width, loginBackground.height);
      loginBackgroundContext.drawImage(context.canvas, 0, 0);
      copying = false;
    };
    const captureRegion = (context, region) => {
      const x = Math.max(0, Math.floor(region.x));
      const y = Math.max(0, Math.floor(region.y));
      const right = Math.min(context.canvas.width, Math.ceil(region.x + region.width));
      const bottom = Math.min(context.canvas.height, Math.ceil(region.y + region.height));
      const width = right - x;
      const height = bottom - y;
      if (width <= 0 || height <= 0) return null;
      const snapshot = document.createElement('canvas');
      snapshot.width = width;
      snapshot.height = height;
      snapshot.getContext('2d').drawImage(
        context.canvas, x, y, width, height, 0, 0, width, height,
      );
      return { x, y, width, height, snapshot };
    };
    const restore = (context, region, source) => {
      if (!region || !source) return;
      copying = true;
      try {
        context.save();
        context.setTransform(1, 0, 0, 1, 0, 0);
        context.drawImage(
          source, region.x, region.y, region.width, region.height,
          region.x, region.y, region.width, region.height,
        );
        context.restore();
      } finally {
        copying = false;
      }
    };
    const hideTarget = function (text, x, y) {
      if (!targetText(text) || this.canvas?.id !== 'canvas') return false;
      const matrix = this.getTransform();
      const metrics = this.measureText(String(text));
      const center = point(matrix,
        x + (metrics.actualBoundingBoxRight - metrics.actualBoundingBoxLeft) / 2,
        y + (metrics.actualBoundingBoxDescent - metrics.actualBoundingBoxAscent) / 2);
      const scaleX = Math.max(0.01, Math.hypot(matrix.a, matrix.b));
      const scaleY = Math.max(0.01, Math.hypot(matrix.c, matrix.d));
      const loginButton = Boolean(loginBackground) && String(text).length <= 64 &&
        Math.abs(center.x - this.canvas.width / 2) < this.canvas.width * .2 &&
        center.y > this.canvas.height * .45 && center.y < this.canvas.height * .7;
      const width = (loginButton ? 220 : metrics.width + 32) * scaleX;
      const height = (loginButton ? 42 : 28) * scaleY;
      const region = {
        x: Math.max(0, (loginButton ? this.canvas.width / 2 : center.x) - width / 2),
        y: Math.max(0, center.y - height / 2),
        width: Math.min(this.canvas.width, width),
        height: Math.min(this.canvas.height, height),
      };
      const captured = loginButton ? null : captureRegion(this, region);
      if (!loginButton && !captured) return true;
      const target = captured ?? {
        x: Math.max(0, Math.floor(region.x)),
        y: Math.max(0, Math.floor(region.y)),
        width: Math.min(this.canvas.width, Math.ceil(region.x + region.width)) -
          Math.max(0, Math.floor(region.x)),
        height: Math.min(this.canvas.height, Math.ceil(region.y + region.height)) -
          Math.max(0, Math.floor(region.y)),
      };
      hidden.push(target);
      while (hidden.length > 64) hidden.shift();
      restore(this, target, loginButton ? loginBackground : captured.snapshot);
      return true;
    };
    const fillText = CanvasRenderingContext2D.prototype.fillText;
    const strokeText = CanvasRenderingContext2D.prototype.strokeText;
    const clearRect = CanvasRenderingContext2D.prototype.clearRect;
    CanvasRenderingContext2D.prototype.clearRect = function (...args) {
      if (this.canvas?.id === 'canvas' && args[2] >= this.canvas.width * .9 &&
          args[3] >= this.canvas.height * .9) {
        hidden.length = 0;
        loginBackground = undefined;
        loginBackgroundContext = undefined;
      }
      return clearRect.apply(this, args);
    };
    CanvasRenderingContext2D.prototype.fillText = function (text, x, y, ...rest) {
      if (hideTarget.call(this, text, x, y)) return;
      if (String(text) === 'florr.io') rememberLoginBackground(this);
      return fillText.call(this, text, x, y, ...rest);
    };
    CanvasRenderingContext2D.prototype.strokeText = function (text, x, y, ...rest) {
      if (hideTarget.call(this, text, x, y)) return;
      if (String(text) === 'florr.io') rememberLoginBackground(this);
      return strokeText.call(this, text, x, y, ...rest);
    };
    const block = (event) => {
      const canvas = event.currentTarget;
      const touch = event.changedTouches?.[0] ?? event.touches?.[0];
      const clientX = event.clientX ?? touch?.clientX;
      const clientY = event.clientY ?? touch?.clientY;
      if (!Number.isFinite(clientX) || !Number.isFinite(clientY)) return;
      const rect = canvas.getBoundingClientRect();
      if (!rect.width || !rect.height) return;
      const x = (clientX - rect.left) * canvas.width / rect.width;
      const y = (clientY - rect.top) * canvas.height / rect.height;
      if (!hidden.some((region) => x >= region.x && x <= region.x + region.width &&
          y >= region.y && y <= region.y + region.height)) return;
      event.preventDefault();
      event.stopImmediatePropagation();
    };
    const canvas = document.getElementById('canvas');
    if (!canvas) return;
    for (const type of [
      'pointerdown', 'pointerup', 'pointercancel', 'mousedown', 'mouseup', 'click',
      'touchstart', 'touchend',
    ]) canvas.addEventListener(type, block, { capture: true, passive: false });
    Object.defineProperty(window, '__worldSocialUiFilter', {
      value: Object.freeze({ hidden }),
      configurable: false,
    });
  }
  // installSocialUiFilter();
  if (window.__worldLocal) throw new Error('World local adapter already installed');
  const local = new URL(window.location.href);
  if (!['http:', 'https:'].includes(local.protocol)) {
    throw new Error('World local adapter requires HTTP or HTTPS');
  }
  // Apply before the frozen runtime reads its tutorial state.
  window.localStorage?.setItem('florrio_tutorial', 'complete');
  const runtime = window.Module;
  const corruptionDescriptions = Object.freeze({
    'i18n/zh_CN/petals.txt': '为了游戏的公平性，我们将不会制作该花瓣及其功能。',
    'i18n/zh_TW/petals.txt': '為了遊戲的公平性，我們將不會製作該花瓣及其功能。',
    'i18n/en_US/petals.txt': 'For game fairness, we will not implement this petal or its functionality.',
    'i18n/ja_JP/petals.txt': 'ゲームの公平性のため、この花びらとその機能は実装されません。',
    'i18n/pt_BR/petals.txt': 'Pela justiça do jogo, não implementaremos esta pétala nem sua funcionalidade.',
    'i18n/ru_RU/petals.txt': 'Ради честности игры мы не будем добавлять этот лепесток и его функциональность.',
    'i18n/vi_VN/petals.txt': 'Vì sự công bằng của trò chơi, chúng tôi sẽ không triển khai cánh hoa này và chức năng của nó.',
  });
  function encodeUtf8(text) {
    const out = [];
    for (let i = 0; i < text.length; ++i) {
      const code = text.codePointAt(i);
      if (code > 0xffff) ++i;
      if (code < 0x80) {
        out.push(code);
      } else if (code < 0x800) {
        out.push(0xc0 | (code >> 6), 0x80 | (code & 0x3f));
      } else if (code < 0x10000) {
        out.push(0xe0 | (code >> 12), 0x80 | ((code >> 6) & 0x3f), 0x80 | (code & 0x3f));
      } else {
        out.push(
          0xf0 | (code >> 18),
          0x80 | ((code >> 12) & 0x3f),
          0x80 | ((code >> 6) & 0x3f),
          0x80 | (code & 0x3f),
        );
      }
    }
    return new Uint8Array(out);
  }
  function findSubarray(haystack, needle) {
    outer: for (let i = 0; i <= haystack.length - needle.length; ++i) {
      for (let j = 0; j < needle.length; ++j) {
        if (haystack[i + j] !== needle[j]) continue outer;
      }
      return i;
    }
    return -1;
  }
  // Build 52618cae. Embedded assets live in a 272-entry table at 4418320 with
  // 16-byte records { pathPtr, pathLen, contentPtr, contentLen }. Update the
  // corruption petal description before static constructors (Of) parse i18n,
  // and point Corruption's tooltip vtable slot (4537632: f2612, table 16682) to
  // f1729 (table 1863, calls base f558 only) to drop its unused attribute lines.
  function patchCorruptionDescriptions() {
    if (!runtime.HEAPU8 || !runtime.HEAPU32) return;
    const corruptionTooltipSlot = 4537632 >>> 2;
    if (runtime.HEAPU32.length > corruptionTooltipSlot &&
        runtime.HEAPU32[corruptionTooltipSlot] === 16682) {
      runtime.HEAPU32[corruptionTooltipSlot] = 1863;
    }
    const allocate = runtime.asm?.Qf;
    if (typeof allocate !== 'function') return;
    const tableStart = 4418320;
    const entryCount = 272;
    if (runtime.HEAPU8.length < tableStart + entryCount * 16) return;
    const key = encodeUtf8('Petals/corruption/Description=');
    for (let index = 0; index < entryCount; ++index) {
      const words = runtime.HEAPU32;
      const bytes = runtime.HEAPU8;
      const entry = (tableStart + index * 16) >>> 2;
      const pathPtr = words[entry];
      const pathLen = words[entry + 1];
      if (!pathPtr || pathLen === 0 || pathLen > 64 || pathPtr + pathLen > bytes.length) continue;
      let assetPath = '';
      for (let i = 0; i < pathLen; ++i) assetPath += String.fromCharCode(bytes[pathPtr + i]);
      const replacementText = corruptionDescriptions[assetPath];
      if (!replacementText) continue;
      const contentPtr = words[entry + 2];
      const contentLen = words[entry + 3];
      if (!contentPtr || !contentLen || contentPtr + contentLen > bytes.length) continue;
      const content = bytes.subarray(contentPtr, contentPtr + contentLen);
      const start = findSubarray(content, key);
      if (start < 0) continue;
      const valueStart = start + key.length;
      let valueEnd = valueStart;
      while (valueEnd < content.length && content[valueEnd] !== 10 && content[valueEnd] !== 13) {
        ++valueEnd;
      }
      const replacement = encodeUtf8(replacementText);
      const updated = new Uint8Array(content.length - (valueEnd - valueStart) + replacement.length);
      updated.set(content.subarray(0, valueStart), 0);
      updated.set(replacement, valueStart);
      updated.set(content.subarray(valueEnd), valueStart + replacement.length);
      const targetPtr = allocate(updated.length);
      if (!targetPtr) continue;
      // Re-read heap views after allocation in case Wasm memory grew.
      runtime.HEAPU8.set(updated, targetPtr);
      runtime.HEAPU32[entry + 2] = targetPtr;
      runtime.HEAPU32[entry + 3] = updated.length;
    }
  }
  // Build 52618cae. When the server's active catalog adjusts summon petal base
  // MobHealth / MobDamage (e.g. 2x Stick/Magic Stick or summon-buff Egg stats),
  // patch the exact f64.const immediates inside the four summon tooltip
  // functions (f7298 Stick, f2640 Magic Stick, f7212 Beetle Egg, f7327 Ant Egg)
  // in memory right before WebAssembly.instantiate so the native tooltip UI
  // reflects the real server stats across all rarities, talents and languages
  // without modifying client.wasm on disk.
  const summonTooltipPatchSpecs = Object.freeze({
    stick: Object.freeze({
      hpOffset: 5169565,
      hpBase: 30,
      dmgOffset: 5169965,
      dmgBase: 30,
    }),
    magic_stick: Object.freeze({
      hpOffset: 2922494,
      hpBase: 30,
      dmgOffset: 2922895,
      dmgBase: 30,
    }),
    beetle_egg: Object.freeze({
      hpOffset: 5105281,
      hpBase: 500,
      dmgOffset: 5105681,
      dmgBase: 7,
    }),
    ant_egg: Object.freeze({
      hpOffset: 5185724,
      hpBase: 250,
      dmgOffset: 5186124,
      dmgBase: 6,
    }),
  });
  const jellyKnockbackPatchSpec = Object.freeze({
    offset: 5145551,
    base: 300,
  });
  // Build 52618cae f7866 (Dark Mark tooltip): f32.const 300.0 (5470430),
  // f32.const 3600.0 (5470435), local.get 1, i32.const 8, i32.lt_u, select, f32.store.
  const markHighLockPatchSpec = Object.freeze({
    lowOffset: 5470430,
    lowBase: 300,
    highOffset: 5470435,
    highBase: 3600,
  });
  const jellyReloadTableByMs = Object.freeze({
    1500: 16337,
    2000: 16386,
    2500: 16311,
    3000: 16326,
    3500: 16336,
    4000: 16354,
    5000: 16458,
    7000: 16435,
    7500: 16611,
    8000: 16760,
    10000: 16477,
  });
  function patchTooltipWasm(bytes, policy) {
    if (!bytes || !policy || typeof policy !== 'object') return 0;
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    let patched = 0;
    const patchConst = (offset, expectedBase, nextValue, isDamage) => {
      if (!(Number.isFinite(nextValue) && nextValue > 0)) return;
      if (Math.abs(nextValue - expectedBase) < 1e-9) return;
      if (offset < 4 || offset + 12 > bytes.byteLength) return;
      // Guard with the exact Build 52618cae instruction window:
      // i32.add (0x6a), f64.load align=3 offset=0 (0x2b 0x03 0x00), f64.const (0x44),
      // <f64 base>, f64.mul (0xa2), followed by f64.const (0x44) or f32.demote+f32.store (0xb6 0x38).
      if (bytes[offset - 4] !== 0x6a || bytes[offset - 3] !== 0x2b ||
          bytes[offset - 2] !== 0x03 || bytes[offset - 1] !== 0x00 ||
          bytes[offset] !== 0x44 || bytes[offset + 9] !== 0xa2) {
        return;
      }
      if (isDamage) {
        if (bytes[offset + 10] !== 0xb6 || bytes[offset + 11] !== 0x38) return;
      } else if (bytes[offset + 10] !== 0x44) {
        return;
      }
      if (view.getFloat64(offset + 1, true) !== expectedBase) return;
      view.setFloat64(offset + 1, nextValue, true);
      patched += 1;
    };
    const summonStats = policy.summonStats;
    if (summonStats && typeof summonStats === 'object') {
      for (const [sid, spec] of Object.entries(summonTooltipPatchSpecs)) {
        const pair = summonStats[sid];
        if (!Array.isArray(pair) || pair.length !== 2) continue;
        patchConst(spec.hpOffset, spec.hpBase, Number(pair[0]), false);
        patchConst(spec.dmgOffset, spec.dmgBase, Number(pair[1]), true);
      }
    }
    const jellyKb = Number(policy.jellyStats?.knockback);
    if (Number.isFinite(jellyKb) && jellyKb > 0 &&
        Math.abs(jellyKb - jellyKnockbackPatchSpec.base) >= 1e-9) {
      const off = jellyKnockbackPatchSpec.offset;
      // Build 52618cae f7258: local.tee 4, local.get 4, f64.mul, f64.const 300.0,
      // f64.mul, f32.demote_f64, f32.store.
      if (off >= 5 && off + 12 <= bytes.byteLength &&
          bytes[off - 5] === 0x22 && bytes[off - 4] === 0x04 &&
          bytes[off - 3] === 0x20 && bytes[off - 2] === 0x04 &&
          bytes[off - 1] === 0xa2 && bytes[off] === 0x44 &&
          bytes[off + 9] === 0xa2 && bytes[off + 10] === 0xb6 && bytes[off + 11] === 0x38 &&
          view.getFloat64(off + 1, true) === jellyKnockbackPatchSpec.base) {
        view.setFloat64(off + 1, jellyKb, true);
        patched += 1;
      }
    }
    const markLock = Number(policy.markLockSeconds);
    if (Number.isFinite(markLock) && markLock > 0 &&
        Math.abs(markLock - markHighLockPatchSpec.highBase) >= 1e-6) {
      const lowOff = markHighLockPatchSpec.lowOffset;
      const highOff = markHighLockPatchSpec.highOffset;
      if (lowOff >= 0 && highOff + 14 <= bytes.byteLength &&
          bytes[lowOff] === 0x43 && bytes[highOff] === 0x43 &&
          bytes[highOff + 5] === 0x20 && bytes[highOff + 6] === 0x01 &&
          bytes[highOff + 7] === 0x41 && bytes[highOff + 8] === 0x08 &&
          bytes[highOff + 9] === 0x49 && bytes[highOff + 10] === 0x1b &&
          bytes[highOff + 11] === 0x38 &&
          view.getFloat32(lowOff + 1, true) === markHighLockPatchSpec.lowBase &&
          view.getFloat32(highOff + 1, true) === markHighLockPatchSpec.highBase) {
        view.setFloat32(highOff + 1, markLock, true);
        patched += 1;
      }
    }
    return patched;
  }
  function hasTooltipWasmOverrides(policy) {
    if (!policy || typeof policy !== 'object') return false;
    const summonStats = policy.summonStats;
    if (summonStats && typeof summonStats === 'object') {
      for (const [sid, spec] of Object.entries(summonTooltipPatchSpecs)) {
        const pair = summonStats[sid];
        if (!Array.isArray(pair) || pair.length !== 2) continue;
        const hp = Number(pair[0]);
        const dmg = Number(pair[1]);
        if ((Number.isFinite(hp) && hp > 0 && Math.abs(hp - spec.hpBase) >= 1e-9) ||
            (Number.isFinite(dmg) && dmg > 0 && Math.abs(dmg - spec.dmgBase) >= 1e-9)) {
          return true;
        }
      }
    }
    const jellyKb = Number(policy.jellyStats?.knockback);
    if (Number.isFinite(jellyKb) && jellyKb > 0 &&
        Math.abs(jellyKb - jellyKnockbackPatchSpec.base) >= 1e-9) {
      return true;
    }
    const markLock = Number(policy.markLockSeconds);
    return Number.isFinite(markLock) && markLock > 0 &&
      Math.abs(markLock - markHighLockPatchSpec.highBase) >= 1e-6;
  }
  if (runtime && typeof runtime === 'object' && typeof WebAssembly === 'object' &&
      !runtime.instantiateWasm) {
    runtime.instantiateWasm = function (imports, receiveInstance) {
      const wasmUrl = typeof runtime.locateFile === 'function'
        ? runtime.locateFile('client.wasm')
        : '/client.wasm';
      const policy = window.__worldPolicy;
      const needsPatch = hasTooltipWasmOverrides(policy);
      const fetchWasmBytes = async () => {
        const response = await window.fetch(wasmUrl, { credentials: 'same-origin' });
        if (!response.ok) throw new Error(`Failed to fetch client.wasm (${response.status})`);
        return new Uint8Array(await response.arrayBuffer());
      };
      const load = async () => {
        if (!needsPatch && typeof WebAssembly.instantiateStreaming === 'function') {
          try {
            const response = await window.fetch(wasmUrl, { credentials: 'same-origin' });
            if (!response.ok) throw new Error(`Failed to fetch client.wasm (${response.status})`);
            const streamed = await WebAssembly.instantiateStreaming(response, imports);
            receiveInstance(streamed.instance);
            return;
          } catch {}
          // Streaming failed (e.g. non-wasm MIME or interrupted stream); retry once as bytes.
          const retryBytes = await fetchWasmBytes();
          const result = await WebAssembly.instantiate(retryBytes, imports);
          receiveInstance(result.instance);
          return;
        }
        let bytes;
        try {
          bytes = await fetchWasmBytes();
        } catch {
          bytes = await fetchWasmBytes();
        }
        if (needsPatch) patchTooltipWasm(bytes, policy);
        const result = await WebAssembly.instantiate(bytes, imports);
        receiveInstance(result.instance);
      };
      load().catch((error) => {
        runtime.onAbort?.(error);
      });
      return {};
    };
  }
  // Build 52618cae. Point Jelly's reloadTime vtable slot (4528448: f1004 10000ms,
  // table 16477) to the matching native reloadTime getter (e.g. f1002 5000ms,
  // table 16458) when the active catalog overrides Jelly's reload duration.
  function patchJellyReloadTooltip() {
    const reloadMs = Math.round(Number(window.__worldPolicy?.jellyStats?.reloadMs));
    const tableIndex = jellyReloadTableByMs[reloadMs];
    if (!tableIndex || tableIndex === 16477 || !runtime.HEAPU32) return;
    const jellyReloadSlot = 4528448 >>> 2;
    if (runtime.HEAPU32.length > jellyReloadSlot &&
        runtime.HEAPU32[jellyReloadSlot] === 16477) {
      runtime.HEAPU32[jellyReloadSlot] = tableIndex;
    }
  }
  // Build 52618cae. When the server cancels Mark's Hel confinement, point Dark
  // Mark's tooltip vtable entry (4533772: f7866, table 16599) to base f469
  // (table 16310) so the Petal/Attribute/LockInHel line is omitted while Health
  // and reload stay intact.
  function patchMarkConfinementTooltip() {
    if (!window.__worldPolicy?.cancelMarkConfinement || !runtime.HEAPU32) return;
    const markTooltipSlot = 4533772 >>> 2;
    if (runtime.HEAPU32.length > markTooltipSlot &&
        runtime.HEAPU32[markTooltipSlot] === 16599) {
      runtime.HEAPU32[markTooltipSlot] = 16310;
    }
  }
  const existingPreRun = runtime.preRun;
  runtime.preRun = [
    ...(typeof existingPreRun === 'function'
      ? [existingPreRun]
      : Array.isArray(existingPreRun)
        ? existingPreRun
        : []),
    patchCorruptionDescriptions,
    patchMarkConfinementTooltip,
    patchJellyReloadTooltip,
  ];
  // Build 52618cae. The icon's copied type (+18) lags equipment by one frame.
  // Read the same followed player and unlocked row as the native f885 getter.
  function syncPassiveMimics() {
    const { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats } = runtime;
    if (!bytes || !words || !floats || !bytes[5440332] || !words[5440920 >>> 2]) return;
    const view = words[words[5440928 >>> 2] >>> 2];
    const entity = view && words[(view + 12) >>> 2];
    const player = entity && words[(entity + 68) >>> 2];
    if (!player) return;

    // The highest unlocked extra slot is encoded in talent bits 7 through 11.
    const extraSlots = (bytes[player + 33] >> 7) | ((bytes[player + 34] & 15) << 1);
    const rowSize = 5 + (32 - Math.clz32(extraSlots));
    const equipment = player + 52;
    const count = words[5189044 >>> 2];
    let widget = words[5189052 >>> 2];
    for (let index = 0; index < count; ++index, widget += 384) {
      if (bytes[widget] !== 93) continue;
      // f2195 uses the destination slot while the icon is changing rows.
      const slot = words[(widget + (bytes[widget + 376] === 6 ? 328 : 4)) >>> 2];
      if (slot >= rowSize || bytes[equipment + 2 * slot] !== 93) continue;
      const source = bytes[equipment + 2 * (slot === 0 ? rowSize - 1 : slot - 1)];
      // Corruption (80) is passive but cannot be copied.
      if (source && source !== 80 && bytes[5716260 + 40 * source]) {
        // f2237 eases increases but clamps down to the server value immediately.
        // Start passive copies at ready so disabled slots still clamp to zero.
        floats[(widget + 304) >>> 2] = 1;
      }
    }
  }
  const preMainLoop = runtime.preMainLoop;
  runtime.preMainLoop = function (...args) {
    // f665/f3618 read this native Skip flag; f1535 clears it on account reset.
    runtime.HEAPU8[4663825] = 1;
    syncPassiveMimics();
    return preMainLoop?.apply(this, args);
  };
  const log = [];
  let pendingDiscovery,
    attempts = 0;
  function discoveryStatus(value) {
    const status = window.document?.getElementById('local-network-status');
    if (!status) return;
    status.textContent = value;
    status.hidden = !value;
  }
  function observe(event) {
    const item = Object.freeze({ time: performance.now(), ...event });
    if (log.length < 2048) log.push(item);
    window.__worldObserve?.(item);
  }
  function http(value) {
    const url = new URL(value, local);
    let route;
    if (url.origin === 'https://api.n.m28.io') {
      if (
        /^\/endpoint\/(?:florrio-map-[0-9]-green|latency)\/findEach\/$/.test(url.pathname) ||
        /^\/server\/[a-zA-Z0-9_-]{1,64}\/?$/.test(url.pathname)
      ) {
        route = '/world/discovery' + url.pathname + url.search;
      }
    }
    const result = route ? new URL(route, local).href : value;
    if (route && !route.includes('/endpoint/latency/')) {
      attempts = pendingDiscovery === route ? attempts + 1 : 1;
      pendingDiscovery = route;
      if (attempts >= 2) discoveryStatus('Local world connection unavailable. Retrying discovery…');
    }
    observe({ kind: 'http', original: value, mapped: result });
    return result;
  }
  function socket(value) {
    const url = new URL(value);
    let id;
    if (
      ['ws:', 'wss:'].includes(url.protocol) &&
      url.pathname === '/' &&
      !url.search &&
      !url.hash &&
      !url.username &&
      !url.password &&
      (!url.port || url.port === '443')
    ) {
      const match = /^([a-zA-Z0-9_-]{1,64})\.s\.m28n\.net$/.exec(url.hostname);
      if (match) id = match[1];
      // The native discovery response supplies ipv4; current f3991 adds :443.
      // This address belongs only to our map-0 fixture, never an official IP.
      if (url.protocol === 'ws:' && url.hostname === '127.0.0.1' && url.port === '443')
        id = 'world-map-0';
    }
    if (!id) {
      observe({ kind: 'socket-rejected', original: value });
      throw new Error(`Unsupported World socket URL: ${url.hostname}`);
    }
    const mapped = new URL('/world/socket/' + encodeURIComponent(id), local);
    if (id !== 'world-latency') {
      pendingDiscovery = undefined;
      attempts = 0;
      discoveryStatus('');
    }
    mapped.protocol = local.protocol === 'https:' ? 'wss:' : 'ws:';
    observe({ kind: 'socket', original: value, mapped: mapped.href });
    return mapped.href;
  }
  Object.defineProperty(window, '__worldNetworkLog', { value: log });
  Object.defineProperty(window, '__worldLocal', { value: Object.freeze({ http, socket }) });
})();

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

  // Draw a native-styled "Super Craft" filter checkbox right after the chat
  // channel toggles (Local / Squad / Guild / Whisper), filter Super craft
  // notices live in the client chat buffer (matching Local/Squad/Guild/Whisper
  // behavior), and sync the preference with /world/accounts/chat-preferences.
  let syncSuperCraftChatEntries = () => {};
  function installSuperCraftChatToggle() {
    if (typeof CanvasRenderingContext2D === 'undefined') return;
    const storagePrefix = 'world_chat_super_craft';
    const tokenPattern = /^[0-9a-f]{64}$/;
    const channelRoles = new Map([
      ['Local', 0], ['附近', 0], ['地域', 0], ['Окр.', 0], ['Lân cận', 0],
      ['Squad', 1], ['小队', 1], ['小隊', 1], ['スクワッド', 1], ['Time', 1], ['Команда', 1], ['Đội', 1],
      ['Guild', 2], ['公会', 2], ['公會', 2], ['ギルド', 2], ['Clã', 2], ['Гильдия', 2], ['Hội', 2],
      ['Whisper', 3], ['密语', 3], ['密語', 3], ['囁き', 3], ['Sussurro', 3], ['Шёпот', 3], ['Thì thầm', 3],
    ]);
    const labelByWhisper = new Map([
      ['Whisper', 'Super Craft'],
      ['密语', '超级合成'],
      ['密語', '超級合成'],
      ['囁き', 'スーパークラフト'],
      ['Sussurro', 'Combinar Supremo'],
      ['Шёпот', 'Супер крафт'],
      ['Thì thầm', 'Chế tạo Siêu Đẳng'],
    ]);
    const labelByLang = new Map([
      ['zh-cn', '超级合成'],
      ['zh-tw', '超級合成'],
      ['ja-jp', 'スーパークラフト'],
      ['pt-br', 'Combinar Supremo'],
      ['ru-ru', 'Супер крафт'],
      ['vi-vn', 'Chế tạo Siêu Đẳng'],
    ]);
    const superCraftNoticePattern =
      /(?:has been crafted|合成了|合成出了|クラフトされた|foi combinad[oa]|был[аои]?\s+скрафчен|đã được chế tạo)/i;
    const resolveLabel = (whisperText) => {
      const fromWhisper = labelByWhisper.get(whisperText);
      if (fromWhisper) return fromWhisper;
      const lang = String(document?.documentElement?.lang || '').toLowerCase();
      return labelByLang.get(lang) || 'Super Craft';
    };

    const readStorage = (key) => {
      try {
        return typeof window.localStorage?.getItem === 'function'
          ? window.localStorage.getItem(key)
          : null;
      } catch {
        return null;
      }
    };
    const writeStorage = (key, value) => {
      try {
        window.localStorage?.setItem(key, value);
      } catch {}
    };

    // Lock this tab's account token from the initial URL (?token=...) before
    // bootstrap.js strips it, or from the first cp6_player_id read, so opening
    // two accounts in separate tabs never cross-contaminates preferences.
    const initialUrlToken = local.searchParams.get('token');
    let tabToken = typeof initialUrlToken === 'string' && tokenPattern.test(initialUrlToken)
      ? initialUrlToken
      : '';
    const readToken = () => {
      if (tabToken) return tabToken;
      const value = readStorage('cp6_player_id');
      if (typeof value === 'string' && tokenPattern.test(value)) {
        tabToken = value;
        return tabToken;
      }
      return '';
    };
    const storageKeyFor = (token) => (token ? `${storagePrefix}:${token}` : storagePrefix);

    const initialToken = readToken();
    const initialStored = readStorage(storageKeyFor(initialToken));
    let superCraftEnabled = initialStored !== null
      ? initialStored !== '0'
      : readStorage(storagePrefix) !== '0';
    let syncedToken = '';
    let lastSyncAttempt = 0;
    let syncInFlight = false;
    let postInFlight = false;
    let dirtySync = false;
    let toggleVersion = 0;

    // Native f2224 checkbox transition state (progress in [0, 1]).
    let checkProgress = superCraftEnabled ? 1 : 0;
    let checkAnimInit = false;
    let lastAnimAt = 0;

    const hiddenChatEntries = new Map();
    const utf8Decoder = typeof TextDecoder !== 'undefined' ? new TextDecoder('utf-8') : null;
    const decodeUtf8 = (bytes, ptr, len) => {
      if (len === 0 || ptr <= 0 || ptr + len > bytes.length) return '';
      const slice = bytes.subarray(ptr, ptr + len);
      if (utf8Decoder) return utf8Decoder.decode(slice);
      let out = '';
      for (let i = 0; i < slice.length; ++i) out += String.fromCharCode(slice[i]);
      return out;
    };
    const readSsoString = (bytes, words, addr) => {
      if (addr <= 0 || addr + 12 > bytes.length) return '';
      const tag = bytes[addr + 11];
      if (tag & 0x80) {
        const ptr = words[addr >>> 2];
        const len = words[(addr + 4) >>> 2];
        if (len > 4096) return '';
        return decodeUtf8(bytes, ptr, len);
      }
      return decodeUtf8(bytes, addr, tag);
    };
    const isSuperCraftChatEntry = (bytes, words, entry, lineCount) => {
      // Build 52618cae f521 (opcode 78 localized notice) sets entry+19=1 and channel
      // (entry+44)=6 while leaving entry+17=0; player chat uses channels 0..3.
      if (bytes[entry + 19] !== 1 || words[(entry + 44) >>> 2] !== 6) return false;
      const linesPtr = words[(entry + 12) >>> 2];
      if (!linesPtr || lineCount === 0 || lineCount > 16 || linesPtr + lineCount * 32 > bytes.length) {
        return false;
      }
      let hasSuperGreen = false;
      let rawText = '';
      let spacedText = '';
      for (let lineIdx = 0; lineIdx < lineCount; ++lineIdx) {
        const line = linesPtr + lineIdx * 32;
        const spanCount = words[line >>> 2];
        const spansPtr = words[(line + 8) >>> 2];
        if (!spansPtr || spanCount === 0 || spanCount > 64 || spansPtr + spanCount * 56 > bytes.length) {
          continue;
        }
        if (lineIdx > 0 && spacedText && !spacedText.endsWith(' ')) {
          spacedText += ' ';
        }
        for (let spanIdx = 0; spanIdx < spanCount; ++spanIdx) {
          const span = spansPtr + spanIdx * 56;
          if (bytes[span + 52] !== 0) continue;
          const textSpan = span + 4;
          const r = bytes[textSpan + 32];
          const g = bytes[textSpan + 33];
          const b = bytes[textSpan + 34];
          const chunk = readSsoString(bytes, words, textSpan + 20);
          if (!chunk) continue;
          if (r === 0x2b && g === 0xff && b === 0xa3) {
            hasSuperGreen = true;
          } else if (chunk.trim().length > 0) {
            return false;
          }
          rawText += chunk;
          spacedText += chunk;
        }
      }
      return hasSuperGreen &&
        (superCraftNoticePattern.test(spacedText) || superCraftNoticePattern.test(rawText));
    };

    // Build 52618cae. Chat history lives at 5818040 (stride 1632, count u8 at
    // 5818032). Toggle entry.lines_size (+4) to 0 while Super Craft is off so
    // f1959/f612/f3969 collapse the row to 0px immediately, and restore it when
    // re-enabled (or right before ring-buffer eviction at slot 0 of 100).
    syncSuperCraftChatEntries = () => {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      if (!bytes || !words || bytes.length < 5818040 + 1632 * 100) return;
      const count = bytes[5818032];
      if (count === 0 || count > 100) {
        hiddenChatEntries.clear();
        return;
      }
      const livePtrs = new Set();
      for (let i = 0; i < count; ++i) {
        const entry = 5818040 + i * 1632;
        const linesPtr = words[(entry + 12) >>> 2];
        if (!linesPtr) continue;
        livePtrs.add(linesPtr);
        const lineCountAddr = (entry + 4) >>> 2;
        const lineCount = words[lineCountAddr];
        if (hiddenChatEntries.has(linesPtr)) {
          if (superCraftEnabled || (count === 100 && i === 0)) {
            words[lineCountAddr] = hiddenChatEntries.get(linesPtr);
            hiddenChatEntries.delete(linesPtr);
          }
          continue;
        }
        if (!superCraftEnabled && lineCount > 0 && !(count === 100 && i === 0) &&
            isSuperCraftChatEntry(bytes, words, entry, lineCount)) {
          hiddenChatEntries.set(linesPtr, lineCount);
          words[lineCountAddr] = 0;
        }
      }
      for (const ptr of hiddenChatEntries.keys()) {
        if (!livePtrs.has(ptr)) hiddenChatEntries.delete(ptr);
      }
    };

    async function flushPost() {
      if (postInFlight || typeof window.fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      postInFlight = true;
      try {
        while (true) {
          const version = toggleVersion;
          const desired = superCraftEnabled;
          dirtySync = false;
          const response = await window.fetch('/world/accounts/chat-preferences', {
            method: 'POST',
            headers: {
              Authorization: 'Bearer ' + token,
              'Content-Type': 'application/json',
            },
            body: JSON.stringify({ superCraft: desired }),
            cache: 'no-store',
            credentials: 'omit',
            referrerPolicy: 'no-referrer',
          });
          if (response.ok) {
            syncedToken = token;
          } else {
            dirtySync = true;
            break;
          }
          if (toggleVersion === version) break;
        }
      } catch {
        dirtySync = true;
      } finally {
        postInFlight = false;
      }
    }

    async function ensureSynced() {
      if (typeof window.fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      if (dirtySync) {
        if (!postInFlight) void flushPost();
        return;
      }
      if (token === syncedToken || syncInFlight) return;
      const now = performance.now();
      if (now - lastSyncAttempt < 2000) return;
      lastSyncAttempt = now;
      syncInFlight = true;
      const version = toggleVersion;
      try {
        const response = await window.fetch('/world/accounts/chat-preferences', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (!response.ok) return;
        const data = await response.json();
        if (typeof data?.superCraft !== 'boolean') return;
        syncedToken = token;
        if (toggleVersion === version) {
          superCraftEnabled = data.superCraft;
          if (!checkAnimInit) checkProgress = superCraftEnabled ? 1 : 0;
          writeStorage(storageKeyFor(token), superCraftEnabled ? '1' : '0');
          syncSuperCraftChatEntries();
        } else {
          dirtySync = true;
          void flushPost();
        }
      } catch {}
      finally {
        syncInFlight = false;
      }
    }

    function togglePreference() {
      superCraftEnabled = !superCraftEnabled;
      toggleVersion += 1;
      dirtySync = true;
      const token = readToken();
      writeStorage(storageKeyFor(token), superCraftEnabled ? '1' : '0');
      syncSuperCraftChatEntries();
      void flushPost();
    }

    let reentrant = false;
    let activeBoxRect = null;
    let activePillRect = null;
    let pointerX = -1;
    let pointerY = -1;
    let pointerOnCanvas = false;
    let cursorForced = false;
    let lastPrimaryDownAt = -1e9;
    const recentRoundRects = [];
    const offscreenLabels = new WeakMap();
    const offscreenRoundRects = new WeakMap();
    const row = {
      count: 0,
      lastRole: -1,
      lastRight: 0,
      centerY: 0,
      lastPill: null,
      gap: 0,
      time: -1e9,
    };

    const parseFontSize = (font) => {
      const match = /(\d+(?:\.\d+)?)px/.exec(String(font || ''));
      const size = match ? Number(match[1]) : 14;
      return Number.isFinite(size) && size > 0 ? size : 14;
    };
    const transformPoint = (m, x, y) => ({
      x: m.a * x + m.c * y + m.e,
      y: m.b * x + m.d * y + m.f,
    });
    const getMatrix = (ctx) => (
      typeof ctx.getTransform === 'function'
        ? ctx.getTransform()
        : { a: 1, b: 0, c: 0, d: 1, e: 0, f: 0 }
    );
    const measureTextBox = (ctx, text, x, y, fontSize) => {
      const m = getMatrix(ctx);
      const scaleX = Math.max(0.01, Math.hypot(m.a, m.b));
      const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
      const metrics = typeof ctx.measureText === 'function' ? ctx.measureText(text) : null;
      const width = Number.isFinite(metrics?.width) ? metrics.width : text.length * fontSize * 0.6;
      let leftLocal = x;
      if (ctx.textAlign === 'center') leftLocal = x - width / 2;
      else if (ctx.textAlign === 'right' || ctx.textAlign === 'end') leftLocal = x - width;
      const rightLocal = leftLocal + width;
      const ascent = Number.isFinite(metrics?.actualBoundingBoxAscent) && metrics.actualBoundingBoxAscent > 0
        ? metrics.actualBoundingBoxAscent
        : fontSize * 0.75;
      const descent = Number.isFinite(metrics?.actualBoundingBoxDescent) && metrics.actualBoundingBoxDescent >= 0
        ? metrics.actualBoundingBoxDescent
        : fontSize * 0.25;
      let topLocal = y - ascent;
      let bottomLocal = y + descent;
      if (ctx.textBaseline === 'top' || ctx.textBaseline === 'hanging') {
        topLocal = y;
        bottomLocal = y + ascent + descent;
      } else if (ctx.textBaseline === 'middle') {
        const half = (ascent + descent) / 2;
        topLocal = y - half;
        bottomLocal = y + half;
      } else if (ctx.textBaseline === 'bottom') {
        topLocal = y - ascent - descent;
        bottomLocal = y;
      }
      const p0 = transformPoint(m, leftLocal, topLocal);
      const p1 = transformPoint(m, rightLocal, bottomLocal);
      const left = Math.min(p0.x, p1.x);
      const right = Math.max(p0.x, p1.x);
      const top = Math.min(p0.y, p1.y);
      const bottom = Math.max(p0.y, p1.y);
      return {
        left,
        top,
        right,
        bottom,
        width: right - left,
        height: bottom - top,
        cx: (left + right) / 2,
        cy: (top + bottom) / 2,
        scaleX,
        scaleY,
      };
    };

    const drawRoundedPath = (ctx, x, y, w, h, r) => {
      const radius = Math.max(0, Math.min(r, w / 2, h / 2));
      ctx.beginPath();
      if (typeof ctx.roundRect === 'function') {
        ctx.roundRect(x, y, w, h, radius);
      } else {
        ctx.moveTo(x + radius, y);
        ctx.lineTo(x + w - radius, y);
        ctx.quadraticCurveTo(x + w, y, x + w, y + radius);
        ctx.lineTo(x + w, y + h - radius);
        ctx.quadraticCurveTo(x + w, y + h, x + w - radius, y + h);
        ctx.lineTo(x + radius, y + h);
        ctx.quadraticCurveTo(x, y + h, x, y + h - radius);
        ctx.lineTo(x, y + radius);
        ctx.quadraticCurveTo(x, y, x + radius, y);
        ctx.closePath();
      }
    };

    const hitTest = (x, y) => {
      if (!activeBoxRect) return false;
      if (performance.now() - activeBoxRect.time > 250) return false;
      return x >= activeBoxRect.left && x <= activeBoxRect.right &&
        y >= activeBoxRect.top && y <= activeBoxRect.bottom;
    };

    const findEnclosingPill = (textBox, scale, now, blitRect) => {
      const minH = Math.max(10, 14 * scale);
      const maxH = Math.max(36, 42 * scale);
      for (let i = recentRoundRects.length - 1; i >= 0; --i) {
        const rect = recentRoundRects[i];
        if (now - rect.time > 35) break;
        if (rect.height < minH || rect.height > maxH) continue;
        if (textBox.cx >= rect.left && textBox.cx <= rect.right &&
            textBox.cy >= rect.top && textBox.cy <= rect.bottom) {
          return rect;
        }
      }
      if (blitRect && blitRect.height >= minH && blitRect.height <= maxH &&
          blitRect.width >= textBox.width + 12 * scale &&
          textBox.cx >= blitRect.left && textBox.cx <= blitRect.right &&
          textBox.cy >= blitRect.top && textBox.cy <= blitRect.bottom) {
        return blitRect;
      }
      return null;
    };

    const drawSuperCraftPill = (ctx, pillRect, textBox, scale, now, whisperText) => {
      const labelText = resolveLabel(whisperText);
      let u;
      let pillTop;
      let pillHeight;
      let pillRadius;
      let pillLeft;
      if (pillRect) {
        pillHeight = pillRect.height;
        u = Math.max(0.25, pillHeight / 24);
        pillTop = pillRect.top;
        pillRadius = pillRect.radius > 0 ? pillRect.radius : 3 * u;
        const gap = row.gap > 0 ? row.gap : 8 * u;
        pillLeft = pillRect.right + gap;
      } else {
        u = Math.max(0.25, scale);
        pillHeight = 24 * u;
        pillTop = textBox.cy - pillHeight / 2;
        pillRadius = 3 * u;
        const gap = 8 * u;
        pillLeft = textBox.right + 6 * u + gap;
      }

      const alpha = Number.isFinite(ctx.globalAlpha) ? Math.max(0, Math.min(1, ctx.globalAlpha)) : 1;
      if (alpha <= 0.01) return;

      reentrant = true;
      try {
        const target = superCraftEnabled ? 1 : 0;
        if (!checkAnimInit) {
          checkProgress = target;
          checkAnimInit = true;
        } else {
          const dt = Math.max(0, Math.min(250, now - lastAnimAt));
          const decay = Math.exp(-0.030649537425959442 * dt);
          checkProgress += (target - checkProgress) * (1 - decay);
          if (Math.abs(target - checkProgress) < 0.0005) checkProgress = target;
        }
        lastAnimAt = now;

        ctx.save();
        ctx.setTransform(1, 0, 0, 1, 0, 0);
        const fontSize = 14 * u;
        ctx.font = `700 ${fontSize}px Game, Microsoft YaHei, sans-serif`;
        const measured = typeof ctx.measureText === 'function' ? ctx.measureText(labelText) : null;
        const labelWidth = Number.isFinite(measured?.width) ? measured.width : labelText.length * fontSize * 0.58;
        const padLeft = 4 * u;
        const boxOuter = 16 * u;
        const textGap = 4.5 * u;
        const padRight = 6 * u;
        const pillWidth = padLeft + boxOuter + textGap + labelWidth + padRight;

        if (pillLeft + pillWidth > ctx.canvas.width - 2 * u) {
          ctx.restore();
          return;
        }

        // Native f2224 checkbox: 25x25 square with lineWidth=4 (total 29 units),
        // #666666 background, #333333 stroke, and 20*progress #dddddd center square.
        // Only the checkbox square itself is interactive (no pill hover highlight).
        const cbScale = boxOuter / 29;
        const boxCx = pillLeft + padLeft + boxOuter / 2;
        const boxCy = pillTop + pillHeight / 2;
        const halfBox = 12.5 * cbScale;
        activePillRect = {
          left: pillLeft,
          top: pillTop,
          right: pillLeft + pillWidth,
          bottom: pillTop + pillHeight,
          time: now,
        };
        activeBoxRect = {
          left: boxCx - halfBox,
          top: boxCy - halfBox,
          right: boxCx + halfBox,
          bottom: boxCy + halfBox,
          time: now,
        };

        // Keep cursor in sync with checkbox hover (WASM resets cursor on canvas).
        if (ctx.canvas.style) {
          const overBox = pointerOnCanvas &&
            pointerX >= activeBoxRect.left && pointerX <= activeBoxRect.right &&
            pointerY >= activeBoxRect.top && pointerY <= activeBoxRect.bottom;
          if (overBox) {
            ctx.canvas.style.cursor = 'pointer';
            cursorForced = true;
          } else if (cursorForced) {
            if (ctx.canvas.style.cursor === 'pointer') ctx.canvas.style.cursor = 'default';
            cursorForced = false;
          }
        }

        // Static pill background matching native Local / Squad / Guild / Whisper.
        ctx.globalAlpha = alpha;
        drawRoundedPath(ctx, pillLeft, pillTop, pillWidth, pillHeight, pillRadius);
        ctx.fillStyle = 'rgba(0, 0, 0, 0.30)';
        ctx.fill();

        // Native f2224 square checkbox with smooth center-scale transition.
        ctx.beginPath();
        if (typeof ctx.rect === 'function') {
          ctx.rect(boxCx - halfBox, boxCy - halfBox, 25 * cbScale, 25 * cbScale);
        } else {
          drawRoundedPath(ctx, boxCx - halfBox, boxCy - halfBox, 25 * cbScale, 25 * cbScale, 0);
        }
        ctx.fillStyle = '#666666';
        ctx.fill();
        ctx.lineWidth = 4 * cbScale;
        ctx.lineJoin = 'round';
        ctx.strokeStyle = '#333333';
        ctx.stroke();
        const inner = 20 * cbScale * checkProgress;
        if (inner > 0.25) {
          ctx.fillStyle = '#dddddd';
          if (typeof ctx.fillRect === 'function') {
            ctx.fillRect(boxCx - inner / 2, boxCy - inner / 2, inner, inner);
          } else {
            drawRoundedPath(ctx, boxCx - inner / 2, boxCy - inner / 2, inner, inner, 0);
            ctx.fill();
          }
        }

        // Label in Super rarity green with pure black outline (matching f401/f5306).
        const textX = pillLeft + padLeft + boxOuter + textGap;
        const textY = pillTop + pillHeight / 2 + 0.5 * u;
        ctx.textAlign = 'left';
        ctx.textBaseline = 'middle';
        ctx.lineJoin = 'round';
        ctx.miterLimit = 2;
        ctx.lineWidth = Math.max(1.5, Math.trunc(fontSize * 0.24));
        ctx.strokeStyle = '#000000';
        ctx.strokeText(labelText, textX, textY);
        ctx.fillStyle = '#2bffa3';
        ctx.fillText(labelText, textX, textY);
        ctx.restore();
      } finally {
        reentrant = false;
      }
    };

    const onChannelDrawn = (ctx, role, text, textBox, scale, blitRect = null) => {
      const canvas = ctx.canvas;
      if (!canvas || canvas.id !== 'canvas') return;
      if (textBox.cy < canvas.height * 0.25 || textBox.left > canvas.width * 0.75) return;
      const now = performance.now();
      const pillRect = findEnclosingPill(textBox, scale, now, blitRect);
      const cy = pillRect ? (pillRect.top + pillRect.bottom) / 2 : textBox.cy;
      const left = pillRect ? pillRect.left : textBox.left;
      const right = pillRect ? pillRect.right : textBox.right;

      if (role === 0) {
        row.count = 1;
        row.lastRole = 0;
        row.lastRight = right;
        row.centerY = cy;
        row.lastPill = pillRect;
        row.gap = 0;
        row.time = now;
        return;
      }

      const aligned = row.count > 0 &&
        now - row.time <= 45 &&
        role > row.lastRole &&
        Math.abs(cy - row.centerY) <= Math.max(10, 14 * scale) &&
        left >= row.lastRight - Math.max(8, 10 * scale) &&
        left - row.lastRight <= Math.max(80, 140 * scale);
      if (!aligned) return;

      if (pillRect && row.lastPill) {
        const measuredGap = pillRect.left - row.lastPill.right;
        if (measuredGap > 0 && measuredGap < 36 * scale) row.gap = measuredGap;
      }
      row.count += 1;
      row.lastRole = role;
      row.lastRight = right;
      row.lastPill = pillRect;
      row.time = now;

      if (role === 3 && row.count >= 3) {
        void ensureSynced();
        drawSuperCraftPill(ctx, pillRect, textBox, scale, now, text);
      }
    };

    const patchContextPrototype = (proto) => {
      if (!proto) return;
      const origFillText = proto.fillText;
      if (typeof origFillText === 'function') {
        proto.fillText = function (text, x, y, ...rest) {
          const result = origFillText.call(this, text, x, y, ...rest);
          if (reentrant || !this.canvas) return result;
          const trimmed = String(text ?? '').trim();
          const role = channelRoles.get(trimmed);
          if (this.canvas.id === 'canvas') {
            if (role !== undefined) {
              const fontSize = parseFontSize(this.font);
              const box = measureTextBox(this, trimmed, x, y, fontSize);
              const scale = box.scaleY * (fontSize / 14);
              onChannelDrawn(this, role, trimmed, box, scale);
            }
          } else {
            const fontSize = parseFontSize(this.font);
            const box = measureTextBox(this, trimmed, x, y, fontSize);
            let entries = offscreenLabels.get(this.canvas);
            if (entries) {
              if (this.canvas.width <= 256 && this.canvas.height <= 64) {
                entries.length = 0;
              } else {
                for (let i = entries.length - 1; i >= 0; --i) {
                  const prev = entries[i];
                  if (prev.cx >= box.left - 2 && prev.cx <= box.right + 2 &&
                      prev.cy >= box.top - 2 && prev.cy <= box.bottom + 2) {
                    entries.splice(i, 1);
                  }
                }
              }
            }
            if (role !== undefined) {
              if (!entries) {
                entries = [];
                offscreenLabels.set(this.canvas, entries);
              }
              let attachedPill = null;
              const offRects = offscreenRoundRects.get(this.canvas);
              if (offRects) {
                const minH = Math.max(10, 14 * box.scaleY * (fontSize / 14));
                const maxH = Math.max(36, 42 * box.scaleY * (fontSize / 14));
                for (let i = offRects.length - 1; i >= 0; --i) {
                  const r = offRects[i];
                  if (r.height < minH || r.height > maxH) continue;
                  if (box.cx >= r.left && box.cx <= r.right && box.cy >= r.top && box.cy <= r.bottom) {
                    attachedPill = r;
                    break;
                  }
                }
              }
              entries.push({
                role,
                text: trimmed,
                left: box.left,
                top: box.top,
                right: box.right,
                bottom: box.bottom,
                cx: box.cx,
                cy: box.cy,
                fontSize,
                scaleX: box.scaleX,
                scaleY: box.scaleY,
                pill: attachedPill,
              });
              if (entries.length > 64) entries.shift();
            } else if (entries && entries.length === 0) {
              offscreenLabels.delete(this.canvas);
            }
          }
          return result;
        };
      }

      const origClearRect = proto.clearRect;
      if (typeof origClearRect === 'function') {
        proto.clearRect = function (x, y, w, h) {
          const result = origClearRect.call(this, x, y, w, h);
          if (reentrant || !this.canvas) return result;
          if (this.canvas.id === 'canvas') {
            if (w >= this.canvas.width * 0.9 && h >= this.canvas.height * 0.9) {
              recentRoundRects.length = 0;
              row.count = 0;
            }
          } else {
            const full = w >= this.canvas.width * 0.9 && h >= this.canvas.height * 0.9;
            if (full) {
              offscreenLabels.delete(this.canvas);
              offscreenRoundRects.delete(this.canvas);
            } else {
              const entries = offscreenLabels.get(this.canvas);
              if (entries) {
                const m = getMatrix(this);
                const p0 = transformPoint(m, x, y);
                const p1 = transformPoint(m, x + w, y + h);
                const left = Math.min(p0.x, p1.x);
                const right = Math.max(p0.x, p1.x);
                const top = Math.min(p0.y, p1.y);
                const bottom = Math.max(p0.y, p1.y);
                for (let i = entries.length - 1; i >= 0; --i) {
                  const item = entries[i];
                  if (item.cx >= left && item.cx <= right && item.cy >= top && item.cy <= bottom) {
                    entries.splice(i, 1);
                  }
                }
                if (entries.length === 0) offscreenLabels.delete(this.canvas);
              }
            }
          }
          return result;
        };
      }

      const origRoundRect = proto.roundRect;
      if (typeof origRoundRect === 'function') {
        proto.roundRect = function (x, y, w, h, radii) {
          const result = origRoundRect.call(this, x, y, w, h, radii);
          if (reentrant || !this.canvas) return result;
          const m = getMatrix(this);
          const p0 = transformPoint(m, x, y);
          const p1 = transformPoint(m, x + w, y + h);
          const left = Math.min(p0.x, p1.x);
          const right = Math.max(p0.x, p1.x);
          const top = Math.min(p0.y, p1.y);
          const bottom = Math.max(p0.y, p1.y);
          const width = right - left;
          const height = bottom - top;
          if (height >= 10 && height <= 120 && width >= 20 && width <= 480) {
            const rawRadius = Array.isArray(radii) ? Number(radii[0]) : Number(radii);
            const scaleY = Math.max(0.01, Math.hypot(m.c, m.d));
            const record = {
              left,
              top,
              right,
              bottom,
              width,
              height,
              radius: Number.isFinite(rawRadius) && rawRadius > 0 ? rawRadius * scaleY : 0,
              time: performance.now(),
            };
            if (this.canvas.id === 'canvas') {
              recentRoundRects.push(record);
              if (recentRoundRects.length > 32) recentRoundRects.shift();
            } else {
              let list = offscreenRoundRects.get(this.canvas);
              if (!list) {
                list = [];
                offscreenRoundRects.set(this.canvas, list);
              }
              list.push(record);
              if (list.length > 32) list.shift();
            }
          }
          return result;
        };
      }
    };

    patchContextPrototype(CanvasRenderingContext2D.prototype);
    if (typeof OffscreenCanvasRenderingContext2D !== 'undefined') {
      patchContextPrototype(OffscreenCanvasRenderingContext2D.prototype);
    }

    const origDrawImage = CanvasRenderingContext2D.prototype.drawImage;
    if (typeof origDrawImage === 'function') {
      CanvasRenderingContext2D.prototype.drawImage = function (...args) {
        const result = origDrawImage.apply(this, args);
        if (reentrant || this.canvas?.id !== 'canvas') return result;
        const source = args[0];
        const entries = source ? offscreenLabels.get(source) : undefined;
        if (!entries || entries.length === 0) return result;
        const srcWidth = Number(source.width) || 0;
        const srcHeight = Number(source.height) || 0;
        if (srcWidth <= 0 || srcHeight <= 0) return result;

        let sx = 0;
        let sy = 0;
        let sw = srcWidth;
        let sh = srcHeight;
        let dx;
        let dy;
        let dw;
        let dh;
        if (args.length === 3) {
          dx = args[1];
          dy = args[2];
          dw = srcWidth;
          dh = srcHeight;
        } else if (args.length === 5) {
          dx = args[1];
          dy = args[2];
          dw = args[3];
          dh = args[4];
        } else if (args.length >= 9) {
          sx = args[1];
          sy = args[2];
          sw = args[3];
          sh = args[4];
          dx = args[5];
          dy = args[6];
          dw = args[7];
          dh = args[8];
        } else {
          return result;
        }
        if (!(sw > 0 && sh > 0 && dw > 0 && dh > 0)) return result;

        const matchedList = [];
        for (let i = 0; i < entries.length; ++i) {
          const entry = entries[i];
          if (entry.cx < sx - 4 || entry.cx > sx + sw + 4 ||
              entry.cy < sy - 4 || entry.cy > sy + sh + 4) continue;
          matchedList.push(entry);
        }
        if (matchedList.length === 0) return result;
        if (matchedList.length === 1 && args.length >= 9) {
          const entry = matchedList[0];
          const ew = Math.max(1, entry.right - entry.left);
          const eh = Math.max(1, entry.bottom - entry.top);
          if (sw > ew * 4 + 48 || sh > eh * 4 + 48) return result;
        }

        const m = getMatrix(this);
        const rx = dw / sw;
        const ry = dh / sh;
        const blitP0 = transformPoint(m, dx, dy);
        const blitP1 = transformPoint(m, dx + dw, dy + dh);
        const bLeft = Math.min(blitP0.x, blitP1.x);
        const bRight = Math.max(blitP0.x, blitP1.x);
        const bTop = Math.min(blitP0.y, blitP1.y);
        const bBottom = Math.max(blitP0.y, blitP1.y);
        const blitRect = matchedList.length === 1 ? {
          left: bLeft,
          top: bTop,
          right: bRight,
          bottom: bBottom,
          width: bRight - bLeft,
          height: bBottom - bTop,
          radius: 0,
        } : null;

        for (let i = 0; i < matchedList.length; ++i) {
          const matched = matchedList[i];
          const textP0 = transformPoint(m, dx + (matched.left - sx) * rx, dy + (matched.top - sy) * ry);
          const textP1 = transformPoint(m, dx + (matched.right - sx) * rx, dy + (matched.bottom - sy) * ry);
          const tLeft = Math.min(textP0.x, textP1.x);
          const tRight = Math.max(textP0.x, textP1.x);
          const tTop = Math.min(textP0.y, textP1.y);
          const tBottom = Math.max(textP0.y, textP1.y);
          const textBox = {
            left: tLeft,
            top: tTop,
            right: tRight,
            bottom: tBottom,
            width: tRight - tLeft,
            height: tBottom - tTop,
            cx: (tLeft + tRight) / 2,
            cy: (tTop + tBottom) / 2,
          };
          let mappedPill = blitRect;
          if (matched.pill) {
            const p0 = transformPoint(m, dx + (matched.pill.left - sx) * rx, dy + (matched.pill.top - sy) * ry);
            const p1 = transformPoint(m, dx + (matched.pill.right - sx) * rx, dy + (matched.pill.bottom - sy) * ry);
            const pLeft = Math.min(p0.x, p1.x);
            const pRight = Math.max(p0.x, p1.x);
            const pTop = Math.min(p0.y, p1.y);
            const pBottom = Math.max(p0.y, p1.y);
            mappedPill = {
              left: pLeft,
              top: pTop,
              right: pRight,
              bottom: pBottom,
              width: pRight - pLeft,
              height: pBottom - pTop,
              radius: matched.pill.radius * Math.hypot(m.c, m.d) * ry,
            };
          }
          const scale = Math.max(0.01, Math.hypot(m.c, m.d) * ry * matched.scaleY * (matched.fontSize / 14));
          onChannelDrawn(this, matched.role, matched.text, textBox, scale, mappedPill);
        }
        return result;
      };
    }

    const eventToCanvasPoint = (event) => {
      const canvas = document.getElementById('canvas');
      if (!canvas) return null;
      const touch = event.changedTouches?.[0] ?? event.touches?.[0];
      const clientX = event.clientX ?? touch?.clientX;
      const clientY = event.clientY ?? touch?.clientY;
      if (!Number.isFinite(clientX) || !Number.isFinite(clientY)) return null;
      const rect = typeof canvas.getBoundingClientRect === 'function' ? canvas.getBoundingClientRect() : null;
      if (!rect || !rect.width || !rect.height) return null;
      return {
        canvas,
        x: (clientX - rect.left) * canvas.width / rect.width,
        y: (clientY - rect.top) * canvas.height / rect.height,
      };
    };

    const handleMove = (event) => {
      const pt = eventToCanvasPoint(event);
      if (!pt) {
        pointerOnCanvas = false;
        return;
      }
      pointerOnCanvas = true;
      pointerX = pt.x;
      pointerY = pt.y;
      const over = hitTest(pt.x, pt.y);
      if (over) {
        if (pt.canvas.style) pt.canvas.style.cursor = 'pointer';
        cursorForced = true;
      } else if (cursorForced) {
        if (pt.canvas.style && pt.canvas.style.cursor === 'pointer') pt.canvas.style.cursor = '';
        cursorForced = false;
      }
    };

    const handlePress = (event) => {
      const pt = eventToCanvasPoint(event);
      if (!pt || !hitTest(pt.x, pt.y)) return;
      const isPrimary = event.type === 'touchstart' || event.button === undefined || event.button === 0;
      const now = performance.now();
      if (isPrimary && (event.type === 'pointerdown' || event.type === 'touchstart' ||
          (event.type === 'mousedown' && now - lastPrimaryDownAt > 50))) {
        lastPrimaryDownAt = now;
        togglePreference();
      }
      if (typeof event.preventDefault === 'function') event.preventDefault();
      if (typeof event.stopImmediatePropagation === 'function') event.stopImmediatePropagation();
    };

    if (typeof window.addEventListener === 'function') {
      window.addEventListener('pointermove', handleMove, { capture: true, passive: true });
      window.addEventListener('mousemove', handleMove, { capture: true, passive: true });
      window.addEventListener('blur', () => { pointerOnCanvas = false; }, { passive: true });
      for (const type of [
        'pointerdown', 'pointerup', 'pointercancel',
        'mousedown', 'mouseup', 'click',
        'touchstart', 'touchend',
      ]) {
        window.addEventListener(type, handlePress, { capture: true, passive: false });
      }
    }

    void ensureSynced();
    Object.defineProperty(window, '__worldSuperCraftChatToggle', {
      value: Object.freeze({
        isEnabled: () => superCraftEnabled,
        getBoxRect: () => (activeBoxRect ? { ...activeBoxRect } : null),
        getRect: () => (activePillRect ? { ...activePillRect } : null),
      }),
      configurable: false,
    });
  }
  installSuperCraftChatToggle();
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
  // Policy carries the complete selected catalog. Resolve sparse derived rows
  // here so future display adapters can use the same package without adding
  // petal-specific HTTP fields. Never apply World bytecode patches to Rift or
  // to a different frozen-client build.
  function catalogPetalRules(policy, sid, rarity = 0) {
    const catalog = policy?.catalog;
    if (!catalog || policy.rift || catalog.mode === 'rift' ||
        catalog.schema !== 'world.content-catalog/1' ||
        catalog.clientBuild !== '52618caec8c835bda88ce34c17aa6214ef3f7f84' ||
        !Array.isArray(catalog.petals)) return;
    const petal = catalog.petals.find((entry) => entry.sid === sid);
    if (!Array.isArray(petal?.rarities)) return;
    const resolved = {};
    for (let tier = 0; tier <= rarity; ++tier) {
      const row = petal.rarities.find((entry) => entry.rarity === tier);
      if (row?.derived && typeof row.derived === 'object') {
        Object.assign(resolved, row.derived);
      }
    }
    return resolved;
  }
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
      if (!(Number.isFinite(nextValue) && nextValue >= 0)) return;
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
    for (const [sid, spec] of Object.entries(summonTooltipPatchSpecs)) {
      const attributes = catalogPetalRules(policy, sid)?.attributes;
      patchConst(spec.hpOffset, spec.hpBase, attributes?.mob_health, false);
      patchConst(spec.dmgOffset, spec.dmgBase, attributes?.mob_damage, true);
    }
    const jellyKb = catalogPetalRules(policy, 'jelly')?.attributes?.knockback;
    if (Number.isFinite(jellyKb) && jellyKb >= 0 &&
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
    const markLock = catalogPetalRules(policy, 'mark', 8)?.attributes?.lock_in_hel;
    if (Number.isFinite(markLock) && markLock >= 0 &&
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
    for (const [sid, spec] of Object.entries(summonTooltipPatchSpecs)) {
      const attributes = catalogPetalRules(policy, sid)?.attributes;
      const hp = attributes?.mob_health;
      const dmg = attributes?.mob_damage;
      if ((Number.isFinite(hp) && hp >= 0 && Math.abs(hp - spec.hpBase) >= 1e-9) ||
          (Number.isFinite(dmg) && dmg >= 0 && Math.abs(dmg - spec.dmgBase) >= 1e-9)) {
        return true;
      }
    }
    const jellyKb = catalogPetalRules(policy, 'jelly')?.attributes?.knockback;
    if (Number.isFinite(jellyKb) && jellyKb >= 0 &&
        Math.abs(jellyKb - jellyKnockbackPatchSpec.base) >= 1e-9) {
      return true;
    }
    const markLock = catalogPetalRules(policy, 'mark', 8)?.attributes?.lock_in_hel;
    return Number.isFinite(markLock) && markLock >= 0 &&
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
    const reloadMs = Math.round(catalogPetalRules(window.__worldPolicy, 'jelly')?.reloadMs);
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
    syncSuperCraftChatEntries();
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

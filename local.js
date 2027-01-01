// The derived JS calls these two functions at its existing network bridges.
// These functions never fabricate a response or change a message payload.
(() => {
  'use strict';

  if (window.__worldLocal) throw new Error('World local adapter already installed');
  const local = new URL(window.location.href);
  if (!['http:', 'https:'].includes(local.protocol)) {
    throw new Error('World local adapter requires HTTP or HTTPS');
  }
  // Apply before the frozen runtime reads its tutorial state.
  window.localStorage?.setItem('florrio_tutorial', 'complete');
  const runtime = window.Module;

  // Shared UTF-8 / SSO / locale / WASM bridge helpers (zero Canvas 2D prototype hooks).
  const sharedUtf8Decoder = typeof TextDecoder === 'function' ? new TextDecoder('utf-8') : null;
  const sharedUtf8Encoder = typeof TextEncoder === 'function' ? new TextEncoder() : null;
  const sharedEncodeUtf8 = (str) => {
    const text = String(str ?? '');
    if (sharedUtf8Encoder) return sharedUtf8Encoder.encode(text);
    const out = [];
    for (let i = 0; i < text.length; ++i) {
      const cp = text.codePointAt(i);
      if (cp > 0xffff) ++i;
      if (cp < 0x80) out.push(cp);
      else if (cp < 0x800) out.push(0xc0 | (cp >> 6), 0x80 | (cp & 0x3f));
      else if (cp < 0x10000) out.push(0xe0 | (cp >> 12), 0x80 | ((cp >> 6) & 0x3f), 0x80 | (cp & 0x3f));
      else out.push(0xf0 | (cp >> 18), 0x80 | ((cp >> 12) & 0x3f), 0x80 | ((cp >> 6) & 0x3f), 0x80 | (cp & 0x3f));
    }
    return Uint8Array.from(out);
  };
  const sharedDecodeUtf8 = (bytes, ptr, len) => {
    if (!bytes || len <= 0 || ptr <= 0 || ptr + len > bytes.length) return '';
    const slice = bytes.subarray(ptr, ptr + len);
    if (sharedUtf8Decoder) return sharedUtf8Decoder.decode(slice);
    let out = '';
    for (let i = 0; i < slice.length; ++i) out += String.fromCharCode(slice[i]);
    return out;
  };
  const sharedWriteBridgeCString = (bytes, offset, str, maxBytes = 250) => {
    if (!bytes || offset <= 0 || offset + maxBytes + 1 > bytes.length) return;
    const encoded = sharedEncodeUtf8(str);
    const len = Math.min(encoded.length, maxBytes);
    for (let i = 0; i < len; ++i) bytes[offset + i] = encoded[i];
    bytes[offset + len] = 0;
  };
  const sharedReadSsoString = (bytes, words, addr) => {
    if (!bytes || !words || addr <= 0 || addr + 12 > bytes.length) return '';
    const tag = bytes[addr + 11];
    if (tag & 0x80) {
      const ptr = words[addr >>> 2];
      const len = words[(addr + 4) >>> 2];
      if (!ptr || len > 4096) return '';
      return sharedDecodeUtf8(bytes, ptr, len);
    }
    return sharedDecodeUtf8(bytes, addr, tag);
  };
  const sharedNormalizeClientLang = (raw) => {
    const lower = String(raw || '').trim().toLowerCase().replace(/_/g, '-');
    if (!lower) return '';
    if (lower.startsWith('zh-tw') || lower.startsWith('zh-hk') || lower.startsWith('zh-mo') ||
        lower.startsWith('zh-hant')) return 'zh_TW';
    if (lower.startsWith('zh')) return 'zh_CN';
    if (lower.startsWith('ja')) return 'ja_JP';
    if (lower.startsWith('pt')) return 'pt_BR';
    if (lower.startsWith('ru')) return 'ru_RU';
    if (lower.startsWith('vi')) return 'vi_VN';
    if (lower.startsWith('en')) return 'en_US';
    return 'en_US';
  };
  const sharedReadWasmLiveLang = () => {
    const bytes = runtime?.HEAPU8;
    const words = runtime?.HEAPU32;
    if (!bytes || !words || bytes.length <= 5989568 || bytes[5989568] === 0) return '';
    const flag = bytes[5989567];
    const start = (flag & 0x80) ? words[5989556 >>> 2] : 5989556;
    const len = (flag & 0x80) ? words[(5989556 + 4) >>> 2] : flag;
    if (!len || len < 2 || len > 32 || !start || start + len > bytes.length) return '';
    let raw = '';
    for (let i = 0; i < len; ++i) {
      const ch = bytes[start + i];
      if (ch < 0x21 || ch > 0x7e) return '';
      raw += String.fromCharCode(ch);
    }
    if (!raw.includes('-') && !raw.includes('_')) return '';
    return sharedNormalizeClientLang(raw);
  };
  const sharedReadAuthoritativeClientLang = () => {
    const wasmLang = sharedReadWasmLiveLang();
    if (wasmLang) return wasmLang;
    const raw = String(document?.documentElement?.lang || '').trim();
    if (!raw || (!raw.includes('-') && !raw.includes('_'))) return '';
    return sharedNormalizeClientLang(raw);
  };
  const sharedGuessBrowserLang = () => (
    sharedNormalizeClientLang(typeof navigator !== 'undefined' ? navigator?.language : '') || 'en_US'
  );
  const sharedResolveClientLang = () => sharedReadAuthoritativeClientLang() || sharedGuessBrowserLang();

  let cachedSharedUiBridgePtr = 0;
  const getSharedUiBridgePtr = () => {
    if (cachedSharedUiBridgePtr > 0) return cachedSharedUiBridgePtr;
    const fn = runtime?.asm?.__world_ui_bridge_ptr;
    if (typeof fn !== 'function') return 0;
    const ptr = Number(fn()) >>> 0;
    if (ptr > 0) cachedSharedUiBridgePtr = ptr;
    return cachedSharedUiBridgePtr;
  };
  let cachedSharedGuildBridgePtr = 0;
  const getSharedGuildBridgePtr = () => {
    if (cachedSharedGuildBridgePtr > 0) return cachedSharedGuildBridgePtr;
    const fn = runtime?.asm?.__world_guild_bridge_ptr;
    if (typeof fn !== 'function') return 0;
    const ptr = Number(fn()) >>> 0;
    if (ptr > 0) cachedSharedGuildBridgePtr = ptr;
    return cachedSharedGuildBridgePtr;
  };

  // Native WASM "Super Craft" chat filter pill & Squad Join/Merge popup bridge:
  // 1. Syncs the Super Craft toggle pill (drawn natively in client.wasm after Whisper),
  //    filters Super craft notices live in the client chat buffer, and persists to
  //    /world/accounts/chat-preferences.
  // 2. Detects Join Request / Squad Merge notices in the native chat buffer and pushes
  //    localized title/subtext/button strings directly into the native Squad Invite popup.
  let syncSuperCraftChatEntries = () => {};
  let syncSuperCraftAndSquadBridge = () => {};
  let getSquadRequestFromChat = () => null;
  function installSuperCraftChatToggle() {
    const storagePrefix = 'world_chat_super_craft';
    const tokenPattern = /^[0-9a-f]{64}$/;
    const labelByLang = new Map([
      ['en_US', 'Super Craft'],
      ['zh_CN', '超级合成'],
      ['zh_TW', '超級合成'],
      ['ja_JP', 'スーパークラフト'],
      ['pt_BR', 'Combinar Supremo'],
      ['ru_RU', 'Супер крафт'],
      ['vi_VN', 'Chế tạo Siêu Đẳng'],
    ]);
    const superCraftNoticePattern =
      /(?:has been crafted|合成了|合成出了|クラフトされた|foi combinad[oa]|был[аои]?\s+скрафчен|đã được chế tạo)/i;

    const squadJoinReceivedSuffixes = [
      ' requested to join your squad.',
      '申请加入你的小队。',
      '申請加入你的小隊。',
      'がスクワッドへの参加を申請しています。',
      ' pediu para entrar no seu time.',
      ' просит принять в вашу команду.',
      ' xin vào đội của bạn.',
    ];
    const squadMergeReceivedPatterns = [
      /^(.+) requested to merge squads \((\d+\+\d+)\)\.$/,
      /^(.+)申请合并小队（(\d+\+\d+)）。$/,
      /^(.+)申請合併小隊（(\d+\+\d+)）。$/,
      /^(.+)がスクワッドの統合を申請しています（(\d+\+\d+)）。$/,
      /^(.+) pediu para mesclar os times \((\d+\+\d+)\)\.$/,
      /^(.+) предлагает объединить команды \((\d+\+\d+)\)\.$/,
      /^(.+) xin gộp đội \((\d+\+\d+)\)\.$/,
    ];
    const squadInvitedByMatchers = [
      { prefix: 'Invited by: ', suffix: '' },
      { prefix: '邀请者：', suffix: '' },
      { prefix: '來自: ', suffix: ' 的小隊邀請' },
      { prefix: '招待元: ', suffix: '' },
      { prefix: 'Convidado por: ', suffix: '' },
      { prefix: 'От игрока ', suffix: '' },
      { prefix: 'Bạn được mời bởi: ', suffix: '' },
    ];
    const squadPopupLabels = {
      join: {
        en_US: { title: 'Join Request', sub: (s) => `Applicant: ${s}`, btn: 'Accept' },
        zh_CN: { title: '入队申请', sub: (s) => `申请人：${s}`, btn: '同意' },
        zh_TW: { title: '入隊申請', sub: (s) => `申請人：${s}`, btn: '同意' },
        ja_JP: { title: '参加申請', sub: (s) => `申請者: ${s}`, btn: '承認' },
        pt_BR: { title: 'Pedido de Entrada', sub: (s) => `Solicitante: ${s}`, btn: 'Aceitar' },
        ru_RU: { title: 'Запрос в Команду', sub: (s) => `Запрос от: ${s}`, btn: 'Принять' },
        vi_VN: { title: 'Xin vào Đội', sub: (s) => `Người xin: ${s}`, btn: 'Chấp nhận' },
      },
      merge: {
        en_US: { title: 'Squad Merge', sub: (s, sz) => sz ? `Merge with: ${s} (${sz})` : `Merge with: ${s}`, btn: 'Merge' },
        zh_CN: { title: '合并小队', sub: (s, sz) => sz ? `申请合并：${s}（${sz}）` : `申请合并：${s}`, btn: '合并' },
        zh_TW: { title: '合併小隊', sub: (s, sz) => sz ? `申請合併：${s}（${sz}）` : `申請合併：${s}`, btn: '合併' },
        ja_JP: { title: 'スクワッド統合', sub: (s, sz) => sz ? `統合申請: ${s}（${sz}）` : `統合申請: ${s}`, btn: '統合' },
        pt_BR: { title: 'Mesclar Times', sub: (s, sz) => sz ? `Mesclar com: ${s} (${sz})` : `Mesclar com: ${s}`, btn: 'Mesclar' },
        ru_RU: { title: 'Слияние Команд', sub: (s, sz) => sz ? `Слияние: ${s} (${sz})` : `Слияние: ${s}`, btn: 'Слить' },
        vi_VN: { title: 'Gộp Đội', sub: (s, sz) => sz ? `Xin gộp: ${s} (${sz})` : `Xin gộp: ${s}`, btn: 'Gộp' },
      },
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

    const hiddenChatEntries = new Map();
    const isSuperCraftChatEntry = (bytes, words, entry, lineCount) => {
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
          const chunk = sharedReadSsoString(bytes, words, textSpan + 20);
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

    const parseSquadNoticeText = (text) => {
      if (!text) return null;
      for (let i = 0; i < squadJoinReceivedSuffixes.length; ++i) {
        const suffix = squadJoinReceivedSuffixes[i];
        if (text.endsWith(suffix) && text.length > suffix.length) {
          return { kind: 'join', sender: text.slice(0, text.length - suffix.length), sizes: '' };
        }
      }
      for (let i = 0; i < squadMergeReceivedPatterns.length; ++i) {
        const m = squadMergeReceivedPatterns[i].exec(text);
        if (m && m[1]) return { kind: 'merge', sender: m[1], sizes: m[2] || '' };
      }
      for (let i = 0; i < squadInvitedByMatchers.length; ++i) {
        const { prefix, suffix } = squadInvitedByMatchers[i];
        if (text.startsWith(prefix) && (!suffix || text.endsWith(suffix)) &&
            text.length > prefix.length + suffix.length) {
          return {
            kind: 'invite',
            sender: text.slice(prefix.length, suffix ? text.length - suffix.length : text.length),
            sizes: '',
          };
        }
      }
      return null;
    };

    const readSquadNoticeEntryText = (bytes, words, entry, lineCount) => {
      if (bytes[entry + 19] !== 1 || words[(entry + 44) >>> 2] !== 6) return null;
      const linesPtr = words[(entry + 12) >>> 2];
      if (!linesPtr || lineCount === 0 || lineCount > 16 || linesPtr + lineCount * 32 > bytes.length) {
        return null;
      }
      let hasSquadPink = false;
      let rawText = '';
      let spacedText = '';
      for (let lineIdx = 0; lineIdx < lineCount; ++lineIdx) {
        const line = linesPtr + lineIdx * 32;
        const spanCount = words[line >>> 2];
        const spansPtr = words[(line + 8) >>> 2];
        if (!spansPtr || spanCount === 0 || spanCount > 64 || spansPtr + spanCount * 56 > bytes.length) {
          continue;
        }
        if (lineIdx > 0 && spacedText && !spacedText.endsWith(' ')) spacedText += ' ';
        for (let spanIdx = 0; spanIdx < spanCount; ++spanIdx) {
          const span = spansPtr + spanIdx * 56;
          if (bytes[span + 52] !== 0) continue;
          const textSpan = span + 4;
          const r = bytes[textSpan + 32];
          const g = bytes[textSpan + 33];
          const b = bytes[textSpan + 34];
          const chunk = sharedReadSsoString(bytes, words, textSpan + 20);
          if (!chunk) continue;
          if (r === 255 && g === 148 && b === 201) {
            hasSquadPink = true;
          } else if (chunk.trim().length > 0) {
            return null;
          }
          rawText += chunk;
          spacedText += chunk;
        }
      }
      if (!hasSquadPink) return null;
      return { rawText: rawText.trim(), spacedText: spacedText.trim() };
    };

    let lastSyncedChatCount = -1;
    let lastSyncedChatTailPtr = -1;
    let lastSyncedChatEnabled = null;
    syncSuperCraftChatEntries = () => {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      if (!bytes || !words || bytes.length < 5818040 + 1632 * 100) return;
      const count = bytes[5818032];
      if (count === 0 || count > 100) {
        hiddenChatEntries.clear();
        lastSyncedChatCount = count;
        lastSyncedChatTailPtr = -1;
        lastSyncedChatEnabled = superCraftEnabled;
        return;
      }
      const tailEntry = 5818040 + (count - 1) * 1632;
      const tailPtr = words[(tailEntry + 12) >>> 2];
      const chatChanged = count !== lastSyncedChatCount || tailPtr !== lastSyncedChatTailPtr;
      if (!chatChanged && superCraftEnabled === lastSyncedChatEnabled) return;
      lastSyncedChatCount = count;
      lastSyncedChatTailPtr = tailPtr;
      lastSyncedChatEnabled = superCraftEnabled;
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

    let squadScanCount = -1;
    let squadScanTailPtr = -1;
    const squadLatestBySender = new Map();
    let squadLatestOverall = null;
    getSquadRequestFromChat = (senderName) => {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      if (bytes && words && bytes.length >= 5818040 + 1632 * 100) {
        const count = bytes[5818032];
        if (count > 0 && count <= 100) {
          const tailEntry = 5818040 + (count - 1) * 1632;
          const tailPtr = words[(tailEntry + 12) >>> 2];
          if (count !== squadScanCount || tailPtr !== squadScanTailPtr) {
            squadScanCount = count;
            squadScanTailPtr = tailPtr;
            squadLatestBySender.clear();
            squadLatestOverall = null;
            const first = Math.max(0, count - 24);
            for (let i = count - 1; i >= first; --i) {
              const entry = 5818040 + i * 1632;
              const lineCount = words[(entry + 4) >>> 2];
              const texts = readSquadNoticeEntryText(bytes, words, entry, lineCount);
              if (!texts) continue;
              const parsed = parseSquadNoticeText(texts.spacedText) ||
                parseSquadNoticeText(texts.rawText);
              if (!parsed) continue;
              if (!squadLatestOverall) squadLatestOverall = parsed;
              if (!squadLatestBySender.has(parsed.sender)) {
                squadLatestBySender.set(parsed.sender, parsed);
              }
            }
          }
          if (senderName) return squadLatestBySender.get(senderName) || null;
          return squadLatestOverall;
        }
      }
      return null;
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

    function applySuperCraftPreference(nextEnabled) {
      const next = Boolean(nextEnabled);
      if (next === superCraftEnabled) return;
      superCraftEnabled = next;
      toggleVersion += 1;
      dirtySync = true;
      const token = readToken();
      writeStorage(storageKeyFor(token), superCraftEnabled ? '1' : '0');
      syncSuperCraftChatEntries();
      void flushPost();
    }

    let lastScToggleSeq = 0;
    let lastScLabelLang = '';
    let scLabelGen = 0;
    let lastPillSeenAt = 0;
    let lastSquadPopupKey = '';

    syncSuperCraftAndSquadBridge = (now) => {
      const ptr = getSharedUiBridgePtr();
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      if (!ptr || !bytes || !words || ptr + 12288 > bytes.length) return;
      const ts = Number.isFinite(now) ? now : performance.now();

      // 1. Poll native Super Craft pill clicks (+10244) & mirror enabled byte (+10240).
      const curToggleSeq = words[(ptr + 10244) >>> 2] >>> 0;
      if (curToggleSeq !== lastScToggleSeq) {
        lastScToggleSeq = curToggleSeq;
        applySuperCraftPreference(bytes[ptr + 10240] !== 0);
      } else {
        bytes[ptr + 10240] = superCraftEnabled ? 1 : 0;
      }

      if (bytes[ptr + 10241] !== 0) {
        bytes[ptr + 10241] = 0;
        lastPillSeenAt = ts;
        void ensureSynced();
      }

      const lang = sharedResolveClientLang();
      if (lang !== lastScLabelLang) {
        lastScLabelLang = lang;
        sharedWriteBridgeCString(bytes, ptr + 10368, labelByLang.get(lang) || 'Super Craft', 60);
        scLabelGen = (scLabelGen + 1) >>> 0;
        words[(ptr + 10248) >>> 2] = scLabelGen;
      }

      // 2. Sync native Squad Join/Merge popup text override (+11264..12231).
      const popupActive = bytes.length > 5482885 && bytes[5482885] !== 0;
      if (!popupActive) {
        if (bytes[ptr + 11264] !== 0) bytes[ptr + 11264] = 0;
        lastSquadPopupKey = '';
        return;
      }
      const senderLen = Math.min(126, words[(ptr + 12224) >>> 2] >>> 0);
      const senderSeq = words[(ptr + 12228) >>> 2] >>> 0;
      const sender = senderLen > 0 ? sharedDecodeUtf8(bytes, ptr + 12096, senderLen) : '';
      const req = getSquadRequestFromChat(sender || null);
      if (req && (req.kind === 'join' || req.kind === 'merge')) {
        const table = squadPopupLabels[req.kind];
        const loc = table[lang] || table.en_US;
        const who = sender || req.sender;
        const title = loc.title;
        const sub = loc.sub(who, req.sizes || '');
        const btn = loc.btn;
        const key = `${senderSeq}|${req.kind}|${lang}|${title}|${sub}|${btn}`;
        if (key !== lastSquadPopupKey) {
          lastSquadPopupKey = key;
          sharedWriteBridgeCString(bytes, ptr + 11328, title, 124);
          sharedWriteBridgeCString(bytes, ptr + 11456, sub, 250);
          sharedWriteBridgeCString(bytes, ptr + 11712, btn, 124);
        }
        bytes[ptr + 11264] = 1;
      } else {
        bytes[ptr + 11264] = 0;
        lastSquadPopupKey = '';
      }
    };

    const readBridgeRect = (offset) => {
      const ptr = getSharedUiBridgePtr();
      const bytes = runtime?.HEAPU8;
      const floats = runtime?.HEAPF32;
      if (!ptr || !bytes || !floats || ((ptr + offset + 20) >>> 2) > floats.length) return null;
      const visible = bytes[ptr + 10241] !== 0 ||
        (lastPillSeenAt > 0 && performance.now() - lastPillSeenAt < 300);
      if (!visible) return null;
      const base = (ptr + offset) >>> 2;
      if (!(floats[base + 4] > 0.5)) return null;
      return {
        left: floats[base],
        top: floats[base + 1],
        right: floats[base + 2],
        bottom: floats[base + 3],
      };
    };

    void ensureSynced();
    Object.defineProperty(window, '__worldSuperCraftChatToggle', {
      value: Object.freeze({
        isEnabled: () => superCraftEnabled,
        setEnabled: (v) => {
          applySuperCraftPreference(Boolean(v));
          syncSuperCraftAndSquadBridge(performance.now());
        },
        getBoxRect: () => readBridgeRect(10304),
        getRect: () => readBridgeRect(10280),
      }),
      configurable: false,
    });
  }
  installSuperCraftChatToggle();

  // Native WASM Guild UI bridge:
  // 1. Pushes authoritative /world/accounts/guild-ui state (Members N/200 header,
  //    Leader vs Officer roles, officer cap) directly into client.wasm's native
  //    Guild renderer (zero Canvas 2D text interception or overlay flicker).
  // 2. Polls native UiControl clicks on the Leader's [Officer] toggle buttons and
  //    keeps guild slash commands (/officer, /guild-merge, etc.) wired to HTTP.
  let syncGuildUiBridge = () => {};
  function installGuildUiEnhancer() {
    const tokenPattern = /^[0-9a-f]{64}$/;
    const initialUrlToken = local.searchParams.get('token');
    let tabToken = typeof initialUrlToken === 'string' && tokenPattern.test(initialUrlToken)
      ? initialUrlToken
      : '';
    const readToken = () => {
      if (tabToken) return tabToken;
      try {
        const value = window.localStorage?.getItem('cp6_player_id');
        if (typeof value === 'string' && tokenPattern.test(value)) {
          tabToken = value;
          return tabToken;
        }
      } catch {}
      return '';
    };

    const officerBadgeByLang = new Map([
      ['en_US', '(Officer)'],
      ['zh_CN', '（官员）'],
      ['zh_TW', '(公會官員)'],
      ['ja_JP', '（オフィサー）'],
      ['pt_BR', '(Oficial)'],
      ['ru_RU', '(Офицер)'],
      ['vi_VN', '(Sĩ Quan)'],
    ]);
    const officerButtonLabelByLang = new Map([
      ['en_US', 'Officer'],
      ['zh_CN', '官员'],
      ['zh_TW', '官員'],
      ['ja_JP', '役員'],
      ['pt_BR', 'Oficial'],
      ['ru_RU', 'Офицер'],
      ['vi_VN', 'Sĩ Quan'],
    ]);
    const membersHeaderFormatByLang = new Map([
      ['en_US', (n, max) => `Members (${n}/${max})`],
      ['zh_CN', (n, max) => `共有${n}/${max}个成员`],
      ['zh_TW', (n, max) => `成員數量 (${n}/${max})`],
      ['ja_JP', (n, max) => `メンバー（${n}/${max}）`],
      ['pt_BR', (n, max) => `Membros (${n}/${max})`],
      ['ru_RU', (n, max) => `Участники (${n}/${max})`],
      ['vi_VN', (n, max) => `Thành viên (${n}/${max})`],
    ]);
    const guildSlashCommandRe =
      /^\/(officer|officers|promote|demote|gkick|guild-page|guild-leave|gleave|guild-merge|gmerge|guild-merge-accept|gmerge-accept|guild-merge-decline|gmerge-decline|guild-merge-cancel|gmerge-cancel|guild-unmerge|gunmerge|guild-squad|gsquad)(?:\s|$)/i;

    let guildState = {
      inGuild: false,
      name: '',
      tag: '',
      leaderName: '',
      parentGuildName: '',
      parentGuildTag: '',
      totalMembers: 0,
      ownMembers: 0,
      maxMembers: 200,
      page: 0,
      pageCount: 1,
      pageSize: 200,
      officerCount: 0,
      maxOfficers: 10,
      isLeader: false,
      isOfficer: false,
      subGuildNames: [],
      leaderNames: [],
      officerNames: [],
      memberNames: [],
      memberRawNames: [],
    };
    let leaderNameSet = new Set();
    let officerNameSet = new Set();
    let memberNameMap = new Map();
    let leaderNameLower = '';
    let guildStateLoaded = false;
    let guildStateVersion = 0;
    let lastFetchAt = 0;
    let fetchInFlight = false;
    let officerPostInFlight = false;
    let guildMutationSeq = 0;
    let lastGuildPanelSeenAt = -Infinity;

    const applyGuildState = (data) => {
      if (!data || typeof data !== 'object') return;
      guildStateLoaded = true;
      guildStateVersion += 1;
      const memberNames = Array.isArray(data.memberNames) ? data.memberNames.map(String) : [];
      const memberRawNames = Array.isArray(data.memberRawNames) ? data.memberRawNames.map(String) : [];
      const leaderNames = Array.isArray(data.leaderNames) && data.leaderNames.length > 0
        ? data.leaderNames.map(String)
        : (data.leaderName ? [String(data.leaderName)] : []);
      const totalMembers = Number(data.totalMembers) || 0;
      const ownMembers = data.ownMembers !== undefined ? (Number(data.ownMembers) || 0) : totalMembers;
      guildState = {
        inGuild: Boolean(data.inGuild),
        name: String(data.name || ''),
        tag: String(data.tag || ''),
        leaderName: String(data.leaderName || ''),
        parentGuildName: String(data.parentGuildName || ''),
        parentGuildTag: String(data.parentGuildTag || ''),
        totalMembers,
        ownMembers,
        maxMembers: Number(data.maxMembers) || 200,
        page: 0,
        pageCount: 1,
        pageSize: Number(data.pageSize) || 200,
        officerCount: Number(data.officerCount) || 0,
        maxOfficers: Number(data.maxOfficers) || 10,
        isLeader: Boolean(data.isLeader),
        isOfficer: Boolean(data.isOfficer),
        subGuildNames: Array.isArray(data.subGuildNames) ? data.subGuildNames.map(String) : [],
        leaderNames,
        officerNames: Array.isArray(data.officerNames) ? data.officerNames.map(String) : [],
        memberNames,
        memberRawNames,
      };
      leaderNameSet = new Set(guildState.leaderNames.map((n) => n.toLowerCase()));
      officerNameSet = new Set(guildState.officerNames.map((n) => n.toLowerCase()));
      memberNameMap = new Map();
      for (let i = 0; i < guildState.memberNames.length; ++i) {
        const shown = guildState.memberNames[i];
        const raw = guildState.memberRawNames[i] || shown;
        if (shown) memberNameMap.set(shown.toLowerCase(), raw);
      }
      leaderNameLower = guildState.leaderName.toLowerCase();
      window.__worldGuildOfficerCanLeave = Boolean(
        guildState.inGuild && (
          (guildState.isOfficer && !guildState.isLeader) ||
          (guildState.isLeader && guildState.ownMembers <= 1)
        ),
      );
      syncGuildUiBridge(1, performance.now());
    };

    async function refreshGuildState(force = false) {
      if (fetchInFlight || officerPostInFlight ||
          typeof window.fetch !== 'function') return;
      const now = performance.now();
      if (!force && now - lastFetchAt < 1500) return;
      const token = readToken();
      if (!token) {
        window.__worldGuildOfficerCanLeave = false;
        return;
      }
      const seq = guildMutationSeq;
      lastFetchAt = now;
      fetchInFlight = true;
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq && !officerPostInFlight) {
            applyGuildState(data);
          }
        }
      } catch {}
      finally {
        fetchInFlight = false;
      }
    }
    let lastLeavePredicateAt = -Infinity;
    window.__worldGuildOfficerCanLeave = false;
    window.__worldRefreshGuildState = (force = false) => {
      const now = performance.now();
      const justWoke = now - lastLeavePredicateAt > 500;
      lastLeavePredicateAt = now;
      const panelVisible = now - lastGuildPanelSeenAt <= 500;
      if (force || !guildStateLoaded || justWoke || panelVisible) {
        void refreshGuildState(Boolean(force || justWoke));
      }
    };

    async function requestSetOfficer(targetName, promote, displayName = targetName) {
      if (officerPostInFlight || typeof window.fetch !== 'function' || !targetName) return;
      const token = readToken();
      if (!token) return;
      ++guildMutationSeq;
      lastFetchAt = performance.now();
      officerPostInFlight = true;
      const seq = guildMutationSeq;
      const shown = displayName || targetName;
      const lower = shown.toLowerCase();
      const prevOfficers = [...guildState.officerNames];
      const prevCount = guildState.officerCount;
      const already = officerNameSet.has(lower);
      const nextOfficers = promote
        ? (already ? prevOfficers : [...prevOfficers, shown])
        : prevOfficers.filter((n) => n.toLowerCase() !== lower);
      const nextCount = promote
        ? (already ? prevCount : prevCount + 1)
        : (already ? Math.max(0, prevCount - 1) : prevCount);
      applyGuildState({
        ...guildState,
        officerNames: nextOfficers,
        officerCount: nextCount,
      });
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify({ action: 'set-officer', name: targetName, officer: Boolean(promote) }),
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq) {
            applyGuildState(data);
          }
        } else if (seq === guildMutationSeq) {
          applyGuildState({
            ...guildState,
            officerNames: prevOfficers,
            officerCount: prevCount,
          });
        }
      } catch {
        if (seq === guildMutationSeq) {
          applyGuildState({
            ...guildState,
            officerNames: prevOfficers,
            officerCount: prevCount,
          });
        }
      } finally {
        officerPostInFlight = false;
        lastFetchAt = performance.now();
      }
    }

    async function requestGuildCommand(command) {
      if (typeof window.fetch !== 'function' || !command) return;
      const token = readToken();
      if (!token) return;
      ++guildMutationSeq;
      const seq = guildMutationSeq;
      lastFetchAt = performance.now();
      try {
        const resp = await window.fetch('/world/accounts/guild-ui', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify({ action: 'command', command }),
          cache: 'no-store',
          credentials: 'omit',
          referrerPolicy: 'no-referrer',
        });
        if (resp.ok) {
          const data = await resp.json();
          if (seq === guildMutationSeq) {
            applyGuildState(data);
          }
        }
      } catch {}
    }

    let lastClickSeq = 0;
    let lastGuildPanelFrame = 0;
    let lastKnownGuildPtr = 0;
    let lastGuildStringsLang = '';
    let guildStringsGen = 0;
    let lastWrittenMembersHeader = '';
    let lastSyncedStateVersion = -1;
    let lastSlotScanAt = -Infinity;
    const slotMembers = new Array(200).fill(null);

    const resolveActiveGuildPtr = (bytes, words, bridgePtr) => {
      if (bytes.length > 5440336 + 1048 && bytes[5440332] !== 0) {
        if (words[(5440336 + 1036) >>> 2] === 0) return 0;
        const listPtr = words[(5440336 + 1044) >>> 2] >>> 0;
        if (listPtr > 0 && listPtr + 4 <= bytes.length) {
          const g = words[listPtr >>> 2] >>> 0;
          if (g > 0) return g;
        }
      }
      return words[(bridgePtr + 32) >>> 2] >>> 0;
    };

    const readGuildSlotName = (bytes, words, guildPtr, slot) => {
      if (!guildPtr || slot < 0 || slot >= 200) return '';
      const bank = slot >= 100 ? guildPtr + 6840 : guildPtr;
      const s = slot >= 100 ? slot - 100 : slot;
      if (bank + 2444 + s >= bytes.length) return '';
      if ((bytes[bank + 2444 + s] & 1) === 0) return '';
      return sharedReadSsoString(bytes, words, bank + 32 + s * 12);
    };

    syncGuildUiBridge = (worldActive, now) => {
      const ptr = getSharedGuildBridgePtr();
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      if (!ptr || !bytes || !words || ptr + 1024 > bytes.length) return;
      const ts = Number.isFinite(now) ? now : performance.now();

      const guildPtr = resolveActiveGuildPtr(bytes, words, ptr);
      const seenFrame = words[(ptr + 36) >>> 2] >>> 0;
      const panelDrew = seenFrame !== 0 && seenFrame !== lastGuildPanelFrame;
      if (panelDrew) {
        const panelReopened = lastGuildPanelFrame === 0 || (ts - lastGuildPanelSeenAt > 500);
        lastGuildPanelFrame = seenFrame;
        lastGuildPanelSeenAt = ts;
        void refreshGuildState(panelReopened);
      }
      if (guildPtr !== lastKnownGuildPtr) {
        lastKnownGuildPtr = guildPtr;
        lastSyncedStateVersion = -1;
        if (guildPtr > 0) void refreshGuildState(true);
      } else if (guildPtr > 0 && !guildStateLoaded && worldActive) {
        void refreshGuildState(false);
      }

      // 1. Poll native WASM clicks on Officer toggle buttons (+12 seq, +16 slot, +20 promote).
      const curClickSeq = words[(ptr + 12) >>> 2] >>> 0;
      if (curClickSeq !== lastClickSeq) {
        lastClickSeq = curClickSeq;
        const slot = words[(ptr + 16) >>> 2] >>> 0;
        const promote = bytes[ptr + 20] !== 0;
        if (slot < 200) {
          let info = slotMembers[slot];
          if (!info && guildPtr > 0) {
            const shown = readGuildSlotName(bytes, words, guildPtr, slot);
            if (shown) {
              info = {
                displayName: shown,
                rawName: memberNameMap.get(shown.toLowerCase()) || shown,
              };
            }
          }
          if (info && info.rawName) {
            void requestSetOfficer(info.rawName, promote, info.displayName);
          }
        }
      }

      // 2. Push guild metadata & localized strings into native WASM bridge.
      const activeLoaded = guildStateLoaded && guildState.inGuild;
      bytes[ptr + 8] = activeLoaded ? 1 : 0;
      bytes[ptr + 9] = guildState.isLeader ? 1 : 0;
      bytes[ptr + 10] = Math.min(255, Math.max(0, guildState.officerCount | 0));
      bytes[ptr + 11] = Math.min(255, Math.max(1, guildState.maxOfficers | 0));

      const lang = sharedResolveClientLang();
      if (lang !== lastGuildStringsLang) {
        lastGuildStringsLang = lang;
        sharedWriteBridgeCString(bytes, ptr + 256, officerBadgeByLang.get(lang) || '(Officer)', 60);
        sharedWriteBridgeCString(bytes, ptr + 320, officerButtonLabelByLang.get(lang) || 'Officer', 60);
        guildStringsGen = (guildStringsGen + 1) >>> 0;
        words[(ptr + 24) >>> 2] = guildStringsGen;
      }

      const headerFormatter = membersHeaderFormatByLang.get(lang) || membersHeaderFormatByLang.get('en_US');
      const membersHeader = activeLoaded && guildState.totalMembers > 0
        ? headerFormatter(guildState.totalMembers, guildState.maxMembers)
        : '';
      if (membersHeader !== lastWrittenMembersHeader) {
        lastWrittenMembersHeader = membersHeader;
        sharedWriteBridgeCString(bytes, ptr + 384, membersHeader, 124);
      }

      // 3. Map every occupied member slot (0..199) to its authoritative native role byte:
      //    0=none, 1=actual Leader, 2=Officer badge, 3=Officer btn (gold), 4=member btn (teal/gray).
      if (!activeLoaded || !guildPtr || guildPtr + 6840 > bytes.length) return;
      const needScan = panelDrew || guildStateVersion !== lastSyncedStateVersion || (ts - lastSlotScanAt >= 200);
      if (!needScan) return;
      lastSyncedStateVersion = guildStateVersion;
      lastSlotScanAt = ts;

      const maxSlots = guildPtr + 13680 <= bytes.length ? 200 : 100;
      for (let slot = 0; slot < 200; ++slot) {
        if (slot >= maxSlots) {
          bytes[ptr + 512 + slot] = 0;
          slotMembers[slot] = null;
          continue;
        }
        const shown = readGuildSlotName(bytes, words, guildPtr, slot);
        if (!shown) {
          bytes[ptr + 512 + slot] = 0;
          slotMembers[slot] = null;
          continue;
        }
        const lower = shown.toLowerCase();
        const isLeader = leaderNameSet.has(lower);
        const isOfficer = !isLeader && officerNameSet.has(lower);
        const canonical = memberNameMap.get(lower) || '';
        const isManageable = guildState.isLeader && Boolean(canonical) && !isLeader && lower !== leaderNameLower;
        let role = 0;
        if (isLeader) role = 1;
        else if (isManageable) role = isOfficer ? 3 : 4;
        else if (isOfficer) role = 2;
        bytes[ptr + 512 + slot] = role;
        slotMembers[slot] = { displayName: shown, rawName: canonical || shown, isOfficer, role };
      }
    };

    const readOfficerButtonRects = () => {
      const ptr = getSharedGuildBridgePtr();
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      const floats = runtime?.HEAPF32;
      if (!ptr || !bytes || !words || !floats || ptr + 133024 > bytes.length) return [];
      const curFrame = words[(ptr + 36) >>> 2] >>> 0;
      if (!curFrame || (performance.now() - lastGuildPanelSeenAt > 300)) return [];
      const out = [];
      for (let slot = 0; slot < 200; ++slot) {
        const role = bytes[ptr + 512 + slot];
        if (role !== 3 && role !== 4) continue;
        const bOff = ptr + 129024 + slot * 20;
        if ((words[(bOff + 16) >>> 2] >>> 0) !== curFrame) continue;
        const fBase = bOff >>> 2;
        const info = slotMembers[slot];
        out.push({
          slot,
          name: info?.rawName || '',
          displayName: info?.displayName || '',
          isOfficer: role === 3,
          enabled: role === 3 || guildState.officerCount < guildState.maxOfficers,
          left: floats[fBase],
          top: floats[fBase + 1],
          right: floats[fBase + 2],
          bottom: floats[fBase + 3],
        });
      }
      return out;
    };

    const handleSlashKeydown = (event) => {
      if (event.key !== 'Enter' && event.keyCode !== 13) return;
      const target = event.target;
      if (!target || target.className !== 'textInput') return;
      const trimmed = String(target.value || '').trim();
      if (!guildSlashCommandRe.test(trimmed)) return;
      if (typeof event.preventDefault === 'function') event.preventDefault();
      if (typeof event.stopImmediatePropagation === 'function') event.stopImmediatePropagation();
      target.value = '';
      try {
        if (typeof Event === 'function' && typeof target.dispatchEvent === 'function') {
          target.dispatchEvent(new Event('input', { bubbles: true }));
        }
      } catch {}
      void requestGuildCommand(trimmed);
      if (typeof requestAnimationFrame === 'function') {
        requestAnimationFrame(() => {
          requestAnimationFrame(() => {
            setTimeout(() => {
              if (!target.isConnected || target.value !== '') return;
              if (typeof document !== 'undefined' && document.activeElement !== target) return;
              try {
                const init = { key: 'Enter', code: 'Enter', keyCode: 13, which: 13, bubbles: true, cancelable: true };
                target.dispatchEvent(new KeyboardEvent('keydown', init));
                target.dispatchEvent(new KeyboardEvent('keyup', init));
              } catch {}
            }, 0);
          });
        });
      }
    };

    if (typeof window.addEventListener === 'function') {
      window.addEventListener('keydown', handleSlashKeydown, { capture: true, passive: false });
    }

    Object.defineProperty(window, '__worldGuildUi', {
      value: Object.freeze({
        getState: () => ({ ...guildState }),
        refresh: () => refreshGuildState(true),
        setOfficer: (name, promote) => requestSetOfficer(String(name || ''), Boolean(promote)),
        runCommand: (cmd) => requestGuildCommand(String(cmd || '')),
        getOfficerButtons: () => readOfficerButtonRects(),
        getBridgePtr: () => getSharedGuildBridgePtr(),
      }),
      configurable: false,
    });
  }
  installGuildUiEnhancer();
  let resetReportedClientLang = null;

  function installExtendedSettingsAndTalentPresets() {
    const settingsI18n = [
      {
        lang: 'en_US',
        autoSwitch: 'Auto-switch talents',
        hideDrops: 'Hide drops below Legendary',
      },
      {
        lang: 'zh_CN',
        autoSwitch: '联动切换天赋',
        hideDrops: '隐藏传奇以下花瓣掉落',
      },
      {
        lang: 'zh_TW',
        autoSwitch: '連動切換天賦',
        hideDrops: '隱藏傳奇以下花瓣掉落',
      },
      {
        lang: 'ja_JP',
        autoSwitch: '装備切替時にタレント連動',
        hideDrops: 'レジェンダリー未満の花びらドロップを非表示',
      },
      {
        lang: 'pt_BR',
        autoSwitch: 'Trocar talentos com loadout',
        hideDrops: 'Esconder drops abaixo de Lendário',
      },
      {
        lang: 'ru_RU',
        autoSwitch: 'Авто-смена талантов',
        hideDrops: 'Скрыть дроп ниже Легендарного',
      },
      {
        lang: 'vi_VN',
        autoSwitch: 'Tự đổi thiên phú theo bộ',
        hideDrops: 'Ẩn cánh hoa dưới Truyền Thuyết',
      },
    ];

    const normalizeClientLang = (raw) => {
      const lower = String(raw || '').trim().toLowerCase().replace(/_/g, '-');
      if (!lower) return '';
      if (lower.startsWith('zh-tw') || lower.startsWith('zh-hk') || lower.startsWith('zh-mo') ||
          lower.startsWith('zh-hant')) return 'zh_TW';
      if (lower.startsWith('zh')) return 'zh_CN';
      if (lower.startsWith('ja')) return 'ja_JP';
      if (lower.startsWith('pt')) return 'pt_BR';
      if (lower.startsWith('ru')) return 'ru_RU';
      if (lower.startsWith('vi')) return 'vi_VN';
      if (lower.startsWith('en')) return 'en_US';
      return 'en_US';
    };
    // Build 52618cae. Native client.wasm stores its live active i18n locale in a
    // 12-byte libc++ SSO std::string at 5989556 (initialized when u8[5989568] != 0),
    // and also mirrors it onto document.documentElement.lang (with region subtag,
    // e.g. "en-US", "zh-CN"). Read WASM memory first, falling back to <html lang>
    // while ignoring the static <html lang="en"> shell tag (no hyphen/underscore).
    const readWasmLiveLang = () => {
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      if (!bytes || !words || bytes.length <= 5989568 || bytes[5989568] === 0) return '';
      const flag = bytes[5989567];
      let start;
      let len;
      if (flag & 0x80) {
        start = words[5989556 >>> 2];
        len = words[(5989556 + 4) >>> 2];
      } else {
        start = 5989556;
        len = flag;
      }
      if (!len || len < 2 || len > 32 || !start || start + len > bytes.length) return '';
      let raw = '';
      for (let i = 0; i < len; ++i) {
        const ch = bytes[start + i];
        if (ch < 0x21 || ch > 0x7e) return '';
        raw += String.fromCharCode(ch);
      }
      if (!raw.includes('-') && !raw.includes('_')) return '';
      return normalizeClientLang(raw);
    };
    const readAuthoritativeClientLang = () => {
      const wasmLang = readWasmLiveLang();
      if (wasmLang) return wasmLang;
      const raw = String(document?.documentElement?.lang || '').trim();
      if (!raw || (!raw.includes('-') && !raw.includes('_'))) return '';
      return normalizeClientLang(raw);
    };
    const guessBrowserLang = () => (
      normalizeClientLang(typeof navigator !== 'undefined' ? navigator?.language : '') || 'en_US'
    );
    const i18nByLang = new Map(settingsI18n.map((entry) => [entry.lang, entry]));
    let activeLang = readAuthoritativeClientLang() || guessBrowserLang();
    let lastReportedLang = '';
    let lastReportedLangToken = '';
    let langRetryAfter = 0;
    let lastWorldActiveForLang = 0;
    resetReportedClientLang = () => {
      lastReportedLang = '';
      lastReportedLangToken = '';
      langRetryAfter = 0;
    };
    const syncClientLanguage = (lang, force = false) => {
      if (!lang || typeof fetch !== 'function') return;
      const token = readToken();
      if (!token) return;
      const now = performance.now();
      if (!force && lang === lastReportedLang && token === lastReportedLangToken) return;
      if (!force && langRetryAfter > now) return;
      lastReportedLang = lang;
      lastReportedLangToken = token;
      langRetryAfter = 0;
      void fetch('/world/accounts/preferences', {
        method: 'POST',
        headers: {
          Authorization: 'Bearer ' + token,
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ language: lang }),
        cache: 'no-store',
      }).then((resp) => {
        if (!resp?.ok && lastReportedLang === lang && lastReportedLangToken === token) {
          lastReportedLang = '';
          lastReportedLangToken = '';
          langRetryAfter = performance.now() + 2000;
        }
      }).catch(() => {
        if (lastReportedLang === lang && lastReportedLangToken === token) {
          lastReportedLang = '';
          lastReportedLangToken = '';
          langRetryAfter = performance.now() + 2000;
        }
      });
    };
    const syncAuthoritativeLanguage = (force = false) => {
      const nativeLang = readAuthoritativeClientLang();
      if (nativeLang) {
        if (nativeLang !== activeLang) activeLang = nativeLang;
        syncClientLanguage(nativeLang, force);
        return nativeLang;
      }
      return '';
    };
    if (typeof MutationObserver === 'function' && document?.documentElement) {
      try {
        const langObserver = new MutationObserver(() => {
          syncAuthoritativeLanguage(false);
        });
        langObserver.observe(document.documentElement, {
          attributes: true,
          attributeFilter: ['lang'],
        });
      } catch {
        // Ignore in minimal test stubs.
      }
    }

    const readToken = () => {
      try {
        const value = window.localStorage?.getItem('cp6_player_id') || '';
        return /^[0-9a-f]{64}$/.test(value) ? value : '';
      } catch {
        return '';
      }
    };

    const prefsState = {
      autoSwitchTalents: false,
      hideLowRarityDrops: false,
    };
    let prefsSyncedToken = '';
    let prefsSyncing = false;
    let prefsLastFetchAt = 0;
    let prefsVersion = 0;

    const MAX_TALENT_PRESET_SLOTS = 20;
    const presetsState = {
      activeSlot: -1,
      slots: Array.from({ length: MAX_TALENT_PRESET_SLOTS }, (_, slot) => ({
        slot,
        saved: false,
        count: 0,
        talents: [],
      })),
    };
    let presetsSyncedToken = '';
    let presetsSyncing = false;
    let presetsLastFetchAt = 0;
    let presetsVersion = 0;

    const syncPreferences = async (force = false) => {
      const token = readToken();
      if (!token) return;
      syncAuthoritativeLanguage();
      const now = performance.now();
      if (!force && prefsSyncedToken === token && now - prefsLastFetchAt < 5000) return;
      if (prefsSyncing) return;
      prefsSyncing = true;
      prefsLastFetchAt = now;
      const capturedVersion = prefsVersion;
      try {
        const resp = await fetch('/world/accounts/preferences', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
        });
        if (resp.ok && capturedVersion === prefsVersion) {
          const data = await resp.json();
          if (capturedVersion === prefsVersion) {
            if (typeof data?.autoSwitchTalents === 'boolean') {
              prefsState.autoSwitchTalents = data.autoSwitchTalents;
            }
            if (typeof data?.hideLowRarityDrops === 'boolean') {
              prefsState.hideLowRarityDrops = data.hideLowRarityDrops;
            }
            prefsSyncedToken = token;
          }
        }
      } catch {
        // Ignore transient network errors; next frame retries.
      } finally {
        prefsSyncing = false;
      }
    };

    const updatePreferences = async (patch) => {
      const token = readToken();
      if (!token) return;
      const myVersion = ++prefsVersion;
      if (typeof patch.autoSwitchTalents === 'boolean') {
        prefsState.autoSwitchTalents = patch.autoSwitchTalents;
      }
      if (typeof patch.hideLowRarityDrops === 'boolean') {
        prefsState.hideLowRarityDrops = patch.hideLowRarityDrops;
      }
      try {
        const resp = await fetch('/world/accounts/preferences', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(patch),
          cache: 'no-store',
        });
        if (resp.ok && myVersion === prefsVersion) {
          const data = await resp.json();
          if (myVersion === prefsVersion) {
            if (typeof data?.autoSwitchTalents === 'boolean') {
              prefsState.autoSwitchTalents = data.autoSwitchTalents;
            }
            if (typeof data?.hideLowRarityDrops === 'boolean') {
              prefsState.hideLowRarityDrops = data.hideLowRarityDrops;
            }
            prefsSyncedToken = token;
          }
        }
      } catch {
        // Keep optimistic state until next sync.
      }
    };

    const applyPresetsResponse = (data) => {
      if (!data || !Array.isArray(data.slots)) return;
      presetsState.activeSlot = Number.isInteger(data.activeSlot) ? data.activeSlot : -1;
      const bySlot = new Map();
      for (const item of data.slots) {
        if (item && Number.isInteger(item.slot)) bySlot.set(item.slot, item);
      }
      presetsState.slots = Array.from({ length: MAX_TALENT_PRESET_SLOTS }, (_, slot) => {
        const found = bySlot.get(slot);
        return found
          ? {
              slot,
              saved: Boolean(found.saved),
              count: Number(found.count) || 0,
              talents: Array.isArray(found.talents) ? found.talents : [],
            }
          : { slot, saved: false, count: 0, talents: [] };
      });
    };

    const syncTalentPresets = async (force = false) => {
      const token = readToken();
      if (!token) return;
      syncAuthoritativeLanguage();
      const now = performance.now();
      if (!force && presetsSyncedToken === token && now - presetsLastFetchAt < 2500) return;
      if (presetsSyncing) return;
      presetsSyncing = true;
      presetsLastFetchAt = now;
      const capturedVersion = presetsVersion;
      try {
        const resp = await fetch('/world/accounts/talent-presets', {
          headers: { Authorization: 'Bearer ' + token },
          cache: 'no-store',
        });
        if (resp.ok && capturedVersion === presetsVersion) {
          const data = await resp.json();
          if (capturedVersion === presetsVersion) {
            applyPresetsResponse(data);
            presetsSyncedToken = token;
          }
        }
      } catch {
        // Retry on next open.
      } finally {
        presetsSyncing = false;
      }
    };

    const mutateTalentPreset = async (action, slot) => {
      const token = readToken();
      if (!token) return;
      const myVersion = ++presetsVersion;
      const prevActive = presetsState.activeSlot;
      const prevSlots = presetsState.slots.map((s) => ({ ...s }));
      if (action === 'save' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS) {
        presetsState.activeSlot = slot;
        presetsState.slots[slot] = { ...presetsState.slots[slot], saved: true };
      } else if (action === 'load' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS &&
          presetsState.slots[slot]?.saved) {
        presetsState.activeSlot = slot;
      } else if (action === 'delete' && slot >= 0 && slot < MAX_TALENT_PRESET_SLOTS) {
        presetsState.slots[slot] = { slot, saved: false, count: 0, talents: [] };
        if (presetsState.activeSlot === slot) presetsState.activeSlot = -1;
      }
      try {
        const payload = action === 'save-current' ? { action } : { action, slot };
        const resp = await fetch('/world/accounts/talent-presets', {
          method: 'POST',
          headers: {
            Authorization: 'Bearer ' + token,
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(payload),
          cache: 'no-store',
        });
        const data = await resp.json().catch(() => ({}));
        if (myVersion === presetsVersion) {
          if (resp.ok) {
            applyPresetsResponse(data);
            presetsSyncedToken = token;
          } else {
            presetsState.activeSlot = prevActive;
            presetsState.slots = prevSlots;
          }
        }
      } catch {
        // Ignore transient failure.
      }
    };

    const utf8Encoder = typeof TextEncoder === 'function' ? new TextEncoder() : null;
    const encodeUtf8Bytes = (str) => {
      const text = String(str ?? '');
      if (utf8Encoder) return utf8Encoder.encode(text);
      const out = [];
      for (let i = 0; i < text.length; ++i) {
        let cp = text.codePointAt(i);
        if (cp > 0xffff) ++i;
        if (cp < 0x80) out.push(cp);
        else if (cp < 0x800) out.push(0xc0 | (cp >> 6), 0x80 | (cp & 0x3f));
        else if (cp < 0x10000) out.push(0xe0 | (cp >> 12), 0x80 | ((cp >> 6) & 0x3f), 0x80 | (cp & 0x3f));
        else out.push(0xf0 | (cp >> 18), 0x80 | ((cp >> 12) & 0x3f), 0x80 | ((cp >> 6) & 0x3f), 0x80 | (cp & 0x3f));
      }
      return Uint8Array.from(out);
    };

    const writeBridgeCString = (bytes, offset, str, maxBytes = 250) => {
      const encoded = encodeUtf8Bytes(str);
      const len = Math.min(encoded.length, maxBytes);
      for (let i = 0; i < len; ++i) bytes[offset + i] = encoded[i];
      bytes[offset + len] = 0;
    };

    let cachedBridgePtr = 0;
    let lastSettingsDirtySeq = 0;
    let lastPresetActionSeq = 0;
    let lastWrittenStringsKey = '';
    let lastBridgeStringsGen = 0;
    let lastSettingsVisibleAt = 0;
    let lastTalentsVisibleAt = 0;

    const getBridgePtr = () => {
      if (cachedBridgePtr > 0) return cachedBridgePtr;
      const fn = runtime?.asm?.__world_ui_bridge_ptr;
      if (typeof fn !== 'function') return 0;
      const ptr = Number(fn()) >>> 0;
      if (ptr > 0) cachedBridgePtr = ptr;
      return cachedBridgePtr;
    };

    const syncWasmUiBridge = () => {
      const ptr = getBridgePtr();
      const bytes = runtime?.HEAPU8;
      const words = runtime?.HEAPU32;
      if (!ptr || !bytes || !words || ptr + 4096 > bytes.length) return;
      const now = performance.now();

      // 1. Poll native WASM clicks on the 2 Game Settings checkboxes.
      const curSettingsSeq = words[(ptr + 12) >>> 2] >>> 0;
      if (curSettingsSeq !== lastSettingsDirtySeq) {
        lastSettingsDirtySeq = curSettingsSeq;
        const nextAuto = bytes[ptr + 8] !== 0;
        const nextHide = bytes[ptr + 9] !== 0;
        const patch = {};
        if (nextAuto !== prefsState.autoSwitchTalents) patch.autoSwitchTalents = nextAuto;
        if (nextHide !== prefsState.hideLowRarityDrops) patch.hideLowRarityDrops = nextHide;
        if (Object.keys(patch).length > 0) {
          void updatePreferences(patch);
        }
      } else {
        bytes[ptr + 8] = prefsState.autoSwitchTalents ? 1 : 0;
        bytes[ptr + 9] = prefsState.hideLowRarityDrops ? 1 : 0;
      }

      // 2. Poll native WASM left-clicks on Talent Preset 1..5 buttons (no right-click;
      //    edits made while a slot is active auto-save directly to that slot on the server).
      const curPresetSeq = words[(ptr + 16) >>> 2] >>> 0;
      if (curPresetSeq !== lastPresetActionSeq) {
        lastPresetActionSeq = curPresetSeq;
        const kind = bytes[ptr + 20];
        const slot = bytes[ptr + 21];
        if (slot < 5 && kind === 1) {
          const info = presetsState.slots[slot];
          if (!(presetsState.activeSlot === slot && info?.saved)) {
            void mutateTalentPreset(info?.saved ? 'load' : 'save', slot);
          }
        }
      }

      // 3. Push activeSlot & savedMask (bits 0..4) into WASM bridge.
      const activeSlot = presetsState.activeSlot;
      bytes[ptr + 10] = (activeSlot >= 0 && activeSlot < 5 && presetsState.slots[activeSlot]?.saved)
        ? activeSlot
        : 255;
      let savedMask = 0;
      for (let slot = 0; slot < 5; ++slot) {
        if (presetsState.slots[slot]?.saved) savedMask |= (1 << slot);
      }
      bytes[ptr + 11] = savedMask;

      // 4. Lazy-sync server preferences / talent presets whenever the native panels become visible.
      if (bytes[ptr + 23] !== 0) {
        bytes[ptr + 23] = 0;
        const reopened = now - lastSettingsVisibleAt > 250;
        lastSettingsVisibleAt = now;
        void syncPreferences(reopened);
      }
      if (bytes[ptr + 22] !== 0) {
        bytes[ptr + 22] = 0;
        const reopened = now - lastTalentsVisibleAt > 250;
        lastTalentsVisibleAt = now;
        void syncTalentPresets(reopened);
      }

      // 5. Push localized Settings checkbox labels into WASM bridge whenever language changes.
      const strings = i18nByLang.get(activeLang) || settingsI18n[0];
      if (activeLang !== lastWrittenStringsKey) {
        lastWrittenStringsKey = activeLang;
        writeBridgeCString(bytes, ptr + 256, strings.autoSwitch);
        writeBridgeCString(bytes, ptr + 512, strings.hideDrops);
        lastBridgeStringsGen = (lastBridgeStringsGen + 1) >>> 0;
        words[(ptr + 24) >>> 2] = lastBridgeStringsGen;
      }
    };

    const readBridgeSettingsRows = () => {
      const ptr = getBridgePtr();
      const bytes = runtime?.HEAPU8;
      const floats = runtime?.HEAPF32;
      if (!ptr || !bytes || !floats || ((ptr + 112) >>> 2) > floats.length) return [];
      const visible = bytes[ptr + 23] !== 0 ||
        (lastSettingsVisibleAt > 0 && performance.now() - lastSettingsVisibleAt < 250);
      if (!visible) return [];
      const keys = ['autoSwitchTalents', 'hideLowRarityDrops'];
      const out = [];
      for (let i = 0; i < 2; ++i) {
        const base = (ptr + 64 + i * 20) >>> 2;
        if (floats[base + 4] > 0.5) {
          out.push({
            key: keys[i],
            left: floats[base],
            top: floats[base + 1],
            right: floats[base + 2],
            bottom: floats[base + 3],
          });
        }
      }
      return out;
    };

    const readBridgeTalentButtons = () => {
      const ptr = getBridgePtr();
      const bytes = runtime?.HEAPU8;
      const floats = runtime?.HEAPF32;
      if (!ptr || !bytes || !floats || ((ptr + 220) >>> 2) > floats.length) return [];
      const visible = bytes[ptr + 22] !== 0 ||
        (lastTalentsVisibleAt > 0 && performance.now() - lastTalentsVisibleAt < 250);
      if (!visible) return [];
      const out = [];
      for (let slot = 0; slot < 5; ++slot) {
        const base = (ptr + 112 + slot * 20) >>> 2;
        if (floats[base + 4] > 0.5) {
          out.push({
            slot,
            left: floats[base],
            top: floats[base + 1],
            right: floats[base + 2],
            bottom: floats[base + 3],
          });
        }
      }
      return out;
    };

    const origPre = runtime.preMainLoop;
    runtime.preMainLoop = function (...args) {
      const worldActive = runtime.HEAPU8 && runtime.HEAPU8.length > 5440332 ? runtime.HEAPU8[5440332] : 0;
      const worldEntered = worldActive && !lastWorldActiveForLang;
      lastWorldActiveForLang = worldActive;
      syncAuthoritativeLanguage(Boolean(worldEntered));
      syncWasmUiBridge();
      return origPre?.apply(this, args);
    };

    if (typeof window.addEventListener === 'function') {
      let keyOHeld = false;
      let keyOUsedCombo = false;
      let keyLHeld = false;
      let keyKHeld = false;
      const isTextInputFocused = (event) => {
        const el = event?.target || document?.activeElement;
        if (!el) return false;
        const tag = String(el.tagName || '').toUpperCase();
        return tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT' || Boolean(el.isContentEditable);
      };
      // Native florr.io loadout digit mapping: 1..9 -> 0..8, 0 -> 9.
      // Combined with L -> slots 0..9; combined with K -> slots 10..19.
      const digitOffset = (event) => {
        const code = String(event?.code || '');
        if (code.startsWith('Digit') && code.length === 6) {
          const n = Number(code[5]);
          if (n >= 1 && n <= 9) return n - 1;
          if (n === 0) return 9;
        }
        if (code.startsWith('Numpad') && code.length === 7) {
          const n = Number(code[6]);
          if (n >= 1 && n <= 9) return n - 1;
          if (n === 0) return 9;
        }
        return -1;
      };
      const ensurePrefsLoaded = async () => {
        const token = readToken();
        if (!token) return false;
        if (prefsSyncedToken !== token) {
          await syncPreferences(true);
        }
        return prefsState.autoSwitchTalents;
      };
      const resetHeldLoadoutKeys = () => {
        keyOHeld = false;
        keyOUsedCombo = false;
        keyLHeld = false;
        keyKHeld = false;
      };
      window.addEventListener('keydown', (event) => {
        if (event.ctrlKey || event.metaKey || event.altKey || isTextInputFocused(event)) return;
        const code = String(event.code || '');
        if (code === 'KeyO') {
          if (!event.repeat) {
            keyOHeld = true;
            keyOUsedCombo = false;
          }
          return;
        }
        if (code === 'KeyL') {
          keyLHeld = true;
          return;
        }
        if (code === 'KeyK') {
          keyKHeld = true;
          return;
        }
        const offset = digitOffset(event);
        if (offset >= 0 && !event.repeat) {
          if (keyOHeld) {
            keyOUsedCombo = true;
            const slot = keyKHeld ? 10 + offset : offset;
            void ensurePrefsLoaded().then((enabled) => {
              if (enabled) void mutateTalentPreset('save', slot);
            });
          } else if (keyLHeld || keyKHeld) {
            const slot = keyKHeld ? 10 + offset : offset;
            if (event.shiftKey) {
              // Native L+Shift+Number / K+Shift+Number explicitly saves the loadout.
              void ensurePrefsLoaded().then((enabled) => {
                if (enabled) void mutateTalentPreset('save', slot);
              });
            } else {
              void ensurePrefsLoaded().then((enabled) => {
                if (!enabled) return;
                presetsState.activeSlot = presetsState.slots[slot]?.saved ? slot : -1;
                window.setTimeout(() => { void syncTalentPresets(true); }, 180);
              });
            }
          }
        }
      }, { capture: true });
      window.addEventListener('keyup', (event) => {
        const code = String(event.code || '');
        if (code === 'KeyO') {
          const triggerCurrent = keyOHeld && !keyOUsedCombo;
          keyOHeld = false;
          keyOUsedCombo = false;
          if (triggerCurrent && !isTextInputFocused(event)) {
            void ensurePrefsLoaded().then((enabled) => {
              if (enabled) void mutateTalentPreset('save-current', 0);
            });
          }
        } else if (code === 'KeyL') {
          keyLHeld = false;
        } else if (code === 'KeyK') {
          keyKHeld = false;
        }
      }, { capture: true });
      window.addEventListener('blur', resetHeldLoadoutKeys);
      if (typeof document?.addEventListener === 'function') {
        document.addEventListener('visibilitychange', () => {
          if (document.hidden) resetHeldLoadoutKeys();
        });
      }
    }

    Object.defineProperty(window, '__worldExtendedUi', {
      value: Object.freeze({
        getPreferences: () => ({ ...prefsState }),
        setPreferences: (patch) => updatePreferences(patch),
        refreshPreferences: () => syncPreferences(true),
        getTalentPresets: () => ({ activeSlot: presetsState.activeSlot, slots: presetsState.slots.map((s) => ({ ...s })) }),
        mutateTalentPreset: (action, slot) => mutateTalentPreset(action, Number(slot)),
        refreshTalentPresets: () => syncTalentPresets(true),
        getSettingsRows: () => readBridgeSettingsRows(),
        getTalentButtons: () => readBridgeTalentButtons(),
        getBridgePtr: () => getBridgePtr(),
      }),
      configurable: false,
    });
  }
  installExtendedSettingsAndTalentPresets();
  const corruptionDescriptions = Object.freeze({
    'i18n/zh_CN/petals.txt': '仅唯一（Unique）稀有度可腐化周围花朵并允许之间互相 PvP；其他稀有度不可开启 PvP。',
    'i18n/zh_TW/petals.txt': '僅唯一（Unique）稀有度可腐化周圍花朵並允許之間互相 PvP；其他稀有度不可開啟 PvP。',
    'i18n/en_US/petals.txt': 'Only Unique rarity corrupts nearby flowers and enables mutual PvP; other rarities do not enable PvP.',
    'i18n/ja_JP/petals.txt': 'ユニーク（Unique）レア度のみ周囲の花を汚染し相互PvPを有効にします。他のレア度ではPvPは有効になりません。',
    'i18n/pt_BR/petals.txt': 'Apenas a raridade Unique corrompe flores próximas e habilita PvP mútuo; outras raridades não habilitam PvP.',
    'i18n/ru_RU/petals.txt': 'Только уникальная (Unique) редкость оскверняет ближайшие цветы и включает взаимный PvP; остальные редкости PvP не включают.',
    'i18n/vi_VN/petals.txt': 'Chỉ độ hiếm Unique mới làm tha hóa các bông hoa xung quanh và bật PvP lẫn nhau; các độ hiếm khác không bật PvP.',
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
  window.__worldInstallCatalog?.(runtime);
  const existingPreRun = runtime.preRun;
  runtime.preRun = [
    ...(typeof existingPreRun === 'function'
      ? [existingPreRun]
      : Array.isArray(existingPreRun)
        ? existingPreRun
        : []),
    patchCorruptionDescriptions,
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
  // Build 52618cae. Synchronize server-configured shop rarity base prices
  // (f64[10] at 444272, indices 4..7), per-petal price multipliers
  // (f32 at 5716272 + type * 40, initialized once when u8[5721016] becomes 1),
  // and crafting success probabilities (f64[8] at 444544, read by f7033)
  // directly into native WASM memory so the original Shop & Craft UIs display
  // custom prices, craft probabilities, and 100% Super Blood Sacrifice natively.
  const syncShopPricing = (() => {
    const RARITY_BASE_ADDR = 444272;
    const CRAFT_CHANCES_ADDR = 444544;
    const CRAFT_STATE_PTR_ADDR = 5634180;
    const CRAFT_SELECTED_FALLBACK_ADDR = 5634568;
    const SACRIFICE_PETAL_TYPE = 108;
    const SUPER_RARITY_INDEX = 7;
    const PETAL_PRICE_BASE_ADDR = 5716272;
    const PETAL_PRICE_STRIDE = 40;
    const PETAL_PRICE_INIT_FLAG = 5721016;
    const PETAL_MAX_TYPE = 118;
    const WORLD_ACTIVE_ADDR = 5440332;
    const WORLD_SINGLETON_PTR_ADDR = 5440336 + 1396;
    const SINGLETON_OFFERS_OFFSET = 20;
    const SINGLETON_OFFERS_LEN = 30;
    const REFRESH_INTERVAL_MS = 20000;
    const FAILURE_BASE_RETRY_MS = 2000;
    const FAILURE_MAX_RETRY_MS = 15000;
    const FOCUS_MIN_GAP_MS = 5000;
    const DEFAULT_CRAFT_CHANCES = [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001];

    let originalBasePrices = null;
    let originalPetalMultipliers = null;
    let originalCraftChances = null;
    let latestData = null;
    let appliedVersion = '';
    let appliedBuffer = null;
    let shopTablePtr = 0;
    let inFlight = false;
    let disabled = false;
    let lastSuccessAt = 0;
    let lastAttemptAt = 0;
    let consecutiveFailures = 0;
    let lastOffersHash = 0;
    let hasOffersHash = false;
    let prevWorldActive = 0;
    let prevPriceInitFlag = 0;

    const DEFAULT_SHOP_BASE_PRICES = [1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000];
    const SHOP_RARITY_COUNT = 10;

    const snapshotOriginals = (floats, doubles) => {
      if (!originalBasePrices) {
        originalBasePrices = [];
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          const v = doubles[(RARITY_BASE_ADDR + r * 8) >>> 3];
          originalBasePrices.push(Number.isFinite(v) && v > 0 ? v : DEFAULT_SHOP_BASE_PRICES[r]);
        }
      }
      if (!originalPetalMultipliers) {
        originalPetalMultipliers = new Float32Array(PETAL_MAX_TYPE + 1);
        for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
          originalPetalMultipliers[type] =
            floats[(PETAL_PRICE_BASE_ADDR + type * PETAL_PRICE_STRIDE) >>> 2];
        }
      }
      if (!originalCraftChances) {
        originalCraftChances = [];
        for (let i = 0; i < 8; ++i) {
          const val = doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3];
          originalCraftChances.push(Number.isFinite(val) && val > 0 ? val : DEFAULT_CRAFT_CHANCES[i]);
        }
      }
    };

    const syncCraftChanceTable = () => {
      const { HEAPU8: bytes, HEAPU32: words, HEAPF64: doubles } = runtime;
      if (!bytes || !words || !doubles || bytes.length <= CRAFT_SELECTED_FALLBACK_ADDR + 2) return;
      if (!originalCraftChances) {
        originalCraftChances = [];
        for (let i = 0; i < 8; ++i) {
          const val = doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3];
          originalCraftChances.push(Number.isFinite(val) && val > 0 ? val : DEFAULT_CRAFT_CHANCES[i]);
        }
      }
      const chances =
        Array.isArray(latestData?.craftChances) && latestData.craftChances.length === 8
          ? latestData.craftChances
          : originalCraftChances;
      for (let i = 0; i < 7; ++i) {
        const val = Number(chances[i]);
        if (Number.isFinite(val) && val >= 0 && val <= 1) {
          doubles[(CRAFT_CHANCES_ADDR + i * 8) >>> 3] = val;
        }
      }
      const craftPtr = words[CRAFT_STATE_PTR_ADDR >>> 2];
      const selAddr =
        craftPtr > 0 && craftPtr + 26 <= bytes.length
          ? craftPtr + 24
          : CRAFT_SELECTED_FALLBACK_ADDR;
      const selType = bytes[selAddr];
      const selRarity = bytes[selAddr + 1];
      const baseSuperChance = Number(chances[SUPER_RARITY_INDEX]);
      const normalSuper =
        Number.isFinite(baseSuperChance) && baseSuperChance >= 0 && baseSuperChance <= 1
          ? baseSuperChance
          : DEFAULT_CRAFT_CHANCES[SUPER_RARITY_INDEX];
      doubles[(CRAFT_CHANCES_ADDR + SUPER_RARITY_INDEX * 8) >>> 3] =
        selType === SACRIFICE_PETAL_TYPE && selRarity === SUPER_RARITY_INDEX ? 1.0 : normalSuper;
    };

    const applyIfReady = () => {
      let { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime;
      if (!bytes || !floats || !doubles || !latestData) return;
      if (bytes.length <= PETAL_PRICE_INIT_FLAG || bytes[PETAL_PRICE_INIT_FLAG] === 0) return;
      const tableGlobal = runtime.asm && runtime.asm.__world_shop_table_ptr;
      const hasTableGlobal =
        typeof tableGlobal === 'object' && tableGlobal !== null && 'value' in tableGlobal;
      let needsReapply = appliedVersion !== latestData.version || appliedBuffer !== bytes.buffer;
      if (!needsReapply && hasTableGlobal && Number(tableGlobal.value) === 0 && typeof runtime.asm?.Qf === 'function') {
        needsReapply = true;
      }
      if (!needsReapply && latestData.petalMultipliers &&
          Object.prototype.hasOwnProperty.call(latestData.petalMultipliers, String(SACRIFICE_PETAL_TYPE))) {
        const expectedSac = Math.fround(Number(latestData.petalMultipliers[String(SACRIFICE_PETAL_TYPE)]));
        const actualSac = floats[(PETAL_PRICE_BASE_ADDR + SACRIFICE_PETAL_TYPE * PETAL_PRICE_STRIDE) >>> 2];
        if (Number.isFinite(expectedSac) && expectedSac >= 0 && actualSac !== expectedSac) {
          needsReapply = true;
        }
      }
      if (!needsReapply) return;
      if (hasTableGlobal && typeof runtime.asm?.Qf === 'function') {
        if (!shopTablePtr) {
          shopTablePtr = runtime.asm.Qf((PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT * 4) >>> 0;
          // Re-read heap views in case malloc triggered memory.grow.
          ({ HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime);
        }
        if (shopTablePtr) {
          tableGlobal.value = shopTablePtr;
        }
      }
      snapshotOriginals(floats, doubles);
      const bases10 =
        Array.isArray(latestData.allRarityBasePrices) && latestData.allRarityBasePrices.length === SHOP_RARITY_COUNT
          ? latestData.allRarityBasePrices
          : Array.isArray(latestData.rarityBasePrices) && latestData.rarityBasePrices.length === SHOP_RARITY_COUNT
            ? latestData.rarityBasePrices
            : null;
      if (bases10) {
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          const val = Number(bases10[r]);
          if (Number.isFinite(val) && val >= 0) {
            doubles[(RARITY_BASE_ADDR + r * 8) >>> 3] = val;
          }
        }
      } else {
        for (let r = 0; r < SHOP_RARITY_COUNT; ++r) {
          doubles[(RARITY_BASE_ADDR + r * 8) >>> 3] = originalBasePrices[r];
        }
        if (Array.isArray(latestData.rarityBasePrices) && latestData.rarityBasePrices.length === 4) {
          for (let i = 0; i < 4; ++i) {
            const val = Number(latestData.rarityBasePrices[i]);
            if (Number.isFinite(val) && val >= 0) {
              doubles[(RARITY_BASE_ADDR + (4 + i) * 8) >>> 3] = val;
            }
          }
        }
      }
      const mults =
        latestData.petalMultipliers && typeof latestData.petalMultipliers === 'object'
          ? latestData.petalMultipliers
          : null;
      for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
        const key = String(type);
        let value = originalPetalMultipliers[type];
        if (mults && Object.prototype.hasOwnProperty.call(mults, key)) {
          const parsed = Number(mults[key]);
          if (Number.isFinite(parsed) && parsed >= 0) value = Math.fround(parsed);
        }
        floats[(PETAL_PRICE_BASE_ADDR + type * PETAL_PRICE_STRIDE) >>> 2] = value;
      }
      if (shopTablePtr && words && shopTablePtr + (PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT * 4 <= bytes.length) {
        const baseIdx = shopTablePtr >>> 2;
        words.fill(0, baseIdx, baseIdx + (PETAL_MAX_TYPE + 1) * SHOP_RARITY_COUNT);
        const rarityMap =
          latestData.petalRarityPrices && typeof latestData.petalRarityPrices === 'object'
            ? latestData.petalRarityPrices
            : null;
        if (rarityMap) {
          for (let type = 1; type <= PETAL_MAX_TYPE; ++type) {
            const arr = rarityMap[String(type)];
            if (!Array.isArray(arr)) continue;
            const offset = arr.length === 4 ? 4 : 0;
            const count = arr.length === 4 ? 4 : Math.min(SHOP_RARITY_COUNT, arr.length);
            for (let slot = 0; slot < count; ++slot) {
              const raw = arr[slot];
              if (raw === null || raw === undefined) continue;
              const parsed = Number(raw);
              if (!Number.isFinite(parsed) || parsed < 0) continue;
              const entryIdx = baseIdx + type * SHOP_RARITY_COUNT + offset + slot;
              if (parsed === 0) {
                words[entryIdx] = 0xFFFFFFFF;
              } else {
                words[entryIdx] = Math.min(0xFFFFFFFE, Math.floor(parsed)) >>> 0;
              }
            }
          }
        }
      }
      appliedVersion = latestData.version;
      appliedBuffer = bytes.buffer;
    };

    const fetchPricing = (force = false, minGap = 0) => {
      const fetchFn =
        typeof window !== 'undefined' && typeof window.fetch === 'function'
          ? window.fetch.bind(window)
          : typeof fetch === 'function'
            ? fetch
            : null;
      if (disabled || inFlight || !fetchFn) return;
      const now = typeof performance !== 'undefined' && typeof performance.now === 'function'
        ? performance.now()
        : Date.now();
      if (minGap > 0 && lastAttemptAt > 0 && now - lastAttemptAt < minGap) return;
      if (!force) {
        if (!latestData) {
          const retryGap = Math.min(
            FAILURE_MAX_RETRY_MS,
            FAILURE_BASE_RETRY_MS * Math.pow(2, Math.min(4, consecutiveFailures)),
          );
          if (lastAttemptAt > 0 && now - lastAttemptAt < retryGap) return;
        } else if (lastSuccessAt > 0 && now - lastSuccessAt < REFRESH_INTERVAL_MS) {
          return;
        }
      }
      if (!force && latestData && typeof document !== 'undefined' && document.visibilityState === 'hidden') return;
      inFlight = true;
      lastAttemptAt = now;
      fetchFn('/world/shop/pricing', { cache: 'no-store' })
        .then(async (response) => {
          if (response.status === 404) {
            try {
              const body = await response.json();
              if (body && body.error === 'unknown-route') {
                disabled = true;
                return null;
              }
            } catch {}
            return null;
          }
          if (!response.ok) return null;
          return response.json();
        })
        .then((payload) => {
          if (!payload || typeof payload !== 'object') {
            consecutiveFailures += 1;
            return;
          }
          consecutiveFailures = 0;
          lastSuccessAt = typeof performance !== 'undefined' && typeof performance.now === 'function'
            ? performance.now()
            : Date.now();
          const version = String(payload.version ?? '') + '|' +
            JSON.stringify(payload.rarityBasePrices ?? []) + '|' +
            JSON.stringify(payload.craftChances ?? []) + '|' +
            JSON.stringify(payload.petalMultipliers ?? {}) + '|' +
            JSON.stringify(payload.petalRarityPrices ?? {});
          latestData = {
            version,
            rarityBasePrices: payload.rarityBasePrices,
            craftChances: payload.craftChances,
            petalMultipliers: payload.petalMultipliers,
            petalRarityPrices: payload.petalRarityPrices,
          };
          applyIfReady();
          syncCraftChanceTable();
        })
        .catch(() => {
          consecutiveFailures += 1;
        })
        .finally(() => {
          inFlight = false;
        });
    };

    const pollOffersChanged = () => {
      const { HEAPU8: bytes, HEAPU32: words } = runtime;
      if (!bytes || !words || bytes.length <= WORLD_SINGLETON_PTR_ADDR + 4) return false;
      if (!bytes[WORLD_ACTIVE_ADDR]) return false;
      const singleton = words[WORLD_SINGLETON_PTR_ADDR >>> 2];
      if (!singleton || singleton + SINGLETON_OFFERS_OFFSET + SINGLETON_OFFERS_LEN > bytes.length) {
        return false;
      }
      let hash = 2166136261;
      const start = singleton + SINGLETON_OFFERS_OFFSET;
      for (let i = 0; i < SINGLETON_OFFERS_LEN; ++i) {
        hash = Math.imul(hash ^ bytes[start + i], 16777619);
      }
      if (!hasOffersHash) {
        hasOffersHash = true;
        lastOffersHash = hash;
        return false;
      }
      if (hash !== lastOffersHash) {
        lastOffersHash = hash;
        return true;
      }
      return false;
    };

    if (typeof document !== 'undefined' && typeof document.addEventListener === 'function') {
      document.addEventListener('visibilitychange', () => {
        if (document.visibilityState === 'visible') fetchPricing(true, FOCUS_MIN_GAP_MS);
      });
    }
    if (typeof window !== 'undefined' && typeof window.addEventListener === 'function') {
      window.addEventListener('focus', () => fetchPricing(true, FOCUS_MIN_GAP_MS));
    }
    fetchPricing(true);

    return function tick() {
      syncCraftChanceTable();
      if (disabled) return;
      const bytes = runtime.HEAPU8;
      const active = bytes && bytes.length > WORLD_ACTIVE_ADDR ? bytes[WORLD_ACTIVE_ADDR] : 0;
      const initFlag = bytes && bytes.length > PETAL_PRICE_INIT_FLAG ? bytes[PETAL_PRICE_INIT_FLAG] : 0;
      const enteredWorld = active && !prevWorldActive;
      const justInitialized = initFlag && !prevPriceInitFlag;
      prevWorldActive = active;
      prevPriceInitFlag = initFlag;
      applyIfReady();
      if (pollOffersChanged() || enteredWorld || (justInitialized && !latestData)) {
        fetchPricing(true, enteredWorld ? 1000 : 0);
      } else {
        fetchPricing(false);
      }
    };
  })();

  // Build 52618cae. Native chat autocomplete (f1962) and command dispatch (f1961)
  // iterate over the 45-entry Table-2 descriptor array at 5311984 (stride 80):
  //   +0  u32 name_ptr, +4 u32 name_len, +8 u8 admin_only,
  //   +12 f32 cached_width, +16 u8 width_valid,
  //   +32 libc++ std::string display_text (12 bytes),
  //   +60 libc++ std::string initials (12 bytes, SSO),
  //   +72 u32 command_id (40..84).
  // Repurpose 10 disabled/sandbox dev slots into public (admin_only=0) guild
  // slash commands so typing /guild-merge, /guild-unmerge, /officer, etc. shows
  // native yellow autocomplete hints and Tab completion in all client locales.
  const syncGuildSlashCommands = (() => {
    const TABLE_BASE = 5311984;
    const ENTRY_STRIDE = 80;
    const LANG_STR_ADDR = 5989556;
    const LANG_READY_ADDR = 5989568;
    const ENTRIES = [
      {
        slot: 0, // was print-players
        name: 'guild-merge',
        initials: 'gm',
        en: '/guild-merge <leader> - Invite guild as sub-guild',
        zh: '/guild-merge <对方会长> - 邀请对方公会成为附属公会',
      },
      {
        slot: 1, // was disable-save
        name: 'guild-merge-accept',
        initials: 'gma',
        en: '/guild-merge-accept - Accept guild merge',
        zh: '/guild-merge-accept - 同意公会合并申请',
      },
      {
        slot: 4, // was wipe
        name: 'guild-merge-decline',
        initials: 'gmd',
        en: '/guild-merge-decline - Decline guild merge',
        zh: '/guild-merge-decline - 拒绝公会合并申请',
      },
      {
        slot: 6, // was force-team
        name: 'guild-merge-cancel',
        initials: 'gmc',
        en: '/guild-merge-cancel - Cancel guild merge',
        zh: '/guild-merge-cancel - 取消公会合并申请',
      },
      {
        slot: 13, // was lock-loadout
        name: 'guild-unmerge',
        initials: 'gu',
        en: '/guild-unmerge [name] - Detach affiliated guild',
        zh: '/guild-unmerge [公会名] - 解除公会隶属关系',
      },
      {
        slot: 15, // was isolate
        name: 'guild-leave',
        initials: 'gl',
        en: '/guild-leave - Leave your guild',
        zh: '/guild-leave - 退出当前公会',
      },
      {
        slot: 16, // was unisolate
        name: 'guild-page',
        initials: 'gp',
        en: '/guild-page <page> - Switch guild roster page',
        zh: '/guild-page <页码> - 切换公会列表页码',
      },
      {
        slot: 18, // was dev-boss
        name: 'officer',
        initials: 'o',
        en: '/officer <add|remove> <name> - Manage officers',
        zh: '/officer <add|remove> <昵称> - 设置或取消官员',
      },
      {
        slot: 19, // was afk-check
        name: 'officers',
        initials: 'of',
        en: '/officers - Show officers & affiliates',
        zh: '/officers - 查看公会官员与附属公会',
      },
      {
        slot: 20, // was bot-finder
        name: 'gkick',
        initials: 'gk',
        en: '/gkick <name> - Kick a guild member',
        zh: '/gkick <昵称> - 踢出本公会成员',
      },
      {
        slot: 21, // was wipe-achievements
        name: 'guild-squad',
        initials: 'gs',
        en: '/guild-squad [all|subs|for <g>] <open|only|allow|block|unblock|status> - Guild squad rules',
        zh: '/guild-squad [all|subs|for <公会>] <open|only|allow|block|unblock|status> - 公会组队黑白名单/批量设置',
      },
    ];
    let appliedBuffer = null;
    let appliedLocale = '';
    const allocCache = new Map();
    const readLocale = (bytes, words) => {
      let raw = '';
      if (bytes.length > LANG_READY_ADDR && bytes[LANG_READY_ADDR] !== 0) {
        const flag = bytes[LANG_STR_ADDR + 11];
        const start = (flag & 0x80) ? words[LANG_STR_ADDR >>> 2] : LANG_STR_ADDR;
        const len = (flag & 0x80) ? words[(LANG_STR_ADDR + 4) >>> 2] : flag;
        if (len >= 2 && len <= 32 && start && start + len <= bytes.length) {
          for (let i = 0; i < len; ++i) raw += String.fromCharCode(bytes[start + i]);
        }
      }
      if (!raw) raw = String(document?.documentElement?.lang || navigator?.language || '');
      return raw.toLowerCase().startsWith('zh') ? 'zh' : 'en';
    };
    const allocString = (allocate, key, text) => {
      const cached = allocCache.get(key);
      if (cached) return cached;
      const encoded = encodeUtf8(text);
      const cap = Math.max(16, (encoded.length + 16) & ~15);
      const ptr = allocate(cap);
      if (!ptr) return null;
      const bytes = runtime.HEAPU8;
      bytes.set(encoded, ptr);
      bytes[ptr + encoded.length] = 0;
      const rec = { ptr, len: encoded.length, cap };
      allocCache.set(key, rec);
      return rec;
    };
    return function tick() {
      const bytes = runtime.HEAPU8;
      const words = runtime.HEAPU32;
      const allocate = runtime.asm?.Qf;
      if (!bytes || !words || typeof allocate !== 'function') return;
      if (bytes.length <= TABLE_BASE + 45 * ENTRY_STRIDE) return;
      if (words[(TABLE_BASE + 72) >>> 2] !== 40 || words[TABLE_BASE >>> 2] === 0) return;
      const locale = readLocale(bytes, words);
      if (appliedBuffer === bytes.buffer && appliedLocale === locale) return;
      if (appliedBuffer !== bytes.buffer) {
        const curNamePtr = words[TABLE_BASE >>> 2];
        const firstCached = allocCache.get('name:0');
        if (!firstCached || curNamePtr !== firstCached.ptr) {
          allocCache.clear();
        }
      }
      for (const item of ENTRIES) {
        const nameRec = allocString(allocate, `name:${item.slot}`, item.name);
        const textRec = allocString(allocate, `text:${item.slot}:${locale}`, item[locale]);
        if (!nameRec || !textRec) return;
        const curBytes = runtime.HEAPU8;
        const curWords = runtime.HEAPU32;
        const entry = TABLE_BASE + item.slot * ENTRY_STRIDE;
        curWords[entry >>> 2] = nameRec.ptr;
        curWords[(entry + 4) >>> 2] = nameRec.len;
        curBytes[entry + 8] = 0;
        curBytes[entry + 16] = 0;
        curWords[(entry + 32) >>> 2] = textRec.ptr;
        curWords[(entry + 36) >>> 2] = textRec.len;
        curWords[(entry + 40) >>> 2] = (textRec.cap | 0x80000000) >>> 0;
        const initBytes = encodeUtf8(item.initials);
        const initLen = Math.min(11, initBytes.length);
        for (let i = 0; i < 11; ++i) {
          curBytes[entry + 60 + i] = i < initLen ? initBytes[i] : 0;
        }
        curBytes[entry + 71] = initLen;
      }
      appliedBuffer = runtime.HEAPU8.buffer;
      appliedLocale = locale;
    };
  })();

  // Build 52618cae. Native f2242 only stores one flower handle per guild/squad member,
  // so a split teammate's minimap dot is cut in half (skin 9 left semicircle) with no
  // sibling half(ves). Instead of wrapping CanvasRenderingContext2D.prototype.arc/fill
  // (which kills FPS under Super Antennae), periodically scan split players (~6.7Hz)
  // and write missing sibling entity handles into the WASM scratch buffer read natively
  // by our patched f2242 -> f870 path.
  function installSplitTeammateMinimapSync() {
    const WORLD_ACTIVE_ADDR = 5440332;
    const ECS_BASE = 5440344;
    const PLAYER_COUNT_ADDR = ECS_BASE + 84;
    const PLAYER_DATA_ADDR = ECS_BASE + 92;
    const VIEW_COUNT_ADDR = ECS_BASE + 576;
    const VIEW_DATA_ADDR = ECS_BASE + 584;
    const NAME_COUNT_ADDR = ECS_BASE + 636;
    const NAME_DATA_ADDR = ECS_BASE + 644;
    const GUILD_COUNT_ADDR = ECS_BASE + 1028;
    const GUILD_DATA_ADDR = ECS_BASE + 1036;
    const SQUAD_COUNT_ADDR = ECS_BASE + 1096;
    const SQUAD_DATA_ADDR = ECS_BASE + 1104;
    const ENTITY_CHUNKS_ADDR = ECS_BASE + 1504;
    const MAX_DOTS = 30;
    const SYNC_INTERVAL_MS = 150;
    const decoder = typeof TextDecoder === 'function' ? new TextDecoder() : null;

    let lastSyncAt = -Infinity;
    let lastWorldActive = 0;

    const readNativeString = (bytes, words, ptr) => {
      if (!ptr || ptr + 12 > bytes.length) return '';
      const flag = bytes[ptr + 11];
      let start;
      let len;
      if (flag & 0x80) {
        start = words[ptr >>> 2];
        len = words[(ptr + 4) >>> 2];
      } else {
        start = ptr;
        len = flag;
      }
      if (!len || start + len > bytes.length || len > 128) return '';
      if (decoder) return decoder.decode(bytes.subarray(start, start + len));
      let s = '';
      for (let i = 0; i < len; ++i) s += String.fromCharCode(bytes[start + i]);
      return s;
    };

    const readEntityPos = (bytes, words, floats, doubles, entity) => {
      if (!entity || entity + 88 > bytes.length) return null;
      const transform = words[(entity + 84) >>> 2];
      if (!transform || transform + 376 > bytes.length) return null;
      if (bytes[transform + 352]) {
        const x = doubles[(transform + 360) >>> 3];
        const y = doubles[(transform + 368) >>> 3];
        if (Number.isFinite(x) && Number.isFinite(y)) return { x, y };
      }
      const x = floats[(transform + 12) >>> 2];
      const y = floats[(transform + 16) >>> 2];
      if (Number.isFinite(x) && Number.isFinite(y)) return { x, y };
      return null;
    };

    const resolveHandle = (bytes, words, handle) => {
      if (!handle || handle < 32768) return 0;
      const chunkPtrAddr = ENTITY_CHUNKS_ADDR + ((handle >>> 7) & 252);
      if (chunkPtrAddr + 4 > bytes.length) return 0;
      const chunk = words[chunkPtrAddr >>> 2];
      if (!chunk) return 0;
      const entity = chunk + (handle & 511) * 408;
      if (entity + 32 > bytes.length) return 0;
      if (((words[(entity + 28) >>> 2] ^ handle) >>> 0) > 32767) return 0;
      return entity;
    };

    const collectSelfEntities = (bytes, words) => {
      const selfEntities = new Set();
      if (words[VIEW_COUNT_ADDR >>> 2]) {
        const viewList = words[VIEW_DATA_ADDR >>> 2];
        const view = viewList && viewList + 4 <= bytes.length ? words[viewList >>> 2] : 0;
        if (view && view + 92 <= bytes.length) {
          const follow = words[(view + 12) >>> 2];
          if (follow) selfEntities.add(follow);
          const splitCount = words[(view + 80) >>> 2];
          const splitData = words[(view + 88) >>> 2];
          if (splitCount > 0 && splitCount <= 8 && splitData && splitData + splitCount * 12 <= bytes.length) {
            for (let i = 0; i < splitCount; ++i) {
              const e = words[(splitData + i * 12) >>> 2];
              if (e) selfEntities.add(e);
            }
          }
        }
      }
      return selfEntities;
    };

    const writeBuffer = (bytes, words, entries) => {
      const buf = window.__worldSplitMinimapBuf | 0;
      if (!buf || buf + 256 > bytes.length) return 0;
      const count = Math.min(MAX_DOTS, entries.length);
      words[buf >>> 2] = count;
      for (let i = 0; i < count; ++i) {
        const base = buf + 4 + i * 8;
        words[base >>> 2] = entries[i].handle >>> 0;
        bytes[base + 4] = entries[i].isSquad ? 1 : 0;
      }
      return count;
    };

    const syncDots = (worldActive, now = performance.now(), force = false) => {
      const { HEAPU8: bytes, HEAPU32: words, HEAPF32: floats, HEAPF64: doubles } = runtime;
      if (!bytes || !words || !floats || !doubles || bytes.length <= ENTITY_CHUNKS_ADDR + 256) {
        return 0;
      }
      const active = worldActive && bytes[WORLD_ACTIVE_ADDR] ? 1 : 0;
      if (!active) {
        if (lastWorldActive || force) {
          lastWorldActive = 0;
          lastSyncAt = now;
          writeBuffer(bytes, words, []);
        }
        return 0;
      }
      if (!force && lastWorldActive && now - lastSyncAt < SYNC_INTERVAL_MS) {
        return -1;
      }
      lastWorldActive = 1;
      lastSyncAt = now;

      const buf = window.__worldSplitMinimapBuf | 0;
      if (!buf || buf + 256 > bytes.length) return 0;

      const hasSquad = words[SQUAD_COUNT_ADDR >>> 2] !== 0;
      const hasGuild = words[GUILD_COUNT_ADDR >>> 2] !== 0;
      if (!hasSquad && !hasGuild) return writeBuffer(bytes, words, []);

      const candidates = [];
      const squadNative = new Set();
      const guildNative = new Set();

      if (hasSquad) {
        const listPtr = words[SQUAD_DATA_ADDR >>> 2];
        const squad = listPtr && listPtr + 4 <= bytes.length ? words[listPtr >>> 2] : 0;
        if (squad && squad + 208 <= bytes.length) {
          for (let i = 0; i < 4; ++i) {
            if ((bytes[squad + 204 + i] & 1) === 0) continue;
            const handle = words[(squad + 12 + i * 4) >>> 2];
            const entity = resolveHandle(bytes, words, handle);
            if (!entity) continue;
            squadNative.add(entity);
            const playerComp = words[(entity + 68) >>> 2];
            if (!playerComp || playerComp + 20 > bytes.length) continue;
            const skin = bytes[playerComp + 16];
            if (skin >= 9 && skin <= 13) {
              candidates.push({ entity, skin, isSquad: true, fallbackName: '', nativeEntities: squadNative });
            }
          }
        }
      }

      if (hasGuild) {
        const listPtr = words[GUILD_DATA_ADDR >>> 2];
        const guild = listPtr && listPtr + 4 <= bytes.length ? words[listPtr >>> 2] : 0;
        if (guild && guild + 4800 <= bytes.length) {
          const maxSlot = guild + 13680 <= bytes.length ? 200 : 100;
          for (let i = 0; i < maxSlot; ++i) {
            const bank = i >= 100 ? guild + 6840 : guild;
            const slot = i >= 100 ? i - 100 : i;
            if ((bytes[bank + 2444 + slot] & 1) === 0) continue;
            const entity = words[(bank + 3568 + slot * 12) >>> 2];
            if (!entity || entity + 88 > bytes.length) continue;
            guildNative.add(entity);
            const playerComp = words[(entity + 68) >>> 2];
            if (!playerComp || playerComp + 20 > bytes.length) continue;
            const skin = bytes[playerComp + 16];
            if (skin >= 9 && skin <= 13) {
              candidates.push({
                entity,
                skin,
                isSquad: false,
                fallbackName: readNativeString(bytes, words, bank + 32 + slot * 12),
                nativeEntities: guildNative,
              });
            }
          }
        }
      }

      if (candidates.length === 0) return writeBuffer(bytes, words, []);

      const selfEntities = collectSelfEntities(bytes, words);
      const playerCount = words[PLAYER_COUNT_ADDR >>> 2];
      const playerData = words[PLAYER_DATA_ADDR >>> 2];
      const nameCount = words[NAME_COUNT_ADDR >>> 2];
      const nameData = words[NAME_DATA_ADDR >>> 2];
      if (!playerCount || !playerData || !nameCount || !nameData) return writeBuffer(bytes, words, []);

      const splitPlayers = [];
      const wantedEntities = new Set();
      for (let i = 0; i < candidates.length; ++i) {
        if (!selfEntities.has(candidates[i].entity)) wantedEntities.add(candidates[i].entity);
      }
      if (wantedEntities.size === 0) return writeBuffer(bytes, words, []);

      for (let i = 0; i < playerCount; ++i) {
        const playerComp = words[(playerData + i * 4) >>> 2];
        if (!playerComp || playerComp + 20 > bytes.length) continue;
        const ent = words[playerComp >>> 2];
        if (!ent || selfEntities.has(ent)) continue;
        const skin = bytes[playerComp + 16];
        if (skin < 9 || skin > 13) continue;
        wantedEntities.add(ent);
        splitPlayers.push({ ent, skin });
      }
      if (splitPlayers.length <= 1) return writeBuffer(bytes, words, []);

      const entityNames = new Map();
      for (let i = 0; i < nameCount; ++i) {
        const comp = words[(nameData + i * 4) >>> 2];
        if (!comp || comp + 24 > bytes.length) continue;
        const ent = words[comp >>> 2];
        if (!ent || !wantedEntities.has(ent)) continue;
        entityNames.set(ent, readNativeString(bytes, words, comp + 12));
      }

      // Index split players by name (O(N)) so 100-member guild alliances never run O(N^2) scans.
      const splitByName = new Map();
      for (let i = 0; i < splitPlayers.length; ++i) {
        const sp = splitPlayers[i];
        const nm = entityNames.get(sp.ent);
        if (!nm) continue;
        let bucket = splitByName.get(nm);
        if (!bucket) {
          bucket = [];
          splitByName.set(nm, bucket);
        }
        bucket.push(sp);
      }

      const stripSubTag = (raw) => {
        if (!raw || !raw.endsWith(')')) return raw;
        const idx = raw.lastIndexOf(' (');
        return idx > 0 ? raw.slice(0, idx) : raw;
      };

      // Deduplicate by entity handle, preferring squad pink over guild cyan.
      const chosenByHandle = new Map();
      for (let c = 0; c < candidates.length; ++c) {
        const cand = candidates[c];
        if (selfEntities.has(cand.entity)) continue;
        const matchedName = entityNames.get(cand.entity) || stripSubTag(cand.fallbackName);
        if (!matchedName) continue;
        const bucket = splitByName.get(matchedName);
        if (!bucket || bucket.length <= 1) continue;
        const pos = readEntityPos(bytes, words, floats, doubles, cand.entity);
        if (!pos) continue;

        const isTwoPart = cand.skin === 9 || cand.skin === 10;
        const minSkin = isTwoPart ? 9 : 11;
        const maxSkin = isTwoPart ? 10 : 13;
        const drawnSkins = new Set([cand.skin]);
        for (let i = 0; i < bucket.length; ++i) {
          const sp = bucket[i];
          if (sp.ent !== cand.entity && cand.nativeEntities.has(sp.ent)) {
            drawnSkins.add(sp.skin);
          }
        }

        const bestBySkin = new Map();
        for (let i = 0; i < bucket.length; ++i) {
          const sp = bucket[i];
          if (sp.ent === cand.entity || cand.nativeEntities.has(sp.ent)) continue;
          if (sp.skin < minSkin || sp.skin > maxSkin || drawnSkins.has(sp.skin)) continue;
          const spPos = readEntityPos(bytes, words, floats, doubles, sp.ent);
          if (!spPos) continue;
          const handle = words[(sp.ent + 28) >>> 2];
          if (!handle || handle < 32768) continue;
          const distSq = (spPos.x - pos.x) * (spPos.x - pos.x) + (spPos.y - pos.y) * (spPos.y - pos.y);
          const prev = bestBySkin.get(sp.skin);
          if (!prev || distSq < prev.distSq) {
            bestBySkin.set(sp.skin, { handle, distSq });
          }
        }
        for (const item of bestBySkin.values()) {
          const prev = chosenByHandle.get(item.handle);
          if (!prev || (!prev.isSquad && cand.isSquad)) {
            chosenByHandle.set(item.handle, { handle: item.handle, isSquad: cand.isSquad });
          }
        }
      }
      return writeBuffer(bytes, words, [...chosenByHandle.values()]);
    };

    return syncDots;
  }
  const syncSplitMinimapDots = installSplitTeammateMinimapSync();

  const preMainLoop = runtime.preMainLoop;
  runtime.preMainLoop = function (...args) {
    // f665/f3618 read this native Skip flag; f1535 clears it on account reset.
    runtime.HEAPU8[4663825] = 1;
    const now = performance.now();
    const worldActive = runtime.HEAPU8 && runtime.HEAPU8.length > 5440332 ? runtime.HEAPU8[5440332] : 0;
    syncSplitMinimapDots(worldActive, now, false);
    syncSuperCraftChatEntries(now);
    syncSuperCraftAndSquadBridge(now);
    syncGuildUiBridge(worldActive, now);
    syncPassiveMimics();
    syncShopPricing();
    syncGuildSlashCommands();
    return preMainLoop?.apply(this, args);
  };
  const log = [];
  let pendingDiscovery,
    attempts = 0,
    hadGameSocket = false;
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
      if (attempts >= 2) {
        discoveryStatus('Local world connection unavailable. Retrying discovery…');
        window.__worldCheckClientVersion?.('reconnect');
      }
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
      if (hadGameSocket) window.__worldCheckClientVersion?.('reconnect');
      hadGameSocket = true;
      pendingDiscovery = undefined;
      attempts = 0;
      discoveryStatus('');
      resetReportedClientLang?.();
    }
    mapped.protocol = local.protocol === 'https:' ? 'wss:' : 'ws:';
    observe({ kind: 'socket', original: value, mapped: mapped.href });
    return mapped.href;
  }
  // GPU-resident 2D canvas pools for client.js case 0/1 (short-lived offscreen
  // text/sprite canvases) and case 75/76 (temporary opacity layers). Reusing
  // existing GPU-backed surfaces avoids per-frame DOM creation + D3D11/Skia
  // texture allocation/upload/teardown while preserving pixel-identical output.
  const canvasPool = (() => {
    const LAYER_BUCKET = 64;
    const LAYER_MAX_DIM = 1024;
    const LAYER_MAX_COUNT = 16;
    const LAYER_MAX_PIXELS = 8 * 1024 * 1024;

    const OFFSCREEN_MAX_DIM = 512;
    const OFFSCREEN_MAX_COUNT = 96;
    const OFFSCREEN_MAX_PIXELS = 8 * 1024 * 1024;

    const layerBuckets = new Map();
    const layerLru = new Set();
    const layerMeta = new WeakMap();
    let layerTotalPixels = 0;

    const offBuckets = new Map();
    const offLru = new Set();
    const offMeta = new WeakMap();
    let offTotalPixels = 0;

    const stats = {
      layerHits: 0,
      layerMisses: 0,
      layerEvictions: 0,
      offscreenHits: 0,
      offscreenMisses: 0,
      offscreenEvictions: 0,
    };

    const freeCanvas = (canvas) => {
      if (!canvas) return;
      canvas.width = 0;
      canvas.height = 0;
    };

    const isLost = (ctx) => typeof ctx.isContextLost === 'function' && ctx.isContextLost();

    const resetContext = (ctx, clearW, clearH) => {
        if (typeof ctx.reset === 'function') {
          ctx.reset();
          return;
        }
        if (typeof ctx.setTransform === 'function') ctx.setTransform(1, 0, 0, 1, 0, 0);
        ctx.globalAlpha = 1;
        ctx.globalCompositeOperation = 'source-over';
        if ('direction' in ctx) ctx.direction = 'inherit';
        ctx.fillStyle = '#000000';
        ctx.strokeStyle = '#000000';
        ctx.lineWidth = 1;
        ctx.lineCap = 'butt';
        ctx.lineJoin = 'miter';
        ctx.miterLimit = 10;
        ctx.font = '10px sans-serif';
        ctx.textAlign = 'start';
        ctx.textBaseline = 'alphabetic';
        if (typeof ctx.setLineDash === 'function') ctx.setLineDash([]);
        ctx.lineDashOffset = 0;
        ctx.imageSmoothingEnabled = true;
        if (typeof ctx.beginPath === 'function') ctx.beginPath();
        if (typeof ctx.clearRect === 'function' && clearW > 0 && clearH > 0) {
          ctx.clearRect(0, 0, clearW, clearH);
        }
    };

    const evictLayerEntry = (entry) => {
      layerLru.delete(entry);
      layerTotalPixels -= entry.meta.pixels;
      entry.meta.inPool = false;
      const bucket = layerBuckets.get(entry.meta.key);
      if (bucket) {
        const idx = bucket.indexOf(entry);
        if (idx !== -1) bucket.splice(idx, 1);
        if (bucket.length === 0) layerBuckets.delete(entry.meta.key);
      }
      freeCanvas(entry.ctx.canvas);
      ++stats.layerEvictions;
    };

    const evictOffscreenEntry = (entry) => {
      offLru.delete(entry);
      offTotalPixels -= entry.pixels;
      entry.meta.inPool = false;
      const bucket = offBuckets.get(entry.key);
      if (bucket) {
        const idx = bucket.indexOf(entry);
        if (idx !== -1) bucket.splice(idx, 1);
        if (bucket.length === 0) offBuckets.delete(entry.key);
      }
      freeCanvas(entry.ctx.canvas);
      ++stats.offscreenEvictions;
    };

    const acquireCanvas = (width, height, flags) => {
      const w = width | 0;
      const h = height | 0;
      const f = flags | 0;
      const isOffscreen = Boolean(f & 4);
      const flags3 = f & 3;
      if (!isOffscreen && w > 0 && h > 0 && w <= OFFSCREEN_MAX_DIM && h <= OFFSCREEN_MAX_DIM) {
        const key = `${w}x${h}:${flags3}`;
        const bucket = offBuckets.get(key);
        while (bucket && bucket.length > 0) {
          const entry = bucket.pop();
          if (bucket.length === 0) offBuckets.delete(key);
          offLru.delete(entry);
          offTotalPixels -= entry.pixels;
          entry.meta.inPool = false;
          const ctx = entry.ctx;
          if (!ctx || isLost(ctx) || !ctx.canvas || ctx.canvas.width !== w || ctx.canvas.height !== h) {
            freeCanvas(ctx?.canvas);
            continue;
          }
          ++stats.offscreenHits;
          return ctx;
        }
      }
      let canvas;
      if (isOffscreen) {
        canvas = new OffscreenCanvas(w, h);
      } else {
        canvas = document.createElement('canvas');
        canvas.width = w;
        canvas.height = h;
      }
      const ctx = canvas.getContext('2d', {
        storage: (f & 1) ? 'discardable' : 'persistent',
        alpha: Boolean(f & 2),
        willReadFrequently: false,
      });
      if (ctx) {
        offMeta.set(ctx, { flags: flags3, isOffscreen, inPool: false });
        if (!isOffscreen) ++stats.offscreenMisses;
      }
      return ctx;
    };

    const releaseCanvas = (ctx) => {
      if (!ctx) return;
      const canvas = ctx.canvas;
      if (canvas) {
        canvas.oncontextlost = null;
        canvas.oncontextrestored = null;
      }
      const meta = offMeta.get(ctx);
      const w = canvas ? (canvas.width | 0) : 0;
      const h = canvas ? (canvas.height | 0) : 0;
      const pixels = w * h;
      if (!meta || meta.isOffscreen || meta.inPool || isLost(ctx) ||
          w <= 0 || h <= 0 || w > OFFSCREEN_MAX_DIM || h > OFFSCREEN_MAX_DIM ||
          pixels > OFFSCREEN_MAX_PIXELS) {
        freeCanvas(canvas);
        return;
      }
      resetContext(ctx, w, h);
      while ((offLru.size >= OFFSCREEN_MAX_COUNT ||
              offTotalPixels + pixels > OFFSCREEN_MAX_PIXELS) &&
             offLru.size > 0) {
        const oldest = offLru.values().next().value;
        evictOffscreenEntry(oldest);
      }
      const key = `${w}x${h}:${meta.flags}`;
      meta.inPool = true;
      let bucket = offBuckets.get(key);
      if (!bucket) {
        bucket = [];
        offBuckets.set(key, bucket);
      }
      const entry = { ctx, meta, key, pixels };
      bucket.push(entry);
      offLru.add(entry);
      offTotalPixels += pixels;
    };

    const beginLayer = (parentCtx, xc, yc, reqW, reqH) => {
      const rw = reqW | 0;
      const rh = reqH | 0;
      const poolable = rw > 0 && rh > 0 && rw <= LAYER_MAX_DIM && rh <= LAYER_MAX_DIM;
      let ctx = null;
      if (poolable) {
        const bw = Math.max(LAYER_BUCKET, (rw + LAYER_BUCKET - 1) & ~(LAYER_BUCKET - 1));
        const bh = Math.max(LAYER_BUCKET, (rh + LAYER_BUCKET - 1) & ~(LAYER_BUCKET - 1));
        const key = `${bw}x${bh}`;
        const bucket = layerBuckets.get(key);
        while (bucket && bucket.length > 0) {
          const entry = bucket.pop();
          if (bucket.length === 0) layerBuckets.delete(key);
          layerLru.delete(entry);
          layerTotalPixels -= entry.meta.pixels;
          entry.meta.inPool = false;
          const candidate = entry.ctx;
          if (!candidate || isLost(candidate) || !candidate.canvas ||
              candidate.canvas.width !== bw || candidate.canvas.height !== bh) {
            freeCanvas(candidate?.canvas);
            continue;
          }
          ctx = candidate;
          ++stats.layerHits;
          break;
        }
        if (!ctx) {
          const canvas = document.createElement('canvas');
          canvas.width = bw;
          canvas.height = bh;
          ctx = canvas.getContext('2d', { alpha: true, willReadFrequently: false });
          if (ctx) {
            layerMeta.set(ctx, { bw, bh, pooled: true, inPool: false, key, pixels: bw * bh });
            ++stats.layerMisses;
          }
        }
      } else {
        const canvas = document.createElement('canvas');
        canvas.width = rw > 0 ? rw : 0;
        canvas.height = rh > 0 ? rh : 0;
        ctx = canvas.getContext('2d', { alpha: true, willReadFrequently: false });
        if (ctx) {
          layerMeta.set(ctx, { bw: canvas.width, bh: canvas.height, pooled: false, inPool: false, key: '', pixels: 0 });
        }
      }

        if (typeof ctx.save === 'function') ctx.save();
        if (rw > 0 && rh > 0 && (ctx.canvas.width !== rw || ctx.canvas.height !== rh)) {
          if (typeof ctx.beginPath === 'function') ctx.beginPath();
          if (typeof ctx.rect === 'function') ctx.rect(0, 0, rw, rh);
          if (typeof ctx.clip === 'function') ctx.clip();
          if (typeof ctx.beginPath === 'function') ctx.beginPath();
        }

      ctx.direction = parentCtx.direction;
      ctx.fillStyle = parentCtx.fillStyle;
      ctx.strokeStyle = parentCtx.strokeStyle;
      ctx.lineWidth = parentCtx.lineWidth;
      ctx.lineCap = parentCtx.lineCap;
      ctx.lineJoin = parentCtx.lineJoin;
      ctx.miterLimit = parentCtx.miterLimit;
      ctx.font = parentCtx.font;
      ctx.textAlign = parentCtx.textAlign;
      if (typeof parentCtx.getLineDash === 'function' && typeof ctx.setLineDash === 'function') {
        ctx.setLineDash(parentCtx.getLineDash());
      }
      ctx.lineDashOffset = parentCtx.lineDashOffset;
      ctx.imageSmoothingEnabled = parentCtx.imageSmoothingEnabled;
      const m = parentCtx.getTransform();
      ctx.setTransform(m.a, m.b, m.c, m.d, m.e - xc, m.f - yc);
      ctx.cp6LayerParent = parentCtx;
      ctx.cp6LayerX = xc;
      ctx.cp6LayerY = yc;
      ctx.cp6LayerW = rw;
      ctx.cp6LayerH = rh;
      return ctx;
    };

    const endLayer = (layerCtx) => {
      if (!layerCtx) return null;
      const parent = layerCtx.cp6LayerParent;
      const lx = layerCtx.cp6LayerX;
      const ly = layerCtx.cp6LayerY;
      const lw = layerCtx.cp6LayerW | 0;
      const lh = layerCtx.cp6LayerH | 0;
      layerCtx.cp6LayerParent = null;
      if (parent) {
        parent.save();
        parent.setTransform(1, 0, 0, 1, 0, 0);
        if (lw > 0 && lh > 0) {
          parent.drawImage(layerCtx.canvas, 0, 0, lw, lh, lx, ly, lw, lh);
        }
        parent.restore();
      }
      const meta = layerMeta.get(layerCtx);
      if (!meta || !meta.pooled || meta.inPool || isLost(layerCtx) ||
          !layerCtx.canvas || layerCtx.canvas.width !== meta.bw || layerCtx.canvas.height !== meta.bh) {
        freeCanvas(layerCtx.canvas);
        return parent;
      }
      if (typeof layerCtx.reset === 'function') {
        layerCtx.reset();
      } else {
        if (typeof layerCtx.restore === 'function') layerCtx.restore();
        resetContext(layerCtx, lw > 0 ? lw : meta.bw, lh > 0 ? lh : meta.bh);
      }
      while ((layerLru.size >= LAYER_MAX_COUNT ||
              layerTotalPixels + meta.pixels > LAYER_MAX_PIXELS) &&
             layerLru.size > 0) {
        const oldest = layerLru.values().next().value;
        evictLayerEntry(oldest);
      }
      meta.inPool = true;
      let bucket = layerBuckets.get(meta.key);
      if (!bucket) {
        bucket = [];
        layerBuckets.set(meta.key, bucket);
      }
      const entry = { ctx: layerCtx, meta };
      bucket.push(entry);
      layerLru.add(entry);
      layerTotalPixels += meta.pixels;
      return parent;
    };

    const getStats = () => ({
      layerHits: stats.layerHits,
      layerMisses: stats.layerMisses,
      layerPooled: layerLru.size,
      layerPixels: layerTotalPixels,
      layerEvictions: stats.layerEvictions,
      offscreenHits: stats.offscreenHits,
      offscreenMisses: stats.offscreenMisses,
      offscreenPooled: offLru.size,
      offscreenPixels: offTotalPixels,
      offscreenEvictions: stats.offscreenEvictions,
    });

    return { acquireCanvas, releaseCanvas, beginLayer, endLayer, getStats };
  })();

  Object.defineProperty(window, '__worldNetworkLog', { value: log });
  Object.defineProperty(window, '__worldLocal', {
    value: Object.freeze({
      http,
      socket,
      acquireCanvas: canvasPool.acquireCanvas,
      releaseCanvas: canvasPool.releaseCanvas,
      beginLayer: canvasPool.beginLayer,
      endLayer: canvasPool.endLayer,
      getCanvasPoolStats: canvasPool.getStats,
    }),
  });
})();

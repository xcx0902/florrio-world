// Catalog display bridge for the original client. No catalog-specific byte or
// heap addresses: discover factories, virtual getters and attribute appenders
// from the utility exports, then intercept their shared native display path.
(() => {
  'use strict';
  const build = '52618caec8c835bda88ce34c17aa6214ef3f7f84';
  const fail = (message) => { throw new Error('Catalog adapter: ' + message); };
  const same = (a, b) => JSON.stringify(a) === JSON.stringify(b);
  const keyOf = (name) => name.replace(/^(Petal|Mob)\/Attribute\//, '').replaceAll('/', '_')
    .replace(/([a-z0-9])([A-Z])/g, '$1_$2').replace(/([A-Z])([A-Z][a-z])/g, '$1_$2').toLowerCase();
  const concat = (...parts) => {
    const result = new Uint8Array(parts.reduce((n, part) => n + part.length, 0));
    let at = 0;
    for (const part of parts) { result.set(part, at); at += part.length; }
    return result;
  };
  function leb(value, signed = false) {
    const out = [];
    do {
      const byte = value & 127;
      value = Math.floor(value / 128);
      const done = signed ? (value === 0 && !(byte & 64)) || (value === -1 && !!(byte & 64)) : value === 0;
      out.push(byte | (done ? 0 : 128));
      if (done) return out;
    } while (out.length < 10);
    fail('integer exceeds bound');
  }
  function read(bytes, cursor, signed = false) {
    let value = 0, shift = 0, byte;
    do {
      if (cursor.at >= bytes.length || shift > 63) fail('invalid integer');
      byte = bytes[cursor.at++];
      value += (byte & 127) * 2 ** shift;
      shift += 7;
    } while (byte & 128);
    return signed && (byte & 64) ? value - 2 ** shift : value;
  }
  const section = (id, bytes) => concat([id], leb(bytes.length), bytes);
  const string = (text) => { const bytes = new TextEncoder().encode(text); return concat(leb(bytes.length), bytes); };
  function name(bytes, cursor) {
    const size = read(bytes, cursor), start = cursor.at;
    cursor.at += size;
    if (cursor.at > bytes.length) fail('invalid name');
    return new TextDecoder().decode(bytes.subarray(start, cursor.at));
  }
  function vector(bytes, item) {
    const cursor = { at: 0 }, count = read(bytes, cursor), result = [];
    for (let i = 0; i < count; ++i) result.push(item(bytes, cursor));
    if (cursor.at !== bytes.length) fail('invalid section vector');
    return result;
  }
  function code(bytes) {
    const cursor = { at: 0 }, locals = read(bytes, cursor);
    for (let i = 0; i < locals; ++i) { read(bytes, cursor); ++cursor.at; }
    const start = cursor.at, instructions = [];
    while (cursor.at < bytes.length) {
      const at = cursor.at, op = bytes[cursor.at++], args = [];
      const u = () => args.push(read(bytes, cursor));
      const s = () => args.push(read(bytes, cursor, true));
      if ([2, 3, 4, 0x41, 0x42].includes(op)) s();
      else if ([0x0c, 0x0d, 0x10, 0x12, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0xd2].includes(op)) u();
      else if (op === 0x0e) { const n = read(bytes, cursor); for (let i = 0; i <= n; ++i) u(); }
      else if (op === 0x11 || op === 0x13 || (op >= 0x28 && op <= 0x3e)) { u(); u(); }
      else if (op === 0x3f || op === 0x40 || op === 0xd0) u();
      else if (op === 0x43) cursor.at += 4;
      else if (op === 0x44) cursor.at += 8;
      else if (op === 0xfc) {
        u();
        if ([8, 10, 12, 14].includes(args[0])) { u(); u(); }
        else if (args[0] >= 9 && args[0] <= 17) u();
        else if (args[0] > 17) fail('unsupported extended instruction');
      } else if (op === 0xfd || op === 0xfe || op > 0xd2) fail('unsupported utility instruction');
      if (cursor.at > bytes.length) fail('truncated instruction');
      instructions.push({ at, end: cursor.at, op, args });
    }
    return { start, instructions };
  }

  // Build 52618cae: change only the original XP and TP computations. Rebuild
  // the code section below so both shorter constants and extra instructions fit.
  function applyProgression(bodies, imported, { levelCap = 200, tpMultiplier = 1 }) {
    if (!Number.isInteger(levelCap) || levelCap < 1 || levelCap > 320 ||
        !Number.isInteger(tpMultiplier) || tpMultiplier < 1 || tpMultiplier > Math.floor(0xffffffff / 639))
      fail('invalid progression policy');
    if (levelCap === 200 && tpMultiplier === 1) return;
    const constant = (value) => [0x41, ...leb(value, true)];
    const scale = [...constant(tpMultiplier), 0x6c]; // i32.mul
    function rewrite(fn, edit) {
      const body = bodies[fn - imported], ops = code(body).instructions;
      const changes = [];
      const replace = (match, count, bytes) => {
        const targets = ops.filter(match);
        if (targets.length !== count) fail(`unrecognized progression code in f${fn}`);
        for (const { at, end } of targets) changes.push({ at, end, bytes });
      };
      edit(replace);
      let start = 0;
      const parts = [];
      for (const { at, end, bytes } of changes.sort((a, b) => a.at - b.at)) {
        parts.push(body.subarray(start, at), bytes);
        start = end;
      }
      bodies[fn - imported] = concat(...parts, body.subarray(start));
    }
    const compared = (value, comparison) => (op, i, ops) =>
      op.op === 0x41 && op.args[0] === value && ops[i + 1]?.op === comparison;
    if (levelCap !== 200) {
      rewrite(2544, (replace) => {
        replace(compared(199, 0x4b), 1, constant(levelCap - 1)); // already capped
        replace(compared(200, 0x47), 2, constant(levelCap)); // promotion loops
        // Decreasing XP resets to level one before an unconditional first iteration.
        if (levelCap === 1) replace((op, i, ops) => op.op === 0x03 &&
          ops[i - 1]?.op === 0x21 && ops[i - 1].args[0] === 5, 1, [0x0f, 0x03, 0x40]);
      });
    }
    if (tpMultiplier !== 1) {
      // f906 computes the level grant before adding bonuses and subtracting spent TP.
      rewrite(906, (replace) => {
        replace((op, i, ops) => op.op === 0x6b && ops[i - 1]?.op === 0x41 &&
          ops[i - 1].args[0] === 1 && ops[i + 1]?.op === 0x05, 1, [0x6b, ...scale]);
      });
    }
    // HUD and profile XP bars each format the difference between two level grants.
    for (const [fn, rewardOffset] of [[869, 608], [5152, 160]]) {
      rewrite(fn, (replace) => {
        if (levelCap !== 200) replace(compared(199, 0x4d), 2, constant(levelCap - 1));
        if (tpMultiplier !== 1) replace((op, i, ops) => op.op === 0x6b &&
          ops[i + 1]?.op === 0x36 && ops[i + 1].args[1] === rewardOffset, 1, [0x6b, ...scale]);
      });
    }
  }

  // Build 52618cae: f2162 decides whether the native Guild Leave button (and its
  // native confirmation modal's Leave button) is enabled. Officers are projected
  // as leader so the native Kick UI appears, so OR f2162's leader member-count
  // check with bridge selector 0x70000030 (true only for non-leader officers).
  function applyOfficerGuildLeave(bodies, imported, dispatcher) {
    const body = bodies[2162 - imported];
    if (!body) fail('missing guild leave predicate f2162');
    const ops = code(body).instructions;
    const targets = ops.filter((op, i) =>
      op.op === 0x49 &&
      ops[i - 1]?.op === 0x41 && ops[i - 1].args[0] === 2 &&
      ops[i - 2]?.op === 0x28 &&
      ops[i - 3]?.op === 0x41 && ops[i - 3].args[0] === 6223616);
    if (targets.length !== 1) fail('unrecognized guild leave predicate in f2162');
    const { at, end } = targets[0];
    const patch = concat(
      [0x49],
      [0x41, ...leb(0x70000030, true)],
      [0x41, 0],
      [0x41, 0],
      [0x10, ...leb(dispatcher)],
      [0x72],
    );
    bodies[2162 - imported] = concat(body.subarray(0, at), patch, body.subarray(end));
  }

  // Build 52618cae: f3807 draws each Guild member row's Kick button. The server
  // sets bit 64 (0x40) in guild+2444+rowIndex when the viewer cannot kick that
  // row (self, affiliated/parent guild member, or officer vs leader/officer).
  // Replace the initial `enabled = 1` with `$canKickGuildRow(rowIndex)` and
  // jump straight to the disabled button path when it returns 0.
  function applyGuildKickDisable(bodies, functions, imported, ensureType) {
    const body = bodies[3807 - imported];
    if (!body) fail('missing guild row renderer f3807');
    const ops = code(body).instructions;
    const matches = [];
    for (let i = 0; i + 7 < ops.length; ++i) {
      if (
        ops[i].op === 0x41 && ops[i].args[0] === 1 &&
        ops[i + 1].op === 0x21 && ops[i + 1].args[0] === 18 &&
        ops[i + 2].op === 0x20 && ops[i + 2].args[0] === 9 &&
        ops[i + 3].op === 0x28 && ops[i + 3].args[1] === 1552 &&
        ops[i + 4].op === 0x41 && ops[i + 4].args[0] === 5438104 &&
        ops[i + 5].op === 0x28 && ops[i + 5].args[1] === 0 &&
        ops[i + 6].op === 0x47 &&
        ops[i + 7].op === 0x0d && ops[i + 7].args[0] === 4
      ) {
        matches.push(i);
      }
    }
    if (matches.length !== 1) fail('unrecognized guild kick predicate in f3807');
    const idx = matches[0];
    const canKickFn = imported + functions.length;
    functions.push(ensureType([0x7f], [0x7f]));
    // (param $row i32) (result i32) (local $guild i32)
    bodies.push(concat(
      [1, 1, 0x7f],
      [0x41, ...leb(5440332, true), 0x2d, 0, 0, 0x45, 0x04, 0x40, 0x41, 1, 0x0f, 0x0b],
      [0x41, ...leb(5440336, true), 0x28, 2, ...leb(1036), 0x45, 0x04, 0x40, 0x41, 1, 0x0f, 0x0b],
      [0x41, ...leb(5440336, true), 0x28, 2, ...leb(1044), 0x22, 1, 0x45, 0x04, 0x40, 0x41, 1, 0x0f, 0x0b],
      [0x20, 1, 0x28, 2, 0, 0x22, 1, 0x45, 0x04, 0x40, 0x41, 1, 0x0f, 0x0b],
      [0x20, 0, 0x41, ...leb(100, true), 0x4f, 0x04, 0x40, 0x41, 1, 0x0f, 0x0b],
      [0x20, 1, 0x20, 0, 0x6a, 0x2d, 0, ...leb(2444), 0x41, ...leb(64, true), 0x71, 0x45, 0x0b],
    ));
    const patch = concat(
      [0x20, 9, 0x28, 2, ...leb(1740)],
      [0x10, ...leb(canKickFn)],
      [0x22, 18, 0x45, 0x0d, 4],
    );
    bodies[3807 - imported] = concat(
      body.subarray(0, ops[idx].at),
      patch,
      body.subarray(ops[idx + 1].end),
    );
  }

  // Build 52618cae: Affiliated main/sub-guild members carry tags "MAIN" and
  // "MAIN/SUB". Patch all 4 literal guild-tag equality checks (f1247, f2421 x2,
  // f2418) to compare root tags up to the first '/' so affiliated members get
  // native guild cyan chevrons, names, and indicators.
  function applyAllianceGuildNameColor(bodies, functions, imported, ensureType) {
    // Helper 1: $sameAllianceTag(ptrA, lenA, ptrB, lenB) -> i32
    const sameTagFn = imported + functions.length;
    functions.push(ensureType([0x7f, 0x7f, 0x7f, 0x7f], [0x7f]));
    // locals: 4=i, 5=rootA, 6=rootB
    bodies.push(concat(
      [1, 3, 0x7f],
      // rootA = index of '/' or lenA
      [0x41, 0, 0x21, 4, 0x02, 0x40, 0x03, 0x40],
      [0x20, 4, 0x20, 1, 0x4f, 0x0d, 1],
      [0x20, 0, 0x20, 4, 0x6a, 0x2d, 0, 0, 0x41, 47, 0x46, 0x0d, 1],
      [0x20, 4, 0x41, 1, 0x6a, 0x21, 4, 0x0c, 0],
      [0x0b, 0x0b],
      [0x20, 4, 0x22, 5, 0x45, 0x04, 0x40, 0x41, 0, 0x0f, 0x0b],
      // rootB = index of '/' or lenB
      [0x41, 0, 0x21, 4, 0x02, 0x40, 0x03, 0x40],
      [0x20, 4, 0x20, 3, 0x4f, 0x0d, 1],
      [0x20, 2, 0x20, 4, 0x6a, 0x2d, 0, 0, 0x41, 47, 0x46, 0x0d, 1],
      [0x20, 4, 0x41, 1, 0x6a, 0x21, 4, 0x0c, 0],
      [0x0b, 0x0b],
      [0x20, 4, 0x22, 6, 0x20, 5, 0x47, 0x04, 0x40, 0x41, 0, 0x0f, 0x0b],
      // Compare bytes [0..rootA)
      [0x41, 0, 0x21, 4, 0x02, 0x40, 0x03, 0x40],
      [0x20, 4, 0x20, 5, 0x4f, 0x0d, 1],
      [0x20, 0, 0x20, 4, 0x6a, 0x2d, 0, 0, 0x20, 2, 0x20, 4, 0x6a, 0x2d, 0, 0, 0x47, 0x04, 0x40, 0x41, 0, 0x0f, 0x0b],
      [0x20, 4, 0x41, 1, 0x6a, 0x21, 4, 0x0c, 0],
      [0x0b, 0x0b],
      [0x41, 1, 0x0b],
    ));

    // Helper 2: $sameAllianceStdAndSlice(stdStrA, ptrB, lenB) -> i32
    const sameStdSliceFn = imported + functions.length;
    functions.push(ensureType([0x7f, 0x7f, 0x7f], [0x7f]));
    // local: 3=flagA
    bodies.push(concat(
      [1, 1, 0x7f],
      [0x20, 0, 0x2d, 0, 11, 0x21, 3],
      [0x20, 0, 0x28, 2, 0, 0x20, 0, 0x20, 3, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x20, 0, 0x28, 2, 4, 0x20, 3, 0x20, 3, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x20, 1, 0x20, 2, 0x10, ...leb(sameTagFn), 0x0b],
    ));

    // Helper 3: $sameAllianceStdString(stdStrA, stdStrB) -> i32
    const sameStdFn = imported + functions.length;
    functions.push(ensureType([0x7f, 0x7f], [0x7f]));
    // locals: 2=flagA, 3=flagB
    bodies.push(concat(
      [1, 2, 0x7f],
      [0x20, 0, 0x2d, 0, 11, 0x21, 2],
      [0x20, 0, 0x28, 2, 0, 0x20, 0, 0x20, 2, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x20, 0, 0x28, 2, 4, 0x20, 2, 0x20, 2, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x20, 1, 0x2d, 0, 11, 0x21, 3],
      [0x20, 1, 0x28, 2, 0, 0x20, 1, 0x20, 3, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x20, 1, 0x28, 2, 4, 0x20, 3, 0x20, 3, 0x41, ...leb(128, true), 0x71, 0x1b],
      [0x10, ...leb(sameTagFn), 0x0b],
    ));

    // Site 1: f1247 appearance+81 (below-flower guild name cyan flag)
    {
      const body = bodies[1247 - imported];
      if (!body) fail('missing f1247');
      const ops = code(body).instructions;
      const starts = [];
      for (let i = 0; i + 50 < ops.length; ++i) {
        if (
          ops[i].op === 0x20 && ops[i].args[0] === 0 &&
          ops[i + 1].op === 0x20 && ops[i + 1].args[0] === 2 &&
          ops[i + 2].op === 0x41 && ops[i + 2].args[0] === 5172 &&
          ops[i + 6].op === 0x2d && ops[i + 6].args[1] === 5179 &&
          ops[i + 50].op === 0x0b &&
          ops[i + 51]?.op === 0x3a && ops[i + 51].args[1] === 81
        ) {
          starts.push(i);
        }
      }
      if (starts.length !== 1) fail('unrecognized guild tag check in f1247');
      const s = starts[0];
      const patch = concat(
        [0x20, 2, 0x41, ...leb(5168, true), 0x6a],
        [0x20, 0, 0x28, 2, 48],
        [0x20, 0, 0x28, 2, 52],
        [0x10, ...leb(sameStdSliceFn)],
      );
      bodies[1247 - imported] = concat(
        body.subarray(0, ops[s + 1].at),
        patch,
        body.subarray(ops[s + 50].end),
      );
    }

    // Sites 2 & 3: f2421 (pointer indicator + overhead V chevron/name cyan color)
    {
      const body = bodies[2421 - imported];
      if (!body) fail('missing f2421');
      const ops = code(body).instructions;
      const site1 = [];
      const site2 = [];
      for (let i = 0; i + 100 < ops.length; ++i) {
        if (
          ops[i].op === 0x41 && ops[i].args[0] === 0 &&
          ops[i + 1].op === 0x20 && ops[i + 1].args[0] === 9 &&
          ops[i + 2].op === 0x28 && ops[i + 2].args[1] === 28 &&
          ops[i + 17].op === 0x41 && ops[i + 17].args[0] === 5172 &&
          ops[i + 21].op === 0x2d && ops[i + 21].args[1] === 5179 &&
          ops[i + 96].op === 0x0b &&
          ops[i + 97].op === 0x41 && ops[i + 97].args[0] === 222
        ) {
          site1.push(i);
        }
        if (
          ops[i].op === 0x20 && ops[i].args[0] === 12 &&
          ops[i + 1].op === 0x28 && ops[i + 1].args[1] === 28 &&
          ops[i + 17].op === 0x41 && ops[i + 17].args[0] === 5172 &&
          ops[i + 21].op === 0x2d && ops[i + 21].args[1] === 5179 &&
          ops[i + 90].op === 0x0b &&
          ops[i + 91].op === 0x20 && ops[i + 91].args[0] === 7 &&
          ops[i + 92].op === 0x41 && ops[i + 92].args[0] === 442970
        ) {
          site2.push(i);
        }
      }
      if (site1.length !== 1 || site2.length !== 1) fail('unrecognized guild tag checks in f2421');
      const s1 = site1[0], s2 = site2[0];
      const patch1 = concat(
        [0x20, 9, 0x41, 24, 0x6a],
        [0x20, 8, 0x41, ...leb(5168, true), 0x6a],
        [0x10, ...leb(sameStdFn)],
        [0x45, 0x0d, 0],
      );
      const patch2 = concat(
        [0x20, 12, 0x41, 24, 0x6a],
        [0x20, 15, 0x41, ...leb(5168, true), 0x6a],
        [0x10, ...leb(sameStdFn)],
        [0x45, 0x0d, 0],
      );
      const edits = [
        { at: ops[s1].at, end: ops[s1 + 96].end, bytes: patch1 },
        { at: ops[s2].at, end: ops[s2 + 90].end, bytes: patch2 },
      ].sort((a, b) => a.at - b.at);
      bodies[2421 - imported] = concat(
        body.subarray(0, edits[0].at),
        edits[0].bytes,
        body.subarray(edits[0].end, edits[1].at),
        edits[1].bytes,
        body.subarray(edits[1].end),
      );
    }

    // Site 4: f2418 (guild tag match badge/UI)
    {
      const body = bodies[2418 - imported];
      if (!body) fail('missing f2418');
      const ops = code(body).instructions;
      const matches = [];
      for (let i = 0; i + 70 < ops.length; ++i) {
        if (
          ops[i].op === 0x20 && ops[i].args[0] === 3 &&
          ops[i + 1].op === 0x20 && ops[i + 1].args[0] === 7 &&
          ops[i + 2].op === 0x41 && ops[i + 2].args[0] === 5172 &&
          ops[i + 6].op === 0x2d && ops[i + 6].args[1] === 5179 &&
          ops[i + 66].op === 0x0d && ops[i + 66].args[0] === 1 &&
          ops[i + 67].op === 0x0b &&
          ops[i + 68].op === 0x20 && ops[i + 68].args[0] === 8
        ) {
          matches.push(i);
        }
      }
      if (matches.length !== 1) fail('unrecognized guild tag check in f2418');
      const s = matches[0];
      const patch = concat(
        [0x20, 13, 0x41, 44, 0x6a],
        [0x20, 7, 0x41, ...leb(5168, true), 0x6a],
        [0x10, ...leb(sameStdFn)],
        [0x45, 0x0d, 1],
      );
      bodies[2418 - imported] = concat(
        body.subarray(0, ops[s].at),
        patch,
        body.subarray(ops[s + 66].end),
      );
    }
  }

  // Split teammate minimap dots are scanned & rendered natively in client.wasm (f2242 -> f870).

  function instrument(bytes, policy) {
    const cursor = { at: 8 }, sections = new Map();
    if (bytes.length < 8 || new DataView(bytes.buffer, bytes.byteOffset, 8).getUint32(0, true) !== 0x6d736100)
      fail('invalid Wasm header');
    while (cursor.at < bytes.length) {
      const id = bytes[cursor.at++], size = read(bytes, cursor), start = cursor.at;
      cursor.at += size;
      if (cursor.at > bytes.length || sections.has(id)) fail('invalid Wasm sections');
      sections.set(id, bytes.subarray(start, cursor.at));
    }
    const types = vector(sections.get(1), (b, c) => {
      if (b[c.at++] !== 0x60) fail('unsupported function type');
      const take = () => { const n = read(b, c), start = c.at; c.at += n; return Array.from(b.subarray(start, c.at)); };
      return { params: take(), results: take() };
    });
    const functions = vector(sections.get(3), read);
    const imports = vector(sections.get(2), (b, c) => {
      const module = name(b, c), field = name(b, c), kind = b[c.at++];
      if (kind !== 0) fail('unsupported imported resource');
      return { module, field, type: read(b, c) };
    });
    const exports = vector(sections.get(7), (b, c) => ({ name: name(b, c), kind: b[c.at++], index: read(b, c) }));
    const bodies = vector(sections.get(10), (b, c) => { const size = read(b, c), at = c.at; c.at += size; return b.subarray(at, c.at); });
    applyProgression(bodies, imports.length, policy);
    const type = (params, results) => {
      const n = types.findIndex((t) => same(t.params, params) && same(t.results, results));
      if (n < 0) fail('missing function signature');
      return n;
    };
    let typesModified = false;
    const ensureType = (params, results) => {
      const n = types.findIndex((t) => same(t.params, params) && same(t.results, results));
      if (n >= 0) return n;
      types.push({ params, results });
      typesModified = true;
      return types.length - 1;
    };
    const dispatcher = imports.findIndex((entry) => entry.module === 'a' && entry.field === 'a');
    if (dispatcher < 0 || imports[dispatcher].type !== type([0x7f, 0x7f, 0x7f], [0x7f])) fail('missing native dispatch bridge');
    applyOfficerGuildLeave(bodies, imports.length, dispatcher);
    applyGuildKickDisable(bodies, functions, imports.length, ensureType);
    applyAllianceGuildNameColor(bodies, functions, imports.length, ensureType);
    const call = (index) => [0x10, ...leb(index)];
    const constant = (value) => [0x41, ...leb(value, true)];
    const get = (n) => [0x20, ...leb(n)];
    const plans = [];
    // These are JS export names from the identity-checked archived client glue,
    // not code offsets. Every native address below is discovered from Wasm.
    for (const [kind, exported] of [[1, 'dg'], [2, 'cg']]) {
      const entry = exports.find((e) => e.kind === 0 && e.name === exported);
      if (!entry) fail('missing catalog utility');
      const index = entry.index - imports.length, body = bodies[index], decoded = code(body), ops = decoded.instructions;
      const factory = ops.find((op) => op.op === 0x11);
      if (!factory || factory.args[0] !== type([0x7f], [0x7f])) fail('unrecognized descriptor factory');
      const tooltipAt = ops.findIndex((op, i) => op.op === 0x11 && ops[i + 1]?.op === 0x41 &&
        ops[i + 2]?.op === 0x41 && ops[i + 2].args[0] === 0 && ops[i + 3]?.op === 0x36);
      if (tooltipAt < 0 || ops[tooltipAt - 1]?.op !== 0x28) fail('unrecognized tooltip collector');
      const collector = ops[tooltipAt + 1].args[0], tooltipOffset = ops[tooltipAt - 1].args[1];
      const needle = concat(constant(collector), [0x28, 2, 0]);
      const candidates = bodies.flatMap((body, i) => {
        if (functions[i] !== type([0x7f, 0x7f, 0x7f], [])) return [];
        for (let at = 0; at <= body.length - needle.length; ++at) {
          if (needle.every((byte, j) => body[at + j] === byte)) return [i];
        }
        return [];
      });
      if (candidates.length !== 1) fail('ambiguous native attribute appender');
      const attribute = candidates[0], attributeCode = code(bodies[attribute]);
      const gate = concat(constant(0x70000010 + kind), get(1), get(2), call(dispatcher), [0x45, 0x04, 0x40, 0x0f, 0x0b]);
      bodies[attribute] = concat(bodies[attribute].subarray(0, attributeCode.start), gate, bodies[attribute].subarray(attributeCode.start));
      const getters = kind === 1 ? ops.slice(0, tooltipAt).filter((op, i) => op.op === 0x11 && op !== factory)
        .map((op) => ({ offset: ops[ops.indexOf(op) - 1].args[1], type: op.args[0] })) : [];
      if (kind === 1 && (getters.length !== 4 || !same(getters.map((g) => g.type),
        [type([0x7f], [0x7d]), type([0x7f], [0x7d]), type([0x7f], [0x7f]), type([0x7f], [0x7d])])))
        fail('unrecognized catalog getter sequence');
      const helper = imports.length + functions.length;
      functions.push(type([0x7f, 0x7f], [0x7f]));
      const helperBody = concat([1, 1, 0x7f], constant(0x70000020 + kind), get(0), get(1), call(dispatcher), [0x1a],
        get(0), get(1), [0x11, ...leb(factory.args[0]), 0, 0x21, 2],
        constant(0x70000000 + kind), get(2), get(1), call(dispatcher), [0x1a], get(2), [0x0b]);
      bodies.push(helperBody);
      bodies[index] = concat(body.subarray(0, factory.at), call(helper), body.subarray(factory.end));
      if (ops[0]?.op !== 0x41 || ops[1]?.op !== 0x2d || ops[1].args[1] !== 0) fail('missing utility cache guard');
      plans.push({ kind, exported, cache: ops[0].args[0], collector, tooltipOffset, tooltipType: ops[tooltipAt].args[0],
        getters: getters.map((g, i) => ({ ...g, field: ['reloadMs', 'activationMs', 'numCopies', 'spawnManaCost'][i] })) });
      exports.push({ name: '__catalog_attribute_' + kind, kind: 0, index: imports.length + attribute });
    }
    const table = vector(sections.get(4), (b, c) => {
      const ref = b[c.at++], flags = read(b, c), min = read(b, c), max = flags & 1 ? read(b, c) : min;
      if (ref !== 0x70 || flags > 1) fail('unsupported native table');
      return concat([ref, 1], leb(min), leb(Math.max(max, min + 2048)));
    });
    if (typesModified) {
      sections.set(
        1,
        concat(
          leb(types.length),
          ...types.map((t) => concat([0x60], leb(t.params.length), t.params, leb(t.results.length), t.results)),
        ),
      );
    }
    sections.set(4, concat(leb(table.length), ...table));
    sections.set(3, concat(leb(functions.length), ...functions.map((n) => leb(n))));
    sections.set(7, concat(leb(exports.length), ...exports.map((e) => concat(string(e.name), [e.kind], leb(e.index)))));
    sections.set(10, concat(leb(bodies.length), ...bodies.map((b) => concat(leb(b.length), b))));
    return { bytes: concat(bytes.subarray(0, 8), ...Array.from(sections, ([id, body]) => section(id, body))), plans, types };
  }

  function createAdapter(runtime, policy) {
    const catalog = policy?.catalog;
    if (!catalog) return;
    if (catalog.schema !== 'world.content-catalog/1' || catalog.clientBuild !== build ||
        !Array.isArray(catalog.petals) || !Array.isArray(catalog.mobs)) fail('unsupported catalog identity');
    let native, memory, table, analysis, learning = true, active, dataView, heapView;
    const captures = new Map(), descriptors = new Map(), labels = new Map(), definitions = new Map(), bridges = new Map();
    const view = () => {
      if (dataView?.buffer !== memory.buffer) dataView = new DataView(memory.buffer);
      return dataView;
    };
    const bytes = () => {
      if (heapView?.buffer !== memory.buffer) heapView = new Uint8Array(memory.buffer);
      return heapView;
    };
    const u32 = (at) => view().getUint32(at, true);
    const descriptorKey = (kind, id, rarity) => `${kind}:${id}:${rarity}`;
    const rawArgs = (at) => { const n = u32(at + 4), start = u32(at); if (n > 64 || start + n * 16 > memory.buffer.byteLength) fail('invalid native arguments'); return bytes().slice(start, start + n * 16); };
    const actions = new Map(), additions = new Map();
    const rarityNames = ['common', 'unusual', 'rare', 'epic', 'legendary', 'mythic', 'ultra', 'super', 'eternal', 'unique'];
    const attributesOf = (tooltip) => Object.fromEntries((tooltip || []).map(([key, ...values]) =>
      [keyOf(key), values.length === 0 ? true : values.length === 1 ? values[0] : values]));
    function writeArgument(at, next, before, label, scale) {
      if (same(next, before)) return;
      const tag = bytes()[at + 8];
      if (typeof next === 'number' && Number.isFinite(next)) {
        if (tag === 9 || tag === 10) {
          const method = tag === 9 ? 'Float32' : 'Float64', current = view()['get' + method](at, true);
          const value = scale ? typeof before === 'number' && before !== 0 ? current * next / before : current + next - (before || 0) : next;
          if (!Number.isFinite(tag === 9 ? Math.fround(value) : value)) fail('native number exceeds range');
          view()['set' + method](at, value, true);
        } else if (tag === 3 && Number.isInteger(next) && next >= 0 && next <= 0xffffffff) view().setUint32(at, next, true);
        else fail('unsupported numeric native argument');
        return;
      }
      const sample = label.samples.get(JSON.stringify(next));
      if (sample) {
        if (sample[8] !== tag) fail('native reference type changed');
        bytes().set(sample, at);
        return;
      }
      if (Array.isArray(next)) {
        const [kind, sid, rarity] = next;
        const type = ({ mb: 13, mr: 14, p: 15, m: 12, pr: 17 })[kind];
        if (type !== tag) fail('native reference type changed');
        if (kind === 'mr' || kind === 'pr') {
          const index = rarityNames.indexOf(sid);
          if (index < 0) fail('unknown rarity reference');
          bytes()[at] = index;
        } else {
          const definition = (kind === 'p' ? catalog.petals : catalog.mobs).find((entry) => entry.sid === sid);
          if (!definition) fail('unknown native entity reference');
          bytes()[at] = definition.id;
          if (kind !== 'mb') {
            const index = rarityNames.indexOf(rarity);
            if (index < 0) fail('unknown entity rarity reference');
            bytes()[at + 1] = index;
          }
        }
        return;
      }
      fail('unsupported native reference argument');
    }
    function callback(selector, a, b) {
      const kind = selector & 15;
      if (selector === 0x70000020 + kind && (kind === 1 || kind === 2)) {
        bytes()[a + (kind === 1 ? 24 : 2)] = catalog.mode === 'rift' || policy.rift ? 1 : 0;
        return 0;
      }
      if (selector === 0x70000000 + kind && (kind === 1 || kind === 2)) {
        const id = bytes()[a + 4], rarity = bytes()[a + 5], key = descriptorKey(kind, id, rarity);
        if (learning) {
          active = { kind, id, rarity, rows: [] };
          const plan = analysis.plans.find((p) => p.kind === kind);
          active.getters = Object.fromEntries(plan.getters.map((getter) =>
            [getter.field, table.get(u32(u32(a) + getter.offset))(a)]));
          captures.set(key, active);
          const classKey = `${kind}:${id}:${u32(a)}`;
          let descriptor = descriptors.get(classKey);
          if (!descriptor) descriptors.set(classKey, descriptor = { kind, id, vtable: u32(a), factory: b, rarities: [] });
          descriptor.rarities.push(rarity);
        }
        return 0;
      }
      if (selector !== 0x70000010 + kind || (kind !== 1 && kind !== 2)) return undefined;
      if (learning) { active?.rows.push({ id: a, template: rawArgs(b) }); return 1; }
      if (!active || active.kind !== kind) return 1;
      const change = actions.get(descriptorKey(kind, active.id, active.rarity))?.get(a);
      if (!change) return 1;
      if (change.remove) return 0;
      const start = u32(b), n = u32(b + 4);
      if (n !== change.values.length) fail('native attribute arity changed');
      for (let i = 0; i < n; ++i) {
        writeArgument(start + i * 16, change.values[i], change.before[i], labels.get(change.key), true);
      }
      return 1;
    }
    function typed(typeIndex, fn) {
      let module = bridges.get(typeIndex);
      if (!module) {
        const t = analysis.types[typeIndex];
        const signature = concat([1, 0x60], leb(t.params.length), t.params, leb(t.results.length), t.results);
        module = new WebAssembly.Module(concat([0, 97, 115, 109, 1, 0, 0, 0], section(1, signature),
          section(2, concat([1], string('catalog'), string('hook'), [0, 0])),
          section(7, concat([1], string('hook'), [0, 0]))));
        bridges.set(typeIndex, module);
      }
      return new WebAssembly.Instance(module, { catalog: { hook: fn } }).exports.hook;
    }
    function wrap(vtable, offset, type, fn) {
      const at = vtable + offset, original = table.get(u32(at));
      const slot = table.grow(1);
      table.set(slot, typed(type, (...args) => fn(original, ...args)));
      view().setUint32(at, slot, true);
    }
    const readExport = (fn) => {
      const start = fn(), heap = bytes(), end = heap.indexOf(0, start);
      if (!start || end < start || end - start > 8 * 1024 * 1024) fail('invalid utility result');
      return new TextDecoder().decode(heap.subarray(start, end)).trim().split('\n').map(JSON.parse);
    };
    function resolved(entry) {
      const result = [], raw = {}, derived = {};
      for (let rarity = 0; rarity < 10; ++rarity) {
        const row = entry.rarities.find((r) => r.rarity === rarity);
        Object.assign(raw, row?.raw);
        Object.assign(derived, row?.derived);
        // Rare-tier native petal classes may have different defaults than the
        // common-tier class. Do not carry an omitted numCopies across classes.
        if (rarity === 9 && entry.id === 94 && row?.derived?.numCopies === undefined)
          delete derived.numCopies;
        result.push({ raw: { ...raw }, derived: { ...derived } });
      }
      return result;
    }
    function initialize() {
      if (!native) fail('missing native instance');
      const started = performance.now();
      const originalDefinitions = new Map();
      for (const plan of analysis.plans) {
        const records = readExport(native[plan.exported]);
        for (const record of records) {
          let raw = {};
          const tiers = [];
          for (let rarity = 0; rarity < 10; ++rarity) {
            raw = { ...raw, ...record.rarities[rarity] };
            const sample = captures.get(descriptorKey(plan.kind, record.id, rarity));
            if (!sample || sample.rows.length !== (raw.tooltip?.length || 0)) fail('utility/display attribute mismatch');
            (raw.tooltip || []).forEach((row, i) => {
              const captured = sample.rows[i];
              let label = labels.get(row[0]);
              if (!label) { label = { id: captured.id, key: keyOf(row[0]), template: captured.template, samples: new Map() }; labels.set(row[0], label); }
              if (label.id !== captured.id) fail('inconsistent localization identity');
              for (let arg = 1; arg < row.length; ++arg) label.samples.set(JSON.stringify(row[arg]), captured.template.slice((arg - 1) * 16, arg * 16));
            });
            tiers.push({ ...raw, nativeGetters: sample.getters });
          }
          originalDefinitions.set(`${plan.kind}:${record.id}`, tiers);
        }
      }
      const scratch = native.Qf(16);
      if (!scratch) fail('native argument allocation failed');
      for (const [kind, entries] of [[1, catalog.petals], [2, catalog.mobs]]) {
        for (const entry of entries) {
          const before = originalDefinitions.get(`${kind}:${entry.id}`);
          if (!before) continue; // Names without exported native definitions have no attribute panel.
          const tiers = resolved(entry);
          definitions.set(`${kind}:${entry.id}`, tiers);
          for (let rarity = 0; rarity < 10; ++rarity) {
            const changes = new Map(), base = before[rarity], next = tiers[rarity];
            const baseAttributes = attributesOf(base.tooltip);
            const rawAttributes = attributesOf(next.raw.tooltip);
            const attributes = next.derived.attributes ? { ...next.derived.attributes } : { ...rawAttributes };
            if (next.derived.attributes) {
              for (const [attrKey, rawVal] of Object.entries(rawAttributes)) {
                if (!same(rawVal, baseAttributes[attrKey]) && same(attributes[attrKey], baseAttributes[attrKey])) {
                  attributes[attrKey] = rawVal;
                }
              }
            }
            const components = new Set();
            for (const [key, ...values] of base.tooltip || []) {
              const label = labels.get(key), attribute = label.key;
              let value = attributes[attribute];
              const aliases = { health: 'health', health4: 'health', damage: 'damage', damage_range: 'damageRange', heal: 'heal',
                heal_per_second: 'healPerSecond', duration: 'durationSeconds', radius: 'radius', armor: 'armor' };
              const field = aliases[attribute];
              // A changed canonical rule wins over its untouched tooltip copy.
              const baseValue = attribute === 'health4' || values.length === 1 ? values[0] : values;
              if (field && next.derived[field] !== undefined && !same(next.derived[field], baseValue))
                value = attribute === 'health4' ? [next.derived[field], ...(Array.isArray(value) ? value : values).slice(1)] : next.derived[field];
              if (attribute === 'health_range' && next.derived.healthMin !== undefined &&
                  !same([next.derived.healthMin, next.derived.healthMax], values))
                value = [next.derived.healthMin, next.derived.healthMax];
              // Compound fields also have mechanical components in the server
              // catalog. Apply edits to those components to the original row;
              // they must not accidentally create extra tooltip rows.
              if (['poison', 'missile_poison'].includes(attribute) && values.length === 2) {
                for (const suffix of ['total', 'per_second', 'duration_seconds']) components.add(attribute + '_' + suffix);
                if (same(value, values)) {
                  value = [...values];
                  for (const [i, suffix] of ['total', 'per_second'].entries()) {
                    const component = attributes[attribute + '_' + suffix];
                    if (component !== undefined && !same(component, values[i])) value[i] = component;
                  }
                  const duration = attributes[attribute + '_duration_seconds'];
                  if (duration !== undefined && !same(duration, values[0] / values[1])) value[1] = value[0] / duration;
                }
              }
              if (policy.cancelMarkConfinement && key === 'Petal/Attribute/LockInHel') value = undefined;
              if (kind === 1 && entry.id === 104 && key === 'Petal/Attribute/Spawn' &&
                  Number.isInteger(policy.crownSummonRarity) &&
                  policy.crownSummonRarity >= 0 && policy.crownSummonRarity < rarityNames.length) {
                const targetRarity = rarityNames[policy.crownSummonRarity];
                if (Array.isArray(value) && value.length >= 3 && value[0] === 'm') {
                  value = [value[0], value[1], targetRarity];
                } else {
                  const baseArgs = Array.isArray(value) ? value : values;
                  if (Array.isArray(baseArgs)) {
                    value = baseArgs.map((arg) =>
                      Array.isArray(arg) && arg.length >= 3 && arg[0] === 'm'
                        ? [arg[0], arg[1], targetRarity]
                        : arg,
                    );
                  }
                }
              }
              const desired = value === true && values.length === 0 ? [] : Array.isArray(value) &&
                !(typeof value[0] === 'string') ? value : [value];
              if (value === undefined || value === false || value === null) changes.set(label.id, { remove: true });
              else if (!same(desired, values)) {
                if (desired.length !== values.length) fail('catalog attribute arity changed');
                desired.forEach((next, i) => {
                  bytes().set(label.template.subarray(i * 16, i * 16 + 16), scratch);
                  writeArgument(scratch, next, undefined, label, false);
                });
                changes.set(label.id, { key, before: values, values: desired });
              }
            }
            const added = [], existing = new Set((base.tooltip || []).map(([key]) => key));
            for (const [key, label] of labels) {
              if (!key.startsWith(kind === 1 ? 'Petal/' : 'Mob/') || existing.has(key) || components.has(label.key)) continue;
              const value = attributes[label.key];
              if (value === undefined || value === null || value === false) continue;
              const values = value === true && label.template.length === 0 ? []
                : Array.isArray(value) && typeof value[0] !== 'string' ? value : [value];
              if (values.length * 16 !== label.template.length) fail('catalog attribute arity changed');
              const pointer = native.Qf(8 + label.template.length);
              if (!pointer) fail('native argument allocation failed');
              bytes().set(label.template, pointer + 8);
              view().setUint32(pointer, pointer + 8, true);
              view().setUint32(pointer + 4, values.length, true);
              values.forEach((next, i) => writeArgument(pointer + 8 + i * 16, next, undefined, label, false));
              added.push({ id: label.id, pointer });
            }
            if (added.length) additions.set(descriptorKey(kind, entry.id, rarity), added);
            if (changes.size) actions.set(descriptorKey(kind, entry.id, rarity), changes);
          }
        }
      }
      native.Pf(scratch);
      learning = false;
      active = undefined;
      const installed = new Set();
      for (const descriptor of descriptors.values()) {
        const plan = analysis.plans.find((p) => p.kind === descriptor.kind), tiers = definitions.get(`${descriptor.kind}:${descriptor.id}`);
        if (!tiers) continue;
        const hasAttributes = tiers.some((_, rarity) => actions.has(descriptorKey(descriptor.kind, descriptor.id, rarity)) ||
          additions.has(descriptorKey(descriptor.kind, descriptor.id, rarity)));
        const hasGetters = plan.getters.some(({ field }) => tiers.some((tier, rarity) => tier.derived[field] !== undefined &&
          !same(tier.derived[field], originalDefinitions.get(`${descriptor.kind}:${descriptor.id}`)[rarity].nativeGetters[field])));
        const tooltipKey = `${descriptor.vtable}:${plan.tooltipOffset}`;
        if ((hasAttributes || hasGetters) && !installed.has(tooltipKey)) {
          installed.add(tooltipKey);
          wrap(descriptor.vtable, plan.tooltipOffset, plan.tooltipType, (original, ...args) => {
            const saved = active, object = args[1];
            active = { kind: descriptor.kind, id: bytes()[object + 4], rarity: bytes()[object + 5], nativeValues: true };
            try {
              const result = original(...args);
              const added = additions.get(descriptorKey(active.kind, active.id, active.rarity));
              for (const attribute of added || []) native['__catalog_attribute_' + descriptor.kind](args[0], attribute.id, attribute.pointer);
              return result;
            } finally { active = saved; }
          });
        }
        for (const getter of plan.getters) {
          const field = getter.field;
          const base = originalDefinitions.get(`${descriptor.kind}:${descriptor.id}`);
          for (const tier of tiers) {
            const value = tier.derived[field];
            if (value !== undefined && (!(Number.isFinite(value) && value >= 0) || (field === 'numCopies' && !Number.isInteger(value))))
              fail('invalid catalog getter');
          }
          if (!tiers.some((tier, rarity) => tier.derived[field] !== undefined && !same(tier.derived[field], base[rarity].nativeGetters[field]))) continue;
          const getterKey = `${descriptor.vtable}:${getter.offset}`;
          if (installed.has(getterKey)) continue;
          installed.add(getterKey);
          wrap(descriptor.vtable, getter.offset, getter.type, (original, object) => {
            const current = original(object), rarity = bytes()[object + 5], identity = `${descriptor.kind}:${bytes()[object + 4]}`;
            // Native attributes can depend on timing/Mana getters. Build their
            // original baseline before applying the catalog row once; otherwise
            // simultaneous getter and attribute edits would multiply twice.
            if (active?.nativeValues && active.kind === descriptor.kind && active.id === bytes()[object + 4] && active.rarity === rarity)
              return current;
            const next = definitions.get(identity)?.[rarity]?.derived[field];
            const before = originalDefinitions.get(identity)?.[rarity]?.nativeGetters[field];
            if (next === undefined || same(next, before)) return current;
            return field === 'numCopies' ? Math.max(0, current + next - (before || 0)) : before ? current * next / before : next;
          });
        }
      }
      for (const plan of analysis.plans) bytes()[plan.cache] = 0;
      captures.clear();
      const audit = Object.freeze({ status: 'ready', descriptors: new Set(Array.from(descriptors.values(), (d) => `${d.kind}:${d.id}`)).size,
        classes: descriptors.size,
        changedTiers: new Set([...actions.keys(), ...additions.keys()]).size,
        initializationMs: performance.now() - started,
        bindings: Object.freeze(Array.from(descriptors.values(), (entry) => Object.freeze({ ...entry,
          tooltipOffset: analysis.plans.find((p) => p.kind === entry.kind).tooltipOffset,
          collector: analysis.plans.find((p) => p.kind === entry.kind).collector,
        }))),
      });
      Object.defineProperty(window, '__worldCatalog', { value: audit, configurable: true });
    }
    return {
      prepare(wasm, imports) {
        analysis = instrument(wasm, policy);
        const original = imports.a.a;
        const wrapped = { ...imports, a: { ...imports.a, a: (selector, a, b) => {
          if (selector === 0x70000030) {
            window.__worldRefreshGuildState?.();
            return window.__worldGuildOfficerCanLeave ? 1 : 0;
          }
          if (selector >= 0x70000000 && selector <= 0x7000002f) return callback(selector, a, b) ?? original(selector, a, b);
          return original(selector, a, b);
        } } };
        return { bytes: analysis.bytes, imports: wrapped };
      },
      bind(instance) {
        native = instance.exports;
        delete analysis.bytes;
        memory = Object.values(native).find((entry) => entry instanceof WebAssembly.Memory);
        table = Object.values(native).find((entry) => entry instanceof WebAssembly.Table);
        if (!memory || !table) fail('missing native resources');
        const previous = runtime.onRuntimeInitialized;
        runtime.onRuntimeInitialized = function (...args) {
          initialize();
          return previous?.apply(this, args);
        };
      },
    };
  }
  window.__worldInstallCatalog = function (runtime) {
    if (runtime.instantiateWasm) return;
    runtime.instantiateWasm = function (imports, receiveInstance) {
      const adapter = createAdapter(runtime, window.__worldPolicy);
      const url = typeof runtime.locateFile === 'function' ? runtime.locateFile('client.wasm') : '/client.wasm';
      const fetchBytes = async () => {
        const response = await window.fetch(url, { credentials: 'same-origin' });
        if (!response.ok) throw new Error(`Failed to fetch client.wasm (${response.status})`);
        return new Uint8Array(await response.arrayBuffer());
      };
      const load = async () => {
        if (!adapter && typeof WebAssembly.instantiateStreaming === 'function') {
          try {
            const response = await window.fetch(url, { credentials: 'same-origin' });
            if (!response.ok) throw new Error(`Failed to fetch client.wasm (${response.status})`);
            const result = await WebAssembly.instantiateStreaming(response, imports);
            receiveInstance(result.instance);
            return;
          } catch {}
        }
        let bytes;
        try { bytes = await fetchBytes(); } catch { bytes = await fetchBytes(); }
        const prepared = adapter ? adapter.prepare(bytes, imports) : { bytes, imports };
        const result = await WebAssembly.instantiate(prepared.bytes, prepared.imports);
        adapter?.bind(result.instance);
        receiveInstance(result.instance);
      };
      load().catch((error) => runtime.onAbort?.(error));
      return {};
    };
  };
})();

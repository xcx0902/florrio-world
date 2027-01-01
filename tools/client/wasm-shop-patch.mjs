// Surgical, auditable build-time patch for client.wasm (build 52618cae) enabling:
//   1. Custom shop discounts 1%..99% (wire codes 101..199 alongside vanilla 0..3).
//   2. Per-(petal, rarity) exact Star price overrides via exported global
//      `__world_shop_table_ptr` pointing to a u32[119 * 10] table allocated by local.js
//      covering Common(0)..Unique(9)
//      (0 = fallback to rarityBase * petalMult, 0xFFFFFFFF = explicitly disabled,
//       1..0xFFFFFFFE = exact base Star price for that (petal, rarity) pair).
//
// All existing function, global, memory, table, and data indices remain unchanged:
// two tiny helper functions and one mutable i32 global are appended at the end.
import { createHash } from 'node:crypto';

export const ORIGINAL_WASM_SHA256 =
  '049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42';

const FN_INIT_PETAL_PRICES = 429;
const TYPE_I32_I32_TO_I64 = 160;
const TYPE_I32_TO_F64 = 75;
const RARITY_BASE_ADDR = 444272;
const PETAL_PRICE_BASE_ADDR = 5716272;

const sha256 = (bytes) => createHash('sha256').update(bytes).digest('hex');

function uleb(value) {
  const out = [];
  let v = value >>> 0;
  do {
    let b = v & 0x7f;
    v >>>= 7;
    if (v) b |= 0x80;
    out.push(b);
  } while (v);
  return Buffer.from(out);
}

function sleb(value) {
  const out = [];
  let v = BigInt(value);
  for (;;) {
    const b = Number(v & 0x7fn);
    v >>= 7n;
    if ((v === 0n && (b & 0x40) === 0) || (v === -1n && (b & 0x40) !== 0)) {
      out.push(b);
      return Buffer.from(out);
    }
    out.push(b | 0x80);
  }
}

function f64Const(value) {
  const buf = Buffer.alloc(9);
  buf[0] = 0x44;
  buf.writeDoubleLE(value, 1);
  return buf;
}

function readUleb(bytes, cursor) {
  let result = 0;
  let shift = 0;
  for (;;) {
    const byte = bytes[cursor.i++];
    result += (byte & 0x7f) * 2 ** shift;
    if ((byte & 0x80) === 0) return result;
    shift += 7;
  }
}

function skipLimits(bytes, cursor) {
  const flags = bytes[cursor.i++];
  readUleb(bytes, cursor);
  if (flags & 1) readUleb(bytes, cursor);
}

function countImportedFunctions(importBody) {
  const cursor = { i: 0 };
  const count = readUleb(importBody, cursor);
  let funcs = 0;
  for (let idx = 0; idx < count; ++idx) {
    const modLen = readUleb(importBody, cursor);
    cursor.i += modLen;
    const nameLen = readUleb(importBody, cursor);
    cursor.i += nameLen;
    const kind = importBody[cursor.i++];
    if (kind === 0) {
      readUleb(importBody, cursor);
      ++funcs;
    } else if (kind === 1) {
      cursor.i += 1;
      skipLimits(importBody, cursor);
    } else if (kind === 2) {
      skipLimits(importBody, cursor);
    } else if (kind === 3) {
      cursor.i += 2;
    } else {
      throw new Error(`Unexpected WASM import kind ${kind}`);
    }
  }
  return funcs;
}

function replaceOnce(body, patternHex, replacement, label) {
  const pat = Buffer.from(patternHex, 'hex');
  const first = body.indexOf(pat);
  if (first < 0) {
    throw new Error(`WASM shop patch pattern not found: ${label}`);
  }
  if (body.indexOf(pat, first + 1) >= 0) {
    throw new Error(`WASM shop patch pattern not unique: ${label}`);
  }
  return Buffer.concat([body.subarray(0, first), replacement, body.subarray(first + pat.length)]);
}

// Build helper 1: (param 0: desc i32, param 1: discount i32) -> i64
// Locals:
//   2: type (i32), 3: rarity (i32), 4: raw (i32), 5: pct (i32), 6: table_ptr (i32)
//   7: base (i64)
//   8: fval (f64)
function buildShopPriceHelper(globalTableIdx) {
  const parts = [
    // Local declarations: 3 groups -> (5 x i32), (1 x i64), (1 x f64)
    Buffer.from([0x03, 0x05, 0x7f, 0x01, 0x7e, 0x01, 0x7c]),
    // call FN_INIT_PETAL_PRICES
    Buffer.from([0x10]), uleb(FN_INIT_PETAL_PRICES),
    // local 2 (type) = desc & 0xff
    Buffer.from([0x20, 0x00, 0x41]), sleb(255), Buffer.from([0x71, 0x21, 0x02]),
    // local 3 (rarity) = (desc >> 8) & 0xff
    Buffer.from([0x20, 0x00, 0x41, 0x08, 0x76, 0x41]), sleb(255), Buffer.from([0x71, 0x21, 0x03]),

    // block $have_base (depth 0 inside block)
    Buffer.from([0x02, 0x40]),
      // if (table_ptr != 0 && type <= 118 && rarity <=_u 9)
      Buffer.from([0x23]), uleb(globalTableIdx), Buffer.from([0x22, 0x06, 0x41, 0x00, 0x47]),
      Buffer.from([0x20, 0x02, 0x41]), sleb(118), Buffer.from([0x4d, 0x71]),
      Buffer.from([0x20, 0x03, 0x41, 0x09, 0x4d, 0x71]),
      Buffer.from([0x04, 0x40]), // if (depth 1 -> $have_base)
        // raw = i32.load(table_ptr + (((type * 10) + rarity) << 2))
        Buffer.from([0x20, 0x06, 0x20, 0x02, 0x41, 0x0a, 0x6c, 0x20, 0x03, 0x6a, 0x41, 0x02, 0x74, 0x6a, 0x28, 0x02, 0x00, 0x22, 0x04]),
        // if (raw == -1) return 0
        Buffer.from([0x41, 0x7f, 0x46, 0x04, 0x40, 0x42, 0x00, 0x0f, 0x0b]),
        // if (raw != 0) { base = i64.extend_i32_u(raw); br $have_base (depth 2); }
        Buffer.from([0x20, 0x04, 0x41, 0x00, 0x47, 0x04, 0x40, 0x20, 0x04, 0xad, 0x21, 0x07, 0x0c, 0x02, 0x0b]),
      Buffer.from([0x0b]), // end if table lookup

      // Fallback: original floor(f64[444272 + rarity*8] * f32[5716272 + type*40])
      Buffer.from([0x02, 0x7e]), // block (result i64)
        Buffer.from([0x20, 0x03, 0x41, 0x03, 0x74, 0x41]), sleb(RARITY_BASE_ADDR), Buffer.from([0x6a, 0x2b, 0x03, 0x00]),
        Buffer.from([0x20, 0x02, 0x41, 0x28, 0x6c, 0x41]), sleb(PETAL_PRICE_BASE_ADDR), Buffer.from([0x6a, 0x2a, 0x02, 0x00]),
        Buffer.from([0xbb, 0xa2, 0x99, 0x22, 0x08]), // f64.promote_f32; f64.mul; f64.floor; local.tee 8
        // if (fval < 9223372036854775808.0) br 1 (i64.trunc_f64_s(fval))
        Buffer.from([0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x43, 0x63, 0x04, 0x40, 0x20, 0x08, 0xb0, 0x0c, 0x01, 0x0b]),
        // else INT64_MIN
        Buffer.from([0x42, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x7f]),
      Buffer.from([0x0b]), // end block -> i64 on stack
      // clamp < 0 to 0: select(0, base, base < 0)
      Buffer.from([0x22, 0x07, 0x42, 0x00, 0x20, 0x07, 0x42, 0x00, 0x55, 0x1b, 0x21, 0x07]),
    Buffer.from([0x0b]), // end block $have_base

    // if (base == 0) return 0
    Buffer.from([0x20, 0x07, 0x50, 0x04, 0x40, 0x42, 0x00, 0x0f, 0x0b]),

    // Decode discount code (local 1) into pct (local 5)
    // 1 -> 10, 2 -> 20, 3 -> 50, 101..199 -> discount - 100, else 0
    Buffer.from([0x41, 0x00, 0x21, 0x05]),
    Buffer.from([0x20, 0x01, 0x41, 0x01, 0x46, 0x04, 0x40, 0x41, 0x0a, 0x21, 0x05, 0x05]),
      Buffer.from([0x20, 0x01, 0x41, 0x02, 0x46, 0x04, 0x40, 0x41, 0x14, 0x21, 0x05, 0x05]),
        Buffer.from([0x20, 0x01, 0x41, 0x03, 0x46, 0x04, 0x40, 0x41, 0x32, 0x21, 0x05, 0x05]),
          // if ((discount - 101) <=_u 98) pct = discount - 100
          Buffer.from([0x20, 0x01, 0x41]), sleb(101), Buffer.from([0x6b, 0x41]), sleb(98), Buffer.from([0x4d, 0x04, 0x40]),
            Buffer.from([0x20, 0x01, 0x41]), sleb(100), Buffer.from([0x6b, 0x21, 0x05]),
          Buffer.from([0x0b]),
        Buffer.from([0x0b]),
      Buffer.from([0x0b]),
    Buffer.from([0x0b]),

    // if (pct > 0): base = (base * (100 - pct)) / 100; if (base == 0) base = 1;
    Buffer.from([0x20, 0x05, 0x41, 0x00, 0x4b, 0x04, 0x40]),
      Buffer.from([0x20, 0x07, 0x41]), sleb(100), Buffer.from([0x20, 0x05, 0x6b, 0xad, 0x7e, 0x42]), sleb(100), Buffer.from([0x80, 0x22, 0x07]),
      Buffer.from([0x50, 0x04, 0x40, 0x42, 0x01, 0x21, 0x07, 0x0b]),
    Buffer.from([0x0b]),

    // return local 7
    Buffer.from([0x20, 0x07, 0x0b]),
  ];
  return Buffer.concat(parts);
}

// Build helper 2: (param 0: discount i32) -> f64
function buildShopDiscountPctHelper() {
  return Buffer.concat([
    Buffer.from([0x00]), // 0 locals
    Buffer.from([0x20, 0x00, 0x41, 0x01, 0x46, 0x04, 0x40]), f64Const(10.0), Buffer.from([0x0f, 0x0b]),
    Buffer.from([0x20, 0x00, 0x41, 0x02, 0x46, 0x04, 0x40]), f64Const(20.0), Buffer.from([0x0f, 0x0b]),
    Buffer.from([0x20, 0x00, 0x41, 0x03, 0x46, 0x04, 0x40]), f64Const(50.0), Buffer.from([0x0f, 0x0b]),
    // if ((discount - 101) <=_u 98) return f64.convert_i32_u(discount - 100)
    Buffer.from([0x20, 0x00, 0x41]), sleb(101), Buffer.from([0x6b, 0x41]), sleb(98), Buffer.from([0x4d, 0x04, 0x40]),
      Buffer.from([0x20, 0x00, 0x41]), sleb(100), Buffer.from([0x6b, 0xb8, 0x0f]),
    Buffer.from([0x0b]),
    f64Const(0.0),
    Buffer.from([0x0b]),
  ]);
}

export function patchShopPricingWasm(originalBytes) {
  const bytes = Buffer.isBuffer(originalBytes) ? originalBytes : Buffer.from(originalBytes);
  const originalHash = sha256(bytes);
  if (originalHash !== ORIGINAL_WASM_SHA256) {
    throw new Error(`Unsupported client.wasm build: ${originalHash}`);
  }
  const sections = [];
  const cursor = { i: 8 };
  while (cursor.i < bytes.length) {
    const start = cursor.i;
    const id = bytes[cursor.i++];
    const size = readUleb(bytes, cursor);
    const body = bytes.subarray(cursor.i, cursor.i + size);
    cursor.i += size;
    sections.push({ id, body, whole: bytes.subarray(start, cursor.i) });
  }

  const importSection = sections.find((s) => s.id === 2);
  const funcSection = sections.find((s) => s.id === 3);
  const globalSection = sections.find((s) => s.id === 6);
  const exportSection = sections.find((s) => s.id === 7);
  const codeSection = sections.find((s) => s.id === 10);
  if (!importSection || !funcSection || !globalSection || !exportSection || !codeSection) {
    throw new Error('Missing expected WASM sections');
  }

  const importedFuncs = countImportedFunctions(importSection.body);
  const fc = { i: 0 };
  const definedFuncs = readUleb(funcSection.body, fc);
  const fnShopPrice = importedFuncs + definedFuncs;
  const fnShopDiscountPct = fnShopPrice + 1;

  const gc = { i: 0 };
  const definedGlobals = readUleb(globalSection.body, gc);
  const globalShopTable = definedGlobals;

  // 1. Function section: append 2 helpers (no existing indices shift)
  const newFuncBody = Buffer.concat([
    uleb(definedFuncs + 2),
    funcSection.body.subarray(fc.i),
    uleb(TYPE_I32_I32_TO_I64),
    uleb(TYPE_I32_TO_F64),
  ]);

  // 2. Global section: append 1 mutable i32 global initialized to 0
  const newGlobalBody = Buffer.concat([
    uleb(definedGlobals + 1),
    globalSection.body.subarray(gc.i),
    Buffer.from([0x7f, 0x01, 0x41, 0x00, 0x0b]),
  ]);

  // 3. Export section: append __world_shop_table_ptr (global), __world_shop_price, __world_shop_discount_pct
  const ec = { i: 0 };
  const exportCount = readUleb(exportSection.body, ec);
  const makeExport = (name, kind, idx) => {
    const nb = Buffer.from(name, 'utf8');
    return Buffer.concat([uleb(nb.length), nb, Buffer.from([kind]), uleb(idx)]);
  };
  const newExportBody = Buffer.concat([
    uleb(exportCount + 3),
    exportSection.body.subarray(ec.i),
    makeExport('__world_shop_table_ptr', 3, globalShopTable),
    makeExport('__world_shop_price', 0, fnShopPrice),
    makeExport('__world_shop_discount_pct', 0, fnShopDiscountPct),
  ]);

  // 4. Code section: patch 5 exact sites across f2092, f3969, f1036 and append 2 helpers
  const cc = { i: 0 };
  const bodyCount = readUleb(codeSection.body, cc);
  if (bodyCount !== definedFuncs) {
    throw new Error(`WASM function/code count mismatch: ${definedFuncs} vs ${bodyCount}`);
  }
  const bodies = [];
  for (let idx = 0; idx < bodyCount; ++idx) {
    const bsz = readUleb(codeSection.body, cc);
    bodies.push(codeSection.body.subarray(cc.i, cc.i + bsz));
    cc.i += bsz;
  }

  const callPrice = Buffer.concat([Buffer.from([0x10]), uleb(fnShopPrice)]);
  const callPct = Buffer.concat([Buffer.from([0x10]), uleb(fnShopDiscountPct)]);

  // Site 1: f2092 (Shop button price text)
  const idx2092 = 2092 - importedFuncs;
  bodies[idx2092] = replaceOnce(
    bodies[idx2092],
    '10ad0310ad03027e200341057641f80f7141f08e1b6a2b0300200341ff017141286c41b0f2dc026a2a0200bba222089944000000000000e0436304402008b00c010b428080808080808080807f0b2201420020014200551b21010240024002400240200441016b0e03000102030b200142097e420a8021010c020b200142028642058021010c010b200142018821010b',
    Buffer.concat([Buffer.from([0x20, 0x03, 0x20, 0x04]), callPrice, Buffer.from([0x21, 0x01])]),
    'f2092-shop-button-price',
  );

  // Site 2: f3969 (Shop purchase confirmation price)
  const idx3969 = 3969 - importedFuncs;
  bodies[idx3969] = replaceOnce(
    bodies[idx3969],
    '10ad0310ad03027e200441057641f80f7141f08e1b6a2b0300200441ff017141286c41b0f2dc026a2a0200bba2229f029944000000000000e043630440209f02b00c010b428080808080808080807f0b22a802420020a8024200551b21a9020240024002400240200341016b0e03000102030b20a90242097e420a8021a9020c020b20a90242028642058021a9020c010b20a90242018821a9020b',
    Buffer.concat([Buffer.from([0x20, 0x04, 0x20, 0x03]), callPrice, Buffer.from([0x21, 0xa9, 0x02])]),
    'f3969-shop-confirm-price',
  );

  // Sites 3, 4, 5: f1036 (Shop card UI: discount ribbon, price>0 guard, stars>=price check)
  const idx1036 = 1036 - importedFuncs;
  bodies[idx1036] = replaceOnce(
    bodies[idx1036],
    '10ad0310ad03027e200441057641f80f7141f08e1b6a2b03002224200441ff017141286c41b0f2dc026a22042a0200bba222269944000000000000e0436304402026b00c010b428080808080808080807f0b2223420020234200551b21230240024002400240200541016b0e03000102030b202342097e420a8021230c020b202342028642058021230c010b202342018821230b10ad0310ad032002430000803f2023a7b2027e202420042a0200bba222249944000000000000e0436304402024b00c010b428080808080808080807f0b2223420020234200551ba7b29593430000c84294bb390310',
    Buffer.concat([Buffer.from([0x20, 0x02, 0x20, 0x05]), callPct, Buffer.from([0x39, 0x03, 0x10])]),
    'f1036-shop-discount-ribbon',
  );
  bodies[idx1036] = replaceOnce(
    bodies[idx1036],
    '10ad0310ad03027e200441057641f80f7141f08e1b6a2b0300200441ff017141286c41b0f2dc026a2a0200bba222249944000000000000e0436304402024b00c010b428080808080808080807f0b2223420020234200551b21230240024002400240200541016b0e03000102030b202342097e420a8021230c020b202342028642058021230c010b202342018821230b',
    Buffer.concat([Buffer.from([0x20, 0x04, 0x20, 0x05]), callPrice, Buffer.from([0x21, 0x23])]),
    'f1036-shop-purchasable-guard',
  );
  bodies[idx1036] = replaceOnce(
    bodies[idx1036],
    '10ad0310ad03027e200541057641f80f7141f08e1b6a2b0300200541ff0171220a41286c41b0f2dc026a2a0200bba222249944000000000000e0436304402024b00c010b428080808080808080807f0b2223420020234200551b21230240024002400240200841016b0e03000102030b202342097e420a8021230c020b202342028642058021230c010b202342018821230b',
    Buffer.concat([
      // Preserve local 10 = desc & 0xff used by downstream buy click handler
      Buffer.from([0x20, 0x05, 0x41]), sleb(255), Buffer.from([0x71, 0x21, 0x0a]),
      Buffer.from([0x20, 0x05, 0x20, 0x08]), callPrice, Buffer.from([0x21, 0x23]),
    ]),
    'f1036-shop-affordability-check',
  );

  bodies.push(buildShopPriceHelper(globalShopTable));
  bodies.push(buildShopDiscountPctHelper());

  const newCodeChunks = [uleb(bodies.length)];
  for (const b of bodies) {
    newCodeChunks.push(uleb(b.length), b);
  }
  const newCodeBody = Buffer.concat(newCodeChunks);

  const encodeSection = (id, body) => Buffer.concat([Buffer.from([id]), uleb(body.length), body]);
  const outputChunks = [bytes.subarray(0, 8)];
  for (const s of sections) {
    if (s.id === 3) outputChunks.push(encodeSection(3, newFuncBody));
    else if (s.id === 6) outputChunks.push(encodeSection(6, newGlobalBody));
    else if (s.id === 7) outputChunks.push(encodeSection(7, newExportBody));
    else if (s.id === 10) outputChunks.push(encodeSection(10, newCodeBody));
    else outputChunks.push(s.whole);
  }
  const patched = Buffer.concat(outputChunks);
  return {
    wasm: patched,
    originalSha256: originalHash,
    sha256: sha256(patched),
    bytes: patched.length,
    edits: [
      'f2092-shop-button-price',
      'f3969-shop-confirm-price',
      'f1036-shop-discount-ribbon',
      'f1036-shop-purchasable-guard',
      'f1036-shop-affordability-check',
    ],
  };
}

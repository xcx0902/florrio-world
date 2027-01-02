#pragma once
#include "renderer/icon.hpp"

namespace renderer::mob {
enum class layer { backdrop, body };

// 每筆 32 位元組，重疊寫入四次，末三個位元組保持不變。
INLINE void clearslot(U32 p, U32 first, U32 second, U32 third, U32 last) {
    store<U64>(p, first, 0);
    store<U64>(p, second, 0);
    store<U64>(p, third, 0);
    store<U64>(p, last, 0);
}

// 兩種尾端寫入次序不同。
template<layer layer>
INLINE bool initlayercache() {
    constexpr U32 base = layer == layer::body ? 5583712u : 5583312u;
    constexpr U32 ready = layer == layer::body ? 5586432u : 5583696u;
    if (load<U8>(ready, 0)) return false;
    for (U32 i = 0; i < 10; ++i) {
        if (i == 0 || i == 4 || i == 5 || i == 9)
            clearslot(base + i * 32, 21, 16, 8, 0);
        else
            clearslot(base + i * 32, 0, 8, 16, 21);
    }
    clearslot(base + 10 * 32, 21, 16, 0, 8);
    if constexpr (layer == layer::backdrop) {
        clearslot(base + 11 * 32, 16, 8, 0, 21);
    } else {
        for (U32 i = 11; i < 16; ++i) clearslot(base + i * 32, 16, 0, 21, 8);
        clearslot(base + 16 * 32, 16, 8, 21, 0);
        clearslot(base + 17 * 32, 21, 16, 0, 8);
        for (U32 i = 18; i < 20; ++i) clearslot(base + i * 32, 16, 0, 21, 8);
        for (U32 i = 20; i < 85; ++i) clearslot(base + i * 32, 21, 16, 8, 0);
    }
    store<U8>(ready, 0, 1);
    return true;
}

INLINE U32 preparebackdrop(U32 frame, U32 icon, U32 canvas) {
    initlayercache<layer::backdrop>();
    U32 tier = load<U8>(icon, 5);
    U32 blue = 255, green = 255, red = 255;
    if (tier <= 9) {
        blue = load<U8>(4559552 + tier, 0);
        green = load<U8>(4559542 + tier, 0);
        red = load<U8>(4559532 + tier, 0);
    }
    store<U8>(frame, 234, blue);
    store<U8>(frame, 233, green);
    store<U8>(frame, 232, red);
    if (!load<U8>(icon, 4)) {
        store<U8>(frame, 234, 255);
        store<U16>(frame, 232, 65535);
        tier = 10;
    } else if (load<U8>(canvas, 192)) {
        store<U8>(frame, 234, 119);
        store<U16>(frame, 232, 30583);
        tier = 11;
    }
    store<U32>(frame, 208, frame + 232);
    return tier;
}

INLINE U32 preparebody(U32 frame, U32 icon) {
    const U32 spec = mobdefinition(load<U8>(icon, 4));
    store<U32>(frame, 872, spec);
    if (!spec) return invalid;
    U32 kind = load<U8>(icon, 4);
    if (!kind || !load<U32>(spec, 144)) return invalid;
    if (initlayercache<layer::body>()) {
        kind = load<U8>(icon, 4);
    }
    // 從定義的偏移 144 取得工廠，再呼叫虛表偏移 44 的繪製方法。
    store<U32>(frame, 212, icon);
    store<U32>(frame, 208, frame + 872);
    return kind;
}

template<layer layer>
INLINE void paintlayer(U32 frame, U32 canvas) {
    if constexpr (layer == layer::body) drawmobbody(frame + 208, canvas);
    else drawmobplate(frame + 208, canvas);
}

INLINE void restorelayer(U32 canvas, U32 saved) {
    const U32 restored = copymemory(canvas, saved, 178);
    beginpath(load<U32>(restored, 228));
    restorecanvas(load<U32>(restored, 228));
}

template<layer layer>
INLINE void drawdirect(U32 frame, U32 canvas) {
    savecanvas(load<U32>(canvas, 228));
    const U32 saved = copymemory((frame + 624u) | 4u, canvas, 184);
    store<U8>(canvas, 48, 1);
    // 兩次單位轉換都會影響帶符號的零與非數值。
    const F32 y = load<F32>(canvas, 20);
    const F32 b = load<F32>(canvas, 4);
    const F32 b0 = b * 0.0f;
    const F32 d = load<F32>(canvas, 12);
    const F32 d0 = d * 0.0f;
    const F32 ty = y + (b0 + d0);
    const F32 y0 = y * 0.0f;
    const F32 by = y0 + (b + d0);
    const F32 by0 = by * 0.0f;
    const F32 dy = y0 + (b0 + d);
    const F32 dy0 = dy * 0.0f;
    store<F32>(canvas, 20, ty + (by0 + dy0));
    const F32 x = load<F32>(canvas, 16);
    const F32 a = load<F32>(canvas, 0);
    const F32 a0 = a * 0.0f;
    const F32 c = load<F32>(canvas, 8);
    const F32 c0 = c * 0.0f;
    const F32 tx = x + (a0 + c0);
    const F32 x0 = x * 0.0f;
    const F32 ax = x0 + (a + c0);
    const F32 ax0 = ax * 0.0f;
    const F32 cx = x0 + (a0 + c);
    const F32 cx0 = cx * 0.0f;
    store<F32>(canvas, 16, tx + (ax0 + cx0));
    const F32 ty0 = ty * 0.0f;
    store<F32>(canvas, 12, ty0 + (by * -0.0f + dy));
    const F32 tx0 = tx * 0.0f;
    store<F32>(canvas, 8, tx0 + (ax * -0.0f + cx));
    store<F32>(canvas, 4, ty0 + (by + dy0));
    store<F32>(canvas, 0, tx0 + (ax + cx0));
    paintlayer<layer>(frame, canvas);
    restorelayer(canvas, saved);
}

INLINE U32 cacheextent(U32 high, U32 low, F32 scale) {
    const F32 edge = load<F32>(high, 0);
    const F32 pixels = __builtin_ceilf((edge - load<F32>(low, 0)) * scale);
    const U32 size = __builtin_fabsf(pixels) < 2147483648.0f
        ? U32(__builtin_wasm_trunc_s_i32_f32(pixels)) : 2147483648u;
    return S32(size) > 1 ? size : 1u;
}

INLINE void setcachetransform(U32 frame, U32 left, U32 top) {
    const F32 y = load<F32>(frame, 644);
    const F32 b = load<F32>(frame, 628);
    const F32 b0 = b * 0.0f;
    const F32 d = load<F32>(frame, 636);
    const F32 d0 = d * 0.0f;
    const F32 ty = y + (b0 + d0);
    const F32 y0 = y * 0.0f;
    const F32 scale = load<F32>(frame, 856);
    const F32 by = y0 + (b * scale + d0);
    const F32 dx = -load<F32>(left, 0);
    const F32 yshift = by * dx;
    const F32 dy = y0 + (b0 + scale * d);
    const F32 originy = load<F32>(top, 0);
    store<F32>(frame, 644, ty + (yshift - dy * originy));
    store<U8>(frame, 672, 1);
    const F32 x = load<F32>(frame, 640);
    const F32 a = load<F32>(frame, 624);
    const F32 a0 = a * 0.0f;
    const F32 c = load<F32>(frame, 632);
    const F32 c0 = c * 0.0f;
    const F32 tx = x + (a0 + c0);
    const F32 x0 = x * 0.0f;
    const F32 ax = x0 + (a * scale + c0);
    const F32 xshift = ax * dx;
    const F32 cx = x0 + (a0 + scale * c);
    store<F32>(frame, 640, tx + (xshift - originy * cx));
    const F32 ty0 = ty * 0.0f;
    store<F32>(frame, 636, ty0 + (by * 0.0f + dy));
    const F32 tx0 = tx * 0.0f;
    store<F32>(frame, 632, tx0 + (ax * 0.0f + cx));
    store<F32>(frame, 628, ty0 + (by + dy * 0.0f));
    store<F32>(frame, 624, tx0 + (ax + cx * 0.0f));
}

template<layer layer>
INLINE U32 fillcache(U32 frame, U32 slot, U32 left, U32 top, U32 right, U32 bottom, F64 resolution) {
    const F32 scale = F32(resolution);
    store<F32>(frame, 856, scale);
    const U32 height = cacheextent(bottom, top, scale);
    const U32 width = cacheextent(right, left, scale);
    const U32 canvas = frame + 624;
    newcanvas(canvas, width, height);
    resetcanvas(canvas);
    store<U8>(frame, 816, load<U8>(frame, 860));
    savecanvas(load<U32>(frame, 852));
    const U32 saved = copymemory((frame + 432u) | 4u, canvas, 184);
    setcachetransform(frame, left, top);
    paintlayer<layer>(frame, canvas);
    copymemory(canvas, saved, 178);
    beginpath(load<U32>(frame, 852));
    restorecanvas(load<U32>(frame, 852));
    browserhooks532(slot, canvas);
    const U32 entries = load<U32>(slot, 8);
    return entries + load<U32>(slot, 0) * 240u - 240u;
}

INLINE bool scratchlinked(U32 frame) {
    return load<U32>(frame, 820) || load<U32>(frame, 824) ||
           load<U32>(activehead, 0) == frame + 624;
}
}

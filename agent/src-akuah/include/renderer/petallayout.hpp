#pragma once
#include "renderer/icon.hpp"

namespace renderer::petal {
// 繪製回呼與暫存矩陣共用 688 位元組的堆疊空間。
// 繪製後可能需要重新讀取數量、畫布及種類。
inline void rotatepart(U32 canvas, F64 angle) {
    store<U8>(canvas, 48, 1);
    const F32 x = load<F32>(canvas, 16);
    const F32 a = load<F32>(canvas, 0), c = load<F32>(canvas, 8);
    store<F32>(canvas, 16, x + (a * 0.0f + c * 0.0f));
    const F32 y = load<F32>(canvas, 20);
    const F32 b = load<F32>(canvas, 4), d = load<F32>(canvas, 12);
    store<F32>(canvas, 20, y + (b * 0.0f + d * 0.0f));
    const F32 yzero = y * 0.0f;
    const F32 cosine = F32(trigcosine(angle));
    const F32 dcos = d * cosine;
    const F32 sine = F32(trigsine(angle));
    store<F32>(canvas, 12, yzero + (dcos - b * sine));
    const F32 xzero = x * 0.0f;
    store<F32>(canvas, 8, xzero + (c * cosine - a * sine));
    store<F32>(canvas, 4, yzero + (b * cosine + d * sine));
    store<F32>(canvas, 0, xzero + (a * cosine + c * sine));
}

// 環形與橫排先平移，扇形則繞共用原點旋轉。

inline void positionpart(U32 frame, U32 canvas, U32 index, U32 count, bool ring, F32 radius) {
    store<U64>(frame, 192, load<U64>(canvas, 8));
    store<U64>(frame, 200, load<U64>(canvas, 16));
    store<U64>(frame, 184, load<U64>(canvas, 0));
    store<U8>(canvas, 48, 1);
    const F32 x = load<F32>(canvas, 16), xzero = x * 0.0f;
    const F32 a = load<F32>(canvas, 0), c = load<F32>(canvas, 8), czero = c * 0.0f;
    store<F32>(canvas, 0, xzero + (a + czero));
    store<F32>(canvas, 8, xzero + (c + a * 0.0f));
    const F32 y = load<F32>(canvas, 20), yzero = y * 0.0f;
    const F32 b = load<F32>(canvas, 4), d = load<F32>(canvas, 12), dzero = d * 0.0f;
    store<F32>(canvas, 4, yzero + (b + dzero));
    store<F32>(canvas, 12, yzero + (d + b * 0.0f));

    if (ring) {
        const F64 phase = F64(index) * __builtin_bit_cast(F64, 4618760256179416344ull);
        const F32 angle = F32(phase / F64(count));
        const F32 sine = sinef(angle);
        const F32 dx = radius * cosinef(angle);
        const F32 ax = a * dx;
        const F32 dy = radius * sine;
        store<F32>(canvas, 16, x + (ax + c * dy));
        store<F32>(canvas, 20, y + (b * dx + dy * d));
        if (!load<U8>(load<U32>(frame, 248), 27)) {
            // 用未捨入的相位與最新數量計算旋轉角度。
            const U32 currentcount = load<U32>(frame, 244);
            const U32 currentcanvas = load<U32>(frame, 252);
            rotatepart(currentcanvas, phase / F64(currentcount));
        }
    } else {
        const F64 fraction = F64(index) / (F64(count) + -1.0);
        const F64 capped = __builtin_wasm_min_f64(fraction, 1.0);
        const F64 t = fraction < 0.0 ? 0.0 : capped;
        const F32 dx = F32((1.0 - t) * -10.0 + t * 10.0);
        store<F32>(canvas, 16, x + (a * dx + czero));
        store<F32>(canvas, 20, y + (b * dx + dzero));
    }
}

inline void drawparts(U32 frame, U32 icon) {
    const U32 initialcount = load<U32>(frame, 244);
    if (!initialcount) return;
    if (initialcount == 1) {
        drawpetalpart(frame + 208, 0);
        return;
    }

    const U32 object = petalobject(icon);
    const U32 slot = load<U32>(load<U32>(object, 0), 12);
    const U32 layout = reinterpret_cast<U32(*)(U32)>(slot)(object);
    if (layout > 2) return;
    F32 radius = 10.0f;
    if (layout == 0 && load<U8>(frame, 236)) {
        const F32 requested = load<F32>(frame, 232);
        const F32 capped = __builtin_wasm_min_f32(requested, 10.0f);
        radius = requested < 0.0f ? 0.0f : capped;
    }
    U32 count = load<U32>(frame, 244);
    if (!count) return;
    // 扇形為正負 π/4，橫排為正負 π/8，每步角度固定。
    F32 step = 0.0f;
    if (layout == 1) step = __builtin_bit_cast(F32, 1070141403u) / F32(count - 1u);
    if (layout == 2) step = __builtin_bit_cast(F32, 1061752795u) / F32(count - 1u);
    for (U32 index = 0; index < count; ++index) {
        const U32 canvas = load<U32>(frame, 252);
        if (layout == 1) {
            savetransform(frame + 184, canvas);
            if (!load<U8>(load<U32>(frame, 248), 27)) {
                rotatepart(canvas, F64(step * F32(index) + __builtin_bit_cast(F32, 3209236443u)));
            }
        } else {
            positionpart(frame, canvas, index, count, layout == 0, radius);
            if (layout == 2 && !load<U8>(load<U32>(frame, 248), 27)) {
                const U32 currentcanvas = load<U32>(frame, 252);
                rotatepart(currentcanvas, F64(step * F32(index) + __builtin_bit_cast(F32, 3200847835u)));
            }
        }
        drawpetalpart(frame + 208, index);
        savetransform(canvas, frame + 184);
        store<U8>(canvas, 48, 1);
        count = load<U32>(frame, 244);
    }
}

inline void drawpartgroup(U32 frame, U32 icon, U32 canvas, U32 count) {
    store<U32>(frame, 244, count);
    store<U32>(frame, 220, icon);
    store<U32>(frame, 224, frame + 248);
    store<U32>(frame, 216, frame + 252);
    store<U32>(frame, 212, frame + 256);
    store<U32>(frame, 208, frame + 244);
    savecanvas(load<U32>(canvas, 228));
    const U32 saved = copymemory((frame + 448) | 4u, canvas, 184);
    if (load<U8>(load<U32>(frame, 248), 28)) {
        beginpath(load<U32>(load<U32>(frame, 252), 228));
        const U32 target = load<U32>(frame, 252);
        applytransform(target);
        rectpath(load<U32>(target, 228), -30.0f, -25.0f, 60.0f, 60.0f);
        clippath(load<U32>(load<U32>(frame, 252), 228));
    }
    drawparts(frame, icon);
    // 備份 184 個位元組，只還原前 178 個。
    const U32 restored = copymemory(canvas, saved, 178);
    beginpath(load<U32>(restored, 228));
    restorecanvas(load<U32>(restored, 228));
}

// 保留空格，繪製時使用原始槽位索引。
inline U32 collectparts(U32 frame, U32 icon, U32 group, U32 count) {
    const U32 altrarity = load<U8>(icon, 11);
    const U32 rarity = load<U8>(icon, 9);
    const U32 altkind = load<U8>(icon, 10);
    const U32 kind = load<U8>(icon, 8);
    for (U32 i = 0; i < 8; ++i) {
        const U32 part = load<U32>(group, 24 + 12 * i);
        if (!part) continue;
        const U32 descriptor = load<U32>(part, 72);
        if (!descriptor) continue;
        const U32 pair = load<U16>(descriptor, 13);
        const U32 partkind = pair & 255u, partrarity = pair >> 8;
        if (!(partkind == kind && partrarity == rarity) &&
            !(partkind == altkind && partrarity == altrarity)) continue;
        if (!load<U32>(descriptor, 24)) continue;
        const U32 state = load<U32>(part, 64);
        if (state && !load<U8>(state, 12)) continue;
        store<U32>(frame, 256 + 4 * i, part);
        if (count < i + 1) count = i + 1;
    }
    return count;
}

// 回傳否時才走圖示快取；符合群組但沒有可畫部件時仍要還原畫布。

inline bool trydrawgroup(U32 frame, U32 icon, U32 canvas) {
    store<U32>(frame, 252, canvas);
    const U32 groupid = load<U32>(icon, 24);
    if (groupid == invalid) return false;
    const U32 kind = load<U8>(icon, load<U8>(icon, 10) ? 10 : 8);
    initpetals();
    initpetals();
    const U32 record = 5716256u + kind * 40u;
    store<U32>(frame, 248, record);
    if (!load<U8>(record, 26) && (!load<U8>(6245084u, 0) || !load<U8>(6245068u, 0))) return false;
    if (!load<U8>(5440332u, 0) || !load<U32>(5440920u, 0)) return false;
    const U32 root = load<U32>(load<U32>(5440928u, 0), 0);
    if (!root) return false;
    const U32 node = load<U32>(root, 12);
    if (!node || !load<U32>(node, 68)) return false;

    const U32 countobject = petalobject(icon);
    const U32 countslot = load<U32>(load<U32>(countobject, 0), 20);
    const U32 count = reinterpret_cast<U32(*)(U32)>(countslot)(countobject);
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 0ull);
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    const U32 radiusobject = petalobject(icon);
    store<U16>(frame, 448, 0);
    const U32 radiusslot = load<U32>(load<U32>(radiusobject, 0), 88);
    reinterpret_cast<void(*)(U32, U32, U32)>(radiusslot)(frame + 232, radiusobject, frame + 448);

    const U32 list = load<U8>(5440332u, 0) ? 5440336u : 0u;
    const U32 length = load<U32>(list, 248);
    if (!length) return false;
    const U32 entries = load<U32>(list, 256);
    for (U32 i = 0; i < length; ++i) {
        const U32 group = load<U32>(entries + (i << 2), 0);
        if (load<U8>(group, 19) != groupid) continue;
        drawpartgroup(frame, icon, canvas, collectparts(frame, icon, group, count));
        return true;
    }
    return false;
}
}

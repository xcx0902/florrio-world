#pragma once
#include "renderer/moblayers.hpp"

namespace renderer::mob {
INLINE F64 clampalpha(F64 value) {
    const F64 capped = __builtin_wasm_min_f64(value, 1.0);
    return value < 0.0 ? 0.0 : capped;
}

INLINE U32 tintchannel(F32 factor, U32 channel) {
    const F32 raw = factor * F32(channel);
    const F32 capped = raw < 255.0f ? raw : 255.0f;
    return capped < 4294967296.0f && capped >= 0.0f
        ? U32(__builtin_wasm_trunc_u_i32_f32(capped)) : 0u;
}

INLINE U32 tintrgb(U32 canvas, U32 alpha) {
    if (!alpha) return 0;
    const F32 factor = F32(255.0 / F64(alpha));
    const U32 green = tintchannel(factor, load<U8>(canvas, 217)) << 8;
    const U32 blue = tintchannel(factor, load<U8>(canvas, 218)) << 16;
    const U32 red = tintchannel(factor, load<U8>(canvas, 216));
    return red | (green | blue);
}

// 染色來自畫布，與受擊計時無關。
template<layer layer>
INLINE void tintcachedlayer(U32 frame, U32 canvas, U32 entry, U32 width, U32 height) {
    constexpr U32 color = layer == layer::body ? 28 : 60;
    constexpr U32 copy = layer == layer::body ? 432 : 872;
    const U32 scratch = frame + 624;
    newcanvas(scratch, S32(width) > 1 ? width : 1u, S32(height) > 1 ? height : 1u);
    resetcanvas(scratch);
    if (load<U32>(entry, 228) != invalid) {
        applytransform(scratch);
        const U32 target = load<U32>(frame, 852);
        drawcanvasorigin(target, load<U32>(entry, 228));
        store<F64>(entry, 208, clockms());
    }
    if (load<U8>(frame, 801) != 2) {
        store<U8>(frame, 801, 2);
        setcomposite(load<U32>(frame, 852), 2);
    }
    U32 alpha = load<U8>(canvas, 219);
    const F64 opacity = F64(alpha) / 255.0;
    if (opacity != 1.0) {
        const F64 scaled = clampalpha(opacity * load<F64>(frame, 792));
        store<F64>(frame, 792, scaled);
        setopacity(load<U32>(frame, 852), F32(scaled));
        alpha = load<U8>(canvas, 219);
    }
    const U32 rgb = tintrgb(canvas, alpha);
    store<U8>(frame, color + 2, rgb >> 16);
    store<U16>(frame, copy, rgb);
    store<U16>(frame, color, rgb);
    store<U8>(frame, copy + 2, rgb >> 16);
    setfillcolor(scratch, frame + color);
    applytransform(scratch);
    fillrect(load<U32>(frame, 852), 0.0f, 0.0f, F32(S32(width)), F32(S32(height)));
}

INLINE void centeroverlay(U32 frame, U32 icon, U32 canvas) {
    store<U64>(canvas, 0, load<U64>(frame, 96));
    store<U64>(canvas, 16, load<U64>(frame, 112));
    store<U64>(canvas, 8, load<U64>(frame, 104));
    const F32 diameter = load<F32>(icon, 0);
    store<U8>(canvas, 48, 1);
    const F32 y = load<F32>(canvas, 20);
    const F32 y0 = y * 0.0f;
    const F32 b = load<F32>(canvas, 4);
    const F32 b0 = b * 0.0f;
    const F32 d = load<F32>(canvas, 12);
    store<F32>(canvas, 12, y0 + (b0 + d));
    const F32 x = load<F32>(canvas, 16);
    const F32 x0 = x * 0.0f;
    const F32 a = load<F32>(canvas, 0);
    const F32 a0 = a * 0.0f;
    const F32 c = load<F32>(canvas, 8);
    store<F32>(canvas, 8, x0 + (a0 + c));
    store<F32>(canvas, 4, y0 + (b + d * 0.0f));
    store<F32>(canvas, 0, x0 + (a + c * 0.0f));
    const F32 radius = diameter * 0.5f;
    store<F32>(canvas, 20, y + (b * radius + radius * d));
    store<F32>(canvas, 16, x + (a * radius + radius * c));
}

INLINE F32 advancefade(F64 target, F64 current, F64 time, F64 rate) {
    const F64 delta = target - current;
    const F64 curve = expmone(time * rate);
    const F64 capped = __builtin_wasm_min_f64(-curve, 1.0);
    const F64 weight = curve > 0.0 ? 0.0 : capped;
    F64 next = delta * weight + current;
    if (weight > 0.0 && next == current) next = nextfloat(current, target);
    return F32(next);
}

INLINE void setoverlayalpha(U32 canvas, F64 value) {
    const F64 alpha = clampalpha(value);
    store<F64>(canvas, 168, alpha);
    setopacity(load<U32>(canvas, 228), F32(alpha));
}

// 圖鑑在偏移 16 傳入數量，偏移 7 傳入醒目標記。
INLINE void drawcount(U32 frame, U32 icon, U32 canvas, F64 time) {
    U32 count = load<U32>(icon, 16);
    const F64 target = S32(count) > 1 ? 1.0 : 0.0;
    const F32 fade = advancefade(target, F64(load<F32>(icon, 68)), time,
                                 __builtin_bit_cast(F64, 13809526440068008984ull));
    store<F32>(icon, 68, fade);
    if (!(F64(fade) > 0.0001)) return;
    const F64 saved = load<F64>(canvas, 168);
    if (fade != 1.0f) {
        setoverlayalpha(canvas, saved * F64(fade));
        count = load<U32>(icon, 16);
    }
    const F32 diameter = load<F32>(icon, 0);
    localization1264(frame + 624, count);
    store<U32>(frame, 16, frame + 624);
    strings539(icon + 20, 377604, frame + 16);
    const F32 x = diameter * 0.5f + (-8.0f);
    const F32 y = F32(F64(diameter) * -0.36666);
    mathusers987(icon + 20, canvas, x, y, __builtin_bit_cast(F32, 1053364187u));
    setoverlayalpha(canvas, saved);
}

INLINE void updatehighlight(U32 icon, F64 time) {
    const F64 target = load<U8>(icon, 7) ? 1.0 : 0.0;
    const F32 fade = advancefade(target, F64(load<F32>(icon, 12)), time,
                                 __builtin_bit_cast(F64, 13805197531458520837ull));
    store<F32>(icon, 12, fade);
}

using clientstate::ensurediscovery;

INLINE U32 detailsource(U32 icon) {
    if (!load<U8>(5440332, 0) || !load<U32>(5440920, 0)) return 0;
    const U32 source = load<U32>(load<U32>(5440928, 0), 0);
    if (!source || !load<U8>(icon, 4)) return 0;
    ensurediscovery();
    return clientstate::discoveryactive::get() ? source : 0;
}

INLINE void drawdetail(U32 frame, U32 icon, U32 canvas, U32 entry, F32 diameter) {
    if (!(load<U8>(6243840, 0) & 1)) {
        paths451();
        store<U8>(6243840, 0, 1);
    }
    const F32 fade = load<F32>(icon, 12);
    indirect707(6238768, canvas, fade, 0.0f, diameter * 0.5f + 10.0f, entry, frame + 432);
}
}

#pragma once
#include "renderer/radius.hpp"

namespace renderer::bars {
// 血條模型占 88 個位元組，部分填補區保留原值。
inline U32 populatevitals(U32 model, U32 health) {
    store<U8>(model, 32, 0);
    store<U32>(model, 28, 0);
    store<U16>(model, 25, 0);
    store<U8>(model, 24, 1);
    store<U8>(model, 22, 1);
    store<U16>(model, 20, 1);
    store<U32>(model, 16, 1109393408u);
    store<U64>(model, 8, 4795207704335351808ull);
    store<U8>(model, 84, 0);
    store<F32>(model, 0, F32(F64(load<U8>(health, 12)) / 255.0));
    store<F32>(model, 4, F32(F64(load<U8>(health, 13)) / 255.0));
    const U32 entity = load<U32>(health, 0);
    store<U8>(model, 23, load<U8>(entities::entityview{entity}.flash(), 24));
    if (const U32 effects = load<U32>(entity, 96))
        store<U16>(model, 25, load<U16>(effects, 12));
    return entity;
}

inline void beginline(U32 canvas, F32 weight, F32 start, F32 y) {
    store<F32>(canvas, 60, weight);
    setlinewidth(load<U32>(canvas, 228), weight);
    beginpath(load<U32>(canvas, 228));
    applytransform(canvas);
    movepath(load<U32>(canvas, 228), start, y);
}

inline void lineto(U32 canvas, F32 end, F32 y) {
    applytransform(canvas);
    linepath(load<U32>(canvas, 228), end, y);
}

inline void stroke(U32 canvas, U32 color, U32 copy, U16 rg, U8 b) {
    store<U8>(color, 2, b);
    store<U8>(copy, 2, b);
    store<U16>(copy, 0, rg);
    store<U16>(color, 0, rg);
    setstrokecolor(canvas, color);
    applytransform(canvas);
    strokepath(load<U32>(canvas, 228));
}

inline void track(U32 canvas, F32 weight, F32 width, F32 y, U32 color, U32 copy) {
    beginline(canvas, weight, width * -0.5f, y);
    lineto(canvas, width * 0.5f, y);
    stroke(canvas, color, copy, 0x2222, 34);
}

inline F32 fill(U32 canvas, F32 weight, F32 x, F32 y, F32 width, U32 value) {
    beginline(canvas, weight, x, y);
    const F32 fraction = load<F32>(value, 0);
    lineto(canvas, width * fraction + x, y);
    return fraction;
}
}

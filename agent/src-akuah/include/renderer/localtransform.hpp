#pragma once
#include "functions.hpp"

namespace renderer {
// 保留乘零項和加減順序。
template<bool inverse = false>
inline void shiftlocal(U32 canvas, F32 dx, F32 dy) {
    store<U8>(canvas, 48, 1);
    const F32 tx = load<F32>(canvas, 16);
    const F32 a = load<F32>(canvas, 0), c = load<F32>(canvas, 8);
    const F32 x = inverse ? -dx : dx;
    store<F32>(canvas, 16, tx + (inverse ? a * x - c * dy : a * x + dy * c));
    const F32 ty = load<F32>(canvas, 20);
    const F32 b = load<F32>(canvas, 4), d = load<F32>(canvas, 12);
    store<F32>(canvas, 12, ty * 0.0f + (b * 0.0f + d));
    store<F32>(canvas, 8, tx * 0.0f + (c + a * 0.0f));
    store<F32>(canvas, 0, tx * 0.0f + (a + c * 0.0f));
    store<F32>(canvas, 20, ty + (inverse ? b * x - d * dy : b * x + dy * d));
    store<F32>(canvas, 4, ty * 0.0f + (b + d * 0.0f));
}

inline void scaleinlineicon(U32 canvas) {
    store<U8>(canvas, 48, 1);
    for (U32 axis = 0; axis < 8; axis += 4) {
        const F32 offset = load<F32>(canvas, 16 + axis);
        const F32 first = load<F32>(canvas, axis), second = load<F32>(canvas, 8 + axis);
        store<F32>(canvas, 16 + axis, offset + (first * 0.0f + second * 0.0f));
        store<F32>(canvas, 8 + axis, offset * 0.0f + (first * 0.0f + second * 1.3f));
        store<F32>(canvas, axis, offset * 0.0f + (first * 1.3f + second * 0.0f));
    }
}
}

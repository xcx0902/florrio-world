#pragma once
#include "renderer/surface.hpp"

namespace renderer {
struct viewport {
    F32 scale;
    U32 saved, height, width;

    static INLINE U32 span(U32 pixels, F32 scale) {
        const F32 value = __builtin_ceilf(F32(S32(pixels)) / scale);
        if (__builtin_fabsf(value) < 2147483648.0f) return __builtin_wasm_trunc_s_i32_f32(value);
        return 0x80000000u;
    }

    static INLINE viewport begin(U32 canvas, U32 frame, U32 width, U32 height) {
        const surface target{canvas};
        const F32 scale = viewscale(width, height);
        const U32 saved = target.save((frame + 952u) | 4u);
        target.scale(scale);
        return {scale, saved, span(height, scale), span(width, scale)};
    }
};
}

#include "entities/hitfeedback.hpp"

namespace {
constexpr F64 lifetime = 150.0;

// 只搬移時間與強度，保留尾端四個位元組。
U32 removeexpired(U32 first, U32 end, F64 now) {
    U32 out = first;
    for (U32 p = first; p != end; p += feedback::flashstride) {
        const F64 start = load<F64>(p, 0);
        if (start + lifetime < now) continue;
        if (p != out) {
            store<F64>(out, 0, start);
            store<F32>(out, 8, load<F32>(p, 8));
        }
        out += feedback::flashstride;
    }
    return out;
}

inline U32 truncatechannel(F32 value) {
    if (!(value < 4294967296.0f && value >= 0.0f)) return 0;
    return __builtin_wasm_trunc_u_i32_f32(value);
}

inline F32 normalized(U32 channel) { return F32(F64(channel) / 255.0); }

inline U32 blend(U32 previous, F32 inverse, F32 incoming) {
    return truncatechannel((inverse * normalized(previous & 255) + incoming) * 255.0f);
}
}

// 原函式 435
void composeflash(U32 output, U32 style) {
    if (!entities::flashview{style}.count()) {
        store<U32>(output, 0, 0);
        return;
    }
    const F64 now = clockms();
    const U32 first = entities::flashview{style}.entries();
    const U32 end = first + entities::flashview{style}.count() * feedback::flashstride;
    const U32 liveend = removeexpired(first, end, now);
    entities::flashview{style}.setcount(S32(liveend - first) >> 4);
    U32 red = 0, green = 0, blue = 0, alpha = 0;
    for (U32 p = first; p != liveend; p += feedback::flashstride) {
        const F32 strength = load<F32>(p, 8);
        const F32 remaining = F32((load<F64>(p, 0) - now + lifetime) / lifetime);
        const F32 weight = normalized(truncatechannel(strength * remaining * 255.0f));
        const F32 inverse = 1.0f - weight;
        // 起初閃白，再轉紅。綠、藍通道各量化兩次。
        const F32 white = F64(remaining) >= 0.9 ? 255.0f : 0.0f;
        const F32 tint = normalized(truncatechannel(white * weight));
        blue = blend(blue, inverse, tint);
        green = blend(green, inverse, tint);
        alpha = blend(alpha, inverse, weight);
        red = blend(red, inverse, normalized(truncatechannel(weight * 255.0f)));
    }
    store<U32>(output, 0, (alpha << 24) | (blue << 16) | (green << 8) | red);
}

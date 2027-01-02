#pragma once
#include "functions.hpp"

namespace worldview {
inline F32 normalizedpixel(U32 span, F32 delta, F32 scale) {
    const F32 pixel = F32(F64(S32(span)) * 0.5 + F64(delta * scale));
    const F32 ratio = pixel / F32(S32(span));
    return ratio < 0.0f ? 0.0f : __builtin_wasm_min_f32(ratio, 1.0f);
}

// 未跟隨玩家時仍回傳第一個視角。
inline U32 projectfollowedentity() {
    constexpr U32 world = 5440336, active = 5440332;
    U32 enabled = load<U8>(active, 0);
    const U32 root = enabled ? world : 0;
    if (!load<U32>(root, 584)) return 0;
    const U32 view = load<U32>(load<U32>(root, 592), 0);
    if (!view) return 0;
    const U32 followed = load<U32>(view, 12);
    if (!followed) return view;
    const U32 pose = entities::entityview{followed}.pose();
    if (!entities::poseview{pose}.ready()) {
        mathusers452(pose);
        enabled = load<U8>(active, 0);
    }
    const U32 camera = load<U32>((enabled & 1) ? world : 0, 1396);
    const F32 centerx = load<F32>(camera, 24940);
    const F64 x = entities::poseview{pose}.worldx();
    const U32 height = load<U32>(camera, 24960);
    const F32 y = F32(entities::poseview{pose}.worldy());
    const F32 deltay = y - load<F32>(camera, 24944);
    const F32 zoom = load<F32>(camera, 24948);
    const U32 width = load<U32>(camera, 24956);
    const F32 sx = F32(S32(width)) / 1920.0f, sy = F32(S32(height)) / 1080.0f;
    const F32 scale = zoom * (sx < sy ? sy : sx);
    store<F32>(4611288, 0, normalizedpixel(height, deltay, scale));
    store<F32>(4611280, 0, normalizedpixel(width, F32(x) - centerx, scale));
    return view;
}
}

#pragma once
#include "functions.hpp"

namespace renderer::petal {
// 三個通道都用雙精度內插，再寫回單精度。
// 步幅為正卻捨入成原值時，改用相鄰浮點值。
inline F32 advancechannel(U32 icon, U32 offset, bool active, F64 delta, F64 rate) {
    const F64 target = active ? 1.0 : 0.0;
    const F64 current = F64(load<F32>(icon, offset));
    const F64 difference = target - current;
    const F64 response = expmone(delta * rate);
    const F64 capped = __builtin_wasm_min_f64(-response, 1.0);
    const F64 weight = response > 0.0 ? 0.0 : capped;
    F64 next = difference * weight + current;
    if (weight > 0.0 && next == current) next = nextfloat(current, target);
    const F32 value = F32(next);
    store<F32>(icon, offset, value);
    return value;
}

inline void setcountalpha(U32 canvas, F64 alpha) {
    const F64 capped = __builtin_wasm_min_f64(alpha, 1.0);
    const F64 value = alpha < 0.0 ? 0.0 : capped;
    store<F64>(canvas, 168, value);
    setopacity(load<U32>(canvas, 228), F32(value));
}

inline void drawcount(U32 frame, U32 icon, U32 canvas, F64 delta) {
    U32 second = load<U32>(icon, 100);
    U32 first = load<U32>(icon, 96);
    const bool visible = S32(first) > 1 || S32(second) > 0;
    const F32 fade = advancechannel(icon, 152, visible, delta, __builtin_bit_cast(F64, 13809526440068008984ull));
    if (!(F64(fade) > 0.0001)) return;
    const F64 alpha = load<F64>(canvas, 168);
    if (fade != 1.0f) {
        setcountalpha(canvas, alpha * F64(fade));
        first = load<U32>(icon, 96);
        second = load<U32>(icon, 100);
    }
    const F32 diameter = load<F32>(icon, 4);
    localization1264(frame + 448, first);
    const U32 label = icon + 104;
    if (S32(second) > 0) {
        localization1264(frame + 256, second);
        store<U32>(frame, 4, frame + 256);
        store<U32>(frame, 0, frame + 448);
        strings539(label, 377624u, frame);
    } else {
        store<U32>(frame, 16, frame + 448);
        strings539(label, 377604u, frame + 16);
    }
    const F32 x = diameter * 0.5f + -8.0f;
    const F32 y = F32(F64(diameter) * __builtin_bit_cast(F64, 13823648816130168392ull));
    mathusers987(label, canvas, x, y, __builtin_bit_cast(F32, 1053364187u));
    setcountalpha(canvas, alpha);
}

inline void drawupperoverlay(U32 icon, U32 canvas, F64 delta) {
    F32 fade = advancechannel(icon, 92, load<U8>(icon, 20) != 0, delta,
                              __builtin_bit_cast(F64, 13805197531458520837ull));
    if (!load<U8>(icon, 8) || !(F64(fade) > 0.0001)) return;
    if (!(load<U8>(6243840u, 0) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1);
        fade = load<F32>(icon, 92);
    }
    petalobject(icon);
    const F32 y = load<F32>(icon, 4) * -0.5f + -10.0f;
    localization2464(canvas, fade, icon + 216, 0.0f, y, load<U32>(icon, 96));
}
}

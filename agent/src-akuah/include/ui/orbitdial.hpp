#pragma once
#include "functions.hpp"

namespace hud {
constexpr U32 dialspeed = 5210644, dialphase = 5210648;

inline F64 advanceorbit(U32 entity, U32 player, F64 responsetime, F64 elapsedms) {
    const F64 speed = load<F32>(dialspeed, 0);
    const U32 health = load<U32>(entity, 64);
    const F64 target = load<U8>(health, 12) ? F64(load<F32>(player, 48)) : 0.0;
    const F64 response = expmone(responsetime);
    const F64 factor = response > 0.0 ? 0.0 : __builtin_wasm_min_f64(-response, 1.0);
    F64 next = (target - speed) * factor + speed;
    if (factor > 0.0 && speed == next) next = nextfloat(speed, target);
    const F32 rounded = F32(next);
    store<F32>(dialspeed, 0, rounded);
    const F64 angle = F64(rounded) * (elapsedms / 1000.0) + load<F64>(dialphase, 0);
    store<F64>(dialphase, 0, angle);
    return angle;
}

inline void orbitdot(U32 canvas, U32 frame, F32 x, F32 y, F64 angle, U32 color) {
    beginpath(load<U32>(canvas, 228));
    applytransform(canvas);
    const F32 vertical = sinef(F32(angle));
    const F32 horizontal = cosinef(F32(angle));
    arcpath(load<U32>(canvas, 228), horizontal * 17.5f + x, y + vertical * 17.5f,
            4.0f, 0.0f, __builtin_bit_cast(F32, 1086918619u), 0);
    store<U8>(frame, color + 2, 255);
    store<U8>(frame, 570, 255);
    store<U16>(frame, 568, 65535);
    store<U16>(frame, color, 65535);
    setfillcolor(canvas, frame + color);
    fillpath(load<U32>(canvas, 228));
}

inline void draworbit(U32 canvas, U32 frame, F32 x, F32 y, F64 phase) {
    // 保留五個雙精度常數，每次繪製後重新讀取相位。
    orbitdot(canvas, frame, x, y, phase + __builtin_bit_cast(F64, 0ull), 84);
    orbitdot(canvas, frame, x, y, load<F64>(dialphase, 0) + __builtin_bit_cast(F64, 4608338209374269664ull), 80);
    orbitdot(canvas, frame, x, y, load<F64>(dialphase, 0) + __builtin_bit_cast(F64, 4612841809001640160ull), 76);
    orbitdot(canvas, frame, x, y, load<F64>(dialphase, 0) + __builtin_bit_cast(F64, 4615671504102451536ull), 72);
    orbitdot(canvas, frame, x, y, load<F64>(dialphase, 0) + __builtin_bit_cast(F64, 4617345408629010656ull), 68);
}
}

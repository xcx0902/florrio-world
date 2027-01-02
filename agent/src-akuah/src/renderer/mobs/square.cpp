#include "functions.hpp"

// 世界繪製共用類型：square

// 原函式 7380
void artsquare(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2, word3;
    F64 value9 = 0, value10 = 0, decimal1, decimal2;
    F64 time_ms;
    F64 maximum;
    F32 value11 = 0, real1;
    frame = clientmem::pushframe(32);
    word2 = U32(load<U8>(body, 5)) > 6u;
    value5 = word2 ? 9109353u : 16771177u;
    value6 = value5 >> 8;
    value7 = value5 >> 16;
    word0 = canvas;
    if (!entity) {
        value5 = 105u;
        decimal1 = 0.699999988079071;
        goto done2;
    }
    word1 = load<U32>(entity, 100);
    value5 = U32(load<U8>(word1, 14));
    composeflash((frame + 24u), entities::entityview{entity}.flash());
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 27))) / 255.0)));
    value8 = value5 & 1u;
    value11 = ((elapsed * (F32(((F64((value8 ? 118u : 105u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 26))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done4;
    }
    word1 = 0u;
done4:;
    value5 = word1;
    real1 = elapsed * (F32(((F64(((value8 ? 4294967235u : value6) & 255u))) / 255.0)));
    value11 = (real1 + (F32((F64(U32(load<U8>(frame, 25))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done6;
    }
    word1 = 0u;
done6:;
    value6 = word1;
    real1 = elapsed * (F32(((F64(((value8 ? 4294967292u : value7) & 255u))) / 255.0)));
    elapsed = (real1 + (F32((F64(U32(load<U8>(frame, 24))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done8;
    }
    word1 = 0u;
done8:;
    value7 = word1;
    entity = entities::entityview{entity}.radius();
    if (!entities::radiusview{entity}.interpolating()) {
        real1 = entities::radiusview{entity}.target();
        goto done10;
    }
    time_ms = clockms();
    real1 = entities::radiusview{entity}.target();
    elapsed = entities::radiusview{entity}.start();
    decimal2 = (time_ms - entities::radiusview{entity}.starttime()) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal2, 0.0);
    real1 = F32((((F64((real1 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
done10:;
    word3 = load<U32>(body, 0);
    word3 = load<U32>(word3, 48);
    decimal1 = F64(((real1 / reinterpret_cast<F32(*)(U32)>(word3)(body)) * 0.699999988079071f));
done2:;
    value10 = decimal1;
    elapsed = F32((decimal1 * 7.5));
    store<F32>(word0, 60, elapsed);
    setlinewidth(canvasview{canvas}.id(), elapsed);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    store<U8>(frame, 6, value5);
    store<U8>(frame, 18, value5);
    store<U8>(frame, 17, value6);
    store<U8>(frame, 16, value7);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(canvas, (frame + 4u));
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done13;
    }
    word1 = 0u;
done13:;
    value5 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value9 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 8, word1);
    word0 = frame;
    value9 = (__builtin_sqrt(((F64((value6 & 255u))) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 9, word1);
    store<U8>(frame, 10, value5);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setstrokecolor(canvas, frame);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    elapsed = F32((value10 * 70.71067811865476));
    value11 = elapsed * -0.5f;
    rectpath(canvasview{canvas}.id(), value11, value11, elapsed, elapsed);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    clientmem::popframe(frame, 32);
}

#include "functions.hpp"

// 世界繪製共用類型：jellyfish

// 原函式 7410
void artjellyfish(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real0;
    F64 value17 = 0, value18 = 0, decimal1, decimal2;
    U64 value19 = 0, value20 = 0, wide0;
    frame = clientmem::pushframe(240);
    store<F64>(body, 8, (load<F64>(body, 8) + F64(elapsed)));
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        value17 = clockms();
        real0 = entities::radiusview{value5}.target();
        value11 = entities::radiusview{value5}.start();
        decimal1 = (value17 - entities::radiusview{value5}.starttime()) / 120.0;
        decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value11))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(value11)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value11 = real0;
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    value12 = load<F32>(canvas, clientmem::canvasfield::translatex);
    value13 = load<F32>(canvas, clientmem::canvasfield::a);
    value14 = value13 * 0.0f;
    value15 = load<F32>(canvas, clientmem::canvasfield::c);
    value16 = value15 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatex, (value12 + (value14 + value16)));
    value12 = value12 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::c, (value12 + (value14 + (value11 * value15))));
    store<F32>(canvas, clientmem::canvasfield::a, (value12 + ((value13 * value11) + value16)));
    value12 = load<F32>(canvas, clientmem::canvasfield::translatey);
    value13 = load<F32>(canvas, clientmem::canvasfield::b);
    value14 = value13 * 0.0f;
    value15 = load<F32>(canvas, clientmem::canvasfield::d);
    value16 = value15 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatey, (value12 + (value14 + value16)));
    value12 = value12 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::d, (value12 + (value14 + (value11 * value15))));
    store<F32>(canvas, clientmem::canvasfield::b, (value12 + ((value13 * value11) + value16)));
    if (!entity) {
        value6 = 255u;
        value7 = 255u;
        value5 = 255u;
        goto done5;
    }
    composeflash((frame + 48u), entities::entityview{entity}.flash());
    value5 = entities::entityview{entity}.handle();
    value19 = (U64(((value5 & 32767u) ^ (value5 >> 15)))) * 3432918353ull;
    value19 = (value19 >> (32ull & 63)) ^ value19;
    value20 = (value19 & 127ull) * 72340172838076673ull;
    value6 = U32(value19) >> 7;
    value11 = 1.0f - (F32((F64(U32(load<U8>(frame, 51))) / 255.0)));
    value12 = value11 + (F32((F64(U32(load<U8>(frame, 50))) / 255.0)));
    value13 = value11 + (F32((F64(U32(load<U8>(frame, 49))) / 255.0)));
    value14 = value11 + (F32((F64(U32(load<U8>(frame, 48))) / 255.0)));
    entity = entities::entityview{entity}.registry();
    value8 = load<U32>(entity, 432);
    value7 = load<U32>(entity, 440);
    value9 = load<U32>(entity, 428);
    entity = 0u;
repeat7:;
    value6 = value6 & value7;
    value19 = (load<U64>((value9 + value6), 0u)) ^ value20;
    value19 = ((value19 ^ 18446744073709551615ull) & (value19 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value19)) {
        do {
            value10 = value8 + ((((U32(U64(__builtin_ctzg(value19, 64))) >> 3) + value6) & value7) << 3);
            if (load<U32>(value10, 0) == value5) goto done8;
            value19 = (value19 - 1ull) & value19;
            wide0 = value19;
        } while (wide0 != 0ull);
    }
    entity = entity + 8u;
    value6 = entity + value6;
    goto repeat7;
done8:;
    word0 = load<U32>(value10, 4);
    entity = U32(load<U8>(word0, 12));
    value11 = value12 * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done11;
    }
    word0 = 0u;
done11:;
    value5 = word0;
    value11 = value13 * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done13;
    }
    word0 = 0u;
done13:;
    value7 = word0;
    entity = entity & 2u;
    value11 = value14 * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done15;
    }
    word0 = 0u;
done15:;
    value6 = word0;
    if (!entity) goto done5;
    store<F64>(body, 8, (load<F64>(body, 8) + (F64((elapsed * 5.0f)))));
done5:;
    savecanvas(load<U32>(canvas, clientmem::canvasfield::id));
    value8 = copymemory(((frame + 48u) | 4u), canvas, 184u);
    value17 = load<F64>(canvas, clientmem::canvasfield::opacity);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    canvasview{canvas}.setlinewidthbits(1088421888u);
    setlinewidth(load<U32>(canvas, clientmem::canvasfield::id), 7.0f);
    store<U8>(frame, 22, value5);
    store<U8>(frame, 41, value7);
    store<U8>(frame, 40, value6);
    store<U8>(frame, 42, value5);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setstrokecolor(canvas, (frame + 20u));
    value18 = load<F64>(canvas, clientmem::canvasfield::opacity) * 0.7;
    decimal2 = __builtin_wasm_min_f64(value18, 1.0);
    value18 = U32(value18 < 0.0) ? 0.0 : decimal2;
    store<F64>(canvas, clientmem::canvasfield::opacity, value18);
    setopacity(load<U32>(canvas, clientmem::canvasfield::id), F32(value18));
    entity = 0u;
    do {
        value18 = load<F64>(body, 8);
        beginpath(load<U32>(canvas, clientmem::canvasfield::id));
        applytransform(canvas);
        elapsed = F32(((F64(S32(entity)) * 6.283185307179586) * 0.125));
        value11 = sinef(elapsed);
        value12 = cosinef(elapsed);
        value13 = value12 * 45.0f;
        value14 = value11 * 45.0f;
        movepath(load<U32>(canvas, clientmem::canvasfield::id), value13, value14);
        applytransform(canvas);
        decimal1 = values453(((value18 * 0.003) + (F64(S32((entity * 37u))))), 6.283185307179586);
        elapsed = elapsed + (F32((trigsine(decimal1) * 0.5)));
        value15 = sinef(elapsed);
        elapsed = cosinef(elapsed);
        quadraticpath(load<U32>(canvas, clientmem::canvasfield::id), (value12 * 50.0f), (value11 * 50.0f), (value13 + (elapsed * 40.0f)), (value14 + (value15 * 40.0f)));
        applytransform(canvas);
        strokepath(load<U32>(canvas, clientmem::canvasfield::id));
        ++entity;
        word0 = entity;
    } while (word0 != 8u);
    decimal2 = __builtin_wasm_min_f64(value17, 1.0);
    value17 = U32(value17 < 0.0) ? 0.0 : decimal2;
    store<F64>(canvas, clientmem::canvasfield::opacity, value17);
    setopacity(load<U32>(canvas, clientmem::canvasfield::id), F32(value17));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    arcpath(load<U32>(canvas, clientmem::canvasfield::id), 0.0f, 0.0f, 50.0f, 0.0f, 6.2831854820251465f, 0u);
    canvasview{canvas}.setlinewidthbits(1082130432u);
    setlinewidth(load<U32>(canvas, clientmem::canvasfield::id), 4.0f);
    store<U8>(frame, 18, value5);
    store<U8>(frame, 33, value7);
    store<U8>(frame, 32, value6);
    store<U8>(frame, 34, value5);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setstrokecolor(canvas, (frame + 16u));
    applytransform(canvas);
    strokepath(load<U32>(canvas, clientmem::canvasfield::id));
    value17 = load<F64>(canvas, clientmem::canvasfield::opacity) * 0.5;
    decimal2 = __builtin_wasm_min_f64(value17, 1.0);
    value17 = U32(value17 < 0.0) ? 0.0 : decimal2;
    store<F64>(canvas, clientmem::canvasfield::opacity, value17);
    setopacity(load<U32>(canvas, clientmem::canvasfield::id), F32(value17));
    store<U8>(frame, 14, value5);
    store<U8>(frame, 25, value7);
    store<U8>(frame, 24, value6);
    store<U8>(frame, 26, value5);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 12u));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    arcpath(load<U32>(canvas, clientmem::canvasfield::id), 0.0f, 0.0f, 48.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    body = copymemory(canvas, value8, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    clientmem::popframe(frame, 240);
}

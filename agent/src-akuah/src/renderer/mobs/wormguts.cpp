#include "functions.hpp"

// 世界繪製共用類型：wormguts

// 原函式 7508
void artwormguts(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0, word1;
    U32 word2, word3;
    F64 value14 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvastranslatex;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 canvasd;
    F32 canvasa;
    F32 canvasc;
    F32 real1, real3, real0;
    frame = clientmem::pushframe(80);
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
    value14 = load<F64>(body, 8);
    canvasview{canvas}.setdirty(1u);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    canvasd = canvasview{canvas}.d();
    value18 = canvastranslatey + ((canvasb * 0.0f) + (canvasd * 0.0f));
    canvasview{canvas}.settranslatey(value18);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    canvasc = canvasview{canvas}.c();
    value20 = canvastranslatex + ((canvasa * 0.0f) + (canvasc * 0.0f));
    canvasview{canvas}.settranslatex(value20);
    value24 = canvastranslatey * 0.0f;
    value14 = values453((value14 * 0.0002), 6.283185307179586);
    value15 = F32(trigcosine(value14));
    value16 = F32(trigsine(value14));
    value25 = value24 + ((canvasd * value15) - (canvasb * value16));
    canvasview{canvas}.setd(value25);
    value26 = canvastranslatex * 0.0f;
    value19 = value26 + ((canvasc * value15) - (canvasa * value16));
    canvasview{canvas}.setc(value19);
    value17 = value24 + ((canvasb * value15) + (canvasd * value16));
    canvasview{canvas}.setb(value17);
    value16 = value26 + ((canvasa * value15) + (canvasc * value16));
    canvasview{canvas}.seta(value16);
    if (!entity) {
        value15 = 1.0f;
        goto done2;
    }
    value5 = entities::entityview{entity}.radius();
    word0 = value5;
    if (!entities::radiusview{word0}.interpolating()) {
        real0 = entities::radiusview{value5}.target();
        goto done4;
    }
    time_ms = clockms();
    real0 = entities::radiusview{value5}.target();
    value15 = entities::radiusview{value5}.start();
    decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value15))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value15)));
done4:;
    word2 = load<U32>(body, 0);
    word2 = load<U32>(word2, 48);
    value15 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
    value18 = canvasview{canvas}.translatey();
    value25 = canvasview{canvas}.d();
    value17 = canvasview{canvas}.b();
    value20 = canvasview{canvas}.translatex();
    value19 = canvasview{canvas}.c();
    value16 = canvasview{canvas}.a();
done2:;
    canvasview{canvas}.setdirty(1u);
    value21 = value17 * 0.0f;
    value22 = value25 * 0.0f;
    canvasview{canvas}.settranslatey((value18 + (value21 + value22)));
    value23 = value16 * 0.0f;
    value24 = value19 * 0.0f;
    canvasview{canvas}.settranslatex((value20 + (value23 + value24)));
    value18 = value18 * 0.0f;
    canvasview{canvas}.setd((value18 + (value21 + (value15 * value25))));
    value20 = value20 * 0.0f;
    canvasview{canvas}.setc((value20 + (value23 + (value15 * value19))));
    canvasview{canvas}.setb((value18 + ((value17 * value15) + value22)));
    canvasview{canvas}.seta((value20 + ((value16 * value15) + value24)));
    if (entity) {
        composeflash((frame + 48u), entities::entityview{entity}.flash());
        value5 = U32(load<U8>(frame, 48));
        value6 = U32(load<U8>(frame, 49));
        value7 = U32(load<U8>(frame, 50));
        value8 = U32(load<U8>(frame, 51));
        store<F64>(body, 8, (load<F64>(body, 8) + F64(elapsed)));
        entity = entities::entityview{entity}.handle();
        elapsed = 1.0f - (F32((F64(value8) / 255.0)));
        value15 = ((elapsed * 0.1921568661928177f) + (F32((F64(value7) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done8;
        }
        word0 = 0u;
    done8:;
        value7 = word0;
        value9 = entity >> 15;
        entity = entity & 32767u;
        value15 = ((elapsed * 0.6509804129600525f) + (F32((F64(value6) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done10;
        }
        word0 = 0u;
    done10:;
        value8 = word0;
        value10 = entity ^ value9;
        elapsed = ((elapsed * 0.7098039388656616f) + (F32((F64(value5) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done6;
        }
        word0 = 0u;
        goto done6;
    }
    store<F64>(body, 8, (load<F64>(body, 8) + F64(elapsed)));
    value7 = 49u;
    value8 = 166u;
    word0 = 181u;
done6:;
    value9 = word0;
    beginpath(canvasview{canvas}.id());
    entity = 0u;
    value5 = urem(value10, 2147483647u);
    value5 = value5 ? value5 : 1u;
    value6 = value5;
    word0 = value6;
    do {
        decimal0 = load<F64>(body, 8);
        word3 = value6;
        value6 = udiv(value6, 44488u);
        value11 = (word3 + (value6 * 4294922808u)) * 48271u;
        value6 = value6 * 3399u;
        value6 = U32(U32(value11 < value6) ? 2147483647u : 0u) + (value11 - value6);
        real1 = ((F32((value6 - 1u))) * 4.656613e-10f) * 0.001999999862164259f;
        value14 = trigcosine((decimal0 * (F64((real1 + 0.0010000000474974513f)))));
        elapsed = F32(((F64(entity) * 6.283185307179586) / 7.0));
        value15 = sinef(elapsed);
        elapsed = cosinef(elapsed);
        applytransform(canvas);
        real3 = F32((((((value14 * -0.5) + 0.5) * 4.0) + 10.0) + 2.0));
        arcpath(canvasview{canvas}.id(), (elapsed * 10.0f), (value15 * 10.0f), real3, 0.0f, 6.2831854820251465f, 0u);
        ++entity;
        word0 = entity;
    } while (word0 != 7u);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done14;
    }
    word1 = 0u;
done14:;
    value6 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done16;
    }
    word1 = 0u;
done16:;
    value11 = word1;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done18;
    }
    word1 = 0u;
done18:;
    value12 = word1;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, value6);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setfillcolor(canvas, (frame + 20u));
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    entity = 0u;
    do {
        decimal0 = load<F64>(body, 8);
        word3 = value5;
        value5 = udiv(value5, 44488u);
        value13 = (word3 + (value5 * 4294922808u)) * 48271u;
        value5 = value5 * 3399u;
        value5 = U32(U32(value13 < value5) ? 2147483647u : 0u) + (value13 - value5);
        real1 = ((F32((value5 - 1u))) * 4.656613e-10f) * 0.001999999862164259f;
        value14 = trigcosine((decimal0 * (F64((real1 + 0.0010000000474974513f)))));
        elapsed = F32(((F64(entity) * 6.283185307179586) / 7.0));
        value15 = sinef(elapsed);
        elapsed = cosinef(elapsed);
        applytransform(canvas);
        real3 = F32((((((value14 * -0.5) + 0.5) * 4.0) + 10.0) + 0.0));
        arcpath(canvasview{canvas}.id(), (elapsed * 10.0f), (value15 * 10.0f), real3, 0.0f, 6.2831854820251465f, 0u);
        ++entity;
        word0 = entity;
    } while (word0 != 7u);
    store<U8>(frame, 18, value7);
    store<U8>(frame, 33, value8);
    store<U8>(frame, 32, value9);
    store<U8>(frame, 34, value7);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setfillcolor(canvas, (frame + 16u));
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    entity = urem((value10 ^ 673720360u), 2147483647u);
    value5 = 0u;
    do {
        decimal0 = load<F64>(body, 8);
        word3 = entity;
        entity = udiv(entity, 44488u);
        value7 = (word3 + (entity * 4294922808u)) * 48271u;
        entity = entity * 3399u;
        entity = U32(U32(value7 < entity) ? 2147483647u : 0u) + (value7 - entity);
        real1 = ((F32((entity - 1u))) * 4.656613e-10f) * 0.001999999862164259f;
        value14 = trigcosine((decimal0 * (F64((real1 + 0.0010000000474974513f)))));
        elapsed = F32(((F64(value5) * 6.283185307179586) / 7.0));
        value15 = sinef(elapsed);
        elapsed = cosinef(elapsed);
        applytransform(canvas);
        real3 = F32(((((((value14 * -0.5) + 0.5) * 4.0) + 10.0) * 0.699999988079071) + 0.0));
        arcpath(canvasview{canvas}.id(), (elapsed * 7.0f), (value15 * 7.0f), real3, 0.0f, 6.2831854820251465f, 0u);
        ++value5;
        word0 = value5;
    } while (word0 != 7u);
    store<U8>(frame, 14, value6);
    store<U8>(frame, 25, value11);
    store<U8>(frame, 24, value12);
    store<U8>(frame, 26, value6);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 12u));
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.settranslationbits(load<U64>(frame, 72));
    canvasview{canvas}.setmatrixcd((load<U64>((frame + 64u), 0u)));
    canvasview{canvas}.setmatrixab(load<U64>(frame, 56));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 80);
}

#include "functions.hpp"

// 世界繪製共用類型：fly

// 原函式 7428
void artfly(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real0, real1;
    F64 value18 = 0, value19 = 0, value20 = 0, value21 = 0, decimal1, decimal2;
    F64 decimal0, decimal3;
    U64 value22 = 0, value23 = 0, wide0;
    frame = clientmem::pushframe(80);
    value19 = F64(elapsed);
    store<F64>(body, 16, (load<F64>(body, 16) + value19));
    canvasview{canvas}.savetransform(frame, 32);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        value18 = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (value18 - entities::radiusview{value5}.starttime()) / 120.0;
        decimal1 = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(decimal1, 1.0)) + F64(elapsed)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    elapsed = real0;
    canvasview{canvas}.setlinewidthbits(1088421888u);
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    value11 = load<F32>(canvas, clientmem::canvasfield::translatex);
    value12 = load<F32>(canvas, clientmem::canvasfield::a);
    value13 = value12 * 0.0f;
    value14 = load<F32>(canvas, clientmem::canvasfield::c);
    value15 = value14 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatex, (value11 + (value13 + value15)));
    value11 = value11 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::c, (value11 + (value13 + (elapsed * value14))));
    store<F32>(canvas, clientmem::canvasfield::a, (value11 + ((value12 * elapsed) + value15)));
    value11 = load<F32>(canvas, clientmem::canvasfield::translatey);
    value12 = load<F32>(canvas, clientmem::canvasfield::b);
    value13 = value12 * 0.0f;
    value14 = load<F32>(canvas, clientmem::canvasfield::d);
    value15 = value14 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatey, (value11 + (value13 + value15)));
    value11 = value11 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::d, (value11 + (value13 + (elapsed * value14))));
    store<F32>(canvas, clientmem::canvasfield::b, (value11 + ((value12 * elapsed) + value15)));
    setlinewidth(load<U32>(canvas, clientmem::canvasfield::id), 7.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    value6 = 85u;
    store<U8>(frame, 26, 85u);
    store<U16>(frame, 24, 21845u);
    store<U8>(frame, 18, 238u);
    store<U16>(frame, 16, 61166u);
    value7 = U32(load<U8>(body, 4)) - 23u;
    if (value7 > 16u) {
        value8 = 85u;
        word0 = 85u;
        goto done7;
    }
    value8 = 85u;
    word0 = 85u;
    if (!((1u << (value7 & 31)) & 114689u)) goto done7;
    value6 = 0u;
    store<U8>(frame, 26, 0u);
    store<U16>(frame, 24, 10920u);
    value8 = 168u;
    word0 = 42u;
done7:;
    value5 = word0;
    if (entity) {
        word0 = load<U32>(entity, 100);
        value9 = U32(load<U8>(word0, 14));
        value10 = frame + 56u;
        value7 = entities::entityview{entity}.flash();
        composeflash(value10, value7);
        composeflash(value10, value7);
        word0 = frame;
        elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 59))) / 255.0)));
        value9 = value9 & 1u;
        value11 = ((elapsed * (F32(((F64((value9 ? 99u : value6))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 58))) / 255.0)))) * 255.0f;
        if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value11);
            goto done10;
        }
        word1 = 0u;
    done10:;
        store<U8>(word0, 26, word1);
        word0 = frame;
        real1 = elapsed * (F32(((F64(((value9 ? 4294967271u : value5) & 255u))) / 255.0)));
        value11 = (real1 + (F32((F64(U32(load<U8>(frame, 57))) / 255.0)))) * 255.0f;
        if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value11);
            goto done12;
        }
        word1 = 0u;
    done12:;
        store<U8>(word0, 25, word1);
        word0 = frame;
        real1 = elapsed * (F32(((F64(((value9 ? 4294967295u : value8) & 255u))) / 255.0)));
        elapsed = (real1 + (F32((F64(U32(load<U8>(frame, 56))) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done14;
        }
        word1 = 0u;
    done14:;
        store<U8>(word0, 24, word1);
        composeflash((frame + 56u), value7);
        word0 = frame;
        elapsed = (1.0f - (F32((F64(U32(load<U8>(frame, 59))) / 255.0)))) * 0.9333333373069763f;
        value11 = (elapsed + (F32((F64(U32(load<U8>(frame, 58))) / 255.0)))) * 255.0f;
        if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value11);
            goto done16;
        }
        word1 = 0u;
    done16:;
        store<U8>(word0, 18, word1);
        word0 = frame;
        value11 = (elapsed + (F32((F64(U32(load<U8>(frame, 57))) / 255.0)))) * 255.0f;
        if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value11);
            goto done18;
        }
        word1 = 0u;
    done18:;
        store<U8>(word0, 17, word1);
        word0 = frame;
        elapsed = (elapsed + (F32((F64(U32(load<U8>(frame, 56))) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done20;
        }
        word1 = 0u;
    done20:;
        store<U8>(word0, 16, word1);
        value5 = entities::entityview{entity}.handle();
        value22 = (U64(((value5 & 32767u) ^ (value5 >> 15)))) * 3432918353ull;
        value22 = (value22 >> (32ull & 63)) ^ value22;
        value23 = (value22 & 127ull) * 72340172838076673ull;
        value6 = U32(value22) >> 7;
        entity = entities::entityview{entity}.registry();
        value7 = load<U32>(entity, 432);
        value8 = load<U32>(entity, 440);
        elapsed = load<F32>(body, 8);
        value9 = load<U32>(entity, 428);
        entity = 0u;
    repeat22:;
        value6 = value6 & value8;
        value22 = (load<U64>((value9 + value6), 0u)) ^ value23;
        value22 = ((value22 ^ 18446744073709551615ull) & (value22 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value22)) {
            do {
                value10 = value7 + ((((U32(U64(__builtin_ctzg(value22, 64))) >> 3) + value6) & value8) << 3);
                if (load<U32>(value10, 0) == value5) goto done23;
                value22 = (value22 - 1ull) & value22;
                wide0 = value22;
            } while (wide0 != 0ull);
        }
        entity = entity + 8u;
        value6 = entity + value6;
        goto repeat22;
    done23:;
        word2 = load<U32>(value10, 4);
        word2 = U32(load<U8>(word2, 12)) & 1u;
        value20 = word2 ? 1.0 : 0.0;
        value18 = F64(elapsed);
        value19 = expmone((value19 * -0.021400496636323946));
        decimal2 = __builtin_wasm_min_f64((-value19), 1.0);
        value21 = U32(value19 > 0.0) ? 0.0 : decimal2;
        value19 = ((value20 - value18) * value21) + value18;
        if (!U32(value21 > 0.0)) goto done26;
        if (value18 != value19) goto done26;
        value19 = nextfloat(value18, value20);
    done26:;
        store<F32>(body, 8, F32(value19));
    }
    store<U8>(frame, 14, U32(load<U8>(frame, 26)));
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 12u));
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 26))) / 255.0;
    value18 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done27;
    }
    word1 = 0u;
done27:;
    entity = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 25))) / 255.0;
    value18 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 57, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 24))) / 255.0;
    value18 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 56, word1);
    store<U8>(frame, 58, entity);
    store<U16>(frame, 8, U32(load<U16>(frame, 56)));
    setstrokecolor(canvas, (frame + 8u));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    arcpath(load<U32>(canvas, clientmem::canvasfield::id), 0.0f, 0.0f, 14.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    strokepath(load<U32>(canvas, clientmem::canvasfield::id));
    value18 = load<F64>(canvas, clientmem::canvasfield::opacity);
    value19 = value18 * 0.5;
    decimal2 = __builtin_wasm_min_f64(value19, 1.0);
    value19 = U32(value19 < 0.0) ? 0.0 : decimal2;
    store<F64>(canvas, clientmem::canvasfield::opacity, value19);
    setopacity(load<U32>(canvas, clientmem::canvasfield::id), F32(value19));
    store<U8>(frame, 6, U32(load<U8>(frame, 18)));
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(canvas, (frame + 4u));
    store<U8>(frame, 2, U32(load<U8>(frame, 18)));
    store<U16>(frame, 0, U32(load<U16>(frame, 16)));
    setstrokecolor(canvas, frame);
    value19 = load<F64>(body, 16);
    elapsed = load<F32>(body, 8);
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    body = frame + 64u;
    store<U64>(body, 0, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    value11 = load<F32>(canvas, clientmem::canvasfield::translatex);
    value12 = load<F32>(canvas, clientmem::canvasfield::a);
    value13 = load<F32>(canvas, clientmem::canvasfield::c);
    store<F32>(canvas, clientmem::canvasfield::translatex, (value11 + ((value12 * 0.0f) + (value13 * 0.0f))));
    value16 = load<F32>(canvas, clientmem::canvasfield::translatey);
    value14 = load<F32>(canvas, clientmem::canvasfield::b);
    value15 = load<F32>(canvas, clientmem::canvasfield::d);
    store<F32>(canvas, clientmem::canvasfield::translatey, (value16 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value20 = trigcosine((value19 * 0.03));
    decimal0 = F64((F32((((trigcosine((value19 * 0.01))) * -0.5) + 0.5))));
    decimal3 = __builtin_wasm_min_f64(F64(elapsed), 1.0);
    value19 = U32(elapsed < 0.0f) ? 0.0 : decimal3;
    value19 = F64((F32(((decimal0 * (1.0 - value19)) + (value19 * (F64((F32(((value20 * -0.5) + 0.5))))))))));
    value20 = value19 * -0.3141592653589793;
    value21 = trigsine(value20);
    value17 = value11 * 0.0f;
    elapsed = F32(trigcosine(value20));
    value11 = F32(value21);
    store<F32>(canvas, clientmem::canvasfield::a, (value17 + ((value12 * elapsed) + (value13 * value11))));
    store<F32>(canvas, clientmem::canvasfield::c, (value17 + ((value13 * elapsed) - (value12 * value11))));
    value12 = value16 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::b, (value12 + ((value14 * elapsed) + (value15 * value11))));
    store<F32>(canvas, clientmem::canvasfield::d, (value12 + ((value15 * elapsed) - (value14 * value11))));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    ellipsepath(load<U32>(canvas, clientmem::canvasfield::id), -7.0f, -8.0f, 12.0f, 9.0f, 0.3141592741012573f);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 72));
    canvasview{canvas}.setmatrixcd(load<U64>(body, 0));
    canvasview{canvas}.setmatrixab(load<U64>(frame, 56));
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>(body, 0, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    value19 = value19 * 0.3141592653589793;
    value20 = trigsine(value19);
    elapsed = load<F32>(canvas, clientmem::canvasfield::c);
    value19 = trigcosine(value19);
    value14 = load<F32>(canvas, clientmem::canvasfield::translatex);
    value15 = value14 * 0.0f;
    value13 = load<F32>(canvas, clientmem::canvasfield::a);
    value11 = F32(value19);
    value12 = F32(value20);
    store<F32>(canvas, clientmem::canvasfield::a, (value15 + ((value13 * value11) + (elapsed * value12))));
    store<F32>(canvas, clientmem::canvasfield::c, (value15 + ((elapsed * value11) - (value13 * value12))));
    store<F32>(canvas, clientmem::canvasfield::translatex, (value14 + ((value13 * 0.0f) + (elapsed * 0.0f))));
    value14 = load<F32>(canvas, clientmem::canvasfield::translatey);
    value15 = value14 * 0.0f;
    elapsed = load<F32>(canvas, clientmem::canvasfield::b);
    value13 = load<F32>(canvas, clientmem::canvasfield::d);
    store<F32>(canvas, clientmem::canvasfield::b, (value15 + ((elapsed * value11) + (value13 * value12))));
    store<F32>(canvas, clientmem::canvasfield::d, (value15 + ((value13 * value11) - (elapsed * value12))));
    store<F32>(canvas, clientmem::canvasfield::translatey, (value14 + ((elapsed * 0.0f) + (value13 * 0.0f))));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    ellipsepath(load<U32>(canvas, clientmem::canvasfield::id), -7.0f, 8.0f, 12.0f, 9.0f, -0.3141592741012573f);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 72));
    canvasview{canvas}.setmatrixcd(load<U64>(body, 0));
    canvasview{canvas}.setmatrixab(load<U64>(frame, 56));
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    decimal2 = __builtin_wasm_min_f64(value18, 1.0);
    value18 = U32(value18 < 0.0) ? 0.0 : decimal2;
    store<F64>(canvas, clientmem::canvasfield::opacity, value18);
    setopacity(load<U32>(canvas, clientmem::canvasfield::id), F32(value18));
    canvasview{canvas}.restoretransform(frame, 32);
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    clientmem::popframe(frame, 80);
}

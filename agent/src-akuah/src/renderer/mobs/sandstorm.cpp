#include "functions.hpp"

// 世界繪製共用類型：sandstorm

// 原函式 7397
void artsandstorm(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1, word2;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 value21 = 0, real0;
    F64 value22 = 0, value23 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    U64 value24 = 0, value25 = 0, wide0;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 76, canvas);
    value22 = F64(elapsed);
    store<F64>(body, 8, (load<F64>(body, 8) + value22));
    store<U64>((frame + 64u), 0u, canvasview{canvas}.translationbits());
    store<U64>(frame, 56, canvasview{canvas}.matrixcd());
    store<U64>(frame, 48, canvasview{canvas}.matrixab());
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value18 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value19 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value18 + value19)));
    value15 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value15 + (value18 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value15 + ((canvasa * elapsed) + value19)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value18 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value19 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value18 + value19)));
    value15 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value15 + (value18 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value15 + ((canvasb * elapsed) + value19)));
    if (entity) {
        value7 = entities::entityview{entity}.handle();
        value24 = (U64(((value7 & 32767u) ^ (value7 >> 15)))) * 3432918353ull;
        value24 = (value24 >> (32ull & 63)) ^ value24;
        value25 = (value24 & 127ull) * 72340172838076673ull;
        value5 = U32(value24) >> 7;
        value6 = entities::entityview{entity}.registry();
        value9 = load<U32>(value6, 432);
        value8 = load<U32>(value6, 440);
        value10 = load<U32>(value6, 428);
        value6 = 0u;
    repeat8:;
        value5 = value5 & value8;
        value24 = (load<U64>((value10 + value5), 0u)) ^ value25;
        value24 = ((value24 ^ 18446744073709551615ull) & (value24 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value24)) {
            do {
                value11 = value9 + ((((U32(U64(__builtin_ctzg(value24, 64))) >> 3) + value5) & value8) << 3);
                if (load<U32>(value11, 0) == value7) goto done9;
                value24 = (value24 - 1ull) & value24;
                wide0 = value24;
            } while (wide0 != 0ull);
        }
        value6 = value6 + 8u;
        value5 = value6 + value5;
        goto repeat8;
    done9:;
        word0 = load<U32>(value11, 4);
        if (U32(load<U8>(word0, 12)) & 4u) {
            store<F64>(body, 8, (load<F64>(body, 8) + value22));
        }
        store<U32>(frame, 40, (frame + 76u));
        canvasview{canvas}.setlinewidthbits(1086324736u);
        setlinewidth(canvasview{canvas}.id(), 6.0f);
        value5 = load<U32>(frame, 76);
        if (U32(load<U8>(value5, 56)) != 1u) {
            store<U8>(value5, 56, 1u);
            setlinejoin(load<U32>(value5, 228), 1u);
            value5 = load<U32>(frame, 76);
        }
        word0 = load<U32>(entity, 100);
        value6 = U32(load<U8>(word0, 14)) & 1u;
        value7 = entities::entityview{entity}.flash();
        entity = entities::entityview{entity}.pose();
        if (!entities::poseview{entity}.ready()) {
            mathusers452(entity);
        }
        value22 = entities::poseview{entity}.worldangle();
        store<U8>(value5, 48, 1u);
        value20 = load<F32>(value5, 16);
        value17 = load<F32>(value5, 0);
        value18 = load<F32>(value5, 8);
        store<F32>(value5, 16, (value20 + ((value17 * 0.0f) + (value18 * 0.0f))));
        elapsed = load<F32>(value5, 20);
        value16 = load<F32>(value5, 4);
        value19 = load<F32>((value5 + 12u), 0u);
        store<F32>((value5 + 20u), 0u, (elapsed + ((value16 * 0.0f) + (value19 * 0.0f))));
        value22 = F64(F32(value22));
        value23 = trigcosine(value22);
        value21 = elapsed * 0.0f;
        elapsed = F32(trigsine(value22));
        value15 = F32(value23);
        store<F32>(value5, 12, (value21 + ((value16 * elapsed) + (value19 * value15))));
        value20 = value20 * 0.0f;
        store<F32>(value5, 8, (value20 + ((value17 * elapsed) + (value18 * value15))));
        store<F32>(value5, 4, (value21 + ((value16 * value15) - (value19 * elapsed))));
        store<F32>(value5, 0, (value20 + ((value17 * value15) - (value18 * elapsed))));
        if (!value6) goto done6;
        value6 = 80u;
        value8 = 187u;
        value9 = 207u;
        value10 = 89u;
        value11 = 208u;
        value12 = 230u;
        value13 = 231u;
        value14 = 255u;
        word0 = 99u;
        goto done5;
    }
    store<U32>(frame, 40, (frame + 76u));
    canvasview{canvas}.setlinewidthbits(1086324736u);
    setlinewidth(canvasview{canvas}.id(), 6.0f);
    entity = load<U32>(frame, 76);
    if (U32(load<U8>(entity, 56)) == 1u) goto done6;
    store<U8>(entity, 56, 1u);
    setlinejoin(load<U32>(entity, 228), 1u);
done6:;
    value6 = 132u;
    value8 = 158u;
    value9 = 169u;
    value10 = 149u;
    value11 = 178u;
    value12 = 191u;
    value13 = 199u;
    value14 = 213u;
    word0 = 166u;
done5:;
    value5 = word0;
    entity = load<U32>(frame, 76);
    store<U64>(frame, 24, (load<U64>((entity + 8u), 0u)));
    store<U64>(frame, 32, load<U64>(entity, 16));
    store<U64>(frame, 16, load<U64>(entity, 0));
    value22 = load<F64>(body, 8);
    store<U8>(entity, 48, 1u);
    value20 = load<F32>(entity, 16);
    value17 = load<F32>(entity, 0);
    value18 = load<F32>(entity, 8);
    store<F32>(entity, 16, (value20 + ((value17 * 0.0f) + (value18 * 0.0f))));
    elapsed = load<F32>(entity, 20);
    value16 = load<F32>(entity, 4);
    value19 = load<F32>(entity, 12);
    store<F32>(entity, 20, (elapsed + ((value16 * 0.0f) + (value19 * 0.0f))));
    value21 = elapsed * 0.0f;
    value22 = value22 * 0.004;
    elapsed = F32(trigcosine(value22));
    value15 = F32(trigsine(value22));
    store<F32>(entity, 12, (value21 + ((value19 * elapsed) - (value16 * value15))));
    store<F32>(entity, 4, (value21 + ((value16 * elapsed) + (value19 * value15))));
    value16 = value20 * 0.0f;
    store<F32>(entity, 8, (value16 + ((value18 * elapsed) - (value17 * value15))));
    store<F32>(entity, 0, (value16 + ((value17 * elapsed) + (value18 * value15))));
    store<U8>(frame, 10, value5);
    store<U8>(frame, 9, value13);
    store<U8>(frame, 8, value14);
    if (value7) {
        composeflash(frame, value7);
        word0 = frame;
        elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 3))) / 255.0)));
        value15 = ((elapsed * (F32((F64(value5) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done16;
        }
        word1 = 0u;
    done16:;
        store<U8>(word0, 10, word1);
        word0 = frame;
        value15 = ((elapsed * (F32((F64(value13) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 1))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done18;
        }
        word1 = 0u;
    done18:;
        store<U8>(word0, 9, word1);
        word0 = frame;
        elapsed = ((elapsed * (F32((F64(value14) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 0))) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done20;
        }
        word1 = 0u;
    done20:;
        store<U8>(word0, 8, word1);
    }
    paths1600((frame + 40u), 28.0f, (frame + 8u));
    store<U64>(entity, 16, load<U64>(frame, 32));
    store<U64>(entity, 8, load<U64>(frame, 24));
    store<U64>(entity, 0, load<U64>(frame, 16));
    store<U8>(entity, 48, 1u);
    entity = load<U32>(frame, 76);
    store<U64>(frame, 24, (load<U64>((entity + 8u), 0u)));
    store<U64>(frame, 32, load<U64>(entity, 16));
    store<U64>(frame, 16, load<U64>(entity, 0));
    value22 = load<F64>(body, 8);
    store<U8>(entity, 48, 1u);
    value20 = load<F32>(entity, 16);
    value17 = load<F32>(entity, 0);
    value18 = load<F32>(entity, 8);
    store<F32>(entity, 16, (value20 + ((value17 * 0.0f) + (value18 * 0.0f))));
    elapsed = load<F32>(entity, 20);
    value16 = load<F32>(entity, 4);
    value19 = load<F32>(entity, 12);
    store<F32>(entity, 20, (elapsed + ((value16 * 0.0f) + (value19 * 0.0f))));
    value21 = elapsed * 0.0f;
    value22 = value22 * -0.006;
    elapsed = F32(trigcosine(value22));
    value15 = F32(trigsine(value22));
    store<F32>(entity, 12, (value21 + ((value19 * elapsed) - (value16 * value15))));
    store<F32>(entity, 4, (value21 + ((value16 * elapsed) + (value19 * value15))));
    value16 = value20 * 0.0f;
    store<F32>(entity, 8, (value16 + ((value18 * elapsed) - (value17 * value15))));
    store<F32>(entity, 0, (value16 + ((value17 * elapsed) + (value18 * value15))));
    store<U8>(frame, 10, value10);
    store<U8>(frame, 9, value11);
    store<U8>(frame, 8, value12);
    if (value7) {
        composeflash(frame, value7);
        word0 = frame;
        elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 3))) / 255.0)));
        value15 = ((elapsed * (F32((F64(value10) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done23;
        }
        word1 = 0u;
    done23:;
        store<U8>(word0, 10, word1);
        word0 = frame;
        value15 = ((elapsed * (F32((F64(value11) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 1))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done25;
        }
        word1 = 0u;
    done25:;
        store<U8>(word0, 9, word1);
        word0 = frame;
        elapsed = ((elapsed * (F32((F64(value12) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 0))) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done27;
        }
        word1 = 0u;
    done27:;
        store<U8>(word0, 8, word1);
    }
    paths1600((frame + 40u), 18.0f, (frame + 8u));
    store<U64>(entity, 16, load<U64>(frame, 32));
    store<U64>(entity, 8, load<U64>(frame, 24));
    store<U64>(entity, 0, load<U64>(frame, 16));
    store<U8>(entity, 48, 1u);
    entity = load<U32>(frame, 76);
    store<U64>(frame, 24, (load<U64>((entity + 8u), 0u)));
    store<U64>(frame, 32, load<U64>(entity, 16));
    store<U64>(frame, 16, load<U64>(entity, 0));
    value22 = load<F64>(body, 8);
    store<U8>(entity, 48, 1u);
    value20 = load<F32>(entity, 16);
    value17 = load<F32>(entity, 0);
    value18 = load<F32>(entity, 8);
    store<F32>(entity, 16, (value20 + ((value17 * 0.0f) + (value18 * 0.0f))));
    elapsed = load<F32>(entity, 20);
    value16 = load<F32>(entity, 4);
    value19 = load<F32>(entity, 12);
    store<F32>(entity, 20, (elapsed + ((value16 * 0.0f) + (value19 * 0.0f))));
    value21 = elapsed * 0.0f;
    value22 = value22 * 0.008;
    elapsed = F32(trigcosine(value22));
    value15 = F32(trigsine(value22));
    store<F32>(entity, 12, (value21 + ((value19 * elapsed) - (value16 * value15))));
    store<F32>(entity, 4, (value21 + ((value16 * elapsed) + (value19 * value15))));
    value16 = value20 * 0.0f;
    store<F32>(entity, 8, (value16 + ((value18 * elapsed) - (value17 * value15))));
    store<F32>(entity, 0, (value16 + ((value17 * elapsed) + (value18 * value15))));
    store<U8>(frame, 10, value6);
    store<U8>(frame, 9, value8);
    store<U8>(frame, 8, value9);
    if (value7) {
        composeflash(frame, value7);
        word0 = frame;
        elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 3))) / 255.0)));
        value15 = ((elapsed * (F32((F64(value6) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done30;
        }
        word1 = 0u;
    done30:;
        store<U8>(word0, 10, word1);
        word0 = frame;
        value15 = ((elapsed * (F32((F64(value8) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 1))) / 255.0)))) * 255.0f;
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done32;
        }
        word1 = 0u;
    done32:;
        store<U8>(word0, 9, word1);
        word0 = frame;
        elapsed = ((elapsed * (F32((F64(value9) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 0))) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done34;
        }
        word1 = 0u;
    done34:;
        store<U8>(word0, 8, word1);
    }
    paths1600((frame + 40u), 8.0f, (frame + 8u));
    store<U64>(entity, 16, load<U64>(frame, 32));
    store<U64>(entity, 8, load<U64>(frame, 24));
    store<U64>(entity, 0, load<U64>(frame, 16));
    store<U8>(entity, 48, 1u);
    canvasview{canvas}.settranslationbits((load<U64>((frame + 64u), 0u)));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 56));
    canvasview{canvas}.setmatrixab(load<U64>(frame, 48));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 80);
}

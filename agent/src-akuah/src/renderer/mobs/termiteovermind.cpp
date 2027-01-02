#include "functions.hpp"

// 世界繪製共用類型：termiteovermind

// 原函式 7446
void arttermiteovermind(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 time_ms;
    F64 value10 = 0, decimal1, decimal0, decimal3;
    F64 maximum;
    F64 minimum;
    F64 minimum2;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0, word1;
    U32 canvasid;
    U32 word2;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatey2;
    F32 canvastranslatex2;
    F32 value27 = 0, value28 = 0, value30 = 0, value31 = 0, real0;
    F32 canvasd2;
    F32 canvasa2;
    F32 canvasc2;
    F32 real1;
    U64 value32 = 0, value33 = 0, wide0;
    frame = clientmem::pushframe(80);
    value6 = F64(elapsed);
    store<F64>(body, 16, (load<F64>(body, 16) + value6));
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
    if (entity) {
        value12 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value12}.interpolating()) {
            real0 = entities::radiusview{value12}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value12}.target();
        elapsed = entities::radiusview{value12}.start();
        decimal1 = (time_ms - entities::radiusview{value12}.starttime()) / 120.0;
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
    value24 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value25 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value24 + value25)));
    value21 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value21 + (value24 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value21 + ((canvasa * elapsed) + value25)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value24 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value25 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value24 + value25)));
    value21 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value21 + (value24 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value21 + ((canvasb * elapsed) + value25)));
    if (entity) {
        value13 = entities::entityview{entity}.handle();
        value32 = (U64(((value13 & 32767u) ^ (value13 >> 15)))) * 3432918353ull;
        value32 = (value32 >> (32ull & 63)) ^ value32;
        value33 = (value32 & 127ull) * 72340172838076673ull;
        value12 = U32(value32) >> 7;
        value14 = entities::entityview{entity}.registry();
        value18 = load<U32>(value14, 432);
        value17 = load<U32>(value14, 440);
        value15 = load<U32>(value14, 428);
        value14 = 0u;
    repeat6:;
        value12 = value12 & value17;
        value32 = (load<U64>((value15 + value12), 0u)) ^ value33;
        value32 = ((value32 ^ 18446744073709551615ull) & (value32 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value32)) {
            do {
                value16 = value18 + ((((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value12) & value17) << 3);
                if (load<U32>(value16, 0) == value13) goto done7;
                value32 = (value32 - 1ull) & value32;
                wide0 = value32;
            } while (wide0 != 0ull);
        }
        value14 = value14 + 8u;
        value12 = value14 + value12;
        goto repeat6;
    done7:;
        word0 = load<U32>(value16, 4);
        value12 = (U32(load<U8>(word0, 12)) >> 1) & 1u;
        if (!load<U8>(body, 25)) goto done10;
        if (U32(load<U8>(body, 24)) == value12) goto done10;
        store<U32>(body, 28, 1065353216u);
    done10:;
        store<U8>(body, 25, 1u);
        store<U8>(body, 24, value12);
    }
    value5 = F64(load<F32>(body, 28));
    value4 = expmone((value6 * -0.006321630939469577));
    minimum = __builtin_wasm_min_f64((-value4), 1.0);
    value7 = U32(value4 > 0.0) ? 0.0 : minimum;
    value4 = ((0.0 - value5) * value7) + value5;
    if (!U32(value7 > 0.0)) goto done11;
    if (value4 != value5) goto done11;
    value4 = nextfloat(value5, 0.0);
done11:;
    value21 = F32(value4);
    store<F32>(body, 28, value21);
    canvasview{canvas}.setdirty(1u);
    canvastranslatey2 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    canvasd2 = canvasview{canvas}.d();
    value23 = canvastranslatey2 + ((elapsed * 0.0f) + (canvasd2 * 0.0f));
    canvasview{canvas}.settranslatey(value23);
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    canvasc2 = canvasview{canvas}.c();
    value24 = canvastranslatex2 + ((canvasa2 * 0.0f) + (canvasc2 * 0.0f));
    canvasview{canvas}.settranslatex(value24);
    value4 = (trigsine((F64(value21) * 12.566370614359172))) * 0.1;
    value5 = trigsine(value4);
    value30 = canvastranslatey2 * 0.0f;
    value21 = F32(trigcosine(value4));
    value22 = F32(value5);
    value25 = value30 + ((canvasd2 * value21) - (elapsed * value22));
    canvasview{canvas}.setd(value25);
    value31 = canvastranslatex2 * 0.0f;
    value26 = value31 + ((canvasc2 * value21) - (canvasa2 * value22));
    canvasview{canvas}.setc(value26);
    elapsed = value30 + ((elapsed * value21) + (canvasd2 * value22));
    canvasview{canvas}.setb(elapsed);
    value21 = value31 + ((canvasa2 * value21) + (canvasc2 * value22));
    canvasview{canvas}.seta(value21);
    store<U8>(frame, 50, 56u);
    store<U16>(frame, 48, 41415u);
    if (!entity) {
        value22 = load<F32>(body, 8);
        value5 = 51.0;
        value6 = 199.0;
        value7 = 161.0;
        value8 = 56.0;
        value9 = 51.0;
        decimal0 = 51.0;
        goto done12;
    }
    word0 = load<U32>(entity, 100);
    value13 = U32(load<U8>(word0, 14));
    value14 = frame + 24u;
    value12 = entities::entityview{entity}.flash();
    composeflash(value14, value12);
    value15 = U32(load<U8>(frame, 24));
    value16 = U32(load<U8>(frame, 25));
    value19 = U32(load<U8>(frame, 26));
    value20 = U32(load<U8>(frame, 27));
    composeflash(value14, value12);
    word0 = frame;
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 27))) / 255.0)));
    value13 = value13 & 1u;
    real1 = elapsed * (value13 ? 0.38823530077934265f : 0.21960784494876862f);
    value21 = (real1 + (F32((F64(U32(load<U8>(frame, 26))) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done14;
    }
    word1 = 0u;
done14:;
    value14 = word1;
    store<U8>(word0, 50, word1);
    word0 = frame;
    real1 = (elapsed * (value13 ? 0.9058823585510254f : 0.6313725709915161f)) + (F32((F64(U32(load<U8>(frame, 25))) / 255.0)));
    value21 = real1 * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done16;
    }
    word1 = 0u;
done16:;
    value17 = word1;
    store<U8>(word0, 49, word1);
    word0 = frame;
    elapsed = ((elapsed * (value13 ? 1.0f : 0.7803921699523926f)) + (F32((F64(U32(load<U8>(frame, 24))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done18;
    }
    word1 = 0u;
done18:;
    value18 = word1;
    store<U8>(word0, 48, word1);
    composeflash((frame + 24u), value12);
    value13 = entities::entityview{entity}.handle();
    value32 = (U64(((value13 & 32767u) ^ (value13 >> 15)))) * 3432918353ull;
    value32 = (value32 >> (32ull & 63)) ^ value32;
    value33 = (value32 & 127ull) * 72340172838076673ull;
    value12 = U32(value32) >> 7;
    elapsed = (1.0f - (F32((F64(value20) / 255.0)))) * 0.20000000298023224f;
    value21 = elapsed + (F32((F64(value19) / 255.0)));
    value23 = elapsed + (F32((F64(value16) / 255.0)));
    value24 = elapsed + (F32((F64(value15) / 255.0)));
    entity = entities::entityview{entity}.registry();
    value16 = load<U32>(entity, 432);
    value15 = load<U32>(entity, 440);
    elapsed = load<F32>(body, 8);
    value19 = load<U32>(entity, 428);
    entity = 0u;
repeat20:;
    value12 = value12 & value15;
    value32 = (load<U64>((value19 + value12), 0u)) ^ value33;
    value32 = ((value32 ^ 18446744073709551615ull) & (value32 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value32)) {
        do {
            value20 = value16 + ((((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value12) & value15) << 3);
            if (load<U32>(value20, 0) == value13) goto done21;
            value32 = (value32 - 1ull) & value32;
            wide0 = value32;
        } while (wide0 != 0ull);
    }
    entity = entity + 8u;
    value12 = entity + value12;
    goto repeat20;
done21:;
    value4 = expmone((value6 * -0.021400496636323946));
    value12 = U32(value4 > 0.0);
    value4 = __builtin_wasm_min_f64((-value4), 1.0);
    word2 = load<U32>(value20, 4);
    word2 = U32(load<U8>(word2, 12)) & 1u;
    value6 = word2 ? 1.0 : 0.0;
    value5 = F64(elapsed);
    elapsed = value21 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done24;
    }
    word0 = 0u;
done24:;
    entity = word0;
    value4 = value12 ? 0.0 : value4;
    value7 = value6 - value5;
    elapsed = value23 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done26;
    }
    word0 = 0u;
done26:;
    value12 = word0;
    value7 = value7 * value4;
    value15 = U32(value4 > 0.0);
    elapsed = value24 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done28;
    }
    word0 = 0u;
done28:;
    value13 = word0;
    value4 = value7 + value5;
    if (!value15) goto done30;
    if (value4 != value5) goto done30;
    value4 = nextfloat(value5, value6);
done30:;
    value22 = F32(value4);
    store<F32>(body, 8, value22);
    value8 = F64(value14);
    value7 = F64(value17);
    value6 = F64(value18);
    value9 = F64(value12);
    value5 = F64(value13);
    value23 = canvasview{canvas}.translatey();
    value25 = canvasview{canvas}.d();
    elapsed = canvasview{canvas}.b();
    value24 = canvasview{canvas}.translatex();
    value26 = canvasview{canvas}.c();
    value21 = canvasview{canvas}.a();
    decimal0 = F64(entity);
done12:;
    value4 = decimal0;
    value10 = load<F64>(body, 16);
    canvasview{canvas}.savetransform(frame, 24);
    canvasview{canvas}.setdirty(1u);
    value27 = value25 * 0.0f;
    canvasview{canvas}.settranslatey((value23 + ((elapsed * 4.0f) + value27)));
    value28 = value26 * 0.0f;
    canvasview{canvas}.settranslatex((value24 + ((value21 * 4.0f) + value28)));
    value23 = value23 * 0.0f;
    canvasview{canvas}.setd((value23 + ((elapsed * 0.0f) + value25)));
    value24 = value24 * 0.0f;
    canvasview{canvas}.setc((value24 + ((value21 * 0.0f) + value26)));
    canvasview{canvas}.setb((value23 + (elapsed + value27)));
    canvasview{canvas}.seta((value24 + (value21 + value28)));
    word0 = frame;
    value4 = (__builtin_sqrt((value4 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done31;
    }
    word1 = 0u;
done31:;
    value12 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((value9 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((value5 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value12);
    store<U16>(frame, 12, U32(load<U16>(frame, 16)));
    setstrokecolor(canvas, (frame + 12u));
    canvasview{canvas}.setlinewidthbits(1077936128u);
    setlinewidth(canvasview{canvas}.id(), 3.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 0.0f, -3.5f);
    applytransform(canvas);
    value4 = trigcosine((value10 * 0.03));
    value5 = trigcosine((value10 * 0.01));
    canvasid = canvasview{canvas}.id();
    decimal3 = F64((F32(((value5 * -0.5) + 0.5))));
    minimum2 = __builtin_wasm_min_f64(F64(value22), 1.0);
    value5 = U32(value22 < 0.0f) ? 0.0 : minimum2;
    elapsed = F32(((decimal3 * (1.0 - value5)) + (value5 * (F64((F32(((value4 * -0.5) + 0.5))))))));
    value21 = 10.0f - elapsed;
    elapsed = 5.0f - elapsed;
    quadraticpath(canvasid, 5.5f, (value21 * -0.5f), 11.0f, (elapsed * -0.5f));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 0.0f, 3.5f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 5.5f, (value21 * 0.5f), 11.0f, (elapsed * 0.5f));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    canvasview{canvas}.restoretransform(frame, 24);
    canvasview{canvas}.setdirty(1u);
    word0 = frame;
    value4 = (__builtin_sqrt((value8 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done39;
    }
    word1 = 0u;
done39:;
    value12 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((value7 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done41;
    }
    word1 = 0u;
done41:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((value6 / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done43;
    }
    word1 = 0u;
done43:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value12);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, (frame + 8u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 14.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 6, U32(load<U8>(frame, 50)));
    store<U16>(frame, 4, U32(load<U16>(frame, 48)));
    setfillcolor(canvas, (frame + 4u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 11.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.settranslationbits(load<U64>(frame, 72));
    canvasview{canvas}.setmatrixcd((load<U64>((frame + 64u), 0u)));
    canvasview{canvas}.setmatrixab(load<U64>(frame, 56));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 80);
}

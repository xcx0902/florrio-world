#include "functions.hpp"

// 世界繪製共用類型：starfish

// 原函式 7408
void artstarfish(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 word1, word2;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value24 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 real0, real1;
    frame = clientmem::pushframe(272);
    savecanvas(canvasview{canvas}.id());
    value18 = copymemory(((frame + 80u) | 4u), canvas, 184u);
    if (entity) {
        value9 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value9}.interpolating()) {
            real0 = entities::radiusview{value9}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value9}.target();
        value20 = entities::radiusview{value9}.start();
        decimal1 = (time_ms - entities::radiusview{value9}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value20))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value20)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value20 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value22 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value24 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value22 + value24)));
    value19 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value19 + (value22 + (value20 * canvasc))));
    canvasview{canvas}.seta((value19 + ((canvasa * value20) + value24)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value22 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value24 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value22 + value24)));
    value19 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value19 + (value22 + (value20 * canvasd))));
    canvasview{canvas}.setb((value19 + ((canvasb * value20) + value24)));
    if (!entity) goto branch6;
    value15 = frame + 72u;
    value9 = entities::entityview{entity}.flash();
    composeflash(value15, value9);
    value11 = U32(load<U8>(frame, 72));
    value12 = U32(load<U8>(frame, 73));
    value10 = U32(load<U8>(frame, 74));
    value14 = U32(load<U8>(frame, 75));
    composeflash(value15, value9);
    value20 = 1.0f - (F32((F64(value14) / 255.0)));
    value19 = ((value20 * 0.3019607961177826f) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done7;
    }
    word0 = 0u;
done7:;
    value10 = word0;
    value19 = ((value20 * 0.30980393290519714f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done9;
    }
    word0 = 0u;
done9:;
    value12 = word0;
    value20 = ((value20 * 0.8196078538894653f) + (F32((F64(value11) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done11;
    }
    word0 = 0u;
done11:;
    value11 = word0;
    value20 = 1.0f - (F32((F64(U32(load<U8>(frame, 75))) / 255.0)));
    value19 = ((value20 * 0.42352941632270813f) + (F32((F64(U32(load<U8>(frame, 74))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done13;
    }
    word0 = 0u;
done13:;
    value14 = word0;
    value19 = ((value20 * 0.4627451002597809f) + (F32((F64(U32(load<U8>(frame, 73))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done15;
    }
    word0 = 0u;
done15:;
    value16 = word0;
    value20 = ((value20 * 0.8313725590705872f) + (F32((F64(U32(load<U8>(frame, 72))) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done17;
    }
    word0 = 0u;
done17:;
    value17 = word0;
    word0 = body;
    word1 = 5u;
    value13 = load<U32>(entity, 64);
    if (!value13) goto done19;
    word1 = 1u;
    value4 = F64((F32((F64(U32(load<U8>(value13, 12))) / 255.0))));
    if (value4 < 0.2) goto done19;
    word1 = 2u;
    if (value4 < 0.4) goto done19;
    word1 = 3u;
    if (value4 < 0.6) goto done19;
    word1 = U32(value4 < 0.8) ? 4u : 5u;
done19:;
    entity = word1;
    store<U32>(word0, 8, word1);
    if (load<U8>(value9, 24)) {
        store<U32>(body, 12, 1065353216u);
        store<F32>(body, 28, (U32(entity > 4u) ? 1.0f : 0.0f));
        store<F32>(body, 24, (U32(entity > 2u) ? 1.0f : 0.0f));
        store<F32>(body, 20, (U32(entity > 1u) ? 1.0f : 0.0f));
        store<F32>(body, 16, (U32(entity > 3u) ? 1.0f : 0.0f));
        goto done5;
    }
    value5 = F64(load<F32>(body, 12));
    value4 = expmone((F64(elapsed) * -0.021400496636323946));
    minimum = __builtin_wasm_min_f64((-value4), 1.0);
    value6 = U32(value4 > 0.0) ? 0.0 : minimum;
    value4 = ((1.0 - value5) * value6) + value5;
    if (!U32(value6 > 0.0)) {
        store<F32>(body, 12, F32(value4));
        value4 = F64(load<F32>(body, 16));
        store<F32>(body, 16, (F32(((((U32(entity > 3u) ? 1.0 : 0.0) - value4) * value6) + value4))));
        value4 = F64(load<F32>(body, 20));
        store<F32>(body, 20, (F32(((((U32(entity > 1u) ? 1.0 : 0.0) - value4) * value6) + value4))));
        value4 = F64(load<F32>(body, 24));
        store<F32>(body, 24, (F32(((((U32(entity > 2u) ? 1.0 : 0.0) - value4) * value6) + value4))));
        value4 = F64(load<F32>(body, 28));
        store<F32>(body, 28, (F32(((((U32(entity > 4u) ? 1.0 : 0.0) - value4) * value6) + value4))));
        goto done5;
    }
    word0 = body;
    if (value4 == value5) {
        decimal1 = nextfloat(value5, 1.0);
        goto done22;
    }
    decimal1 = value4;
done22:;
    store<F32>(word0, 12, F32(decimal1));
    word0 = body;
    value7 = U32(entity > 3u) ? 1.0 : 0.0;
    value5 = F64(load<F32>(body, 16));
    value4 = ((value7 - value5) * value6) + value5;
    if (value4 == value5) {
        decimal1 = nextfloat(value5, value7);
        goto done23;
    }
    decimal1 = value4;
done23:;
    store<F32>(word0, 16, F32(decimal1));
    word0 = body;
    value7 = U32(entity > 1u) ? 1.0 : 0.0;
    value5 = F64(load<F32>(body, 20));
    value4 = ((value7 - value5) * value6) + value5;
    if (value4 == value5) {
        decimal1 = nextfloat(value5, value7);
        goto done24;
    }
    decimal1 = value4;
done24:;
    store<F32>(word0, 20, F32(decimal1));
    word0 = body;
    value7 = U32(entity > 2u) ? 1.0 : 0.0;
    value5 = F64(load<F32>(body, 24));
    value4 = ((value7 - value5) * value6) + value5;
    if (value4 == value5) {
        decimal1 = nextfloat(value5, value7);
        goto done25;
    }
    decimal1 = value4;
done25:;
    store<F32>(word0, 24, F32(decimal1));
    word0 = body;
    value5 = U32(entity > 4u) ? 1.0 : 0.0;
    value4 = F64(load<F32>(body, 28));
    value6 = ((value5 - value4) * value6) + value4;
    if (value6 == value4) {
        decimal1 = nextfloat(value4, value5);
        goto done26;
    }
    decimal1 = value6;
done26:;
    store<F32>(word0, 28, F32(decimal1));
    goto done5;
branch6:;
    store<U64>(body, 12, 4575657222473777152ull);
    store<U32>(body, 28, 1065353216u);
    store<U64>(body, 20, 4575657222473777152ull);
    value10 = 77u;
    value12 = 79u;
    value11 = 209u;
    value14 = 108u;
    value16 = 118u;
    value17 = 212u;
done5:;
    beginpath(canvasview{canvas}.id());
    elapsed = load<F32>(body, 16);
    value20 = load<F32>(body, 12);
    applytransform(canvas);
    canvasid = canvasview{canvas}.id();
    minimum2 = __builtin_wasm_min_f64(F64(value20), 1.0);
    value4 = U32(value20 < 0.0f) ? 0.0 : minimum2;
    value20 = F32((((1.0 - value4) * 0.5) + value4));
    value19 = value20 * 30.0f;
    value20 = value20 * 0.0f;
    movepath(canvasid, value19, value20);
    applytransform(canvas);
    canvasid2 = canvasview{canvas}.id();
    real1 = value19;
    minimum3 = __builtin_wasm_min_f64(F64(elapsed), 1.0);
    value4 = U32(elapsed < 0.0f) ? 0.0 : minimum3;
    elapsed = F32((((1.0 - value4) * 0.5) + value4));
    value19 = elapsed * 9.270508766174316f;
    elapsed = elapsed * 28.531696319580078f;
    quadraticpath(canvasid2, (F32(((F64((real1 + value19))) * 0.05))), (F32(((F64((value20 + elapsed))) * 0.05))), value19, elapsed);
    value13 = body + 12u;
    entity = 1u;
    do {
        value9 = entity + 1u;
        value15 = value9 == 5u;
        elapsed = load<F32>((value13 + ((value15 ? 0u : value9) << 2)), 0u);
        value20 = load<F32>((value13 + (entity << 2)), 0u);
        applytransform(canvas);
        value19 = F32(((F64(S32(entity)) * 6.283185307179586) / 5.0));
        value21 = sinef(value19);
        value19 = cosinef(value19);
        canvasid3 = canvasview{canvas}.id();
        minimum4 = __builtin_wasm_min_f64(F64(value20), 1.0);
        value4 = U32(value20 < 0.0f) ? 0.0 : minimum4;
        value20 = F32((((1.0 - value4) * 0.5) + value4));
        value19 = (value19 * 30.0f) * value20;
        value20 = (value21 * 30.0f) * value20;
        linepath(canvasid3, value19, value20);
        applytransform(canvas);
        value21 = F32(((F64(S32(value9)) * 6.283185307179586) / 5.0));
        value22 = sinef(value21);
        value21 = cosinef(value21);
        canvasid4 = canvasview{canvas}.id();
        real1 = value19;
        minimum5 = __builtin_wasm_min_f64(F64(elapsed), 1.0);
        value4 = U32(elapsed < 0.0f) ? 0.0 : minimum5;
        elapsed = F32((((1.0 - value4) * 0.5) + value4));
        value19 = (value21 * 30.0f) * elapsed;
        elapsed = (value22 * 30.0f) * elapsed;
        quadraticpath(canvasid4, (F32(((F64((real1 + value19))) * 0.05))), (F32(((F64((value20 + elapsed))) * 0.05))), value19, elapsed);
        entity = value9;
    } while (!value15);
    closepath(canvasview{canvas}.id());
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    canvasview{canvas}.setlinewidthbits(1092616192u);
    setlinewidth(canvasview{canvas}.id(), 10.0f);
    word0 = frame;
    value4 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done30;
    }
    word1 = 0u;
done30:;
    entity = word1;
    store<U8>(word0, 30, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done32;
    }
    word1 = 0u;
done32:;
    value9 = word1;
    store<U8>(word0, 65, word1);
    word0 = frame;
    value4 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done34;
    }
    word1 = 0u;
done34:;
    value13 = word1;
    store<U8>(word0, 64, word1);
    store<U8>(frame, 66, entity);
    store<U16>(frame, 28, U32(load<U16>(frame, 64)));
    setfillcolor(canvas, (frame + 28u));
    store<U8>(frame, 26, entity);
    store<U8>(frame, 57, value9);
    store<U8>(frame, 56, value13);
    store<U8>(frame, 58, entity);
    store<U16>(frame, 24, U32(load<U16>(frame, 56)));
    setstrokecolor(canvas, (frame + 24u));
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    canvasview{canvas}.setlinewidthbits(1084227584u);
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    store<U8>(frame, 22, value10);
    store<U8>(frame, 49, value12);
    store<U8>(frame, 48, value11);
    store<U8>(frame, 50, value10);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setfillcolor(canvas, (frame + 20u));
    store<U8>(frame, 18, value10);
    store<U8>(frame, 41, value12);
    store<U8>(frame, 40, value11);
    store<U8>(frame, 42, value10);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setstrokecolor(canvas, (frame + 16u));
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    store<U8>(frame, 14, value14);
    store<U8>(frame, 33, value16);
    store<U8>(frame, 32, value17);
    store<U8>(frame, 34, value14);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(canvas, (frame + 12u));
    entity = 0u;
    do {
        value9 = body + (entity << 2);
        value20 = load<F32>((value9 + 12u), 0u);
        value19 = F32(((F64(S32(entity)) * 6.283185307179586) / 5.0));
        elapsed = sinef(value19);
        value19 = cosinef(value19);
        if (F64(value20) >= 0.8) {
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            arcpath(canvasview{canvas}.id(), (value19 * 25.0f), (elapsed * 25.0f), 2.0f, 0.0f, 6.2831854820251465f, 0u);
            fillpath(canvasview{canvas}.id());
            real0 = load<F32>(value9, 12);
            goto done37;
        }
        real0 = value20;
    done37:;
        if (real0 >= 0.5f) {
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            arcpath(canvasview{canvas}.id(), (value19 * 18.0f), (elapsed * 18.0f), 3.0f, 0.0f, 6.2831854820251465f, 0u);
            fillpath(canvasview{canvas}.id());
        }
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        arcpath(canvasview{canvas}.id(), (value19 * 9.0f), (elapsed * 9.0f), 4.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        ++entity;
        word0 = entity;
    } while (word0 != 5u);
    body = copymemory(canvas, value18, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    clientmem::popframe(frame, 272);
}

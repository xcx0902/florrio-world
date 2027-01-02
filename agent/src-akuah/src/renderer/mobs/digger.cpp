#include "functions.hpp"

// 世界繪製共用類型：digger

// 原函式 7413
void artdigger(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 minimum;
    F64 elapsedcast;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 elapsedcast2;
    F64 minimum7;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatey;
    F32 canvasa;
    F32 canvasc;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 canvastranslatex;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, real0, real1;
    U32 frame = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    U32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    U32 value36 = 0, word0, word1, word2;
    U64 value37 = 0, value38 = 0, wide0;
    frame = clientmem::pushframe(448);
    savecanvas(canvasview{canvas}.id());
    value34 = copymemory(((frame + 256u) | 4u), canvas, 184u);
    store<U32>(frame, 240, 0u);
    store<U32>(frame, 248, 0u);
    store<U16>(frame, 244, 0u);
    if (!entity) {
        value8 = 1.0f;
        word0 = 10066329u;
        goto done2;
    }
    value28 = entities::entityview{entity}.flash();
    value25 = entities::entityview{entity}.pose();
    if (!entities::poseview{value25}.ready()) {
        mathusers452(value25);
    }
    value11 = F32(entities::poseview{value25}.worldangle());
    value25 = entities::entityview{entity}.radius();
    if (!entities::radiusview{value25}.interpolating()) {
        real0 = entities::radiusview{value25}.target();
        goto done5;
    }
    time_ms = clockms();
    real0 = entities::radiusview{value25}.target();
    value8 = entities::radiusview{value25}.start();
    decimal1 = (time_ms - entities::radiusview{value25}.starttime()) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value8))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value8)));
done5:;
    value13 = real0;
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    value14 = reinterpret_cast<F32(*)(U32)>(word1)(body);
    canvasview{canvas}.setdirty(1u);
    value4 = F64((-value11));
    value5 = trigsine(value4);
    canvasb = canvasview{canvas}.b();
    canvasd = canvasview{canvas}.d();
    value4 = trigcosine(value4);
    canvastranslatey = canvasview{canvas}.translatey();
    value15 = canvastranslatey + ((canvasb * 0.0f) + (canvasd * 0.0f));
    value16 = canvastranslatey * 0.0f;
    value10 = F32(value4);
    value12 = F32(value5);
    value18 = value16 + ((canvasb * value10) + (canvasd * value12));
    value19 = value18 * 0.0f;
    value16 = value16 + ((canvasd * value10) - (canvasb * value12));
    value20 = value16 * 0.0f;
    canvasview{canvas}.settranslatey((value15 + (value19 + value20)));
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    canvasc = canvasview{canvas}.c();
    value21 = canvastranslatex + ((canvasa * 0.0f) + (canvasc * 0.0f));
    value17 = canvastranslatex * 0.0f;
    value22 = value17 + ((canvasa * value10) + (canvasc * value12));
    value23 = value22 * 0.0f;
    value9 = value17 + ((canvasc * value10) - (canvasa * value12));
    value10 = value9 * 0.0f;
    canvasview{canvas}.settranslatex((value21 + (value23 + value10)));
    value12 = value15 * 0.0f;
    value8 = value13 / value14;
    canvasview{canvas}.setd((value12 + (value19 + (value8 * value16))));
    value13 = value21 * 0.0f;
    canvasview{canvas}.setc((value13 + (value23 + (value8 * value9))));
    canvasview{canvas}.setb((value12 + ((value18 * value8) + value20)));
    canvasview{canvas}.seta((value13 + ((value22 * value8) + value10)));
    composeflash((frame + 48u), value28);
    value30 = load<U32>(frame, 48);
    store<U32>(frame, 242, value30);
    value25 = entities::entityview{entity}.handle();
    value37 = (U64(((value25 & 32767u) ^ (value25 >> 15)))) * 3432918353ull;
    value37 = (value37 >> (32ull & 63)) ^ value37;
    value38 = (value37 & 127ull) * 72340172838076673ull;
    value26 = U32(value37) >> 7;
    value28 = value30 >> 16;
    value32 = value30 >> 8;
    value33 = value30 >> 24;
    value27 = entities::entityview{entity}.registry();
    value31 = load<U32>(value27, 432);
    value29 = load<U32>(value27, 440);
    value35 = load<U32>(value27, 428);
    value27 = 0u;
repeat7:;
    value26 = value26 & value29;
    value37 = (load<U64>((value35 + value26), 0u)) ^ value38;
    value37 = ((value37 ^ 18446744073709551615ull) & (value37 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value37)) {
        do {
            value36 = value31 + ((((U32(U64(__builtin_ctzg(value37, 64))) >> 3) + value26) & value29) << 3);
            if (load<U32>(value36, 0) == value25) goto done8;
            value37 = (value37 - 1ull) & value37;
            wide0 = value37;
        } while (wide0 != 0ull);
    }
    value27 = value27 + 8u;
    value26 = value27 + value26;
    goto repeat7;
done8:;
    word0 = frame;
    word1 = 2u;
    word2 = load<U32>(value36, 4);
    value25 = load<U8>(word2, 12);
    if ((value25 & 2u)) goto done11;
    word1 = 1u;
    if ((value25 & 1u)) goto done11;
    word1 = 0u;
done11:;
    value27 = word1;
    store<U8>(word0, 240, word1);
    store<F32>(frame, 248, value11);
    word1 = load<U32>(entity, 64);
    value26 = !load<U8>(word1, 12);
    store<U8>(frame, 241, value26);
    word0 = (value25 & 4u) ? 13576489u : 10066329u;
done2:;
    value25 = word0;
    value29 = body + 8u;
    paths1318(canvas, elapsed, value29, (frame + 240u));
    savecanvas(canvasview{canvas}.id());
    value31 = copymemory(((frame + 48u) | 4u), canvas, 184u);
    value9 = 1.0f - (F32((F64(value33) / 255.0)));
    value12 = F32(((F64((value28 & 255u))) / 255.0));
    value10 = ((value9 * (F32(((F64((value25 & 255u))) / 255.0)))) + value12) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done12;
    }
    word0 = 0u;
done12:;
    value28 = word0;
    value13 = F32(((F64((value30 & 255u))) / 255.0));
    value10 = ((value9 * (F32(((F64((value25 >> 16))) / 255.0)))) + value13) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done14;
    }
    word0 = 0u;
done14:;
    entity = word0;
    value14 = F32(((F64((value32 & 255u))) / 255.0));
    value10 = ((value9 * (F32(((F64(((value25 >> 8) & 255u))) / 255.0)))) + value14) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done16;
    }
    word0 = 0u;
done16:;
    value25 = word0;
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    value8 = 3.0f / value8;
    store<F32>(canvas, 60, value8);
    setlinewidth(canvasview{canvas}.id(), value8);
    store<U8>(frame, 22, value28);
    store<U8>(frame, 42, value28);
    store<U8>(frame, 40, entity);
    store<U8>(frame, 41, value25);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setfillcolor(canvas, (frame + 20u));
    word0 = frame;
    real1 = value9;
    value4 = (__builtin_sqrt((F64(value28) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word2 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done20;
    }
    word2 = 0u;
done20:;
    value8 = ((real1 * (F32((F64(word2) / 255.0)))) + value12) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done19;
    }
    word1 = 0u;
done19:;
    value28 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    real1 = value9;
    value4 = (__builtin_sqrt((F64(value25) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word2 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done24;
    }
    word2 = 0u;
done24:;
    value8 = ((real1 * (F32((F64(word2) / 255.0)))) + value14) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    real1 = value9;
    value4 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word2 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done28;
    }
    word2 = 0u;
done28:;
    value8 = ((real1 * (F32((F64(word2) / 255.0)))) + value13) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done27;
    }
    word1 = 0u;
done27:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, value28);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setstrokecolor(canvas, (frame + 16u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 25.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    if (value26) {
        value5 = F64(load<F32>(body, 20));
        value4 = expmone((F64(elapsed) * -0.013388613078852581));
        minimum = __builtin_wasm_min_f64((-value4), 1.0);
        value6 = U32(value4 > 0.0) ? 0.0 : minimum;
        value4 = ((0.0 - value5) * value6) + value5;
        entity = value6 > 0.0;
        if (!entity) goto done33;
        if (value4 != value5) goto done33;
        value4 = nextfloat(value5, 0.0);
    done33:;
        value8 = F32(value4);
        store<F32>(body, 20, value8);
        value5 = F64(load<F32>(body, 24));
        value4 = ((0.0 - value5) * value6) + value5;
        if (!entity) goto done31;
        if (value4 != value5) goto done31;
        value4 = nextfloat(value5, 0.0);
        goto done31;
    }
    if (value27 & 1u) {
        value5 = F64(load<F32>(body, 20));
        elapsedcast = F64(elapsed);
        value4 = expmone((elapsedcast * -0.030649537425959442));
        minimum2 = __builtin_wasm_min_f64((-value4), 1.0);
        value7 = U32(value4 > 0.0) ? 0.0 : minimum2;
        value4 = ((1.0 - value5) * value7) + value5;
        if (!U32(value7 > 0.0)) goto done35;
        if (value4 != value5) goto done35;
        value4 = nextfloat(value5, 1.0);
    done35:;
        value8 = F32(value4);
        store<F32>(body, 20, value8);
        value5 = F64(load<F32>(body, 24));
        value4 = expmone((elapsedcast * -0.013388613078852581));
        minimum3 = __builtin_wasm_min_f64((-value4), 1.0);
        value6 = U32(value4 > 0.0) ? 0.0 : minimum3;
        value4 = ((0.0 - value5) * value6) + value5;
        if (!U32(value6 > 0.0)) goto done31;
        if (value4 != value5) goto done31;
        value4 = nextfloat(value5, 0.0);
        goto done31;
    }
    value7 = F64(elapsed);
    value4 = expmone((value7 * -0.013388613078852581));
    minimum4 = __builtin_wasm_min_f64((-value4), 1.0);
    value6 = U32(value4 > 0.0) ? 0.0 : minimum4;
    value4 = F64(load<F32>(body, 20));
    value5 = ((0.0 - value4) * value6) + value4;
    entity = U32(U32(value6 > 0.0) & U32(value5 == value4));
    if (value27 & 2u) {
        word0 = body;
        if (entity) {
            decimal1 = nextfloat(value4, 0.0);
            goto done37;
        }
        decimal1 = value5;
    done37:;
        value8 = F32(decimal1);
        store<F32>(word0, 20, value8);
        value5 = F64(load<F32>(body, 24));
        value4 = expmone((value7 * -0.030649537425959442));
        minimum5 = __builtin_wasm_min_f64((-value4), 1.0);
        value6 = U32(value4 > 0.0) ? 0.0 : minimum5;
        value4 = ((1.0 - value5) * value6) + value5;
        if (!U32(value6 > 0.0)) goto done31;
        if (value4 != value5) goto done31;
        value4 = nextfloat(value5, 1.0);
        goto done31;
    }
    word0 = body;
    if (entity) {
        decimal1 = nextfloat(value4, 0.0);
        goto done38;
    }
    decimal1 = value5;
done38:;
    value8 = F32(decimal1);
    store<F32>(word0, 20, value8);
    value5 = F64(load<F32>(body, 24));
    value4 = ((0.0 - value5) * value6) + value5;
    if (!U32(value6 > 0.0)) goto done31;
    if (value4 != value5) goto done31;
    value4 = nextfloat(value5, 0.0);
done31:;
    value9 = F32(value4);
    store<F32>(body, 24, value9);
    if (!U32(F64(value8) < 0.0001)) goto done39;
    if (!U32(F64(value9) < 0.0001)) goto done39;
    store<U64>(body, 20, 0ull);
done39:;
    if (!value26) {
        value8 = load<F32>(value29, 0);
        value4 = expmone((F64(elapsed) * -0.013388613078852581));
        value7 = F64(cosinef(value11));
        value5 = F64(value8);
        minimum6 = __builtin_wasm_min_f64((-value4), 1.0);
        value6 = U32(value4 > 0.0) ? 0.0 : minimum6;
        value4 = ((value7 - value5) * value6) + value5;
        entity = value6 > 0.0;
        if (!entity) goto done41;
        if (value4 != value5) goto done41;
        value4 = nextfloat(value5, value7);
    done41:;
        store<F32>(body, 8, F32(value4));
        value8 = load<F32>(body, 12);
        value7 = F64(sinef(value11));
        value5 = F64(value8);
        value4 = ((value7 - value5) * value6) + value5;
        if (!entity) goto done42;
        if (value4 != value5) goto done42;
        value4 = nextfloat(value5, value7);
    done42:;
        store<F32>(body, 12, F32(value4));
    }
    entity = copymemory(canvas, value31, 178u);
    beginpath(load<U32>(entity, 228));
    restorecanvas(load<U32>(entity, 228));
    savecanvas(load<U32>(entity, 228));
    canvas = copymemory(((frame + 48u) | 4u), entity, 184u);
    if (!U32(load<F32>(body, 20) > 0.0f)) {
        if (!U32(load<F32>(body, 24) > 0.0f)) goto done43;
    }
    beginpath(load<U32>(entity, 228));
    value11 = load<F32>(body, 24);
    applytransform(entity);
    movepath(load<U32>(entity, 228), -14.0f, ((value11 * 9.0f) + -14.0f));
    value11 = load<F32>(body, 20);
    applytransform(entity);
    linepath(load<U32>(entity, 228), 0.0f, ((value11 * 9.0f) + -14.0f));
    value11 = load<F32>(body, 24);
    applytransform(entity);
    linepath(load<U32>(entity, 228), 14.0f, ((value11 * 9.0f) + -14.0f));
    applytransform(entity);
    linepath(load<U32>(entity, 228), 14.0f, 6.0f);
    applytransform(entity);
    linepath(load<U32>(entity, 228), -14.0f, 6.0f);
    closepath(load<U32>(entity, 228));
    clippath(load<U32>(entity, 228));
done43:;
    paths2523(entity, -7.0f, value29, value26);
    paths2523(entity, 7.0f, value29, value26);
    entity = copymemory(entity, canvas, 178u);
    beginpath(load<U32>(entity, 228));
    restorecanvas(load<U32>(entity, 228));
    savecanvas(load<U32>(entity, 228));
    canvas = copymemory(((frame + 48u) | 4u), entity, 184u);
    store<U8>(entity, 48, 1u);
    value9 = load<F32>(entity, 20);
    value10 = load<F32>(entity, 4);
    value12 = value10 * 0.0f;
    value11 = load<F32>(entity, 12);
    store<F32>(entity, 20, (value9 + (value12 + (value11 * 10.0f))));
    value13 = load<F32>(entity, 16);
    value14 = load<F32>(entity, 0);
    value15 = value14 * 0.0f;
    value8 = load<F32>(entity, 8);
    store<F32>(entity, 16, (value13 + (value15 + (value8 * 10.0f))));
    value9 = value9 * 0.0f;
    store<F32>(entity, 12, (value9 + (value12 + value11)));
    value12 = value13 * 0.0f;
    store<F32>(entity, 8, (value12 + (value15 + value8)));
    store<F32>(entity, 4, (value9 + (value10 + (value11 * 0.0f))));
    store<F32>(entity, 0, (value12 + (value14 + (value8 * 0.0f))));
    elapsedcast2 = F64(elapsed);
    value5 = -5.0;
    if (value26) goto done45;
    if ((value27 & 1u)) goto done45;
    value5 = (value27 & 2u) ? -3.0 : 5.0;
done45:;
    value6 = F64(load<F32>(body, 16));
    value4 = expmone((elapsedcast2 * -0.030649537425959442));
    minimum7 = __builtin_wasm_min_f64((-value4), 1.0);
    value7 = U32(value4 > 0.0) ? 0.0 : minimum7;
    value4 = ((value5 - value6) * value7) + value6;
    if (!U32(value7 > 0.0)) goto done46;
    if (value4 != value6) goto done46;
    value4 = nextfloat(value6, value5);
done46:;
    store<F32>(body, 16, F32(value4));
    beginpath(load<U32>(entity, 228));
    applytransform(entity);
    movepath(load<U32>(entity, 228), -6.0f, 0.0f);
    elapsed = load<F32>(body, 16);
    applytransform(entity);
    quadraticpath(load<U32>(entity, 228), 0.0f, elapsed, 6.0f, 0.0f);
    store<U8>(frame, 14, 34u);
    store<U8>(frame, 26, 34u);
    store<U16>(frame, 24, 8738u);
    store<U16>(frame, 12, 8738u);
    setstrokecolor(entity, (frame + 12u));
    store<U32>(entity, 60, 1069547520u);
    setlinewidth(load<U32>(entity, 228), 1.5f);
    if (load<U32>(entity, 52) != 2u) {
        store<U32>(entity, 52, 2u);
        setlinecap(load<U32>(entity, 228), 2u);
    }
    applytransform(entity);
    strokepath(load<U32>(entity, 228));
    body = copymemory(entity, canvas, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    body = copymemory(body, value34, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    clientmem::popframe(frame, 448);
}

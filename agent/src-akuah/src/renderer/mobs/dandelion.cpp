#include "functions.hpp"

// 世界繪製共用類型：dandelion

// 原函式 7425
void artdandelion(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2, word4;
    F32 value11 = 0, value12 = 0, value13 = 0, value15 = 0, real0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 real1, real2;
    F64 value16 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(96);
    canvasview{canvas}.savetransform(frame, 72);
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
    canvasview{canvas}.setlinewidthbits(1084227584u);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value13 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value15 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value13 + value15)));
    value11 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value11 + (value13 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value11 + ((canvasa * elapsed) + value15)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value13 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value15 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value13 + value15)));
    value11 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value11 + (value13 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value11 + ((canvasb * elapsed) + value15)));
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (!entity) {
        canvasview{canvas}.setlinewidthbits(1088421888u);
        setlinewidth(canvasview{canvas}.id(), 7.0f);
        store<U8>(frame, 18, 51u);
        store<U8>(frame, 58, 51u);
        store<U16>(frame, 56, 13107u);
        store<U16>(frame, 16, 13107u);
        setstrokecolor(canvas, (frame + 16u));
        value6 = 255u;
        value7 = 255u;
        value8 = 255u;
        goto done8;
    }
    composeflash((frame + 64u), entities::entityview{entity}.flash());
    body = U32(load<U8>(frame, 64));
    value5 = U32(load<U8>(frame, 65));
    value6 = U32(load<U8>(frame, 66));
    value7 = U32(load<U8>(frame, 67));
    canvasview{canvas}.setlinewidthbits(1088421888u);
    setlinewidth(canvasview{canvas}.id(), 7.0f);
    store<U8>(frame, 22, 51u);
    store<U8>(frame, 58, 51u);
    store<U16>(frame, 56, 13107u);
    store<U16>(frame, 20, 13107u);
    setstrokecolor(canvas, (frame + 20u));
    elapsed = 1.0f - (F32((F64(value7) / 255.0)));
    value11 = (elapsed + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done10;
    }
    word0 = 0u;
done10:;
    value6 = word0;
    value11 = (elapsed + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done12;
    }
    word0 = 0u;
done12:;
    value7 = word0;
    elapsed = (elapsed + (F32((F64(body) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done14;
    }
    word0 = 0u;
done14:;
    value8 = word0;
    value5 = entities::entityview{entity}.handle() & 32767u;
    if (!value5) {
    done8:;
        value5 = 1u;
    }
    body = 0u;
    do {
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        value12 = F32(((F64(body) * 6.283185307179586) / 10.0));
        value11 = sinef(value12);
        value12 = cosinef(value12);
        movepath(canvasview{canvas}.id(), (value12 * 25.0f), (value11 * 25.0f));
        applytransform(canvas);
        word0 = canvasview{canvas}.id();
        real1 = value12;
        if (entity) {
            word4 = value5;
            value5 = udiv(value5, 127773u);
            value9 = (word4 + (value5 * 4294839523u)) * 16807u;
            value5 = value5 * 2836u;
            value5 = U32(U32(value9 < value5) ? 2147483647u : 0u) + (value9 - value5);
            real2 = (((F32((value5 - 1u))) * 4.656613e-10f) * 6.0f) + 25.0f;
            goto done17;
        }
        real2 = 45.0f;
    done17:;
        elapsed = real2;
        linepath(word0, (real1 * real2), (value11 * elapsed));
        applytransform(canvas);
        strokepath(canvasview{canvas}.id());
        ++body;
        word0 = body;
    } while (word0 != 10u);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done18;
    }
    word1 = 0u;
done18:;
    value5 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done20;
    }
    word1 = 0u;
done20:;
    value9 = word1;
    store<U8>(word0, 49, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done22;
    }
    word1 = 0u;
done22:;
    value10 = word1;
    store<U8>(word0, 48, word1);
    store<U8>(frame, 50, value5);
    store<U16>(frame, 12, U32(load<U16>(frame, 48)));
    setfillcolor(canvas, (frame + 12u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 26.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 10, value6);
    store<U8>(frame, 41, value7);
    store<U8>(frame, 40, value8);
    store<U8>(frame, 42, value6);
    store<U16>(frame, 8, U32(load<U16>(frame, 40)));
    setfillcolor(canvas, (frame + 8u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 23.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    if (!entity) {
        body = 0u;
        do {
            store<U8>(frame, 6, value5);
            store<U8>(frame, 33, value9);
            store<U8>(frame, 32, value10);
            store<U8>(frame, 34, value5);
            store<U16>(frame, 4, U32(load<U16>(frame, 32)));
            setfillcolor(canvas, (frame + 4u));
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            elapsed = F32(((F64(body) * 6.283185307179586) / 10.0));
            value11 = sinef(elapsed);
            elapsed = cosinef(elapsed);
            elapsed = elapsed * 45.0f;
            value11 = value11 * 45.0f;
            arcpath(canvasview{canvas}.id(), elapsed, value11, 10.5f, 0.0f, 6.2831854820251465f, 0u);
            fillpath(canvasview{canvas}.id());
            store<U8>(frame, 2, value6);
            store<U8>(frame, 25, value7);
            store<U8>(frame, 24, value8);
            store<U8>(frame, 26, value6);
            store<U16>(frame, 0, U32(load<U16>(frame, 24)));
            setfillcolor(canvas, frame);
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            arcpath(canvasview{canvas}.id(), elapsed, value11, 7.5f, 0.0f, 6.2831854820251465f, 0u);
            fillpath(canvasview{canvas}.id());
            ++body;
            word0 = body;
        } while (word0 != 10u);
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 72));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 88));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 80));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 96);
}

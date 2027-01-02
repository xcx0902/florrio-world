#include "functions.hpp"

// 世界繪製共用類型：shell

// 原函式 7405
void artshell(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1, word2;
    F64 value10 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 value17 = 0, value19 = 0, value20 = 0, real0;
    F32 canvasd;
    frame = clientmem::pushframe(240);
    savecanvas(canvasview{canvas}.id());
    value7 = copymemory(((frame + 48u) | 4u), canvas, 184u);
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
    value14 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value15 = canvasc * 0.0f;
    value16 = canvastranslatex + (value14 + value15);
    canvasview{canvas}.settranslatex(value16);
    value11 = canvastranslatex * 0.0f;
    value14 = value11 + (value14 + (elapsed * canvasc));
    canvasview{canvas}.setc(value14);
    value11 = value11 + ((canvasa * elapsed) + value15);
    canvasview{canvas}.seta(value11);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value17 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value19 = canvasd * 0.0f;
    value12 = canvastranslatey + (value17 + value19);
    canvasview{canvas}.settranslatey(value12);
    value20 = canvastranslatey * 0.0f;
    value13 = value20 + (value17 + (elapsed * canvasd));
    canvasview{canvas}.setd(value13);
    elapsed = value20 + ((canvasb * elapsed) + value19);
    canvasview{canvas}.setb(elapsed);
    if (!entity) {
        body = 134u;
        value5 = 221u;
        value6 = 252u;
        goto done5;
    }
    composeflash((frame + 40u), entities::entityview{entity}.flash());
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 43))) / 255.0)));
    value11 = ((elapsed * 0.5254902243614197f) + (F32((F64(U32(load<U8>(frame, 42))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done7;
    }
    word0 = 0u;
done7:;
    body = word0;
    value11 = ((elapsed * 0.8666666746139526f) + (F32((F64(U32(load<U8>(frame, 41))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done9;
    }
    word0 = 0u;
done9:;
    value5 = word0;
    elapsed = ((elapsed * 0.9882352948188782f) + (F32((F64(U32(load<U8>(frame, 40))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done11;
    }
    word0 = 0u;
done11:;
    value6 = word0;
    value12 = canvasview{canvas}.translatey();
    value13 = canvasview{canvas}.d();
    elapsed = canvasview{canvas}.b();
    value16 = canvasview{canvas}.translatex();
    value14 = canvasview{canvas}.c();
    value11 = canvasview{canvas}.a();
done5:;
    canvasview{canvas}.setlinewidthbits(1084227584u);
    canvasview{canvas}.setdirty(1u);
    value15 = value13 * 0.0f;
    canvasview{canvas}.settranslatey((value12 + ((elapsed * -3.0f) + value15)));
    value17 = value14 * 0.0f;
    canvasview{canvas}.settranslatex((value16 + ((value11 * -3.0f) + value17)));
    value12 = value12 * 0.0f;
    canvasview{canvas}.setd((value12 + ((elapsed * 0.0f) + value13)));
    value16 = value16 * 0.0f;
    canvasview{canvas}.setc((value16 + ((value11 * 0.0f) + value14)));
    canvasview{canvas}.setb((value12 + (elapsed + value15)));
    canvasview{canvas}.seta((value16 + (value11 + value17)));
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    word0 = frame;
    value10 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done15;
    }
    word1 = 0u;
done15:;
    entity = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value10 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done17;
    }
    word1 = 0u;
done17:;
    value8 = word1;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value10 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done19;
    }
    word1 = 0u;
done19:;
    value9 = word1;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(canvas, (frame + 12u));
    store<U8>(frame, 10, entity);
    store<U8>(frame, 25, value8);
    store<U8>(frame, 24, value9);
    store<U8>(frame, 26, entity);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setstrokecolor(canvas, (frame + 8u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -20.0f, -15.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -15.0f, 0.0f, -20.0f, 15.0f);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), 0.0f, 3.0f);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), 0.0f, -3.0f);
    closepath(canvasview{canvas}.id());
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    store<U8>(frame, 6, body);
    store<U8>(frame, 17, value5);
    store<U8>(frame, 16, value6);
    store<U8>(frame, 18, body);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(canvas, (frame + 4u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 30.0f, -1.2566370964050293f, 1.2566370964050293f, 0u);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, 20.0f, -15.0f, 8.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -20.0f, 0.0f, -15.0f, -8.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, -20.0f, 9.270508766174316f, -28.531696319580078f);
    closepath(canvasview{canvas}.id());
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    canvasview{canvas}.setlinewidthbits(1082130432u);
    setlinewidth(canvasview{canvas}.id(), 4.0f);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 12.0f, 15.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, 8.0f, -8.0f, 5.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 17.399999618530273f, 6.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, 3.200000047683716f, -6.199999809265137f, 2.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 17.399999618530273f, -6.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, -3.200000047683716f, -6.199999809265137f, -2.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 12.0f, -15.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, -8.0f, -8.0f, -5.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    body = copymemory(canvas, value7, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    clientmem::popframe(frame, 240);
}

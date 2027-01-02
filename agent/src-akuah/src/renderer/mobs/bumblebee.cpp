#include "functions.hpp"

// 世界繪製共用類型：bumblebee

// 原函式 7401
void artbumblebee(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, word0, word2;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, real0;
    F64 value18 = 0, decimal1;
    frame = clientmem::pushframe(288);
    canvasview{canvas}.savetransform(frame, 264);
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
    canvasview{canvas}.setlinewidthbits(1084227584u);
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    value13 = load<F32>(canvas, clientmem::canvasfield::translatex);
    value14 = load<F32>(canvas, clientmem::canvasfield::a);
    value15 = value14 * 0.0f;
    value16 = load<F32>(canvas, clientmem::canvasfield::c);
    value17 = value16 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatex, (value13 + (value15 + value17)));
    value13 = value13 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::c, (value13 + (value15 + (elapsed * value16))));
    store<F32>(canvas, clientmem::canvasfield::a, (value13 + ((value14 * elapsed) + value17)));
    value13 = load<F32>(canvas, clientmem::canvasfield::translatey);
    value14 = load<F32>(canvas, clientmem::canvasfield::b);
    value15 = value14 * 0.0f;
    value16 = load<F32>(canvas, clientmem::canvasfield::d);
    value17 = value16 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::translatey, (value13 + (value15 + value17)));
    value13 = value13 * 0.0f;
    store<F32>(canvas, clientmem::canvasfield::d, (value13 + (value15 + (elapsed * value16))));
    store<F32>(canvas, clientmem::canvasfield::b, (value13 + ((value14 * elapsed) + value17)));
    setlinewidth(load<U32>(canvas, clientmem::canvasfield::id), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(load<U32>(canvas, clientmem::canvasfield::id), 1u);
    }
    if (!entity) {
        body = 51u;
        value6 = 99u;
        value8 = 211u;
        value9 = 255u;
        value7 = 80u;
        value10 = 171u;
        value5 = 51u;
        entity = 51u;
        word0 = 207u;
        goto done7;
    }
    value12 = frame + 64u;
    body = entities::entityview{entity}.flash();
    composeflash(value12, body);
    value6 = U32(load<U8>(frame, 64));
    value5 = U32(load<U8>(frame, 65));
    entity = U32(load<U8>(frame, 66));
    value7 = U32(load<U8>(frame, 67));
    composeflash(value12, body);
    value8 = U32(load<U8>(frame, 65));
    value10 = U32(load<U8>(frame, 66));
    value9 = U32(load<U8>(frame, 64));
    value11 = U32(load<U8>(frame, 67));
    composeflash(value12, body);
    elapsed = (1.0f - (F32((F64(value7) / 255.0)))) * 0.20000000298023224f;
    value13 = (elapsed + (F32((F64(entity) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done9;
    }
    word0 = 0u;
done9:;
    entity = word0;
    value13 = (elapsed + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done11;
    }
    word0 = 0u;
done11:;
    value5 = word0;
    elapsed = (elapsed + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done13;
    }
    word0 = 0u;
done13:;
    body = word0;
    elapsed = 1.0f - (F32((F64(value11) / 255.0)));
    value13 = (elapsed + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done15;
    }
    word0 = 0u;
done15:;
    value9 = word0;
    value13 = ((elapsed * 0.38823530077934265f) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done17;
    }
    word0 = 0u;
done17:;
    value6 = word0;
    elapsed = ((elapsed * 0.8274509906768799f) + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done19;
    }
    word0 = 0u;
done19:;
    value8 = word0;
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 67))) / 255.0)));
    value13 = ((elapsed * 0.3137255012989044f) + (F32((F64(U32(load<U8>(frame, 66))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done21;
    }
    word0 = 0u;
done21:;
    value7 = word0;
    value13 = ((elapsed * 0.6705882549285889f) + (F32((F64(U32(load<U8>(frame, 65))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done23;
    }
    word0 = 0u;
done23:;
    value10 = word0;
    elapsed = ((elapsed * 0.8117647171020508f) + (F32((F64(U32(load<U8>(frame, 64))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done7;
    }
    word0 = 0u;
done7:;
    value11 = word0;
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    ellipsepath(load<U32>(canvas, clientmem::canvasfield::id), 0.0f, 0.0f, 30.0f, 25.0f, 0.0f);
    store<U8>(frame, 30, value6);
    store<U8>(frame, 257, value8);
    store<U8>(frame, 256, value9);
    store<U8>(frame, 258, value6);
    store<U16>(frame, 28, U32(load<U16>(frame, 256)));
    setfillcolor(canvas, (frame + 28u));
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    savecanvas(load<U32>(canvas, clientmem::canvasfield::id));
    value6 = copymemory(((frame + 64u) | 4u), canvas, 184u);
    clippath(load<U32>(canvas, clientmem::canvasfield::id));
    store<U8>(frame, 26, entity);
    store<U8>(frame, 57, value5);
    store<U8>(frame, 56, body);
    store<U8>(frame, 58, entity);
    store<U16>(frame, 24, U32(load<U16>(frame, 56)));
    setfillcolor(canvas, (frame + 24u));
    applytransform(canvas);
    fillrect(load<U32>(canvas, clientmem::canvasfield::id), 10.0f, -25.0f, 10.0f, 50.0f);
    applytransform(canvas);
    fillrect(load<U32>(canvas, clientmem::canvasfield::id), -10.0f, -25.0f, 10.0f, 50.0f);
    applytransform(canvas);
    fillrect(load<U32>(canvas, clientmem::canvasfield::id), -30.0f, -25.0f, 10.0f, 50.0f);
    canvas = copymemory(canvas, value6, 178u);
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    restorecanvas(load<U32>(canvas, clientmem::canvasfield::id));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    ellipsepath(load<U32>(canvas, clientmem::canvasfield::id), 0.0f, 0.0f, 30.0f, 25.0f, 0.0f);
    store<U8>(frame, 22, value7);
    store<U8>(frame, 49, value10);
    store<U8>(frame, 48, value11);
    store<U8>(frame, 50, value7);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setstrokecolor(canvas, (frame + 20u));
    applytransform(canvas);
    strokepath(load<U32>(canvas, clientmem::canvasfield::id));
    store<U8>(frame, 18, entity);
    store<U8>(frame, 41, value5);
    store<U8>(frame, 40, body);
    store<U8>(frame, 42, entity);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setstrokecolor(canvas, (frame + 16u));
    store<U8>(frame, 14, entity);
    store<U8>(frame, 33, value5);
    store<U8>(frame, 32, body);
    store<U8>(frame, 34, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(canvas, (frame + 12u));
    canvasview{canvas}.setlinewidthbits(1077936128u);
    setlinewidth(load<U32>(canvas, clientmem::canvasfield::id), 3.0f);
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    movepath(load<U32>(canvas, clientmem::canvasfield::id), 25.0f, -5.0f);
    applytransform(canvas);
    quadraticpath(load<U32>(canvas, clientmem::canvasfield::id), 35.0f, -5.0f, 40.0f, -15.0f);
    applytransform(canvas);
    strokepath(load<U32>(canvas, clientmem::canvasfield::id));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    arcpath(load<U32>(canvas, clientmem::canvasfield::id), 40.0f, -15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    movepath(load<U32>(canvas, clientmem::canvasfield::id), 25.0f, 5.0f);
    applytransform(canvas);
    quadraticpath(load<U32>(canvas, clientmem::canvasfield::id), 35.0f, 5.0f, 40.0f, 15.0f);
    applytransform(canvas);
    strokepath(load<U32>(canvas, clientmem::canvasfield::id));
    beginpath(load<U32>(canvas, clientmem::canvasfield::id));
    applytransform(canvas);
    arcpath(load<U32>(canvas, clientmem::canvasfield::id), 40.0f, 15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(canvas, clientmem::canvasfield::id));
    canvasview{canvas}.restoretransform(frame, 264);
    store<U8>(canvas, clientmem::canvasfield::dirty, 1u);
    clientmem::popframe(frame, 288);
}

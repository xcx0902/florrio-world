#include "functions.hpp"

// 世界繪製共用類型：bee

// 原函式 7378
void artbee(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, word0, word1, word2;
    U32 canvasid;
    F32 value13 = 0, value15 = 0, value17 = 0, real0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F64 value18 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(128);
    canvasview{canvas}.savetransform(frame, 104);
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
    value15 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value17 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value15 + value17)));
    value13 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value13 + (value15 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value13 + ((canvasa * elapsed) + value17)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value15 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value17 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value15 + value17)));
    value13 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value13 + (value15 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value13 + ((canvasb * elapsed) + value17)));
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
        body = 51u;
        value5 = 99u;
        value6 = 231u;
        value8 = 255u;
        value9 = 70u;
        value10 = 189u;
        value7 = 51u;
        entity = 51u;
        word0 = 211u;
        goto done7;
    }
    body = frame + 96u;
    entity = entities::entityview{entity}.flash();
    composeflash(body, entity);
    value5 = U32(load<U8>(frame, 96));
    value7 = U32(load<U8>(frame, 97));
    value6 = U32(load<U8>(frame, 98));
    value9 = U32(load<U8>(frame, 99));
    composeflash(body, entity);
    value10 = U32(load<U8>(frame, 97));
    value11 = U32(load<U8>(frame, 98));
    value8 = U32(load<U8>(frame, 96));
    value12 = U32(load<U8>(frame, 99));
    composeflash(body, entity);
    elapsed = (1.0f - (F32((F64(value9) / 255.0)))) * 0.20000000298023224f;
    value13 = (elapsed + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done9;
    }
    word0 = 0u;
done9:;
    entity = word0;
    value13 = (elapsed + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done11;
    }
    word0 = 0u;
done11:;
    value7 = word0;
    elapsed = (elapsed + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done13;
    }
    word0 = 0u;
done13:;
    body = word0;
    elapsed = 1.0f - (F32((F64(value12) / 255.0)));
    value13 = (elapsed + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done15;
    }
    word0 = 0u;
done15:;
    value8 = word0;
    value13 = ((elapsed * 0.38823530077934265f) + (F32((F64(value11) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done17;
    }
    word0 = 0u;
done17:;
    value5 = word0;
    elapsed = ((elapsed * 0.9058823585510254f) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done19;
    }
    word0 = 0u;
done19:;
    value6 = word0;
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 99))) / 255.0)));
    value13 = ((elapsed * 0.27450981736183167f) + (F32((F64(U32(load<U8>(frame, 98))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done21;
    }
    word0 = 0u;
done21:;
    value9 = word0;
    value13 = ((elapsed * 0.7411764860153198f) + (F32((F64(U32(load<U8>(frame, 97))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done23;
    }
    word0 = 0u;
done23:;
    value10 = word0;
    elapsed = ((elapsed * 0.8274509906768799f) + (F32((F64(U32(load<U8>(frame, 96))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done7;
    }
    word0 = 0u;
done7:;
    value11 = word0;
    store<U8>(frame, 38, entity);
    store<U8>(frame, 90, entity);
    store<U8>(frame, 88, body);
    store<U8>(frame, 89, value7);
    store<U16>(frame, 36, U32(load<U16>(frame, 88)));
    setfillcolor(canvas, (frame + 36u));
    word0 = frame;
    value18 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done26;
    }
    word1 = 0u;
done26:;
    value12 = word1;
    store<U8>(word0, 34, word1);
    word0 = frame;
    value18 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 81, word1);
    word0 = frame;
    value18 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value18 = values379(((value18 * value18) * 255.0));
    if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value18);
        goto done30;
    }
    word1 = 0u;
done30:;
    store<U8>(word0, 80, word1);
    store<U8>(frame, 82, value12);
    store<U16>(frame, 32, U32(load<U16>(frame, 80)));
    setstrokecolor(canvas, (frame + 32u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -37.0f, 0.0f);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), -25.0f, -9.0f);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), -25.0f, 9.0f);
    closepath(canvasview{canvas}.id());
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    ellipsepath(canvasview{canvas}.id(), 0.0f, 0.0f, 30.0f, 20.0f, 0.0f);
    store<U8>(frame, 30, value5);
    store<U8>(frame, 73, value6);
    store<U8>(frame, 72, value8);
    store<U8>(frame, 74, value5);
    store<U16>(frame, 28, U32(load<U16>(frame, 72)));
    setfillcolor(canvas, (frame + 28u));
    fillpath(canvasview{canvas}.id());
    if (!(U32(load<U8>(6306756u, 0)) & 1u)) {
        indirect410(6306328u, 362657u);
        store<U8>(6306756u, 0, 1u);
    }
    if (!(U32(load<U8>(6307188u, 0)) & 1u)) {
        value5 = stackptr + 4294967232u;
        stackptr = value5;
        store<U32>(6307136u, 0, 6307072u);
        store<U32>(6307060u, 0, 6307028u);
        store<U32>(6307016u, 0, 6306760u);
        store<U32>(6307160u, 0, 4294967295u);
        store<U64>(6307140u, 0, 137438953472ull);
        store<U64>(6307064u, 0, 274877906944ull);
        store<U64>(6307020u, 0, 274877906944ull);
        store<U64>(6307152u, 0, 4ull);
        store<U8>(6307166u, 0, 0u);
        store<U16>(6307164u, 0, 0u);
        store<U16>(6307148u, 0, 0u);
        store<U8>(6307184u, 0, 0u);
        store<U8>(6307180u, 0, 0u);
        store<U8>(6307176u, 0, 0u);
        store<U8>(6307168u, 0, 0u);
        store<U64>(value5, 56, 69784829952ull);
        store<U64>(value5, 48, 0ull);
        store<U64>(value5, 40, 9223372037920129024ull);
        store<U64>(value5, 32, 2147483648ull);
        store<U64>(value5, 24, 1065353216ull);
        word0 = browserhooks624(6306760u, (value5 + 24u));
        store<U64>(value5, 16, 4728779609845268480ull);
        store<U64>(value5, 8, 13952151648847527936ull);
        value6 = value5 + 8u;
        word0 = mathusers483(6306760u, value6, 0.0f, 180.0f);
        word0 = mathusers483(6306760u, value6, 180.0f, 180.0f);
        store<U64>(value5, 56, 69784829952ull);
        store<U64>(value5, 48, 0ull);
        store<U64>(value5, 40, 1065353216ull);
        store<U64>(value5, 32, 0ull);
        store<U64>(value5, 24, 1065353216ull);
        word0 = browserhooks624(6306760u, (value5 + 24u));
        if (load<U8>(6307176u, 0)) {
            value6 = load<U32>(6307168u, 0);
            if (!value6) goto done35;
            value8 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value8 - 1u));
            if (value8 != 1u) goto done35;
            indirect371((value6 + 4u));
            freeblock(value6);
        done35:;
            store<U8>(6307176u, 0, 0u);
        }
        if (load<U8>(6307184u, 0)) {
            value6 = load<U32>(6307180u, 0);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(6307180u, 0, 4294967295u);
            }
            store<U8>(6307184u, 0, 0u);
        }
        clientmem::popframe(value5, 64);
        store<U8>(6307188u, 0, 1u);
    }
    if (!(U32(load<U8>(6307620u, 0)) & 1u)) {
        owners585(6307192u, 6306328u, 6306760u);
        store<U8>(6307620u, 0, 1u);
    }
    store<U8>(frame, 26, entity);
    store<U8>(frame, 65, value7);
    store<U8>(frame, 64, body);
    store<U8>(frame, 66, entity);
    store<U16>(frame, 24, U32(load<U16>(frame, 64)));
    setfillcolor(canvas, (frame + 24u));
    value5 = owners382(6307192u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(6307580u, 0)));
    }
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    ellipsepath(canvasview{canvas}.id(), 0.0f, 0.0f, 30.0f, 20.0f, 0.0f);
    store<U8>(frame, 22, value9);
    store<U8>(frame, 57, value10);
    store<U8>(frame, 56, value11);
    store<U8>(frame, 58, value9);
    store<U16>(frame, 20, U32(load<U16>(frame, 56)));
    setstrokecolor(canvas, (frame + 20u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    store<U8>(frame, 18, entity);
    store<U8>(frame, 49, value7);
    store<U8>(frame, 48, body);
    store<U8>(frame, 50, entity);
    store<U16>(frame, 16, U32(load<U16>(frame, 48)));
    setstrokecolor(canvas, (frame + 16u));
    store<U8>(frame, 14, entity);
    store<U8>(frame, 41, value7);
    store<U8>(frame, 40, body);
    store<U8>(frame, 42, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 40)));
    setfillcolor(canvas, (frame + 12u));
    canvasview{canvas}.setlinewidthbits(1077936128u);
    setlinewidth(canvasview{canvas}.id(), 3.0f);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 25.0f, -5.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 35.0f, -5.0f, 40.0f, -15.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 40.0f, -15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 25.0f, 5.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 35.0f, 5.0f, 40.0f, 15.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 40.0f, 15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.restoretransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 128);
}

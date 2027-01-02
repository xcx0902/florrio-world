#include "functions.hpp"

// 世界繪製共用類型：ladybug、ladybugdark、ladybugshiny

// 原函式 7385
void artladybug(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, scratch6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 framebase;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    U32 word2;
    F64 value20 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 maximum2;
    F64 rootvalue;
    F32 value21 = 0, value23 = 0, value25 = 0, real0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 real1, real3;
    frame = clientmem::pushframe(288);
    canvasview{canvas}.savetransform(frame, 264);
    if (entity) {
        value7 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value7}.interpolating()) {
            real0 = entities::radiusview{value7}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value7}.target();
        elapsed = entities::radiusview{value7}.start();
        decimal1 = (time_ms - entities::radiusview{value7}.starttime()) / 120.0;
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
    value23 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value25 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value23 + value25)));
    value21 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value21 + (value23 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value21 + ((canvasa * elapsed) + value25)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value23 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value25 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value23 + value25)));
    value21 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value21 + (value23 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value21 + ((canvasb * elapsed) + value25)));
    body = U32(load<U16>(body, 4)) & 255u;
    word0 = body;
    if (word0 == 19u) {
        value9 = 33u;
        value10 = 41u;
        value11 = 150u;
        value12 = 52u;
        value7 = 190u;
        word0 = 42u;
        goto done5;
    }
    value10 = U32(U32(body == 20u) ? 4294967275u : 64u);
    value9 = 52u;
    value11 = 235u;
    value7 = 17u;
    value12 = 17u;
    word0 = 17u;
done5:;
    body = word0;
    if (!entity) {
        value5 = 17u;
        value8 = 17u;
        scratch6 = 17u;
        goto done7;
    }
    scratch6 = frame + 48u;
    value5 = entities::entityview{entity}.flash();
    composeflash(scratch6, value5);
    value13 = U32(load<U8>(frame, 48));
    value8 = U32(load<U8>(frame, 49));
    value14 = U32(load<U8>(frame, 50));
    value15 = U32(load<U8>(frame, 51));
    composeflash(scratch6, value5);
    value16 = U32(load<U8>(frame, 48));
    value17 = U32(load<U8>(frame, 49));
    value18 = U32(load<U8>(frame, 50));
    value19 = U32(load<U8>(frame, 51));
    composeflash(scratch6, value5);
    elapsed = (1.0f - (F32((F64(value15) / 255.0)))) * 0.06666667014360428f;
    value21 = (elapsed + (F32((F64(value14) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done9;
    }
    word0 = 0u;
done9:;
    scratch6 = word0;
    value21 = (elapsed + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done11;
    }
    word0 = 0u;
done11:;
    value8 = word0;
    elapsed = (elapsed + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done13;
    }
    word0 = 0u;
done13:;
    value5 = word0;
    elapsed = 1.0f - (F32((F64(value19) / 255.0)));
    value21 = ((elapsed * (F32((F64(value9) / 255.0)))) + (F32((F64(value18) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done15;
    }
    word0 = 0u;
done15:;
    value9 = word0;
    value21 = ((elapsed * (F32(((F64((value10 & 255u))) / 255.0)))) + (F32((F64(value17) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done17;
    }
    word0 = 0u;
done17:;
    value10 = word0;
    elapsed = ((elapsed * (F32((F64(value11) / 255.0)))) + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done19;
    }
    word0 = 0u;
done19:;
    value11 = word0;
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 51))) / 255.0)));
    value21 = ((elapsed * (F32((F64(body) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 50))) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done21;
    }
    word0 = 0u;
done21:;
    body = word0;
    value21 = ((elapsed * (F32((F64(value12) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 49))) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done23;
    }
    word0 = 0u;
done23:;
    value12 = word0;
    elapsed = ((elapsed * (F32((F64(value7) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 48))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        value7 = U32(__builtin_wasm_trunc_u_i32_f32(elapsed));
        goto done7;
    }
    value7 = 0u;
done7:;
    word0 = frame;
    value20 = (__builtin_sqrt((F64(scratch6) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done26;
    }
    word1 = 0u;
done26:;
    value13 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 257, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done30;
    }
    word1 = 0u;
done30:;
    store<U8>(word0, 256, word1);
    store<U8>(frame, 258, value13);
    store<U16>(frame, 20, U32(load<U16>(frame, 256)));
    setfillcolor(canvas, (frame + 20u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 15.0f, 0.0f, 18.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 18, scratch6);
    store<U8>(frame, 249, value8);
    store<U8>(frame, 248, value5);
    store<U8>(frame, 250, scratch6);
    store<U16>(frame, 16, U32(load<U16>(frame, 248)));
    setfillcolor(canvas, (frame + 16u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 15.0f, 0.0f, 11.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    if (!(U32(load<U8>(6305892u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6305840u, 0, 6305776u);
        store<U32>(6305764u, 0, 6305732u);
        store<U32>(6305720u, 0, 6305464u);
        store<U32>(6305864u, 0, 4294967295u);
        store<U64>(6305844u, 0, 137438953472ull);
        store<U64>(6305768u, 0, 274877906944ull);
        store<U64>(6305724u, 0, 274877906944ull);
        store<U64>(6305856u, 0, 4ull);
        store<U8>(6305870u, 0, 0u);
        store<U16>(6305868u, 0, 0u);
        store<U16>(6305852u, 0, 0u);
        store<U8>(6305888u, 0, 0u);
        store<U8>(6305884u, 0, 0u);
        store<U8>(6305880u, 0, 0u);
        store<U8>(6305872u, 0, 0u);
        store<U64>(framebase, 8, 4751297607982120960ull);
        store<U64>(framebase, 0, 13974669646984380416ull);
        word0 = mathusers483(6305464u, framebase, 34.37746810913086f, 291.24505615234375f);
        if (load<U8>(6305880u, 0)) {
            value5 = load<U32>(6305872u, 0);
            if (!value5) goto done34;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done34;
            indirect371((value5 + 4u));
            freeblock(value5);
        done34:;
            store<U8>(6305880u, 0, 0u);
        }
        if (load<U8>(6305888u, 0)) {
            value5 = load<U32>(6305884u, 0);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6305884u, 0, 4294967295u);
            }
            store<U8>(6305888u, 0, 0u);
        }
        recordwriters387(6305464u);
        value5 = browserhooks421(6305720u, 2u);
        store<U64>(value5, 8, 4721887467232695455ull);
        store<U64>(value5, 0, 1092616192ull);
        store<U8>(framebase, 0, 2u);
        browserhooks380(6305764u, framebase);
        store<U32>(6305860u, 0, (load<U32>(6305860u, 0) | 2u));
        if (load<U8>(6305880u, 0)) {
            value5 = load<U32>(6305872u, 0);
            if (!value5) goto done38;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done38;
            indirect371((value5 + 4u));
            freeblock(value5);
        done38:;
            store<U8>(6305880u, 0, 0u);
        }
        if (load<U8>(6305888u, 0)) {
            value5 = load<U32>(6305884u, 0);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6305884u, 0, 4294967295u);
            }
            store<U8>(6305888u, 0, 0u);
        }
        value5 = load<U32>(6305768u, 0);
        if (!value5) goto done41;
        word0 = (value5 + load<U32>(6305764u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done41;
        recordwriters387(6305464u);
        store<U8>(framebase, 0, 5u);
        browserhooks380(6305764u, framebase);
    done41:;
        if (load<U8>(6305880u, 0)) {
            value5 = load<U32>(6305872u, 0);
            if (!value5) goto done43;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done43;
            indirect371((value5 + 4u));
            freeblock(value5);
        done43:;
            store<U8>(6305880u, 0, 0u);
        }
        if (load<U8>(6305888u, 0)) {
            value5 = load<U32>(6305884u, 0);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6305884u, 0, 4294967295u);
            }
            store<U8>(6305888u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6305892u, 0, 1u);
    }
    if (!(U32(load<U8>(6306324u, 0)) & 1u)) {
        browserhooks403(6305896u, 6305464u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6306324u, 0, 1u);
    }
    store<U8>(frame, 14, value9);
    store<U8>(frame, 241, value10);
    store<U8>(frame, 240, value11);
    store<U8>(frame, 242, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 240)));
    setfillcolor(canvas, (frame + 12u));
    scratch6 = owners382(6305464u);
    if (load<U32>(scratch6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(scratch6, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(6305852u, 0)));
    }
    savecanvas(canvasview{canvas}.id());
    value5 = copymemory(((frame + 48u) | 4u), canvas, 184u);
    owners1010(canvas, 6305464u);
    store<U8>(frame, 10, body);
    store<U8>(frame, 42, body);
    store<U8>(frame, 40, value7);
    store<U8>(frame, 41, value12);
    store<U16>(frame, 8, U32(load<U16>(frame, 40)));
    setfillcolor(canvas, (frame + 8u));
    word0 = frame;
    value20 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done48;
    }
    word1 = 0u;
done48:;
    body = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done50;
    }
    word1 = 0u;
done50:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done52;
    }
    word1 = 0u;
done52:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, body);
    store<U16>(frame, 4, U32(load<U16>(frame, 32)));
    setstrokecolor(canvas, (frame + 4u));
    if (!entity) {
        value7 = 3u;
        word0 = 1u;
        goto done55;
    }
    scratch6 = entities::entityview{entity}.handle();
    body = entities::entityview{entity}.radius();
    word0 = body;
    if (!entities::radiusview{word0}.interpolating()) {
        real0 = entities::radiusview{body}.target();
        goto done58;
    }
    time_ms2 = clockms();
    real0 = entities::radiusview{body}.target();
    elapsed = entities::radiusview{body}.start();
    decimal1 = (time_ms2 - entities::radiusview{body}.starttime()) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum2, 1.0)) + F64(elapsed)));
done58:;
    rootvalue = __builtin_sqrt(((F64(real0) * 3.0) / 10.0));
    if (U32(rootvalue < 4294967296.0) & U32(rootvalue >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(rootvalue);
        goto done57;
    }
    word0 = 0u;
done57:;
    value7 = word0;
    if (!(!word0)) {
        body = (scratch6 & 32767u) ^ (scratch6 >> 15);
        word0 = body ? body : 1u;
    done55:;
        entity = word0;
        body = 0u;
        do {
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            canvasid2 = canvasview{canvas}.id();
            scratch6 = udiv(entity, 44488u);
            entity = (entity + (scratch6 * 4294922808u)) * 48271u;
            scratch6 = scratch6 * 3399u;
            entity = U32(U32(entity < scratch6) ? 2147483647u : 0u) + (entity - scratch6);
            elapsed = (F32((entity - 1u))) * 4.656613e-10f;
            real1 = ((elapsed + elapsed) + -1.0f) * 25.0f;
            scratch6 = udiv(entity, 44488u);
            entity = (entity + (scratch6 * 4294922808u)) * 48271u;
            scratch6 = scratch6 * 3399u;
            entity = U32(U32(entity < scratch6) ? 2147483647u : 0u) + (entity - scratch6);
            elapsed = (F32((entity - 1u))) * 4.656613e-10f;
            scratch6 = udiv(entity, 44488u);
            entity = (entity + (scratch6 * 4294922808u)) * 48271u;
            scratch6 = scratch6 * 3399u;
            entity = U32(U32(entity < scratch6) ? 2147483647u : 0u) + (entity - scratch6);
            real3 = (((F32((entity - 1u))) * 4.656613e-10f) * 7.0f) + 3.0f;
            arcpath(canvasid2, real1, (((elapsed + elapsed) + -1.0f) * 25.0f), real3, 0.0f, 6.2831854820251465f, 0u);
            fillpath(canvasview{canvas}.id());
            ++body;
            word0 = body;
        } while (word0 != value7);
    }
    body = copymemory(canvas, value5, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done62;
    }
    word1 = 0u;
done62:;
    entity = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done64;
    }
    word1 = 0u;
done64:;
    store<U8>(word0, 24, word1);
    word0 = frame;
    value20 = (__builtin_sqrt(((F64((value10 & 255u))) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done66;
    }
    word1 = 0u;
done66:;
    store<U8>(word0, 25, word1);
    store<U8>(frame, 26, entity);
    store<U16>(frame, 0, U32(load<U16>(frame, 24)));
    setfillcolor(body, frame);
    entity = owners382(6305896u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6306284u, 0)));
    }
    store<U64>(body, 0, load<U64>(frame, 264));
    store<U64>(body, 16, load<U64>(frame, 280));
    store<U64>(body, 8, load<U64>(frame, 272));
    store<U8>(body, 48, 1u);
    clientmem::popframe(frame, 288);
}

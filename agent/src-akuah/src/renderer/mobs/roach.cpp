#include "functions.hpp"

// 世界繪製共用類型：roach

// 原函式 7473
void artroach(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, word0, word1, word2;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 canvasid6;
    U32 canvasid9;
    U32 canvasid10;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 canvasa;
    F32 canvasc;
    F32 canvasb;
    F32 canvasd;
    F32 value24 = 0, value25 = 0, value26 = 0, real0, real1;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(528);
    canvasview{canvas}.savetransform(frame, 504);
    if (entity) {
        value6 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value6}.interpolating()) {
            real0 = entities::radiusview{value6}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value6}.target();
        elapsed = entities::radiusview{value6}.start();
        decimal1 = (time_ms - entities::radiusview{value6}.starttime()) / 120.0;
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
    value22 = real0;
    canvasview{canvas}.setdirty(1u);
    elapsed = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value19 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value21 = canvasc * 0.0f;
    value25 = elapsed + (value19 + value21);
    canvasview{canvas}.settranslatex(value25);
    elapsed = elapsed * 0.0f;
    value23 = elapsed + (value19 + (value22 * canvasc));
    canvasview{canvas}.setc(value23);
    value24 = elapsed + ((canvasa * value22) + value21);
    canvasview{canvas}.seta(value24);
    elapsed = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value19 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value21 = canvasd * 0.0f;
    value26 = elapsed + (value19 + value21);
    canvasview{canvas}.settranslatey(value26);
    elapsed = elapsed * 0.0f;
    value19 = elapsed + (value19 + (value22 * canvasd));
    canvasview{canvas}.setd(value19);
    value20 = elapsed + ((canvasb * value22) + value21);
    canvasview{canvas}.setb(value20);
    if (!entity) {
        body = 25u;
        value12 = 54u;
        value8 = 18u;
        value13 = 40u;
        value14 = 82u;
        value9 = 35u;
        value15 = 78u;
        value16 = 155u;
        entity = 22u;
        value10 = 62u;
        value11 = 132u;
        word0 = 108u;
        goto done5;
    }
    composeflash((frame + 32u), entities::entityview{entity}.flash());
    value18 = 1.0f - (F32((F64(U32(load<U8>(frame, 35))) / 255.0)));
    value19 = F32((F64(U32(load<U8>(frame, 34))) / 255.0));
    elapsed = ((value18 * 0.08627451211214066f) + value19) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done7;
    }
    word0 = 0u;
done7:;
    entity = word0;
    value20 = F32((F64(U32(load<U8>(frame, 33))) / 255.0));
    elapsed = ((value18 * 0.24313725531101227f) + value20) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done9;
    }
    word0 = 0u;
done9:;
    value10 = word0;
    value21 = F32((F64(U32(load<U8>(frame, 32))) / 255.0));
    elapsed = ((value18 * 0.5176470875740051f) + value21) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done11;
    }
    word0 = 0u;
done11:;
    value11 = word0;
    elapsed = ((value18 * 0.13725490868091583f) + value19) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done13;
    }
    word0 = 0u;
done13:;
    value9 = word0;
    elapsed = ((value18 * 0.30588236451148987f) + value20) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done15;
    }
    word0 = 0u;
done15:;
    value15 = word0;
    elapsed = ((value18 * 0.6078431606292725f) + value21) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done17;
    }
    word0 = 0u;
done17:;
    value16 = word0;
    elapsed = ((value18 * 0.07058823853731155f) + value19) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done19;
    }
    word0 = 0u;
done19:;
    value8 = word0;
    elapsed = ((value18 * 0.1568627506494522f) + value20) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done21;
    }
    word0 = 0u;
done21:;
    value13 = word0;
    elapsed = ((value18 * 0.32156863808631897f) + value21) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done23;
    }
    word0 = 0u;
done23:;
    value14 = word0;
    elapsed = ((value18 * 0.09803921729326248f) + value19) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done25;
    }
    word0 = 0u;
done25:;
    body = word0;
    elapsed = ((value18 * 0.21176470816135406f) + value20) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done27;
    }
    word0 = 0u;
done27:;
    value12 = word0;
    value26 = canvasview{canvas}.translatey();
    value19 = canvasview{canvas}.d();
    value20 = canvasview{canvas}.b();
    value25 = canvasview{canvas}.translatex();
    value23 = canvasview{canvas}.c();
    value24 = canvasview{canvas}.a();
    elapsed = ((value18 * 0.42352941632270813f) + value21) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done29;
    }
    word0 = 0u;
done29:;
done5:;
    value17 = word0;
    canvasview{canvas}.setdirty(1u);
    canvasview{canvas}.settranslatey((value26 + ((value20 * -128.0f) + (value19 * -138.5f))));
    canvasview{canvas}.settranslatex((value25 + ((value24 * -128.0f) + (value23 * -138.5f))));
    value21 = value26 * 0.0f;
    canvasview{canvas}.setd((value21 + ((value20 * 0.0f) + value19)));
    elapsed = value25 * 0.0f;
    canvasview{canvas}.setc((elapsed + ((value24 * 0.0f) + value23)));
    canvasview{canvas}.setb((value21 + (value20 + (value19 * 0.0f))));
    canvasview{canvas}.seta((elapsed + (value24 + (value23 * 0.0f))));
    if (!(U32(load<U8>(6341172u, 0)) & 1u)) {
        value5 = stackptr + 4294967232u;
        stackptr = value5;
        store<U32>(6341120u, 0, 6341056u);
        store<U32>(6341044u, 0, 6341012u);
        store<U32>(6341000u, 0, 6340744u);
        store<U32>(6341144u, 0, 4294967295u);
        store<U64>(6341124u, 0, 137438953472ull);
        store<U64>(6341048u, 0, 274877906944ull);
        store<U64>(6341004u, 0, 274877906944ull);
        store<U64>(6341136u, 0, 4ull);
        store<U8>(6341150u, 0, 0u);
        store<U16>(6341148u, 0, 0u);
        store<U16>(6341132u, 0, 0u);
        store<U8>(6341168u, 0, 0u);
        store<U8>(6341164u, 0, 0u);
        store<U8>(6341160u, 0, 0u);
        store<U8>(6341152u, 0, 0u);
        store<U64>(value5, 56, 74079797248ull);
        store<U64>(value5, 48, 0ull);
        store<U64>(value5, 40, 14054186325716762624ull);
        store<U64>(value5, 32, 3272667628ull);
        store<U64>(value5, 24, 1065353216ull);
        word0 = browserhooks624(6340744u, (value5 + 24u));
        store<U64>(value5, 16, 4683770633195012227ull);
        store<U64>(value5, 8, 13907142672197271683ull);
        value6 = value5 + 8u;
        word0 = mathusers483(6340744u, value6, 0.0f, 180.0f);
        word0 = mathusers483(6340744u, value6, 180.0f, 180.0f);
        store<U64>(value5, 56, 74079797248ull);
        store<U64>(value5, 48, 0ull);
        store<U64>(value5, 40, 4830814288861986816ull);
        store<U64>(value5, 32, 1125183980ull);
        store<U64>(value5, 24, 1065353216ull);
        word0 = browserhooks624(6340744u, (value5 + 24u));
        if (load<U8>(6341160u, 0)) {
            value7 = load<U32>(6341152u, 0);
            if (!value7) goto done33;
            value6 = load<U32>(value7, 0);
            store<U32>(value7, 0, (value6 - 1u));
            if (value6 != 1u) goto done33;
            indirect371((value7 + 4u));
            freeblock(value7);
        done33:;
            store<U8>(6341160u, 0, 0u);
        }
        if (load<U8>(6341168u, 0)) {
            value6 = load<U32>(6341164u, 0);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(6341164u, 0, 4294967295u);
            }
            store<U8>(6341168u, 0, 0u);
        }
        clientmem::popframe(value5, 64);
        store<U8>(6341172u, 0, 1u);
    }
    if (!(U32(load<U8>(6341604u, 0)) & 1u)) {
        browserhooks403(6341176u, 6340744u, 3.444999933242798f, 1u, 1u, 1.0f);
        store<U8>(6341604u, 0, 1u);
    }
    store<U8>(frame, 22, body);
    store<U8>(frame, 497, value12);
    store<U8>(frame, 496, value17);
    store<U8>(frame, 498, body);
    store<U16>(frame, 20, U32(load<U16>(frame, 496)));
    setfillcolor(canvas, (frame + 20u));
    body = owners382(6340744u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(6341132u, 0)));
    }
    store<U8>(frame, 18, value8);
    store<U8>(frame, 489, value13);
    store<U8>(frame, 488, value14);
    store<U8>(frame, 490, value8);
    store<U16>(frame, 16, U32(load<U16>(frame, 488)));
    setfillcolor(canvas, (frame + 16u));
    body = owners382(6341176u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(6341564u, 0)));
    }
    if (!(U32(load<U8>(6342036u, 0)) & 1u)) {
        indirect410(6341608u, 332651u);
        store<U8>(6342036u, 0, 1u);
    }
    if (!(U32(load<U8>(6342468u, 0)) & 1u)) {
        browserhooks403(6342040u, 6341608u, 3.444999933242798f, 1u, 1u, 1.0f);
        store<U8>(6342468u, 0, 1u);
    }
    store<U8>(frame, 14, value9);
    store<U8>(frame, 481, value15);
    store<U8>(frame, 480, value16);
    store<U8>(frame, 482, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 480)));
    setfillcolor(canvas, (frame + 12u));
    body = owners382(6341608u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid3, word1, U32(!load<U8>(6341996u, 0)));
    }
    store<U8>(frame, 10, entity);
    store<U8>(frame, 473, value10);
    store<U8>(frame, 472, value11);
    store<U8>(frame, 474, entity);
    store<U16>(frame, 8, U32(load<U16>(frame, 472)));
    setfillcolor(canvas, (frame + 8u));
    body = owners382(6342040u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid4 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid4, word1, U32(!load<U8>(6342428u, 0)));
    }
    store<U8>(frame, 6, 53u);
    store<U8>(frame, 466, 53u);
    store<U16>(frame, 464, 13621u);
    store<U16>(frame, 4, 13621u);
    setfillcolor(canvas, (frame + 4u));
    if (!(U32(load<U8>(6342900u, 0)) & 1u)) {
        body = frame + 32u;
        indirect410(body, 312341u);
        browserhooks403(6342472u, body, 2.4600000381469727f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6342900u, 0, 1u);
    }
    body = owners382(6342472u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6342860u, 0)));
    }
    if (!(U32(load<U8>(6343332u, 0)) & 1u)) {
        body = frame + 32u;
        indirect410(body, 312208u);
        browserhooks403(6342904u, body, 2.4600000381469727f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6343332u, 0, 1u);
    }
    body = owners382(6342904u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6343292u, 0)));
    }
    store<U8>(frame, 2, entity);
    store<U8>(frame, 25, value10);
    store<U8>(frame, 24, value11);
    store<U8>(frame, 26, entity);
    store<U16>(frame, 0, U32(load<U16>(frame, 24)));
    setfillcolor(canvas, frame);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    const U32 canvasid7 = canvasview{canvas}.id();
    real1 = 134.78f;
    ellipsepath(canvasid7, real1, 132.24600219726562f, 3.1389999389648438f, 4.626999855041504f, 0.4399999976158142f);
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    const U32 canvasid8 = canvasview{canvas}.id();
    real1 = 134.78f;
    ellipsepath(canvasid8, real1, 144.7519989013672f, 3.1389999389648438f, 4.626999855041504f, -0.4399999976158142f);
    fillpath(canvasview{canvas}.id());
    if (!(U32(load<U8>(6343764u, 0)) & 1u)) {
        body = frame + 32u;
        indirect410(body, 421330u);
        browserhooks403(6343336u, body, 3.937000036239624f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6343764u, 0, 1u);
    }
    body = owners382(6343336u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid9 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid9, word1, U32(!load<U8>(6343724u, 0)));
    }
    if (!(U32(load<U8>(6344196u, 0)) & 1u)) {
        body = frame + 32u;
        indirect410(body, 421280u);
        browserhooks403(6343768u, body, 3.937000036239624f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6344196u, 0, 1u);
    }
    body = owners382(6343768u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid10 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid10, word1, U32(!load<U8>(6344156u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 504));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 520));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 512));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 528);
}

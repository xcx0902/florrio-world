#include "functions.hpp"

// 世界繪製共用類型：barrel

// 原函式 2533
void artbarrel(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 canvasid6;
    U32 canvasid7;
    U32 canvasid8;
    U32 canvasid9;
    U32 canvasid10;
    U32 canvasid11;
    U32 canvasid12;
    U32 canvasid13;
    U32 canvasid14;
    U32 canvasid15;
    U32 canvasid16;
    U32 canvasid17;
    U32 word2;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatey2;
    F32 canvasd2;
    F32 canvastranslatex2;
    F32 canvasa2;
    F32 canvasc2;
    F32 real0;
    F64 value26 = 0, value27 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 canvasopacity;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    frame = clientmem::pushframe(672);
    canvasview{canvas}.savetransform(frame, 648);
    value13 = U32(load<U8>(body, 12));
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value21 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value21))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value21)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value21 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value23 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value24 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value23 + value24)));
    value22 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value22 + (value23 + (value21 * canvasc))));
    canvasview{canvas}.seta((value22 + ((canvasa * value21) + value24)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value23 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value24 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value23 + value24)));
    value22 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value22 + (value23 + (value21 * canvasd))));
    canvasview{canvas}.setb((value22 + ((canvasb * value21) + value24)));
    if (!entity) {
        value5 = 34u;
        value8 = 238u;
        entity = 27u;
        value9 = 190u;
        value10 = 196u;
        value16 = 153u;
        value17 = 122u;
        value11 = 51u;
        value12 = 51u;
        value6 = 51u;
        value18 = 122u;
        value14 = 122u;
        value19 = 153u;
        value15 = 153u;
        word0 = 245u;
        goto done5;
    }
    word0 = load<U32>(entity, 100);
    value7 = U32(load<U8>(word0, 14));
    composeflash((frame + 192u), entities::entityview{entity}.flash());
    value21 = 1.0f - (F32((F64(U32(load<U8>(frame, 195))) / 255.0)));
    value23 = value21 * 0.20000000298023224f;
    value22 = F32((F64(U32(load<U8>(frame, 194))) / 255.0));
    value25 = (value23 + value22) * 255.0f;
    if (U32(value25 < 4294967296.0f) & U32(value25 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value25);
        goto done7;
    }
    word0 = 0u;
done7:;
    value6 = word0;
    value25 = F32((F64(U32(load<U8>(frame, 193))) / 255.0));
    value20 = (value23 + value25) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done9;
    }
    word0 = 0u;
done9:;
    value12 = word0;
    real0 = value23;
    value23 = F32((F64(U32(load<U8>(frame, 192))) / 255.0));
    value20 = (real0 + value23) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done11;
    }
    word0 = 0u;
done11:;
    value11 = word0;
    value20 = value21 * 0.47843137383461f;
    value24 = (value20 + value22) * 255.0f;
    if (U32(value24 < 4294967296.0f) & U32(value24 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value24);
        goto done13;
    }
    word0 = 0u;
done13:;
    value14 = word0;
    value24 = (value20 + value25) * 255.0f;
    if (U32(value24 < 4294967296.0f) & U32(value24 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value24);
        goto done15;
    }
    word0 = 0u;
done15:;
    value18 = word0;
    value20 = (value20 + value23) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done17;
    }
    word0 = 0u;
done17:;
    value17 = word0;
    value20 = value21 * 0.6000000238418579f;
    value24 = (value20 + value22) * 255.0f;
    if (U32(value24 < 4294967296.0f) & U32(value24 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value24);
        goto done19;
    }
    word0 = 0u;
done19:;
    value15 = word0;
    value24 = (value20 + value25) * 255.0f;
    if (U32(value24 < 4294967296.0f) & U32(value24 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value24);
        goto done21;
    }
    word0 = 0u;
done21:;
    value19 = word0;
    value20 = (value20 + value23) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done23;
    }
    word0 = 0u;
done23:;
    value16 = word0;
    value20 = ((value21 * 0.10588235408067703f) + value22) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done25;
    }
    word0 = 0u;
done25:;
    entity = word0;
    value20 = ((value21 * 0.7450980544090271f) + value25) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done27;
    }
    word0 = 0u;
done27:;
    value9 = word0;
    value20 = ((value21 * 0.7686274647712708f) + value23) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done29;
    }
    word0 = 0u;
done29:;
    value10 = word0;
    value22 = ((value21 * 0.13333334028720856f) + value22) * 255.0f;
    if (U32(value22 < 4294967296.0f) & U32(value22 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value22);
        goto done31;
    }
    word0 = 0u;
done31:;
    value5 = word0;
    value22 = ((value21 * 0.9333333373069763f) + value25) * 255.0f;
    if (U32(value22 < 4294967296.0f) & U32(value22 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value22);
        goto done33;
    }
    word0 = 0u;
done33:;
    value8 = word0;
    value13 = value7 & 2u;
    value21 = ((value21 * 0.9607843160629272f) + value23) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done35;
    }
    word0 = 0u;
done35:;
done5:;
    value7 = word0;
    if (!value13) goto done37;
    if (load<U8>(body, 12)) goto done37;
    decimal1 = F64((F32(((F64(elapsed) * 0.005) + F64(load<F32>(body, 8))))));
    store<F32>(body, 8, F32(values453(decimal1, 6.283185307179586)));
    canvasopacity = canvasview{canvas}.opacity();
    value26 = canvasopacity * 0.3;
    minimum = __builtin_wasm_min_f64(value26, 1.0);
    value26 = U32(value26 < 0.0) ? 0.0 : minimum;
    canvasview{canvas}.setopacity(value26);
    setopacity(canvasview{canvas}.id(), F32(value26));
    beginpath(canvasview{canvas}.id());
    elapsed = load<F32>(body, 8);
    applytransform(canvas);
    elapsed = cosinef(elapsed);
    canvasid = canvasview{canvas}.id();
    value26 = (F64(elapsed) * -0.5) + 0.5;
    minimum2 = __builtin_wasm_min_f64(value26, 1.0);
    value26 = U32(value26 < 0.0) ? 0.0 : minimum2;
    arcpath(canvasid, 0.0f, 0.0f, (F32((((1.0 - value26) * 20.0) + (value26 * 40.0)))), 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 78, 46u);
    store<U8>(frame, 642, 46u);
    store<U16>(frame, 640, 48995u);
    store<U16>(frame, 76, 48995u);
    setfillcolor(canvas, (frame + 76u));
    fillpath(canvasview{canvas}.id());
    minimum3 = __builtin_wasm_min_f64(canvasopacity, 1.0);
    value27 = U32(canvasopacity < 0.0) ? 0.0 : minimum3;
    canvasview{canvas}.setopacity(value27);
    setopacity(canvasview{canvas}.id(), F32(value27));
done37:;
    canvasview{canvas}.setdirty(1u);
    canvastranslatey2 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    canvasd2 = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((canvastranslatey2 + ((elapsed * -13.229000091552734f) + (canvasd2 * -13.229000091552734f))));
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    canvasc2 = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((canvastranslatex2 + ((canvasa2 * -13.229000091552734f) + (canvasc2 * -13.229000091552734f))));
    value23 = canvastranslatey2 * 0.0f;
    canvasview{canvas}.setd((value23 + (canvasd2 + (elapsed * 0.0f))));
    value20 = canvastranslatex2 * 0.0f;
    canvasview{canvas}.setc((value20 + (canvasc2 + (canvasa2 * 0.0f))));
    canvasview{canvas}.setb((value23 + (elapsed + (canvasd2 * 0.0f))));
    canvasview{canvas}.seta((value20 + (canvasa2 + (canvasc2 * 0.0f))));
    if (!(U32(load<U8>(6357236u, 0)) & 1u)) {
        indirect410(6356808u, 317455u);
        store<U8>(6357236u, 0, 1u);
    }
    store<U8>(frame, 74, 46u);
    store<U8>(frame, 634, 46u);
    store<U16>(frame, 632, 48995u);
    store<U16>(frame, 72, 48995u);
    setfillcolor(canvas, (frame + 72u));
    body = owners382(6356808u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(6357196u, 0)));
    }
    if (!(U32(load<U8>(6357668u, 0)) & 1u)) {
        indirect410(6357240u, 317196u);
        store<U8>(6357668u, 0, 1u);
    }
    store<U8>(frame, 70, value5);
    store<U8>(frame, 625, value8);
    store<U8>(frame, 624, value7);
    store<U8>(frame, 626, value5);
    store<U16>(frame, 68, U32(load<U16>(frame, 624)));
    setfillcolor(canvas, (frame + 68u));
    body = owners382(6357240u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid3, word1, U32(!load<U8>(6357628u, 0)));
    }
    if (!(U32(load<U8>(6358100u, 0)) & 1u)) {
        body = frame + 192u;
        indirect410(body, 314733u);
        browserhooks403(6357672u, body, 0.9259999990463257f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6358100u, 0, 1u);
    }
    store<U8>(frame, 66, entity);
    store<U8>(frame, 185, value9);
    store<U8>(frame, 184, value10);
    store<U8>(frame, 186, entity);
    store<U16>(frame, 64, U32(load<U16>(frame, 184)));
    setfillcolor(canvas, (frame + 64u));
    body = owners382(6357672u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid4 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid4, word1, U32(!load<U8>(6358060u, 0)));
    }
    if (!(U32(load<U8>(6358532u, 0)) & 1u)) {
        indirect410(6358104u, 332029u);
        store<U8>(6358532u, 0, 1u);
    }
    store<U8>(frame, 62, 51u);
    store<U8>(frame, 178, 51u);
    store<U16>(frame, 176, 54382u);
    store<U16>(frame, 60, 54382u);
    setfillcolor(canvas, (frame + 60u));
    body = owners382(6358104u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6358492u, 0)));
    }
    if (!(U32(load<U8>(6358964u, 0)) & 1u)) {
        body = frame + 192u;
        indirect410(body, 317455u);
        browserhooks403(6358536u, body, 1.0579999685287476f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6358964u, 0, 1u);
    }
    store<U8>(frame, 58, entity);
    store<U8>(frame, 169, value9);
    store<U8>(frame, 168, value10);
    store<U8>(frame, 170, entity);
    store<U16>(frame, 56, U32(load<U16>(frame, 168)));
    setfillcolor(canvas, (frame + 56u));
    body = owners382(6358536u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6358924u, 0)));
    }
    if (value13) goto done48;
    if (!(U32(load<U8>(6359396u, 0)) & 1u)) {
        indirect410(6358968u, 325563u);
        store<U8>(6359396u, 0, 1u);
    }
    if (!(U32(load<U8>(6359828u, 0)) & 1u)) {
        browserhooks403(6359400u, 6358968u, 0.9259999990463257f, 1u, 1u, 1.0f);
        store<U8>(6359828u, 0, 1u);
    }
    store<U8>(frame, 54, value5);
    store<U8>(frame, 161, value8);
    store<U8>(frame, 160, value7);
    store<U8>(frame, 162, value5);
    store<U16>(frame, 52, U32(load<U16>(frame, 160)));
    setfillcolor(canvas, (frame + 52u));
    body = owners382(6358968u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid7 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid7, word1, U32(!load<U8>(6359356u, 0)));
    }
    store<U8>(frame, 50, entity);
    store<U8>(frame, 153, value9);
    store<U8>(frame, 152, value10);
    store<U8>(frame, 154, entity);
    store<U16>(frame, 48, U32(load<U16>(frame, 152)));
    setfillcolor(canvas, (frame + 48u));
    body = owners382(6359400u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid8 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid8, word1, U32(!load<U8>(6359788u, 0)));
    }
    if (!(U32(load<U8>(6360260u, 0)) & 1u)) {
        body = frame + 192u;
        indirect410(body, 421015u);
        browserhooks403(6359832u, body, 0.9259999990463257f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6360260u, 0, 1u);
    }
    store<U8>(frame, 46, entity);
    store<U8>(frame, 145, value9);
    store<U8>(frame, 144, value10);
    store<U8>(frame, 146, entity);
    store<U16>(frame, 44, U32(load<U16>(frame, 144)));
    setfillcolor(canvas, (frame + 44u));
    body = owners382(6359832u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid9 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid9, word1, U32(!load<U8>(6360220u, 0)));
    }
    if (!(U32(load<U8>(6360692u, 0)) & 1u)) {
        indirect410(6360264u, 363133u);
        store<U8>(6360692u, 0, 1u);
    }
    if (!(U32(load<U8>(6361124u, 0)) & 1u)) {
        browserhooks403(6360696u, 6360264u, 0.9259999990463257f, 1u, 1u, 1.0f);
        store<U8>(6361124u, 0, 1u);
    }
    store<U8>(frame, 42, value15);
    store<U8>(frame, 137, value19);
    store<U8>(frame, 136, value16);
    store<U8>(frame, 138, value15);
    store<U16>(frame, 40, U32(load<U16>(frame, 136)));
    setfillcolor(canvas, (frame + 40u));
    body = owners382(6360264u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid10 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid10, word1, U32(!load<U8>(6360652u, 0)));
    }
    store<U8>(frame, 38, value14);
    store<U8>(frame, 129, value18);
    store<U8>(frame, 128, value17);
    store<U8>(frame, 130, value14);
    store<U16>(frame, 36, U32(load<U16>(frame, 128)));
    setfillcolor(canvas, (frame + 36u));
    body = owners382(6360696u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid11 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid11, word1, U32(!load<U8>(6361084u, 0)));
    }
    if (!(U32(load<U8>(6361556u, 0)) & 1u)) {
        body = frame + 192u;
        indirect410(body, 355404u);
        browserhooks403(6361128u, body, 1.5870000123977661f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6361556u, 0, 1u);
    }
    store<U8>(frame, 34, value6);
    store<U8>(frame, 121, value12);
    store<U8>(frame, 120, value11);
    store<U8>(frame, 122, value6);
    store<U16>(frame, 32, U32(load<U16>(frame, 120)));
    setfillcolor(canvas, (frame + 32u));
    body = owners382(6361128u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid12 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid12, word1, U32(!load<U8>(6361516u, 0)));
    }
    if (!(U32(load<U8>(6361988u, 0)) & 1u)) {
        indirect410(6361560u, 355404u);
        store<U8>(6361988u, 0, 1u);
    }
    if (!(U32(load<U8>(6362420u, 0)) & 1u)) {
        browserhooks403(6361992u, 6361560u, 0.5329999923706055f, 1u, 1u, 1.0f);
        store<U8>(6362420u, 0, 1u);
    }
    store<U8>(frame, 30, value5);
    store<U8>(frame, 113, value8);
    store<U8>(frame, 112, value7);
    store<U8>(frame, 114, value5);
    store<U16>(frame, 28, U32(load<U16>(frame, 112)));
    setfillcolor(canvas, (frame + 28u));
    body = owners382(6361992u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid13 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid13, word1, U32(!load<U8>(6362380u, 0)));
    }
    store<U8>(frame, 26, value5);
    store<U8>(frame, 105, value8);
    store<U8>(frame, 104, value7);
    store<U8>(frame, 106, value5);
    store<U16>(frame, 24, U32(load<U16>(frame, 104)));
    setfillcolor(canvas, (frame + 24u));
    body = owners382(6361560u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid14 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid14, word1, U32(!load<U8>(6361948u, 0)));
    }
    if (!(U32(load<U8>(6362852u, 0)) & 1u)) {
        indirect410(6362424u, 362805u);
        store<U8>(6362852u, 0, 1u);
    }
    store<U8>(frame, 22, value6);
    store<U8>(frame, 97, value12);
    store<U8>(frame, 96, value11);
    store<U8>(frame, 98, value6);
    store<U16>(frame, 20, U32(load<U16>(frame, 96)));
    setfillcolor(canvas, (frame + 20u));
    body = owners382(6362424u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid15 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid15, word1, U32(!load<U8>(6362812u, 0)));
    }
    if (!(U32(load<U8>(6363284u, 0)) & 1u)) {
        indirect410(6362856u, 363074u);
        store<U8>(6363284u, 0, 1u);
    }
    if (!(U32(load<U8>(6363716u, 0)) & 1u)) {
        browserhooks403(6363288u, 6362856u, 0.5619999766349792f, 1u, 1u, 1.0f);
        store<U8>(6363716u, 0, 1u);
    }
    store<U8>(frame, 18, value5);
    store<U8>(frame, 89, value8);
    store<U8>(frame, 88, value7);
    store<U8>(frame, 90, value5);
    store<U16>(frame, 16, U32(load<U16>(frame, 88)));
    setfillcolor(canvas, (frame + 16u));
    body = owners382(6363288u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid16 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid16, word1, U32(!load<U8>(6363676u, 0)));
    }
    store<U8>(frame, 14, value6);
    store<U8>(frame, 81, value12);
    store<U8>(frame, 80, value11);
    store<U8>(frame, 82, value6);
    store<U16>(frame, 12, U32(load<U16>(frame, 80)));
    setfillcolor(canvas, (frame + 12u));
    body = owners382(6362856u);
    if (load<U32>(body, 0) == 4294967295u) goto done48;
    applytransform(canvas);
    canvasid17 = canvasview{canvas}.id();
    word1 = load<U32>(body, 0);
    fillstoredpath(canvasid17, word1, U32(!load<U8>(6363244u, 0)));
done48:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 648));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 664));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 656));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 672);
}

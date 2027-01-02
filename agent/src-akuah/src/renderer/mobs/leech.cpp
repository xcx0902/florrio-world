#include "functions.hpp"

// 世界繪製共用類型：leech、leechbody

// 原函式 7423
void artleech(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0, word1;
    U32 word2;
    F64 value14 = 0, value15 = 0, value16 = 0, value17 = 0, decimal1;
    F64 elapsedcast;
    F64 minimum;
    F64 time_ms;
    F64 maximum;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatex3;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvasd2;
    F32 value24 = 0, value25 = 0, real1, real0;
    F32 canvastranslatex;
    F32 canvastranslatex2;
    U64 value26 = 0, value27 = 0, wide0;
    frame = clientmem::pushframe(288);
    store<U32>(frame, 284, canvas);
    value15 = F64(elapsed);
    store<F64>(body, 16, (load<F64>(body, 16) + value15));
    store<U8>(frame, 282, 51u);
    store<U16>(frame, 280, 13107u);
    store<U32>(frame, 276, (frame + 280u));
    store<U32>(frame, 272, (frame + 284u));
    if (!entity) {
        savecanvas(canvasview{canvas}.id());
        entity = copymemory(((frame + 80u) | 4u), canvas, 184u);
        value5 = load<U32>(frame, 284);
        if (U32(load<U8>(value5, 56)) != 1u) {
            store<U8>(value5, 56, 1u);
            setlinejoin(load<U32>(value5, 228), 1u);
            value5 = load<U32>(frame, 284);
        }
        if (load<U32>(value5, 52) != 1u) {
            store<U32>(value5, 52, 1u);
            setlinecap(load<U32>(value5, 228), 1u);
            value5 = load<U32>(frame, 284);
        }
        store<U64>(frame, 72, (load<U64>((value5 + 16u), 0u)));
        value6 = frame + 64u;
        store<U64>(value6, 0, (load<U64>((value5 + 8u), 0u)));
        store<U64>(frame, 56, load<U64>(value5, 0));
        store<U8>(value5, 48, 1u);
        value18 = load<F32>(value5, 16);
        value19 = value18 * 0.0f;
        elapsed = load<F32>(value5, 0);
        value20 = load<F32>(value5, 8);
        value21 = value20 * 0.0f;
        store<F32>(value5, 0, (value19 + (elapsed + value21)));
        store<F32>(value5, 8, (value19 + (value20 + (elapsed * 0.0f))));
        store<F32>(value5, 16, (value18 + ((elapsed * 50.0f) + value21)));
        value18 = load<F32>((value5 + 20u), 0u);
        value19 = value18 * 0.0f;
        elapsed = load<F32>(value5, 4);
        value20 = load<F32>((value5 + 12u), 0u);
        value21 = value20 * 0.0f;
        store<F32>(value5, 4, (value19 + (elapsed + value21)));
        store<F32>(value5, 12, (value19 + (value20 + (elapsed * 0.0f))));
        store<F32>(value5, 20, (value18 + ((elapsed * 50.0f) + value21)));
        body = load<U32>(frame, 284);
        store<U8>(body, 48, 1u);
        value19 = load<F32>(body, 16);
        elapsed = load<F32>(body, 0);
        value18 = load<F32>(body, 8);
        store<F32>(body, 16, (value19 + ((elapsed * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(body, 8, (value19 + ((elapsed * -0.6442176699638367f) + (value18 * 0.7648422122001648f))));
        store<F32>(body, 0, (value19 + ((elapsed * 0.7648422122001648f) + (value18 * 0.6442176699638367f))));
        value19 = load<F32>(body, 20);
        elapsed = load<F32>(body, 4);
        value18 = load<F32>(body, 12);
        store<F32>(body, 20, (value19 + ((elapsed * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(body, 12, (value19 + ((elapsed * -0.6442176699638367f) + (value18 * 0.7648422122001648f))));
        store<F32>(body, 4, (value19 + ((elapsed * 0.7648422122001648f) + (value18 * 0.6442176699638367f))));
        paths2526((frame + 272u), 0.0f, 0.0f);
        store<U64>(value5, 16, load<U64>(frame, 72));
        store<U64>(value5, 8, load<U64>(value6, 0));
        store<U64>(value5, 0, load<U64>(frame, 56));
        store<U8>(value5, 48, 1u);
        word0 = load<U32>(frame, 284);
        beginpath(load<U32>(word0, 228));
        body = load<U32>(frame, 284);
        applytransform(body);
        movepath(load<U32>(body, 228), 50.0f, 0.0f);
        body = load<U32>(frame, 284);
        applytransform(body);
        quadraticpath(load<U32>(body, 228), 0.0f, -30.0f, -50.0f, 0.0f);
        body = load<U32>(frame, 284);
        store<U32>(body, 60, 1103626240u);
        setlinewidth(load<U32>(body, 228), 25.0f);
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 282))) / 255.0;
        value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value14 = values379(((value14 * value14) * 255.0));
        if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value14);
            goto done6;
        }
        word1 = 0u;
    done6:;
        value5 = word1;
        store<U8>(word0, 18, word1);
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 281))) / 255.0;
        value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value14 = values379(((value14 * value14) * 255.0));
        if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value14);
            goto done8;
        }
        word1 = 0u;
    done8:;
        store<U8>(word0, 49, word1);
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 280))) / 255.0;
        value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value14 = values379(((value14 * value14) * 255.0));
        if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value14);
            goto done10;
        }
        word1 = 0u;
    done10:;
        store<U8>(word0, 48, word1);
        store<U8>(frame, 50, value5);
        store<U16>(frame, 16, U32(load<U16>(frame, 48)));
        setstrokecolor(load<U32>(frame, 284), (frame + 16u));
        body = load<U32>(frame, 284);
        applytransform(body);
        strokepath(load<U32>(body, 228));
        body = load<U32>(frame, 284);
        store<U32>(body, 60, 1097859072u);
        setlinewidth(load<U32>(body, 228), 15.0f);
        store<U8>(frame, 14, U32(load<U8>(frame, 282)));
        store<U16>(frame, 12, U32(load<U16>(frame, 280)));
        setstrokecolor(load<U32>(frame, 284), (frame + 12u));
        body = load<U32>(frame, 284);
        applytransform(body);
        strokepath(load<U32>(body, 228));
        body = copymemory(canvas, entity, 178u);
        beginpath(load<U32>(body, 228));
        restorecanvas(load<U32>(body, 228));
        goto done2;
    }
    word0 = load<U32>(entity, 108);
    value8 = load<U32>(word0, 12);
    value10 = U32(load<U8>(entity, 58)) & 2u;
    if (!value10) {
        canvas = entities::entityview{entity}.registry();
        goto done12;
    }
    value6 = entities::entityview{entity}.handle();
    value26 = (U64(((value6 & 32767u) ^ (value6 >> 15)))) * 3432918353ull;
    value26 = (value26 >> (32ull & 63)) ^ value26;
    value27 = (value26 & 127ull) * 72340172838076673ull;
    value5 = U32(value26) >> 7;
    canvas = entities::entityview{entity}.registry();
    value11 = load<U32>(canvas, 432);
    value7 = load<U32>(canvas, 440);
    elapsed = load<F32>(body, 8);
    value12 = load<U32>(canvas, 428);
repeat14:;
    value5 = value5 & value7;
    value26 = (load<U64>((value12 + value5), 0u)) ^ value27;
    value26 = ((value26 ^ 18446744073709551615ull) & (value26 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value26)) {
        do {
            value13 = value11 + ((((U32(U64(__builtin_ctzg(value26, 64))) >> 3) + value5) & value7) << 3);
            if (load<U32>(value13, 0) == value6) goto done15;
            value26 = (value26 - 1ull) & value26;
            wide0 = value26;
        } while (wide0 != 0ull);
    }
    value9 = value9 + 8u;
    value5 = value9 + value5;
    goto repeat14;
done15:;
    word2 = load<U32>(value13, 4);
    word2 = U32(load<U8>(word2, 12)) & 1u;
    value16 = word2 ? 1.0 : 0.0;
    elapsedcast = F64(elapsed);
    value15 = expmone((value15 * -0.021400496636323946));
    minimum = __builtin_wasm_min_f64((-value15), 1.0);
    value17 = U32(value15 > 0.0) ? 0.0 : minimum;
    value15 = ((value16 - elapsedcast) * value17) + elapsedcast;
    if (!U32(value17 > 0.0)) goto done18;
    if (elapsedcast != value15) goto done18;
    value15 = nextfloat(elapsedcast, value16);
done18:;
    store<F32>(body, 8, F32(value15));
done12:;
    canvas = load<U32>(canvas, 1388);
    word0 = load<U32>((canvas + 25068u), 0u);
    word1 = load<U32>((canvas + 25072u), 0u);
    if (recordreaders2525(word0, word1, entity)) goto done2;
    canvas = entities::entityview{entity}.radius();
    if (!entities::radiusview{canvas}.interpolating()) {
        real0 = canvasview{canvas}.translatex();
        goto done19;
    }
    time_ms = clockms();
    canvastranslatex = canvasview{canvas}.translatex();
    elapsed = canvasview{canvas}.translatey();
    decimal1 = (time_ms - entities::radiusview{canvas}.starttime()) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((canvastranslatex - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
done19:;
    elapsed = real0;
    composeflash((frame + 40u), entities::entityview{entity}.flash());
    value5 = load<U32>(frame, 284);
    if (U32(load<U8>(value5, 56)) != 1u) {
        store<U8>(value5, 56, 1u);
        setlinejoin(load<U32>(value5, 228), 1u);
        value5 = load<U32>(frame, 284);
    }
    if (load<U32>(value5, 52) != 1u) {
        store<U32>(value5, 52, 1u);
        setlinecap(load<U32>(value5, 228), 1u);
    }
    elapsed = F32(((F64(elapsed) * 10.0) / 12.5));
    if (!value8) goto done24;
    canvas = load<U32>(value8, 100);
    if (!canvas) goto done24;
    if (!((U32(load<U16>(canvas, 12)) & 254u) == 34u)) {
    done24:;
        word0 = frame;
        value18 = 1.0f - (F32((F64(U32(load<U8>(frame, 43))) / 255.0)));
        real1 = value18 * (F32((F64(U32(load<U8>(frame, 281))) / 255.0)));
        value19 = (real1 + (F32((F64(U32(load<U8>(frame, 41))) / 255.0)))) * 255.0f;
        if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value19);
            goto done25;
        }
        word1 = 0u;
    done25:;
        store<U8>(word0, 281, word1);
        word0 = frame;
        real1 = value18 * (F32((F64(U32(load<U8>(frame, 280))) / 255.0)));
        value19 = (real1 + (F32((F64(U32(load<U8>(frame, 40))) / 255.0)))) * 255.0f;
        if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value19);
            goto done27;
        }
        word1 = 0u;
    done27:;
        store<U8>(word0, 280, word1);
        word0 = frame;
        real1 = value18 * (F32((F64(U32(load<U8>(frame, 282))) / 255.0)));
        value18 = (real1 + (F32((F64(U32(load<U8>(frame, 42))) / 255.0)))) * 255.0f;
        if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value18);
            goto done29;
        }
        word1 = 0u;
    done29:;
        value5 = word1;
        store<U8>(word0, 282, word1);
        value18 = load<F32>(body, 8);
        value14 = load<F64>(body, 16);
        store<U8>(frame, 22, value5);
        store<U16>(frame, 20, U32(load<U16>(frame, 280)));
        paths2524(load<U32>(frame, 284), (frame + 20u), elapsed, U32(value10 != 0u), F32(value14), value18);
        goto done2;
    }
    value6 = load<U32>(frame, 284);
    body = value6;
    store<U64>(frame, 96, (load<U64>((body + 16u), 0u)));
    store<U64>(frame, 88, load<U64>(value6, 8));
    store<U64>(frame, 80, load<U64>(value6, 0));
    store<U64>(value6, 0, 1065353216ull);
    store<U64>(value6, 8, 4575657221408423936ull);
    store<U64>(body, 16, 0ull);
    store<U8>(value6, 48, 1u);
    word0 = entities::entityview{entity}.registry();
    word0 = load<U32>(word0, 1388) + 24936u;
    recordwriters797(word0, load<U32>(frame, 284));
    value5 = entity;
    do {
        body = load<U32>(value5, 100);
        if (!body) goto done34;
        canvas = load<U16>(body, 12);
        if ((canvas & 254u) != 34u) goto done34;
        if ((U32(load<U8>(value5, 58)) & 2u)) goto done33;
    done34:;
        if (!(U32(load<U8>(value5, 60)) & 8u)) goto done31;
        word0 = load<U32>(value5, 108);
        value5 = load<U32>(word0, 12);
    } while (value5);
    goto done31;
done33:;
    value7 = load<U32>(body, 32);
    if (value7) goto done35;
    word0 = load<U32>(body, 0);
    value7 = load<U32>(word0, 0);
    if (load<U8>(value7, 3)) {
        word0 = load<U32>(value7, 1388);
        word0 = U32(load<U8>(word0, 492)) & 1u;
        goto done36;
    }
    word0 = 0u;
done36:;
    value7 = word0;
    canvas = mobdefinition((canvas & 255u));
    value9 = U32(load<U16>(body, 12));
    store<U8>(frame, 58, value7);
    store<U16>(frame, 56, value9);
    word1 = load<U32>(canvas, 144);
    value7 = reinterpret_cast<U32(*)(U32)>(word1)((frame + 56u));
    canvas = load<U32>(body, 32);
    store<U32>(body, 32, value7);
    if (!canvas) goto done35;
    word0 = canvas;
    word1 = load<U32>(canvas, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value7 = load<U32>(body, 32);
done35:;
    value5 = load<U32>(value5, 84);
    body = load<U32>(frame, 284);
    store<U64>(frame, 72, load<U64>(body, 16));
    store<U64>((frame + 64u), 0u, load<U64>(body, 8));
    store<U64>(frame, 56, load<U64>(body, 0));
    if (!load<U8>(value5, 352)) {
        mathusers452(value5);
    }
    value14 = load<F64>(value5, 360);
    value15 = load<F64>(value5, 368);
    store<U8>(body, 48, 1u);
    value22 = load<F32>(body, 20);
    value23 = value22 * 0.0f;
    value18 = load<F32>(body, 4);
    value19 = load<F32>(body, 12);
    store<F32>(body, 12, (value23 + ((value18 * 0.0f) + value19)));
    value24 = load<F32>(body, 16);
    value25 = value24 * 0.0f;
    value20 = load<F32>(body, 0);
    value21 = load<F32>(body, 8);
    store<F32>(body, 8, (value25 + ((value20 * 0.0f) + value21)));
    store<F32>(body, 0, (value25 + (value20 + (value21 * 0.0f))));
    real1 = value22;
    value22 = F32(value14);
    value25 = F32(value15);
    store<F32>(body, 20, (real1 + ((value18 * value22) + (value19 * value25))));
    store<F32>(body, 16, (value24 + ((value20 * value22) + (value21 * value25))));
    store<F32>(body, 4, (value23 + (value18 + (value19 * 0.0f))));
    canvas = load<U32>(frame, 284);
    if (!load<U8>(value5, 352)) {
        mathusers452(value5);
    }
    value14 = load<F64>(value5, 376);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    canvasc = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((canvastranslatex2 + ((canvasa * 0.0f) + (canvasc * 0.0f))));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    canvasd = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((canvastranslatey + ((canvasb * 0.0f) + (canvasd * 0.0f))));
    value14 = F64(F32(value14));
    value15 = trigsine(value14);
    value25 = canvastranslatey * 0.0f;
    value18 = F32(trigcosine(value14));
    value19 = F32(value15);
    canvasview{canvas}.setd((value25 + ((canvasd * value18) - (canvasb * value19))));
    value24 = canvastranslatex2 * 0.0f;
    canvasview{canvas}.setc((value24 + ((canvasc * value18) - (canvasa * value19))));
    canvasview{canvas}.setb((value25 + ((canvasb * value18) + (canvasd * value19))));
    canvasview{canvas}.seta((value24 + ((canvasa * value18) + (canvasc * value19))));
    canvas = load<U32>(frame, 284);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex3 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    value20 = canvasa2 * 0.0f;
    canvasc2 = canvasview{canvas}.c();
    value22 = canvasc2 * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex3 + (value20 + value22)));
    value23 = canvastranslatex3 * 0.0f;
    value18 = elapsed / 10.0f;
    canvasview{canvas}.setc((value23 + (value20 + (canvasc2 * value18))));
    canvasview{canvas}.seta((value23 + ((canvasa2 * value18) + value22)));
    canvastranslatey2 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    value21 = canvasb2 * 0.0f;
    canvasd2 = canvasview{canvas}.d();
    value23 = canvasd2 * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey2 + (value21 + value23)));
    value19 = canvastranslatey2 * 0.0f;
    canvasview{canvas}.setd((value19 + (value21 + (value18 * canvasd2))));
    canvasview{canvas}.setb((value19 + ((canvasb2 * value18) + value23)));
    real1 = F32(load<F64>(value7, 16));
    paths2526((frame + 272u), real1, load<F32>(value7, 8));
    store<U64>(body, 16, load<U64>(frame, 72));
    store<U64>(body, 8, (load<U64>((frame + 64u), 0u)));
    store<U64>(body, 0, load<U64>(frame, 56));
    store<U8>(body, 48, 1u);
done31:;
    word0 = load<U32>(frame, 284);
    beginpath(load<U32>(word0, 228));
    canvas = load<U32>(frame, 284);
    body = entities::entityview{entity}.pose();
    if (!entities::poseview{body}.ready()) {
        mathusers452(body);
    }
    value14 = entities::poseview{body}.worldx();
    value15 = entities::poseview{body}.worldy();
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), F32(value14), F32(value15));
    do {
        body = load<U32>(value8, 100);
        if (!body) goto done41;
        if ((U32(load<U16>(body, 12)) & 254u) != 34u) goto done41;
        composeflash((frame + 56u), load<U32>(value8, 80));
        word0 = load<U8>(frame, 59);
        if (word0 > U32(load<U8>(frame, 43))) {
            store<U32>(frame, 40, load<U32>(frame, 56));
        }
        entity = load<U32>(frame, 284);
        body = load<U32>(value8, 84);
        if (!load<U8>(body, 352)) {
            mathusers452(body);
        }
        value14 = load<F64>(body, 360);
        value15 = load<F64>(body, 368);
        applytransform(entity);
        linepath(load<U32>(entity, 228), F32(value14), F32(value15));
        word0 = load<U32>(value8, 108);
        value8 = load<U32>(word0, 12);
    } while (value8);
done41:;
    word0 = frame;
    value18 = 1.0f - (F32((F64(U32(load<U8>(frame, 43))) / 255.0)));
    real1 = value18 * (F32((F64(U32(load<U8>(frame, 282))) / 255.0)));
    value19 = (real1 + (F32((F64(U32(load<U8>(frame, 42))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done44;
    }
    word1 = 0u;
done44:;
    store<U8>(word0, 282, word1);
    word0 = frame;
    real1 = value18 * (F32((F64(U32(load<U8>(frame, 281))) / 255.0)));
    value19 = (real1 + (F32((F64(U32(load<U8>(frame, 41))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done46;
    }
    word1 = 0u;
done46:;
    store<U8>(word0, 281, word1);
    word0 = frame;
    real1 = value18 * (F32((F64(U32(load<U8>(frame, 280))) / 255.0)));
    value18 = (real1 + (F32((F64(U32(load<U8>(frame, 40))) / 255.0)))) * 255.0f;
    if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done48;
    }
    word1 = 0u;
done48:;
    store<U8>(word0, 280, word1);
    body = load<U32>(frame, 284);
    elapsed = elapsed + elapsed;
    value18 = elapsed + 5.0f;
    store<F32>(body, 60, value18);
    setlinewidth(load<U32>(body, 228), value18);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 282))) / 255.0;
    value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done50;
    }
    word1 = 0u;
done50:;
    value5 = word1;
    store<U8>(word0, 30, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 281))) / 255.0;
    value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done52;
    }
    word1 = 0u;
done52:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 280))) / 255.0;
    value14 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done54;
    }
    word1 = 0u;
done54:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, value5);
    store<U16>(frame, 28, U32(load<U16>(frame, 32)));
    setstrokecolor(load<U32>(frame, 284), (frame + 28u));
    body = load<U32>(frame, 284);
    applytransform(body);
    strokepath(load<U32>(body, 228));
    body = load<U32>(frame, 284);
    elapsed = elapsed + -5.0f;
    store<F32>(body, 60, elapsed);
    setlinewidth(load<U32>(body, 228), elapsed);
    store<U8>(frame, 26, U32(load<U8>(frame, 282)));
    store<U16>(frame, 24, U32(load<U16>(frame, 280)));
    setstrokecolor(load<U32>(frame, 284), (frame + 24u));
    body = load<U32>(frame, 284);
    applytransform(body);
    strokepath(load<U32>(body, 228));
    store<U64>(value6, 16, load<U64>(frame, 96));
    store<U64>(value6, 8, load<U64>(frame, 88));
    store<U64>(value6, 0, load<U64>(frame, 80));
    store<U8>(value6, 48, 1u);
done2:;
    clientmem::popframe(frame, 288);
}

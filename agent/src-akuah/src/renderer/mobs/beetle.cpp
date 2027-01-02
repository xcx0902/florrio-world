#include "functions.hpp"

// 世界繪製共用類型：beetle、beetlehel、beetlenazar、beetlemummy、beetlepharaoh

// 原函式 7650
void artbeetle(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value14 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 copydest3;
    U32 copydest4;
    U32 canvasid6;
    U32 copydest5;
    U32 copydest6;
    U32 canvasid7;
    U32 canvasid8;
    U32 canvasid9;
    U32 canvasid10;
    U32 canvasid11;
    U32 canvasid12;
    U32 word1, word2, word3;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, decimal1, decimal2;
    F64 time_ms;
    F64 maximum;
    F64 minimum;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvasb2;
    F32 canvasd2;
    F32 canvasa2;
    F32 canvasb3;
    F32 canvasd3;
    F32 canvasa3;
    F32 canvasc3;
    F32 canvasa4;
    F32 canvasb4;
    F32 canvasc4;
    F32 canvasd4;
    F32 canvasparenttranslatex;
    F32 canvasparentc;
    F32 canvastranslatex5;
    F32 canvasc5;
    F32 canvastranslatey3;
    F32 canvasd5;
    F32 canvastranslatey4;
    F32 canvasd6;
    F32 canvastranslatex6;
    F32 canvasa5;
    F32 canvasc6;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 canvastranslatex2;
    F32 canvasc2;
    F32 canvastranslatex3;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvastranslatex4;
    F32 canvasparentd;
    F32 canvastranslatey2;
    F32 real0, real1, real2, real3, real4, real5;
    U64 value31 = 0, value32 = 0, wide2;
    frame = clientmem::pushframe(672);
    canvasview{canvas}.savetransform(frame, 648);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value19 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value19))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value19)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value19 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value22 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value24 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value22 + value24)));
    value20 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value20 + (value22 + (value19 * canvasc))));
    canvasview{canvas}.seta((value20 + ((canvasa * value19) + value24)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value22 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value24 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value22 + value24)));
    value20 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value20 + (value22 + (value19 * canvasd))));
    canvasview{canvas}.setb((value20 + ((canvasb * value19) + value24)));
    value15 = F64(elapsed);
    store<F64>(body, 16, (load<F64>(body, 16) + value15));
    value7 = 23u;
    value8 = 173u;
    value6 = 23u;
    value5 = load<U16>(body, 4);
    switch (((value5 & 255u) - 55u)) {
        case 0: goto done5;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done6;
        default: goto done7;
    }
done7:;
    if (((value5 - 77u) & 255u) > 1u) {
        value6 = 176u;
        value7 = 93u;
        value8 = 144u;
        goto done5;
    }
    value6 = 93u;
    value7 = 176u;
    value8 = 131u;
    goto done5;
done6:;
    value6 = 189u;
    value7 = 19u;
    value8 = 18u;
done5:;
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    word0 = body;
    decimal1 = value15 * 0.3;
    if (!entity) {
        value10 = 51u;
        value9 = 51u;
        value5 = 51u;
        decimal2 = load<F64>(body, 24);
        goto done11;
    }
    word2 = load<U32>(entity, 100);
    if (!(U32(load<U8>(word2, 14)) & 1u)) goto done13;
    value5 = load<U16>(body, 4);
    if ((value5 & 255u) == 55u) goto done13;
    if (((value5 - 77u) & 255u) > 1u) {
        value6 = 99u;
        value7 = 231u;
        value8 = 255u;
        goto done13;
    }
    value6 = 96u;
    value7 = 203u;
    value8 = 193u;
done13:;
    value5 = frame + 136u;
    value10 = entities::entityview{entity}.flash();
    composeflash(value5, value10);
    value9 = U32(load<U8>(frame, 136));
    value11 = U32(load<U8>(frame, 137));
    value12 = U32(load<U8>(frame, 138));
    value14 = U32(load<U8>(frame, 139));
    composeflash(value5, value10);
    value5 = entities::entityview{entity}.handle();
    value31 = (U64(((value5 & 32767u) ^ (value5 >> 15)))) * 3432918353ull;
    value31 = (value31 >> (32ull & 63)) ^ value31;
    value32 = (value31 & 127ull) * 72340172838076673ull;
    value10 = U32(value31) >> 7;
    value19 = 1.0f - (F32((F64(value14) / 255.0)));
    value20 = (value19 * (F32((F64(value6) / 255.0)))) + (F32((F64(value12) / 255.0)));
    value21 = (value19 * (F32((F64(value7) / 255.0)))) + (F32((F64(value11) / 255.0)));
    value22 = (value19 * (F32((F64(value8) / 255.0)))) + (F32((F64(value9) / 255.0)));
    value19 = (1.0f - (F32((F64(U32(load<U8>(frame, 139))) / 255.0)))) * 0.20000000298023224f;
    value23 = value19 + (F32((F64(U32(load<U8>(frame, 138))) / 255.0)));
    value24 = value19 + (F32((F64(U32(load<U8>(frame, 137))) / 255.0)));
    value25 = value19 + (F32((F64(U32(load<U8>(frame, 136))) / 255.0)));
    entity = entities::entityview{entity}.registry();
    value8 = load<U32>(entity, 432);
    value6 = load<U32>(entity, 440);
    value26 = load<F32>(body, 8);
    value9 = load<U32>(entity, 428);
    entity = 0u;
repeat15:;
    value7 = value6 & value10;
    value31 = (load<U64>((value9 + value7), 0u)) ^ value32;
    value31 = ((value31 ^ 18446744073709551615ull) & (value31 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value31)) {
        do {
            value10 = value8 + ((((U32(U64(__builtin_ctzg(value31, 64))) >> 3) + value7) & value6) << 3);
            if (load<U32>(value10, 0) == value5) goto done16;
            value31 = (value31 - 1ull) & value31;
            wide2 = value31;
        } while (wide2 != 0ull);
    }
    entity = entity + 8u;
    value10 = entity + value7;
    goto repeat15;
done16:;
    word2 = load<U32>(value10, 4);
    entity = U32(load<U8>(word2, 12));
    value15 = expmone((value15 * -0.021400496636323946));
    value19 = value23 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done19;
    }
    word2 = 0u;
done19:;
    value5 = word2;
    value19 = value24 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done21;
    }
    word2 = 0u;
done21:;
    value9 = word2;
    value16 = -value15;
    entity = entity & 1u;
    value19 = value25 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done23;
    }
    word2 = 0u;
done23:;
    value10 = word2;
    value7 = U32(value15 > 0.0);
    value16 = __builtin_wasm_min_f64(value16, 1.0);
    value18 = entity ? 1.0 : 0.0;
    value15 = F64(value26);
    value19 = value20 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done25;
    }
    word2 = 0u;
done25:;
    value6 = word2;
    value16 = value7 ? 0.0 : value16;
    value17 = value18 - value15;
    value19 = value21 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done27;
    }
    word2 = 0u;
done27:;
    value7 = word2;
    value17 = value17 * value16;
    entity = U32(value16 > 0.0);
    value19 = value22 * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done29;
    }
    word2 = 0u;
done29:;
    value8 = word2;
    value16 = value17 + value15;
    if (!entity) goto done31;
    if (value15 != value16) goto done31;
    value16 = nextfloat(value15, value18);
done31:;
    value19 = F32(value16);
    store<F32>(body, 8, value19);
    decimal2 = load<F64>(body, 24) + ((F64(((value19 * 500.0f) * elapsed))) / 1000.0);
done11:;
    store<F64>(word0, 24, (decimal1 + decimal2));
    if (U32(load<U8>(body, 4)) != 55u) {
        value11 = (frame + 136u) | 4u;
        entity = 4294967295u;
        do {
            savecanvas(canvasview{canvas}.id());
            copydest = copymemory(value11, canvas, 184u);
            elapsed = canvasview{canvas}.translatey();
            canvasb2 = canvasview{canvas}.b();
            canvasd2 = canvasview{canvas}.d();
            value23 = canvasd2 * 0.0f;
            value22 = elapsed + ((canvasb2 * 35.0f) + value23);
            canvasview{canvas}.settranslatey(value22);
            canvastranslatex2 = canvasview{canvas}.translatex();
            canvasa2 = canvasview{canvas}.a();
            canvasc2 = canvasview{canvas}.c();
            value27 = canvasc2 * 0.0f;
            value24 = canvastranslatex2 + ((canvasa2 * 35.0f) + value27);
            canvasview{canvas}.settranslatex(value24);
            value28 = elapsed * 0.0f;
            elapsed = value28 + (canvasd2 + (canvasb2 * 0.0f));
            canvasview{canvas}.setd(elapsed);
            value25 = canvastranslatex2 * 0.0f;
            value19 = value25 + (canvasc2 + (canvasa2 * 0.0f));
            canvasview{canvas}.setc(value19);
            value20 = value28 + (canvasb2 + value23);
            canvasview{canvas}.setb(value20);
            value21 = value25 + (canvasa2 + value27);
            canvasview{canvas}.seta(value21);
            value15 = load<F64>(body, 16);
            value23 = load<F32>(body, 8);
            canvasview{canvas}.setdirty(1u);
            canvasview{canvas}.settranslatey((value22 + ((value20 * 0.0f) + (elapsed * 0.0f))));
            canvasview{canvas}.settranslatex((value24 + ((value21 * 0.0f) + (value19 * 0.0f))));
            value16 = trigcosine((value15 * 0.03));
            decimal1 = F64((F32((((trigcosine((value15 * 0.01))) * -0.5) + 0.5))));
            minimum = __builtin_wasm_min_f64(F64(value23), 1.0);
            value15 = U32(value23 < 0.0f) ? 0.0 : minimum;
            value15 = (F64(S32(entity)) * 0.2) * (F64((F32(((decimal1 * (1.0 - value15)) + (value15 * (F64((F32(((value16 * -0.5) + 0.5)))))))))));
            value16 = trigsine(value15);
            value25 = value22 * 0.0f;
            value22 = F32(trigcosine(value15));
            value23 = F32(value16);
            canvasview{canvas}.setd((value25 + ((elapsed * value22) - (value20 * value23))));
            value24 = value24 * 0.0f;
            canvasview{canvas}.setc((value24 + ((value19 * value22) - (value21 * value23))));
            canvasview{canvas}.setb((value25 + ((value20 * value22) + (elapsed * value23))));
            canvasview{canvas}.seta((value24 + ((value21 * value22) + (value19 * value23))));
            beginpath(canvasview{canvas}.id());
            applytransform(canvas);
            elapsed = F32(S32((entity * 4294967281u)));
            movepath(canvasview{canvas}.id(), -10.0f, elapsed);
            applytransform(canvas);
            quadraticpath(canvasview{canvas}.id(), 15.0f, (F32(S32((entity * 4294967266u)))), 35.0f, elapsed);
            applytransform(canvas);
            quadraticpath(canvasview{canvas}.id(), 15.0f, (F32(S32((entity * 4294967276u)))), -10.0f, (F32(S32((entity * 4294967291u)))));
            closepath(canvasview{canvas}.id());
            store<U8>(frame, 70, value5);
            store<U8>(frame, 625, value9);
            store<U8>(frame, 624, value10);
            store<U8>(frame, 626, value5);
            store<U16>(frame, 68, U32(load<U16>(frame, 624)));
            setfillcolor(canvas, (frame + 68u));
            store<U8>(frame, 66, value5);
            store<U8>(frame, 617, value9);
            store<U8>(frame, 616, value10);
            store<U8>(frame, 618, value5);
            store<U16>(frame, 64, U32(load<U16>(frame, 616)));
            setstrokecolor(canvas, (frame + 64u));
            canvasview{canvas}.setlinewidthbits(1088421888u);
            setlinewidth(canvasview{canvas}.id(), 7.0f);
            fillpath(canvasview{canvas}.id());
            applytransform(canvas);
            strokepath(canvasview{canvas}.id());
            copydest2 = copymemory(canvas, copydest, 178u);
            beginpath(load<U32>(copydest2, 228));
            restorecanvas(load<U32>(copydest2, 228));
            value12 = U32(S32(entity) < 0);
            entity = entity + 2u;
        } while (value12);
        goto done32;
    }
    canvasview{canvas}.setlinewidthbits(1073741824u);
    setlinewidth(canvasview{canvas}.id(), 2.0f);
    store<U8>(frame, 62, 31u);
    store<U8>(frame, 642, 31u);
    store<U16>(frame, 640, 7967u);
    store<U16>(frame, 60, 7967u);
    setstrokecolor(canvas, (frame + 60u));
    store<U8>(frame, 58, 31u);
    store<U8>(frame, 634, 31u);
    store<U16>(frame, 632, 7967u);
    store<U16>(frame, 56, 7967u);
    setfillcolor(canvas, (frame + 56u));
    entity = 0u;
    do {
        value15 = load<F64>(body, 24);
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        value16 = (F64((F32(S32(entity)) * 0.25f))) + -0.5;
        value16 = (F64((F32((value16 + value16))))) * 0.45;
        value19 = F32((value16 + 0.08));
        elapsed = cosinef(value19);
        value19 = sinef(value19);
        value20 = 65.0f - ((elapsed * 40.0f) + (value19 * -0.0f));
        value21 = 0.0f - ((value19 * 40.0f) + (elapsed * 0.0f));
        movepath(canvasview{canvas}.id(), value20, value21);
        applytransform(canvas);
        value19 = F32((value16 + -0.08));
        elapsed = cosinef(value19);
        value19 = sinef(value19);
        value22 = 65.0f - ((elapsed * 40.0f) + (value19 * -0.0f));
        elapsed = 0.0f - ((value19 * 40.0f) + (elapsed * 0.0f));
        linepath(canvasview{canvas}.id(), value22, elapsed);
        applytransform(canvas);
        value15 = trigsine(((value15 * 0.015) + (F64(S32((entity << 1))))));
        value15 = F64((F32((value15 * 0.04))));
        value16 = value15 + 0.65;
        value15 = 0.35 - value15;
        real1 = (F32((value16 * (F64(((value20 + value22) * 0.5f)))))) + (F32((value15 * 65.0)));
        linepath(canvasview{canvas}.id(), real1, ((F32((value16 * (F64(((value21 + elapsed) * 0.5f)))))) + (F32((value15 * 0.0)))));
        closepath(canvasview{canvas}.id());
        fillpath(canvasview{canvas}.id());
        applytransform(canvas);
        strokepath(canvasview{canvas}.id());
        ++entity;
        word0 = entity;
    } while (word0 != 5u);
done32:;
    if (!(U32(load<U8>(6308096u, 0)) & 1u)) {
        indirect410(6307668u, 413395u);
        store<U8>(6308096u, 0, 1u);
    }
    if (!(U32(load<U8>(6308528u, 0)) & 1u)) {
        browserhooks403(6308100u, 6307668u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6308528u, 0, 1u);
    }
    switch ((U32(load<U8>(body, 4)) - 55u)) {
        case 0: goto done42;
        case 1: goto done40;
        case 2: goto done40;
        case 3: goto done40;
        case 4: goto done40;
        case 5: goto done40;
        case 6: goto done40;
        case 7: goto done40;
        case 8: goto done40;
        case 9: goto done40;
        case 10: goto done40;
        case 11: goto done40;
        case 12: goto done41;
        default: goto done40;
    }
done42:;
    if (!(U32(load<U8>(6308960u, 0)) & 1u)) {
        indirect410(6308532u, 413075u);
        store<U8>(6308960u, 0, 1u);
    }
    if (!(U32(load<U8>(6309392u, 0)) & 1u)) {
        owners768(6308964u, 6307668u, 6308532u);
        store<U8>(6309392u, 0, 1u);
    }
    if (!(U32(load<U8>(6309824u, 0)) & 1u)) {
        browserhooks403(6309396u, 6308964u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6309824u, 0, 1u);
    }
    store<U8>(frame, 46, value6);
    store<U8>(frame, 609, value7);
    store<U8>(frame, 608, value8);
    store<U8>(frame, 610, value6);
    store<U16>(frame, 44, U32(load<U16>(frame, 608)));
    setfillcolor(canvas, (frame + 44u));
    entity = owners382(6308964u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid, word1, U32(!load<U8>(6309352u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done47;
    }
    word1 = 0u;
done47:;
    entity = word1;
    store<U8>(word0, 42, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done49;
    }
    word1 = 0u;
done49:;
    store<U8>(word0, 601, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done51;
    }
    word1 = 0u;
done51:;
    store<U8>(word0, 600, word1);
    store<U8>(frame, 602, entity);
    store<U16>(frame, 40, U32(load<U16>(frame, 600)));
    setfillcolor(canvas, (frame + 40u));
    entity = 6309784u;
    value5 = owners382(6309396u);
    if (load<U32>(value5, 0) != 4294967295u) goto done39;
    goto done38;
done41:;
    if (!(U32(load<U8>(6310256u, 0)) & 1u)) {
        indirect410(6309828u, 403476u);
        store<U8>(6310256u, 0, 1u);
    }
    if (!(U32(load<U8>(6310688u, 0)) & 1u)) {
        browserhooks403(6310260u, 6309828u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6310688u, 0, 1u);
    }
    store<U8>(frame, 54, value6);
    store<U8>(frame, 593, value7);
    store<U8>(frame, 592, value8);
    store<U8>(frame, 594, value6);
    store<U16>(frame, 52, U32(load<U16>(frame, 592)));
    setfillcolor(canvas, (frame + 52u));
    entity = owners382(6309828u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(6310216u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done56;
    }
    word1 = 0u;
done56:;
    entity = word1;
    store<U8>(word0, 50, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done58;
    }
    word1 = 0u;
done58:;
    store<U8>(word0, 585, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done60;
    }
    word1 = 0u;
done60:;
    store<U8>(word0, 584, word1);
    store<U8>(frame, 586, entity);
    store<U16>(frame, 48, U32(load<U16>(frame, 584)));
    setfillcolor(canvas, (frame + 48u));
    entity = 6310648u;
    value5 = owners382(6310260u);
    if (load<U32>(value5, 0) != 4294967295u) goto done39;
    goto done38;
done40:;
    store<U8>(frame, 38, value6);
    store<U8>(frame, 577, value7);
    store<U8>(frame, 576, value8);
    store<U8>(frame, 578, value6);
    store<U16>(frame, 36, U32(load<U16>(frame, 576)));
    setfillcolor(canvas, (frame + 36u));
    entity = owners382(6307668u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid3, word1, U32(!load<U8>(6308056u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done63;
    }
    word1 = 0u;
done63:;
    entity = word1;
    store<U8>(word0, 34, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done65;
    }
    word1 = 0u;
done65:;
    store<U8>(word0, 569, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done67;
    }
    word1 = 0u;
done67:;
    store<U8>(word0, 568, word1);
    store<U8>(frame, 570, entity);
    store<U16>(frame, 32, U32(load<U16>(frame, 568)));
    setfillcolor(canvas, (frame + 32u));
    entity = 6308488u;
    value5 = owners382(6308100u);
    if (load<U32>(value5, 0) == 4294967295u) goto done38;
done39:;
    applytransform(canvas);
    canvasid4 = canvasview{canvas}.id();
    word1 = load<U32>(value5, 0);
    fillstoredpath(canvasid4, word1, U32(!load<U8>(entity, 0)));
done38:;
    if (U32(load<U8>(body, 4)) == 67u) {
        if (!(U32(load<U8>(6310696u, 0)) & 1u)) {
            initpetals();
            initpetals();
            entity = load<U32>(5719968u, 0);
            store<U64>(frame, 145, 0ull);
            store<U8>(frame, 160, 0u);
            store<U32>(frame, 156, 0u);
            store<U16>(frame, 136, 92u);
            store<U64>(frame, 138, 0ull);
            store<U32>(6310692u, 0, (reinterpret_cast<U32(*)(U32)>(entity)((frame + 136u))));
            store<U8>(6310696u, 0, 1u);
        }
        value15 = load<F64>(body, 16);
        elapsed = canvasview{canvas}.translatey();
        canvasb3 = canvasview{canvas}.b();
        canvasd3 = canvasview{canvas}.d();
        value22 = elapsed + ((canvasb3 * 0.0f) + (canvasd3 * 0.0f));
        canvasview{canvas}.settranslatey(value22);
        canvastranslatex3 = canvasview{canvas}.translatex();
        canvasa3 = canvasview{canvas}.a();
        canvasc3 = canvasview{canvas}.c();
        value25 = canvastranslatex3 + ((canvasa3 * 0.0f) + (canvasc3 * 0.0f));
        canvasview{canvas}.settranslatex(value25);
        value15 = values453((value15 * 0.006), 6.283185307179586);
        value16 = trigsine(value15);
        value28 = elapsed * 0.0f;
        elapsed = F32(trigcosine(value15));
        value19 = F32(value16);
        value26 = value28 + ((canvasd3 * elapsed) - (canvasb3 * value19));
        canvasview{canvas}.setd(value26);
        value29 = canvastranslatex3 * 0.0f;
        value27 = value29 + ((canvasc3 * elapsed) - (canvasa3 * value19));
        canvasview{canvas}.setc(value27);
        value20 = value28 + ((canvasb3 * elapsed) + (canvasd3 * value19));
        canvasview{canvas}.setb(value20);
        value19 = value29 + ((canvasa3 * elapsed) + (canvasc3 * value19));
        canvasview{canvas}.seta(value19);
        value15 = load<F64>(body, 16);
        canvasview{canvas}.setdirty(1u);
        elapsed = value20 * 0.0f;
        value21 = value26 * 0.0f;
        canvasview{canvas}.settranslatey((value22 + (elapsed + value21)));
        value23 = value19 * 0.0f;
        value24 = value27 * 0.0f;
        canvasview{canvas}.settranslatex((value25 + (value23 + value24)));
        value22 = value22 * 0.0f;
        real2 = elapsed;
        elapsed = F32((((((trigcosine((value15 * 0.01))) * -0.5) + 0.5) * 0.3) + 2.5));
        canvasview{canvas}.setd((value22 + (real2 + (value26 * elapsed))));
        value25 = value25 * 0.0f;
        canvasview{canvas}.setc((value25 + (value23 + (value27 * elapsed))));
        canvasview{canvas}.setb((value22 + ((value20 * elapsed) + value21)));
        canvasview{canvas}.seta((value25 + ((value19 * elapsed) + value24)));
        store<U64>(frame, 144, 72057598332895232ull);
        store<U8>(frame, 164, 0u);
        store<U64>(frame, 136, 0ull);
        store<U64>(frame, 156, 0ull);
        store<U8>(frame, 152, 0u);
        store<U8>(frame, 176, 1u);
        store<U64>(frame, 168, 0ull);
        body = load<U32>(6310692u, 0);
        word0 = body;
        word1 = canvas;
        word2 = frame + 136u;
        word3 = load<U32>(body, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        goto done69;
    }
    if (!(U32(load<U8>(6311128u, 0)) & 1u)) {
        entity = frame + 136u;
        indirect410(entity, 423485u);
        browserhooks403(6310700u, entity, 7.0f, 1u, 1u, 1.0f);
        owners443(entity);
        store<U8>(6311128u, 0, 1u);
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done73;
    }
    word1 = 0u;
done73:;
    entity = word1;
    store<U8>(word0, 30, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done75;
    }
    word1 = 0u;
done75:;
    value5 = word1;
    store<U8>(word0, 129, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done77;
    }
    word1 = 0u;
done77:;
    value6 = word1;
    store<U8>(word0, 128, word1);
    store<U8>(frame, 130, entity);
    store<U16>(frame, 28, U32(load<U16>(frame, 128)));
    setfillcolor(canvas, (frame + 28u));
    value7 = owners382(6310700u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(value7, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6311088u, 0)));
    }
    store<U8>(frame, 26, entity);
    store<U8>(frame, 121, value5);
    store<U8>(frame, 120, value6);
    store<U8>(frame, 122, entity);
    store<U16>(frame, 24, U32(load<U16>(frame, 120)));
    setfillcolor(canvas, (frame + 24u));
    value7 = canvas + 24u;
    value6 = 4294967279u;
    do {
        value12 = value6 ? 12u : 15u;
        value27 = F32(S32(value6));
        value10 = 4294967295u;
        do {
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            value14 = canvasview{canvas}.id();
            entity = clientstate::commandcapacity::get();
            word0 = entity;
            value9 = clientstate::commandbytes::get();
            value8 = value9 + 1u;
            if (word0 >= value8) {
                value5 = clientstate::commanddata::get();
                goto done83;
            }
            value5 = entity ? (entity << 1) : 64u;
            do {
                entity = value5;
                value5 = entity << 1;
            } while (entity < value8);
            value11 = clientstate::commanddata::get();
            value5 = allocblock(entity);
            copydest3 = copymemory(value5, value11, value9);
            freeblock(value11);
            clientstate::commanddata::set(copydest3);
            clientstate::commandcapacity::set(entity);
        done83:;
            store<U8>((value5 + value9), 0u, 14u);
            clientstate::commandbytes::set(value8);
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            entity = clientstate::commandcapacity::get();
            word0 = entity;
            value9 = value9 + 5u;
            if (word0 >= value9) {
                value5 = clientstate::commanddata::get();
                goto done87;
            }
            value5 = entity ? (entity << 1) : 64u;
            do {
                entity = value5;
                value5 = entity << 1;
            } while (entity < value9);
            value11 = clientstate::commanddata::get();
            value5 = allocblock(entity);
            copydest4 = copymemory(value5, value11, value8);
            freeblock(value11);
            clientstate::commanddata::set(copydest4);
            clientstate::commandcapacity::set(entity);
        done87:;
            store<U32>((value5 + value8), 0u, value14);
            clientstate::commandbytes::set(value9);
            entity = value10 * value12;
            if (!canvasview{canvas}.dirty()) goto done90;
            canvasview{canvas}.setdirty(0u);
            if (canvasview{canvas}.hasparent()) {
                canvasa4 = canvasview{canvas}.a();
                canvasb4 = canvasview{canvas}.b();
                canvasc4 = canvasview{canvas}.c();
                canvasd4 = canvasview{canvas}.d();
                canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
                elapsed = canvasview{canvas}.parenta();
                canvasparentc = canvasview{canvas}.parentc();
                canvasparenttranslatey = canvasview{canvas}.parenttranslatey();
                canvasparentb = canvasview{canvas}.parentb();
                canvastranslatex4 = canvasview{canvas}.translatex();
                canvasparentd = canvasview{canvas}.parentd();
                canvastranslatey2 = canvasview{canvas}.translatey();
                store<F32>(frame, 156, (canvasparenttranslatey + ((canvasparentb * canvastranslatex4) + (canvasparentd * canvastranslatey2))));
                store<F32>(frame, 152, (canvasparenttranslatex + ((elapsed * canvastranslatex4) + (canvasparentc * canvastranslatey2))));
                value28 = canvasparenttranslatey * 0.0f;
                store<F32>(frame, 148, (value28 + ((canvasparentb * canvasc4) + (canvasparentd * canvasd4))));
                value24 = canvasparenttranslatex * 0.0f;
                store<F32>(frame, 144, (value24 + ((elapsed * canvasc4) + (canvasparentc * canvasd4))));
                store<F32>(frame, 140, (value28 + ((canvasparentb * canvasa4) + (canvasparentd * canvasb4))));
                store<F32>(frame, 136, (value24 + ((elapsed * canvasa4) + (canvasparentc * canvasb4))));
                goto done91;
            }
            canvasview{canvas}.savetransform(frame, 136);
        done91:;
            if (!(comparebytes(value7, (frame + 136u), 24u))) goto done90;
            store<U64>(value7, 0, load<U64>(frame, 136));
            store<U64>(value7, 16, load<U64>(frame, 152));
            store<U64>(value7, 8, load<U64>(frame, 144));
            canvasid6 = canvasview{canvas}.id();
            real1 = load<F32>(frame, 136);
            real2 = load<F32>(frame, 140);
            real3 = load<F32>(frame, 144);
            real4 = load<F32>(frame, 148);
            real5 = load<F32>(frame, 152);
            settransform(canvasid6, real1, real2, real3, real4, real5, load<F32>(frame, 156));
        done90:;
            arcpath(canvasview{canvas}.id(), value27, F32(S32(entity)), 5.0f, 0.0f, 6.2831854820251465f, 0u);
            value14 = canvasview{canvas}.id();
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            entity = clientstate::commandcapacity::get();
            word0 = entity;
            value9 = clientstate::commandbytes::get();
            value8 = value9 + 1u;
            if (word0 >= value8) {
                value5 = clientstate::commanddata::get();
                goto done94;
            }
            value5 = entity ? (entity << 1) : 64u;
            do {
                entity = value5;
                value5 = entity << 1;
            } while (entity < value8);
            value11 = clientstate::commanddata::get();
            value5 = allocblock(entity);
            copydest5 = copymemory(value5, value11, value9);
            freeblock(value11);
            clientstate::commanddata::set(copydest5);
            clientstate::commandcapacity::set(entity);
        done94:;
            store<U8>((value5 + value9), 0u, 8u);
            clientstate::commandbytes::set(value8);
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            entity = clientstate::commandcapacity::get();
            word0 = entity;
            value9 = value9 + 5u;
            if (word0 >= value9) {
                value5 = clientstate::commanddata::get();
                goto done98;
            }
            value5 = entity ? (entity << 1) : 64u;
            do {
                entity = value5;
                value5 = entity << 1;
            } while (entity < value9);
            value11 = clientstate::commanddata::get();
            value5 = allocblock(entity);
            copydest6 = copymemory(value5, value11, value8);
            freeblock(value11);
            clientstate::commanddata::set(copydest6);
            clientstate::commandcapacity::set(entity);
        done98:;
            store<U32>((value5 + value8), 0u, value14);
            clientstate::commandbytes::set(value9);
            entity = U32(S32(value10) < 0);
            value10 = value10 + 2u;
        } while (entity);
        entity = U32(S32(value6) <= 0);
        value6 = value6 + 17u;
    } while (entity);
    if (((U32(load<U8>(body, 4)) - 77u) & 255u) >= 2u) goto done69;
    canvasview{canvas}.savetransform(frame, 136);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex5 = canvasview{canvas}.translatex();
    elapsed = canvasview{canvas}.a();
    canvasc5 = canvasview{canvas}.c();
    value21 = canvasc5 * 0.0f;
    value22 = canvastranslatex5 + ((elapsed * 15.0f) + value21);
    value19 = canvastranslatex5 * 0.0f;
    value21 = value19 + (elapsed + value21);
    value23 = value21 * 0.0f;
    value19 = value19 + ((elapsed * 0.0f) + canvasc5);
    elapsed = value19 * 0.0f;
    value20 = value22 + (value23 + elapsed);
    value24 = value20 * 0.0f;
    value22 = value22 * 0.0f;
    elapsed = value22 + ((value21 * 1.5299999713897705f) + elapsed);
    value19 = value22 + (value23 + (value19 * 1.5299999713897705f));
    canvasview{canvas}.seta((value24 + (elapsed + (value19 * 0.0f))));
    canvasview{canvas}.setc((value24 + ((elapsed * 0.0f) + value19)));
    canvasview{canvas}.settranslatex((value20 + ((elapsed * -55.0f) + (value19 * -55.0f))));
    canvastranslatey3 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    canvasd5 = canvasview{canvas}.d();
    value21 = canvasd5 * 0.0f;
    value22 = canvastranslatey3 + ((elapsed * 15.0f) + value21);
    value19 = canvastranslatey3 * 0.0f;
    value21 = value19 + (elapsed + value21);
    value23 = value21 * 0.0f;
    value19 = value19 + ((elapsed * 0.0f) + canvasd5);
    elapsed = value19 * 0.0f;
    value20 = value22 + (value23 + elapsed);
    value24 = value20 * 0.0f;
    value22 = value22 * 0.0f;
    elapsed = value22 + ((value21 * 1.5299999713897705f) + elapsed);
    value19 = value22 + (value23 + (value19 * 1.5299999713897705f));
    canvasview{canvas}.setb((value24 + (elapsed + (value19 * 0.0f))));
    canvasview{canvas}.setd((value24 + ((elapsed * 0.0f) + value19)));
    canvasview{canvas}.settranslatey((value20 + ((elapsed * -55.0f) + (value19 * -55.0f))));
    if (!(U32(load<U8>(6311560u, 0)) & 1u)) {
        indirect410(6311132u, 317066u);
        store<U8>(6311560u, 0, 1u);
    }
    if (!(U32(load<U8>(6311992u, 0)) & 1u)) {
        browserhooks403(6311564u, 6311132u, 2.3329999446868896f, 1u, 1u, 1.0f);
        store<U8>(6311992u, 0, 1u);
    }
    store<U8>(frame, 22, 161u);
    store<U8>(frame, 114, 161u);
    store<U16>(frame, 112, 56037u);
    store<U16>(frame, 20, 56037u);
    setfillcolor(canvas, (frame + 20u));
    entity = owners382(6311132u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid7 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid7, word1, U32(!load<U8>(6311520u, 0)));
    }
    store<U8>(frame, 18, 129u);
    store<U8>(frame, 106, 129u);
    store<U16>(frame, 104, 44727u);
    store<U16>(frame, 16, 44727u);
    setfillcolor(canvas, (frame + 16u));
    entity = owners382(6311564u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid8 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid8, word1, U32(!load<U8>(6311952u, 0)));
    }
    if (!(U32(load<U8>(6312424u, 0)) & 1u)) {
        indirect410(6311996u, 311993u);
        store<U8>(6312424u, 0, 1u);
    }
    if (!(U32(load<U8>(6312856u, 0)) & 1u)) {
        browserhooks403(6312428u, 6311996u, 2.3329999446868896f, 1u, 1u, 1.0f);
        store<U8>(6312856u, 0, 1u);
    }
    store<U8>(frame, 14, 161u);
    store<U8>(frame, 98, 161u);
    store<U16>(frame, 96, 56037u);
    store<U16>(frame, 12, 56037u);
    setfillcolor(canvas, (frame + 12u));
    entity = owners382(6311996u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid9 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid9, word1, U32(!load<U8>(6312384u, 0)));
    }
    store<U8>(frame, 10, 129u);
    store<U8>(frame, 90, 129u);
    store<U16>(frame, 88, 44727u);
    store<U16>(frame, 8, 44727u);
    setfillcolor(canvas, (frame + 8u));
    entity = owners382(6312428u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid10 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid10, word1, U32(!load<U8>(6312816u, 0)));
    }
    if (!(U32(load<U8>(6313288u, 0)) & 1u)) {
        indirect410(6312860u, 325747u);
        store<U8>(6313288u, 0, 1u);
    }
    if (!(U32(load<U8>(6313720u, 0)) & 1u)) {
        browserhooks403(6313292u, 6312860u, 2.3329999446868896f, 1u, 1u, 1.0f);
        store<U8>(6313720u, 0, 1u);
    }
    store<U8>(frame, 6, 161u);
    store<U8>(frame, 82, 161u);
    store<U16>(frame, 80, 56037u);
    store<U16>(frame, 4, 56037u);
    setfillcolor(canvas, (frame + 4u));
    entity = owners382(6312860u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid11 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid11, word1, U32(!load<U8>(6313248u, 0)));
    }
    store<U8>(frame, 2, 129u);
    store<U8>(frame, 74, 129u);
    store<U16>(frame, 72, 44727u);
    store<U16>(frame, 0, 44727u);
    setfillcolor(canvas, frame);
    entity = owners382(6313292u);
    word0 = entity;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid12 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid12, word1, U32(!load<U8>(6313680u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 136));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 152));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 144));
    canvasview{canvas}.setdirty(1u);
    if (U32(load<U8>(body, 4)) != 78u) goto done69;
    if (!(U32(load<U8>(6313732u, 0)) & 1u)) {
        word0 = browserhooks507(6313724u, 437223u, 3864u);
        store<U8>(6313732u, 0, 1u);
    }
    canvasview{canvas}.setdirty(1u);
    canvastranslatey4 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    canvasd6 = canvasview{canvas}.d();
    value21 = canvasd6 * 0.0f;
    value22 = canvastranslatey4 + ((elapsed * 15.0f) + value21);
    value23 = canvastranslatey4 * 0.0f;
    value19 = value23 + (elapsed + value21);
    elapsed = value23 + ((elapsed * 0.0f) + canvasd6);
    value20 = value22 + ((value19 * 0.0f) + (elapsed * 0.0f));
    value21 = value22 * 0.0f;
    value22 = value21 + ((value19 * 6.123234e-17f) - elapsed);
    value23 = value22 * 0.0f;
    value19 = value21 + (value19 + (elapsed * 6.123234e-17f));
    elapsed = value19 * 0.0f;
    value24 = value20 + (value23 + elapsed);
    value20 = value20 * 0.0f;
    elapsed = value20 + ((value22 * 1.5f) + elapsed);
    value19 = value20 + (value23 + (value19 * 1.5f));
    canvasview{canvas}.settranslatey((value24 + ((elapsed * -55.0f) + (value19 * -55.0f))));
    canvastranslatex6 = canvasview{canvas}.translatex();
    canvasa5 = canvasview{canvas}.a();
    canvasc6 = canvasview{canvas}.c();
    value23 = canvasc6 * 0.0f;
    value25 = canvastranslatex6 + ((canvasa5 * 15.0f) + value23);
    value26 = canvastranslatex6 * 0.0f;
    value21 = value26 + (canvasa5 + value23);
    value20 = value26 + ((canvasa5 * 0.0f) + canvasc6);
    value22 = value25 + ((value21 * 0.0f) + (value20 * 0.0f));
    value23 = value25 * 0.0f;
    value25 = value23 + ((value21 * 6.123234e-17f) - value20);
    value26 = value25 * 0.0f;
    value21 = value23 + (value21 + (value20 * 6.123234e-17f));
    value20 = value21 * 0.0f;
    value23 = value22 + (value26 + value20);
    value22 = value22 * 0.0f;
    value20 = value22 + ((value25 * 1.5f) + value20);
    value21 = value22 + (value26 + (value21 * 1.5f));
    canvasview{canvas}.settranslatex((value23 + ((value20 * -55.0f) + (value21 * -55.0f))));
    value22 = value24 * 0.0f;
    canvasview{canvas}.setd((value22 + ((elapsed * 0.0f) + value19)));
    value23 = value23 * 0.0f;
    canvasview{canvas}.setc((value23 + ((value20 * 0.0f) + value21)));
    canvasview{canvas}.setb((value22 + (elapsed + (value19 * 0.0f))));
    canvasview{canvas}.seta((value23 + (value20 + (value21 * 0.0f))));
    indirect678(load<U32>(6313724u, 0), canvas);
done69:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 648));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 664));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 656));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 672);
}

#include "functions.hpp"

// 世界繪製共用類型：leafbug、leafbugshiny

// 原函式 7555
void artleafbug(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, word0, word1, word2;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 value35 = 0, value36 = 0, real0, real1, real2, real3;
    F32 real4, real5;
    F64 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    F64 time_ms;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    U64 value43 = 0, value44 = 0, wide1;
    frame = clientmem::pushframe(144);
    store<U32>(frame, 116, canvas);
    canvasview{canvas}.savetransform(frame, 88);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value23 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value23))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value23)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value23 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value26 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value28 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value26 + value28)));
    value24 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value24 + (value26 + (value23 * canvasc))));
    canvasview{canvas}.seta((value24 + ((canvasa * value23) + value28)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value26 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value28 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value26 + value28)));
    value24 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value24 + (value26 + (value23 * canvasd))));
    canvasview{canvas}.setb((value24 + ((canvasb * value23) + value28)));
    value39 = F64(elapsed);
    store<F64>(body, 8, (load<F64>(body, 8) + value39));
    if (U32(load<U8>(body, 4)) != 73u) {
        value13 = 133u;
        value14 = 33u;
        value19 = 64u;
        value20 = 60u;
        value21 = 50u;
        value22 = 168u;
        value15 = 82u;
        word0 = 60u;
        goto done5;
    }
    value14 = 190u;
    value19 = 63u;
    value20 = 64u;
    value22 = 235u;
    value15 = 52u;
    value21 = 235u;
    value13 = 190u;
    word0 = 42u;
done5:;
    value9 = word0;
    word0 = frame;
    if (!entity) {
        value16 = 48u;
        word1 = canvas;
        goto done7;
    }
    value5 = frame + 120u;
    value6 = entities::entityview{entity}.flash();
    composeflash(value5, value6);
    value11 = U32(load<U8>(frame, 120));
    value10 = U32(load<U8>(frame, 121));
    value16 = U32(load<U8>(frame, 122));
    value17 = U32(load<U8>(frame, 123));
    composeflash(value5, value6);
    value7 = U32(load<U8>(frame, 120));
    value8 = U32(load<U8>(frame, 121));
    value18 = U32(load<U8>(frame, 122));
    value12 = U32(load<U8>(frame, 123));
    composeflash(value5, value6);
    value5 = entities::entityview{entity}.handle();
    value43 = (U64(((value5 & 32767u) ^ (value5 >> 15)))) * 3432918353ull;
    value43 = (value43 >> (32ull & 63)) ^ value43;
    value44 = (value43 & 127ull) * 72340172838076673ull;
    value6 = U32(value43) >> 7;
    value23 = 1.0f - (F32((F64(value17) / 255.0)));
    value24 = (value23 * 0.1882352977991104f) + (F32((F64(value16) / 255.0)));
    value25 = (value23 * (F32((F64(value19) / 255.0)))) + (F32((F64(value10) / 255.0)));
    value26 = (value23 * (F32((F64(value20) / 255.0)))) + (F32((F64(value11) / 255.0)));
    value23 = 1.0f - (F32((F64(value12) / 255.0)));
    value27 = (value23 * (F32((F64(value15) / 255.0)))) + (F32((F64(value18) / 255.0)));
    value28 = (value23 * (F32((F64(value22) / 255.0)))) + (F32((F64(value8) / 255.0)));
    value30 = (value23 * (F32((F64(value21) / 255.0)))) + (F32((F64(value7) / 255.0)));
    value23 = 1.0f - (F32((F64(U32(load<U8>(frame, 123))) / 255.0)));
    value31 = (value23 * (F32((F64(value9) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 122))) / 255.0)));
    value29 = (value23 * (F32((F64(value13) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 121))) / 255.0)));
    value33 = (value23 * (F32((F64(value14) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 120))) / 255.0)));
    value9 = entities::entityview{entity}.registry();
    value14 = load<U32>(value9, 432);
    value13 = load<U32>(value9, 440);
    value34 = load<F32>(body, 40);
    value15 = load<U32>(value9, 428);
    value9 = 0u;
repeat9:;
    value6 = value6 & value13;
    value43 = (load<U64>((value15 + value6), 0u)) ^ value44;
    value43 = ((value43 ^ 18446744073709551615ull) & (value43 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value43)) {
        do {
            value11 = value14 + ((((U32(U64(__builtin_ctzg(value43, 64))) >> 3) + value6) & value13) << 3);
            if (load<U32>(value11, 0) == value5) goto done10;
            value43 = (value43 - 1ull) & value43;
            wide1 = value43;
        } while (wide1 != 0ull);
    }
    value9 = value9 + 8u;
    value6 = value9 + value6;
    goto repeat9;
done10:;
    word1 = load<U32>(value11, 4);
    value5 = U32(load<U8>(word1, 12));
    value37 = expmone((value39 * -0.021400496636323946));
    value23 = value31 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done13;
    }
    word1 = 0u;
done13:;
    value9 = word1;
    value23 = value29 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done15;
    }
    word1 = 0u;
done15:;
    value13 = word1;
    value23 = value33 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done17;
    }
    word1 = 0u;
done17:;
    value14 = word1;
    value23 = value27 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done19;
    }
    word1 = 0u;
done19:;
    value15 = word1;
    value23 = value28 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done21;
    }
    word1 = 0u;
done21:;
    value22 = word1;
    value38 = -value37;
    value5 = value5 & 1u;
    value23 = value30 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done23;
    }
    word1 = 0u;
done23:;
    value21 = word1;
    value6 = U32(value37 > 0.0);
    value38 = __builtin_wasm_min_f64(value38, 1.0);
    value40 = value5 ? 1.0 : 0.0;
    value37 = F64(value34);
    value23 = value24 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done25;
    }
    word1 = 0u;
done25:;
    value16 = word1;
    value38 = value6 ? 0.0 : value38;
    value41 = value40 - value37;
    value23 = value25 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done27;
    }
    word1 = 0u;
done27:;
    value19 = word1;
    value41 = value41 * value38;
    value5 = U32(value38 > 0.0);
    value23 = value26 * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done29;
    }
    word1 = 0u;
done29:;
    value20 = word1;
    value38 = value41 + value37;
    if (!value5) goto done31;
    if (value37 != value38) goto done31;
    value38 = nextfloat(value37, value40);
done31:;
    store<F32>(body, 40, F32(value38));
    word1 = load<U32>(frame, 116);
done7:;
    value6 = word1;
    store<U64>(word0, 80, load<U64>(word1, 16));
    store<U64>(frame, 72, load<U64>(value6, 8));
    store<U64>(frame, 64, load<U64>(value6, 0));
    store<U8>(value6, 48, 1u);
    value23 = load<F32>(value6, 16);
    value24 = value23 * 0.0f;
    value25 = load<F32>(value6, 0);
    value26 = load<F32>(value6, 8);
    value27 = value26 * 0.0f;
    store<F32>(value6, 0, (value24 + ((value25 * 0.5f) + value27)));
    real1 = value24;
    value24 = value25 * 0.0f;
    store<F32>(value6, 8, (real1 + (value24 + (value26 * 0.5f))));
    store<F32>(value6, 16, (value23 + (value24 + value27)));
    value23 = load<F32>(value6, 20);
    value24 = value23 * 0.0f;
    value25 = load<F32>(value6, 4);
    value26 = load<F32>(value6, 12);
    value27 = value26 * 0.0f;
    store<F32>(value6, 4, (value24 + ((value25 * 0.5f) + value27)));
    real1 = value24;
    value24 = value25 * 0.0f;
    store<F32>(value6, 12, (real1 + (value24 + (value26 * 0.5f))));
    store<F32>(value6, 20, (value23 + (value24 + value27)));
    value5 = load<U32>(frame, 116);
    if (load<U32>(value5, 52) != 1u) {
        store<U32>(value5, 52, 1u);
        setlinecap(load<U32>(value5, 228), 1u);
    }
    if (U32(load<U8>(value5, 56)) != 1u) {
        store<U8>(value5, 56, 1u);
        setlinejoin(load<U32>(value5, 228), 1u);
    }
    store<U32>(value5, 60, 1088421888u);
    setlinewidth(load<U32>(value5, 228), 7.0f);
    store<U8>(frame, 22, 51u);
    store<U8>(frame, 58, 51u);
    store<U16>(frame, 56, 13107u);
    store<U16>(frame, 20, 13107u);
    setstrokecolor(value5, (frame + 20u));
    if (!U32(U32(elapsed > 0.0f) ? entity : 0u)) {
        value37 = load<F64>(body, 16);
        goto done34;
    }
    entity = entities::entityview{entity}.pose();
    if (!entities::poseview{entity}.ready()) {
        mathusers452(entity);
    }
    value37 = entities::poseview{entity}.worldy();
    value38 = entities::poseview{entity}.worldx();
    if (load<U8>(body, 32)) {
        value40 = F64(load<F32>(body, 24)) - value38;
        decimal0 = value40 * value40;
        value40 = F64(load<F32>(body, 28)) - value37;
        value41 = (__builtin_sqrt((decimal0 + (value40 * value40)))) / value39;
        value40 = F64(load<F32>(body, 36));
        value39 = expmone((value39 * -0.030649537425959442));
        minimum = __builtin_wasm_min_f64((-value39), 1.0);
        value42 = U32(value39 > 0.0) ? 0.0 : minimum;
        value39 = ((value41 - value40) * value42) + value40;
        if (!U32(value42 > 0.0)) goto done39;
        if (value39 != value40) goto done39;
        value39 = nextfloat(value40, value41);
    done39:;
        store<F32>(body, 28, F32(value37));
        store<F32>(body, 24, F32(value38));
        value23 = F32(value39);
        store<F32>(body, 36, value23);
        goto done37;
    }
    store<U8>(body, 32, 1u);
    store<F32>(body, 28, F32(value37));
    store<F32>(body, 24, F32(value38));
    value23 = load<F32>(body, 36);
done37:;
    value37 = load<F64>(body, 16) + (F64(((value23 * 4.0f) * elapsed)));
    store<F64>(body, 16, value37);
done34:;
    value34 = F32((value37 * 0.015));
    value11 = 4294967295u;
repeat40:;
    value37 = F64(S32(value11)) * 1.5707963267948966;
    value17 = 0u;
repeat41:;
    value39 = F64(S32(value17));
    value38 = (value39 / 3.0) + -0.5;
    value39 = (F64((F32((((F64((cosinef((value34 + (F32(((value39 * 1.5707963267948966) + value37)))))))) * -0.5) + 0.5))))) + -0.5;
    elapsed = F32((((value38 + value38) * 0.7) + ((F64((F32((value39 + value39))))) * 0.2)));
    elapsed = U32(value11 == 4294967295u) ? (F32((-3.141592653589793 - F64(elapsed)))) : elapsed;
    value23 = sinef(elapsed);
    value33 = cosinef(elapsed);
    entity = load<U32>(frame, 116);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value18 = load<U32>(entity, 228);
    entity = clientstate::commandcapacity::get();
    word0 = entity;
    value7 = clientstate::commandbytes::get();
    value10 = value7 + 1u;
    if (word0 >= value10) {
        entity = clientstate::commanddata::get();
        goto done43;
    }
    entity = entity ? (entity << 1) : 64u;
    do {
        value5 = entity;
        entity = value5 << 1;
    } while (value5 < value10);
    value8 = clientstate::commanddata::get();
    entity = allocblock(value5);
    copydest = copymemory(entity, value8, value7);
    freeblock(value8);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value5);
done43:;
    store<U8>((entity + value7), 0u, 14u);
    clientstate::commandbytes::set(value10);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    entity = clientstate::commandcapacity::get();
    word0 = entity;
    value7 = value7 + 5u;
    if (word0 >= value7) {
        entity = clientstate::commanddata::get();
        goto done47;
    }
    entity = entity ? (entity << 1) : 64u;
    do {
        value5 = entity;
        entity = value5 << 1;
    } while (value5 < value7);
    value8 = clientstate::commanddata::get();
    entity = allocblock(value5);
    copydest2 = copymemory(entity, value8, value10);
    freeblock(value8);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value5);
done47:;
    value24 = value23 * 37.0f;
    store<U32>((entity + value10), 0u, value18);
    clientstate::commandbytes::set(value7);
    entity = load<U32>(frame, 116);
    if (!load<U8>(entity, 48)) goto done50;
    store<U8>(entity, 48, 0u);
    if (load<U8>(entity, 144)) {
        value25 = load<F32>(entity, 12);
        value26 = load<F32>(entity, 120);
        elapsed = load<F32>(entity, 112);
        value27 = load<F32>(entity, 0);
        value28 = load<F32>(entity, 4);
        value30 = load<F32>(entity, 8);
        value23 = load<F32>(entity, 104);
        value32 = load<F32>(entity, 124);
        value31 = load<F32>(entity, 108);
        value35 = load<F32>(entity, 16);
        value29 = load<F32>(entity, 116);
        value36 = load<F32>(entity, 20);
        store<F32>(frame, 140, (value32 + ((value31 * value35) + (value29 * value36))));
        store<F32>(frame, 136, (value26 + ((value23 * value35) + (elapsed * value36))));
        value32 = value32 * 0.0f;
        store<F32>(frame, 132, (value32 + ((value31 * value30) + (value29 * value25))));
        value26 = value26 * 0.0f;
        store<F32>(frame, 128, (value26 + ((value23 * value30) + (elapsed * value25))));
        store<F32>(frame, 124, (value32 + ((value31 * value27) + (value29 * value28))));
        store<F32>(frame, 120, (value26 + ((value23 * value27) + (elapsed * value28))));
        goto done51;
    }
    store<U64>(frame, 136, load<U64>(entity, 16));
    store<U64>(frame, 128, load<U64>(entity, 8));
    store<U64>(frame, 120, load<U64>(entity, 0));
done51:;
    if (!(comparebytes((entity + 24u), (frame + 120u), 24u))) goto done50;
    store<U64>(entity, 24, load<U64>(frame, 120));
    store<U64>(entity, 40, load<U64>(frame, 136));
    store<U64>(entity, 32, load<U64>(frame, 128));
    word0 = load<U32>(entity, 228);
    real1 = load<F32>(frame, 120);
    real2 = load<F32>(frame, 124);
    real3 = load<F32>(frame, 128);
    real4 = load<F32>(frame, 132);
    real5 = load<F32>(frame, 136);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 140));
done50:;
    value25 = value33 * 37.0f;
    movepath(load<U32>(entity, 228), 0.0f, 0.0f);
    value39 = F64(value24) * 0.8;
    if (!load<U8>(entity, 48)) goto done53;
    store<U8>(entity, 48, 0u);
    if (load<U8>(entity, 144)) {
        value26 = load<F32>(entity, 12);
        value27 = load<F32>(entity, 120);
        elapsed = load<F32>(entity, 112);
        value28 = load<F32>(entity, 0);
        value30 = load<F32>(entity, 4);
        value31 = load<F32>(entity, 8);
        value23 = load<F32>(entity, 104);
        value32 = load<F32>(entity, 124);
        value29 = load<F32>(entity, 108);
        value35 = load<F32>(entity, 16);
        value33 = load<F32>(entity, 116);
        value36 = load<F32>(entity, 20);
        store<F32>(frame, 140, (value32 + ((value29 * value35) + (value33 * value36))));
        store<F32>(frame, 136, (value27 + ((value23 * value35) + (elapsed * value36))));
        value32 = value32 * 0.0f;
        store<F32>(frame, 132, (value32 + ((value29 * value31) + (value33 * value26))));
        value27 = value27 * 0.0f;
        store<F32>(frame, 128, (value27 + ((value23 * value31) + (elapsed * value26))));
        store<F32>(frame, 124, (value32 + ((value29 * value28) + (value33 * value30))));
        store<F32>(frame, 120, (value27 + ((value23 * value28) + (elapsed * value30))));
        goto done54;
    }
    store<U64>(frame, 136, load<U64>(entity, 16));
    store<U64>(frame, 128, load<U64>(entity, 8));
    store<U64>(frame, 120, load<U64>(entity, 0));
done54:;
    if (!(comparebytes((entity + 24u), (frame + 120u), 24u))) goto done53;
    store<U64>(entity, 24, load<U64>(frame, 120));
    store<U64>(entity, 40, load<U64>(frame, 136));
    store<U64>(entity, 32, load<U64>(frame, 128));
    word0 = load<U32>(entity, 228);
    real1 = load<F32>(frame, 120);
    real2 = load<F32>(frame, 124);
    real3 = load<F32>(frame, 128);
    real4 = load<F32>(frame, 132);
    real5 = load<F32>(frame, 136);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 140));
done53:;
    quadraticpath(load<U32>(entity, 228), F32(value39), (value25 * 0.5f), value24, value25);
    if (!load<U8>(entity, 48)) goto done56;
    store<U8>(entity, 48, 0u);
    if (load<U8>(entity, 144)) {
        value24 = load<F32>(entity, 12);
        value25 = load<F32>(entity, 120);
        elapsed = load<F32>(entity, 112);
        value26 = load<F32>(entity, 0);
        value27 = load<F32>(entity, 4);
        value28 = load<F32>(entity, 8);
        value23 = load<F32>(entity, 104);
        value29 = load<F32>(entity, 124);
        value30 = load<F32>(entity, 108);
        value33 = load<F32>(entity, 16);
        value31 = load<F32>(entity, 116);
        value32 = load<F32>(entity, 20);
        store<F32>(frame, 140, (value29 + ((value30 * value33) + (value31 * value32))));
        store<F32>(frame, 136, (value25 + ((value23 * value33) + (elapsed * value32))));
        value29 = value29 * 0.0f;
        store<F32>(frame, 132, (value29 + ((value30 * value28) + (value31 * value24))));
        value25 = value25 * 0.0f;
        store<F32>(frame, 128, (value25 + ((value23 * value28) + (elapsed * value24))));
        store<F32>(frame, 124, (value29 + ((value30 * value26) + (value31 * value27))));
        store<F32>(frame, 120, (value25 + ((value23 * value26) + (elapsed * value27))));
        goto done57;
    }
    store<U64>(frame, 136, load<U64>(entity, 16));
    store<U64>(frame, 128, load<U64>(entity, 8));
    store<U64>(frame, 120, load<U64>(entity, 0));
done57:;
    if (!(comparebytes((entity + 24u), (frame + 120u), 24u))) goto done56;
    store<U64>(entity, 24, load<U64>(frame, 120));
    store<U64>(entity, 40, load<U64>(frame, 136));
    store<U64>(entity, 32, load<U64>(frame, 128));
    word0 = load<U32>(entity, 228);
    real1 = load<F32>(frame, 120);
    real2 = load<F32>(frame, 124);
    real3 = load<F32>(frame, 128);
    real4 = load<F32>(frame, 132);
    real5 = load<F32>(frame, 136);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 140));
done56:;
    value18 = load<U32>(entity, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    entity = clientstate::commandcapacity::get();
    word0 = entity;
    value7 = clientstate::commandbytes::get();
    value10 = value7 + 1u;
    if (word0 >= value10) {
        entity = clientstate::commanddata::get();
        goto done60;
    }
    entity = entity ? (entity << 1) : 64u;
    do {
        value5 = entity;
        entity = value5 << 1;
    } while (value5 < value10);
    value8 = clientstate::commanddata::get();
    entity = allocblock(value5);
    copydest3 = copymemory(entity, value8, value7);
    freeblock(value8);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value5);
done60:;
    store<U8>((entity + value7), 0u, 9u);
    clientstate::commandbytes::set(value10);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    entity = clientstate::commandcapacity::get();
    word0 = entity;
    value7 = value7 + 5u;
    if (word0 >= value7) {
        entity = clientstate::commanddata::get();
        goto done64;
    }
    entity = entity ? (entity << 1) : 64u;
    do {
        value5 = entity;
        entity = value5 << 1;
    } while (value5 < value7);
    value8 = clientstate::commanddata::get();
    entity = allocblock(value5);
    copydest4 = copymemory(entity, value8, value10);
    freeblock(value8);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(value5);
done64:;
    store<U32>((entity + value10), 0u, value18);
    clientstate::commandbytes::set(value7);
    ++value17;
    word0 = value17;
    if (word0 != 4u) goto repeat41;
    entity = U32(S32(value11) < 0);
    value11 = value11 + 2u;
    if (entity) goto repeat40;
    store<U64>(value6, 0, load<U64>(frame, 64));
    store<U64>(value6, 16, load<U64>(frame, 80));
    store<U64>(value6, 8, load<U64>(frame, 72));
    store<U8>(value6, 48, 1u);
    entity = load<U32>(frame, 116);
    store<U8>(entity, 48, 1u);
    value24 = load<F32>(entity, 16);
    value26 = value24 * 0.0f;
    elapsed = load<F32>(entity, 0);
    value23 = load<F32>(entity, 8);
    store<F32>(entity, 0, (value26 + (elapsed + (value23 * 0.0f))));
    store<F32>(entity, 16, (value24 + ((elapsed * -123.0f) + (value23 * -125.0510025024414f))));
    value27 = load<F32>(entity, 20);
    value28 = value27 * 0.0f;
    value24 = load<F32>(entity, 4);
    value25 = load<F32>(entity, 12);
    store<F32>(entity, 12, (value28 + ((value24 * 0.0f) + value25)));
    store<F32>(entity, 8, (value26 + (value23 + (elapsed * 0.0f))));
    store<F32>(entity, 20, (value27 + ((value24 * -123.0f) + (value25 * -125.0510025024414f))));
    store<F32>(entity, 4, (value28 + (value24 + (value25 * 0.0f))));
    if (!(U32(load<U8>(6333752u, 0)) & 1u)) {
        indirect410(6333324u, 357300u);
        store<U8>(6333752u, 0, 1u);
    }
    if (!(U32(load<U8>(6334184u, 0)) & 1u)) {
        indirect410(6333756u, 359201u);
        store<U8>(6334184u, 0, 1u);
    }
    store<U8>(frame, 18, value16);
    store<U8>(frame, 49, value19);
    store<U8>(frame, 48, value20);
    store<U8>(frame, 50, value16);
    store<U16>(frame, 16, U32(load<U16>(frame, 48)));
    setfillcolor(load<U32>(frame, 116), (frame + 16u));
    store<U32>(frame, 124, body);
    store<U32>(frame, 120, (frame + 116u));
    store<U64>(frame, 64, 4821820601634223817ull);
    body = frame + 120u;
    entity = frame + 64u;
    mathusers2530(body, 6333324u, entity, 1u);
    store<U64>(frame, 64, 4829217763678582473ull);
    mathusers2530(body, 6333756u, entity, 4294967295u);
    if (!(U32(load<U8>(6334616u, 0)) & 1u)) {
        indirect410(6334188u, 303723u);
        store<U8>(6334616u, 0, 1u);
    }
    if (!(U32(load<U8>(6335048u, 0)) & 1u)) {
        browserhooks403(6334620u, 6334188u, 6.370999813079834f, 1u, 1u, 1.0f);
        store<U8>(6335048u, 0, 1u);
    }
    store<U8>(frame, 14, value9);
    store<U8>(frame, 41, value13);
    store<U8>(frame, 40, value14);
    store<U8>(frame, 42, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 40)));
    setfillcolor(load<U32>(frame, 116), (frame + 12u));
    body = load<U32>(frame, 116);
    entity = owners382(6334620u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6335008u, 0)));
    }
    store<U8>(frame, 10, value15);
    store<U8>(frame, 33, value22);
    store<U8>(frame, 32, value21);
    store<U8>(frame, 34, value15);
    store<U16>(frame, 8, U32(load<U16>(frame, 32)));
    setfillcolor(load<U32>(frame, 116), (frame + 8u));
    body = load<U32>(frame, 116);
    entity = owners382(6334188u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6334576u, 0)));
    }
    store<U8>(frame, 6, value9);
    store<U8>(frame, 25, value13);
    store<U8>(frame, 24, value14);
    store<U8>(frame, 26, value9);
    store<U16>(frame, 4, U32(load<U16>(frame, 24)));
    setfillcolor(load<U32>(frame, 116), (frame + 4u));
    if (!(U32(load<U8>(6335480u, 0)) & 1u)) {
        indirect410(6335052u, 326286u);
        store<U8>(6335480u, 0, 1u);
    }
    body = load<U32>(frame, 116);
    entity = owners382(6335052u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6335440u, 0)));
    }
    if (!(U32(load<U8>(6335912u, 0)) & 1u)) {
        indirect410(6335484u, 327483u);
        store<U8>(6335912u, 0, 1u);
    }
    body = load<U32>(frame, 116);
    entity = owners382(6335484u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6335872u, 0)));
    }
    if (!(U32(load<U8>(6336344u, 0)) & 1u)) {
        indirect410(6335916u, 327613u);
        store<U8>(6336344u, 0, 1u);
    }
    body = load<U32>(frame, 116);
    entity = owners382(6335916u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6336304u, 0)));
    }
    if (!(U32(load<U8>(6336776u, 0)) & 1u)) {
        indirect410(6336348u, 310355u);
        store<U8>(6336776u, 0, 1u);
    }
    body = load<U32>(frame, 116);
    entity = owners382(6336348u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6336736u, 0)));
    }
    if (!(U32(load<U8>(6337208u, 0)) & 1u)) {
        indirect410(6336780u, 310484u);
        store<U8>(6337208u, 0, 1u);
    }
    body = load<U32>(frame, 116);
    entity = owners382(6336780u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(body);
        word0 = load<U32>(body, 228);
        word1 = load<U32>(entity, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6337168u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 88));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 104));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 96));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 144);
}

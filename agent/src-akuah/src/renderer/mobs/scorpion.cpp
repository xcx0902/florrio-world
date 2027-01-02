#include "functions.hpp"

// 世界繪製共用類型：scorpion

// 原函式 7392
void artscorpion(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, scratch5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 framebase;
    U32 framebase2;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value16 = 0, word0, word1, word2;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 canvasid6;
    U32 canvasid7;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatex2;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvasa3;
    F32 canvasb3;
    F32 canvasc3;
    F32 canvasd3;
    F32 canvasparentc;
    F32 canvasa4;
    F32 canvasb4;
    F32 canvasc4;
    F32 canvasparentc2;
    F32 canvasa5;
    F32 canvasb5;
    F32 canvasc5;
    F32 canvasd5;
    F32 canvasparenttranslatex3;
    F32 canvasparentc3;
    F32 canvastranslatex6;
    F32 canvasc6;
    F32 canvastranslatey6;
    F32 canvasd6;
    F32 canvastranslatey7;
    F32 canvasd7;
    F32 canvastranslatex7;
    F32 canvasa6;
    F32 canvasc7;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 canvasd2;
    F32 canvasparenttranslatex;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvastranslatex3;
    F32 canvasparentd;
    F32 canvasd4;
    F32 canvasparenttranslatex2;
    F32 canvasparenttranslatey2;
    F32 canvasparentb2;
    F32 canvastranslatex4;
    F32 canvasparentd2;
    F32 canvasparenttranslatey3;
    F32 canvasparentb3;
    F32 canvastranslatex5;
    F32 canvasparentd3;
    F32 canvastranslatey5;
    F32 value29 = 0, real0, real1, real2, real3;
    F32 canvastranslatey3;
    F32 canvastranslatey4;
    F32 real4, real5;
    F64 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F64 time_ms;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    F64 minimum2;
    U64 value37 = 0, value38 = 0, wide0;
    frame = clientmem::pushframe(640);
    canvasview{canvas}.savetransform(frame, 616);
    if (entity) {
        scratch5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{scratch5}.interpolating()) {
            real0 = entities::radiusview{scratch5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{scratch5}.target();
        value17 = entities::radiusview{scratch5}.start();
        decimal1 = (time_ms - entities::radiusview{scratch5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value17))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value17)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value17 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value20 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value22 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value20 + value22)));
    value19 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value19 + (value20 + (value17 * canvasc))));
    canvasview{canvas}.seta((value19 + ((canvasa * value17) + value22)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value20 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value22 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value20 + value22)));
    value19 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value19 + (value20 + (value17 * canvasd))));
    canvasview{canvas}.setb((value19 + ((canvasb * value17) + value22)));
    value34 = F64(elapsed);
    store<F64>(body, 8, (load<F64>(body, 8) + value34));
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (!entity) {
        value11 = 50u;
        value12 = 171u;
        value14 = 219u;
        value9 = 51u;
        value7 = 51u;
        value6 = 51u;
        goto done7;
    }
    word0 = load<U32>(entity, 100);
    value7 = U32(load<U8>(word0, 14));
    scratch5 = frame + 88u;
    value6 = entities::entityview{entity}.flash();
    composeflash(scratch5, value6);
    value9 = U32(load<U8>(frame, 88));
    value11 = U32(load<U8>(frame, 89));
    value8 = U32(load<U8>(frame, 90));
    value12 = U32(load<U8>(frame, 91));
    composeflash(scratch5, value6);
    value6 = entities::entityview{entity}.handle();
    value37 = (U64(((value6 & 32767u) ^ (value6 >> 15)))) * 3432918353ull;
    value37 = (value37 >> (32ull & 63)) ^ value37;
    value38 = (value37 & 127ull) * 72340172838076673ull;
    scratch5 = U32(value37) >> 7;
    value17 = 1.0f - (F32((F64(value12) / 255.0)));
    value7 = value7 & 1u;
    value19 = (value17 * (F32(((F64((value7 ? 99u : 50u))) / 255.0)))) + (F32((F64(value8) / 255.0)));
    value18 = (value17 * (F32(((F64((value7 ? 231u : 171u))) / 255.0)))) + (F32((F64(value11) / 255.0)));
    value20 = (value17 * (F32(((F64((value7 ? 255u : 219u))) / 255.0)))) + (F32((F64(value9) / 255.0)));
    value17 = (1.0f - (F32((F64(U32(load<U8>(frame, 91))) / 255.0)))) * 0.20000000298023224f;
    value21 = value17 + (F32((F64(U32(load<U8>(frame, 90))) / 255.0)));
    value22 = value17 + (F32((F64(U32(load<U8>(frame, 89))) / 255.0)));
    value23 = value17 + (F32((F64(U32(load<U8>(frame, 88))) / 255.0)));
    value7 = entities::entityview{entity}.registry();
    value11 = load<U32>(value7, 432);
    value9 = load<U32>(value7, 440);
    value24 = load<F32>(body, 40);
    value8 = load<U32>(value7, 428);
    value7 = 0u;
repeat9:;
    scratch5 = scratch5 & value9;
    value37 = (load<U64>((value8 + scratch5), 0u)) ^ value38;
    value37 = ((value37 ^ 18446744073709551615ull) & (value37 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value37)) {
        do {
            value12 = value11 + ((((U32(U64(__builtin_ctzg(value37, 64))) >> 3) + scratch5) & value9) << 3);
            if (load<U32>(value12, 0) == value6) goto done10;
            value37 = (value37 - 1ull) & value37;
            wide0 = value37;
        } while (wide0 != 0ull);
    }
    value7 = value7 + 8u;
    scratch5 = value7 + scratch5;
    goto repeat9;
done10:;
    word0 = load<U32>(value12, 4);
    scratch5 = U32(load<U8>(word0, 12));
    value31 = expmone((value34 * -0.021400496636323946));
    value17 = value21 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done13;
    }
    word0 = 0u;
done13:;
    value6 = word0;
    value17 = value22 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done15;
    }
    word0 = 0u;
done15:;
    value7 = word0;
    value33 = -value31;
    scratch5 = scratch5 & 1u;
    value17 = value23 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done17;
    }
    word0 = 0u;
done17:;
    value9 = word0;
    value8 = U32(value31 > 0.0);
    value33 = __builtin_wasm_min_f64(value33, 1.0);
    value32 = scratch5 ? 1.0 : 0.0;
    value31 = F64(value24);
    value17 = value19 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done19;
    }
    word0 = 0u;
done19:;
    value11 = word0;
    value33 = value8 ? 0.0 : value33;
    value35 = value32 - value31;
    value17 = value18 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done21;
    }
    word0 = 0u;
done21:;
    value12 = word0;
    value35 = value35 * value33;
    scratch5 = U32(value33 > 0.0);
    value17 = value20 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done23;
    }
    word0 = 0u;
done23:;
    value14 = word0;
    value33 = value35 + value31;
    if (!scratch5) goto done25;
    if (value31 != value33) goto done25;
    value33 = nextfloat(value31, value32);
done25:;
    store<F32>(body, 40, F32(value33));
done7:;
    scratch5 = 4294967295u;
    do {
        canvasview{canvas}.savetransform(frame, 88);
        canvastranslatex2 = canvasview{canvas}.translatex();
        value19 = canvastranslatex2 * 0.0f;
        canvasa2 = canvasview{canvas}.a();
        canvasc2 = canvasview{canvas}.c();
        value22 = canvasc2 * 0.0f;
        value17 = value19 + (canvasa2 + value22);
        canvasview{canvas}.seta(value17);
        value19 = value19 + (canvasc2 + (canvasa2 * 0.0f));
        canvasview{canvas}.setc(value19);
        value23 = canvastranslatex2 + ((canvasa2 * 15.0f) + value22);
        canvasview{canvas}.settranslatex(value23);
        canvastranslatey2 = canvasview{canvas}.translatey();
        value20 = canvastranslatey2 * 0.0f;
        canvasb2 = canvasview{canvas}.b();
        canvasd2 = canvasview{canvas}.d();
        value25 = canvasd2 * 0.0f;
        value18 = value20 + (canvasb2 + value25);
        canvasview{canvas}.setb(value18);
        value20 = value20 + (canvasd2 + (canvasb2 * 0.0f));
        canvasview{canvas}.setd(value20);
        value21 = canvastranslatey2 + ((canvasb2 * 15.0f) + value25);
        canvasview{canvas}.settranslatey(value21);
        value31 = load<F64>(body, 8);
        value22 = load<F32>(body, 40);
        canvasview{canvas}.setdirty(1u);
        value33 = trigcosine((value31 * 0.03));
        decimal1 = F64((F32((((trigcosine((value31 * 0.01))) * -0.5) + 0.5))));
        minimum = __builtin_wasm_min_f64(F64(value22), 1.0);
        value31 = U32(value22 < 0.0f) ? 0.0 : minimum;
        value31 = (F64(S32(scratch5)) * 0.2) * (F64((F32(((decimal1 * (1.0 - value31)) + (value31 * (F64((F32(((value33 * -0.5) + 0.5)))))))))));
        value33 = trigsine(value31);
        value24 = value21 + ((value18 * 0.0f) + (value20 * 0.0f));
        value25 = value21 * 0.0f;
        value21 = F32(trigcosine(value31));
        value22 = F32(value33);
        value27 = value25 + ((value18 * value21) + (value20 * value22));
        value29 = value27 * 0.0f;
        value18 = value25 + ((value20 * value21) - (value18 * value22));
        value20 = value18 * 0.0f;
        canvasview{canvas}.settranslatey((value24 + (value29 + value20)));
        value25 = value23 + ((value17 * 0.0f) + (value19 * 0.0f));
        value23 = value23 * 0.0f;
        value26 = value23 + ((value17 * value21) + (value19 * value22));
        value28 = value26 * 0.0f;
        value17 = value23 + ((value19 * value21) - (value17 * value22));
        value19 = value17 * 0.0f;
        canvasview{canvas}.settranslatex((value25 + (value28 + value19)));
        value21 = value24 * 0.0f;
        canvasview{canvas}.setd((value21 + (value29 + (value18 * 0.699999988079071f))));
        value18 = value25 * 0.0f;
        canvasview{canvas}.setc((value18 + (value28 + (value17 * 0.699999988079071f))));
        canvasview{canvas}.setb((value21 + (value27 + value20)));
        canvasview{canvas}.seta((value18 + (value26 + value19)));
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        value17 = F32(S32((scratch5 * 4294967281u)));
        movepath(canvasview{canvas}.id(), -10.0f, value17);
        applytransform(canvas);
        quadraticpath(canvasview{canvas}.id(), 15.0f, (F32(S32((scratch5 * 4294967266u)))), 35.0f, value17);
        applytransform(canvas);
        quadraticpath(canvasview{canvas}.id(), 15.0f, (F32(S32((scratch5 * 4294967276u)))), -10.0f, (F32(S32((scratch5 * 4294967291u)))));
        closepath(canvasview{canvas}.id());
        store<U8>(frame, 62, value6);
        store<U8>(frame, 609, value7);
        store<U8>(frame, 608, value9);
        store<U8>(frame, 610, value6);
        store<U16>(frame, 60, U32(load<U16>(frame, 608)));
        setfillcolor(canvas, (frame + 60u));
        store<U8>(frame, 58, value6);
        store<U8>(frame, 601, value7);
        store<U8>(frame, 600, value9);
        store<U8>(frame, 602, value6);
        store<U16>(frame, 56, U32(load<U16>(frame, 600)));
        setstrokecolor(canvas, (frame + 56u));
        canvasview{canvas}.setlinewidthbits(1088421888u);
        setlinewidth(canvasview{canvas}.id(), 7.0f);
        fillpath(canvasview{canvas}.id());
        applytransform(canvas);
        strokepath(canvasview{canvas}.id());
        canvasview{canvas}.restoretransform(frame, 88);
        canvasview{canvas}.setdirty(1u);
        value8 = U32(S32(scratch5) < 0);
        scratch5 = scratch5 + 2u;
    } while (value8);
    if (!U32(U32(elapsed > 0.0f) ? entity : 0u)) {
        value31 = load<F64>(body, 16);
        goto done27;
    }
    scratch5 = entities::entityview{entity}.pose();
    if (!entities::poseview{scratch5}.ready()) {
        mathusers452(scratch5);
    }
    value31 = entities::poseview{scratch5}.worldy();
    value33 = entities::poseview{scratch5}.worldx();
    if (load<U8>(body, 32)) {
        value32 = F64(load<F32>(body, 24)) - value33;
        decimal0 = value32 * value32;
        value32 = F64(load<F32>(body, 28)) - value31;
        value35 = (__builtin_sqrt((decimal0 + (value32 * value32)))) / value34;
        value32 = F64(load<F32>(body, 36));
        value34 = expmone((value34 * -0.030649537425959442));
        minimum2 = __builtin_wasm_min_f64((-value34), 1.0);
        value36 = U32(value34 > 0.0) ? 0.0 : minimum2;
        value34 = ((value35 - value32) * value36) + value32;
        if (!U32(value36 > 0.0)) goto done32;
        if (value32 != value34) goto done32;
        value34 = nextfloat(value32, value35);
    done32:;
        store<F32>(body, 28, F32(value31));
        store<F32>(body, 24, F32(value33));
        value17 = F32(value34);
        store<F32>(body, 36, value17);
        goto done30;
    }
    store<U8>(body, 32, 1u);
    store<F32>(body, 28, F32(value31));
    store<F32>(body, 24, F32(value33));
    value17 = load<F32>(body, 36);
done30:;
    value31 = load<F64>(body, 16) + (F64(((value17 * 4.0f) * elapsed)));
    store<F64>(body, 16, value31);
done27:;
    store<U8>(frame, 54, 51u);
    store<U8>(frame, 594, 51u);
    store<U16>(frame, 592, 13107u);
    store<U16>(frame, 52, 13107u);
    setstrokecolor(canvas, (frame + 52u));
    value7 = canvas + 24u;
    value29 = F32((value31 * 0.015));
    value6 = 4294967295u;
repeat33:;
    value31 = F64(S32(value6)) * 1.5707963267948966;
    value9 = 0u;
repeat34:;
    value34 = F64(S32(value9));
    value33 = (value34 / 3.0) + -0.5;
    value34 = (F64((F32((((F64((cosinef((value29 + (F32(((value34 * 1.5707963267948966) + value31)))))))) * -0.5) + 0.5))))) + -0.5;
    elapsed = F32((((value33 + value33) * 0.7) + ((F64((F32((value34 + value34))))) * 0.2)));
    elapsed = U32(value6 == 4294967295u) ? (F32((-3.141592653589793 - F64(elapsed)))) : elapsed;
    value17 = sinef(elapsed);
    value27 = cosinef(elapsed);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value16 = canvasview{canvas}.id();
    body = clientstate::commandcapacity::get();
    word0 = body;
    value10 = clientstate::commandbytes::get();
    value8 = value10 + 1u;
    if (word0 >= value8) {
        body = clientstate::commanddata::get();
        goto done36;
    }
    body = body ? (body << 1) : 64u;
    do {
        scratch5 = body;
        body = scratch5 << 1;
    } while (scratch5 < value8);
    value13 = clientstate::commanddata::get();
    body = allocblock(scratch5);
    copydest = copymemory(body, value13, value10);
    freeblock(value13);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(scratch5);
done36:;
    store<U8>((body + value10), 0u, 14u);
    clientstate::commandbytes::set(value8);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        body = clientstate::commanddata::get();
        goto done40;
    }
    body = body ? (body << 1) : 64u;
    do {
        scratch5 = body;
        body = scratch5 << 1;
    } while (scratch5 < value10);
    value13 = clientstate::commanddata::get();
    body = allocblock(scratch5);
    copydest2 = copymemory(body, value13, value8);
    freeblock(value13);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(scratch5);
done40:;
    value19 = value17 * 37.0f;
    store<U32>((body + value8), 0u, value16);
    clientstate::commandbytes::set(value10);
    if (!canvasview{canvas}.dirty()) goto done43;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa3 = canvasview{canvas}.a();
        canvasb3 = canvasview{canvas}.b();
        canvasc3 = canvasview{canvas}.c();
        canvasd3 = canvasview{canvas}.d();
        canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc = canvasview{canvas}.parentc();
        canvasparenttranslatey = canvasview{canvas}.parenttranslatey();
        canvasparentb = canvasview{canvas}.parentb();
        canvastranslatex3 = canvasview{canvas}.translatex();
        canvasparentd = canvasview{canvas}.parentd();
        canvastranslatey3 = canvasview{canvas}.translatey();
        store<F32>(frame, 108, (canvasparenttranslatey + ((canvasparentb * canvastranslatex3) + (canvasparentd * canvastranslatey3))));
        store<F32>(frame, 104, (canvasparenttranslatex + ((elapsed * canvastranslatex3) + (canvasparentc * canvastranslatey3))));
        value26 = canvasparenttranslatey * 0.0f;
        store<F32>(frame, 100, (value26 + ((canvasparentb * canvasc3) + (canvasparentd * canvasd3))));
        value23 = canvasparenttranslatex * 0.0f;
        store<F32>(frame, 96, (value23 + ((elapsed * canvasc3) + (canvasparentc * canvasd3))));
        store<F32>(frame, 92, (value26 + ((canvasparentb * canvasa3) + (canvasparentd * canvasb3))));
        store<F32>(frame, 88, (value23 + ((elapsed * canvasa3) + (canvasparentc * canvasb3))));
        goto done44;
    }
    canvasview{canvas}.savetransform(frame, 88);
done44:;
    if (!(comparebytes(value7, (frame + 88u), 24u))) goto done43;
    store<U64>(value7, 0, load<U64>(frame, 88));
    store<U64>(value7, 16, load<U64>(frame, 104));
    store<U64>(value7, 8, load<U64>(frame, 96));
    canvasid = canvasview{canvas}.id();
    real1 = load<F32>(frame, 88);
    real2 = load<F32>(frame, 92);
    real3 = load<F32>(frame, 96);
    real4 = load<F32>(frame, 100);
    real5 = load<F32>(frame, 104);
    settransform(canvasid, real1, real2, real3, real4, real5, load<F32>(frame, 108));
done43:;
    value18 = value27 * 37.0f;
    movepath(canvasview{canvas}.id(), 0.0f, 0.0f);
    value34 = F64(value19) * 0.8;
    if (!canvasview{canvas}.dirty()) goto done46;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa4 = canvasview{canvas}.a();
        canvasb4 = canvasview{canvas}.b();
        canvasc4 = canvasview{canvas}.c();
        canvasd4 = canvasview{canvas}.d();
        canvasparenttranslatex2 = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc2 = canvasview{canvas}.parentc();
        canvasparenttranslatey2 = canvasview{canvas}.parenttranslatey();
        canvasparentb2 = canvasview{canvas}.parentb();
        canvastranslatex4 = canvasview{canvas}.translatex();
        canvasparentd2 = canvasview{canvas}.parentd();
        canvastranslatey4 = canvasview{canvas}.translatey();
        store<F32>(frame, 108, (canvasparenttranslatey2 + ((canvasparentb2 * canvastranslatex4) + (canvasparentd2 * canvastranslatey4))));
        store<F32>(frame, 104, (canvasparenttranslatex2 + ((elapsed * canvastranslatex4) + (canvasparentc2 * canvastranslatey4))));
        value26 = canvasparenttranslatey2 * 0.0f;
        store<F32>(frame, 100, (value26 + ((canvasparentb2 * canvasc4) + (canvasparentd2 * canvasd4))));
        value24 = canvasparenttranslatex2 * 0.0f;
        store<F32>(frame, 96, (value24 + ((elapsed * canvasc4) + (canvasparentc2 * canvasd4))));
        store<F32>(frame, 92, (value26 + ((canvasparentb2 * canvasa4) + (canvasparentd2 * canvasb4))));
        store<F32>(frame, 88, (value24 + ((elapsed * canvasa4) + (canvasparentc2 * canvasb4))));
        goto done47;
    }
    canvasview{canvas}.savetransform(frame, 88);
done47:;
    if (!(comparebytes(value7, (frame + 88u), 24u))) goto done46;
    store<U64>(value7, 0, load<U64>(frame, 88));
    store<U64>(value7, 16, load<U64>(frame, 104));
    store<U64>(value7, 8, load<U64>(frame, 96));
    canvasid2 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 88);
    real2 = load<F32>(frame, 92);
    real3 = load<F32>(frame, 96);
    real4 = load<F32>(frame, 100);
    real5 = load<F32>(frame, 104);
    settransform(canvasid2, real1, real2, real3, real4, real5, load<F32>(frame, 108));
done46:;
    quadraticpath(canvasview{canvas}.id(), F32(value34), (value18 * 0.5f), value19, value18);
    if (!canvasview{canvas}.dirty()) goto done49;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa5 = canvasview{canvas}.a();
        canvasb5 = canvasview{canvas}.b();
        canvasc5 = canvasview{canvas}.c();
        canvasd5 = canvasview{canvas}.d();
        canvasparenttranslatex3 = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc3 = canvasview{canvas}.parentc();
        canvasparenttranslatey3 = canvasview{canvas}.parenttranslatey();
        canvasparentb3 = canvasview{canvas}.parentb();
        canvastranslatex5 = canvasview{canvas}.translatex();
        canvasparentd3 = canvasview{canvas}.parentd();
        canvastranslatey5 = canvasview{canvas}.translatey();
        store<F32>(frame, 108, (canvasparenttranslatey3 + ((canvasparentb3 * canvastranslatex5) + (canvasparentd3 * canvastranslatey5))));
        store<F32>(frame, 104, (canvasparenttranslatex3 + ((elapsed * canvastranslatex5) + (canvasparentc3 * canvastranslatey5))));
        value25 = canvasparenttranslatey3 * 0.0f;
        store<F32>(frame, 100, (value25 + ((canvasparentb3 * canvasc5) + (canvasparentd3 * canvasd5))));
        value22 = canvasparenttranslatex3 * 0.0f;
        store<F32>(frame, 96, (value22 + ((elapsed * canvasc5) + (canvasparentc3 * canvasd5))));
        store<F32>(frame, 92, (value25 + ((canvasparentb3 * canvasa5) + (canvasparentd3 * canvasb5))));
        store<F32>(frame, 88, (value22 + ((elapsed * canvasa5) + (canvasparentc3 * canvasb5))));
        goto done50;
    }
    canvasview{canvas}.savetransform(frame, 88);
done50:;
    if (!(comparebytes(value7, (frame + 88u), 24u))) goto done49;
    store<U64>(value7, 0, load<U64>(frame, 88));
    store<U64>(value7, 16, load<U64>(frame, 104));
    store<U64>(value7, 8, load<U64>(frame, 96));
    canvasid3 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 88);
    real2 = load<F32>(frame, 92);
    real3 = load<F32>(frame, 96);
    real4 = load<F32>(frame, 100);
    real5 = load<F32>(frame, 104);
    settransform(canvasid3, real1, real2, real3, real4, real5, load<F32>(frame, 108));
done49:;
    value16 = canvasview{canvas}.id();
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value10 = clientstate::commandbytes::get();
    value8 = value10 + 1u;
    if (word0 >= value8) {
        body = clientstate::commanddata::get();
        goto done53;
    }
    body = body ? (body << 1) : 64u;
    do {
        scratch5 = body;
        body = scratch5 << 1;
    } while (scratch5 < value8);
    value13 = clientstate::commanddata::get();
    body = allocblock(scratch5);
    copydest3 = copymemory(body, value13, value10);
    freeblock(value13);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(scratch5);
done53:;
    store<U8>((body + value10), 0u, 9u);
    clientstate::commandbytes::set(value8);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        body = clientstate::commanddata::get();
        goto done57;
    }
    body = body ? (body << 1) : 64u;
    do {
        scratch5 = body;
        body = scratch5 << 1;
    } while (scratch5 < value10);
    value13 = clientstate::commanddata::get();
    body = allocblock(scratch5);
    copydest4 = copymemory(body, value13, value8);
    freeblock(value13);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(scratch5);
done57:;
    store<U32>((body + value8), 0u, value16);
    clientstate::commandbytes::set(value10);
    ++value9;
    word0 = value9;
    if (word0 != 4u) goto repeat34;
    body = U32(S32(value6) < 0);
    value6 = value6 + 2u;
    if (body) goto repeat33;
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 0.0f, -30.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 40.0f, -20.0f, 40.0f, 0.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 40.0f, 20.0f, 0.0f, 30.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -40.0f, 35.0f, -40.0f, 0.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -40.0f, -35.0f, 0.0f, -30.0f);
    closepath(canvasview{canvas}.id());
    word0 = frame;
    value31 = __builtin_sqrt((F64(value11) / 255.0));
    value34 = value31 * 0.9499999992549419;
    value34 = values379(((value34 * value34) * 255.0));
    if (U32(value34 < 4294967296.0) & U32(value34 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value34);
        goto done60;
    }
    word1 = 0u;
done60:;
    body = word1;
    store<U8>(word0, 50, word1);
    word0 = frame;
    value34 = __builtin_sqrt((F64(value12) / 255.0));
    value33 = value34 * 0.9499999992549419;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done62;
    }
    word1 = 0u;
done62:;
    store<U8>(word0, 585, word1);
    word0 = frame;
    value33 = __builtin_sqrt((F64(value14) / 255.0));
    value32 = value33 * 0.9499999992549419;
    value32 = values379(((value32 * value32) * 255.0));
    if (U32(value32 < 4294967296.0) & U32(value32 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value32);
        goto done64;
    }
    word1 = 0u;
done64:;
    store<U8>(word0, 584, word1);
    store<U8>(frame, 586, body);
    store<U16>(frame, 48, U32(load<U16>(frame, 584)));
    setfillcolor(canvas, (frame + 48u));
    word0 = frame;
    value32 = value31 * 0.8499999940395355;
    value32 = values379(((value32 * value32) * 255.0));
    if (U32(value32 < 4294967296.0) & U32(value32 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value32);
        goto done66;
    }
    word1 = 0u;
done66:;
    body = word1;
    store<U8>(word0, 46, word1);
    word0 = frame;
    value32 = value34 * 0.8499999940395355;
    value32 = values379(((value32 * value32) * 255.0));
    if (U32(value32 < 4294967296.0) & U32(value32 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value32);
        goto done68;
    }
    word1 = 0u;
done68:;
    scratch5 = word1;
    store<U8>(word0, 577, word1);
    word0 = frame;
    value32 = value33 * 0.8499999940395355;
    value32 = values379(((value32 * value32) * 255.0));
    if (U32(value32 < 4294967296.0) & U32(value32 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value32);
        goto done70;
    }
    word1 = 0u;
done70:;
    value7 = word1;
    store<U8>(word0, 576, word1);
    store<U8>(frame, 578, body);
    store<U16>(frame, 44, U32(load<U16>(frame, 576)));
    setstrokecolor(canvas, (frame + 44u));
    canvasview{canvas}.setlinewidthbits(1088421888u);
    setlinewidth(canvasview{canvas}.id(), 7.0f);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    canvasview{canvas}.setlinewidthbits(1088421888u);
    setlinewidth(canvasview{canvas}.id(), 7.0f);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 22.0f, -12.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 26.0f, 0.0f, 22.0f, 12.0f);
    store<U8>(frame, 42, body);
    store<U8>(frame, 569, scratch5);
    store<U8>(frame, 568, value7);
    store<U8>(frame, 570, body);
    store<U16>(frame, 40, U32(load<U16>(frame, 568)));
    setstrokecolor(canvas, (frame + 40u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), 7.0f, -18.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 10.5f, 0.0f, 7.0f, 18.0f);
    store<U8>(frame, 38, body);
    store<U8>(frame, 561, scratch5);
    store<U8>(frame, 560, value7);
    store<U8>(frame, 562, body);
    store<U16>(frame, 36, U32(load<U16>(frame, 560)));
    setstrokecolor(canvas, (frame + 36u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -7.0f, -18.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -10.5f, 0.0f, -7.0f, 18.0f);
    store<U8>(frame, 34, body);
    store<U8>(frame, 553, scratch5);
    store<U8>(frame, 552, value7);
    store<U8>(frame, 554, body);
    store<U16>(frame, 32, U32(load<U16>(frame, 552)));
    setstrokecolor(canvas, (frame + 32u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -22.0f, -15.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), -27.0f, 0.0f, -22.0f, 15.0f);
    store<U8>(frame, 30, body);
    store<U8>(frame, 545, scratch5);
    store<U8>(frame, 544, value7);
    store<U8>(frame, 546, body);
    store<U16>(frame, 28, U32(load<U16>(frame, 544)));
    setstrokecolor(canvas, (frame + 28u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    if (!(U32(load<U8>(6326308u, 0)) & 1u)) {
        indirect410(6325880u, 410561u);
        store<U8>(6326308u, 0, 1u);
    }
    if (!(U32(load<U8>(6326740u, 0)) & 1u)) {
        browserhooks403(6326312u, 6325880u, 15.0f, 1u, 1u, 1.0f);
        store<U8>(6326740u, 0, 1u);
    }
    canvasview{canvas}.savetransform(frame, 88);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex6 = canvasview{canvas}.translatex();
    elapsed = canvasview{canvas}.a();
    canvasc6 = canvasview{canvas}.c();
    value18 = canvasc6 * 0.0f;
    value20 = canvastranslatex6 + ((elapsed * -30.0f) + value18);
    value17 = canvastranslatex6 * 0.0f;
    value18 = value17 + (elapsed + value18);
    value21 = value18 * 0.0f;
    value17 = value17 + ((elapsed * 0.0f) + canvasc6);
    elapsed = value17 * 0.0f;
    value19 = value20 + (value21 + elapsed);
    value22 = value19 * 0.0f;
    value20 = value20 * 0.0f;
    elapsed = value20 + ((value18 * 0.4000000059604645f) + elapsed);
    value17 = value20 + (value21 + (value17 * 0.4000000059604645f));
    canvasview{canvas}.seta((value22 + (elapsed + (value17 * 0.0f))));
    canvasview{canvas}.setc((value22 + ((elapsed * 0.0f) + value17)));
    canvasview{canvas}.settranslatex((value19 + ((elapsed * -46.51258850097656f) + (value17 * -36.1117057800293f))));
    canvastranslatey6 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    canvasd6 = canvasview{canvas}.d();
    value18 = canvasd6 * 0.0f;
    value20 = canvastranslatey6 + ((elapsed * -30.0f) + value18);
    value17 = canvastranslatey6 * 0.0f;
    value18 = value17 + (elapsed + value18);
    value21 = value18 * 0.0f;
    value17 = value17 + ((elapsed * 0.0f) + canvasd6);
    elapsed = value17 * 0.0f;
    value19 = value20 + (value21 + elapsed);
    value22 = value19 * 0.0f;
    value20 = value20 * 0.0f;
    elapsed = value20 + ((value18 * 0.4000000059604645f) + elapsed);
    value17 = value20 + (value21 + (value17 * 0.4000000059604645f));
    canvasview{canvas}.setb((value22 + (elapsed + (value17 * 0.0f))));
    canvasview{canvas}.setd((value22 + ((elapsed * 0.0f) + value17)));
    canvasview{canvas}.settranslatey((value19 + ((elapsed * -46.51258850097656f) + (value17 * -36.1117057800293f))));
    store<U8>(frame, 26, value11);
    store<U8>(frame, 537, value12);
    store<U8>(frame, 536, value14);
    store<U8>(frame, 538, value11);
    store<U16>(frame, 24, U32(load<U16>(frame, 536)));
    setfillcolor(canvas, (frame + 24u));
    body = owners382(6325880u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid4 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid4, word1, U32(!load<U8>(6326268u, 0)));
    }
    word0 = frame;
    value31 = value31 * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done75;
    }
    word1 = 0u;
done75:;
    value7 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value31 = value34 * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done77;
    }
    word1 = 0u;
done77:;
    value9 = word1;
    store<U8>(word0, 529, word1);
    word0 = frame;
    value31 = value33 * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done79;
    }
    word1 = 0u;
done79:;
    value11 = word1;
    store<U8>(word0, 528, word1);
    store<U8>(frame, 530, value7);
    store<U16>(frame, 20, U32(load<U16>(frame, 528)));
    setfillcolor(canvas, (frame + 20u));
    body = owners382(6326312u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6326700u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 88));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 104));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 96));
    canvasview{canvas}.setdirty(1u);
    store<U32>(frame, 524, 3251634176u);
    store<U32>(frame, 520, 1082130432u);
    if (!(U32(load<U8>(6327172u, 0)) & 1u)) {
        store<U32>(frame, 84, (frame + 520u));
        store<U32>(frame, 80, (frame + 524u));
        framebase = clientmem::pushframe(16);
        body = frame + 88u;
        store<U16>(body, 404, 0u);
        store<U32>(body, 400, 4294967295u);
        store<U16>(body, 388, 0u);
        store<U64>(body, 260, 274877906944ull);
        store<U8>(body, 420, 0u);
        store<U8>(body, 408, 0u);
        store<U64>(body, 392, 4ull);
        store<U8>(body, 406, 0u);
        store<U32>(body, 376, (body + 312u));
        value8 = body + 300u;
        store<U32>(value8, 0, (body + 268u));
        store<U64>(body, 380, 137438953472ull);
        store<U64>(body, 304, 274877906944ull);
        store<U8>(body, 424, 0u);
        store<U8>(body, 416, 0u);
        store<U32>(body, 256, body);
        word0 = load<U32>(frame, 80);
        value6 = load<U32>(word0, 0);
        word1 = load<U32>(frame, 84);
        store<F32>(framebase, 4, (-load<F32>(word1, 0)));
        store<U32>(framebase, 0, value6);
        store<U32>(body, 400, 0u);
        value12 = body + 256u;
        browserhooks395(value12, framebase);
        store<U8>(framebase, 14, 0u);
        browserhooks380(value8, (framebase + 14u));
        if (((U32(load<U8>(body, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(body, 404, 0u);
        }
        store<U32>(body, 392, 4u);
        if (load<U8>(body, 416)) {
            value6 = load<U32>(body, 408);
            if (!value6) goto done85;
            value14 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value14 - 1u));
            if (value14 != 1u) goto done85;
            indirect371((value6 + 4u));
            freeblock(value6);
        done85:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        word0 = load<U32>(frame, 84);
        value37 = U64(load<U32>(word0, 0));
        word0 = load<U32>(frame, 80);
        elapsed = load<F32>(word0, 0);
        recordwriters387(body);
        value6 = browserhooks421(value12, 2u);
        store<U32>(value6, 4, 0u);
        store<F32>(value6, 0, (elapsed + -1.5f));
        store<U64>(value6, 8, (U64(U32(__builtin_bit_cast(U32, elapsed))) | (value37 << (32ull & 63))));
        store<U8>(framebase, 15, 2u);
        browserhooks380(value8, (framebase + 15u));
        store<U32>(body, 396, (load<U32>(body, 396) | 2u));
        if (load<U8>(body, 416)) {
            value6 = load<U32>(body, 408);
            if (!value6) goto done89;
            value8 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value8 - 1u));
            if (value8 != 1u) goto done89;
            indirect371((value6 + 4u));
            freeblock(value6);
        done89:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        clientmem::popframe(framebase, 16);
        browserhooks403(6326744u, body, 4.0f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6327172u, 0, 1u);
    }
    store<U8>(frame, 18, value7);
    store<U8>(frame, 73, value9);
    store<U8>(frame, 72, value11);
    store<U8>(frame, 74, value7);
    store<U16>(frame, 16, U32(load<U16>(frame, 72)));
    setfillcolor(canvas, (frame + 16u));
    body = owners382(6326744u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6327132u, 0)));
    }
    store<U32>(frame, 520, 1084227584u);
    store<U32>(frame, 524, 3255828480u);
    if (!(U32(load<U8>(6327604u, 0)) & 1u)) {
        store<U32>(frame, 84, (frame + 520u));
        store<U32>(frame, 80, (frame + 524u));
        framebase2 = clientmem::pushframe(16);
        body = frame + 88u;
        store<U16>(body, 404, 0u);
        store<U32>(body, 400, 4294967295u);
        store<U16>(body, 388, 0u);
        store<U64>(body, 260, 274877906944ull);
        store<U8>(body, 420, 0u);
        store<U8>(body, 408, 0u);
        store<U64>(body, 392, 4ull);
        store<U8>(body, 406, 0u);
        store<U32>(body, 376, (body + 312u));
        value8 = body + 300u;
        store<U32>(value8, 0, (body + 268u));
        store<U64>(body, 380, 137438953472ull);
        store<U64>(body, 304, 274877906944ull);
        store<U8>(body, 424, 0u);
        store<U8>(body, 416, 0u);
        store<U32>(body, 256, body);
        word0 = load<U32>(frame, 80);
        value6 = load<U32>(word0, 0);
        word1 = load<U32>(frame, 84);
        store<F32>(framebase2, 4, (-load<F32>(word1, 0)));
        store<U32>(framebase2, 0, value6);
        store<U32>(body, 400, 0u);
        value12 = body + 256u;
        browserhooks395(value12, framebase2);
        store<U8>(framebase2, 14, 0u);
        browserhooks380(value8, (framebase2 + 14u));
        if (((U32(load<U8>(body, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(body, 404, 0u);
        }
        store<U32>(body, 392, 4u);
        if (load<U8>(body, 416)) {
            value6 = load<U32>(body, 408);
            if (!value6) goto done96;
            value14 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value14 - 1u));
            if (value14 != 1u) goto done96;
            indirect371((value6 + 4u));
            freeblock(value6);
        done96:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        word0 = load<U32>(frame, 84);
        value37 = U64(load<U32>(word0, 0));
        word0 = load<U32>(frame, 80);
        elapsed = load<F32>(word0, 0);
        recordwriters387(body);
        value6 = browserhooks421(value12, 2u);
        store<U32>(value6, 4, 0u);
        store<F32>(value6, 0, (elapsed + -3.0f));
        store<U64>(value6, 8, (U64(U32(__builtin_bit_cast(U32, elapsed))) | (value37 << (32ull & 63))));
        store<U8>(framebase2, 15, 2u);
        browserhooks380(value8, (framebase2 + 15u));
        store<U32>(body, 396, (load<U32>(body, 396) | 2u));
        if (load<U8>(body, 416)) {
            value6 = load<U32>(body, 408);
            if (!value6) goto done100;
            value8 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value8 - 1u));
            if (value8 != 1u) goto done100;
            indirect371((value6 + 4u));
            freeblock(value6);
        done100:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            value6 = load<U32>(body, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        clientmem::popframe(framebase2, 16);
        browserhooks403(6327176u, body, 4.0f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6327604u, 0, 1u);
    }
    store<U8>(frame, 14, value7);
    store<U8>(frame, 65, value9);
    store<U8>(frame, 64, value11);
    store<U8>(frame, 66, value7);
    store<U16>(frame, 12, U32(load<U16>(frame, 64)));
    setfillcolor(canvas, (frame + 12u));
    body = owners382(6327176u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid7 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid7, word1, U32(!load<U8>(6327564u, 0)));
    }
    if (!entity) {
        canvasview{canvas}.setdirty(1u);
        canvastranslatey7 = canvasview{canvas}.translatey();
        elapsed = canvasview{canvas}.b();
        canvasd7 = canvasview{canvas}.d();
        value20 = canvasd7 * 0.0f;
        canvasview{canvas}.settranslatey((canvastranslatey7 + ((elapsed * -11.5f) + value20)));
        canvastranslatex7 = canvasview{canvas}.translatex();
        canvasa6 = canvasview{canvas}.a();
        canvasc7 = canvasview{canvas}.c();
        value23 = canvasc7 * 0.0f;
        canvasview{canvas}.settranslatex((canvastranslatex7 + ((canvasa6 * -11.5f) + value23)));
        value19 = canvastranslatey7 * 0.0f;
        canvasview{canvas}.setd((value19 + (canvasd7 + (elapsed * 0.0f))));
        value18 = canvastranslatex7 * 0.0f;
        canvasview{canvas}.setc((value18 + (canvasc7 + (canvasa6 * 0.0f))));
        canvasview{canvas}.setb((value19 + (elapsed + value20)));
        canvasview{canvas}.seta((value18 + (canvasa6 + value23)));
        if (!(U32(load<U8>(6327608u, 0)) & 1u)) {
            store<U8>(6327608u, 0, 1u);
        }
        worldlayers2521(body, canvas, elapsed, 0u);
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 616));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 632));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 624));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 640);
}

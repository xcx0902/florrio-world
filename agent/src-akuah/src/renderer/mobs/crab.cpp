#include "functions.hpp"

// 世界繪製共用類型：crab、crabmecha

// 原函式 7569
void artcrab(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value15 = 0;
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
    F64 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F64 time_ms;
    F64 elapsedcast;
    F64 elapsedcast2;
    F64 time_ms2;
    F64 canvasopacity;
    F64 canvasopacity2;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    F64 minimum2;
    F64 maximum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F64 minimum8;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvasparenta;
    F32 canvasparentc;
    F32 canvasparenta2;
    F32 canvasparentc2;
    F32 canvasa4;
    F32 canvasb4;
    F32 canvasc4;
    F32 canvasparenta3;
    F32 canvasparentc3;
    F32 canvasa5;
    F32 canvasb5;
    F32 canvasc5;
    F32 canvasparenta4;
    F32 canvasparentc4;
    F32 canvastranslatex6;
    F32 canvasa6;
    F32 canvasc6;
    F32 canvastranslatey6;
    F32 canvasb6;
    F32 canvasd6;
    F32 canvastranslatex7;
    F32 canvasa7;
    F32 canvasc7;
    F32 canvastranslatey7;
    F32 canvasb7;
    F32 canvasd7;
    F32 canvastranslatex8;
    F32 canvasa8;
    F32 canvasc8;
    F32 canvasb8;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 canvasa2;
    F32 canvasb2;
    F32 canvasc2;
    F32 canvasd2;
    F32 canvasparenttranslatex;
    F32 canvasparentd;
    F32 canvasa3;
    F32 canvasb3;
    F32 canvasc3;
    F32 canvasd3;
    F32 canvasparenttranslatex2;
    F32 canvasparentd2;
    F32 canvasd4;
    F32 canvasparenttranslatex3;
    F32 canvasparenttranslatey3;
    F32 canvasparentb3;
    F32 canvasparentd3;
    F32 canvasd5;
    F32 canvasparenttranslatex4;
    F32 canvasparenttranslatey4;
    F32 canvasparentb4;
    F32 canvasparentd4;
    F32 canvastranslatey5;
    F32 canvastranslatey8;
    F32 canvasd8;
    F32 value35 = 0, value36 = 0, value39 = 0, real0;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvastranslatex2;
    F32 canvastranslatey2;
    F32 canvasparenttranslatey2;
    F32 canvasparentb2;
    F32 canvastranslatex3;
    F32 canvastranslatey3;
    F32 canvastranslatex4;
    F32 canvastranslatey4;
    F32 canvastranslatex5;
    F32 real1, real2, real3, real4, real5;
    U64 value40 = 0, value41 = 0, wide0;
    frame = clientmem::pushframe(192);
    canvasview{canvas}.savetransform(frame, 128);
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
    canvasview{canvas}.setlinewidthbits(1084227584u);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value28 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value27 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value28 + value27)));
    value25 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value25 + (value28 + (value23 * canvasc))));
    canvasview{canvas}.seta((value25 + ((canvasa * value23) + value27)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value28 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value27 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value28 + value27)));
    value25 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value25 + (value28 + (value23 * canvasd))));
    canvasview{canvas}.setb((value25 + ((canvasb * value23) + value27)));
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (!U32(U32(elapsed > 0.0f) ? entity : 0u)) {
        value17 = load<F64>(body, 16);
        goto done7;
    }
    value5 = entities::entityview{entity}.pose();
    if (!entities::poseview{value5}.ready()) {
        mathusers452(value5);
    }
    value17 = entities::poseview{value5}.worldy();
    value18 = entities::poseview{value5}.worldx();
    if (load<U8>(body, 32)) {
        value19 = F64(load<F32>(body, 24)) - value18;
        decimal0 = value19 * value19;
        value19 = F64(load<F32>(body, 28)) - value17;
        elapsedcast = F64(elapsed);
        value21 = (__builtin_sqrt((decimal0 + (value19 * value19)))) / elapsedcast;
        value19 = F64(load<F32>(body, 36));
        value20 = expmone((elapsedcast * -0.030649537425959442));
        minimum = __builtin_wasm_min_f64((-value20), 1.0);
        value22 = U32(value20 > 0.0) ? 0.0 : minimum;
        value20 = ((value21 - value19) * value22) + value19;
        if (!U32(value22 > 0.0)) goto done12;
        if (value19 != value20) goto done12;
        value20 = nextfloat(value19, value21);
    done12:;
        store<F32>(body, 28, F32(value17));
        store<F32>(body, 24, F32(value18));
        value23 = F32(value20);
        store<F32>(body, 36, value23);
        goto done10;
    }
    store<U8>(body, 32, 1u);
    store<F32>(body, 28, F32(value17));
    store<F32>(body, 24, F32(value18));
    value23 = load<F32>(body, 36);
done10:;
    value17 = load<F64>(body, 16) + (F64(((value23 * 4.0f) * elapsed)));
    store<F64>(body, 16, value17);
done7:;
    value5 = U32(load<U8>(body, 4));
    store<U8>(frame, 120, 77u);
    value5 = value5 == 74u;
    value12 = value5 ? 77u : 33u;
    store<U8>(frame, 54, value12);
    value16 = value5 ? 77u : 38u;
    store<U8>(frame, 121, value16);
    store<U8>(frame, 122, value12);
    store<U16>(frame, 52, U32(load<U16>(frame, 120)));
    setstrokecolor(canvas, (frame + 52u));
    value6 = canvas + 24u;
    value39 = F32((value17 * 0.015));
    value9 = 4294967295u;
repeat13:;
    value17 = F64(S32(value9)) * 1.5707963267948966;
    value28 = F32(S32((value9 * 10u)));
    value18 = F64(value28);
    value8 = 0u;
repeat14:;
    value19 = F64(S32(value8));
    value20 = (value19 / 3.0) + -0.5;
    value19 = (F64((F32((((F64((cosinef((value39 + (F32(((value19 * 1.5707963267948966) + value17)))))))) * -0.5) + 0.5))))) + -0.5;
    value23 = F32((((value20 * 0.7) * 0.9) + ((F64((F32((value19 + value19))))) * 0.2)));
    value23 = U32(value9 == 4294967295u) ? (F32((-3.141592653589793 - F64(value23)))) : value23;
    value25 = sinef(value23);
    value24 = cosinef(value23);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value15 = canvasview{canvas}.id();
    value5 = clientstate::commandcapacity::get();
    word0 = value5;
    value10 = clientstate::commandbytes::get();
    value11 = value10 + 1u;
    if (word0 >= value11) {
        value5 = clientstate::commanddata::get();
        goto done16;
    }
    value5 = value5 ? (value5 << 1) : 64u;
    do {
        value7 = value5;
        value5 = value7 << 1;
    } while (value7 < value11);
    value13 = clientstate::commanddata::get();
    value5 = allocblock(value7);
    copydest = copymemory(value5, value13, value10);
    freeblock(value13);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value7);
done16:;
    store<U8>((value5 + value10), 0u, 14u);
    clientstate::commandbytes::set(value11);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value23 = F32((value20 * 15.0));
    value5 = clientstate::commandcapacity::get();
    word0 = value5;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        value5 = clientstate::commanddata::get();
        goto done20;
    }
    value5 = value5 ? (value5 << 1) : 64u;
    do {
        value7 = value5;
        value5 = value7 << 1;
    } while (value7 < value10);
    value13 = clientstate::commanddata::get();
    value5 = allocblock(value7);
    copydest2 = copymemory(value5, value13, value11);
    freeblock(value13);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value7);
done20:;
    value26 = value25 * 25.0f;
    value27 = value24 * 25.0f;
    store<U32>((value5 + value11), 0u, value15);
    clientstate::commandbytes::set(value10);
    value19 = F64(value23);
    if (!canvasview{canvas}.dirty()) goto done23;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa2 = canvasview{canvas}.a();
        canvasb2 = canvasview{canvas}.b();
        canvasc2 = canvasview{canvas}.c();
        canvasd2 = canvasview{canvas}.d();
        canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
        canvasparenta = canvasview{canvas}.parenta();
        canvasparentc = canvasview{canvas}.parentc();
        canvasparenttranslatey = canvasview{canvas}.parenttranslatey();
        canvasparentb = canvasview{canvas}.parentb();
        canvastranslatex2 = canvasview{canvas}.translatex();
        canvasparentd = canvasview{canvas}.parentd();
        canvastranslatey2 = canvasview{canvas}.translatey();
        store<F32>(frame, 180, (canvasparenttranslatey + ((canvasparentb * canvastranslatex2) + (canvasparentd * canvastranslatey2))));
        store<F32>(frame, 176, (canvasparenttranslatex + ((canvasparenta * canvastranslatex2) + (canvasparentc * canvastranslatey2))));
        value36 = canvasparenttranslatey * 0.0f;
        store<F32>(frame, 172, (value36 + ((canvasparentb * canvasc2) + (canvasparentd * canvasd2))));
        value33 = canvasparenttranslatex * 0.0f;
        store<F32>(frame, 168, (value33 + ((canvasparenta * canvasc2) + (canvasparentc * canvasd2))));
        store<F32>(frame, 164, (value36 + ((canvasparentb * canvasa2) + (canvasparentd * canvasb2))));
        store<F32>(frame, 160, (value33 + ((canvasparenta * canvasa2) + (canvasparentc * canvasb2))));
        goto done24;
    }
    canvasview{canvas}.savetransform(frame, 160);
done24:;
    if (!(comparebytes(value6, (frame + 160u), 24u))) goto done23;
    store<U64>(value6, 0, load<U64>(frame, 160));
    store<U64>(value6, 16, load<U64>(frame, 176));
    store<U64>(value6, 8, load<U64>(frame, 168));
    canvasid = canvasview{canvas}.id();
    real1 = load<F32>(frame, 160);
    real2 = load<F32>(frame, 164);
    real3 = load<F32>(frame, 168);
    real4 = load<F32>(frame, 172);
    real5 = load<F32>(frame, 176);
    settransform(canvasid, real1, real2, real3, real4, real5, load<F32>(frame, 180));
done23:;
    movepath(canvasview{canvas}.id(), value23, value28);
    value20 = (F64(value27) * 0.8) + value18;
    value19 = (F64(value26) * 0.5) + value19;
    if (!canvasview{canvas}.dirty()) goto done26;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa3 = canvasview{canvas}.a();
        canvasb3 = canvasview{canvas}.b();
        canvasc3 = canvasview{canvas}.c();
        canvasd3 = canvasview{canvas}.d();
        canvasparenttranslatex2 = canvasview{canvas}.parenttranslatex();
        canvasparenta2 = canvasview{canvas}.parenta();
        canvasparentc2 = canvasview{canvas}.parentc();
        canvasparenttranslatey2 = canvasview{canvas}.parenttranslatey();
        canvasparentb2 = canvasview{canvas}.parentb();
        canvastranslatex3 = canvasview{canvas}.translatex();
        canvasparentd2 = canvasview{canvas}.parentd();
        canvastranslatey3 = canvasview{canvas}.translatey();
        store<F32>(frame, 180, (canvasparenttranslatey2 + ((canvasparentb2 * canvastranslatex3) + (canvasparentd2 * canvastranslatey3))));
        store<F32>(frame, 176, (canvasparenttranslatex2 + ((canvasparenta2 * canvastranslatex3) + (canvasparentc2 * canvastranslatey3))));
        value36 = canvasparenttranslatey2 * 0.0f;
        store<F32>(frame, 172, (value36 + ((canvasparentb2 * canvasc3) + (canvasparentd2 * canvasd3))));
        value33 = canvasparenttranslatex2 * 0.0f;
        store<F32>(frame, 168, (value33 + ((canvasparenta2 * canvasc3) + (canvasparentc2 * canvasd3))));
        store<F32>(frame, 164, (value36 + ((canvasparentb2 * canvasa3) + (canvasparentd2 * canvasb3))));
        store<F32>(frame, 160, (value33 + ((canvasparenta2 * canvasa3) + (canvasparentc2 * canvasb3))));
        goto done27;
    }
    canvasview{canvas}.savetransform(frame, 160);
done27:;
    if (!(comparebytes(value6, (frame + 160u), 24u))) goto done26;
    store<U64>(value6, 0, load<U64>(frame, 160));
    store<U64>(value6, 16, load<U64>(frame, 176));
    store<U64>(value6, 8, load<U64>(frame, 168));
    canvasid2 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 160);
    real2 = load<F32>(frame, 164);
    real3 = load<F32>(frame, 168);
    real4 = load<F32>(frame, 172);
    real5 = load<F32>(frame, 176);
    settransform(canvasid2, real1, real2, real3, real4, real5, load<F32>(frame, 180));
done26:;
    linepath(canvasview{canvas}.id(), F32(value19), F32(value20));
    value33 = value27 + value28;
    value35 = value26 + value23;
    if (!canvasview{canvas}.dirty()) goto done29;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa4 = canvasview{canvas}.a();
        canvasb4 = canvasview{canvas}.b();
        canvasc4 = canvasview{canvas}.c();
        canvasd4 = canvasview{canvas}.d();
        canvasparenttranslatex3 = canvasview{canvas}.parenttranslatex();
        canvasparenta3 = canvasview{canvas}.parenta();
        canvasparentc3 = canvasview{canvas}.parentc();
        canvasparenttranslatey3 = canvasview{canvas}.parenttranslatey();
        canvasparentb3 = canvasview{canvas}.parentb();
        canvastranslatex4 = canvasview{canvas}.translatex();
        canvasparentd3 = canvasview{canvas}.parentd();
        canvastranslatey4 = canvasview{canvas}.translatey();
        store<F32>(frame, 180, (canvasparenttranslatey3 + ((canvasparentb3 * canvastranslatex4) + (canvasparentd3 * canvastranslatey4))));
        store<F32>(frame, 176, (canvasparenttranslatex3 + ((canvasparenta3 * canvastranslatex4) + (canvasparentc3 * canvastranslatey4))));
        value34 = canvasparenttranslatey3 * 0.0f;
        store<F32>(frame, 172, (value34 + ((canvasparentb3 * canvasc4) + (canvasparentd3 * canvasd4))));
        value30 = canvasparenttranslatex3 * 0.0f;
        store<F32>(frame, 168, (value30 + ((canvasparenta3 * canvasc4) + (canvasparentc3 * canvasd4))));
        store<F32>(frame, 164, (value34 + ((canvasparentb3 * canvasa4) + (canvasparentd3 * canvasb4))));
        store<F32>(frame, 160, (value30 + ((canvasparenta3 * canvasa4) + (canvasparentc3 * canvasb4))));
        goto done30;
    }
    canvasview{canvas}.savetransform(frame, 160);
done30:;
    if (!(comparebytes(value6, (frame + 160u), 24u))) goto done29;
    store<U64>(value6, 0, load<U64>(frame, 160));
    store<U64>(value6, 16, load<U64>(frame, 176));
    store<U64>(value6, 8, load<U64>(frame, 168));
    canvasid3 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 160);
    real2 = load<F32>(frame, 164);
    real3 = load<F32>(frame, 168);
    real4 = load<F32>(frame, 172);
    real5 = load<F32>(frame, 176);
    settransform(canvasid3, real1, real2, real3, real4, real5, load<F32>(frame, 180));
done29:;
    linepath(canvasview{canvas}.id(), value35, value33);
    if (!canvasview{canvas}.dirty()) goto done32;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa5 = canvasview{canvas}.a();
        canvasb5 = canvasview{canvas}.b();
        canvasc5 = canvasview{canvas}.c();
        canvasd5 = canvasview{canvas}.d();
        canvasparenttranslatex4 = canvasview{canvas}.parenttranslatex();
        canvasparenta4 = canvasview{canvas}.parenta();
        canvasparentc4 = canvasview{canvas}.parentc();
        canvasparenttranslatey4 = canvasview{canvas}.parenttranslatey();
        canvasparentb4 = canvasview{canvas}.parentb();
        canvastranslatex5 = canvasview{canvas}.translatex();
        canvasparentd4 = canvasview{canvas}.parentd();
        canvastranslatey5 = canvasview{canvas}.translatey();
        store<F32>(frame, 180, (canvasparenttranslatey4 + ((canvasparentb4 * canvastranslatex5) + (canvasparentd4 * canvastranslatey5))));
        store<F32>(frame, 176, (canvasparenttranslatex4 + ((canvasparenta4 * canvastranslatex5) + (canvasparentc4 * canvastranslatey5))));
        value33 = canvasparenttranslatey4 * 0.0f;
        store<F32>(frame, 172, (value33 + ((canvasparentb4 * canvasc5) + (canvasparentd4 * canvasd5))));
        value30 = canvasparenttranslatex4 * 0.0f;
        store<F32>(frame, 168, (value30 + ((canvasparenta4 * canvasc5) + (canvasparentc4 * canvasd5))));
        store<F32>(frame, 164, (value33 + ((canvasparentb4 * canvasa5) + (canvasparentd4 * canvasb5))));
        store<F32>(frame, 160, (value30 + ((canvasparenta4 * canvasa5) + (canvasparentc4 * canvasb5))));
        goto done33;
    }
    canvasview{canvas}.savetransform(frame, 160);
done33:;
    if (!(comparebytes(value6, (frame + 160u), 24u))) goto done32;
    store<U64>(value6, 0, load<U64>(frame, 160));
    store<U64>(value6, 16, load<U64>(frame, 176));
    store<U64>(value6, 8, load<U64>(frame, 168));
    canvasid4 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 160);
    real2 = load<F32>(frame, 164);
    real3 = load<F32>(frame, 168);
    real4 = load<F32>(frame, 172);
    real5 = load<F32>(frame, 176);
    settransform(canvasid4, real1, real2, real3, real4, real5, load<F32>(frame, 180));
done32:;
    value15 = canvasview{canvas}.id();
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value5 = clientstate::commandcapacity::get();
    word0 = value5;
    value10 = clientstate::commandbytes::get();
    value11 = value10 + 1u;
    if (word0 >= value11) {
        value5 = clientstate::commanddata::get();
        goto done36;
    }
    value5 = value5 ? (value5 << 1) : 64u;
    do {
        value7 = value5;
        value5 = value7 << 1;
    } while (value7 < value11);
    value13 = clientstate::commanddata::get();
    value5 = allocblock(value7);
    copydest3 = copymemory(value5, value13, value10);
    freeblock(value13);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value7);
done36:;
    store<U8>((value5 + value10), 0u, 9u);
    clientstate::commandbytes::set(value11);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value5 = clientstate::commandcapacity::get();
    word0 = value5;
    value10 = value10 + 5u;
    if (word0 >= value10) {
        value5 = clientstate::commanddata::get();
        goto done40;
    }
    value5 = value5 ? (value5 << 1) : 64u;
    do {
        value7 = value5;
        value5 = value7 << 1;
    } while (value7 < value10);
    value13 = clientstate::commanddata::get();
    value5 = allocblock(value7);
    copydest4 = copymemory(value5, value13, value11);
    freeblock(value13);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(value7);
done40:;
    store<U32>((value5 + value11), 0u, value15);
    clientstate::commandbytes::set(value10);
    ++value8;
    word0 = value8;
    if (word0 != 4u) goto repeat14;
    value5 = U32(S32(value9) < 0);
    value9 = value9 + 2u;
    if (value5) goto repeat13;
    value8 = U32(load<U8>(body, 4)) == 74u;
    value7 = value8 ? 4294967193u : 75u;
    value5 = value8 ? 4294967193u : 111u;
    value8 = value8 ? 4294967193u : 4294967259u;
    if (entity) {
        composeflash((frame + 160u), entities::entityview{entity}.flash());
        value6 = entities::entityview{entity}.handle();
        value40 = (U64(((value6 & 32767u) ^ (value6 >> 15)))) * 3432918353ull;
        value40 = (value40 >> (32ull & 63)) ^ value40;
        value41 = (value40 & 127ull) * 72340172838076673ull;
        value9 = U32(value40) >> 7;
        value23 = 1.0f - (F32((F64(U32(load<U8>(frame, 163))) / 255.0)));
        value25 = (value23 * (F32(((F64((value7 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 162))) / 255.0)));
        value24 = (value23 * (F32(((F64((value5 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 161))) / 255.0)));
        value28 = (value23 * (F32(((F64((value8 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 160))) / 255.0)));
        value5 = entities::entityview{entity}.registry();
        value11 = load<U32>(value5, 432);
        value7 = load<U32>(value5, 440);
        value23 = load<F32>(body, 8);
        value10 = load<U32>(value5, 428);
        value8 = 0u;
    repeat44:;
        value5 = value7 & value9;
        value40 = (load<U64>((value10 + value5), 0u)) ^ value41;
        value40 = ((value40 ^ 18446744073709551615ull) & (value40 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value40)) {
            do {
                value9 = value11 + ((((U32(U64(__builtin_ctzg(value40, 64))) >> 3) + value5) & value7) << 3);
                if (load<U32>(value9, 0) == value6) goto done45;
                value40 = (value40 - 1ull) & value40;
                wide0 = value40;
            } while (wide0 != 0ull);
        }
        value8 = value8 + 8u;
        value9 = value8 + value5;
        goto repeat44;
    done45:;
        value17 = expmone((F64(elapsed) * -0.021400496636323946));
        value5 = U32(value17 > 0.0);
        value17 = __builtin_wasm_min_f64((-value17), 1.0);
        word2 = load<U32>(value9, 4);
        word2 = U32(load<U8>(word2, 12)) & 1u;
        value19 = word2 ? 1.0 : 0.0;
        value18 = F64(value23);
        value23 = value25 * 255.0f;
        if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value23);
            goto done48;
        }
        word0 = 0u;
    done48:;
        value7 = word0;
        value17 = value5 ? 0.0 : value17;
        value20 = value19 - value18;
        value23 = value24 * 255.0f;
        if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value23);
            goto done50;
        }
        word0 = 0u;
    done50:;
        value5 = word0;
        value20 = value20 * value17;
        value6 = U32(value17 > 0.0);
        value23 = value28 * 255.0f;
        if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value23);
            goto done52;
        }
        word0 = 0u;
    done52:;
        value8 = word0;
        value17 = value20 + value18;
        if (!value6) goto done54;
        if (value17 != value18) goto done54;
        value17 = nextfloat(value18, value19);
    done54:;
        store<F32>(body, 8, F32(value17));
    }
    if (!(U32(load<U8>(6328080u, 0)) & 1u)) {
        indirect410(6327652u, 413525u);
        store<U8>(6328080u, 0, 1u);
    }
    if (!(U32(load<U8>(6328512u, 0)) & 1u)) {
        browserhooks403(6328084u, 6327652u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6328512u, 0, 1u);
    }
    store<U8>(frame, 50, value12);
    store<U8>(frame, 113, value16);
    store<U8>(frame, 112, 77u);
    store<U8>(frame, 114, value12);
    store<U16>(frame, 48, U32(load<U16>(frame, 112)));
    setfillcolor(canvas, (frame + 48u));
    store<U8>(frame, 46, value12);
    store<U8>(frame, 105, value16);
    store<U8>(frame, 104, 77u);
    store<U8>(frame, 106, value12);
    store<U16>(frame, 44, U32(load<U16>(frame, 104)));
    setstrokecolor(canvas, (frame + 44u));
    canvasview{canvas}.setlinewidthbits(1073741824u);
    setlinewidth(canvasview{canvas}.id(), 2.0f);
    value17 = load<F64>(body, 16);
    value23 = load<F32>(body, 8);
    canvasview{canvas}.savetransform(frame, 160);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex6 = canvasview{canvas}.translatex();
    canvasa6 = canvasview{canvas}.a();
    canvasc6 = canvasview{canvas}.c();
    value29 = canvastranslatex6 + ((canvasa6 * 10.0f) + (canvasc6 * -4.0f));
    value26 = canvastranslatex6 * 0.0f;
    value28 = value26 + (canvasa6 + (canvasc6 * 0.0f));
    value24 = value26 + ((canvasa6 * 0.0f) + canvasc6);
    canvasview{canvas}.settranslatex((value29 + ((value28 * 0.0f) + (value24 * 0.0f))));
    canvastranslatey6 = canvasview{canvas}.translatey();
    canvasb6 = canvasview{canvas}.b();
    canvasd6 = canvasview{canvas}.d();
    value30 = canvastranslatey6 + ((canvasb6 * 10.0f) + (canvasd6 * -4.0f));
    value31 = canvastranslatey6 * 0.0f;
    value27 = value31 + (canvasb6 + (canvasd6 * 0.0f));
    value26 = value31 + ((canvasb6 * 0.0f) + canvasd6);
    canvasview{canvas}.settranslatey((value30 + ((value27 * 0.0f) + (value26 * 0.0f))));
    value18 = trigcosine((value17 * 0.03));
    decimal0 = F64((F32((((trigcosine((value17 * 0.01))) * -0.5) + 0.5))));
    minimum2 = __builtin_wasm_min_f64(F64(value23), 1.0);
    value17 = U32(value23 < 0.0f) ? 0.0 : minimum2;
    value17 = (F64((F32(((decimal0 * (1.0 - value17)) + (value17 * (F64((F32(((value18 * -0.5) + 0.5))))))))))) * 0.3;
    value18 = trigsine(value17);
    value29 = value29 * 0.0f;
    value23 = F32(trigcosine(value17));
    value25 = F32(value18);
    canvasview{canvas}.seta((value29 + ((value28 * value23) + (value24 * value25))));
    canvasview{canvas}.setc((value29 + ((value24 * value23) - (value28 * value25))));
    value24 = value30 * 0.0f;
    canvasview{canvas}.setb((value24 + ((value27 * value23) + (value26 * value25))));
    canvasview{canvas}.setd((value24 + ((value26 * value23) - (value27 * value25))));
    value6 = owners382(6327652u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(value6, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6328040u, 0)));
    }
    value6 = owners382(6328084u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(value6, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6328472u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 160));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 176));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 168));
    canvasview{canvas}.savetransform(frame, 160);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex7 = canvasview{canvas}.translatex();
    canvasa7 = canvasview{canvas}.a();
    value26 = canvasa7 * 0.0f;
    canvasc7 = canvasview{canvas}.c();
    value29 = canvasc7 * 0.0f;
    value30 = canvastranslatex7 + (value26 + value29);
    value31 = canvastranslatex7 * 0.0f;
    value24 = value31 + (canvasa7 + value29);
    value28 = value31 + (value26 - canvasc7);
    value27 = value30 + ((value24 * 10.0f) + (value28 * -4.0f));
    value29 = value27 * 0.0f;
    value30 = value30 * 0.0f;
    value26 = value30 + (value24 + (value28 * 0.0f));
    value24 = value30 + ((value24 * 0.0f) + value28);
    canvasview{canvas}.seta((value29 + ((value26 * value23) + (value24 * value25))));
    real1 = value29;
    value29 = -value25;
    canvasview{canvas}.setc((real1 + ((value26 * value29) + (value24 * value23))));
    canvasview{canvas}.settranslatex((value27 + ((value26 * 0.0f) + (value24 * 0.0f))));
    canvastranslatey7 = canvasview{canvas}.translatey();
    canvasb7 = canvasview{canvas}.b();
    value26 = canvasb7 * 0.0f;
    canvasd7 = canvasview{canvas}.d();
    value30 = canvasd7 * 0.0f;
    value31 = canvastranslatey7 + (value26 + value30);
    value32 = canvastranslatey7 * 0.0f;
    value24 = value32 + (canvasb7 + value30);
    value28 = value32 + (value26 - canvasd7);
    value27 = value31 + ((value24 * 10.0f) + (value28 * -4.0f));
    value30 = value27 * 0.0f;
    value31 = value31 * 0.0f;
    value26 = value31 + (value24 + (value28 * 0.0f));
    value24 = value31 + ((value24 * 0.0f) + value28);
    canvasview{canvas}.setb((value30 + ((value26 * value23) + (value24 * value25))));
    canvasview{canvas}.setd((value30 + ((value26 * value29) + (value24 * value23))));
    canvasview{canvas}.settranslatey((value27 + ((value26 * 0.0f) + (value24 * 0.0f))));
    value6 = owners382(6327652u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid7 = canvasview{canvas}.id();
        word1 = load<U32>(value6, 0);
        fillstoredpath(canvasid7, word1, U32(!load<U8>(6328040u, 0)));
    }
    value6 = owners382(6328084u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid8 = canvasview{canvas}.id();
        word1 = load<U32>(value6, 0);
        fillstoredpath(canvasid8, word1, U32(!load<U8>(6328472u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 160));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 176));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 168));
    canvasview{canvas}.setdirty(1u);
    if (U32(load<U8>(body, 4)) == 74u) {
        if (!(U32(load<U8>(6328944u, 0)) & 1u)) {
            indirect410(6328516u, 413175u);
            store<U8>(6328944u, 0, 1u);
        }
        if (!(U32(load<U8>(6329376u, 0)) & 1u)) {
            browserhooks403(6328948u, 6328516u, 4.0f, 1u, 1u, 1.0f);
            store<U8>(6329376u, 0, 1u);
        }
        store<U8>(frame, 34, value7);
        store<U8>(frame, 97, value5);
        store<U8>(frame, 96, value8);
        store<U8>(frame, 98, value7);
        store<U16>(frame, 32, U32(load<U16>(frame, 96)));
        setfillcolor(canvas, (frame + 32u));
        value6 = owners382(6328516u);
        if (load<U32>(value6, 0) != 4294967295u) {
            applytransform(canvas);
            canvasid9 = canvasview{canvas}.id();
            word1 = load<U32>(value6, 0);
            fillstoredpath(canvasid9, word1, U32(!load<U8>(6328904u, 0)));
        }
        word0 = frame;
        value17 = (__builtin_sqrt(((F64((value7 & 255u))) / 255.0))) * 0.8999999985098839;
        value17 = values379(((value17 * value17) * 255.0));
        if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value17);
            goto done66;
        }
        word1 = 0u;
    done66:;
        value7 = word1;
        store<U8>(word0, 30, word1);
        word0 = frame;
        value17 = (__builtin_sqrt(((F64((value5 & 255u))) / 255.0))) * 0.8999999985098839;
        value17 = values379(((value17 * value17) * 255.0));
        if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value17);
            goto done68;
        }
        word1 = 0u;
    done68:;
        value5 = word1;
        store<U8>(word0, 89, word1);
        word0 = frame;
        value17 = (__builtin_sqrt(((F64((value8 & 255u))) / 255.0))) * 0.8999999985098839;
        value17 = values379(((value17 * value17) * 255.0));
        if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value17);
            goto done70;
        }
        word1 = 0u;
    done70:;
        value8 = word1;
        store<U8>(word0, 88, word1);
        store<U8>(frame, 90, value7);
        store<U16>(frame, 28, U32(load<U16>(frame, 88)));
        setfillcolor(canvas, (frame + 28u));
        value6 = owners382(6328948u);
        if (load<U32>(value6, 0) != 4294967295u) {
            applytransform(canvas);
            canvasid10 = canvasview{canvas}.id();
            word1 = load<U32>(value6, 0);
            fillstoredpath(canvasid10, word1, U32(!load<U8>(6329336u, 0)));
        }
        store<U8>(frame, 26, value7);
        store<U8>(frame, 81, value5);
        store<U8>(frame, 80, value8);
        store<U8>(frame, 82, value7);
        store<U16>(frame, 24, U32(load<U16>(frame, 80)));
        setfillcolor(canvas, (frame + 24u));
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        arcpath(canvasview{canvas}.id(), -6.5f, -15.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        arcpath(canvasview{canvas}.id(), 6.5f, -15.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        arcpath(canvasview{canvas}.id(), -6.5f, 15.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        beginpath(canvasview{canvas}.id());
        applytransform(canvas);
        arcpath(canvasview{canvas}.id(), 6.5f, 15.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        goto done61;
    }
    if (!(U32(load<U8>(6329808u, 0)) & 1u)) {
        indirect410(6329380u, 403904u);
        store<U8>(6329808u, 0, 1u);
    }
    if (!(U32(load<U8>(6330240u, 0)) & 1u)) {
        browserhooks403(6329812u, 6329380u, 4.0f, 1u, 1u, 1.0f);
        store<U8>(6330240u, 0, 1u);
    }
    store<U8>(frame, 42, value7);
    store<U8>(frame, 73, value5);
    store<U8>(frame, 72, value8);
    store<U8>(frame, 74, value7);
    store<U16>(frame, 40, U32(load<U16>(frame, 72)));
    setfillcolor(canvas, (frame + 40u));
    value6 = owners382(6329380u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid11 = canvasview{canvas}.id();
        word1 = load<U32>(value6, 0);
        fillstoredpath(canvasid11, word1, U32(!load<U8>(6329768u, 0)));
    }
    word0 = frame;
    value17 = (__builtin_sqrt(((F64((value7 & 255u))) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done76;
    }
    word1 = 0u;
done76:;
    value7 = word1;
    store<U8>(word0, 38, word1);
    word0 = frame;
    value17 = (__builtin_sqrt(((F64((value5 & 255u))) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done78;
    }
    word1 = 0u;
done78:;
    value5 = word1;
    store<U8>(word0, 65, word1);
    word0 = frame;
    value17 = (__builtin_sqrt(((F64((value8 & 255u))) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done80;
    }
    word1 = 0u;
done80:;
    value8 = word1;
    store<U8>(word0, 64, word1);
    store<U8>(frame, 66, value7);
    store<U16>(frame, 36, U32(load<U16>(frame, 64)));
    setfillcolor(canvas, (frame + 36u));
    value6 = owners382(6329812u);
    if (load<U32>(value6, 0) == 4294967295u) goto done61;
    applytransform(canvas);
    canvasid12 = canvasview{canvas}.id();
    word1 = load<U32>(value6, 0);
    fillstoredpath(canvasid12, word1, U32(!load<U8>(6330200u, 0)));
done61:;
    store<U8>(frame, 22, value7);
    store<U8>(frame, 57, value5);
    store<U8>(frame, 56, value8);
    store<U8>(frame, 58, value7);
    store<U16>(frame, 20, U32(load<U16>(frame, 56)));
    setstrokecolor(canvas, (frame + 20u));
    canvasview{canvas}.setlinewidthbits(1082130432u);
    setlinewidth(canvasview{canvas}.id(), 4.0f);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -10.0f, 8.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, 3.0f, 10.0f, 8.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -10.0f, -8.0f);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), 0.0f, -3.0f, 10.0f, -8.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    if (U32(load<U8>(body, 4)) != 74u) goto done82;
    elapsedcast2 = F64(elapsed);
    decimal1 = F64((F32(((elapsedcast2 * 0.01) + F64(load<F32>(body, 40))))));
    store<F32>(body, 40, F32(values453(decimal1, 6.283185307179586)));
    if (entity) {
        word0 = load<U32>(entity, 64);
        value9 = U32(load<U8>(word0, 12));
        composeflash((frame + 160u), entities::entityview{entity}.flash());
        value5 = entities::entityview{entity}.handle();
        value40 = (U64(((value5 & 32767u) ^ (value5 >> 15)))) * 3432918353ull;
        value40 = (value40 >> (32ull & 63)) ^ value40;
        value41 = (value40 & 127ull) * 72340172838076673ull;
        value7 = U32(value40) >> 7;
        elapsed = (1.0f - (F32((F64(U32(load<U8>(frame, 163))) / 255.0)))) * 0.48627451062202454f;
        value23 = elapsed + (F32((F64(U32(load<U8>(frame, 162))) / 255.0)));
        value25 = elapsed + (F32((F64(U32(load<U8>(frame, 161))) / 255.0)));
        value24 = elapsed + (F32((F64(U32(load<U8>(frame, 160))) / 255.0)));
        value8 = entities::entityview{entity}.registry();
        value12 = load<U32>(value8, 432);
        value6 = load<U32>(value8, 440);
        elapsed = load<F32>(body, 44);
        value11 = load<U32>(value8, 428);
        value8 = 0u;
    repeat85:;
        value7 = value6 & value7;
        value40 = (load<U64>((value11 + value7), 0u)) ^ value41;
        value40 = ((value40 ^ 18446744073709551615ull) & (value40 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value40)) {
            do {
                value10 = value12 + ((((U32(U64(__builtin_ctzg(value40, 64))) >> 3) + value7) & value6) << 3);
                if (load<U32>(value10, 0) == value5) goto done86;
                value40 = (value40 - 1ull) & value40;
                wide0 = value40;
            } while (wide0 != 0ull);
        }
        value8 = value8 + 8u;
        value7 = value8 + value7;
        goto repeat85;
    done86:;
        value17 = expmone((elapsedcast2 * -0.021400496636323946));
        value5 = U32(value17 > 0.0);
        value17 = __builtin_wasm_min_f64((-value17), 1.0);
        word2 = load<U32>(value10, 4);
        word2 = U32(load<U8>(word2, 12)) & 1u;
        value19 = word2 ? 1.0 : 0.0;
        value18 = F64(elapsed);
        elapsed = value23 * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done89;
        }
        word0 = 0u;
    done89:;
        value7 = word0;
        value17 = value5 ? 0.0 : value17;
        value20 = value19 - value18;
        elapsed = value25 * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done91;
        }
        word0 = 0u;
    done91:;
        value5 = word0;
        value20 = value20 * value17;
        value6 = U32(value17 > 0.0);
        elapsed = value24 * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done93;
        }
        word0 = 0u;
    done93:;
        value8 = word0;
        value17 = value20 + value18;
        if (!value6) goto done95;
        if (value17 != value18) goto done95;
        value17 = nextfloat(value18, value19);
    done95:;
        store<F32>(body, 44, F32(value17));
        word0 = value9 != 0u;
        goto done83;
    }
    store<U32>(body, 44, 1065353216u);
    value8 = 124u;
    value5 = 124u;
    value7 = 124u;
    word0 = 1u;
done83:;
    value6 = word0;
    if (!(U32(load<U8>(6330672u, 0)) & 1u)) {
        owners1643(6330244u, -10.0, -4.0, 20.0, 8.0);
        store<U8>(6330672u, 0, 1u);
    }
    if (!(U32(load<U8>(6331104u, 0)) & 1u)) {
        browserhooks403(6330676u, 6330244u, 6.0f, 1u, 1u, 1.0f);
        store<U8>(6331104u, 0, 1u);
    }
    store<U8>(frame, 18, 0u);
    store<U8>(frame, 186, 0u);
    store<U16>(frame, 184, 255u);
    store<U16>(frame, 16, 255u);
    setfillcolor(canvas, (frame + 16u));
    real0 = load<F32>(body, 40);
    decimal0 = (F64(sinef(real0)) * 0.5) + 0.5;
    elapsed = F32(powerof(decimal0, 1.5));
    if (!value6) {
        value17 = F64(elapsed);
        goto done98;
    }
    canvasview{canvas}.savetransform(frame, 160);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex8 = canvasview{canvas}.translatex();
    value25 = canvastranslatex8 * 0.0f;
    canvasa8 = canvasview{canvas}.a();
    canvasc8 = canvasview{canvas}.c();
    value27 = canvasc8 * 0.0f;
    value23 = value25 + (canvasa8 + value27);
    canvasview{canvas}.seta(value23);
    value25 = value25 + (canvasc8 + (canvasa8 * 0.0f));
    canvasview{canvas}.setc(value25);
    value24 = canvastranslatex8 + ((canvasa8 * 10.0f) + value27);
    canvasview{canvas}.settranslatex(value24);
    canvastranslatey8 = canvasview{canvas}.translatey();
    value26 = canvastranslatey8 * 0.0f;
    canvasb8 = canvasview{canvas}.b();
    canvasd8 = canvasview{canvas}.d();
    value31 = canvasd8 * 0.0f;
    value28 = value26 + (canvasb8 + value31);
    canvasview{canvas}.setb(value28);
    value26 = value26 + (canvasd8 + (canvasb8 * 0.0f));
    canvasview{canvas}.setd(value26);
    value27 = canvastranslatey8 + ((canvasb8 * 10.0f) + value31);
    canvasview{canvas}.settranslatey(value27);
    if (entity) {
        entity = entities::entityview{entity}.radius();
        if (!entities::radiusview{entity}.interpolating()) {
            value29 = entities::radiusview{entity}.target();
            goto done101;
        }
        time_ms2 = clockms();
        real0 = entities::radiusview{entity}.target();
        value23 = entities::radiusview{entity}.start();
        decimal1 = (time_ms2 - entities::radiusview{entity}.starttime()) / 120.0;
        maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
        value29 = F32((((F64((real0 - value23))) * __builtin_wasm_min_f64(maximum2, 1.0)) + F64(value23)));
        value27 = canvasview{canvas}.translatey();
        value26 = canvasview{canvas}.d();
        value28 = canvasview{canvas}.b();
        value24 = canvasview{canvas}.translatex();
        value25 = canvasview{canvas}.c();
        value23 = canvasview{canvas}.a();
    done101:;
        real0 = (value29 / 25.0f) * 350.0f;
        goto done100;
    }
    real0 = 3.5e+02f;
done100:;
    value31 = real0;
    entity = U32(load<U8>(body, 5));
    value32 = value28 * 0.0f;
    value33 = value26 * 0.0f;
    value29 = value27 + (value32 + value33);
    canvasview{canvas}.settranslatey(value29);
    value35 = value23 * 0.0f;
    value34 = value25 * 0.0f;
    value30 = value24 + (value35 + value34);
    canvasview{canvas}.settranslatex(value30);
    value27 = value27 * 0.0f;
    value26 = value27 + (value32 + value26);
    canvasview{canvas}.setd(value26);
    value32 = value24 * 0.0f;
    value25 = value32 + (value35 + value25);
    canvasview{canvas}.setc(value25);
    real2 = value28;
    value28 = (((load<F32>(((entity << 2) + 4434144u), 0u)) * 60.0f) + 350.0f) / value31;
    value24 = value27 + ((real2 * value28) + value33);
    canvasview{canvas}.setb(value24);
    value23 = value32 + ((value23 * value28) + value34);
    canvasview{canvas}.seta(value23);
    value28 = load<F32>(body, 44);
    canvasview{canvas}.setdirty(1u);
    canvasopacity = canvasview{canvas}.opacity();
    value17 = canvasopacity * 0.3;
    minimum3 = __builtin_wasm_min_f64(value17, 1.0);
    value20 = U32(value17 < 0.0) ? 0.0 : minimum3;
    canvasview{canvas}.setopacity(value20);
    value27 = value24 * 0.0f;
    value31 = value26 * 0.0f;
    canvasview{canvas}.settranslatey((value29 + (value27 + value31)));
    value32 = value23 * 0.0f;
    value33 = value25 * 0.0f;
    canvasview{canvas}.settranslatex((value30 + (value32 + value33)));
    value29 = value29 * 0.0f;
    real3 = value26;
    value17 = F64(elapsed);
    minimum4 = __builtin_wasm_min_f64(value17, 1.0);
    value19 = U32(elapsed < 0.0f) ? 0.0 : minimum4;
    value21 = 1.0 - value19;
    value26 = F32(((value21 * 0.8999999761581421) + (value19 * 1.100000023841858)));
    canvasview{canvas}.setd((value29 + (value27 + (real3 * value26))));
    value27 = value30 * 0.0f;
    canvasview{canvas}.setc((value27 + (value32 + (value25 * value26))));
    value25 = value28 * (F32(((value21 * 0.949999988079071) + (value19 * 1.0499999523162842))));
    canvasview{canvas}.setb((value29 + ((value24 * value25) + value31)));
    canvasview{canvas}.seta((value27 + ((value23 * value25) + value33)));
    setopacity(canvasview{canvas}.id(), F32(value20));
    if (!(U32(load<U8>(6331536u, 0)) & 1u)) {
        body = stackptr - 448u;
        stackptr = body;
        store<U8>(body, 406, 0u);
        store<U32>(body, 376, (body + 312u));
        value6 = body + 300u;
        store<U32>(value6, 0, (body + 268u));
        store<U64>(body, 380, 137438953472ull);
        store<U64>(body, 304, 274877906944ull);
        store<U8>(body, 424, 0u);
        store<U8>(body, 416, 0u);
        store<U64>(body, 392, 4ull);
        store<U16>(body, 388, 0u);
        store<U64>(body, 260, 274877906944ull);
        store<U16>(body, 404, 0u);
        store<U8>(body, 420, 0u);
        store<U8>(body, 408, 0u);
        store<U32>(body, 400, 4294967295u);
        store<U32>(body, 400, 0u);
        store<U32>(body, 256, body);
        store<U64>(body, 432, 0ull);
        value9 = body + 256u;
        browserhooks395(value9, (body + 432u));
        store<U8>(body, 447, 0u);
        browserhooks380(value6, (body + 447u));
        if (((U32(load<U8>(body, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(body, 404, 0u);
        }
        store<U32>(body, 392, 4u);
        if (load<U8>(body, 416)) {
            entity = load<U32>(body, 408);
            if (!entity) goto done106;
            value12 = load<U32>(entity, 0);
            store<U32>(entity, 0, (value12 - 1u));
            if (value12 != 1u) goto done106;
            indirect371((entity + 4u));
            freeblock(entity);
        done106:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            entity = load<U32>(body, 420);
            if (entity != 4294967295u) {
                releasepathid(entity);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        store<U64>(body, 432, 1135542272ull);
        recordwriters387(body);
        browserhooks395(value9, (body + 432u));
        store<U8>(body, 447, 1u);
        browserhooks380(value6, (body + 447u));
        store<U32>(body, 396, (load<U32>(body, 396) | 1u));
        if (load<U8>(body, 416)) {
            entity = load<U32>(body, 408);
            if (!entity) goto done110;
            value6 = load<U32>(entity, 0);
            store<U32>(entity, 0, (value6 - 1u));
            if (value6 != 1u) goto done110;
            indirect371((entity + 4u));
            freeblock(entity);
        done110:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            entity = load<U32>(body, 420);
            if (entity != 4294967295u) {
                releasepathid(entity);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        browserhooks403(6331108u, body, 5.0f, 1u, 1u, 1.0f);
        if (!load<U8>(body, 424)) goto done113;
        entity = load<U32>(body, 420);
        if (entity == 4294967295u) goto done113;
        releasepathid(entity);
        store<U32>(body, 420, 4294967295u);
    done113:;
        if (!load<U8>(body, 416)) goto done114;
        entity = load<U32>(body, 408);
        if (!entity) goto done114;
        value6 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value6 - 1u));
        if (value6 != 1u) goto done114;
        indirect371((entity + 4u));
        freeblock(entity);
    done114:;
        if (!(U32(load<U8>(body, 384)) & 1u)) goto done115;
        entity = load<U32>(body, 376);
        if (!entity) goto done115;
        freeblock(entity);
    done115:;
        if (!(U32(load<U8>(body, 308)) & 1u)) goto done116;
        entity = load<U32>(body, 300);
        if (!entity) goto done116;
        freeblock(entity);
    done116:;
        if (!(U32(load<U8>(body, 264)) & 1u)) goto done117;
        entity = load<U32>(body, 256);
        if (!entity) goto done117;
        freeblock(entity);
    done117:;
        stackptr = (body + 448u);
        store<U8>(6331536u, 0, 1u);
    }
    body = owners382(6331108u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid13 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid13, word1, U32(!load<U8>(6331496u, 0)));
    }
    minimum5 = __builtin_wasm_min_f64(canvasopacity, 1.0);
    value18 = U32(canvasopacity < 0.0) ? 0.0 : minimum5;
    canvasview{canvas}.setopacity(value18);
    setopacity(canvasview{canvas}.id(), F32(value18));
    canvasopacity2 = canvasview{canvas}.opacity();
    value19 = canvasopacity2 * 0.7;
    minimum6 = __builtin_wasm_min_f64(value19, 1.0);
    value19 = U32(value19 < 0.0) ? 0.0 : minimum6;
    canvasview{canvas}.setopacity(value19);
    setopacity(canvasview{canvas}.id(), F32(value19));
    if (!(U32(load<U8>(6331968u, 0)) & 1u)) {
        body = stackptr - 448u;
        stackptr = body;
        store<U8>(body, 406, 0u);
        store<U32>(body, 376, (body + 312u));
        value6 = body + 300u;
        store<U32>(value6, 0, (body + 268u));
        store<U64>(body, 380, 137438953472ull);
        store<U64>(body, 304, 274877906944ull);
        store<U8>(body, 424, 0u);
        store<U8>(body, 416, 0u);
        store<U64>(body, 392, 4ull);
        store<U16>(body, 388, 0u);
        store<U64>(body, 260, 274877906944ull);
        store<U16>(body, 404, 0u);
        store<U8>(body, 420, 0u);
        store<U8>(body, 408, 0u);
        store<U32>(body, 400, 4294967295u);
        store<U32>(body, 400, 0u);
        store<U32>(body, 256, body);
        store<U64>(body, 432, 0ull);
        value9 = body + 256u;
        browserhooks395(value9, (body + 432u));
        store<U8>(body, 447, 0u);
        browserhooks380(value6, (body + 447u));
        if (((U32(load<U8>(body, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(body, 404, 0u);
        }
        store<U32>(body, 392, 4u);
        if (load<U8>(body, 416)) {
            entity = load<U32>(body, 408);
            if (!entity) goto done122;
            value12 = load<U32>(entity, 0);
            store<U32>(entity, 0, (value12 - 1u));
            if (value12 != 1u) goto done122;
            indirect371((entity + 4u));
            freeblock(entity);
        done122:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            entity = load<U32>(body, 420);
            if (entity != 4294967295u) {
                releasepathid(entity);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        store<U64>(body, 432, 1135542272ull);
        recordwriters387(body);
        browserhooks395(value9, (body + 432u));
        store<U8>(body, 447, 1u);
        browserhooks380(value6, (body + 447u));
        store<U32>(body, 396, (load<U32>(body, 396) | 1u));
        if (load<U8>(body, 416)) {
            entity = load<U32>(body, 408);
            if (!entity) goto done126;
            value6 = load<U32>(entity, 0);
            store<U32>(entity, 0, (value6 - 1u));
            if (value6 != 1u) goto done126;
            indirect371((entity + 4u));
            freeblock(entity);
        done126:;
            store<U8>(body, 416, 0u);
        }
        if (load<U8>(body, 424)) {
            entity = load<U32>(body, 420);
            if (entity != 4294967295u) {
                releasepathid(entity);
                store<U32>(body, 420, 4294967295u);
            }
            store<U8>(body, 424, 0u);
        }
        browserhooks403(6331540u, body, 1.6666666269302368f, 1u, 1u, 1.0f);
        if (!load<U8>(body, 424)) goto done129;
        entity = load<U32>(body, 420);
        if (entity == 4294967295u) goto done129;
        releasepathid(entity);
        store<U32>(body, 420, 4294967295u);
    done129:;
        if (!load<U8>(body, 416)) goto done130;
        entity = load<U32>(body, 408);
        if (!entity) goto done130;
        value6 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value6 - 1u));
        if (value6 != 1u) goto done130;
        indirect371((entity + 4u));
        freeblock(entity);
    done130:;
        if (!(U32(load<U8>(body, 384)) & 1u)) goto done131;
        entity = load<U32>(body, 376);
        if (!entity) goto done131;
        freeblock(entity);
    done131:;
        if (!(U32(load<U8>(body, 308)) & 1u)) goto done132;
        entity = load<U32>(body, 300);
        if (!entity) goto done132;
        freeblock(entity);
    done132:;
        if (!(U32(load<U8>(body, 264)) & 1u)) goto done133;
        entity = load<U32>(body, 256);
        if (!entity) goto done133;
        freeblock(entity);
    done133:;
        stackptr = (body + 448u);
        store<U8>(6331968u, 0, 1u);
    }
    body = owners382(6331540u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid14 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid14, word1, U32(!load<U8>(6331928u, 0)));
    }
    minimum7 = __builtin_wasm_min_f64(canvasopacity2, 1.0);
    value18 = U32(canvasopacity2 < 0.0) ? 0.0 : minimum7;
    canvasview{canvas}.setopacity(value18);
    setopacity(canvasview{canvas}.id(), F32(value18));
    canvasview{canvas}.restoretransform(frame, 160);
    canvasview{canvas}.setdirty(1u);
done98:;
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    canvasid15 = canvasview{canvas}.id();
    minimum8 = __builtin_wasm_min_f64(value17, 1.0);
    value17 = U32(elapsed < 0.0f) ? 0.0 : minimum8;
    real3 = (F32((((1.0 - value17) * 0.800000011920929) + (value17 * 1.2000000476837158)))) * 2.5f;
    arcpath(canvasid15, 13.0f, 0.0f, real3, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done135;
    }
    word1 = 0u;
done135:;
    body = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done137;
    }
    word1 = 0u;
done137:;
    store<U8>(word0, 161, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done139;
    }
    word1 = 0u;
done139:;
    store<U8>(word0, 160, word1);
    store<U8>(frame, 162, body);
    store<U16>(frame, 12, U32(load<U16>(frame, 160)));
    setfillcolor(canvas, (frame + 12u));
    body = owners382(6330676u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid16 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid16, word1, U32(!load<U8>(6331064u, 0)));
    }
    store<U8>(frame, 10, value7);
    store<U8>(frame, 153, value5);
    store<U8>(frame, 152, value8);
    store<U8>(frame, 154, value7);
    store<U16>(frame, 8, U32(load<U16>(frame, 152)));
    setfillcolor(canvas, (frame + 8u));
    body = owners382(6330244u);
    if (load<U32>(body, 0) == 4294967295u) goto done82;
    applytransform(canvas);
    canvasid17 = canvasview{canvas}.id();
    word1 = load<U32>(body, 0);
    fillstoredpath(canvasid17, word1, U32(!load<U8>(6330632u, 0)));
done82:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 128));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 144));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 136));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 192);
}

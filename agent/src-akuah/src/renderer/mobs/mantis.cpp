#include "functions.hpp"

// 世界繪製共用類型：mantis

// 原函式 7441
void artmantis(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value16 = 0, value17 = 0, value18 = 0, word0, word1, word2;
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
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasa2;
    F32 canvasb2;
    F32 canvasc2;
    F32 canvasd2;
    F32 canvasparentc;
    F32 canvasa3;
    F32 canvasb3;
    F32 canvasc3;
    F32 canvasparentc2;
    F32 canvasa4;
    F32 canvasb4;
    F32 canvasc4;
    F32 canvasd4;
    F32 canvasparenttranslatex3;
    F32 canvasparentc3;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 canvasb;
    F32 canvasd;
    F32 canvasparenttranslatex;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvasparentd;
    F32 canvasd3;
    F32 canvasparenttranslatex2;
    F32 canvasparenttranslatey2;
    F32 canvasparentb2;
    F32 canvasparentd2;
    F32 canvasparenttranslatey3;
    F32 canvasparentb3;
    F32 canvastranslatex4;
    F32 canvasparentd3;
    F32 canvastranslatey4;
    F32 real0, real1, real2, real3;
    F32 canvastranslatex2;
    F32 canvastranslatey2;
    F32 canvastranslatex3;
    F32 canvastranslatey3;
    F32 real4, real5;
    F64 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F64 time_ms;
    F64 elapsedcast;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    frame = clientmem::pushframe(560);
    canvasview{canvas}.savetransform(frame, 536);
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
    value21 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value25 = canvasc * 0.0f;
    value20 = canvastranslatex + (value21 + value25);
    canvasview{canvas}.settranslatex(value20);
    value26 = canvastranslatex * 0.0f;
    value24 = value26 + (value21 + (value19 * canvasc));
    canvasview{canvas}.setc(value24);
    value22 = value26 + ((canvasa * value19) + value25);
    canvasview{canvas}.seta(value22);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value26 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value28 = canvasd * 0.0f;
    value21 = canvastranslatey + (value26 + value28);
    canvasview{canvas}.settranslatey(value21);
    value30 = canvastranslatey * 0.0f;
    value23 = value30 + (value26 + (value19 * canvasd));
    canvasview{canvas}.setd(value23);
    value19 = value30 + ((canvasb * value19) + value28);
    canvasview{canvas}.setb(value19);
    if (!entity) {
        value12 = 70u;
        value17 = 204u;
        value18 = 154u;
        value9 = 46u;
        value13 = 166u;
        value14 = 120u;
        goto done5;
    }
    word0 = load<U32>(entity, 100);
    if (!(U32(load<U8>(word0, 14)) & 1u)) {
        value33 = 70.0;
        value34 = 204.0;
        value35 = 154.0;
        value36 = 166.0;
        value37 = 120.0;
        decimal0 = 46.0;
        goto done7;
    }
    value33 = 99.0;
    value34 = 231.0;
    value35 = 255.0;
    value36 = 189.0;
    value37 = 211.0;
    decimal0 = 70.0;
done7:;
    value38 = decimal0;
    value5 = frame + 40u;
    value9 = entities::entityview{entity}.flash();
    composeflash(value5, value9);
    value10 = U32(load<U8>(frame, 40));
    value7 = U32(load<U8>(frame, 41));
    value12 = U32(load<U8>(frame, 42));
    value13 = U32(load<U8>(frame, 43));
    composeflash(value5, value9);
    value19 = 1.0f - (F32((F64(value13) / 255.0)));
    value20 = ((value19 * (F32((value33 / 255.0)))) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done9;
    }
    word0 = 0u;
done9:;
    value12 = word0;
    value20 = ((value19 * (F32((value34 / 255.0)))) + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done11;
    }
    word0 = 0u;
done11:;
    value17 = word0;
    value19 = ((value19 * (F32((value35 / 255.0)))) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done13;
    }
    word0 = 0u;
done13:;
    value18 = word0;
    value19 = 1.0f - (F32((F64(U32(load<U8>(frame, 43))) / 255.0)));
    value20 = ((value19 * (F32((value38 / 255.0)))) + (F32((F64(U32(load<U8>(frame, 42))) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done15;
    }
    word0 = 0u;
done15:;
    value9 = word0;
    value20 = ((value19 * (F32((value36 / 255.0)))) + (F32((F64(U32(load<U8>(frame, 41))) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done17;
    }
    word0 = 0u;
done17:;
    value13 = word0;
    value19 = ((value19 * (F32((value37 / 255.0)))) + (F32((F64(U32(load<U8>(frame, 40))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done19;
    }
    word0 = 0u;
done19:;
    value14 = word0;
    value21 = canvasview{canvas}.translatey();
    value23 = canvasview{canvas}.d();
    value19 = canvasview{canvas}.b();
    value20 = canvasview{canvas}.translatex();
    value24 = canvasview{canvas}.c();
    value22 = canvasview{canvas}.a();
done5:;
    canvasview{canvas}.savetransform(frame, 512);
    canvasview{canvas}.setdirty(1u);
    value25 = value19 * 0.0f;
    value26 = value23 * 0.0f;
    canvasview{canvas}.settranslatey((value21 + (value25 + value26)));
    value27 = value22 * 0.0f;
    value28 = value24 * 0.0f;
    canvasview{canvas}.settranslatex((value20 + (value27 + value28)));
    value21 = value21 * 0.0f;
    canvasview{canvas}.setd((value21 + (value25 + (value23 * 0.6000000238418579f))));
    value20 = value20 * 0.0f;
    canvasview{canvas}.setc((value20 + (value27 + (value24 * 0.6000000238418579f))));
    canvasview{canvas}.setb((value21 + ((value19 * 0.6000000238418579f) + value26)));
    canvasview{canvas}.seta((value20 + ((value22 * 0.6000000238418579f) + value28)));
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    canvasview{canvas}.setlinewidthbits(1084227584u);
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    store<U8>(frame, 30, 51u);
    store<U8>(frame, 506, 51u);
    store<U16>(frame, 504, 13107u);
    store<U16>(frame, 28, 13107u);
    setstrokecolor(canvas, (frame + 28u));
    if (!U32(U32(elapsed > 0.0f) ? entity : 0u)) {
        value33 = load<F64>(body, 8);
        goto done23;
    }
    entity = entities::entityview{entity}.pose();
    if (!entities::poseview{entity}.ready()) {
        mathusers452(entity);
    }
    value33 = entities::poseview{entity}.worldy();
    value34 = entities::poseview{entity}.worldx();
    if (load<U8>(body, 24)) {
        value35 = F64(load<F32>(body, 16)) - value34;
        decimal0 = value35 * value35;
        value35 = F64(load<F32>(body, 20)) - value33;
        elapsedcast = F64(elapsed);
        value37 = (__builtin_sqrt((decimal0 + (value35 * value35)))) / elapsedcast;
        value35 = F64(load<F32>(body, 28));
        value36 = expmone((elapsedcast * -0.030649537425959442));
        minimum = __builtin_wasm_min_f64((-value36), 1.0);
        value38 = U32(value36 > 0.0) ? 0.0 : minimum;
        value36 = ((value37 - value35) * value38) + value35;
        if (!U32(value38 > 0.0)) goto done28;
        if (value35 != value36) goto done28;
        value36 = nextfloat(value35, value37);
    done28:;
        store<F32>(body, 20, F32(value33));
        store<F32>(body, 16, F32(value34));
        value19 = F32(value36);
        store<F32>(body, 28, value19);
        goto done26;
    }
    store<U8>(body, 24, 1u);
    store<F32>(body, 20, F32(value33));
    store<F32>(body, 16, F32(value34));
    value19 = load<F32>(body, 28);
done26:;
    value33 = load<F64>(body, 8) + (F64(((value19 * 4.0f) * elapsed)));
    store<F64>(body, 8, value33);
done23:;
    value5 = canvas + 24u;
    value30 = F32(((value33 * 0.015) + 2.0));
    value10 = 4294967295u;
repeat29:;
    store<U32>(frame, 500, 3u);
    store<U64>(frame, 492, 4294967296ull);
    value33 = F64(S32(value10)) * 1.5707963267948966;
    value15 = 0u;
repeat30:;
    value34 = F64(S32((load<U32>(((frame + 492u) + (value15 << 2)), 0u))));
    value35 = (value34 / 3.0) + -0.5;
    value34 = (F64((F32((((F64((cosinef((value30 + (F32(((value34 * 1.5707963267948966) + value33)))))))) * -0.5) + 0.5))))) + -0.5;
    elapsed = F32((((value35 + value35) * 0.7) + ((F64((F32((value34 + value34))))) * 0.2)));
    elapsed = U32(value10 == 4294967295u) ? (F32((-3.141592653589793 - F64(elapsed)))) : elapsed;
    value19 = sinef(elapsed);
    value28 = cosinef(elapsed);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value16 = canvasview{canvas}.id();
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = clientstate::commandbytes::get();
    value7 = value6 + 1u;
    if (word0 >= value7) {
        entity = clientstate::commanddata::get();
        goto done32;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value7);
    value8 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest = copymemory(entity, value8, value6);
    freeblock(value8);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(body);
done32:;
    store<U8>((entity + value6), 0u, 14u);
    clientstate::commandbytes::set(value7);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = value6 + 5u;
    if (word0 >= value6) {
        entity = clientstate::commanddata::get();
        goto done36;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value6);
    value8 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest2 = copymemory(entity, value8, value7);
    freeblock(value8);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(body);
done36:;
    value20 = value19 * 37.0f;
    store<U32>((entity + value7), 0u, value16);
    clientstate::commandbytes::set(value6);
    if (!canvasview{canvas}.dirty()) goto done39;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa2 = canvasview{canvas}.a();
        canvasb2 = canvasview{canvas}.b();
        canvasc2 = canvasview{canvas}.c();
        canvasd2 = canvasview{canvas}.d();
        canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc = canvasview{canvas}.parentc();
        canvasparenttranslatey = canvasview{canvas}.parenttranslatey();
        canvasparentb = canvasview{canvas}.parentb();
        canvastranslatex2 = canvasview{canvas}.translatex();
        canvasparentd = canvasview{canvas}.parentd();
        canvastranslatey2 = canvasview{canvas}.translatey();
        store<F32>(frame, 60, (canvasparenttranslatey + ((canvasparentb * canvastranslatex2) + (canvasparentd * canvastranslatey2))));
        store<F32>(frame, 56, (canvasparenttranslatex + ((elapsed * canvastranslatex2) + (canvasparentc * canvastranslatey2))));
        value29 = canvasparenttranslatey * 0.0f;
        store<F32>(frame, 52, (value29 + ((canvasparentb * canvasc2) + (canvasparentd * canvasd2))));
        value25 = canvasparenttranslatex * 0.0f;
        store<F32>(frame, 48, (value25 + ((elapsed * canvasc2) + (canvasparentc * canvasd2))));
        store<F32>(frame, 44, (value29 + ((canvasparentb * canvasa2) + (canvasparentd * canvasb2))));
        store<F32>(frame, 40, (value25 + ((elapsed * canvasa2) + (canvasparentc * canvasb2))));
        goto done40;
    }
    canvasview{canvas}.savetransform(frame, 40);
done40:;
    if (!(comparebytes(value5, (frame + 40u), 24u))) goto done39;
    store<U64>(value5, 0, load<U64>(frame, 40));
    store<U64>(value5, 16, load<U64>(frame, 56));
    store<U64>(value5, 8, load<U64>(frame, 48));
    canvasid = canvasview{canvas}.id();
    real1 = load<F32>(frame, 40);
    real2 = load<F32>(frame, 44);
    real3 = load<F32>(frame, 48);
    real4 = load<F32>(frame, 52);
    real5 = load<F32>(frame, 56);
    settransform(canvasid, real1, real2, real3, real4, real5, load<F32>(frame, 60));
done39:;
    value24 = value28 * 37.0f;
    movepath(canvasview{canvas}.id(), 0.0f, 0.0f);
    value34 = F64(value20) * 0.8;
    if (!canvasview{canvas}.dirty()) goto done42;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa3 = canvasview{canvas}.a();
        canvasb3 = canvasview{canvas}.b();
        canvasc3 = canvasview{canvas}.c();
        canvasd3 = canvasview{canvas}.d();
        canvasparenttranslatex2 = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc2 = canvasview{canvas}.parentc();
        canvasparenttranslatey2 = canvasview{canvas}.parenttranslatey();
        canvasparentb2 = canvasview{canvas}.parentb();
        canvastranslatex3 = canvasview{canvas}.translatex();
        canvasparentd2 = canvasview{canvas}.parentd();
        canvastranslatey3 = canvasview{canvas}.translatey();
        store<F32>(frame, 60, (canvasparenttranslatey2 + ((canvasparentb2 * canvastranslatex3) + (canvasparentd2 * canvastranslatey3))));
        store<F32>(frame, 56, (canvasparenttranslatex2 + ((elapsed * canvastranslatex3) + (canvasparentc2 * canvastranslatey3))));
        value29 = canvasparenttranslatey2 * 0.0f;
        store<F32>(frame, 52, (value29 + ((canvasparentb2 * canvasc3) + (canvasparentd2 * canvasd3))));
        value26 = canvasparenttranslatex2 * 0.0f;
        store<F32>(frame, 48, (value26 + ((elapsed * canvasc3) + (canvasparentc2 * canvasd3))));
        store<F32>(frame, 44, (value29 + ((canvasparentb2 * canvasa3) + (canvasparentd2 * canvasb3))));
        store<F32>(frame, 40, (value26 + ((elapsed * canvasa3) + (canvasparentc2 * canvasb3))));
        goto done43;
    }
    canvasview{canvas}.savetransform(frame, 40);
done43:;
    if (!(comparebytes(value5, (frame + 40u), 24u))) goto done42;
    store<U64>(value5, 0, load<U64>(frame, 40));
    store<U64>(value5, 16, load<U64>(frame, 56));
    store<U64>(value5, 8, load<U64>(frame, 48));
    canvasid2 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 40);
    real2 = load<F32>(frame, 44);
    real3 = load<F32>(frame, 48);
    real4 = load<F32>(frame, 52);
    real5 = load<F32>(frame, 56);
    settransform(canvasid2, real1, real2, real3, real4, real5, load<F32>(frame, 60));
done42:;
    quadraticpath(canvasview{canvas}.id(), F32(value34), (value24 * 0.5f), value20, value24);
    if (!canvasview{canvas}.dirty()) goto done45;
    canvasview{canvas}.setdirty(0u);
    if (canvasview{canvas}.hasparent()) {
        canvasa4 = canvasview{canvas}.a();
        canvasb4 = canvasview{canvas}.b();
        canvasc4 = canvasview{canvas}.c();
        canvasd4 = canvasview{canvas}.d();
        canvasparenttranslatex3 = canvasview{canvas}.parenttranslatex();
        elapsed = canvasview{canvas}.parenta();
        canvasparentc3 = canvasview{canvas}.parentc();
        canvasparenttranslatey3 = canvasview{canvas}.parenttranslatey();
        canvasparentb3 = canvasview{canvas}.parentb();
        canvastranslatex4 = canvasview{canvas}.translatex();
        canvasparentd3 = canvasview{canvas}.parentd();
        canvastranslatey4 = canvasview{canvas}.translatey();
        store<F32>(frame, 60, (canvasparenttranslatey3 + ((canvasparentb3 * canvastranslatex4) + (canvasparentd3 * canvastranslatey4))));
        store<F32>(frame, 56, (canvasparenttranslatex3 + ((elapsed * canvastranslatex4) + (canvasparentc3 * canvastranslatey4))));
        value27 = canvasparenttranslatey3 * 0.0f;
        store<F32>(frame, 52, (value27 + ((canvasparentb3 * canvasc4) + (canvasparentd3 * canvasd4))));
        value23 = canvasparenttranslatex3 * 0.0f;
        store<F32>(frame, 48, (value23 + ((elapsed * canvasc4) + (canvasparentc3 * canvasd4))));
        store<F32>(frame, 44, (value27 + ((canvasparentb3 * canvasa4) + (canvasparentd3 * canvasb4))));
        store<F32>(frame, 40, (value23 + ((elapsed * canvasa4) + (canvasparentc3 * canvasb4))));
        goto done46;
    }
    canvasview{canvas}.savetransform(frame, 40);
done46:;
    if (!(comparebytes(value5, (frame + 40u), 24u))) goto done45;
    store<U64>(value5, 0, load<U64>(frame, 40));
    store<U64>(value5, 16, load<U64>(frame, 56));
    store<U64>(value5, 8, load<U64>(frame, 48));
    canvasid3 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 40);
    real2 = load<F32>(frame, 44);
    real3 = load<F32>(frame, 48);
    real4 = load<F32>(frame, 52);
    real5 = load<F32>(frame, 56);
    settransform(canvasid3, real1, real2, real3, real4, real5, load<F32>(frame, 60));
done45:;
    value16 = canvasview{canvas}.id();
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = clientstate::commandbytes::get();
    value7 = value6 + 1u;
    if (word0 >= value7) {
        entity = clientstate::commanddata::get();
        goto done49;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value7);
    value8 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest3 = copymemory(entity, value8, value6);
    freeblock(value8);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(body);
done49:;
    store<U8>((entity + value6), 0u, 9u);
    clientstate::commandbytes::set(value7);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = value6 + 5u;
    if (word0 >= value6) {
        entity = clientstate::commanddata::get();
        goto done53;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value6);
    value8 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest4 = copymemory(entity, value8, value7);
    freeblock(value8);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(body);
done53:;
    store<U32>((entity + value7), 0u, value16);
    clientstate::commandbytes::set(value6);
    ++value15;
    word0 = value15;
    if (word0 != 3u) goto repeat30;
    body = U32(S32(value10) < 0);
    value10 = value10 + 2u;
    if (body) goto repeat29;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 512));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 528));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 520));
    canvasview{canvas}.setdirty(1u);
    const F32 canvastranslatey5 = canvasview{canvas}.translatey();
    elapsed = canvasview{canvas}.b();
    const F32 canvasd5 = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((canvastranslatey5 + ((elapsed * -130.0f) + (canvasd5 * -121.65299987792969f))));
    const F32 canvastranslatex5 = canvasview{canvas}.translatex();
    const F32 canvasa5 = canvasview{canvas}.a();
    const F32 canvasc5 = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((canvastranslatex5 + ((canvasa5 * -130.0f) + (canvasc5 * -121.65299987792969f))));
    value22 = canvastranslatey5 * 0.0f;
    canvasview{canvas}.setd((value22 + (canvasd5 + (elapsed * 0.0f))));
    value21 = canvastranslatex5 * 0.0f;
    canvasview{canvas}.setc((value21 + (canvasc5 + (canvasa5 * 0.0f))));
    canvasview{canvas}.setb((value22 + (elapsed + (canvasd5 * 0.0f))));
    canvasview{canvas}.seta((value21 + (canvasa5 + (canvasc5 * 0.0f))));
    if (!(U32(load<U8>(6337672u, 0)) & 1u)) {
        indirect410(6337244u, 336769u);
        store<U8>(6337672u, 0, 1u);
    }
    if (!(U32(load<U8>(6338104u, 0)) & 1u)) {
        browserhooks403(6337676u, 6337244u, 6.400000095367432f, 1u, 1u, 1.0f);
        store<U8>(6338104u, 0, 1u);
    }
    store<U8>(frame, 26, value9);
    store<U8>(frame, 489, value13);
    store<U8>(frame, 488, value14);
    store<U8>(frame, 490, value9);
    store<U16>(frame, 24, U32(load<U16>(frame, 488)));
    setfillcolor(canvas, (frame + 24u));
    body = owners382(6337676u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid4 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid4, word1, U32(!load<U8>(6338064u, 0)));
    }
    store<U8>(frame, 22, value12);
    store<U8>(frame, 481, value17);
    store<U8>(frame, 480, value18);
    store<U8>(frame, 482, value12);
    store<U16>(frame, 20, U32(load<U16>(frame, 480)));
    setfillcolor(canvas, (frame + 20u));
    body = owners382(6337244u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6337632u, 0)));
    }
    store<U8>(frame, 18, value9);
    store<U8>(frame, 473, value13);
    store<U8>(frame, 472, value14);
    store<U8>(frame, 474, value9);
    store<U16>(frame, 16, U32(load<U16>(frame, 472)));
    setfillcolor(canvas, (frame + 16u));
    if (!(U32(load<U8>(6338536u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 418591u);
        browserhooks403(6338108u, body, 3.200000047683716f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6338536u, 0, 1u);
    }
    body = owners382(6338108u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6338496u, 0)));
    }
    if (!(U32(load<U8>(6338968u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 419719u);
        browserhooks403(6338540u, body, 3.200000047683716f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6338968u, 0, 1u);
    }
    body = owners382(6338540u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid7 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid7, word1, U32(!load<U8>(6338928u, 0)));
    }
    if (!(U32(load<U8>(6339400u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 420047u);
        browserhooks403(6338972u, body, 3.200000047683716f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6339400u, 0, 1u);
    }
    body = owners382(6338972u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid8 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid8, word1, U32(!load<U8>(6339360u, 0)));
    }
    if (!(U32(load<U8>(6339832u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 303371u);
        browserhooks403(6339404u, body, 3.200000047683716f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6339832u, 0, 1u);
    }
    body = owners382(6339404u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid9 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid9, word1, U32(!load<U8>(6339792u, 0)));
    }
    store<U8>(frame, 14, 53u);
    store<U8>(frame, 34, 53u);
    store<U16>(frame, 32, 13621u);
    store<U16>(frame, 12, 13621u);
    setfillcolor(canvas, (frame + 12u));
    if (!(U32(load<U8>(6340264u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 343559u);
        browserhooks403(6339836u, body, 2.677000045776367f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6340264u, 0, 1u);
    }
    body = owners382(6339836u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid10 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid10, word1, U32(!load<U8>(6340224u, 0)));
    }
    if (!(U32(load<U8>(6340696u, 0)) & 1u)) {
        body = frame + 40u;
        indirect410(body, 343420u);
        browserhooks403(6340268u, body, 2.677000045776367f, 1u, 1u, 1.0f);
        owners443(body);
        store<U8>(6340696u, 0, 1u);
    }
    body = owners382(6340268u);
    if (load<U32>(body, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid11 = canvasview{canvas}.id();
        word1 = load<U32>(body, 0);
        fillstoredpath(canvasid11, word1, U32(!load<U8>(6340656u, 0)));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 536));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 552));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 544));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 560);
}

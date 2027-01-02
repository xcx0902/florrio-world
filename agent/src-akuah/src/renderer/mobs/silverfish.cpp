#include "functions.hpp"

// 世界繪製共用類型：silverfish

// 原函式 7660
void artsilverfish(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 word2;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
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
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 canvasparenttranslatex;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvastranslatex2;
    F32 canvasparentd;
    F32 canvasd3;
    F32 canvasparenttranslatex2;
    F32 canvasparenttranslatey2;
    F32 canvasparentb2;
    F32 canvastranslatex3;
    F32 canvasparentd2;
    F32 canvasparenttranslatey3;
    F32 canvasparentb3;
    F32 canvastranslatex4;
    F32 canvasparentd3;
    F32 canvastranslatey4;
    F32 value27 = 0, real0, real1, real2, real3;
    F32 canvastranslatey2;
    F32 canvastranslatey3;
    F32 real4, real5;
    F64 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F64 time_ms;
    F64 elapsedcast;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    frame = clientmem::pushframe(80);
    canvasview{canvas}.savetransform(frame, 32);
    value13 = canvasview{canvas}.tintbits();
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value14 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value14))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value14)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value14 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value19 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value18 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value19 + value18)));
    value15 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value15 + (value19 + (value14 * canvasc))));
    canvasview{canvas}.seta((value15 + ((canvasa * value14) + value18)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value19 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value18 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value19 + value18)));
    value15 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value15 + (value19 + (value14 * canvasd))));
    canvasview{canvas}.setb((value15 + ((canvasb * value14) + value18)));
    if (!entity) goto done5;
    composeflash((frame + 24u), entities::entityview{entity}.flash());
    canvasview{canvas}.settintbits(load<U32>(frame, 24));
    if (!U32(elapsed > 0.0f)) goto done5;
    entity = entities::entityview{entity}.pose();
    if (!entities::poseview{entity}.ready()) {
        mathusers452(entity);
    }
    value28 = entities::poseview{entity}.worldy();
    value29 = entities::poseview{entity}.worldx();
    if (load<U8>(body, 24)) {
        value30 = F64(load<F32>(body, 16)) - value29;
        decimal0 = value30 * value30;
        value30 = F64(load<F32>(body, 20)) - value28;
        elapsedcast = F64(elapsed);
        value32 = (__builtin_sqrt((decimal0 + (value30 * value30)))) / elapsedcast;
        value30 = F64(load<F32>(body, 28));
        value31 = expmone((elapsedcast * -0.030649537425959442));
        minimum = __builtin_wasm_min_f64((-value31), 1.0);
        value33 = U32(value31 > 0.0) ? 0.0 : minimum;
        value31 = ((value32 - value30) * value33) + value30;
        if (!U32(value33 > 0.0)) goto done9;
        if (value30 != value31) goto done9;
        value31 = nextfloat(value30, value32);
    done9:;
        store<F32>(body, 20, F32(value28));
        store<F32>(body, 16, F32(value29));
        value14 = F32(value31);
        store<F32>(body, 28, value14);
        goto done7;
    }
    store<U8>(body, 24, 1u);
    store<F32>(body, 20, F32(value28));
    store<F32>(body, 16, F32(value29));
    value14 = load<F32>(body, 28);
done7:;
    store<F64>(body, 8, (load<F64>(body, 8) + (F64(((value14 * 4.0f) * elapsed)))));
done5:;
    canvasview{canvas}.setlinewidthbits(1084227584u);
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    value28 = load<F64>(body, 8);
    store<U8>(frame, 14, 51u);
    store<U8>(frame, 18, 51u);
    store<U16>(frame, 16, 13107u);
    store<U16>(frame, 12, 13107u);
    setstrokecolor(canvas, (frame + 12u));
    value5 = canvas + 24u;
    value27 = F32((value28 * 0.015));
    value10 = 4294967295u;
repeat12:;
    value28 = F64(S32(value10)) * 1.5707963267948966;
    value11 = 0u;
repeat13:;
    value29 = F64(S32(value11));
    value30 = (value29 * 0.5) + -0.5;
    value29 = (F64((F32((((F64((cosinef((value27 + (F32(((value29 * 1.5707963267948966) + value28)))))))) * -0.5) + 0.5))))) + -0.5;
    elapsed = F32((((value30 + value30) * 0.9) + ((F64((F32((value29 + value29))))) * 0.2)));
    elapsed = U32(value10 == 4294967295u) ? (F32((-3.141592653589793 - F64(elapsed)))) : elapsed;
    value14 = sinef(elapsed);
    value24 = cosinef(elapsed);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value12 = canvasview{canvas}.id();
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = clientstate::commandbytes::get();
    value8 = value6 + 1u;
    if (word0 >= value8) {
        entity = clientstate::commanddata::get();
        goto done15;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value8);
    value7 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest = copymemory(entity, value7, value6);
    freeblock(value7);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(body);
done15:;
    store<U8>((entity + value6), 0u, 14u);
    clientstate::commandbytes::set(value8);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = value6 + 5u;
    if (word0 >= value6) {
        entity = clientstate::commanddata::get();
        goto done19;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value6);
    value7 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest2 = copymemory(entity, value7, value8);
    freeblock(value7);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(body);
done19:;
    value15 = value14 * 35.0f;
    store<U32>((entity + value8), 0u, value12);
    clientstate::commandbytes::set(value6);
    if (!canvasview{canvas}.dirty()) goto done22;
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
        store<F32>(frame, 76, (canvasparenttranslatey + ((canvasparentb * canvastranslatex2) + (canvasparentd * canvastranslatey2))));
        store<F32>(frame, 72, (canvasparenttranslatex + ((elapsed * canvastranslatex2) + (canvasparentc * canvastranslatey2))));
        value23 = canvasparenttranslatey * 0.0f;
        store<F32>(frame, 68, (value23 + ((canvasparentb * canvasc2) + (canvasparentd * canvasd2))));
        value20 = canvasparenttranslatex * 0.0f;
        store<F32>(frame, 64, (value20 + ((elapsed * canvasc2) + (canvasparentc * canvasd2))));
        store<F32>(frame, 60, (value23 + ((canvasparentb * canvasa2) + (canvasparentd * canvasb2))));
        store<F32>(frame, 56, (value20 + ((elapsed * canvasa2) + (canvasparentc * canvasb2))));
        goto done23;
    }
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
done23:;
    if (!(comparebytes(value5, (frame + 56u), 24u))) goto done22;
    store<U64>(value5, 0, load<U64>(frame, 56));
    store<U64>(value5, 16, load<U64>(frame, 72));
    body = frame + 64u;
    store<U64>(value5, 8, load<U64>(body, 0));
    canvasid = canvasview{canvas}.id();
    real1 = load<F32>(frame, 56);
    real2 = load<F32>(frame, 60);
    real3 = load<F32>(body, 0);
    real4 = load<F32>(frame, 68);
    real5 = load<F32>(frame, 72);
    settransform(canvasid, real1, real2, real3, real4, real5, load<F32>(frame, 76));
done22:;
    value16 = value24 * 35.0f;
    movepath(canvasview{canvas}.id(), 0.0f, 0.0f);
    value29 = F64(value15) * 0.8;
    if (!canvasview{canvas}.dirty()) goto done25;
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
        store<F32>(frame, 76, (canvasparenttranslatey2 + ((canvasparentb2 * canvastranslatex3) + (canvasparentd2 * canvastranslatey3))));
        store<F32>(frame, 72, (canvasparenttranslatex2 + ((elapsed * canvastranslatex3) + (canvasparentc2 * canvastranslatey3))));
        value23 = canvasparenttranslatey2 * 0.0f;
        store<F32>(frame, 68, (value23 + ((canvasparentb2 * canvasc3) + (canvasparentd2 * canvasd3))));
        value21 = canvasparenttranslatex2 * 0.0f;
        store<F32>(frame, 64, (value21 + ((elapsed * canvasc3) + (canvasparentc2 * canvasd3))));
        store<F32>(frame, 60, (value23 + ((canvasparentb2 * canvasa3) + (canvasparentd2 * canvasb3))));
        store<F32>(frame, 56, (value21 + ((elapsed * canvasa3) + (canvasparentc2 * canvasb3))));
        goto done26;
    }
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
done26:;
    if (!(comparebytes(value5, (frame + 56u), 24u))) goto done25;
    store<U64>(value5, 0, load<U64>(frame, 56));
    store<U64>(value5, 16, load<U64>(frame, 72));
    body = frame + 64u;
    store<U64>(value5, 8, load<U64>(body, 0));
    canvasid2 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 56);
    real2 = load<F32>(frame, 60);
    real3 = load<F32>(body, 0);
    real4 = load<F32>(frame, 68);
    real5 = load<F32>(frame, 72);
    settransform(canvasid2, real1, real2, real3, real4, real5, load<F32>(frame, 76));
done25:;
    quadraticpath(canvasview{canvas}.id(), F32(value29), (value16 * 0.5f), value15, value16);
    if (!canvasview{canvas}.dirty()) goto done28;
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
        store<F32>(frame, 76, (canvasparenttranslatey3 + ((canvasparentb3 * canvastranslatex4) + (canvasparentd3 * canvastranslatey4))));
        store<F32>(frame, 72, (canvasparenttranslatex3 + ((elapsed * canvastranslatex4) + (canvasparentc3 * canvastranslatey4))));
        value22 = canvasparenttranslatey3 * 0.0f;
        store<F32>(frame, 68, (value22 + ((canvasparentb3 * canvasc4) + (canvasparentd3 * canvasd4))));
        value18 = canvasparenttranslatex3 * 0.0f;
        store<F32>(frame, 64, (value18 + ((elapsed * canvasc4) + (canvasparentc3 * canvasd4))));
        store<F32>(frame, 60, (value22 + ((canvasparentb3 * canvasa4) + (canvasparentd3 * canvasb4))));
        store<F32>(frame, 56, (value18 + ((elapsed * canvasa4) + (canvasparentc3 * canvasb4))));
        goto done29;
    }
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
done29:;
    if (!(comparebytes(value5, (frame + 56u), 24u))) goto done28;
    store<U64>(value5, 0, load<U64>(frame, 56));
    store<U64>(value5, 16, load<U64>(frame, 72));
    body = frame + 64u;
    store<U64>(value5, 8, load<U64>(body, 0));
    canvasid3 = canvasview{canvas}.id();
    real1 = load<F32>(frame, 56);
    real2 = load<F32>(frame, 60);
    real3 = load<F32>(body, 0);
    real4 = load<F32>(frame, 68);
    real5 = load<F32>(frame, 72);
    settransform(canvasid3, real1, real2, real3, real4, real5, load<F32>(frame, 76));
done28:;
    value12 = canvasview{canvas}.id();
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    body = clientstate::commandcapacity::get();
    word0 = body;
    value6 = clientstate::commandbytes::get();
    value8 = value6 + 1u;
    if (word0 >= value8) {
        entity = clientstate::commanddata::get();
        goto done32;
    }
    entity = body ? (body << 1) : 64u;
    do {
        body = entity;
        entity = body << 1;
    } while (body < value8);
    value7 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest3 = copymemory(entity, value7, value6);
    freeblock(value7);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(body);
done32:;
    store<U8>((entity + value6), 0u, 9u);
    clientstate::commandbytes::set(value8);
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
    value7 = clientstate::commanddata::get();
    entity = allocblock(body);
    copydest4 = copymemory(entity, value7, value8);
    freeblock(value7);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(body);
done36:;
    store<U32>((entity + value8), 0u, value12);
    clientstate::commandbytes::set(value6);
    ++value11;
    word0 = value11;
    if (word0 != 3u) goto repeat13;
    body = U32(S32(value10) < 0);
    value10 = value10 + 2u;
    if (body) goto repeat12;
    canvasview{canvas}.setdirty(1u);
    elapsed = canvasview{canvas}.translatey();
    const F32 canvasb5 = canvasview{canvas}.b();
    value15 = canvasb5 * 0.0f;
    const F32 canvasd5 = canvasview{canvas}.d();
    value19 = canvasd5 * 0.0f;
    value17 = elapsed + (value15 + value19);
    value18 = elapsed * 0.0f;
    elapsed = value18 + ((canvasb5 * 1.059999942779541f) + value19);
    value15 = value18 + (value15 + (canvasd5 * 1.059999942779541f));
    value14 = value15 * 0.0f;
    value19 = value17 + ((elapsed * 5.0f) + value14);
    value16 = value17 * 0.0f;
    value14 = value16 + (elapsed + value14);
    elapsed = value16 + ((elapsed * 0.0f) + value15);
    canvasview{canvas}.settranslatey((value19 + ((value14 * -55.0f) + (elapsed * -55.0f))));
    const F32 canvastranslatex5 = canvasview{canvas}.translatex();
    const F32 canvasa5 = canvasview{canvas}.a();
    value17 = canvasa5 * 0.0f;
    const F32 canvasc5 = canvasview{canvas}.c();
    value20 = canvasc5 * 0.0f;
    value21 = canvastranslatex5 + (value17 + value20);
    value22 = canvastranslatex5 * 0.0f;
    value15 = value22 + ((canvasa5 * 1.059999942779541f) + value20);
    value17 = value22 + (value17 + (canvasc5 * 1.059999942779541f));
    value16 = value17 * 0.0f;
    value18 = value21 + ((value15 * 5.0f) + value16);
    value20 = value21 * 0.0f;
    value16 = value20 + (value15 + value16);
    value15 = value20 + ((value15 * 0.0f) + value17);
    canvasview{canvas}.settranslatex((value18 + ((value16 * -55.0f) + (value15 * -55.0f))));
    value19 = value19 * 0.0f;
    canvasview{canvas}.setd((value19 + ((value14 * 0.0f) + elapsed)));
    value17 = value18 * 0.0f;
    canvasview{canvas}.setc((value17 + ((value16 * 0.0f) + value15)));
    canvasview{canvas}.setb((value19 + (value14 + (elapsed * 0.0f))));
    canvasview{canvas}.seta((value17 + (value16 + (value15 * 0.0f))));
    if (!(U32(load<U8>(6363752u, 0)) & 1u)) {
        word0 = browserhooks507(6363744u, 432562u, 1506u);
        store<U8>(6363752u, 0, 1u);
    }
    indirect678(load<U32>(6363744u, 0), canvas);
    canvasview{canvas}.settintbits(value13);
    canvasview{canvas}.setmatrixab(load<U64>(frame, 32));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 40));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 48));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 80);
}

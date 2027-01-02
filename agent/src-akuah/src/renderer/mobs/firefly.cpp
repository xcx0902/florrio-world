#include "functions.hpp"

// 世界繪製共用類型：firefly、fireflymagic

// 原函式 7498
void artfirefly(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 word0, word1, word2;
    F64 value22 = 0, value23 = 0, value24 = 0, value25 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 canvasopacity;
    F64 minimum;
    F64 minimum3;
    F64 canvasopacity2;
    F64 minimum4;
    F64 minimum5;
    F64 decimal0;
    F64 minimum2;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 canvastranslatex;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasd;
    F32 canvastranslatex2;
    F32 canvasc2;
    F32 canvastranslatey2;
    F32 canvasd2;
    F32 canvasc3;
    F32 canvastranslatey3;
    F32 canvasb2;
    F32 canvasd3;
    F32 canvastranslatey4;
    F32 canvasd4;
    F32 canvasa3;
    F32 canvasc4;
    F32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, real0;
    F32 canvasa;
    F32 canvasb;
    F32 canvasa2;
    F32 canvasb3;
    U64 value36 = 0, value37 = 0, wide0;
    frame = clientmem::pushframe(176);
    value23 = F64(elapsed);
    store<F64>(body, 16, (load<F64>(body, 16) + value23));
    canvasview{canvas}.savetransform(frame, 152);
    canvasview{canvas}.setlinewidthbits(1088421888u);
    setlinewidth(canvasview{canvas}.id(), 7.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (U32(load<U8>(body, 4)) != 65u) {
        value7 = 85u;
        value16 = 119u;
        value20 = 236u;
        value10 = 236u;
        value17 = 85u;
        value13 = 85u;
        word0 = 249u;
        goto done4;
    }
    value10 = 234u;
    value16 = 249u;
    value20 = 247u;
    value7 = 119u;
    value17 = 234u;
    value13 = 249u;
    word0 = 119u;
done4:;
    value19 = word0;
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done7;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done7:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done6;
    }
    real0 = 1.0f;
done6:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value29 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value28 = canvasc * 0.0f;
    value33 = canvastranslatex + (value29 + value28);
    canvasview{canvas}.settranslatex(value33);
    value26 = canvastranslatex * 0.0f;
    value34 = value26 + (value29 + (elapsed * canvasc));
    canvasview{canvas}.setc(value34);
    value35 = value26 + ((canvasa * elapsed) + value28);
    canvasview{canvas}.seta(value35);
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value29 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value28 = canvasd * 0.0f;
    value31 = canvastranslatey + (value29 + value28);
    canvasview{canvas}.settranslatey(value31);
    value26 = canvastranslatey * 0.0f;
    value30 = value26 + (value29 + (elapsed * canvasd));
    canvasview{canvas}.setd(value30);
    elapsed = value26 + ((canvasb * elapsed) + value28);
    canvasview{canvas}.setb(elapsed);
    if (!entity) {
        value18 = 238u;
        value8 = 238u;
        value11 = 238u;
        value5 = value19;
        value6 = value16;
        goto done9;
    }
    value9 = frame + 104u;
    value14 = entities::entityview{entity}.flash();
    composeflash(value9, value14);
    composeflash(value9, value14);
    value21 = U32(load<U8>(frame, 104));
    value11 = U32(load<U8>(frame, 105));
    value18 = U32(load<U8>(frame, 106));
    value8 = U32(load<U8>(frame, 107));
    composeflash(value9, value14);
    value15 = U32(load<U8>(frame, 104));
    value12 = U32(load<U8>(frame, 105));
    value6 = U32(load<U8>(frame, 106));
    value5 = U32(load<U8>(frame, 107));
    composeflash(value9, value14);
    value14 = entities::entityview{entity}.handle();
    value36 = (U64(((value14 & 32767u) ^ (value14 >> 15)))) * 3432918353ull;
    value36 = (value36 >> (32ull & 63)) ^ value36;
    value37 = (value36 & 127ull) * 72340172838076673ull;
    value9 = U32(value36) >> 7;
    elapsed = 1.0f - (F32((F64(value8) / 255.0)));
    value33 = (elapsed * (F32((F64(value13) / 255.0)))) + (F32((F64(value18) / 255.0)));
    value34 = (elapsed * (F32((F64(value17) / 255.0)))) + (F32((F64(value11) / 255.0)));
    value31 = (elapsed * (F32((F64(value7) / 255.0)))) + (F32((F64(value21) / 255.0)));
    elapsed = 1.0f - (F32((F64(value5) / 255.0)));
    value30 = (elapsed * (F32((F64(value16) / 255.0)))) + (F32((F64(value6) / 255.0)));
    value32 = (elapsed * (F32((F64(value10) / 255.0)))) + (F32((F64(value12) / 255.0)));
    value29 = (elapsed * (F32((F64(value19) / 255.0)))) + (F32((F64(value15) / 255.0)));
    elapsed = (1.0f - (F32((F64(U32(load<U8>(frame, 107))) / 255.0)))) * 0.9333333373069763f;
    value27 = elapsed + (F32((F64(U32(load<U8>(frame, 106))) / 255.0)));
    value28 = elapsed + (F32((F64(U32(load<U8>(frame, 105))) / 255.0)));
    value26 = elapsed + (F32((F64(U32(load<U8>(frame, 104))) / 255.0)));
    value5 = entities::entityview{entity}.registry();
    value12 = load<U32>(value5, 432);
    value8 = load<U32>(value5, 440);
    elapsed = load<F32>(body, 8);
    value6 = load<U32>(value5, 428);
    value7 = 0u;
repeat11:;
    value15 = value8 & value9;
    value36 = (load<U64>((value6 + value15), 0u)) ^ value37;
    value36 = ((value36 ^ 18446744073709551615ull) & (value36 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value36)) {
        do {
            value5 = value12 + ((((U32(U64(__builtin_ctzg(value36, 64))) >> 3) + value15) & value8) << 3);
            if (load<U32>(value5, 0) == value14) goto done12;
            value36 = (value36 - 1ull) & value36;
            wide0 = value36;
        } while (wide0 != 0ull);
    }
    value7 = value7 + 8u;
    value9 = value7 + value15;
    goto repeat11;
done12:;
    word0 = load<U32>(value5, 4);
    value5 = U32(load<U8>(word0, 12));
    value23 = expmone((value23 * -0.021400496636323946));
    value27 = value27 * 255.0f;
    if (U32(value27 < 4294967296.0f) & U32(value27 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value27);
        goto done15;
    }
    word0 = 0u;
done15:;
    value11 = word0;
    value28 = value28 * 255.0f;
    if (U32(value28 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done17;
    }
    word0 = 0u;
done17:;
    value8 = word0;
    value26 = value26 * 255.0f;
    if (U32(value26 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done19;
    }
    word0 = 0u;
done19:;
    value18 = word0;
    value26 = value30 * 255.0f;
    if (U32(value26 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done21;
    }
    word0 = 0u;
done21:;
    value6 = word0;
    value26 = value32 * 255.0f;
    if (U32(value26 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done23;
    }
    word0 = 0u;
done23:;
    value10 = word0;
    value22 = -value23;
    value15 = value5 & 1u;
    value26 = value29 * 255.0f;
    if (U32(value26 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done25;
    }
    word0 = 0u;
done25:;
    value5 = word0;
    value12 = U32(value23 > 0.0);
    value22 = __builtin_wasm_min_f64(value22, 1.0);
    value25 = value15 ? 1.0 : 0.0;
    value24 = F64(elapsed);
    elapsed = value33 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done27;
    }
    word0 = 0u;
done27:;
    value13 = word0;
    value23 = value12 ? 0.0 : value22;
    value22 = value25 - value24;
    elapsed = value34 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done29;
    }
    word0 = 0u;
done29:;
    value17 = word0;
    value22 = value22 * value23;
    value12 = U32(value23 > 0.0);
    elapsed = value31 * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done31;
    }
    word0 = 0u;
done31:;
    value7 = word0;
    value22 = value22 + value24;
    if (!value12) goto done33;
    if (value22 != value24) goto done33;
    value22 = nextfloat(value24, value25);
done33:;
    store<F32>(body, 8, F32(value22));
    value31 = canvasview{canvas}.translatey();
    value30 = canvasview{canvas}.d();
    elapsed = canvasview{canvas}.b();
    value33 = canvasview{canvas}.translatex();
    value34 = canvasview{canvas}.c();
    value35 = canvasview{canvas}.a();
done9:;
    canvasview{canvas}.setdirty(1u);
    value29 = value30 * 0.0f;
    canvasview{canvas}.settranslatey((value31 + ((elapsed * 4.0f) + value29)));
    value27 = value34 * 0.0f;
    canvasview{canvas}.settranslatex((value33 + ((value35 * 4.0f) + value27)));
    value28 = value31 * 0.0f;
    canvasview{canvas}.setd((value28 + ((elapsed * 0.0f) + value30)));
    value26 = value33 * 0.0f;
    canvasview{canvas}.setc((value26 + ((value35 * 0.0f) + value34)));
    canvasview{canvas}.setb((value28 + (elapsed + value29)));
    canvasview{canvas}.seta((value26 + (value35 + value27)));
    store<U8>(frame, 38, value6);
    store<U8>(frame, 146, value6);
    store<U8>(frame, 144, value5);
    store<U8>(frame, 145, value10);
    store<U16>(frame, 36, U32(load<U16>(frame, 144)));
    setfillcolor(canvas, (frame + 36u));
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done34;
    }
    word1 = 0u;
done34:;
    value6 = word1;
    store<U8>(word0, 34, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done36;
    }
    word1 = 0u;
done36:;
    value10 = word1;
    store<U8>(word0, 137, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done38;
    }
    word1 = 0u;
done38:;
    value5 = word1;
    store<U8>(word0, 136, word1);
    store<U8>(frame, 138, value6);
    store<U16>(frame, 32, U32(load<U16>(frame, 136)));
    setstrokecolor(canvas, (frame + 32u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    ellipsepath(canvasview{canvas}.id(), -12.0f, 0.0f, 18.0f, 14.0f, 0.0f);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    store<U8>(frame, 30, value6);
    store<U8>(frame, 129, value10);
    store<U8>(frame, 128, value5);
    store<U8>(frame, 130, value6);
    store<U16>(frame, 28, U32(load<U16>(frame, 128)));
    setfillcolor(canvas, (frame + 28u));
    applytransform(canvas);
    fillrect(canvasview{canvas}.id(), -21.0f, -10.0f, 6.0f, 20.0f);
    canvasopacity = canvasview{canvas}.opacity();
    canvasview{canvas}.savetransform(frame, 104);
    value22 = canvasopacity * 0.5;
    minimum = __builtin_wasm_min_f64(value22, 1.0);
    value22 = U32(value22 < 0.0) ? 0.0 : minimum;
    canvasview{canvas}.setopacity(value22);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex2 = canvasview{canvas}.translatex();
    value27 = canvastranslatex2 * 0.0f;
    elapsed = canvasview{canvas}.a();
    canvasc2 = canvasview{canvas}.c();
    value26 = canvasc2 * 0.0f;
    canvasview{canvas}.seta((value27 + ((elapsed * 1.2999999523162842f) + value26)));
    elapsed = elapsed * 0.0f;
    canvasview{canvas}.setc((value27 + (elapsed + (canvasc2 * 1.2999999523162842f))));
    canvasview{canvas}.settranslatex((canvastranslatex2 + (elapsed + value26)));
    canvastranslatey2 = canvasview{canvas}.translatey();
    value27 = canvastranslatey2 * 0.0f;
    elapsed = canvasview{canvas}.b();
    canvasd2 = canvasview{canvas}.d();
    value26 = canvasd2 * 0.0f;
    canvasview{canvas}.setb((value27 + ((elapsed * 1.2999999523162842f) + value26)));
    elapsed = elapsed * 0.0f;
    canvasview{canvas}.setd((value27 + (elapsed + (canvasd2 * 1.2999999523162842f))));
    canvasview{canvas}.settranslatey((canvastranslatey2 + (elapsed + value26)));
    setopacity(canvasview{canvas}.id(), F32(value22));
    store<U8>(frame, 26, value11);
    store<U8>(frame, 97, value8);
    store<U8>(frame, 96, value18);
    store<U8>(frame, 98, value11);
    store<U16>(frame, 24, U32(load<U16>(frame, 96)));
    setfillcolor(canvas, (frame + 24u));
    store<U8>(frame, 22, value11);
    store<U8>(frame, 89, value8);
    store<U8>(frame, 88, value18);
    store<U8>(frame, 90, value11);
    store<U16>(frame, 20, U32(load<U16>(frame, 88)));
    setstrokecolor(canvas, (frame + 20u));
    value22 = load<F64>(body, 16);
    value30 = load<F32>(body, 8);
    canvasview{canvas}.savetransform(frame, 64);
    canvasview{canvas}.setdirty(1u);
    elapsed = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    canvasc3 = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((elapsed + ((canvasa2 * 0.0f) + (canvasc3 * 0.0f))));
    canvastranslatey3 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    canvasd3 = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((canvastranslatey3 + ((canvasb2 * 0.0f) + (canvasd3 * 0.0f))));
    value23 = trigcosine((value22 * 0.03));
    decimal0 = F64((F32((((trigcosine((value22 * 0.01))) * -0.5) + 0.5))));
    minimum2 = __builtin_wasm_min_f64(F64(value30), 1.0);
    value22 = U32(value30 < 0.0f) ? 0.0 : minimum2;
    value25 = F64((F32(((decimal0 * (1.0 - value22)) + (value22 * (F64((F32(((value23 * -0.5) + 0.5))))))))));
    value23 = value25 * -0.3141592653589793;
    value22 = trigsine(value23);
    elapsed = elapsed * 0.0f;
    value31 = F32(trigcosine(value23));
    value30 = F32(value22);
    canvasview{canvas}.seta((elapsed + ((canvasa2 * value31) + (canvasc3 * value30))));
    canvasview{canvas}.setc((elapsed + ((canvasc3 * value31) - (canvasa2 * value30))));
    elapsed = canvastranslatey3 * 0.0f;
    canvasview{canvas}.setb((elapsed + ((canvasb2 * value31) + (canvasd3 * value30))));
    canvasview{canvas}.setd((elapsed + ((canvasd3 * value31) - (canvasb2 * value30))));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    ellipsepath(canvasview{canvas}.id(), -7.0f, -8.0f, 12.0f, 9.0f, 0.3141592741012573f);
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.restoretransform(frame, 64);
    canvasview{canvas}.setdirty(1u);
    canvastranslatey4 = canvasview{canvas}.translatey();
    canvasb3 = canvasview{canvas}.b();
    canvasd4 = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey((canvastranslatey4 + ((canvasb3 * 0.0f) + (canvasd4 * 0.0f))));
    elapsed = canvasview{canvas}.translatex();
    canvasa3 = canvasview{canvas}.a();
    canvasc4 = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex((elapsed + ((canvasa3 * 0.0f) + (canvasc4 * 0.0f))));
    value23 = value25 * 0.3141592653589793;
    value22 = trigsine(value23);
    value26 = canvastranslatey4 * 0.0f;
    value31 = F32(trigcosine(value23));
    value30 = F32(value22);
    canvasview{canvas}.setd((value26 + ((canvasd4 * value31) - (canvasb3 * value30))));
    elapsed = elapsed * 0.0f;
    canvasview{canvas}.setc((elapsed + ((canvasc4 * value31) - (canvasa3 * value30))));
    canvasview{canvas}.setb((value26 + ((canvasb3 * value31) + (canvasd4 * value30))));
    canvasview{canvas}.seta((elapsed + ((canvasa3 * value31) + (canvasc4 * value30))));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    ellipsepath(canvasview{canvas}.id(), -7.0f, 8.0f, 12.0f, 9.0f, -0.3141592741012573f);
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.restoretransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
    minimum3 = __builtin_wasm_min_f64(canvasopacity, 1.0);
    value22 = U32(canvasopacity < 0.0) ? 0.0 : minimum3;
    canvasview{canvas}.setopacity(value22);
    setopacity(canvasview{canvas}.id(), F32(value22));
    store<U8>(frame, 18, value13);
    store<U8>(frame, 58, value13);
    store<U8>(frame, 56, value7);
    store<U8>(frame, 57, value17);
    store<U16>(frame, 16, U32(load<U16>(frame, 56)));
    setfillcolor(canvas, (frame + 16u));
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done40;
    }
    word1 = 0u;
done40:;
    value9 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done42;
    }
    word1 = 0u;
done42:;
    store<U8>(word0, 49, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done44;
    }
    word1 = 0u;
done44:;
    store<U8>(word0, 48, word1);
    store<U8>(frame, 50, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 48)));
    setstrokecolor(canvas, (frame + 12u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 8.0f, 0.0f, 14.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    if (entity) {
        canvasopacity2 = canvasview{canvas}.opacity();
        value22 = canvasopacity2 * 0.3;
        minimum4 = __builtin_wasm_min_f64(value22, 1.0);
        value22 = U32(value22 < 0.0) ? 0.0 : minimum4;
        canvasview{canvas}.setopacity(value22);
        setopacity(canvasview{canvas}.id(), F32(value22));
        store<U8>(frame, 10, value16);
        store<U8>(frame, 41, value20);
        store<U8>(frame, 40, value19);
        store<U8>(frame, 42, value16);
        store<U16>(frame, 8, U32(load<U16>(frame, 40)));
        setfillcolor(canvas, (frame + 8u));
        beginpath(canvasview{canvas}.id());
        value22 = load<F64>(body, 16);
        applytransform(canvas);
        decimal0 = values453((value22 * 0.005), 6.283185307179586);
        value22 = trigsine(decimal0);
        arcpath(canvasview{canvas}.id(), -12.0f, 0.0f, (F32(((value22 * 15.0) + 35.0))), 0.0f, 6.2831854820251465f, 0u);
        fillpath(canvasview{canvas}.id());
        minimum5 = __builtin_wasm_min_f64(canvasopacity2, 1.0);
        value22 = U32(canvasopacity2 < 0.0) ? 0.0 : minimum5;
        canvasview{canvas}.setopacity(value22);
        setopacity(canvasview{canvas}.id(), F32(value22));
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 152));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 168));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 160));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 176);
}

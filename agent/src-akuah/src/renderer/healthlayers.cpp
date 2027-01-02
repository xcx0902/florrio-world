#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 1554
void drawhealthlayers(U32 canvas, F64 elapsed, U32 state, U32 model) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 canvasopacity;
    F64 canvasopacity2;
    F64 decimal0, decimal1;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    F64 minimum12;
    F64 minimum13;
    F64 minimum14;
    F64 minimum15;
    F64 minimum16;
    F64 minimum17;
    F64 minimum18;
    F64 minimum19;
    F64 minimum20;
    F64 minimum21;
    F64 minimum22;
    F64 minimum23;
    U32 frame = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, word0, word1, word3, word2;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 canvasa;
    F32 canvasc;
    F32 canvasb;
    F32 canvasd;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvasa3;
    F32 canvasc3;
    F32 canvasb3;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value28 = 0;
    F32 canvastranslatex;
    F32 canvastranslatey;
    F32 canvastranslatex2;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvasd2;
    F32 canvastranslatex3;
    F32 canvastranslatey3;
    F32 canvasd3;
    F32 value29 = 0, real0, real1, real2;
    U64 value30 = 0, wide1;
    frame = clientmem::pushframe(128);
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    if (load<U8>(model, 84)) goto done3;
    if (!load<U8>(model, 22)) goto done3;
    value17 = load<F32>(model, 16);
    value18 = load<F32>(model, 8);
    value7 = F64(value18);
    value19 = load<F32>(model, 12);
    canvasopacity = canvasview{canvas}.opacity();
    value4 = 1.0;
    word0 = U32(load<U8>(model, 20)) != 0u;
    value20 = load<F32>(model, 28);
    value6 = F64(U32(word0 & U32(value20 > 0.0f)));
    value5 = F64(load<F32>(state, 20));
    decimal0 = value6 - value5;
    value11 = load<U8>(model, 23);
    value8 = value11 ? 1.0 : 0.2;
    if (!U32(value8 > 0.99999)) {
        decimal1 = ((recordwriters543((1.0 - value8))) * 0.06) * elapsed;
        value4 = -expmone(decimal1);
    }
    minimum = __builtin_wasm_min_f64(value4, 1.0);
    value8 = U32(value4 < 0.0) ? 0.0 : minimum;
    value4 = (decimal0 * value8) + value5;
    if (!U32(value8 > 0.0)) goto done6;
    if (value4 != value5) goto done6;
    value4 = nextfloat(value5, value6);
done6:;
    value21 = F32(value4);
    store<F32>(state, 20, value21);
    if (value21 != 1.0f) {
        value4 = canvasopacity * F64(value21);
        minimum2 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum2;
        canvasview{canvas}.setopacity(value4);
        setopacity(canvasview{canvas}.id(), F32(value4));
        value20 = load<F32>(model, 28);
        value11 = U32(load<U8>(model, 23));
    }
    value5 = F64(load<F32>(state, 24));
    value4 = 1.0;
    value6 = (value11 & 255u) ? 1.0 : 0.2;
    if (!U32(value6 > 0.99999)) {
        decimal0 = ((recordwriters543((1.0 - value6))) * 0.06) * elapsed;
        value4 = -expmone(decimal0);
    }
    real0 = value17 - (value18 * 0.5f);
    value17 = F32((value7 * 0.8));
    value21 = real0 - (value17 * 0.5f);
    value6 = F64(value19) * 0.7;
    value7 = F64(value20);
    minimum3 = __builtin_wasm_min_f64(value4, 1.0);
    value8 = U32(value4 < 0.0) ? 0.0 : minimum3;
    value4 = ((value7 - value5) * value8) + value5;
    if (!U32(value8 > 0.0)) goto done9;
    if (value4 != value5) goto done9;
    value4 = nextfloat(value5, value7);
done9:;
    value21 = value21 + -2.0f;
    value20 = F32(value6);
    value18 = F32(value4);
    store<F32>(state, 24, value18);
    if (load<U8>(model, 22)) {
        word0 = canvas;
        real1 = value17;
        renderer::bars::track(canvas, value17, value20, value21, frame + 28, frame + 88);
        value18 = load<F32>(state, 24);
    }
    canvasopacity2 = canvasview{canvas}.opacity();
    value5 = F64(value18) * 30.0;
    minimum4 = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum4;
    if (value5 != 1.0) {
        value5 = canvasopacity2 * value5;
        minimum5 = __builtin_wasm_min_f64(value5, 1.0);
        value5 = U32(value5 < 0.0) ? 0.0 : minimum5;
        canvasview{canvas}.setopacity(value5);
        setopacity(canvasview{canvas}.id(), F32(value5));
    }
    word0 = canvas;
    value17 = F32((F64(value17) * 0.7));
    value18 = renderer::bars::fill(canvas, value17, value20 * -0.5f, value21, value20, state + 24);
    value17 = value20 * -0.5f;
    renderer::bars::stroke(canvas, frame + 24, frame + 80, 58178, 245);
    minimum6 = __builtin_wasm_min_f64(canvasopacity2, 1.0);
    value4 = U32(canvasopacity2 < 0.0) ? 0.0 : minimum6;
    canvasview{canvas}.setopacity(value4);
    setopacity(canvasview{canvas}.id(), F32(value4));
    minimum7 = __builtin_wasm_min_f64(canvasopacity, 1.0);
    value4 = U32(canvasopacity < 0.0) ? 0.0 : minimum7;
    canvasview{canvas}.setopacity(value4);
    setopacity(canvasview{canvas}.id(), F32(value4));
done3:;
    value20 = load<F32>(state, 12);
    value11 = 0u;
    value21 = load<F32>(model, 0);
    real0 = value21;
    if (!U32(real0 > 0.0f)) goto done12;
    if (load<U8>(model, 21)) goto done13;
    if (value21 < 1.0f) goto done13;
    if (F64(load<F32>(model, 4)) > 0.001) goto done13;
    if (!load<U8>(model, 84)) goto done12;
done13:;
    value11 = U32(U32(load<U8>(model, 20)) != 0u);
done12:;
    value9 = canvasview{canvas}.opacity();
    value6 = F64(value11);
    value4 = 1.0;
    value11 = load<U8>(model, 23);
    value5 = value11 ? 1.0 : 0.2;
    if (!U32(value5 > 0.99999)) {
        decimal0 = ((recordwriters543((1.0 - value5))) * 0.06) * elapsed;
        value4 = -expmone(decimal0);
    }
    value5 = F64(value20);
    minimum8 = __builtin_wasm_min_f64(value4, 1.0);
    value7 = U32(value4 < 0.0) ? 0.0 : minimum8;
    value4 = ((value6 - value5) * value7) + value5;
    if (!U32(value7 > 0.0)) goto done15;
    if (value4 != value5) goto done15;
    value4 = nextfloat(value5, value6);
done15:;
    value20 = F32(value4);
    store<F32>(state, 12, value20);
    if (value20 != 1.0f) {
        value4 = value9 * F64(value20);
        minimum9 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum9;
        canvasview{canvas}.setopacity(value4);
        setopacity(canvasview{canvas}.id(), F32(value4));
        value21 = load<F32>(model, 0);
        value11 = U32(load<U8>(model, 23));
    }
    value4 = 1.0;
    value7 = F64(value21);
    value5 = F64(load<F32>(state, 4));
    decimal0 = value7 - value5;
    value6 = (value11 & 255u) ? 1.0 : 0.2;
    if (!U32(value6 > 0.99999)) {
        decimal1 = ((recordwriters543((1.0 - value6))) * 0.06) * elapsed;
        value4 = -expmone(decimal1);
    }
    minimum10 = __builtin_wasm_min_f64(value4, 1.0);
    value8 = U32(value4 < 0.0) ? 0.0 : minimum10;
    value4 = (decimal0 * value8) + value5;
    if (!U32(value8 > 0.0)) goto done19;
    if (value4 != value5) goto done19;
    value4 = nextfloat(value5, value7);
done19:;
    value20 = F32(value4);
    store<F32>(state, 4, value20);
    value4 = 1.0;
    value8 = F64(load<F32>(model, 4));
    value5 = F64(load<F32>(state, 8));
    decimal0 = value8 - value5;
    if (!U32(value6 > 0.99999)) {
        decimal1 = ((recordwriters543((1.0 - value6))) * 0.06) * elapsed;
        value4 = -expmone(decimal1);
    }
    minimum11 = __builtin_wasm_min_f64(value4, 1.0);
    value6 = U32(value4 < 0.0) ? 0.0 : minimum11;
    value4 = (decimal0 * value6) + value5;
    if (!U32(value6 > 0.0)) goto done22;
    if (value4 != value5) goto done22;
    value4 = nextfloat(value5, value8);
done22:;
    store<F32>(state, 8, F32(value4));
    value11 = load<U8>(model, 23);
    word2 = value11;
    if (word2 ? 1u : U32((F64((value20 - value21))) < 0.001)) {
        value4 = 1.0;
        value5 = F64(load<F32>(state, 0));
        decimal0 = value7 - value5;
        value6 = value11 ? 1.0 : 0.1;
        if (!U32(value6 > 0.99999)) {
            decimal1 = ((recordwriters543((1.0 - value6))) * 0.06) * elapsed;
            value4 = -expmone(decimal1);
        }
        minimum12 = __builtin_wasm_min_f64(value4, 1.0);
        value6 = U32(value4 < 0.0) ? 0.0 : minimum12;
        value4 = (decimal0 * value6) + value5;
        if (!U32(value6 > 0.0)) goto done26;
        if (value4 != value5) goto done26;
        value4 = nextfloat(value5, value7);
    done26:;
        store<F32>(state, 0, F32(value4));
    }
    value21 = load<F32>(model, 16);
    value20 = load<F32>(model, 12);
    word2 = (U32(load<U8>(model, 25)) & 32u) >> 5;
    value5 = word2 ? 1.0 : 0.0;
    value4 = F64(load<F32>(state, 16));
    elapsed = expmone((elapsed * -0.013388613078852581));
    minimum13 = __builtin_wasm_min_f64((-elapsed), 1.0);
    value6 = U32(elapsed > 0.0) ? 0.0 : minimum13;
    elapsed = ((value5 - value4) * value6) + value4;
    if (!U32(value6 > 0.0)) goto done27;
    if (elapsed != value4) goto done27;
    elapsed = nextfloat(value4, value5);
done27:;
    store<F32>(state, 16, F32(elapsed));
    if (load<U8>(model, 22)) {
        word0 = canvas;
        value17 = load<F32>(model, 8);
        renderer::bars::track(canvas, value17, value20, value21, frame + 20, frame + 72);
    }
    elapsed = canvasview{canvas}.opacity();
    value4 = F64(load<F32>(state, 0)) * 30.0;
    minimum14 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum14;
    if (value4 != 1.0) {
        value4 = elapsed * value4;
        minimum15 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum15;
        canvasview{canvas}.setopacity(value4);
        setopacity(canvasview{canvas}.id(), F32(value4));
    }
    word0 = canvas;
    value17 = F32((F64(load<F32>(model, 8)) * 0.6));
    value18 = renderer::bars::fill(canvas, value17, value20 * -0.5f, value21, value20, state);
    value17 = value20 * -0.5f;
    renderer::bars::stroke(canvas, frame + 16, frame + 64, 13533, 52);
    minimum16 = __builtin_wasm_min_f64(elapsed, 1.0);
    elapsed = U32(elapsed < 0.0) ? 0.0 : minimum16;
    canvasview{canvas}.setopacity(elapsed);
    setopacity(canvasview{canvas}.id(), F32(elapsed));
    elapsed = canvasview{canvas}.opacity();
    value4 = F64(load<F32>(state, 4)) * 30.0;
    minimum17 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum17;
    if (value4 != 1.0) {
        value4 = elapsed * value4;
        minimum18 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum18;
        canvasview{canvas}.setopacity(value4);
        setopacity(canvasview{canvas}.id(), F32(value4));
    }
    word0 = canvas;
    value18 = F32((F64(load<F32>(model, 8)) * 0.7));
    value18 = renderer::bars::fill(canvas, value18, value17, value21, value20, state + 4);
    word0 = frame;
    value18 = load<F32>(state, 16);
    value19 = 1.0f - value18;
    value22 = (value18 * 101.0f) + (value19 * 52.0f);
    if (U32(value22 < 4294967296.0f) & U32(value22 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value22);
        goto done31;
    }
    word1 = 0u;
done31:;
    value11 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value22 = (value18 * 255.0f) + (value19 * 221.0f);
    if (U32(value22 < 4294967296.0f) & U32(value22 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value22);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 57, word1);
    word0 = frame;
    value18 = (value18 * 245.0f) + (value19 * 117.0f);
    if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 56, word1);
    store<U8>(frame, 58, value11);
    store<U16>(frame, 12, U32(load<U16>(frame, 56)));
    setstrokecolor(canvas, (frame + 12u));
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    minimum19 = __builtin_wasm_min_f64(elapsed, 1.0);
    elapsed = U32(elapsed < 0.0) ? 0.0 : minimum19;
    canvasview{canvas}.setopacity(elapsed);
    setopacity(canvasview{canvas}.id(), F32(elapsed));
    value4 = F64(load<F32>(state, 8));
    if (value4 > 0.0001) {
        elapsed = canvasview{canvas}.opacity();
        value4 = value4 * 30.0;
        minimum20 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum20;
        if (value4 != 1.0) {
            value4 = elapsed * value4;
            minimum21 = __builtin_wasm_min_f64(value4, 1.0);
            value4 = U32(value4 < 0.0) ? 0.0 : minimum21;
            canvasview{canvas}.setopacity(value4);
            setopacity(canvasview{canvas}.id(), F32(value4));
        }
        word0 = canvas;
        value18 = load<F32>(model, 8) * 0.5f;
        value18 = renderer::bars::fill(canvas, value18, value17, value21, value20, state + 8);
        renderer::bars::stroke(canvas, frame + 8, frame + 48, 65535, 255);
        minimum22 = __builtin_wasm_min_f64(elapsed, 1.0);
        elapsed = U32(elapsed < 0.0) ? 0.0 : minimum22;
        canvasview{canvas}.setopacity(elapsed);
        setopacity(canvasview{canvas}.id(), F32(elapsed));
    }
    if (!(load<U8>(model, 84))) goto branch40;
    store<U32>(frame, 44, state);
    store<U32>(frame, 40, state);
    value11 = load<U8>(model, 44);
    word0 = value11;
    if (word0 == 255u) goto done39;
    store<U32>(frame, 96, (frame + 40u));
    store<U64>(frame, 104, load<U64>(4428416u, 0));
    word0 = frame + 96u;
    word1 = model + 36u;
    word2 = load<U32>(((frame + 104u) + (value11 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (!load<U32>(model, 52)) {
        value11 = state + 96u;
        word0 = !textview{state, 96}.size();
        if (!(!word0)) {
            if (!comparetextbytes(value11, 4601969u, 0u)) goto done41;
        }
        if (load<U8>(state, 80)) {
            store<U8>(state, 80, 0u);
        }
        if (load<U8>(state, 92)) {
            store<U8>(state, 92, 0u);
        }
        if (S32(load<S8>(state, 107)) < 0) {
            store<U32>(state, 100, 0u);
            value11 = load<U32>(state, 96);
            goto done46;
        }
        store<U8>(state, 107, 0u);
    done46:;
        store<U8>(value11, 0, 0u);
        goto done41;
    }
    value11 = state + 76u;
    if (U32(load<U8>(state, 108)) != 31u) goto done49;
    if (U32(load<U8>(state, 109)) != 219u) goto done49;
    if (U32(load<U8>(state, 110)) == 222u) goto done48;
done49:;
    store<U8>(state, 110, U32(load<U8>(442970u, 0)));
    store<U16>(state, 108, U32(load<U16>(442968u, 0)));
    if (load<U8>(state, 80)) {
        store<U8>(state, 80, 0u);
    }
    if (!load<U8>(state, 92)) goto done48;
    store<U8>(state, 92, 0u);
done48:;
    wide1 = load<U64>(model, 48);
    store<U64>(frame, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    strings539(value11, 402439u, frame);
done41:;
    store<U32>(frame, 112, state);
    store<U32>(frame, 108, state);
    store<U32>(frame, 104, state);
    value11 = load<U8>((model + 64u), 0u);
    word0 = value11;
    if (word0 == 255u) goto done39;
    store<U32>(frame, 40, (frame + 104u));
    word0 = frame + 40u;
    word1 = model + 56u;
    word2 = load<U32>(((value11 << 2) + 4428424u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U8>(model, 68);
    if (word0 != U32(load<U8>(state, 156))) goto done52;
    word0 = load<U8>(model, 69);
    if (word0 != U32(load<U8>(state, 157))) goto done52;
    word0 = load<U8>(model, 70);
    if (word0 == U32(load<U8>(state, 158))) goto done51;
done52:;
    store<U16>(state, 156, U32(load<U16>(model, 68)));
    store<U8>(state, 158, U32(load<U8>(model, 70)));
    if (load<U8>(state, 128)) {
        store<U8>(state, 128, 0u);
    }
    if (!load<U8>(state, 140)) goto done51;
    store<U8>(state, 140, 0u);
done51:;
    value12 = state + 28u;
    value11 = 1u;
    if (!load<U8>(model, 32)) {
        real0 = paths389(value12);
        real1 = load<F32>(state, 72);
        value19 = real1 * load<F32>(state, 68);
        value19 = value19 + value19;
        if (__builtin_fabsf(value19) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value19);
            goto done55;
        }
        word1 = 2147483648u;
    done55:;
        value11 = U32((real0 + (F32(S32((word1 << 1))))) >= (value20 + load<F32>(model, 8)));
    }
    real0 = paths389(value12);
    value19 = load<F32>(state, 72);
    value22 = value19 * load<F32>(state, 68);
    value22 = value22 + value22;
    if (__builtin_fabsf(value22) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value22);
        goto done57;
    }
    word1 = 2147483648u;
done57:;
    real1 = value17 + (load<F32>(model, 8) * -0.5f);
    value18 = (value11 & 1u) ? ((real0 + (F32(S32((word1 << 1))))) * -0.5f) : real1;
    value23 = F32((F64(value19) * 1.4));
    value24 = load<F32>(model, 72) + (value21 + (value23 * -0.5f));
    if (load<U8>(model, 80)) {
        if (U32(load<U8>(state, 60)) != 255u) goto done62;
        if (U32(load<U8>(state, 61)) != 231u) goto done62;
        if (U32(load<U8>(state, 62)) == 99u) goto done59;
    done62:;
        store<U16>(state, 60, U32(load<U16>(4429856u, 0)));
        store<U8>(state, 62, U32(load<U8>(4429858u, 0)));
        if (load<U8>(state, 32)) {
            store<U8>(state, 32, 0u);
        }
        value11 = state + 44u;
        word0 = value11;
        if (load<U8>(word0, 0)) goto done60;
        goto done59;
    }
    if (load<U8>(model, 82)) {
        if (U32(load<U8>(state, 60)) != 255u) goto done65;
        if (U32(load<U8>(state, 61)) != 148u) goto done65;
        if (U32(load<U8>(state, 62)) == 201u) goto done59;
    done65:;
        store<U8>(state, 62, U32(load<U8>(442973u, 0)));
        store<U16>(state, 60, U32(load<U16>(442971u, 0)));
        if (load<U8>(state, 32)) {
            store<U8>(state, 32, 0u);
        }
        value11 = state + 44u;
        word0 = value11;
        if (load<U8>(word0, 0)) goto done60;
        goto done59;
    }
    value11 = U32(load<U8>(state, 60));
    if (load<U8>(model, 81)) {
        if (value11 != 31u) goto done68;
        if (U32(load<U8>(state, 61)) != 219u) goto done68;
        if (U32(load<U8>(state, 62)) == 222u) goto done59;
    done68:;
        store<U8>(state, 62, U32(load<U8>(442970u, 0)));
        store<U16>(state, 60, U32(load<U16>(442968u, 0)));
        if (load<U8>(state, 32)) {
            store<U8>(state, 32, 0u);
        }
        value11 = state + 44u;
        word0 = value11;
        if (load<U8>(word0, 0)) goto done60;
        goto done59;
    }
    if (value11 != 255u) goto done70;
    if (U32(load<U8>(state, 61)) != 255u) goto done70;
    if (U32(load<U8>(state, 62)) == 255u) goto done59;
done70:;
    store<U8>(state, 62, 255u);
    store<U16>(state, 60, 65535u);
    if (load<U8>(state, 32)) {
        store<U8>(state, 32, 0u);
    }
    value11 = state + 44u;
    word0 = value11;
    if (!load<U8>(word0, 0)) goto done59;
done60:;
    store<U8>(value11, 0, 0u);
done59:;
    value13 = state + 124u;
    canvasview{canvas}.savetransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    value26 = canvastranslatex * 0.0f;
    canvasa = canvasview{canvas}.a();
    canvasc = canvasview{canvas}.c();
    canvasview{canvas}.seta((value26 + (canvasa + (canvasc * 0.0f))));
    canvasview{canvas}.setc((value26 + (canvasc + (canvasa * 0.0f))));
    value23 = F32((F64(value24) + (F64(value23) * -0.5)));
    canvasview{canvas}.settranslatex((canvastranslatex + ((canvasa * value18) + (canvasc * value23))));
    canvastranslatey = canvasview{canvas}.translatey();
    value25 = canvastranslatey * 0.0f;
    canvasb = canvasview{canvas}.b();
    canvasd = canvasview{canvas}.d();
    canvasview{canvas}.setb((value25 + (canvasb + (canvasd * 0.0f))));
    canvasview{canvas}.setd((value25 + (canvasd + (canvasb * 0.0f))));
    canvasview{canvas}.settranslatey((canvastranslatey + ((canvasb * value18) + (canvasd * value23))));
    paths401(value12, canvas);
    canvasview{canvas}.restoretransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
    if (load<U32>(model, 52)) goto done76;
    real0 = (-__builtin_inff());
    if (!(!load<U8>(model, 83))) {
        if (load<U8>(6244112u, 0)) {
            value11 = load<U32>(6244108u, 0);
            goto done77;
        }
        value11 = localization399(55834957455ull);
        store<U8>(6244112u, 0, 1u);
        store<U32>(6244108u, 0, value11);
    done77:;
        formatlabel((frame + 32u), value11, 0ull, 1u);
        value11 = state + 96u;
        value30 = load<U64>(frame, 32);
        value12 = U32(value30);
        value14 = textview{state, 96}.size(value15);
        word0 = value14;
        value16 = U32((value30 >> (32ull & 63)));
        if (word0 == value16) {
            if (!value14) goto done79;
            word0 = load<U32>(value11, 0);
            if (!(comparebytes((value15 ? word0 : value11), value12, value14))) goto done79;
        }
        if (load<U8>(state, 80)) {
            store<U8>(state, 80, 0u);
        }
        if (load<U8>(state, 92)) {
            store<U8>(state, 92, 0u);
        }
        assigntextbytes(value11, value12, value16);
    done79:;
        if (U32(load<U8>(state, 108)) != 255u) goto done83;
        if (U32(load<U8>(state, 109)) != 231u) goto done83;
        if (U32(load<U8>(state, 110)) == 99u) goto done76;
    done83:;
        store<U8>(state, 110, 99u);
        store<U16>(state, 108, 59391u);
        if (load<U8>(state, 80)) {
            store<U8>(state, 80, 0u);
        }
        if (!load<U8>(state, 92)) goto done76;
        store<U8>(state, 92, 0u);
    done76:;
        if (load<U8>(model, 32)) goto done74;
        value17 = value17 + (load<F32>(model, 8) * -0.5f);
        real0 = value17;
        value12 = state + 76u;
        real1 = paths389(value12);
        value18 = load<F32>(state, 120);
        value23 = value18 * load<F32>(state, 116);
        value23 = value23 + value23;
        if (__builtin_fabsf(value23) < 2147483648.0f) {
            word2 = __builtin_wasm_trunc_s_i32_f32(value23);
            goto done85;
        }
        word2 = 2147483648u;
    done85:;
        if ((real0 + (real1 + (F32(S32((word2 << 1)))))) > -1.0f) {
            real0 = (-1.0f);
            real1 = paths389(value12);
            value18 = load<F32>(state, 120);
            value19 = value18 * load<F32>(state, 116);
            value19 = value19 + value19;
            if (__builtin_fabsf(value19) < 2147483648.0f) {
                word2 = __builtin_wasm_trunc_s_i32_f32(value19);
                goto done88;
            }
            word2 = 2147483648u;
        done88:;
            value17 = real0 - (real1 + (F32(S32((word2 << 1)))));
        }
        value25 = load<F32>(model, 76);
        value26 = load<F32>(state, 72);
        canvasview{canvas}.savetransform(frame, 104);
        canvasview{canvas}.setdirty(1u);
        canvastranslatex2 = canvasview{canvas}.translatex();
        value23 = canvastranslatex2 * 0.0f;
        canvasa2 = canvasview{canvas}.a();
        canvasc2 = canvasview{canvas}.c();
        canvasview{canvas}.seta((value23 + (canvasa2 + (canvasc2 * 0.0f))));
        canvasview{canvas}.setc((value23 + (canvasc2 + (canvasa2 * 0.0f))));
        canvastranslatey2 = canvasview{canvas}.translatey();
        value29 = canvastranslatey2 * 0.0f;
        canvasb2 = canvasview{canvas}.b();
        canvasd2 = canvasview{canvas}.d();
        canvasview{canvas}.setb((value29 + (canvasb2 + (canvasd2 * 0.0f))));
        canvasview{canvas}.setd((value29 + (canvasd2 + (canvasb2 * 0.0f))));
        value18 = F32(((F64((value25 + (value21 + ((F32((F64(value26) * 1.4))) * 0.5f))))) + ((F64((F32((F64(value18) * 1.4))))) * -0.5)));
        canvasview{canvas}.settranslatex((canvastranslatex2 + ((canvasa2 * value17) + (canvasc2 * value18))));
        canvasview{canvas}.settranslatey((canvastranslatey2 + ((canvasb2 * value17) + (canvasd2 * value18))));
        paths401(value12, canvas);
        canvasview{canvas}.restoretransform(frame, 104);
        canvasview{canvas}.setdirty(1u);
        real0 = value17;
        real1 = paths389(value12);
        real2 = load<F32>(state, 120);
        value19 = real2 * load<F32>(state, 116);
        value19 = value19 + value19;
        if (__builtin_fabsf(value19) < 2147483648.0f) {
            word2 = __builtin_wasm_trunc_s_i32_f32(value19);
            goto done90;
        }
        word2 = 2147483648u;
    done90:;
        real0 = (real0 + (real1 + (F32(S32((word2 << 1)))))) + 1.0f;
    }
    value17 = real0;
    if (!(!load<U8>(model, 32))) {
    done74:;
        real0 = paths389(value13);
        value18 = load<F32>(state, 168);
        value17 = value18 * load<F32>(state, 164);
        value17 = value17 + value17;
        if (__builtin_fabsf(value17) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value17);
            goto done92;
        }
        word1 = 2147483648u;
    done92:;
        real0 = (real0 + (F32(S32((word1 << 1))))) * -0.5f;
        goto done72;
    }
    real0 = value17;
    real1 = (value20 * 0.5f) + (load<F32>(model, 8) * 0.5f);
    real2 = paths389(value13);
    value18 = load<F32>(state, 168);
    value22 = value18 * load<F32>(state, 164);
    value22 = value22 + value22;
    if (__builtin_fabsf(value22) < 2147483648.0f) {
        word3 = __builtin_wasm_trunc_s_i32_f32(value22);
        goto done94;
    }
    word3 = 2147483648u;
done94:;
    value20 = real1 - (real2 + (F32(S32((word3 << 1)))));
    real0 = U32(value17 > value20) ? real0 : value20;
done72:;
    value20 = real0;
    value24 = load<F32>(model, 76);
    value25 = load<F32>(state, 72);
    canvasview{canvas}.savetransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex3 = canvasview{canvas}.translatex();
    value22 = canvastranslatex3 * 0.0f;
    canvasa3 = canvasview{canvas}.a();
    canvasc3 = canvasview{canvas}.c();
    canvasview{canvas}.seta((value22 + (canvasa3 + (canvasc3 * 0.0f))));
    canvasview{canvas}.setc((value22 + (canvasc3 + (canvasa3 * 0.0f))));
    canvastranslatey3 = canvasview{canvas}.translatey();
    value28 = canvastranslatey3 * 0.0f;
    canvasb3 = canvasview{canvas}.b();
    canvasd3 = canvasview{canvas}.d();
    canvasview{canvas}.setb((value28 + (canvasb3 + (canvasd3 * 0.0f))));
    canvasview{canvas}.setd((value28 + (canvasd3 + (canvasb3 * 0.0f))));
    value21 = F32(((F64((value24 + (value21 + ((F32((F64(value25) * 1.4))) * 0.5f))))) + ((F64((F32((F64(value18) * 1.4))))) * -0.5)));
    canvasview{canvas}.settranslatex((canvastranslatex3 + ((canvasa3 * value20) + (canvasc3 * value21))));
    canvasview{canvas}.settranslatey((canvastranslatey3 + ((canvasb3 * value20) + (canvasd3 * value21))));
    paths401(value13, canvas);
    canvasview{canvas}.restoretransform(frame, 104);
    canvasview{canvas}.setdirty(1u);
branch40:;
    minimum23 = __builtin_wasm_min_f64(value9, 1.0);
    elapsed = U32(value9 < 0.0) ? 0.0 : minimum23;
    canvasview{canvas}.setopacity(elapsed);
    setopacity(canvasview{canvas}.id(), F32(elapsed));
    clientmem::popframe(frame, 128);
    return;
done39:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"

// 世界繪製共用類型：eggant、fireantegg、termiteegg

// 原函式 7453
void artinsecteggs(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2;
    F64 value9 = 0;
    F32 value10 = 0, value11 = 0, value14 = 0;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 canvastranslatex;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvasd2;
    F32 canvastranslatex2;
    F32 value17 = 0, value19 = 0;
    F32 canvasa;
    F32 canvasc;
    F32 canvasa2;
    F32 canvasc2;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    canvasview{canvas}.savetransform(value4, 40);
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
    word2 = U32(load<U8>(body, 4)) == 41u;
    value5 = word2 ? 4294967249u : 4294967280u;
    if (entity) {
        composeflash((value4 + 32u), entities::entityview{entity}.flash());
        value7 = U32(load<U8>(value4, 33));
        value6 = U32(load<U8>(value4, 34));
        body = U32(load<U8>(value4, 32));
        value8 = U32(load<U8>(value4, 35));
        word0 = entities::entityview{entity}.radius();
        elapsed = entities::radiusview{word0}.target();
        canvastranslatey = canvasview{canvas}.translatey();
        canvasb = canvasview{canvas}.b();
        value11 = canvasb * 0.0f;
        canvasd = canvasview{canvas}.d();
        value14 = canvasd * 0.0f;
        canvasview{canvas}.settranslatey((canvastranslatey + (value11 + value14)));
        canvastranslatex = canvasview{canvas}.translatex();
        canvasa = canvasview{canvas}.a();
        value17 = canvasa * 0.0f;
        canvasc = canvasview{canvas}.c();
        value19 = canvasc * 0.0f;
        canvasview{canvas}.settranslatex((canvastranslatex + (value17 + value19)));
        value10 = canvastranslatey * 0.0f;
        canvasview{canvas}.setd((value10 + (value11 + (elapsed * canvasd))));
        value11 = canvastranslatex * 0.0f;
        canvasview{canvas}.setc((value11 + (value17 + (elapsed * canvasc))));
        canvasview{canvas}.setb((value10 + ((canvasb * elapsed) + value14)));
        canvasview{canvas}.seta((value11 + ((canvasa * elapsed) + value19)));
        elapsed = 1.0f - (F32((F64(value8) / 255.0)));
        value10 = (elapsed + (F32((F64(body) / 255.0)))) * 255.0f;
        if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value10);
            goto done6;
        }
        word0 = 0u;
    done6:;
        body = word0;
        value10 = ((elapsed * 0.7215686440467834f) + (F32((F64(value6) / 255.0)))) * 255.0f;
        if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value10);
            goto done8;
        }
        word0 = 0u;
    done8:;
        entity = word0;
        elapsed = ((elapsed * (F32(((F64((value5 & 255u))) / 255.0)))) + (F32((F64(value7) / 255.0)))) * 255.0f;
        if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            value5 = U32(__builtin_wasm_trunc_u_i32_f32(elapsed));
            goto done4;
        }
        value5 = 0u;
        goto done4;
    }
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    elapsed = reinterpret_cast<F32(*)(U32)>(word1)(body);
    canvastranslatey2 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    value11 = canvasb2 * 0.0f;
    canvasd2 = canvasview{canvas}.d();
    value14 = canvasd2 * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey2 + (value11 + value14)));
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    value17 = canvasa2 * 0.0f;
    canvasc2 = canvasview{canvas}.c();
    value19 = canvasc2 * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex2 + (value17 + value19)));
    value10 = canvastranslatey2 * 0.0f;
    canvasview{canvas}.setd((value10 + (value11 + (elapsed * canvasd2))));
    value11 = canvastranslatex2 * 0.0f;
    canvasview{canvas}.setc((value11 + (value17 + (elapsed * canvasc2))));
    canvasview{canvas}.setb((value10 + ((canvasb2 * elapsed) + value14)));
    canvasview{canvas}.seta((value11 + ((canvasa2 * elapsed) + value19)));
    entity = 184u;
    body = 255u;
done4:;
    canvasview{canvas}.setdirty(1u);
    word0 = value4;
    value9 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done11;
    }
    word1 = 0u;
done11:;
    value6 = word1;
    store<U8>(word0, 14, word1);
    word0 = value4;
    value9 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done13;
    }
    word1 = 0u;
done13:;
    store<U8>(word0, 24, word1);
    word0 = value4;
    value9 = (__builtin_sqrt(((F64((value5 & 255u))) / 255.0))) * 0.8999999985098839;
    value9 = values379(((value9 * value9) * 255.0));
    if (U32(value9 < 4294967296.0) & U32(value9 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value9);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 25, word1);
    store<U8>(value4, 26, value6);
    store<U16>(value4, 12, U32(load<U16>(value4, 24)));
    setfillcolor(canvas, (value4 + 12u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 1.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(value4, 10, entity);
    store<U8>(value4, 17, value5);
    store<U8>(value4, 16, body);
    store<U8>(value4, 18, entity);
    store<U16>(value4, 8, U32(load<U16>(value4, 16)));
    setfillcolor(canvas, (value4 + 8u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 0.800000011920929f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    canvasview{canvas}.restoretransform(value4, 40);
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(value4, 64);
}

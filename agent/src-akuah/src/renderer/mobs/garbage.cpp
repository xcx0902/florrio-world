#include "functions.hpp"

// 世界繪製共用類型：garbage

// 原函式 7665
void artgarbage(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, real0;
    U32 frame = 0, value15 = 0, value16 = 0, word0, word2;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(32);
    canvasview{canvas}.savetransform(frame, 8);
    value16 = canvasview{canvas}.tintbits();
    if (entity) {
        value15 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value15}.interpolating()) {
            real0 = entities::radiusview{value15}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value15}.target();
        elapsed = entities::radiusview{value15}.start();
        decimal1 = (time_ms - entities::radiusview{value15}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    const F32 canvastranslatex = canvasview{canvas}.translatex();
    const F32 canvasa = canvasview{canvas}.a();
    value8 = canvasa * 0.0f;
    const F32 canvasc = canvasview{canvas}.c();
    value5 = canvasc * 0.0f;
    value6 = canvastranslatex + (value8 + value5);
    canvasview{canvas}.settranslatex(value6);
    value7 = canvastranslatex * 0.0f;
    value10 = value7 + (value8 + (elapsed * canvasc));
    canvasview{canvas}.setc(value10);
    value9 = value7 + ((canvasa * elapsed) + value5);
    canvasview{canvas}.seta(value9);
    const F32 canvastranslatey = canvasview{canvas}.translatey();
    const F32 canvasb = canvasview{canvas}.b();
    value7 = canvasb * 0.0f;
    const F32 canvasd = canvasview{canvas}.d();
    value12 = canvasd * 0.0f;
    value8 = canvastranslatey + (value7 + value12);
    canvasview{canvas}.settranslatey(value8);
    value13 = canvastranslatey * 0.0f;
    value4 = value13 + (value7 + (elapsed * canvasd));
    canvasview{canvas}.setd(value4);
    elapsed = value13 + ((canvasb * elapsed) + value12);
    canvasview{canvas}.setb(elapsed);
    if (entity) {
        composeflash(frame, entities::entityview{entity}.flash());
        canvasview{canvas}.settintbits(load<U32>(frame, 0));
        value8 = canvasview{canvas}.translatey();
        value4 = canvasview{canvas}.d();
        value6 = canvasview{canvas}.translatex();
        value10 = canvasview{canvas}.c();
        value9 = canvasview{canvas}.a();
        elapsed = canvasview{canvas}.b();
    }
    canvasview{canvas}.setdirty(1u);
    value5 = elapsed * 0.0f;
    value7 = value4 * 0.0f;
    value11 = value8 + (value5 + value7);
    value8 = value8 * 0.0f;
    value7 = value8 + ((elapsed * 1.7999999523162842f) + value7);
    value12 = value7 * 0.0f;
    elapsed = value8 + (value5 + (value4 * 1.7999999523162842f));
    value4 = value11 + (value12 + (elapsed * -5.0f));
    value5 = value11 * 0.0f;
    value8 = value5 + (value7 + (elapsed * 0.0f));
    elapsed = value5 + (value12 + elapsed);
    canvasview{canvas}.settranslatey((value4 + ((value8 * -55.0f) + (elapsed * -55.0f))));
    value5 = value9 * 0.0f;
    value7 = value10 * 0.0f;
    value11 = value6 + (value5 + value7);
    value6 = value6 * 0.0f;
    value9 = value6 + ((value9 * 1.7999999523162842f) + value7);
    value7 = value9 * 0.0f;
    value6 = value6 + (value5 + (value10 * 1.7999999523162842f));
    value5 = value11 + (value7 + (value6 * -5.0f));
    value11 = value11 * 0.0f;
    value10 = value11 + (value9 + (value6 * 0.0f));
    value6 = value11 + (value7 + value6);
    canvasview{canvas}.settranslatex((value5 + ((value10 * -55.0f) + (value6 * -55.0f))));
    value9 = value4 * 0.0f;
    canvasview{canvas}.setd((value9 + ((value8 * 0.0f) + elapsed)));
    value4 = value5 * 0.0f;
    canvasview{canvas}.setc((value4 + ((value10 * 0.0f) + value6)));
    canvasview{canvas}.setb((value9 + (value8 + (elapsed * 0.0f))));
    canvasview{canvas}.seta((value4 + (value10 + (value6 * 0.0f))));
    if (!(U32(load<U8>(6363764u, 0)) & 1u)) {
        word0 = browserhooks507(6363756u, 431674u, 887u);
        store<U8>(6363764u, 0, 1u);
    }
    indirect678(load<U32>(6363756u, 0), canvas);
    canvasview{canvas}.settintbits(value16);
    canvasview{canvas}.setmatrixab(load<U64>(frame, 8));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 16));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 24));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 32);
}

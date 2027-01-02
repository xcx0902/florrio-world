#include "functions.hpp"

// 世界繪製共用類型：dummy

// 原函式 7476
void artdummy(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word1;
    U32 word2;
    F32 value8 = 0, value9 = 0, value11 = 0, value13 = 0;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 value16 = 0, value18 = 0, real0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(240);
    savecanvas(canvasview{canvas}.id());
    value6 = copymemory(((frame + 48u) | 4u), canvas, 184u);
    store<U16>(frame, 24, 0u);
    store<U32>(frame, 36, 0u);
    store<U32>(frame, 12, 1103626240u);
    store<U64>(frame, 16, 0ull);
    store<U8>(frame, 40, 1u);
    store<U64>(frame, 28, 8589934592ull);
    store<F32>(frame, 8, elapsed);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done3:;
        elapsed = real0;
        word1 = load<U32>(body, 0);
        word1 = load<U32>(word1, 48);
        value8 = reinterpret_cast<F32(*)(U32)>(word1)(body);
        canvasview{canvas}.setdirty(1u);
        canvastranslatey = canvasview{canvas}.translatey();
        canvasb = canvasview{canvas}.b();
        value11 = canvasb * 0.0f;
        canvasd = canvasview{canvas}.d();
        value13 = canvasd * 0.0f;
        canvasview{canvas}.settranslatey((canvastranslatey + (value11 + value13)));
        canvastranslatex = canvasview{canvas}.translatex();
        canvasa = canvasview{canvas}.a();
        value16 = canvasa * 0.0f;
        canvasc = canvasview{canvas}.c();
        value18 = canvasc * 0.0f;
        canvasview{canvas}.settranslatex((canvastranslatex + (value16 + value18)));
        value9 = canvastranslatey * 0.0f;
        elapsed = elapsed / value8;
        canvasview{canvas}.setd((value9 + (value11 + (canvasd * elapsed))));
        value8 = canvastranslatex * 0.0f;
        canvasview{canvas}.setc((value8 + (value16 + (elapsed * canvasc))));
        canvasview{canvas}.setb((value9 + ((canvasb * elapsed) + value13)));
        canvasview{canvas}.seta((value8 + ((canvasa * elapsed) + value18)));
        value5 = entities::entityview{entity}.flash();
        word1 = load<U32>(entity, 64);
        word1 = !load<U8>(word1, 12);
        word2 = load<U32>(entity, 96);
        entity = load<U8>(word2, 12);
        value7 = entity << 1;
        store<U8>(frame, 21, (((word1 | (value7 & 2u)) | (value7 & 4u)) | ((entity << 2) & 16u)));
        composeflash(frame, value5);
        store<U32>(frame, 22, load<U32>(frame, 0));
    }
    paths616(canvas, (body + 8u), (frame + 8u));
    body = copymemory(canvas, value6, 178u);
    beginpath(load<U32>(body, 228));
    restorecanvas(load<U32>(body, 228));
    clientmem::popframe(frame, 240);
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 世界繪製共用類型：titan

// 原函式 7502
void arttitan(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word2;
    F64 value8 = 0, value9 = 0, decimal2;
    F64 time_ms;
    F64 maximum;
    F32 value10 = 0, value11 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvasb;
    F32 canvasd;
    F32 value16 = 0, real1;
    frame = clientmem::pushframe(112);
    canvasview{canvas}.savetransform(frame, 88);
    value5 = frame + 64u;
    store<U16>(value5, 0, 0u);
    store<U32>(frame, 60, 0u);
    store<U32>(frame, 76, 0u);
    store<U8>(frame, 80, 1u);
    if (entity) {
        worldlayers855((frame + 8u), load<U32>(entity, 68), F64(elapsed));
        store<U8>(frame, 80, U32(load<U8>(frame, 40)));
        store<U64>(frame, 72, load<U64>(frame, 32));
        store<U64>(value5, 0, load<U64>(frame, 24));
        store<U64>(frame, 56, load<U64>(frame, 16));
        store<U64>(frame, 48, load<U64>(frame, 8));
        store<F32>(frame, 48, elapsed);
        word0 = frame;
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real1 = entities::radiusview{value5}.target();
            goto done4;
        }
        time_ms = clockms();
        real1 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal2 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal2, 0.0);
        real1 = F32((((F64((real1 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done4:;
        store<F32>(word0, 52, (real1 * entities::radiusview{value5}.scale()));
        value5 = entities::entityview{entity}.pose();
        value7 = value5;
        word0 = value7;
        if (!entities::poseview{value5}.ready()) {
            mathusers452(value5);
            value7 = entities::entityview{entity}.pose();
            value6 = U32(!entities::poseview{value7}.ready());
        }
        value8 = entities::poseview{value5}.worldangle();
        store<U32>(frame, 56, (load<U32>(frame, 56) | 1u));
        store<U32>(frame, 72, 6u);
        store<F32>(frame, 68, F32(value8));
        if (value6) {
            mathusers452(value7);
        }
        value8 = entities::poseview{value7}.worldangle();
        canvasview{canvas}.setdirty(1u);
        canvastranslatex = canvasview{canvas}.translatex();
        canvasa = canvasview{canvas}.a();
        canvasc = canvasview{canvas}.c();
        canvasview{canvas}.settranslatex((canvastranslatex + ((canvasa * 0.0f) + (canvasc * 0.0f))));
        elapsed = canvasview{canvas}.translatey();
        canvasb = canvasview{canvas}.b();
        canvasd = canvasview{canvas}.d();
        canvasview{canvas}.settranslatey((elapsed + ((canvasb * 0.0f) + (canvasd * 0.0f))));
        value8 = F64((-F32(value8)));
        value9 = trigsine(value8);
        value16 = elapsed * 0.0f;
        elapsed = F32(trigcosine(value8));
        value11 = F32(value9);
        canvasview{canvas}.setd((value16 + ((canvasd * elapsed) - (canvasb * value11))));
        value10 = canvastranslatex * 0.0f;
        canvasview{canvas}.setc((value10 + ((canvasc * elapsed) - (canvasa * value11))));
        canvasview{canvas}.setb((value16 + ((canvasb * elapsed) + (canvasd * value11))));
        canvasview{canvas}.seta((value10 + ((canvasa * elapsed) + (canvasc * value11))));
        goto done2;
    }
    store<F32>(frame, 48, elapsed);
    word2 = load<U32>(body, 0);
    word2 = load<U32>(word2, 48);
    store<F32>(frame, 52, reinterpret_cast<F32(*)(U32)>(word2)(body));
    store<U64>(frame, 68, 26835156992ull);
    store<U32>(frame, 56, 1u);
done2:;
    paths616(canvas, (body + 16u), (frame + 48u));
    canvasview{canvas}.restoretransform(frame, 88);
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 112);
}

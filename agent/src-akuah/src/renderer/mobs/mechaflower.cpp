#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 世界繪製共用類型：mechaflower

// 原函式 7512
void artmechaflower(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, word0, word1;
    F64 value7 = 0, value8 = 0, decimal2;
    F64 time_ms;
    F64 maximum;
    F32 value9 = 0, value10 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvasb;
    F32 canvasd;
    F32 value15 = 0, real1;
    frame = clientmem::pushframe(112);
    canvasview{canvas}.savetransform(frame, 88);
    value5 = frame + 64u;
    store<U16>(value5, 0, 0u);
    store<U32>(frame, 60, 0u);
    store<U32>(frame, 76, 0u);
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
        if (entities::poseview{value5}.ready()) {
            value7 = entities::poseview{value5}.worldangle();
            store<U8>(frame, 80, 0u);
            store<U32>(frame, 72, 7u);
            store<F32>(frame, 68, F32(value7));
            goto done6;
        }
        mathusers452(value5);
        entity = entities::entityview{entity}.pose();
        value6 = U32(entities::poseview{entity}.ready());
        value7 = entities::poseview{value5}.worldangle();
        store<U8>(frame, 80, 0u);
        store<F32>(frame, 68, F32(value7));
        store<U32>(frame, 72, 7u);
        if (!value6) {
            mathusers452(entity);
        }
        value5 = entity;
    done6:;
        value7 = entities::poseview{value5}.worldangle();
        canvasview{canvas}.setdirty(1u);
        canvastranslatex = canvasview{canvas}.translatex();
        canvasa = canvasview{canvas}.a();
        canvasc = canvasview{canvas}.c();
        canvasview{canvas}.settranslatex((canvastranslatex + ((canvasa * 0.0f) + (canvasc * 0.0f))));
        elapsed = canvasview{canvas}.translatey();
        canvasb = canvasview{canvas}.b();
        canvasd = canvasview{canvas}.d();
        canvasview{canvas}.settranslatey((elapsed + ((canvasb * 0.0f) + (canvasd * 0.0f))));
        value7 = F64(F32(value7));
        value8 = trigcosine(value7);
        value15 = elapsed * 0.0f;
        elapsed = F32(trigsine(value7));
        value10 = F32(value8);
        canvasview{canvas}.setd((value15 + ((canvasb * elapsed) + (canvasd * value10))));
        value9 = canvastranslatex * 0.0f;
        canvasview{canvas}.setc((value9 + ((canvasa * elapsed) + (canvasc * value10))));
        canvasview{canvas}.setb((value15 + ((canvasb * value10) - (canvasd * elapsed))));
        canvasview{canvas}.seta((value9 + ((canvasa * value10) - (canvasc * elapsed))));
        goto done2;
    }
    store<F32>(frame, 48, elapsed);
    store<U32>(frame, 56, 1u);
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    elapsed = reinterpret_cast<F32(*)(U32)>(word1)(body);
    store<U8>(frame, 80, 0u);
    store<F32>(frame, 52, elapsed);
    store<U64>(frame, 68, 31130124288ull);
done2:;
    paths616(canvas, (body + 16u), (frame + 48u));
    canvasview{canvas}.restoretransform(frame, 88);
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 112);
}

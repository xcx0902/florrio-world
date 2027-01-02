#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 世界繪製共用類型：holeant、fireantburrow、termitemound

// 原函式 7449
void artinsectnests(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, word0, word1, word3;
    F64 decimal2;
    F64 time_ms;
    F64 maximum;
    F32 real1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, canvas);
    word0 = frame;
    if (!entity) {
        elapsed = 1.0f;
        word1 = 0u;
        goto done2;
    }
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
    word3 = load<U32>(body, 0);
    word3 = load<U32>(word3, 48);
    elapsed = real1 / reinterpret_cast<F32(*)(U32)>(word3)(body);
    word1 = entities::entityview{entity}.flash();
done2:;
    store<U32>(word0, 8, word1);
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
    store<U32>(frame, 4, (frame + 12u));
    store<U32>(frame, 0, (frame + 8u));
    body = load<U8>(body, 4);
    if (body == 24u) {
        canvas = 7019264u;
        entity = 11873536u;
        word0 = 9708800u;
        goto done8;
    }
    if (body == 49u) {
        canvas = 6315304u;
        entity = 10722627u;
        word0 = 8749107u;
        goto done8;
    }
    canvas = 7032576u;
    entity = 11896064u;
    word0 = 9727232u;
done8:;
    body = word0;
    worldlayers1602(frame, entity, (elapsed * 45.0f));
    worldlayers1602(frame, body, (elapsed * 30.0f));
    worldlayers1602(frame, canvas, (elapsed * 15.0f));
    clientmem::popframe(frame, 16);
}

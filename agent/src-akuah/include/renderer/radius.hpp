#pragma once
#include "functions.hpp"

namespace renderer {
inline F32 currentradius(U32 radius) {
    F32 value;
    if (!entities::radiusview{radius}.interpolating()) {
        value = entities::radiusview{radius}.target();
    } else {
        const F64 now = clockms();
        const F32 target = entities::radiusview{radius}.target();
        const F32 start = entities::radiusview{radius}.start();
        const F64 delta = F64(target - start);
        const F64 t = (now - entities::radiusview{radius}.starttime()) / 120.0;
        const F64 weight = __builtin_wasm_min_f64(__builtin_wasm_max_f64(t, 0.0), 1.0);
        value = F32(delta * weight + F64(start));
    }
    return value;
}

inline F32 scaledradius(U32 radius) {
    const F32 value = currentradius(radius);
    return value * entities::radiusview{radius}.scale();
}

}

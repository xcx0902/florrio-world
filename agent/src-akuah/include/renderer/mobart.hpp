#pragma once
#include "renderer/surface.hpp"
#include "renderer/radius.hpp"

namespace renderer {
struct mobart {
    U32 body, entity;

    INLINE F32 nominalradius() const {
        const U32 methods = load<U32>(body, 0);
        const U32 measure = load<U32>(methods, 48);
        return reinterpret_cast<F32(*)(U32)>(measure)(body);
    }
    INLINE F32 scale() const {
        if (!entity) return 1.0f;
        const F32 radius = currentradius(entities::entityview{entity}.radius());
        return radius / nominalradius();
    }

    INLINE void flash(U32 dest) const {
        composeflash(dest, entities::entityview{entity}.flash());
    }
};

INLINE rgb tintcolor(U32 flash, rgb base) {
    const F32 weight = 1.0f - rgb::unit(load<U8>(flash, 3));
    const U8 blue = rgb::mix(rgb::unit(base.blue), weight, load<U8>(flash, 2));
    const U8 green = rgb::mix(rgb::unit(base.green), weight, load<U8>(flash, 1));
    const U8 red = rgb::mix(rgb::unit(base.red), weight, load<U8>(flash, 0));
    return {red, green, blue};
}
}

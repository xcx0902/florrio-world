#pragma once
#include "entities/registry.hpp"

namespace feedback {
constexpr U32 flashstride = 16;

inline void recordfollowedhit(U32 registry, U32 entity, U32 feedback, U32 event) {
    if (!load<U32>(registry, 576)) return;
    const U32 view = load<U32>(load<U32>(registry, 584), 0);
    if (!view || load<U32>(view, 12) != entity) return;
    store<F64>(feedback, 56, clockms());
    if (!load<U8>(feedback, 64)) store<U8>(feedback, 64, 1);
    const F64 fraction = F64(load<U8>(event, 4)) / 255.0;
    store<F32>(feedback, 72, F32(fraction + F64(load<F32>(feedback, 72))));
}

inline void copysample(U32 dst, U32 src, bool reversed) {
    const U32 first = reversed ? 8u : 0u, second = first ^ 8u;
    store<U64>(dst, first, load<U64>(src, first));
    store<U64>(dst, second, load<U64>(src, second));
}

inline U32 growflashes(U32 style, U32 capacity, U32 count) {
    U32 next = capacity ? capacity * 2 : 4;
    while (next < count + 1) next *= 2;
    const U32 old = entities::flashview{style}.entries();
    const U32 entries = allocblock(next * flashstride);
    U32 i = 0;
    for (; i < (count & ~3u); i += 4) {
        for (U32 lane = 0; lane < 4; ++lane) {
            const U32 off = (i + lane) * flashstride;
            copysample(entries + off, old + off, lane != 0);
        }
    }
    for (; i < count; ++i) copysample(entries + i * flashstride, old + i * flashstride, false);
    freeblock(old);
    entities::flashview{style}.setentries(entries);
    entities::flashview{style}.setcapacity(next);
    return entries;
}

// 此處只顯示受擊回饋，不扣除生命值。
inline void receivehit(U32 context, U32 event) {
    const U32 owner = load<U32>(context, 1388);
    const U32 handle = load<U32>(event, 0);
    if (handle <= entities::slotmask) return;
    const U32 registry = load<U32>(owner, 0);
    const U32 entity = entities::findslot(registry, handle);
    if (!entity) return;
    recordfollowedhit(registry, entity, owner + 24936, event);
    const U32 style = entities::entityview{entity}.flash();
    if (!style) return;
    const F64 amount = F64(load<U8>(event, 4)) / 255.0;
    const F32 value = F32(powerof(amount, 0.2));
    const F32 strength = value < 0.1f ? 0.1f : __builtin_wasm_min_f32(value, 1.0f);
    const F64 timestamp = clockms();
    const U32 capacity = entities::flashview{style}.capacity(), count = entities::flashview{style}.count();
    const U32 entries = capacity >= count + 1 ? entities::flashview{style}.entries() : growflashes(style, capacity, count);
    const U32 entry = entries + count * flashstride;
    store<F32>(entry, 8, strength);
    store<F64>(entry, 0, timestamp);
    entities::flashview{style}.setcount(count + 1);
}
}

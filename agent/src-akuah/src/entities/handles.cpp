#include "entities/registry.hpp"

namespace entities {
inline U32 resolvelink(U32 links, U32 index) {
    if (!(load<U8>(links, 204 + index) & 1)) return 0;
    const U32 handle = load<U32>(links, 12 + 4 * index);
    if (handle <= slotmask) return 0;
    const U32 registry = load<U32>(load<U32>(links, 0), 0);
    const U32 entity = findslot(registry, handle);
    return entity ? load<U32>(entity, 68) : 0;
}
}

// 原函式 2403
U32 matchescomponent(U32 links, U32 component) {
    // 找不到連結時，仍可與空元件相符。
    for (U32 i = 0; i < 4; ++i)
        if (entities::resolvelink(links, i) == component) return 1;
    return 0;
}

// 原函式 1298
void foldlinks(U32 target, U32 entity) {
    if (entity) store<U32>(target, 916, entities::foldedhandle(entities::entityview{entity}.handle()));
}

// 原函式 803
U32 resolveparent(U32 component) {
    for (;;) {
        const U32 owner = load<U32>(component, 0);
        if (!(entities::entityview{owner}.parentflags() & 4)) break;
        const U32 parent = entities::entityview{owner}.parent();
        if (!parent) break;
        component = entities::entityview{parent}.pose();
    }
    const U32 entity = load<U32>(component, 20);
    if (!entity || !(load<U8>(entity, 58) & 4)) return 0;
    const U32 handle = entities::entityview{entity}.handle();
    const U32 hash = entities::handlehash(handle);
    const U32 registry = entities::entityview{entity}.registry();
    const U32 entries = load<U32>(registry, 500);
    const U32 mask = load<U32>(registry, 508);
    const U32 tags = load<U32>(registry, 496);
    // 旗標成立時，對應紀錄應已存在。
    for (U32 pos = hash >> 7, step = 0;; pos += (step += 8)) {
        pos &= mask;
        U64 candidates = entities::matchingtags(load<U64>(tags + pos, 0), hash);
        while (candidates) {
            const U32 lane = __builtin_ctzll(candidates) >> 3;
            const U32 entry = entries + 8 * ((pos + lane) & mask);
            if (load<U32>(entry, 0) == handle) return load<U32>(entry, 4);
            candidates &= candidates - 1;
        }
    }
}

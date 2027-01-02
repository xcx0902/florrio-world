#pragma once
#include "functions.hpp"

namespace entities {
constexpr U32 slotmask = 0x7fff;
constexpr U32 pagebase = 1504, slotbytes = 408;

// 低 15 位元包含 6 位元頁碼和 9 位元索引，高位元為世代。
inline U32 findslot(U32 registry, U32 handle) {
    if (handle <= slotmask) return 0;
    const U32 page = load<U32>(registry + ((handle >> 9) & 63) * 4, pagebase);
    if (!page) return 0;
    const U32 entity = page + (handle & 511) * slotbytes;
    if ((handle ^ entities::entityview{entity}.handle()) > slotmask) return 0;
    return entity;
}

inline U32 foldedhandle(U32 handle) { return (handle & slotmask) ^ (handle >> 15); }
inline U32 handlehash(U32 handle) {
    const U64 mixed = U64(foldedhandle(handle)) * 3432918353ull;
    return U32(mixed ^ (mixed >> 32));
}

inline U64 matchingtags(U64 tags, U32 hash) {
    constexpr U64 ones = 0x0101010101010101ull;
    const U64 delta = tags ^ ((hash & 127u) * ones);
    return ~delta & (delta - ones) & 0x8080808080808080ull;
}
}

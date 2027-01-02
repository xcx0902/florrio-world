#pragma once
#include "renderer/icon.hpp"

namespace renderer {
constexpr U32 petallist = 5989544;
inline void attachpetal(U32 icon, U32 flags) {
    const U32 link = icon + 32;
    store<U8>(icon, 16, 0);
    store<U32>(link, 0, petallist);
    store<U32>(link, 8, 0);
    const U32 tail = load<U32>(petallist, 8);
    store<U32>(link, 4, tail);
    store<U8>(icon, 28, 1);
    store<U32>(petallist, 0, load<U32>(petallist, 0) + 1);
    store<U8>(icon, 20, 0);
    store<U8>(icon, 12, 0);
    store<U64>(icon, 4, 0xbf800000ull);
    store<U8>(icon, 1, flags & 1);
    store<U32>(icon, 24, renderer::invalid);
    store<U8>(icon, 0, (~flags >> 1) & 1);
    if (!load<U32>(petallist, 4)) store<U32>(petallist, 4, link);
    if (tail) store<U32>(tail, 8, link);
    store<U32>(petallist, 8, link);
}

inline void releasepetal(U32 icon) {
    browserhooks398(icon + 244);
    const U32 child = load<U32>(icon, 208);
    store<U32>(icon, 208, 0);
    if (child) {
        const U32 slot = load<U32>(load<U32>(child, 0), 4);
        reinterpret_cast<void(*)(U32)>(slot)(child);
    }
    renderer::releasetext(icon + 176);
    renderer::releasetext(icon + 124);
    renderer::releasetext(icon + 64);
    const U32 link = icon + 32;
    const U32 list = load<U32>(link, 0);
    if (!list) return;
    store<U32>(list, 0, load<U32>(list, 0) - 1);
    U32 next = load<U32>(link, 8);
    const U32 previous = load<U32>(link, 4);
    if (previous) {
        store<U32>(previous, 8, next);
        next = load<U32>(link, 8);
    } else store<U32>(list, 4, next);
    store<U32>(next ? next + 4 : list + 8, 0, previous);
}

inline void initpetalstyle(U32 icon) {
    // 文字樣式、擁有權旗標與選用的子紀錄。
    store<U8>(icon, 60, 0u);
    store<U8>(icon, 52, 0u);
    store<U8>(icon, 48, 0u);
    store<U8>(icon, 120, 0u);
    store<U8>(icon, 112, 0u);
    store<U8>(icon, 108, 0u);
    store<U64>(icon, 84, 4719772410523796111ull);
    store<U16>(icon, 80, 0u);
    store<U32>(icon, 76, 16777215u);
    store<U8>(icon, 64, 0u);
    store<U16>(icon, 124, 30770u);
    store<U8>(icon, 160, 0u);
    store<U8>(icon, 164, 0u);
    store<U8>(icon, 172, 0u);
    store<U32>(icon, 136, 16777215u);
    store<U16>(icon, 140, 0u);
    store<U64>(icon, 144, 4719772410523796111ull);
    store<U8>(icon, 75, 0u);
    store<U8>(icon, 44, 0u);
    store<U8>(icon, 135, 2u);
    store<U8>(icon, 104, 0u);
    store<U32>(icon, 100, 0u);
    store<U64>(icon, 92, 4294967296ull);
    store<U8>(icon, 126, 0u);
    store<U8>(icon, 156, 0u);
    store<U8>(icon, 187, 0u);
    store<U32>(icon, 152, 0u);
    store<U8>(icon, 240, 0u);
    store<U32>(icon, 236, 0u);
    store<U64>(icon, 196, 4719772410523796111ull);
    store<U16>(icon, 192, 0u);
    store<U32>(icon, 188, 16777215u);
    store<U8>(icon, 176, 0u);
    store<U64>(icon, 224, 0ull);
    store<U8>(icon, 232, 0u);
    store<U64>(icon, 252, 0ull);
    store<U64>(icon, 260, 0ull);
    store<U64>(icon, 265, 0ull);
    store<U16>(icon, 212, 0u);
    store<U64>(icon, 216, 0ull);
    store<U64>(icon, 244, 0ull);
    store<U64>(icon, 204, 0ull);
}

inline void initmobstyle(U32 icon) {
    store<U8>(icon, 36, 0u);
    store<U8>(icon, 28, 0u);
    store<U8>(icon, 24, 0u);
    store<U64>(icon, 60, 4710765211269055119ull);
    store<U16>(icon, 56, 0u);
    store<U32>(icon, 52, 16777215u);
    store<U16>(icon, 40, 30770u);
    store<U8>(icon, 51, 2u);
    store<U8>(icon, 20, 0u);
    store<U64>(icon, 12, 4294967296ull);
    store<U8>(icon, 8, 0u);
}
}

#pragma once
#include "functions.hpp"

namespace uitext {
struct caption { U32 offset, length, cache; };

// 快取命中時保留暫存值，偏移以原介面的堆疊位置為準。
__attribute__((always_inline)) inline U32 lookup(caption key, U32& missresult) {
    if (load<U8>(key.cache, 4)) return load<U32>(key.cache, 0);
    missresult = localization399((U64(key.length) << 32) | key.offset);
    store<U8>(key.cache, 4, 1);
    store<U32>(key.cache, 0, missresult);
    return missresult;
}

__attribute__((always_inline)) inline void format(U32 view, caption key, U32& missresult) {
    formatlabel(view, lookup(key, missresult), 0, 1);
}

struct labellayout {
    caption caption;
    U32 view, destination, colors, whitecopy, blackcopy;
    F32 fontsize;
};

__attribute__((always_inline)) inline U32 makelabel(U32 frame, labellayout layout, U32& missresult) {
    const U32 view = frame + layout.view;
    format(view, layout.caption, missresult);
    const U32 black = frame + layout.colors, white = black + 4;
    store<U8>(white, 2, 255);
    store<U8>(black, 2, 0);
    store<U8>(frame + layout.whitecopy, 2, 255);
    store<U16>(frame + layout.blackcopy, 0, 0);
    store<U8>(frame + layout.blackcopy, 2, 0);
    store<U16>(frame + layout.whitecopy, 0, 65535);
    store<U16>(white, 0, 65535);
    store<U16>(black, 0, 0);
    const U32 bytes = load<U32>(view, 0);
    const U32 length = load<U32>(view, 4);
    return browserhooks402(frame + layout.destination, bytes, length, layout.fontsize,
                   white, __builtin_bit_cast(F32, 1039516303u), black);
}
}

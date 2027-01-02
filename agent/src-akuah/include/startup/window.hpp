#pragma once
#include "functions.hpp"

namespace startup {
constexpr U32 videodevice = 6568176, allocations = clientstate::allocations::address;
using windowhook = void(*)(U32, U32);

inline U32 firstdisplay(U32 frame) {
    const U32 device = load<U32>(videodevice, 0);
    if (!device) sdlerror(399562, 0);
    const S32 count = device ? S32(load<U32>(device, 372)) : 0;
    for (S32 index = 0; index < count; ++index) {
        const U32 current = load<U32>(videodevice, 0);
        if (!current) { sdlerror(399562, 0); continue; }
        const U32 size = load<U32>(current, 372);
        if (S32(size) > index) return load<U32>(current, 376) + index * 72u;
        store<U32>(frame, 96, size - 1);
        sdlerror(401236, frame + 96);
    }
    store<U8>(frame, 202, 0);
    store<U16>(frame, 200, 26985);
    store<U32>(frame, 0, 378372);
    store<U32>(frame, 4, 365291);
    browserint(4641858, frame + 200, frame);
    return 0;
}

inline U32 hint(U32 key, U32 value, U32 list) {
    for (U32 p = list; p; p = load<U32>(p, 16)) {
        if (comparetext(key, load<U32>(p, 0))) continue;
        if (value && load<U32>(p, 8) != 2) break;
        return load<U32>(p, 4);
    }
    return value;
}

inline bool disabled(U32 value) {
    if (!value) return false;
    const U8 first = load<U8>(value, 0);
    return first && first != 48 && recordreaders522(value, 394568);
}

inline U32 windowflags() {
    const U32 value = readenv(414473);
    const U32 list = load<U32>(6564616, 0);
    disabled(hint(414473, value, list));
    return disabled(hint(417591, readenv(417591), list)) ? 8 : 8200;
}

inline void centerwindow(U32 window, U32 frame, U32 width, U32 height) {
    const U32 index = displayindex(window);
    const U32 device = load<U32>(videodevice, 0);
    const U32 target = S32(index) < 0 ? 0 : load<U32>(device, 376) + index * 72;
    const S32 count = S32(load<U32>(device, 372));
    U32 display = 0;
    if (count > 0) {
        const U32 list = load<U32>(device, 376);
        for (S32 i = 0; i < count; ++i) {
            if (list + i * 72u == target) { display = i; break; }
        }
    }
    displaybounds(display, frame + 200);
    const U32 left = load<U32>(frame, 200);
    const U32 x = left + sdiv<S32>(load<U32>(frame, 208) - width, 2u);
    store<U32>(window, 16, x);
    const U32 top = load<U32>(frame, 204);
    const U32 y = top + sdiv<S32>(load<U32>(frame, 212) - height, 2u);
    store<U32>(window, 20, y);
    store<U32>(window + 64, 0, y);
    store<U32>(window, 60, x);
}

inline bool validwindow(U32 device, U32 window) {
    if (!device) sdlerror(399562, 0);
    else if (load<U32>(window, 0) != device + 388) sdlerror(365336, 0);
    else return true;
    return false;
}

inline void settitle(U32 window) {
    if (!validwindow(load<U32>(videodevice, 0), window)) return;
    const U32 previous = load<U32>(window, 8);
    if (previous == 381629) return;
    if (previous) {
        reinterpret_cast<void(*)(U32)>(clientstate::freehook::get())(previous);
        store<U32>(allocations, 0, load<U32>(allocations, 0) - 1);
    }
    const U32 title = reinterpret_cast<U32(*)(U32)>(clientstate::allocatehook::get())(9);
    if (title) {
        store<U32>(allocations, 0, load<U32>(allocations, 0) + 1);
        store<U8>(title, 8, load<U8>(381637, 0));
        store<U64>(title, 0, load<U64>(381629, 0));
    }
    store<U32>(window, 8, title);
    const U32 device = load<U32>(videodevice, 0);
    if (const U32 update = load<U32>(device, 44)) reinterpret_cast<windowhook>(update)(device, window);
}

inline void showwindow(U32 window, U32 frame) {
    U32 device = load<U32>(videodevice, 0);
    if (const U32 hook = load<U32>(device, 344)) {
        const U32 state = load<U32>(6563568, 0);
        const U32 mask = state ? load<U32>(state, 0) : 0;
        reinterpret_cast<windowhook>(hook)(window, (mask & 3) != 3);
        device = load<U32>(videodevice, 0);
    }
    if (!validwindow(device, window)) return;
    U32 flags = load<U32>(window, 48);
    if (flags & 4) return;
    if (const U32 show = load<U32>(device, 84)) {
        reinterpret_cast<windowhook>(show)(device, window);
        flags = load<U32>(window, 48);
        if (flags & 4) return;
    }
    flags = (flags & ~76u) | 4;
    store<U32>(window, 48, flags);
    if ((flags & 5) == 5) indirect699(window, 1);
    const U32 filter = load<U32>(6563512, 0);
    if (filter && (load<U8>(filter, 0) & 1)) return;
    store<U64>(frame, 216, 0ull);
    store<U8>(frame, 212, 1);
    store<U32>(frame, 200, 512);
    store<U32>(frame, 208, load<U32>(window, 4));
    pushevent(frame + 200);
}

inline U32 openwindow(U32 frame, U32 width, U32 height) {
    if (!load<U32>(videodevice, 0) && S32(initsdl(32)) < 0) return 0;
    if (S32(width) < 1) width = 1;
    if (S32(height) < 1) height = 1;
    if (width > 16384 || height > 16384) { sdlerror(423641, 0); return 0; }
    const U32 flags = windowflags();
    const auto allocate = reinterpret_cast<U32(*)(U32, U32)>(load<U32>(4611648, 0));
    const U32 window = allocate(1, 176);
    if (!window) { sdlerror(363739, 0); return 0; }
    store<U32>(allocations, 0, load<U32>(allocations, 0) + 1);
    U32 device = load<U32>(videodevice, 0);
    store<U32>(window, 0, device + 388);
    const U32 id = load<U32>(device, 392);
    store<U32>(device, 392, id + 1);
    store<U32>(window, 28, height);
    store<U32>(window, 24, width);
    store<U64>(window, 16, 2305561534773788672ull);
    store<U32>(window, 4, id);
    centerwindow(window, frame, width, height);
    store<U64>(window, 96, 4575657222473777152ull);
    store<U32>(window, 52, flags);
    store<U32>(window, 48, flags);
    store<U64>(window, 68, load<U64>(window, 24));

    // 先掛進視窗串列，建立失敗時由 SDL 一併移除。
    device = load<U32>(videodevice, 0);
    const U32 head = load<U32>(device, 380);
    store<U32>(window, 124, 0);
    store<U32>(window, 172, head);
    store<U32>(window, 56, displayindex(window));
    device = load<U32>(videodevice, 0);
    if (const U32 next = load<U32>(device, 380)) store<U32>(next, 168, window);
    store<U32>(device, 380, window);
    const U32 create = load<U32>(device, 36);
    if (create && S32(reinterpret_cast<U32(*)(U32, U32)>(create)(device, window)) < 0) {
        destroywindow(window);
        return 0;
    }
    const U32 state = load<U32>(window, 48);
    if (state & 64) store<U32>(window, 48, state & ~64u);
    settitle(window);
    showwindow(window, frame);
    const U32 current = load<U32>(window, 48);
    indirect699(window, !(current & 64) && (current & 5) == 5);
    return window;
}
}

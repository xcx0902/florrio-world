#pragma once
#include "startup/arguments.hpp"
#include "startup/window.hpp"
#include "startup/canvas.hpp"

namespace startup {
inline U32 browsercheck(U32 script, U32 scratch) {
    store<U32>(scratch, 0, 0);
    return browserint(script, 303300, scratch);
}

inline bool initvideo(U32 frame) {
    if (!load<U8>(4643869, 0)) store<U8>(4643869, 0, 1);
    U32 name;
    if (load<U8>(5716228, 0)) {
        name = load<U32>(5716224, 0);
    } else {
        name = browsercheck(4625081, frame + 192);
        store<U8>(5716228, 0, 1);
        store<U32>(5716224, 0, name);
    }
    if (comparetext(name, 381629) && comparetext(name, 381638) && comparetext(name, 369759)) return false;
    strings1923(414902);
    if (initsdl(16928)) {
        store<U32>(frame, 176, load<U32>(6568000, 0) ? 6568004 : 4601969);
        recordwriters1921(427701, frame + 176);
        stop();
    }
    return !browsercheck(4625128, frame + 160) && !browsercheck(4625180, frame + 144)
        && !browsercheck(4625289, frame + 128) && !browsercheck(4625345, frame + 112);
}

inline void initclock(U32 frame) {
    if (!load<U8>(4648928, 0)) {
        U32 mode;
        if (load<U8>(4648913, 0)) mode = load<U8>(4648912, 0);
        else {
            mode = browsercheck(4614215, frame + 80) != 0;
            store<U8>(4648913, 0, 1);
            store<U8>(4648912, 0, mode);
        }
        const F64 now = browserdouble(mode ? 4614279 : 4614309, 4601969, 0);
        store<U8>(4648928, 0, 1);
        store<F64>(4648920, 0, now);
    }
    printline(399603);
    store<F64>(5716216, 0, clockms());
}

inline void createapp(U32 frame, U32 display) {
    const U32 height = load<U32>(display, 24);
    const U32 width = load<U32>(display, 20);
    initclock(frame);
    checkargs();
    const U32 app = newblock(40);
    store<U64>(app, 0, 0ull);
    store<U8>(app, 20, 0);
    store<U32>(app, 16, 1065353216);
    store<U64>(app, 7, 0ull);
    store<U8>(app, 36, 0);
    store<U32>(6245128, 0, app);
    const U32 window = openwindow(frame, width, height);
    store<U32>(app, 4, window);
    setupcanvas(app, frame);
}

inline void freestring(U32 value) {
    textview{value}.release();
}

inline U64 stringview(U32 value) {
    const U32 size = load<U32>(value, 4);
    const U8 tag = load<U8>(value, 11);
    const U32 ptr = load<U32>(value, 0);
    return (U64(tag >= 128 ? size : tag) << 32) | (tag >= 128 ? ptr : value);
}

inline void applysetting(U32 tmp, U32 base, U64 key) {
    if (load<U8>(base, 104)) {
        if (load<U8>(base, 100)) freestring(base + 88);
        store<U8>(base, 104, 0);
        browserint(4625892, 4601969, 0);
    }
    const U64 value = stringview(tmp);
    const U32 size = load<U32>(base, 56);
    const U32 fallback = load<U32>(base, 44);
    const U8 tag = load<U8>(base, 63);
    const bool custom = (tag >= 128 ? size : tag) != 0;
    const U8 other = load<U8>(base, 51);
    const U8 selected = custom ? tag : other;
    const U32 length = selected >= 128 ? (custom ? size : fallback) : selected;
    const U32 text = base + (custom ? 52 : 40);
    const U32 ptr = load<U32>(text, 0);
    owners2249(key, value, (U64(length) << 32) | (selected >= 128 ? ptr : text));
}

inline void loadsettings(U32 frame) {
    const U32 first = frame + 200, second = frame + 256;
    strings2250(first, 4655656);
    if (load<U8>(first, 12)) applysetting(first, 4655656, 30065169707ull);
    else {
        strings2250(second, 4655764);
        if (load<U8>(second, 12)) {
            applysetting(second, 4655764, 30065170583ull);
            if (load<U8>(second, 12)) freestring(second);
        }
    }
    if (load<U8>(first, 12)) freestring(first);
}

// 同一系列的怪物沿用根類型的資料，最後才公布筆數。
inline void initmobs() {
    if (load<U8>(5736305, 0)) return;
    for (U32 kind = 1; kind <= 84; ++kind) {
        const U32 mob = mobdefinition(kind);
        U32 root = mob;
        while (const U32 parent = load<U8>(root, 163)) root = mobdefinition(parent);
        if (root == mob) continue;
        store<U8>(mob, 8, 0);
        const U32 count = load<U8>(root, 8);
        for (U32 i = 0; i < count; ++i) {
            const U32 offset = 16 + 16 * i;
            const U32 lane = (i - count) & 3;
            const U32 first = i >= (count & 3) && (lane == 1 || lane == 2) ? 8 : 0;
            store<U64>(mob + offset, first, load<U64>(root + offset, first));
            store<U64>(mob + offset, first ^ 8, load<U64>(root + offset, first ^ 8));
        }
        store<U8>(mob, 8, count ? load<U8>(root, 8) : 0);
    }
    store<U8>(5736305, 0, 1);
}

inline void copycallback(U32 src, U32 dst) {
    const U32 table = load<U32>(src, 0);
    reinterpret_cast<void(*)(U32, U32)>(load<U32>(table, 12))(src, dst);
}

inline void releasecallback(U32 callback, U32 local) {
    if (!callback) return;
    const U32 table = load<U32>(callback, 0);
    reinterpret_cast<void(*)(U32)>(load<U32>(table, callback == local ? 16 : 20))(callback);
}

inline void installcallbacks(U32 frame) {
    constexpr U32 saved = 4649520, active = 4649536;
    const U32 handler = frame + 200, scratch = frame + 256;
    store<U32>(handler, 0, 4553960);
    U32 previous;
    if (load<U32>(active, 0) == saved) {
        store<U32>(scratch, 0, 4553960);
        store<U32>(handler, 16, 0);
        copycallback(saved, handler);
        const U32 old = load<U32>(active, 0);
        releasecallback(old, old);
        store<U32>(active, 0, 0);
        store<U32>(handler, 16, handler);
        copycallback(scratch, saved);
        releasecallback(scratch, scratch);
        store<U32>(active, 0, saved);
        previous = load<U32>(handler, 16);
    } else {
        store<U32>(saved, 0, 4553960);
        previous = load<U32>(active, 0);
        store<U32>(active, 0, saved);
        store<U32>(handler, 16, previous);
    }
    releasecallback(previous, handler);
    store<U32>(handler, 0, 4553996);
    store<U32>(handler, 16, handler);
    indirect570(handler, 4649544);
    releasecallback(load<U32>(handler, 16), handler);
}

inline void initworld(U32 frame) {
    recordwriters839();
    strings610(frame + 200, 375713);
    bool first = load<U8>(frame, 212), found = first;
    if (!first) {
        strings610(frame + 256, 372422);
        found = load<U8>(frame, 268);
        if (found) freestring(frame + 256);
        first = load<U8>(frame, 212);
    }
    if (first) freestring(frame + 200);
    if (found) browserhooks732(416718);
    browserint(4615066, 4601969, 0);
    printline(381629);
    browsercheck(4615153, frame + 16);
    if (load<U8>(5440332, 0)) return;
    recordwriters1415();
    store<U8>(5440332, 0, 1);
    fillmemory(5440336, 0, 1888);
    store<U32>(5440336, 0, 4423572);
    initregistry(5440344);
    store<U64>(5442176, 0, 0ull);
    store<U32>(5440336, 0, 4423648);
    store<U64>(5442104, 0, 0ull);
    store<U64>(5442112, 0, 0ull);
    store<U64>(5442120, 0, 0ull);
    store<U64>(5442128, 0, 0ull);
    store<U8>(5442216, 0, 0);
    store<U8>(5442208, 0, 0);
    store<U8>(5442200, 0, 0);
    store<U8>(5442192, 0, 0);
    store<U32>(5442184, 0, 0);
    store<U8>(5442168, 0, 0);
    store<U8>(5442160, 0, 0);
    store<U32>(5442152, 0, 0);
    store<U8>(5442148, 0, 0);
    store<U8>(5442140, 0, 0);
    store<U16>(5442136, 0, 0);
}
}

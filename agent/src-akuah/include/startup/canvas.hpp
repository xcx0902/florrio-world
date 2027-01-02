#pragma once
#include "functions.hpp"

namespace startup {
// 暫存畫布和網頁畫布的欄位相同，初始化順序略有不同。
inline F64 initcanvas(U32 canvas, bool temporary) {
    if (temporary) {
        store<U64>(canvas, 60, 1065353216ull);
        store<U8>(canvas, 56, 0);
        store<U32>(canvas, 52, 0);
        store<U8>(canvas, 48, 1);
        store<U64>(canvas, 24, 1065353216ull);
        store<U64>(canvas, 16, 0ull);
        store<U64>(canvas, 8, 4575657221408423936ull);
        store<U64>(canvas, 0, 1065353216ull);
        store<U64>(canvas, 104, 1065353216ull);
        store<U64>(canvas, 80, 1065353216ull);
        store<U16>(canvas, 76, 0);
        store<U32>(canvas, 72, 1092616192);
        store<U64>(canvas, 40, 0ull);
        store<U64>(canvas, 32, 4575657221408423936ull);
        store<U16>(canvas, 68, 0);
        store<U64>(canvas, 112, 4575657221408423936ull);
        store<U64>(canvas, 96, 0ull);
        store<U64>(canvas, 88, 4575657221408423936ull);
        store<U64>(canvas, 128, 0ull);
        store<U64>(canvas, 120, 0ull);
        store<U32>(canvas, 184, 3212836864);
        store<U64>(canvas, 136, 18446744073709551615ull);
        store<U64>(canvas, 196, 0ull);
        store<U16>(canvas, 188, 256);
        store<U8>(canvas, 192, 0);
    } else {
        store<U64>(canvas, 60, 1065353216ull);
        store<U8>(canvas, 56, 0);
        store<U32>(canvas, 52, 0);
        store<U8>(canvas, 48, 1);
        store<U64>(canvas, 40, 0ull);
        store<U64>(canvas, 32, 4575657221408423936ull);
        store<U64>(canvas, 24, 1065353216ull);
        store<U64>(canvas, 16, 0ull);
        store<U64>(canvas, 8, 4575657221408423936ull);
        store<U64>(canvas, 0, 1065353216ull);
        store<U16>(canvas, 68, 0);
        store<U64>(canvas, 112, 4575657221408423936ull);
        store<U64>(canvas, 104, 1065353216ull);
        store<U64>(canvas, 96, 0ull);
        store<U64>(canvas, 88, 4575657221408423936ull);
        store<U64>(canvas, 80, 1065353216ull);
        store<U16>(canvas, 76, 0);
        store<U32>(canvas, 72, 1092616192);
        store<U64>(canvas, 128, 0ull);
        store<U64>(canvas, 120, 0ull);
        store<U64>(canvas, 136, 18446744073709551615ull);
        store<U64>(canvas, 196, 0ull);
        store<U8>(canvas, 192, 0);
        store<U8>(canvas, 188, 0);
        store<U32>(canvas, 184, 3212836864);
    }
    store<U8>(canvas, 177, 0);
    store<U64>(canvas, 168, 4607182418800017408ull);
    store<U32>(canvas, 160, 0);
    store<U8>(canvas, 156, 0);
    store<U8>(canvas, 148, 0);
    store<U8>(canvas, 144, 0);
    return clockms();
}

inline U32 webcanvas(bool overlay) {
    const U32 canvas = newblock(232);
    const U32 handle = opencanvas(overlay ? 364674 : 376168, overlay);
    const F64 now = initcanvas(canvas, false);
    store<U32>(canvas, 228, handle);
    store<U32>(canvas, 224, 1);
    store<U64>(canvas, 216, 1ull << 32);
    store<F64>(canvas, 208, now);
    store<U8>(canvas, 189, overlay);
    registercanvas(canvas);
    return canvas;
}

inline void detachcanvas(U32 canvas, bool reuse = false) {
    constexpr U32 head = 4648936, count = 4648932;
    const U32 handle = load<U32>(canvas, 228);
    if (handle != ~0u) {
        const U32 prev = load<U32>(canvas, 200);
        U32 next;
        if (prev) {
            store<U32>(prev, 196, load<U32>(canvas, 196));
            next = load<U32>(canvas, 196);
        } else if (load<U32>(head, 0) == canvas) {
            next = load<U32>(canvas, 196);
            store<U32>(head, 0, next);
            if (!reuse) next = load<U32>(canvas, 196);
        } else next = load<U32>(canvas, 196);
        if (next) store<U32>(next, 200, prev);
        store<U64>(canvas, 196, 0);
        releasecanvasid(handle);
        store<U32>(canvas, 228, ~0u);
        store<U32>(count, 0, load<U32>(count, 0) - 1);
    }
    if (load<U32>(canvas, 196) || load<U32>(canvas, 200) || load<U32>(head, 0) == canvas) stop();
}

inline void setupcanvas(U32 app, U32 frame) {
    const U32 mode = load<U32>(app, 0);
    if (mode == 1 || mode == 2) {
        initappcanvas(app);
        if (mode == 1) return;
        store<U32>(frame, 64, 0);
        browserint(4615688, 303300, frame + 64);
        const U32 overlay = webcanvas(true);
        const U32 old = load<U32>(app, 8);
        store<U32>(app, 8, overlay);
        if (old) { detachcanvas(old); freeblock(old); }
        return;
    }
    if (mode) return;
    U32 canvas = newblock(232);
    const F64 now = initcanvas(canvas, true);
    store<U64>(canvas, 224, 0xffffffff00000001ull);
    store<U64>(canvas, 216, 1ull << 32);
    store<F64>(canvas, 208, now);
    const U32 old = load<U32>(app, 8);
    store<U32>(app, 8, canvas);
    if (old) {
        detachcanvas(old);
        freeblock(old);
        canvas = load<U32>(app, 8);
    }
    const U32 source = webcanvas(false);
    if (source != canvas) {
        detachcanvas(canvas);
        movecanvas(canvas, source);
    }
    detachcanvas(source, true);
    freeblock(source);
    store<U32>(4649508, 0, canvas);
}
}

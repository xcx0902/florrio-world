#pragma once
#include "functions.hpp"

namespace renderer {
constexpr U32 activehead = 4648936, activecount = 4648932;
constexpr U32 invalid = 0xffffffffu;
constexpr U32 canvasoffset = 16, iconoffset = 248;

inline void detach(U32 canvas) {
    const U32 id = load<U32>(canvas, 228);
    if (id == invalid) return;
    const U32 previous = load<U32>(canvas, 200);
    if (previous) store<U32>(previous, 196, load<U32>(canvas, 196));
    else if (load<U32>(activehead, 0) == canvas) store<U32>(activehead, 0, load<U32>(canvas, 196));
    const U32 next = load<U32>(canvas, 196);
    if (next) store<U32>(next, 200, previous);
    store<U64>(canvas, 196, 0);
    releasecanvasid(id);
    store<U32>(canvas, 228, invalid);
    store<U32>(activecount, 0, load<U32>(activecount, 0) - 1);
}

inline void savetransform(U32 dest, U32 canvas) {
    canvasview{canvas}.savetransform(dest, 0);
}

inline void translateicon(U32 canvas, F32 inset) {
    // 保留乘零項，維持帶符號的零與非數值傳遞。
    const F32 y = load<F32>(canvas, 20);
    const F32 b = load<F32>(canvas, 4), d = load<F32>(canvas, 12);
    store<F32>(canvas, 20, y + (b * inset + d * inset));
    store<F32>(canvas, 12, y * 0.0f + (d + b * 0.0f));
    store<U8>(canvas, 48, 1);
    const F32 x = load<F32>(canvas, 16);
    const F32 a = load<F32>(canvas, 0), c = load<F32>(canvas, 8);
    store<F32>(canvas, 16, x + (a * inset + c * inset));
    store<F32>(canvas, 8, x * 0.0f + (c + a * 0.0f));
    store<F32>(canvas, 4, y * 0.0f + (b + d * 0.0f));
    store<F32>(canvas, 0, x * 0.0f + (a + c * 0.0f));
}

inline U32 openiconcanvas(U32 frame, U32 size) {
    const U32 canvas = frame + canvasoffset;
    // 只設定已知欄位，略過填補區。
    store<U64>(canvas, 40, 0ull);
    store<U64>(canvas, 32, 4575657221408423936ull);
    store<U16>(canvas, 68, 0u);
    store<U64>(canvas, 112, 4575657221408423936ull);
    store<U64>(canvas, 96, 0ull);
    store<U64>(canvas, 88, 4575657221408423936ull);
    store<U64>(canvas, 60, 1065353216ull);
    store<U8>(canvas, 56, 0u);
    store<U32>(canvas, 52, 0u);
    store<U8>(canvas, 48, 1u);
    store<U64>(canvas, 24, 1065353216ull);
    store<U64>(canvas, 16, 0ull);
    store<U64>(canvas, 8, 4575657221408423936ull);
    store<U64>(canvas, 0, 1065353216ull);
    store<U64>(canvas, 104, 1065353216ull);
    store<U64>(canvas, 80, 1065353216ull);
    store<U16>(canvas, 76, 0u);
    store<U32>(canvas, 72, 1092616192u);
    store<U64>(canvas, 128, 0ull);
    store<U64>(canvas, 120, 0ull);
    store<U16>(canvas, 188, 257u);
    store<U8>(canvas, 156, 0u);
    store<U32>(canvas, 184, 3212836864u);
    store<U64>(canvas, 136, 18446744073709551615ull);
    store<U64>(canvas, 196, 0ull);
    store<U8>(canvas, 192, 0u);
    store<U8>(canvas, 177, 0u);
    store<U64>(canvas, 168, 4607182418800017408ull);
    store<U32>(canvas, 160, 0u);
    store<U8>(canvas, 148, 0u);
    store<U8>(canvas, 144, 0u);
    const F64 now = clockms();
    store<U64>(canvas, 224, 0xffffffff00000001ull);
    store<U64>(canvas, 216, 0x100000000ull);
    store<F64>(canvas, 208, now);
    const U32 edge = S32(size) > 1 ? size : 1;
    newcanvas(canvas, edge, edge);
    resetcanvas(canvas);
    translateicon(canvas, F32(F64(size) * 0.05));
    return canvas;
}

inline void releasetext(U32 text) {
    textview{text}.release();
}

inline U32 exporticon(U32 frame, U32 canvas) {
    flushicon(frame, canvas); // 先送出繪圖指令，再取得畫布的資料網址。
    const U32 length = load<U32>(frame, 4);
    const U32 tag = load<U8>(frame, 11);
    const bool external = tag >= 128;
    const U32 bytes = (external ? length : tag) + 1;
    const U32 dest = allocblock(bytes);
    const U32 heap = load<U32>(frame, 0);
    const U32 result = copymemory(dest, external ? heap : frame, bytes);
    if (external) freeblock(heap);
    detach(canvas);
    if (load<U32>(canvas, 196) || load<U32>(canvas, 200) || load<U32>(activehead, 0) == canvas) {
        abortapp();
        __builtin_trap();
    }
    return result;
}
}

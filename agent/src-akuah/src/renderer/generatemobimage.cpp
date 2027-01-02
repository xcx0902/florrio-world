#include "renderer/iconstate.hpp"

// 原函式 7006
U32 utilgeneratemobimage(U32 size, U32 kind, U32 rarity, U32 flags) {
    const U32 frame = clientmem::pushframe(320);
    const U32 icon = frame + renderer::iconoffset;
    renderer::initmobstyle(icon);
    store<U32>(icon, 68, 0u);
    store<U8>(icon, 42, 0u);
    store<U64>(icon, 0, 281476091346944ull);
    const U32 type = kind == 0 ? 1 : kind < 84 ? kind : 84;
    const U32 tier = rarity < 9 ? rarity : 9;
    store<U16>(icon, 4, type | (tier << 8));
    store<U8>(icon, 6, flags & 1);
    const F32 diameter = F32(size) * 0.9f;
    if (diameter != 60.0f) store<F32>(icon, 0, diameter);
    const U32 canvas = renderer::openiconcanvas(frame, size);
    drawmobicon(icon, canvas, 0.0, 1);
    const U32 result = renderer::exporticon(frame, canvas);
    renderer::releasetext(icon + 40);
    clientmem::popframe(frame, 320);
    return result;
}

#include "renderer/iconstate.hpp"

// 原函式 7005
U32 utilgeneratepetalimage(U32 size, U32 kind, U32 rarity, U32 flags) {
    const U32 frame = clientmem::pushframe(528);
    const U32 icon = frame + renderer::iconoffset;
    renderer::attachpetal(icon, flags);
    const U32 tier = rarity < 9 ? rarity : 9;
    const F32 diameter = F32(size) * 0.9f;
    renderer::initpetalstyle(icon);
    const U32 type = kind == 0 ? 1 : kind < 118 ? kind : 118;
    if (load<U8>(icon, 8) != type || load<U8>(icon, 9) != tier) {
        store<U8>(icon, 28, 1);
        store<U32>(icon, 4, 0xbf800000u);
        store<U16>(icon, 8, type | (tier << 8));
    }
    store<U8>(icon, 28, 1);
    store<F32>(icon, 4, diameter);
    const F32 textsize = diameter * 16.0f / 60.0f;
    if (textsize != 16.0f) store<F32>(icon, 148, textsize);
    const U32 canvas = renderer::openiconcanvas(frame, size);
    drawpetal(icon, canvas, 0.0, 1);
    const U32 result = renderer::exporticon(frame, canvas);
    renderer::releasepetal(icon);
    clientmem::popframe(frame, 528);
    return result;
}

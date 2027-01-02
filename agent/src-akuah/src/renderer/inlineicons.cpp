#include "renderer/iconstate.hpp"
#include "renderer/localtransform.hpp"

namespace {
// 兩種回呼從不同偏移取得畫布指標。
U32 inlinecanvas(U32 context, U32 offset) {
    return load<U32>(load<U32>(context, offset), 0);
}

U32 preparecanvas(U32 context, U32 offset) {
    renderer::scaleinlineicon(inlinecanvas(context, offset));
    renderer::shiftlocal(inlinecanvas(context, offset), -0.5f, -0.5f);
    return inlinecanvas(context, offset);
}
}

// 原函式 3528
void inlinemob(U32 closure, U32 packedtype) {
    const U32 frame = clientmem::pushframe(80);
    const U32 context = load<U32>(closure, 0);
    const U32 type = load<U16>(packedtype, 0);
    const U32 icon = frame + 8;
    renderer::initmobstyle(icon);
    store<U64>(icon, 0, 281478189547520ull);
    store<U32>(icon, 68, 0);
    store<U8>(icon, 42, 0);
    if (type) store<U16>(icon, 4, type);
    store<U8>(icon, 6, 0);
    store<F32>(icon, 0, 1.0f);
    drawmobicon(icon, preparecanvas(context, 4), 0.0, 0);
    renderer::releasetext(icon + 40);
    clientmem::popframe(frame, 80);
}

// 原函式 3529
void inlinepetal(U32 closure, U32 packedtype) {
    const U32 frame = clientmem::pushframe(288);
    const U32 type = load<U16>(packedtype, 0);
    const U32 context = load<U32>(closure, 0);
    const U32 icon = frame + 8;
    renderer::attachpetal(icon, 2); // 行內模式的前兩個位元組皆為零。
    renderer::initpetalstyle(icon);
    if (load<U8>(icon, 8) != (type & 255) || load<U8>(icon, 9) != (type >> 8)) {
        store<U8>(icon, 28, 1);
        store<U16>(icon, 8, type);
        store<F32>(icon, 4, -1.0f);
    }
    store<U8>(icon, 28, 1);
    store<F32>(icon, 4, 1.0f);
    if (type & 255) store<F32>(icon, 148, 16.0f / 60.0f);
    drawpetal(icon, preparecanvas(context, 0), 0.0, 0);
    renderer::releasepetal(icon);
    clientmem::popframe(frame, 288);
}

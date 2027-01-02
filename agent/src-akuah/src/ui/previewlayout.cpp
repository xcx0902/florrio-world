#include "renderer/localtransform.hpp"

namespace {
void copylayout(U32 to, U32 from) {
    store<U32>(to, 40, load<U32>(from, 40));
    for (U32 end = 40; end; end -= 8)
        store<U64>(to, end - 8, load<U64>(from, end - 8));
}

bool intersectsclip(U32 item, F32 x, F32 y, F32 width, F32 height) {
    const F32 left = load<F32>(item, 28);
    if (left > x + width || left + load<F32>(item, 36) < x) return false;
    const F32 top = load<F32>(item, 32);
    if (top > y + height || top + load<F32>(item, 40) < y) return false;
    return true; // 剛好碰到裁切邊界也算可見。
}
}

// 原函式 827
void layoutpreview(U32 layout, U32 preview) {
    const U32 frame = clientmem::pushframe(112);
    const U32 settings = load<U32>(layout, 12);
    const U32 counter = load<U32>(layout, 0);
    const U32 index = load<U32>(counter, 0) + 1;
    store<U32>(counter, 0, index);
    const U32 cursor = load<U32>(layout, 8);
    const F32 right = load<F32>(cursor, 0);
    const U32 row = load<U32>(layout, 4) + index * 40;
    const F32 dx = right - load<F32>(row, 40);
    store<F32>(cursor, 0, dx);
    const U32 align = load<U32>(settings, 5764);
    const F32 span = (align == 1 || align == 2) ? load<F32>(load<U32>(layout, 16), 0) : 0.0f;
    const F32 rowheight = load<F32>(row, 44);
    const F32 dy = align == 1 ? span * 0.5f - rowheight * 0.5f :
                   align == 2 ? span - rowheight : 0.0f;

    const U32 parent = load<U32>(layout, 20);
    copylayout(frame, parent);
    const F32 basex = load<F32>(parent, 44), basey = load<F32>(parent, 48);
    const U32 extra = load<U32>(parent, 60);
    store<U64>(frame, 8, load<U64>(row, 32));
    store<U64>(frame, 0, load<U64>(row, 24));
    const F32 width = load<F32>(row, 24), rowwidth = load<F32>(row, 40);
    const F32 height = load<F32>(row, 28);
    const U32 item = frame + 48;
    store<U32>(item, 40, load<U32>(frame, 40));
    for (U32 end = 40; end > 8; end -= 8)
        store<U64>(item, end - 8, load<U64>(frame, end - 8));
    store<U32>(item, 60, extra);
    const F32 y = dy + basey, x = dx + basex;
    store<F32>(item, 48, y);
    store<F32>(item, 44, x);
    store<U64>(item, 0, load<U64>(frame, 0));
    const F32 h = rowheight < height ? rowheight : height;
    const F32 w = width > rowwidth ? rowwidth : width;
    store<F32>(item, 56, h);
    store<F32>(item, 52, w);
    if (intersectsclip(item, x, y, w, h)) {
        renderer::shiftlocal(load<U32>(parent, 24), dx, dy);
        drawgallerytile(preview, item);
        const F32 currentx = load<F32>(load<U32>(layout, 8), 0);
        const U32 canvas = load<U32>(load<U32>(layout, 20), 24);
        renderer::shiftlocal<true>(canvas, currentx, dy);
    }
    clientmem::popframe(frame, 112);
}

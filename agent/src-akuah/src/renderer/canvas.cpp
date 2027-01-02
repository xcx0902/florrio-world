#include "renderer/icon.hpp"

// 原函式 446
void newcanvas(U32 canvas, U32 width, U32 height) {
    renderer::detach(canvas);
    store<U32>(canvas, 224, height);
    store<U32>(canvas, 220, width);
    store<F64>(canvas, 208, clockms());
    const U32 oldhead = load<U32>(renderer::activehead, 0);
    if (oldhead) {
        store<U32>(canvas, 196, oldhead);
        store<U32>(oldhead, 200, canvas);
    }
    store<U32>(renderer::activehead, 0, canvas);
    const bool mode = load<F32>(canvas, 184) >= 0.0f;
    const U32 flags = load<U8>(canvas, 189);
    canvasview{canvas}.setid(createcanvas(mode, flags, width, height));
    registercanvas(canvas);
}

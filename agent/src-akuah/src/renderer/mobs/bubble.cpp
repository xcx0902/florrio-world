#include "renderer/mobart.hpp"

namespace {
using renderer::rgb;
using renderer::surface;

INLINE void circle(surface target, F32 x, F32 y, F32 radius) {
    beginpath(target.id());
    applytransform(target.base);
    arcpath(target.id(), x, y, radius, 0.0f, 6.2831855f, 0);
}

// 填色與描邊都可能改寫色票，各自保留一份。
INLINE void swatch(U32 dest, U32 copy, rgb color) {
    store<U8>(dest, 2, color.blue);
    store<U8>(copy, 1, color.green);
    store<U8>(copy, 0, color.red);
    store<U8>(copy, 2, color.blue);
    store<U16>(dest, 0, load<U16>(copy, 0));
}
}

// 原函式 7398
void artbubble(U32 body, U32 entity, U32 canvas, F32) {
    const U32 frame = clientmem::pushframe(224);
    const renderer::mobart bubble{body, entity};
    const surface target{canvas};
    F32 radius = bubble.nominalradius();
    rgb color{255, 255, 255};
    if (entity) {
        bubble.flash(frame + 32);
        color = renderer::tintcolor(frame + 32, color);
        radius = renderer::currentradius(load<U32>(entity, 76));
    }

    const U32 saved = target.save(frame + 36);
    target.scale(radius / 12.0f);
    target.opacity(0.7);
    circle(target, 0, 0, 12);
    store<F32>(canvas, 60, 1.0f);
    setlinewidth(target.id(), 1.0f);
    swatch(frame + 12, frame + 24, color);
    setstrokecolor(canvas, frame + 12);
    applytransform(canvas);
    strokepath(target.id());

    target.opacity(0.5);
    swatch(frame + 8, frame + 16, color);
    setfillcolor(canvas, frame + 8);
    circle(target, 0, 0, 11.5f);
    fillpath(target.id());
    circle(target, 4, -4, 3);
    fillpath(target.id());
    target.restore(saved);
    clientmem::popframe(frame, 224);
}

#include "renderer/surface.hpp"

namespace {
using renderer::surface;
using renderer::rgb;

// 父矩陣乘上區域矩陣，依原順序寫回 2 × 3 仿射變換。
void compose(U32 canvas, U32 out) {
    const F32 tx = canvasview{canvas}.parenttranslatex();
    const F32 c = canvasview{canvas}.parentc();
    const F32 d2 = canvasview{canvas}.d();
    const F32 a2 = canvasview{canvas}.a(), b2 = canvasview{canvas}.b();
    const F32 a = canvasview{canvas}.parenta(), c2 = canvasview{canvas}.c();
    const F32 ty = canvasview{canvas}.parenttranslatey();
    const F32 b = canvasview{canvas}.parentb(), d = canvasview{canvas}.parentd();
    const F32 x = canvasview{canvas}.translatex(), y = canvasview{canvas}.translatey();
    store<F32>(out, 20, ty + (b * x + d * y));
    store<F32>(out, 12, ty * 0.0f + (b * c2 + d * d2));
    store<F32>(out, 16, tx + (a * x + c * y));
    store<F32>(out, 8, tx * 0.0f + (a * c2 + c * d2));
    store<F32>(out, 4, ty * 0.0f + (b * a2 + d * b2));
    store<F32>(out, 0, tx * 0.0f + (a * a2 + c * b2));
}

INLINE void sendmatrix(surface target, U32 matrix) {
    if (!canvasview{target.base}.dirty()) return;
    canvasview{target.base}.setdirty(0);
    if (canvasview{target.base}.hasparent()) compose(target.base, matrix);
    else {
        store<U64>(matrix, 16, canvasview{target.base}.translationbits());
        store<U64>(matrix, 8, canvasview{target.base}.matrixcd());
        store<U64>(matrix, 0, canvasview{target.base}.matrixab());
    }

    // 比較位元而非浮點數值，以區分正負零。
    if (!comparebytes(target.base + 24, matrix, 24)) return;
    store<U64>(target.base, 24, load<U64>(matrix, 0));
    store<U64>(target.base, 40, load<U64>(matrix, 16));
    store<U64>(target.base, 32, load<U64>(matrix, 8));
    const U32 handle = target.id();
    const F32 a = load<F32>(matrix, 0), b = load<F32>(matrix, 4);
    const F32 c = load<F32>(matrix, 8), d = load<F32>(matrix, 12);
    const F32 x = load<F32>(matrix, 16), y = load<F32>(matrix, 20);
    settransform(handle, a, b, c, d, x, y);
}

INLINE rgb preparecolor(U32 canvas, U32 source) {
    if (canvasview{canvas}.grayscale()) {
        const F64 blue = load<U8>(source, 2) * 0.0722;
        const F64 red = load<U8>(source, 0) * 0.2126;
        const F64 green = load<U8>(source, 1) * 0.7152;
        const U8 gray = U8(U32(blue + (red + green)));
        store<U8>(source, 2, gray);
        store<U8>(source, 1, gray);
        store<U8>(source, 0, gray);
    }
    const U8 alpha = canvasview{canvas}.tintalpha();
    if (!alpha) {
        const U8 blue = load<U8>(source, 2), green = load<U8>(source, 1);
        return {load<U8>(source, 0), green, blue};
    }

    // 疊色已預乘透明度。寫回原色票，後續圖層也會讀取結果。
    const U8 green = canvasview{canvas}.tintgreen(), red = canvasview{canvas}.tintred();
    const F32 weight = 1.0f - rgb::unit(alpha);
    const F32 blue = rgb::unit(load<U8>(source, 2));
    rgb color;
    color.blue = rgb::mix(blue, weight, canvasview{canvas}.tintblue());
    store<U8>(source, 2, color.blue);
    color.green = rgb::mix(rgb::unit(load<U8>(source, 1)), weight, green);
    store<U8>(source, 1, color.green);
    color.red = rgb::mix(rgb::unit(load<U8>(source, 0)), weight, red);
    store<U8>(source, 0, color.red);
    return color;
}

template<bool stroke>
INLINE void paint(surface target, U32 source) {
    const rgb color = preparecolor(target.base, source);
    constexpr U32 offset = stroke ? 67 : 64;
    store<U16>(target.base, offset, load<U16>(source, 0));
    store<U8>(target.base, offset + 2, load<U8>(source, 2));
    store<U8>(target.base, stroke ? 77 : 76, 0);
    if constexpr (stroke) setstrokergb(target.id(), color.red, color.green, color.blue);
    else setfillrgb(target.id(), color.red, color.green, color.blue);
}
}

// 原函式 368
void applytransform(U32 canvas) {
    const U32 frame = clientmem::pushframe(32);
    sendmatrix({canvas}, frame + 8);
    clientmem::popframe(frame, 32);
}

// 原函式 374
void setfillcolor(U32 canvas, U32 color) {
    paint<false>({canvas}, color);
}

// 原函式 407
void setstrokecolor(U32 canvas, U32 color) {
    paint<true>({canvas}, color);
}

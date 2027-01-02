#include "renderer/radius.hpp"

namespace {
void scalebar(U32 canvas, F32 scale) {
    canvasview{canvas}.setdirty(1);
    const F32 x = canvasview{canvas}.translatex();
    const F32 a = canvasview{canvas}.a(), c = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex(x + (a * 0.0f + c * 0.0f));
    const F32 y = canvasview{canvas}.translatey();
    const F32 b = canvasview{canvas}.b(), d = canvasview{canvas}.d();
    canvasview{canvas}.settranslatey(y + (b * 0.0f + d * 0.0f));
    canvasview{canvas}.setd(y * 0.0f + (b * 0.0f + d * scale));
    canvasview{canvas}.setc(x * 0.0f + (a * 0.0f + scale * c));
    canvasview{canvas}.setb(y * 0.0f + (b * scale + d * 0.0f));
    canvasview{canvas}.seta(x * 0.0f + (a * scale + c * 0.0f));
}
}

// 原函式 2408
void drawhealthbar(U32 health, U32 canvas, F64 elapsed) {
    const U32 frame = clientmem::pushframe(96);
    const U32 radius = load<U32>(load<U32>(health, 0), 76);
    const F32 size = renderer::scaledradius(radius);
    const U32 model = frame + 8;
    buildhealthmodel(model, health);
    store<U8>(model, 20, 1);
    if (load<U8>(model, 24)) scalebar(canvas, size / 25.0f);
    drawhealthlayers(canvas, elapsed, health + 172, model);
    clientmem::popframe(frame, 96);
}

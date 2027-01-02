#include "functions.hpp"

namespace {
// 兩層共用 60 單位的圖示空間，只有身體向內縮。
INLINE void beginroundedpath(U32 canvas, F32 inset, F32 size, F32 radius) {
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    roundedrect(canvasview{canvas}.id(), inset, inset, size, size, radius, radius, radius, radius);
}

INLINE U32 bodydefinition(U32 capture) {
    return load<U32>(load<U32>(capture, 0), 0);
}

INLINE U32 createbody(U32 capture, U32 frame) {
    const U32 factory = load<U32>(bodydefinition(capture), 144);
    const U32 descriptor = load<U32>(capture, 4);
    store<U16>(frame, 8, load<U8>(descriptor, 4));
    store<U8>(frame, 10, 0);
    return reinterpret_cast<U32(*)(U32)>(factory)(frame + 8);
}

INLINE void centerandrotatebody(U32 capture, U32 canvas) {
    // 平移至中心 (30, 30)，保留乘零運算以維持正負零與非有限值。

    const F32 y = canvasview{canvas}.translatey();
    const F32 b = canvasview{canvas}.b();
    const F32 d = canvasview{canvas}.d();
    const F32 cy = y + (b * 30.0f + d * 30.0f);
    canvasview{canvas}.settranslatey(cy);
    const F32 x = canvasview{canvas}.translatex();
    const F32 a = canvasview{canvas}.a();
    const F32 c = canvasview{canvas}.c();
    const F32 cx = x + (a * 30.0f + c * 30.0f);
    canvasview{canvas}.settranslatex(cx);

    const F32 y0 = y * 0.0f;
    const F32 centeredd = y0 + (d + b * 0.0f);
    canvasview{canvas}.setd(centeredd);
    const F32 x0 = x * 0.0f;
    const F32 centeredc = x0 + (c + a * 0.0f);
    canvasview{canvas}.setc(centeredc);
    const F32 centeredb = y0 + (b + d * 0.0f);
    canvasview{canvas}.setb(centeredb);
    const F32 centereda = x0 + (a + c * 0.0f);
    canvasview{canvas}.seta(centereda);

    // 建立物件後再讀取目前定義的角度。
    const F32 angle = load<F32>(bodydefinition(capture), 148);
    canvasview{canvas}.setdirty(1);
    canvasview{canvas}.settranslatey(cy + (centeredb * 0.0f + centeredd * 0.0f));
    canvasview{canvas}.settranslatex(cx + (centereda * 0.0f + centeredc * 0.0f));
    const F64 radians = F64(angle);
    const F64 sine64 = trigsine(radians);
    const F32 cy0 = cy * 0.0f;
    const F32 cosine = F32(trigcosine(radians));
    const F32 sine = F32(sine64);
    canvasview{canvas}.setd(cy0 + (centeredd * cosine - centeredb * sine));
    const F32 cx0 = cx * 0.0f;
    canvasview{canvas}.setc(cx0 + (centeredc * cosine - centereda * sine));
    canvasview{canvas}.setb(cy0 + (centeredb * cosine + centeredd * sine));
    canvasview{canvas}.seta(cx0 + (centereda * cosine + centeredc * sine));
}

INLINE void drawandreleasebody(U32 body, U32 canvas) {
    const U32 draw = load<U32>(load<U32>(body, 0), 44);
    reinterpret_cast<void(*)(U32, U32)>(draw)(body, canvas);
    const U32 release = load<U32>(load<U32>(body, 0), 4);
    reinterpret_cast<void(*)(U32)>(release)(body);
}

INLINE U32 outlinechannel(U32 channel) {
    // 保留平方根與平方的順序，50、150、250 分別得到 40、121、202。

    const F64 scale = 0.8999999985098839;
    const F64 shaded = __builtin_sqrt(F64(channel) / 255.0) * scale;
    const F64 rounded = values379((shaded * shaded) * 255.0);
    const U32 belowlimit = rounded < 4294967296.0;
    const U32 nonnegative = rounded >= 0.0;
    return (belowlimit & nonnegative) ? __builtin_wasm_trunc_u_i32_f64(rounded) : 0u;
}

INLINE void setplatecolors(U32 capture, U32 canvas, U32 frame) {
    const U32 fill = load<U32>(capture, 0);
    store<U8>(frame, 6, load<U8>(fill, 2));
    store<U16>(frame, 4, load<U16>(fill, 0));
    setfillcolor(canvas, frame + 4);

    // 填色可能改動副本，陰影需使用原色。
    const U32 source = load<U32>(capture, 0);
    const U32 blue = outlinechannel(load<U8>(source, 2));
    const U32 red = load<U8>(source, 0);
    const U32 green = load<U8>(source, 1);
    store<U8>(frame, 2, blue);
    store<U8>(frame, 9, outlinechannel(green));
    store<U8>(frame, 8, outlinechannel(red));
    store<U8>(frame, 10, blue);
    store<U16>(frame, 0, load<U16>(frame, 8));
    setstrokecolor(canvas, frame);
}
}

// 原函式 2430
void drawmobbody(U32 capture, U32 canvas) {
    const U32 frame = clientmem::pushframe(16);
    const U32 body = createbody(capture, frame);
    beginroundedpath(canvas, 2.5f, 55.0f, 2.5f);
    clippath(canvasview{canvas}.id());
    centerandrotatebody(capture, canvas);
    drawandreleasebody(body, canvas);
    clientmem::popframe(frame, 16);
}

// 原函式 2431
void drawmobplate(U32 capture, U32 canvas) {
    const U32 frame = clientmem::pushframe(16);
    setplatecolors(capture, canvas, frame);
    canvasview{canvas}.setlinewidthbits(__builtin_bit_cast(U32, 5.0f));
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    beginroundedpath(canvas, 0.0f, 60.0f, 5.0f);
    fillpath(canvasview{canvas}.id());
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    clientmem::popframe(frame, 16);
}

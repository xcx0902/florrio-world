#include "renderer/commands.hpp"

using namespace renderer;

// 原函式 1301
U32 createcanvas(U32 flags, U32 alpha, U32 width, U32 height) {
    const U32 id = canvases().take();
    commands(0).send(id, width, height, U8(alpha ? flags | 2u : flags));
    return id;
}

// 原函式 409
void releasecanvasid(U32 canvas) {
    commands(1).send(canvas);
    canvases().release(canvas);
}

// 原函式 408
void savecanvas(U32 canvas) {
    commands(3).send(canvas);
}

// 原函式 406
void restorecanvas(U32 canvas) {
    commands(4).send(canvas);
}

// 原函式 517
void settransform(U32 canvas, F32 a, F32 b, F32 c, F32 d, F32 x, F32 y) {
    commands(6).send(canvas, a, b, c, d, x, y);
}

// 原函式 909
void resizecanvas(U32 canvas, U32 width, U32 height) {
    commands(7).send(canvas, width, height);
}

// 原函式 391
void fillpath(U32 canvas) {
    commands(8).send(canvas);
}

// 原函式 414
void strokepath(U32 canvas) {
    commands(9).send(canvas);
}

// 原函式 385
void fillstoredpath(U32 canvas, U32 path, U32 nonzero) {
    commands(10).send(canvas, path, U8(nonzero));
}

// 原函式 1108
void strokestoredpath(U32 canvas, U32 path) {
    commands(11).send(canvas, path);
}

// 原函式 513
void clippath(U32 canvas) {
    commands(12).send(canvas);
}

// 原函式 376
void beginpath(U32 canvas) {
    commands(14).send(canvas);
}

// 原函式 489
void closepath(U32 canvas) {
    commands(15).send(canvas);
}

// 原函式 449
void rectpath(U32 canvas, F32 x, F32 y, F32 width, F32 height) {
    commands(16).send(canvas, x, y, width, height);
}

// 原函式 1552
void clearrect(U32 canvas, F32 x, F32 y, F32 width, F32 height) {
    commands(18).send(canvas, x, y, width, height);
}

// 原函式 430
void fillrect(U32 canvas, F32 x, F32 y, F32 width, F32 height) {
    commands(19).send(canvas, x, y, width, height);
}

// 原函式 549
void strokerect(U32 canvas, F32 x, F32 y, F32 width, F32 height) {
    commands(20).send(canvas, x, y, width, height);
}

// 原函式 1253
void setfillrgb(U32 canvas, U32 red, U32 green, U32 blue) {
    commands(21).send(canvas, U8(red), U8(green), U8(blue));
}

// 原函式 1305
void setstrokergb(U32 canvas, U32 red, U32 green, U32 blue) {
    commands(22).send(canvas, U8(red), U8(green), U8(blue));
}

// 原函式 2406
void setfillgradient(U32 canvas, U32 gradient) {
    commands(23).send(canvas, gradient);
}

// 原函式 390
void setopacity(U32 canvas, F32 opacity) {
    commands(25).send(canvas, opacity);
}

// 原函式 422
void movepath(U32 canvas, F32 x, F32 y) {
    commands(26).send(canvas, x, y);
}

// 原函式 427
void linepath(U32 canvas, F32 x, F32 y) {
    commands(27).send(canvas, x, y);
}

// 原函式 454
void quadraticpath(U32 canvas, F32 cx, F32 cy, F32 x, F32 y) {
    commands(28).send(canvas, cx, cy, x, y);
}

// 原函式 911
void bezierpath(U32 canvas, F32 ax, F32 ay, F32 bx, F32 by, F32 x, F32 y) {
    commands(29).send(canvas, ax, ay, bx, by, x, y);
}

// 原函式 548
void roundedrect(U32 canvas, F32 x, F32 y, F32 width, F32 height, F32 topleft, F32 topright, F32 bottomright, F32 bottomleft) {
    commands(30).send(canvas, x, y, width, height, topleft, topright, bottomright, bottomleft);
}

// 原函式 404
void arcpath(U32 canvas, F32 x, F32 y, F32 radius, F32 start, F32 end, U32 reverse) {
    commands(31).send(canvas, x, y, radius, start, end, U8(reverse));
}

// 原函式 609
void ellipsepath(U32 canvas, F32 x, F32 y, F32 rx, F32 ry, F32 rotation) {
    commands(32).send(canvas, x, y, rx, ry, rotation, 0u, 0x40c90fdbu, U8(0u));
}

// 原函式 411
void setlinewidth(U32 canvas, F32 width) {
    commands(33).send(canvas, width);
}

// 原函式 508
void drawcanvasorigin(U32 canvas, U32 image) {
    commands(34).send(canvas, image, 0u, 0u);
}

// 原函式 1220
void drawscaledcanvas(U32 canvas, U32 image, F32 x, F32 y, F32 width, F32 height) {
    commands(35).send(canvas, image, x, y, width, height);
}

// 原函式 455
void drawcanvasregion(U32 canvas, U32 image, F32 sx, F32 sy, F32 sw, F32 sh, F32 dx, F32 dy, F32 dw, F32 dh) {
    commands(36).send(canvas, image, sx, sy, sw, sh, dx, dy, dw, dh);
}

// 原函式 804
void setfontsize(U32 canvas, F32 size) {
    commands(42).send(canvas, size);
}

// 原函式 441
void setlinecap(U32 canvas, U32 cap) {
    commands(44).send(canvas, U8(cap));
}

// 原函式 428
void setlinejoin(U32 canvas, U32 join) {
    commands(45).send(canvas, U8(join));
}

// 原函式 431
void setcomposite(U32 canvas, U32 mode) {
    commands(50).send(canvas, U8(mode));
}

// 原函式 1300
void setsmoothing(U32 canvas, U32 enabled) {
    commands(52).send(canvas, U8(enabled));
}

// 原函式 2402
U32 radialgradient(U32 canvas, F32 radius) {
    const U32 id = gradients().take();
    commands(57).send(id, canvas, 0u, 0u, 0u, 0u, 0u, radius);
    return id;
}

// 原函式 1246
void addgradientstop(U32 gradient, F32 offset, U32 red, U32 green, U32 blue, U32 alpha) {
    commands(59).send(gradient, offset, U8(red), U8(green), U8(blue), U8(alpha));
}

// 原函式 1553
void releasegradientid(U32 gradient) {
    commands(60).send(gradient);
    gradients().release(gradient);
}

// 原函式 372
void releasepathid(U32 path) {
    commands(62).send(path);
    paths().release(path);
}

// 原函式 2413
void quadraticstoredpath(U32 path, F32 cx, F32 cy, F32 x, F32 y) {
    commands(68).send(path, cx, cy, x, y);
}

// 原函式 2494
void releaseimageid(U32 image) {
    commands(72).send(image);
    images().release(image);
}

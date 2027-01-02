#include "renderer/mobart.hpp"
#include "renderer/localtransform.hpp"

namespace {
using renderer::rgb;
using renderer::mobart;

struct antparts {
    U32 frame;
    INLINE U32 canvas() const { return load<U32>(frame, 124); }
    INLINE U32 wings() const { return frame + 32; }
    INLINE U32 head() const { return frame + 48; }
    INLINE U32 segment() const { return frame + 64; }

    INLINE void bind(U32 body) const {
        const U32 target = frame + 124;
        store<U32>(frame, 68, frame + 80);
        store<U32>(frame, 64, target);
        store<U32>(frame, 52, body);
        store<U32>(frame, 60, segment());
        store<U32>(frame, 56, frame + 88);
        store<U32>(frame, 48, target);
        store<U32>(frame, 40, body);
        store<U32>(frame, 36, frame + 72);
        store<U32>(frame, 32, target);
    }
};

INLINE void savematrix(U32 dest, U32 canvas) {
    canvasview{canvas}.savetransform(dest, 0);
}

INLINE void restorematrix(U32 canvas, U32 saved) {
    savematrix(canvas, saved);
    canvasview{canvas}.setdirty(1);
}

INLINE void scaleaxes(U32 canvas, F32 scale) {
    canvasview{canvas}.setdirty(1);
    for (U32 axis = 0; axis <= 4; axis += 4) {
        const F32 origin = load<F32>(canvas, 16 + axis);
        const F32 a = load<F32>(canvas, axis), b = load<F32>(canvas, axis + 8);
        store<F32>(canvas, 16 + axis, origin + (a * 0.0f + b * 0.0f));
        store<F32>(canvas, 8 + axis, origin * 0.0f + (a * 0.0f + scale * b));
        store<F32>(canvas, axis, origin * 0.0f + (a * scale + b * 0.0f));
    }
}

INLINE void outline(U32 canvas, F32 scale) {
    store<F32>(canvas, 60, 7.0f);
    scaleaxes(canvas, scale);
    setlinewidth(canvasview{canvas}.id(), 7.0f);
    if (canvasview{canvas}.linejoin() != 1) {
        canvasview{canvas}.setlinejoin(1);
        setlinejoin(canvasview{canvas}.id(), 1);
    }
    if (canvasview{canvas}.linecap() != 1) {
        canvasview{canvas}.setlinecap(1);
        setlinecap(canvasview{canvas}.id(), 1);
    }
}

INLINE void paintat(U32 dest, rgb color) {
    store<U8>(dest, 2, color.blue);
    store<U8>(dest, 1, color.green);
    store<U8>(dest, 0, color.red);
}

INLINE U8 palette(mobart ant, U32 frame) {
    store<U8>(frame, 90, 51);
    store<U16>(frame, 88, 0x3333);
    store<U8>(frame, 82, 85);
    store<U16>(frame, 80, 0x5555);
    store<U8>(frame, 74, 238);
    store<U16>(frame, 72, 0xeeee);
    const U8 kind = U8(load<U16>(ant.body, 4));
    rgb shell{85,85,85};
    if (kind == 23 || (kind >= 37 && kind <= 39)) {
        shell = {168,42,0};
        paintat(frame + 80, shell);
    } else if (kind >= 45 && kind <= 48) {
        shell = {199,161,56};
        paintat(frame + 80, shell);
    }
    if (!ant.entity) return kind;
    const U32 mob = load<U32>(ant.entity, 100);
    if (load<U8>(mob, 14) & 1) shell = {255,231,99};
    const U32 style = load<U32>(ant.entity, 80);
    const U32 flash = frame + 8;
    // 每個圖層各自取樣，保留受擊佇列更新的時機。
    composeflash(flash, style);
    paintat(frame + 88, renderer::tintcolor(flash, {51,51,51}));
    composeflash(flash, style);
    paintat(frame + 80, renderer::tintcolor(flash, shell));
    composeflash(flash, style);
    paintat(frame + 72, renderer::tintcolor(flash, {238,238,238}));
    return kind;
}

// 實體已掛進動作表。每批比對八個標記，再核對完整的控制代碼。
INLINE bool actionflag(U32 handle, U32 world, F32 &previous, U32 body) {
    U64 hash = U64((handle & 32767u) ^ (handle >> 15)) * 3432918353ull;
    hash ^= hash >> 32;
    const U64 ones = 0x0101010101010101ull;
    const U64 tag = (hash & 127) * ones;
    const U32 entries = load<U32>(world, 432);
    const U32 mask = load<U32>(world, 440);
    previous = load<F32>(body, 8);
    const U32 tags = load<U32>(world, 428);
    U32 slot = U32(hash) >> 7;
    for (U32 step = 8;; step += 8) {
        slot &= mask;
        const U64 group = load<U64>(tags + slot, 0) ^ tag;
        U64 hits = ~group & (group - ones) & 0x8080808080808080ull;
        for (; hits; hits &= hits - 1) {
            const U32 offset = __builtin_ctzll(hits) >> 3;
            const U32 entry = entries + ((slot + offset) & mask) * 8;
            if (load<U32>(entry, 0) == handle)
                return load<U8>(load<U32>(entry, 4), 12) & 1;
        }
        slot += step;
    }
}

INLINE void animate(mobart ant, F64 delta) {
    const U32 handle = load<U32>(ant.entity, 28);
    const U32 world = load<U32>(ant.entity, 0);
    F32 previous;
    const F64 target = actionflag(handle, world, previous, ant.body) ? 1.0 : 0.0;
    const F64 change = expmone(delta * -0.021400496636323946);
    const F64 weight = change > 0 ? 0 : __builtin_wasm_min_f64(-change, 1.0);
    F64 next = (target - previous) * weight + previous;
    if (weight > 0 && next == previous) next = nextfloat(previous, target);
    store<F32>(ant.body, 8, F32(next));
}

INLINE void divegear(antparts parts, U32 entity) {
    const U32 canvas = parts.canvas(), saved = parts.frame + 8;
    savematrix(saved, canvas);
    const U32 tint = canvasview{canvas}.tintbits();
    U32 target = canvas;
    if (entity) {
        composeflash(parts.frame, load<U32>(entity, 80));
        canvasview{canvas}.settintbits(load<U32>(parts.frame, 0));
        target = parts.canvas();
    }
    renderer::shiftlocal(target, 5.0f, 0.0f);
    scaleaxes(parts.canvas(), 1.2f);
    renderer::shiftlocal(parts.canvas(), -55.0f, -55.0f);
    if (!(load<U8>(6307640, 0) & 1)) {
        browserhooks507(6307632, 441088, 1807);
        store<U8>(6307640, 0, 1);
    }
    const U32 image = load<U32>(6307632, 0);
    indirect678(image, parts.canvas());
    canvasview{canvas}.settintbits(tint);
    canvasview{canvas}.setmatrixab(load<U64>(saved, 0));
    canvasview{canvas}.setmatrixcd(load<U64>(saved, 8));
    canvasview{canvas}.settranslationbits(load<U64>(saved, 16));
    canvasview{canvas}.setdirty(1);
}

INLINE void queen(antparts parts) {
    drawantsegment(parts.segment(), -25.0f, 30.0f);
    drawantsegment(parts.segment(), 0.0f, 25.0f);
    const U32 canvas = parts.canvas(), saved = parts.frame + 8;
    savematrix(saved, canvas);
    canvasview{canvas}.setdirty(1);
    const F32 x = canvasview{canvas}.translatex();
    const F32 a = canvasview{canvas}.a(), c = canvasview{canvas}.c();
    canvasview{canvas}.setc(x * 0.0f + (a * 0.0f + (c + c)));
    canvasview{canvas}.settranslatex(x + (a * 0.0f + c * 0.0f));
    const F32 y = canvasview{canvas}.translatey();
    const F32 b = canvasview{canvas}.b(), d = canvasview{canvas}.d();
    canvasview{canvas}.setb(y * 0.0f + ((b + b) + d * 0.0f));
    canvasview{canvas}.setd(y * 0.0f + (b * 0.0f + (d + d)));
    canvasview{canvas}.settranslatey(y + (b * 0.0f + d * 0.0f));
    canvasview{canvas}.seta(x * 0.0f + ((a + a) + c * 0.0f));
    drawantwings(parts.wings());
    restorematrix(canvas, saved);
    drawanthead(parts.head(), 25.0f, 1.5f);
}

INLINE void drawparts(antparts parts, mobart ant, U8 kind) {
    if (kind == 5 || kind == 37 || kind == 45) {
        drawanthead(parts.head(), 0.0f, 1.0f);
        return;
    }
    switch (kind) {
        case 6: case 7: case 23: case 38: case 46: case 47: case 82: break;
        default: queen(parts); return;
    }
    drawantsegment(parts.segment(), -8.0f, 10.0f);
    const U8 current = load<U8>(ant.body, 4);
    if (current == 7 || current == 23 || current == 47 || current == 82)
        drawantwings(parts.wings());
    drawanthead(parts.head(), 8.0f, 1.0f);
    if (load<U8>(ant.body, 4) == 82) divegear(parts, ant.entity);
}
}

// 原函式 7670
void artantsandtermites(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    const U32 frame = clientmem::pushframe(128);
    const antparts parts{frame};
    const mobart ant{body, entity};
    store<U32>(frame, 124, canvas);
    store<F64>(body, 16, load<F64>(body, 16) + F64(elapsed));
    savematrix(frame + 96, canvas);
    outline(canvas, ant.scale());

    U8 kind = palette(ant, frame);
    if (entity) {
        animate(ant, elapsed);
        kind = load<U8>(body, 4);
    }
    parts.bind(body);
    drawparts(parts, ant, kind);
    restorematrix(canvas, frame + 96);
    clientmem::popframe(frame, 128);
}

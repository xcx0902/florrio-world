#include "renderer/icon.hpp"

namespace {
constexpr U32 discoveryactive = 5662544, discoveryflags = 5655600, counters = 5655688;

void ensurediscovery() {
    if (!clientstate::discoveryinit::get()) clientstate::discoveryinit::set(1);
    if (!clientstate::discoveryloaded::get()) {
        strings394();
        clientstate::discoveryloaded::set(1);
    }
}

bool discovered(U32 kind, U32 tier) {
    return kind && tier < 8 && (load<U8>(discoveryflags, kind) & (1u << tier));
}

U32 previewcount(U32 tile) {
    ensurediscovery();
    if (!load<U8>(discoveryactive, 0)) return 1;
    const U32 packed = load<U16>(tile, 652);
    const U32 kind = packed & 255, tier = packed >> 8;
    if (tier >= 8 || !kind) return 0;
    return load<U32>(counters, (kind * 8 + tier) * 8);
}

bool highlighted(U32 tile) {
    if (load<U32>(tile, 464) != load<U32>(5438104, 0)) return false;
    return load<U8>(tile, 458) || load<U32>(5438096, 0) == tile + 16 ||
           load<U8>(tile, 452) || load<U32>(tile, 472) || load<U8>(tile, 454);
}

void releaseowned(U32 field) {
    if (!(load<U8>(field, 8) & 1)) return;
    if (const U32 ptr = load<U32>(field, 0)) freeblock(ptr);
}

void releasehitarea(U32 frame) {
    if (load<U8>(frame, 476)) {
        const U32 id = load<U32>(frame, 472);
        if (id != renderer::invalid) {
            releasepathid(id);
            store<U32>(frame, 472, renderer::invalid);
        }
    }
    if (load<U8>(frame, 468)) {
        if (const U32 shared = load<U32>(frame, 460)) {
            const U32 count = load<U32>(shared, 0);
            store<U32>(shared, 0, count - 1);
            if (count == 1) {
                indirect371(shared + 4);
                freeblock(shared);
            }
        }
    }
    releaseowned(frame + 428);
    releaseowned(frame + 352);
    releaseowned(frame + 308);
}

void drawdiscovered(U32 frame, U32 tile, U32 canvas, F64 time) {
    savecanvas(canvasview{canvas}.id());
    const U32 saved = copymemory((frame + 480u) | 4u, canvas, 184);
    owners418(frame + 48, canvas, 0.0f, 0.0f, 60.0f, 60.0f);
    store<U8>(tile, 644, 0);
    owners426(tile + 16, frame + 48);
    releasehitarea(frame);
    store<U8>(tile, 655, highlighted(tile));
    store<U32>(tile, 664, previewcount(tile));
    drawmobicon(tile + 648, canvas, time, 0);
    // 備份 184 個位元組，只還原前 178 個。
    const U32 restored = copymemory(canvas, saved, 178);
    beginpath(load<U32>(restored, 228));
    restorecanvas(load<U32>(restored, 228));
}

void drawplaceholder(U32 frame, U32 canvas) {
    store<U8>(frame, 20, 61);
    store<U16>(frame, 48, 44721);
    store<U8>(frame, 50, 61);
    store<U16>(frame, 18, 44721);
    setfillcolor(canvas, frame + 18);
    store<U8>(frame, 16, 61);
    store<U8>(frame, 482, 61);
    store<U16>(frame, 480, 44721);
    store<U16>(frame, 14, 44721);
    setstrokecolor(canvas, frame + 14);
    renderer::translateicon(canvas, 30.0f);
    paths653(canvas, 60.0f);
    renderer::translateicon(canvas, -30.0f);
}
}

// 原函式 605
U32 mobvisible(U32 key) {
    const U32 spec = mobdefinition(load<U8>(key, 0));
    if (!spec || load<U8>(spec, 169) || !load<U8>(spec, 155)) return 0;
    ensurediscovery();
    if (!load<U8>(discoveryactive, 0)) return 0;
    const U32 packed = load<U16>(key, 0);
    const U32 tier = packed >> 8;
    if (discovered(packed & 255, tier)) return 1;
    const U32 related = load<U8>(spec, 170);
    for (U32 i = 0; i < related; ++i)
        if (discovered(load<U8>(spec, 171 + i), tier)) return 1;
    return 0;
}

// 原函式 776
void drawgallerytile(U32 tile, U32 layout) {
    const U32 frame = clientmem::pushframe(672);
    const U32 original = load<U32>(layout, 24);
    renderer::savetransform(frame + 24, original);
    renderer::translateicon(original, 5.0f);
    const U32 canvas = load<U32>(layout, 24);
    const F64 time = load<F64>(layout, 16);
    const U32 packed = load<U16>(tile, 0);
    store<U16>(frame, 22, packed);
    store<U16>(frame, 48, packed);
    if (mobvisible(frame + 22)) drawdiscovered(frame, tile, canvas, time);
    else drawplaceholder(frame, canvas);
    store<U64>(original, 0, load<U64>(frame, 24));
    store<U64>(original, 16, load<U64>(frame, 40));
    store<U64>(original, 8, load<U64>(frame, 32));
    store<U8>(original, 48, 1);
    clientmem::popframe(frame, 672);
}

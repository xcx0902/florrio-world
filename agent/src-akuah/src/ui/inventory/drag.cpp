#include "functions.hpp"

namespace inventory::cell {
// 拖曳與自動裝備共用座標轉換和每筆 384 位元組的紀錄。

// 先寫入縱座標，擴充後再取得陣列起點。
INLINE U32 appendat(U32 packedpetal, U32 slot, U32 point) {
    const F32 tx = load<F32>(5189072, 0);
    const F32 a = load<F32>(5189056, 0);
    const F32 c = load<F32>(5189064, 0);
    const F32 ty = load<F32>(5189076, 0);
    const F32 b = load<F32>(5189060, 0);
    const F32 x = load<F32>(point, 0);
    const F32 bx = b * x;
    const F32 y = load<F32>(point, 4);
    const F32 d = load<F32>(5189068, 0);
    store<F32>(point, 4, ty + (bx + y * d));
    store<F32>(point, 0, tx + (a * x + y * c));

    const U32 index = load<U32>(5189044, 0);
    const U32 size = index + 1;
    if (size > load<U32>(5189048, 0)) growdrags(size);
    const U32 record = load<U32>(5189052, 0) + index * 384;
    initdrag(record, packedpetal, slot);
    store<U32>(5189044, 0, size);
    return record;
}

INLINE void setposition(U32 record, U64 xy) {
    if (load<U8>(record, 292)) store<U8>(record, 292, 0);
    store<U8>(record, 292, 1);
    store<U64>(record, 284, xy);
    store<U32>(record, 296, 1114636288u); // 60.0f
}

// 只檢查元件連結是否為空，回傳連結本身。
INLINE U32 equipmentlink() {
    if (!load<U8>(clientmem::worldactive, 0)) return 0;
    const U32 owner = load<U32>(5441732, 0);
    U32 state = load<U32>(owner, 0);
    if (load<U8>(state, 3) && (load<U8>(load<U32>(state, 1388), 492) & 1)) return 0;
    if (load<U32>(state, 520)) {
        const U32 ref = load<U32>(load<U32>(state, 528), 0);
        if (ref) {
            if (load<U8>(mapproperties(ref + 24), 134)) return 0;
            state = load<U32>(owner, 0);
        }
    }
    if (load<U32>(state, 576)) {
        const U32 ref = load<U32>(load<U32>(state, 584), 0);
        const U32 link = ref ? load<U32>(ref, 12) : 0;
        if (link && (load<U8>(load<U32>(link, 68), 28) & 1)) return 0;
    }
    if (!load<U32>(5440920, 0)) return 0;
    const U32 ref = load<U32>(load<U32>(5440928, 0), 0);
    return ref ? load<U32>(ref, 12) : 0;
}

INLINE U32 slotcount(U32 equipment) {
    const U32 flags = load<U8>(equipment, 34);
    if (flags & 8) return 20;
    if (flags & 4) return 18;
    if (flags & 2) return 16;
    if (flags & 1) return 14;
    return load<S8>(equipment, 33) >= 0 ? 10 : 12;
}

INLINE void markoccupied(U32 frame) {
    store<U32>(frame, 16, 0);
    store<U64>(frame, 8, 0);
    store<U64>(frame, 0, 0);
    const U32 count = load<U32>(5189044, 0);
    if (!count) return;
    U32 record = load<U32>(5189052, 0);
    const U32 end = record + count * 384;
    do {
        const U32 tag = load<U8>(record, 376);
        if (tag == 255) { browserhooks413(); __builtin_trap(); }
        store<U32>(frame, 40, frame + 32);
        const U32 predicate = load<U32>(4428672 + 4 * tag, 0);
        if (reinterpret_cast<U32(*)(U32, U32)>(predicate)(frame + 40, record + 320))
            store<U8>(frame + load<U32>(record, 4), 0, 1);
        record += 384;
    } while (record != end);
}

// 逐筆搬移 16 位元組的紀錄，略過尾端填補區。
INLINE void growqueue(U32 queue, U32 capacity, U32 required) {
    U32 size = capacity ? capacity * 2 : 4;
    while (size < required) size *= 2;
    const U32 oldbase = load<U32>(queue, 1424);
    const U32 newbase = allocblock(size * 16);
    const U32 count = load<U32>(queue, 1416);
    for (U32 i = 0; i != count; ++i) {
        const U32 dst = newbase + i * 16;
        const U32 src = oldbase + i * 16;
        store<U32>(dst, 0, load<U32>(src, 0));
        store<U32>(dst, 4, load<U32>(src, 4));
        store<U32>(dst, 8, load<U32>(src, 8));
        store<U64>(src, 4, 0);
        store<U8>(dst, 12, load<U8>(src, 12));
    }
    freeblock(oldbase);
    store<U32>(queue, 1420, size);
    store<U32>(queue, 1424, newbase);
}

INLINE void enqueueequip(U32 frame, U32 slot, U32 packedpetal) {
    const U32 queue = load<U8>(clientmem::worldactive, 0) ? 5440336 : 0;
    store<U16>(frame, 1, packedpetal);
    store<U8>(frame, 0, slot);
    const U32 message = newblock(28);
    store<U32>(message, 12, 0);
    store<U32>(message, 0, 4429636);
    store<U64>(message, 4, 0);
    const U32 bytes = allocblock(64);
    store<U32>(message, 24, bytes);
    store<U32>(message, 20, 64);
    store<U8>(bytes, 1, slot);
    store<U8>(bytes, 0, 38);
    store<U32>(message, 16, 2);
    owners493(frame | 1u, message + 12);

    const U32 sequence = load<U32>(queue, 1428);
    store<U32>(queue, 1428, sequence + 1);
    const U32 capacity = load<U32>(queue, 1420);
    const U32 index = load<U32>(queue, 1416);
    if (capacity < index + 1) growqueue(queue, capacity, index + 1);
    const U32 entry = load<U32>(queue, 1424) + index * 16;
    store<U32>(entry, 4, message + 12);
    store<U32>(entry, 0, sequence);
    store<U8>(entry, 12, 1);
    store<U32>(entry, 8, message);
    store<U32>(queue, 1416, index + 1);
}

INLINE void equipfirstfree(U32 frame, U32 packedpetal, U32 point) {
    const U32 link = equipmentlink();
    if (!link) return;
    const U32 equipment = load<U32>(link, 68);
    markoccupied(frame);
    const U32 count = slotcount(equipment);
    U32 slot = 0;
    while (slot < count && load<U8>(slot + frame, 0)) ++slot;
    if (slot == count) return;

    const U32 record = appendat(packedpetal, slot, point);
    const F64 now = clockms();
    store<U32>(record, 320, 0);
    if (load<U8>(record, 376) != 3) store<U8>(record, 376, 3);
    store<F64>(record, 328, now + 2000.0);
    store<U8>(record, 324, 0);
    if (load<U8>(record, 292)) store<U8>(record, 292, 0);
    const U64 xy = load<U64>(point, 0);
    store<U8>(record, 292, 1);
    store<U64>(record, 284, xy);
    store<U32>(record, 296, 1114636288u);
    enqueueequip(frame, slot, packedpetal);
}

INLINE void startinteraction(U32 cell, U32 canvas, U32 frame) {
    if (!load<U32>(frame, 56)) return;
    const U32 heap = load<U32>(frame, 64);
    const U64 pointer = load<U64>(heap ? heap : frame + 72, 0);
    F32 x, y;
    if (pointer == ~U64(0)) {
        if (!load<U8>(5774001, 0)) return;
        x = F32(S32(load<U32>(5773976, 0)));
        y = F32(S32(load<U32>(5773980, 0)));
    } else {
        const U32 count = load<U32>(5438160, 0);
        if (!count) return;
        const U32 data = load<U32>(5438168, 0);
        U32 contact = data ? data : 5438176;
        const U32 end = contact + count * 48;
        while (pointer != load<U64>(contact, 0)) {
            contact += 48;
            if (contact == end) return;
        }
        x = load<F32>(contact, 8);
        y = load<F32>(contact, 12);
    }

    const U32 packedpetal = load<U16>(cell, 24);
    const U32 first = load<U8>(5774225, 0);
    const U32 second = load<U8>(5774229, 0);
    if (first | second) {
        store<F32>(frame, 52, y);
        store<F32>(frame, 48, x);
        store<U64>(frame, 0, load<U64>(frame, 48));
        const U32 scratch = stackptr - 48;
        stackptr = scratch;
        equipfirstfree(scratch, packedpetal, frame);
        stackptr = scratch + 48;
        return;
    }

    // 從格子中心開始拖曳，不使用按下時的位置。
    const F32 ty = canvasview{canvas}.translatey();
    const F32 d = canvasview{canvas}.d();
    const F32 b = canvasview{canvas}.b();
    const F32 tx = canvasview{canvas}.translatex();
    const F32 ax = canvasview{canvas}.a() * 30.0f;
    const F32 cy = canvasview{canvas}.c() * 30.0f;
    store<F32>(frame, 48, tx + (ax + cy));
    store<F32>(frame, 52, ty + (b * 30.0f + d * 30.0f));
    store<U64>(frame, 8, load<U64>(frame, 48));
    startdrag(packedpetal, pointer, frame + 8);
}

INLINE U32 stock(U32 kind, U32 tier) {
    if (!clientstate::discoveryinit::get()) clientstate::discoveryinit::set(1);
    if (!clientstate::discoveryloaded::get()) {
        strings394();
        clientstate::discoveryloaded::set(1);
    }
    if (!clientstate::discoveryactive::get()) return 0;
    return load<U32>(5650824 + (kind * 10 + tier) * 4, 0);
}

INLINE bool hashighertier(U32 cell, U32 frame) {
    if (!load<U8>(cell, 26)) return false;
    const U32 current = load<U8>(cell, 25);
    for (U32 tier = current + 1; tier < 10; ++tier) {
        const U32 kind = load<U8>(cell, 24);
        const U32 count = stock(kind, tier);
        if (S32(equippedcount(kind, tier)) >= S32(count)) continue;
        store<U8>(frame, 681, tier);
        store<U8>(frame, 680, kind);
        store<U16>(frame, 20, load<U16>(frame, 680));
        if (matchessearch(frame + 20)) return true;
    }
    return false;
}

INLINE F64 animatescale(U32 cell, F64 target, F64 dt) {
    const F64 before = load<F64>(cell, 944);
    const F64 delta = target - before;
    const F64 rate = expmone(dt * (-0.013388613078852581));
    const F64 capped = __builtin_wasm_min_f64(-rate, 1.0);
    const F64 weight = rate > 0.0 ? 0.0 : capped;
    F64 scale = delta * weight + before;
    if (weight > 0.0 && scale == before) scale = nextfloat(before, target);
    store<F64>(cell, 944, scale);
    return scale;
}

// 保留齊次座標運算，包含乘零項。
INLINE void inset(U32 canvas) {
    canvasview{canvas}.setdirty(1);
    const F32 tx = canvasview{canvas}.translatex();
    const F32 a = canvasview{canvas}.a();
    const F32 c = canvasview{canvas}.c();
    canvasview{canvas}.settranslatex(tx + (a * 5.0f + c * 5.0f));
    canvasview{canvas}.setc(tx * 0.0f + (c + a * 0.0f));
    canvasview{canvas}.seta(tx * 0.0f + (a + c * 0.0f));
    const F32 ty = canvasview{canvas}.translatey();
    const F32 b = canvasview{canvas}.b();
    const F32 d = canvasview{canvas}.d();
    canvasview{canvas}.setb(ty * 0.0f + (b + d * 0.0f));
    canvasview{canvas}.setd(ty * 0.0f + (d + b * 0.0f));
    canvasview{canvas}.settranslatey(ty + (b * 5.0f + d * 5.0f));
}

INLINE void scaleaboutcentre(U32 cell, U32 canvas) {
    const F32 tx = canvasview{canvas}.translatex();
    const F32 a = canvasview{canvas}.a();
    const F32 c = canvasview{canvas}.c();
    const F32 x = tx + (a * 30.0f + c * 30.0f);
    canvasview{canvas}.settranslatex(x);
    const F32 ty = canvasview{canvas}.translatey();
    const F32 b = canvasview{canvas}.b();
    const F32 d = canvasview{canvas}.d();
    const F32 dy = ty * 0.0f + (b * 0.0f + d);
    canvasview{canvas}.setd(dy);
    const F32 cx = tx * 0.0f + (c + a * 0.0f);
    canvasview{canvas}.setc(cx);
    const F32 ax = tx * 0.0f + (a + c * 0.0f);
    canvasview{canvas}.seta(ax);
    const F32 y = ty + (b * 30.0f + d * 30.0f);
    canvasview{canvas}.settranslatey(y);
    const F32 by = ty * 0.0f + (b + d * 0.0f);
    canvasview{canvas}.setb(by);

    const F64 scale = load<F64>(cell, 944);
    canvasview{canvas}.setdirty(1);
    const F32 sy = y + (by * 0.0f + dy * 0.0f);
    const F32 factor = F32(scale);
    const F32 sb = y * 0.0f + (by * factor + dy * 0.0f);
    const F32 sd = y * 0.0f + (by * 0.0f + dy * factor);
    canvasview{canvas}.settranslatey(sy + (sb * -30.0f + sd * -30.0f));
    const F32 sx = x + (ax * 0.0f + cx * 0.0f);
    const F32 sa = x * 0.0f + (ax * factor + cx * 0.0f);
    const F32 sc = x * 0.0f + (ax * 0.0f + cx * factor);
    canvasview{canvas}.settranslatex(sx + (sa * -30.0f + sc * -30.0f));
    canvasview{canvas}.setd(sy * 0.0f + (sb * 0.0f + sd));
    canvasview{canvas}.setc(sx * 0.0f + (sa * 0.0f + sc));
    canvasview{canvas}.setb(sy * 0.0f + (sb + sd * 0.0f));
    canvasview{canvas}.seta(sx * 0.0f + (sa + sc * 0.0f));
}

INLINE void releasehitarea(U32 frame) {
    if (load<U8>(frame, 484)) {
        const U32 handle = load<U32>(frame, 480);
        if (handle != ~0u) {
            releasepathid(handle);
            store<U32>(frame, 480, ~0u);
        }
    }
    if (load<U8>(frame, 476)) {
        const U32 ref = load<U32>(frame, 468);
        if (ref) {
            const U32 count = load<U32>(ref, 0);
            store<U32>(ref, 0, count - 1);
            if (count == 1) {
                indirect371(ref + 4);
                freeblock(ref);
            }
        }
    }
    if (load<U8>(frame, 444) & 1) {
        const U32 p = load<U32>(frame, 436);
        if (p) freeblock(p);
    }
    if (load<U8>(frame, 368) & 1) {
        const U32 p = load<U32>(frame, 360);
        if (p) freeblock(p);
    }
    if (load<U8>(frame, 324) & 1) {
        const U32 p = load<U32>(frame, 316);
        if (p) freeblock(p);
    }
}

INLINE void drawinteractive(U32 cell, U32 canvas, U32 frame, F64 dt, bool stacked) {
    savecanvas(canvasview{canvas}.id());
    const U32 saved = copymemory((frame + 488) | 4u, canvas, 184);
    if (load<F64>(cell, 944) < 1.0) scaleaboutcentre(cell, canvas);
    const U32 key = load<U16>(cell, 24);
    U32 available = stock(key & 255, key >> 8);
    if (S32(available) > 0) {
        const U32 current = load<U16>(cell, 24);
        available -= equippedcount(current, current >> 8);
    }
    owners418(frame + 56, canvas, 0.0f, 0.0f, 60.0f, 60.0f);
    store<U8>(cell, 660, S32(available) > 0);
    owners426(cell + 32, frame + 56);
    releasehitarea(frame);
    if (S32(available) > 0) {
        firstpointer(frame + 56, cell + 32);
        startinteraction(cell, canvas, frame);
        freeblock(load<U32>(frame, 64));
    }
    store<U32>(cell, 760, stacked ? 1u : available);
    const U32 stamp = load<U32>(cell, 480);
    const U32 current = load<U32>(5438104, 0);
    const U32 active = load<U8>(cell, 474);
    store<U8>(cell, 684, stamp == current && active != 0);
    drawpetal(cell + 664, canvas, dt, 0);
    // 備份與還原的長度刻意不同。
    const U32 restored = copymemory(canvas, saved, 178);
    beginpath(load<U32>(restored, 228));
    restorecanvas(load<U32>(restored, 228));
}

INLINE void visit(U32 cell, U32 layout, U32 frame) {
    const U32 key = load<U16>(cell, 0);
    store<U16>(frame, 22, key);
    store<U16>(frame, 56, key);
    if (!matchessearch(frame + 22)) return;
    const U32 count = stock(key & 255, key >> 8);
    if (S32(count) <= 0 || S32(count - equippedcount(key, key >> 8)) <= 0) return;

    const U32 outer = load<U32>(layout, 24);
    store<U64>(frame, 40, load<U64>(outer, 16));
    store<U64>(frame, 32, load<U64>(outer, 8));
    store<U64>(frame, 24, load<U64>(outer, 0));
    inset(outer);
    const U32 canvas = load<U32>(layout, 24);
    const F64 dt = load<F64>(layout, 16);
    const bool stacked = hashighertier(cell, frame);
    const F64 scale = animatescale(cell, stacked ? 0.8 : 1.0, dt);
    if (!(scale <= 0.8001)) drawinteractive(cell, canvas, frame, dt, stacked);
    store<U64>(outer, 16, load<U64>(frame, 40));
    store<U64>(outer, 8, load<U64>(frame, 32));
    store<U64>(outer, 0, load<U64>(frame, 24));
    store<U8>(outer, 48, 1);
}
}

// 原函式 721
void drawinventorycell(U32 cell, U32 layout) {
    const U32 frame = clientmem::pushframe(688);
    inventory::cell::visit(cell, layout, frame);
    clientmem::popframe(frame, 688);
}

// 原函式 2048
void startdrag(U32 packedpetal, U64 pointer, U32 point) {
    const U32 record = inventory::cell::appendat(packedpetal, ~0u, point);
    const U64 xy = load<U64>(point, 0);
    const F64 now = clockms();
    store<U64>(record, 320, pointer);
    if (load<U8>(record, 376) != 8) store<U8>(record, 376, 8);
    store<U32>(record, 368, 0);
    store<U8>(record, 364, 0);
    store<U8>(record, 352, 0);
    store<F64>(record, 344, now);
    store<U64>(record, 336, xy);
    store<U64>(record, 328, xy);
    inventory::cell::setposition(record, xy);
}

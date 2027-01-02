#include "entities/snapshot.hpp"

namespace entities {
namespace {
constexpr U32 pageslots = 512;

// 兩條串列分別位於偏移 32 和 44，依序存放擁有者、前一筆與下一筆。
// 串列保存筆數、首筆與末筆，兩端以空指標結束。
void detach(U32 entity, U32 offset, U32 owner) {
    if (!owner) return;
    store<U32>(owner, 0, load<U32>(owner, 0) - 1);
    U32 next = load<U32>(entity, offset + 8);
    const U32 previous = load<U32>(entity, offset + 4);
    if (previous) {
        store<U32>(previous, 8, next);
        next = load<U32>(entity, offset + 8);
    } else {
        store<U32>(owner, 4, next);
    }
    store<U32>(next ? next + 4 : owner + 8, 0, previous);
}

void appendactive(U32 world, U32 entity) {
    const U32 node = entity + 32;
    store<U32>(world, 1372, load<U32>(world, 1372) + 1);
    entities::entityview{entity}.setactiveowner(world + 1372);
    const U32 tail = load<U32>(world, 1380);
    entities::entityview{entity}.setactivenext(0);
    entities::entityview{entity}.setactiveprev(tail);
    if (!load<U32>(world, 1376)) store<U32>(world, 1376, node);
    if (tail) store<U32>(tail, 8, node);
    store<U32>(world, 1380, node);
}

void resetheads(U32 entity) {
    store<U32>(entity, 24, entity + 16);
    store<U32>(entity, 20, entity + 16);
    entities::entityview{entity}.setreferenceprev(entity + 4);
    entities::entityview{entity}.setreferencenext(entity + 4);
}

void initializeslot(U32 entity, bool odd) {
    // 成對清除時，兩筆擁有者的清除次序不同。
    if (!odd) entities::entityview{entity}.setregistry(0);
    resetheads(entity);
    if (odd) entities::entityview{entity}.setregistry(0);
    store<U32>(entity, 16, entity);
    entities::entityview{entity}.setreferenceowner(entity);
    fillmemory(entity + 168, 0, 240);
    entities::entityview{entity}.setparentflags(0);
    for (U32 offset = 52; offset >= 28; offset -= 8) store<U64>(entity, offset, 0);
    for (U32 offset = 64; offset <= 112; offset += 8) store<U64>(entity, offset, 0);
}

U32 allocatepage(U32 cell, U32 registry, U32 handle) {
    constexpr U32 bytes = pageslots * slotbytes;
    const U32 page = fillmemory(newblock(bytes), 0, bytes);
    for (U32 i = 0; i < pageslots; ++i)
        initializeslot(page + i * slotbytes, i & 1u);
    store<U32>(cell, 0, page);
    // 以收到的控制代碼初始化，保留頁內索引。
    for (U32 i = 0; i < pageslots; ++i) {
        const U32 slot = load<U32>(cell, 0) + i * slotbytes;
        entities::entityview{slot}.setsnapshotflags(0);
        entities::entityview{slot}.sethandle((handle + i) & slotmask);
        entities::entityview{slot}.setregistry(registry);
    }
    return load<U32>(cell, 0);
}

// 先把有效參照轉到暫存串列，再移入登錄表。
void parkreferences(U32 entity, U32 frame, U32 table) {
    const U32 head = entity + 4;
    if (head == entities::entityview{entity}.referencenext()) return;
    const U32 temporary = frame + 16;
    store<U32>(frame, 16, entities::entityview{entity}.referenceowner());
    const U32 tail = entities::entityview{entity}.referenceprev();
    store<U32>(frame, 24, tail);
    store<U32>(tail, 4, temporary);
    store<U32>(frame, 20, head);
    entities::entityview{entity}.setreferenceprev(temporary);
    recordwriters1563(frame + 32, table, entity + 28);
    const U32 entry = load<U32>(frame, 36);
    const U32 pending = entry + 4;
    U32 next, previous;
    if (temporary == pending) {
        next = load<U32>(frame, 20);
        previous = load<U32>(frame, 24);
    } else {
        const U32 oldnext = load<U32>(entry, 8);
        U32 backlink = entry + 12;
        store<U32>(oldnext, 8, load<U32>(backlink, 0));
        store<U32>(load<U32>(entry, 12), 4, oldnext);
        store<U32>(entry, 12, pending);
        const U32 first = load<U32>(frame, 20);
        store<U32>(entry, 4, load<U32>(frame, 16));
        if (first == temporary) {
            store<U32>(entry, 8, pending);
        } else {
            store<U32>(entry, 8, first);
            store<U32>(entry, 12, load<U32>(frame, 24));
            store<U32>(first, 8, pending);
            backlink = load<U32>(frame, 24) + 4;
        }
        store<U32>(backlink, 0, pending);
        store<U32>(frame, 16, 0);
        store<U32>(frame, 24, temporary);
        store<U32>(frame, 20, temporary);
        next = previous = temporary;
    }
    store<U32>(next, 8, previous);
    store<U32>(load<U32>(frame, 24), 4, next);
}

void resolvepending(U32 world, U32 entity, U32 handle, U32 frame) {
    const U32 hash = handlehash(handle);
    const U32 entries = load<U32>(world, 1488);
    const U32 tags = load<U32>(world, 1484);
    const U32 mask = load<U32>(world, 1496);
    for (U32 pos = hash >> 7, step = 0;; pos += (step += 8)) {
        pos &= mask;
        const U64 group = load<U64>(tags + pos, 0);
        for (U64 bits = matchingtags(group, hash); bits; bits &= bits - 1) {
            const U32 index = (pos + (__builtin_ctzll(bits) >> 3)) & mask;
            const U32 entry = entries + index * 16;
            if (load<U32>(entry, 0) != handle) continue;
            if (index == mask) return;

            const U32 pending = entry + 4;
            U32 ref = pending;
            do {
                store<U32>(ref, 0, entities::entityview{entity}.referenceowner());
                ref = load<U32>(ref, 8);
            } while (ref != pending);
            const U32 tail = load<U32>(entry, 12);
            entities::entityview{entity}.setreferenceprev(tail);
            store<U32>(tail, 4, entity + 4);
            entities::entityview{entity}.setreferencenext(pending);
            store<U32>(entry, 12, entity + 4);
            recordwriters2419(frame + 32, world + 1484, U64(tags + index) | (U64(entry) << 32));
            return;
        }
        if (group & (~group << 6) & 0x8080808080808080ull) return;
    }
}

void unlinkhead(U32 entity, U32 offset) {
    const U32 next = load<U32>(entity, offset + 4);
    store<U32>(next, 8, load<U32>(entity, offset + 8));
    store<U32>(load<U32>(entity, offset + 8), 4, next);
}
}

void releasesnapshotslot(U32 world, U32 entity, U32 frame) {
    const U32 handle = entities::entityview{entity}.handle();
    parkreferences(entity, frame, world + 1484);
    recyclecomponents(entity);
    U32 ref = entity + 4;
    do {
        store<U32>(ref, 0, 0);
        ref = load<U32>(ref, 8);
    } while (ref != entity + 4);
    detach(entity, 44, entities::entityview{entity}.secondaryowner());
    detach(entity, 32, entities::entityview{entity}.activeowner());
    unlinkhead(entity, 16);
    unlinkhead(entity, 4);
    resetheads(entity);
    store<U32>(entity, 16, entity);
    entities::entityview{entity}.setreferenceowner(entity);
    fillmemory(entity + 168, 0, 240);
    // 重疊清除到偏移 60 為止，保留 61～63 與 120～167。
    store<U64>(entity, 53, 0);
    store<U64>(entity, 48, 0);
    store<U64>(entity, 40, 0);
    store<U64>(entity, 32, 0);
    for (U32 offset = 112; offset >= 64; offset -= 8) store<U64>(entity, offset, 0);
    entities::entityview{entity}.sethandle(handle & slotmask);
    entities::entityview{entity}.setregistry(world + 8);
    store<U32>(world, 1508, load<U32>(world, 1508) + 1);
}

U32 acquiresnapshotslot(U32 world, U32 handle, U32 frame) {
    const U32 cell = pagepointer(world, handle);
    U32 page = load<U32>(cell, 0);
    if (!page) page = allocatepage(cell, world + 8, handle);
    const U32 entity = page + (handle & 511u) * slotbytes;
    const U32 owner = entities::entityview{entity}.activeowner();
    // 以串列歸屬判斷是否啟用，不直接比較控制代碼。
    if (owner == world + 1372) {
        store<U8>(world, 1456, 0);
        store<U32>(world, 1448, load<U32>(world, 1448) + 1);
    } else {
        store<U8>(world, 1456, 1);
        store<U32>(world, 1444, load<U32>(world, 1444) + 1);
        entities::entityview{entity}.sethandle(handle);
        detach(entity, 32, owner);
        appendactive(world, entity);
        resolvepending(world, entity, handle, frame);
    }
    return entity;
}
}

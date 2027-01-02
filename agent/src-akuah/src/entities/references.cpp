#include "entities/registry.hpp"

namespace {
// 登錄表偏移 1476 暫存尚未解析的參照。
// 遮罩索引也是表尾標記，每筆紀錄的串列位於偏移 4。
U32 findpending(U32 table, U32 handle) {
    const U32 hash = entities::handlehash(handle);
    const U32 entries = load<U32>(table, 4);
    const U32 mask = load<U32>(table, 12);
    const U32 tags = load<U32>(table, 0);
    for (U32 pos = hash >> 7, step = 0;; pos += (step += 8)) {
        pos &= mask;
        const U64 group = load<U64>(tags + pos, 0);
        U64 matches = entities::matchingtags(group, hash);
        while (matches) {
            const U32 index = (pos + (__builtin_ctzll(matches) >> 3)) & mask;
            const U32 entry = entries + index * 16;
            if (load<U32>(entry, 0) == handle) return index == mask ? 0 : entry;
            matches &= matches - 1;
        }
        if (group & (~group << 6) & 0x8080808080808080ull) return 0;
    }
}

void emptyreference(U32 ref) {
    store<U32>(ref, 0, 0);
    store<U32>(ref, 8, ref);
    store<U32>(ref, 4, ref);
}

void unlinkreference(U32 ref) {
    const U32 next = load<U32>(ref, 4);
    store<U32>(next, 8, load<U32>(ref, 8));
    store<U32>(load<U32>(ref, 8), 4, next);
}

U32 registerpending(U32 frame, U32 table, U32 key) {
    emptyreference(frame);
    recordwriters1563(frame + 16, table, key);
    const U32 head = load<U32>(frame, 20) + 4;
    if (head != frame) {
        unlinkreference(head);
        store<U32>(head, 8, head);
        store<U32>(head, 4, head);
        const U32 first = load<U32>(frame, 4);
        store<U32>(head, 0, load<U32>(frame, 0));
        if (first == frame) {
            store<U32>(head, 4, head);
            store<U32>(head, 8, head);
        } else {
            store<U32>(head, 4, first);
            store<U32>(head, 8, load<U32>(frame, 8));
            store<U32>(first, 8, head);
            store<U32>(load<U32>(frame, 8), 4, head);
        }
        emptyreference(frame);
    }
    unlinkreference(frame);
    // 登錄時可能擴充空間，完成後重新取得位址。
    recordwriters1563(frame + 16, table, key);
    return load<U32>(frame, 20);
}

void appendreference(U32 ref, U32 owner) {
    const U32 head = owner + 4;
    store<U32>(ref, 0, 0);
    store<U32>(ref, 8, ref);
    store<U32>(ref, 0, load<U32>(head, 0));
    const U32 tail = load<U32>(head, 8);
    store<U32>(ref, 8, tail);
    store<U32>(tail, 4, ref);
    store<U32>(ref, 4, head);
    store<U32>(head, 8, ref);
}
}

// 原函式 608
void bindreference(U32 result, U32 registry, U32 key) {
    const U32 frame = clientmem::pushframe(32);
    const U32 handle = load<U32>(key, 0);
    if (handle <= entities::slotmask) {
        store<U32>(result, 0, 0);
        store<U32>(result, 4, result);
        store<U32>(result, 8, result);
    } else {
        U32 owner = entities::findslot(registry, handle);
        const U32 pending = registry + 1476;
        if (!owner) owner = findpending(pending, handle);
        if (!owner) owner = registerpending(frame, pending, key);
        appendreference(result, owner);
    }
    clientmem::popframe(frame, 32);
}

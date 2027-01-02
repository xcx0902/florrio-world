#pragma once
#include "flatset.hpp"

namespace slotmaps {
// 片段鍵由一個 U64 同時讀取位址與長度，不持有字串。
INLINE U32 sliceseed(U32 entry) {
    using namespace flatset;
    const U64 key = load<U64>(entry, 0);
    U32 data = U32(key);
    U32 left = U32(key >> 32);
    U32 hash, tail, part;
    if (left < 4u) {
        hash = left;
        tail = hash;
        goto remaining;
    }
    tail = left - 4u;
    if (tail & 4u) {
        hash = left;
        goto pairs;
    }
    hash = mixword(load<U32>(data, 0)) ^ (left * mixer);
    data += 4u;
    left = tail;
pairs:
    if (tail < 4u) goto remaining;
    do {
        part = mixword(load<U32>(data, 4));
        hash = part ^ ((mixword(load<U32>(data, 0)) ^ (hash * mixer)) * mixer);
        data += 8u;
        left -= 8u;
        tail = left;
    } while (left > 3u);
remaining:
    switch (tail - 1u) {
        case 2: hash ^= U32(load<U8>(data, 2)) << 16; [[fallthrough]];
        case 1: hash ^= U32(load<U8>(data, 1)) << 8; [[fallthrough]];
        case 0: hash = (hash ^ load<U8>(data, 0)) * mixer;
    }
    return hash;
}

INLINE void copyslice(U32 dest, U32 src) {
    store<U64>(dest, 0, load<U64>(src, 0));
    store<U32>(dest, 8, load<U32>(src, 8));
}

// 兩種鍵共用八位元組槽；命中只填結果，不覆寫原值。
template<flatset::layout kind> INLINE void ensure(U32 out, U32 base, U32 key) {
    using namespace flatset;
    // 只有這兩種八位元組布局可用此入口。
    static_assert(kind == layout::bytekeys || kind == layout::foldedpair);
    constexpr bool bytes = kind == layout::bytekeys;
    U32 slot = 0, first = 0, control = 0, mask = 0, bound = 0, tags = 0;
    U32 frame = 0, offset = 0, keyhash = 0, hash = 0, address = 0, check;
    U32 test, limit;
    U64 bits = 0, group = 0, matches;
    U32 second = 0;
    if constexpr (bytes) {
        first = load<U8>(key, 0);
        const U32 high = rotatekey(mixkey(first));
        second = load<U8>(key, 1);
        hash = fold(rotatekey(high ^ mixkey(second)));
    } else {
        first = load<U32>(key, 0);
        hash = fold((first & 32767u) ^ (first >> 15));
    }
    const U64 repeated = U64(hash & 127u) * ones;
    // 查找時 tags 指向元素區，frame 是候選槽號，slot 轉為記錄位址。
    slot = hash >> 7;
    tags = load<U32>(base, 4);
    control = load<U32>(base, 0);
    mask = load<U32>(base, 12);
search:;
    bound = slot & mask;
    group = load<U64>((control + bound), 0u);
    bits = flatset::candidates(group, repeated);
    if (bits) {
        do {
            frame = ((flatset::firstlane(bits)) + bound) & mask;
            slot = tags + (frame << 3);
            check = slot;
            if constexpr (bytes) {
                if (first == load<U8>(slot, 0) && load<U8>(slot, 1) == second) goto matched;
            } else if (load<U32>(check, 0) == first) goto matched;
            bits = (bits - 1ull) & bits;
            matches = bits;
        } while (matches != 0ull);
    }
    check = flatset::hasempty(group);
    if (!check) {
        offset = offset + 8u;
        slot = offset + bound;
        goto search;
    matched:;
        if (frame != 0xffffffffu) goto present;
    }
    // 未命中才申請槽。first 改存成長額度，frame 改存暫存區位址。
    first = 0u;
    frame = clientmem::pushframe(16);
    control = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    slot = flatset::probe(control, mask, hash);
    first = load<U32>(base, 20);
    if (first) goto claim;
    first = 0u;
    if (U32(load<U8>((slot + control), 0u)) == flatset::deleted) goto claim;
    control = 0u;
    mask = 0u;
    slot = load<U32>(base, 12);
    check = slot;
    if (!check) {
        if constexpr (bytes) rehashbytekeypairs(base, 1u);
        else rehashfoldedpairs(base, 1u);
        goto retry;
    }
    check = load<U32>(base, 8);
    if (check <= U32(U32(slot == 7u) ? 3u : ((slot - (slot >> 3)) >> 1))) {
        // 原地整理：control 是掃描索引，first 是探測起點，slot 是目標槽。
        flatset::preparetext(base);
        check = base;
        bound = load<U32>(base, 12);
        if (bound) {
            do {
                tags = load<U32>(base, 0);
                address = tags + control;
                if (U32(load<U8>(address, 0)) != flatset::deleted) goto advance;
                offset = control << 3;
                keyhash = flatset::entryhash<kind>((offset + load<U32>(base, 4)));
                first = (keyhash >> 7) & bound;
                slot = flatset::probe(tags, bound, keyhash);
                if ((bound & ((slot - first) ^ (control - first))) <= 7u) {
                    slot = keyhash & 127u;
                    store<U8>(address, 0, slot);
                    test = load<U32>(base, 0);
                    first = load<U32>(base, 12);
                    store<U8>((test + ((first & (control - 8u)) + (first & 7u))), 1u, slot);
                    goto advance;
                }
                first = slot + tags;
                mask = U32(load<U8>(first, 0));
                test = first;
                first = keyhash & 127u;
                store<U8>(test, 0, first);
                test = load<U32>(base, 0);
                bound = load<U32>(base, 12);
                store<U8>((test + ((bound & (slot - 8u)) + (bound & 7u))), 1u, first);
                first = load<U32>(base, 4);
                if (mask == flatset::empty) {
                    store<U64>((first + (slot << 3)), 0u, (load<U64>((first + offset), 0u)));
                    store<U8>((load<U32>(base, 0) + control), 0u, flatset::empty);
                    test = load<U32>(base, 0);
                    slot = load<U32>(base, 12);
                    store<U8>((test + ((slot & (control - 8u)) + (slot & 7u))), 1u, flatset::empty);
                    goto advance;
                }
                // 目標仍待整理：交換後重試目前的槽。
                mask = first + offset;
                bits = load<U64>(mask, 0);
                slot = slot << 3;
                store<U64>(mask, 0, (load<U64>((first + slot), 0u)));
                store<U64>((load<U32>(base, 4) + slot), 0u, bits);
                --control;
            advance:;
                ++control;
                test = control;
                bound = load<U32>(base, 12);
                limit = bound;
            } while (test != limit);
            test = U32(control == 7u) ? 6u : (control - (control >> 3));
            goto update;
        }
        test = 0u;
    update:;
        store<U32>(check, 20, (test - load<U32>(base, 8)));
        goto retry;
    }
    if constexpr (bytes) rehashbytekeypairs(base, ((slot << 1) | 1u));
    else rehashfoldedpairs(base, ((slot << 1) | 1u));
retry:;
    control = load<U32>(base, 0);
    probehashslot((frame + 8u), control, load<U32>(base, 12), hash);
    slot = load<U32>(frame, 8);
    first = load<U32>(base, 20);
claim:;
    store<U32>(base, 8, (load<U32>(base, 8) + 1u));
    store<U32>(base, 20, U32(first - U32(U32(load<U8>((slot + control), 0u)) == flatset::empty)));
    clientmem::popframe(frame, 16);
    // 重新讀取鍵。雙位元組鍵保留槽內 +2、+3 的原值。
    if constexpr (bytes) key = load<U16>(key, 0);
    else key = load<U32>(key, 0);
    first = slot;
    slot = first << 3;
    control = slot + load<U32>(base, 4);
    store<U32>(control, 4, 0u);
    if constexpr (bytes) store<U16>(control, 0, key);
    else store<U32>(control, 0, key);
    control = hash & 127u;
    store<U8>((first + load<U32>(base, 0)), 0u, control);
    key = 1u;
    check = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    store<U8>((check + ((mask & (first - 8u)) + (mask & 7u))), 1u, control);
    slot = load<U32>(base, 4) + slot;
    check = first + load<U32>(base, 0);
    goto result;
present:;
    key = 0u;
    check = control + frame;
result:;
    // 依序寫回新增旗標、記錄位址及控制位元組位址。
    base = check;
    store<U8>(out, 8, key);
    store<U32>(out, 4, slot);
    store<U32>(out, 0, base);
}
}

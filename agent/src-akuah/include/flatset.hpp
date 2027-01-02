#pragma once
#include "functions.hpp"

namespace flatset {
// 控制位元組的最高位為零時，低七位是已占用槽的雜湊標記。
constexpr U32 empty = 0x80u, deleted = 0xfeu, sentinel = 0xffu;
constexpr U64 highs = 0x8080808080808080ull, ones = 0x0101010101010101ull;
constexpr U32 emptycontrol = 4432112u, globaltext = 6245096u, startuptext = 5442820u;

INLINE U32 capacity(U32 mask) {
    return mask == 7u ? 6u : mask - (mask >> 3);
}

INLINE U64 available(U32 group) {
    const U64 tags = load<U64>(group, 0);
    return tags & (~tags << 7) & highs;
}

INLINE U32 firstlane(U64 bits) { return U32(__builtin_ctzg(bits, 64)) >> 3; }

// 以八槽為一組，步長依序為 8、16、24……；空槽與刪除槽都可用。
INLINE U32 probe(U32 control, U32 mask, U32 hash, U32& step) {
    U32 pos = (hash >> 7) & mask;
    U64 bits = available(control + pos);
    step = 0;
    if (!bits) {
        do {
            step += 8u;
            pos = (step + pos) & mask;
            bits = available(control + pos);
        } while (!bits);
    }
    return (firstlane(bits) + pos) & mask;
}

INLINE U32 probe(U32 control, U32 mask, U32 hash) {
    U32 step;
    return probe(control, mask, hash, step);
}

// 更新原槽後重讀表頭，寫入供跨界探測使用的鏡像標記。
INLINE void mark(U32 base, U32 control, U32 slot, U32 tag) {
    store<U8>(control + slot, 0, tag);
    const U32 current = load<U32>(base, 0);
    const U32 mask = load<U32>(base, 12);
    store<U8>(current + ((mask & 7u) + ((slot - 8u) & mask)), 1, tag);
}

// +0 控制區、+4 元素區、+8 數量、+12 遮罩、+20 剩餘成長額度。
INLINE void allocate(U32 base, U32 mask, U32 stride) {
    const U32 offset = (mask + 12u) & ~3u;
    const U32 control = newblock(offset + mask * stride);
    store<U32>(base, 0, control);
    store<U32>(base, 4, control + offset);
    store<U8>(fillmemory(control, empty, mask + 8u) + mask, 0, sentinel);
    store<U32>(base, 12, mask);
    store<U32>(base, 20, capacity(mask) - load<U32>(base, 8));
}

INLINE U32 fold(U32 value) {
    const U64 product = U64(value) * 3432918353ull;
    return U32((product >> 32) ^ product);
}

constexpr U32 mixer = 1540483477u;
INLINE U32 mixword(U32 value) {
    value *= mixer;
    return ((value >> 24) ^ value) * mixer;
}

INLINE U32 finishhash(U32 hash) {
    hash = ((hash >> 13) ^ hash) * mixer;
    return fold((hash >> 15) ^ hash);
}

INLINE U32 mixkey(U32 key) {
    return (((key * 3432918353u) >> 17) | (key * 380141568u)) * 461845907u;
}

INLINE U32 rotatekey(U32 value) {
    return __builtin_rotateleft32(value, 13u) * 5u - 430675100u;
}

enum class layout { word, foldedpair, bytekeys, triple, wordpair };

template<layout kind> INLINE U32 entryhash(U32 src) {
    if constexpr (kind == layout::word) {
        return finishhash(mixword(load<U32>(src, 0)) ^ (4u * mixer));
    } else if constexpr (kind == layout::foldedpair) {
        const U32 key = load<U32>(src, 0);
        return fold((key & 32767u) ^ (key >> 15));
    } else if constexpr (kind == layout::bytekeys) {
        const U32 first = rotatekey(mixkey(load<U8>(src, 0)));
        return fold(rotatekey(first ^ mixkey(load<U8>(src, 1))));
    } else if constexpr (kind == layout::triple) {
        return fold(load<U32>(src, 0));
    } else {
        const U32 second = mixkey(load<U32>(src, 4));
        return fold(rotatekey(second ^ load<U32>(src, 0)));
    }
}

template<layout kind> INLINE void rehash(U32 base, U32 mask) {
    constexpr U32 stride = kind == layout::word ? 4u : kind == layout::triple ? 12u : 8u;
    const U32 oldmask = load<U32>(base, 12);
    const U32 data = load<U32>(base, 4);
    const U32 previous = load<U32>(base, 0);
    allocate(base, mask, stride);
    if (!oldmask) return;
    U32 i = 0;
    do {
        if (load<S8>(i + previous, 0) >= 0) {
            const U32 control = load<U32>(base, 0);
            const U32 current = load<U32>(base, 12);
            const U32 src = data + i * stride;
            const U32 hash = entryhash<kind>(src);
            const U32 slot = probe(control, current, hash);
            mark(base, control, slot, hash & 127u);
            const U32 dest = load<U32>(base, 4) + slot * stride;
            if constexpr (stride == 4u) store<U32>(dest, 0, load<U32>(src, 0));
            else store<U64>(dest, 0, load<U64>(src, 0));
            if constexpr (stride == 12u) store<U32>(dest, 8, load<U32>(src, 8));
        }
    } while (++i != oldmask);
    freeblock(previous);
}

template<U32 base> INLINE void releasetext(U32 i) {
    U32 control = 0, mask = 0, entry = 0, index;
    mask = load<U32>(base + 12u, 0);
    if (mask) {
        control = load<U32>(base, 0);
        i = 0u;
        do {
            if (load<S8>(i + control, 0) < 0) goto next;
            entry = load<U32>(base + 4u, 0) + (i * 12u);
            if (S32(load<S8>(entry, 11)) >= 0) goto next;
            freeblock(load<U32>(entry, 0));
            control = load<U32>(base, 0);
            mask = load<U32>(base + 12u, 0);
        next:;
            ++i;
            index = i;
        } while (index != mask);
        freeblock(control);
        store<U64>(base + 4u, 0, 0ull);
        store<U32>(base, 0, emptycontrol);
        store<U32>(base + 20u, 0, 0u);
        store<U32>(base + 12u, 0, 0u);
    }
}

// 字串先讀指標、標記、長度。每兩個字一組，先讀取較高位址。
INLINE U32 texthashseed(U32 text) {
    U32 data, hash, left, tail, part;
    const U32 ptr = load<U32>(text, 0);
    const U32 tag = load<U8>(text, 11);
    const bool heap = S8(tag) < 0;
    data = heap ? ptr : text;
    const U32 length = load<U32>(text, 4);
    left = heap ? length : tag;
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

INLINE void movetext(U32 dest, U32 src) {
    store<U64>(dest, 0, load<U64>(src, 0));
    store<U32>(dest, 8, load<U32>(src, 8));
    store<U64>(src, 0, 0ull);
    store<U32>(src, 8, 0u);
}

INLINE U64 candidates(U64 group, U64 repeated) {
    const U64 diff = group ^ repeated;
    return ~diff & (diff - ones) & highs;
}

INLINE bool hasempty(U64 group) { return (group & (~group << 6) & highs) != 0; }

// 原地整理時，已占用槽暫記為 deleted，其他槽轉為 empty。
INLINE void preparegroup(U32 control, U32 offset) {
    const U64 high = load<U64>(control, offset) & highs;
    store<U64>(control, offset, ((high >> 7) + ~high) & 0xfefefefefefefefeull);
}

INLINE void preparetext(U32 base) {
    const U32 control = load<U32>(base, 0);
    const U32 mask = load<U32>(base, 12);
    const U32 end = control + mask;
    const U32 limit = end + 1u;
    if (limit != control) {
        U32 p = control;
        const U32 last = mask - 7u;
        const U32 prefix = ((last >> 3) + 1u) & 3u;
        if (prefix) {
            U32 i = 0;
            do {
                preparegroup(p, 0);
                p += 8u;
            } while (++i != prefix);
        }
        if (last >= 24u) {
            do {
                preparegroup(p, 0);
                preparegroup(p, 8);
                preparegroup(p, 16);
                preparegroup(p, 24);
                p += 32u;
            } while (p != limit);
        }
    }
    const U64 first = load<U64>(control, 0);
    store<U8>(end, 0, sentinel);
    store<U64>(end, 1, first);
}

// 透過原版暫存區交換兩個已有內容的字串；最後一步重新讀取資料區。
INLINE void swaptext(U32 base, U32 data, U32 offset, U32 slot, U32 scratch) {
    const U32 src = data + offset;
    store<U32>(scratch, 8, load<U32>(src, 8));
    store<U64>(scratch, 0, load<U64>(src, 0));
    store<U32>(src, 8, 0u);
    store<U64>(src, 0, 0ull);
    const U32 other = slot * 12u;
    const U32 dest = data + other;
    store<U32>(src, 8, load<U32>(dest, 8));
    store<U64>(src, 0, load<U64>(dest, 0));
    store<U64>(dest, 0, 0ull);
    store<U32>(dest, 8, 0u);
    const U32 target = load<U32>(base, 4) + other;
    store<U64>(target, 0, load<U64>(scratch, 0));
    store<U32>(target, 8, load<U32>(scratch, 8));
    store<U32>(scratch, 8, 0u);
    store<U64>(scratch, 0, 0ull);
}
}

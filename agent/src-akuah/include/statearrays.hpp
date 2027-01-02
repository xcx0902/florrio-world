#pragma once
#include "functions.hpp"

namespace statearrays {
// 連續陣列為三個位址；分塊佇列另有四個位址的指標表。
struct range {
    U32 base;

    INLINE U32 begin() const {
        return load<U32>(base, 0);
    }

    INLINE U32 end() const {
        return load<U32>(base, 4);
    }

    INLINE U32 limit() const {
        return load<U32>(base, 8);
    }

    INLINE void setend(U32 p) const {
        store<U32>(base, 4, p);
    }
    INLINE void replace(U32 first, U32 next, U32 stop) const {
        store<U32>(base, 8, stop);
        setend(next);
        store<U32>(base, 0, first);
    }
};

constexpr U32 statesize = 52u;
constexpr U32 perblock = 78u;
constexpr U32 blockbytes = statesize * perblock;

constexpr U32 recordsize = 12u;
constexpr U32 maxrecords = 357913941u;

// 雙端分塊佇列頭：所有地址與偏移均以位元組表示。
struct blockqueue_layout {
    static constexpr U32 blocktable = 0u;
    static constexpr U32 firstslot = 4u;
    static constexpr U32 endslot = 8u;
    static constexpr U32 tablelimit = 12u;
    static constexpr U32 startoffset = 16u;
    static constexpr U32 recordcount = 20u;
};

// 52 位元組狀態記錄：只為有跨路徑證據的欄位命名。
struct state_record_layout {
    static constexpr U32 selector = 0u;
    static constexpr U32 opaque8 = 8u;
    static constexpr U32 range12 = 16u;
    static constexpr U32 range8 = 28u;
    static constexpr U32 owner = 40u;
    static constexpr U32 tailbyte = 48u;
};

INLINE U32 recordcapacity(U32 old, U32 needed) {
    const U32 doubled = old << 1;
    return old < 178956970u
        ? (needed < doubled ? doubled : needed)
        : maxrecords;
}

// 覆寫現有元素時只寫兩個 U32 和一個旗標，不改動最後三個位元組。
INLINE void assignrecord(U32 dest, U32 offset, U32 src) {
    store<U32>(dest, offset, load<U32>(src, 0));
    store<U32>(dest, offset + 4u, load<U32>(src, 4));
    store<U8>(dest, offset + 8u, load<U8>(src, 8));
}

INLINE void assignprefix(U32 dest, U32 count, U32 src) {
    if (!count) return;
    const U32 prefix = count & 3u;
    U32 rest = count;
    if (prefix) {
        rest &= ~3u;
        U32 i = 0;
        do {
            assignrecord(dest, 0, src);
            dest += recordsize;
        } while (++i != prefix);
    }
    if (count - 1u < 3u) return;
    do {
        assignrecord(dest, 0, src);
        assignrecord(dest, 12, src);
        assignrecord(dest, 24, src);
        assignrecord(dest, 36, src);
        dest += 48u;
        rest -= 4u;
    } while (rest);
}

// 新建元素則完整複製 12 位元組。四筆一組時保留原來的讀寫次序。
INLINE void initrecord(U32 dest, U32 src) {
    store<U64>(dest, 0, load<U64>(src, 0));
    store<U32>(dest, 8, load<U32>(src, 8));
}

INLINE U32 fillrecords(U32 first, U32 bytes, U32 src) {
    const U32 last = bytes - recordsize;
    const U32 prefix = (udiv(last, recordsize) + 1u) & 3u;
    U32 dest = first;
    if (prefix) {
        U32 i = 0;
        do {
            initrecord(dest, src);
            dest += recordsize;
        } while (++i != prefix);
    }
    const U32 end = bytes + first;
    if (last >= 36u) {
        do {
            initrecord(dest, src);
            store<U32>(dest, 20, load<U32>(src, 8));
            store<U64>(dest, 12, load<U64>(src, 0));
            store<U32>(dest, 32, load<U32>(src, 8));
            store<U64>(dest, 24, load<U64>(src, 0));
            store<U64>(dest, 36, load<U64>(src, 0));
            store<U32>(dest, 44, load<U32>(src, 8));
            dest += 48u;
        } while (dest != end);
    }
    return end;
}

INLINE void takerange(U32 dest, U32 src, U32 offset) {
    store<U32>(dest, offset, load<U32>(src, offset));
    store<U32>(dest, offset + 4u, load<U32>(src, offset + 4u));
    store<U32>(dest, offset + 8u, load<U32>(src, offset + 8u));
    store<U32>(src, offset + 8u, 0u);
    store<U64>(src, offset, 0ull);
}

// 兩個子陣列一併移交。新項目和搬移舊項目的尾欄位順序不同。
template<bool New> INLINE void takestate(U32 dest, U32 src) {
    using layout = state_record_layout;
    store<U64>(dest, layout::selector, load<U64>(src, layout::selector));
    store<U64>(dest, layout::opaque8, load<U64>(src, layout::opaque8));
    takerange(dest, src, layout::range12);
    takerange(dest, src, layout::range8);
    if constexpr (New) {
        store<U8>(dest, layout::tailbyte, load<U8>(src, layout::tailbyte));
    }
    store<U64>(dest, layout::owner, load<U64>(src, layout::owner));
    if constexpr (!New) {
        store<U8>(dest, layout::tailbyte, load<U8>(src, layout::tailbyte));
    }
}

INLINE void copyeight(U32 dest, U32 src) {
    store<U32>(dest, 0, load<U32>(src, 0));
    store<U32>(dest, 4, load<U32>(src, 4));
    store<U32>(dest, 8, load<U32>(src, 8));
    store<U32>(dest, 12, load<U32>(src, 12));
    store<U32>(dest, 16, load<U32>(src, 16));
    store<U32>(dest, 20, load<U32>(src, 20));
    store<U32>(dest, 24, load<U32>(src, 24));
    store<U32>(dest, 28, load<U32>(src, 28));
}

// 每一槽存一個區塊的位址；先複製不足八槽的部分，再每次搬八槽。
INLINE U32 copyblocks(U32 dest, U32 src, U32 end) {
    if (src == end) return dest;
    const U32 used = end - src;
    const U32 stop = dest + (used & ~3u);
    const U32 last = used - 4u;
    const U32 prefix = ((last >> 2) + 1u) & 7u;
    if (prefix) {
        U32 i = 0;
        do {
            store<U32>(dest, 0, load<U32>(src, 0));
            src += 4u;
            dest += 4u;
        } while (++i != prefix);
    }
    if (last >= 28u) {
        do {
            statearrays::copyeight(dest, src);
            src += 32u;
            dest += 32u;
        } while (dest != stop);
    }
    return stop;
}

INLINE U32 tobytes(U32 slots) { return slots << 2; }
INLINE U32 halfshift(U32 space, U32 divisor) {
    const U32 slots = U32(S32(space) >> 2) + 1u;
    return tobytes(sdiv<S32>(slots, divisor));
}

// +0 配置起點、+4 第一個使用槽、+8 尾後槽、+12 配置終點。
INLINE void setblocks(
    U32 base, U32 buffer, U32 first, U32 end, U32 limit
) {
    using queue = blockqueue_layout;
    store<U32>(base, queue::tablelimit, limit);
    store<U32>(base, queue::endslot, end);
    store<U32>(base, queue::firstslot, first);
    store<U32>(base, queue::blocktable, buffer);
}

// 首塊移至尾端。容量溢位由呼叫端處理。
INLINE bool rotateblock(U32 base) {
    using queue = blockqueue_layout;
    U32 end, block, first, dest;
    U32 buffer, cursor, allocation, limit;
    end = load<U32>(base, queue::firstslot);
    block = load<U32>(end, 0);
    first = end + 4u;
    store<U32>(base, queue::firstslot, first);
    end = load<U32>(base, queue::endslot);
    if (end != load<U32>(base, queue::tablelimit)) {
        dest = end;
        goto append;
    }
    buffer = load<U32>(base, queue::blocktable);
    if (buffer < first) {
        cursor = end - first;
        buffer = halfshift(first - buffer, U32(-2));
        dest = first + buffer;
        if (end != first) {
            buffers447(dest, first, cursor);
            first = load<U32>(base, queue::firstslot);
        }
        dest = dest + cursor;
        store<U32>(base, queue::endslot, dest);
        store<U32>(base, queue::firstslot, first + buffer);
        goto append;
    }
    cursor = end == buffer
        ? 1u
        : U32(S32(end - buffer) >> (1 & 31));
    if (cursor >= 1073741824u) return false;
    dest = cursor << 2;
    allocation = newblock(dest);
    limit = allocation + dest;
    cursor = allocation + (cursor & ~3u);
    dest = statearrays::copyblocks(cursor, first, end);
    store<U32>(base, queue::tablelimit, limit);
    store<U32>(base, queue::endslot, dest);
    store<U32>(base, queue::firstslot, cursor);
    store<U32>(base, queue::blocktable, allocation);
    if (!buffer) goto append;
    freeblock(buffer);
    dest = load<U32>(base, queue::endslot);
append:;
    store<U32>(dest, 0, block);
    store<U32>(base, queue::endslot, load<U32>(base, queue::endslot) + 4u);
    return true;
}
}

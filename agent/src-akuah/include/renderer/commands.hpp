#pragma once
#include "functions.hpp"

namespace renderer {
// 瀏覽器與用戶端共用線性記憶體。只保存欄位的位址，擴充後再讀資料指標。
struct storage {
    U32 base;

    INLINE U32 size() const { return load<U32>(base, 0); }
    INLINE void resize(U32 count) const { store<U32>(base, 0, count); }
    INLINE U32 data() const { return load<U32>(base, 8); }

    template<U32 stride>
    INLINE U32 reserve(U32 capacity, U32 used, U32 needed) const {
        if (capacity >= needed) return data();
        capacity = capacity ? capacity * 2 : 64 / stride;
        while (capacity < needed) capacity *= 2;
        const U32 previous = data();
        const U32 buffer = allocblock(capacity * stride);
        const U32 copied = copymemory(buffer, previous, used * stride);
        freeblock(previous);
        store<U32>(base, 8, copied);
        store<U32>(base, 4, capacity);
        return buffer;
    }
};

struct handles {
    U32 next;
    storage freeids;

    INLINE U32 take() const {
        const U32 count = freeids.size();
        if (!count) {
            const U32 id = load<U32>(next, 0);
            store<U32>(next, 0, id + 1);
            return id;
        }
        const U32 id = load<U32>(freeids.data() + count * 4 - 4, 0);
        freeids.resize(count - 1);
        return id;
    }

    INLINE void release(U32 id) const {
        const U32 capacity = load<U32>(freeids.base, 4);
        const U32 count = freeids.size();
        const U32 buffer = freeids.reserve<4>(capacity, count, count + 1);
        store<U32>(buffer + count * 4, 0, id);
        freeids.resize(count + 1);
    }
};

INLINE handles canvases() { return {clientstate::canvasnextid::address, {clientstate::canvasfreecount::address}}; }
INLINE handles gradients() { return {clientstate::gradientnextid::address, {clientstate::gradientfreecount::address}}; }
INLINE handles images() { return {clientstate::imagenextid::address, {clientstate::imagefreecount::address}}; }
INLINE handles paths() { return {clientstate::pathnextid::address, {clientstate::pathfreecount::address}}; }

struct commands {
    static INLINE storage bytes() { return {clientstate::commandbytes::address}; }
    static constexpr U32 pending = clientstate::commandpending::address;
    U32 cursor;

    // 逐欄擴充，保留跨界時配置區塊的順序與未對齊寫入。
    template<class T>
    INLINE void append(T value, bool first = false) {
        if (load<U32>(pending, 0)) store<U32>(pending, 0, 0);
        const U32 limit = load<U32>(bytes().base, 4);
        if (first) cursor = bytes().size();
        const U32 end = cursor + sizeof(T);
        const U32 start = bytes().reserve<1>(limit, cursor, end);
        store<T>(start + cursor, 0, value);
        bytes().resize(end);
        cursor = end;
    }

    __attribute__((always_inline)) explicit commands(U8 opcode) : cursor(0) { append(opcode, true); }

    template<class... Args>
    INLINE void send(Args... fields) { (append(fields), ...); }
};
}

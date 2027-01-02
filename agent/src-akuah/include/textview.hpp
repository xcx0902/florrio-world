#pragma once

// 由 functions.hpp 在 freeblock 宣告後引入。這是非擁有的 12 位元組字串視圖。
// 保留原基址與偏移，避免在檢查位址溢位前先把兩者相加。
struct textview {
    U32 base;
    U32 offset = 0;

    INLINE bool external() const { return load<S8>(base, offset + 11u) < 0; }

    // 長度和資料指標各自先讀取對應的欄位，再讀標記；短字串也保留這次讀取。
    INLINE U32 size(U32& onheap) const {
        const U32 length = load<U32>(base, offset + 4u);
        const U32 tag = load<U8>(base, offset + 11u);
        onheap = tag >= 128u;
        return onheap ? length : tag;
    }

    INLINE U32 size() const {
        U32 onheap;
        return size(onheap);
    }

    INLINE U32 data() const {
        const U32 ptr = load<U32>(base, offset);
        return external() ? ptr : base + offset;
    }

    // 容量不含結尾零；只有長字串才讀容量欄位。
    INLINE U32 capacity() const {
        if (!external()) return 10u;
        return (load<U32>(base, offset + 8u) & 0x7fffffffu) - 1u;
    }

    // 只釋放長字串的緩衝區；呼叫端負責覆寫或丟棄原欄位。
    INLINE void release() const {
        if (external()) freeblock(load<U32>(base, offset));
    }
};

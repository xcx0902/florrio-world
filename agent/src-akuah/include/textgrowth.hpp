#pragma once
#include "runtime.hpp"

// 回傳包含結尾零的配置大小，而不是可用容量。
INLINE U32 textallocationbytes(U32 length) {
    // 含結尾零，長度恰好為 16 的倍數時仍需下一個區塊。
    return (length | 15u) + 1u;
}

// 呼叫端各自檢查長度上限。沿用共用記憶體中的兩個候選值與讀取順序。
INLINE U32 textgrowthbytes(U32 frame, U32 capacity, U32 extra) {
    if (capacity > 2147483622u) return 4294967279u;
    store<U32>(frame, 8, capacity << 1);
    store<U32>(frame, 12, capacity + extra);
    const U32 doubled = frame + 8u;
    const U32 needed = frame + 12u;
    const U32 minimum = load<U32>(needed, 0);
    const U32 chosen = minimum < load<U32>(doubled, 0) ? doubled : needed;
    const U32 length = load<U32>(chosen, 0);
    return length >= 11u ? (length | 15u) + 1u : 11u;
}

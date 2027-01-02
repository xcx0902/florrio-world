#include "functions.hpp"

// 原函式 6870
U32 stacksave() { return stackptr; }

// 原函式 6770
void stackrestore(U32 saved) { stackptr = saved; }

// 原函式 6667
U32 stackalloc(U32 bytes) {
    // 堆疊往低位址成長，配置後仍須對齊 16 位元組。
    constexpr U32 alignment = 16;
    const U32 next = (stackptr - bytes) & ~(alignment - 1u);
    stackptr = next;
    return next;
}

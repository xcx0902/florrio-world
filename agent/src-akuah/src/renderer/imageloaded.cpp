#include "functions.hpp"

// 原函式 6985
void imageloaded(U32 imageid, U32 width, U32 height) {
    constexpr U32 registry = 5634164;
    if (!load<U8>(registry, 12)) {
        store<U64>(registry, 0, 0);
        store<U32>(registry, 8, 0);
        store<U8>(registry, 12, 1);
    }
    // 圖片紀錄的串列節點位於偏移 28。
    U32 link = load<U32>(registry, 4);
    while (link) {
        const U32 record = link - 28;
        link = load<U32>(link, 8);
        if (load<U32>(record, 12) != imageid) continue;
        store<U32>(record, 24, height);
        store<U32>(record, 20, width);
        store<U8>(record, 16, 1);
    }
}

#pragma once
#include "functions.hpp"

namespace inventory {
constexpr U32 loadouts = 6244120, stock = 5650824;
constexpr U32 loadoutstride = 44, slotsperloadout = 20, raritycount = 10;

// 每格存種類和稀有度，末四個位元組記錄軌道設定。
// 依原順序分配庫存，前面的格子優先。
inline void restoreloadout(U32 frame, U32 index) {
    const U32 saved = loadouts + index * loadoutstride;
    const U32 slots = frame + 960, claimed = frame + 1120;
    store<U32>(slots, 40, load<U32>(saved, 40));
    for (U32 end = 40; end; end -= 8)
        store<U64>(slots, end - 8, load<U64>(saved, end - 8));
    fillmemory(claimed, 0, 4760); // 含空格共 119 種，每種十階，每階四個位元組。
    for (U32 i = 0; i < slotsperloadout; ++i) {
        const U32 slot = slots + 2 * i;
        const U32 kind = load<U8>(slot, 0);
        if (!kind) continue;
        const U32 row = kind * raritycount;
        U32 tier = load<U8>(slot, 1);
        for (U32 attempt = 0;; ++attempt) {
            const U32 offset = 4 * (row + tier);
            const U32 used = load<U32>(claimed, offset);
            const U32 descriptor = load<U16>(slot, 0);
            const U32 bucket = (descriptor & 255) * raritycount + (descriptor >> 8);
            if (used < load<U32>(stock, 4 * bucket)) {
                const U32 count = 4 * ((descriptor & 255) * raritycount + tier);
                store<U32>(claimed, count, load<U32>(claimed, count) + 1);
                break;
            }
            if (attempt == raritycount) {
                store<U16>(slot, 0, 0);
                break;
            }
            tier = raritycount - 1 - attempt;
            store<U8>(slot, 1, tier);
        }
    }
    indirect1582(load<F32>(slots, 40));
}

inline U32 unlockedslots(U32 player) {
    const S8 low = load<S8>(player, 33);
    const U32 high = load<U8>(player, 34);
    if (high & 8) return 20;
    if (high & 4) return 18;
    if (high & 2) return 16;
    if (high & 1) return 14;
    return low < 0 ? 12 : 10;
}
}

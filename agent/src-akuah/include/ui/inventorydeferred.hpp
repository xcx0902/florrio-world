#pragma once
#include "ui/inventoryloadout.hpp"

namespace inventory {
// 直接拖曳只向較低稀有度尋找，不會升階。
INLINE void selectdrag(U32 descriptor, U64 pointer, F32 x, F32 y,
                       U32& tier, U32& kind, U32& pending, U32& packed,
                       U64& coordinates, U64& source) {
    tier = load<U8>(descriptor, 1);
    for (;;) {
        kind = load<U8>(descriptor, 0);
        const U32 bucket = kind * raritycount + (tier & 255);
        const U32 count = load<U32>(stock + 4 * bucket, 0);
        if (count > equippedcount(kind, tier)) {
            if (!(pending & 255)) pending = 1;
            packed = (tier << 8) | kind;
            coordinates = U64(__builtin_bit_cast(U32, x)) | (U64(__builtin_bit_cast(U32, y)) << 32);
            source = pointer;
            return;
        }
        kind = S32(tier) > 0;
        --tier;
        if (!kind) return;
    }
}

// 走訪完再追加，避免擴充陣列造成原指標失效。
inline void commitdrag(U32 frame, U32 pending, U32 packed, U64 coordinates, U64 pointer) {
    if (!(pending & 255)) return;
    store<U64>(frame, 152, coordinates);
    store<U64>(frame, 664, coordinates);
    startdrag(packed, pointer, frame + 152);
}
}

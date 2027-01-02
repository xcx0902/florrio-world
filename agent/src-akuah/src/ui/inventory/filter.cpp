#include "ui/inventorygrid.hpp"
#include "ui/inventoryloadout.hpp"

namespace {
bool connectedprofile() {
    if (!clientstate::discoveryinit::get()) clientstate::discoveryinit::set(1);
    if (!clientstate::discoveryloaded::get()) {
        strings394();
        clientstate::discoveryloaded::set(1);
    }
    return clientstate::discoveryactive::get() != 0;
}

U32 quantity(U32 kind, U32 tier) {
    return load<U32>(inventory::stock + 4 * (kind * inventory::raritycount + tier), 0);
}
}

// 原函式 2050
U32 showtier(U32 tier) {
    const U32 frame = clientmem::pushframe(16);
    sortpetals();
    const U32 count = load<U8>(inventory::kindcount, 0);
    bool visible = false;
    for (U32 i = 0; i < count; ++i) {
        const U32 ptr = inventory::sortedkinds + i;
        const U32 kind = load<U8>(ptr, 0);
        if (!connectedprofile()) continue;
        const U32 total = quantity(kind, tier);
        if (S32(total) <= 0 || S32(total - equippedcount(load<U8>(ptr, 0), tier)) <= 0) continue;
        const U32 current = load<U8>(ptr, 0);
        const U32 packed = (tier << 8) | current;
        store<U16>(frame, 6, packed);
        store<U16>(frame, 8, packed);
        if (!matchessearch(frame + 6) || !connectedprofile()) continue;
        // 篩選會呼叫用戶端，回來後要重新確認庫存。
        const U32 updated = quantity(current, tier);
        if (S32(updated) > 0 && S32(updated - equippedcount(current, tier)) > 0) {
            visible = true;
            break;
        }
    }
    clientmem::popframe(frame, 16);
    return visible;
}

// 原函式 2052
U32 showkind(U32 kind) {
    const U32 frame = clientmem::pushframe(32);
    bool visible = false;
    for (U32 tier = 0; tier < inventory::raritycount; ++tier) {
        if (!connectedprofile() || !quantity(kind, tier)) continue;
        store<U8>(frame, 25, tier);
        store<U8>(frame, 24, kind);
        const U32 key = frame + 22 - 2 * tier;
        store<U16>(key, 0, load<U16>(frame, 24));
        if (matchessearch(key)) { visible = true; break; }
    }
    clientmem::popframe(frame, 32);
    return visible;
}

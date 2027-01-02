#include "functions.hpp"

namespace inventory {
constexpr U32 title = 6370744, rowcount = 5684276, rows = 5684280;
constexpr U32 colortable = 4423008;

// 高 32 位元存長度，低 32 位元存位址。
U32 translation(U32 cache, U32 scratch, U32 errorargs, U32 address, U32 length) {
    if (load<U8>(cache, 4)) return load<U32>(cache, 0);
    buffers386(scratch, U64(address) | (U64(length) << 32));
    U32 key = 0;
    if (load<U8>(scratch, 4)) key = load<U32>(scratch, 0);
    else {
        store<U32>(errorargs, 4, address);
        store<U32>(errorargs, 0, length);
        recordwriters381(376503, errorargs);
    }
    store<U32>(cache, 0, key);
    store<U8>(cache, 4, 1);
    return key;
}

void maketext(U32 dest, U32 view) {
    const U32 length = load<U32>(view, 4);
    if (length >= 0xfffffff0u) { abortapp(); __builtin_trap(); }
    const U32 source = load<U32>(view, 0);
    U32 buffer = dest;
    if (length < 11) store<U8>(dest, 11, length);
    else {
        const U32 capacity = (length + 16) & ~15u;
        buffer = newblock(capacity);
        store<U32>(dest, 8, capacity | 0x80000000u);
        store<U32>(dest, 0, buffer);
        store<U32>(dest, 4, length);
    }
    if (length) copymemory(buffer, source, length);
    store<U8>(buffer + length, 0, 0);
}

// 每列 256 位元組，標籤和樣式欄位部分重疊。
void appendtier(U32 frame, U32 tier) {
    const U32 count = load<U8>(rowcount, 0);
    const U32 row = rows + count * 256;
    store<U8>(row, 0, tier);
    store<U64>(row, 16, load<U64>(frame, 151));
    store<U64>(row, 24, load<U64>(frame, 159));
    store<U8>(row, 32, load<U8>(frame, 167));
    store<U32>(row, 36, load<U32>(frame, 28));
    store<U32>(row, 40, load<U32>(frame, 128));
    store<U32>(row, 43, load<U32>(frame, 131));
    store<U8>(row, 47, load<U8>(frame, 39));
    store<U32>(frame, 131, 0);
    store<U32>(frame, 128, 0);
    const U64 style = load<U64>(frame, 120);
    const U64 color = load<U64>(frame, 112);
    store<U64>(row, 140, 1ull << 32);
    store<U64>(row, 132, 0);
    store<U64>(row, 80, 1ull << 32);
    store<U8>(row, 66, 177);
    store<U8>(row, 68, tier);
    store<U8>(row, 69, tier);
    store<U32>(row, 72, 4521304);
    store<U32>(row, 76, 4521304);
    store<U32>(row, 88, 1);
    store<U8>(row, 92, 0);
    store<U8>(row, 128, 0);
    store<U8>(row, 148, 0);
    store<U16>(row, 64, 33097);
    store<U64>(row, 56, style);
    store<U64>(row, 48, color);
    copymemory(row + 149, frame + 8, 103);
    store<U8>(row, 252, 0);
    store<U16>(row, 253, load<U16>(frame, 168));
    store<U8>(row, 255, load<U8>(frame, 170));
    store<U8>(rowcount, 0, count + 1);
}
}

// 原函式 7701
U32 inventorytitle() {
    const U32 frame = clientmem::pushframe(80);
    if (!load<U8>(inventory::title, 16)) {
        const U32 key = inventory::translation(6370764, frame + 24, frame, 395813, 18);
        formatlabel(frame + 16, key, 0, 1);
        store<U8>(frame, 40, 0);
        store<U8>(frame, 32, 0);
        store<U8>(frame, 28, 0);
        store<U8>(frame, 24, 0);
        inventory::maketext(frame + 44, frame + 16);
        store<U16>(frame, 60, 0);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 0xffffff);
        store<U32>(frame, 76, 1);
        store<U32>(frame, 72, frame + 24);
        indirect625(inventory::title, frame + 72);
        if (load<S8>(frame, 55) < 0) freeblock(load<U32>(frame, 44));
        store<U8>(inventory::title, 16, 1);
    }
    clientmem::popframe(frame, 80);
    return inventory::title;
}

// 原函式 3898
void initinventoryrows(U32 ) {
    const U32 frame = clientmem::pushframe(192);
    const U64 formatargs = (1ull << 32) | (frame + 168);
    for (U32 tier = 10; tier-- > 0;) {
        const U32 key = inventory::translation(6370680, frame + 168, frame, 363464, 19);
        store<U8>(frame, 176, 15);
        store<U16>(frame, 168, tier << 8);
        formatlabel(frame + 184, key, formatargs, 1);
        store<U8>(frame, 24, 0);
        store<U8>(frame, 16, 0);
        store<U8>(frame, 12, 0);
        store<U8>(frame, 8, 0);
        const U32 color = inventory::colortable + tier * 3;
        store<U8>(frame, 114, load<U8>(color, 2));
        store<U16>(frame, 112, load<U16>(color, 0));
        inventory::maketext(frame + 28, frame + 184);
        store<U8>(frame, 42, load<U8>(frame, 114));
        store<U16>(frame, 40, load<U16>(frame, 112));
        store<U64>(frame, 48, 4710765211269055119ull);
        store<U8>(frame, 45, 0);
        store<U8>(frame, 44, 0);
        store<U8>(frame, 43, 0);
        store<U32>(frame, 128, load<U32>(frame, 32));
        store<U32>(frame, 131, load<U32>(frame, 35));
        store<U64>(frame, 159, load<U64>(frame, 16));
        store<U8>(frame, 167, load<U8>(frame, 24));
        store<U64>(frame, 151, load<U64>(frame, 8));
        store<U64>(frame, 120, load<U64>(frame, 48));
        store<U64>(frame, 112, load<U64>(frame, 40));
        inventory::appendtier(frame, tier);
    }
    clientmem::popframe(frame, 192);
}

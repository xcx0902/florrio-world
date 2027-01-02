#include "ui/inventorygrid.hpp"

namespace {
constexpr U32 sortdirty = 5721048, observer = 5721052, observers = 5989544;

void subscribetochanges() {
    if (load<U8>(5721064, 0)) return;
    store<U8>(sortdirty, 0, 1);
    store<U32>(observer, 0, observers);
    const U32 tail = load<U32>(observers, 8);
    store<U32>(observer, 4, tail);
    store<U32>(observers, 0, load<U32>(observers, 0) + 1);
    store<U32>(observer, 8, 0);
    if (!load<U32>(observers, 4)) store<U32>(observers, 4, observer);
    if (tail) store<U32>(tail, 8, observer);
    store<U32>(observers, 8, observer);
    store<U8>(5721064, 0, 1);
}

// 兩側都用 UI/Petal/SortName，但各有自己的翻譯快取。
void sortname(U32 frame, U32 kind, U32 cache, U32 errorargs, U32 view, U32 output, U32 dest) {
    const U32 key = inventory::translation(cache, frame + 56, errorargs, 395457, 17);
    store<U8>(frame, 64, 15);
    store<U16>(frame, 56, kind);
    formatlabel(view, key, (1ull << 32) | U64(frame + 56), 1);
    const U32 ptr = load<U32>(view, 0), size = load<U32>(view, 4);
    const U32 length = owners760(ptr, size, output);
    if (S32(length) < 0) {
        store<U32>(dest, 8, 0);
        store<U64>(dest, 0, 0);
        return;
    }
    const U32 raw = load<U32>(output, 0);
    U32 bytes = frame + 96;
    if (length >= 11) {
        const U32 capacity = (length + 16) & ~15u;
        bytes = newblock(capacity);
        store<U32>(frame, 104, capacity | 0x80000000u);
        store<U32>(frame, 96, bytes);
        store<U32>(frame, 100, length);
    } else store<U8>(frame, 107, length);
    if (length) copymemory(bytes, raw, length);
    store<U8>(bytes + length, 0, 0);
    freeblock(load<U32>(output, 0));
    store<U32>(dest, 8, load<U32>(frame, 104));
    store<U64>(dest, 0, load<U64>(frame, 96));
}
}

// 原函式 782
U32 beforepetal(U32 leftkind, U32 rightkind) {
    const U32 frame = clientmem::pushframe(112);
    const U32 left = frame + 80, right = frame + 40;
    sortname(frame, leftkind, 6562164, frame + 16, frame + 72, right, left);
    sortname(frame, rightkind, 6562172, frame, frame + 32, frame + 108, right);
    const S8 righttag = load<S8>(right, 11);
    const U32 rightsize = righttag < 0 ? load<U32>(right, 4) : U32(righttag);
    const U32 rawleftsize = load<U32>(left, 4);
    const S8 lefttag = load<S8>(left, 11);
    const U32 leftsize = lefttag < 0 ? rawleftsize : U32(lefttag);
    const U32 prefix = leftsize < rightsize ? leftsize : rightsize;
    U32 cmp = 0;
    if (prefix) {
        const U32 a = lefttag < 0 ? load<U32>(left, 0) : left;
        const U32 b = righttag < 0 ? load<U32>(right, 0) : right;
        cmp = comparebytes(a, b, prefix);
    }
    const bool before = cmp ? S32(cmp) < 0 : leftsize < rightsize;
    if (righttag < 0) freeblock(load<U32>(right, 0));
    if (lefttag < 0) freeblock(load<U32>(left, 0));
    clientmem::popframe(frame, 112);
    return before;
}

// 原函式 462
void sortpetals() {
    using namespace inventory;
    subscribetochanges();
    if (!load<U8>(5721185, 0)) {
        store<U8>(kindcount, 0, 0);
        store<U8>(5721185, 0, 1);
    }
    if (!load<U8>(sortdirty, 0)) return;
    store<U8>(sortdirty, 0, 0);
    constexpr U32 count = 118;
    for (U32 i = 0; i < count; ++i) store<U8>(sortedkinds, i, i + 1);
    store<U8>(kindcount, 0, count);
    // 穩定插入排序：同名項目保持原本的種類順序。
    for (U32 i = 1; i < count; ++i) {
        const U32 kind = load<U8>(sortedkinds, i);
        U32 j = i;
        while (j && beforepetal(kind, load<U8>(sortedkinds, j - 1))) {
            store<U8>(sortedkinds, j, load<U8>(sortedkinds, j - 1));
            --j;
        }
        store<U8>(sortedkinds, j, kind);
    }
}

#include "functions.hpp"

static constexpr U64 ones = 0x0101010101010101ull;
static constexpr U64 high = 0x8080808080808080ull;

static U64 emptybits(U64 group) {
    return group & (~group << 6) & high;
}

static void releasecallback(U32 entry) {
    const U32 ptr = load<U32>(entry, 24);
    const bool local = ptr == entry + 8;
    if (!local && !ptr) return;
    const U32 table = load<U32>(ptr, 0);
    const U32 slot = load<U32>(table + (local ? 16 : 20), 0);
    reinterpret_cast<void(*)(U32)>(slot)(ptr);
}

static void erasetimeout(U32 pos) {
    store<U32>(6303268, 0, load<U32>(6303268, 0) - 1);
    const U32 base = load<U32>(6303260, 0);
    const U32 mask = load<U32>(6303272, 0);
    const U32 prev = (pos - base - 8) & mask;

    // 探查鏈跨過這一格時，保留刪除記號。
    bool empty = false;
    const U64 left = emptybits(load<U64>(base + prev, 0));
    if (left) {
        const U64 right = emptybits(load<U64>(pos, 0));
        if (right) empty = __builtin_clzll(left) / 8 + __builtin_ctzll(right) / 8 < 8;
    }
    const U8 mark = empty ? 0x80 : 0xfe;
    store<U8>(pos, 0, mark);
    store<U8>(base + prev + (mask & 7), 1, mark);
    store<U32>(6303276, 0, load<U32>(6303276, 0) + empty);
}

static void firetimeout(U32 frame, U32 entry, U32 pos) {
    const U32 ptr = load<U32>(entry, 24);
    if (!ptr) {
        store<U32>(frame, 24, 0);
    } else if (ptr == entry + 8) {
        store<U32>(frame, 24, frame + 8);
        const U32 copy = load<U32>(load<U32>(ptr, 0), 12);
        reinterpret_cast<void(*)(U32, U32)>(copy)(ptr, frame + 8);
    } else {
        store<U32>(frame, 24, ptr);
        store<U32>(entry, 24, 0);
    }
    releasecallback(entry);
    erasetimeout(pos);

    const U32 callback = load<U32>(frame, 24);
    if (!callback) {
        browserhooks413();
        __builtin_trap();
    }
    const U32 run = load<U32>(load<U32>(callback, 0), 24);
    reinterpret_cast<void(*)(U32)>(run)(callback);
    releasecallback(frame);
}

static void findtimeout(U32 id, U32 frame) {
    const U64 product = U64(id) * 3432918353ull;
    const U64 hash = product ^ (product >> 32);
    const U64 tag = (hash & 127) * ones;
    const U32 entries = load<U32>(6303264, 0);
    const U32 base = load<U32>(6303260, 0);
    const U32 mask = load<U32>(6303272, 0);
    U32 start = (U32(hash) >> 7) & mask;
    U32 step = 0;
    for (;;) {
        const U64 group = load<U64>(base + start, 0);
        const U64 diff = group ^ tag;
        U64 matches = ~diff & (diff - ones) & high;
        while (matches) {
            const U32 index = (start + __builtin_ctzll(matches) / 8) & mask;
            const U32 entry = entries + index * 32;
            if (load<U32>(entry, 0) == id) {
                if (index != mask) firetimeout(frame, entry, base + index);
                return;
            }
            matches &= matches - 1;
        }
        if (emptybits(group)) return;
        step += 8;
        start = (start + step) & mask;
    }
}

// 原函式 6978
void timeoutfire(U32 id) {
    const U32 frame = stackptr -= 32;
    if (!(load<U8>(6303280, 0) & 1)) {
        store<U32>(6303260, 0, 4432144);
        store<U32>(6303264, 0, 0);
        store<U32>(6303268, 0, 0);
        store<U32>(6303272, 0, 0);
        store<U32>(6303276, 0, 0);
        store<U8>(6303280, 0, 1);
    }
    findtimeout(id, frame);
    clientmem::popframe(frame, 32);
}

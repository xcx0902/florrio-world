#pragma once
#include "functions.hpp"

namespace startup {
constexpr U32 argbegin = 6363980, argend = 6363984, arglimit = 6363988;
constexpr U32 argsize = 12, maxargs = 357913941;

[[noreturn]] inline void stop() {
    abortapp();
    __builtin_trap();
}

inline void initargs() {
    if (load<U8>(6363992, 0)) return;
    store<U32>(argend, 0, 0);
    store<U32>(argbegin, 0, 0);
    store<U32>(arglimit, 0, 0);
    store<U8>(6363992, 0, 1);
}

inline void clearargs(U32 end, U32 first) {
    while (end != first) {
        end -= argsize;
        if (load<S8>(end + 11, 0) < 0) freeblock(load<U32>(end, 0));
    }
}

// 短字串直接放在參數欄位，長字串才另外配置空間。
inline void writearg(U32 slot, U32 text) {
    const U32 size = textlength(text);
    if (size >= 0xfffffff0u) stop();
    U32 data = slot;
    if (size < 11) {
        store<U8>(slot, 11, size);
    } else {
        const U32 bytes = (size + 16) & ~15u;
        data = newblock(bytes);
        store<U32>(slot, 8, bytes | 0x80000000u);
        store<U32>(slot, 0, data);
        store<U32>(slot, 4, size);
    }
    if (size) copymemory(data, text, size);
    store<U8>(data + size, 0, 0);
}

inline void appendarg(U32 text) {
    U32 end = load<U32>(argend, 0);
    const U32 limit = load<U32>(arglimit, 0);
    if (end < limit) {
        writearg(end, text);
        store<U32>(argend, 0, end + argsize);
        return;
    }
    U32 first = load<U32>(argbegin, 0);
    const U32 count = sdiv<S32>(end - first, argsize);
    if (count + 1 > maxargs) stop();
    const U32 capacity = sdiv<S32>(limit - first, argsize);
    U32 space = capacity >= 178956970 ? maxargs : capacity * 2;
    if (space < count + 1) space = count + 1;
    if (space > maxargs) { browserhooks413(); __builtin_trap(); }
    const U32 buffer = space ? newblock(space * argsize) : 0;
    U32 slot = buffer + count * argsize;
    writearg(slot, text);
    const U32 next = slot + argsize;

    // 寫入時可能重新配置記憶體，搬移前再讀一次舊範圍。
    end = load<U32>(argend, 0);
    first = load<U32>(argbegin, 0);
    for (U32 p = end; p != first;) {
        p -= argsize;
        slot -= argsize;
        store<U64>(slot, 0, load<U64>(p, 0));
        store<U32>(slot, 8, load<U32>(p, 8));
        store<U64>(p, 0, 0);
        store<U32>(p, 8, 0);
    }
    store<U32>(argend, 0, next);
    store<U32>(argbegin, 0, slot);
    store<U32>(arglimit, 0, buffer + space * argsize);
    clearargs(end, first);
    if (first) freeblock(first);
}

inline void readargs(U32 argc, U32 argv) {
    initargs();
    const U32 end = load<U32>(argend, 0);
    const U32 first = load<U32>(argbegin, 0);
    clearargs(end, first);
    store<U32>(argend, 0, first);
    if (!argv) return;
    for (U32 i = 1; S32(i) < S32(argc); ++i) {
        const U32 text = load<U32>(argv + 4 * i, 0);
        if (text) appendarg(text);
    }
}

inline void checkargs() {
    initargs();
    U32 p = load<U32>(argbegin, 0);
    const U32 end = load<U32>(argend, 0);
    for (; p != end; p += argsize) {
        const U32 length = load<U32>(p, 4);
        const U32 tag = load<U8>(p, 11);
        if ((tag >= 128 ? length : tag) != 15) continue;
        const U32 data = load<U32>(p, 0);
        if (comparebytes(tag >= 128 ? data : p, 402004, 15)) continue;
        // --generate-data 只在原生除錯版使用。
        recordwriters381(376005, 0);
        exitapp(1);
        __builtin_trap();
    }
}
}

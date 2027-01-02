#include "functions.hpp"

// 原函式 6982
U32 oncopy() {
    U32 value0 = 0, value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(5438100u, 0);
    if (value6) {
        value2 = load<U32>(value6, 640);
        value1 = load<U32>(value6, 644);
        value0 = value1 < value2;
        value4 = value0 ? value2 : value1;
        value7 = value0 ? value1 : value2;
        value5 = value4 - value7;
        word0 = value5;
        if (word0 >= 4294967280u) goto done2;
        value2 = U32(load<S8>(value6, 667));
        value1 = load<U32>(value6, 656);
        if (value5 >= 11u) {
            value4 = (value5 + 16u) & 4294967280u;
            value0 = newblock(value4);
            store<U32>(frame, 8, (value4 | 2147483648u));
            store<U32>(frame, 0, value0);
            store<U32>(frame, 4, value5);
            goto done5;
        }
        store<U8>(frame, 11, value5);
        value0 = frame;
        if (!(value4 == value7)) {
        done5:;
            word0 = copymemory(value0, U32(U32(U32(S32(value2) < 0) ? value1 : (value6 + 656u)) + value7), value5);
        }
        store<U8>((value0 + value5), 0u, 0u);
        value2 = load<U32>(6568176u, 0);
        word0 = value2;
        if (!word0) {
            sdlerror(369433u, 0u);
            goto done7;
        }
        word0 = load<U32>(frame, 0);
        word2 = S32(load<S8>(frame, 11)) < 0;
        value0 = word2 ? word0 : frame;
        value1 = value0 ? value0 : 4601969u;
        value0 = load<U32>(value2, 324);
        if (value0) {
            word0 = reinterpret_cast<U32(*)(U32, U32)>(value0)(value2, value1);
            goto done7;
        }
        value0 = load<U32>(value2, 396);
        if (value0) {
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        value4 = textlength(value1) + 1u;
        word1 = clientstate::allocatehook::get();
        value0 = reinterpret_cast<U32(*)(U32)>(word1)((value4 ? value4 : 1u));
        if (value0) {
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            word0 = copymemory(value0, value1, value4);
        }
        store<U32>(value2, 396, value0);
    done7:;
        value2 = load<U32>(5438100u, 0);
        value1 = load<U32>(value2, 640);
        value4 = load<U32>(value2, 644);
        value0 = value1 > value4;
        word0 = value0 ? value1 : value4;
        value0 = value0 ? value4 : value1;
        value1 = word0 - value0;
        word0 = load<U32>(value2, 656);
        word2 = S32(load<S8>(value2, 667)) < 0;
        value4 = (word2 ? word0 : (value2 + 656u)) + value0;
        textview{frame}.release();
        value0 = allocblock((value1 + 1u));
        store<U8>((copymemory(value0, value4, value1) + value1), 0u, 0u);
    }
    clientmem::popframe(frame, 16);
    return value0;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"

// 原函式 6981
U32 oncut() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    frame = clientmem::pushframe(48);
    value1 = load<U32>(5438100u, 0);
    word0 = value1;
    if (!word0) goto done4;
    value2 = load<U32>(value1, 628);
    word0 = value2;
    if (word0 == 4294967295u) {
        value3 = load<U32>(value1, 644);
        value2 = load<U32>(value1, 640);
        goto done5;
    }
    store<U32>(frame, 0, value2);
    store<U32>(frame, 4, (frame + 16u));
    store<U32>(frame, 8, (frame + 32u));
    word0 = browserint(4622086u, 443514u, frame);
    value2 = load<U32>(frame, 16);
    value3 = load<U32>(frame, 32);
    store<U32>(value1, 644, value3);
    store<U32>(value1, 640, value2);
done5:;
    if (value2 == value3) goto done4;
    value3 = load<U32>(5438100u, 0);
    value2 = load<U32>(value3, 640);
    value1 = load<U32>(value3, 644);
    value4 = value1 < value2;
    value5 = value4 ? value2 : value1;
    value4 = value4 ? value1 : value2;
    value1 = value5 - value4;
    word0 = value1;
    if (!(word0 >= 4294967280u)) {
        value6 = U32(load<S8>(value3, 667));
        value7 = load<U32>(value3, 656);
        if (value1 >= 11u) {
            value5 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value5);
            store<U32>(frame, 40, (value5 | 2147483648u));
            store<U32>(frame, 32, value2);
            store<U32>(frame, 36, value1);
            goto done8;
        }
        store<U8>(frame, 43, value1);
        value2 = frame + 32u;
        if (!(value4 == value5)) {
        done8:;
            word0 = copymemory(value2, U32(U32(U32(S32(value6) < 0) ? value7 : (value3 + 656u)) + value4), value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        value2 = load<U32>(6568176u, 0);
        word0 = value2;
        if (!word0) {
            sdlerror(369433u, 0u);
            goto done10;
        }
        word0 = load<U32>(frame, 32);
        word2 = S32(load<S8>(frame, 43)) < 0;
        value1 = word2 ? word0 : (frame + 32u);
        value1 = value1 ? value1 : 4601969u;
        value3 = load<U32>(value2, 324);
        if (value3) {
            word0 = reinterpret_cast<U32(*)(U32, U32)>(value3)(value2, value1);
            goto done10;
        }
        value3 = load<U32>(value2, 396);
        if (value3) {
            word0 = value3;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        value3 = textlength(value1) + 1u;
        word1 = clientstate::allocatehook::get();
        value4 = reinterpret_cast<U32(*)(U32)>(word1)((value3 ? value3 : 1u));
        if (value4) {
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            word0 = copymemory(value4, value1, value3);
        }
        store<U32>(value2, 396, value4);
    done10:;
        browserhooks2453(load<U32>(5438100u, 0));
        store<U32>(frame, 24, load<U32>(frame, 40));
        store<U64>(frame, 16, load<U64>(frame, 32));
        value2 = U32(load<U8>(frame, 27));
        value1 = load<U32>(frame, 20);
        store<U8>(frame, 28, 1u);
        word0 = value1;
        value1 = S32((value2 << 24)) >> (24 & 31);
        value3 = S32(value1) < 0;
        value2 = value3 ? word0 : value2;
        value4 = allocblock((value2 + 1u));
        value5 = load<U32>(frame, 16);
        store<U8>(((copymemory(value4, (value3 ? value5 : (frame + 16u)), value2)) + value2), 0u, 0u);
        if (S32(value1) >= 0) goto done3;
        freeblock(value5);
        goto done3;
    done4:;
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 16, 0u);
    done3:;
        clientmem::popframe(frame, 48);
        return value4;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"

static void finishget(U32 id, U32 result) {
    if (!load<U8>(6302900, 0)) {
        store<U64>(6302880, 0, 0);
        store<U32>(6302876, 0, 1);
        store<U64>(6302888, 0, 0);
        store<U32>(6302896, 0, 0x3f800000);
        store<U8>(6302900, 0, 1);
    }
    indirect2455(id, result);
}

static void replacebytes(U32 dst, U32 src, U32 size) {
    U32 capacity = size ? 64 : 0;
    while (capacity < size) capacity *= 2;
    const U32 data = capacity ? allocblock(capacity) : 0;
    const U32 copy = copymemory(data, src, size);
    store<U64>(dst, 0, 0);
    freeblock(load<U32>(dst, 12));
    store<U32>(dst, 12, copy);
    store<U32>(dst, 8, capacity);
    store<U32>(dst, 4, size);
}

static void dropbytes(U32 dst) {
    store<U32>(dst, 4, 0);
    freeblock(load<U32>(dst, 12));
}

// 原函式 6994
void authgetdone(U32 id, U32 ok, U32 text, U32 length,
                              U32 first, U32 nfirst, U32 second, U32 nsecond,
                              U32 name, U32 nname, U32 last, U32 nlast) {
    const U32 frame = stackptr -= 80;
    if (!ok) {
        finishget(id, 0);
    } else {
        fillmemory(frame + 8, 0, 72);
        assigntextbytes(frame + 8, text, length);
        replacebytes(frame + 20, first, nfirst);
        replacebytes(frame + 36, second, nsecond);
        assigntextbytes(frame + 52, name, nname);
        replacebytes(frame + 64, last, nlast);
        finishget(id, frame + 8);

        dropbytes(frame + 64);
        if (load<S8>(frame, 63) < 0) freeblock(load<U32>(frame, 52));
        dropbytes(frame + 36);
        dropbytes(frame + 20);
        if (load<S8>(frame, 19) < 0) freeblock(load<U32>(frame, 8));
    }
    clientmem::popframe(frame, 80);
}

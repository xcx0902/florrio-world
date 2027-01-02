#include "functions.hpp"

static void finishcreate(U32 id, U32 result) {
    if (!load<U8>(6302872, 0)) {
        store<U64>(6302852, 0, 0);
        store<U32>(6302848, 0, 1);
        store<U64>(6302860, 0, 0);
        store<U32>(6302868, 0, 0x3f800000);
        store<U8>(6302872, 0, 1);
    }
    indirect2456(id, result);
}

static void copybytes(U32 dst, U32 src, U32 size) {
    U32 capacity = size ? 64 : 0;
    while (capacity < size) capacity *= 2;
    const U32 data = capacity ? allocblock(capacity) : 0;
    const U32 copy = copymemory(data, src, size);
    store<U32>(dst, 12, copy);
    store<U32>(dst, 8, capacity);
    store<U32>(dst, 4, size);
}

// 原函式 6996
void authcreatedone(U32 id, U32 ok, U32 first, U32 nfirst,
                                 U32 second, U32 nsecond, U32 value, U32 text, U32 length) {
    const U32 frame = stackptr -= 48;
    if (!ok) {
        finishcreate(id, 0);
    } else {
        store<U32>(frame, 44, 0);
        store<U64>(frame, 36, 0);
        copybytes(frame, first, nfirst);
        store<U32>(frame, 0, 0);
        copybytes(frame + 16, second, nsecond);
        store<U32>(frame, 32, value);
        store<U32>(frame, 16, 0);
        assigntextbytes(frame + 36, text, length);
        finishcreate(id, frame);

        if (load<S8>(frame, 47) < 0) freeblock(load<U32>(frame, 36));
        store<U32>(frame, 20, 0);
        freeblock(load<U32>(frame, 28));
        store<U32>(frame, 4, 0);
        freeblock(load<U32>(frame, 12));
    }
    clientmem::popframe(frame, 48);
}

#include "functions.hpp"

// 原函式 442
void resetcanvas(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    frame = clientmem::pushframe(32);
    if (load<U32>(input, 228) == 4294967295u) {
        newcanvas(input, 1u, 1u);
    }
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 4575657221408423936ull);
    store<U64>(frame, 8, 1065353216ull);
    value1 = input + 24u;
    if (comparebytes(value1, (frame + 8u), 24u)) {
        store<U64>(value1, 0, load<U64>(frame, 8));
        store<U64>(value1, 16, load<U64>(frame, 24));
        store<U64>(value1, 8, load<U64>(frame, 16));
        store<U8>(input, 48, 1u);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        value8 = load<U32>(input, 228);
        value1 = clientstate::commandcapacity::get();
        word0 = value1;
        value3 = clientstate::commandbytes::get();
        value5 = value3 + 1u;
        if (word0 >= value5) {
            value1 = clientstate::commanddata::get();
            goto done5;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value2 = value1;
            value1 = value2 << 1;
        } while (value2 < value5);
        value4 = clientstate::commanddata::get();
        value1 = allocblock(value2);
        copydest = copymemory(value1, value4, value3);
        freeblock(value4);
        clientstate::commanddata::set(copydest);
        clientstate::commandcapacity::set(value2);
    done5:;
        store<U8>((value1 + value3), 0u, 5u);
        clientstate::commandbytes::set(value5);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        value1 = clientstate::commandcapacity::get();
        word0 = value1;
        value3 = value3 + 5u;
        if (word0 >= value3) {
            value1 = clientstate::commanddata::get();
            goto done9;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value2 = value1;
            value1 = value2 << 1;
        } while (value2 < value3);
        value4 = clientstate::commanddata::get();
        value1 = allocblock(value2);
        copydest2 = copymemory(value1, value4, value5);
        freeblock(value4);
        clientstate::commanddata::set(copydest2);
        clientstate::commandcapacity::set(value2);
    done9:;
        store<U32>((value1 + value5), 0u, value8);
        clientstate::commandbytes::set(value3);
    }
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value8 = load<U32>(input, 228);
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = clientstate::commandbytes::get();
    value5 = value3 + 1u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done13;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest3 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value2);
done13:;
    store<U8>((value1 + value3), 0u, 17u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = value3 + 5u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done17;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest4 = copymemory(value1, value4, value5);
    freeblock(value4);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(value2);
done17:;
    store<U32>((value1 + value5), 0u, value8);
    clientstate::commandbytes::set(value3);
    if (load<U8>(input, 177)) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    clientmem::popframe(frame, 32);
}

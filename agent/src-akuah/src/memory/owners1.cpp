#include "functions.hpp"
#include "textgrowth.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 370
U32 owners370(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 443412u);
    recordwriters2444(input);
    freeblock(load<U32>(input, 576));
    store<U64>(input, 568, 0ull);
    store<U32>(input, 576, 0u);
    freeblock(load<U32>(input, 520));
    store<U64>(input, 512, 0ull);
    store<U32>(input, 520, 0u);
    freeblock(load<U32>(input, 464));
    store<U64>(input, 456, 0ull);
    store<U32>(input, 464, 0u);
    if (!load<U8>(input, 432)) goto done2;
    value1 = load<U32>(input, 428);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 428, 4294967295u);
done2:;
    if (!load<U8>(input, 424)) goto done3;
    value1 = load<U32>(input, 416);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 392)) & 1u)) goto done4;
    value1 = load<U32>(input, 384);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 316)) & 1u)) goto done5;
    value1 = load<U32>(input, 308);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 272)) & 1u)) goto done6;
    value1 = load<U32>(input, 264);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    return input;
}

// 原函式 382
U32 owners382(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 copydest6;
    U32 copydest7;
    U32 copydest10;
    U32 copydest11;
    U32 copydest18;
    U32 value7 = 0, value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest8;
    U32 copydest9;
    U32 copydest12;
    U32 copydest13;
    U32 copydest14;
    U32 copydest15;
    U32 copydest16;
    U32 copydest17;
    U32 copydest19;
    U32 copydest20;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 real1, real2, real3;
    frame = clientmem::pushframe(192);
    value8 = input + 420u;
    if (load<U8>(input, 424)) goto done2;
    store<U8>(input, 424, 1u);
    store<U32>(input, 420, 4294967295u);
    if (load<U8>(input, 416)) {
        value1 = load<U32>(input, 408);
        goto done3;
    }
    owners471((frame + 88u), input, 0u);
    if (!load<U8>(input, 416)) goto done5;
    value1 = load<U32>(input, 408);
    word0 = value1;
    if (!word0) goto done5;
    value5 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value5 - 1u));
    if (value5 != 1u) goto done5;
    indirect371((value1 + 4u));
    freeblock(value1);
done5:;
    value1 = load<U32>(frame, 88);
    store<U32>(frame, 88, 0u);
    store<U32>(input, 408, value1);
    value5 = U32(load<U16>(frame, 92));
    store<U8>(input, 416, 1u);
    store<U16>(input, 412, value5);
done3:;
    store<U32>(frame, 88, load<U32>(value1, 36));
    input = load<U32>(value1, 56);
    value5 = load<U32>(value1, 52);
    store<U32>(frame, 92, value5);
    store<U32>(frame, 96, (input + value5));
    input = load<U32>(value1, 44);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 104, 0ull);
    store<U16>(frame, 152, 0u);
    store<U32>(frame, 100, (input ? (input - 4u) : 0u));
repeat6:;
    switch (((recordwriters1079((frame + 88u), (frame + 48u))) - 1u)) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done9;
        case 3: goto done8;
        case 4: goto done7;
        case 5: goto done2;
        default: goto done12;
    }
done12:;
    value10 = load<F32>(frame, 52);
    value11 = load<F32>(frame, 48);
    value5 = load<U32>(value8, 0);
    if (value5 == 4294967295u) {
        input = clientstate::pathfreecount::get();
        if (input) {
            word0 = (clientstate::pathfreeids::get() + (input << 2)) - 4u;
            value5 = load<U32>(word0, 0);
            clientstate::pathfreecount::set((input - 1u));
            goto done14;
        }
        value5 = clientstate::pathnextid::get();
        clientstate::pathnextid::set((value5 + 1u));
    done14:;
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        input = clientstate::commandcapacity::get();
        word0 = input;
        value2 = clientstate::commandbytes::get();
        value3 = value2 + 1u;
        if (word0 >= value3) {
            value1 = clientstate::commanddata::get();
            goto done17;
        }
        value1 = input ? (input << 1) : 64u;
        do {
            input = value1;
            value1 = input << 1;
        } while (input < value3);
        value4 = clientstate::commanddata::get();
        value1 = allocblock(input);
        copydest = copymemory(value1, value4, value2);
        freeblock(value4);
        clientstate::commanddata::set(copydest);
        clientstate::commandcapacity::set(input);
    done17:;
        store<U8>((value1 + value2), 0u, 61u);
        clientstate::commandbytes::set(value3);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        input = clientstate::commandcapacity::get();
        word0 = input;
        value2 = value2 + 5u;
        if (word0 >= value2) {
            value1 = clientstate::commanddata::get();
            goto done21;
        }
        value1 = input ? (input << 1) : 64u;
        do {
            input = value1;
            value1 = input << 1;
        } while (input < value2);
        value4 = clientstate::commanddata::get();
        value1 = allocblock(input);
        copydest2 = copymemory(value1, value4, value3);
        freeblock(value4);
        clientstate::commanddata::set(copydest2);
        clientstate::commandcapacity::set(input);
    done21:;
        store<U32>((value1 + value3), 0u, value5);
        clientstate::commandbytes::set(value2);
        store<U32>(value8, 0, value5);
    }
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = clientstate::commandbytes::get();
    value2 = value3 + 1u;
    if (word0 >= value2) {
        value1 = clientstate::commanddata::get();
        goto done25;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value2);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest3 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(input);
done25:;
    store<U8>((value1 + value3), 0u, 63u);
    clientstate::commandbytes::set(value2);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value4 = value3 + 5u;
    if (word0 >= value4) {
        value1 = clientstate::commanddata::get();
        goto done29;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value4);
    value7 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest4 = copymemory(value1, value7, value2);
    freeblock(value7);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(input);
done29:;
    store<U32>((value1 + value2), 0u, value5);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value5 = value3 + 9u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done33;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value5);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest5 = copymemory(value1, value2, value4);
    freeblock(value2);
    clientstate::commanddata::set(copydest5);
    clientstate::commandcapacity::set(input);
done33:;
    store<F32>((value1 + value4), 0u, value11);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value3 + 13u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done37;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest6 = copymemory(value1, value2, value5);
    freeblock(value2);
    clientstate::commanddata::set(copydest6);
    clientstate::commandcapacity::set(input);
done37:;
    store<F32>((value1 + value5), 0u, value10);
    clientstate::commandbytes::set(value3);
    goto repeat6;
done11:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = load<U32>(value8, 0);
    value10 = load<F32>(frame, 60);
    value11 = load<F32>(frame, 56);
    input = clientstate::commandcapacity::get();
    word0 = input;
    value5 = clientstate::commandbytes::get();
    value3 = value5 + 1u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done41;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest7 = copymemory(value1, value2, value5);
    freeblock(value2);
    clientstate::commanddata::set(copydest7);
    clientstate::commandcapacity::set(input);
done41:;
    store<U8>((value1 + value5), 0u, 64u);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value2 = value5 + 5u;
    if (word0 >= value2) {
        value1 = clientstate::commanddata::get();
        goto done45;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value2);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest8 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest8);
    clientstate::commandcapacity::set(input);
done45:;
    store<U32>((value1 + value3), 0u, value7);
    clientstate::commandbytes::set(value2);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value5 + 9u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done49;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest9 = copymemory(value1, value4, value2);
    freeblock(value4);
    clientstate::commanddata::set(copydest9);
    clientstate::commandcapacity::set(input);
done49:;
    store<F32>((value1 + value2), 0u, value11);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value5 = value5 + 13u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done53;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value5);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest10 = copymemory(value1, value2, value3);
    freeblock(value2);
    clientstate::commanddata::set(copydest10);
    clientstate::commandcapacity::set(input);
done53:;
    store<F32>((value1 + value3), 0u, value10);
    clientstate::commandbytes::set(value5);
    goto repeat6;
done10:;
    word0 = load<U32>(value8, 0);
    real1 = load<F32>(frame, 56);
    real2 = load<F32>(frame, 60);
    real3 = load<F32>(frame, 64);
    quadraticstoredpath(word0, real1, real2, real3, load<F32>(frame, 68));
    goto repeat6;
done9:;
    word0 = load<U32>(frame, 100);
    value10 = load<F32>(word0, 0);
    store<U64>(frame, 160, load<U64>(frame, 48));
    store<U64>(frame, 168, load<U64>(frame, 56));
    store<U64>(frame, 176, load<U64>(frame, 64));
    value11 = value10 - value10;
    store<F32>(frame, 184, (U32(value10 > 0.0f) ? (U32(value11 == value11) ? value10 : 1.0f) : 1.0f));
    value5 = recordwriters1561((frame + 160u), frame, 1u);
    value1 = 0u;
    do {
        word0 = load<U32>(value8, 0);
        input = frame + (value1 << 4);
        real1 = load<F32>(input, 8);
        real2 = load<F32>(input, 12);
        real3 = load<F32>(input, 16);
        quadraticstoredpath(word0, real1, real2, real3, load<F32>(input, 20));
        ++value1;
        word0 = value1;
    } while (word0 != value5);
    goto repeat6;
done8:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = load<U32>(value8, 0);
    value10 = load<F32>(frame, 76);
    value11 = load<F32>(frame, 72);
    value12 = load<F32>(frame, 68);
    value13 = load<F32>(frame, 64);
    value14 = load<F32>(frame, 60);
    value15 = load<F32>(frame, 56);
    input = clientstate::commandcapacity::get();
    word0 = input;
    value5 = clientstate::commandbytes::get();
    value3 = value5 + 1u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done58;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest11 = copymemory(value1, value2, value5);
    freeblock(value2);
    clientstate::commanddata::set(copydest11);
    clientstate::commandcapacity::set(input);
done58:;
    store<U8>((value1 + value5), 0u, 69u);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value2 = value5 + 5u;
    if (word0 >= value2) {
        value1 = clientstate::commanddata::get();
        goto done62;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value2);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest12 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest12);
    clientstate::commandcapacity::set(input);
done62:;
    store<U32>((value1 + value3), 0u, value7);
    clientstate::commandbytes::set(value2);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value5 + 9u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done66;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest13 = copymemory(value1, value4, value2);
    freeblock(value4);
    clientstate::commanddata::set(copydest13);
    clientstate::commandcapacity::set(input);
done66:;
    store<F32>((value1 + value2), 0u, value15);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value2 = value5 + 13u;
    if (word0 >= value2) {
        value1 = clientstate::commanddata::get();
        goto done70;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value2);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest14 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest14);
    clientstate::commandcapacity::set(input);
done70:;
    store<F32>((value1 + value3), 0u, value14);
    clientstate::commandbytes::set(value2);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value5 + 17u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done74;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest15 = copymemory(value1, value4, value2);
    freeblock(value4);
    clientstate::commanddata::set(copydest15);
    clientstate::commandcapacity::set(input);
done74:;
    store<F32>((value1 + value2), 0u, value13);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value2 = value5 + 21u;
    if (word0 >= value2) {
        value1 = clientstate::commanddata::get();
        goto done78;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value2);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest16 = copymemory(value1, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest16);
    clientstate::commandcapacity::set(input);
done78:;
    store<F32>((value1 + value3), 0u, value12);
    clientstate::commandbytes::set(value2);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value5 + 25u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done82;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest17 = copymemory(value1, value4, value2);
    freeblock(value4);
    clientstate::commanddata::set(copydest17);
    clientstate::commandcapacity::set(input);
done82:;
    store<F32>((value1 + value2), 0u, value11);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value5 = value5 + 29u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done86;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value5);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest18 = copymemory(value1, value2, value3);
    freeblock(value2);
    clientstate::commanddata::set(copydest18);
    clientstate::commandcapacity::set(input);
done86:;
    store<F32>((value1 + value3), 0u, value10);
    clientstate::commandbytes::set(value5);
    goto repeat6;
done7:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = load<U32>(value8, 0);
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = clientstate::commandbytes::get();
    value5 = value3 + 1u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done90;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value5);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest19 = copymemory(value1, value2, value3);
    freeblock(value2);
    clientstate::commanddata::set(copydest19);
    clientstate::commandcapacity::set(input);
done90:;
    store<U8>((value1 + value3), 0u, 70u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    input = clientstate::commandcapacity::get();
    word0 = input;
    value3 = value3 + 5u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done94;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value3);
    value2 = clientstate::commanddata::get();
    value1 = allocblock(input);
    copydest20 = copymemory(value1, value2, value5);
    freeblock(value2);
    clientstate::commanddata::set(copydest20);
    clientstate::commandcapacity::set(input);
done94:;
    store<U32>((value1 + value5), 0u, value4);
    clientstate::commandbytes::set(value3);
    goto repeat6;
done2:;
    clientmem::popframe(frame, 192);
    return value8;
}

// 原函式 418
void owners418(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5, F32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, word0;
    U64 value13 = 0;
    frame = clientmem::pushframe(1296);
    store<U8>((frame + 1270u), 0u, 0u);
    value10 = frame + 1240u;
    store<U32>(value10, 0, (frame + 1176u));
    value11 = frame + 1164u;
    store<U32>(value11, 0, (frame + 1132u));
    store<U64>((frame + 1244u), 0u, 137438953472ull);
    store<U64>((frame + 1168u), 0u, 274877906944ull);
    store<U8>((frame + 1288u), 0u, 0u);
    value7 = frame + 1280u;
    store<U8>(value7, 0, 0u);
    store<U16>(frame, 1268, 0u);
    store<U32>(frame, 1264, 4294967295u);
    store<U16>(frame, 1252, 0u);
    store<U64>(frame, 1124, 274877906944ull);
    store<U8>(frame, 1284, 0u);
    store<U8>(frame, 1272, 0u);
    store<U64>(frame, 1256, 4ull);
    value8 = frame + 864u;
    store<U32>(frame, 1120, value8);
    store<F32>(frame, 436, arg4);
    store<F32>(frame, 444, (arg4 + arg6));
    store<F32>(frame, 432, arg3);
    store<F32>(frame, 440, (arg3 + arg5));
    value8 = recordwriters519(value8, (frame + 432u), 0u, 0u);
    if (load<U8>(value7, 0)) {
        value7 = load<U32>(frame, 1272);
        if (!value7) goto done3;
        value9 = load<U32>(value7, 0);
        store<U32>(value7, 0, (value9 - 1u));
        if (value9 != 1u) goto done3;
        indirect371((value7 + 4u));
        freeblock(value7);
    done3:;
        store<U8>(frame, 1280, 0u);
    }
    if (load<U8>(frame, 1288)) {
        value7 = load<U32>(frame, 1284);
        if (value7 != 4294967295u) {
            releasepathid(value7);
            store<U32>(frame, 1284, 4294967295u);
        }
        store<U8>(frame, 1288, 0u);
    }
    value7 = frame + 432u;
    owners1595(value7, arg2, value8);
    value7 = owners516(value8, value7);
    if (!load<U8>(frame, 856)) goto done6;
    arg2 = load<U32>(frame, 852);
    if (arg2 == 4294967295u) goto done6;
    releasepathid(arg2);
    store<U32>(frame, 852, 4294967295u);
done6:;
    if (!load<U8>(frame, 848)) goto done7;
    arg2 = load<U32>(frame, 840);
    if (!arg2) goto done7;
    value8 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value8 - 1u));
    if (value8 != 1u) goto done7;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done7:;
    if (!(U32(load<U8>(frame, 816)) & 1u)) goto done8;
    arg2 = load<U32>(frame, 808);
    if (!arg2) goto done8;
    freeblock(arg2);
done8:;
    if (!(U32(load<U8>(frame, 740)) & 1u)) goto done9;
    arg2 = load<U32>(frame, 732);
    if (!arg2) goto done9;
    freeblock(arg2);
done9:;
    if (!(U32(load<U8>(frame, 696)) & 1u)) goto done10;
    arg2 = load<U32>(frame, 688);
    if (!arg2) goto done10;
    freeblock(arg2);
done10:;
    value8 = frame + 1252u;
    value9 = frame + 1120u;
    if (load<U8>(frame, 1280)) {
        arg2 = load<U32>(frame, 1272);
        goto done11;
    }
    owners471((frame + 432u), value7, 0u);
    if (!load<U8>(frame, 1280)) goto done13;
    arg2 = load<U32>(frame, 1272);
    if (!arg2) goto done13;
    value12 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value12 - 1u));
    if (value12 != 1u) goto done13;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done13:;
    arg2 = load<U32>(frame, 432);
    store<U32>(frame, 1272, arg2);
    store<U32>(frame, 432, 0u);
    store<U16>(value7, 412, U32(load<U16>(frame, 436)));
    store<U8>(frame, 1280, 1u);
done11:;
    arg3 = load<F32>(arg2, 68);
    arg4 = load<F32>(arg2, 60);
    store<U64>(frame, 260, 274877906944ull);
    store<U32>(frame, 256, frame);
    arg2 = browserhooks502((frame + 256u), value9);
    store<U64>(frame, 304, 274877906944ull);
    value9 = frame + 300u;
    store<U32>(value9, 0, (frame + 268u));
    value11 = browserhooks501(value9, value11);
    store<U64>(frame, 380, 137438953472ull);
    value9 = frame + 376u;
    store<U32>(value9, 0, (frame + 312u));
    value10 = browserhooks500(value9, value10);
    store<U32>(frame, 403, load<U32>(value8, 15));
    store<U64>(frame, 396, load<U64>(value8, 8));
    value13 = load<U64>(value8, 0);
    store<U8>(frame, 416, 0u);
    store<U64>(frame, 388, value13);
    store<U8>(frame, 408, 0u);
    if (load<U8>(frame, 1280)) {
        store<U32>(frame, 408, load<U32>(frame, 1272));
        store<U32>(frame, 1272, 0u);
        store<U16>(frame, 412, U32(load<U16>(value7, 412)));
        store<U8>(frame, 416, 1u);
    }
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 420, 0u);
    if (load<U8>(frame, 1288)) {
        store<U32>(frame, 420, load<U32>(frame, 1284));
        store<U32>(frame, 1284, 4294967295u);
        store<U8>(frame, 424, 1u);
    }
    store<F32>(arg1, 0, ((arg3 - arg4) / arg5));
    store<U64>(arg1, 264, 274877906944ull);
    value7 = arg1 + 260u;
    store<U32>(value7, 0, (arg1 + 4u));
    word0 = browserhooks502(value7, arg2);
    store<U64>(arg1, 308, 274877906944ull);
    value7 = arg1 + 304u;
    store<U32>(value7, 0, (arg1 + 272u));
    word0 = browserhooks501(value7, value11);
    store<U64>(arg1, 384, 137438953472ull);
    value7 = arg1 + 380u;
    store<U32>(value7, 0, (arg1 + 316u));
    word0 = browserhooks500(value7, value10);
    store<U32>(arg1, 407, load<U32>(frame, 403));
    store<U64>(arg1, 400, load<U64>(frame, 396));
    store<U64>(arg1, 392, load<U64>(frame, 388));
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 412, 0u);
    value7 = load<U8>(frame, 416);
    if (value7) {
        value8 = load<U32>(frame, 408);
        store<U32>(frame, 408, 0u);
        store<U32>(arg1, 412, value8);
        value8 = U32(load<U16>(frame, 412));
        store<U8>(arg1, 420, 1u);
        store<U16>(arg1, 416, value8);
    }
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 424, 0u);
    if (load<U8>(frame, 424)) {
        store<U32>(arg1, 424, load<U32>(frame, 420));
        store<U32>(frame, 420, 4294967295u);
        store<U8>(arg1, 428, 1u);
    }
    if (!value7) goto done18;
    arg1 = load<U32>(frame, 408);
    if (!arg1) goto done18;
    value7 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (value7 - 1u));
    if (value7 != 1u) goto done18;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done18:;
    if (!(U32(load<U8>(frame, 384)) & 1u)) goto done19;
    arg1 = load<U32>(value10, 0);
    if (!arg1) goto done19;
    freeblock(arg1);
done19:;
    if (!(U32(load<U8>(frame, 308)) & 1u)) goto done20;
    arg1 = load<U32>(value11, 0);
    if (!arg1) goto done20;
    freeblock(arg1);
done20:;
    if (!(U32(load<U8>(frame, 264)) & 1u)) goto done21;
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done21;
    freeblock(arg1);
done21:;
    if (!load<U8>(frame, 1288)) goto done22;
    arg1 = load<U32>(frame, 1284);
    if (arg1 == 4294967295u) goto done22;
    releasepathid(arg1);
    store<U32>(frame, 1284, 4294967295u);
done22:;
    if (!load<U8>(frame, 1280)) goto done23;
    arg1 = load<U32>(frame, 1272);
    if (!arg1) goto done23;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done23;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done23:;
    if (!(U32(load<U8>(frame, 1248)) & 1u)) goto done24;
    arg1 = load<U32>(frame, 1240);
    if (!arg1) goto done24;
    freeblock(arg1);
done24:;
    if (!(U32(load<U8>(frame, 1172)) & 1u)) goto done25;
    arg1 = load<U32>(frame, 1164);
    if (!arg1) goto done25;
    freeblock(arg1);
done25:;
    if (!(U32(load<U8>(frame, 1128)) & 1u)) goto done26;
    arg1 = load<U32>(frame, 1120);
    if (!arg1) goto done26;
    freeblock(arg1);
done26:;
    clientmem::popframe(frame, 1296);
}

// 原函式 420
U32 owners420(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    switch ((load<U32>(input, 0) - 3u)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done4;
        default: goto done2;
    }
done6:;
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    if (S32(load<S8>(value1, 11)) >= 0) goto done3;
    freeblock(load<U32>(value1, 0));
    goto done3;
done5:;
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 0);
    if (!value2) goto done3;
    value4 = value2;
    value3 = load<U32>(value1, 4);
    word1 = value3;
    if (value2 != word1) {
        do {
            value3 = owners420((value3 - 16u));
            word0 = value3;
        } while (word0 != value2);
        value4 = load<U32>(value1, 0);
    }
    store<U32>(value1, 4, value2);
    freeblock(value4);
    goto done3;
done4:;
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    if (!load<U32>(value1, 12)) goto done3;
    do {
        word0 = load<U32>(value1, 0) + value3;
        if (S32(load<S8>(word0, 0)) < 0) goto done10;
        value2 = load<U32>(value1, 4) + (value3 << 5);
        word0 = owners420((value2 + 16u));
        textview{value2}.release();
    done10:;
        ++value3;
        word0 = value3;
    } while (word0 != load<U32>(value1, 12));
    freeblock(load<U32>(value1, 0));
    store<U32>(value1, 20, 0u);
    store<U32>(value1, 12, 0u);
    store<U64>(value1, 4, 0ull);
    store<U32>(value1, 0, 4428592u);
done3:;
    freeblock(value1);
done2:;
    return input;
}

// 原函式 424
void owners424(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(432);
    store<U8>(frame, 406, 0u);
    value3 = frame + 376u;
    store<U32>(value3, 0, (frame + 312u));
    value2 = frame + 300u;
    store<U32>(value2, 0, (frame + 268u));
    store<U64>(frame, 380, 137438953472ull);
    store<U64>(frame, 304, 274877906944ull);
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 416, 0u);
    store<U16>(frame, 404, 0u);
    store<U32>(frame, 400, 4294967295u);
    store<U16>(frame, 388, 0u);
    store<U64>(frame, 260, 274877906944ull);
    store<U8>(frame, 420, 0u);
    store<U8>(frame, 408, 0u);
    store<U64>(frame, 392, 4ull);
    store<U32>(frame, 256, frame);
    store<U64>(input, 264, 274877906944ull);
    value4 = input + 260u;
    store<U32>(value4, 0, (input + 4u));
    store<U32>(input, 0, 1065353216u);
    word0 = browserhooks502(value4, (frame + 256u));
    store<U64>(input, 308, 274877906944ull);
    value4 = input + 304u;
    store<U32>(value4, 0, (input + 272u));
    word0 = browserhooks501(value4, value2);
    store<U64>(input, 384, 137438953472ull);
    value2 = input + 380u;
    store<U32>(value2, 0, (input + 316u));
    word0 = browserhooks500(value2, value3);
    store<U32>(input, 407, load<U32>(frame, 403));
    store<U64>(input, 400, load<U64>(frame, 396));
    store<U64>(input, 392, load<U64>(frame, 388));
    store<U8>(input, 420, 0u);
    store<U8>(input, 412, 0u);
    value3 = load<U8>(frame, 416);
    if (value3) {
        value2 = load<U32>(frame, 408);
        store<U32>(frame, 408, 0u);
        store<U32>(input, 412, value2);
        value2 = U32(load<U16>(frame, 412));
        store<U8>(input, 420, 1u);
        store<U16>(input, 416, value2);
    }
    store<U8>(input, 428, 0u);
    store<U8>(input, 424, 0u);
    if (load<U8>(frame, 424)) {
        store<U32>(input, 424, load<U32>(frame, 420));
        store<U32>(frame, 420, 4294967295u);
        store<U8>(input, 428, 1u);
    }
    if (!value3) goto done4;
    input = load<U32>(frame, 408);
    if (!input) goto done4;
    value3 = load<U32>(input, 0);
    store<U32>(input, 0, (value3 - 1u));
    if (value3 != 1u) goto done4;
    indirect371((input + 4u));
    freeblock(input);
done4:;
    if (!(U32(load<U8>(frame, 384)) & 1u)) goto done5;
    input = load<U32>(frame, 376);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(frame, 308)) & 1u)) goto done6;
    input = load<U32>(frame, 300);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!(U32(load<U8>(frame, 264)) & 1u)) goto done7;
    input = load<U32>(frame, 256);
    if (!input) goto done7;
    freeblock(input);
done7:;
    clientmem::popframe(frame, 432);
}

// 原函式 425
F32 owners425(F32 arg1, F32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1, word2;
    U32 allocatedblock;
    U32 word3;
    frame = clientmem::pushframe(16);
    word0 = 5221884u;
    word1 = 2147483647u;
    word2 = 0u;
    if (load<U8>(5221888u, 0)) {
        word3 = load<U32>(5221884u, 0);
        goto done2;
    }
    if (!load<U8>(5221881u, 0)) {
        allocatedblock = newblock(16u);
        store<U32>(frame, 0, allocatedblock);
        store<U64>(frame, 4, 9223372105574252556ull);
        store<U32>(allocatedblock, 8, load<U32>(384583u, 0));
        store<U64>(allocatedblock, 0, load<U64>(384575u, 0));
        store<U8>(allocatedblock, 12, 0u);
        actions611(frame);
        textview{frame}.release();
        owners626();
        store<U8>(5221881u, 0, 1u);
    }
    value2 = browserhooks586();
    store<U8>(5221888u, 0, 1u);
    value2 = urem(value2, 2147483647u);
    word3 = value2 ? value2 : 1u;
done2:;
    value2 = word3;
    value2 = udiv(value2, 44488u);
    value4 = (word3 + (value2 * 4294922808u)) * 48271u;
    value2 = value2 * 3399u;
    value2 = U32(U32(value4 < value2) ? word1 : word2) + (value4 - value2);
    store<U32>(word0, 0, value2);
    clientmem::popframe(frame, 16);
    return (((arg2 - arg1) * ((F32((value2 - 1u))) * 4.656613e-10f)) + arg1);
}

// 原函式 426
void owners426(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 word0;
    F32 value8 = 0;
    frame = clientmem::pushframe(1296);
    store<U8>(frame, 1292, 0u);
    store<U8>(frame, 864, 0u);
    if (!(load<U8>(5440140u, 0))) goto branch3;
    store<U8>((frame + 1270u), 0u, 0u);
    store<U32>((frame + 1240u), 0u, (frame + 1176u));
    store<U32>((frame + 1164u), 0u, (frame + 1132u));
    store<U64>((frame + 1244u), 0u, 137438953472ull);
    store<U64>((frame + 1168u), 0u, 274877906944ull);
    store<U8>((frame + 1288u), 0u, 0u);
    value3 = frame + 1280u;
    store<U8>(value3, 0, 0u);
    store<U16>(frame, 1268, 0u);
    store<U32>(frame, 1264, 4294967295u);
    store<U16>(frame, 1252, 0u);
    store<U64>(frame, 1124, 274877906944ull);
    store<U8>(frame, 1284, 0u);
    store<U8>(frame, 1272, 0u);
    store<U64>(frame, 1256, 4ull);
    value5 = frame + 864u;
    store<U32>(frame, 1120, value5);
    value5 = browserhooks546(value5, 5439712u);
    value3 = load<U8>(value3, 0);
    if (value3 == U32(load<U8>(5440128u, 0))) {
        if (!value3) goto done4;
        value4 = load<U32>(5440120u, 0);
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
        }
        value3 = load<U32>(frame, 1272);
        store<U32>(frame, 1272, value4);
        if (!value3) goto done7;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done7;
        indirect371((value3 + 4u));
        freeblock(value3);
    done7:;
        store<U16>(value5, 412, U32(load<U16>(5440124u, 0)));
        goto done4;
    }
    if (value3) {
        value3 = load<U32>(frame, 1272);
        if (!value3) goto done9;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done9;
        indirect371((value3 + 4u));
        freeblock(value3);
    done9:;
        store<U8>(frame, 1280, 0u);
        goto done4;
    }
    value3 = load<U32>(5440120u, 0);
    if (value3) {
        store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
    }
    store<U32>(frame, 1272, value3);
    store<U16>(value5, 412, U32(load<U16>(5440124u, 0)));
    store<U8>(frame, 1280, 1u);
done4:;
    store<U8>(frame, 1292, 1u);
    value8 = load<F32>(arg2, 0);
    owners585(frame, value5, (arg2 + 4u));
    store<U64>(frame, 696, 274877906944ull);
    arg2 = frame + 692u;
    value3 = (frame + 432u) | 4u;
    store<U32>(arg2, 0, value3);
    store<F32>(frame, 432, value8);
    value5 = browserhooks502(arg2, (frame + 256u));
    store<U64>(frame, 740, 274877906944ull);
    arg2 = frame + 736u;
    store<U32>(arg2, 0, (frame + 704u));
    value4 = browserhooks501(arg2, (frame + 300u));
    store<U64>(frame, 816, 137438953472ull);
    arg2 = frame + 812u;
    store<U32>(arg2, 0, (frame + 748u));
    value6 = browserhooks500(arg2, (frame + 376u));
    store<U8>(frame, 852, 0u);
    store<U8>(frame, 844, 0u);
    store<U32>(frame, 839, load<U32>(frame, 403));
    store<U64>(frame, 832, load<U64>(frame, 396));
    store<U64>(frame, 824, load<U64>(frame, 388));
    if (load<U8>(frame, 416)) {
        store<U16>(frame, 848, U32(load<U16>(frame, 412)));
        store<U32>(frame, 844, load<U32>(frame, 408));
        store<U32>(frame, 408, 0u);
        store<U8>(frame, 852, 1u);
    }
    store<U8>(frame, 860, 0u);
    store<U8>(frame, 856, 0u);
    if (load<U8>(frame, 424)) {
        store<U32>(frame, 856, load<U32>(frame, 420));
        store<U32>(frame, 420, 4294967295u);
        store<U8>(frame, 860, 1u);
    }
    store<F32>(arg1, 4, load<F32>(frame, 432));
    word0 = owners516((arg1 + 8u), value3);
    if (!load<U8>(frame, 860)) goto done13;
    arg2 = load<U32>(frame, 856);
    if (arg2 == 4294967295u) goto done13;
    releasepathid(arg2);
    store<U32>(frame, 856, 4294967295u);
done13:;
    if (!load<U8>(frame, 852)) goto done14;
    arg2 = load<U32>(frame, 844);
    if (!arg2) goto done14;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done14;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done14:;
    if (!(U32(load<U8>(frame, 820)) & 1u)) goto done15;
    arg2 = load<U32>(value6, 0);
    if (!arg2) goto done15;
    freeblock(arg2);
done15:;
    if (!(U32(load<U8>(frame, 744)) & 1u)) goto done16;
    arg2 = load<U32>(value4, 0);
    if (!arg2) goto done16;
    freeblock(arg2);
done16:;
    if (!(U32(load<U8>(frame, 700)) & 1u)) goto done17;
    arg2 = load<U32>(value5, 0);
    if (!arg2) goto done17;
    freeblock(arg2);
done17:;
    if (!load<U8>(frame, 424)) goto done18;
    arg2 = load<U32>(frame, 420);
    if (arg2 == 4294967295u) goto done18;
    releasepathid(arg2);
    store<U32>(frame, 420, 4294967295u);
done18:;
    if (!load<U8>(frame, 416)) goto done19;
    arg2 = load<U32>(frame, 408);
    if (!arg2) goto done19;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done19;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done19:;
    if (!(U32(load<U8>(frame, 384)) & 1u)) goto done20;
    arg2 = load<U32>(frame, 376);
    if (!arg2) goto done20;
    freeblock(arg2);
done20:;
    if (!(U32(load<U8>(frame, 308)) & 1u)) goto done21;
    arg2 = load<U32>(frame, 300);
    if (!arg2) goto done21;
    freeblock(arg2);
done21:;
    if (!(U32(load<U8>(frame, 264)) & 1u)) goto done22;
    arg2 = load<U32>(frame, 256);
    if (!arg2) goto done22;
    freeblock(arg2);
done22:;
    if (!load<U8>(frame, 1292)) goto done2;
    if (!load<U8>(frame, 1288)) goto done23;
    arg2 = load<U32>(frame, 1284);
    if (arg2 == 4294967295u) goto done23;
    releasepathid(arg2);
    store<U32>(frame, 1284, 4294967295u);
done23:;
    if (!load<U8>(frame, 1280)) goto done24;
    arg2 = load<U32>(frame, 1272);
    if (!arg2) goto done24;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done24;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done24:;
    if (!(U32(load<U8>(frame, 1248)) & 1u)) goto done25;
    arg2 = load<U32>(frame, 1240);
    if (!arg2) goto done25;
    freeblock(arg2);
done25:;
    if (!(U32(load<U8>(frame, 1172)) & 1u)) goto done26;
    arg2 = load<U32>(frame, 1164);
    if (!arg2) goto done26;
    freeblock(arg2);
done26:;
    if (!(U32(load<U8>(frame, 1128)) & 1u)) goto done2;
    arg2 = load<U32>(frame, 1120);
    if (!arg2) goto done2;
    freeblock(arg2);
    goto done2;
branch3:;
    store<F32>(arg1, 4, load<F32>(arg2, 0));
    owners2489((arg1 + 8u), (arg2 + 4u));
done2:;
    arg2 = load<U32>(5438128u, 0);
    word0 = arg2;
    value5 = load<U32>(5438124u, 0);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        arg2 = load<U32>(5438132u, 0);
        goto done27;
    }
    arg2 = arg2 ? (arg2 << 1) : 16u;
    do {
        value3 = arg2;
        arg2 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(5438132u, 0);
    arg2 = allocblock((value3 << 2));
    copydest = copymemory(arg2, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(5438132u, 0, copydest);
    store<U32>(5438128u, 0, value3);
done27:;
    store<U32>((arg2 + (value5 << 2)), 0u, arg1);
    store<U32>(5438124u, 0, value4);
    clientmem::popframe(frame, 1296);
}

// 原函式 438
U32 owners438(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    store<U8>(arg1, 0, 0u);
    value4 = arg1 + 8u;
    value5 = value4;
    word0 = value5;
    if (arg3) {
        arg3 = (arg3 - 1u) & 268435455u;
        if (arg3) {
            ++arg3;
            value6 = arg3 & 1u;
            value7 = arg3 & 536870910u;
            value5 = 0u;
            do {
                arg3 = value4 + ((value3 & 255u) << 4);
                store<U64>(arg3, 0, load<U64>(arg2, 0));
                store<U64>(arg3, 8, load<U64>(arg2, 8));
                arg3 = value3 | 1u;
                store<U8>(arg1, 0, arg3);
                value8 = value4 + ((arg3 & 255u) << 4);
                store<U64>(value8, 8, load<U64>(arg2, 24));
                store<U64>(value8, 0, load<U64>(arg2, 16));
                value3 = value3 + 2u;
                store<U8>(arg1, 0, value3);
                arg2 = arg2 + 32u;
                value5 = value5 + 2u;
                word0 = value5;
            } while (word0 != value7);
            if (!value6) goto done4;
        }
        arg3 = value4 + ((value3 & 255u) << 4);
        store<U64>(arg3, 0, load<U64>(arg2, 0));
        store<U64>(arg3, 8, load<U64>(arg2, 8));
        arg2 = value3 + 1u;
        store<U8>(arg1, 0, arg2);
        arg3 = value3;
        value3 = arg2;
    done4:;
        value3 = value3 & 255u;
        arg2 = value3 << 4;
        value5 = value4 + arg2;
        if (S32(S8(arg3)) < (-1)) goto done2;
    }
    recordwriters996(value4, value5, value3, 0u, 0u);
    return arg1;
done2:;
    arg2 = newblock(arg2);
    recordwriters996(value4, value5, value3, arg2, value3);
    freeblock(arg2);
    return arg1;
}

// 原函式 439
U32 releasetextbuffer(U32 text) {
    textview{text}.release();
    return text;
}

// 原函式 443
void owners443(U32 input) {
    U32 value1 = 0, value2 = 0;
    if (!load<U8>(input, 424)) goto done2;
    value1 = load<U32>(input, 420);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 420, 4294967295u);
done2:;
    if (!load<U8>(input, 416)) goto done3;
    value1 = load<U32>(input, 408);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 384)) & 1u)) goto done4;
    value1 = load<U32>(input, 376);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 308)) & 1u)) goto done5;
    value1 = load<U32>(input, 300);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 264)) & 1u)) goto done6;
    input = load<U32>(input, 256);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 444
void initterminatedtext(U32 dest, U32 src, U32 length) {
    if (length < 11u) {
        store<U8>(dest, 11, length);
        goto copyterminated;
    }
    if (length < 0xfffffff0u) {
        {
            const U32 bytes = textallocationbytes(length);
            const U32 data = newblock(bytes);
            store<U32>(dest, 0, data);
            store<U32>(dest, 8, bytes | 0x80000000u);
            store<U32>(dest, 4, length);
            dest = data;
        }
    copyterminated:
        copyifnonempty(dest, src, length + 1u);
        return;
    }
    actions630();
    __builtin_trap();
}

// 原函式 470
void owners470(U32 arg1, U32 arg2, U32 arg3, F32 arg4, F32 arg5, F32 arg6, F32 arg7, F32 arg8, F32 arg9, U32 arg10, U32 arg11) {
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    F64 value16 = 0;
    F32 value17 = 0, value18 = 0;
    frame = clientmem::pushframe(448);
    if (!arg2) goto done2;
    if (!arg10) goto done2;
    arg10 = frame + 16u;
    owners418(arg10, arg1, arg6, arg7, arg8, arg9);
    store<U8>(arg2, 628, 1u);
    owners426(arg2, arg10);
    if (!load<U8>(frame, 444)) goto done3;
    arg10 = load<U32>(frame, 440);
    if (arg10 == 4294967295u) goto done3;
    releasepathid(arg10);
    store<U32>(frame, 440, 4294967295u);
done3:;
    if (!load<U8>(frame, 436)) goto done4;
    arg10 = load<U32>(frame, 428);
    if (!arg10) goto done4;
    value12 = load<U32>(arg10, 0);
    store<U32>(arg10, 0, (value12 - 1u));
    if (value12 != 1u) goto done4;
    indirect371((arg10 + 4u));
    freeblock(arg10);
done4:;
    if (!(U32(load<U8>(frame, 404)) & 1u)) goto done5;
    arg10 = load<U32>(frame, 396);
    if (!arg10) goto done5;
    freeblock(arg10);
done5:;
    if (!(U32(load<U8>(frame, 328)) & 1u)) goto done6;
    arg10 = load<U32>(frame, 320);
    if (!arg10) goto done6;
    freeblock(arg10);
done6:;
    if (!(U32(load<U8>(frame, 284)) & 1u)) goto done2;
    arg10 = load<U32>(frame, 276);
    if (!arg10) goto done2;
    freeblock(arg10);
done2:;
    arg10 = U32(load<U8>(arg3, 2));
    value12 = U32(load<U8>(arg3, 1));
    value13 = U32(load<U8>(arg3, 0));
    if (!arg2) goto done7;
    word1 = load<U8>(arg2, 628);
    if (!(arg11 ? 1u : word1)) goto done7;
    word0 = load<U32>(arg2, 448);
    value14 = word0 != load<U32>(5438104u, 0);
    if (value14) {
        word0 = 0u;
        goto done9;
    }
    if (load<U8>(arg2, 436)) goto done8;
    if (load<U32>(arg2, 456)) goto done8;
    if (load<U8>(arg2, 438)) goto done8;
    if (load<U8>(arg2, 440)) goto done8;
    word0 = load<U32>(arg2, 512);
done9:;
    if (word0) goto done8;
    if (arg11) goto done8;
    if (value14) goto done7;
    value17 = 25.5f;
    if (!load<U8>(arg2, 442)) goto done7;
done8:;
    word0 = arg3;
    value18 = (F32(arg10) * 0.8999999761581421f) + value17;
    if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 2, word1);
    word0 = arg3;
    value18 = (F32(value12) * 0.8999999761581421f) + value17;
    if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 1, word1);
    word0 = arg3;
    value17 = (F32(value13) * 0.8999999761581421f) + value17;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 0, word1);
done7:;
    beginpath(load<U32>(arg1, 228));
    applytransform(arg1);
    value17 = arg4 * 0.5f;
    value18 = arg4 + arg5;
    roundedrect(load<U32>(arg1, 228), (arg6 - value17), (arg7 - value17), (arg4 + arg8), (arg4 + arg9), value18, value18, value18, value18);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(arg10) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done16;
    }
    word1 = 0u;
done16:;
    arg2 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg2);
    store<U16>(frame, 4, U32(load<U16>(frame, 8)));
    setfillcolor(arg1, (frame + 4u));
    fillpath(load<U32>(arg1, 228));
    beginpath(load<U32>(arg1, 228));
    applytransform(arg1);
    roundedrect(load<U32>(arg1, 228), (value17 + arg6), (value17 + arg7), (arg8 - arg4), (arg9 - arg4), arg5, arg5, arg5, arg5);
    store<U8>(frame, 2, U32(load<U8>(arg3, 2)));
    store<U16>(frame, 0, U32(load<U16>(arg3, 0)));
    setfillcolor(arg1, frame);
    fillpath(load<U32>(arg1, 228));
    clientmem::popframe(frame, 448);
}

// 原函式 471
void owners471(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word2;
    F32 value11 = 0, value12 = 0, real0;
    U64 value13 = 0, value14 = 0, value15 = 0;
    frame = clientmem::pushframe(96);
    value5 = load<U32>(arg2, 260);
    value4 = load<U32>(arg2, 256);
    value6 = load<U32>(arg2, 304);
    if (value6 < 2u) goto done6;
    word0 = (value6 + load<U32>(arg2, 300)) - 1u;
    if (load<U8>(word0, 0)) goto done6;
    if (!value5) goto done2;
    --value5;
    value6 = value4 + (value5 << 3);
    value11 = load<F32>(value6, 0);
    value11 = (value11 - value11) * load<F32>(value6, 4);
    if (!(value11 != value11)) {
    done6:;
        recordwriters698((frame + 72u), value4, value5);
        if (load<U8>(frame, 88)) goto done4;
    }
    value5 = 0u;
    goto done3;
done4:;
    value13 = load<U64>(arg2, 376);
    value14 = load<U64>(arg2, 256);
    value15 = load<U64>(arg2, 300);
    value5 = U32(load<U8>(arg2, 388));
    value4 = load<U32>(arg2, 392);
    value6 = load<U32>(arg2, 396);
    store<U64>(frame, 48, load<U64>(frame, 80));
    store<U64>(frame, 40, load<U64>(frame, 72));
    store<U8>(frame, 68, 1u);
    store<U8>(frame, 64, value6);
    store<U32>(frame, 60, value4);
    store<U8>(frame, 56, value5);
    store<U64>(frame, 32, value13);
    store<U64>(frame, 24, value15);
    store<U64>(frame, 16, value14);
    value4 = arg3 ? arg3 : 4611560u;
    indirect1898((frame + 72u), (frame + 16u), value4);
    value5 = load<U32>(frame, 72);
    word0 = value5;
    if (!word0) {
        value5 = 0u;
        goto done3;
    }
    value8 = load<U8>(arg2, 404);
    if (!value8) goto done3;
    arg3 = load<U32>(value4, 36);
    if (arg3 & 128u) {
        arg3 = recordreaders552(value4);
        store<U32>(value4, 36, arg3);
    }
    if (!(arg3 & 16u)) goto done3;
    real0 = load<F32>(value5, 60);
    if (!U32(real0 < load<F32>(value5, 68))) goto done3;
    real0 = load<F32>((value5 + 64u), 0u);
    if (!U32(real0 < load<F32>(value5, 72))) goto done3;
    value7 = U32(load<U8>(arg2, 406));
    value6 = U32(load<U8>(arg2, 405));
    if (arg3 & 128u) {
        arg3 = recordreaders552(value4);
        store<U32>(value4, 36, arg3);
    }
    if (arg3 & 15u) {
        arg3 = value8 == 2u;
        value9 = arg3 & (value6 & 1u);
        value6 = value6 >> (arg3 & 31);
        value12 = load<F32>(value4, 0);
        if (value12 != 0.0f) {
            value11 = load<F32>(value4, 16);
            if (value12 > 0.0f) {
                value4 = U32(value11 > 0.0f);
                arg3 = 0u;
                word0 = 0u;
                goto done12;
            }
            value4 = U32(!U32(value11 > 0.0f));
            arg3 = 2u;
            word0 = 0u;
            goto done12;
        }
        value11 = load<F32>(value4, 12);
        if (load<F32>(value4, 4) > 0.0f) {
            value4 = U32(value11 > 0.0f);
            arg3 = 0u;
            word0 = 1u;
            goto done12;
        }
        value4 = U32(!U32(value11 > 0.0f));
        arg3 = 2u;
        word0 = 1u;
    done12:;
        value10 = word0;
        if (word0 != value4) {
            value7 = U32(value7 == 1u);
            value6 = (value6 - (arg3 | value10)) & 3u;
            if (value8 != 2u) goto done10;
            value6 = (value6 << 1) | value9;
            goto done10;
        }
        value7 = U32(value7 != 1u);
        value6 = (((value10 - value6) + arg3) + 2u) & 3u;
        if (value8 != 2u) goto done10;
        value6 = ((value6 << 1) | value9) ^ 1u;
        goto done10;
    }
    if (value7 >= 2u) goto done2;
done10:;
    store<U8>(value5, 90, value8);
    store<U8>(value5, 88, value7);
    store<U8>(value5, 91, value6);
    store<U8>(value5, 92, value7);
done3:;
    store<U32>(frame, 8, value5);
    word2 = load<U8>(arg2, 388);
    owners1904(arg1, (frame + 8u), word2, U32(load<U8>(arg2, 389)));
    arg1 = load<U32>(frame, 8);
    if (!arg1) goto done17;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done17;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done17:;
    clientmem::popframe(frame, 96);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 493
void owners493(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest2;
    U32 frame = 0, word0;
    U32 copydest;
    frame = clientmem::pushframe(16);
    value2 = U32(load<U8>(arg1, 0));
    do {
        value4 = value2 > 127u;
        store<U8>(((frame + 8u) + value3), 0u, ((value2 & 127u) | (value4 << 7)));
        ++value3;
        value2 = value2 >> 7;
    } while (value4);
    if (load<U32>(arg2, 0)) {
        store<U32>(arg2, 0, 0u);
    }
    value2 = load<U32>(arg2, 8);
    word0 = value2;
    value6 = load<U32>(arg2, 4);
    value5 = value6 + value3;
    if (word0 >= value5) {
        value2 = load<U32>(arg2, 12);
        goto done4;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value5);
    value7 = load<U32>(arg2, 12);
    value2 = allocblock(value4);
    copydest = copymemory(value2, value7, value6);
    freeblock(value7);
    store<U32>(arg2, 12, copydest);
    store<U32>(arg2, 8, value4);
done4:;
    word0 = copymemory((value2 + value6), (frame + 8u), value3);
    store<U32>(arg2, 4, value5);
    if (load<U8>(arg1, 0)) {
        value6 = U32(load<U8>(arg1, 1));
        if (load<U32>(arg2, 0)) {
            store<U32>(arg2, 0, 0u);
        }
        arg1 = load<U32>(arg2, 8);
        word0 = arg1;
        value2 = value5 + 1u;
        if (word0 >= value2) {
            value3 = load<U32>(arg2, 12);
            goto done9;
        }
        value3 = arg1 ? (arg1 << 1) : 64u;
        do {
            arg1 = value3;
            value3 = arg1 << 1;
        } while (arg1 < value2);
        value4 = load<U32>(arg2, 12);
        value3 = allocblock(arg1);
        copydest2 = copymemory(value3, value4, value5);
        freeblock(value4);
        store<U32>(arg2, 12, copydest2);
        store<U32>(arg2, 8, arg1);
    done9:;
        store<U8>((value3 + value5), 0u, value6);
        store<U32>(arg2, 4, value2);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 505
U32 owners505() {
    U32 value0 = 0, frame = 0, value2 = 0, word0;
    if (load<U8>(6579896u, 0)) {
        return load<U32>(6579892u, 0);
    }
    frame = clientmem::pushframe(32);
    do {
        value2 = strings1720(value0, (((1u << (value0 & 31)) & 2147483647u) ? 418148u : 4601969u));
        store<U32>(((frame + 8u) + (value0 << 2)), 0u, value2);
        if (value2 == 4294967295u) goto done4;
        ++value0;
        word0 = value0;
    } while (word0 != 6u);
    value0 = 4609868u;
    if (!(comparebytes((frame + 8u), 4609868u, 24u))) goto done3;
    value0 = 4609892u;
    if (!(comparebytes((frame + 8u), 4609892u, 24u))) goto done3;
    value0 = 0u;
    if (!load<U8>(6579668u, 0)) {
        do {
            store<U32>(((value0 << 2) + 6579620u), 0u, strings1720(value0, 4601969u));
            ++value0;
            word0 = value0;
        } while (word0 != 6u);
        store<U8>(6579668u, 0, 1u);
        store<U32>(6579644u, 0, load<U32>(6579620u, 0));
    }
    value0 = 6579620u;
    if (!(comparebytes((frame + 8u), 6579620u, 24u))) goto done3;
    value0 = 6579644u;
    if (!(comparebytes((frame + 8u), 6579644u, 24u))) goto done3;
    value0 = allocblock(24u);
    word0 = value0;
    if (!word0) goto done4;
    store<U64>(value0, 0, load<U64>(frame, 8));
    store<U64>(value0, 16, load<U64>(frame, 24));
    store<U64>(value0, 8, load<U64>(frame, 16));
    goto done3;
done4:;
    value0 = 0u;
done3:;
    clientmem::popframe(frame, 32);
    store<U8>(6579896u, 0, 1u);
    store<U32>(6579892u, 0, value0);
    return value0;
}

// 原函式 511
U32 owners511(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0;
    U32 allocatedblock;
    frame = clientmem::pushframe(16);
    if (!load<U8>(5221888u, 0)) {
        if (!load<U8>(5221881u, 0)) {
            allocatedblock = newblock(16u);
            store<U32>(frame, 0, allocatedblock);
            store<U64>(frame, 4, 9223372105574252556ull);
            store<U32>(allocatedblock, 8, load<U32>(384583u, 0));
            store<U64>(allocatedblock, 0, load<U64>(384575u, 0));
            store<U8>(allocatedblock, 12, 0u);
            actions611(frame);
            textview{frame}.release();
            owners626();
            store<U8>(5221881u, 0, 1u);
        }
        value2 = browserhooks586();
        store<U8>(5221888u, 0, 1u);
        value2 = urem(value2, 2147483647u);
        store<U32>(5221884u, 0, (value2 ? value2 : 1u));
    }
    arg1 = recordwriters988(5221884u, arg1, arg2);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 514
U32 owners514(U32 input) {
    U32 word0;
    textview{input, 5728}.release();
    word0 = owners370((input + 5056u));
    textview{input, 5008}.release();
    word0 = owners370((input + 4336u));
    textview{input, 4288}.release();
    word0 = owners370((input + 3616u));
    textview{input, 3568}.release();
    word0 = owners370((input + 2896u));
    textview{input, 2848}.release();
    word0 = owners370((input + 2176u));
    textview{input, 2128}.release();
    word0 = owners370((input + 1456u));
    textview{input, 1408}.release();
    word0 = owners370((input + 736u));
    textview{input, 688}.release();
    word0 = owners370((input + 16u));
    return input;
}

// 原函式 515
U32 owners515(U32 input) {
    U32 word0;
    textview{input, 5864}.release();
    word0 = owners370((input + 5192u));
    textview{input, 5128}.release();
    word0 = owners370((input + 4456u));
    textview{input, 4392}.release();
    word0 = owners370((input + 3720u));
    textview{input, 3656}.release();
    word0 = owners370((input + 2984u));
    textview{input, 2920}.release();
    word0 = owners370((input + 2248u));
    textview{input, 2184}.release();
    word0 = owners370((input + 1512u));
    textview{input, 1448}.release();
    word0 = owners370((input + 776u));
    textview{input, 712}.release();
    word0 = owners370((input + 40u));
    return input;
}

// 原函式 516
U32 owners516(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    word0 = browserhooks502((arg1 + 256u), (arg2 + 256u));
    word0 = browserhooks501((arg1 + 300u), (arg2 + 300u));
    word0 = browserhooks500((arg1 + 376u), (arg2 + 376u));
    store<U32>(arg1, 403, load<U32>(arg2, 403));
    store<U64>(arg1, 396, load<U64>(arg2, 396));
    store<U64>(arg1, 388, load<U64>(arg2, 388));
    value2 = load<U8>(arg1, 416);
    if (value2 == U32(load<U8>(arg2, 416))) {
        if (!value2) goto done2;
        value3 = load<U32>(arg2, 408);
        store<U32>(arg2, 408, 0u);
        value2 = load<U32>(arg1, 408);
        store<U32>(arg1, 408, value3);
        if (!value2) goto done4;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done4;
        indirect371((value2 + 4u));
        freeblock(value2);
    done4:;
        store<U16>(arg1, 412, U32(load<U16>(arg2, 412)));
        goto done2;
    }
    if (value2) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done6;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done6;
        indirect371((value2 + 4u));
        freeblock(value2);
    done6:;
        store<U8>(arg1, 416, 0u);
        goto done2;
    }
    value2 = load<U32>(arg2, 408);
    store<U32>(arg2, 408, 0u);
    store<U32>(arg1, 408, value2);
    value2 = U32(load<U16>(arg2, 412));
    store<U8>(arg1, 416, 1u);
    store<U16>(arg1, 412, value2);
done2:;
    value2 = load<U8>(arg1, 424);
    if (value2 == U32(load<U8>(arg2, 424))) {
        if (arg1 == arg2) goto done7;
        if (!value2) goto done7;
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U32>(arg1, 420, load<U32>(arg2, 420));
        store<U32>(arg2, 420, 4294967295u);
        return arg1;
    }
    if (value2) {
        arg2 = load<U32>(arg1, 420);
        if (arg2 != 4294967295u) {
            releasepathid(arg2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
        return arg1;
    }
    store<U32>(arg1, 420, load<U32>(arg2, 420));
    store<U32>(arg2, 420, 4294967295u);
    store<U8>(arg1, 424, 1u);
done7:;
    return arg1;
}

// 原函式 530
void owners530(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U8>(5440140u, 0);
    if (value1 == U32(load<U8>(input, 428))) {
        if (!value1) goto done2;
        word0 = owners516(5439712u, input);
        return;
    }
    if (value1) {
        if (!load<U8>(5440136u, 0)) goto done5;
        input = load<U32>(5440132u, 0);
        if (input == 4294967295u) goto done5;
        releasepathid(input);
        store<U32>(5440132u, 0, 4294967295u);
    done5:;
        if (!load<U8>(5440128u, 0)) goto done6;
        input = load<U32>(5440120u, 0);
        if (!input) goto done6;
        value1 = load<U32>(input, 0);
        store<U32>(input, 0, (value1 - 1u));
        if (value1 != 1u) goto done6;
        indirect371((input + 4u));
        freeblock(input);
    done6:;
        if (!(U32(load<U8>(5440096u, 0)) & 1u)) goto done7;
        input = load<U32>(5440088u, 0);
        if (!input) goto done7;
        freeblock(input);
    done7:;
        if (!(U32(load<U8>(5440020u, 0)) & 1u)) goto done8;
        input = load<U32>(5440012u, 0);
        if (!input) goto done8;
        freeblock(input);
    done8:;
        if (!(U32(load<U8>(5439976u, 0)) & 1u)) goto done9;
        input = load<U32>(5439968u, 0);
        if (!input) goto done9;
        freeblock(input);
    done9:;
        store<U8>(5440140u, 0, 0u);
        return;
    }
    store<U64>(5439972u, 0, 274877906944ull);
    store<U32>(5439968u, 0, 5439712u);
    word0 = browserhooks502(5439968u, (input + 256u));
    store<U64>(5440016u, 0, 274877906944ull);
    store<U32>(5440012u, 0, 5439980u);
    word0 = browserhooks501(5440012u, (input + 300u));
    store<U64>(5440092u, 0, 137438953472ull);
    store<U32>(5440088u, 0, 5440024u);
    word0 = browserhooks500(5440088u, (input + 376u));
    store<U32>(5440115u, 0, load<U32>(input, 403));
    store<U64>(5440108u, 0, load<U64>(input, 396));
    store<U64>(5440100u, 0, load<U64>(input, 388));
    store<U8>(5440128u, 0, 0u);
    store<U8>(5440120u, 0, 0u);
    if (load<U8>(input, 416)) {
        value1 = load<U32>(input, 408);
        store<U32>(input, 408, 0u);
        store<U32>(5440120u, 0, value1);
        value1 = U32(load<U16>(input, 412));
        store<U8>(5440128u, 0, 1u);
        store<U16>(5440124u, 0, value1);
    }
    store<U8>(5440136u, 0, 0u);
    store<U8>(5440132u, 0, 0u);
    if (load<U8>(input, 424)) {
        store<U32>(5440132u, 0, load<U32>(input, 420));
        store<U32>(input, 420, 4294967295u);
        store<U8>(5440136u, 0, 1u);
    }
    store<U8>(5440140u, 0, 1u);
done2:;
}

// 原函式 536
U32 owners536(U32 input) {
    U32 word0;
    if ((U32(load<U8>(input, 11)) & 128u) >> 7) {
        word0 = load<U32>(input, 8);
        freeblock(load<U32>(input, 0));
    }
    return input;
}

// 原函式 540
void reservetext(U32 dest, U32 requested) {
    U32 data = 0, frame = 0, capacity = 0, copied = 0, length = 0, source = 0, release = 0;
    U32 onheap = 0, current, stored, useLength;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, requested);
    if (requested < 4294967280u) {
        current = textview{dest}.capacity();
        if (current >= requested) goto finished;
        // 在共用堆疊上比較需求與原長度；保留舊的讀取次序。
        stored = load<U32>(dest, 4);
        requested = load<U8>(dest, 11);
        store<U32>(frame, 8, (((requested & 128u) >> 7) ? stored : requested));
        current = textview{dest}.capacity();
        useLength = load<U32>(frame, 12);
        useLength = useLength < load<U32>(frame, 8);
        requested = load<U32>((useLength ? (frame + 8u) : (frame + 12u)), 0u);
        stored = requested;
        if (stored >= 11u) {
            requested = (requested + 16u) & 4294967280u;
            stored = requested;
            --requested;
            stored = U32(requested == 11u) ? stored : requested;
            goto rounded;
        }
        stored = 10u;
    rounded:;
        capacity = stored;
        if (current == stored) goto finished;
        // 預留容量不改變字串長度。
        length = textview{dest}.size();
        if (capacity == 10u) {
            source = load<U32>(dest, 0);
            release = 1u;
            data = dest;
            current = length;
            goto copy;
        }
        // 配置後才重讀來源；連同結尾零複製後再釋放舊資料。
        data = newblock((capacity + 1u));
        copied = load<U8>(dest, 11);
        release = (copied & 128u) >> 7;
        current = load<U32>(dest, 0);
        onheap = (copied & 128u) >> 7;
        source = onheap ? current : dest;
        current = load<U32>(dest, 4);
        current = onheap ? current : copied;
    copy:;
        copied = current;
        data = copyifnonempty(data, source, (copied + 1u));
        if (release) {
            freeblock(source);
        }
        if (capacity != 10u) {
            store<U32>(dest, 8, ((capacity + 1u) | 2147483648u));
            store<U32>(dest, 4, length);
            store<U32>(dest, 0, data);
            goto updated;
        }
        store<U8>(dest, 11, length);
    updated:;
    finished:;
        clientmem::popframe(frame, 16);
        return;
    }
    actions630();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 541
void owners541(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10) {
    U32 value10 = 0, frame = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    U64 value15 = 0;
    frame = clientmem::pushframe(32);
    value13 = arg3 << 3;
    if (value13 > 4294967199u) goto done3;
    if ((arg3 & 536870911u) != arg3) goto done3;
    if ((arg7 & 1073741823u) != arg7) goto done3;
    value14 = value13 + 96u;
    value12 = value14 + (arg7 << 2);
    if (value12 < value14) goto done3;
    value14 = arg5 + value12;
    if (value12 > value14) goto done3;
    value10 = newblock(value14);
    store<U64>(value10, 36, 0ull);
    store<U64>(value10, 0, 4294967297ull);
    store<U64>(value10, 28, 17179869184ull);
    store<U32>(value10, 24, (value10 + 16u));
    store<U32>(value10, 12, 0u);
    store<U8>(value10, 8, 0u);
    store<U64>(value10, 44, 0ull);
    store<U64>(value10, 52, 0ull);
    store<U64>(value10, 60, 0ull);
    store<U64>(value10, 68, 0ull);
    value15 = load<U64>(4611600u, 0);
    store<U64>(4611600u, 0, (value15 + 1ull));
    if (!(value15 >= 4611686018427387904ull)) {
        store<U16>(value10, 90, 0u);
        store<U8>(value10, 88, 4u);
        store<U64>(value10, 80, value15);
        store<U8>(value10, 92, 0u);
        if (!arg5) goto done3;
        store<U32>(value10, 56, arg5);
        store<U32>(value10, 48, arg7);
        store<U32>(value10, 40, arg3);
        value12 = value10 + 96u;
        store<U32>(value10, 36, value12);
        arg3 = value12 + (arg3 << 3);
        store<U32>(value10, 44, arg3);
        store<U32>(value10, 52, (arg3 + (arg7 << 2)));
    done3:;
        if (value13) {
            word0 = load<U32>(value10, 36);
            word0 = copymemory(word0, arg2, value13);
        }
        arg2 = arg7 << 2;
        if (arg2) {
            word0 = load<U32>(value10, 44);
            word0 = copymemory(word0, arg6, arg2);
        }
        if (arg5) {
            word0 = load<U32>(value10, 52);
            word0 = copymemory(word0, arg4, arg5);
        }
        store<U32>(frame, 24, load<U32>(arg8, 16));
        store<U64>(frame, 16, load<U64>(arg8, 8));
        store<U64>(frame, 8, load<U64>(arg8, 0));
        word0 = arg1;
        arg1 = arg10 & 255u;
        if (recordwriters1897(value10, (frame + 8u), (arg1 ? arg9 : 0u), U32(arg1 != 0u))) {
            store<U32>(value10, 0, (load<U32>(value10, 0) + 1u));
            word1 = value10;
            goto done7;
        }
        word1 = 0u;
    done7:;
        store<U32>(word0, 0, word1);
        arg1 = load<U32>(value10, 0);
        store<U32>(value10, 0, (arg1 - 1u));
        if (arg1 == 1u) {
            indirect371((value10 + 4u));
            freeblock(value10);
        }
        clientmem::popframe(frame, 32);
        return;
    }
    recordwriters1896();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 544
void owners544(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 word0;
    U32 allocatedblock;
    if (arg3) {
        value5 = arg2 + arg3;
        value4 = arg2;
        do {
            ++value3;
            if (!load<U8>(value4, 0)) {
                if (load<U32>(arg1, 0)) {
                    store<U32>(arg1, 0, 0u);
                }
                arg3 = load<U32>(arg1, 8);
                word0 = arg3;
                value5 = load<U32>(arg1, 4);
                value6 = value5 + value3;
                if (word0 >= value6) {
                    word0 = load<U32>(arg1, 12) + value5;
                    word0 = copymemory(word0, arg2, value3);
                    store<U32>(arg1, 4, value6);
                    return;
                }
                value4 = arg3 ? (arg3 << 1) : 64u;
                do {
                    arg3 = value4;
                    value4 = arg3 << 1;
                } while (arg3 < value6);
                value4 = load<U32>(arg1, 12);
                allocatedblock = allocblock(arg3);
                copydest = copymemory(allocatedblock, value4, value5);
                freeblock(value4);
                store<U32>(arg1, 12, copydest);
                store<U32>(arg1, 8, arg3);
                word0 = copymemory((value5 + copydest), arg2, value3);
                store<U32>(arg1, 4, value6);
                return;
            }
            ++value4;
            word0 = value4;
        } while (word0 != value5);
    }
    if (load<U32>(arg1, 0)) {
        store<U32>(arg1, 0, 0u);
    }
    value3 = load<U32>(arg1, 8);
    word0 = value3;
    value6 = load<U32>(arg1, 4);
    value5 = value6 + arg3;
    if (word0 >= value5) {
        value3 = load<U32>(arg1, 12);
        goto done9;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value4 = value3;
        value3 = value4 << 1;
    } while (value4 < value5);
    value7 = load<U32>(arg1, 12);
    value3 = allocblock(value4);
    copydest2 = copymemory(value3, value7, value6);
    freeblock(value7);
    store<U32>(arg1, 12, copydest2);
    store<U32>(arg1, 8, value4);
done9:;
    word0 = copymemory((value3 + value6), arg2, arg3);
    store<U32>(arg1, 4, value5);
    if (load<U32>(arg1, 0)) {
        store<U32>(arg1, 0, 0u);
    }
    arg2 = load<U32>(arg1, 8);
    word0 = arg2;
    arg3 = value5 + 1u;
    if (word0 >= arg3) {
        value3 = load<U32>(arg1, 12);
        goto done13;
    }
    value3 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = value3;
        value3 = arg2 << 1;
    } while (arg2 < arg3);
    value4 = load<U32>(arg1, 12);
    value3 = allocblock(arg2);
    copydest3 = copymemory(value3, value4, value5);
    freeblock(value4);
    store<U32>(arg1, 12, copydest3);
    store<U32>(arg1, 8, arg2);
done13:;
    store<U8>((value3 + value5), 0u, 0u);
    store<U32>(arg1, 4, arg3);
}

// 原函式 545
void owners545(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 allocatedblock;
    value2 = load<U32>(arg1, 4);
    if (arg2 > value2) {
        value3 = value2 ? (value2 << 1) : 4u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (arg2 > value2);
        value5 = load<U32>(arg1, 8);
        allocatedblock = allocblock((value2 << 4));
        if (load<U32>(arg1, 0)) {
            value3 = 0u;
            do {
                arg2 = value3 << 4;
                value4 = allocatedblock + arg2;
                arg2 = arg2 + value5;
                store<U32>(value4, 0, load<U32>(arg2, 0));
                store<U32>(value4, 4, load<U32>(arg2, 4));
                store<U32>(value4, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value4, 12, U32(load<U8>(arg2, 12)));
                indirect534(arg2);
                ++value3;
                word0 = value3;
            } while (word0 < load<U32>(arg1, 0));
        }
        freeblock(value5);
        store<U32>(arg1, 8, allocatedblock);
        store<U32>(arg1, 4, value2);
    }
}

// 原函式 551
void owners551(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    U32 allocatedblock;
    store<U8>(input, 8, 0u);
    store<U32>(input, 4, 0u);
    store<U32>(input, 0, 442908u);
    store<U32>(input, 20, 0u);
    store<U64>(input, 12, 0ull);
    allocatedblock = newblock(16u);
    store<U8>(allocatedblock, 0, 1u);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    store<U32>(allocatedblock, 4, 5989544u);
    value2 = load<U32>(5989552u, 0);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 8, value2);
    value3 = allocatedblock + 4u;
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value3);
    }
    if (!value2) {
        store<U32>(5989552u, 0, value3);
        store<U32>(input, 4, allocatedblock);
        return;
    }
    store<U32>(value2, 8, value3);
    value2 = load<U32>(input, 4);
    store<U32>(5989552u, 0, value3);
    store<U32>(input, 4, allocatedblock);
    if (value2) {
        value1 = load<U32>(value2, 4);
        if (value1) {
            store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
            input = load<U32>(value2, 12);
            value3 = load<U32>(value2, 8);
            if (value3) {
                store<U32>(value3, 8, input);
                input = load<U32>(value2, 12);
                goto done6;
            }
            store<U32>(value1, 4, input);
        done6:;
            store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value3);
        }
        freeblock(value2);
    }
}

// 原函式 555
void owners555(U32 input) {
    U32 value1 = 0;
    input = load<U32>(input, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done2;
    indirect371((input + 4u));
    freeblock(input);
done2:;
}

// 原函式 563
void owners563(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(32);
    value6 = arg2 + 408u;
    if (!load<U8>(arg2, 416)) {
        owners471((frame + 24u), arg2, 0u);
        if (!load<U8>(arg2, 416)) goto done3;
        value4 = load<U32>(value6, 0);
        if (!value4) goto done3;
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value5 - 1u));
        if (value5 != 1u) goto done3;
        indirect371((value4 + 4u));
        freeblock(value4);
    done3:;
        value4 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg2, 408, value4);
        value4 = U32(load<U16>(frame, 28));
        store<U8>(arg2, 416, 1u);
        store<U16>(arg2, 412, value4);
    }
    value4 = arg3 + 408u;
    if (!load<U8>(arg3, 416)) {
        owners471((frame + 24u), arg3, 0u);
        if (!load<U8>(arg3, 416)) goto done5;
        arg2 = load<U32>(value4, 0);
        if (!arg2) goto done5;
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value5 - 1u));
        if (value5 != 1u) goto done5;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done5:;
        arg2 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg3, 408, arg2);
        arg2 = U32(load<U16>(frame, 28));
        store<U8>(arg3, 416, 1u);
        store<U16>(arg3, 412, arg2);
    }
    indirect1122((frame + 8u), value6, value4, 2u);
    if (load<U8>(frame, 16)) {
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        value4 = recordwriters731(arg1, (frame + 8u));
        if (load<U8>(arg1, 416)) {
            if ((frame - 400u) == arg1) goto done9;
            arg3 = load<U32>(frame, 8);
            if (arg3) {
                store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
            }
            arg2 = load<U32>(arg1, 408);
            store<U32>(arg1, 408, arg3);
            if (!arg2) goto done9;
            arg1 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done9;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done9:;
            store<U16>(value4, 412, U32(load<U16>(frame, 12)));
            goto done7;
        }
        arg2 = load<U32>(frame, 8);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(arg1, 408, arg2);
        store<U16>(value4, 412, U32(load<U16>(frame, 12)));
        store<U8>(arg1, 416, 1u);
    done7:;
        if (!load<U8>(frame, 16)) goto done12;
        arg1 = load<U32>(frame, 8);
        if (!arg1) goto done12;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done12;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done12:;
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks436(388432u, 0u);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 576
void owners576(U32 input) {
    U32 word0;
    textview{input, 688}.release();
    word0 = owners370((input + 8u));
}

// 原函式 585
void owners585(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(32);
    value6 = arg2 + 408u;
    if (!load<U8>(arg2, 416)) {
        owners471((frame + 24u), arg2, 0u);
        if (!load<U8>(arg2, 416)) goto done3;
        value4 = load<U32>(value6, 0);
        if (!value4) goto done3;
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value5 - 1u));
        if (value5 != 1u) goto done3;
        indirect371((value4 + 4u));
        freeblock(value4);
    done3:;
        value4 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg2, 408, value4);
        value4 = U32(load<U16>(frame, 28));
        store<U8>(arg2, 416, 1u);
        store<U16>(arg2, 412, value4);
    }
    value4 = arg3 + 408u;
    if (!load<U8>(arg3, 416)) {
        owners471((frame + 24u), arg3, 0u);
        if (!load<U8>(arg3, 416)) goto done5;
        arg2 = load<U32>(value4, 0);
        if (!arg2) goto done5;
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value5 - 1u));
        if (value5 != 1u) goto done5;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done5:;
        arg2 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg3, 408, arg2);
        arg2 = U32(load<U16>(frame, 28));
        store<U8>(arg3, 416, 1u);
        store<U16>(arg3, 412, arg2);
    }
    indirect1122((frame + 8u), value6, value4, 1u);
    if (load<U8>(frame, 16)) {
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        value4 = recordwriters731(arg1, (frame + 8u));
        if (load<U8>(arg1, 416)) {
            if ((frame - 400u) == arg1) goto done10;
            arg3 = load<U32>(frame, 8);
            if (arg3) {
                store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
            }
            arg2 = load<U32>(arg1, 408);
            store<U32>(arg1, 408, arg3);
            if (!arg2) goto done10;
            arg1 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done10;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done10:;
            store<U16>(value4, 412, U32(load<U16>(frame, 12)));
            goto done8;
        }
        arg2 = load<U32>(frame, 8);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(arg1, 408, arg2);
        store<U16>(value4, 412, U32(load<U16>(frame, 12)));
        store<U8>(arg1, 416, 1u);
    done8:;
        if (!load<U8>(frame, 16)) goto done6;
        arg1 = load<U32>(frame, 8);
        if (!arg1) goto done6;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done6;
        indirect371((arg1 + 4u));
        freeblock(arg1);
        goto done6;
    }
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
done6:;
    clientmem::popframe(frame, 32);
}

// 原函式 601
void owners601(U32 arg1, U32 arg2) {
    if ((U32(load<U8>(arg1, 11)) & 128u) >> 7) {
        freeblock(load<U32>(arg1, 0));
    }
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    store<U8>(arg2, 11, 0u);
    store<U8>(arg2, 0, 0u);
}

// 原函式 606
void owners606(U32 input) {
    U32 word0;
    store<U32>(input, 1000, 4428312u);
    word0 = owners370((input + 2440u));
    word0 = owners370((input + 1784u));
    word0 = owners370((input + 1000u));
    textview{input, 776}.release();
    textview{input, 272}.release();
    textview{input, 212}.release();
    textview{input, 152}.release();
    textview{input, 92}.release();
    textview{input, 32}.release();
}

// 原函式 607
void owners607(U32 input) {
    U32 word0;
    textview{input, 680}.release();
    word0 = owners370((input + 16u));
}

// 原函式 615
U32 owners615(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    value1 = load<U32>(input, 36);
    if (!value1) {
        value3 = load<U32>(input, 28);
        word0 = value3;
        value4 = load<U32>(input, 24);
        value8 = value4 + 1u;
        if (word0 >= value8) {
            value5 = load<U32>(input, 32);
            goto done3;
        }
        value1 = value3 ? (value3 << 1) : 5u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value8);
        value7 = load<U32>(input, 32);
        value5 = allocblock((value3 * 12u));
        if (!value4) goto done6;
        value1 = 0u;
        if (value4 != 1u) {
            value9 = value4 & 1u;
            value10 = value4 & 4294967294u;
            do {
                value2 = value1 * 12u;
                value6 = value5 + value2;
                value2 = value2 + value7;
                store<U32>(value6, 0, load<U32>(value2, 0));
                store<U32>(value6, 4, load<U32>(value2, 4));
                store<U32>(value6, 8, load<U32>(value2, 8));
                store<U32>(value2, 8, 0u);
                store<U64>(value2, 0, 0ull);
                value2 = (value1 | 1u) * 12u;
                value6 = value5 + value2;
                value2 = value2 + value7;
                store<U32>(value6, 0, load<U32>(value2, 0));
                store<U32>(value6, 4, load<U32>(value2, 4));
                store<U32>(value6, 8, load<U32>(value2, 8));
                store<U32>(value2, 8, 0u);
                store<U64>(value2, 0, 0ull);
                value1 = value1 + 2u;
                word0 = value1;
            } while (word0 != value10);
            if (!value9) goto done6;
        }
        value1 = value1 * 12u;
        value2 = value5 + value1;
        value1 = value1 + value7;
        store<U32>(value2, 0, load<U32>(value1, 0));
        store<U32>(value2, 4, load<U32>(value1, 4));
        store<U32>(value2, 8, load<U32>(value1, 8));
        store<U32>(value1, 8, 0u);
        store<U64>(value1, 0, 0ull);
    done6:;
        freeblock(value7);
        store<U32>(input, 32, value5);
        store<U32>(input, 28, value3);
    done3:;
        value3 = value5 + (value4 * 12u);
        store<U32>(value3, 8, 0u);
        store<U64>(value3, 0, 0ull);
        store<U32>(input, 24, value8);
        return value4;
    }
    word0 = (load<U32>(input, 44) + (value1 << 2)) - 4u;
    value3 = load<U32>(word0, 0);
    store<U32>(input, 36, (value1 - 1u));
    return value3;
}

// 原函式 622
void owners622(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    if (!load<U8>(input, 7)) {
        value2 = input + 2888u;
        do {
            owners622((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = load<U8>(input, 6);
            value4 = U32(value1 < value3);
            ++value1;
        } while (value4);
        if (!value3) goto done2;
        value2 = input + 8u;
        value1 = 0u;
        do {
            word0 = indirect510(((value2 + (value1 * 960u)) + 24u));
            ++value1;
            word0 = value1;
        } while (word0 < U32(load<U8>(input, 6)));
        goto done2;
    }
    if (!load<U8>(input, 6)) goto done2;
    value2 = input + 8u;
    do {
        word0 = indirect510(((value2 + (value1 * 960u)) + 24u));
        ++value1;
        word0 = value1;
    } while (word0 < U32(load<U8>(input, 6)));
done2:;
    freeblock(input);
}

// 原函式 626
void owners626() {
    U32 value0 = 0, value1 = 0, word0;
    if (!load<U8>(6581712u, 0)) {
        do {
            if (!U32(load<U8>((value0 + 6568192u), 0u))) {
                store<U8>((value0 + 6568192u), 0u, 1u);
                store<U32>(((value0 << 2) + 6568320u), 0u, 0u);
                store<U32>(6581716u, 0, value0);
                word0 = 0u;
                goto done3;
            }
            ++value0;
            word0 = value0;
        } while (word0 != 128u);
        word0 = 6u;
    done3:;
        if (!(!word0)) {
            browserhooks413();
            __builtin_trap();
        }
        store<U8>(6581712u, 0, 1u);
    }
    if (!load<U8>(6581713u, 0)) {
        value0 = 28u;
        value1 = load<U32>(6581716u, 0);
        if (value1 > 127u) goto done9;
        if (!U32(load<U8>((value1 + 6568192u), 0u))) goto done9;
        store<U32>(((value1 << 2) + 6568320u), 0u, 6581716u);
        value0 = 0u;
    done9:;
        if (value0) goto done7;
        store<U8>(6581713u, 0, 1u);
    }
    value0 = allocblock(12u);
    word0 = value0;
    if (!word0) goto done7;
    store<U32>(value0, 4, 0u);
    store<U32>(value0, 0, 211u);
    store<U32>(value0, 8, load<U32>(6581720u, 0));
    store<U32>(6581720u, 0, value0);
done7:;
}

// 原函式 627
void owners627(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    textview{input, 1336}.release();
    word0 = owners370((input + 664u));
    textview{input, 480}.release();
    textview{input, 220}.release();
    textview{input, 116}.release();
    value1 = load<U32>(input, 92);
    value2 = load<U32>(input, 84);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 92);
    }
    store<U32>(input, 84, 0u);
    freeblock(value1);
    textview{input, 68}.release();
    textview{input, 24}.release();
}

// 原函式 628
U32 owners628(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 copydest;
    U32 word0;
    F32 value7 = 0;
    value1 = load<U32>(input, 4);
    word0 = value1;
    value3 = load<U32>(input, 0);
    value4 = value3 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(input, 8);
        goto done2;
    }
    value1 = value1 ? (value1 << 1) : 1u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value4);
    value5 = load<U32>(input, 8);
    value1 = allocblock((value2 * 36u));
    copydest = copymemory(value1, value5, (value3 * 36u));
    freeblock(value5);
    store<U32>(input, 8, copydest);
    store<U32>(input, 4, value2);
done2:;
    value1 = value1 + (value3 * 36u);
    store<U64>(value1, 0, 0ull);
    store<U32>(value1, 32, 0u);
    store<U64>(value1, 24, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    value7 = owners425(-500.0f, 500.0f);
    store<F32>(value1, 16, owners425(-500.0f, 200.0f));
    store<F32>(value1, 12, value7);
    value7 = owners425(500.0f, 1000.0f);
    store<U32>(value1, 24, 1065353216u);
    store<F32>(value1, 20, value7);
    store<F32>(value1, 28, owners425(2.0f, 5.0f));
    store<F32>(value1, 32, owners425(0.0f, 6.2831854820251465f));
    store<U32>(input, 0, value4);
    return value1;
}

// 原函式 629
void owners629(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(16);
    value4 = arg2 + 408u;
    if (!load<U8>(arg2, 416)) {
        owners471(frame, arg2, 0u);
        if (!load<U8>(arg2, 416)) goto done3;
        value2 = load<U32>(value4, 0);
        if (!value2) goto done3;
        value5 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value5 - 1u));
        if (value5 != 1u) goto done3;
        indirect371((value2 + 4u));
        freeblock(value2);
    done3:;
        value2 = load<U32>(frame, 0);
        store<U32>(frame, 0, 0u);
        store<U32>(arg2, 408, value2);
        value2 = U32(load<U16>(frame, 4));
        store<U8>(arg2, 416, 1u);
        store<U16>(arg2, 412, value2);
    }
    indirect1105(frame, value4);
    value5 = U32(load<U8>(frame, 8));
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U32>(arg1, 256, arg1);
    value2 = arg1 + 408u;
    if (value5) {
        value4 = recordwriters731(arg1, frame);
        if (load<U8>(arg1, 416)) {
            if (value2 == frame) goto done7;
            arg2 = load<U32>(frame, 0);
            if (arg2) {
                store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
            }
            arg1 = load<U32>(value2, 0);
            store<U32>(value2, 0, arg2);
            if (!arg1) goto done7;
            arg2 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, (arg2 - 1u));
            if (arg2 != 1u) goto done7;
            indirect371((arg1 + 4u));
            freeblock(arg1);
        done7:;
            store<U16>(value4, 412, U32(load<U16>(frame, 4)));
            goto done4;
        }
        arg2 = load<U32>(frame, 0);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(arg1, 408, arg2);
        store<U16>(value4, 412, U32(load<U16>(frame, 4)));
        store<U8>(arg1, 416, 1u);
        goto done4;
    }
    value5 = browserhooks546(arg1, arg2);
    value6 = load<U8>(arg1, 416);
    if (value6 == U32(load<U8>(arg2, 416))) {
        if (!value6) goto done4;
        if (arg2 == value5) goto done11;
        value4 = load<U32>(value4, 0);
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
        }
        arg1 = load<U32>(value2, 0);
        store<U32>(value2, 0, value4);
        if (!arg1) goto done11;
        value2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (value2 - 1u));
        if (value2 != 1u) goto done11;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done11:;
        store<U16>(value5, 412, U32(load<U16>(arg2, 412)));
        goto done4;
    }
    if (value6) {
        arg2 = load<U32>(value2, 0);
        if (!arg2) goto done14;
        value2 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value2 - 1u));
        if (value2 != 1u) goto done14;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done14:;
        store<U8>(arg1, 416, 0u);
        goto done4;
    }
    value2 = load<U32>(value4, 0);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) + 1u));
    }
    store<U32>(arg1, 408, value2);
    store<U16>(value5, 412, U32(load<U16>(arg2, 412)));
    store<U8>(arg1, 416, 1u);
done4:;
    if (!load<U8>(frame, 8)) goto done16;
    arg1 = load<U32>(frame, 0);
    if (!arg1) goto done16;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done16;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done16:;
    clientmem::popframe(frame, 16);
}

// 原函式 635
void owners635(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0;
    U64 value14 = 0;
    frame = clientmem::pushframe(3568);
    store<U32>(frame, 0, 443412u);
    owners424((frame | 4u));
    store<U32>(frame, 439, 0u);
    store<U32>(frame, 576, 0u);
    store<U32>(frame, 520, 0u);
    store<U32>(frame, 464, 0u);
    store<U8>(frame, 668, 0u);
    store<U8>(frame, 660, 0u);
    store<U8>(frame, 656, 0u);
    store<U8>(frame, 652, 0u);
    store<U64>(frame, 644, 4294967296ull);
    store<U8>(frame, 640, 1u);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 624, 0u);
    store<U64>(frame, 568, 0ull);
    store<U64>(frame, 512, 0ull);
    store<U64>(frame, 456, 0ull);
    store<U32>(frame, 448, 4294967295u);
    store<U8>(frame, 445, 0u);
    store<U16>(frame, 443, 257u);
    store<U8>(frame, 683, 2u);
    store<U64>(frame, 632, 281478189547520ull);
    store<U16>(frame, 628, 0u);
    store<U32>(frame, 0, 4428252u);
    store<U32>(frame, 700, 0u);
    store<U64>(frame, 692, 4710765211269055119ull);
    store<U16>(frame, 688, 0u);
    store<U32>(frame, 684, 16777215u);
    store<U16>(frame, 672, 30770u);
    store<U8>(frame, 674, 0u);
    if (!U32((arg2 & 255u) ? 0u : U32((arg2 & 65535u) <= 255u))) {
        store<U16>(frame, 636, arg2);
    }
    store<U32>(frame, 632, 1114636288u);
    value5 = frame + 2848u;
    value3 = recordwriters367(value5, frame);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 628)));
    store<U32>(value3, 648, load<U32>(frame, 648));
    store<U64>(value3, 640, load<U64>(frame, 640));
    store<U64>(value3, 632, load<U64>(frame, 632));
    store<U64>(value3, 652, load<U64>(frame, 652));
    store<U64>(value3, 660, load<U64>(frame, 660));
    store<U8>(value3, 668, U32(load<U8>(frame, 668)));
    store<U32>(value3, 680, load<U32>(frame, 680));
    store<U64>(value3, 672, load<U64>(frame, 672));
    store<U64>(frame, 672, 0ull);
    store<U32>(frame, 680, 0u);
    store<U64>(value3, 692, load<U64>(frame, 692));
    store<U64>(value3, 684, load<U64>(frame, 684));
    store<F32>(value3, 700, load<F32>(frame, 700));
    value4 = recordwriters367((frame + 704u), value3);
    store<U32>(value4, 0, 4428252u);
    store<U16>(value4, 628, U32(load<U16>(value3, 628)));
    store<U32>(value4, 648, load<U32>(value3, 648));
    store<U64>(value4, 640, load<U64>(value3, 640));
    store<U64>(value4, 632, load<U64>(value3, 632));
    store<U8>(value4, 668, U32(load<U8>(value3, 668)));
    store<U64>(value4, 660, load<U64>(value3, 660));
    store<U64>(value4, 652, load<U64>(value3, 652));
    store<U32>(value4, 680, load<U32>(value3, 680));
    store<U64>(value4, 672, load<U64>(value3, 672));
    store<U64>(value3, 672, 0ull);
    store<U32>(value3, 680, 0u);
    store<U64>(value4, 684, load<U64>(value3, 684));
    store<U64>(value4, 692, load<U64>(value3, 692));
    store<F32>(value4, 700, load<F32>(value3, 700));
    word0 = owners370(value3);
    value3 = recordwriters367((frame + 2128u), value4);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value4, 628)));
    store<U32>(value3, 648, load<U32>(value4, 648));
    store<U64>(value3, 640, load<U64>(value4, 640));
    store<U64>(value3, 632, load<U64>(value4, 632));
    store<U8>(value3, 668, U32(load<U8>(value4, 668)));
    store<U64>(value3, 660, load<U64>(value4, 660));
    store<U64>(value3, 652, load<U64>(value4, 652));
    store<U32>(value3, 680, load<U32>(value4, 680));
    store<U64>(value3, 672, load<U64>(value4, 672));
    store<U32>(value4, 680, 0u);
    store<U64>(value4, 672, 0ull);
    store<U64>(value3, 692, load<U64>(value4, 692));
    store<U64>(value3, 684, load<U64>(value4, 684));
    store<F32>(value3, 700, load<F32>(value4, 700));
    store<U16>(frame, 1408, arg2);
    arg2 = recordwriters367(value5, value3);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(arg2, 628, U32(load<U16>(value3, 628)));
    store<U32>(arg2, 648, load<U32>(value3, 648));
    store<U64>(arg2, 640, load<U64>(value3, 640));
    store<U64>(arg2, 632, load<U64>(value3, 632));
    store<U8>(arg2, 668, U32(load<U8>(value3, 668)));
    store<U64>(arg2, 660, load<U64>(value3, 660));
    store<U64>(arg2, 652, load<U64>(value3, 652));
    store<U32>(arg2, 680, load<U32>(value3, 680));
    store<U64>(arg2, 672, load<U64>(value3, 672));
    store<U64>(value3, 672, 0ull);
    store<U32>(value3, 680, 0u);
    store<U64>(arg2, 684, load<U64>(value3, 684));
    store<U64>(arg2, 692, load<U64>(value3, 692));
    store<F32>(arg2, 700, load<F32>(value3, 700));
    value5 = recordwriters367((frame + 1424u), arg2);
    store<U32>(value5, 0, 4428252u);
    store<U16>(frame, 2052, U32(load<U16>(arg2, 628)));
    store<U32>((frame + 2072u), 0u, load<U32>(arg2, 648));
    store<U64>((frame + 2064u), 0u, load<U64>(arg2, 640));
    store<U64>(frame, 2056, load<U64>(arg2, 632));
    store<U8>((frame + 2092u), 0u, U32(load<U8>(arg2, 668)));
    store<U64>((frame + 2084u), 0u, load<U64>(arg2, 660));
    store<U64>(frame, 2076, load<U64>(arg2, 652));
    store<U32>((frame + 2104u), 0u, load<U32>(arg2, 680));
    store<U64>(frame, 2096, load<U64>(arg2, 672));
    store<U64>(arg2, 672, 0ull);
    store<U32>(arg2, 680, 0u);
    store<U64>((frame + 2116u), 0u, load<U64>(arg2, 692));
    store<U64>(frame, 2108, load<U64>(arg2, 684));
    store<F32>(frame, 2124, load<F32>(arg2, 700));
    word0 = owners370(arg2);
    textview{value3, 672}.release();
    word0 = owners370(value3);
    store<U16>(frame, 2128, U32(load<U16>(frame, 1408)));
    value3 = recordwriters367((frame + 2144u), value5);
    store<U32>(value3, 0, 4428252u);
    store<U16>(frame, 2772, U32(load<U16>(frame, 2052)));
    value6 = frame + 2792u;
    arg2 = frame + 2056u;
    store<U32>(value6, 0, load<U32>(arg2, 16));
    value8 = frame + 2784u;
    store<U64>(value8, 0, load<U64>(arg2, 8));
    store<U64>(frame, 2776, load<U64>(arg2, 0));
    value10 = frame + 2812u;
    arg2 = frame + 2076u;
    store<U8>(value10, 0, U32(load<U8>(arg2, 16)));
    value9 = frame + 2804u;
    store<U64>(value9, 0, load<U64>(arg2, 8));
    store<U64>(frame, 2796, load<U64>(arg2, 0));
    value7 = frame + 2824u;
    arg2 = frame + 2096u;
    store<U32>(value7, 0, load<U32>(arg2, 8));
    store<U64>(frame, 2816, load<U64>(arg2, 0));
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    value11 = frame + 2836u;
    arg2 = frame + 2108u;
    store<U64>(value11, 0, load<U64>(arg2, 8));
    value14 = load<U64>(arg2, 0);
    store<F32>(frame, 2844, load<F32>(frame, 2124));
    store<U64>(frame, 2828, value14);
    store<U16>(frame, 2848, U32(load<U16>(frame, 2128)));
    arg2 = recordwriters367((frame + 2864u), value3);
    store<U32>(arg2, 0, 4428252u);
    value12 = frame + 3504u;
    store<U64>(value12, 0, load<U64>(value8, 0));
    value8 = frame + 3512u;
    store<U32>(value8, 0, load<U32>(value6, 0));
    value13 = frame + 3524u;
    store<U64>(value13, 0, load<U64>(value9, 0));
    value9 = frame + 3532u;
    store<U8>(value9, 0, U32(load<U8>(value10, 0)));
    value6 = frame + 3544u;
    store<U32>(value6, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, 0u);
    store<U16>(frame, 3492, U32(load<U16>(frame, 2772)));
    store<U64>(frame, 3496, load<U64>(frame, 2776));
    store<U64>(frame, 3516, load<U64>(frame, 2796));
    store<U64>(frame, 3536, load<U64>(frame, 2816));
    store<U64>(frame, 2816, 0ull);
    value7 = frame + 3556u;
    store<U64>(value7, 0, load<U64>(value11, 0));
    store<U64>(frame, 3548, load<U64>(frame, 2828));
    store<F32>(frame, 3564, load<F32>(frame, 2844));
    store<U16>(arg1, 0, U32(load<U16>(frame, 2848)));
    store<U32>((recordwriters367((arg1 + 16u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(frame, 3492)));
    store<U32>(arg1, 664, load<U32>(value8, 0));
    store<U64>(arg1, 656, load<U64>(value12, 0));
    store<U64>(arg1, 648, load<U64>(frame, 3496));
    store<U8>(arg1, 684, U32(load<U8>(value9, 0)));
    store<U64>(arg1, 676, load<U64>(value13, 0));
    store<U64>(arg1, 668, load<U64>(frame, 3516));
    store<U32>(arg1, 696, load<U32>(value6, 0));
    store<U64>(arg1, 688, load<U64>(frame, 3536));
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 3536, 0ull);
    store<U64>(arg1, 700, load<U64>(frame, 3548));
    store<U64>(arg1, 708, load<U64>(value7, 0));
    store<F32>(arg1, 716, load<F32>(frame, 3564));
    word0 = owners370(arg2);
    textview{frame, 2816}.release();
    word0 = owners370(value3);
    textview{frame, 2096}.release();
    word0 = owners370(value5);
    textview{value4, 672}.release();
    word0 = owners370(value4);
    textview{frame, 672}.release();
    word0 = owners370(frame);
    clientmem::popframe(frame, 3568);
}

// 原函式 636
void owners636(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 value8 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 allocatedblock;
    frame = clientmem::pushframe(16);
    value3 = newblock(28u);
    store<U64>(value3, 12, 0ull);
    store<U32>(value3, 0, 4429636u);
    store<U64>(value3, 4, 0ull);
    value4 = allocblock(64u);
    store<U32>(value3, 24, value4);
    store<U32>(value3, 20, 64u);
    store<U8>(value4, 0, 20u);
    arg2 = load<U32>(arg2, 0);
    do {
        value2 = value5;
        value6 = arg2 > 127u;
        store<U8>((value2 + (frame + 8u)), 0u, ((arg2 & 127u) | (value6 << 7)));
        value5 = value2 + 1u;
        arg2 = arg2 >> 7;
    } while (value6);
    value6 = value2 + 2u;
    if (value2 < 63u) {
        arg2 = value4;
        goto done3;
    }
    arg2 = 128u;
    do {
        value2 = arg2;
        arg2 = value2 << 1;
    } while (value2 < value6);
    arg2 = allocblock(value2);
    store<U8>(arg2, 0, 20u);
    freeblock(value4);
    store<U32>(value3, 24, arg2);
    store<U32>(value3, 20, value2);
done3:;
    word0 = copymemory((arg2 + 1u), (frame + 8u), value5);
    store<U32>(value3, 16, value6);
    value10 = load<U32>(arg1, 1420);
    store<U32>(arg1, 1420, (value10 + 1u));
    arg2 = load<U32>((arg1 + 1412u), 0u);
    word0 = arg2;
    value11 = load<U32>(arg1, 1408);
    value6 = value11 + 1u;
    if (word0 < value6) {
        arg2 = arg2 ? (arg2 << 1) : 4u;
        do {
            value4 = arg2;
            arg2 = value4 << 1;
        } while (value4 < value6);
        value8 = load<U32>((arg1 + 1416u), 0u);
        allocatedblock = allocblock((value4 << 4));
        value12 = load<U32>(arg1, 1408);
        if (value12) {
            value5 = 0u;
            do {
                arg2 = value5 << 4;
                value2 = allocatedblock + arg2;
                arg2 = arg2 + value8;
                store<U32>(value2, 0, load<U32>(arg2, 0));
                store<U32>(value2, 4, load<U32>(arg2, 4));
                store<U32>(value2, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value2, 12, U32(load<U8>(arg2, 12)));
                ++value5;
                word0 = value5;
            } while (word0 != value12);
        }
        freeblock(value8);
        store<U32>(arg1, 1416, allocatedblock);
        store<U32>(arg1, 1412, value4);
    }
    arg2 = (load<U32>((arg1 + 1416u), 0u)) + (value11 << 4);
    store<U32>(arg2, 4, (value3 + 12u));
    store<U32>(arg2, 0, value10);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, value3);
    store<U32>(arg1, 1408, value6);
    clientmem::popframe(frame, 16);
}

// 原函式 640
void owners640(U32 input) {
    U32 frame = 0, value2 = 0, word0;
    frame = clientmem::pushframe(432);
    if (load<U8>(5440140u, 0)) {
        owners585(frame, 5439712u, input);
        if (load<U8>(5440140u, 0)) {
            word0 = owners516(5439712u, frame);
            input = U32(load<U8>(frame, 424));
            goto done4;
        }
        store<U64>(5439972u, 0, 274877906944ull);
        store<U32>(5439968u, 0, 5439712u);
        word0 = browserhooks502(5439968u, (frame + 256u));
        store<U64>(5440016u, 0, 274877906944ull);
        store<U32>(5440012u, 0, 5439980u);
        word0 = browserhooks501(5440012u, (frame + 300u));
        store<U64>(5440092u, 0, 137438953472ull);
        store<U32>(5440088u, 0, 5440024u);
        word0 = browserhooks500(5440088u, (frame + 376u));
        store<U32>(5440115u, 0, load<U32>(frame, 403));
        store<U64>(5440108u, 0, load<U64>(frame, 396));
        store<U64>(5440100u, 0, load<U64>(frame, 388));
        store<U8>(5440128u, 0, 0u);
        store<U8>(5440120u, 0, 0u);
        if (load<U8>(frame, 416)) {
            store<U32>(5440120u, 0, load<U32>(frame, 408));
            store<U8>(5440128u, 0, 1u);
            store<U16>(5440124u, 0, U32(load<U16>(frame, 412)));
            store<U32>(frame, 408, 0u);
        }
        store<U8>(5440136u, 0, 0u);
        store<U8>(5440132u, 0, 0u);
        input = load<U8>(frame, 424);
        if (input) {
            store<U32>(5440132u, 0, load<U32>(frame, 420));
            store<U8>(5440136u, 0, 1u);
            store<U32>(frame, 420, 4294967295u);
        }
        store<U8>(5440140u, 0, 1u);
    done4:;
        if (!(input & 255u)) goto done8;
        input = load<U32>(frame, 420);
        if (input == 4294967295u) goto done8;
        releasepathid(input);
        store<U32>(frame, 420, 4294967295u);
    done8:;
        if (!load<U8>(frame, 416)) goto done9;
        input = load<U32>(frame, 408);
        if (!input) goto done9;
        value2 = load<U32>(input, 0);
        store<U32>(input, 0, (value2 - 1u));
        if (value2 != 1u) goto done9;
        indirect371((input + 4u));
        freeblock(input);
    done9:;
        if (!(U32(load<U8>(frame, 384)) & 1u)) goto done10;
        input = load<U32>(frame, 376);
        if (!input) goto done10;
        freeblock(input);
    done10:;
        if (!(U32(load<U8>(frame, 308)) & 1u)) goto done11;
        input = load<U32>(frame, 300);
        if (!input) goto done11;
        freeblock(input);
    done11:;
        if (!(U32(load<U8>(frame, 264)) & 1u)) goto done2;
        input = load<U32>(frame, 256);
        if (!input) goto done2;
        freeblock(input);
        goto done2;
    }
    store<U64>(5439972u, 0, 274877906944ull);
    store<U32>(5439968u, 0, 5439712u);
    word0 = browserhooks502(5439968u, (input + 256u));
    store<U64>(5440016u, 0, 274877906944ull);
    store<U32>(5440012u, 0, 5439980u);
    word0 = browserhooks501(5440012u, (input + 300u));
    store<U64>(5440092u, 0, 137438953472ull);
    store<U32>(5440088u, 0, 5440024u);
    word0 = browserhooks500(5440088u, (input + 376u));
    store<U32>(5440115u, 0, load<U32>(input, 403));
    store<U64>(5440108u, 0, load<U64>(input, 396));
    store<U64>(5440100u, 0, load<U64>(input, 388));
    store<U8>(5440128u, 0, 0u);
    store<U8>(5440120u, 0, 0u);
    if (load<U8>(input, 416)) {
        value2 = load<U32>(input, 408);
        store<U32>(input, 408, 0u);
        store<U32>(5440120u, 0, value2);
        value2 = U32(load<U16>(input, 412));
        store<U8>(5440128u, 0, 1u);
        store<U16>(5440124u, 0, value2);
    }
    store<U8>(5440136u, 0, 0u);
    store<U8>(5440132u, 0, 0u);
    if (load<U8>(input, 424)) {
        store<U32>(5440132u, 0, load<U32>(input, 420));
        store<U32>(input, 420, 4294967295u);
        store<U8>(5440136u, 0, 1u);
    }
    store<U8>(5440140u, 0, 1u);
done2:;
    clientmem::popframe(frame, 432);
}

// 原函式 649
U32 owners649(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(16);
    store<U32>(arg1, 8, 0u);
    store<U32>(arg1, 0, arg2);
    word0 = arg1;
    if (arg2) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 1344);
        goto done2;
    }
    word1 = 0u;
done2:;
    store<U32>(word0, 8, word1);
    word0 = fillmemory((arg1 + 12u), 0u, 3528u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    arg2 = arg1 + 20u;
    value3 = 220u;
    do {
        if (arg2 == frame) goto done4;
        value5 = load<U8>(frame, 11);
        value4 = U32(S32((value5 << 24)) >> (24 & 31));
        if (S32(load<S8>(arg2, 11)) >= 0) {
            if (S32(value4) >= 0) {
                store<U64>(arg2, 0, load<U64>(frame, 0));
                store<U32>(arg2, 8, load<U32>(frame, 8));
                goto done4;
            }
            word1 = load<U32>(frame, 0);
            word2 = load<U32>(frame, 4);
            word0 = assigninlinetext(arg2, word1, word2);
            goto done4;
        }
        word1 = load<U32>(frame, 0);
        value4 = S32(value4) < 0;
        word2 = load<U32>(frame, 4);
        word0 = assignheaptext(arg2, (value4 ? word1 : frame), (value4 ? word2 : value5));
    done4:;
        arg2 = arg2 + 12u;
        --value3;
    } while (value3);
    textview{frame}.release();
    store<U32>(arg1, 3540, 0u);
    arg2 = arg1 + 3544u;
    value4 = 0u;
    do {
        value3 = arg2 + (value4 << 3);
        store<U8>(value3, 4, 0u);
        store<U8>(value3, 0, 0u);
        store<U8>(value3, 12, 0u);
        store<U8>(value3, 8, 0u);
        store<U8>(value3, 20, 0u);
        store<U8>(value3, 16, 0u);
        store<U8>(value3, 28, 0u);
        store<U8>(value3, 24, 0u);
        store<U8>(value3, 36, 0u);
        store<U8>(value3, 32, 0u);
        value4 = value4 + 5u;
        word0 = value4;
    } while (word0 != 220u);
    word0 = fillmemory((arg1 + 5304u), 0u, 880u);
    value3 = 220u;
    do {
        store<U8>(arg2, 72, 0u);
        store<U8>(arg2, 64, 0u);
        store<U8>(arg2, 56, 0u);
        store<U8>(arg2, 48, 0u);
        store<U8>(arg2, 40, 0u);
        store<U8>(arg2, 32, 0u);
        store<U8>(arg2, 24, 0u);
        store<U8>(arg2, 16, 0u);
        store<U8>(arg2, 8, 0u);
        store<U8>(arg2, 4, 0u);
        store<U8>(arg2, 0, 0u);
        store<U8>(arg2, 76, 0u);
        store<U8>(arg2, 68, 0u);
        store<U8>(arg2, 60, 0u);
        store<U8>(arg2, 52, 0u);
        store<U8>(arg2, 44, 0u);
        store<U8>(arg2, 36, 0u);
        store<U8>(arg2, 28, 0u);
        store<U8>(arg2, 20, 0u);
        store<U8>(arg2, 12, 0u);
        arg2 = arg2 + 80u;
        value3 = value3 - 10u;
    } while (value3);
    word0 = fillmemory((arg1 + 6184u), 0u, 3524u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    arg2 = arg1 + 6188u;
    value3 = 220u;
    do {
        if (arg2 == frame) goto done11;
        value5 = load<U8>(frame, 11);
        value4 = U32(S32((value5 << 24)) >> (24 & 31));
        if (S32(load<S8>(arg2, 11)) >= 0) {
            if (S32(value4) >= 0) {
                store<U64>(arg2, 0, load<U64>(frame, 0));
                store<U32>(arg2, 8, load<U32>(frame, 8));
                goto done11;
            }
            word1 = load<U32>(frame, 0);
            word2 = load<U32>(frame, 4);
            word0 = assigninlinetext(arg2, word1, word2);
            goto done11;
        }
        word1 = load<U32>(frame, 0);
        value4 = S32(value4) < 0;
        word2 = load<U32>(frame, 4);
        word0 = assignheaptext(arg2, (value4 ? word1 : frame), (value4 ? word2 : value5));
    done11:;
        arg2 = arg2 + 12u;
        --value3;
    } while (value3);
    textview{frame}.release();
    word0 = fillmemory((arg1 + 9708u), 0u, 1104u);
    word0 = fillmemory((arg1 + 10816u), 0u, 2708u);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 650
U32 owners650(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    value1 = load<U32>(input, 68);
    if (value1) {
        word0 = value1;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 68);
    if (value3) {
        value2 = 1u;
        value6 = load<U32>(value5, 76);
        value1 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 68, (value3 - 1u));
            goto done3;
        }
        value4 = (value6 + (value3 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value4, 0));
        store<U32>(value4, 0, value1);
        word0 = value5;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value4 = value6 + 4u;
            value2 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value2 < value10;
            value4 = value7 ? (value6 + 8u) : value4;
            value2 = value7 ? value10 : value2;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value2) {
                value11 = (value3 - 3u) >> 1;
                value3 = value6;
                do {
                    value7 = value4;
                    store<U32>(value3, 0, value2);
                    if (S32(value9) > S32(value11)) goto done10;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value4 = value6 + (value9 << 2);
                    value2 = load<U32>(value4, 0);
                    value12 = value3 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value4, 4);
                        value3 = value2 < value5;
                        value4 = value3 ? (value4 + 4u) : value4;
                        value9 = value3 ? value12 : value9;
                        value2 = value3 ? value5 : value2;
                    }
                    value3 = value7;
                } while (value2 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 68, word1);
        goto done3;
    }
    value2 = load<U32>(value5, 52);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>((value5 + 64u), 0u);
        word0 = (word0 + (load<U32>(value5, 56) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value5, 52, (value2 + 1u));
        value1 = value4 + (value2 * 408u);
        goto done3;
    }
    value1 = allocblock(52224u);
    value2 = load<U32>(value5, 60);
    word0 = value2;
    value3 = load<U32>(value5, 56);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>((value5 + 64u), 0u);
        goto done13;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value7);
    value8 = value5 + 64u;
    value6 = load<U32>(value8, 0);
    value4 = allocblock((value2 << 2));
    value9 = copymemory(value4, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value8, 0, value9);
    store<U32>(value5, 60, value2);
done13:;
    store<U32>((value4 + (value3 << 2)), 0u, value1);
    store<U32>(value5, 52, 1u);
    store<U32>(value5, 56, value7);
done3:;
    store<U32>(input, 68, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U8>(value1, 192, 0u);
    store<U8>(value1, 24, 0u);
    store<U32>(value1, 20, 0u);
    store<U8>(value1, 16, 0u);
    store<U32>(value1, 12, 1u);
    store<U32>(value1, 8, value2);
    store<U64>(value1, 176, 0ull);
    store<U8>(value1, 184, 0u);
    store<U64>(value1, 200, 0ull);
    store<U64>(value1, 208, 0ull);
    store<U64>(value1, 216, 0ull);
    store<U64>(value1, 224, 0ull);
    store<U64>(value1, 232, 0ull);
    store<U64>(value1, 240, 0ull);
    store<U32>(value1, 248, 0u);
    store<U64>(value1, 28, 0ull);
    store<U64>(value1, 36, 0ull);
    store<U32>(value1, 43, 0u);
    word0 = fillmemory((value1 + 48u), 0u, 125u);
    store<U64>(value1, 272, 0ull);
    store<U8>(value1, 264, 0u);
    store<U64>(value1, 256, 0ull);
    store<U64>(value1, 280, 0ull);
    store<U64>(value1, 288, 0ull);
    store<U64>(value1, 296, 0ull);
    store<U64>(value1, 304, 0ull);
    store<U64>(value1, 312, 0ull);
    store<U64>(value1, 320, 0ull);
    store<U32>(value1, 392, 0u);
    store<U8>(value1, 384, 0u);
    store<U8>(value1, 336, 0u);
    store<U8>(value1, 328, 1u);
    store<F64>(value1, 400, clockms());
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 2u));
    value1 = load<U32>(input, 68);
    value3 = load<U32>(input, 0);
    value7 = load<U32>(value3, 84);
    store<U16>(value1, 4, value7);
    value2 = load<U32>(value3, 88);
    word0 = value2;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value2 = load<U32>(value3, 92);
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 16u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value6);
    value8 = load<U32>(value3, 92);
    value2 = allocblock((value4 << 2));
    value5 = copymemory(value2, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value3, 92, value5);
    store<U32>(value3, 88, value4);
done16:;
    store<U32>((value2 + (value7 << 2)), 0u, value1);
    store<U32>(value3, 84, value6);
    word0 = load<U32>(input, 68);
done2:;
    return word0;
}

// 原函式 662
void owners662(U32 input) {
    U32 word0;
    textview{input, 7536}.release();
    textview{input, 7488}.release();
    word0 = owners370((input + 6808u));
    textview{input, 6600}.release();
    word0 = owners370((input + 5920u));
    textview{input, 5712}.release();
    word0 = owners370((input + 5032u));
    textview{input, 4704}.release();
    word0 = owners370((input + 4024u));
    textview{input, 3616}.release();
    word0 = owners370((input + 2936u));
    textview{input, 2728}.release();
    word0 = owners370((input + 2048u));
    textview{input, 1712}.release();
    word0 = owners370((input + 1032u));
    textview{input, 696}.release();
    word0 = owners370((input + 16u));
}

// 原函式 663
void owners663(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    textview{input, 3816}.release();
    word0 = owners370((input + 3136u));
    textview{input, 2928}.release();
    word0 = owners370((input + 2248u));
    textview{input, 2040}.release();
    word0 = owners370((input + 1360u));
    textview{input, 1152}.release();
    word0 = owners370((input + 472u));
    textview{input, 268}.release();
    value1 = load<U32>(input, 240);
    value2 = load<U32>(input, 232);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 240);
    }
    store<U32>(input, 232, 0u);
    freeblock(value1);
    textview{input, 216}.release();
    textview{input, 20}.release();
}

// 原函式 677
void owners677(U32 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5, F64 arg6) {
    U32 value6 = 0, frame = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    F32 value11 = 0, value12 = 0, real1;
    frame = clientmem::pushframe(32);
    if (arg4 < 1e-05) {
        value11 = F32(arg3);
        store<F32>(frame, 20, value11);
        value12 = F32(arg2);
        store<F32>(frame, 16, value12);
        value8 = arg1 + 300u;
        value6 = load<U32>(arg1, 304);
        if (!value6) goto done8;
        word0 = (value6 + load<U32>(value8, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done8;
        value6 = load<U32>(arg1, 260);
        if (!value6) goto done2;
        word0 = (load<U32>(arg1, 256) + (value6 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(frame, 16));
        goto done7;
    done8:;
        store<U32>(arg1, 400, load<U32>(arg1, 260));
        browserhooks395((arg1 + 256u), (frame + 16u));
        store<U8>(frame, 15, 0u);
        browserhooks380(value8, (frame + 15u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
    done7:;
        if (load<U8>(arg1, 416)) {
            value6 = load<U32>(arg1, 408);
            if (!value6) goto done11;
            value9 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value9 - 1u));
            if (value9 != 1u) goto done11;
            indirect371((value6 + 4u));
            freeblock(value6);
        done11:;
            store<U8>(arg1, 416, 0u);
        }
        value9 = arg1 + 420u;
        value10 = arg1 + 424u;
        if (load<U8>(value10, 0)) {
            value6 = load<U32>(arg1, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        store<F32>(frame, 20, value11);
        store<F32>(frame, 16, value12);
        recordwriters387(arg1);
        browserhooks395((arg1 + 256u), (frame + 16u));
        store<U8>(frame, 15, 1u);
        browserhooks380(value8, (frame + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value6 = load<U32>(arg1, 408);
            if (!value6) goto done15;
            value8 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value8 - 1u));
            if (value8 != 1u) goto done15;
            indirect371((value6 + 4u));
            freeblock(value6);
        done15:;
            store<U8>(arg1, 416, 0u);
        }
        if (!load<U8>(arg1, 424)) goto done3;
        value6 = load<U32>(arg1, 420);
        if (value6 != 4294967295u) goto done5;
        goto done4;
    }
    if ((arg6 - arg5) >= 6.283185307179586) {
        arg6 = arg5 + 6.283185307179586;
        goto done16;
    }
    if (!U32(arg5 > arg6)) goto done16;
    arg6 = (6.283185307179586 - (F64((values905((F32((arg5 - arg6))), 6.2831854820251465f))))) + arg5;
done16:;
    value11 = F32((arg3 - arg4));
    store<F32>(frame, 20, value11);
    real1 = value11;
    value11 = F32((arg4 + arg4));
    store<F32>(frame, 28, (real1 + value11));
    value12 = F32((arg2 - arg4));
    store<F32>(frame, 16, value12);
    store<F32>(frame, 24, (value12 + value11));
    arg2 = arg5 * 57.29577951308232;
    value11 = F32(((arg6 * 57.29577951308232) - arg2));
    if ((__builtin_fabsf((value11 + -360.0f))) <= 0.000244140625f) {
        value6 = frame + 16u;
        word0 = mathusers483(arg1, value6, F32(arg2), 180.0f);
        word0 = mathusers483(word0, value6, (F32((arg2 + 180.0))), 180.0f);
        goto done18;
    }
    value12 = F32(arg2);
    if ((__builtin_fabsf((value11 + 360.0f))) <= 0.000244140625f) {
        value6 = frame + 16u;
        word0 = mathusers483(arg1, value6, value12, -180.0f);
        word0 = mathusers483(word0, value6, (F32((arg2 + -180.0))), -180.0f);
        goto done18;
    }
    word0 = mathusers483(arg1, (frame + 16u), value12, value11);
done18:;
    if (load<U8>(arg1, 416)) {
        value6 = load<U32>(arg1, 408);
        if (!value6) goto done22;
        value8 = load<U32>(value6, 0);
        store<U32>(value6, 0, (value8 - 1u));
        if (value8 != 1u) goto done22;
        indirect371((value6 + 4u));
        freeblock(value6);
    done22:;
        store<U8>(arg1, 416, 0u);
    }
    value10 = arg1 + 424u;
    if (!load<U8>(value10, 0)) goto done3;
    value6 = load<U32>(arg1, 420);
    if (value6 == 4294967295u) goto done4;
    value9 = arg1 + 420u;
done5:;
    releasepathid(value6);
    store<U32>(value9, 0, 4294967295u);
done4:;
    store<U8>(value10, 0, 0u);
done3:;
    clientmem::popframe(frame, 32);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 680
U32 owners680(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(864);
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 0, 0u);
    if (load<U8>(5440140u, 0)) {
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        value4 = arg1 + 408u;
        value6 = browserhooks546(arg1, 5439712u);
        value3 = load<U8>(arg1, 416);
        if (value3 == U32(load<U8>(5440128u, 0))) {
            if (!value3) goto done3;
            if (value4 == 5440120u) goto done5;
            value5 = load<U32>(5440120u, 0);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
            }
            value3 = load<U32>(value4, 0);
            store<U32>(value4, 0, value5);
            if (!value3) goto done5;
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value4 - 1u));
            if (value4 != 1u) goto done5;
            indirect371((value3 + 4u));
            freeblock(value3);
        done5:;
            store<U16>(value6, 412, U32(load<U16>(5440124u, 0)));
            goto done3;
        }
        if (value3) {
            value3 = load<U32>(value4, 0);
            if (!value3) goto done8;
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value4 - 1u));
            if (value4 != 1u) goto done8;
            indirect371((value3 + 4u));
            freeblock(value3);
        done8:;
            store<U8>(arg1, 416, 0u);
            goto done3;
        }
        value3 = load<U32>(5440120u, 0);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        }
        store<U32>(arg1, 408, value3);
        store<U16>(value6, 412, U32(load<U16>(5440124u, 0)));
        store<U8>(arg1, 416, 1u);
    done3:;
        store<U8>(arg1, 428, 1u);
    }
    if (!arg2) goto done10;
    store<U8>(frame, 406, 0u);
    arg2 = frame + 376u;
    store<U32>(arg2, 0, (frame + 312u));
    value3 = frame + 300u;
    store<U32>(value3, 0, (frame + 268u));
    store<U64>(frame, 380, 137438953472ull);
    store<U64>(frame, 304, 274877906944ull);
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 416, 0u);
    store<U64>(frame, 692, 274877906944ull);
    store<U16>(frame, 404, 0u);
    store<U32>(frame, 400, 4294967295u);
    store<U16>(frame, 388, 0u);
    store<U64>(frame, 260, 274877906944ull);
    store<U8>(frame, 420, 0u);
    store<U8>(frame, 408, 0u);
    store<U64>(frame, 392, 4ull);
    store<U32>(frame, 688, (frame + 432u));
    store<U32>(frame, 256, frame);
    value4 = browserhooks502((frame + 688u), (frame + 256u));
    store<U64>(frame, 736, 274877906944ull);
    value5 = frame + 732u;
    store<U32>(value5, 0, (frame + 700u));
    value3 = browserhooks501(value5, value3);
    store<U64>(frame, 812, 137438953472ull);
    value5 = frame + 808u;
    store<U32>(value5, 0, (frame + 744u));
    value5 = browserhooks500(value5, arg2);
    store<U8>(frame, 848, 0u);
    store<U32>(frame, 835, load<U32>(frame, 403));
    store<U64>(frame, 828, load<U64>(frame, 396));
    store<U8>(frame, 840, 0u);
    store<U64>(frame, 820, load<U64>(frame, 388));
    if (load<U8>(frame, 416)) {
        store<U16>(frame, 844, U32(load<U16>(frame, 412)));
        store<U32>(frame, 840, load<U32>(frame, 408));
        store<U32>(frame, 408, 0u);
        store<U8>(frame, 848, 1u);
    }
    store<U8>(frame, 856, 0u);
    store<U8>(frame, 852, 0u);
    if (load<U8>(frame, 424)) {
        store<U32>(frame, 852, load<U32>(frame, 420));
        store<U32>(frame, 420, 4294967295u);
        store<U8>(frame, 856, 1u);
    }
    store<U8>(frame, 860, 1u);
    owners530((frame + 432u));
    if (!load<U8>(frame, 860)) goto done13;
    if (!load<U8>(frame, 856)) goto done14;
    arg2 = load<U32>(frame, 852);
    if (arg2 == 4294967295u) goto done14;
    releasepathid(arg2);
    store<U32>(frame, 852, 4294967295u);
done14:;
    if (!load<U8>(frame, 848)) goto done15;
    arg2 = load<U32>(frame, 840);
    if (!arg2) goto done15;
    value6 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value6 - 1u));
    if (value6 != 1u) goto done15;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done15:;
    if (!(U32(load<U8>(frame, 816)) & 1u)) goto done16;
    arg2 = load<U32>(value5, 0);
    if (!arg2) goto done16;
    freeblock(arg2);
done16:;
    if (!(U32(load<U8>(frame, 740)) & 1u)) goto done17;
    arg2 = load<U32>(value3, 0);
    if (!arg2) goto done17;
    freeblock(arg2);
done17:;
    if (!(U32(load<U8>(frame, 696)) & 1u)) goto done13;
    arg2 = load<U32>(value4, 0);
    if (!arg2) goto done13;
    freeblock(arg2);
done13:;
    if (!load<U8>(frame, 424)) goto done18;
    arg2 = load<U32>(frame, 420);
    if (arg2 == 4294967295u) goto done18;
    releasepathid(arg2);
    store<U32>(frame, 420, 4294967295u);
done18:;
    if (!load<U8>(frame, 416)) goto done19;
    arg2 = load<U32>(frame, 408);
    if (!arg2) goto done19;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done19;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done19:;
    if (!(U32(load<U8>(frame, 384)) & 1u)) goto done20;
    arg2 = load<U32>(frame, 376);
    if (!arg2) goto done20;
    freeblock(arg2);
done20:;
    if (!(U32(load<U8>(frame, 308)) & 1u)) goto done21;
    arg2 = load<U32>(frame, 300);
    if (!arg2) goto done21;
    freeblock(arg2);
done21:;
    if (!(U32(load<U8>(frame, 264)) & 1u)) goto done10;
    arg2 = load<U32>(frame, 256);
    if (!arg2) goto done10;
    freeblock(arg2);
done10:;
    clientmem::popframe(frame, 864);
    return arg1;
}

// 原函式 682
U32 owners682(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value3 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 59)) & 32u) {
        value3 = load<U32>(value3, 0);
        value15 = (U64(((value3 & 32767u) ^ (value3 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        value5 = U32(value15) >> 7;
        value7 = load<U32>(value1, 1008);
        value2 = load<U32>(value1, 1016);
        value8 = load<U32>(value1, 1004);
        input = 0u;
    repeat4:;
        value1 = value2 & value5;
        value15 = (load<U64>((value8 + value1), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value5 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value1) & value2) << 3);
                word0 = value5;
                if (load<U32>(word0, 0) == value3) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        input = input + 8u;
        value5 = input + value1;
        goto repeat4;
    done5:;
        value6 = load<U32>(value5, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 1004u), value3);
    value11 = load<U32>(frame, 4);
    value2 = load<U32>(input, 0);
    value7 = load<U32>(value2, 988);
    if (value7) {
        value8 = load<U32>(value2, 996);
        value6 = load<U32>(value8, 0);
        if (S32(value7) <= 1) {
            store<U32>(value2, 988, (value7 - 1u));
            goto done8;
        }
        value1 = (value8 + (value7 << 2)) - 4u;
        store<U32>(value8, 0, load<U32>(value1, 0));
        store<U32>(value1, 0, value6);
        word0 = value2;
        value9 = value7 - 1u;
        word1 = value9;
        if (word1 >= 2u) {
            value1 = value8 + 4u;
            value5 = load<U32>(value8, 4);
            if (value9 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value2 = load<U32>(value8, 8);
            value3 = value5 < value2;
            value1 = value3 ? (value8 + 8u) : value1;
            value5 = value3 ? value2 : value5;
            word1 = value3 ? 2u : 1u;
        done12:;
            value3 = word1;
            value10 = load<U32>(value8, 0);
            word1 = value10;
            if (word1 <= value5) {
                value12 = (value7 - 3u) >> 1;
                value2 = value8;
                do {
                    value7 = value1;
                    store<U32>(value2, 0, value5);
                    if (S32(value3) > S32(value12)) goto done15;
                    value2 = value3 << 1;
                    value3 = value2 | 1u;
                    value1 = value8 + (value3 << 2);
                    value5 = load<U32>(value1, 0);
                    value13 = value2 + 2u;
                    word2 = value13;
                    if (S32(value9) > S32(word2)) {
                        value14 = load<U32>(value1, 4);
                        value2 = value5 < value14;
                        value1 = value2 ? (value1 + 4u) : value1;
                        value5 = value2 ? value14 : value5;
                        value3 = value2 ? value13 : value3;
                    }
                    value2 = value7;
                } while (value5 >= value10);
            done15:;
                store<U32>(value7, 0, value10);
            }
            word1 = value9;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 988, word1);
        goto done8;
    }
    value1 = load<U32>(value2, 972);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value2, 984);
        word0 = (word0 + (load<U32>(value2, 976) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value2, 972, (value1 + 1u));
        value6 = value3 + (value1 * 6840u);
        goto done8;
    }
    value6 = allocblock(875520u);
    value1 = load<U32>(value2, 980);
    word0 = value1;
    value7 = load<U32>(value2, 976);
    value8 = value7 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value1 = load<U32>(value2, 984);
        goto done18;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value8);
    value5 = load<U32>(value2, 984);
    value1 = allocblock((value3 << 2));
    copydest = copymemory(value1, value5, (value7 << 2));
    freeblock(value5);
    store<U32>(value2, 984, copydest);
    store<U32>(value2, 980, value3);
done18:;
    store<U32>((value1 + (value7 << 2)), 0u, value6);
    store<U32>(value2, 972, 1u);
    store<U32>(value2, 976, value8);
done8:;
    store<U32>(value11, 4, value6);
    store<U32>(value6, 8, 0u);
    store<U32>(value6, 0, input);
    word1 = load<U32>(input, 0);
    store<U32>(value6, 8, load<U32>(word1, 1344));
    word0 = fillmemory((value6 + 16u), 0u, 1616u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    value5 = value6 + 32u;
    value1 = 100u;
    do {
        if (frame == value5) goto done22;
        value2 = load<U8>(frame, 11);
        value3 = U32(S32((value2 << 24)) >> (24 & 31));
        if (S32(load<S8>(value5, 11)) >= 0) {
            if (S32(value3) >= 0) {
                store<U64>(value5, 0, load<U64>(frame, 0));
                store<U32>(value5, 8, load<U32>(frame, 8));
                goto done22;
            }
            word1 = load<U32>(frame, 0);
            word2 = load<U32>(frame, 4);
            word0 = assigninlinetext(value5, word1, word2);
            goto done22;
        }
        word1 = load<U32>(frame, 0);
        value3 = S32(value3) < 0;
        word2 = load<U32>(frame, 4);
        word0 = assignheaptext(value5, (value3 ? word1 : frame), (value3 ? word2 : value2));
    done22:;
        value5 = value5 + 12u;
        --value1;
    } while (value1);
    textview{frame}.release();
    word0 = fillmemory((value6 + 1632u), 0u, 1936u);
    value1 = value6 + 3568u;
    value3 = 0u;
    do {
        value2 = value1 + (value3 * 12u);
        store<U32>(value2, 0, 0u);
        value7 = value2 + 12u;
        store<U32>(value7, 0, 0u);
        store<U32>(value2, 20, value7);
        store<U32>(value2, 16, value7);
        value7 = value2 + 24u;
        store<U32>(value2, 32, value7);
        store<U32>(value2, 28, value7);
        store<U32>(value2, 24, 0u);
        value7 = value2 + 36u;
        store<U32>(value2, 44, value7);
        store<U32>(value2, 40, value7);
        store<U32>(value2, 36, 0u);
        value7 = value2 + 48u;
        store<U32>(value2, 56, value7);
        store<U32>(value2, 52, value7);
        store<U32>(value2, 48, 0u);
        store<U32>(value2, 8, value2);
        store<U32>(value2, 4, value2);
        value3 = value3 + 5u;
        word0 = value3;
    } while (word0 != 100u);
    word0 = fillmemory((value6 + 4768u), 0u, 400u);
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 8, frame);
    store<U32>(frame, 4, frame);
    value5 = 100u;
    value3 = frame;
    do {
        if (value1 != frame) {
            value3 = load<U32>(value1, 4);
            store<U32>(value3, 8, load<U32>(value1, 8));
            store<U32>(load<U32>(value1, 8), 4u, value3);
            store<U32>(value1, 0, 0u);
            value3 = load<U32>(frame, 8);
            store<U32>(value1, 8, value3);
            store<U32>(value3, 4, value1);
            store<U32>(value1, 4, frame);
            store<U32>(frame, 8, value1);
            value3 = value1;
        }
        value1 = value1 + 12u;
        --value5;
    } while (value5);
    value1 = load<U32>(frame, 4);
    store<U32>(value1, 8, value3);
    store<U32>(load<U32>(frame, 8), 4u, value1);
    word0 = fillmemory((value6 + 5168u), 0u, 1612u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    value5 = value6 + 5180u;
    value1 = 100u;
    do {
        if (frame == value5) goto done30;
        value2 = load<U8>(frame, 11);
        value3 = U32(S32((value2 << 24)) >> (24 & 31));
        if (S32(load<S8>(value5, 11)) >= 0) {
            if (S32(value3) >= 0) {
                store<U64>(value5, 0, load<U64>(frame, 0));
                store<U32>(value5, 8, load<U32>(frame, 8));
                goto done30;
            }
            word1 = load<U32>(frame, 0);
            word2 = load<U32>(frame, 4);
            word0 = assigninlinetext(value5, word1, word2);
            goto done30;
        }
        word1 = load<U32>(frame, 0);
        value3 = S32(value3) < 0;
        word2 = load<U32>(frame, 4);
        word0 = assignheaptext(value5, (value3 ? word1 : frame), (value3 ? word2 : value2));
    done30:;
        value5 = value5 + 12u;
        --value1;
    } while (value1);
    textview{frame}.release();
    store<U64>(value6, 6780, 0ull);
    store<U64>((value6 + 6828u), 0u, 0ull);
    store<U64>((value6 + 6820u), 0u, 0ull);
    store<U64>((value6 + 6812u), 0u, 0ull);
    store<U64>((value6 + 6804u), 0u, 0ull);
    store<U64>((value6 + 6796u), 0u, 0ull);
    store<U64>((value6 + 6788u), 0u, 0ull);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 32u));
    value3 = load<U32>(input, 0);
    value2 = load<U32>(value3, 1028);
    store<U16>(value6, 4, value2);
    input = load<U32>((value3 + 1032u), 0u);
    word0 = input;
    value7 = value2 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value1 = load<U32>((value3 + 1036u), 0u);
        goto done34;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value5 = value3 + 1036u;
    value8 = load<U32>(value5, 0);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value8, (value2 << 2));
    freeblock(value8);
    store<U32>(value5, 0, copydest2);
    store<U32>(value3, 1032, input);
done34:;
    store<U32>((value1 + (value2 << 2)), 0u, value6);
    store<U32>(value3, 1028, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 700
void owners700(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, arg2);
    if (value2) {
        arg1 = load<U32>(value2, 60);
        store<U32>(value2, 60, 0u);
        if (arg1) {
            freeblock(browserhooks903(arg1));
        }
        textview{value2, 48}.release();
        textview{value2, 36}.release();
        textview{value2, 24}.release();
        textview{value2, 12}.release();
        freeblock(value2);
    }
}

// 原函式 708
void owners708(U32 input) {
    U32 value1 = 0;
    if (!(U32(load<U8>(input, 384)) & 1u)) goto done2;
    value1 = load<U32>(input, 376);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!(U32(load<U8>(input, 308)) & 1u)) goto done3;
    value1 = load<U32>(input, 300);
    if (!value1) goto done3;
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 264)) & 1u)) goto done4;
    input = load<U32>(input, 256);
    if (!input) goto done4;
    freeblock(input);
done4:;
}

// 原函式 718
void owners718(U32 input) {
    U32 word0;
    store<U32>(input, 3336, 4428312u);
    word0 = owners370((input + 4776u));
    word0 = owners370((input + 4120u));
    word0 = owners370((input + 3336u));
    if (S32(load<S8>(input, 2699)) < 0) {
        freeblock((load<U32>((input + 2688u), 0u)));
    }
    word0 = owners370((input + 2008u));
    if (S32(load<S8>(input, 1811)) < 0) {
        freeblock((load<U32>((input + 1800u), 0u)));
    }
    word0 = owners370((input + 1120u));
    textview{input, 912}.release();
    word0 = owners370((input + 232u));
    textview{input, 28}.release();
}

// 原函式 724
void owners724(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    textview{input, 3032}.release();
    word0 = owners370((input + 2368u));
    textview{input, 2312}.release();
    word0 = owners370((input + 1648u));
    indirect1047((input + 1356u));
    owners2190((input + 144u));
    value1 = load<U32>(input, 136);
    value2 = load<U32>(input, 128);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 136);
    }
    store<U32>(input, 128, 0u);
    freeblock(value1);
    textview{input, 112}.release();
    value1 = load<U32>(input, 100);
    value2 = load<U32>(input, 92);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 100);
    }
    store<U32>(input, 92, 0u);
    freeblock(value1);
    textview{input, 76}.release();
    value1 = load<U32>(input, 64);
    value2 = load<U32>(input, 56);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 64);
    }
    store<U32>(input, 56, 0u);
    freeblock(value1);
    textview{input, 40}.release();
    value1 = load<U32>(input, 28);
    value2 = load<U32>(input, 20);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 28);
    }
    store<U32>(input, 20, 0u);
    freeblock(value1);
    textview{input, 4}.release();
}

// 原函式 725
void owners725(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, scratch9 = 0, value10 = 0, value11 = 0, frame = 0;
    U32 allocatedblock;
    U32 value13 = 0, scratch14 = 0, value15 = 0, value16 = 0, word0, word1;
    U64 value17 = 0, value18 = 0, value19 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(5401488u, 0);
    value17 = U64(value1) * 3432918353ull;
    value17 = (value17 >> (32ull & 63)) ^ value17;
    value19 = (value17 & 127ull) * 72340172838076673ull;
    value8 = U32(value17);
    value3 = value8 >> 7;
    value4 = load<U32>(5401436u, 0);
    value5 = load<U32>(5401432u, 0);
    value2 = load<U32>(5401444u, 0);
    word0 = load<U32>(input, 0);
    value6 = U32(load<U16>(word0, 0));
repeat4:;
    value3 = value2 & value3;
    value18 = load<U64>((value5 + value3), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value7 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value3) & value2;
            word1 = value7;
            if ((load<U32>((value4 + (word1 * 88u)), 0u)) == value1) goto done5;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (wide0 != 0ull);
    }
    word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        scratch9 = scratch9 + 8u;
        value3 = scratch9 + value3;
        goto repeat4;
    done5:;
        if (value7 != 4294967295u) goto done2;
    }
    value3 = 0u;
    scratch9 = clientmem::pushframe(16);
    value2 = load<U32>(5401432u, 0);
    value4 = load<U32>(5401444u, 0);
    value1 = value4 & (value8 >> 7);
    value17 = load<U64>((value2 + value1), 0u);
    value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value17) {
        do {
            value3 = value3 + 8u;
            value1 = (value3 + value1) & value4;
            value17 = load<U64>((value2 + value1), 0u);
            value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value17;
        } while (!wide0);
    }
    value1 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value1) & value4;
    value3 = load<U32>(5401448u, 0);
    if (value3) goto done10;
    value3 = 0u;
    if (U32(load<U8>((value1 + value2), 0u)) == 254u) goto done10;
    value7 = 0u;
    value1 = load<U32>(5401444u, 0);
    word0 = value1;
    if (!word0) {
        owners2253(1u);
        goto done11;
    }
    word0 = load<U32>(5401440u, 0);
    if (word0 <= U32(U32(value1 == 7u) ? 3u : ((value1 - (value1 >> 3)) >> 1))) {
        scratch14 = clientmem::pushframe(96);
        word0 = 5401448u;
        value3 = load<U32>(5401432u, 0);
        value4 = load<U32>(5401444u, 0);
        value2 = value3 + value4;
        value5 = value2 + 1u;
        word1 = value5;
        if (word1 != value3) {
            value1 = value3;
            value10 = value4 - 7u;
            value11 = ((value10 >> 3) + 1u) & 3u;
            if (value11) {
                do {
                    value17 = load<U64>(value1, 0) & 9259542123273814144ull;
                    store<U64>(value1, 0, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                    value1 = value1 + 8u;
                    ++value7;
                    word1 = value7;
                } while (word1 != value11);
            }
            if (value10 <= 23u) goto done16;
            do {
                value17 = load<U64>(value1, 0) & 9259542123273814144ull;
                store<U64>(value1, 0, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value17 = load<U64>(value1, 8) & 9259542123273814144ull;
                store<U64>(value1, 8, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value17 = load<U64>(value1, 16) & 9259542123273814144ull;
                store<U64>(value1, 16, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value17 = load<U64>(value1, 24) & 9259542123273814144ull;
                store<U64>(value1, 24, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value1 = value1 + 32u;
                word1 = value1;
            } while (word1 != value5);
        }
        value17 = load<U64>(value3, 0);
        store<U8>(value2, 0, 255u);
        store<U64>(value2, 1, value17);
        if (!value4) {
            word1 = 0u;
            goto done14;
        done16:;
            value17 = load<U64>(value3, 0);
            store<U8>(value2, 0, 255u);
            store<U64>(value2, 1, value17);
        }
        value10 = value4 & 7u;
        value5 = 0u;
        value11 = load<U32>(5401436u, 0);
        do {
            value15 = value3 + value5;
            if (U32(load<U8>(value15, 0)) != 254u) goto done22;
            value13 = value11 + (value5 * 88u);
            value17 = U64(load<U32>(value13, 0)) * 3432918353ull;
            value16 = U32(((value17 >> (32ull & 63)) ^ value17));
            value2 = (value16 >> 7) & value4;
            value1 = value2;
            word1 = value1;
            value17 = load<U64>((value2 + value3), 0u);
            value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value17) {
                value7 = 0u;
                value1 = value2;
                do {
                    value7 = value7 + 8u;
                    value1 = (value7 + value1) & value4;
                    value17 = load<U64>((value3 + value1), 0u);
                    value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide1 = value17;
                } while (!wide1);
            }
            value1 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value1) & value4;
            if ((((value1 - value2) ^ (value5 - value2)) & value4) <= 7u) {
                value1 = value16 & 127u;
                store<U8>(value15, 0, value1);
                store<U8>((((value4 & (value5 - 8u)) + value10) + value3), 1u, value1);
                goto done22;
            }
            value2 = value1 + value3;
            value7 = U32(load<U8>(value2, 0));
            word1 = value2;
            value2 = value16 & 127u;
            store<U8>(word1, 0, value2);
            store<U8>((((value4 & (value1 - 8u)) + value10) + value3), 1u, value2);
            if (value7 == 128u) {
                word1 = copymemory((value11 + (value1 * 88u)), value13, 88u);
                store<U8>(value15, 0, 128u);
                store<U8>((((value4 & (value5 - 8u)) + value10) + value3), 1u, 128u);
                goto done22;
            }
            value2 = scratch14 + 8u;
            word1 = copymemory(value2, value13, 88u);
            value1 = value11 + (value1 * 88u);
            word1 = copymemory(value13, value1, 88u);
            word1 = copymemory(value1, value2, 88u);
            --value5;
        done22:;
            ++value5;
            word1 = value5;
        } while (word1 != value4);
        word1 = U32(value4 == 7u) ? 6u : (value4 - (value4 >> 3));
    done14:;
        store<U32>(word0, 0, (word1 - load<U32>(5401440u, 0)));
        clientmem::popframe(scratch14, 96);
        goto done11;
    }
    owners2253(((value1 << 1) | 1u));
done11:;
    value2 = load<U32>(5401432u, 0);
    probehashslot((scratch9 + 8u), value2, load<U32>(5401444u, 0), value8);
    value1 = load<U32>(scratch9, 8);
    value3 = load<U32>(5401448u, 0);
done10:;
    store<U32>(5401440u, 0, (load<U32>(5401440u, 0) + 1u));
    store<U32>(5401448u, 0, U32(value3 - U32(U32(load<U8>((value1 + value2), 0u)) == 128u)));
    clientmem::popframe(scratch9, 16);
    value3 = value1;
    value1 = load<U32>(5401488u, 0);
    value2 = load<U32>(5401436u, 0) + (value3 * 88u);
    store<U16>(value2, 4, value6);
    store<U32>(value2, 0, value1);
    store<U64>(value2, 76, 0ull);
    store<U64>(value2, 68, 68719476736ull);
    store<U64>(value2, 60, 16ull);
    store<U8>(value2, 56, 0u);
    store<U8>(value2, 8, 0u);
    store<U8>(value2, 84, 0u);
    value6 = load<U32>(5401432u, 0);
    value2 = value8 & 127u;
    store<U8>((value3 + value6), 0u, value2);
    value4 = load<U32>(5401444u, 0);
    store<U8>((value6 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, value2);
    word0 = load<U32>(input, 0);
    value6 = U32(load<U16>(word0, 0));
done2:;
    value3 = 0u;
    value5 = U32(load<U8>(clientmem::worldactive, 0));
    store<U16>(frame, 4, value6);
    store<U32>(frame, 0, value1);
    value4 = newblock(28u);
    store<U64>(value4, 12, 0ull);
    store<U32>(value4, 0, 4429636u);
    store<U64>(value4, 4, 0ull);
    value2 = allocblock(64u);
    store<U32>(value4, 24, value2);
    store<U32>(value4, 20, 64u);
    store<U8>(value2, 0, 12u);
    value7 = value4 + 12u;
    scratch9 = frame | 4u;
    do {
        value6 = value3;
        value8 = value1 > 127u;
        store<U8>((value6 + (frame + 8u)), 0u, ((value1 & 127u) | (value8 << 7)));
        ++value3;
        value1 = value1 >> 7;
    } while (value8);
    value8 = value6 + 2u;
    if (value6 < 63u) {
        value6 = value2;
        goto done28;
    }
    value6 = 128u;
    do {
        value1 = value6;
        value6 = value1 << 1;
    } while (value1 < value8);
    value6 = allocblock(value1);
    store<U8>(value6, 0, 12u);
    freeblock(value2);
    store<U32>(value4, 24, value6);
    store<U32>(value4, 20, value1);
done28:;
    word0 = copymemory((value6 + 1u), (frame + 8u), value3);
    store<U32>(value4, 16, value8);
    owners493(scratch9, value7);
    value2 = (value5 & 1u) ? clientmem::worldbase : 0u;
    value11 = load<U32>(value2, 1428);
    store<U32>(value2, 1428, (value11 + 1u));
    value1 = load<U32>(value2, 1420);
    word0 = value1;
    value13 = load<U32>(value2, 1416);
    value8 = value13 + 1u;
    if (word0 < value8) {
        value1 = value1 ? (value1 << 1) : 4u;
        do {
            value6 = value1;
            value1 = value6 << 1;
        } while (value6 < value8);
        value3 = 0u;
        scratch14 = (value5 & 1u) ? clientmem::worldbase : 0u;
        scratch9 = load<U32>(scratch14, 1424);
        allocatedblock = allocblock((value6 << 4));
        value15 = load<U32>(value2, 1416);
        if (value15) {
            do {
                value1 = value3 << 4;
                value5 = allocatedblock + value1;
                value1 = value1 + scratch9;
                store<U32>(value5, 0, load<U32>(value1, 0));
                store<U32>(value5, 4, load<U32>(value1, 4));
                store<U32>(value5, 8, load<U32>(value1, 8));
                store<U64>(value1, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(value1, 12)));
                ++value3;
                word0 = value3;
            } while (word0 != value15);
        }
        freeblock(scratch9);
        store<U32>(value2, 1420, value6);
        store<U32>(scratch14, 1424, allocatedblock);
    }
    value1 = load<U32>(value2, 1424) + (value13 << 4);
    store<U32>(value1, 4, value7);
    store<U32>(value1, 0, value11);
    store<U8>(value1, 12, 1u);
    store<U32>(value1, 8, value4);
    store<U32>(value2, 1416, value8);
    store<U32>(5401488u, 0, (load<U32>(5401488u, 0) + 1u));
    word0 = load<U32>(input, 0);
    word0 = load<U16>(word0, 0);
    value1 = recordwriters1221(word0);
    store<U32>(load<U32>(input, 4), 0u, value1);
    word0 = load<U32>(input, 8);
    store<U8>(word0, 0, U32(U32(value1 != 0u) & U32(load<U32>(5401440u, 0) < 1000u)));
    clientmem::popframe(frame, 16);
}

// 原函式 729
U32 owners729(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value1 = load<U32>(input, 92);
    if (value1) {
        word0 = value1;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value4 = load<U32>(value5, 560);
    if (value4) {
        value2 = 1u;
        value6 = load<U32>(value5, 568);
        value1 = load<U32>(value6, 0);
        if (S32(value4) <= 1) {
            store<U32>(value5, 560, (value4 - 1u));
            goto done3;
        }
        value3 = (value6 + (value4 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value1);
        word0 = value5;
        value8 = value4 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value2 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value2 < value10;
            value3 = value7 ? (value6 + 8u) : value3;
            value2 = value7 ? value10 : value2;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value2) {
                value11 = (value4 - 3u) >> 1;
                value4 = value6;
                do {
                    value7 = value3;
                    store<U32>(value4, 0, value2);
                    if (S32(value9) > S32(value11)) goto done10;
                    value4 = value9 << 1;
                    value9 = value4 | 1u;
                    value3 = value6 + (value9 << 2);
                    value2 = load<U32>(value3, 0);
                    value12 = value4 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value3, 4);
                        value4 = value2 < value5;
                        value3 = value4 ? (value3 + 4u) : value3;
                        value9 = value4 ? value12 : value9;
                        value2 = value4 ? value5 : value2;
                    }
                    value4 = value7;
                } while (value2 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 560, word1);
        goto done3;
    }
    value2 = load<U32>(value5, 544);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 556);
        word0 = (word0 + (load<U32>(value5, 548) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value5, 544, (value2 + 1u));
        value1 = value3 + (value2 * 360u);
        goto done3;
    }
    value1 = allocblock(46080u);
    value2 = load<U32>(value5, 552);
    word0 = value2;
    value4 = load<U32>(value5, 548);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value5, 556);
        goto done13;
    }
    value3 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value7);
    value6 = load<U32>(value5, 556);
    value3 = allocblock((value2 << 2));
    copydest = copymemory(value3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value5, 556, copydest);
    store<U32>(value5, 552, value2);
done13:;
    store<U32>((value3 + (value4 << 2)), 0u, value1);
    store<U32>(value5, 544, 1u);
    store<U32>(value5, 548, value7);
done3:;
    store<U32>(input, 92, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U64>(value1, 24, 0ull);
    value3 = value1 + 12u;
    store<U32>(value1, 20, value3);
    store<U32>(value1, 16, value3);
    store<U32>(value1, 12, 0u);
    store<U32>(value1, 8, value2);
    store<U64>(value1, 29, 0ull);
    store<U8>(value1, 72, 0u);
    store<U8>(value1, 52, 0u);
    store<U8>(value1, 40, 0u);
    store<U64>(value1, 56, 0ull);
    store<U8>((value1 + 64u), 0u, 0u);
    store<U8>(value1, 152, 0u);
    store<U8>(value1, 128, 0u);
    store<U64>(value1, 136, 0ull);
    store<U8>(value1, 144, 0u);
    store<U64>(value1, 80, 0ull);
    store<U64>(value1, 88, 0ull);
    store<U64>(value1, 96, 0ull);
    store<U8>(value1, 104, 0u);
    store<U8>(value1, 164, 0u);
    store<U32>(value1, 160, 1065353216u);
    store<U64>(value1, 168, 0ull);
    store<U64>(value1, 176, 0ull);
    store<U64>(value1, 184, 0ull);
    store<U64>(value1, 192, 0ull);
    store<U64>(value1, 197, 0ull);
    store<U32>(value1, 208, 4294967295u);
    store<U32>(value1, 336, 0u);
    store<U8>(value1, 332, 0u);
    store<U32>(value1, 328, 0u);
    word0 = fillmemory((value1 + 212u), 0u, 113u);
    value2 = value1 + 348u;
    store<U32>(value1, 356, value2);
    store<U32>(value1, 352, value2);
    store<U32>(value1, 348, 0u);
    value2 = value1 + 336u;
    store<U32>(value1, 344, value2);
    store<U32>(value1, 340, value2);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 16u));
    value1 = load<U32>(input, 92);
    value4 = load<U32>(input, 0);
    value7 = load<U32>(value4, 576);
    store<U16>(value1, 4, value7);
    value2 = load<U32>(value4, 580);
    word0 = value2;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value2 = load<U32>(value4, 584);
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 16u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value6);
    value8 = load<U32>(value4, 584);
    value2 = allocblock((value3 << 2));
    value5 = copymemory(value2, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value4, 584, value5);
    store<U32>(value4, 580, value3);
done16:;
    store<U32>((value2 + (value7 << 2)), 0u, value1);
    store<U32>(value4, 576, value6);
    word0 = load<U32>(input, 92);
done2:;
    return word0;
}

// 原函式 744
void owners744(U32 arg1, U32 arg2) {
    U32 word0;
    if ((U32(load<U8>(arg1, 11)) & 128u) >> 7) {
        word0 = load<U32>(arg1, 8);
        freeblock(load<U32>(arg1, 0));
    }
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    store<U8>(arg2, 11, 0u);
    store<U32>(arg2, 0, 0u);
}

// 原函式 747
U32 owners747(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, word0, word3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg4);
    value6 = recordwriters713((frame + 8u), arg2);
    value4 = load<U32>(frame, 12);
    arg4 = clientmem::pushframe(16);
    store<U32>(arg4, 12, value4);
    store<U32>(arg4, 8, value4);
    arg2 = 4294967295u;
    value4 = buffers736(0u, 0u, arg3, value4);
    word0 = value4;
    if (S32(word0) < 0) goto done2;
    word0 = arg1;
    ++value4;
    arg1 = allocblock(value4);
    store<U32>(word0, 0, arg1);
    if (!arg1) goto done2;
    word3 = load<U32>(arg4, 12);
    arg2 = buffers736(arg1, value4, arg3, word3);
done2:;
    clientmem::popframe(arg4, 16);
    arg1 = load<U32>(value6, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 754
void owners754(U32 input) {
    U32 word0;
    if (S32(load<S8>(input, 1795)) < 0) {
        freeblock((load<U32>((input + 1784u), 0u)));
    }
    word0 = owners370((input + 1104u));
    if (S32(load<S8>(input, 1059)) < 0) {
        freeblock((load<U32>((input + 1048u), 0u)));
    }
    word0 = indirect384((input + 104u));
    textview{input, 60}.release();
}

// 原函式 755
void owners755(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 copydest20;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 copydest5;
    U32 copydest6;
    U32 copydest21;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest7;
    U32 copydest9;
    U32 copydest10;
    U32 copydest11;
    U32 copydest12;
    U32 copydest13;
    U32 value32 = 0, value33 = 0, value34 = 0, value36 = 0, value37 = 0;
    U32 copydest2;
    U32 copydest8;
    U32 copydest15;
    U32 copydest17;
    U32 copydest19;
    U32 value38 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0;
    U32 copydest14;
    U32 copydest16;
    U32 copydest18;
    U32 value44 = 0, value45 = 0, value46 = 0, word0;
    U64 value47 = 0, value48 = 0, value49 = 0;
    frame = clientmem::pushframe(16800);
    store<U32>(frame, 12648, 443412u);
    store<U32>(frame, 12640, arg2);
    owners424((frame + 12652u));
    store<U32>((frame + 13087u), 0u, 0u);
    store<U32>((frame + 13084u), 0u, 0u);
    store<U32>((frame + 13272u), 0u, 0u);
    store<U32>((frame + 13224u), 0u, 0u);
    store<U64>((frame + 13216u), 0u, 0ull);
    store<U32>((frame + 13168u), 0u, 0u);
    store<U64>((frame + 13160u), 0u, 0ull);
    store<U32>((frame + 13112u), 0u, 0u);
    store<U64>((frame + 13104u), 0u, 0ull);
    store<U32>((frame + 13096u), 0u, 4294967295u);
    store<U8>((frame + 13093u), 0u, 0u);
    store<U16>((frame + 13091u), 0u, 257u);
    store<U8>((frame + 13308u), 0u, 1u);
    store<U32>((frame + 13304u), 0u, 4294967295u);
    store<U8>((frame + 13300u), 0u, 0u);
    store<U8>((frame + 13296u), 0u, 0u);
    store<U8>((frame + 13292u), 0u, 0u);
    store<U64>((frame + 13284u), 0u, 3212836864ull);
    store<U16>((frame + 13276u), 0u, 0u);
    store<U16>(frame, 13280, 257u);
    store<U32>(frame, 12648, 4428252u);
    value5 = frame + 13312u;
    store<U32>(value5, 0, 5989544u);
    store<U32>((frame + 13320u), 0u, 0u);
    value3 = load<U32>(5989552u, 0);
    store<U32>((frame + 13316u), 0u, value3);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value5);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    store<U32>(5989552u, 0, value5);
    store<U8>((frame + 13340u), 0u, 0u);
    store<U8>((frame + 13332u), 0u, 0u);
    store<U8>((frame + 13328u), 0u, 0u);
    value7 = frame + 13324u;
    store<U8>(value7, 0, 0u);
    store<U8>((frame + 13400u), 0u, 0u);
    store<U8>((frame + 13392u), 0u, 0u);
    store<U8>((frame + 13388u), 0u, 0u);
    value10 = frame + 13384u;
    store<U8>(value10, 0, 0u);
    store<U32>((frame + 13380u), 0u, 0u);
    value14 = frame + 13372u;
    store<U64>(value14, 0, 4294967296ull);
    store<U64>((frame + 13364u), 0u, 4719772410523796111ull);
    store<U16>((frame + 13360u), 0u, 0u);
    value15 = frame + 13356u;
    store<U32>(value15, 0, 16777215u);
    value6 = frame + 13344u;
    store<U8>(value6, 0, 0u);
    value8 = frame + 13404u;
    store<U16>(value8, 0, 30770u);
    value11 = frame + 13436u;
    store<U8>(value11, 0, 0u);
    store<U8>((frame + 13440u), 0u, 0u);
    store<U8>((frame + 13444u), 0u, 0u);
    store<U8>((frame + 13452u), 0u, 0u);
    value16 = frame + 13416u;
    store<U32>(value16, 0, 16777215u);
    store<U16>((frame + 13420u), 0u, 0u);
    store<U64>((frame + 13424u), 0u, 4719772410523796111ull);
    store<U32>((frame + 13432u), 0u, 0u);
    store<U8>(frame, 13355, 0u);
    store<U8>(frame, 13415, 2u);
    store<U8>(frame, 13406, 0u);
    store<U8>(frame, 13467, 0u);
    store<U8>((frame + 13520u), 0u, 0u);
    store<U32>((frame + 13516u), 0u, 0u);
    store<U64>((frame + 13476u), 0u, 4719772410523796111ull);
    store<U16>((frame + 13472u), 0u, 0u);
    value19 = frame + 13468u;
    store<U32>(value19, 0, 16777215u);
    value9 = frame + 13456u;
    store<U8>(value9, 0, 0u);
    store<U64>((frame + 13496u), 0u, 0ull);
    store<U64>((frame + 13504u), 0u, 0ull);
    store<U8>((frame + 13512u), 0u, 0u);
    store<U64>((frame + 13524u), 0u, 0ull);
    store<U64>((frame + 13532u), 0u, 0ull);
    store<U64>((frame + 13540u), 0u, 0ull);
    store<U64>((frame + 13545u), 0u, 0ull);
    store<U64>((frame + 13484u), 0u, 0ull);
    store<U16>((frame + 13492u), 0u, 0u);
    word0 = load<U8>(frame, 13288);
    if (word0 | U32(load<U8>((frame + 13289u), 0u))) {
        store<U8>(frame, 13308, 1u);
        store<U16>(frame, 13288, 0u);
        store<U32>(frame, 13284, 3212836864u);
    }
    store<U8>(frame, 13308, 1u);
    store<U32>(frame, 13284, 1114636288u);
    store<U32>(frame, 14720, load<U32>(frame, 12640));
    value22 = recordwriters367((frame + 14728u), (frame + 12648u));
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 15356u), 0u, U32(load<U16>(frame, 13276)));
    value3 = frame + 13280u;
    value17 = load<U32>(value3, 24);
    value47 = load<U64>(value3, 16);
    value48 = load<U64>(value3, 8);
    value49 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 13316);
    store<U32>((frame + 15396u), 0u, value3);
    value12 = load<U32>(frame, 13320);
    store<U32>((frame + 15400u), 0u, value12);
    value13 = frame + 15392u;
    value4 = load<U32>(frame, 13312);
    store<U32>(value13, 0, value4);
    store<U8>((frame + 15388u), 0u, U32(load<U8>(frame, 13308)));
    store<U64>((frame + 15368u), 0u, value48);
    store<U64>((frame + 15376u), 0u, value47);
    store<U32>((frame + 15384u), 0u, value17);
    store<U64>(frame, 15360, value49);
    if (value12) {
        store<U32>(value12, 4, value13);
        value3 = load<U32>(frame, 15396);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value3 = frame + 15360u;
    if (!value4) goto done7;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value13);
    }
    if (load<U32>(value4, 8) != value5) goto done7;
    store<U32>(value4, 8, value13);
done7:;
    store<U32>(frame, 13320, 0u);
    store<U64>(frame, 13312, 0ull);
    value12 = frame + 15404u;
    store<U64>(value12, 0, load<U64>(value7, 0));
    store<U64>((frame + 15412u), 0u, load<U64>(value7, 8));
    store<U8>((frame + 15420u), 0u, U32(load<U8>(value7, 16)));
    store<U32>((frame + 15432u), 0u, load<U32>(value6, 8));
    value7 = frame + 15424u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>((frame + 15444u), 0u, load<U64>(value15, 8));
    value17 = frame + 15436u;
    store<U64>(value17, 0, load<U64>(value15, 0));
    store<U32>((frame + 15460u), 0u, load<U32>(value14, 8));
    value18 = frame + 15452u;
    store<U64>(value18, 0, load<U64>(value14, 0));
    store<U8>((frame + 15480u), 0u, U32(load<U8>(value10, 16)));
    store<U64>((frame + 15472u), 0u, load<U64>(value10, 8));
    value14 = frame + 15464u;
    store<U64>(value14, 0, load<U64>(value10, 0));
    store<U32>((frame + 15492u), 0u, load<U32>(value8, 8));
    value6 = frame + 15484u;
    store<U64>(value6, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value47 = load<U64>(value16, 8);
    value48 = load<U64>(value16, 0);
    store<F32>((frame + 15512u), 0u, load<F32>(frame, 13432));
    store<U64>((frame + 15504u), 0u, value47);
    value21 = frame + 15496u;
    store<U64>(value21, 0, value48);
    value15 = frame + 15516u;
    store<U64>(value15, 0, load<U64>(value11, 0));
    store<U64>((frame + 15524u), 0u, load<U64>(value11, 8));
    store<U8>((frame + 15532u), 0u, U32(load<U8>(value11, 16)));
    value8 = frame + 15536u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U32>((frame + 15544u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    store<U64>((frame + 15556u), 0u, load<U64>(value19, 8));
    value20 = frame + 15548u;
    store<U64>(value20, 0, load<U64>(value19, 0));
    store<F32>((frame + 15564u), 0u, load<F32>(frame, 13484));
    value5 = frame + 13488u;
    value4 = load<U32>(value5, 0);
    store<U32>(value5, 0, 0u);
    store<U32>((frame + 15568u), 0u, value4);
    value9 = frame + 15572u;
    store<U64>(value9, 0, (load<U64>((frame + 13492u), 0u)));
    store<U64>((frame + 15580u), 0u, (load<U64>((frame + 13500u), 0u)));
    store<U64>((frame + 15588u), 0u, (load<U64>((frame + 13508u), 0u)));
    store<U64>((frame + 15593u), 0u, (load<U64>((frame + 13513u), 0u)));
    store<U32>((frame + 15604u), 0u, load<U32>(frame, 13524));
    value5 = frame + 13528u;
    store<U32>((frame + 15608u), 0u, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    value5 = frame + 13532u;
    value4 = load<U32>(value5, 0);
    store<U32>(value5, 0, 0u);
    store<U32>((frame + 15612u), 0u, value4);
    store<U32>(frame, 13524, 0u);
    store<U16>((frame + 15632u), 0u, U32(load<U16>((frame + 13552u), 0u)));
    store<U64>((frame + 15624u), 0u, (load<U64>((frame + 13544u), 0u)));
    value11 = frame + 15616u;
    store<U64>(value11, 0, (load<U64>((frame + 13536u), 0u)));
    store<U32>(frame, 1552, load<U32>(frame, 14720));
    value22 = recordwriters367((frame + 1560u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 2188u), 0u, U32(load<U16>(frame, 15356)));
    value16 = load<U32>(value3, 24);
    value47 = load<U64>(value3, 16);
    value48 = load<U64>(value3, 8);
    value49 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 15396);
    store<U32>((frame + 2228u), 0u, value3);
    value10 = load<U32>(frame, 15400);
    store<U32>((frame + 2232u), 0u, value10);
    value5 = frame + 2224u;
    value4 = load<U32>(frame, 15392);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 2220u), 0u, U32(load<U8>(frame, 15388)));
    store<U64>((frame + 2200u), 0u, value48);
    store<U64>((frame + 2208u), 0u, value47);
    store<U32>((frame + 2216u), 0u, value16);
    store<U64>(frame, 2192, value49);
    if (value10) {
        store<U32>(value10, 4, value5);
        value3 = load<U32>(frame, 2228);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    value3 = frame + 2192u;
    if (!value4) goto done11;
    if (value13 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value13) goto done11;
    store<U32>(value4, 8, value5);
done11:;
    store<U32>(frame, 15400, 0u);
    store<U64>(frame, 15392, 0ull);
    value16 = frame + 2236u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    store<U64>((frame + 2244u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 2252u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 2264u), 0u, load<U32>(value7, 8));
    value10 = frame + 2256u;
    store<U64>(value10, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 2276u), 0u, load<U64>(value17, 8));
    value19 = frame + 2268u;
    store<U64>(value19, 0, load<U64>(value17, 0));
    store<U32>((frame + 2292u), 0u, load<U32>(value18, 8));
    value17 = frame + 2284u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U8>((frame + 2312u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 2304u), 0u, load<U64>(value14, 8));
    value12 = frame + 2296u;
    store<U64>(value12, 0, load<U64>(value14, 0));
    store<U32>((frame + 2324u), 0u, load<U32>(value6, 8));
    value7 = frame + 2316u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    value47 = load<U64>(value21, 8);
    value48 = load<U64>(value21, 0);
    store<F32>((frame + 2344u), 0u, load<F32>(frame, 15512));
    store<U64>((frame + 2336u), 0u, value47);
    value18 = frame + 2328u;
    store<U64>(value18, 0, value48);
    value14 = frame + 2348u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U64>((frame + 2356u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 2364u), 0u, U32(load<U8>(value15, 16)));
    value6 = frame + 2368u;
    store<U64>(value6, 0, load<U64>(value8, 0));
    store<U32>((frame + 2376u), 0u, load<U32>(value8, 8));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    value47 = load<U64>(value20, 8);
    value48 = load<U64>(value20, 0);
    store<F32>((frame + 2396u), 0u, load<F32>(frame, 15564));
    store<U64>((frame + 2388u), 0u, value47);
    value21 = frame + 2380u;
    store<U64>(value21, 0, value48);
    store<U32>((frame + 2400u), 0u, load<U32>(frame, 15568));
    store<U32>(frame, 15568, 0u);
    value8 = frame + 2404u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U64>((frame + 2412u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 2420u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 2425u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 2436u), 0u, load<U32>(frame, 15604));
    store<U32>((frame + 2440u), 0u, load<U32>(frame, 15608));
    store<U32>((frame + 2444u), 0u, load<U32>(frame, 15612));
    store<U32>(frame, 15604, 0u);
    store<U32>(frame, 15608, 0u);
    store<U32>(frame, 15612, 0u);
    store<U16>((frame + 2464u), 0u, U32(load<U16>(value11, 16)));
    store<U64>((frame + 2456u), 0u, load<U64>(value11, 8));
    value15 = frame + 2448u;
    store<U64>(value15, 0, load<U64>(value11, 0));
    word0 = indirect384((frame + 14720u));
    word0 = indirect384((frame + 12640u));
    store<U32>(frame, 12640, load<U32>(frame, 1552));
    value22 = recordwriters367((frame + 12648u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 13276u), 0u, U32(load<U16>(frame, 2188)));
    value11 = load<U32>(value3, 24);
    value47 = load<U64>(value3, 16);
    value48 = load<U64>(value3, 8);
    value49 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 2228);
    store<U32>((frame + 13316u), 0u, value3);
    value9 = load<U32>(frame, 2232);
    store<U32>((frame + 13320u), 0u, value9);
    value13 = frame + 13312u;
    value4 = load<U32>(frame, 2224);
    store<U32>(value13, 0, value4);
    store<U8>((frame + 13308u), 0u, U32(load<U8>(frame, 2220)));
    store<U64>((frame + 13288u), 0u, value48);
    store<U64>((frame + 13296u), 0u, value47);
    store<U32>((frame + 13304u), 0u, value11);
    store<U64>(frame, 13280, value49);
    if (value9) {
        store<U32>(value9, 4, value13);
        value3 = load<U32>(frame, 13316);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value3 = frame + 13280u;
    if (!value4) goto done15;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value13);
    }
    if (load<U32>(value4, 8) != value5) goto done15;
    store<U32>(value4, 8, value13);
done15:;
    store<U32>(frame, 2232, 0u);
    store<U64>(frame, 2224, 0ull);
    value11 = frame + 13324u;
    store<U64>(value11, 0, load<U64>(value16, 0));
    store<U64>((frame + 13332u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 13340u), 0u, U32(load<U8>(value16, 16)));
    store<U32>((frame + 13352u), 0u, load<U32>(value10, 8));
    value9 = frame + 13344u;
    store<U64>(value9, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 13364u), 0u, load<U64>(value19, 8));
    value20 = frame + 13356u;
    store<U64>(value20, 0, load<U64>(value19, 0));
    store<U32>((frame + 13380u), 0u, load<U32>(value17, 8));
    value19 = frame + 13372u;
    store<U64>(value19, 0, load<U64>(value17, 0));
    store<U8>((frame + 13400u), 0u, U32(load<U8>(value12, 16)));
    store<U64>((frame + 13392u), 0u, load<U64>(value12, 8));
    value16 = frame + 13384u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    store<U32>((frame + 13412u), 0u, load<U32>(value7, 8));
    value10 = frame + 13404u;
    store<U64>(value10, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value47 = load<U64>(value18, 8);
    value48 = load<U64>(value18, 0);
    store<F32>((frame + 13432u), 0u, load<F32>(frame, 2344));
    store<U64>((frame + 13424u), 0u, value47);
    value17 = frame + 13416u;
    store<U64>(value17, 0, value48);
    value12 = frame + 13436u;
    store<U64>(value12, 0, load<U64>(value14, 0));
    store<U64>((frame + 13444u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 13452u), 0u, U32(load<U8>(value14, 16)));
    value7 = frame + 13456u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U32>((frame + 13464u), 0u, load<U32>(value6, 8));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value47 = load<U64>(value21, 8);
    value48 = load<U64>(value21, 0);
    store<F32>((frame + 13484u), 0u, load<F32>(frame, 2396));
    store<U64>((frame + 13476u), 0u, value47);
    value18 = frame + 13468u;
    store<U64>(value18, 0, value48);
    store<U32>((frame + 13488u), 0u, load<U32>(frame, 2400));
    store<U32>(frame, 2400, 0u);
    value6 = frame + 13492u;
    store<U64>(value6, 0, load<U64>(value8, 0));
    store<U64>((frame + 13500u), 0u, load<U64>(value8, 8));
    store<U64>((frame + 13508u), 0u, load<U64>(value8, 16));
    store<U64>((frame + 13513u), 0u, load<U64>(value8, 21));
    store<U32>((frame + 13524u), 0u, load<U32>(frame, 2436));
    store<U32>((frame + 13528u), 0u, load<U32>(frame, 2440));
    store<U32>((frame + 13532u), 0u, load<U32>(frame, 2444));
    store<U32>(frame, 2436, 0u);
    store<U32>(frame, 2440, 0u);
    store<U32>(frame, 2444, 0u);
    store<U16>((frame + 13552u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 13544u), 0u, load<U64>(value15, 8));
    value14 = frame + 13536u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U32>(frame, 14720, load<U32>(frame, 12640));
    value22 = recordwriters367((frame + 14728u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 15356u), 0u, U32(load<U16>(frame, 13276)));
    value15 = load<U32>(value3, 24);
    value47 = load<U64>(value3, 16);
    value48 = load<U64>(value3, 8);
    value49 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 13316);
    store<U32>((frame + 15396u), 0u, value3);
    value8 = load<U32>(frame, 13320);
    store<U32>((frame + 15400u), 0u, value8);
    value5 = frame + 15392u;
    value4 = load<U32>(frame, 13312);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 15388u), 0u, U32(load<U8>(frame, 13308)));
    store<U64>((frame + 15368u), 0u, value48);
    store<U64>((frame + 15376u), 0u, value47);
    store<U32>((frame + 15384u), 0u, value15);
    store<U64>(frame, 15360, value49);
    if (value8) {
        store<U32>(value8, 4, value5);
        value3 = load<U32>(frame, 15396);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    value3 = frame + 15360u;
    if (!value4) goto done19;
    if (value13 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value13) goto done19;
    store<U32>(value4, 8, value5);
done19:;
    store<U32>(frame, 13320, 0u);
    store<U64>(frame, 13312, 0ull);
    value15 = frame + 15404u;
    store<U64>(value15, 0, load<U64>(value11, 0));
    store<U64>((frame + 15412u), 0u, load<U64>(value11, 8));
    store<U8>((frame + 15420u), 0u, U32(load<U8>(value11, 16)));
    store<U32>((frame + 15432u), 0u, load<U32>(value9, 8));
    value4 = frame + 15424u;
    store<U64>(value4, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 15444u), 0u, load<U64>(value20, 8));
    value21 = frame + 15436u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U32>((frame + 15460u), 0u, load<U32>(value19, 8));
    value20 = frame + 15452u;
    store<U64>(value20, 0, load<U64>(value19, 0));
    store<U8>((frame + 15480u), 0u, U32(load<U8>(value16, 16)));
    store<U64>((frame + 15472u), 0u, load<U64>(value16, 8));
    value11 = frame + 15464u;
    store<U64>(value11, 0, load<U64>(value16, 0));
    store<U32>((frame + 15492u), 0u, load<U32>(value10, 8));
    value8 = frame + 15484u;
    store<U64>(value8, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    value47 = load<U64>(value17, 8);
    value48 = load<U64>(value17, 0);
    store<F32>((frame + 15512u), 0u, load<F32>(frame, 13432));
    store<U64>((frame + 15504u), 0u, value47);
    value19 = frame + 15496u;
    store<U64>(value19, 0, value48);
    value16 = frame + 15516u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    store<U64>((frame + 15524u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 15532u), 0u, U32(load<U8>(value12, 16)));
    value9 = frame + 15536u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U32>((frame + 15544u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value47 = load<U64>(value18, 8);
    value48 = load<U64>(value18, 0);
    store<F32>((frame + 15564u), 0u, load<F32>(frame, 13484));
    store<U64>((frame + 15556u), 0u, value47);
    value17 = frame + 15548u;
    store<U64>(value17, 0, value48);
    store<U32>((frame + 15568u), 0u, load<U32>(frame, 13488));
    store<U32>(frame, 13488, 0u);
    value7 = frame + 15572u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U64>((frame + 15580u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 15588u), 0u, load<U64>(value6, 16));
    store<U64>((frame + 15593u), 0u, load<U64>(value6, 21));
    store<U32>((frame + 15604u), 0u, load<U32>(frame, 13524));
    store<U32>((frame + 15608u), 0u, load<U32>(frame, 13528));
    store<U32>((frame + 15612u), 0u, load<U32>(frame, 13532));
    store<U32>(frame, 13524, 0u);
    store<U32>(frame, 13528, 0u);
    store<U32>(frame, 13532, 0u);
    store<U16>((frame + 15632u), 0u, U32(load<U16>(value14, 16)));
    store<U64>((frame + 15624u), 0u, load<U64>(value14, 8));
    value12 = frame + 15616u;
    store<U64>(value12, 0, load<U64>(value14, 0));
    store<U32>(frame, 2480, load<U32>(frame, 14720));
    value22 = recordwriters367((frame + 2488u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 3116u), 0u, U32(load<U16>(frame, 15356)));
    value18 = load<U32>(value3, 24);
    value47 = load<U64>(value3, 16);
    value48 = load<U64>(value3, 8);
    value49 = load<U64>(value3, 0);
    value10 = load<U32>(frame, 15396);
    store<U32>((frame + 3156u), 0u, value10);
    value14 = load<U32>(frame, 15400);
    store<U32>((frame + 3160u), 0u, value14);
    value13 = frame + 3152u;
    value3 = load<U32>(frame, 15392);
    store<U32>(value13, 0, value3);
    store<U8>((frame + 3148u), 0u, U32(load<U8>(frame, 15388)));
    value6 = frame + 3120u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 3128u), 0u, value48);
    store<U64>((frame + 3136u), 0u, value47);
    store<U32>((frame + 3144u), 0u, value18);
    if (value14) {
        store<U32>(value14, 4, value13);
        value10 = load<U32>(frame, 3156);
    }
    if (value10) {
        store<U32>(value10, 8, value13);
    }
    if (!value3) goto done23;
    if (value5 == load<U32>(value3, 4)) {
        store<U32>(value3, 4, value13);
    }
    if (load<U32>(value3, 8) != value5) goto done23;
    store<U32>(value3, 8, value13);
done23:;
    store<U32>(frame, 15400, 0u);
    store<U64>(frame, 15392, 0ull);
    value14 = frame + 3164u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U64>((frame + 3172u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 3180u), 0u, U32(load<U8>(value15, 16)));
    store<U32>((frame + 3192u), 0u, load<U32>(value4, 8));
    value10 = frame + 3184u;
    store<U64>(value10, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 3204u), 0u, load<U64>(value21, 8));
    value18 = frame + 3196u;
    store<U64>(value18, 0, load<U64>(value21, 0));
    store<U32>((frame + 3220u), 0u, load<U32>(value20, 8));
    value21 = frame + 3212u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U8>((frame + 3240u), 0u, U32(load<U8>(value11, 16)));
    store<U64>((frame + 3232u), 0u, load<U64>(value11, 8));
    value15 = frame + 3224u;
    store<U64>(value15, 0, load<U64>(value11, 0));
    store<U32>((frame + 3252u), 0u, load<U32>(value8, 8));
    value11 = frame + 3244u;
    store<U64>(value11, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value47 = load<U64>(value19, 8);
    value48 = load<U64>(value19, 0);
    store<F32>((frame + 3272u), 0u, load<F32>(frame, 15512));
    store<U64>((frame + 3264u), 0u, value47);
    value20 = frame + 3256u;
    store<U64>(value20, 0, value48);
    value19 = frame + 3276u;
    store<U64>(value19, 0, load<U64>(value16, 0));
    store<U64>((frame + 3284u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 3292u), 0u, U32(load<U8>(value16, 16)));
    value8 = frame + 3296u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U32>((frame + 3304u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value47 = load<U64>(value17, 8);
    value48 = load<U64>(value17, 0);
    store<F32>((frame + 3324u), 0u, load<F32>(frame, 15564));
    store<U64>((frame + 3316u), 0u, value47);
    value17 = frame + 3308u;
    store<U64>(value17, 0, value48);
    store<U32>((frame + 3328u), 0u, load<U32>(frame, 15568));
    store<U32>(frame, 15568, 0u);
    value9 = frame + 3332u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U64>((frame + 3340u), 0u, load<U64>(value7, 8));
    store<U64>((frame + 3348u), 0u, load<U64>(value7, 16));
    store<U64>((frame + 3353u), 0u, load<U64>(value7, 21));
    store<U32>((frame + 3364u), 0u, load<U32>(frame, 15604));
    store<U32>((frame + 3368u), 0u, load<U32>(frame, 15608));
    store<U32>((frame + 3372u), 0u, load<U32>(frame, 15612));
    store<U32>(frame, 15604, 0u);
    store<U32>(frame, 15608, 0u);
    store<U32>(frame, 15612, 0u);
    store<U16>((frame + 3392u), 0u, U32(load<U16>(value12, 16)));
    store<U64>((frame + 3384u), 0u, load<U64>(value12, 8));
    value16 = frame + 3376u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    word0 = indirect384((frame + 14720u));
    word0 = indirect384((frame + 12640u));
    value3 = load<U32>(frame, 1539);
    value5 = load<U32>(frame, 1536);
    store<U32>(frame, 1536, 0u);
    store<U32>(frame, 1539, 0u);
    store<U32>(frame, 1544, value5);
    store<U32>(frame, 1547, value3);
    store<U32>(frame, 14728, load<U32>(frame, 2480));
    value31 = recordwriters367((frame + 14736u), value22);
    store<U32>(value31, 0, 4428252u);
    store<U16>((frame + 15364u), 0u, U32(load<U16>(frame, 3116)));
    value12 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 3156);
    store<U32>((frame + 15404u), 0u, value3);
    value7 = load<U32>(frame, 3160);
    store<U32>((frame + 15408u), 0u, value7);
    value5 = frame + 15400u;
    value4 = load<U32>(frame, 3152);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 15396u), 0u, U32(load<U8>(frame, 3148)));
    value6 = frame + 15368u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 15376u), 0u, value48);
    store<U64>((frame + 15384u), 0u, value47);
    store<U32>((frame + 15392u), 0u, value12);
    if (value7) {
        store<U32>(value7, 4, value5);
        value3 = load<U32>(frame, 15404);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done27;
    if (value13 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value13) goto done27;
    store<U32>(value4, 8, value5);
done27:;
    store<U32>(frame, 3160, 0u);
    store<U64>(frame, 3152, 0ull);
    value12 = frame + 15412u;
    store<U64>(value12, 0, load<U64>(value14, 0));
    store<U64>((frame + 15420u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 15428u), 0u, U32(load<U8>(value14, 16)));
    store<U32>((frame + 15440u), 0u, load<U32>(value10, 8));
    value7 = frame + 15432u;
    store<U64>(value7, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 15452u), 0u, load<U64>(value18, 8));
    value22 = frame + 15444u;
    store<U64>(value22, 0, load<U64>(value18, 0));
    store<U32>((frame + 15468u), 0u, load<U32>(value21, 8));
    value18 = frame + 15460u;
    store<U64>(value18, 0, load<U64>(value21, 0));
    store<U8>((frame + 15488u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 15480u), 0u, load<U64>(value15, 8));
    value14 = frame + 15472u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U32>((frame + 15500u), 0u, load<U32>(value11, 8));
    value10 = frame + 15492u;
    store<U64>(value10, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    value47 = load<U64>(value20, 8);
    value48 = load<U64>(value20, 0);
    store<F32>((frame + 15520u), 0u, load<F32>(frame, 3272));
    store<U64>((frame + 15512u), 0u, value47);
    value21 = frame + 15504u;
    store<U64>(value21, 0, value48);
    value15 = frame + 15524u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<U64>((frame + 15532u), 0u, load<U64>(value19, 8));
    store<U8>((frame + 15540u), 0u, U32(load<U8>(value19, 16)));
    value11 = frame + 15544u;
    store<U64>(value11, 0, load<U64>(value8, 0));
    store<U32>((frame + 15552u), 0u, load<U32>(value8, 8));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    value47 = load<U64>(value17, 8);
    value48 = load<U64>(value17, 0);
    store<F32>((frame + 15572u), 0u, load<F32>(frame, 3324));
    store<U64>((frame + 15564u), 0u, value47);
    value20 = frame + 15556u;
    store<U64>(value20, 0, value48);
    store<U32>((frame + 15576u), 0u, load<U32>(frame, 3328));
    store<U32>(frame, 3328, 0u);
    value8 = frame + 15580u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U64>((frame + 15588u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 15596u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 15601u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 15612u), 0u, load<U32>(frame, 3364));
    store<U32>((frame + 15616u), 0u, load<U32>(frame, 3368));
    store<U32>((frame + 15620u), 0u, load<U32>(frame, 3372));
    store<U32>(frame, 3364, 0u);
    store<U32>(frame, 3368, 0u);
    store<U32>(frame, 3372, 0u);
    store<U16>((frame + 15640u), 0u, U32(load<U16>(value16, 16)));
    store<U64>((frame + 15632u), 0u, load<U64>(value16, 8));
    value19 = frame + 15624u;
    store<U64>(value19, 0, load<U64>(value16, 0));
    store<U32>(frame, 699, load<U32>(frame, 1547));
    store<U32>(frame, 696, load<U32>(frame, 1544));
    store<U32>(frame, 1547, 0u);
    store<U32>(frame, 1544, 0u);
    value42 = frame + 3416u;
    store<U32>(value42, 0, load<U32>(frame, 14728));
    value33 = recordwriters367((frame + 3424u), value31);
    store<U32>(value33, 0, 4428252u);
    store<U16>((frame + 4052u), 0u, U32(load<U16>(frame, 15364)));
    value16 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 15404);
    store<U32>((frame + 4092u), 0u, value3);
    value9 = load<U32>(frame, 15408);
    store<U32>((frame + 4096u), 0u, value9);
    value13 = frame + 4088u;
    value4 = load<U32>(frame, 15400);
    store<U32>(value13, 0, value4);
    store<U8>((frame + 4084u), 0u, U32(load<U8>(frame, 15396)));
    value6 = frame + 4056u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 4064u), 0u, value48);
    store<U64>((frame + 4072u), 0u, value47);
    store<U32>((frame + 4080u), 0u, value16);
    if (value9) {
        store<U32>(value9, 4, value13);
        value3 = load<U32>(frame, 4092);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value3 = frame + 14728u;
    if (!value4) goto done31;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value13);
    }
    if (load<U32>(value4, 8) != value5) goto done31;
    store<U32>(value4, 8, value13);
done31:;
    store<U32>(frame, 15408, 0u);
    store<U64>(frame, 15400, 0ull);
    value16 = frame + 4100u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    store<U64>((frame + 4108u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 4116u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 4128u), 0u, load<U32>(value7, 8));
    value9 = frame + 4120u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 4140u), 0u, load<U64>(value22, 8));
    value31 = frame + 4132u;
    store<U64>(value31, 0, load<U64>(value22, 0));
    store<U32>((frame + 4156u), 0u, load<U32>(value18, 8));
    value22 = frame + 4148u;
    store<U64>(value22, 0, load<U64>(value18, 0));
    store<U8>((frame + 4176u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 4168u), 0u, load<U64>(value14, 8));
    value17 = frame + 4160u;
    store<U64>(value17, 0, load<U64>(value14, 0));
    store<U32>((frame + 4188u), 0u, load<U32>(value10, 8));
    value7 = frame + 4180u;
    store<U64>(value7, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    value47 = load<U64>(value21, 8);
    value48 = load<U64>(value21, 0);
    store<F32>((frame + 4208u), 0u, load<F32>(frame, 15520));
    store<U64>((frame + 4200u), 0u, value47);
    value28 = frame + 4192u;
    store<U64>(value28, 0, value48);
    value18 = frame + 4212u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U64>((frame + 4220u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 4228u), 0u, U32(load<U8>(value15, 16)));
    value10 = frame + 4232u;
    store<U64>(value10, 0, load<U64>(value11, 0));
    store<U32>((frame + 4240u), 0u, load<U32>(value11, 8));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    value47 = load<U64>(value20, 8);
    value48 = load<U64>(value20, 0);
    store<F32>((frame + 4260u), 0u, load<F32>(frame, 15572));
    store<U64>((frame + 4252u), 0u, value47);
    value24 = frame + 4244u;
    store<U64>(value24, 0, value48);
    store<U32>((frame + 4264u), 0u, load<U32>(frame, 15576));
    store<U32>(frame, 15576, 0u);
    value11 = frame + 4268u;
    store<U64>(value11, 0, load<U64>(value8, 0));
    store<U64>((frame + 4276u), 0u, load<U64>(value8, 8));
    store<U64>((frame + 4284u), 0u, load<U64>(value8, 16));
    store<U64>((frame + 4289u), 0u, load<U64>(value8, 21));
    store<U32>((frame + 4300u), 0u, load<U32>(frame, 15612));
    store<U32>((frame + 4304u), 0u, load<U32>(frame, 15616));
    store<U32>((frame + 4308u), 0u, load<U32>(frame, 15620));
    store<U32>(frame, 15612, 0u);
    store<U32>(frame, 15616, 0u);
    store<U32>(frame, 15620, 0u);
    store<U16>((frame + 4328u), 0u, U32(load<U16>(value19, 16)));
    store<U64>((frame + 4320u), 0u, load<U64>(value19, 8));
    value15 = frame + 4312u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    value19 = frame + 4340u;
    store<U8>(value19, 0, 0u);
    store<U32>(frame, 4336, arg2);
    store<U8>((frame + 4343u), 0u, U32(load<U8>((frame + 12634u), 0u)));
    store<U16>(frame, 4341, U32(load<U16>(frame, 12632)));
    store<U8>((frame + 4344u), 0u, 0u);
    store<U8>((frame + 4347u), 0u, U32(load<U8>((frame + 12626u), 0u)));
    store<U16>((frame + 4345u), 0u, U32(load<U16>(frame, 12624)));
    store<U8>((frame + 4348u), 0u, 0u);
    store<U32>((frame + 4352u), 0u, (load<U32>((frame + 12643u), 0u)));
    store<U32>(frame, 4349, load<U32>(frame, 12640));
    value8 = frame + 4360u;
    store<U32>(value8, 0, 0u);
    store<U8>((frame + 4356u), 0u, 0u);
    store<U32>((frame + 4367u), 0u, load<U32>(frame, 699));
    store<U32>((frame + 4364u), 0u, load<U32>(frame, 696));
    store<U64>((frame + 4380u), 0u, 4728779609778537103ull);
    store<U8>((frame + 4377u), 0u, 0u);
    store<U16>((frame + 4375u), 0u, 0u);
    store<U32>(frame, 4371, 4294967040u);
    word0 = indirect384(value3);
    store<U32>(frame, 12640, 443412u);
    value5 = frame + 12640u;
    owners424((value5 | 4u));
    store<U32>((frame + 13079u), 0u, 0u);
    store<U32>((frame + 13216u), 0u, 0u);
    store<U32>((frame + 13160u), 0u, 0u);
    store<U32>((frame + 13104u), 0u, 0u);
    store<U32>(frame, 13076, 0u);
    store<U32>(frame, 13264, 0u);
    store<U64>(frame, 13208, 0ull);
    store<U64>(frame, 13152, 0ull);
    store<U64>(frame, 13096, 0ull);
    store<U32>(frame, 13088, 4294967295u);
    store<U8>(frame, 13085, 0u);
    store<U16>(frame, 13083, 257u);
    store<U32>(frame, 13280, arg2);
    store<U32>(frame, 13276, arg2);
    store<U16>(frame, 13268, 256u);
    store<U32>(frame, 12640, 4428252u);
    value3 = recordwriters367((frame + 14720u), value5);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 13268)));
    store<U64>(value3, 632, load<U64>(frame, 13272));
    store<U64>(value3, 637, (load<U64>((frame + 13277u), 0u)));
    value40 = recordwriters367((frame + 48u), value3);
    store<U32>(value40, 0, 4428252u);
    store<U16>(frame, 676, U32(load<U16>(value3, 628)));
    store<U64>(frame, 685, load<U64>(value3, 637));
    store<U64>(frame, 680, load<U64>(value3, 632));
    word0 = owners370(value3);
    word0 = owners370(value5);
    store<U32>(frame, 19, load<U32>(frame, 11));
    store<U32>(frame, 16, load<U32>(frame, 8));
    store<U32>(frame, 24, load<U32>(frame, 16));
    store<U32>(frame, 27, load<U32>(frame, 19));
    store<U32>(frame, 8, 0u);
    store<U32>(frame, 11, 0u);
    store<U32>(frame, 16, 0u);
    store<U32>(frame, 19, 0u);
    value3 = load<U32>(frame, 27);
    value5 = load<U32>(frame, 24);
    store<U32>(frame, 24, 0u);
    store<U32>(frame, 27, 0u);
    store<U32>(frame, 32, value5);
    store<U32>(frame, 35, value3);
    store<U8>(frame, 14720, U32(load<U8>(frame, 40)));
    value3 = recordwriters367((frame + 14728u), value40);
    store<U32>(value3, 0, 4428252u);
    value5 = frame + 15365u;
    store<U64>(value5, 0, load<U64>(frame, 685));
    store<U16>(frame, 15356, U32(load<U16>(frame, 676)));
    store<U64>(frame, 15360, load<U64>(frame, 680));
    value4 = load<U32>(frame, 35);
    value12 = load<U32>(frame, 32);
    store<U32>(frame, 32, 0u);
    store<U32>(frame, 35, 0u);
    store<U32>(frame, 12640, value12);
    store<U32>(frame, 12643, value4);
    store<U8>(frame, 704, U32(load<U8>(frame, 14720)));
    value41 = recordwriters367((frame + 712u), value3);
    store<U32>(value41, 0, 4428252u);
    value12 = frame + 1392u;
    store<U32>(value12, 0, 0u);
    store<U8>((frame + 1388u), 0u, 0u);
    store<U8>((frame + 1380u), 0u, 0u);
    store<U8>((frame + 1376u), 0u, 0u);
    value21 = frame + 1372u;
    store<U8>(value21, 0, 0u);
    store<U32>((frame + 1368u), 0u, arg2);
    store<U8>((frame + 1532u), 0u, 0u);
    value27 = frame + 1428u;
    store<U8>(value27, 0, 0u);
    store<U32>((frame + 1424u), 0u, 1u);
    store<U64>((frame + 1412u), 0u, 4719772410523796111ull);
    store<U8>((frame + 1409u), 0u, 0u);
    store<U16>((frame + 1407u), 0u, 0u);
    store<U16>((frame + 1340u), 0u, U32(load<U16>(frame, 15356)));
    value23 = frame + 1344u;
    store<U64>(value23, 0, load<U64>(frame, 15360));
    store<U64>((frame + 1349u), 0u, load<U64>(value5, 0));
    store<U32>((frame + 1396u), 0u, load<U32>(frame, 12640));
    store<U32>((frame + 1399u), 0u, load<U32>(frame, 12643));
    store<U32>(frame, 1403, 4294967040u);
    word0 = owners370(value3);
    value43 = frame + 4408u;
    store<U32>(value43, 0, load<U32>(frame, 3416));
    value25 = recordwriters367((frame + 4416u), value33);
    store<U32>(value25, 0, 4428252u);
    store<U16>((frame + 5044u), 0u, U32(load<U16>(frame, 4052)));
    value20 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 4092);
    store<U32>((frame + 5084u), 0u, value3);
    value14 = load<U32>(frame, 4096);
    store<U32>((frame + 5088u), 0u, value14);
    value5 = frame + 5080u;
    value4 = load<U32>(frame, 4088);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 5076u), 0u, U32(load<U8>(frame, 4084)));
    value6 = frame + 5048u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 5056u), 0u, value48);
    store<U64>((frame + 5064u), 0u, value47);
    store<U32>((frame + 5072u), 0u, value20);
    if (value14) {
        store<U32>(value14, 4, value5);
        value3 = load<U32>(frame, 5084);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    value3 = frame + 1404u;
    value33 = frame + 4372u;
    if (!value4) goto done35;
    if (value13 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value13) goto done35;
    store<U32>(value4, 8, value5);
done35:;
    store<U32>(frame, 4096, 0u);
    store<U64>(frame, 4088, 0ull);
    value20 = frame + 5092u;
    store<U64>(value20, 0, load<U64>(value16, 0));
    store<U64>((frame + 5100u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 5108u), 0u, U32(load<U8>(value16, 16)));
    store<U32>((frame + 5120u), 0u, load<U32>(value9, 8));
    value14 = frame + 5112u;
    store<U64>(value14, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 5132u), 0u, load<U64>(value31, 8));
    value26 = frame + 5124u;
    store<U64>(value26, 0, load<U64>(value31, 0));
    store<U32>((frame + 5148u), 0u, load<U32>(value22, 8));
    value31 = frame + 5140u;
    store<U64>(value31, 0, load<U64>(value22, 0));
    store<U8>((frame + 5168u), 0u, U32(load<U8>(value17, 16)));
    store<U64>((frame + 5160u), 0u, load<U64>(value17, 8));
    value16 = frame + 5152u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U32>((frame + 5180u), 0u, load<U32>(value7, 8));
    value9 = frame + 5172u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value47 = load<U64>(value28, 8);
    value48 = load<U64>(value28, 0);
    store<F32>((frame + 5200u), 0u, load<F32>(frame, 4208));
    store<U64>((frame + 5192u), 0u, value47);
    value22 = frame + 5184u;
    store<U64>(value22, 0, value48);
    value17 = frame + 5204u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U64>((frame + 5212u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 5220u), 0u, U32(load<U8>(value18, 16)));
    value7 = frame + 5224u;
    store<U64>(value7, 0, load<U64>(value10, 0));
    store<U32>((frame + 5232u), 0u, load<U32>(value10, 8));
    store<U32>(value10, 8, 0u);
    store<U64>(value10, 0, 0ull);
    value47 = load<U64>(value24, 8);
    value48 = load<U64>(value24, 0);
    store<F32>((frame + 5252u), 0u, load<F32>(frame, 4260));
    store<U64>((frame + 5244u), 0u, value47);
    value28 = frame + 5236u;
    store<U64>(value28, 0, value48);
    store<U32>((frame + 5256u), 0u, load<U32>(frame, 4264));
    store<U32>(frame, 4264, 0u);
    value10 = frame + 5260u;
    store<U64>(value10, 0, load<U64>(value11, 0));
    store<U64>((frame + 5268u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 5276u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 5281u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 5292u), 0u, load<U32>(frame, 4300));
    store<U32>((frame + 5296u), 0u, load<U32>(frame, 4304));
    store<U32>((frame + 5300u), 0u, load<U32>(frame, 4308));
    store<U32>(frame, 4300, 0u);
    store<U32>(frame, 4304, 0u);
    store<U32>(frame, 4308, 0u);
    store<U16>((frame + 5320u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 5312u), 0u, load<U64>(value15, 8));
    value18 = frame + 5304u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U32>(frame, 5328, load<U32>(frame, 4336));
    store<U8>((frame + 5348u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 5340u), 0u, load<U64>(value19, 8));
    value15 = frame + 5332u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<U32>((frame + 5360u), 0u, load<U32>(value8, 8));
    value11 = frame + 5352u;
    store<U64>(value11, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>((frame + 5372u), 0u, load<U64>(value33, 8));
    value24 = frame + 5364u;
    store<U64>(value24, 0, load<U64>(value33, 0));
    store<U8>(frame, 5400, U32(load<U8>(frame, 704)));
    value33 = recordwriters367((frame + 5408u), value41);
    store<U32>(value33, 0, 4428252u);
    store<U16>(frame, 6036, U32(load<U16>(frame, 1340)));
    store<U64>((frame + 6045u), 0u, load<U64>(value23, 5));
    store<U64>(frame, 6040, load<U64>(value23, 0));
    store<U16>(frame, 6060, U32(load<U16>(frame, 1364)));
    store<U32>(frame, 6064, load<U32>(frame, 1368));
    store<U64>((frame + 6076u), 0u, load<U64>(value21, 8));
    store<U8>((frame + 6084u), 0u, U32(load<U8>(value21, 16)));
    store<U64>(frame, 6068, load<U64>(value21, 0));
    store<U32>((frame + 6096u), 0u, load<U32>(value12, 8));
    store<U64>(frame, 6088, load<U64>(value12, 0));
    store<U64>(value12, 0, 0ull);
    store<U32>(value12, 8, 0u);
    store<U64>((frame + 6108u), 0u, load<U64>(value3, 8));
    value47 = load<U64>(value3, 0);
    store<U32>(frame, 6120, load<U32>(frame, 1424));
    store<U64>(frame, 6100, value47);
    copydest = copymemory((frame + 6124u), value27, 108u);
    store<U8>(frame, 6384, 0u);
    store<U8>(frame, 6240, 0u);
    store<U32>(frame, 6236, 1u);
    value30 = frame + 12656u;
    store<U32>(value30, 0, load<U32>(frame, 4408));
    value3 = load<U32>(frame, 6395);
    value13 = load<U32>(frame, 6392);
    store<U32>(frame, 6392, 0u);
    store<U32>(frame, 6395, 0u);
    store<U32>(frame, 12624, value13);
    store<U32>(frame, 12627, value3);
    value25 = recordwriters367((frame + 12664u), value25);
    store<U32>(value25, 0, 4428252u);
    store<U16>((frame + 13292u), 0u, U32(load<U16>(frame, 5044)));
    value12 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 5084);
    store<U32>((frame + 13332u), 0u, value3);
    value8 = load<U32>(frame, 5088);
    store<U32>((frame + 13336u), 0u, value8);
    value13 = frame + 13328u;
    value4 = load<U32>(frame, 5080);
    store<U32>(value13, 0, value4);
    store<U8>((frame + 13324u), 0u, U32(load<U8>(frame, 5076)));
    value6 = frame + 13296u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 13304u), 0u, value48);
    store<U64>((frame + 13312u), 0u, value47);
    store<U32>((frame + 13320u), 0u, value12);
    if (value8) {
        store<U32>(value8, 4, value13);
        value3 = load<U32>(frame, 13332);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value29 = frame + 6240u;
    value21 = frame + 6100u;
    value3 = frame + 6088u;
    value12 = frame + 6068u;
    value23 = frame + 6040u;
    if (!value4) goto done39;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value13);
    }
    if (load<U32>(value4, 8) != value5) goto done39;
    store<U32>(value4, 8, value13);
done39:;
    store<U32>(frame, 5088, 0u);
    store<U64>(frame, 5080, 0ull);
    value19 = frame + 13340u;
    store<U64>(value19, 0, load<U64>(value20, 0));
    store<U64>((frame + 13348u), 0u, load<U64>(value20, 8));
    store<U8>((frame + 13356u), 0u, U32(load<U8>(value20, 16)));
    store<U32>((frame + 13368u), 0u, load<U32>(value14, 8));
    value4 = frame + 13360u;
    store<U64>(value4, 0, load<U64>(value14, 0));
    store<U64>(value14, 0, 0ull);
    store<U32>(value14, 8, 0u);
    store<U64>((frame + 13380u), 0u, load<U64>(value26, 8));
    value20 = frame + 13372u;
    store<U64>(value20, 0, load<U64>(value26, 0));
    store<U32>((frame + 13396u), 0u, load<U32>(value31, 8));
    value26 = frame + 13388u;
    store<U64>(value26, 0, load<U64>(value31, 0));
    store<U8>((frame + 13416u), 0u, U32(load<U8>(value16, 16)));
    store<U64>((frame + 13408u), 0u, load<U64>(value16, 8));
    value14 = frame + 13400u;
    store<U64>(value14, 0, load<U64>(value16, 0));
    store<U32>((frame + 13428u), 0u, load<U32>(value9, 8));
    value8 = frame + 13420u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    value47 = load<U64>(value22, 8);
    value48 = load<U64>(value22, 0);
    store<F32>((frame + 13448u), 0u, load<F32>(frame, 5200));
    store<U64>((frame + 13440u), 0u, value47);
    value22 = frame + 13432u;
    store<U64>(value22, 0, value48);
    value16 = frame + 13452u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U64>((frame + 13460u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 13468u), 0u, U32(load<U8>(value17, 16)));
    value9 = frame + 13472u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U32>((frame + 13480u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value47 = load<U64>(value28, 8);
    value48 = load<U64>(value28, 0);
    store<F32>((frame + 13500u), 0u, load<F32>(frame, 5252));
    store<U64>((frame + 13492u), 0u, value47);
    value31 = frame + 13484u;
    store<U64>(value31, 0, value48);
    store<U32>((frame + 13504u), 0u, load<U32>(frame, 5256));
    store<U32>(frame, 5256, 0u);
    value7 = frame + 13508u;
    store<U64>(value7, 0, load<U64>(value10, 0));
    store<U64>((frame + 13516u), 0u, load<U64>(value10, 8));
    store<U64>((frame + 13524u), 0u, load<U64>(value10, 16));
    store<U64>((frame + 13529u), 0u, load<U64>(value10, 21));
    store<U32>((frame + 13540u), 0u, load<U32>(frame, 5292));
    store<U32>((frame + 13544u), 0u, load<U32>(frame, 5296));
    store<U32>((frame + 13548u), 0u, load<U32>(frame, 5300));
    store<U32>(frame, 5292, 0u);
    store<U32>(frame, 5296, 0u);
    store<U32>(frame, 5300, 0u);
    store<U16>((frame + 13568u), 0u, U32(load<U16>(value18, 16)));
    store<U64>((frame + 13560u), 0u, load<U64>(value18, 8));
    value17 = frame + 13552u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U32>(frame, 13576, load<U32>(frame, 5328));
    store<U8>((frame + 13596u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 13588u), 0u, load<U64>(value15, 8));
    value18 = frame + 13580u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U32>((frame + 13608u), 0u, load<U32>(value11, 8));
    value10 = frame + 13600u;
    store<U64>(value10, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 13620u), 0u, load<U64>(value24, 8));
    value28 = frame + 13612u;
    store<U64>(value28, 0, load<U64>(value24, 0));
    store<U8>(frame, 13632, U32(load<U8>(frame, 5384)));
    store<U8>(frame, 13648, U32(load<U8>(frame, 5400)));
    value24 = recordwriters367((frame + 13656u), value33);
    store<U32>(value24, 0, 4428252u);
    store<U16>(frame, 14284, U32(load<U16>(frame, 6036)));
    store<U64>((frame + 14293u), 0u, load<U64>(value23, 5));
    store<U64>(frame, 14288, load<U64>(value23, 0));
    store<U16>(frame, 14308, U32(load<U16>(frame, 6060)));
    store<U32>(frame, 14312, load<U32>(frame, 6064));
    store<U64>((frame + 14324u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 14332u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 14316, load<U64>(value12, 0));
    store<U32>((frame + 14344u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 14336, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 14356u), 0u, load<U64>(value21, 8));
    value47 = load<U64>(value21, 0);
    store<U32>(frame, 14368, load<U32>(frame, 6120));
    store<U64>(frame, 14348, value47);
    copydest2 = copymemory((frame + 14372u), copydest, 108u);
    store<U32>(frame, 14484, load<U32>(frame, 6236));
    copydest3 = copymemory((frame + 14488u), value29, 148u);
    value34 = frame + 14736u;
    store<U32>(value34, 0, load<U32>(frame, 12656));
    store<U32>(frame, 6400, arg2);
    arg2 = load<U32>(frame, 12627);
    value3 = load<U32>(frame, 12624);
    store<U32>(frame, 12624, 0u);
    store<U32>(frame, 12627, 0u);
    store<U32>(frame, 12632, value3);
    store<U32>(frame, 12635, arg2);
    value25 = recordwriters367((frame + 14744u), value25);
    store<U32>(value25, 0, 4428252u);
    store<U16>((frame + 15372u), 0u, U32(load<U16>(frame, 13292)));
    value12 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 13332);
    store<U32>((frame + 15412u), 0u, value3);
    value11 = load<U32>(frame, 13336);
    store<U32>((frame + 15416u), 0u, value11);
    arg2 = frame + 15408u;
    value5 = load<U32>(frame, 13328);
    store<U32>(arg2, 0, value5);
    store<U8>((frame + 15404u), 0u, U32(load<U8>(frame, 13324)));
    value6 = frame + 15376u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 15384u), 0u, value48);
    store<U64>((frame + 15392u), 0u, value47);
    store<U32>((frame + 15400u), 0u, value12);
    if (value11) {
        store<U32>(value11, 4, arg2);
        value3 = load<U32>(frame, 15412);
    }
    if (value3) {
        store<U32>(value3, 8, arg2);
    }
    value21 = frame + 14348u;
    value3 = frame + 14336u;
    value12 = frame + 14316u;
    value23 = frame + 14288u;
    if (!value5) goto done43;
    if (value13 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, arg2);
    }
    if (load<U32>(value5, 8) != value13) goto done43;
    store<U32>(value5, 8, arg2);
done43:;
    store<U32>(frame, 13336, 0u);
    store<U64>(frame, 13328, 0ull);
    value15 = frame + 15420u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<U64>((frame + 15428u), 0u, load<U64>(value19, 8));
    store<U8>((frame + 15436u), 0u, U32(load<U8>(value19, 16)));
    store<U32>((frame + 15448u), 0u, load<U32>(value4, 8));
    value11 = frame + 15440u;
    store<U64>(value11, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 15460u), 0u, load<U64>(value20, 8));
    value27 = frame + 15452u;
    store<U64>(value27, 0, load<U64>(value20, 0));
    store<U32>((frame + 15476u), 0u, load<U32>(value26, 8));
    value20 = frame + 15468u;
    store<U64>(value20, 0, load<U64>(value26, 0));
    store<U8>((frame + 15496u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 15488u), 0u, load<U64>(value14, 8));
    value19 = frame + 15480u;
    store<U64>(value19, 0, load<U64>(value14, 0));
    store<U32>((frame + 15508u), 0u, load<U32>(value8, 8));
    value4 = frame + 15500u;
    store<U64>(value4, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value47 = load<U64>(value22, 8);
    value48 = load<U64>(value22, 0);
    store<F32>((frame + 15528u), 0u, load<F32>(frame, 13448));
    store<U64>((frame + 15520u), 0u, value47);
    value22 = frame + 15512u;
    store<U64>(value22, 0, value48);
    value14 = frame + 15532u;
    store<U64>(value14, 0, load<U64>(value16, 0));
    store<U64>((frame + 15540u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 15548u), 0u, U32(load<U8>(value16, 16)));
    value8 = frame + 15552u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    store<U32>((frame + 15560u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value47 = load<U64>(value31, 8);
    value48 = load<U64>(value31, 0);
    store<F32>((frame + 15580u), 0u, load<F32>(frame, 13500));
    store<U64>((frame + 15572u), 0u, value47);
    value31 = frame + 15564u;
    store<U64>(value31, 0, value48);
    store<U32>((frame + 15584u), 0u, load<U32>(frame, 13504));
    store<U32>(frame, 13504, 0u);
    value9 = frame + 15588u;
    store<U64>(value9, 0, load<U64>(value7, 0));
    store<U64>((frame + 15596u), 0u, load<U64>(value7, 8));
    store<U64>((frame + 15604u), 0u, load<U64>(value7, 16));
    store<U64>((frame + 15609u), 0u, load<U64>(value7, 21));
    store<U32>((frame + 15620u), 0u, load<U32>(frame, 13540));
    store<U32>((frame + 15624u), 0u, load<U32>(frame, 13544));
    store<U32>((frame + 15628u), 0u, load<U32>(frame, 13548));
    store<U32>(frame, 13540, 0u);
    store<U32>(frame, 13544, 0u);
    store<U32>(frame, 13548, 0u);
    store<U16>((frame + 15648u), 0u, U32(load<U16>(value17, 16)));
    store<U64>((frame + 15640u), 0u, load<U64>(value17, 8));
    value16 = frame + 15632u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U32>(frame, 15656, load<U32>(frame, 13576));
    store<U8>((frame + 15676u), 0u, U32(load<U8>(value18, 16)));
    store<U64>((frame + 15668u), 0u, load<U64>(value18, 8));
    value17 = frame + 15660u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U32>((frame + 15688u), 0u, load<U32>(value10, 8));
    value7 = frame + 15680u;
    store<U64>(value7, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 15700u), 0u, load<U64>(value28, 8));
    value10 = frame + 15692u;
    store<U64>(value10, 0, load<U64>(value28, 0));
    store<U8>(frame, 15712, U32(load<U8>(frame, 13632)));
    store<U8>(frame, 15728, U32(load<U8>(frame, 13648)));
    value18 = recordwriters367((frame + 15736u), value24);
    store<U32>(value18, 0, 4428252u);
    store<U16>(frame, 16364, U32(load<U16>(frame, 14284)));
    store<U64>((frame + 16373u), 0u, load<U64>(value23, 5));
    store<U64>(frame, 16368, load<U64>(value23, 0));
    store<U16>(frame, 16388, U32(load<U16>(frame, 14308)));
    store<U32>(frame, 16392, load<U32>(frame, 14312));
    store<U64>((frame + 16404u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 16412u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 16396, load<U64>(value12, 0));
    store<U32>((frame + 16424u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 16416, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 16436u), 0u, load<U64>(value21, 8));
    value47 = load<U64>(value21, 0);
    store<U32>(frame, 16448, load<U32>(frame, 14368));
    store<U64>(frame, 16428, value47);
    copydest4 = copymemory((frame + 16452u), copydest2, 108u);
    store<U32>(frame, 16564, load<U32>(frame, 14484));
    copydest5 = copymemory((frame + 16568u), copydest3, 148u);
    store<U32>((frame + 6451u), 0u, load<U32>(frame, 12635));
    store<U8>((frame + 6458u), 0u, U32(load<U8>(4423346u, 0)));
    store<U32>(frame, 6444, 63u);
    store<U8>(frame, 6440, 0u);
    store<U8>(frame, 6432, 0u);
    store<U8>(frame, 6428, 0u);
    store<U8>(frame, 6424, 0u);
    store<U8>(frame, 6455, 1u);
    store<U64>(frame, 6464, 4773815605012725760ull);
    store<U8>(frame, 6461, 0u);
    store<U16>(frame, 6459, 0u);
    value3 = load<U32>(frame, 12632);
    store<U32>(frame, 12632, 0u);
    store<U32>(frame, 12635, 0u);
    store<U32>(frame, 6448, value3);
    store<U16>(frame, 6456, U32(load<U16>(4423344u, 0)));
    store<U32>(frame, 6488, load<U32>(frame, 14736));
    value26 = recordwriters367((frame + 6496u), value25);
    store<U32>(value26, 0, 4428252u);
    store<U16>(frame, 7124, U32(load<U16>(frame, 15372)));
    store<U64>((frame + 7136u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 7144u), 0u, load<U64>(value6, 16));
    store<U32>((frame + 7152u), 0u, load<U32>(value6, 24));
    value47 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 15412);
    store<U32>(frame, 7164, value3);
    value6 = load<U32>(frame, 15416);
    store<U32>(frame, 7168, value6);
    value5 = load<U32>(frame, 15408);
    store<U32>(frame, 7160, value5);
    store<U8>(frame, 7156, U32(load<U8>(frame, 15404)));
    store<U64>(frame, 7128, value47);
    value13 = frame + 7160u;
    if (value6) {
        store<U32>(value6, 4, value13);
        value3 = load<U32>(frame, 7164);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value12 = frame + 16428u;
    value3 = frame + 16416u;
    value6 = frame + 16396u;
    value21 = frame + 16368u;
    if (!value5) goto done47;
    if (arg2 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value13);
    }
    if (load<U32>(value5, 8) != arg2) goto done47;
    store<U32>(value5, 8, value13);
done47:;
    store<U32>(frame, 15416, 0u);
    store<U64>(frame, 15408, 0ull);
    store<U64>((frame + 7180u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 7188u), 0u, U32(load<U8>(value15, 16)));
    store<U64>(frame, 7172, load<U64>(value15, 0));
    store<U32>((frame + 7200u), 0u, load<U32>(value11, 8));
    store<U64>(frame, 7192, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 7212u), 0u, load<U64>(value27, 8));
    store<U64>(frame, 7204, load<U64>(value27, 0));
    store<U32>((frame + 7228u), 0u, load<U32>(value20, 8));
    store<U64>(frame, 7220, load<U64>(value20, 0));
    store<U8>((frame + 7248u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 7240u), 0u, load<U64>(value19, 8));
    store<U64>(frame, 7232, load<U64>(value19, 0));
    store<U32>((frame + 7260u), 0u, load<U32>(value4, 8));
    store<U64>(frame, 7252, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 7272u), 0u, load<U64>(value22, 8));
    value47 = load<U64>(value22, 0);
    store<F32>(frame, 7280, load<F32>(frame, 15528));
    store<U64>(frame, 7264, value47);
    store<U64>((frame + 7292u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 7300u), 0u, U32(load<U8>(value14, 16)));
    store<U64>(frame, 7284, load<U64>(value14, 0));
    store<U32>((frame + 7312u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 7304, load<U64>(value8, 0));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 7324u), 0u, load<U64>(value31, 8));
    value47 = load<U64>(value31, 0);
    store<F32>(frame, 7332, load<F32>(frame, 15580));
    store<U64>(frame, 7316, value47);
    arg2 = load<U32>(frame, 15584);
    store<U32>(frame, 15584, 0u);
    store<U32>(frame, 7336, arg2);
    store<U64>((frame + 7348u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 7356u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 7361u), 0u, load<U64>(value9, 21));
    store<U64>(frame, 7340, load<U64>(value9, 0));
    store<U32>(frame, 7372, load<U32>(frame, 15620));
    store<U32>(frame, 7376, load<U32>(frame, 15624));
    store<U32>(frame, 15620, 0u);
    store<U32>(frame, 15624, 0u);
    store<U32>(frame, 7380, load<U32>(frame, 15628));
    store<U32>(frame, 15628, 0u);
    store<U16>((frame + 7400u), 0u, U32(load<U16>(value16, 16)));
    store<U64>((frame + 7392u), 0u, load<U64>(value16, 8));
    store<U64>(frame, 7384, load<U64>(value16, 0));
    store<U32>(frame, 7408, load<U32>(frame, 15656));
    store<U8>((frame + 7428u), 0u, U32(load<U8>(value17, 16)));
    store<U64>((frame + 7420u), 0u, load<U64>(value17, 8));
    store<U64>(frame, 7412, load<U64>(value17, 0));
    store<U32>((frame + 7440u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 7432, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 7452u), 0u, load<U64>(value10, 8));
    store<U64>(frame, 7444, load<U64>(value10, 0));
    store<U8>(frame, 7464, U32(load<U8>(frame, 15712)));
    store<U8>(frame, 7480, U32(load<U8>(frame, 15728)));
    value31 = recordwriters367((frame + 7488u), value18);
    store<U32>(value31, 0, 4428252u);
    store<U16>(frame, 8116, U32(load<U16>(frame, 16364)));
    store<U64>((frame + 8125u), 0u, load<U64>(value21, 5));
    store<U64>(frame, 8120, load<U64>(value21, 0));
    store<U16>(frame, 8140, U32(load<U16>(frame, 16388)));
    store<U32>(frame, 8144, load<U32>(frame, 16392));
    store<U64>((frame + 8156u), 0u, load<U64>(value6, 8));
    store<U8>((frame + 8164u), 0u, U32(load<U8>(value6, 16)));
    store<U64>(frame, 8148, load<U64>(value6, 0));
    store<U32>((frame + 8176u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 8168, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 8188u), 0u, load<U64>(value12, 8));
    value47 = load<U64>(value12, 0);
    store<U32>(frame, 8200, load<U32>(frame, 16448));
    store<U64>(frame, 8180, value47);
    copydest6 = copymemory((frame + 8204u), copydest4, 108u);
    store<U32>(frame, 8316, load<U32>(frame, 16564));
    copydest7 = copymemory((frame + 8320u), copydest5, 148u);
    word0 = owners370(value18);
    textview{frame, 15680}.release();
    word0 = indirect384(value34);
    textview{frame, 14336}.release();
    word0 = owners370(value24);
    textview{frame, 13600}.release();
    word0 = indirect384(value30);
    store<U32>(frame, 12640, load<U32>(frame, 6400));
    arg2 = frame + 6424u;
    store<U64>((frame + 12672u), 0u, load<U64>(arg2, 8));
    store<U8>((frame + 12680u), 0u, U32(load<U8>(arg2, 16)));
    store<U64>(frame, 12664, load<U64>(arg2, 0));
    arg2 = frame + 6444u;
    store<U32>((frame + 12692u), 0u, load<U32>(arg2, 8));
    store<U64>(frame, 12684, load<U64>(arg2, 0));
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    arg2 = frame + 6456u;
    store<U64>((frame + 12704u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 12696, load<U64>(arg2, 0));
    store<U32>(frame, 12728, load<U32>(frame, 6488));
    value30 = recordwriters367((frame + 12736u), value26);
    store<U32>(value30, 0, 4428252u);
    store<U16>(frame, 13364, U32(load<U16>(frame, 7124)));
    arg2 = frame + 7128u;
    store<U64>((frame + 13376u), 0u, load<U64>(arg2, 8));
    store<U64>((frame + 13384u), 0u, load<U64>(arg2, 16));
    store<U32>((frame + 13392u), 0u, load<U32>(arg2, 24));
    value47 = load<U64>(arg2, 0);
    value3 = load<U32>(frame, 7164);
    store<U32>(frame, 13404, value3);
    value4 = load<U32>(frame, 7168);
    store<U32>(frame, 13408, value4);
    value5 = load<U32>(frame, 7160);
    store<U32>(frame, 13400, value5);
    store<U8>(frame, 13396, U32(load<U8>(frame, 7156)));
    store<U64>(frame, 13368, value47);
    arg2 = frame + 13400u;
    if (value4) {
        store<U32>(value4, 4, arg2);
        value3 = load<U32>(frame, 13404);
    }
    if (value3) {
        store<U32>(value3, 8, arg2);
    }
    value21 = frame + 8180u;
    value3 = frame + 8168u;
    value12 = frame + 8148u;
    value20 = frame + 8120u;
    value22 = frame + 7444u;
    value4 = frame + 7432u;
    value14 = frame + 7412u;
    value15 = frame + 7384u;
    value6 = frame + 7340u;
    value28 = frame + 7316u;
    value8 = frame + 7304u;
    value16 = frame + 7284u;
    value24 = frame + 7264u;
    value9 = frame + 7252u;
    value19 = frame + 7232u;
    value23 = frame + 7220u;
    value26 = frame + 7204u;
    value7 = frame + 7192u;
    value17 = frame + 7172u;
    value10 = frame + 13368u;
    value27 = frame + 12696u;
    value11 = frame + 12684u;
    value18 = frame + 12664u;
    if (!value5) goto done54;
    if (value13 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, arg2);
    }
    if (load<U32>(value5, 8) != value13) goto done54;
    store<U32>(value5, 8, arg2);
done54:;
    store<U32>(frame, 7168, 0u);
    store<U64>(frame, 7160, 0ull);
    store<U64>((frame + 13420u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 13428u), 0u, U32(load<U8>(value17, 16)));
    store<U64>(frame, 13412, load<U64>(value17, 0));
    store<U32>((frame + 13440u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 13432, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 13452u), 0u, load<U64>(value26, 8));
    store<U64>(frame, 13444, load<U64>(value26, 0));
    store<U32>((frame + 13468u), 0u, load<U32>(value23, 8));
    store<U64>(frame, 13460, load<U64>(value23, 0));
    store<U8>((frame + 13488u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 13480u), 0u, load<U64>(value19, 8));
    store<U64>(frame, 13472, load<U64>(value19, 0));
    store<U32>((frame + 13500u), 0u, load<U32>(value9, 8));
    store<U64>(frame, 13492, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 13512u), 0u, load<U64>(value24, 8));
    value47 = load<U64>(value24, 0);
    store<F32>(frame, 13520, load<F32>(frame, 7280));
    store<U64>(frame, 13504, value47);
    store<U64>((frame + 13532u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 13540u), 0u, U32(load<U8>(value16, 16)));
    store<U64>(frame, 13524, load<U64>(value16, 0));
    store<U32>((frame + 13552u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 13544, load<U64>(value8, 0));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 13564u), 0u, load<U64>(value28, 8));
    value47 = load<U64>(value28, 0);
    store<F32>(frame, 13572, load<F32>(frame, 7332));
    store<U64>(frame, 13556, value47);
    value13 = load<U32>(frame, 7336);
    store<U32>(frame, 7336, 0u);
    store<U32>(frame, 13576, value13);
    store<U64>((frame + 13588u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 13596u), 0u, load<U64>(value6, 16));
    store<U64>((frame + 13601u), 0u, load<U64>(value6, 21));
    store<U64>(frame, 13580, load<U64>(value6, 0));
    store<U32>(frame, 13612, load<U32>(frame, 7372));
    store<U32>(frame, 13616, load<U32>(frame, 7376));
    store<U32>(frame, 7372, 0u);
    store<U32>(frame, 7376, 0u);
    store<U32>(frame, 13620, load<U32>(frame, 7380));
    store<U32>(frame, 7380, 0u);
    store<U16>((frame + 13640u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 13632u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 13624, load<U64>(value15, 0));
    store<U32>(frame, 13648, load<U32>(frame, 7408));
    store<U8>((frame + 13668u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 13660u), 0u, load<U64>(value14, 8));
    store<U64>(frame, 13652, load<U64>(value14, 0));
    store<U32>((frame + 13680u), 0u, load<U32>(value4, 8));
    store<U64>(frame, 13672, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 13692u), 0u, load<U64>(value22, 8));
    store<U64>(frame, 13684, load<U64>(value22, 0));
    store<U8>(frame, 13704, U32(load<U8>(frame, 7464)));
    store<U8>(frame, 13720, U32(load<U8>(frame, 7480)));
    value22 = recordwriters367((frame + 13728u), value31);
    store<U32>(value22, 0, 4428252u);
    store<U16>(frame, 14356, U32(load<U16>(frame, 8116)));
    store<U64>((frame + 14365u), 0u, load<U64>(value20, 5));
    store<U64>(frame, 14360, load<U64>(value20, 0));
    store<U16>(frame, 14380, U32(load<U16>(frame, 8140)));
    store<U32>(frame, 14384, load<U32>(frame, 8144));
    store<U64>((frame + 14396u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 14404u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 14388, load<U64>(value12, 0));
    store<U32>((frame + 14416u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 14408, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 14428u), 0u, load<U64>(value21, 8));
    value47 = load<U64>(value21, 0);
    store<U32>(frame, 14440, load<U32>(frame, 8200));
    store<U64>(frame, 14420, value47);
    copydest8 = copymemory((frame + 14444u), copydest6, 108u);
    store<U32>(frame, 14556, load<U32>(frame, 8316));
    copydest9 = copymemory((frame + 14560u), copydest7, 148u);
    store<U32>(frame, 14720, load<U32>(frame, 12640));
    store<U64>((frame + 14752u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 14760u), 0u, U32(load<U8>(value18, 16)));
    store<U64>(frame, 14744, load<U64>(value18, 0));
    store<U32>((frame + 14772u), 0u, load<U32>(value11, 8));
    store<U64>(frame, 14764, load<U64>(value11, 0));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    store<U64>((frame + 14784u), 0u, load<U64>(value27, 8));
    store<U64>(frame, 14776, load<U64>(value27, 0));
    store<U32>(frame, 14808, load<U32>(frame, 12728));
    value30 = recordwriters367((frame + 14816u), value30);
    store<U32>(value30, 0, 4428252u);
    store<U16>(frame, 15444, U32(load<U16>(frame, 13364)));
    store<U64>((frame + 15456u), 0u, load<U64>(value10, 8));
    store<U64>((frame + 15464u), 0u, load<U64>(value10, 16));
    store<U32>((frame + 15472u), 0u, load<U32>(value10, 24));
    value47 = load<U64>(value10, 0);
    value3 = load<U32>(frame, 13404);
    store<U32>(frame, 15484, value3);
    value4 = load<U32>(frame, 13408);
    store<U32>(frame, 15488, value4);
    value5 = load<U32>(frame, 13400);
    store<U32>(frame, 15480, value5);
    store<U8>(frame, 15476, U32(load<U8>(frame, 13396)));
    store<U64>(frame, 15448, value47);
    value13 = frame + 15480u;
    if (value4) {
        store<U32>(value4, 4, value13);
        value3 = load<U32>(frame, 15484);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value3 = frame + 15448u;
    value21 = frame + 14776u;
    value4 = frame + 14764u;
    value12 = frame + 14744u;
    value20 = frame + 14420u;
    value6 = frame + 14408u;
    value14 = frame + 14388u;
    value28 = frame + 14360u;
    value24 = frame + 13684u;
    value8 = frame + 13672u;
    value15 = frame + 13652u;
    value16 = frame + 13624u;
    value9 = frame + 13580u;
    value23 = frame + 13556u;
    value7 = frame + 13544u;
    value19 = frame + 13524u;
    value26 = frame + 13504u;
    value10 = frame + 13492u;
    value17 = frame + 13472u;
    value27 = frame + 13460u;
    value25 = frame + 13444u;
    value11 = frame + 13432u;
    value18 = frame + 13412u;
    if (!value5) goto done58;
    if (arg2 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value13);
    }
    if (load<U32>(value5, 8) != arg2) goto done58;
    store<U32>(value5, 8, value13);
done58:;
    store<U32>(frame, 13408, 0u);
    store<U64>(frame, 13400, 0ull);
    store<U64>((frame + 15500u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 15508u), 0u, U32(load<U8>(value18, 16)));
    store<U64>(frame, 15492, load<U64>(value18, 0));
    store<U32>((frame + 15520u), 0u, load<U32>(value11, 8));
    store<U64>(frame, 15512, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 15532u), 0u, load<U64>(value25, 8));
    store<U64>(frame, 15524, load<U64>(value25, 0));
    store<U32>((frame + 15548u), 0u, load<U32>(value27, 8));
    store<U64>(frame, 15540, load<U64>(value27, 0));
    store<U8>((frame + 15568u), 0u, U32(load<U8>(value17, 16)));
    store<U64>((frame + 15560u), 0u, load<U64>(value17, 8));
    store<U64>(frame, 15552, load<U64>(value17, 0));
    store<U32>((frame + 15580u), 0u, load<U32>(value10, 8));
    store<U64>(frame, 15572, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 15592u), 0u, load<U64>(value26, 8));
    value47 = load<U64>(value26, 0);
    store<F32>(frame, 15600, load<F32>(frame, 13520));
    store<U64>(frame, 15584, value47);
    store<U64>((frame + 15612u), 0u, load<U64>(value19, 8));
    store<U8>((frame + 15620u), 0u, U32(load<U8>(value19, 16)));
    store<U64>(frame, 15604, load<U64>(value19, 0));
    store<U32>((frame + 15632u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 15624, load<U64>(value7, 0));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    store<U64>((frame + 15644u), 0u, load<U64>(value23, 8));
    value47 = load<U64>(value23, 0);
    store<F32>(frame, 15652, load<F32>(frame, 13572));
    store<U64>(frame, 15636, value47);
    arg2 = load<U32>(frame, 13576);
    store<U32>(frame, 13576, 0u);
    store<U32>(frame, 15656, arg2);
    store<U64>((frame + 15668u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 15676u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 15681u), 0u, load<U64>(value9, 21));
    store<U64>(frame, 15660, load<U64>(value9, 0));
    store<U32>(frame, 15692, load<U32>(frame, 13612));
    store<U32>(frame, 15696, load<U32>(frame, 13616));
    store<U32>(frame, 13612, 0u);
    store<U32>(frame, 13616, 0u);
    store<U32>(frame, 15700, load<U32>(frame, 13620));
    store<U32>(frame, 13620, 0u);
    store<U16>((frame + 15720u), 0u, U32(load<U16>(value16, 16)));
    store<U64>((frame + 15712u), 0u, load<U64>(value16, 8));
    store<U64>(frame, 15704, load<U64>(value16, 0));
    store<U32>(frame, 15728, load<U32>(frame, 13648));
    store<U8>((frame + 15748u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 15740u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 15732, load<U64>(value15, 0));
    store<U32>((frame + 15760u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 15752, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>((frame + 15772u), 0u, load<U64>(value24, 8));
    store<U64>(frame, 15764, load<U64>(value24, 0));
    store<U8>(frame, 15784, U32(load<U8>(frame, 13704)));
    store<U8>(frame, 15800, U32(load<U8>(frame, 13720)));
    value19 = recordwriters367((frame + 15808u), value22);
    store<U32>(value19, 0, 4428252u);
    store<U16>(frame, 16436, U32(load<U16>(frame, 14356)));
    store<U64>((frame + 16445u), 0u, load<U64>(value28, 5));
    store<U64>(frame, 16440, load<U64>(value28, 0));
    store<U16>(frame, 16460, U32(load<U16>(frame, 14380)));
    store<U32>(frame, 16464, load<U32>(frame, 14384));
    store<U64>((frame + 16476u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 16484u), 0u, U32(load<U8>(value14, 16)));
    store<U64>(frame, 16468, load<U64>(value14, 0));
    store<U32>((frame + 16496u), 0u, load<U32>(value6, 8));
    store<U64>(frame, 16488, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>((frame + 16508u), 0u, load<U64>(value20, 8));
    value47 = load<U64>(value20, 0);
    store<U32>(frame, 16520, load<U32>(frame, 14440));
    store<U64>(frame, 16500, value47);
    copydest10 = copymemory((frame + 16524u), copydest8, 108u);
    store<U32>(frame, 16636, load<U32>(frame, 14556));
    copydest11 = copymemory((frame + 16640u), copydest9, 148u);
    store<U32>(frame, 8472, load<U32>(frame, 14720));
    store<U64>((frame + 8504u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 8512u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 8496, load<U64>(value12, 0));
    store<U32>((frame + 8524u), 0u, load<U32>(value4, 8));
    store<U64>(frame, 8516, load<U64>(value4, 0));
    store<U32>(value4, 8, 0u);
    store<U64>(value4, 0, 0ull);
    store<U64>((frame + 8536u), 0u, load<U64>(value21, 8));
    store<U64>(frame, 8528, load<U64>(value21, 0));
    store<U32>(frame, 8560, load<U32>(frame, 14808));
    value25 = recordwriters367((frame + 8568u), value30);
    store<U32>(value25, 0, 4428252u);
    store<U16>(frame, 9196, U32(load<U16>(frame, 15444)));
    store<U64>((frame + 9208u), 0u, load<U64>(value3, 8));
    store<U64>((frame + 9216u), 0u, load<U64>(value3, 16));
    store<U32>((frame + 9224u), 0u, load<U32>(value3, 24));
    value47 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 15484);
    store<U32>(frame, 9236, value3);
    value4 = load<U32>(frame, 15488);
    store<U32>(frame, 9240, value4);
    value5 = load<U32>(frame, 15480);
    store<U32>(frame, 9232, value5);
    store<U8>(frame, 9228, U32(load<U8>(frame, 15476)));
    store<U64>(frame, 9200, value47);
    arg2 = frame + 9232u;
    if (value4) {
        store<U32>(value4, 4, arg2);
        value3 = load<U32>(frame, 9236);
    }
    if (value3) {
        store<U32>(value3, 8, arg2);
    }
    value17 = frame + 16500u;
    value3 = frame + 16488u;
    value10 = frame + 16468u;
    value18 = frame + 16440u;
    value21 = frame + 15764u;
    value4 = frame + 15752u;
    value11 = frame + 15732u;
    value12 = frame + 15704u;
    value6 = frame + 15660u;
    value20 = frame + 15636u;
    value8 = frame + 15624u;
    value14 = frame + 15604u;
    value28 = frame + 15584u;
    value9 = frame + 15572u;
    value15 = frame + 15552u;
    value24 = frame + 15540u;
    value23 = frame + 15524u;
    value7 = frame + 15512u;
    value16 = frame + 15492u;
    if (!value5) goto done62;
    if (value13 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, arg2);
    }
    if (load<U32>(value5, 8) != value13) goto done62;
    store<U32>(value5, 8, arg2);
done62:;
    store<U32>(frame, 15488, 0u);
    store<U64>(frame, 15480, 0ull);
    store<U64>((frame + 9252u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 9260u), 0u, U32(load<U8>(value16, 16)));
    store<U64>(frame, 9244, load<U64>(value16, 0));
    store<U32>((frame + 9272u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 9264, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 9284u), 0u, load<U64>(value23, 8));
    store<U64>(frame, 9276, load<U64>(value23, 0));
    store<U32>((frame + 9300u), 0u, load<U32>(value24, 8));
    store<U64>(frame, 9292, load<U64>(value24, 0));
    store<U8>((frame + 9320u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 9312u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 9304, load<U64>(value15, 0));
    store<U32>((frame + 9332u), 0u, load<U32>(value9, 8));
    store<U64>(frame, 9324, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 9344u), 0u, load<U64>(value28, 8));
    value47 = load<U64>(value28, 0);
    store<F32>(frame, 9352, load<F32>(frame, 15600));
    store<U64>(frame, 9336, value47);
    store<U64>((frame + 9364u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 9372u), 0u, U32(load<U8>(value14, 16)));
    store<U64>(frame, 9356, load<U64>(value14, 0));
    store<U32>((frame + 9384u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 9376, load<U64>(value8, 0));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 9396u), 0u, load<U64>(value20, 8));
    value47 = load<U64>(value20, 0);
    store<F32>(frame, 9404, load<F32>(frame, 15652));
    store<U64>(frame, 9388, value47);
    value13 = load<U32>(frame, 15656);
    store<U32>(frame, 15656, 0u);
    store<U32>(frame, 9408, value13);
    store<U64>((frame + 9420u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 9428u), 0u, load<U64>(value6, 16));
    store<U64>((frame + 9433u), 0u, load<U64>(value6, 21));
    store<U64>(frame, 9412, load<U64>(value6, 0));
    store<U32>(frame, 9444, load<U32>(frame, 15692));
    store<U32>(frame, 9448, load<U32>(frame, 15696));
    store<U32>(frame, 15692, 0u);
    store<U32>(frame, 15696, 0u);
    store<U32>(frame, 9452, load<U32>(frame, 15700));
    store<U32>(frame, 15700, 0u);
    store<U16>((frame + 9472u), 0u, U32(load<U16>(value12, 16)));
    store<U64>((frame + 9464u), 0u, load<U64>(value12, 8));
    store<U64>(frame, 9456, load<U64>(value12, 0));
    store<U32>(frame, 9480, load<U32>(frame, 15728));
    store<U8>((frame + 9500u), 0u, U32(load<U8>(value11, 16)));
    store<U64>((frame + 9492u), 0u, load<U64>(value11, 8));
    store<U64>(frame, 9484, load<U64>(value11, 0));
    store<U32>((frame + 9512u), 0u, load<U32>(value4, 8));
    store<U64>(frame, 9504, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 9524u), 0u, load<U64>(value21, 8));
    store<U64>(frame, 9516, load<U64>(value21, 0));
    store<U8>(frame, 9536, U32(load<U8>(frame, 15784)));
    store<U8>(frame, 9552, U32(load<U8>(frame, 15800)));
    value28 = recordwriters367((frame + 9560u), value19);
    store<U32>(value28, 0, 4428252u);
    store<U16>(frame, 10188, U32(load<U16>(frame, 16436)));
    store<U64>((frame + 10197u), 0u, load<U64>(value18, 5));
    store<U64>(frame, 10192, load<U64>(value18, 0));
    store<U16>(frame, 10212, U32(load<U16>(frame, 16460)));
    store<U32>(frame, 10216, load<U32>(frame, 16464));
    store<U64>((frame + 10228u), 0u, load<U64>(value10, 8));
    store<U8>((frame + 10236u), 0u, U32(load<U8>(value10, 16)));
    store<U64>(frame, 10220, load<U64>(value10, 0));
    store<U32>((frame + 10248u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 10240, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 10260u), 0u, load<U64>(value17, 8));
    value47 = load<U64>(value17, 0);
    store<U32>(frame, 10272, load<U32>(frame, 16520));
    store<U64>(frame, 10252, value47);
    copydest12 = copymemory((frame + 10276u), copydest10, 108u);
    store<U32>(frame, 10388, load<U32>(frame, 16636));
    copydest13 = copymemory((frame + 10392u), copydest11, 148u);
    word0 = owners370(value19);
    textview{frame, 15752}.release();
    word0 = indirect384((frame + 14808u));
    textview{frame, 14764}.release();
    textview{frame, 14408}.release();
    word0 = owners370(value22);
    textview{frame, 13672}.release();
    word0 = indirect384((frame + 12728u));
    textview{frame, 12684}.release();
    store<U32>(frame, 14720, load<U32>(frame, 8472));
    value3 = frame + 8496u;
    store<U64>((frame + 14752u), 0u, load<U64>(value3, 8));
    store<U8>((frame + 14760u), 0u, U32(load<U8>(value3, 16)));
    store<U64>(frame, 14744, load<U64>(value3, 0));
    value3 = frame + 8516u;
    store<U32>((frame + 14772u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 14764, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 8528u;
    store<U64>((frame + 14784u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 14776, load<U64>(value3, 0));
    store<U32>(frame, 14808, load<U32>(frame, 8560));
    value32 = recordwriters367((frame + 14816u), value25);
    store<U32>(value32, 0, 4428252u);
    store<U16>(frame, 15444, U32(load<U16>(frame, 9196)));
    value3 = frame + 9200u;
    store<U64>((frame + 15456u), 0u, load<U64>(value3, 8));
    store<U64>((frame + 15464u), 0u, load<U64>(value3, 16));
    store<U32>((frame + 15472u), 0u, load<U32>(value3, 24));
    value47 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 9236);
    store<U32>(frame, 15484, value3);
    value4 = load<U32>(frame, 9240);
    store<U32>(frame, 15488, value4);
    value5 = load<U32>(frame, 9232);
    store<U32>(frame, 15480, value5);
    store<U8>(frame, 15476, U32(load<U8>(frame, 9228)));
    store<U64>(frame, 15448, value47);
    value13 = frame + 15480u;
    if (value4) {
        store<U32>(value4, 4, value13);
        value3 = load<U32>(frame, 15484);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    value21 = frame + 10252u;
    value3 = frame + 10240u;
    value12 = frame + 10220u;
    value20 = frame + 10192u;
    value22 = frame + 9516u;
    value4 = frame + 9504u;
    value14 = frame + 9484u;
    value15 = frame + 9456u;
    value6 = frame + 9412u;
    value24 = frame + 9388u;
    value8 = frame + 9376u;
    value16 = frame + 9356u;
    value23 = frame + 9336u;
    value9 = frame + 9324u;
    value19 = frame + 9304u;
    value26 = frame + 9292u;
    value27 = frame + 9276u;
    value7 = frame + 9264u;
    value17 = frame + 9244u;
    value10 = frame + 15448u;
    value25 = frame + 14776u;
    value11 = frame + 14764u;
    value18 = frame + 14744u;
    if (!value5) goto done71;
    if (arg2 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value13);
    }
    if (load<U32>(value5, 8) != arg2) goto done71;
    store<U32>(value5, 8, value13);
done71:;
    store<U32>(frame, 9240, 0u);
    store<U64>(frame, 9232, 0ull);
    store<U64>((frame + 15500u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 15508u), 0u, U32(load<U8>(value17, 16)));
    store<U64>(frame, 15492, load<U64>(value17, 0));
    store<U32>((frame + 15520u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 15512, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 15532u), 0u, load<U64>(value27, 8));
    store<U64>(frame, 15524, load<U64>(value27, 0));
    store<U32>((frame + 15548u), 0u, load<U32>(value26, 8));
    store<U64>(frame, 15540, load<U64>(value26, 0));
    store<U8>((frame + 15568u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 15560u), 0u, load<U64>(value19, 8));
    store<U64>(frame, 15552, load<U64>(value19, 0));
    store<U32>((frame + 15580u), 0u, load<U32>(value9, 8));
    store<U64>(frame, 15572, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 15592u), 0u, load<U64>(value23, 8));
    value47 = load<U64>(value23, 0);
    store<F32>(frame, 15600, load<F32>(frame, 9352));
    store<U64>(frame, 15584, value47);
    store<U64>((frame + 15612u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 15620u), 0u, U32(load<U8>(value16, 16)));
    store<U64>(frame, 15604, load<U64>(value16, 0));
    store<U32>((frame + 15632u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 15624, load<U64>(value8, 0));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 15644u), 0u, load<U64>(value24, 8));
    value47 = load<U64>(value24, 0);
    store<F32>(frame, 15652, load<F32>(frame, 9404));
    store<U64>(frame, 15636, value47);
    arg2 = load<U32>(frame, 9408);
    store<U32>(frame, 9408, 0u);
    store<U32>(frame, 15656, arg2);
    store<U64>((frame + 15668u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 15676u), 0u, load<U64>(value6, 16));
    store<U64>((frame + 15681u), 0u, load<U64>(value6, 21));
    store<U64>(frame, 15660, load<U64>(value6, 0));
    store<U32>(frame, 15692, load<U32>(frame, 9444));
    store<U32>(frame, 15696, load<U32>(frame, 9448));
    store<U32>(frame, 9444, 0u);
    store<U32>(frame, 9448, 0u);
    store<U32>(frame, 15700, load<U32>(frame, 9452));
    store<U32>(frame, 9452, 0u);
    store<U16>((frame + 15720u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 15712u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 15704, load<U64>(value15, 0));
    store<U32>(frame, 15728, load<U32>(frame, 9480));
    store<U8>((frame + 15748u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 15740u), 0u, load<U64>(value14, 8));
    store<U64>(frame, 15732, load<U64>(value14, 0));
    store<U32>((frame + 15760u), 0u, load<U32>(value4, 8));
    store<U64>(frame, 15752, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 15772u), 0u, load<U64>(value22, 8));
    store<U64>(frame, 15764, load<U64>(value22, 0));
    store<U8>(frame, 15784, U32(load<U8>(frame, 9536)));
    store<U8>(frame, 15800, U32(load<U8>(frame, 9552)));
    value22 = recordwriters367((frame + 15808u), value28);
    store<U32>(value22, 0, 4428252u);
    store<U16>(frame, 16436, U32(load<U16>(frame, 10188)));
    store<U64>((frame + 16445u), 0u, load<U64>(value20, 5));
    store<U64>(frame, 16440, load<U64>(value20, 0));
    store<U16>(frame, 16460, U32(load<U16>(frame, 10212)));
    store<U32>(frame, 16464, load<U32>(frame, 10216));
    store<U64>((frame + 16476u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 16484u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 16468, load<U64>(value12, 0));
    store<U32>((frame + 16496u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 16488, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 16508u), 0u, load<U64>(value21, 8));
    value47 = load<U64>(value21, 0);
    store<U32>(frame, 16520, load<U32>(frame, 10272));
    store<U64>(frame, 16500, value47);
    copydest14 = copymemory((frame + 16524u), copydest12, 108u);
    store<U32>(frame, 16636, load<U32>(frame, 10388));
    copydest15 = copymemory((frame + 16640u), copydest13, 148u);
    store<U32>(frame, 10552, load<U32>(frame, 14720));
    value14 = frame + 10576u;
    store<U64>(value14, 0, load<U64>(value18, 0));
    store<U64>((frame + 10584u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 10592u), 0u, U32(load<U8>(value18, 16)));
    value4 = frame + 10596u;
    store<U64>(value4, 0, load<U64>(value11, 0));
    store<U32>((frame + 10604u), 0u, load<U32>(value11, 8));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    value24 = frame + 10608u;
    store<U64>(value24, 0, load<U64>(value25, 0));
    store<U64>((frame + 10616u), 0u, load<U64>(value25, 8));
    value44 = frame + 10640u;
    store<U32>(value44, 0, load<U32>(frame, 14808));
    value36 = recordwriters367((frame + 10648u), value32);
    store<U32>(value36, 0, 4428252u);
    store<U16>((frame + 11276u), 0u, U32(load<U16>(frame, 15444)));
    value9 = load<U32>(value10, 24);
    value47 = load<U64>(value10, 16);
    value48 = load<U64>(value10, 8);
    value49 = load<U64>(value10, 0);
    arg2 = load<U32>(frame, 15484);
    store<U32>((frame + 11316u), 0u, arg2);
    value8 = load<U32>(frame, 15488);
    store<U32>((frame + 11320u), 0u, value8);
    value5 = frame + 11312u;
    value3 = load<U32>(frame, 15480);
    store<U32>(value5, 0, value3);
    store<U8>((frame + 11308u), 0u, U32(load<U8>(frame, 15476)));
    value6 = frame + 11280u;
    store<U64>(value6, 0, value49);
    store<U64>((frame + 11288u), 0u, value48);
    store<U64>((frame + 11296u), 0u, value47);
    store<U32>((frame + 11304u), 0u, value9);
    if (value8) {
        store<U32>(value8, 4, value5);
        arg2 = load<U32>(frame, 11316);
    }
    if (arg2) {
        store<U32>(arg2, 8, value5);
    }
    value23 = frame + 16500u;
    arg2 = frame + 16488u;
    value15 = frame + 16468u;
    value26 = frame + 16440u;
    value27 = frame + 15764u;
    value8 = frame + 15752u;
    value16 = frame + 15732u;
    value19 = frame + 15704u;
    value9 = frame + 15660u;
    value25 = frame + 15636u;
    value7 = frame + 15624u;
    value17 = frame + 15604u;
    value30 = frame + 15584u;
    value10 = frame + 15572u;
    value18 = frame + 15552u;
    value20 = frame + 15540u;
    value29 = frame + 15524u;
    value11 = frame + 15512u;
    value12 = frame + 15492u;
    if (!value3) goto done75;
    if (value13 == load<U32>(value3, 4)) {
        store<U32>(value3, 4, value5);
    }
    if (load<U32>(value3, 8) != value13) goto done75;
    store<U32>(value3, 8, value5);
done75:;
    store<U32>(frame, 15488, 0u);
    store<U64>(frame, 15480, 0ull);
    value21 = frame + 11324u;
    store<U64>(value21, 0, load<U64>(value12, 0));
    store<U64>((frame + 11332u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 11340u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 11352u), 0u, load<U32>(value11, 8));
    value12 = frame + 11344u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 11364u), 0u, load<U64>(value29, 8));
    value32 = frame + 11356u;
    store<U64>(value32, 0, load<U64>(value29, 0));
    store<U32>((frame + 11380u), 0u, load<U32>(value20, 8));
    value29 = frame + 11372u;
    store<U64>(value29, 0, load<U64>(value20, 0));
    store<U8>((frame + 11400u), 0u, U32(load<U8>(value18, 16)));
    store<U64>((frame + 11392u), 0u, load<U64>(value18, 8));
    value20 = frame + 11384u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U32>((frame + 11412u), 0u, load<U32>(value10, 8));
    value11 = frame + 11404u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    value47 = load<U64>(value30, 8);
    value48 = load<U64>(value30, 0);
    store<F32>((frame + 11432u), 0u, load<F32>(frame, 15600));
    store<U64>((frame + 11424u), 0u, value47);
    value30 = frame + 11416u;
    store<U64>(value30, 0, value48);
    value18 = frame + 11436u;
    store<U64>(value18, 0, load<U64>(value17, 0));
    store<U64>((frame + 11444u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 11452u), 0u, U32(load<U8>(value17, 16)));
    value10 = frame + 11456u;
    store<U64>(value10, 0, load<U64>(value7, 0));
    store<U32>((frame + 11464u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value47 = load<U64>(value25, 8);
    value48 = load<U64>(value25, 0);
    store<F32>((frame + 11484u), 0u, load<F32>(frame, 15652));
    store<U64>((frame + 11476u), 0u, value47);
    value25 = frame + 11468u;
    store<U64>(value25, 0, value48);
    store<U32>((frame + 11488u), 0u, load<U32>(frame, 15656));
    store<U32>(frame, 15656, 0u);
    value7 = frame + 11492u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>((frame + 11500u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 11508u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 11513u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 11524u), 0u, load<U32>(frame, 15692));
    store<U32>((frame + 11528u), 0u, load<U32>(frame, 15696));
    store<U32>((frame + 11532u), 0u, load<U32>(frame, 15700));
    store<U32>(frame, 15692, 0u);
    store<U32>(frame, 15696, 0u);
    store<U32>(frame, 15700, 0u);
    store<U16>((frame + 11552u), 0u, U32(load<U16>(value19, 16)));
    store<U64>((frame + 11544u), 0u, load<U64>(value19, 8));
    value17 = frame + 11536u;
    store<U64>(value17, 0, load<U64>(value19, 0));
    store<U32>((frame + 11560u), 0u, load<U32>(frame, 15728));
    store<U8>((frame + 11580u), 0u, U32(load<U8>(value16, 16)));
    store<U64>((frame + 11572u), 0u, load<U64>(value16, 8));
    value19 = frame + 11564u;
    store<U64>(value19, 0, load<U64>(value16, 0));
    store<U32>((frame + 11592u), 0u, load<U32>(value8, 8));
    value9 = frame + 11584u;
    store<U64>(value9, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>((frame + 11604u), 0u, load<U64>(value27, 8));
    value34 = frame + 11596u;
    store<U64>(value34, 0, load<U64>(value27, 0));
    store<U8>((frame + 11616u), 0u, U32(load<U8>(frame, 15784)));
    store<U8>((frame + 11632u), 0u, U32(load<U8>(frame, 15800)));
    value27 = recordwriters367((frame + 11640u), value22);
    store<U32>(value27, 0, 4428252u);
    store<U16>((frame + 12268u), 0u, U32(load<U16>(frame, 16436)));
    value37 = frame + 12272u;
    store<U64>(value37, 0, load<U64>(value26, 0));
    store<U64>((frame + 12277u), 0u, load<U64>(value26, 5));
    store<U16>((frame + 12292u), 0u, U32(load<U16>(frame, 16460)));
    store<U32>((frame + 12296u), 0u, load<U32>(frame, 16464));
    value16 = frame + 12300u;
    store<U64>(value16, 0, load<U64>(value15, 0));
    store<U64>((frame + 12308u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 12316u), 0u, U32(load<U8>(value15, 16)));
    store<U32>((frame + 12328u), 0u, load<U32>(arg2, 8));
    value8 = frame + 12320u;
    store<U64>(value8, 0, load<U64>(arg2, 0));
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 8, 0u);
    value47 = load<U64>(value23, 8);
    value48 = load<U64>(value23, 0);
    store<U32>((frame + 12352u), 0u, load<U32>(frame, 16520));
    value23 = frame + 12332u;
    store<U64>(value23, 0, value48);
    store<U64>((frame + 12340u), 0u, value47);
    copydest16 = copymemory((frame + 12356u), copydest14, 108u);
    store<U32>((frame + 12468u), 0u, load<U32>(frame, 16636));
    copydest17 = copymemory((frame + 12472u), copydest15, 148u);
    word0 = owners370(value22);
    textview{frame, 15752}.release();
    word0 = indirect384((frame + 14808u));
    textview{frame, 14764}.release();
    store<U32>(frame, 12648, load<U32>(frame, 10552));
    value15 = frame + 12672u;
    store<U64>(value15, 0, load<U64>(value14, 0));
    store<U64>((frame + 12680u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 12688u), 0u, U32(load<U8>(value14, 16)));
    value14 = frame + 12692u;
    store<U64>(value14, 0, load<U64>(value4, 0));
    store<U32>((frame + 12700u), 0u, load<U32>(value4, 8));
    store<U32>(value4, 8, 0u);
    store<U64>(value4, 0, 0ull);
    store<U64>((frame + 12712u), 0u, load<U64>(value24, 8));
    value26 = frame + 12704u;
    store<U64>(value26, 0, load<U64>(value24, 0));
    value45 = frame + 12736u;
    store<U32>(value45, 0, load<U32>(frame, 10640));
    value36 = recordwriters367((frame + 12744u), value36);
    store<U32>(value36, 0, 4428252u);
    store<U16>((frame + 13372u), 0u, U32(load<U16>(frame, 11276)));
    value22 = load<U32>(value6, 24);
    value47 = load<U64>(value6, 16);
    value48 = load<U64>(value6, 8);
    value49 = load<U64>(value6, 0);
    value3 = load<U32>(frame, 11316);
    store<U32>((frame + 13412u), 0u, value3);
    value6 = load<U32>(frame, 11320);
    store<U32>((frame + 13416u), 0u, value6);
    arg2 = frame + 13408u;
    value13 = load<U32>(frame, 11312);
    store<U32>(arg2, 0, value13);
    store<U8>((frame + 13404u), 0u, U32(load<U8>(frame, 11308)));
    value4 = frame + 13376u;
    store<U64>(value4, 0, value49);
    store<U64>((frame + 13384u), 0u, value48);
    store<U64>((frame + 13392u), 0u, value47);
    store<U32>((frame + 13400u), 0u, value22);
    if (value6) {
        store<U32>(value6, 4, arg2);
        value3 = load<U32>(frame, 13412);
    }
    if (value3) {
        store<U32>(value3, 8, arg2);
    }
    if (!value13) goto done81;
    if (value5 == load<U32>(value13, 4)) {
        store<U32>(value13, 4, arg2);
    }
    if (load<U32>(value13, 8) != value5) goto done81;
    store<U32>(value13, 8, arg2);
done81:;
    store<U32>(frame, 11320, 0u);
    store<U64>(frame, 11312, 0ull);
    value22 = frame + 13420u;
    store<U64>(value22, 0, load<U64>(value21, 0));
    store<U64>((frame + 13428u), 0u, load<U64>(value21, 8));
    store<U8>((frame + 13436u), 0u, U32(load<U8>(value21, 16)));
    store<U32>((frame + 13448u), 0u, load<U32>(value12, 8));
    value6 = frame + 13440u;
    store<U64>(value6, 0, load<U64>(value12, 0));
    store<U64>(value12, 0, 0ull);
    store<U32>(value12, 8, 0u);
    store<U64>((frame + 13460u), 0u, load<U64>(value32, 8));
    value24 = frame + 13452u;
    store<U64>(value24, 0, load<U64>(value32, 0));
    store<U32>((frame + 13476u), 0u, load<U32>(value29, 8));
    value32 = frame + 13468u;
    store<U64>(value32, 0, load<U64>(value29, 0));
    store<U8>((frame + 13496u), 0u, U32(load<U8>(value20, 16)));
    store<U64>((frame + 13488u), 0u, load<U64>(value20, 8));
    value21 = frame + 13480u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U32>((frame + 13508u), 0u, load<U32>(value11, 8));
    value12 = frame + 13500u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    value47 = load<U64>(value30, 8);
    value48 = load<U64>(value30, 0);
    store<F32>((frame + 13528u), 0u, load<F32>(frame, 11432));
    store<U64>((frame + 13520u), 0u, value47);
    value30 = frame + 13512u;
    store<U64>(value30, 0, value48);
    value20 = frame + 13532u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U64>((frame + 13540u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 13548u), 0u, U32(load<U8>(value18, 16)));
    value11 = frame + 13552u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U32>((frame + 13560u), 0u, load<U32>(value10, 8));
    store<U32>(value10, 8, 0u);
    store<U64>(value10, 0, 0ull);
    value47 = load<U64>(value25, 8);
    value48 = load<U64>(value25, 0);
    store<F32>((frame + 13580u), 0u, load<F32>(frame, 11484));
    store<U64>((frame + 13572u), 0u, value47);
    value25 = frame + 13564u;
    store<U64>(value25, 0, value48);
    store<U32>((frame + 13584u), 0u, load<U32>(frame, 11488));
    store<U32>(frame, 11488, 0u);
    value10 = frame + 13588u;
    store<U64>(value10, 0, load<U64>(value7, 0));
    store<U64>((frame + 13596u), 0u, load<U64>(value7, 8));
    store<U64>((frame + 13604u), 0u, load<U64>(value7, 16));
    store<U64>((frame + 13609u), 0u, load<U64>(value7, 21));
    store<U32>((frame + 13620u), 0u, load<U32>(frame, 11524));
    store<U32>((frame + 13624u), 0u, load<U32>(frame, 11528));
    store<U32>((frame + 13628u), 0u, load<U32>(frame, 11532));
    store<U32>(frame, 11524, 0u);
    store<U32>(frame, 11528, 0u);
    store<U32>(frame, 11532, 0u);
    store<U16>((frame + 13648u), 0u, U32(load<U16>(value17, 16)));
    store<U64>((frame + 13640u), 0u, load<U64>(value17, 8));
    value18 = frame + 13632u;
    store<U64>(value18, 0, load<U64>(value17, 0));
    store<U32>((frame + 13656u), 0u, load<U32>(frame, 11560));
    store<U8>((frame + 13676u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 13668u), 0u, load<U64>(value19, 8));
    value17 = frame + 13660u;
    store<U64>(value17, 0, load<U64>(value19, 0));
    store<U32>((frame + 13688u), 0u, load<U32>(value9, 8));
    value7 = frame + 13680u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 13700u), 0u, load<U64>(value34, 8));
    value29 = frame + 13692u;
    store<U64>(value29, 0, load<U64>(value34, 0));
    store<U8>((frame + 13712u), 0u, U32(load<U8>(frame, 11616)));
    store<U8>((frame + 13728u), 0u, U32(load<U8>(frame, 11632)));
    value34 = recordwriters367((frame + 13736u), value27);
    store<U32>(value34, 0, 4428252u);
    store<U16>((frame + 14364u), 0u, U32(load<U16>(frame, 12268)));
    value38 = frame + 14368u;
    store<U64>(value38, 0, load<U64>(value37, 0));
    store<U64>((frame + 14373u), 0u, load<U64>(value37, 5));
    store<U16>((frame + 14388u), 0u, U32(load<U16>(frame, 12292)));
    store<U32>((frame + 14392u), 0u, load<U32>(frame, 12296));
    value19 = frame + 14396u;
    store<U64>(value19, 0, load<U64>(value16, 0));
    store<U64>((frame + 14404u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 14412u), 0u, U32(load<U8>(value16, 16)));
    store<U32>((frame + 14424u), 0u, load<U32>(value8, 8));
    value9 = frame + 14416u;
    store<U64>(value9, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value47 = load<U64>(value23, 8);
    value48 = load<U64>(value23, 0);
    store<U32>((frame + 14448u), 0u, load<U32>(frame, 12352));
    value23 = frame + 14428u;
    store<U64>(value23, 0, value48);
    store<U64>((frame + 14436u), 0u, value47);
    copydest18 = copymemory((frame + 14452u), copydest16, 108u);
    store<U32>((frame + 14564u), 0u, load<U32>(frame, 12468));
    copydest19 = copymemory((frame + 14568u), copydest17, 148u);
    store<U32>(frame, 14728, load<U32>(frame, 12648));
    value16 = frame + 14752u;
    store<U64>(value16, 0, load<U64>(value15, 0));
    store<U64>((frame + 14760u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 14768u), 0u, U32(load<U8>(value15, 16)));
    value8 = frame + 14772u;
    store<U64>(value8, 0, load<U64>(value14, 0));
    store<U32>((frame + 14780u), 0u, load<U32>(value14, 8));
    store<U32>(value14, 8, 0u);
    store<U64>(value14, 0, 0ull);
    store<U64>((frame + 14792u), 0u, load<U64>(value26, 8));
    value37 = frame + 14784u;
    store<U64>(value37, 0, load<U64>(value26, 0));
    value46 = frame + 14816u;
    store<U32>(value46, 0, load<U32>(frame, 12736));
    value36 = recordwriters367((frame + 14824u), value36);
    store<U32>(value36, 0, 4428252u);
    store<U16>((frame + 15452u), 0u, U32(load<U16>(frame, 13372)));
    value15 = load<U32>(value4, 24);
    value47 = load<U64>(value4, 16);
    value48 = load<U64>(value4, 8);
    value49 = load<U64>(value4, 0);
    value3 = load<U32>(frame, 13412);
    store<U32>((frame + 15492u), 0u, value3);
    value14 = load<U32>(frame, 13416);
    store<U32>((frame + 15496u), 0u, value14);
    value13 = frame + 15488u;
    value5 = load<U32>(frame, 13408);
    store<U32>(value13, 0, value5);
    store<U8>((frame + 15484u), 0u, U32(load<U8>(frame, 13404)));
    value4 = frame + 15456u;
    store<U64>(value4, 0, value49);
    store<U64>((frame + 15464u), 0u, value48);
    store<U64>((frame + 15472u), 0u, value47);
    store<U32>((frame + 15480u), 0u, value15);
    if (value14) {
        store<U32>(value14, 4, value13);
        value3 = load<U32>(frame, 15492);
    }
    if (value3) {
        store<U32>(value3, 8, value13);
    }
    if (!value5) goto done85;
    if (arg2 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value13);
    }
    if (load<U32>(value5, 8) != arg2) goto done85;
    store<U32>(value5, 8, value13);
done85:;
    store<U32>(frame, 13416, 0u);
    store<U64>(frame, 13408, 0ull);
    value14 = frame + 15500u;
    store<U64>(value14, 0, load<U64>(value22, 0));
    store<U64>((frame + 15508u), 0u, load<U64>(value22, 8));
    store<U8>((frame + 15516u), 0u, U32(load<U8>(value22, 16)));
    store<U32>((frame + 15528u), 0u, load<U32>(value6, 8));
    value5 = frame + 15520u;
    store<U64>(value5, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>((frame + 15540u), 0u, load<U64>(value24, 8));
    value22 = frame + 15532u;
    store<U64>(value22, 0, load<U64>(value24, 0));
    store<U32>((frame + 15556u), 0u, load<U32>(value32, 8));
    value24 = frame + 15548u;
    store<U64>(value24, 0, load<U64>(value32, 0));
    store<U8>((frame + 15576u), 0u, U32(load<U8>(value21, 16)));
    store<U64>((frame + 15568u), 0u, load<U64>(value21, 8));
    value15 = frame + 15560u;
    store<U64>(value15, 0, load<U64>(value21, 0));
    store<U32>((frame + 15588u), 0u, load<U32>(value12, 8));
    value6 = frame + 15580u;
    store<U64>(value6, 0, load<U64>(value12, 0));
    store<U64>(value12, 0, 0ull);
    store<U32>(value12, 8, 0u);
    value47 = load<U64>(value30, 8);
    value48 = load<U64>(value30, 0);
    store<F32>((frame + 15608u), 0u, load<F32>(frame, 13528));
    store<U64>((frame + 15600u), 0u, value47);
    value26 = frame + 15592u;
    store<U64>(value26, 0, value48);
    value21 = frame + 15612u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U64>((frame + 15620u), 0u, load<U64>(value20, 8));
    store<U8>((frame + 15628u), 0u, U32(load<U8>(value20, 16)));
    value12 = frame + 15632u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U32>((frame + 15640u), 0u, load<U32>(value11, 8));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    value47 = load<U64>(value25, 8);
    value48 = load<U64>(value25, 0);
    store<F32>((frame + 15660u), 0u, load<F32>(frame, 13580));
    store<U64>((frame + 15652u), 0u, value47);
    value25 = frame + 15644u;
    store<U64>(value25, 0, value48);
    store<U32>((frame + 15664u), 0u, load<U32>(frame, 13584));
    store<U32>(frame, 13584, 0u);
    value11 = frame + 15668u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>((frame + 15676u), 0u, load<U64>(value10, 8));
    store<U64>((frame + 15684u), 0u, load<U64>(value10, 16));
    store<U64>((frame + 15689u), 0u, load<U64>(value10, 21));
    store<U32>((frame + 15700u), 0u, load<U32>(frame, 13620));
    store<U32>((frame + 15704u), 0u, load<U32>(frame, 13624));
    store<U32>((frame + 15708u), 0u, load<U32>(frame, 13628));
    store<U32>(frame, 13620, 0u);
    store<U32>(frame, 13624, 0u);
    store<U32>(frame, 13628, 0u);
    store<U16>((frame + 15728u), 0u, U32(load<U16>(value18, 16)));
    store<U64>((frame + 15720u), 0u, load<U64>(value18, 8));
    value20 = frame + 15712u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U32>((frame + 15736u), 0u, load<U32>(frame, 13656));
    store<U8>((frame + 15756u), 0u, U32(load<U8>(value17, 16)));
    store<U64>((frame + 15748u), 0u, load<U64>(value17, 8));
    value18 = frame + 15740u;
    store<U64>(value18, 0, load<U64>(value17, 0));
    store<U32>((frame + 15768u), 0u, load<U32>(value7, 8));
    value10 = frame + 15760u;
    store<U64>(value10, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 15780u), 0u, load<U64>(value29, 8));
    value30 = frame + 15772u;
    store<U64>(value30, 0, load<U64>(value29, 0));
    store<U8>((frame + 15792u), 0u, U32(load<U8>(frame, 13712)));
    store<U8>((frame + 15808u), 0u, U32(load<U8>(frame, 13728)));
    value29 = recordwriters367((frame + 15816u), value34);
    store<U32>(value29, 0, 4428252u);
    store<U16>((frame + 16444u), 0u, U32(load<U16>(frame, 14364)));
    value32 = frame + 16448u;
    store<U64>(value32, 0, load<U64>(value38, 0));
    store<U64>((frame + 16453u), 0u, load<U64>(value38, 5));
    store<U16>((frame + 16468u), 0u, U32(load<U16>(frame, 14388)));
    store<U32>((frame + 16472u), 0u, load<U32>(frame, 14392));
    value17 = frame + 16476u;
    store<U64>(value17, 0, load<U64>(value19, 0));
    store<U64>((frame + 16484u), 0u, load<U64>(value19, 8));
    store<U8>((frame + 16492u), 0u, U32(load<U8>(value19, 16)));
    store<U32>((frame + 16504u), 0u, load<U32>(value9, 8));
    value7 = frame + 16496u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    value47 = load<U64>(value23, 8);
    value48 = load<U64>(value23, 0);
    store<U32>((frame + 16528u), 0u, load<U32>(frame, 14448));
    value9 = frame + 16508u;
    store<U64>(value9, 0, value48);
    store<U64>((frame + 16516u), 0u, value47);
    copydest20 = copymemory((frame + 16532u), copydest18, 108u);
    store<U32>((frame + 16644u), 0u, load<U32>(frame, 14564));
    copydest21 = copymemory((frame + 16648u), copydest19, 148u);
    store<U32>(arg1, 16, load<U32>(frame, 14728));
    store<U64>(arg1, 40, load<U64>(value16, 0));
    store<U64>(arg1, 48, load<U64>(value16, 8));
    store<U8>(arg1, 56, U32(load<U8>(value16, 16)));
    store<U32>(arg1, 68, load<U32>(value8, 8));
    store<U64>(arg1, 60, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>(arg1, 80, load<U64>(value37, 8));
    store<U64>(arg1, 72, load<U64>(value37, 0));
    store<U32>(arg1, 104, load<U32>(frame, 14816));
    store<U32>((recordwriters367((arg1 + 112u), value36)), 0u, 4428252u);
    store<U16>(arg1, 740, U32(load<U16>(frame, 15452)));
    store<U64>(arg1, 744, load<U64>(value4, 0));
    store<U64>(arg1, 752, load<U64>(value4, 8));
    store<U64>(arg1, 760, load<U64>(value4, 16));
    store<U32>(arg1, 768, load<U32>(value4, 24));
    store<U8>(arg1, 772, U32(load<U8>(frame, 15484)));
    value4 = arg1 + 776u;
    arg2 = load<U32>(frame, 15488);
    store<U32>(value4, 0, arg2);
    value8 = load<U32>(frame, 15496);
    store<U32>(arg1, 784, value8);
    value3 = load<U32>(frame, 15492);
    store<U32>(arg1, 780, value3);
    if (value8) {
        store<U32>(value8, 4, value4);
        value3 = load<U32>(arg1, 780);
    }
    if (value3) {
        store<U32>(value3, 8, value4);
    }
    if (!arg2) goto done89;
    if (value13 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value4);
    }
    if (load<U32>(arg2, 8) != value13) goto done89;
    store<U32>(arg2, 8, value4);
done89:;
    store<U32>(frame, 15496, 0u);
    store<U64>(frame, 15488, 0ull);
    store<U8>(arg1, 804, U32(load<U8>(value14, 16)));
    store<U64>(arg1, 796, load<U64>(value14, 8));
    store<U64>(arg1, 788, load<U64>(value14, 0));
    store<U32>(arg1, 816, load<U32>(value5, 8));
    store<U64>(arg1, 808, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>(arg1, 828, load<U64>(value22, 8));
    store<U64>(arg1, 820, load<U64>(value22, 0));
    store<U32>(arg1, 844, load<U32>(value24, 8));
    store<U64>(arg1, 836, load<U64>(value24, 0));
    store<U8>(arg1, 864, U32(load<U8>(value15, 16)));
    store<U64>(arg1, 856, load<U64>(value15, 8));
    store<U64>(arg1, 848, load<U64>(value15, 0));
    store<U32>(arg1, 876, load<U32>(value6, 8));
    store<U64>(arg1, 868, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>(arg1, 888, load<U64>(value26, 8));
    store<U64>(arg1, 880, load<U64>(value26, 0));
    store<F32>(arg1, 896, load<F32>(frame, 15608));
    store<U8>(arg1, 916, U32(load<U8>(value21, 16)));
    store<U64>(arg1, 908, load<U64>(value21, 8));
    store<U64>(arg1, 900, load<U64>(value21, 0));
    store<U32>(arg1, 928, load<U32>(value12, 8));
    store<U64>(arg1, 920, load<U64>(value12, 0));
    store<U64>(value12, 0, 0ull);
    store<U32>(value12, 8, 0u);
    store<U64>(arg1, 940, load<U64>(value25, 8));
    store<U64>(arg1, 932, load<U64>(value25, 0));
    store<F32>(arg1, 948, load<F32>(frame, 15660));
    arg2 = load<U32>(frame, 15664);
    store<U32>(frame, 15664, 0u);
    store<U32>(arg1, 952, arg2);
    store<U64>(arg1, 956, load<U64>(value11, 0));
    store<U64>(arg1, 964, load<U64>(value11, 8));
    store<U64>(arg1, 972, load<U64>(value11, 16));
    store<U64>(arg1, 977, load<U64>(value11, 21));
    store<U32>(arg1, 988, load<U32>(frame, 15700));
    store<U32>(arg1, 992, load<U32>(frame, 15704));
    store<U32>(arg1, 996, load<U32>(frame, 15708));
    store<U32>(frame, 15708, 0u);
    store<U64>(frame, 15700, 0ull);
    store<U16>(arg1, 1016, U32(load<U16>(value20, 16)));
    store<U64>(arg1, 1008, load<U64>(value20, 8));
    store<U64>(arg1, 1000, load<U64>(value20, 0));
    store<U32>((arg1 + 1024u), 0u, load<U32>(frame, 15736));
    store<U8>((arg1 + 1044u), 0u, U32(load<U8>(value18, 16)));
    store<U64>((arg1 + 1036u), 0u, load<U64>(value18, 8));
    store<U64>((arg1 + 1028u), 0u, load<U64>(value18, 0));
    store<U32>((arg1 + 1056u), 0u, load<U32>(value10, 8));
    store<U64>((arg1 + 1048u), 0u, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((arg1 + 1068u), 0u, load<U64>(value30, 8));
    store<U64>((arg1 + 1060u), 0u, load<U64>(value30, 0));
    store<U8>((arg1 + 1080u), 0u, U32(load<U8>(frame, 15792)));
    store<U8>((arg1 + 1096u), 0u, U32(load<U8>(frame, 15808)));
    store<U32>((recordwriters367((arg1 + 1104u), value29)), 0u, 4428252u);
    store<U16>((arg1 + 1732u), 0u, U32(load<U16>(frame, 16444)));
    store<U64>((arg1 + 1736u), 0u, load<U64>(value32, 0));
    store<U64>((arg1 + 1741u), 0u, load<U64>(value32, 5));
    store<U16>((arg1 + 1756u), 0u, U32(load<U16>(frame, 16468)));
    store<U32>((arg1 + 1760u), 0u, load<U32>(frame, 16472));
    store<U64>((arg1 + 1764u), 0u, load<U64>(value17, 0));
    store<U64>((arg1 + 1772u), 0u, load<U64>(value17, 8));
    store<U8>((arg1 + 1780u), 0u, U32(load<U8>(value17, 16)));
    store<U32>((arg1 + 1792u), 0u, load<U32>(value7, 8));
    store<U64>((arg1 + 1784u), 0u, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((arg1 + 1804u), 0u, load<U64>(value9, 8));
    store<U64>((arg1 + 1796u), 0u, load<U64>(value9, 0));
    store<U32>((arg1 + 1816u), 0u, load<U32>(frame, 16528));
    word0 = copymemory((arg1 + 1820u), copydest20, 108u);
    store<U32>((arg1 + 1932u), 0u, load<U32>(frame, 16644));
    word0 = copymemory((arg1 + 1936u), copydest21, 148u);
    word0 = owners370(value29);
    textview{frame, 15760}.release();
    word0 = indirect384(value46);
    textview{frame, 14772}.release();
    textview{frame, 14416}.release();
    word0 = owners370(value34);
    textview{frame, 13680}.release();
    word0 = indirect384(value45);
    textview{frame, 12692}.release();
    textview{frame, 12320}.release();
    word0 = owners370(value27);
    textview{frame, 11584}.release();
    word0 = indirect384(value44);
    textview{frame, 10596}.release();
    textview{frame, 10240}.release();
    word0 = owners370(value28);
    textview{frame, 9504}.release();
    word0 = indirect384((frame + 8560u));
    textview{frame, 8516}.release();
    textview{frame, 8168}.release();
    word0 = owners370(value31);
    textview{frame, 7432}.release();
    word0 = indirect384((frame + 6488u));
    textview{frame, 6444}.release();
    textview{frame, 6088}.release();
    word0 = owners370(value33);
    textview{frame, 5352}.release();
    word0 = indirect384(value43);
    textview{frame, 1392}.release();
    word0 = owners370(value41);
    word0 = owners370(value40);
    textview{frame, 4360}.release();
    word0 = indirect384(value42);
    word0 = indirect384((frame + 2480u));
    word0 = indirect384((frame + 1552u));
    clientmem::popframe(frame, 16800);
}

// 原函式 759
void owners759(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5) {
    U32 frame = 0, value6 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 framebase;
    U32 word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real3;
    frame = clientmem::pushframe(464);
    store<U8>(frame, 14, 85u);
    store<U8>(frame, 458, 85u);
    store<U16>(frame, 456, 21947u);
    store<U16>(frame, 12, 21947u);
    owners470(arg1, arg2, (frame + 12u), 4.0f, 4.0f, arg3, arg4, arg5, arg5, 1u, 0u);
    store<U8>(frame, 10, 204u);
    store<U8>(frame, 450, 204u);
    store<U16>(frame, 448, 52428u);
    store<U16>(frame, 8, 52428u);
    setfillcolor(arg1, (frame + 8u));
    if (!load<U8>(5435948u, 0)) {
        framebase = clientmem::pushframe(16);
        arg2 = frame + 16u;
        store<U16>(arg2, 404, 0u);
        store<U32>(arg2, 400, 4294967295u);
        store<U16>(arg2, 388, 0u);
        store<U64>(arg2, 260, 274877906944ull);
        store<U8>(arg2, 420, 0u);
        store<U8>(arg2, 408, 0u);
        store<U64>(arg2, 392, 4ull);
        store<U8>(arg2, 406, 0u);
        store<U32>(arg2, 376, (arg2 + 312u));
        value8 = arg2 + 300u;
        store<U32>(value8, 0, (arg2 + 268u));
        store<U64>(arg2, 380, 137438953472ull);
        store<U64>(arg2, 304, 274877906944ull);
        store<U8>(arg2, 424, 0u);
        store<U8>(arg2, 416, 0u);
        store<U32>(arg2, 256, arg2);
        store<U64>(framebase, 0, 13763000464448684032ull);
        store<U32>(arg2, 400, 0u);
        value9 = arg2 + 256u;
        browserhooks395(value9, framebase);
        store<U8>(framebase, 15, 0u);
        browserhooks380(value8, (framebase + 15u));
        if (((U32(load<U8>(arg2, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg2, 404, 0u);
        }
        store<U32>(arg2, 392, 4u);
        if (load<U8>(arg2, 416)) {
            value6 = load<U32>(arg2, 408);
            if (!value6) goto done5;
            value10 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value10 - 1u));
            if (value10 != 1u) goto done5;
            indirect371((value6 + 4u));
            freeblock(value6);
        done5:;
            store<U8>(arg2, 416, 0u);
        }
        if (load<U8>(arg2, 424)) {
            value6 = load<U32>(arg2, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        store<U64>(framebase, 0, 4539628425446424576ull);
        recordwriters387(arg2);
        browserhooks395(value9, framebase);
        store<U8>(framebase, 15, 1u);
        browserhooks380(value8, (framebase + 15u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        if (load<U8>(arg2, 416)) {
            value6 = load<U32>(arg2, 408);
            if (!value6) goto done9;
            value8 = load<U32>(value6, 0);
            store<U32>(value6, 0, (value8 - 1u));
            if (value8 != 1u) goto done9;
            indirect371((value6 + 4u));
            freeblock(value6);
        done9:;
            store<U8>(arg2, 416, 0u);
        }
        if (load<U8>(arg2, 424)) {
            value6 = load<U32>(arg2, 420);
            if (value6 != 4294967295u) {
                releasepathid(value6);
                store<U32>(arg2, 420, 4294967295u);
            }
            store<U8>(arg2, 424, 0u);
        }
        clientmem::popframe(framebase, 16);
        browserhooks403(5435520u, arg2, 0.30000001192092896f, 1u, 1u, 1.0f);
        owners443(arg2);
        store<U8>(5435948u, 0, 1u);
    }
    store<U64>(frame, 32, load<U64>(arg1, 16));
    store<U64>(frame, 24, load<U64>(arg1, 8));
    store<U64>(frame, 16, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value12 = load<F32>(arg1, 16);
    value11 = load<F32>(arg1, 0);
    arg5 = arg5 * 0.5f;
    value13 = arg5 + arg3;
    arg4 = arg5 + arg4;
    arg3 = load<F32>(arg1, 8);
    value14 = value12 + ((value11 * value13) + (arg4 * arg3));
    value15 = value14 * 0.0f;
    value12 = value12 * 0.0f;
    value16 = value12 + (value11 + (arg3 * 0.0f));
    arg3 = value12 + ((value11 * 0.0f) + arg3);
    value11 = arg3 * 0.0f;
    store<F32>(arg1, 0, (value15 + ((value16 * arg5) + value11)));
    value12 = value16 * 0.0f;
    store<F32>(arg1, 8, (value15 + (value12 + (arg5 * arg3))));
    store<F32>(arg1, 16, (value14 + (value12 + value11)));
    value11 = load<F32>(arg1, 20);
    arg3 = load<F32>(arg1, 4);
    real3 = arg4;
    arg4 = load<F32>(arg1, 12);
    value12 = value11 + ((arg3 * value13) + (real3 * arg4));
    value13 = value12 * 0.0f;
    value11 = value11 * 0.0f;
    value14 = value11 + (arg3 + (arg4 * 0.0f));
    arg3 = value11 + ((arg3 * 0.0f) + arg4);
    arg4 = arg3 * 0.0f;
    store<F32>(arg1, 4, (value13 + ((value14 * arg5) + arg4)));
    value11 = value14 * 0.0f;
    store<F32>(arg1, 12, (value13 + (value11 + (arg5 * arg3))));
    store<F32>(arg1, 20, (value12 + (value11 + arg4)));
    arg2 = owners382(5435520u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5435908u, 0)));
    }
    store<U8>(arg1, 48, 1u);
    arg3 = load<F32>(arg1, 20);
    arg4 = load<F32>(arg1, 4);
    arg5 = arg4 * 0.0f;
    value11 = load<F32>(arg1, 12);
    value12 = value11 * 0.0f;
    store<F32>(arg1, 20, (arg3 + (arg5 + value12)));
    value13 = load<F32>(arg1, 16);
    value14 = load<F32>(arg1, 0);
    value15 = value14 * 0.0f;
    value16 = load<F32>(arg1, 8);
    value17 = value16 * 0.0f;
    store<F32>(arg1, 16, (value13 + (value15 + value17)));
    arg3 = arg3 * 0.0f;
    store<F32>(arg1, 12, (arg3 + (arg5 + value11)));
    arg5 = value13 * 0.0f;
    store<F32>(arg1, 8, (arg5 + (value15 + value16)));
    store<F32>(arg1, 4, (arg3 + (value12 - arg4)));
    store<F32>(arg1, 0, (arg5 + (value17 - value14)));
    arg2 = owners382(5435520u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5435908u, 0)));
    }
    store<U64>(arg1, 0, load<U64>(frame, 16));
    store<U64>(arg1, 16, load<U64>(frame, 32));
    store<U64>(arg1, 8, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 464);
}

// 原函式 760
U32 owners760(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0;
    store<U32>(arg3, 0, 0u);
    value3 = recordwriters2275(arg1, arg2, 0u, 0u);
    word0 = value3;
    if (S32(word0) >= 0) {
        value6 = allocblock(((value3 << 2) | 1u));
        word0 = value6;
        if (!word0) {
            return 4294967295u;
        }
        value9 = recordwriters2275(arg1, arg2, value6, value3);
        if (S32(value9) < 0) {
            freeblock(value6);
            return value9;
        }
        if (!value9) {
            value3 = 0u;
            goto done6;
        }
        value10 = 65535u;
        arg1 = 0u;
        do {
            value4 = load<U32>((value6 + (value11 << 2)), 0u);
            word0 = ((value4 & 255u) + U32(load<U16>(((U32(S32(value4) >> (8 & 31)) << 1) + 275344u), 0u))) << 1;
            value12 = U32(load<U16>((word0 + 192912u), 0u)) * 24u;
            arg2 = U32(load<S16>((value12 + 25010u), 0u));
            if (!value5) goto done10;
            if (S32(arg2) <= S32(U32(S32((value10 << 16)) >> (16 & 31)))) goto done10;
            value3 = load<U32>(value5, 0);
            word0 = value3;
            if ((word0 - 4352u) > 18u) goto done11;
            if ((value4 - 4449u) > 20u) goto done11;
            store<U32>(value5, 0, ((((value3 * 21u) + value4) * 28u) - 2639516u));
            word0 = 0u;
            goto done9;
        done11:;
            value7 = value3 - 44032u;
            value13 = urem((value7 & 65535u), 28u);
            if (value7 > 11171u) goto done12;
            if (value13) goto done12;
            value7 = value4 - 4519u;
            if (value7 > 27u) goto done12;
            store<U32>(value5, 0, (value3 + value7));
            word0 = 0u;
            goto done9;
        done12:;
            if (!arg1) {
                word0 = (U32(load<U16>(((U32(S32(value3) >> (8 & 31)) << 1) + 275344u), 0u)) + (value3 & 255u)) << 1;
                arg1 = (U32(load<U16>((word0 + 192912u), 0u)) * 24u) + 25008u;
            }
            value7 = load<S16>(arg1, 18);
            if (S32(value7) < 0) goto done10;
            value3 = load<S16>((value12 + 25026u), 0u);
            word0 = value3;
            if (S32(word0) > (-2)) goto done10;
            value12 = value3 & 65535u;
            value3 = value12 & 16383u;
            word0 = value3;
            value7 = value7 & 65535u;
            value13 = value7 << 1;
            value14 = load<U16>((value13 + 14112u), 0u);
            if (word0 < value14) goto done10;
            if (value3 > U32(load<U16>((value13 + 14114u), 0u))) goto done10;
            value7 = (((value3 + value7) - value14) + 2u) << 1;
            value3 = U32(load<U16>((value7 + 14112u), 0u));
            if (value12 & 16384u) {
                value3 = U32(load<U16>((value7 + 14114u), 0u)) | (value3 << 16);
            }
            if (S32(value3) <= 0) goto done10;
            word0 = ((U32(load<U16>((((value3 >> 7) & 33554430u) + 275344u), 0u)) + (value3 & 255u)) << 1) + 192912u;
            word0 = (U32(load<U16>(word0, 0)) * 24u) + 25028u;
            if ((U32(load<U8>(word0, 0)) & 2u)) goto done10;
            store<U32>(value5, 0, value3);
            word0 = 0u;
            goto done9;
        done10:;
            value3 = value6 + (value8 << 2);
            store<U32>(value3, 0, value4);
            value4 = S32((value10 << 16)) >> (16 & 31);
            value10 = U32(arg2 ? U32(U32(S32(arg2) > S32(value4)) ? arg2 : value4) : 4294967295u);
            value5 = arg2 ? value5 : value3;
            ++value8;
            word0 = arg2 ? arg1 : 0u;
        done9:;
            arg1 = word0;
            ++value11;
            word0 = value11;
        } while (word0 != value9);
        value3 = 0u;
        if (S32(value8) < 0) goto done2;
        if (!value8) goto done6;
        arg1 = 0u;
        do {
            value5 = 0u;
            arg2 = load<U32>((value6 + (arg1 << 2)), 0u);
            word0 = arg2;
            if (S32(word0) < 0) goto done16;
            value4 = value3 + value6;
            if (arg2 <= 127u) {
                store<U8>(value4, 0, arg2);
                value5 = 1u;
                goto done16;
            }
            if (arg2 <= 2047u) {
                store<U8>(value4, 1, ((arg2 & 63u) | 128u));
                store<U8>(value4, 0, ((arg2 >> 6) + 4294967232u));
                value5 = 2u;
                goto done16;
            }
            if (arg2 <= 65535u) {
                store<U8>(value4, 2, ((arg2 & 63u) | 128u));
                store<U8>(value4, 0, ((arg2 >> 12) - 32u));
                store<U8>(value4, 1, (((arg2 >> 6) & 63u) | 128u));
                value5 = 3u;
                goto done16;
            }
            if (arg2 > 1114111u) goto done16;
            store<U8>(value4, 3, ((arg2 & 63u) | 128u));
            store<U8>(value4, 0, ((arg2 >> 18) - 16u));
            store<U8>(value4, 2, (((arg2 >> 6) & 63u) | 128u));
            store<U8>(value4, 1, (((arg2 >> 12) & 63u) | 128u));
            value5 = 4u;
        done16:;
            value3 = value3 + value5;
            ++arg1;
            word0 = arg1;
        } while (word0 != value8);
    done6:;
        store<U8>((value3 + value6), 0u, 0u);
        arg1 = owners778(value6, (value3 + 1u));
        store<U32>(arg3, 0, (arg1 ? arg1 : value6));
    }
    return value3;
done2:;
    freeblock(value6);
    return value8;
}

// 原函式 768
void owners768(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(32);
    value6 = arg2 + 408u;
    if (!load<U8>(arg2, 416)) {
        owners471((frame + 24u), arg2, 0u);
        if (!load<U8>(arg2, 416)) goto done3;
        value4 = load<U32>(value6, 0);
        if (!value4) goto done3;
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value5 - 1u));
        if (value5 != 1u) goto done3;
        indirect371((value4 + 4u));
        freeblock(value4);
    done3:;
        value4 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg2, 408, value4);
        value4 = U32(load<U16>(frame, 28));
        store<U8>(arg2, 416, 1u);
        store<U16>(arg2, 412, value4);
    }
    value4 = arg3 + 408u;
    if (!load<U8>(arg3, 416)) {
        owners471((frame + 24u), arg3, 0u);
        if (!load<U8>(arg3, 416)) goto done5;
        arg2 = load<U32>(value4, 0);
        if (!arg2) goto done5;
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value5 - 1u));
        if (value5 != 1u) goto done5;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done5:;
        arg2 = load<U32>(frame, 24);
        store<U32>(frame, 24, 0u);
        store<U32>(arg3, 408, arg2);
        arg2 = U32(load<U16>(frame, 28));
        store<U8>(arg3, 416, 1u);
        store<U16>(arg3, 412, arg2);
    }
    indirect1122((frame + 8u), value6, value4, 0u);
    if (load<U8>(frame, 16)) {
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        value4 = recordwriters731(arg1, (frame + 8u));
        if (load<U8>(arg1, 416)) {
            if ((frame - 400u) == arg1) goto done9;
            arg3 = load<U32>(frame, 8);
            if (arg3) {
                store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
            }
            arg2 = load<U32>(arg1, 408);
            store<U32>(arg1, 408, arg3);
            if (!arg2) goto done9;
            arg1 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done9;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done9:;
            store<U16>(value4, 412, U32(load<U16>(frame, 12)));
            goto done7;
        }
        arg2 = load<U32>(frame, 8);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(arg1, 408, arg2);
        store<U16>(value4, 412, U32(load<U16>(frame, 12)));
        store<U8>(arg1, 416, 1u);
    done7:;
        if (!load<U8>(frame, 16)) goto done12;
        arg1 = load<U32>(frame, 8);
        if (!arg1) goto done12;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done12;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done12:;
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks436(388432u, 0u);
    __builtin_trap();
    __builtin_unreachable();
}

#include "functions.hpp"
#include "flatset.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 5272
U32 owners5272(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4559292u);
    store<U32>(input, 652, 0u);
    freeblock(load<U32>(input, 660));
    word0 = owners370((input + 16u));
    return input;
}

// 原函式 5276
void owners5276(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4559324u);
    word0 = owners370((input + 472u));
    if (!load<U8>(input, 440)) goto done2;
    value1 = load<U32>(input, 436);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 436, 4294967295u);
done2:;
    if (!load<U8>(input, 432)) goto done3;
    value1 = load<U32>(input, 424);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 400)) & 1u)) goto done4;
    value1 = load<U32>(input, 392);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 324)) & 1u)) goto done5;
    value1 = load<U32>(input, 316);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 280)) & 1u)) goto done6;
    value1 = load<U32>(input, 272);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
    freeblock(input);
}

// 原函式 5277
U32 owners5277(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 0, 4559324u);
    word0 = owners370((input + 472u));
    if (!load<U8>(input, 440)) goto done2;
    value1 = load<U32>(input, 436);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 436, 4294967295u);
done2:;
    if (!load<U8>(input, 432)) goto done3;
    value1 = load<U32>(input, 424);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 400)) & 1u)) goto done4;
    value1 = load<U32>(input, 392);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 324)) & 1u)) goto done5;
    value1 = load<U32>(input, 316);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 280)) & 1u)) goto done6;
    value1 = load<U32>(input, 272);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    store<U32>(input, 4, 0u);
    freeblock(load<U32>(input, 12));
    return input;
}

// 原函式 5278
void owners5278(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    U32 copydest;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    do {
        arg1 = arg2 + (value6 * 3u);
        owners493(arg1, value2);
        arg1 = U32(load<U8>(arg1, 2));
        value3 = 0u;
        do {
            value4 = arg1 > 127u;
            store<U8>(((frame + 8u) + value3), 0u, ((arg1 & 127u) | (value4 << 7)));
            ++value3;
            arg1 = arg1 >> 7;
        } while (value4);
        if (load<U32>(value2, 0)) {
            store<U32>(value2, 0, 0u);
        }
        arg1 = load<U32>(value2, 8);
        word0 = arg1;
        value7 = load<U32>(value2, 4);
        value8 = value7 + value3;
        if (word0 >= value8) {
            arg1 = load<U32>(value2, 12);
            goto done5;
        }
        arg1 = arg1 ? (arg1 << 1) : 64u;
        do {
            value4 = arg1;
            arg1 = value4 << 1;
        } while (value4 < value8);
        value9 = load<U32>(value2, 12);
        arg1 = allocblock(value4);
        copydest = copymemory(arg1, value9, value7);
        freeblock(value9);
        store<U32>(value2, 12, copydest);
        store<U32>(value2, 8, value4);
    done5:;
        word0 = copymemory((arg1 + value7), (frame + 8u), value3);
        store<U32>(value2, 4, value8);
        ++value6;
        word0 = value6;
    } while (word0 != 10u);
    clientmem::popframe(frame, 16);
}

// 原函式 5279
void owners5279(U32 input) {
    textview{6371120u}.release();
}

// 原函式 5281
void owners5281(U32 input) {
    textview{6376880u}.release();
}

// 原函式 5292
void owners5292(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4553848u);
    word0 = indirect384((input + 32u));
    freeblock(input);
}

// 原函式 5299
void owners5299(U32 input) {
    store<U32>(input, 0, 4521488u);
    indirect1231((input + 4u));
    freeblock(input);
}

// 原函式 5305
void owners5305(U32 input) {
    store<U32>(5704708u, 0, 0u);
    freeblock(load<U32>(5704716u, 0));
    if (load<U8>(5704704u, 0)) {
        store<U32>(5704692u, 0, 0u);
        freeblock(load<U32>(5704700u, 0));
    }
    if (load<U32>(5704656u, 0)) {
        indirect2342(load<U32>(5704648u, 0));
    }
    store<U32>(5704652u, 0, 4521472u);
    store<U32>(5704648u, 0, 4521472u);
    store<U32>(5704656u, 0, 0u);
}

// 原函式 5309
U32 owners5309(U32 input) {
    U32 value1 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 allocatedblock;
    U32 worldbase2;
    U32 value7 = 0, value8 = 0, value9 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock2;
    U32 value13 = 0, word0;
    U32 worldbase3;
    F64 time_ms;
    frame = clientmem::pushframe(32);
    if (load<U8>(input, 88)) goto done2;
    value1 = load<U16>(input, 24);
    store<U16>(frame, 14, value1);
    store<U16>(frame, 24, value1);
    if (!(indirect2343(input, (frame + 14u)))) goto done2;
    if (load<U8>(input, 88)) {
        store<U8>(input, 88, 0u);
    }
    value1 = input + 64u;
    store<U64>(value1, 0, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    value7 = 1u;
    time_ms = clockms();
    store<U8>(input, 88, 1u);
    store<U16>(input, 80, 0u);
    store<F64>(input, 72, time_ms);
    word0 = input;
    input = load<U16>(input, 24);
    store<U16>(word0, 64, input);
    store<U16>(frame, 16, input);
    worldactive2 = U32(load<U8>(clientmem::worldactive, 0));
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    input = allocblock(64u);
    store<U32>(allocatedblock, 24, input);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(input, 0, 59u);
    store<U32>(allocatedblock, 16, 1u);
    value11 = allocatedblock + 12u;
    owners493((frame + 16u), value11);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value12 = load<U32>(worldbase2, 1428);
    store<U32>(worldbase2, 1428, (value12 + 1u));
    input = load<U32>(worldbase2, 1420);
    word0 = input;
    value13 = load<U32>(worldbase2, 1416);
    value8 = value13 + 1u;
    if (word0 < value8) {
        input = input ? (input << 1) : 4u;
        do {
            value1 = input;
            input = value1 << 1;
        } while (value1 < value8);
        worldbase3 = worldactive2 ? clientmem::worldbase : 0u;
        value9 = load<U32>(worldbase3, 1424);
        allocatedblock2 = allocblock((value1 << 4));
        if (load<U32>(worldbase2, 1416)) {
            do {
                input = value6 << 4;
                value5 = allocatedblock2 + input;
                input = input + value9;
                store<U32>(value5, 0, load<U32>(input, 0));
                store<U32>(value5, 4, load<U32>(input, 4));
                store<U32>(value5, 8, load<U32>(input, 8));
                store<U64>(input, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(input, 12)));
                indirect534(input);
                ++value6;
                word0 = value6;
            } while (word0 < load<U32>(worldbase2, 1416));
        }
        freeblock(value9);
        store<U32>(worldbase2, 1420, value1);
        store<U32>(worldbase3, 1424, allocatedblock2);
    }
    input = load<U32>(worldbase2, 1424) + (value13 << 4);
    store<U32>(input, 4, value11);
    store<U32>(input, 0, value12);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, allocatedblock);
    store<U32>(worldbase2, 1416, value8);
done2:;
    clientmem::popframe(frame, 32);
    return value7;
}

// 原函式 5324
void owners5324(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2, word3;
    U64 wide1;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 4);
    value3 = load<U32>(arg1, 4);
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    reservetext(arg2, (value3 + 4u));
    word0 = value2;
    word1 = appendcstring(arg2, 402522u);
    word2 = load<U32>(arg1, 0);
    word3 = load<U32>(arg1, 4);
    word1 = appendtextbytes(word1, word2, word3);
    arg1 = appendcstring(word1, 402451u);
    word1 = load<U32>(arg1, 4);
    value2 = load<U8>(arg1, 11);
    word2 = value2;
    value2 = S32(S8(value2)) < 0;
    wide1 = (U64((value2 ? word1 : word2))) << (32ull & 63);
    word2 = load<U32>(arg1, 0);
    browserhooks1062(word0, (wide1 | (U64((value2 ? word2 : arg1)))));
    textview{arg1}.release();
    clientmem::popframe(arg2, 16);
}

// 原函式 5330
void owners5330(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 4);
    value3 = load<U32>(arg1, 4);
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    reservetext(arg2, (value3 + 4u));
    word0 = appendcstring(arg2, 402522u);
    word1 = load<U32>(arg1, 0);
    word2 = load<U32>(arg1, 4);
    word0 = appendtextbytes(word0, word1, word2);
    arg1 = appendcstring(word0, 402451u);
    word0 = load<U32>(value2, 0) + 8u;
    word1 = load<U32>(arg1, 0);
    value2 = load<U8>(arg1, 11);
    value3 = S32(S8(value2)) < 0;
    word2 = load<U32>(arg1, 4);
    word0 = indirect412(word0, (value3 ? word1 : arg1), (value3 ? word2 : value2));
    textview{arg1}.release();
    clientmem::popframe(arg2, 16);
}

// 原函式 5331
void owners5331(U32 input) {
    if (load<U32>(5442268u, 0)) {
        freeblock(load<U32>(5442256u, 0));
        store<U64>(5442260u, 0, 0ull);
        store<U32>(5442256u, 0, 4432064u);
        store<U32>(5442276u, 0, 0u);
        store<U32>(5442268u, 0, 0u);
    }
}

// 原函式 5332
void owners5332(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, 0u);
    freeblock(load<U32>(arg2, 12));
}

// 原函式 5333
void owners5333(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, frame = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 copydest;
    U32 allocatedblock;
    U32 word1;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(arg2, 0);
    arg2 = load<U32>(arg1, 4);
    store<U8>(5650721u, 0, 0u);
    if (U32(load<U8>(5650720u, 0)) != 1u) goto done2;
    arg1 = U32(load<U8>(clientmem::worldactive, 0));
    if (!value6) goto done4;
    if (!(arg1 & 1u)) goto done4;
    if (!(load<U32>(5650724u, 0) == arg2)) {
    done4:;
        store<U8>(5650720u, 0, 0u);
        if (arg1 & 1u) {
            store<U8>(load<U32>(5441732u, 0), 24900u, 0u);
        }
        owners1535();
        goto done2;
    }
    arg1 = 0u;
    store<U64>((load<U32>(5441732u, 0) + 24904u), 0u, 0ull);
    word0 = load<U32>(value6, 0);
    arg2 = load<U8>(value6, 11);
    value3 = S32(S8(arg2)) < 0;
    value7 = value3 ? word0 : value6;
    word0 = load<U32>(value6, 4);
    value2 = value3 ? word0 : arg2;
    word0 = value2;
    if (!word0) {
        arg2 = 0u;
        goto done7;
    }
    value4 = value2 + value7;
    arg2 = value7;
    do {
        value3 = arg1 + 1u;
        if (!load<U8>(arg2, 0)) {
            value2 = 64u;
            do {
                arg2 = value2;
                value2 = arg2 << 1;
            } while (arg1 >= arg2);
            value4 = allocblock(arg2);
            freeblock(0u);
            word0 = copymemory(value4, value7, value3);
            goto done6;
        }
        arg1 = value3;
        ++arg2;
        word0 = arg2;
    } while (word0 != value4);
    arg2 = 64u;
    do {
        arg1 = arg2;
        arg2 = arg1 << 1;
    } while (arg1 < value2);
    arg2 = allocblock(arg1);
    freeblock(0u);
done7:;
    value7 = copymemory(arg2, value7, value2);
    value3 = value2 + 1u;
    word0 = value3;
    if (word0 <= arg1) {
        arg2 = arg1;
        value4 = value7;
        goto done13;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value3);
    value4 = allocblock(arg2);
    word0 = copymemory(value4, value7, value2);
    freeblock(value7);
done13:;
    store<U8>((value2 + value4), 0u, 0u);
done6:;
    arg1 = load<U32>(value6, 16);
    value2 = 0u;
    do {
        value7 = arg1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((arg1 & 127u) | (value7 << 7)));
        ++value2;
        arg1 = arg1 >> 7;
    } while (value7);
    value8 = value2 + value3;
    word0 = value8;
    if (word0 <= arg2) {
        value7 = value4;
        goto done17;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value8);
    value7 = allocblock(arg2);
    word0 = copymemory(value7, value4, value3);
    freeblock(value4);
done17:;
    word0 = copymemory((value3 + value7), (frame + 8u), value2);
    value3 = load<U32>(value6, 24);
    value2 = load<U32>(value6, 16);
    value5 = value2 + value8;
    word0 = value5;
    if (word0 <= arg2) {
        value4 = value7;
        goto done20;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value5);
    value4 = allocblock(arg2);
    word0 = copymemory(value4, value7, value8);
    freeblock(value7);
done20:;
    word0 = copymemory((value4 + value8), value3, value2);
    arg1 = load<U32>(value6, 32);
    value2 = 0u;
    do {
        value7 = arg1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((arg1 & 127u) | (value7 << 7)));
        ++value2;
        arg1 = arg1 >> 7;
    } while (value7);
    value8 = value2 + value5;
    word0 = value8;
    if (word0 <= arg2) {
        value3 = value4;
        goto done24;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value8);
    value3 = allocblock(arg2);
    word0 = copymemory(value3, value4, value5);
    freeblock(value4);
done24:;
    word0 = copymemory((value3 + value5), (frame + 8u), value2);
    value4 = load<U32>(value6, 40);
    value2 = load<U32>(value6, 32);
    value5 = value2 + value8;
    word0 = value5;
    if (word0 <= arg2) {
        value7 = value3;
        goto done27;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value5);
    value7 = allocblock(arg2);
    word0 = copymemory(value7, value3, value8);
    freeblock(value3);
done27:;
    word0 = copymemory((value7 + value8), value4, value2);
    value2 = 0u;
    word0 = load<U32>(value6, 44);
    arg1 = load<U8>(value6, 55);
    value3 = S32(S8(arg1)) < 0;
    value8 = value3 ? word0 : (value6 + 44u);
    word0 = load<U32>(value6, 48);
    value4 = value3 ? word0 : arg1;
    if (value4) {
        value3 = value4 + value8;
        arg1 = value8;
        do {
            ++value2;
            if (!load<U8>(arg1, 0)) {
                value4 = value2 + value5;
                word0 = value4;
                if (word0 <= arg2) {
                    word0 = copymemory((value5 + value7), value8, value2);
                    goto done30;
                }
                arg1 = arg2 ? (arg2 << 1) : 64u;
                do {
                    arg2 = arg1;
                    arg1 = arg2 << 1;
                } while (arg2 < value4);
                word0 = allocblock(arg2);
                arg1 = copymemory(word0, value7, value5);
                freeblock(value7);
                word0 = copymemory((arg1 + value5), value8, value2);
                value7 = arg1;
                goto done30;
            }
            ++arg1;
            word0 = arg1;
        } while (word0 != value3);
    }
    value2 = value4 + value5;
    word0 = value2;
    if (word0 <= arg2) {
        value3 = value7;
        goto done36;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value2);
    value3 = allocblock(arg2);
    word0 = copymemory(value3, value7, value5);
    freeblock(value7);
done36:;
    word0 = copymemory((value3 + value5), value8, value4);
    value4 = value2 + 1u;
    word0 = value4;
    if (word0 <= arg2) {
        value7 = value3;
        goto done39;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value4);
    value7 = allocblock(arg2);
    word0 = copymemory(value7, value3, value2);
    freeblock(value3);
done39:;
    store<U8>((value2 + value7), 0u, 0u);
done30:;
    arg1 = load<U32>(value6, 60);
    value2 = 0u;
    do {
        value3 = arg1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((arg1 & 127u) | (value3 << 7)));
        ++value2;
        arg1 = arg1 >> 7;
    } while (value3);
    value8 = value2 + value4;
    word0 = value8;
    if (word0 <= arg2) {
        value3 = value7;
        goto done43;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value8);
    value3 = allocblock(arg2);
    word0 = copymemory(value3, value7, value4);
    freeblock(value7);
done43:;
    word0 = copymemory((value3 + value4), (frame + 8u), value2);
    value2 = load<U32>(value6, 68);
    value5 = load<U32>(value6, 60);
    value4 = value5 + value8;
    word0 = value4;
    if (word0 <= arg2) {
        value7 = value3;
        goto done46;
    }
    arg2 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg1 = arg2;
        arg2 = arg1 << 1;
    } while (arg1 < value4);
    value7 = allocblock(arg1);
    word0 = copymemory(value7, value3, value8);
    freeblock(value3);
done46:;
    word0 = copymemory((value7 + value8), value2, value5);
    arg1 = 0u;
    value5 = newblock(28u);
    store<U32>(value5, 12, 0u);
    store<U32>(value5, 0, 4429636u);
    store<U64>(value5, 4, 0ull);
    value8 = allocblock(64u);
    store<U32>(value5, 24, value8);
    store<U32>(value5, 20, 64u);
    store<U8>(value8, 0, 57u);
    store<U32>(value5, 16, 1u);
    arg2 = value4;
    do {
        value2 = arg1;
        value3 = arg2 > 127u;
        store<U8>((value2 + (frame + 8u)), 0u, ((arg2 & 127u) | (value3 << 7)));
        ++arg1;
        arg2 = arg2 >> 7;
    } while (value3);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
    }
    value3 = value2 + 2u;
    if (value2 < 63u) {
        value2 = value8;
        goto done51;
    }
    value2 = 128u;
    do {
        arg2 = value2;
        value2 = arg2 << 1;
    } while (arg2 < value3);
    value2 = allocblock(arg2);
    store<U8>(value2, 0, U32(load<U8>(value8, 0)));
    freeblock(value8);
    store<U32>(value5, 24, value2);
    store<U32>(value5, 20, arg2);
done51:;
    word0 = copymemory((value2 + 1u), (frame + 8u), arg1);
    store<U32>(value5, 16, value3);
    if (value4) {
        value10 = value4 + value7;
        value4 = value7;
        do {
            value11 = U32(load<U8>(value4, 0));
            if (load<U32>(value5, 12)) {
                store<U32>(value5, 12, 0u);
            }
            arg1 = load<U32>(value5, 20);
            word0 = arg1;
            arg2 = value3 + 1u;
            word1 = arg2;
            if (word0 >= word1) {
                arg1 = load<U32>(value5, 24);
                goto done57;
            }
            arg1 = arg1 ? (arg1 << 1) : 64u;
            do {
                value2 = arg1;
                arg1 = value2 << 1;
            } while (arg2 > value2);
            value8 = load<U32>(value5, 24);
            arg1 = allocblock(value2);
            copydest = copymemory(arg1, value8, value3);
            freeblock(value8);
            store<U32>(value5, 24, copydest);
            store<U32>(value5, 20, value2);
        done57:;
            store<U8>((arg1 + value3), 0u, value11);
            store<U32>(value5, 16, arg2);
            value3 = arg2;
            ++value4;
            word0 = value4;
        } while (word0 != value10);
    }
    value11 = load<U32>(5441764u, 0);
    store<U32>(5441764u, 0, (value11 + 1u));
    arg1 = load<U32>(5441756u, 0);
    word0 = arg1;
    value12 = load<U32>(5441752u, 0);
    value2 = value12 + 1u;
    word1 = value2;
    if (word0 < word1) {
        arg2 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg2;
            arg2 = arg1 << 1;
        } while (arg1 < value2);
        value3 = 0u;
        value8 = load<U32>(5441760u, 0);
        allocatedblock = allocblock((arg1 << 4));
        if (load<U32>(5441752u, 0)) {
            do {
                arg2 = value3 << 4;
                value4 = allocatedblock + arg2;
                arg2 = arg2 + value8;
                store<U32>(value4, 0, load<U32>(arg2, 0));
                store<U32>(value4, 4, load<U32>(arg2, 4));
                store<U32>(value4, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value4, 12, U32(load<U8>(arg2, 12)));
                indirect534(arg2);
                ++value3;
                word0 = value3;
            } while (word0 < load<U32>(5441752u, 0));
        }
        freeblock(value8);
        store<U32>(5441760u, 0, allocatedblock);
        store<U32>(5441756u, 0, arg1);
    }
    arg1 = load<U32>(5441760u, 0) + (value12 << 4);
    store<U32>(arg1, 4, (value5 + 12u));
    store<U32>(arg1, 0, value11);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, value5);
    store<U32>(5441752u, 0, value2);
    if (load<U8>(5650716u, 0)) {
        store<U32>(5650704u, 0, 0u);
        freeblock(load<U32>(5650712u, 0));
        textview{5650688u}.release();
        store<U32>(5650676u, 0, 0u);
        freeblock(load<U32>(5650684u, 0));
        store<U32>(5650660u, 0, 0u);
        freeblock(load<U32>(5650668u, 0));
        textview{5650644u}.release();
        store<U8>(5650716u, 0, 0u);
    }
    if (S32(load<S8>(value6, 11)) >= 0) {
        store<U64>(5650644u, 0, load<U64>(value6, 0));
        store<U32>(5650652u, 0, load<U32>(value6, 8));
        goto done67;
    }
    word1 = load<U32>(value6, 0);
    initterminatedtext(5650644u, word1, load<U32>(value6, 4));
done67:;
    arg1 = load<U32>(value6, 12);
    store<U64>(5650660u, 0, 0ull);
    store<U32>(5650656u, 0, arg1);
    store<U32>(5650668u, 0, 0u);
    arg1 = 0u;
    value3 = load<U32>(value6, 16);
    if (value3) {
        arg1 = 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value3);
        arg1 = allocblock(arg2);
        store<U32>(5650668u, 0, arg1);
        store<U32>(5650664u, 0, arg2);
    }
    store<U32>(5650660u, 0, value3);
    value2 = load<U32>(value6, 16);
    word0 = value2;
    if (!word0) goto done71;
    value4 = load<U32>(value6, 24);
    value3 = 0u;
    arg2 = 0u;
    if ((value2 - 1u) >= 3u) {
        value8 = value2 & 4294967292u;
        do {
            store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
            value5 = arg2 | 1u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            value5 = arg2 | 2u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            value5 = arg2 | 3u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value8);
    }
    value2 = value2 & 3u;
    word0 = value2;
    if (!word0) goto done71;
    do {
        store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
        ++arg2;
        ++value3;
        word0 = value3;
    } while (word0 != value2);
done71:;
    arg1 = load<U32>(value6, 28);
    store<U64>(5650676u, 0, 0ull);
    store<U32>(5650672u, 0, arg1);
    store<U32>(5650684u, 0, 0u);
    arg1 = 0u;
    value3 = load<U32>(value6, 32);
    if (value3) {
        arg1 = 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value3);
        arg1 = allocblock(arg2);
        store<U32>(5650684u, 0, arg1);
        store<U32>(5650680u, 0, arg2);
    }
    store<U32>(5650676u, 0, value3);
    value2 = load<U32>(value6, 32);
    word0 = value2;
    if (!word0) goto done77;
    value4 = load<U32>(value6, 40);
    value3 = 0u;
    arg2 = 0u;
    if ((value2 - 1u) >= 3u) {
        value8 = value2 & 4294967292u;
        do {
            store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
            value5 = arg2 | 1u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            value5 = arg2 | 2u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            value5 = arg2 | 3u;
            store<U8>((arg1 + value5), 0u, U32(load<U8>((value4 + value5), 0u)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value8);
    }
    value2 = value2 & 3u;
    word0 = value2;
    if (!word0) goto done77;
    do {
        store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
        ++arg2;
        ++value3;
        word0 = value3;
    } while (word0 != value2);
done77:;
    if (S32(load<S8>(value6, 55)) >= 0) {
        store<U64>(5650688u, 0, load<U64>(value6, 44));
        store<U32>(5650696u, 0, load<U32>(value6, 52));
        goto done81;
    }
    word1 = load<U32>(value6, 44);
    initterminatedtext(5650688u, word1, load<U32>(value6, 48));
done81:;
    arg1 = load<U32>(value6, 56);
    store<U64>(5650704u, 0, 0ull);
    store<U32>(5650700u, 0, arg1);
    store<U32>(5650712u, 0, 0u);
    arg1 = 0u;
    value3 = load<U32>(value6, 60);
    if (value3) {
        arg1 = 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value3);
        arg1 = allocblock(arg2);
        store<U32>(5650712u, 0, arg1);
        store<U32>(5650708u, 0, arg2);
    }
    store<U32>(5650704u, 0, value3);
    value2 = load<U32>(value6, 60);
    word0 = value2;
    if (!word0) goto done85;
    value4 = load<U32>(value6, 68);
    value3 = 0u;
    arg2 = 0u;
    if ((value2 - 1u) >= 3u) {
        value8 = value2 & 4294967292u;
        do {
            store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
            value6 = arg2 | 1u;
            store<U8>((arg1 + value6), 0u, U32(load<U8>((value4 + value6), 0u)));
            value6 = arg2 | 2u;
            store<U8>((arg1 + value6), 0u, U32(load<U8>((value4 + value6), 0u)));
            value6 = arg2 | 3u;
            store<U8>((arg1 + value6), 0u, U32(load<U8>((value4 + value6), 0u)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value8);
    }
    value2 = value2 & 3u;
    word0 = value2;
    if (!word0) goto done85;
    do {
        store<U8>((arg1 + arg2), 0u, U32(load<U8>((arg2 + value4), 0u)));
        ++arg2;
        ++value3;
        word0 = value3;
    } while (word0 != value2);
done85:;
    store<U8>(5650716u, 0, 1u);
    freeblock(value7);
    freeblock(0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5335
U32 owners5335(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557500u);
    return allocatedblock;
}

// 原函式 5336
void owners5336(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 allocatedblock;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 copydest;
    U32 allocatedblock2;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(arg2, 0);
    arg1 = load<U32>(arg1, 4);
    store<U8>(5650721u, 0, 0u);
    if (U32(load<U8>(5650720u, 0)) != 2u) goto done2;
    store<U8>(5650720u, 0, 0u);
    if (!value7) goto done2;
    if (!(U32(load<U8>(clientmem::worldactive, 0)) & 1u)) goto done2;
    if (load<U32>(5650724u, 0) != arg1) goto done2;
    arg1 = 0u;
    store<U64>((load<U32>(5441732u, 0) + 24904u), 0u, 0ull);
    arg2 = load<U32>(value7, 4);
    do {
        value4 = arg1;
        value3 = arg2 > 127u;
        store<U8>((value4 + (frame + 8u)), 0u, ((arg2 & 127u) | (value3 << 7)));
        ++arg1;
        arg2 = arg2 >> 7;
    } while (value3);
    value2 = 64u;
    do {
        arg2 = value2;
        value2 = arg2 << 1;
    } while (arg2 <= value4);
    value2 = 0u;
    allocatedblock = allocblock(arg2);
    freeblock(0u);
    value4 = copymemory(allocatedblock, (frame + 8u), arg1);
    value5 = load<U32>(value7, 12);
    value9 = load<U32>(value7, 4);
    value6 = value9 + arg1;
    word0 = value6;
    if (word0 <= arg2) {
        value3 = value4;
        goto done5;
    }
    do {
        arg2 = arg2 << 1;
        word0 = arg2;
    } while (word0 < value6);
    value3 = allocblock(arg2);
    word0 = copymemory(value3, value4, arg1);
    freeblock(value4);
done5:;
    word0 = copymemory((arg1 + value3), value5, value9);
    arg1 = load<U32>(value7, 32);
    arg1 = (arg1 << 1) ^ U32(S32(arg1) >> (31 & 31));
    do {
        value4 = arg1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((arg1 & 127u) | (value4 << 7)));
        ++value2;
        arg1 = arg1 >> 7;
    } while (value4);
    value5 = value2 + value6;
    word0 = value5;
    if (word0 <= arg2) {
        value4 = value3;
        goto done9;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value5);
    value4 = allocblock(arg2);
    word0 = copymemory(value4, value3, value6);
    freeblock(value3);
done9:;
    word0 = copymemory((value4 + value6), (frame + 8u), value2);
    arg1 = load<U32>(value7, 20);
    value2 = 0u;
    do {
        value3 = arg1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((arg1 & 127u) | (value3 << 7)));
        ++value2;
        arg1 = arg1 >> 7;
    } while (value3);
    value6 = value2 + value5;
    word0 = value6;
    if (word0 <= arg2) {
        value3 = value4;
        goto done13;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value6);
    value3 = allocblock(arg2);
    word0 = copymemory(value3, value4, value5);
    freeblock(value4);
done13:;
    word0 = copymemory((value3 + value5), (frame + 8u), value2);
    value2 = load<U32>(value7, 28);
    value9 = load<U32>(value7, 20);
    value5 = value9 + value6;
    word0 = value5;
    if (word0 <= arg2) {
        value4 = value3;
        goto done16;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value5);
    value4 = allocblock(arg2);
    word0 = copymemory(value4, value3, value6);
    freeblock(value3);
done16:;
    word0 = copymemory((value4 + value6), value2, value9);
    value2 = 0u;
    word0 = load<U32>(value7, 36);
    arg1 = load<U8>(value7, 47);
    value3 = S32(S8(arg1)) < 0;
    value6 = value3 ? word0 : (value7 + 36u);
    word0 = load<U32>(value7, 40);
    value3 = value3 ? word0 : arg1;
    if (value3) {
        value7 = value3 + value6;
        arg1 = value6;
        do {
            ++value2;
            if (!load<U8>(arg1, 0)) {
                value3 = value2 + value5;
                word0 = value3;
                if (word0 <= arg2) {
                    word0 = copymemory((value4 + value5), value6, value2);
                    goto done19;
                }
                arg2 = arg2 ? (arg2 << 1) : 64u;
                do {
                    arg1 = arg2;
                    arg2 = arg1 << 1;
                } while (arg1 < value3);
                word0 = allocblock(arg1);
                arg1 = copymemory(word0, value4, value5);
                freeblock(value4);
                word0 = copymemory((arg1 + value5), value6, value2);
                value4 = arg1;
                goto done19;
            }
            ++arg1;
            word0 = arg1;
        } while (word0 != value7);
    }
    value2 = value3 + value5;
    word0 = value2;
    if (word0 <= arg2) {
        arg1 = value4;
        goto done25;
    }
    arg1 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value2);
    arg1 = allocblock(arg2);
    word0 = copymemory(arg1, value4, value5);
    freeblock(value4);
done25:;
    word0 = copymemory((arg1 + value5), value6, value3);
    value3 = value2 + 1u;
    word0 = value3;
    if (word0 <= arg2) {
        value4 = arg1;
        goto done28;
    }
    arg2 = arg2 ? (arg2 << 1) : 64u;
    do {
        value4 = arg2;
        arg2 = value4 << 1;
    } while (value3 > value4);
    value4 = allocblock(value4);
    word0 = copymemory(value4, arg1, value2);
    freeblock(arg1);
done28:;
    store<U8>((value2 + value4), 0u, 0u);
done19:;
    arg1 = 0u;
    value5 = newblock(28u);
    store<U32>(value5, 12, 0u);
    store<U32>(value5, 0, 4429636u);
    store<U64>(value5, 4, 0ull);
    value6 = allocblock(64u);
    store<U32>(value5, 24, value6);
    store<U32>(value5, 20, 64u);
    store<U8>(value6, 0, 1u);
    store<U32>(value5, 16, 1u);
    arg2 = value3;
    do {
        value2 = arg1;
        value7 = arg2 > 127u;
        store<U8>((value2 + (frame + 8u)), 0u, ((arg2 & 127u) | (value7 << 7)));
        ++arg1;
        arg2 = arg2 >> 7;
    } while (value7);
    arg2 = value2 + 2u;
    if (value2 < 63u) {
        value2 = value6;
        goto done32;
    }
    value2 = 128u;
    do {
        value7 = value2;
        value2 = value7 << 1;
    } while (arg2 > value7);
    value2 = allocblock(value7);
    store<U8>(value2, 0, U32(load<U8>(value6, 0)));
    freeblock(value6);
    store<U32>(value5, 24, value2);
    store<U32>(value5, 20, value7);
done32:;
    word0 = copymemory((value2 + 1u), (frame + 8u), arg1);
    store<U32>(value5, 16, arg2);
    if (value3) {
        value9 = value3 + value4;
        value3 = value4;
        do {
            value10 = U32(load<U8>(value3, 0));
            if (load<U32>(value5, 12)) {
                store<U32>(value5, 12, 0u);
            }
            arg1 = load<U32>(value5, 20);
            word0 = arg1;
            value2 = arg2 + 1u;
            word1 = value2;
            if (word0 >= word1) {
                arg1 = load<U32>(value5, 24);
                goto done38;
            }
            arg1 = arg1 ? (arg1 << 1) : 64u;
            do {
                value6 = arg1;
                arg1 = value6 << 1;
            } while (value2 > value6);
            value7 = load<U32>(value5, 24);
            arg1 = allocblock(value6);
            copydest = copymemory(arg1, value7, arg2);
            freeblock(value7);
            store<U32>(value5, 24, copydest);
            store<U32>(value5, 20, value6);
        done38:;
            store<U8>((arg1 + arg2), 0u, value10);
            store<U32>(value5, 16, value2);
            arg2 = value2;
            ++value3;
            word0 = value3;
        } while (word0 != value9);
    }
    value10 = load<U32>(5441764u, 0);
    store<U32>(5441764u, 0, (value10 + 1u));
    arg1 = load<U32>(5441756u, 0);
    word0 = arg1;
    value11 = load<U32>(5441752u, 0);
    value6 = value11 + 1u;
    if (word0 < value6) {
        arg2 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg2;
            arg2 = arg1 << 1;
        } while (arg1 < value6);
        arg2 = 0u;
        value7 = load<U32>(5441760u, 0);
        allocatedblock2 = allocblock((arg1 << 4));
        if (load<U32>(5441752u, 0)) {
            do {
                value3 = arg2 << 4;
                value2 = allocatedblock2 + value3;
                value3 = value3 + value7;
                store<U32>(value2, 0, load<U32>(value3, 0));
                store<U32>(value2, 4, load<U32>(value3, 4));
                store<U32>(value2, 8, load<U32>(value3, 8));
                store<U64>(value3, 4, 0ull);
                store<U8>(value2, 12, U32(load<U8>(value3, 12)));
                indirect534(value3);
                ++arg2;
                word0 = arg2;
            } while (word0 < load<U32>(5441752u, 0));
        }
        freeblock(value7);
        store<U32>(5441760u, 0, allocatedblock2);
        store<U32>(5441756u, 0, arg1);
    }
    arg1 = load<U32>(5441760u, 0) + (value11 << 4);
    store<U32>(arg1, 4, (value5 + 12u));
    store<U32>(arg1, 0, value10);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, value5);
    store<U32>(5441752u, 0, value6);
    freeblock(value4);
    freeblock(0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 5338
U32 owners5338(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4557536u);
    return allocatedblock;
}

// 原函式 5343
void owners5343(U32 input) {
    store<U32>(4643584u, 0, 0u);
    freeblock(load<U32>(4643588u, 0));
}

// 原函式 5344
void owners5344(U32 input) {
    U32 word0;
    store<U32>(5217620u, 0, 4423792u);
    if (load<U32>(5217656u, 0)) {
        freeblock(load<U32>(5217644u, 0));
        store<U64>(5217648u, 0, 0ull);
        store<U32>(5217644u, 0, 4429200u);
        store<U32>(5217664u, 0, 0u);
        store<U32>(5217656u, 0, 0u);
    }
    word0 = indirect737(5217620u);
}

// 原函式 5352
void owners5352(U32 input) {
    textview{6257048u}.release();
}

// 原函式 5353
void owners5353(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6257020u, 0)) goto done2;
    input = load<U32>(6257016u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6257016u, 0, 4294967295u);
done2:;
    if (!load<U8>(6257012u, 0)) goto done3;
    input = load<U32>(6257004u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6256980u, 0)) & 1u)) goto done4;
    input = load<U32>(6256972u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6256904u, 0)) & 1u)) goto done5;
    input = load<U32>(6256896u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6256860u, 0)) & 1u)) goto done6;
    input = load<U32>(6256852u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5354
void owners5354(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6256588u, 0)) goto done2;
    input = load<U32>(6256584u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6256584u, 0, 4294967295u);
done2:;
    if (!load<U8>(6256580u, 0)) goto done3;
    input = load<U32>(6256572u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6256548u, 0)) & 1u)) goto done4;
    input = load<U32>(6256540u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6256472u, 0)) & 1u)) goto done5;
    input = load<U32>(6256464u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6256428u, 0)) & 1u)) goto done6;
    input = load<U32>(6256420u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5357
void owners5357(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value2 = load<U32>(6255800u, 0);
    if (value2) {
        value1 = load<U32>(6255788u, 0);
        input = 0u;
        do {
            if (S32(U32(load<S8>((input + value1), 0u))) >= 0) {
                word0 = (load<U32>(6255792u, 0) + (input * 68u)) + 36u;
                word0 = browserhooks398(word0);
                value2 = load<U32>(6255800u, 0);
                value1 = load<U32>(6255788u, 0);
            }
            ++input;
            word0 = input;
        } while (word0 != value2);
        freeblock(value1);
        store<U64>(6255792u, 0, 0ull);
        store<U32>(6255788u, 0, 4429120u);
        store<U32>(6255808u, 0, 0u);
        store<U32>(6255800u, 0, 0u);
    }
}

// 原函式 5359
void owners5359(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6553840u, 0)) goto done2;
    input = load<U32>(6553836u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6553836u, 0, 4294967295u);
done2:;
    if (!load<U8>(6553832u, 0)) goto done3;
    input = load<U32>(6553824u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6553800u, 0)) & 1u)) goto done4;
    input = load<U32>(6553792u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6553724u, 0)) & 1u)) goto done5;
    input = load<U32>(6553716u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6553680u, 0)) & 1u)) goto done6;
    input = load<U32>(6553672u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5364
void owners5364(U32 input) {
    store<U32>(6485088u, 0, 0u);
    freeblock(load<U32>(6485096u, 0));
}

// 原函式 5366
void owners5366(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6554272u, 0)) goto done2;
    input = load<U32>(6554268u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6554268u, 0, 4294967295u);
done2:;
    if (!load<U8>(6554264u, 0)) goto done3;
    input = load<U32>(6554256u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6554232u, 0)) & 1u)) goto done4;
    input = load<U32>(6554224u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6554156u, 0)) & 1u)) goto done5;
    input = load<U32>(6554148u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6554112u, 0)) & 1u)) goto done6;
    input = load<U32>(6554104u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5369
void owners5369(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6555568u, 0)) goto done2;
    input = load<U32>(6555564u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6555564u, 0, 4294967295u);
done2:;
    if (!load<U8>(6555560u, 0)) goto done3;
    input = load<U32>(6555552u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6555528u, 0)) & 1u)) goto done4;
    input = load<U32>(6555520u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6555452u, 0)) & 1u)) goto done5;
    input = load<U32>(6555444u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6555408u, 0)) & 1u)) goto done6;
    input = load<U32>(6555400u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5370
void owners5370(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6555136u, 0)) goto done2;
    input = load<U32>(6555132u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6555132u, 0, 4294967295u);
done2:;
    if (!load<U8>(6555128u, 0)) goto done3;
    input = load<U32>(6555120u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6555096u, 0)) & 1u)) goto done4;
    input = load<U32>(6555088u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6555020u, 0)) & 1u)) goto done5;
    input = load<U32>(6555012u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6554976u, 0)) & 1u)) goto done6;
    input = load<U32>(6554968u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5371
void owners5371(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6554704u, 0)) goto done2;
    input = load<U32>(6554700u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6554700u, 0, 4294967295u);
done2:;
    if (!load<U8>(6554696u, 0)) goto done3;
    input = load<U32>(6554688u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6554664u, 0)) & 1u)) goto done4;
    input = load<U32>(6554656u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6554588u, 0)) & 1u)) goto done5;
    input = load<U32>(6554580u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6554544u, 0)) & 1u)) goto done6;
    input = load<U32>(6554536u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5377
void owners5377(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5447980u, 0)) goto done2;
    input = load<U32>(5447976u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5447976u, 0, 4294967295u);
done2:;
    if (!load<U8>(5447972u, 0)) goto done3;
    input = load<U32>(5447964u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5447940u, 0)) & 1u)) goto done4;
    input = load<U32>(5447932u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5447864u, 0)) & 1u)) goto done5;
    input = load<U32>(5447856u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5447820u, 0)) & 1u)) goto done6;
    input = load<U32>(5447812u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(5447552u, 0)) goto done7;
    input = load<U32>(5447548u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(5447548u, 0, 4294967295u);
done7:;
    if (!load<U8>(5447544u, 0)) goto done8;
    input = load<U32>(5447536u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(5447512u, 0)) & 1u)) goto done9;
    input = load<U32>(5447504u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(5447436u, 0)) & 1u)) goto done10;
    input = load<U32>(5447428u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(5447392u, 0)) & 1u)) goto done11;
    input = load<U32>(5447384u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(5447124u, 0)) goto done12;
    input = load<U32>(5447120u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(5447120u, 0, 4294967295u);
done12:;
    if (!load<U8>(5447116u, 0)) goto done13;
    input = load<U32>(5447108u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(5447084u, 0)) & 1u)) goto done14;
    input = load<U32>(5447076u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(5447008u, 0)) & 1u)) goto done15;
    input = load<U32>(5447000u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(5446964u, 0)) & 1u)) goto done16;
    input = load<U32>(5446956u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!load<U8>(5446696u, 0)) goto done17;
    input = load<U32>(5446692u, 0);
    if (input == 4294967295u) goto done17;
    releasepathid(input);
    store<U32>(5446692u, 0, 4294967295u);
done17:;
    if (!load<U8>(5446688u, 0)) goto done18;
    input = load<U32>(5446680u, 0);
    if (!input) goto done18;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done18;
    indirect371((input + 4u));
    freeblock(input);
done18:;
    if (!(U32(load<U8>(5446656u, 0)) & 1u)) goto done19;
    input = load<U32>(5446648u, 0);
    if (!input) goto done19;
    freeblock(input);
done19:;
    if (!(U32(load<U8>(5446580u, 0)) & 1u)) goto done20;
    input = load<U32>(5446572u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(5446536u, 0)) & 1u)) goto done21;
    input = load<U32>(5446528u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!load<U8>(5446268u, 0)) goto done22;
    input = load<U32>(5446264u, 0);
    if (input == 4294967295u) goto done22;
    releasepathid(input);
    store<U32>(5446264u, 0, 4294967295u);
done22:;
    if (!load<U8>(5446260u, 0)) goto done23;
    input = load<U32>(5446252u, 0);
    if (!input) goto done23;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done23;
    indirect371((input + 4u));
    freeblock(input);
done23:;
    if (!(U32(load<U8>(5446228u, 0)) & 1u)) goto done24;
    input = load<U32>(5446220u, 0);
    if (!input) goto done24;
    freeblock(input);
done24:;
    if (!(U32(load<U8>(5446152u, 0)) & 1u)) goto done25;
    input = load<U32>(5446144u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(5446108u, 0)) & 1u)) goto done26;
    input = load<U32>(5446100u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!load<U8>(5445840u, 0)) goto done27;
    input = load<U32>(5445836u, 0);
    if (input == 4294967295u) goto done27;
    releasepathid(input);
    store<U32>(5445836u, 0, 4294967295u);
done27:;
    if (!load<U8>(5445832u, 0)) goto done28;
    input = load<U32>(5445824u, 0);
    if (!input) goto done28;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done28;
    indirect371((input + 4u));
    freeblock(input);
done28:;
    if (!(U32(load<U8>(5445800u, 0)) & 1u)) goto done29;
    input = load<U32>(5445792u, 0);
    if (!input) goto done29;
    freeblock(input);
done29:;
    if (!(U32(load<U8>(5445724u, 0)) & 1u)) goto done30;
    input = load<U32>(5445716u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(5445680u, 0)) & 1u)) goto done31;
    input = load<U32>(5445672u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
    if (!load<U8>(5445412u, 0)) goto done32;
    input = load<U32>(5445408u, 0);
    if (input == 4294967295u) goto done32;
    releasepathid(input);
    store<U32>(5445408u, 0, 4294967295u);
done32:;
    if (!load<U8>(5445404u, 0)) goto done33;
    input = load<U32>(5445396u, 0);
    if (!input) goto done33;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done33;
    indirect371((input + 4u));
    freeblock(input);
done33:;
    if (!(U32(load<U8>(5445372u, 0)) & 1u)) goto done34;
    input = load<U32>(5445364u, 0);
    if (!input) goto done34;
    freeblock(input);
done34:;
    if (!(U32(load<U8>(5445296u, 0)) & 1u)) goto done35;
    input = load<U32>(5445288u, 0);
    if (!input) goto done35;
    freeblock(input);
done35:;
    if (!(U32(load<U8>(5445252u, 0)) & 1u)) goto done36;
    input = load<U32>(5445244u, 0);
    if (!input) goto done36;
    freeblock(input);
done36:;
    if (!load<U8>(5444984u, 0)) goto done37;
    input = load<U32>(5444980u, 0);
    if (input == 4294967295u) goto done37;
    releasepathid(input);
    store<U32>(5444980u, 0, 4294967295u);
done37:;
    if (!load<U8>(5444976u, 0)) goto done38;
    input = load<U32>(5444968u, 0);
    if (!input) goto done38;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done38;
    indirect371((input + 4u));
    freeblock(input);
done38:;
    if (!(U32(load<U8>(5444944u, 0)) & 1u)) goto done39;
    input = load<U32>(5444936u, 0);
    if (!input) goto done39;
    freeblock(input);
done39:;
    if (!(U32(load<U8>(5444868u, 0)) & 1u)) goto done40;
    input = load<U32>(5444860u, 0);
    if (!input) goto done40;
    freeblock(input);
done40:;
    if (!(U32(load<U8>(5444824u, 0)) & 1u)) goto done41;
    input = load<U32>(5444816u, 0);
    if (!input) goto done41;
    freeblock(input);
done41:;
    if (!load<U8>(5444556u, 0)) goto done42;
    input = load<U32>(5444552u, 0);
    if (input == 4294967295u) goto done42;
    releasepathid(input);
    store<U32>(5444552u, 0, 4294967295u);
done42:;
    if (!load<U8>(5444548u, 0)) goto done43;
    input = load<U32>(5444540u, 0);
    if (!input) goto done43;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done43;
    indirect371((input + 4u));
    freeblock(input);
done43:;
    if (!(U32(load<U8>(5444516u, 0)) & 1u)) goto done44;
    input = load<U32>(5444508u, 0);
    if (!input) goto done44;
    freeblock(input);
done44:;
    if (!(U32(load<U8>(5444440u, 0)) & 1u)) goto done45;
    input = load<U32>(5444432u, 0);
    if (!input) goto done45;
    freeblock(input);
done45:;
    if (!(U32(load<U8>(5444396u, 0)) & 1u)) goto done46;
    input = load<U32>(5444388u, 0);
    if (!input) goto done46;
    freeblock(input);
done46:;
    if (!load<U8>(5444128u, 0)) goto done47;
    input = load<U32>(5444124u, 0);
    if (input == 4294967295u) goto done47;
    releasepathid(input);
    store<U32>(5444124u, 0, 4294967295u);
done47:;
    if (!load<U8>(5444120u, 0)) goto done48;
    input = load<U32>(5444112u, 0);
    if (!input) goto done48;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done48;
    indirect371((input + 4u));
    freeblock(input);
done48:;
    if (!(U32(load<U8>(5444088u, 0)) & 1u)) goto done49;
    input = load<U32>(5444080u, 0);
    if (!input) goto done49;
    freeblock(input);
done49:;
    if (!(U32(load<U8>(5444012u, 0)) & 1u)) goto done50;
    input = load<U32>(5444004u, 0);
    if (!input) goto done50;
    freeblock(input);
done50:;
    if (!(U32(load<U8>(5443968u, 0)) & 1u)) goto done51;
    input = load<U32>(5443960u, 0);
    if (!input) goto done51;
    freeblock(input);
done51:;
    if (!load<U8>(5443700u, 0)) goto done52;
    input = load<U32>(5443696u, 0);
    if (input == 4294967295u) goto done52;
    releasepathid(input);
    store<U32>(5443696u, 0, 4294967295u);
done52:;
    if (!load<U8>(5443692u, 0)) goto done53;
    input = load<U32>(5443684u, 0);
    if (!input) goto done53;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done53;
    indirect371((input + 4u));
    freeblock(input);
done53:;
    if (!(U32(load<U8>(5443660u, 0)) & 1u)) goto done54;
    input = load<U32>(5443652u, 0);
    if (!input) goto done54;
    freeblock(input);
done54:;
    if (!(U32(load<U8>(5443584u, 0)) & 1u)) goto done55;
    input = load<U32>(5443576u, 0);
    if (!input) goto done55;
    freeblock(input);
done55:;
    if (!(U32(load<U8>(5443540u, 0)) & 1u)) goto done56;
    input = load<U32>(5443532u, 0);
    if (!input) goto done56;
    freeblock(input);
done56:;
}

// 原函式 5378
void owners5378(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5443268u, 0)) goto done2;
    input = load<U32>(5443264u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5443264u, 0, 4294967295u);
done2:;
    if (!load<U8>(5443260u, 0)) goto done3;
    input = load<U32>(5443252u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5443228u, 0)) & 1u)) goto done4;
    input = load<U32>(5443220u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5443152u, 0)) & 1u)) goto done5;
    input = load<U32>(5443144u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5443108u, 0)) & 1u)) goto done6;
    input = load<U32>(5443100u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5380
void owners5380(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5442708u, 0)) goto done2;
    input = load<U32>(5442704u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5442704u, 0, 4294967295u);
done2:;
    if (!load<U8>(5442700u, 0)) goto done3;
    input = load<U32>(5442692u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5442668u, 0)) & 1u)) goto done4;
    input = load<U32>(5442660u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5442592u, 0)) & 1u)) goto done5;
    input = load<U32>(5442584u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5442548u, 0)) & 1u)) goto done6;
    input = load<U32>(5442540u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5383
void owners5383(U32 input) {
    store<U32>(6485072u, 0, 0u);
    freeblock(load<U32>(6485080u, 0));
}

// 原函式 5391
U32 owners5391(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4556332u);
    return input;
}

// 原函式 5394
U32 owners5394(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4556368u);
    return allocatedblock;
}

// 原函式 5399
U32 owners5399(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4556404u);
    return allocatedblock;
}

// 原函式 5403
U32 owners5403(U32 input) {
    const U32 allocatedblock = newblock(12u);
    store<U32>(allocatedblock, 0, 4556440u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    return allocatedblock;
}

// 原函式 5408
void owners5408(U32 input) {
    store<U32>(6485056u, 0, 0u);
    freeblock(load<U32>(6485064u, 0));
}

// 原函式 5409
U32 owners5409(U32 input) {
    const U32 allocatedblock = newblock(16u);
    store<U32>(allocatedblock, 0, 4556488u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    store<U32>(allocatedblock, 12, load<U32>(input, 12));
    return allocatedblock;
}

// 原函式 5417
void owners5417(U32 input) {
    U32 value1 = 0, word0;
    input = 5990352u;
    do {
        value1 = input - 12u;
        if (S32(U32(load<S8>((input - 1u), 0u))) < 0) {
            freeblock(load<U32>(value1, 0));
        }
        input = value1;
        word0 = input;
    } while (word0 != 5989584u);
}

// 原函式 5419
void owners5419(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5214428u, 0)) goto done2;
    input = load<U32>(5214424u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5214424u, 0, 4294967295u);
done2:;
    if (!load<U8>(5214420u, 0)) goto done3;
    input = load<U32>(5214412u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5214388u, 0)) & 1u)) goto done4;
    input = load<U32>(5214380u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5214312u, 0)) & 1u)) goto done5;
    input = load<U32>(5214304u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5214268u, 0)) & 1u)) goto done6;
    input = load<U32>(5214260u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5420
void owners5420(U32 input) {
    if (load<U32>(4655552u, 0)) {
        freeblock(load<U32>(4655540u, 0));
        store<U64>(4655544u, 0, 0ull);
        store<U32>(4655540u, 0, 4428496u);
        store<U32>(4655560u, 0, 0u);
        store<U32>(4655552u, 0, 0u);
    }
    if (load<U32>(4655528u, 0)) {
        freeblock(load<U32>(4655516u, 0));
        store<U64>(4655520u, 0, 0ull);
        store<U32>(4655516u, 0, 4428480u);
        store<U32>(4655536u, 0, 0u);
        store<U32>(4655528u, 0, 0u);
    }
}

// 原函式 5421
void owners5421(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5213996u, 0)) goto done2;
    input = load<U32>(5213992u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5213992u, 0, 4294967295u);
done2:;
    if (!load<U8>(5213988u, 0)) goto done3;
    input = load<U32>(5213980u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5213956u, 0)) & 1u)) goto done4;
    input = load<U32>(5213948u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5213880u, 0)) & 1u)) goto done5;
    input = load<U32>(5213872u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5213836u, 0)) & 1u)) goto done6;
    input = load<U32>(5213828u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5422
void owners5422(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5213564u, 0)) goto done2;
    input = load<U32>(5213560u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5213560u, 0, 4294967295u);
done2:;
    if (!load<U8>(5213556u, 0)) goto done3;
    input = load<U32>(5213548u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5213524u, 0)) & 1u)) goto done4;
    input = load<U32>(5213516u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5213448u, 0)) & 1u)) goto done5;
    input = load<U32>(5213440u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5213404u, 0)) & 1u)) goto done6;
    input = load<U32>(5213396u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5424
void owners5424(U32 input) {
    store<U32>(5213068u, 0, 0u);
    freeblock(load<U32>(5213076u, 0));
}

// 原函式 5426
void owners5426(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5323692u, 0)) goto done2;
    input = load<U32>(5323688u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5323688u, 0, 4294967295u);
done2:;
    if (!load<U8>(5323684u, 0)) goto done3;
    input = load<U32>(5323676u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5323652u, 0)) & 1u)) goto done4;
    input = load<U32>(5323644u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5323576u, 0)) & 1u)) goto done5;
    input = load<U32>(5323568u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5323532u, 0)) & 1u)) goto done6;
    input = load<U32>(5323524u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5427
void owners5427(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5323260u, 0)) goto done2;
    input = load<U32>(5323256u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5323256u, 0, 4294967295u);
done2:;
    if (!load<U8>(5323252u, 0)) goto done3;
    input = load<U32>(5323244u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5323220u, 0)) & 1u)) goto done4;
    input = load<U32>(5323212u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5323144u, 0)) & 1u)) goto done5;
    input = load<U32>(5323136u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5323100u, 0)) & 1u)) goto done6;
    input = load<U32>(5323092u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5428
void owners5428(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5322828u, 0)) goto done2;
    input = load<U32>(5322824u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5322824u, 0, 4294967295u);
done2:;
    if (!load<U8>(5322820u, 0)) goto done3;
    input = load<U32>(5322812u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5322788u, 0)) & 1u)) goto done4;
    input = load<U32>(5322780u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5322712u, 0)) & 1u)) goto done5;
    input = load<U32>(5322704u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5322668u, 0)) & 1u)) goto done6;
    input = load<U32>(5322660u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5433
void owners5433(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5336604u, 0)) goto done2;
    input = load<U32>(5336600u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5336600u, 0, 4294967295u);
done2:;
    if (!load<U8>(5336596u, 0)) goto done3;
    input = load<U32>(5336588u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5336564u, 0)) & 1u)) goto done4;
    input = load<U32>(5336556u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5336488u, 0)) & 1u)) goto done5;
    input = load<U32>(5336480u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5336444u, 0)) & 1u)) goto done6;
    input = load<U32>(5336436u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5434
void owners5434(U32 input) {
    textview{5336148u}.release();
}

// 原函式 5435
void owners5435(U32 input) {
    textview{5336096u}.release();
}

// 原函式 5436
void owners5436(U32 input) {
    textview{5336044u}.release();
}

// 原函式 5437
void owners5437(U32 input) {
    store<U32>(5315584u, 0, 0u);
    freeblock(load<U32>(5315592u, 0));
}

// 原函式 5440
U32 owners5440() {
    U32 value0 = 0;
    const U32 allocatedblock = newblock(184u);
    value0 = fillmemory(allocatedblock, 0u, 136u);
    store<U64>(value0, 108, 0ull);
    store<U32>(value0, 0, 4427856u);
    store<U64>(value0, 116, 0ull);
    store<U64>(value0, 124, 0ull);
    store<U8>(value0, 132, 0u);
    store<U64>(value0, 136, 0ull);
    store<U64>(value0, 144, 0ull);
    store<U64>(value0, 152, 0ull);
    store<U64>(value0, 160, 0ull);
    store<U64>(value0, 168, 0ull);
    store<F64>(value0, 176, clockms());
    return value0;
}

// 原函式 5445
void owners5445(U32 input) {
    store<U32>(input, 0, 4557276u);
    browserhooks785((input + 8u));
    freeblock(input);
}

// 原函式 5449
void owners5449(U32 input) {
    U32 word0;
    input = 6553248u;
    do {
        if (S32(U32(load<S8>((input - 41u), 0u))) < 0) {
            freeblock((load<U32>((input - 52u), 0u)));
        }
        input = input - 72u;
        word0 = input;
    } while (word0 != 6492048u);
}

// 原函式 5452
U32 owners5452(U32 input) {
    const U32 allocatedblock = newblock(40u);
    store<U32>(allocatedblock, 0, 4557304u);
    store<U64>(allocatedblock, 8, load<U64>(input, 8));
    store<U64>(allocatedblock, 16, load<U64>(input, 16));
    store<U64>(allocatedblock, 24, load<U64>(input, 24));
    store<U64>(allocatedblock, 32, load<U64>(input, 32));
    return allocatedblock;
}

// 原函式 5456
void owners5456(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    arg2 = clientmem::pushframe(32);
    value3 = U32(load<U8>(arg3, 0));
    store<U32>(arg2, 0, 3u);
    arg3 = newblock(12u);
    store<U8>(arg3, 2, 0u);
    store<U16>(arg3, 0, 29296u);
    store<U8>(arg3, 11, 2u);
    store<U32>(arg2, 8, arg3);
    if (value3 > 9u) {
        arg3 = 1u;
        word0 = 418247u;
        goto done2;
    }
    value3 = value3 << 2;
    arg3 = load<U32>((value3 + 4559492u), 0u);
    word0 = load<U32>((value3 + 4559452u), 0u);
done2:;
    value3 = word0;
    store<U32>(arg2, 16, 3u);
    const U32 allocatedblock = newblock(12u);
    store<U8>(allocatedblock, 11, arg3);
    word0 = arg3;
    arg3 = copymemory(allocatedblock, value3, arg3);
    store<U8>((word0 + arg3), 0u, 0u);
    store<U32>(arg2, 24, arg3);
    browserhooks984(arg1, (U64(arg2) | 8589934592ull));
    word0 = owners420((arg2 + 16u));
    word0 = owners420(arg2);
    clientmem::popframe(arg2, 32);
}

// 原函式 5459
void owners5459(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    arg2 = clientmem::pushframe(32);
    value3 = U32(load<U8>(arg3, 0));
    store<U32>(arg2, 0, 3u);
    arg3 = newblock(12u);
    store<U8>(arg3, 2, 0u);
    store<U16>(arg3, 0, 29293u);
    store<U8>(arg3, 11, 2u);
    store<U32>(arg2, 8, arg3);
    if (value3 > 9u) {
        arg3 = 1u;
        word0 = 418247u;
        goto done2;
    }
    value3 = value3 << 2;
    arg3 = load<U32>((value3 + 4559492u), 0u);
    word0 = load<U32>((value3 + 4559452u), 0u);
done2:;
    value3 = word0;
    store<U32>(arg2, 16, 3u);
    const U32 allocatedblock = newblock(12u);
    store<U8>(allocatedblock, 11, arg3);
    word0 = arg3;
    arg3 = copymemory(allocatedblock, value3, arg3);
    store<U8>((word0 + arg3), 0u, 0u);
    store<U32>(arg2, 24, arg3);
    browserhooks984(arg1, (U64(arg2) | 8589934592ull));
    word0 = owners420((arg2 + 16u));
    word0 = owners420(arg2);
    clientmem::popframe(arg2, 32);
}

// 原函式 5548
void owners5548(U32 arg1, U32 arg2) {
    textview{arg2, 20}.release();
}

// 原函式 5580
void owners5580(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4428312u);
    word0 = owners370((input + 1440u));
    word0 = owners370((input + 784u));
    freeblock(owners370(input));
}

// 原函式 5701
void owners5701(U32 input) {
    U32 value1 = 0, word0;
    input = 0u;
    if (load<U32>(6377648u, 0)) {
        do {
            word0 = load<U32>(6377636u, 0) + input;
            if (S32(load<S8>(word0, 0)) < 0) goto done4;
            value1 = load<U32>(6377640u, 0) + (input * 24u);
            textview{value1, 12}.release();
            textview{value1}.release();
        done4:;
            ++input;
            word0 = input;
        } while (word0 != load<U32>(6377648u, 0));
        freeblock(load<U32>(6377636u, 0));
        store<U32>(6377636u, 0, 4521632u);
        store<U32>(6377640u, 0, 0u);
        store<U32>(6377644u, 0, 0u);
        store<U32>(6377648u, 0, 0u);
        store<U32>(6377652u, 0, 0u);
    }
}

// 原函式 5792
void owners5792(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5448844u, 0)) goto done2;
    input = load<U32>(5448840u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5448840u, 0, 4294967295u);
done2:;
    if (!load<U8>(5448836u, 0)) goto done3;
    input = load<U32>(5448828u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5448804u, 0)) & 1u)) goto done4;
    input = load<U32>(5448796u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5448728u, 0)) & 1u)) goto done5;
    input = load<U32>(5448720u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5448684u, 0)) & 1u)) goto done6;
    input = load<U32>(5448676u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 5845
void owners5845(U32 input) {
    textview{5664972u}.release();
}

// 原函式 5876
void owners5876(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5449716u);
    if (!load<U8>(5449708u, 0)) goto done2;
    input = load<U32>(5449704u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5449704u, 0, 4294967295u);
done2:;
    if (!load<U8>(5449700u, 0)) goto done3;
    input = load<U32>(5449692u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5449668u, 0)) & 1u)) goto done4;
    input = load<U32>(5449660u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5449592u, 0)) & 1u)) goto done5;
    input = load<U32>(5449584u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5449548u, 0)) & 1u)) goto done6;
    input = load<U32>(5449540u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6019
void owners6019(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6492012u, 0)) goto done2;
    input = load<U32>(6492008u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6492008u, 0, 4294967295u);
done2:;
    if (!load<U8>(6492004u, 0)) goto done3;
    input = load<U32>(6491996u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6491972u, 0)) & 1u)) goto done4;
    input = load<U32>(6491964u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6491896u, 0)) & 1u)) goto done5;
    input = load<U32>(6491888u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6491852u, 0)) & 1u)) goto done6;
    input = load<U32>(6491844u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6040
void owners6040(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6491580u, 0)) goto done2;
    input = load<U32>(6491576u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6491576u, 0, 4294967295u);
done2:;
    if (!load<U8>(6491572u, 0)) goto done3;
    input = load<U32>(6491564u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6491540u, 0)) & 1u)) goto done4;
    input = load<U32>(6491532u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6491464u, 0)) & 1u)) goto done5;
    input = load<U32>(6491456u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6491420u, 0)) & 1u)) goto done6;
    input = load<U32>(6491412u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6071
void owners6071(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6491148u, 0)) goto done2;
    input = load<U32>(6491144u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6491144u, 0, 4294967295u);
done2:;
    if (!load<U8>(6491140u, 0)) goto done3;
    input = load<U32>(6491132u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6491108u, 0)) & 1u)) goto done4;
    input = load<U32>(6491100u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6491032u, 0)) & 1u)) goto done5;
    input = load<U32>(6491024u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6490988u, 0)) & 1u)) goto done6;
    input = load<U32>(6490980u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6254
void owners6254(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5454288u);
    if (!load<U8>(5454280u, 0)) goto done2;
    input = load<U32>(5454276u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5454276u, 0, 4294967295u);
done2:;
    if (!load<U8>(5454272u, 0)) goto done3;
    input = load<U32>(5454264u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5454240u, 0)) & 1u)) goto done4;
    input = load<U32>(5454232u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5454164u, 0)) & 1u)) goto done5;
    input = load<U32>(5454156u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5454120u, 0)) & 1u)) goto done6;
    input = load<U32>(5454112u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6276
void owners6276(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5454756u);
    if (!load<U8>(5454748u, 0)) goto done2;
    input = load<U32>(5454744u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5454744u, 0, 4294967295u);
done2:;
    if (!load<U8>(5454740u, 0)) goto done3;
    input = load<U32>(5454732u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5454708u, 0)) & 1u)) goto done4;
    input = load<U32>(5454700u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5454632u, 0)) & 1u)) goto done5;
    input = load<U32>(5454624u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5454588u, 0)) & 1u)) goto done6;
    input = load<U32>(5454580u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6318
void owners6318(U32 input) {
    textview{6370856u}.release();
}

// 原函式 6360
void owners6360(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5453820u);
    if (!load<U8>(5453812u, 0)) goto done2;
    input = load<U32>(5453808u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5453808u, 0, 4294967295u);
done2:;
    if (!load<U8>(5453804u, 0)) goto done3;
    input = load<U32>(5453796u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5453772u, 0)) & 1u)) goto done4;
    input = load<U32>(5453764u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5453696u, 0)) & 1u)) goto done5;
    input = load<U32>(5453688u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5453652u, 0)) & 1u)) goto done6;
    input = load<U32>(5453644u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6422
void owners6422(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5449276u, 0)) goto done2;
    input = load<U32>(5449272u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5449272u, 0, 4294967295u);
done2:;
    if (!load<U8>(5449268u, 0)) goto done3;
    input = load<U32>(5449260u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5449236u, 0)) & 1u)) goto done4;
    input = load<U32>(5449228u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5449160u, 0)) & 1u)) goto done5;
    input = load<U32>(5449152u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5449116u, 0)) & 1u)) goto done6;
    input = load<U32>(5449108u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6535
void owners6535(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5453352u);
    if (!load<U8>(5453344u, 0)) goto done2;
    input = load<U32>(5453340u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5453340u, 0, 4294967295u);
done2:;
    if (!load<U8>(5453336u, 0)) goto done3;
    input = load<U32>(5453328u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5453304u, 0)) & 1u)) goto done4;
    input = load<U32>(5453296u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5453228u, 0)) & 1u)) goto done5;
    input = load<U32>(5453220u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5453184u, 0)) & 1u)) goto done6;
    input = load<U32>(5453176u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 6688
void owners6688(U32 input) {
    textview{5989556u}.release();
}

// 原函式 6739
void owners6739(U32 input) {
    textview{6370624u}.release();
}

// 原函式 6997
void owners6997(U32 input) {
    textview{5310100u}.release();
}

// 原函式 6999
void owners6999(U32 input) {
    textview{5310068u}.release();
}

// 原函式 7001
void owners7001(U32 input) {
    textview{5310084u}.release();
}

// 原函式 7004
void releaseglobaltextset(U32 unused) {
    flatset::releasetext<flatset::globaltext>(unused);
}

// 原函式 7008
void owners7008(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5455648u, 0)) goto done2;
    input = load<U32>(5455644u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5455644u, 0, 4294967295u);
done2:;
    if (!load<U8>(5455640u, 0)) goto done3;
    input = load<U32>(5455632u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5455608u, 0)) & 1u)) goto done4;
    input = load<U32>(5455600u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5455532u, 0)) & 1u)) goto done5;
    input = load<U32>(5455524u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5455488u, 0)) & 1u)) goto done6;
    input = load<U32>(5455480u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7009
void owners7009(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5455216u, 0)) goto done2;
    input = load<U32>(5455212u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5455212u, 0, 4294967295u);
done2:;
    if (!load<U8>(5455208u, 0)) goto done3;
    input = load<U32>(5455200u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5455176u, 0)) & 1u)) goto done4;
    input = load<U32>(5455168u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5455100u, 0)) & 1u)) goto done5;
    input = load<U32>(5455092u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5455056u, 0)) & 1u)) goto done6;
    input = load<U32>(5455048u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7011
void owners7011(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6488404u, 0)) goto done2;
    input = load<U32>(6488400u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6488400u, 0, 4294967295u);
done2:;
    if (!load<U8>(6488396u, 0)) goto done3;
    input = load<U32>(6488388u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6488364u, 0)) & 1u)) goto done4;
    input = load<U32>(6488356u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6488288u, 0)) & 1u)) goto done5;
    input = load<U32>(6488280u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6488244u, 0)) & 1u)) goto done6;
    input = load<U32>(6488236u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7012
void owners7012(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6487972u, 0)) goto done2;
    input = load<U32>(6487968u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6487968u, 0, 4294967295u);
done2:;
    if (!load<U8>(6487964u, 0)) goto done3;
    input = load<U32>(6487956u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6487932u, 0)) & 1u)) goto done4;
    input = load<U32>(6487924u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6487856u, 0)) & 1u)) goto done5;
    input = load<U32>(6487848u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6487812u, 0)) & 1u)) goto done6;
    input = load<U32>(6487804u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7013
void owners7013(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6487540u, 0)) goto done2;
    input = load<U32>(6487536u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6487536u, 0, 4294967295u);
done2:;
    if (!load<U8>(6487532u, 0)) goto done3;
    input = load<U32>(6487524u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6487500u, 0)) & 1u)) goto done4;
    input = load<U32>(6487492u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6487424u, 0)) & 1u)) goto done5;
    input = load<U32>(6487416u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6487380u, 0)) & 1u)) goto done6;
    input = load<U32>(6487372u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7016
void owners7016(U32 input) {
    store<U32>(input, 0, 4556268u);
    textview{input, 328}.release();
    freeblock(input);
}

// 原函式 7017
U32 owners7017(U32 input) {
    store<U32>(input, 0, 4556268u);
    textview{input, 328}.release();
    return input;
}

// 原函式 7020
U32 owners7020(U32 input) {
    const U32 allocatedblock = newblock(44u);
    store<U32>(allocatedblock, 0, 4556296u);
    store<U64>(allocatedblock, 4, load<U64>(input, 4));
    store<U64>(allocatedblock, 12, load<U64>(input, 12));
    store<U64>(allocatedblock, 20, load<U64>(input, 20));
    store<U64>(allocatedblock, 28, load<U64>(input, 28));
    store<U64>(allocatedblock, 36, load<U64>(input, 36));
    return allocatedblock;
}

// 原函式 7021
void owners7021(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value2 = load<U32>(5635120u, 0);
    if (value2) {
        value1 = load<U32>(5635108u, 0);
        input = 0u;
        do {
            if (S32(U32(load<S8>((input + value1), 0u))) >= 0) {
                word0 = (load<U32>(5635112u, 0) + (input << 6)) + 32u;
                word0 = browserhooks398(word0);
                value2 = load<U32>(5635120u, 0);
                value1 = load<U32>(5635108u, 0);
            }
            ++input;
            word0 = input;
        } while (word0 != value2);
        freeblock(value1);
        store<U64>(5635112u, 0, 0ull);
        store<U32>(5635108u, 0, 4519696u);
        store<U32>(5635128u, 0, 0u);
        store<U32>(5635120u, 0, 0u);
    }
}

// 原函式 7023
void owners7023(U32 input) {
    textview{6370344u}.release();
}

// 原函式 7025
void owners7025(U32 input) {
    textview{6369656u}.release();
}

// 原函式 7035
void owners7035(U32 input) {
    store<U32>(input, 0, 4519632u);
    textview{input, 128}.release();
    textview{input, 80}.release();
    textview{input, 28}.release();
    freeblock(input);
}

// 原函式 7036
U32 owners7036(U32 input) {
    store<U32>(input, 0, 4519632u);
    textview{input, 128}.release();
    textview{input, 80}.release();
    textview{input, 28}.release();
    return input;
}

// 原函式 7039
void owners7039(U32 input) {
    store<U32>(5634188u, 0, 4519632u);
    textview{5634316u}.release();
    textview{5634268u}.release();
    textview{5634216u}.release();
}

// 原函式 7040
U32 owners7040(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0;
    U64 value16 = 0, value17 = 0;
    input = stackptr - 784u;
    stackptr = input;
    if (!load<U8>(5634184u, 0)) {
        if (!load<U8>(5634704u, 0)) {
            recordwriters847();
            store<U8>(5634704u, 0, 1u);
        }
        store<U8>(5634184u, 0, 1u);
        store<U32>(5634180u, 0, 5634544u);
    }
    if (!load<U8>(5634186u, 0)) {
        store<U8>(5634186u, 0, 1u);
    }
    if (!(!load<U8>(5634540u, 0))) goto branch5;
    store<U8>(input, 30, 255u);
    store<U8>(input, 26, 0u);
    store<U16>(input, 328, 65535u);
    store<U8>(input, 330, 255u);
    store<U16>(input, 320, 0u);
    store<U8>(input, 322, 0u);
    store<U16>(input, 28, 65535u);
    store<U16>(input, 24, 0u);
    value5 = browserhooks402((input + 336u), 4601969u, 0u, 16.0f, (input + 28u), 0.11999999731779099f, (input + 24u));
    store<U8>(input, 424, U32(load<U8>(value5, 16)));
    store<U64>(input, 416, load<U64>(value5, 8));
    store<U64>(input, 408, load<U64>(value5, 0));
    value1 = load<U32>(value5, 20);
    store<U32>(input, 403, load<U32>(value5, 27));
    store<U32>(input, 400, load<U32>(value5, 24));
    store<U64>(value5, 20, 0ull);
    frame = U32(load<U8>(value5, 31));
    store<U32>(value5, 28, 0u);
    store<U64>(input, 392, load<U64>(value5, 40));
    value16 = load<U64>(value5, 32);
    store<U8>(input, 22, 255u);
    store<U8>(input, 18, 0u);
    store<U64>(input, 384, value16);
    store<U16>(input, 16, 0u);
    store<U16>(input, 104, 0u);
    store<U16>(input, 112, 65535u);
    store<U8>(input, 114, 255u);
    store<U8>(input, 106, 0u);
    store<U16>(input, 20, 65535u);
    value6 = browserhooks402((input + 120u), 4601969u, 0u, 14.0f, (input + 20u), 0.11999999731779099f, (input + 16u));
    store<U8>(input, 208, U32(load<U8>(value6, 16)));
    store<U64>(input, 200, load<U64>(value6, 8));
    store<U64>(input, 192, load<U64>(value6, 0));
    value4 = load<U32>(value6, 20);
    store<U32>(input, 187, load<U32>(value6, 27));
    store<U32>(input, 184, load<U32>(value6, 24));
    store<U64>(value6, 20, 0ull);
    value7 = U32(load<U8>(value6, 31));
    store<U32>(value6, 28, 0u);
    value16 = load<U64>(value6, 32);
    value17 = load<U64>(value6, 40);
    store<U8>(input, 10, 0u);
    store<U8>(input, 14, 102u);
    store<U64>(input, 176, value17);
    store<U16>(input, 40, 26367u);
    store<U8>(input, 42, 102u);
    store<U8>(input, 34, 0u);
    store<U16>(input, 12, 26367u);
    store<U64>(input, 168, value16);
    store<U16>(input, 32, 0u);
    store<U16>(input, 8, 0u);
    value3 = browserhooks402((input + 48u), 4601969u, 0u, 14.0f, (input + 12u), 0.11999999731779099f, (input + 8u));
    store<U8>(input, 280, U32(load<U8>(value3, 16)));
    store<U64>(input, 272, load<U64>(value3, 8));
    store<U64>(input, 264, load<U64>(value3, 0));
    value8 = load<U32>(value3, 20);
    store<U32>(input, 99, load<U32>(value3, 27));
    store<U32>(input, 96, load<U32>(value3, 24));
    store<U64>(value3, 20, 0ull);
    value9 = U32(load<U8>(value3, 31));
    store<U32>(value3, 28, 0u);
    store<U8>(input, 232, U32(load<U8>(input, 208)));
    store<U64>(input, 224, load<U64>(input, 200));
    store<U32>(input, 240, load<U32>(input, 184));
    store<U32>(input, 243, load<U32>(input, 187));
    store<U32>(input, 291, load<U32>(input, 99));
    store<U64>(input, 216, load<U64>(input, 192));
    store<U32>(input, 184, 0u);
    store<U32>(input, 187, 0u);
    value10 = load<U32>(input, 96);
    store<U32>(input, 96, 0u);
    store<U32>(input, 99, 0u);
    store<U32>(input, 288, value10);
    store<U8>(input, 247, value7);
    store<U32>(input, 236, value4);
    store<U64>(input, 256, load<U64>(input, 176));
    store<U64>(input, 248, load<U64>(input, 168));
    store<U8>(input, 295, value9);
    store<U32>(input, 284, value8);
    store<U64>(input, 304, load<U64>(value3, 40));
    store<U64>(input, 296, load<U64>(value3, 32));
    store<U32>(input, 432, 5634185u);
    store<U8>(input, 452, U32(load<U8>(input, 424)));
    store<U64>(input, 444, load<U64>(input, 416));
    store<U64>(input, 436, load<U64>(input, 408));
    store<U32>(input, 456, value1);
    store<U32>(input, 463, load<U32>(input, 403));
    store<U32>(input, 460, load<U32>(input, 400));
    store<U8>(input, 467, frame);
    store<U32>(input, 403, 0u);
    store<U32>(input, 400, 0u);
    store<U64>(input, 476, load<U64>(input, 392));
    store<U64>(input, 468, load<U64>(input, 384));
    store<U8>(input, 504, U32(load<U8>(input, 208)));
    store<U64>(input, 496, load<U64>(input, 200));
    store<U64>(input, 488, load<U64>(input, 192));
    store<U32>(input, 516, load<U32>(input, 244));
    store<U64>(input, 508, load<U64>(input, 236));
    store<U32>(input, 244, 0u);
    store<U64>(input, 236, 0ull);
    store<U64>(input, 528, load<U64>(input, 176));
    store<U64>(input, 520, load<U64>(input, 168));
    store<U8>(input, 552, U32(load<U8>(value3, 16)));
    store<U64>(input, 544, load<U64>(value3, 8));
    store<U64>(input, 536, load<U64>(value3, 0));
    store<U32>(input, 564, load<U32>(input, 292));
    store<U64>(input, 556, load<U64>(input, 284));
    store<U32>(input, 292, 0u);
    store<U64>(input, 284, 0ull);
    store<U64>(input, 576, load<U64>(value3, 40));
    store<U64>(input, 568, load<U64>(value3, 32));
    store<U8>(input, 776, 0u);
    store<U8>(input, 592, 0u);
    store<U32>(input, 588, 1u);
    frame = clientmem::pushframe(336);
    value1 = input + 432u;
    value7 = load<U32>(value1, 0);
    store<U8>(frame, 328, U32(load<U8>(value1, 20)));
    store<U64>(frame, 320, load<U64>(value1, 12));
    store<U64>(frame, 312, load<U64>(value1, 4));
    value8 = load<U32>(value1, 24);
    store<U32>(frame, 307, load<U32>(value1, 31));
    store<U32>(frame, 304, load<U32>(value1, 28));
    store<U64>(value1, 24, 0ull);
    value9 = U32(load<U8>(value1, 35));
    store<U32>(value1, 32, 0u);
    store<U64>(frame, 296, load<U64>(value1, 44));
    store<U64>(frame, 288, load<U64>(value1, 36));
    value10 = U32(load<U8>(value1, 52));
    store<U64>(frame, 272, (load<U64>((value1 + 64u), 0u)));
    store<U8>(frame, 280, U32(load<U8>(value1, 72)));
    store<U64>(frame, 264, load<U64>(value1, 56));
    value11 = load<U32>(value1, 76);
    store<U32>(frame, 259, load<U32>(value1, 83));
    store<U32>(frame, 256, load<U32>(value1, 80));
    store<U64>(value1, 76, 0ull);
    value12 = U32(load<U8>(value1, 87));
    store<U32>(value1, 84, 0u);
    store<U64>(frame, 248, load<U64>(value1, 96));
    store<U64>(frame, 240, load<U64>(value1, 88));
    store<U8>(frame, 232, U32(load<U8>(value1, 120)));
    store<U64>(frame, 224, load<U64>(value1, 112));
    store<U64>(frame, 216, load<U64>(value1, 104));
    value13 = load<U32>(value1, 124);
    store<U32>(frame, 211, load<U32>(value1, 131));
    store<U32>(frame, 208, load<U32>(value1, 128));
    store<U64>(value1, 124, 0ull);
    value14 = U32(load<U8>(value1, 135));
    store<U32>(value1, 132, 0u);
    store<U64>(frame, 200, load<U64>(value1, 144));
    store<U64>(frame, 192, load<U64>(value1, 136));
    value15 = load<U32>(value1, 156);
    copydest = copymemory(frame, (value1 + 160u), 188u);
    store<U32>(5634192u, 0, value7);
    store<U32>(5634188u, 0, 4519632u);
    store<U32>(5634216u, 0, value8);
    store<U8>(5634227u, 0, value9);
    store<U8>(5634244u, 0, value10);
    store<U64>(5634196u, 0, load<U64>(copydest, 312));
    store<U64>(5634204u, 0, load<U64>(frame, 320));
    store<U8>(5634212u, 0, U32(load<U8>(frame, 328)));
    store<U32>(5634220u, 0, load<U32>(copydest, 304));
    store<U32>(5634223u, 0, load<U32>(copydest, 307));
    store<U64>(5634228u, 0, load<U64>(copydest, 288));
    store<U64>(5634236u, 0, load<U64>(frame, 296));
    store<U32>(5634268u, 0, value11);
    store<U8>(5634279u, 0, value12);
    store<U8>(5634264u, 0, U32(load<U8>(frame, 280)));
    store<U64>(5634256u, 0, load<U64>(frame, 272));
    store<U64>(5634248u, 0, load<U64>(copydest, 264));
    store<U32>(5634275u, 0, load<U32>(copydest, 259));
    store<U32>(5634272u, 0, load<U32>(copydest, 256));
    store<U64>(5634288u, 0, load<U64>(frame, 248));
    store<U64>(5634280u, 0, load<U64>(copydest, 240));
    store<U64>(5634296u, 0, load<U64>(copydest, 216));
    store<U64>(5634304u, 0, load<U64>(frame, 224));
    store<U8>(5634312u, 0, U32(load<U8>(frame, 232)));
    store<U32>(5634316u, 0, value13);
    store<U8>(5634327u, 0, value14);
    store<U32>(5634348u, 0, value15);
    store<U32>(5634320u, 0, load<U32>(copydest, 208));
    store<U32>(5634323u, 0, load<U32>(copydest, 211));
    store<U64>(5634328u, 0, load<U64>(copydest, 192));
    store<U64>(5634336u, 0, load<U64>(frame, 200));
    word0 = copymemory(5634352u, copydest, 188u);
    clientmem::popframe(copydest, 336);
    textview{value1, 124}.release();
    textview{value1, 76}.release();
    textview{value1, 24}.release();
    owners1266((input + 216u));
    textview{value3, 20}.release();
    textview{value6, 20}.release();
    textview{value5, 20}.release();
    store<U8>(5634540u, 0, 1u);
branch5:;
    stackptr = (input + 784u);
    return 5634188u;
}

// 原函式 7043
U32 owners7043(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 allocatedblock;
    U32 value13 = 0, value14 = 0, word0;
    F64 time_ms;
    frame = clientmem::pushframe(48);
    if (load<U8>(input, 128)) goto done2;
    value5 = load<U16>(input, 24);
    store<U16>(frame, 14, value5);
    store<U16>(frame, 32, value5);
    if (!(indirect2473(input, (frame + 14u)))) goto done2;
    if (load<U8>(input, 128)) {
        store<U8>(input, 128, 0u);
    }
    store<U64>((input + 72u), 0u, 0ull);
    store<U64>(input, 120, 0ull);
    store<U64>(input, 112, 0ull);
    store<U64>(input, 104, 0ull);
    store<U64>(input, 96, 0ull);
    store<U64>(input, 88, 0ull);
    store<U64>(input, 80, 0ull);
    time_ms = clockms();
    store<U8>(input, 128, 1u);
    store<U8>(input, 124, 0u);
    store<U8>(input, 112, 0u);
    store<U8>(input, 104, 0u);
    store<U8>(input, 96, 0u);
    store<F64>(input, 88, time_ms);
    store<U8>(input, 80, 0u);
    value1 = load<U16>(input, 24);
    store<U16>(input, 72, value1);
    value2 = load<U32>(input, 28);
    store<U32>(input, 76, value2);
    store<U32>(frame, 16, value2);
    clientstate::ensurediscovery();
    value5 = 0u;
    if (clientstate::discoveryactive::get()) {
        value3 = load<U32>((((((value1 & 255u) * 10u) + ((value1 & 65280u) >> 8)) << 2) + 5650824u), 0u);
    }
    store<U32>(frame, 20, value3);
    store<U16>(frame, 24, U32(load<U16>(input, 24)));
    value8 = U32(load<U8>(clientmem::worldactive, 0));
    value4 = newblock(28u);
    store<U32>(value4, 12, 0u);
    store<U32>(value4, 0, 4429636u);
    store<U64>(value4, 4, 0ull);
    value1 = allocblock(64u);
    store<U32>(value4, 24, value1);
    store<U32>(value4, 20, 64u);
    store<U8>(value1, 0, 67u);
    store<U32>(value4, 16, 1u);
    value9 = value4 + 12u;
    do {
        input = value5;
        value7 = value2 > 127u;
        store<U8>((input + (frame + 40u)), 0u, ((value2 & 127u) | (value7 << 7)));
        value5 = input + 1u;
        value2 = value2 >> 7;
    } while (value7);
    value7 = input + 2u;
    if (input < 63u) {
        input = value1;
        goto done8;
    }
    input = 128u;
    do {
        value2 = input;
        input = value2 << 1;
    } while (value2 < value7);
    input = allocblock(value2);
    store<U8>(input, 0, U32(load<U8>(value1, 0)));
    freeblock(value1);
    store<U32>(value4, 24, input);
    store<U32>(value4, 20, value2);
done8:;
    word0 = copymemory((input + 1u), (frame + 40u), value5);
    store<U32>(value4, 16, value7);
    value2 = 0u;
    do {
        input = value3 > 127u;
        store<U8>(((frame + 40u) + value2), 0u, ((value3 & 127u) | (input << 7)));
        ++value2;
        value3 = value3 >> 7;
    } while (input);
    if (load<U32>(value9, 0)) {
        store<U32>(value9, 0, 0u);
    }
    value10 = frame + 24u;
    input = load<U32>(value4, 20);
    word0 = input;
    value3 = value2 + value7;
    if (word0 >= value3) {
        value5 = load<U32>(value4, 24);
        goto done13;
    }
    value5 = input ? (input << 1) : 64u;
    do {
        input = value5;
        value5 = input << 1;
    } while (input < value3);
    value1 = load<U32>(value4, 24);
    value5 = allocblock(input);
    copydest = copymemory(value5, value1, value7);
    freeblock(value1);
    store<U32>(value4, 24, copydest);
    store<U32>(value4, 20, input);
done13:;
    word0 = copymemory((value5 + value7), (frame + 40u), value2);
    store<U32>(value4, 16, value3);
    owners493(value10, value9);
    value11 = 1u;
    value1 = (value8 & 1u) ? clientmem::worldbase : 0u;
    value12 = load<U32>(value1, 1428);
    store<U32>(value1, 1428, (value12 + 1u));
    input = load<U32>(value1, 1420);
    word0 = input;
    value13 = load<U32>(value1, 1416);
    value7 = value13 + 1u;
    if (word0 < value7) {
        value3 = input ? (input << 1) : 4u;
        do {
            value5 = value3;
            value3 = value5 << 1;
        } while (value5 < value7);
        input = 0u;
        value14 = (value8 & 1u) ? clientmem::worldbase : 0u;
        value8 = load<U32>(value14, 1424);
        allocatedblock = allocblock((value5 << 4));
        if (load<U32>(value1, 1416)) {
            do {
                value3 = input << 4;
                value2 = allocatedblock + value3;
                value3 = value3 + value8;
                store<U32>(value2, 0, load<U32>(value3, 0));
                store<U32>(value2, 4, load<U32>(value3, 4));
                store<U32>(value2, 8, load<U32>(value3, 8));
                store<U64>(value3, 4, 0ull);
                store<U8>(value2, 12, U32(load<U8>(value3, 12)));
                indirect534(value3);
                ++input;
                word0 = input;
            } while (word0 < load<U32>(value1, 1416));
        }
        freeblock(value8);
        store<U32>(value1, 1420, value5);
        store<U32>(value14, 1424, allocatedblock);
    }
    input = load<U32>(value1, 1424) + (value13 << 4);
    store<U32>(input, 4, value9);
    store<U32>(input, 0, value12);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value4);
    store<U32>(value1, 1416, value7);
done2:;
    clientmem::popframe(frame, 48);
    return value11;
}

// 原函式 7049
void owners7049(U32 input) {
    store<U32>(input, 16, 0u);
    freeblock(load<U32>(input, 24));
}

// 原函式 7051
void owners7051(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word3;
    U64 value12 = 0, value13 = 0, wide1;
    F32 value14 = 0;
    frame = clientmem::pushframe(32);
    value7 = load<U32>(input, 4);
    store<U8>(value7, 32, 0u);
    input = U32(load<U8>(value7, 0));
    do {
        value4 = value3;
        value1 = input > 127u;
        store<U8>((value4 + (frame + 16u)), 0u, ((input & 127u) | (value1 << 7)));
        ++value3;
        input = input >> 7;
    } while (value1);
    value2 = 64u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input <= value4);
    word0 = allocblock(input);
    value1 = copymemory(word0, (frame + 16u), value3);
    value14 = load<F32>(value7, 4);
    value2 = value4 + 5u;
    word0 = value2;
    if (word0 <= input) {
        value4 = value1;
        goto done4;
    }
    do {
        input = input << 1;
        word0 = input;
    } while (word0 < value2);
    value4 = allocblock(input);
    word0 = copymemory(value4, value1, value3);
    freeblock(value1);
done4:;
    store<F32>((value3 + value4), 0u, value14);
    value1 = load<U32>(value7, 16);
    value3 = 0u;
    do {
        value5 = value1 > 127u;
        store<U8>(((frame + 16u) + value3), 0u, ((value1 & 127u) | (value5 << 7)));
        ++value3;
        value1 = value1 >> 7;
    } while (value5);
    value8 = value2 + value3;
    word0 = value8;
    if (word0 <= input) {
        value5 = value4;
        goto done8;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value8);
    value5 = allocblock(input);
    word0 = copymemory(value5, value4, value2);
    freeblock(value4);
done8:;
    word0 = copymemory((value2 + value5), (frame + 16u), value3);
    value12 = U64(value8);
    value3 = load<U32>(value7, 12);
    value1 = load<U32>(value7, 8);
    word0 = value1;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value4 = value1;
        goto done11;
    }
    value4 = value1;
    do {
        value13 = load<U64>(value4, 0);
        wide1 = (((value13 >> (7ull & 63)) & (value13 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value2 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value3 = value3 + (value2 * 12u);
        value4 = value2 + value4;
        word0 = value4;
    } while (S32(load<S8>(word0, 0)) < (-1));
done11:;
    value12 = value12 << (32ull & 63);
    value11 = value1 + load<U32>(value7, 20);
    word0 = value11;
    if (word0 != value4) {
        do {
            word0 = load<U32>(value3, 0);
            value1 = load<U8>(value3, 11);
            value2 = S32(S8(value1)) < 0;
            value7 = value2 ? word0 : value3;
            word0 = load<U32>(value3, 4);
            value8 = value2 ? word0 : value1;
            if (value8) {
                value9 = value7 + value8;
                value2 = 0u;
                value1 = value7;
                do {
                    ++value2;
                    if (!load<U8>(value1, 0)) {
                        value9 = U32((value12 >> (32ull & 63)));
                        value8 = value2 + value9;
                        word0 = value8;
                        if (word0 <= input) {
                            word0 = copymemory((value5 + value9), value7, value2);
                            goto done16;
                        }
                        value1 = input ? (input << 1) : 64u;
                        do {
                            input = value1;
                            value1 = input << 1;
                        } while (input < value8);
                        word0 = allocblock(input);
                        value1 = copymemory(word0, value5, value9);
                        freeblock(value5);
                        word0 = copymemory((value1 + value9), value7, value2);
                        value5 = value1;
                        goto done16;
                    }
                    ++value1;
                    word0 = value1;
                } while (word0 != value9);
            }
            value10 = U32((value12 >> (32ull & 63)));
            value9 = value8 + value10;
            word0 = value9;
            if (word0 <= input) {
                value2 = value5;
                goto done22;
            }
            value1 = input ? (input << 1) : 64u;
            do {
                input = value1;
                value1 = input << 1;
            } while (input < value9);
            value2 = allocblock(input);
            word0 = copymemory(value2, value5, value10);
            freeblock(value5);
        done22:;
            word0 = copymemory((value2 + value10), value7, value8);
            value8 = value9 + 1u;
            word0 = value8;
            if (word0 <= input) {
                value5 = value2;
                goto done25;
            }
            value1 = input ? (input << 1) : 64u;
            do {
                input = value1;
                value1 = input << 1;
            } while (input < value8);
            value5 = allocblock(input);
            word0 = copymemory(value5, value2, value9);
            freeblock(value2);
        done25:;
            store<U8>((value5 + value9), 0u, 0u);
        done16:;
            value3 = value3 + 12u;
            value1 = value4 + 1u;
            if (S32(load<S8>(value4, 1)) <= (-2)) {
                do {
                    value12 = load<U64>(value1, 0);
                    wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    value3 = value3 + (value4 * 12u);
                    value1 = value1 + value4;
                    word0 = value1;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value12 = U64(value8) << (32ull & 63);
            value4 = value1;
            word1 = value4;
        } while (value11 != word1);
    }
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, (value12 >> (32ull & 63)));
    store<U32>(frame, 16, value5);
    buffers992(frame, (frame + 16u), 1u);
    word1 = load<U32>(frame, 0);
    word3 = S32(load<S8>(frame, 11)) < 0;
    strings706(375223u, (word3 ? word1 : frame));
    textview{frame}.release();
    freeblock(value5);
    clientmem::popframe(frame, 32);
}

// 原函式 7053
U32 owners7053(U32 input) {
    const U32 allocatedblock = newblock(8u);
    store<U32>(allocatedblock, 4, load<U32>(input, 4));
    store<U32>(allocatedblock, 0, 4559424u);
    return allocatedblock;
}

// 原函式 7059
void owners7059(U32 input) {
    store<U32>(input, 0, 4559236u);
    if (S32(load<S8>(input, 1919)) < 0) {
        freeblock((load<U32>((input + 1908u), 0u)));
    }
    owners627((input + 40u));
    freeblock(input);
}

// 原函式 7060
U32 owners7060(U32 input) {
    store<U32>(input, 0, 4559236u);
    if (S32(load<S8>(input, 1919)) < 0) {
        freeblock((load<U32>((input + 1908u), 0u)));
    }
    owners627((input + 40u));
    return input;
}

// 原函式 7061
void owners7061(U32 input) {
    textview{5721236u}.release();
}

// 原函式 7064
U32 owners7064(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4556784u);
    return input;
}

// 原函式 7065
void owners7065(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5451948u);
    if (!load<U8>(5451940u, 0)) goto done2;
    input = load<U32>(5451936u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5451936u, 0, 4294967295u);
done2:;
    if (!load<U8>(5451932u, 0)) goto done3;
    input = load<U32>(5451924u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5451900u, 0)) & 1u)) goto done4;
    input = load<U32>(5451892u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5451824u, 0)) & 1u)) goto done5;
    input = load<U32>(5451816u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5451780u, 0)) & 1u)) goto done6;
    input = load<U32>(5451772u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7066
void owners7066(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5451508u, 0)) goto done2;
    input = load<U32>(5451504u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5451504u, 0, 4294967295u);
done2:;
    if (!load<U8>(5451500u, 0)) goto done3;
    input = load<U32>(5451492u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5451468u, 0)) & 1u)) goto done4;
    input = load<U32>(5451460u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5451392u, 0)) & 1u)) goto done5;
    input = load<U32>(5451384u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5451348u, 0)) & 1u)) goto done6;
    input = load<U32>(5451340u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7067
void owners7067(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5451076u, 0)) goto done2;
    input = load<U32>(5451072u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5451072u, 0, 4294967295u);
done2:;
    if (!load<U8>(5451068u, 0)) goto done3;
    input = load<U32>(5451060u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5451036u, 0)) & 1u)) goto done4;
    input = load<U32>(5451028u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5450960u, 0)) & 1u)) goto done5;
    input = load<U32>(5450952u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5450916u, 0)) & 1u)) goto done6;
    input = load<U32>(5450908u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7068
void owners7068(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5450644u, 0)) goto done2;
    input = load<U32>(5450640u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5450640u, 0, 4294967295u);
done2:;
    if (!load<U8>(5450636u, 0)) goto done3;
    input = load<U32>(5450628u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5450604u, 0)) & 1u)) goto done4;
    input = load<U32>(5450596u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5450528u, 0)) & 1u)) goto done5;
    input = load<U32>(5450520u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5450484u, 0)) & 1u)) goto done6;
    input = load<U32>(5450476u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7069
void owners7069(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6559244u, 0)) goto done2;
    input = load<U32>(6559240u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6559240u, 0, 4294967295u);
done2:;
    if (!load<U8>(6559236u, 0)) goto done3;
    input = load<U32>(6559228u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6559204u, 0)) & 1u)) goto done4;
    input = load<U32>(6559196u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6559128u, 0)) & 1u)) goto done5;
    input = load<U32>(6559120u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6559084u, 0)) & 1u)) goto done6;
    input = load<U32>(6559076u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7074
void owners7074(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6561844u, 0)) goto done2;
    input = load<U32>(6561840u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6561840u, 0, 4294967295u);
done2:;
    if (!load<U8>(6561836u, 0)) goto done3;
    input = load<U32>(6561828u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6561804u, 0)) & 1u)) goto done4;
    input = load<U32>(6561796u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6561728u, 0)) & 1u)) goto done5;
    input = load<U32>(6561720u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6561684u, 0)) & 1u)) goto done6;
    input = load<U32>(6561676u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7076
void owners7076(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6561412u, 0)) goto done2;
    input = load<U32>(6561408u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6561408u, 0, 4294967295u);
done2:;
    if (!load<U8>(6561404u, 0)) goto done3;
    input = load<U32>(6561396u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6561372u, 0)) & 1u)) goto done4;
    input = load<U32>(6561364u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6561296u, 0)) & 1u)) goto done5;
    input = load<U32>(6561288u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6561252u, 0)) & 1u)) goto done6;
    input = load<U32>(6561244u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7078
void owners7078(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6560980u, 0)) goto done2;
    input = load<U32>(6560976u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6560976u, 0, 4294967295u);
done2:;
    if (!load<U8>(6560972u, 0)) goto done3;
    input = load<U32>(6560964u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6560940u, 0)) & 1u)) goto done4;
    input = load<U32>(6560932u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6560864u, 0)) & 1u)) goto done5;
    input = load<U32>(6560856u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6560820u, 0)) & 1u)) goto done6;
    input = load<U32>(6560812u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7080
void owners7080(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6560548u, 0)) goto done2;
    input = load<U32>(6560544u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6560544u, 0, 4294967295u);
done2:;
    if (!load<U8>(6560540u, 0)) goto done3;
    input = load<U32>(6560532u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6560508u, 0)) & 1u)) goto done4;
    input = load<U32>(6560500u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6560432u, 0)) & 1u)) goto done5;
    input = load<U32>(6560424u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6560388u, 0)) & 1u)) goto done6;
    input = load<U32>(6560380u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7084
void owners7084(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6560108u, 0)) goto done2;
    input = load<U32>(6560104u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6560104u, 0, 4294967295u);
done2:;
    if (!load<U8>(6560100u, 0)) goto done3;
    input = load<U32>(6560092u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6560068u, 0)) & 1u)) goto done4;
    input = load<U32>(6560060u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6559992u, 0)) & 1u)) goto done5;
    input = load<U32>(6559984u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6559948u, 0)) & 1u)) goto done6;
    input = load<U32>(6559940u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7086
void owners7086(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6559676u, 0)) goto done2;
    input = load<U32>(6559672u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6559672u, 0, 4294967295u);
done2:;
    if (!load<U8>(6559668u, 0)) goto done3;
    input = load<U32>(6559660u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6559636u, 0)) & 1u)) goto done4;
    input = load<U32>(6559628u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6559560u, 0)) & 1u)) goto done5;
    input = load<U32>(6559552u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6559516u, 0)) & 1u)) goto done6;
    input = load<U32>(6559508u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7088
void owners7088(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6558380u, 0)) goto done2;
    input = load<U32>(6558376u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6558376u, 0, 4294967295u);
done2:;
    if (!load<U8>(6558372u, 0)) goto done3;
    input = load<U32>(6558364u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6558340u, 0)) & 1u)) goto done4;
    input = load<U32>(6558332u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6558264u, 0)) & 1u)) goto done5;
    input = load<U32>(6558256u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6558220u, 0)) & 1u)) goto done6;
    input = load<U32>(6558212u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7090
void owners7090(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6557948u, 0)) goto done2;
    input = load<U32>(6557944u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6557944u, 0, 4294967295u);
done2:;
    if (!load<U8>(6557940u, 0)) goto done3;
    input = load<U32>(6557932u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6557908u, 0)) & 1u)) goto done4;
    input = load<U32>(6557900u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6557832u, 0)) & 1u)) goto done5;
    input = load<U32>(6557824u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6557788u, 0)) & 1u)) goto done6;
    input = load<U32>(6557780u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7092
void owners7092(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6557516u, 0)) goto done2;
    input = load<U32>(6557512u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6557512u, 0, 4294967295u);
done2:;
    if (!load<U8>(6557508u, 0)) goto done3;
    input = load<U32>(6557500u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6557476u, 0)) & 1u)) goto done4;
    input = load<U32>(6557468u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6557400u, 0)) & 1u)) goto done5;
    input = load<U32>(6557392u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6557356u, 0)) & 1u)) goto done6;
    input = load<U32>(6557348u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7094
void owners7094(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6557084u, 0)) goto done2;
    input = load<U32>(6557080u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6557080u, 0, 4294967295u);
done2:;
    if (!load<U8>(6557076u, 0)) goto done3;
    input = load<U32>(6557068u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6557044u, 0)) & 1u)) goto done4;
    input = load<U32>(6557036u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6556968u, 0)) & 1u)) goto done5;
    input = load<U32>(6556960u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6556924u, 0)) & 1u)) goto done6;
    input = load<U32>(6556916u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7097
void owners7097(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6558812u, 0)) goto done2;
    input = load<U32>(6558808u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6558808u, 0, 4294967295u);
done2:;
    if (!load<U8>(6558804u, 0)) goto done3;
    input = load<U32>(6558796u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6558772u, 0)) & 1u)) goto done4;
    input = load<U32>(6558764u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6558696u, 0)) & 1u)) goto done5;
    input = load<U32>(6558688u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6558652u, 0)) & 1u)) goto done6;
    input = load<U32>(6558644u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7103
void owners7103(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0;
    F64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    arg4 = U32(load<S8>(arg3, 10));
    value4 = U32(load<U8>(arg2, 11));
    value5 = 1.0;
    decimal0 = 1.0;
    arg3 = U32(load<U8>(arg3, 11)) & 1u;
    if (arg3) goto done2;
    decimal0 = 0.5;
    if (S32(arg4) < 0) goto done2;
    decimal0 = (arg4 & 64u) ? 0.25 : 0.0;
done2:;
    value7 = decimal0;
    arg2 = U32(load<S8>(arg2, 10));
    value4 = value4 & 1u;
    if (value4) goto done3;
    if (S32(arg2) < 0) {
        value5 = 0.5;
        goto done3;
    }
    value5 = (arg2 & 64u) ? 0.25 : 0.0;
done3:;
    value6 = 1.0;
    decimal0 = 1.0;
    if (arg3) goto done5;
    decimal0 = 0.5;
    if (S32(arg4) < 0) goto done5;
    decimal0 = (arg4 & 64u) ? 0.25 : 0.0;
done5:;
    value8 = decimal0;
    if (value4) goto done6;
    if (S32(arg2) < 0) {
        value6 = 0.5;
        goto done6;
    }
    value6 = (arg2 & 64u) ? 0.25 : 0.0;
done6:;
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
    store<U8>(arg2, 40, 10u);
    store<F64>(arg2, 32, value6);
    store<U8>(arg2, 24, 10u);
    store<F64>(arg2, 16, value8);
    store<U8>(arg2, 8, 10u);
    store<F64>(arg2, 0, (value7 - value5));
}

// 原函式 7105
void owners7105(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869186ull);
    store<U64>(arg2, 24, load<U64>(4521584u, 0));
    store<U64>(arg2, 16, load<U64>(4521576u, 0));
    store<U64>(arg2, 8, load<U64>(4521568u, 0));
    store<U64>(arg2, 0, load<U64>(4521560u, 0));
}

// 原函式 7106
void owners7106(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0;
    arg4 = U32(load<U8>(arg2, 10));
    arg3 = U32(load<U8>(arg3, 10));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869186ull);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    value4 = (arg4 & 8u) ? 1.2 : 1.0;
    value5 = (arg3 & 8u) ? 1.2 : 1.0;
    store<F64>(arg2, 16, (1.0 - (value4 / value5)));
    store<F64>(arg2, 0, ((value5 / value4) + -1.0));
}

// 原函式 7110
void owners7110(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, decimal1;
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(32);
    value9 = U32(load<U8>(arg3, 7));
    value10 = U32(load<S8>(arg3, 5));
    value8 = U32(load<U8>(arg3, 6));
    mathusers1271((frame + 16u), arg2, 1u, arg4);
    mathusers1271(frame, arg3, 1u, arg4);
    value5 = load<F64>(frame, 16);
    value6 = load<F64>(frame, 8);
    value4 = load<F64>(frame, 0);
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869186ull);
    store<U8>(arg2, 24, 10u);
    store<F64>(arg2, 16, (value4 / value6));
    store<U8>(arg2, 8, 10u);
    decimal1 = value4 - value5;
    value4 = U32(S32(value10) >= 0) ? 1.0 : 1.38;
    value4 = (value8 & 1u) ? (value4 * 1.38) : value4;
    value4 = (value8 & 2u) ? (value4 * 1.38) : value4;
    value4 = (value8 & 4u) ? (value4 * 1.38) : value4;
    value4 = (value8 & 8u) ? (value4 * 1.38) : value4;
    value4 = (value9 & 2u) ? (value4 * 1.38) : value4;
    value4 = (value9 & 4u) ? (value4 * 1.38) : value4;
    store<F64>(arg2, 0, (decimal1 / (((value9 & 8u) ? (value4 * 1.38) : value4) * 25.0)));
    clientmem::popframe(frame, 32);
}

// 原函式 7111
void owners7111(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 3u);
    store<U32>(arg2, 0, 1000u);
}

// 原函式 7113
void owners7113(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869186ull);
    store<U64>(arg2, 24, load<U64>(4521552u, 0));
    store<U64>(arg2, 16, load<U64>(4521544u, 0));
    store<U64>(arg2, 8, load<U64>(4521536u, 0));
    store<U64>(arg2, 0, load<U64>(4521528u, 0));
}

// 原函式 7118
void owners7118(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 1792u);
}

// 原函式 7120
void owners7120(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0;
    F32 value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0;
    value6 = U32(load<U8>(arg3, 11));
    value7 = U32(load<U8>(arg3, 9));
    value8 = U32(load<U8>(arg2, 11));
    value9 = U32(load<U8>(arg2, 9));
    arg3 = U32(load<U8>(arg3, 4));
    arg4 = U32(load<U8>(arg2, 4));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869188ull);
    store<U8>(arg2, 56, 10u);
    store<U8>(arg2, 40, 10u);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    arg1 = arg4 & 1u;
    value5 = arg1 ? 2000.0f : 2500.0f;
    value10 = arg4 & 2u;
    value5 = value10 ? (value5 + -500.0f) : value5;
    value11 = arg4 & 4u;
    value5 = value11 ? (value5 + -500.0f) : value5;
    value12 = arg4 & 8u;
    value5 = value12 ? (value5 + -500.0f) : value5;
    value13 = arg4 & 16u;
    store<F64>(arg2, 48, ((F64((value13 ? (value5 + -500.0f) : value5))) / 1000.0));
    value14 = arg3 & 1u;
    value5 = value14 ? 2000.0f : 2500.0f;
    value15 = arg3 & 2u;
    value5 = value15 ? (value5 + -500.0f) : value5;
    value16 = arg3 & 4u;
    value5 = value16 ? (value5 + -500.0f) : value5;
    value17 = arg3 & 8u;
    value5 = value17 ? (value5 + -500.0f) : value5;
    value18 = arg3 & 16u;
    store<F64>(arg2, 32, ((F64((value18 ? (value5 + -500.0f) : value5))) / 1000.0));
    value4 = arg1 ? 0.9 : 1.0;
    value4 = value10 ? (value4 * 0.9) : value4;
    value4 = value11 ? (value4 * 0.9) : value4;
    value4 = value12 ? (value4 * 0.9) : value4;
    value4 = value13 ? (value4 * 0.8) : value4;
    value4 = (arg4 & 32u) ? (value4 * 0.8) : value4;
    value4 = (arg4 & 64u) ? (value4 * 0.8) : value4;
    value4 = (value9 & 1u) ? (value4 * 0.8) : value4;
    store<F64>(arg2, 16, (1.0 - ((value8 & 32u) ? (value4 * 0.7) : value4)));
    value4 = value14 ? 0.9 : 1.0;
    value4 = value15 ? (value4 * 0.9) : value4;
    value4 = value16 ? (value4 * 0.9) : value4;
    value4 = value17 ? (value4 * 0.9) : value4;
    value4 = value18 ? (value4 * 0.8) : value4;
    value4 = (arg3 & 32u) ? (value4 * 0.8) : value4;
    value4 = (arg3 & 64u) ? (value4 * 0.8) : value4;
    value4 = (value7 & 1u) ? (value4 * 0.8) : value4;
    store<F64>(arg2, 0, (1.0 - ((value6 & 32u) ? (value4 * 0.7) : value4)));
}

// 原函式 7127
void owners7127(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 1536u);
}

// 原函式 7128
void owners7128(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 1280u);
}

// 原函式 7129
void owners7129(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 1024u);
}

// 原函式 7130
void owners7130(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 768u);
}

// 原函式 7131
void owners7131(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 256u);
}

// 原函式 7133
void owners7133(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 15u);
    store<U16>(arg2, 0, 512u);
}

// 原函式 7134
void owners7134(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    input = 5715636u;
    do {
        if (load<U8>((input - 4u), 0u)) {
            value1 = input - 56u;
            store<U32>(value1, 40, 0u);
            freeblock(load<U32>(value1, 48));
        }
        store<U8>((input - 28u), 0u, 0u);
        value1 = input - 112u;
        if (load<U8>(value1, 52)) {
            value2 = input - 112u;
            store<U32>(value2, 40, 0u);
            freeblock(load<U32>(value2, 48));
        }
        store<U8>((input - 84u), 0u, 0u);
        input = value1;
        word0 = input;
    } while (word0 != 5709364u);
}

// 原函式 7135
void owners7135(U32 input) {
    U32 value1 = 0, word0;
    word0 = browserhooks398(5450184u);
    if (!load<U8>(5450176u, 0)) goto done2;
    input = load<U32>(5450172u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5450172u, 0, 4294967295u);
done2:;
    if (!load<U8>(5450168u, 0)) goto done3;
    input = load<U32>(5450160u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5450136u, 0)) & 1u)) goto done4;
    input = load<U32>(5450128u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5450060u, 0)) & 1u)) goto done5;
    input = load<U32>(5450052u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5450016u, 0)) & 1u)) goto done6;
    input = load<U32>(5450008u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7136
U32 owners7136(U32 arg1, F32 arg2) {
    U32 value2 = 0;
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        value2 = newblock(1280u);
        arg1 = fillmemory(value2, 0u, 1280u);
        store<U32>(arg1, 8, 443412u);
        store<U32>(arg1, 0, 4558328u);
        owners424((arg1 + 12u));
        store<U32>(arg1, 447, 0u);
        store<U32>(arg1, 444, 0u);
        store<U32>(arg1, 632, 0u);
        store<U32>(arg1, 584, 0u);
        store<U64>(arg1, 576, 0ull);
        store<U32>(arg1, 528, 0u);
        store<U64>(arg1, 520, 0ull);
        store<U32>(arg1, 472, 0u);
        store<U64>(arg1, 464, 0ull);
        store<U32>(arg1, 456, 4294967295u);
        store<U8>(arg1, 453, 0u);
        store<U16>(arg1, 451, 257u);
        store<U32>(arg1, 640, 443412u);
        store<U16>(arg1, 636, 256u);
        store<U32>(arg1, 8, 4428252u);
        owners424((arg1 + 644u));
        store<U32>((arg1 + 1079u), 0u, 0u);
        store<U32>((arg1 + 1076u), 0u, 0u);
        store<U32>((arg1 + 1264u), 0u, 0u);
        store<U32>((arg1 + 1216u), 0u, 0u);
        store<U64>((arg1 + 1208u), 0u, 0ull);
        store<U32>((arg1 + 1160u), 0u, 0u);
        store<U64>((arg1 + 1152u), 0u, 0ull);
        store<U32>((arg1 + 1104u), 0u, 0u);
        store<U64>((arg1 + 1096u), 0u, 0ull);
        store<U32>((arg1 + 1088u), 0u, 4294967295u);
        store<U8>((arg1 + 1085u), 0u, 0u);
        store<U16>((arg1 + 1083u), 0u, 257u);
        store<U32>(arg1, 1272, 0u);
        store<U16>((arg1 + 1268u), 0u, 256u);
        store<U32>(arg1, 640, 4428252u);
        store<U32>(arg1, 0, 4559076u);
    }
    return value2;
}

// 原函式 7139
U32 owners7139(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    clientstate::ensurediscovery();
    value3 = U32(load<U8>(5662400u, 0));
    value4 = U32(clientstate::discoveryactive::get());
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value2 = load<U8>(6243808u, 0);
    if (load<U8>((value2 ? 6243802u : 2434u), 0u)) goto done7;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done7;
    arg1 = load<U32>(6241368u, 0);
    value5 = load<U32>(arg1, 576);
    word0 = value5;
    if (!word0) goto done8;
    word0 = load<U32>(arg1, 584);
    value6 = load<U32>(word0, 0);
    word0 = value6;
    if (!word0) goto done8;
    if (load<U32>(value6, 12)) goto done6;
done8:;
    if (load<U8>(arg1, 5)) goto done6;
    if (!U32(load<U8>((value2 ? 6243800u : 2432u), 0u))) goto done7;
    if (!value5) goto done9;
    word0 = load<U32>(arg1, 584);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done9;
    arg1 = load<U32>(arg1, 12);
    word0 = arg1;
    if (!word0) goto done6;
    word0 = load<U32>(arg1, 64);
    if (load<U8>(word0, 12)) goto done7;
    goto done6;
done9:;
    if (load<U8>((value2 ? 6243801u : 2433u), 0u)) goto done6;
done7:;
    arg1 = 0u;
    word0 = U32(U32(U32(!value4) | U32(value3 < 100u)) | (U32(load<U8>(5716229u, 0)) ^ 4294967295u)) & 1u;
    if (!(word0)) {
    done6:;
        word0 = newblock(1304u);
        arg1 = localization643(word0, 0u);
        store<U32>(arg1, 0, 4558992u);
    }
    return arg1;
}

// 原函式 7143
U32 owners7143(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 1u);
    store<U32>(input, 0, 4558908u);
    return input;
}

// 原函式 7145
U32 owners7145(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 2u);
    store<U32>(input, 0, 4558824u);
    return input;
}

// 原函式 7147
U32 owners7147(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 3u);
    store<U32>(input, 0, 4558740u);
    return input;
}

// 原函式 7149
U32 owners7149(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 5u);
    store<U32>(input, 0, 4558656u);
    return input;
}

// 原函式 7151
U32 owners7151(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 6u);
    store<U32>(input, 0, 4558572u);
    return input;
}

// 原函式 7153
U32 owners7153(U32 input) {
    store<U8>(5716229u, 0, 1u);
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 7u);
    store<U32>(input, 0, 4558488u);
    return input;
}

// 原函式 7155
U32 owners7155(U32 input) {
    const U32 allocatedblock = newblock(1304u);
    input = localization643(allocatedblock, 8u);
    store<U32>(input, 0, 4558160u);
    return input;
}

// 原函式 7162
void owners7162(U32 input) {
    textview{6562060u}.release();
}

// 原函式 7163
void owners7163(U32 input) {
    textview{6562008u}.release();
}

// 原函式 7169
U32 owners7169(U32 input) {
    const U32 allocatedblock = newblock(1280u);
    input = fillmemory(allocatedblock, 0u, 1280u);
    store<U32>(input, 8, 443412u);
    store<U32>(input, 0, 4558328u);
    owners424((input + 12u));
    store<U32>(input, 447, 0u);
    store<U32>(input, 444, 0u);
    store<U32>(input, 632, 0u);
    store<U32>(input, 584, 0u);
    store<U64>(input, 576, 0ull);
    store<U32>(input, 528, 0u);
    store<U64>(input, 520, 0ull);
    store<U32>(input, 472, 0u);
    store<U64>(input, 464, 0ull);
    store<U32>(input, 456, 4294967295u);
    store<U8>(input, 453, 0u);
    store<U16>(input, 451, 257u);
    store<U32>(input, 640, 443412u);
    store<U16>(input, 636, 256u);
    store<U32>(input, 8, 4428252u);
    owners424((input + 644u));
    store<U32>((input + 1079u), 0u, 0u);
    store<U32>((input + 1076u), 0u, 0u);
    store<U32>((input + 1264u), 0u, 0u);
    store<U32>((input + 1216u), 0u, 0u);
    store<U64>((input + 1208u), 0u, 0ull);
    store<U32>((input + 1160u), 0u, 0u);
    store<U64>((input + 1152u), 0u, 0ull);
    store<U32>((input + 1104u), 0u, 0u);
    store<U64>((input + 1096u), 0u, 0ull);
    store<U32>((input + 1088u), 0u, 4294967295u);
    store<U8>((input + 1085u), 0u, 0u);
    store<U16>((input + 1083u), 0u, 257u);
    store<U32>(input, 1272, 0u);
    store<U16>((input + 1268u), 0u, 256u);
    store<U32>(input, 640, 4428252u);
    store<U32>(input, 0, 4558408u);
    return input;
}

// 原函式 7180
void owners7180(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5704460u, 0)) goto done2;
    input = load<U32>(5704456u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5704456u, 0, 4294967295u);
done2:;
    if (!load<U8>(5704452u, 0)) goto done3;
    input = load<U32>(5704444u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5704420u, 0)) & 1u)) goto done4;
    input = load<U32>(5704412u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5704344u, 0)) & 1u)) goto done5;
    input = load<U32>(5704336u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5704300u, 0)) & 1u)) goto done6;
    input = load<U32>(5704292u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7181
void owners7181(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5704028u, 0)) goto done2;
    input = load<U32>(5704024u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5704024u, 0, 4294967295u);
done2:;
    if (!load<U8>(5704020u, 0)) goto done3;
    input = load<U32>(5704012u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5703988u, 0)) & 1u)) goto done4;
    input = load<U32>(5703980u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5703912u, 0)) & 1u)) goto done5;
    input = load<U32>(5703904u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5703868u, 0)) & 1u)) goto done6;
    input = load<U32>(5703860u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7183
void owners7183(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(5448412u, 0)) goto done2;
    input = load<U32>(5448408u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(5448408u, 0, 4294967295u);
done2:;
    if (!load<U8>(5448404u, 0)) goto done3;
    input = load<U32>(5448396u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(5448372u, 0)) & 1u)) goto done4;
    input = load<U32>(5448364u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5448296u, 0)) & 1u)) goto done5;
    input = load<U32>(5448288u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5448252u, 0)) & 1u)) goto done6;
    input = load<U32>(5448244u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7184
void owners7184(U32 input) {
    if (load<U32>(4655504u, 0)) {
        freeblock(load<U32>(4655492u, 0));
        store<U32>(4655492u, 0, 4428464u);
        store<U32>(4655496u, 0, 0u);
        store<U32>(4655500u, 0, 0u);
        store<U32>(4655504u, 0, 0u);
        store<U32>(4655508u, 0, 0u);
    }
}

// 原函式 7185
void owners7185(U32 input) {
    textview{5419104u}.release();
}

// 原函式 7189
void owners7189(U32 input) {
    store<U32>(input, 0, 4522048u);
    owners805((input + 56u));
    freeblock(input);
}

// 原函式 7199
void owners7199(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6378604u, 0)) goto done2;
    input = load<U32>(6378600u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6378600u, 0, 4294967295u);
done2:;
    if (!load<U8>(6378596u, 0)) goto done3;
    input = load<U32>(6378588u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6378564u, 0)) & 1u)) goto done4;
    input = load<U32>(6378556u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6378488u, 0)) & 1u)) goto done5;
    input = load<U32>(6378480u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6378444u, 0)) & 1u)) goto done6;
    input = load<U32>(6378436u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7200
void owners7200(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6378172u, 0)) goto done2;
    input = load<U32>(6378168u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6378168u, 0, 4294967295u);
done2:;
    if (!load<U8>(6378164u, 0)) goto done3;
    input = load<U32>(6378156u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6378132u, 0)) & 1u)) goto done4;
    input = load<U32>(6378124u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6378056u, 0)) & 1u)) goto done5;
    input = load<U32>(6378048u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6378012u, 0)) & 1u)) goto done6;
    input = load<U32>(6378004u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7206
void owners7206(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6379052u, 0)) goto done2;
    input = load<U32>(6379048u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6379048u, 0, 4294967295u);
done2:;
    if (!load<U8>(6379044u, 0)) goto done3;
    input = load<U32>(6379036u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6379012u, 0)) & 1u)) goto done4;
    input = load<U32>(6379004u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6378936u, 0)) & 1u)) goto done5;
    input = load<U32>(6378928u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6378892u, 0)) & 1u)) goto done6;
    input = load<U32>(6378884u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7213
void owners7213(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6379948u, 0)) goto done2;
    input = load<U32>(6379944u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6379944u, 0, 4294967295u);
done2:;
    if (!load<U8>(6379940u, 0)) goto done3;
    input = load<U32>(6379932u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6379908u, 0)) & 1u)) goto done4;
    input = load<U32>(6379900u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6379832u, 0)) & 1u)) goto done5;
    input = load<U32>(6379824u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6379788u, 0)) & 1u)) goto done6;
    input = load<U32>(6379780u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7214
void owners7214(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6379516u, 0)) goto done2;
    input = load<U32>(6379512u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6379512u, 0, 4294967295u);
done2:;
    if (!load<U8>(6379508u, 0)) goto done3;
    input = load<U32>(6379500u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6379476u, 0)) & 1u)) goto done4;
    input = load<U32>(6379468u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6379400u, 0)) & 1u)) goto done5;
    input = load<U32>(6379392u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6379356u, 0)) & 1u)) goto done6;
    input = load<U32>(6379348u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7219
void owners7219(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6381708u, 0)) goto done2;
    input = load<U32>(6381704u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6381704u, 0, 4294967295u);
done2:;
    if (!load<U8>(6381700u, 0)) goto done3;
    input = load<U32>(6381692u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6381668u, 0)) & 1u)) goto done4;
    input = load<U32>(6381660u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6381592u, 0)) & 1u)) goto done5;
    input = load<U32>(6381584u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6381548u, 0)) & 1u)) goto done6;
    input = load<U32>(6381540u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7221
void owners7221(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6381276u, 0)) goto done2;
    input = load<U32>(6381272u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6381272u, 0, 4294967295u);
done2:;
    if (!load<U8>(6381268u, 0)) goto done3;
    input = load<U32>(6381260u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6381236u, 0)) & 1u)) goto done4;
    input = load<U32>(6381228u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6381160u, 0)) & 1u)) goto done5;
    input = load<U32>(6381152u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6381116u, 0)) & 1u)) goto done6;
    input = load<U32>(6381108u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7228
void owners7228(U32 input) {
    store<U32>(input, 0, 4526236u);
    owners805((input + 56u));
    freeblock(input);
}

// 原函式 7230
void owners7230(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6385612u, 0)) goto done2;
    input = load<U32>(6385608u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6385608u, 0, 4294967295u);
done2:;
    if (!load<U8>(6385604u, 0)) goto done3;
    input = load<U32>(6385596u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6385572u, 0)) & 1u)) goto done4;
    input = load<U32>(6385564u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6385496u, 0)) & 1u)) goto done5;
    input = load<U32>(6385488u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6385452u, 0)) & 1u)) goto done6;
    input = load<U32>(6385444u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7231
void owners7231(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6385180u, 0)) goto done2;
    input = load<U32>(6385176u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6385176u, 0, 4294967295u);
done2:;
    if (!load<U8>(6385172u, 0)) goto done3;
    input = load<U32>(6385164u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6385140u, 0)) & 1u)) goto done4;
    input = load<U32>(6385132u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6385064u, 0)) & 1u)) goto done5;
    input = load<U32>(6385056u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6385020u, 0)) & 1u)) goto done6;
    input = load<U32>(6385012u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7232
void owners7232(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6384748u, 0)) goto done2;
    input = load<U32>(6384744u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6384744u, 0, 4294967295u);
done2:;
    if (!load<U8>(6384740u, 0)) goto done3;
    input = load<U32>(6384732u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6384708u, 0)) & 1u)) goto done4;
    input = load<U32>(6384700u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6384632u, 0)) & 1u)) goto done5;
    input = load<U32>(6384624u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6384588u, 0)) & 1u)) goto done6;
    input = load<U32>(6384580u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7234
void owners7234(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6386476u, 0)) goto done2;
    input = load<U32>(6386472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6386472u, 0, 4294967295u);
done2:;
    if (!load<U8>(6386468u, 0)) goto done3;
    input = load<U32>(6386460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6386436u, 0)) & 1u)) goto done4;
    input = load<U32>(6386428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6386360u, 0)) & 1u)) goto done5;
    input = load<U32>(6386352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6386316u, 0)) & 1u)) goto done6;
    input = load<U32>(6386308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7235
void owners7235(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6386044u, 0)) goto done2;
    input = load<U32>(6386040u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6386040u, 0, 4294967295u);
done2:;
    if (!load<U8>(6386036u, 0)) goto done3;
    input = load<U32>(6386028u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6386004u, 0)) & 1u)) goto done4;
    input = load<U32>(6385996u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6385928u, 0)) & 1u)) goto done5;
    input = load<U32>(6385920u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6385884u, 0)) & 1u)) goto done6;
    input = load<U32>(6385876u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7246
void owners7246(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6387476u, 0)) goto done2;
    input = load<U32>(6387472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6387472u, 0, 4294967295u);
done2:;
    if (!load<U8>(6387468u, 0)) goto done3;
    input = load<U32>(6387460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6387436u, 0)) & 1u)) goto done4;
    input = load<U32>(6387428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6387360u, 0)) & 1u)) goto done5;
    input = load<U32>(6387352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6387316u, 0)) & 1u)) goto done6;
    input = load<U32>(6387308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7247
void owners7247(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6387044u, 0)) goto done2;
    input = load<U32>(6387040u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6387040u, 0, 4294967295u);
done2:;
    if (!load<U8>(6387036u, 0)) goto done3;
    input = load<U32>(6387028u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6387004u, 0)) & 1u)) goto done4;
    input = load<U32>(6386996u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6386928u, 0)) & 1u)) goto done5;
    input = load<U32>(6386920u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6386884u, 0)) & 1u)) goto done6;
    input = load<U32>(6386876u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7250
void owners7250(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6388780u, 0)) goto done2;
    input = load<U32>(6388776u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6388776u, 0, 4294967295u);
done2:;
    if (!load<U8>(6388772u, 0)) goto done3;
    input = load<U32>(6388764u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6388740u, 0)) & 1u)) goto done4;
    input = load<U32>(6388732u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6388664u, 0)) & 1u)) goto done5;
    input = load<U32>(6388656u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6388620u, 0)) & 1u)) goto done6;
    input = load<U32>(6388612u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7251
void owners7251(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6388348u, 0)) goto done2;
    input = load<U32>(6388344u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6388344u, 0, 4294967295u);
done2:;
    if (!load<U8>(6388340u, 0)) goto done3;
    input = load<U32>(6388332u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6388308u, 0)) & 1u)) goto done4;
    input = load<U32>(6388300u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6388232u, 0)) & 1u)) goto done5;
    input = load<U32>(6388224u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6388188u, 0)) & 1u)) goto done6;
    input = load<U32>(6388180u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7252
void owners7252(U32 input) {
    textview{5983992u}.release();
}

// 原函式 7253
void owners7253(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6387916u, 0)) goto done2;
    input = load<U32>(6387912u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6387912u, 0, 4294967295u);
done2:;
    if (!load<U8>(6387908u, 0)) goto done3;
    input = load<U32>(6387900u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6387876u, 0)) & 1u)) goto done4;
    input = load<U32>(6387868u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6387800u, 0)) & 1u)) goto done5;
    input = load<U32>(6387792u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6387756u, 0)) & 1u)) goto done6;
    input = load<U32>(6387748u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7254
void owners7254(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real2;
    U32 frame = 0, value14 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 framebase;
    U32 word0, word1;
    F64 value19 = 0;
    frame = clientmem::pushframe(240);
    if (load<U8>(arg3, 12)) {
        value5 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value3 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
            value3 = value3 * 0.0f;
            store<F32>(arg2, 8, (value3 + ((value4 * 0.8414709568023682f) + (value5 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value3 + ((value4 * 0.5403022766113281f) + (value5 * -0.8414709568023682f))));
            value3 = load<F32>(arg2, 20);
            value5 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value3 + ((value5 * 0.0f) + (value4 * 0.0f))));
            value3 = value3 * 0.0f;
            store<F32>(arg2, 12, (value3 + ((value5 * 0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value3 + ((value5 * 0.5403022766113281f) + (value4 * -0.8414709568023682f))));
            goto done3;
        }
        value3 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
        value3 = value3 * 0.0f;
        store<F32>(arg2, 8, (value3 + (value4 + (value5 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value3 + ((value4 * 6.123234e-17f) - value5)));
        value4 = load<F32>(arg2, 20);
        value3 = value4 * 0.0f;
        value6 = load<F32>(arg2, 4);
        real2 = value6 * 6.123234e-17f;
        value5 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value3 + (real2 - value5)));
        store<F32>(arg2, 20, (value4 + ((value6 * 0.0f) + (value5 * 0.0f))));
        store<F32>(arg2, 12, (value3 + (value6 + (value5 * 6.123234e-17f))));
    done3:;
        store<U8>(arg2, 48, 1u);
    }
    savecanvas(load<U32>(arg2, 228));
    value18 = copymemory(((frame + 48u) | 4u), arg2, 184u);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value14 = U32(load<U8>(arg3, 9));
    value16 = U32(load<U8>(arg3, 10));
    value17 = U32(load<U8>(arg3, 11));
    arg1 = U32(load<U8>(arg3, 8));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value7 = value9 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value5 = value6 * 0.0f;
    value4 = value3 + (value7 + value5);
    value3 = value3 * 0.0f;
    value10 = value3 + (value9 + value5);
    value3 = value3 + (value7 + value6);
    value11 = value3 * 0.0f;
    store<F32>(arg2, 16, (value4 + ((value10 * -15.0f) + value11)));
    value12 = value4 * 0.0f;
    store<F32>(arg2, 8, (value12 + ((value10 * 0.0f) + value3)));
    value3 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = value8 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value4 = value7 * 0.0f;
    value6 = value3 + (value9 + value4);
    value5 = value6 * 0.0f;
    value3 = value3 * 0.0f;
    value8 = value3 + (value8 + value4);
    value4 = value3 + (value9 + value7);
    value3 = value4 * 0.0f;
    store<F32>(arg2, 4, (value5 + (value8 + value3)));
    store<F32>(arg2, 0, (value12 + (value10 + value11)));
    store<F32>(arg2, 20, (value6 + ((value8 * -15.0f) + value3)));
    store<F32>(arg2, 12, (value5 + ((value8 * 0.0f) + value4)));
    value7 = 1.0f - (F32((F64(value17) / 255.0)));
    value5 = F32((F64(value16) / 255.0));
    value3 = ((value7 * 0.3019607961177826f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done7;
    }
    word0 = 0u;
done7:;
    value16 = word0;
    value4 = F32((F64(value14) / 255.0));
    value3 = ((value7 * 0.30980393290519714f) + value4) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word0 = 0u;
done9:;
    value17 = word0;
    value3 = F32((F64(arg1) / 255.0));
    value6 = ((value7 * 0.8196078538894653f) + value3) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done11;
    }
    word0 = 0u;
done11:;
    arg3 = word0;
    if (!(U32(load<U8>(6387920u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6387892u, 0, 4294967295u);
        store<U32>(6387868u, 0, 6387804u);
        store<U32>(6387792u, 0, 6387760u);
        store<U32>(6387748u, 0, 6387492u);
        store<U64>(6387884u, 0, 4ull);
        store<U64>(6387872u, 0, 137438953472ull);
        store<U64>(6387796u, 0, 274877906944ull);
        store<U64>(6387752u, 0, 274877906944ull);
        store<U8>(6387898u, 0, 0u);
        store<U16>(6387880u, 0, 0u);
        store<U16>(6387896u, 0, 0u);
        store<U8>(6387916u, 0, 0u);
        store<U8>(6387912u, 0, 0u);
        store<U8>(6387908u, 0, 0u);
        store<U8>(6387900u, 0, 0u);
        store<U32>(6387892u, 0, 0u);
        store<U64>(framebase, 0, 13880094051555868672ull);
        browserhooks395(6387748u, framebase);
        store<U8>(framebase, 13, 0u);
        browserhooks380(6387792u, (framebase + 13u));
        if (((U32(load<U8>(6387896u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6387896u, 0, 0u);
        }
        store<U32>(6387884u, 0, 4u);
        if (load<U8>(6387908u, 0)) {
            value14 = load<U32>(6387900u, 0);
            if (!value14) goto done16;
            arg1 = load<U32>(value14, 0);
            store<U32>(value14, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done16;
            indirect371((value14 + 4u));
            freeblock(value14);
        done16:;
            store<U8>(6387908u, 0, 0u);
        }
        if (load<U8>(6387916u, 0)) {
            arg1 = load<U32>(6387912u, 0);
            if (arg1 != 4294967295u) {
                releasepathid(arg1);
                store<U32>(6387912u, 0, 4294967295u);
            }
            store<U8>(6387916u, 0, 0u);
        }
        recordwriters387(6387492u);
        arg1 = browserhooks421(6387748u, 2u);
        store<U64>(arg1, 8, 4656722014701092864ull);
        store<U64>(arg1, 0, 1114636288ull);
        store<U8>(framebase, 14, 2u);
        browserhooks380(6387792u, (framebase + 14u));
        store<U32>(6387888u, 0, (load<U32>(6387888u, 0) | 2u));
        if (load<U8>(6387908u, 0)) {
            value14 = load<U32>(6387900u, 0);
            if (!value14) goto done20;
            arg1 = load<U32>(value14, 0);
            store<U32>(value14, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done20;
            indirect371((value14 + 4u));
            freeblock(value14);
        done20:;
            store<U8>(6387908u, 0, 0u);
        }
        if (load<U8>(6387916u, 0)) {
            arg1 = load<U32>(6387912u, 0);
            if (arg1 != 4294967295u) {
                releasepathid(arg1);
                store<U32>(6387912u, 0, 4294967295u);
            }
            store<U8>(6387916u, 0, 0u);
        }
        arg1 = load<U32>(6387796u, 0);
        if (!arg1) goto done23;
        word0 = (arg1 + load<U32>(6387792u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done23;
        recordwriters387(6387492u);
        store<U8>(framebase, 15, 5u);
        browserhooks380(6387792u, (framebase + 15u));
    done23:;
        if (load<U8>(6387908u, 0)) {
            value14 = load<U32>(6387900u, 0);
            if (!value14) goto done25;
            arg1 = load<U32>(value14, 0);
            store<U32>(value14, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done25;
            indirect371((value14 + 4u));
            freeblock(value14);
        done25:;
            store<U8>(6387908u, 0, 0u);
        }
        if (load<U8>(6387916u, 0)) {
            arg1 = load<U32>(6387912u, 0);
            if (arg1 != 4294967295u) {
                releasepathid(arg1);
                store<U32>(6387912u, 0, 4294967295u);
            }
            store<U8>(6387916u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6387920u, 0, 1u);
    }
    if (!(U32(load<U8>(6388352u, 0)) & 1u)) {
        browserhooks403(6387924u, 6387492u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6388352u, 0, 1u);
    }
    if (!(U32(load<U8>(6388784u, 0)) & 1u)) {
        browserhooks403(6388356u, 6387492u, 10.0f, 1u, 1u, 1.0f);
        store<U8>(6388784u, 0, 1u);
    }
    word0 = frame;
    value19 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done30;
    }
    word1 = 0u;
done30:;
    arg1 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value19 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done32;
    }
    word1 = 0u;
done32:;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value19 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done34;
    }
    word1 = 0u;
done34:;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, arg1);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 20u));
    arg1 = owners382(6387492u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6387880u, 0)));
    }
    arg1 = owners382(6388356u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6388744u, 0)));
    }
    store<U8>(frame, 18, value16);
    store<U8>(frame, 33, value17);
    store<U8>(frame, 32, arg3);
    store<U8>(frame, 34, value16);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6387492u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6387880u, 0)));
    }
    arg1 = owners382(6387924u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6388312u, 0)));
    }
    word0 = frame;
    value5 = ((value7 * 0.42352941632270813f) + value5) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done40;
    }
    word1 = 0u;
done40:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value4 = ((value7 * 0.4627451002597809f) + value4) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done42;
    }
    word1 = 0u;
done42:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value7 * 0.8313725590705872f) + value3) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done44;
    }
    word1 = 0u;
done44:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 25.0f, 0.0f, 2.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 18.0f, 0.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 9.0f, 0.0f, 4.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value18, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 240);
}

// 原函式 7259
void owners7259(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6390540u, 0)) goto done2;
    input = load<U32>(6390536u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6390536u, 0, 4294967295u);
done2:;
    if (!load<U8>(6390532u, 0)) goto done3;
    input = load<U32>(6390524u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6390500u, 0)) & 1u)) goto done4;
    input = load<U32>(6390492u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6390424u, 0)) & 1u)) goto done5;
    input = load<U32>(6390416u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6390380u, 0)) & 1u)) goto done6;
    input = load<U32>(6390372u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7260
void owners7260(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6390108u, 0)) goto done2;
    input = load<U32>(6390104u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6390104u, 0, 4294967295u);
done2:;
    if (!load<U8>(6390100u, 0)) goto done3;
    input = load<U32>(6390092u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6390068u, 0)) & 1u)) goto done4;
    input = load<U32>(6390060u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6389992u, 0)) & 1u)) goto done5;
    input = load<U32>(6389984u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6389948u, 0)) & 1u)) goto done6;
    input = load<U32>(6389940u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7263
void owners7263(U32 input) {
    textview{5983980u}.release();
}

// 原函式 7271
void owners7271(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6391428u, 0)) goto done2;
    input = load<U32>(6391424u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6391424u, 0, 4294967295u);
done2:;
    if (!load<U8>(6391420u, 0)) goto done3;
    input = load<U32>(6391412u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6391388u, 0)) & 1u)) goto done4;
    input = load<U32>(6391380u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6391312u, 0)) & 1u)) goto done5;
    input = load<U32>(6391304u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6391268u, 0)) & 1u)) goto done6;
    input = load<U32>(6391260u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7273
void owners7273(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6390996u, 0)) goto done2;
    input = load<U32>(6390992u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6390992u, 0, 4294967295u);
done2:;
    if (!load<U8>(6390988u, 0)) goto done3;
    input = load<U32>(6390980u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6390956u, 0)) & 1u)) goto done4;
    input = load<U32>(6390948u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6390880u, 0)) & 1u)) goto done5;
    input = load<U32>(6390872u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6390836u, 0)) & 1u)) goto done6;
    input = load<U32>(6390828u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7276
void owners7276(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6392308u, 0)) goto done2;
    input = load<U32>(6392304u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6392304u, 0, 4294967295u);
done2:;
    if (!load<U8>(6392300u, 0)) goto done3;
    input = load<U32>(6392292u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6392268u, 0)) & 1u)) goto done4;
    input = load<U32>(6392260u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6392192u, 0)) & 1u)) goto done5;
    input = load<U32>(6392184u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6392148u, 0)) & 1u)) goto done6;
    input = load<U32>(6392140u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7277
void owners7277(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6391876u, 0)) goto done2;
    input = load<U32>(6391872u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6391872u, 0, 4294967295u);
done2:;
    if (!load<U8>(6391868u, 0)) goto done3;
    input = load<U32>(6391860u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6391836u, 0)) & 1u)) goto done4;
    input = load<U32>(6391828u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6391760u, 0)) & 1u)) goto done5;
    input = load<U32>(6391752u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6391716u, 0)) & 1u)) goto done6;
    input = load<U32>(6391708u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7280
void owners7280(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6393188u, 0)) goto done2;
    input = load<U32>(6393184u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6393184u, 0, 4294967295u);
done2:;
    if (!load<U8>(6393180u, 0)) goto done3;
    input = load<U32>(6393172u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6393148u, 0)) & 1u)) goto done4;
    input = load<U32>(6393140u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6393072u, 0)) & 1u)) goto done5;
    input = load<U32>(6393064u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6393028u, 0)) & 1u)) goto done6;
    input = load<U32>(6393020u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7281
void owners7281(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6392756u, 0)) goto done2;
    input = load<U32>(6392752u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6392752u, 0, 4294967295u);
done2:;
    if (!load<U8>(6392748u, 0)) goto done3;
    input = load<U32>(6392740u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6392716u, 0)) & 1u)) goto done4;
    input = load<U32>(6392708u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6392640u, 0)) & 1u)) goto done5;
    input = load<U32>(6392632u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6392596u, 0)) & 1u)) goto done6;
    input = load<U32>(6392588u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7285
void owners7285(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6394060u, 0)) goto done2;
    input = load<U32>(6394056u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6394056u, 0, 4294967295u);
done2:;
    if (!load<U8>(6394052u, 0)) goto done3;
    input = load<U32>(6394044u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6394020u, 0)) & 1u)) goto done4;
    input = load<U32>(6394012u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6393944u, 0)) & 1u)) goto done5;
    input = load<U32>(6393936u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6393900u, 0)) & 1u)) goto done6;
    input = load<U32>(6393892u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7286
void owners7286(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6393628u, 0)) goto done2;
    input = load<U32>(6393624u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6393624u, 0, 4294967295u);
done2:;
    if (!load<U8>(6393620u, 0)) goto done3;
    input = load<U32>(6393612u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6393588u, 0)) & 1u)) goto done4;
    input = load<U32>(6393580u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6393512u, 0)) & 1u)) goto done5;
    input = load<U32>(6393504u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6393468u, 0)) & 1u)) goto done6;
    input = load<U32>(6393460u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7289
void owners7289(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6395364u, 0)) goto done2;
    input = load<U32>(6395360u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6395360u, 0, 4294967295u);
done2:;
    if (!load<U8>(6395356u, 0)) goto done3;
    input = load<U32>(6395348u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6395324u, 0)) & 1u)) goto done4;
    input = load<U32>(6395316u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6395248u, 0)) & 1u)) goto done5;
    input = load<U32>(6395240u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6395204u, 0)) & 1u)) goto done6;
    input = load<U32>(6395196u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7290
void owners7290(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6394932u, 0)) goto done2;
    input = load<U32>(6394928u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6394928u, 0, 4294967295u);
done2:;
    if (!load<U8>(6394924u, 0)) goto done3;
    input = load<U32>(6394916u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6394892u, 0)) & 1u)) goto done4;
    input = load<U32>(6394884u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6394816u, 0)) & 1u)) goto done5;
    input = load<U32>(6394808u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6394772u, 0)) & 1u)) goto done6;
    input = load<U32>(6394764u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7291
void owners7291(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6394500u, 0)) goto done2;
    input = load<U32>(6394496u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6394496u, 0, 4294967295u);
done2:;
    if (!load<U8>(6394492u, 0)) goto done3;
    input = load<U32>(6394484u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6394460u, 0)) & 1u)) goto done4;
    input = load<U32>(6394452u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6394384u, 0)) & 1u)) goto done5;
    input = load<U32>(6394376u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6394340u, 0)) & 1u)) goto done6;
    input = load<U32>(6394332u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7292
void owners7292(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, real1;
    arg1 = clientmem::pushframe(480);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value11 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.06666667014360428f;
    value12 = (value11 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done4;
    }
    word0 = 0u;
done4:;
    value6 = word0;
    value12 = (value11 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done6;
    }
    word0 = 0u;
done6:;
    value7 = word0;
    value11 = (value11 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done8;
    }
    word0 = 0u;
done8:;
    value8 = word0;
    if (load<U8>(arg3, 28)) {
        if (!(U32(load<U8>(6394504u, 0)) & 1u)) {
            frame = clientmem::pushframe(16);
            arg3 = arg1 + 48u;
            store<U16>(arg3, 404, 0u);
            store<U32>(arg3, 400, 4294967295u);
            store<U16>(arg3, 388, 0u);
            store<U64>(arg3, 260, 274877906944ull);
            store<U8>(arg3, 420, 0u);
            store<U8>(arg3, 408, 0u);
            store<U64>(arg3, 392, 4ull);
            store<U8>(arg3, 406, 0u);
            store<U32>(arg3, 376, (arg3 + 312u));
            value5 = arg3 + 300u;
            store<U32>(value5, 0, (arg3 + 268u));
            store<U64>(arg3, 380, 137438953472ull);
            store<U64>(arg3, 304, 274877906944ull);
            store<U8>(arg3, 424, 0u);
            store<U8>(arg3, 416, 0u);
            store<U32>(arg3, 256, arg3);
            store<U64>(frame, 0, 13880094054787579904ull);
            store<U32>(arg3, 400, 0u);
            value9 = arg3 + 256u;
            browserhooks395(value9, frame);
            store<U8>(frame, 15, 0u);
            browserhooks380(value5, (frame + 15u));
            if (((U32(load<U8>(arg3, 404)) - 1u) & 255u) <= 1u) {
                store<U8>(arg3, 404, 0u);
            }
            store<U32>(arg3, 392, 4u);
            if (load<U8>(arg3, 416)) {
                value3 = load<U32>(arg3, 408);
                if (!value3) goto done15;
                value10 = load<U32>(value3, 0);
                store<U32>(value3, 0, (value10 - 1u));
                if (value10 != 1u) goto done15;
                indirect371((value3 + 4u));
                freeblock(value3);
            done15:;
                store<U8>(arg3, 416, 0u);
            }
            if (load<U8>(arg3, 424)) {
                value3 = load<U32>(arg3, 420);
                if (value3 != 4294967295u) {
                    releasepathid(value3);
                    store<U32>(arg3, 420, 4294967295u);
                }
                store<U8>(arg3, 424, 0u);
            }
            store<U64>(frame, 0, 4656722015785320448ull);
            recordwriters387(arg3);
            browserhooks395(value9, frame);
            store<U8>(frame, 15, 1u);
            browserhooks380(value5, (frame + 15u));
            store<U32>(arg3, 396, (load<U32>(arg3, 396) | 1u));
            if (load<U8>(arg3, 416)) {
                value3 = load<U32>(arg3, 408);
                if (!value3) goto done19;
                value5 = load<U32>(value3, 0);
                store<U32>(value3, 0, (value5 - 1u));
                if (value5 != 1u) goto done19;
                indirect371((value3 + 4u));
                freeblock(value3);
            done19:;
                store<U8>(arg3, 416, 0u);
            }
            if (load<U8>(arg3, 424)) {
                value3 = load<U32>(arg3, 420);
                if (value3 != 4294967295u) {
                    releasepathid(value3);
                    store<U32>(arg3, 420, 4294967295u);
                }
                store<U8>(arg3, 424, 0u);
            }
            clientmem::popframe(frame, 16);
            browserhooks403(6394076u, arg3, 4.0f, 1u, 1u, 1.0f);
            owners443(arg3);
            store<U8>(6394504u, 0, 1u);
        }
        store<U64>((arg1 + 64u), 0u, load<U64>(arg2, 16));
        store<U64>(arg1, 56, load<U64>(arg2, 8));
        store<U64>(arg1, 48, load<U64>(arg2, 0));
        store<U8>(arg2, 48, 1u);
        value12 = load<F32>(arg2, 16);
        value13 = value12 * 0.0f;
        value14 = load<F32>(arg2, 0);
        value11 = load<F32>(arg2, 8);
        store<F32>(arg2, 0, (value13 + (value14 + (value11 * 0.0f))));
        real1 = value13;
        value13 = value14 * 0.0f;
        store<F32>(arg2, 8, (real1 + (value11 + value13)));
        store<F32>(arg2, 16, (value12 + (value13 + (value11 * -4.0f))));
        value12 = load<F32>(arg2, 20);
        value13 = value12 * 0.0f;
        value14 = load<F32>(arg2, 4);
        value11 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value13 + (value14 + (value11 * 0.0f))));
        real1 = value13;
        value13 = value14 * 0.0f;
        store<F32>(arg2, 12, (real1 + (value11 + value13)));
        store<F32>(arg2, 20, (value12 + (value13 + (value11 * -4.0f))));
        store<U8>(arg1, 22, value6);
        store<U8>(arg1, 41, value7);
        store<U8>(arg1, 40, value8);
        store<U8>(arg1, 42, value6);
        store<U16>(arg1, 20, U32(load<U16>(arg1, 40)));
        setfillcolor(arg2, (arg1 + 20u));
        arg3 = owners382(6394076u);
        if (load<U32>(arg3, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(arg3, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6394464u, 0)));
        }
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 20);
        value12 = load<F32>(arg2, 4);
        value13 = value12 * 0.0f;
        value14 = load<F32>(arg2, 12);
        value15 = value14 * 0.0f;
        store<F32>(arg2, 20, (value11 + (value13 + value15)));
        value16 = load<F32>(arg2, 16);
        value17 = load<F32>(arg2, 0);
        value18 = value17 * 0.0f;
        value19 = load<F32>(arg2, 8);
        value20 = value19 * 0.0f;
        store<F32>(arg2, 16, (value16 + (value18 + value20)));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 12, (value11 + (value13 + value14)));
        value13 = value16 * 0.0f;
        store<F32>(arg2, 8, (value13 + (value18 + value19)));
        store<F32>(arg2, 4, (value11 + (value15 - value12)));
        store<F32>(arg2, 0, (value13 + (value20 - value17)));
        arg3 = owners382(6394076u);
        if (load<U32>(arg3, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(arg3, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6394464u, 0)));
        }
        store<U64>(arg2, 0, load<U64>(arg1, 48));
        store<U64>(arg2, 16, (load<U64>((arg1 + 64u), 0u)));
        store<U64>(arg2, 8, load<U64>(arg1, 56));
        store<U8>(arg2, 48, 1u);
        goto done10;
    }
    if (!(U32(load<U8>(6394936u, 0)) & 1u)) {
        frame = clientmem::pushframe(16);
        store<U32>(6394908u, 0, 4294967295u);
        store<U32>(6394884u, 0, 6394820u);
        store<U32>(6394808u, 0, 6394776u);
        store<U32>(6394764u, 0, 6394508u);
        store<U64>(6394900u, 0, 4ull);
        store<U64>(6394888u, 0, 137438953472ull);
        store<U64>(6394812u, 0, 274877906944ull);
        store<U64>(6394768u, 0, 274877906944ull);
        store<U8>(6394914u, 0, 0u);
        store<U16>(6394896u, 0, 0u);
        store<U16>(6394912u, 0, 0u);
        store<U8>(6394932u, 0, 0u);
        store<U8>(6394928u, 0, 0u);
        store<U8>(6394924u, 0, 0u);
        store<U8>(6394916u, 0, 0u);
        store<U32>(6394908u, 0, 0u);
        store<U64>(frame, 0, 13916122848574832640ull);
        browserhooks395(6394764u, frame);
        store<U8>(frame, 12, 0u);
        browserhooks380(6394808u, (frame + 12u));
        if (((U32(load<U8>(6394912u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6394912u, 0, 0u);
        }
        store<U32>(6394900u, 0, 4u);
        if (load<U8>(6394924u, 0)) {
            value3 = load<U32>(6394916u, 0);
            if (!value3) goto done27;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done27;
            indirect371((value3 + 4u));
            freeblock(value3);
        done27:;
            store<U8>(6394924u, 0, 0u);
        }
        if (load<U8>(6394932u, 0)) {
            value3 = load<U32>(6394928u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6394928u, 0, 4294967295u);
            }
            store<U8>(6394932u, 0, 0u);
        }
        recordwriters387(6394508u);
        value3 = browserhooks421(6394764u, 2u);
        store<U64>(value3, 8, 4692750811720056832ull);
        store<U64>(value3, 0, 1090519040ull);
        store<U8>(frame, 13, 2u);
        browserhooks380(6394808u, (frame + 13u));
        store<U32>(6394904u, 0, (load<U32>(6394904u, 0) | 2u));
        if (load<U8>(6394924u, 0)) {
            value3 = load<U32>(6394916u, 0);
            if (!value3) goto done31;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done31;
            indirect371((value3 + 4u));
            freeblock(value3);
        done31:;
            store<U8>(6394924u, 0, 0u);
        }
        if (load<U8>(6394932u, 0)) {
            value3 = load<U32>(6394928u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6394928u, 0, 4294967295u);
            }
            store<U8>(6394932u, 0, 0u);
        }
        recordwriters387(6394508u);
        value3 = browserhooks421(6394764u, 2u);
        store<U64>(value3, 8, 13916122848574832640ull);
        store<U64>(value3, 0, 3238002688ull);
        store<U8>(frame, 14, 2u);
        browserhooks380(6394808u, (frame + 14u));
        store<U32>(6394904u, 0, (load<U32>(6394904u, 0) | 2u));
        if (load<U8>(6394924u, 0)) {
            value3 = load<U32>(6394916u, 0);
            if (!value3) goto done35;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done35;
            indirect371((value3 + 4u));
            freeblock(value3);
        done35:;
            store<U8>(6394924u, 0, 0u);
        }
        if (load<U8>(6394932u, 0)) {
            value3 = load<U32>(6394928u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6394928u, 0, 4294967295u);
            }
            store<U8>(6394932u, 0, 0u);
        }
        value3 = load<U32>(6394812u, 0);
        if (!value3) goto done38;
        word0 = (value3 + load<U32>(6394808u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done38;
        recordwriters387(6394508u);
        store<U8>(frame, 15, 5u);
        browserhooks380(6394808u, (frame + 15u));
    done38:;
        if (load<U8>(6394924u, 0)) {
            value3 = load<U32>(6394916u, 0);
            if (!value3) goto done40;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done40;
            indirect371((value3 + 4u));
            freeblock(value3);
        done40:;
            store<U8>(6394924u, 0, 0u);
        }
        if (load<U8>(6394932u, 0)) {
            value3 = load<U32>(6394928u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6394928u, 0, 4294967295u);
            }
            store<U8>(6394932u, 0, 0u);
        }
        clientmem::popframe(frame, 16);
        store<U8>(6394936u, 0, 1u);
    }
    if (!(U32(load<U8>(6395368u, 0)) & 1u)) {
        browserhooks403(6394940u, 6394508u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6395368u, 0, 1u);
    }
    savecanvas(load<U32>(arg2, 228));
    frame = copymemory(((arg1 + 48u) | 4u), arg2, 184u);
    store<U8>(arg1, 18, value6);
    store<U8>(arg1, 33, value7);
    store<U8>(arg1, 32, value8);
    store<U8>(arg1, 34, value6);
    store<U16>(arg1, 16, U32(load<U16>(arg1, 32)));
    setfillcolor(arg2, (arg1 + 16u));
    value6 = owners382(6394508u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6394896u, 0)));
    }
    value6 = owners382(6394940u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6395328u, 0)));
    }
    owners1010(arg2, 6394508u);
    value6 = U32(load<U8>(arg3, 8));
    value3 = U32(load<U8>(arg3, 9));
    word0 = arg1;
    value11 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.9333333373069763f;
    value12 = (value11 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done46;
    }
    word1 = 0u;
done46:;
    value7 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value12 = (value11 + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done48;
    }
    word1 = 0u;
done48:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value11 = (value11 + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done50;
    }
    word1 = 0u;
done50:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, value7);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    beginpath(load<U32>(arg2, 228));
    value11 = load<F32>(arg3, 36);
    value12 = load<F32>(arg3, 32);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), value12, (value11 * 5.0f), 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    arg2 = copymemory(arg2, frame, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
done10:;
    clientmem::popframe(arg1, 480);
}

// 原函式 7294
void owners7294(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6396692u, 0)) goto done2;
    input = load<U32>(6396688u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6396688u, 0, 4294967295u);
done2:;
    if (!load<U8>(6396684u, 0)) goto done3;
    input = load<U32>(6396676u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6396652u, 0)) & 1u)) goto done4;
    input = load<U32>(6396644u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6396576u, 0)) & 1u)) goto done5;
    input = load<U32>(6396568u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6396532u, 0)) & 1u)) goto done6;
    input = load<U32>(6396524u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7295
void owners7295(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6396260u, 0)) goto done2;
    input = load<U32>(6396256u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6396256u, 0, 4294967295u);
done2:;
    if (!load<U8>(6396252u, 0)) goto done3;
    input = load<U32>(6396244u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6396220u, 0)) & 1u)) goto done4;
    input = load<U32>(6396212u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6396144u, 0)) & 1u)) goto done5;
    input = load<U32>(6396136u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6396100u, 0)) & 1u)) goto done6;
    input = load<U32>(6396092u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7296
void owners7296(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6395828u, 0)) goto done2;
    input = load<U32>(6395824u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6395824u, 0, 4294967295u);
done2:;
    if (!load<U8>(6395820u, 0)) goto done3;
    input = load<U32>(6395812u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6395788u, 0)) & 1u)) goto done4;
    input = load<U32>(6395780u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6395712u, 0)) & 1u)) goto done5;
    input = load<U32>(6395704u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6395668u, 0)) & 1u)) goto done6;
    input = load<U32>(6395660u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7299
void owners7299(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6400164u, 0)) goto done2;
    input = load<U32>(6400160u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6400160u, 0, 4294967295u);
done2:;
    if (!load<U8>(6400156u, 0)) goto done3;
    input = load<U32>(6400148u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6400124u, 0)) & 1u)) goto done4;
    input = load<U32>(6400116u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6400048u, 0)) & 1u)) goto done5;
    input = load<U32>(6400040u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6400004u, 0)) & 1u)) goto done6;
    input = load<U32>(6399996u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7300
void owners7300(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6399732u, 0)) goto done2;
    input = load<U32>(6399728u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6399728u, 0, 4294967295u);
done2:;
    if (!load<U8>(6399724u, 0)) goto done3;
    input = load<U32>(6399716u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6399692u, 0)) & 1u)) goto done4;
    input = load<U32>(6399684u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6399616u, 0)) & 1u)) goto done5;
    input = load<U32>(6399608u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6399572u, 0)) & 1u)) goto done6;
    input = load<U32>(6399564u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7301
void owners7301(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6399300u, 0)) goto done2;
    input = load<U32>(6399296u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6399296u, 0, 4294967295u);
done2:;
    if (!load<U8>(6399292u, 0)) goto done3;
    input = load<U32>(6399284u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6399260u, 0)) & 1u)) goto done4;
    input = load<U32>(6399252u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6399184u, 0)) & 1u)) goto done5;
    input = load<U32>(6399176u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6399140u, 0)) & 1u)) goto done6;
    input = load<U32>(6399132u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7302
void owners7302(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6398868u, 0)) goto done2;
    input = load<U32>(6398864u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6398864u, 0, 4294967295u);
done2:;
    if (!load<U8>(6398860u, 0)) goto done3;
    input = load<U32>(6398852u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6398828u, 0)) & 1u)) goto done4;
    input = load<U32>(6398820u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6398752u, 0)) & 1u)) goto done5;
    input = load<U32>(6398744u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6398708u, 0)) & 1u)) goto done6;
    input = load<U32>(6398700u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7303
void owners7303(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6398436u, 0)) goto done2;
    input = load<U32>(6398432u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6398432u, 0, 4294967295u);
done2:;
    if (!load<U8>(6398428u, 0)) goto done3;
    input = load<U32>(6398420u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6398396u, 0)) & 1u)) goto done4;
    input = load<U32>(6398388u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6398320u, 0)) & 1u)) goto done5;
    input = load<U32>(6398312u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6398276u, 0)) & 1u)) goto done6;
    input = load<U32>(6398268u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7305
void owners7305(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6398004u, 0)) goto done2;
    input = load<U32>(6398000u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6398000u, 0, 4294967295u);
done2:;
    if (!load<U8>(6397996u, 0)) goto done3;
    input = load<U32>(6397988u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6397964u, 0)) & 1u)) goto done4;
    input = load<U32>(6397956u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6397888u, 0)) & 1u)) goto done5;
    input = load<U32>(6397880u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6397844u, 0)) & 1u)) goto done6;
    input = load<U32>(6397836u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7306
void owners7306(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6397572u, 0)) goto done2;
    input = load<U32>(6397568u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6397568u, 0, 4294967295u);
done2:;
    if (!load<U8>(6397564u, 0)) goto done3;
    input = load<U32>(6397556u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6397532u, 0)) & 1u)) goto done4;
    input = load<U32>(6397524u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6397456u, 0)) & 1u)) goto done5;
    input = load<U32>(6397448u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6397412u, 0)) & 1u)) goto done6;
    input = load<U32>(6397404u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7307
void owners7307(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6397140u, 0)) goto done2;
    input = load<U32>(6397136u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6397136u, 0, 4294967295u);
done2:;
    if (!load<U8>(6397132u, 0)) goto done3;
    input = load<U32>(6397124u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6397100u, 0)) & 1u)) goto done4;
    input = load<U32>(6397092u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6397024u, 0)) & 1u)) goto done5;
    input = load<U32>(6397016u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6396980u, 0)) & 1u)) goto done6;
    input = load<U32>(6396972u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7313
void owners7313(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6401500u, 0)) goto done2;
    input = load<U32>(6401496u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6401496u, 0, 4294967295u);
done2:;
    if (!load<U8>(6401492u, 0)) goto done3;
    input = load<U32>(6401484u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6401460u, 0)) & 1u)) goto done4;
    input = load<U32>(6401452u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6401384u, 0)) & 1u)) goto done5;
    input = load<U32>(6401376u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6401340u, 0)) & 1u)) goto done6;
    input = load<U32>(6401332u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7314
void owners7314(U32 input) {
    store<U32>(4649040u, 0, 0u);
    freeblock(load<U32>(4649048u, 0));
    clientstate::pathfreecount::set(0u);
    freeblock(clientstate::pathfreeids::get());
    clientstate::imagefreecount::set(0u);
    freeblock(clientstate::imagefreeids::get());
    store<U32>(4648992u, 0, 0u);
    freeblock(load<U32>(4649000u, 0));
    clientstate::gradientfreecount::set(0u);
    freeblock(clientstate::gradientfreeids::get());
    clientstate::canvasfreecount::set(0u);
    freeblock(clientstate::canvasfreeids::get());
    clientstate::commandbytes::set(0u);
    freeblock(clientstate::commanddata::get());
}

// 原函式 7315
void owners7315(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6401068u, 0)) goto done2;
    input = load<U32>(6401064u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6401064u, 0, 4294967295u);
done2:;
    if (!load<U8>(6401060u, 0)) goto done3;
    input = load<U32>(6401052u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6401028u, 0)) & 1u)) goto done4;
    input = load<U32>(6401020u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6400952u, 0)) & 1u)) goto done5;
    input = load<U32>(6400944u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6400908u, 0)) & 1u)) goto done6;
    input = load<U32>(6400900u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7316
void owners7316(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6400636u, 0)) goto done2;
    input = load<U32>(6400632u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6400632u, 0, 4294967295u);
done2:;
    if (!load<U8>(6400628u, 0)) goto done3;
    input = load<U32>(6400620u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6400596u, 0)) & 1u)) goto done4;
    input = load<U32>(6400588u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6400520u, 0)) & 1u)) goto done5;
    input = load<U32>(6400512u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6400476u, 0)) & 1u)) goto done6;
    input = load<U32>(6400468u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7319
void owners7319(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6402364u, 0)) goto done2;
    input = load<U32>(6402360u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6402360u, 0, 4294967295u);
done2:;
    if (!load<U8>(6402356u, 0)) goto done3;
    input = load<U32>(6402348u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6402324u, 0)) & 1u)) goto done4;
    input = load<U32>(6402316u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6402248u, 0)) & 1u)) goto done5;
    input = load<U32>(6402240u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6402204u, 0)) & 1u)) goto done6;
    input = load<U32>(6402196u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7320
void owners7320(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6401932u, 0)) goto done2;
    input = load<U32>(6401928u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6401928u, 0, 4294967295u);
done2:;
    if (!load<U8>(6401924u, 0)) goto done3;
    input = load<U32>(6401916u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6401892u, 0)) & 1u)) goto done4;
    input = load<U32>(6401884u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6401816u, 0)) & 1u)) goto done5;
    input = load<U32>(6401808u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6401772u, 0)) & 1u)) goto done6;
    input = load<U32>(6401764u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7324
void owners7324(U32 input) {
    store<U32>(5708048u, 0, 0u);
    freeblock(load<U32>(5708056u, 0));
}

// 原函式 7328
void owners7328(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6404988u, 0)) goto done2;
    input = load<U32>(6404984u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6404984u, 0, 4294967295u);
done2:;
    if (!load<U8>(6404980u, 0)) goto done3;
    input = load<U32>(6404972u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6404948u, 0)) & 1u)) goto done4;
    input = load<U32>(6404940u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6404872u, 0)) & 1u)) goto done5;
    input = load<U32>(6404864u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6404828u, 0)) & 1u)) goto done6;
    input = load<U32>(6404820u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7329
void owners7329(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6404556u, 0)) goto done2;
    input = load<U32>(6404552u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6404552u, 0, 4294967295u);
done2:;
    if (!load<U8>(6404548u, 0)) goto done3;
    input = load<U32>(6404540u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6404516u, 0)) & 1u)) goto done4;
    input = load<U32>(6404508u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6404440u, 0)) & 1u)) goto done5;
    input = load<U32>(6404432u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6404396u, 0)) & 1u)) goto done6;
    input = load<U32>(6404388u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7330
void owners7330(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6404124u, 0)) goto done2;
    input = load<U32>(6404120u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6404120u, 0, 4294967295u);
done2:;
    if (!load<U8>(6404116u, 0)) goto done3;
    input = load<U32>(6404108u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6404084u, 0)) & 1u)) goto done4;
    input = load<U32>(6404076u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6404008u, 0)) & 1u)) goto done5;
    input = load<U32>(6404000u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6403964u, 0)) & 1u)) goto done6;
    input = load<U32>(6403956u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7331
void owners7331(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6403692u, 0)) goto done2;
    input = load<U32>(6403688u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6403688u, 0, 4294967295u);
done2:;
    if (!load<U8>(6403684u, 0)) goto done3;
    input = load<U32>(6403676u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6403652u, 0)) & 1u)) goto done4;
    input = load<U32>(6403644u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6403576u, 0)) & 1u)) goto done5;
    input = load<U32>(6403568u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6403532u, 0)) & 1u)) goto done6;
    input = load<U32>(6403524u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7332
void owners7332(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6403260u, 0)) goto done2;
    input = load<U32>(6403256u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6403256u, 0, 4294967295u);
done2:;
    if (!load<U8>(6403252u, 0)) goto done3;
    input = load<U32>(6403244u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6403220u, 0)) & 1u)) goto done4;
    input = load<U32>(6403212u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6403144u, 0)) & 1u)) goto done5;
    input = load<U32>(6403136u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6403100u, 0)) & 1u)) goto done6;
    input = load<U32>(6403092u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7333
void owners7333(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6402828u, 0)) goto done2;
    input = load<U32>(6402824u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6402824u, 0, 4294967295u);
done2:;
    if (!load<U8>(6402820u, 0)) goto done3;
    input = load<U32>(6402812u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6402788u, 0)) & 1u)) goto done4;
    input = load<U32>(6402780u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6402712u, 0)) & 1u)) goto done5;
    input = load<U32>(6402704u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6402668u, 0)) & 1u)) goto done6;
    input = load<U32>(6402660u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7335
void owners7335(U32 input) {
    store<U32>(5708032u, 0, 0u);
    freeblock(load<U32>(5708040u, 0));
}

// 原函式 7337
void owners7337(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6405868u, 0)) goto done2;
    input = load<U32>(6405864u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6405864u, 0, 4294967295u);
done2:;
    if (!load<U8>(6405860u, 0)) goto done3;
    input = load<U32>(6405852u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6405828u, 0)) & 1u)) goto done4;
    input = load<U32>(6405820u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6405752u, 0)) & 1u)) goto done5;
    input = load<U32>(6405744u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6405708u, 0)) & 1u)) goto done6;
    input = load<U32>(6405700u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7338
void owners7338(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6405436u, 0)) goto done2;
    input = load<U32>(6405432u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6405432u, 0, 4294967295u);
done2:;
    if (!load<U8>(6405428u, 0)) goto done3;
    input = load<U32>(6405420u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6405396u, 0)) & 1u)) goto done4;
    input = load<U32>(6405388u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6405320u, 0)) & 1u)) goto done5;
    input = load<U32>(6405312u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6405276u, 0)) & 1u)) goto done6;
    input = load<U32>(6405268u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7339
void owners7339(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    if (!(!(U32(load<U8>(6405440u, 0)) & 1u))) goto branch2;
    arg3 = clientmem::pushframe(16);
    store<U32>(6405412u, 0, 4294967295u);
    store<U32>(6405388u, 0, 6405324u);
    store<U32>(6405312u, 0, 6405280u);
    store<U32>(6405268u, 0, 6405012u);
    store<U64>(6405404u, 0, 4ull);
    store<U64>(6405392u, 0, 137438953472ull);
    store<U64>(6405316u, 0, 274877906944ull);
    store<U64>(6405272u, 0, 274877906944ull);
    store<U8>(6405418u, 0, 0u);
    store<U16>(6405400u, 0, 0u);
    store<U16>(6405416u, 0, 0u);
    store<U8>(6405436u, 0, 0u);
    store<U8>(6405432u, 0, 0u);
    store<U8>(6405428u, 0, 0u);
    store<U8>(6405420u, 0, 0u);
    store<U32>(6405412u, 0, 0u);
    store<U64>(arg3, 0, 13916122848574832640ull);
    browserhooks395(6405268u, arg3);
    store<U8>(arg3, 10, 0u);
    browserhooks380(6405312u, (arg3 + 10u));
    if (((U32(load<U8>(6405416u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6405416u, 0, 0u);
    }
    store<U32>(6405404u, 0, 4u);
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done5;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done5;
        indirect371((value3 + 4u));
        freeblock(value3);
    done5:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    recordwriters387(6405012u);
    value3 = browserhooks421(6405268u, 2u);
    store<U64>(value3, 8, 1092616192ull);
    store<U64>(value3, 0, 13835058056355905536ull);
    store<U8>(arg3, 11, 2u);
    browserhooks380(6405312u, (arg3 + 11u));
    store<U32>(6405408u, 0, (load<U32>(6405408u, 0) | 2u));
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done9;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done9;
        indirect371((value3 + 4u));
        freeblock(value3);
    done9:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    recordwriters387(6405012u);
    value3 = browserhooks421(6405268u, 2u);
    store<U64>(value3, 8, 4692750811720056832ull);
    store<U64>(value3, 0, 4611686019501129728ull);
    store<U8>(arg3, 12, 2u);
    browserhooks380(6405312u, (arg3 + 12u));
    store<U32>(6405408u, 0, (load<U32>(6405408u, 0) | 2u));
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done13;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done13;
        indirect371((value3 + 4u));
        freeblock(value3);
    done13:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    recordwriters387(6405012u);
    value3 = browserhooks421(6405268u, 2u);
    store<U64>(value3, 8, 3240099840ull);
    store<U64>(value3, 0, 4611686021648613376ull);
    store<U8>(arg3, 13, 2u);
    browserhooks380(6405312u, (arg3 + 13u));
    store<U32>(6405408u, 0, (load<U32>(6405408u, 0) | 2u));
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done17;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done17;
        indirect371((value3 + 4u));
        freeblock(value3);
    done17:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    recordwriters387(6405012u);
    value3 = browserhooks421(6405268u, 2u);
    store<U64>(value3, 8, 13916122848574832640ull);
    store<U64>(value3, 0, 13835058058503389184ull);
    store<U8>(arg3, 14, 2u);
    browserhooks380(6405312u, (arg3 + 14u));
    store<U32>(6405408u, 0, (load<U32>(6405408u, 0) | 2u));
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done21;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done21;
        indirect371((value3 + 4u));
        freeblock(value3);
    done21:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    value3 = load<U32>(6405316u, 0);
    if (!value3) goto done24;
    word0 = (value3 + load<U32>(6405312u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done24;
    recordwriters387(6405012u);
    store<U8>(arg3, 15, 5u);
    browserhooks380(6405312u, (arg3 + 15u));
done24:;
    if (load<U8>(6405428u, 0)) {
        value3 = load<U32>(6405420u, 0);
        if (!value3) goto done26;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done26;
        indirect371((value3 + 4u));
        freeblock(value3);
    done26:;
        store<U8>(6405428u, 0, 0u);
    }
    if (load<U8>(6405436u, 0)) {
        value3 = load<U32>(6405432u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6405432u, 0, 4294967295u);
        }
        store<U8>(6405436u, 0, 0u);
    }
    clientmem::popframe(arg3, 16);
    store<U8>(6405440u, 0, 1u);
branch2:;
    if (!(U32(load<U8>(6405872u, 0)) & 1u)) {
        browserhooks403(6405444u, 6405012u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6405872u, 0, 1u);
    }
    store<U8>(arg1, 14, 56u);
    store<U8>(arg1, 26, 56u);
    store<U16>(arg1, 24, 41415u);
    store<U16>(arg1, 12, 41415u);
    setfillcolor(arg2, (arg1 + 12u));
    arg3 = owners382(6405012u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6405400u, 0)));
    }
    store<U8>(arg1, 10, 45u);
    store<U8>(arg1, 18, 45u);
    store<U16>(arg1, 16, 33441u);
    store<U16>(arg1, 8, 33441u);
    setfillcolor(arg2, (arg1 + 8u));
    arg3 = owners382(6405444u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6405832u, 0)));
    }
    clientmem::popframe(arg1, 32);
}

// 原函式 7341
void owners7341(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6406740u, 0)) goto done2;
    input = load<U32>(6406736u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6406736u, 0, 4294967295u);
done2:;
    if (!load<U8>(6406732u, 0)) goto done3;
    input = load<U32>(6406724u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6406700u, 0)) & 1u)) goto done4;
    input = load<U32>(6406692u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6406624u, 0)) & 1u)) goto done5;
    input = load<U32>(6406616u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6406580u, 0)) & 1u)) goto done6;
    input = load<U32>(6406572u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7342
void owners7342(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6406308u, 0)) goto done2;
    input = load<U32>(6406304u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6406304u, 0, 4294967295u);
done2:;
    if (!load<U8>(6406300u, 0)) goto done3;
    input = load<U32>(6406292u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6406268u, 0)) & 1u)) goto done4;
    input = load<U32>(6406260u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6406192u, 0)) & 1u)) goto done5;
    input = load<U32>(6406184u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6406148u, 0)) & 1u)) goto done6;
    input = load<U32>(6406140u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7348
U32 owners7348(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4556584u);
    return input;
}

// 原函式 7349
void owners7349(U32 arg1, U32 arg2, U32 arg3) {
    arg2 = allocblock(64u);
    store<U64>(arg2, 8, 4607182418800017408ull);
    store<U8>(arg2, 0, 78u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
}

// 原函式 7351
U32 owners7351(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4556620u);
    return input;
}

// 原函式 7354
void owners7354(U32 input) {
    U32 word0;
    word0 = owners370(5702192u);
    textview{5702148u}.release();
    textview{5702100u}.release();
    word0 = owners370(5701384u);
    textview{5701340u}.release();
    textview{5701292u}.release();
    word0 = owners370(5700576u);
    textview{5700532u}.release();
    textview{5700484u}.release();
    word0 = owners370(5699768u);
    textview{5699724u}.release();
    textview{5699676u}.release();
    word0 = owners370(5698960u);
    textview{5698916u}.release();
    textview{5698868u}.release();
    word0 = owners370(5698152u);
    textview{5698108u}.release();
    textview{5698060u}.release();
    word0 = owners370(5697344u);
    textview{5697300u}.release();
    textview{5697252u}.release();
    word0 = owners370(5696536u);
    textview{5696492u}.release();
    textview{5696444u}.release();
    word0 = owners370(5695728u);
    textview{5695684u}.release();
    textview{5695636u}.release();
    word0 = owners370(5694920u);
    textview{5694876u}.release();
    textview{5694828u}.release();
    word0 = owners370(5694112u);
    textview{5694068u}.release();
    textview{5694020u}.release();
    word0 = owners370(5693304u);
    textview{5693260u}.release();
    textview{5693212u}.release();
}

// 原函式 7355
U32 owners7355(U32 input) {
    input = newblock(8u);
    store<U32>(input, 0, 4556712u);
    return input;
}

// 原函式 7357
void owners7357(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U64 value9 = 0, value10 = 0, value11 = 0;
    frame = clientmem::pushframe(32);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U32>(arg1, 4);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    store<U64>(frame, 24, load<U64>(arg2, 24));
    store<U64>(frame, 16, load<U64>(arg2, 16));
    store<U64>(frame, 8, load<U64>(arg2, 8));
    store<U64>(frame, 0, load<U64>(arg2, 0));
    mathusers2514(arg1, frame);
    arg1 = load<U32>(value3, 240);
    word0 = arg1;
    value6 = load<U32>(value3, 236);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(value3, 244);
        goto done2;
    }
    arg1 = arg1 ? (arg1 << 1) : 1u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value7);
    value8 = load<U32>(value3, 244);
    value4 = allocblock((arg2 * 904u));
    if (value6) {
        arg1 = 0u;
        do {
            value5 = arg1 * 904u;
            word0 = value4 + value5;
            value5 = value5 + value8;
            indirect1616(word0, value5);
            word0 = indirect1288(value5);
            ++arg1;
            word0 = arg1;
        } while (word0 < load<U32>(value3, 236));
    }
    freeblock(value8);
    store<U32>(value3, 244, value4);
    store<U32>(value3, 240, arg2);
done2:;
    arg1 = value4 + (value6 * 904u);
    store<U64>(arg1, 0, load<U64>(frame, 0));
    value9 = load<U64>(frame, 8);
    value10 = load<U64>(frame, 16);
    value11 = load<U64>(frame, 24);
    store<U8>(arg1, 40, 0u);
    store<U8>(arg1, 32, 0u);
    store<U64>(arg1, 24, value11);
    store<U64>(arg1, 16, value10);
    store<U64>(arg1, 8, value9);
    store<U8>(arg1, 900, 0u);
    store<U8>(arg1, 472, 0u);
    store<U8>(arg1, 468, 0u);
    store<U32>(value3, 236, value7);
    clientmem::popframe(frame, 32);
}

// 原函式 7359
void owners7359(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, value9 = 0, word0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, decimal2, decimal3;
    U64 value14 = 0, value15 = 0, value16 = 0;
    frame = clientmem::pushframe(304);
    value4 = load<U32>(arg1, 0);
    store<U64>(frame, 32, load<U64>(arg2, 24));
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value3 = load<U32>(value4, 8);
    word0 = load<U32>(value4, 0);
    if (load<F32>(word0, 0) == 0.0f) {
        word0 = load<U32>(value4, 4);
        mathusers2514(load<U32>(word0, 0), (frame + 8u));
        arg1 = load<U32>(value3, 252);
        word0 = arg1;
        value4 = load<U32>(value3, 248);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            arg1 = load<U32>(value3, 256);
            goto done4;
        }
        arg1 = arg1 ? (arg1 << 1) : 1u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value5);
        value7 = load<U32>(value3, 256);
        arg1 = allocblock((arg2 * 296u));
        copydest = copymemory(arg1, value7, (value4 * 296u));
        freeblock(value7);
        store<U32>(value3, 256, copydest);
        store<U32>(value3, 252, arg2);
    done4:;
        arg1 = arg1 + (value4 * 296u);
        store<U64>(arg1, 0, load<U64>(frame, 8));
        value14 = load<U64>(frame, 16);
        value15 = load<U64>(frame, 24);
        value16 = load<U64>(frame, 32);
        store<U64>(arg1, 272, 0ull);
        store<U8>(arg1, 264, 0u);
        store<U64>(arg1, 24, value16);
        store<U64>(arg1, 16, value15);
        store<U64>(arg1, 8, value14);
        store<U64>(arg1, 280, 0ull);
        store<U8>(arg1, 288, 0u);
        value11 = load<F64>(frame, 24);
        value12 = load<F64>(frame, 32);
        value10 = load<F64>(frame, 8);
        value13 = load<F64>(frame, 16);
        store<F32>(arg1, 276, F32(value13));
        store<F32>(arg1, 272, F32(value10));
        store<F32>(arg1, 284, (F32((value12 - value13))));
        store<F32>(arg1, 280, (F32((value11 - value10))));
        store<U32>(value3, 248, value5);
        goto done2;
    }
    value10 = load<F64>(frame, 16);
    store<F64>(frame, 56, value10);
    value11 = load<F64>(frame, 24);
    store<F64>(frame, 80, value11);
    store<F64>(frame, 72, value10);
    store<F64>((frame + 64u), 0u, value11);
    value10 = load<F64>(frame, 8);
    store<F64>(frame, 96, value10);
    value11 = load<F64>(frame, 32);
    store<F64>(frame, 104, value11);
    store<F64>(frame, 88, value11);
    store<U32>(frame, 40, 4u);
    store<F64>(frame, 48, value10);
    value5 = frame + 48u;
    arg2 = buffers2569(value5, 4u);
    store<U32>(frame, 40, arg2);
    if (S32(arg2) > 0) {
        value7 = frame + 176u;
        arg1 = 0u;
        do {
            value6 = arg1 << 4;
            value8 = value7 + value6;
            ++arg1;
            value9 = value5 + U32(U32(U32(S32(arg1) < S32(arg2)) ? arg1 : 0u) << 4);
            decimal2 = load<F64>(value9, 8);
            value6 = value5 + value6;
            value10 = decimal2 - load<F64>(value6, 8);
            decimal3 = load<F64>(value9, 0);
            value11 = decimal3 - load<F64>(value6, 0);
            value12 = 1.0 / (F64((__builtin_sqrtf((F32(((value10 * value10) + (value11 * value11))))))));
            store<F64>(value8, 8, (value12 * (-value11)));
            store<F64>(value8, 0, (value10 * value12));
        } while (arg1 != arg2);
    }
    if (arg2) {
        arg1 = 0u;
        do {
            arg2 = (frame + 40u) + (arg1 << 4);
            mathusers2513(load<U32>(value4, 12), (arg2 + 8u), (arg2 + 16u), (arg2 + 136u), (arg2 + 144u));
            ++arg1;
            word0 = arg1;
        } while (word0 < load<U32>(frame, 40));
    }
    owners2512((value3 + 248u), (frame + 40u));
done2:;
    clientmem::popframe(frame, 304);
}

// 原函式 7366
void owners7366(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4432300u);
    if (!load<U8>(input, 868)) goto done2;
    if (!load<U8>(input, 864)) goto done3;
    value1 = load<U32>(input, 860);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 860, 4294967295u);
done3:;
    if (!load<U8>(input, 856)) goto done4;
    value1 = load<U32>(input, 848);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 824)) & 1u)) goto done5;
    value1 = load<U32>(input, 816);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 748)) & 1u)) goto done6;
    value1 = load<U32>(input, 740);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 704)) & 1u)) goto done2;
    value1 = load<U32>(input, 696);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!load<U8>(input, 436)) goto done7;
    if (!load<U8>(input, 432)) goto done8;
    value1 = load<U32>(input, 428);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 428, 4294967295u);
done8:;
    if (!load<U8>(input, 424)) goto done9;
    value1 = load<U32>(input, 416);
    if (!value1) goto done9;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 392)) & 1u)) goto done10;
    value1 = load<U32>(input, 384);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 316)) & 1u)) goto done11;
    value1 = load<U32>(input, 308);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 272)) & 1u)) goto done7;
    value1 = load<U32>(input, 264);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    freeblock(input);
}

// 原函式 7367
U32 owners7367(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4432300u);
    if (!load<U8>(input, 868)) goto done2;
    if (!load<U8>(input, 864)) goto done3;
    value1 = load<U32>(input, 860);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 860, 4294967295u);
done3:;
    if (!load<U8>(input, 856)) goto done4;
    value1 = load<U32>(input, 848);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 824)) & 1u)) goto done5;
    value1 = load<U32>(input, 816);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 748)) & 1u)) goto done6;
    value1 = load<U32>(input, 740);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 704)) & 1u)) goto done2;
    value1 = load<U32>(input, 696);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!load<U8>(input, 436)) goto done7;
    if (!load<U8>(input, 432)) goto done8;
    value1 = load<U32>(input, 428);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 428, 4294967295u);
done8:;
    if (!load<U8>(input, 424)) goto done9;
    value1 = load<U32>(input, 416);
    if (!value1) goto done9;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 392)) & 1u)) goto done10;
    value1 = load<U32>(input, 384);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 316)) & 1u)) goto done11;
    value1 = load<U32>(input, 308);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 272)) & 1u)) goto done7;
    value1 = load<U32>(input, 264);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    return input;
}

// 原函式 7368
void owners7368(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6305456u, 0)) goto done2;
    input = load<U32>(6305452u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6305452u, 0, 4294967295u);
done2:;
    if (!load<U8>(6305448u, 0)) goto done3;
    input = load<U32>(6305440u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6305416u, 0)) & 1u)) goto done4;
    input = load<U32>(6305408u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6305340u, 0)) & 1u)) goto done5;
    input = load<U32>(6305332u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6305296u, 0)) & 1u)) goto done6;
    input = load<U32>(6305288u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7372
void owners7372(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4432364u);
    if (!load<U8>(input, 868)) goto done2;
    if (!load<U8>(input, 864)) goto done3;
    value1 = load<U32>(input, 860);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 860, 4294967295u);
done3:;
    if (!load<U8>(input, 856)) goto done4;
    value1 = load<U32>(input, 848);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 824)) & 1u)) goto done5;
    value1 = load<U32>(input, 816);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 748)) & 1u)) goto done6;
    value1 = load<U32>(input, 740);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 704)) & 1u)) goto done2;
    value1 = load<U32>(input, 696);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!load<U8>(input, 436)) goto done7;
    if (!load<U8>(input, 432)) goto done8;
    value1 = load<U32>(input, 428);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 428, 4294967295u);
done8:;
    if (!load<U8>(input, 424)) goto done9;
    value1 = load<U32>(input, 416);
    if (!value1) goto done9;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 392)) & 1u)) goto done10;
    value1 = load<U32>(input, 384);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 316)) & 1u)) goto done11;
    value1 = load<U32>(input, 308);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 272)) & 1u)) goto done7;
    value1 = load<U32>(input, 264);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    freeblock(input);
}

// 原函式 7374
U32 owners7374(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4432364u);
    if (!load<U8>(input, 868)) goto done2;
    if (!load<U8>(input, 864)) goto done3;
    value1 = load<U32>(input, 860);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 860, 4294967295u);
done3:;
    if (!load<U8>(input, 856)) goto done4;
    value1 = load<U32>(input, 848);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 824)) & 1u)) goto done5;
    value1 = load<U32>(input, 816);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 748)) & 1u)) goto done6;
    value1 = load<U32>(input, 740);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 704)) & 1u)) goto done2;
    value1 = load<U32>(input, 696);
    if (!value1) goto done2;
    freeblock(value1);
done2:;
    if (!load<U8>(input, 436)) goto done7;
    if (!load<U8>(input, 432)) goto done8;
    value1 = load<U32>(input, 428);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 428, 4294967295u);
done8:;
    if (!load<U8>(input, 424)) goto done9;
    value1 = load<U32>(input, 416);
    if (!value1) goto done9;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 392)) & 1u)) goto done10;
    value1 = load<U32>(input, 384);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 316)) & 1u)) goto done11;
    value1 = load<U32>(input, 308);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 272)) & 1u)) goto done7;
    value1 = load<U32>(input, 264);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    return input;
}

// 原函式 7375
void owners7375(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6307616u, 0)) goto done2;
    input = load<U32>(6307612u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6307612u, 0, 4294967295u);
done2:;
    if (!load<U8>(6307608u, 0)) goto done3;
    input = load<U32>(6307600u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6307576u, 0)) & 1u)) goto done4;
    input = load<U32>(6307568u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6307500u, 0)) & 1u)) goto done5;
    input = load<U32>(6307492u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6307456u, 0)) & 1u)) goto done6;
    input = load<U32>(6307448u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7376
void owners7376(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6307184u, 0)) goto done2;
    input = load<U32>(6307180u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6307180u, 0, 4294967295u);
done2:;
    if (!load<U8>(6307176u, 0)) goto done3;
    input = load<U32>(6307168u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6307144u, 0)) & 1u)) goto done4;
    input = load<U32>(6307136u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6307068u, 0)) & 1u)) goto done5;
    input = load<U32>(6307060u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6307024u, 0)) & 1u)) goto done6;
    input = load<U32>(6307016u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7377
void owners7377(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6306752u, 0)) goto done2;
    input = load<U32>(6306748u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6306748u, 0, 4294967295u);
done2:;
    if (!load<U8>(6306744u, 0)) goto done3;
    input = load<U32>(6306736u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6306712u, 0)) & 1u)) goto done4;
    input = load<U32>(6306704u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6306636u, 0)) & 1u)) goto done5;
    input = load<U32>(6306628u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6306592u, 0)) & 1u)) goto done6;
    input = load<U32>(6306584u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7382
void owners7382(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6306320u, 0)) goto done2;
    input = load<U32>(6306316u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6306316u, 0, 4294967295u);
done2:;
    if (!load<U8>(6306312u, 0)) goto done3;
    input = load<U32>(6306304u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6306280u, 0)) & 1u)) goto done4;
    input = load<U32>(6306272u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6306204u, 0)) & 1u)) goto done5;
    input = load<U32>(6306196u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6306160u, 0)) & 1u)) goto done6;
    input = load<U32>(6306152u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7384
void owners7384(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6305888u, 0)) goto done2;
    input = load<U32>(6305884u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6305884u, 0, 4294967295u);
done2:;
    if (!load<U8>(6305880u, 0)) goto done3;
    input = load<U32>(6305872u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6305848u, 0)) & 1u)) goto done4;
    input = load<U32>(6305840u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6305772u, 0)) & 1u)) goto done5;
    input = load<U32>(6305764u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6305728u, 0)) & 1u)) goto done6;
    input = load<U32>(6305720u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7388
void owners7388(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6327600u, 0)) goto done2;
    input = load<U32>(6327596u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6327596u, 0, 4294967295u);
done2:;
    if (!load<U8>(6327592u, 0)) goto done3;
    input = load<U32>(6327584u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6327560u, 0)) & 1u)) goto done4;
    input = load<U32>(6327552u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6327484u, 0)) & 1u)) goto done5;
    input = load<U32>(6327476u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6327440u, 0)) & 1u)) goto done6;
    input = load<U32>(6327432u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7389
void owners7389(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6327168u, 0)) goto done2;
    input = load<U32>(6327164u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6327164u, 0, 4294967295u);
done2:;
    if (!load<U8>(6327160u, 0)) goto done3;
    input = load<U32>(6327152u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6327128u, 0)) & 1u)) goto done4;
    input = load<U32>(6327120u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6327052u, 0)) & 1u)) goto done5;
    input = load<U32>(6327044u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6327008u, 0)) & 1u)) goto done6;
    input = load<U32>(6327000u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7390
void owners7390(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6326736u, 0)) goto done2;
    input = load<U32>(6326732u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6326732u, 0, 4294967295u);
done2:;
    if (!load<U8>(6326728u, 0)) goto done3;
    input = load<U32>(6326720u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6326696u, 0)) & 1u)) goto done4;
    input = load<U32>(6326688u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6326620u, 0)) & 1u)) goto done5;
    input = load<U32>(6326612u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6326576u, 0)) & 1u)) goto done6;
    input = load<U32>(6326568u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7391
void owners7391(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6326304u, 0)) goto done2;
    input = load<U32>(6326300u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6326300u, 0, 4294967295u);
done2:;
    if (!load<U8>(6326296u, 0)) goto done3;
    input = load<U32>(6326288u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6326264u, 0)) & 1u)) goto done4;
    input = load<U32>(6326256u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6326188u, 0)) & 1u)) goto done5;
    input = load<U32>(6326180u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6326144u, 0)) & 1u)) goto done6;
    input = load<U32>(6326136u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7416
void owners7416(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6333276u, 0)) goto done2;
    input = load<U32>(6333272u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6333272u, 0, 4294967295u);
done2:;
    if (!load<U8>(6333268u, 0)) goto done3;
    input = load<U32>(6333260u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6333236u, 0)) & 1u)) goto done4;
    input = load<U32>(6333228u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6333160u, 0)) & 1u)) goto done5;
    input = load<U32>(6333152u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6333116u, 0)) & 1u)) goto done6;
    input = load<U32>(6333108u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7417
void owners7417(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6332844u, 0)) goto done2;
    input = load<U32>(6332840u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6332840u, 0, 4294967295u);
done2:;
    if (!load<U8>(6332836u, 0)) goto done3;
    input = load<U32>(6332828u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6332804u, 0)) & 1u)) goto done4;
    input = load<U32>(6332796u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6332728u, 0)) & 1u)) goto done5;
    input = load<U32>(6332720u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6332684u, 0)) & 1u)) goto done6;
    input = load<U32>(6332676u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7418
void owners7418(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6332412u, 0)) goto done2;
    input = load<U32>(6332408u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6332408u, 0, 4294967295u);
done2:;
    if (!load<U8>(6332404u, 0)) goto done3;
    input = load<U32>(6332396u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6332372u, 0)) & 1u)) goto done4;
    input = load<U32>(6332364u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6332296u, 0)) & 1u)) goto done5;
    input = load<U32>(6332288u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6332252u, 0)) & 1u)) goto done6;
    input = load<U32>(6332244u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7432
void owners7432(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6340692u, 0)) goto done2;
    input = load<U32>(6340688u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6340688u, 0, 4294967295u);
done2:;
    if (!load<U8>(6340684u, 0)) goto done3;
    input = load<U32>(6340676u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6340652u, 0)) & 1u)) goto done4;
    input = load<U32>(6340644u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6340576u, 0)) & 1u)) goto done5;
    input = load<U32>(6340568u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6340532u, 0)) & 1u)) goto done6;
    input = load<U32>(6340524u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7433
void owners7433(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6340260u, 0)) goto done2;
    input = load<U32>(6340256u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6340256u, 0, 4294967295u);
done2:;
    if (!load<U8>(6340252u, 0)) goto done3;
    input = load<U32>(6340244u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6340220u, 0)) & 1u)) goto done4;
    input = load<U32>(6340212u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6340144u, 0)) & 1u)) goto done5;
    input = load<U32>(6340136u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6340100u, 0)) & 1u)) goto done6;
    input = load<U32>(6340092u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7434
void owners7434(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6339828u, 0)) goto done2;
    input = load<U32>(6339824u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6339824u, 0, 4294967295u);
done2:;
    if (!load<U8>(6339820u, 0)) goto done3;
    input = load<U32>(6339812u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6339788u, 0)) & 1u)) goto done4;
    input = load<U32>(6339780u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6339712u, 0)) & 1u)) goto done5;
    input = load<U32>(6339704u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6339668u, 0)) & 1u)) goto done6;
    input = load<U32>(6339660u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7435
void owners7435(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6339396u, 0)) goto done2;
    input = load<U32>(6339392u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6339392u, 0, 4294967295u);
done2:;
    if (!load<U8>(6339388u, 0)) goto done3;
    input = load<U32>(6339380u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6339356u, 0)) & 1u)) goto done4;
    input = load<U32>(6339348u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6339280u, 0)) & 1u)) goto done5;
    input = load<U32>(6339272u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6339236u, 0)) & 1u)) goto done6;
    input = load<U32>(6339228u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7436
void owners7436(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6338964u, 0)) goto done2;
    input = load<U32>(6338960u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6338960u, 0, 4294967295u);
done2:;
    if (!load<U8>(6338956u, 0)) goto done3;
    input = load<U32>(6338948u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6338924u, 0)) & 1u)) goto done4;
    input = load<U32>(6338916u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6338848u, 0)) & 1u)) goto done5;
    input = load<U32>(6338840u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6338804u, 0)) & 1u)) goto done6;
    input = load<U32>(6338796u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7437
void owners7437(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6338532u, 0)) goto done2;
    input = load<U32>(6338528u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6338528u, 0, 4294967295u);
done2:;
    if (!load<U8>(6338524u, 0)) goto done3;
    input = load<U32>(6338516u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6338492u, 0)) & 1u)) goto done4;
    input = load<U32>(6338484u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6338416u, 0)) & 1u)) goto done5;
    input = load<U32>(6338408u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6338372u, 0)) & 1u)) goto done6;
    input = load<U32>(6338364u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7438
void owners7438(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6338100u, 0)) goto done2;
    input = load<U32>(6338096u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6338096u, 0, 4294967295u);
done2:;
    if (!load<U8>(6338092u, 0)) goto done3;
    input = load<U32>(6338084u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6338060u, 0)) & 1u)) goto done4;
    input = load<U32>(6338052u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6337984u, 0)) & 1u)) goto done5;
    input = load<U32>(6337976u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6337940u, 0)) & 1u)) goto done6;
    input = load<U32>(6337932u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7439
void owners7439(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6337668u, 0)) goto done2;
    input = load<U32>(6337664u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6337664u, 0, 4294967295u);
done2:;
    if (!load<U8>(6337660u, 0)) goto done3;
    input = load<U32>(6337652u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6337628u, 0)) & 1u)) goto done4;
    input = load<U32>(6337620u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6337552u, 0)) & 1u)) goto done5;
    input = load<U32>(6337544u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6337508u, 0)) & 1u)) goto done6;
    input = load<U32>(6337500u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7450
U32 owners7450() {
    U32 value0 = 0, value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, word0, word1, word2, word3, word4;
    frame = clientmem::pushframe(32);
    strings610((frame + 16u), 391890u);
    if (load<U8>(frame, 28)) {
        word1 = load<U32>(frame, 16);
        value1 = load<S8>(frame, 27);
        value0 = S32(value1) < 0;
        word2 = load<U32>(frame, 20);
        owners1083(frame, (value0 ? word1 : (frame + 16u)), (value0 ? word2 : (value1 & 255u)));
        value4 = load<U32>(frame, 12);
        value1 = value4;
        word0 = value1;
        word0 = 0u;
        value6 = load<U32>(frame, 4);
        if (!value6) goto done4;
        value3 = value4 + value6;
        value0 = 0u;
        value1 = value4;
        do {
            value5 = value0 + 1u;
            word0 = value5;
            if (!U32(load<U8>((value0 + value4), 0u))) goto done4;
            ++value1;
            value0 = value5;
            word1 = value0;
        } while (value6 != word1);
        value1 = value3;
        word0 = value6;
    done4:;
        value3 = word0;
        if (!load<U8>(5989568u, 0)) {
            strings1259();
            store<U8>(5989568u, 0, 1u);
        }
        word0 = 0u;
        value5 = value1 - value4;
        word1 = value5;
        word2 = load<U32>(5989560u, 0);
        value0 = load<U8>(5989567u, 0);
        word3 = value0;
        value0 = S32((value0 << 24)) >> (24 & 31);
        word4 = value0;
        if (word1 != U32(U32(S32(word4) < 0) ? word2 : word3)) goto done7;
        if (value1 != value4) {
            word0 = 0u;
            word2 = load<U32>(5989556u, 0);
            if (comparebytes(value4, U32(U32(S32(value0) < 0) ? word2 : 5989556u), value5)) goto done7;
        }
        value5 = value3 + value4;
        value0 = value5;
        word0 = value0;
        if (value3 >= value6) goto done9;
        value1 = value4 + value6;
        value0 = value5;
        do {
            if (!U32(load<U8>((value3 + value4), 0u))) goto done9;
            ++value0;
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        value0 = value1;
    done9:;
        if (!load<U8>(5664984u, 0)) {
            strings2446();
            store<U8>(5664984u, 0, 1u);
        }
        word0 = 1u;
        value3 = value0 - value5;
        word1 = value3;
        word2 = load<U32>(5664976u, 0);
        value1 = load<U8>(5664983u, 0);
        word3 = value1;
        value1 = S32((value1 << 24)) >> (24 & 31);
        word4 = value1;
        if (word1 != U32(U32(S32(word4) < 0) ? word2 : word3)) goto done7;
        if (value0 != value5) {
            word1 = load<U32>(5664972u, 0);
            value3 = comparebytes(value5, U32(U32(S32(value1) < 0) ? word1 : 5664972u), value3);
            if (value3) goto done12;
        }
        value3 = 0u;
    done12:;
        word0 = value3 != 0u;
    done7:;
        value0 = word0;
        freeblock(value4);
        goto done2;
    }
    owners2445();
done2:;
    if (!load<U8>(frame, 28)) goto done14;
    textview{frame, 16}.release();
done14:;
    clientmem::popframe(frame, 32);
    return value0;
}

// 原函式 7460
void owners7460(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(48);
    value3 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value5 = value6 * 0.0f;
    value7 = load<F32>(arg1, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value5 + value8)));
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 0);
    value11 = value10 * 0.0f;
    value12 = load<F32>(arg1, 8);
    value13 = value12 * 0.0f;
    store<F32>(arg1, 16, (value9 + (value11 + value13)));
    value4 = value4 * 0.0f;
    value3 = (value3 * 40.0f) / 60.0f;
    store<F32>(arg1, 12, (value4 + (value5 + (value7 * value3))));
    value5 = value9 * 0.0f;
    store<F32>(arg1, 8, (value5 + (value11 + (value3 * value12))));
    store<F32>(arg1, 4, (value4 + ((value6 * value3) + value8)));
    store<F32>(arg1, 0, (value5 + ((value10 * value3) + value13)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    if (!load<U8>(5449748u, 0)) {
        arg2 = newblock(1856u);
        store<U32>(frame, 32, 2147485504u);
        store<U32>(frame, 24, arg2);
        arg2 = copymemory(arg2, 323505u, 1848u);
        store<U8>(arg2, 1848, 0u);
        indirect410(5449284u, arg2);
        textview{frame, 24}.release();
        store<U64>(5449716u, 0, 0ull);
        store<U8>(5449714u, 0, 255u);
        store<U16>(5449712u, 0, 65535u);
        store<U64>(5449724u, 0, 0ull);
        store<U64>(5449732u, 0, 0ull);
        store<U64>(5449740u, 0, 0ull);
        store<U8>(5449748u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg1, 16));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value3 = load<F32>(arg1, 16);
    value4 = load<F32>(arg1, 0);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 8);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 0, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 8, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 16, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value3 = load<F32>(arg1, 20);
    value4 = load<F32>(arg1, 4);
    value6 = value4 * 0.0f;
    value5 = load<F32>(arg1, 12);
    value7 = value5 * 0.0f;
    value8 = value3 + (value6 + value7);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.001953125f) + value7);
    value4 = value10 + (value6 + (value5 * 0.001953125f));
    store<F32>(arg1, 4, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg1, 12, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg1, 20, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    store<U32>(frame, 20, 5449284u);
    store<U32>(frame, 16, 5449712u);
    paths787(5449716u, arg1, (frame + 16u));
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7464
void owners7464(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6344192u, 0)) goto done2;
    input = load<U32>(6344188u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6344188u, 0, 4294967295u);
done2:;
    if (!load<U8>(6344184u, 0)) goto done3;
    input = load<U32>(6344176u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6344152u, 0)) & 1u)) goto done4;
    input = load<U32>(6344144u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6344076u, 0)) & 1u)) goto done5;
    input = load<U32>(6344068u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6344032u, 0)) & 1u)) goto done6;
    input = load<U32>(6344024u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7465
void owners7465(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6343760u, 0)) goto done2;
    input = load<U32>(6343756u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6343756u, 0, 4294967295u);
done2:;
    if (!load<U8>(6343752u, 0)) goto done3;
    input = load<U32>(6343744u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6343720u, 0)) & 1u)) goto done4;
    input = load<U32>(6343712u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6343644u, 0)) & 1u)) goto done5;
    input = load<U32>(6343636u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6343600u, 0)) & 1u)) goto done6;
    input = load<U32>(6343592u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7466
void owners7466(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6343328u, 0)) goto done2;
    input = load<U32>(6343324u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6343324u, 0, 4294967295u);
done2:;
    if (!load<U8>(6343320u, 0)) goto done3;
    input = load<U32>(6343312u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6343288u, 0)) & 1u)) goto done4;
    input = load<U32>(6343280u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6343212u, 0)) & 1u)) goto done5;
    input = load<U32>(6343204u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6343168u, 0)) & 1u)) goto done6;
    input = load<U32>(6343160u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7467
void owners7467(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6342896u, 0)) goto done2;
    input = load<U32>(6342892u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6342892u, 0, 4294967295u);
done2:;
    if (!load<U8>(6342888u, 0)) goto done3;
    input = load<U32>(6342880u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6342856u, 0)) & 1u)) goto done4;
    input = load<U32>(6342848u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6342780u, 0)) & 1u)) goto done5;
    input = load<U32>(6342772u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6342736u, 0)) & 1u)) goto done6;
    input = load<U32>(6342728u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7468
void owners7468(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6342464u, 0)) goto done2;
    input = load<U32>(6342460u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6342460u, 0, 4294967295u);
done2:;
    if (!load<U8>(6342456u, 0)) goto done3;
    input = load<U32>(6342448u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6342424u, 0)) & 1u)) goto done4;
    input = load<U32>(6342416u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6342348u, 0)) & 1u)) goto done5;
    input = load<U32>(6342340u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6342304u, 0)) & 1u)) goto done6;
    input = load<U32>(6342296u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7469
void owners7469(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6342032u, 0)) goto done2;
    input = load<U32>(6342028u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6342028u, 0, 4294967295u);
done2:;
    if (!load<U8>(6342024u, 0)) goto done3;
    input = load<U32>(6342016u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6341992u, 0)) & 1u)) goto done4;
    input = load<U32>(6341984u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6341916u, 0)) & 1u)) goto done5;
    input = load<U32>(6341908u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6341872u, 0)) & 1u)) goto done6;
    input = load<U32>(6341864u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7470
void owners7470(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6341600u, 0)) goto done2;
    input = load<U32>(6341596u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6341596u, 0, 4294967295u);
done2:;
    if (!load<U8>(6341592u, 0)) goto done3;
    input = load<U32>(6341584u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6341560u, 0)) & 1u)) goto done4;
    input = load<U32>(6341552u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6341484u, 0)) & 1u)) goto done5;
    input = load<U32>(6341476u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6341440u, 0)) & 1u)) goto done6;
    input = load<U32>(6341432u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7472
void owners7472(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6341168u, 0)) goto done2;
    input = load<U32>(6341164u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6341164u, 0, 4294967295u);
done2:;
    if (!load<U8>(6341160u, 0)) goto done3;
    input = load<U32>(6341152u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6341128u, 0)) & 1u)) goto done4;
    input = load<U32>(6341120u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6341052u, 0)) & 1u)) goto done5;
    input = load<U32>(6341044u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6341008u, 0)) & 1u)) goto done6;
    input = load<U32>(6341000u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7479
void owners7479(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6324976u, 0)) goto done2;
    input = load<U32>(6324972u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6324972u, 0, 4294967295u);
done2:;
    if (!load<U8>(6324968u, 0)) goto done3;
    input = load<U32>(6324960u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6324936u, 0)) & 1u)) goto done4;
    input = load<U32>(6324928u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6324860u, 0)) & 1u)) goto done5;
    input = load<U32>(6324852u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6324816u, 0)) & 1u)) goto done6;
    input = load<U32>(6324808u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7480
void owners7480(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6324544u, 0)) goto done2;
    input = load<U32>(6324540u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6324540u, 0, 4294967295u);
done2:;
    if (!load<U8>(6324536u, 0)) goto done3;
    input = load<U32>(6324528u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6324504u, 0)) & 1u)) goto done4;
    input = load<U32>(6324496u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6324428u, 0)) & 1u)) goto done5;
    input = load<U32>(6324420u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6324384u, 0)) & 1u)) goto done6;
    input = load<U32>(6324376u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7482
void owners7482(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6324112u, 0)) goto done2;
    input = load<U32>(6324108u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6324108u, 0, 4294967295u);
done2:;
    if (!load<U8>(6324104u, 0)) goto done3;
    input = load<U32>(6324096u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6324072u, 0)) & 1u)) goto done4;
    input = load<U32>(6324064u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6323996u, 0)) & 1u)) goto done5;
    input = load<U32>(6323988u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6323952u, 0)) & 1u)) goto done6;
    input = load<U32>(6323944u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7483
void owners7483(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6323680u, 0)) goto done2;
    input = load<U32>(6323676u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6323676u, 0, 4294967295u);
done2:;
    if (!load<U8>(6323672u, 0)) goto done3;
    input = load<U32>(6323664u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6323640u, 0)) & 1u)) goto done4;
    input = load<U32>(6323632u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6323564u, 0)) & 1u)) goto done5;
    input = load<U32>(6323556u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6323520u, 0)) & 1u)) goto done6;
    input = load<U32>(6323512u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7484
void owners7484(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6323248u, 0)) goto done2;
    input = load<U32>(6323244u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6323244u, 0, 4294967295u);
done2:;
    if (!load<U8>(6323240u, 0)) goto done3;
    input = load<U32>(6323232u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6323208u, 0)) & 1u)) goto done4;
    input = load<U32>(6323200u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6323132u, 0)) & 1u)) goto done5;
    input = load<U32>(6323124u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6323088u, 0)) & 1u)) goto done6;
    input = load<U32>(6323080u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7485
void owners7485(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6322816u, 0)) goto done2;
    input = load<U32>(6322812u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6322812u, 0, 4294967295u);
done2:;
    if (!load<U8>(6322808u, 0)) goto done3;
    input = load<U32>(6322800u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6322776u, 0)) & 1u)) goto done4;
    input = load<U32>(6322768u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6322700u, 0)) & 1u)) goto done5;
    input = load<U32>(6322692u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6322656u, 0)) & 1u)) goto done6;
    input = load<U32>(6322648u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7486
void owners7486(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6322384u, 0)) goto done2;
    input = load<U32>(6322380u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6322380u, 0, 4294967295u);
done2:;
    if (!load<U8>(6322376u, 0)) goto done3;
    input = load<U32>(6322368u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6322344u, 0)) & 1u)) goto done4;
    input = load<U32>(6322336u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6322268u, 0)) & 1u)) goto done5;
    input = load<U32>(6322260u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6322224u, 0)) & 1u)) goto done6;
    input = load<U32>(6322216u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7514
void owners7514(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6319360u, 0)) goto done2;
    input = load<U32>(6319356u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6319356u, 0, 4294967295u);
done2:;
    if (!load<U8>(6319352u, 0)) goto done3;
    input = load<U32>(6319344u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6319320u, 0)) & 1u)) goto done4;
    input = load<U32>(6319312u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6319244u, 0)) & 1u)) goto done5;
    input = load<U32>(6319236u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6319200u, 0)) & 1u)) goto done6;
    input = load<U32>(6319192u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7515
void owners7515(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6318928u, 0)) goto done2;
    input = load<U32>(6318924u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6318924u, 0, 4294967295u);
done2:;
    if (!load<U8>(6318920u, 0)) goto done3;
    input = load<U32>(6318912u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6318888u, 0)) & 1u)) goto done4;
    input = load<U32>(6318880u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6318812u, 0)) & 1u)) goto done5;
    input = load<U32>(6318804u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6318768u, 0)) & 1u)) goto done6;
    input = load<U32>(6318760u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7516
void owners7516(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6318496u, 0)) goto done2;
    input = load<U32>(6318492u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6318492u, 0, 4294967295u);
done2:;
    if (!load<U8>(6318488u, 0)) goto done3;
    input = load<U32>(6318480u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6318456u, 0)) & 1u)) goto done4;
    input = load<U32>(6318448u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6318380u, 0)) & 1u)) goto done5;
    input = load<U32>(6318372u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6318336u, 0)) & 1u)) goto done6;
    input = load<U32>(6318328u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7517
void owners7517(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6318064u, 0)) goto done2;
    input = load<U32>(6318060u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6318060u, 0, 4294967295u);
done2:;
    if (!load<U8>(6318056u, 0)) goto done3;
    input = load<U32>(6318048u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6318024u, 0)) & 1u)) goto done4;
    input = load<U32>(6318016u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6317948u, 0)) & 1u)) goto done5;
    input = load<U32>(6317940u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6317904u, 0)) & 1u)) goto done6;
    input = load<U32>(6317896u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7518
void owners7518(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6317632u, 0)) goto done2;
    input = load<U32>(6317628u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6317628u, 0, 4294967295u);
done2:;
    if (!load<U8>(6317624u, 0)) goto done3;
    input = load<U32>(6317616u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6317592u, 0)) & 1u)) goto done4;
    input = load<U32>(6317584u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6317516u, 0)) & 1u)) goto done5;
    input = load<U32>(6317508u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6317472u, 0)) & 1u)) goto done6;
    input = load<U32>(6317464u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7520
void owners7520(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6317200u, 0)) goto done2;
    input = load<U32>(6317196u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6317196u, 0, 4294967295u);
done2:;
    if (!load<U8>(6317192u, 0)) goto done3;
    input = load<U32>(6317184u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6317160u, 0)) & 1u)) goto done4;
    input = load<U32>(6317152u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6317084u, 0)) & 1u)) goto done5;
    input = load<U32>(6317076u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6317040u, 0)) & 1u)) goto done6;
    input = load<U32>(6317032u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7521
void owners7521(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6316768u, 0)) goto done2;
    input = load<U32>(6316764u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6316764u, 0, 4294967295u);
done2:;
    if (!load<U8>(6316760u, 0)) goto done3;
    input = load<U32>(6316752u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6316728u, 0)) & 1u)) goto done4;
    input = load<U32>(6316720u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6316652u, 0)) & 1u)) goto done5;
    input = load<U32>(6316644u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6316608u, 0)) & 1u)) goto done6;
    input = load<U32>(6316600u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7522
void owners7522(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6316336u, 0)) goto done2;
    input = load<U32>(6316332u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6316332u, 0, 4294967295u);
done2:;
    if (!load<U8>(6316328u, 0)) goto done3;
    input = load<U32>(6316320u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6316296u, 0)) & 1u)) goto done4;
    input = load<U32>(6316288u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6316220u, 0)) & 1u)) goto done5;
    input = load<U32>(6316212u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6316176u, 0)) & 1u)) goto done6;
    input = load<U32>(6316168u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7523
void owners7523(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6315904u, 0)) goto done2;
    input = load<U32>(6315900u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6315900u, 0, 4294967295u);
done2:;
    if (!load<U8>(6315896u, 0)) goto done3;
    input = load<U32>(6315888u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6315864u, 0)) & 1u)) goto done4;
    input = load<U32>(6315856u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6315788u, 0)) & 1u)) goto done5;
    input = load<U32>(6315780u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6315744u, 0)) & 1u)) goto done6;
    input = load<U32>(6315736u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7524
void owners7524(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6315472u, 0)) goto done2;
    input = load<U32>(6315468u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6315468u, 0, 4294967295u);
done2:;
    if (!load<U8>(6315464u, 0)) goto done3;
    input = load<U32>(6315456u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6315432u, 0)) & 1u)) goto done4;
    input = load<U32>(6315424u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6315356u, 0)) & 1u)) goto done5;
    input = load<U32>(6315348u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6315312u, 0)) & 1u)) goto done6;
    input = load<U32>(6315304u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7525
void owners7525(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6315040u, 0)) goto done2;
    input = load<U32>(6315036u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6315036u, 0, 4294967295u);
done2:;
    if (!load<U8>(6315032u, 0)) goto done3;
    input = load<U32>(6315024u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6315000u, 0)) & 1u)) goto done4;
    input = load<U32>(6314992u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6314924u, 0)) & 1u)) goto done5;
    input = load<U32>(6314916u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6314880u, 0)) & 1u)) goto done6;
    input = load<U32>(6314872u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7526
void owners7526(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6314608u, 0)) goto done2;
    input = load<U32>(6314604u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6314604u, 0, 4294967295u);
done2:;
    if (!load<U8>(6314600u, 0)) goto done3;
    input = load<U32>(6314592u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6314568u, 0)) & 1u)) goto done4;
    input = load<U32>(6314560u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6314492u, 0)) & 1u)) goto done5;
    input = load<U32>(6314484u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6314448u, 0)) & 1u)) goto done6;
    input = load<U32>(6314440u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7527
void owners7527(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6314176u, 0)) goto done2;
    input = load<U32>(6314172u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6314172u, 0, 4294967295u);
done2:;
    if (!load<U8>(6314168u, 0)) goto done3;
    input = load<U32>(6314160u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6314136u, 0)) & 1u)) goto done4;
    input = load<U32>(6314128u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6314060u, 0)) & 1u)) goto done5;
    input = load<U32>(6314052u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6314016u, 0)) & 1u)) goto done6;
    input = load<U32>(6314008u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7535
void owners7535(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6325848u, 0)) goto done2;
    input = load<U32>(6325844u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6325844u, 0, 4294967295u);
done2:;
    if (!load<U8>(6325840u, 0)) goto done3;
    input = load<U32>(6325832u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6325808u, 0)) & 1u)) goto done4;
    input = load<U32>(6325800u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6325732u, 0)) & 1u)) goto done5;
    input = load<U32>(6325724u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6325688u, 0)) & 1u)) goto done6;
    input = load<U32>(6325680u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7536
void owners7536(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6325416u, 0)) goto done2;
    input = load<U32>(6325412u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6325412u, 0, 4294967295u);
done2:;
    if (!load<U8>(6325408u, 0)) goto done3;
    input = load<U32>(6325400u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6325376u, 0)) & 1u)) goto done4;
    input = load<U32>(6325368u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6325300u, 0)) & 1u)) goto done5;
    input = load<U32>(6325292u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6325256u, 0)) & 1u)) goto done6;
    input = load<U32>(6325248u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7545
void owners7545(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6337204u, 0)) goto done2;
    input = load<U32>(6337200u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6337200u, 0, 4294967295u);
done2:;
    if (!load<U8>(6337196u, 0)) goto done3;
    input = load<U32>(6337188u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6337164u, 0)) & 1u)) goto done4;
    input = load<U32>(6337156u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6337088u, 0)) & 1u)) goto done5;
    input = load<U32>(6337080u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6337044u, 0)) & 1u)) goto done6;
    input = load<U32>(6337036u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7546
void owners7546(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6336772u, 0)) goto done2;
    input = load<U32>(6336768u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6336768u, 0, 4294967295u);
done2:;
    if (!load<U8>(6336764u, 0)) goto done3;
    input = load<U32>(6336756u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6336732u, 0)) & 1u)) goto done4;
    input = load<U32>(6336724u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6336656u, 0)) & 1u)) goto done5;
    input = load<U32>(6336648u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6336612u, 0)) & 1u)) goto done6;
    input = load<U32>(6336604u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7547
void owners7547(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6336340u, 0)) goto done2;
    input = load<U32>(6336336u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6336336u, 0, 4294967295u);
done2:;
    if (!load<U8>(6336332u, 0)) goto done3;
    input = load<U32>(6336324u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6336300u, 0)) & 1u)) goto done4;
    input = load<U32>(6336292u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6336224u, 0)) & 1u)) goto done5;
    input = load<U32>(6336216u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6336180u, 0)) & 1u)) goto done6;
    input = load<U32>(6336172u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7549
void owners7549(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6335908u, 0)) goto done2;
    input = load<U32>(6335904u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6335904u, 0, 4294967295u);
done2:;
    if (!load<U8>(6335900u, 0)) goto done3;
    input = load<U32>(6335892u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6335868u, 0)) & 1u)) goto done4;
    input = load<U32>(6335860u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6335792u, 0)) & 1u)) goto done5;
    input = load<U32>(6335784u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6335748u, 0)) & 1u)) goto done6;
    input = load<U32>(6335740u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7550
void owners7550(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6335476u, 0)) goto done2;
    input = load<U32>(6335472u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6335472u, 0, 4294967295u);
done2:;
    if (!load<U8>(6335468u, 0)) goto done3;
    input = load<U32>(6335460u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6335436u, 0)) & 1u)) goto done4;
    input = load<U32>(6335428u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6335360u, 0)) & 1u)) goto done5;
    input = load<U32>(6335352u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6335316u, 0)) & 1u)) goto done6;
    input = load<U32>(6335308u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7551
void owners7551(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6335044u, 0)) goto done2;
    input = load<U32>(6335040u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6335040u, 0, 4294967295u);
done2:;
    if (!load<U8>(6335036u, 0)) goto done3;
    input = load<U32>(6335028u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6335004u, 0)) & 1u)) goto done4;
    input = load<U32>(6334996u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6334928u, 0)) & 1u)) goto done5;
    input = load<U32>(6334920u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6334884u, 0)) & 1u)) goto done6;
    input = load<U32>(6334876u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7552
void owners7552(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6334612u, 0)) goto done2;
    input = load<U32>(6334608u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6334608u, 0, 4294967295u);
done2:;
    if (!load<U8>(6334604u, 0)) goto done3;
    input = load<U32>(6334596u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6334572u, 0)) & 1u)) goto done4;
    input = load<U32>(6334564u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6334496u, 0)) & 1u)) goto done5;
    input = load<U32>(6334488u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6334452u, 0)) & 1u)) goto done6;
    input = load<U32>(6334444u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7553
void owners7553(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6334180u, 0)) goto done2;
    input = load<U32>(6334176u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6334176u, 0, 4294967295u);
done2:;
    if (!load<U8>(6334172u, 0)) goto done3;
    input = load<U32>(6334164u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6334140u, 0)) & 1u)) goto done4;
    input = load<U32>(6334132u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6334064u, 0)) & 1u)) goto done5;
    input = load<U32>(6334056u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6334020u, 0)) & 1u)) goto done6;
    input = load<U32>(6334012u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7554
void owners7554(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6333748u, 0)) goto done2;
    input = load<U32>(6333744u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6333744u, 0, 4294967295u);
done2:;
    if (!load<U8>(6333740u, 0)) goto done3;
    input = load<U32>(6333732u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6333708u, 0)) & 1u)) goto done4;
    input = load<U32>(6333700u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6333632u, 0)) & 1u)) goto done5;
    input = load<U32>(6333624u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6333588u, 0)) & 1u)) goto done6;
    input = load<U32>(6333580u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7558
void owners7558(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6331964u, 0)) goto done2;
    input = load<U32>(6331960u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6331960u, 0, 4294967295u);
done2:;
    if (!load<U8>(6331956u, 0)) goto done3;
    input = load<U32>(6331948u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6331924u, 0)) & 1u)) goto done4;
    input = load<U32>(6331916u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6331848u, 0)) & 1u)) goto done5;
    input = load<U32>(6331840u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6331804u, 0)) & 1u)) goto done6;
    input = load<U32>(6331796u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7559
void owners7559(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6331532u, 0)) goto done2;
    input = load<U32>(6331528u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6331528u, 0, 4294967295u);
done2:;
    if (!load<U8>(6331524u, 0)) goto done3;
    input = load<U32>(6331516u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6331492u, 0)) & 1u)) goto done4;
    input = load<U32>(6331484u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6331416u, 0)) & 1u)) goto done5;
    input = load<U32>(6331408u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6331372u, 0)) & 1u)) goto done6;
    input = load<U32>(6331364u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7560
void owners7560(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6331100u, 0)) goto done2;
    input = load<U32>(6331096u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6331096u, 0, 4294967295u);
done2:;
    if (!load<U8>(6331092u, 0)) goto done3;
    input = load<U32>(6331084u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6331060u, 0)) & 1u)) goto done4;
    input = load<U32>(6331052u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6330984u, 0)) & 1u)) goto done5;
    input = load<U32>(6330976u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6330940u, 0)) & 1u)) goto done6;
    input = load<U32>(6330932u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7561
void owners7561(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6330668u, 0)) goto done2;
    input = load<U32>(6330664u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6330664u, 0, 4294967295u);
done2:;
    if (!load<U8>(6330660u, 0)) goto done3;
    input = load<U32>(6330652u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6330628u, 0)) & 1u)) goto done4;
    input = load<U32>(6330620u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6330552u, 0)) & 1u)) goto done5;
    input = load<U32>(6330544u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6330508u, 0)) & 1u)) goto done6;
    input = load<U32>(6330500u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7562
void owners7562(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6330236u, 0)) goto done2;
    input = load<U32>(6330232u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6330232u, 0, 4294967295u);
done2:;
    if (!load<U8>(6330228u, 0)) goto done3;
    input = load<U32>(6330220u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6330196u, 0)) & 1u)) goto done4;
    input = load<U32>(6330188u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6330120u, 0)) & 1u)) goto done5;
    input = load<U32>(6330112u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6330076u, 0)) & 1u)) goto done6;
    input = load<U32>(6330068u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7563
void owners7563(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6329804u, 0)) goto done2;
    input = load<U32>(6329800u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6329800u, 0, 4294967295u);
done2:;
    if (!load<U8>(6329796u, 0)) goto done3;
    input = load<U32>(6329788u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6329764u, 0)) & 1u)) goto done4;
    input = load<U32>(6329756u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6329688u, 0)) & 1u)) goto done5;
    input = load<U32>(6329680u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6329644u, 0)) & 1u)) goto done6;
    input = load<U32>(6329636u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7564
void owners7564(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6329372u, 0)) goto done2;
    input = load<U32>(6329368u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6329368u, 0, 4294967295u);
done2:;
    if (!load<U8>(6329364u, 0)) goto done3;
    input = load<U32>(6329356u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6329332u, 0)) & 1u)) goto done4;
    input = load<U32>(6329324u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6329256u, 0)) & 1u)) goto done5;
    input = load<U32>(6329248u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6329212u, 0)) & 1u)) goto done6;
    input = load<U32>(6329204u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7565
void owners7565(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6328940u, 0)) goto done2;
    input = load<U32>(6328936u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6328936u, 0, 4294967295u);
done2:;
    if (!load<U8>(6328932u, 0)) goto done3;
    input = load<U32>(6328924u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6328900u, 0)) & 1u)) goto done4;
    input = load<U32>(6328892u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6328824u, 0)) & 1u)) goto done5;
    input = load<U32>(6328816u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6328780u, 0)) & 1u)) goto done6;
    input = load<U32>(6328772u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7566
void owners7566(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6328508u, 0)) goto done2;
    input = load<U32>(6328504u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6328504u, 0, 4294967295u);
done2:;
    if (!load<U8>(6328500u, 0)) goto done3;
    input = load<U32>(6328492u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6328468u, 0)) & 1u)) goto done4;
    input = load<U32>(6328460u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6328392u, 0)) & 1u)) goto done5;
    input = load<U32>(6328384u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6328348u, 0)) & 1u)) goto done6;
    input = load<U32>(6328340u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7567
void owners7567(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6328076u, 0)) goto done2;
    input = load<U32>(6328072u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6328072u, 0, 4294967295u);
done2:;
    if (!load<U8>(6328068u, 0)) goto done3;
    input = load<U32>(6328060u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6328036u, 0)) & 1u)) goto done4;
    input = load<U32>(6328028u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6327960u, 0)) & 1u)) goto done5;
    input = load<U32>(6327952u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6327916u, 0)) & 1u)) goto done6;
    input = load<U32>(6327908u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7574
void owners7574(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6356792u, 0)) goto done2;
    input = load<U32>(6356788u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6356788u, 0, 4294967295u);
done2:;
    if (!load<U8>(6356784u, 0)) goto done3;
    input = load<U32>(6356776u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6356752u, 0)) & 1u)) goto done4;
    input = load<U32>(6356744u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6356676u, 0)) & 1u)) goto done5;
    input = load<U32>(6356668u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6356632u, 0)) & 1u)) goto done6;
    input = load<U32>(6356624u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 7577
void owners7577(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6356360u, 0)) goto done2;
    input = load<U32>(6356356u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6356356u, 0, 4294967295u);
done2:;
    if (!load<U8>(6356352u, 0)) goto done3;
    input = load<U32>(6356344u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6356320u, 0)) & 1u)) goto done4;
    input = load<U32>(6356312u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6356244u, 0)) & 1u)) goto done5;
    input = load<U32>(6356236u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6356200u, 0)) & 1u)) goto done6;
    input = load<U32>(6356192u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

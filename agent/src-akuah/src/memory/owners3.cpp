#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "textgrowth.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 1291
void owners1291(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1;
    U64 value14 = 0;
    value2 = load<U32>(arg1, 0);
    word0 = value2 + (U32(load<U8>(arg2, 0)) * 30u);
    value3 = word0 + (U32(load<U8>(arg2, 1)) << 1);
    if (load<U16>(value3, 0)) goto done2;
    word0 = value3;
    value3 = load<U32>(arg1, 4);
    word1 = value2 + (U32(load<U8>(value3, 0)) * 30u);
    word1 = word1 + (U32(load<U8>(value3, 1)) << 1);
    store<U16>(word0, 0, (U32(load<U16>(word1, 0)) + 1u));
    value4 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 12);
    value13 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value13 + 1u));
    value2 = load<U32>(value4, 4);
    word0 = value2;
    value8 = load<U32>(value4, 0);
    value11 = value8 + 1u;
    if (word0 >= value11) {
        value3 = load<U32>(value4, 8);
        goto done3;
    }
    value2 = value2 ? (value2 << 1) : 8u;
    do {
        value7 = value2;
        value2 = value7 << 1;
    } while (value7 < value11);
    value6 = load<U32>(value4, 8);
    value3 = allocblock((value7 << 3));
    if (!value8) goto done6;
    value2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value9 = value8 & 4294967292u;
        do {
            value5 = value2 << 3;
            store<U64>((value3 + value5), 0u, (load<U64>((value5 + value6), 0u)));
            value10 = value5 | 8u;
            store<U64>((value3 + value10), 0u, (load<U64>((value6 + value10), 0u)));
            value10 = value5 | 16u;
            store<U64>((value3 + value10), 0u, (load<U64>((value6 + value10), 0u)));
            value5 = value5 | 24u;
            store<U64>((value3 + value5), 0u, (load<U64>((value5 + value6), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value9);
    }
    value5 = value8 & 3u;
    if (!value5) goto done6;
    do {
        value9 = value2 << 3;
        store<U64>((value3 + value9), 0u, (load<U64>((value6 + value9), 0u)));
        ++value2;
        ++value12;
        word0 = value12;
    } while (word0 != value5);
done6:;
    freeblock(value6);
    store<U32>(value4, 8, value3);
    store<U32>(value4, 4, value7);
done3:;
    arg2 = U32(load<U16>(arg2, 0));
    value2 = value3 + (value8 << 3);
    store<U32>(value2, 4, value13);
    store<U16>(value2, 0, arg2);
    store<U32>(value4, 0, value11);
    arg2 = load<U32>(arg1, 8);
    arg1 = load<U32>(arg2, 0);
    if (S32(arg1) < 2) goto done2;
    value7 = load<U32>(arg2, 8);
    value2 = value7 + (arg1 << 3);
    word0 = load<U32>((value2 - 4u), 0u);
    arg2 = ((arg1 & 536870911u) - 2u) >> 1;
    value4 = load<U32>((value7 + (arg2 << 3)), 4u);
    if (word0 >= value4) goto done2;
    value2 = value2 - 8u;
    value14 = load<U64>(value2, 0);
    value8 = U32(value14);
    value6 = U32((value14 >> (32ull & 63)));
    value5 = U32((value14 >> (8ull & 63)));
    do {
        value3 = arg2;
        arg1 = value7 + (value3 << 3);
        store<U8>(value2, 0, U32(load<U8>(arg1, 0)));
        arg2 = U32(load<U8>(arg1, 1));
        store<U32>(value2, 4, value4);
        store<U8>(value2, 1, arg2);
        if (!value3) {
            value3 = 0u;
            goto done11;
        }
        value2 = arg1;
        arg2 = sdiv<S32>((value3 - 1u), 2u);
        value4 = load<U32>((value7 + (arg2 << 3)), 4u);
        word0 = value4;
    } while (word0 > value6);
done11:;
    store<U8>(arg1, 1, value5);
    store<U8>(arg1, 0, value8);
    store<U32>((value7 + (value3 << 3)), 4u, value6);
done2:;
}

// 原函式 1293
void owners1293(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1;
    U64 value14 = 0;
    value2 = load<U32>(arg1, 0);
    word0 = value2 + (U32(load<U8>(arg2, 0)) * 10u);
    value3 = word0 + (U32(load<U8>(arg2, 1)) << 1);
    if (load<U16>(value3, 0)) goto done2;
    word0 = value3;
    value3 = load<U32>(arg1, 4);
    word1 = value2 + (U32(load<U8>(value3, 0)) * 10u);
    word1 = word1 + (U32(load<U8>(value3, 1)) << 1);
    store<U16>(word0, 0, (U32(load<U16>(word1, 0)) + 1u));
    value4 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 12);
    value13 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value13 + 1u));
    value2 = load<U32>(value4, 4);
    word0 = value2;
    value8 = load<U32>(value4, 0);
    value11 = value8 + 1u;
    if (word0 >= value11) {
        value3 = load<U32>(value4, 8);
        goto done3;
    }
    value2 = value2 ? (value2 << 1) : 8u;
    do {
        value7 = value2;
        value2 = value7 << 1;
    } while (value7 < value11);
    value6 = load<U32>(value4, 8);
    value3 = allocblock((value7 << 3));
    if (!value8) goto done6;
    value2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value9 = value8 & 4294967292u;
        do {
            value5 = value2 << 3;
            store<U64>((value3 + value5), 0u, (load<U64>((value5 + value6), 0u)));
            value10 = value5 | 8u;
            store<U64>((value3 + value10), 0u, (load<U64>((value6 + value10), 0u)));
            value10 = value5 | 16u;
            store<U64>((value3 + value10), 0u, (load<U64>((value6 + value10), 0u)));
            value5 = value5 | 24u;
            store<U64>((value3 + value5), 0u, (load<U64>((value5 + value6), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value9);
    }
    value5 = value8 & 3u;
    if (!value5) goto done6;
    do {
        value9 = value2 << 3;
        store<U64>((value3 + value9), 0u, (load<U64>((value6 + value9), 0u)));
        ++value2;
        ++value12;
        word0 = value12;
    } while (word0 != value5);
done6:;
    freeblock(value6);
    store<U32>(value4, 8, value3);
    store<U32>(value4, 4, value7);
done3:;
    arg2 = U32(load<U16>(arg2, 0));
    value2 = value3 + (value8 << 3);
    store<U32>(value2, 4, value13);
    store<U16>(value2, 0, arg2);
    store<U32>(value4, 0, value11);
    arg2 = load<U32>(arg1, 8);
    arg1 = load<U32>(arg2, 0);
    if (S32(arg1) < 2) goto done2;
    value7 = load<U32>(arg2, 8);
    value2 = value7 + (arg1 << 3);
    word0 = load<U32>((value2 - 4u), 0u);
    arg2 = ((arg1 & 536870911u) - 2u) >> 1;
    value4 = load<U32>((value7 + (arg2 << 3)), 4u);
    if (word0 >= value4) goto done2;
    value2 = value2 - 8u;
    value14 = load<U64>(value2, 0);
    value8 = U32(value14);
    value6 = U32((value14 >> (32ull & 63)));
    value5 = U32((value14 >> (8ull & 63)));
    do {
        value3 = arg2;
        arg1 = value7 + (value3 << 3);
        store<U8>(value2, 0, U32(load<U8>(arg1, 0)));
        arg2 = U32(load<U8>(arg1, 1));
        store<U32>(value2, 4, value4);
        store<U8>(value2, 1, arg2);
        if (!value3) {
            value3 = 0u;
            goto done11;
        }
        value2 = arg1;
        arg2 = sdiv<S32>((value3 - 1u), 2u);
        value4 = load<U32>((value7 + (arg2 << 3)), 4u);
        word0 = value4;
    } while (word0 > value6);
done11:;
    store<U8>(arg1, 1, value5);
    store<U8>(arg1, 0, value8);
    store<U32>((value7 + (value3 << 3)), 4u, value6);
done2:;
}

// 原函式 1317
void growtextstorage(U32 dest, U32 capacity, U32 extra, U32 oldsize, U32 split) {
    const U32 frame = clientmem::pushframe(16);
    if (extra > 4294967279u - capacity) {
        actions630();
        __builtin_trap();
    }
    const U32 olddata = textview{dest}.data();
    const U32 bytes = textgrowthbytes(frame, capacity, extra);
    const U32 data = newblock(bytes);
    if (split) copyifnonempty(data, olddata, split);
    if (oldsize != split) copyifnonempty(data + split, split + olddata, oldsize - split);
    if (capacity != 10u) freeblock(olddata);
    // 呼叫端補上新增內容、長度及結尾零。
    store<U32>(dest, 0, data);
    store<U32>(dest, 8, bytes | 0x80000000u);
    clientmem::popframe(frame, 16);
}

// 原函式 1326
void owners1326(U32 input) {
    freeblock(recordwriters1119(input));
}

// 原函式 1341
U32 owners1341(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, scratch6 = 0, value7 = 0, value8 = 0;
    U32 scratch9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, word0, word1, word2;
    U64 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, wide1;
    U64 wide0;
    frame = clientmem::pushframe(144);
    value3 = fillmemory(frame, 0u, 144u);
    store<U32>(value3, 76, 4294967295u);
    store<U32>(value3, 44, arg1);
    store<U32>(value3, 32, 1427u);
    store<U32>(value3, 84, arg1);
    value14 = arg3;
    arg1 = 0u;
    scratch6 = clientmem::pushframe(304);
    word0 = load<U32>(value3, 76);
    if (load<U32>(value3, 4)) goto done5;
    word0 = indirect1334(value3);
    if (load<U32>(value3, 4)) goto done5;
    goto done4;
done5:;
    frame = load<U8>(arg2, 0);
    word0 = frame;
    if (!word0) goto done2;
repeat10:;
    arg3 = frame & 255u;
    word0 = arg3;
    if (U32(word0 == 32u) | U32((arg3 - 9u) < 5u)) {
        do {
            frame = arg2;
            arg2 = frame + 1u;
            arg3 = load<U8>(frame, 1);
            word0 = arg3;
        } while (U32(word0 == 32u) | U32((arg3 - 9u) < 5u));
        recordwriters714(value3, 0ull);
        do {
            arg2 = load<U32>(value3, 4);
            word0 = arg2;
            if (word0 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (arg2 + 1u));
                word0 = load<U8>(arg2, 0);
                goto done16;
            }
            word0 = indirect498(value3);
        done16:;
            arg2 = word0;
        } while (U32(word0 == 32u) | U32((arg2 - 9u) < 5u));
        arg2 = load<U32>(value3, 4);
        if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
            --arg2;
            store<U32>(value3, 4, arg2);
        }
        wide0 = U64(S32((arg2 - load<U32>(value3, 44))));
        value20 = wide0 + (load<U64>(value3, 120) + value20);
        goto done12;
    }
    if (arg3 == 37u) {
        arg3 = load<U8>(arg2, 1);
        word0 = arg3;
        if (word0 == 42u) goto done21;
        if (arg3 != 37u) goto done20;
    }
    recordwriters714(value3, 0ull);
    if (U32(load<U8>(arg2, 0)) == 37u) {
        do {
            arg3 = load<U32>(value3, 4);
            word0 = arg3;
            if (word0 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (arg3 + 1u));
                word0 = load<U8>(arg3, 0);
                goto done26;
            }
            word0 = indirect498(value3);
        done26:;
            frame = word0;
            arg3 = word0;
        } while (U32(word0 == 32u) | U32((arg3 - 9u) < 5u));
        ++arg2;
        goto done23;
    }
    arg3 = load<U32>(value3, 4);
    word0 = arg3;
    if (word0 != load<U32>(value3, 104)) {
        store<U32>(value3, 4, (arg3 + 1u));
        frame = U32(load<U8>(arg3, 0));
        goto done23;
    }
    frame = indirect498(value3);
done23:;
    if (U32(load<U8>(arg2, 0)) != frame) {
        if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
            store<U32>(value3, 4, (load<U32>(value3, 4) - 1u));
        }
        if (S32(frame) >= 0) goto done2;
        value7 = 0u;
        if (value15) goto done2;
        goto done4;
    }
    word0 = load<U32>(value3, 4);
    wide0 = U64(S32((word0 - load<U32>(value3, 44))));
    value20 = wide0 + (load<U64>(value3, 120) + value20);
    frame = arg2;
    goto done12;
done21:;
    value8 = 0u;
    word0 = arg2 + 2u;
    goto done19;
done20:;
    if ((arg3 - 48u) >= 10u) goto done31;
    if (U32(load<U8>(arg2, 2)) != 36u) goto done31;
    frame = stackptr - 16u;
    store<U32>(frame, 12, value14);
    arg3 = arg3 - 48u;
    arg3 = value14 + U32(U32(arg3 > 1u) ? ((arg3 << 2) - 4u) : 0u);
    store<U32>(frame, 8, (arg3 + 4u));
    value8 = load<U32>(arg3, 0);
    word0 = arg2 + 3u;
    goto done19;
done31:;
    value8 = load<U32>(value14, 0);
    value14 = value14 + 4u;
    word0 = arg2 + 1u;
done19:;
    arg2 = word0;
    arg3 = 0u;
repeat32:;
    value4 = load<U8>(arg2, 0);
    word0 = value4;
    if ((word0 - 48u) < 10u) {
        ++arg2;
        arg3 = ((arg3 * 10u) + value4) - 48u;
        goto repeat32;
    }
    value12 = 0u;
    if (value4 == 109u) {
        value10 = 0u;
        value12 = U32(value8 != 0u);
        value4 = U32(load<U8>(arg2, 1));
        ++arg2;
        arg1 = 0u;
    }
    frame = arg2 + 1u;
    scratch9 = 3u;
    value7 = value12;
    switch (((value4 & 255u) - 65u)) {
        case 0: goto done36;
        case 1: goto done6;
        case 2: goto done36;
        case 3: goto done6;
        case 4: goto done36;
        case 5: goto done36;
        case 6: goto done36;
        case 7: goto done6;
        case 8: goto done6;
        case 9: goto done6;
        case 10: goto done6;
        case 11: goto done37;
        case 12: goto done6;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done6;
        case 17: goto done6;
        case 18: goto done36;
        case 19: goto done6;
        case 20: goto done6;
        case 21: goto done6;
        case 22: goto done6;
        case 23: goto done36;
        case 24: goto done6;
        case 25: goto done6;
        case 26: goto done36;
        case 27: goto done6;
        case 28: goto done6;
        case 29: goto done6;
        case 30: goto done6;
        case 31: goto done6;
        case 32: goto done36;
        case 33: goto done6;
        case 34: goto done36;
        case 35: goto done36;
        case 36: goto done36;
        case 37: goto done36;
        case 38: goto done36;
        case 39: goto done40;
        case 40: goto done36;
        case 41: goto done35;
        case 42: goto done6;
        case 43: goto done39;
        case 44: goto done6;
        case 45: goto done36;
        case 46: goto done36;
        case 47: goto done36;
        case 48: goto done6;
        case 49: goto done6;
        case 50: goto done36;
        case 51: goto done38;
        case 52: goto done36;
        case 53: goto done6;
        case 54: goto done6;
        case 55: goto done36;
        case 56: goto done6;
        case 57: goto done38;
        default: goto done6;
    }
done40:;
    word0 = arg2 + 2u;
    arg2 = U32(load<U8>(arg2, 1)) == 104u;
    frame = arg2 ? word0 : frame;
    scratch9 = arg2 ? 4294967294u : 4294967295u;
    goto done35;
done39:;
    word0 = arg2 + 2u;
    arg2 = U32(load<U8>(arg2, 1)) == 108u;
    frame = arg2 ? word0 : frame;
    scratch9 = arg2 ? 3u : 1u;
    goto done35;
done38:;
    scratch9 = 1u;
    goto done35;
done37:;
    scratch9 = 2u;
    goto done35;
done36:;
    scratch9 = 0u;
    frame = arg2;
done35:;
    arg2 = load<U8>(frame, 0);
    value4 = (arg2 & 47u) == 3u;
    value16 = value4 ? 1u : scratch9;
    value11 = value4 ? (arg2 | 32u) : arg2;
    word0 = value11;
    if (word0 == 91u) goto done41;
    if (value11 != 110u) {
        if (value11 != 99u) goto done42;
        arg3 = U32(U32(S32(arg3) > 1) ? arg3 : 1u);
        goto done41;
    }
    recordwriters1736(value8, value16, value20);
    goto done12;
done42:;
    recordwriters714(value3, 0ull);
    do {
        arg2 = load<U32>(value3, 4);
        word0 = arg2;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg2 + 1u));
            word0 = load<U8>(arg2, 0);
            goto done45;
        }
        word0 = indirect498(value3);
    done45:;
        arg2 = word0;
    } while (U32(word0 == 32u) | U32((arg2 - 9u) < 5u));
    arg2 = load<U32>(value3, 4);
    if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
        --arg2;
        store<U32>(value3, 4, arg2);
    }
    wide0 = U64(S32((arg2 - load<U32>(value3, 44))));
    value20 = wide0 + (load<U64>(value3, 120) + value20);
done41:;
    value18 = U64(S32(arg3));
    recordwriters714(value3, value18);
    arg2 = load<U32>(value3, 4);
    word0 = arg2;
    if (word0 != load<U32>(value3, 104)) {
        store<U32>(value3, 4, (arg2 + 1u));
        goto done48;
    }
    if (S32(indirect498(value3)) < 0) goto done7;
done48:;
    if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
        store<U32>(value3, 4, (load<U32>(value3, 4) - 1u));
    }
    arg2 = 16u;
    switch ((value11 - 88u)) {
        case 0: goto done54;
        case 1: goto done51;
        case 2: goto done51;
        case 3: goto done58;
        case 4: goto done51;
        case 5: goto done51;
        case 6: goto done51;
        case 7: goto done51;
        case 8: goto done51;
        case 9: goto done59;
        case 10: goto done51;
        case 11: goto done58;
        case 12: goto done56;
        case 13: goto done59;
        case 14: goto done59;
        case 15: goto done59;
        case 16: goto done51;
        case 17: goto done55;
        case 18: goto done51;
        case 19: goto done51;
        case 20: goto done51;
        case 21: goto done51;
        case 22: goto done51;
        case 23: goto done57;
        case 24: goto done54;
        case 25: goto done51;
        case 26: goto done51;
        case 27: goto done58;
        case 28: goto done51;
        case 29: goto done56;
        case 30: goto done51;
        case 31: goto done51;
        case 32: goto done54;
        default: goto done60;
    }
done60:;
    arg2 = value11 - 65u;
    word0 = arg2;
    if (word0 > 6u) goto done51;
    if (!((1u << (arg2 & 31)) & 113u)) goto done51;
done59:;
    recordwriters1747((scratch6 + 8u), value3, value16, 0u);
    wide0 = load<U64>(value3, 120);
    word2 = load<U32>(value3, 4);
    if (wide0 != (0ull - (U64(S32((word2 - load<U32>(value3, 44))))))) goto done53;
    goto done8;
done58:;
    if ((value11 | 16u) == 115u) {
        word0 = fillmemory((scratch6 + 32u), 4294967295u, 257u);
        store<U8>(scratch6, 32, 0u);
        if (value11 != 115u) goto done52;
        store<U8>(scratch6, 65, 0u);
        store<U8>(scratch6, 46, 0u);
        store<U32>(scratch6, 42, 0u);
        goto done52;
    }
    arg2 = load<U8>(frame, 1);
    value4 = arg2 == 94u;
    word0 = fillmemory((scratch6 + 32u), value4, 257u);
    store<U8>(scratch6, 32, 0u);
    value7 = value4 ? (frame + 2u) : (frame + 1u);
    frame = load<U8>((frame + (value4 ? 2u : 1u)), 0u);
    word0 = frame;
    if (word0 != 45u) {
        if (frame == 93u) goto done64;
        scratch9 = U32(arg2 != 94u);
        word0 = value7;
        goto done62;
    }
    scratch9 = arg2 != 94u;
    store<U8>(scratch6, 78, scratch9);
    goto done63;
done64:;
    scratch9 = arg2 != 94u;
    store<U8>(scratch6, 126, scratch9);
done63:;
    word0 = value7 + 1u;
done62:;
    frame = word0;
repeat66:;
    value4 = load<U8>(frame, 0);
    word0 = value4;
    if (word0 != 45u) {
        if (!value4) goto done7;
        if (value4 == 93u) goto done52;
        goto done67;
    }
    value4 = 45u;
    value7 = load<U8>(frame, 1);
    word0 = value7;
    if (!word0) goto done67;
    if (value7 == 93u) goto done67;
    value13 = frame + 1u;
    arg2 = load<U8>((frame - 1u), 0u);
    word1 = arg2;
    if (value7 <= word1) {
        value4 = value7;
        goto done69;
    }
    do {
        ++arg2;
        store<U8>((arg2 + (scratch6 + 32u)), 0u, scratch9);
        value4 = load<U8>(value13, 0);
        word1 = value4;
    } while (arg2 < word1);
done69:;
    frame = value13;
done67:;
    store<U8>((value4 + scratch6), 33u, scratch9);
    ++frame;
    goto repeat66;
done57:;
    arg2 = 8u;
    goto done54;
done56:;
    arg2 = 10u;
    goto done54;
done55:;
    arg2 = 0u;
done54:;
    value18 = 0ull;
    value4 = 0u;
    value7 = 0u;
    value13 = 0u;
    scratch9 = clientmem::pushframe(16);
    if (arg2 == 1u) {
        store<U32>(6568180u, 0, 28u);
        goto done72;
    }
    do {
        arg3 = load<U32>(value3, 4);
        word0 = arg3;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg3 + 1u));
            word0 = load<U8>(arg3, 0);
            goto done75;
        }
        word0 = indirect498(value3);
    done75:;
        arg3 = word0;
    } while (U32(word0 == 32u) | U32((arg3 - 9u) < 5u));
    switch ((arg3 - 43u)) {
        case 0: goto done78;
        case 1: goto done77;
        case 2: goto done78;
        default: goto done77;
    }
done78:;
    value13 = U32(U32(arg3 == 45u) ? 4294967295u : 0u);
    arg3 = load<U32>(value3, 4);
    word0 = arg3;
    if (word0 != load<U32>(value3, 104)) {
        store<U32>(value3, 4, (arg3 + 1u));
        arg3 = U32(load<U8>(arg3, 0));
        goto done77;
    }
    arg3 = indirect498(value3);
done77:;
    if (U32(arg2 != 0u) & U32(arg2 != 16u)) goto done84;
    if (arg3 != 48u) goto done84;
    arg3 = load<U32>(value3, 4);
    word0 = arg3;
    if (word0 != load<U32>(value3, 104)) {
        store<U32>(value3, 4, (arg3 + 1u));
        word0 = load<U8>(arg3, 0);
        goto done85;
    }
    word0 = indirect498(value3);
done85:;
    arg3 = word0;
    if ((word0 & 4294967263u) == 88u) {
        arg2 = 16u;
        arg3 = load<U32>(value3, 4);
        word0 = arg3;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg3 + 1u));
            word0 = load<U8>(arg3, 0);
            goto done88;
        }
        word0 = indirect498(value3);
    done88:;
        arg3 = word0;
        if (U32(load<U8>((word0 + 4597073u), 0u)) < 16u) goto done82;
        if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
            store<U32>(value3, 4, (load<U32>(value3, 4) - 1u));
        }
        recordwriters714(value3, 0ull);
        goto done72;
    }
    if (arg2) goto done83;
    arg2 = 8u;
    goto done82;
done84:;
    arg2 = arg2 ? arg2 : 10u;
    word0 = arg2;
    if (word0 > U32(load<U8>((arg3 + 4597073u), 0u))) goto done83;
    if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
        store<U32>(value3, 4, (load<U32>(value3, 4) - 1u));
    }
    recordwriters714(value3, 0ull);
    store<U32>(6568180u, 0, 28u);
    goto done72;
done83:;
    if (arg2 != 10u) goto done82;
    value4 = arg3 - 48u;
    word0 = value4;
    if (word0 <= 9u) {
        arg2 = 0u;
        do {
            arg2 = (arg2 * 10u) + value4;
            word0 = arg2 < 429496729u;
            arg3 = load<U32>(value3, 4);
            if (arg3 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (arg3 + 1u));
                word1 = load<U8>(arg3, 0);
                goto done94;
            }
            word1 = indirect498(value3);
        done94:;
            arg3 = word1;
            value4 = word1 - 48u;
            word1 = value4;
        } while (word0 & U32(word1 <= 9u));
        value18 = U64(arg2);
    }
    if (value4 > 9u) goto done96;
    value19 = value18 * 10ull;
    value21 = U64(value4);
    do {
        value18 = value19 + value21;
        arg2 = load<U32>(value3, 4);
        word0 = arg2;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg2 + 1u));
            word0 = load<U8>(arg2, 0);
            goto done98;
        }
        word0 = indirect498(value3);
    done98:;
        arg3 = word0;
        value4 = word0 - 48u;
        word0 = value4;
        if (word0 > 9u) goto done96;
        if (value18 >= 1844674407370955162ull) goto done96;
        value19 = value18 * 10ull;
        wide0 = value19;
        value21 = U64(value4);
        wide1 = value21;
    } while (wide0 <= (wide1 ^ 18446744073709551615ull));
    arg2 = 10u;
    goto done81;
done96:;
    arg2 = 10u;
    if (value4 <= 9u) goto done81;
    goto done80;
done82:;
    if (arg2 & (arg2 - 1u)) {
        value7 = load<U8>((arg3 + 4597073u), 0u);
        word0 = value7;
        if (word0 < arg2) {
            do {
                value4 = (arg2 * value4) + value7;
                word0 = value4 < 119304647u;
                arg3 = load<U32>(value3, 4);
                if (arg3 != load<U32>(value3, 104)) {
                    store<U32>(value3, 4, (arg3 + 1u));
                    word1 = load<U8>(arg3, 0);
                    goto done103;
                }
                word1 = indirect498(value3);
            done103:;
                arg3 = word1;
                value7 = load<U8>((word1 + 4597073u), 0u);
                word1 = value7;
            } while (word0 & U32(word1 < arg2));
            value18 = U64(value4);
        }
        if (arg2 <= value7) goto done81;
        value19 = U64(arg2);
        do {
            value21 = value18 * value19;
            wide0 = value21;
            value22 = U64(value7) & 255ull;
            if (wide0 > (value22 ^ 18446744073709551615ull)) goto done81;
            value18 = value21 + value22;
            word0 = arg2;
            arg3 = load<U32>(value3, 4);
            if (arg3 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (arg3 + 1u));
                word1 = load<U8>(arg3, 0);
                goto done106;
            }
            word1 = indirect498(value3);
        done106:;
            arg3 = word1;
            value7 = load<U8>((word1 + 4597073u), 0u);
            if (word0 <= value7) goto done81;
            recordwriters587(scratch9, value19, 0ull, value18, 0ull);
        } while (!load<U64>(scratch9, 8));
        goto done81;
    }
    value17 = U32(load<S8>(((((arg2 * 23u) >> 5) & 7u) + 4597329u), 0u));
    value4 = load<U8>((arg3 + 4597073u), 0u);
    word0 = value4;
    if (word0 < arg2) {
        do {
            value7 = (value7 << (value17 & 31)) | value4;
            word0 = value7 < 134217728u;
            arg3 = load<U32>(value3, 4);
            if (arg3 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (arg3 + 1u));
                word1 = load<U8>(arg3, 0);
                goto done110;
            }
            word1 = indirect498(value3);
        done110:;
            arg3 = word1;
            value4 = load<U8>((word1 + 4597073u), 0u);
            word1 = value4;
        } while (word0 & U32(word1 < arg2));
        value18 = U64(value7);
    }
    if (arg2 <= value4) goto done81;
    value19 = U64(value17);
    value21 = 18446744073709551615ull >> (value19 & 63);
    if (value21 < value18) goto done81;
    do {
        value18 = (U64(value4) & 255ull) | (value18 << (value19 & 63));
        word0 = arg2;
        arg3 = load<U32>(value3, 4);
        if (arg3 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg3 + 1u));
            word1 = load<U8>(arg3, 0);
            goto done113;
        }
        word1 = indirect498(value3);
    done113:;
        arg3 = word1;
        value4 = load<U8>((word1 + 4597073u), 0u);
        word1 = value4;
        if (word0 <= word1) goto done81;
    } while (value18 <= value21);
done81:;
    if (arg2 <= U32(load<U8>((arg3 + 4597073u), 0u))) goto done80;
    do {
        word0 = arg2;
        arg3 = load<U32>(value3, 4);
        if (arg3 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg3 + 1u));
            word1 = load<U8>(arg3, 0);
            goto done116;
        }
        word1 = indirect498(value3);
    done116:;
    } while (word0 > U32(load<U8>((word1 + 4597073u), 0u)));
    store<U32>(6568180u, 0, 68u);
    value18 = 18446744073709551615ull;
    value13 = 0u;
done80:;
    if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
        store<U32>(value3, 4, (load<U32>(value3, 4) - 1u));
    }
    value19 = U64(S32(value13));
    value18 = (value18 ^ value19) - value19;
done72:;
    clientmem::popframe(scratch9, 16);
    wide0 = load<U64>(value3, 120);
    word2 = load<U32>(value3, 4);
    if (wide0 == (0ull - (U64(S32((word2 - load<U32>(value3, 44))))))) goto done8;
    if (value11 != 112u) goto done119;
    if (!value8) goto done119;
    store<U32>(value8, 0, value18);
    goto done51;
done119:;
    recordwriters1736(value8, value16, value18);
    goto done51;
done53:;
    if (!value8) goto done51;
    value18 = load<U64>(scratch6, 16);
    value19 = load<U64>(scratch6, 8);
    switch (value16) {
        case 0: goto done122;
        case 1: goto done121;
        case 2: goto done120;
        default: goto done51;
    }
done122:;
    store<F32>(value8, 0, recordreaders2384(value19, value18));
    goto done51;
done121:;
    store<F64>(value8, 0, recordreaders1533(value19, value18));
    goto done51;
done120:;
    store<U64>(value8, 0, value19);
    store<U64>(value8, 8, value18);
    goto done51;
done52:;
    value13 = value11 == 99u;
    arg3 = value13 ? (arg3 + 1u) : 31u;
    if (value16 == 1u) {
        value4 = value8;
        if (value12) {
            value4 = allocblock((arg3 << 2));
            word0 = value4;
            if (!word0) goto done9;
        }
        store<U64>(scratch6, 296, 0ull);
        arg2 = 0u;
        do {
            arg1 = value4;
        repeat128:;
            value4 = load<U32>(value3, 4);
            word0 = value4;
            if (word0 != load<U32>(value3, 104)) {
                store<U32>(value3, 4, (value4 + 1u));
                word0 = load<U8>(value4, 0);
                goto done129;
            }
            word0 = indirect498(value3);
        done129:;
            value4 = word0;
            if (!U32(load<U8>((word0 + scratch6), 33u))) goto done127;
            store<U8>(scratch6, 27, value4);
            value4 = recordwriters1120((scratch6 + 28u), (scratch6 + 27u), 1u, (scratch6 + 296u));
            word0 = value4;
            if (word0 == 4294967294u) goto repeat128;
            value10 = 0u;
            if (value4 == 4294967295u) goto done7;
            if (arg1) {
                store<U32>((arg1 + (arg2 << 2)), 0u, load<U32>(scratch6, 28));
                ++arg2;
            }
            if (!U32(value12 & U32(arg2 == arg3))) goto repeat128;
            value7 = 1u;
            arg2 = arg3;
            arg3 = (arg2 << 1) | 1u;
            value4 = owners778(arg1, (arg3 << 2));
        } while (value4);
        goto done6;
    done127:;
        value10 = 0u;
        arg3 = arg1;
        value4 = scratch6 + 296u;
        if (value4) {
            word0 = !load<U32>(value4, 0);
            goto done132;
        }
        word0 = 1u;
    done132:;
        if (!word0) goto done7;
        goto done123;
    }
    if (value12) {
        arg2 = 0u;
        value4 = allocblock(arg3);
        word0 = value4;
        if (!word0) goto done9;
        do {
            arg1 = value4;
            do {
                value4 = load<U32>(value3, 4);
                word0 = value4;
                if (word0 != load<U32>(value3, 104)) {
                    store<U32>(value3, 4, (value4 + 1u));
                    word0 = load<U8>(value4, 0);
                    goto done136;
                }
                word0 = indirect498(value3);
            done136:;
                value4 = word0;
                if (!U32(load<U8>((word0 + scratch6), 33u))) {
                    arg3 = 0u;
                    value10 = arg1;
                    goto done123;
                }
                store<U8>((arg1 + arg2), 0u, value4);
                ++arg2;
                word0 = arg2;
            } while (word0 != arg3);
            value7 = 1u;
            arg2 = arg3;
            arg3 = (arg2 << 1) | 1u;
            value4 = owners778(arg1, arg3);
        } while (value4);
        value10 = arg1;
        arg1 = 0u;
        goto done6;
    }
    arg2 = 0u;
    if (value8) {
    repeat140:;
        arg1 = load<U32>(value3, 4);
        word0 = arg1;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg1 + 1u));
            word0 = load<U8>(arg1, 0);
            goto done141;
        }
        word0 = indirect498(value3);
    done141:;
        arg1 = word0;
        if (load<U8>((word0 + scratch6), 33u)) {
            store<U8>((arg2 + value8), 0u, arg1);
            ++arg2;
            goto repeat140;
        }
        arg3 = 0u;
        arg1 = value8;
        value10 = arg1;
        word0 = value10;
        goto done123;
    }
    do {
        arg1 = load<U32>(value3, 4);
        word0 = arg1;
        if (word0 != load<U32>(value3, 104)) {
            store<U32>(value3, 4, (arg1 + 1u));
            word0 = load<U8>(arg1, 0);
            goto done145;
        }
        word0 = indirect498(value3);
    done145:;
    } while (load<U8>((word0 + scratch6), 33u));
    arg1 = 0u;
    value10 = 0u;
    arg3 = 0u;
done123:;
    value4 = load<U32>(value3, 4);
    if (S64(load<U64>(value3, 112)) >= S64(0ull)) {
        --value4;
        store<U32>(value3, 4, value4);
    }
    wide0 = load<U64>(value3, 120);
    value19 = wide0 + (U64(S32((value4 - load<U32>(value3, 44)))));
    if (!value19) goto done11;
    if (U32(value11 == 99u) & U32(value18 != value19)) goto done11;
    if (value12) {
        store<U32>(value8, 0, arg1);
    }
    if (value13) goto done149;
    if (arg3) {
        store<U32>((arg3 + (arg2 << 2)), 0u, 0u);
    }
    if (!value10) {
        value10 = 0u;
        goto done149;
    }
    store<U8>((arg2 + value10), 0u, 0u);
done149:;
    arg1 = arg3;
done51:;
    word0 = load<U32>(value3, 4);
    wide0 = U64(S32((word0 - load<U32>(value3, 44))));
    value20 = wide0 + (load<U64>(value3, 120) + value20);
    value15 = U32(value15 + U32(value8 != 0u));
done12:;
    arg2 = frame + 1u;
    frame = load<U8>(frame, 1);
    if (frame) goto repeat10;
    goto done2;
done11:;
    arg1 = arg3;
    goto done8;
done9:;
    value7 = 1u;
    value10 = 0u;
    arg1 = 0u;
    goto done6;
done8:;
    value7 = value12;
    goto done3;
done7:;
    value7 = value12;
done6:;
    if (value15) goto done3;
done4:;
    value15 = 4294967295u;
done3:;
    if (!value7) goto done2;
    freeblock(value10);
    freeblock(arg1);
done2:;
    clientmem::popframe(scratch6, 304);
    clientmem::popframe(value3, 144);
    return value15;
}

// 原函式 1411
void owners1411(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, frame = 0, value13 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
repeat2:;
    value7 = arg2 - 4u;
repeat3:;
    value3 = arg1;
    value6 = arg2 - value3;
    value4 = S32(value6) >> (2 & 31);
    switch (value4) {
        case 0: goto done4;
        case 1: goto done4;
        case 2: goto done11;
        case 3: goto done10;
        case 4: goto done9;
        case 5: goto done7;
        default: goto done8;
    }
done11:;
    arg1 = load<U32>(value3, 0);
    word0 = load<U32>(arg1, 4);
    arg2 = load<U32>(value7, 0);
    if (S32(word0) >= S32(load<U32>(arg2, 4))) goto done4;
    store<U32>(value3, 0, arg2);
    store<U32>(value7, 0, arg1);
    goto done4;
done10:;
    arg2 = load<U32>(value7, 0);
    arg3 = load<U32>(arg2, 4);
    arg1 = load<U32>(value3, 0);
    value6 = load<U32>(arg1, 4);
    word0 = value6;
    value4 = load<U32>(value3, 4);
    value5 = load<U32>(value4, 4);
    if (S32(word0) >= S32(value5)) {
        if (S32(arg3) <= S32(value5)) goto done4;
        store<U32>(value3, 4, arg2);
        store<U32>(value7, 0, value4);
        arg1 = load<U32>(value3, 0);
        word0 = load<U32>(arg1, 4);
        arg2 = load<U32>(value3, 4);
        if (S32(word0) >= S32(load<U32>(arg2, 4))) goto done4;
        store<U32>(value3, 4, arg1);
        store<U32>(value3, 0, arg2);
        goto done4;
    }
    if (S32(arg3) > S32(value5)) {
        store<U32>(value3, 0, arg2);
        store<U32>(value7, 0, arg1);
        goto done4;
    }
    store<U32>(value3, 4, arg1);
    store<U32>(value3, 0, value4);
    arg2 = load<U32>(value7, 0);
    if (S32(value6) >= S32(load<U32>(arg2, 4))) goto done4;
    store<U32>(value3, 4, arg2);
    store<U32>(value7, 0, arg1);
    goto done4;
done9:;
    value6 = value3 + 8u;
    arg2 = value3 + 4u;
    value5 = load<U32>(value3, 8);
    value10 = load<U32>(value5, 4);
    value8 = load<U32>(value3, 0);
    value11 = load<U32>(value8, 4);
    word0 = value11;
    value9 = load<U32>(value3, 4);
    value13 = load<U32>(value9, 4);
    if (S32(word0) >= S32(value13)) {
        if (S32(value10) > S32(value13)) goto done16;
        value4 = value5;
        goto done14;
    }
    arg3 = value3;
    arg1 = value6;
    value4 = value8;
    if (S32(value10) > S32(value13)) goto done15;
    store<U32>(value3, 4, value8);
    store<U32>(value3, 0, value9);
    arg3 = arg2;
    if (S32(value10) > S32(value11)) goto done15;
    value4 = value5;
    goto done14;
done16:;
    store<U32>(arg2, 0, value5);
    store<U32>(value6, 0, value9);
    arg3 = value3;
    arg1 = arg2;
    value4 = value9;
    if (S32(value10) <= S32(value11)) goto done14;
done15:;
    store<U32>(arg3, 0, value5);
    store<U32>(arg1, 0, value8);
done14:;
    word0 = load<U32>(value4, 4);
    arg1 = load<U32>(value7, 0);
    word1 = arg1;
    if (S32(word0) >= S32(load<U32>(word1, 4))) goto done4;
    store<U32>(value6, 0, arg1);
    store<U32>(value7, 0, value4);
    arg1 = load<U32>(value6, 0);
    arg3 = load<U32>(arg1, 4);
    word0 = arg3;
    arg2 = load<U32>(arg2, 0);
    if (S32(word0) <= S32(load<U32>(arg2, 4))) goto done4;
    store<U32>(value3, 8, arg2);
    store<U32>(value3, 4, arg1);
    arg2 = load<U32>(value3, 0);
    if (S32(arg3) <= S32(load<U32>(arg2, 4))) goto done4;
    store<U32>(value3, 4, arg2);
    store<U32>(value3, 0, arg1);
    goto done4;
done8:;
    if (S32(value6) <= 27) {
        value5 = value3 + 4u;
        value4 = value3 + 8u;
        value6 = load<U32>(value3, 8);
        value7 = load<U32>(value6, 4);
        value8 = load<U32>(value3, 0);
        value9 = load<U32>(value8, 4);
        word0 = value9;
        value10 = load<U32>(value3, 4);
        value11 = load<U32>(value10, 4);
        if (S32(word0) >= S32(value11)) {
            if (S32(value7) <= S32(value11)) goto done19;
            store<U32>(value5, 0, value6);
            store<U32>(value4, 0, value10);
            arg3 = value5;
            if (S32(value7) > S32(value9)) goto done20;
            goto done19;
        }
        arg3 = value4;
        if (S32(value7) > S32(value11)) goto done20;
        store<U32>(value3, 4, value8);
        store<U32>(value3, 0, value10);
        arg1 = value5;
        if (S32(value7) <= S32(value9)) goto done19;
    done20:;
        store<U32>(arg1, 0, value6);
        store<U32>(arg3, 0, value8);
    done19:;
        arg1 = value3 + 12u;
        word0 = arg1;
        if (word0 == arg2) goto done4;
        do {
            word0 = load<U32>(value4, 0);
            word0 = load<U32>(word0, 4);
            arg3 = arg1;
            value5 = load<U32>(arg3, 0);
            if (S32(word0) < S32(load<U32>(value5, 4))) {
                arg1 = 0u;
                store<U32>(arg3, 0, 0u);
                store<U32>(frame, 8, value5);
                value6 = load<U32>(value4, 0);
                value5 = arg3;
            repeat24:;
                store<U32>(value4, 0, 0u);
                store<U32>(value5, 0, value6);
                if (arg1) {
                    value5 = load<U32>(arg1, 60);
                    store<U32>(arg1, 60, 0u);
                    if (value5) {
                        freeblock(browserhooks903(value5));
                    }
                    textview{arg1, 48}.release();
                    textview{arg1, 36}.release();
                    textview{arg1, 24}.release();
                    textview{arg1, 12}.release();
                    freeblock(arg1);
                }
                if (value3 == value4) {
                    arg1 = load<U32>(frame, 8);
                    value4 = value3;
                    goto done31;
                }
                value7 = value4 - 4u;
                value6 = load<U32>(value7, 0);
                word0 = load<U32>(value6, 4);
                arg1 = load<U32>(frame, 8);
                word1 = arg1;
                if (S32(word0) >= S32(load<U32>(word1, 4))) goto done31;
                arg1 = load<U32>(value4, 0);
                value5 = value4;
                value4 = value7;
                goto repeat24;
            done31:;
                store<U32>(frame, 8, 0u);
                owners700(value4, arg1);
                owners700((frame + 8u), 0u);
            }
            value4 = arg3;
            arg1 = value4 + 4u;
            word0 = arg1;
        } while (word0 != arg2);
        goto done4;
    }
    if (!arg3) {
        if (arg2 == value3) goto done4;
        value5 = (value4 - 2u) >> 1;
        do {
            arg1 = value5;
            recordwriters1930(value3, value4, (value3 + (arg1 << 2)));
            value5 = arg1 - 1u;
        } while (arg1);
        arg1 = value6 >> 2;
        do {
            arg3 = load<U32>(value3, 0);
            arg2 = arg2 - 4u;
            store<U32>(value3, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, arg3);
            arg3 = arg1 - 1u;
            recordwriters1930(value3, arg3, value3);
            value4 = U32(arg1 > 2u);
            arg1 = arg3;
        } while (value4);
        goto done4;
    }
    value5 = value4 >> 1;
    if (value6 >= 3997u) {
        arg1 = value4 & 4294967292u;
        value6 = value3 + (value5 << 2);
        word0 = recordwriters1410(value3, (value3 + arg1), value6, (arg1 + value6), value7);
        goto done36;
    }
    value4 = load<U32>(value7, 0);
    value8 = load<U32>(value4, 4);
    arg1 = load<U32>(value3, 0);
    value10 = load<U32>(arg1, 4);
    word0 = value10;
    value6 = value3 + ((value5 & 32767u) << 2);
    value5 = load<U32>(value6, 0);
    value9 = load<U32>(value5, 4);
    if (S32(word0) >= S32(value9)) {
        word0 = 0u;
        if (S32(value8) <= S32(value9)) goto done36;
        store<U32>(value6, 0, value4);
        store<U32>(value7, 0, value5);
        word0 = 1u;
        arg1 = load<U32>(value3, 0);
        word1 = load<U32>(arg1, 4);
        value4 = load<U32>(value6, 0);
        if (S32(word1) >= S32(load<U32>(value4, 4))) goto done36;
        store<U32>(value3, 0, value4);
        store<U32>(value6, 0, arg1);
        goto done38;
    }
    if (S32(value8) > S32(value9)) {
        store<U32>(value3, 0, value4);
        store<U32>(value7, 0, arg1);
        word0 = 1u;
        goto done36;
    }
    store<U32>(value3, 0, value5);
    store<U32>(value6, 0, arg1);
    word0 = 1u;
    value4 = load<U32>(value7, 0);
    if (S32(value10) >= S32(load<U32>(value4, 4))) goto done36;
    store<U32>(value6, 0, value4);
    store<U32>(value7, 0, arg1);
done38:;
    word0 = 2u;
done36:;
    value8 = word0;
    --arg3;
    arg1 = value7;
    word0 = load<U32>(value6, 0);
    value5 = load<U32>(word0, 4);
    word0 = value5;
    value9 = load<U32>(value3, 0);
    value4 = load<U32>(value9, 4);
    if (S32(word0) >= S32(value4)) {
        do {
            arg1 = arg1 - 4u;
            word0 = arg1;
            if (word0 == value3) {
                value6 = value3 + 4u;
                arg1 = load<U32>(value7, 0);
                word0 = arg1;
                if (S32(load<U32>(word0, 4)) < S32(value4)) goto done5;
                if (value6 == value7) goto done4;
                do {
                    value5 = load<U32>(value6, 0);
                    if (S32(value4) > S32(load<U32>(value5, 4))) {
                        store<U32>(value6, 0, arg1);
                        store<U32>(value7, 0, value5);
                        value6 = value6 + 4u;
                        goto done5;
                    }
                    value6 = value6 + 4u;
                    word0 = value6;
                } while (word0 != value7);
                goto done4;
            }
            value10 = load<U32>(arg1, 0);
            word1 = value10;
        } while (S32(value5) >= S32(load<U32>(word1, 4)));
        store<U32>(value3, 0, value10);
        store<U32>(arg1, 0, value9);
        ++value8;
    }
    value5 = value3 + 4u;
    if (value5 >= arg1) goto done6;
repeat46:;
    word0 = load<U32>(value6, 0);
    value9 = load<U32>(word0, 4);
    do {
        value4 = value5;
        value5 = value4 + 4u;
        value10 = load<U32>(value4, 0);
        word1 = value10;
    } while (S32(value9) < S32(load<U32>(word1, 4)));
    do {
        arg1 = arg1 - 4u;
        value11 = load<U32>(arg1, 0);
        word1 = value11;
    } while (S32(value9) >= S32(load<U32>(word1, 4)));
    if (arg1 < value4) {
        value5 = value4;
        goto done6;
    }
    store<U32>(value4, 0, value11);
    store<U32>(arg1, 0, value10);
    value6 = U32(U32(value4 == value6) ? arg1 : value6);
    ++value8;
    goto repeat46;
done7:;
    word0 = recordwriters1410(value3, (value3 + 4u), (value3 + 8u), (value3 + 12u), value7);
    goto done4;
done6:;
    if (value5 == value6) goto done50;
    arg1 = load<U32>(value5, 0);
    word0 = load<U32>(arg1, 4);
    value4 = load<U32>(value6, 0);
    if (S32(word0) >= S32(load<U32>(value4, 4))) goto done50;
    store<U32>(value5, 0, value4);
    store<U32>(value6, 0, arg1);
    ++value8;
done50:;
    if (!value8) {
        value4 = recordwriters1929(value3, value5);
        arg1 = value5 + 4u;
        word0 = arg1;
        if (!(!recordwriters1929(word0, arg2))) {
            arg1 = value3;
            arg2 = value5;
            if (!value4) goto repeat2;
            goto done4;
        }
        if (value4) goto repeat3;
    }
    if ((value5 - value3) < (arg2 - value5)) {
        owners1411(value3, value5, arg3);
        arg1 = value5 + 4u;
        goto repeat3;
    }
    owners1411((value5 + 4u), arg2, arg3);
    arg1 = value3;
    arg2 = value5;
    goto repeat2;
done5:;
    value4 = value7;
    if (value4 == value6) goto done4;
repeat54:;
    word0 = load<U32>(value3, 0);
    value5 = load<U32>(word0, 4);
    do {
        arg1 = value6;
        value6 = arg1 + 4u;
        value8 = load<U32>(arg1, 0);
        word0 = value8;
    } while (S32(load<U32>(word0, 4)) >= S32(value5));
    do {
        value4 = value4 - 4u;
        value9 = load<U32>(value4, 0);
        word0 = value9;
    } while (S32(load<U32>(word0, 4)) < S32(value5));
    if (arg1 >= value4) goto repeat3;
    store<U32>(arg1, 0, value9);
    store<U32>(value4, 0, value8);
    goto repeat54;
done4:;
    clientmem::popframe(frame, 16);
}

// 原函式 1413
void owners1413(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value6 = load<U32>(arg1, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(arg1, 8);
    value4 = allocblock((value3 * 48u));
    if (value6) {
        do {
            value2 = value9 * 48u;
            value5 = value4 + value2;
            value2 = value2 + value8;
            store<U64>(value5, 0, load<U64>(value2, 0));
            store<U32>(value5, 8, load<U32>(value2, 8));
            store<U64>(value2, 0, 0ull);
            store<U32>(value2, 8, 0u);
            store<U32>(value5, 20, load<U32>(value2, 20));
            store<U64>(value5, 12, load<U64>(value2, 12));
            store<U64>(value2, 12, 0ull);
            store<U32>(value2, 20, 0u);
            store<U32>(value5, 32, load<U32>(value2, 32));
            store<U64>(value5, 24, load<U64>(value2, 24));
            store<U64>(value2, 24, 0ull);
            store<U32>(value2, 32, 0u);
            store<U32>(value5, 44, load<U32>(value2, 44));
            store<U64>(value5, 36, load<U64>(value2, 36));
            store<U32>(value2, 44, 0u);
            store<U64>(value2, 36, 0ull);
            textview{value2, 24}.release();
            textview{value2, 12}.release();
            textview{value2}.release();
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value8);
    store<U32>(arg1, 8, value4);
    store<U32>(arg1, 4, value3);
done2:;
    value3 = value4 + (value6 * 48u);
    if (S32(load<S8>(arg2, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(arg2, 0));
        store<U32>(value3, 8, load<U32>(arg2, 8));
        goto done10;
    }
    word1 = load<U32>(arg2, 0);
    initterminatedtext(value3, word1, load<U32>(arg2, 4));
done10:;
    value3 = (value4 + (value6 * 48u)) + 12u;
    if (S32(load<S8>(arg2, 23)) >= 0) {
        store<U64>(value3, 0, load<U64>(arg2, 12));
        store<U32>(value3, 8, load<U32>(arg2, 20));
        goto done12;
    }
    word1 = load<U32>(arg2, 12);
    initterminatedtext(value3, word1, load<U32>(arg2, 16));
done12:;
    value3 = (value4 + (value6 * 48u)) + 24u;
    if (S32(load<S8>(arg2, 35)) >= 0) {
        store<U64>(value3, 0, load<U64>(arg2, 24));
        store<U32>(value3, 8, load<U32>(arg2, 32));
        goto done14;
    }
    word1 = load<U32>(arg2, 24);
    initterminatedtext(value3, word1, load<U32>(arg2, 28));
done14:;
    value3 = (value4 + (value6 * 48u)) + 36u;
    if (S32(load<S8>(arg2, 47)) >= 0) {
        store<U64>(value3, 0, load<U64>(arg2, 36));
        store<U32>(value3, 8, load<U32>(arg2, 44));
        store<U32>(arg1, 0, value7);
        return;
    }
    word1 = load<U32>(arg2, 36);
    initterminatedtext(value3, word1, load<U32>(arg2, 40));
    store<U32>(arg1, 0, value7);
}

// 原函式 1416
void rehashwordset(U32 base, U32 mask) {
    flatset::rehash<flatset::layout::word>(base, mask);
}

// 原函式 1419
void owners1419(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1;
    value5 = load<U32>(arg2, 0);
    value3 = load<U8>(value5, 7);
    if (value3) {
        value4 = U32(load<U8>(value5, 6));
        goto done2;
    }
    word1 = (value5 + (load<U32>(arg2, 4) << 2)) + 2888u;
    value5 = load<U32>(word1, 0);
    store<U32>(arg2, 0, value5);
    value3 = load<U8>(value5, 7);
    word0 = value3;
    if (!word0) {
        do {
            word0 = (value5 + (U32(load<U8>(value5, 6)) << 2)) + 2888u;
            value5 = load<U32>(word0, 0);
            value3 = load<U8>(value5, 7);
            word0 = value3;
        } while (!word0);
        store<U32>(arg2, 0, value5);
    }
    value4 = load<U8>(value5, 6);
    store<U32>(arg2, 4, value4);
done2:;
    value4 = value4 & 255u;
    if (value4 != value3) goto done6;
    if (value4 <= 2u) {
        value3 = value3 << 1;
        value3 = U32(value3 < 3u) ? value3 : 3u;
        value5 = newblock(((value3 * 960u) | 8u));
        store<U8>(value5, 7, value3);
        store<U8>(value5, 6, 0u);
        store<U16>(value5, 4, 0u);
        store<U32>(value5, 0, value5);
        store<U32>(arg2, 0, value5);
        value4 = 0u;
        value9 = load<U32>(5474496u, 0);
        value7 = load<U8>(value9, 6);
        if (!value7) goto done8;
        value6 = value9 + 8u;
        value8 = value6 + (value7 * 960u);
        value3 = value5 + 8u;
        value4 = value6;
        do {
            store<U16>(value3, 0, U32(load<U16>(value4, 0)));
            store<U32>((recordwriters367((value3 + 24u), (value4 + 24u))), 0u, 4428252u);
            store<U16>(value3, 652, U32(load<U16>(value4, 652)));
            recordwriters432((value3 + 656u), (value4 + 656u));
            store<U16>(value3, 936, U32(load<U16>(value4, 936)));
            store<U64>(value3, 938, load<U64>(value4, 938));
            store<U64>(value3, 946, load<U64>(value4, 946));
            store<U64>(value3, 952, load<U64>(value4, 952));
            value3 = value3 + 960u;
            value4 = value4 + 960u;
            word0 = value4;
        } while (word0 != value8);
        value4 = U32(load<U8>(value5, 6));
        value3 = 0u;
        do {
            word0 = indirect510(((value6 + ((value3 + value4) * 960u)) + 24u));
            ++value3;
            word0 = value3;
        } while (word0 != value7);
        if (load<U8>(value5, 7)) {
            value4 = U32(load<U8>(value9, 6));
            goto done8;
        }
        value8 = value9 + 2888u;
        value3 = value8;
        word0 = value3;
        value7 = value5 + 2888u;
        value4 = value7;
        word0 = value4;
        value11 = load<U8>(value5, 6);
        value10 = value11 + 1u;
        value12 = value10 & 3u;
        if (value12) {
            value6 = 0u;
            value3 = value8;
            value4 = value7;
            do {
                value13 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value3, 0));
                store<U32>(value3, 0, value13);
                value3 = value3 + 4u;
                value4 = value4 + 4u;
                ++value6;
                word0 = value6;
            } while (word0 != value12);
        }
        value6 = 0u;
        if (value11 >= 3u) {
            value11 = value7 + (value10 << 2);
            do {
                value10 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value3, 0));
                store<U32>(value3, 0, value10);
                value10 = load<U32>(value4, 4);
                store<U32>(value4, 4, load<U32>(value3, 4));
                store<U32>(value3, 4, value10);
                value10 = load<U32>(value4, 8);
                store<U32>(value4, 8, load<U32>(value3, 8));
                store<U32>(value3, 8, value10);
                value10 = load<U32>(value4, 12);
                store<U32>(value4, 12, load<U32>(value3, 12));
                store<U32>(value3, 12, value10);
                value3 = value3 + 16u;
                value4 = value4 + 16u;
                word0 = value4;
            } while (word0 != value11);
        }
        do {
            value3 = value6;
            value4 = value3 << 2;
            store<U32>((load<U32>((value7 + value4), 0u)), 0u, value5);
            store<U32>((load<U32>((value4 + value8), 0u)), 0u, value9);
            value6 = value3 + 1u;
        } while (value3 < U32(load<U8>(value5, 6)));
        value4 = load<U8>(value9, 6);
        if (value3 >= value4) goto done8;
        do {
            value3 = value6 << 2;
            word0 = value7 + value3;
            value3 = load<U32>((value3 + value8), 0u);
            store<U32>(word0, 0, value3);
            store<U32>(value3, 0, value5);
            store<U8>(value3, 4, value6);
            value4 = load<U8>(value9, 6);
            value3 = U32(value6 < value4);
            ++value6;
        } while (value3);
    done8:;
        value3 = U32(load<U8>(value5, 6));
        store<U8>(value5, 6, value4);
        store<U8>(value9, 6, value3);
        value4 = load<U32>(5474496u, 0);
        if (load<U8>(value4, 6)) {
            value6 = value4 + 8u;
            value3 = 0u;
            do {
                word0 = indirect510(((value6 + (value3 * 960u)) + 24u));
                ++value3;
                word0 = value3;
            } while (word0 < U32(load<U8>(value4, 6)));
        }
        freeblock(value4);
        store<U32>(5474500u, 0, value5);
        store<U32>(5474496u, 0, value5);
        goto done6;
    }
    owners1941(arg2);
    value5 = load<U32>(arg2, 0);
done6:;
    value7 = load<U32>(arg2, 4);
    word0 = value7;
    value3 = load<U8>(value5, 6);
    word1 = value3;
    if (word0 < word1) {
        value8 = value5 + 8u;
        value3 = value8 + (value3 * 960u);
        value4 = value3 - 960u;
        store<U16>(value3, 0, U32(load<U16>(value4, 0)));
        store<U32>((recordwriters367((value3 + 24u), (value3 - 936u))), 0u, 4428252u);
        store<U16>(value3, 652, U32(load<U16>(value4, 652)));
        recordwriters432((value3 + 656u), (value3 - 304u));
        store<U64>(value3, 952, load<U64>(value4, 952));
        store<U64>(value3, 946, load<U64>(value4, 946));
        store<U64>(value3, 938, load<U64>(value4, 938));
        store<U16>(value3, 936, U32(load<U16>(value4, 936)));
        value4 = load<U8>(value5, 6);
        value3 = value4 - 1u;
        word1 = value3;
        if (value7 < word1) {
            do {
                value6 = value8 + (value3 * 960u);
                value11 = indirect510((value6 + 24u));
                value9 = (value4 * 960u) + value8;
                value4 = value9 - 1920u;
                store<U16>(value6, 0, U32(load<U16>(value4, 0)));
                store<U32>((recordwriters367(value11, (value9 - 1896u))), 0u, 4428252u);
                store<U16>(value6, 652, U32(load<U16>(value4, 652)));
                recordwriters432((value6 + 656u), (value9 - 1264u));
                store<U16>(value6, 936, U32(load<U16>(value4, 936)));
                store<U64>(value6, 938, load<U64>(value4, 938));
                store<U64>(value6, 946, load<U64>(value4, 946));
                store<U64>(value6, 952, load<U64>(value4, 952));
                value4 = value3;
                value3 = value4 - 1u;
                word0 = value3;
            } while (word0 > value7);
        }
        word0 = indirect510(((value8 + (value7 * 960u)) + 24u));
    }
    value3 = value5 + (value7 * 960u);
    store<U16>(value3, 8, U32(load<U16>(arg3, 0)));
    store<U32>((recordwriters367((value3 + 32u), (arg3 + 24u))), 0u, 4428252u);
    store<U16>(value3, 660, U32(load<U16>(arg3, 652)));
    recordwriters432((value3 + 664u), (arg3 + 656u));
    store<U16>(value3, 944, U32(load<U16>(arg3, 936)));
    store<U64>(value3, 946, load<U64>(arg3, 938));
    store<U64>(value3, 954, load<U64>(arg3, 946));
    store<U64>(value3, 960, load<U64>(arg3, 952));
    arg3 = U32(load<U8>(value5, 6)) + 1u;
    store<U8>(value5, 6, arg3);
    if (load<U8>(value5, 7)) goto done23;
    value4 = value7 + 1u;
    word0 = value4;
    value6 = arg3 & 255u;
    word1 = value6;
    if (U32(word0 >= word1) | U32(S32(value4) >= S32(value6))) goto done23;
    arg3 = value5 + 2888u;
    value8 = (value6 - value7) - 2u;
    value7 = ((value7 ^ 4294967295u) + value6) & 3u;
    if (!value7) {
        value3 = value6;
        goto done24;
    }
    value5 = 0u;
    do {
        value3 = value6 - 1u;
        value9 = load<U32>((arg3 + (value3 << 2)), 0u);
        store<U32>((arg3 + (value6 << 2)), 0u, value9);
        store<U8>(value9, 4, value6);
        value6 = value3;
        ++value5;
        word0 = value5;
    } while (word0 != value7);
done24:;
    if (value8 < 3u) goto done23;
    do {
        value6 = value3 - 1u;
        value7 = arg3 + (value6 << 2);
        value8 = load<U32>(value7, 0);
        store<U32>((arg3 + (value3 << 2)), 0u, value8);
        store<U8>(value8, 4, value3);
        word0 = value7;
        value7 = value3 - 2u;
        value8 = arg3 + (value7 << 2);
        value5 = load<U32>(value8, 0);
        store<U32>(word0, 0, value5);
        store<U8>(value5, 4, value6);
        word0 = value8;
        value6 = value3 - 3u;
        value8 = arg3 + (value6 << 2);
        value5 = load<U32>(value8, 0);
        store<U32>(word0, 0, value5);
        store<U8>(value5, 4, value7);
        value3 = value3 - 4u;
        value7 = load<U32>((arg3 + (value3 << 2)), 0u);
        store<U32>(value8, 0, value7);
        store<U8>(value7, 4, value6);
    } while (S32(value3) > S32(value4));
done23:;
    store<U32>(5474504u, 0, (load<U32>(5474504u, 0) + 1u));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
}

// 原函式 1430
void owners1430(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U64 value5 = 0;
    value2 = load<U32>(arg1, 12);
    if (value2 & 1u) {
        allocatedblock = newblock(24u);
        word0 = load<U32>(arg1, 36);
        value3 = load<U32>(word0, 4);
        store<U32>(allocatedblock, 0, 4553212u);
        store<U32>(allocatedblock, 4, value3);
        value3 = load<U32>(arg1, 0);
        store<U32>((allocatedblock + 8u), 0u, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        value5 = load<U64>(arg1, 4);
        store<U32>(allocatedblock, 20, arg2);
        store<U64>(allocatedblock, 12, value5);
        store<U32>(load<U32>(arg1, 36), 4u, allocatedblock);
        goto done2;
    }
    if (value2 & 8u) {
        allocatedblock2 = newblock(24u);
        word0 = load<U32>(arg1, 36);
        value3 = load<U32>(word0, 4);
        store<U32>(allocatedblock2, 0, 4553236u);
        store<U32>(allocatedblock2, 4, value3);
        value3 = load<U32>(arg1, 0);
        store<U32>((allocatedblock2 + 8u), 0u, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        value5 = load<U64>(arg1, 4);
        store<U32>(allocatedblock2, 20, arg2);
        store<U64>(allocatedblock2, 12, value5);
        store<U32>(load<U32>(arg1, 36), 4u, allocatedblock2);
        goto done2;
    }
    allocatedblock3 = newblock(12u);
    value3 = load<U32>(arg1, 36);
    value4 = load<U32>(value3, 4);
    store<U32>(allocatedblock3, 8, arg2);
    store<U32>(allocatedblock3, 0, 4553260u);
    store<U32>(allocatedblock3, 4, value4);
    store<U32>(value3, 4, allocatedblock3);
done2:;
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
}

// 原函式 1436
U32 owners1436(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 allocatedblock;
    U32 word1;
    if (arg2 == arg3) goto done7;
    value6 = load<U32>(arg1, 12) & 1008u;
    value7 = load<S8>(arg2, 0);
    switch ((value7 - 42u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done7;
        case 14: goto done7;
        case 15: goto done7;
        case 16: goto done7;
        case 17: goto done7;
        case 18: goto done7;
        case 19: goto done7;
        case 20: goto done7;
        case 21: goto done10;
        default: goto done11;
    }
done11:;
    if (value7 != 123u) goto done7;
    value8 = arg2 + 1u;
    if (value8 == arg3) goto done6;
    value7 = load<U8>(value8, 0);
    if (U32((value7 & 248u) != 48u) & U32((value7 & 254u) != 56u)) goto done6;
    value7 = value7 - 48u;
    arg2 = arg2 + 2u;
    word1 = arg2;
    if (arg3 != word1) {
        do {
            value9 = load<U8>(arg2, 0);
            if (U32((value9 & 248u) != 48u) & U32((value9 & 254u) != 56u)) goto done12;
            if (S32(value7) >= 214748364) goto done6;
            value7 = ((value7 * 10u) + value9) - 48u;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg3);
    }
    arg2 = arg3;
done12:;
    if (arg2 == value8) goto done6;
    if (arg2 == arg3) goto done15;
    value8 = load<S8>(arg2, 0);
    if (value8 != 44u) {
        if (value8 != 125u) goto done6;
        value8 = arg2 + 1u;
        if (value6 != 512u) goto done17;
        if (arg3 == value8) goto done17;
        if (U32(load<U8>(value8, 0)) != 63u) goto done17;
        owners1986(arg1, value7, value7, arg4, arg5, arg6);
        goto done4;
    done17:;
        arg3 = newblock(8u);
        arg2 = load<U32>(arg1, 36);
        value6 = load<U32>(arg2, 4);
        store<U32>(arg3, 0, 4552972u);
        store<U32>(arg3, 4, value6);
        store<U32>(arg2, 4, 0u);
        arg2 = newblock(36u);
        value6 = load<U32>(arg1, 20);
        value9 = load<U32>(arg4, 4);
        store<U32>(arg2, 8, arg3);
        store<U32>(arg2, 4, value9);
        store<U8>(arg2, 32, 1u);
        store<U32>(arg2, 28, arg6);
        store<U32>(arg2, 24, arg5);
        store<U32>(arg2, 20, value6);
        store<U32>(arg2, 16, value7);
        goto done3;
    }
    value9 = arg2 + 1u;
    if (value9 == arg3) goto done6;
    value8 = load<U8>(value9, 0);
    if (value8 == 125u) {
        value8 = arg2 + 2u;
        if (value6 != 512u) goto done19;
        if (arg3 == value8) goto done19;
        if (U32(load<U8>(value8, 0)) != 63u) goto done19;
        allocatedblock = newblock(8u);
        arg3 = load<U32>(arg1, 36);
        value8 = load<U32>(arg3, 4);
        store<U32>(allocatedblock, 0, 4552972u);
        store<U32>(allocatedblock, 4, value8);
        store<U32>(arg3, 4, 0u);
        arg3 = newblock(36u);
        value8 = load<U32>(arg1, 20);
        value9 = load<U32>(arg4, 4);
        store<U32>(arg3, 8, allocatedblock);
        store<U32>(arg3, 4, value9);
        store<U8>(arg3, 32, 0u);
        store<U32>(arg3, 28, arg6);
        store<U32>(arg3, 24, arg5);
        store<U32>(arg3, 20, value8);
        store<U32>(arg3, 16, 4294967295u);
        store<U32>(arg3, 12, value7);
        store<U32>(arg3, 0, 4553356u);
        store<U32>(arg4, 4, 0u);
        arg5 = newblock(8u);
        store<U32>(arg5, 0, 4553404u);
        store<U32>(arg5, 4, arg3);
        store<U32>(load<U32>(arg1, 36), 4u, arg5);
        store<U32>(arg1, 36, load<U32>(arg3, 8));
        store<U32>(arg4, 4, arg3);
        store<U32>(arg1, 20, (value8 + 1u));
        return (arg2 + 3u);
    done19:;
        arg3 = newblock(8u);
        arg2 = load<U32>(arg1, 36);
        value6 = load<U32>(arg2, 4);
        store<U32>(arg3, 0, 4552972u);
        store<U32>(arg3, 4, value6);
        store<U32>(arg2, 4, 0u);
        arg2 = newblock(36u);
        value6 = load<U32>(arg1, 20);
        value9 = load<U32>(arg4, 4);
        store<U32>(arg2, 8, arg3);
        store<U32>(arg2, 4, value9);
        store<U8>(arg2, 32, 1u);
        store<U32>(arg2, 28, arg6);
        store<U32>(arg2, 24, arg5);
        store<U32>(arg2, 20, value6);
        store<U32>(arg2, 16, 4294967295u);
        goto done3;
    }
    if (U32((value8 & 248u) != 48u) & U32((value8 & 254u) != 56u)) goto done15;
    value8 = value8 - 48u;
    arg2 = arg2 + 2u;
    word1 = arg2;
    if (arg3 != word1) {
        do {
            value10 = load<U8>(arg2, 0);
            if (U32((value10 & 248u) != 48u) & U32((value10 & 254u) != 56u)) goto done20;
            if (S32(value8) >= 214748364) goto done6;
            value8 = ((value8 * 10u) + value10) - 48u;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg3);
    }
    arg2 = arg3;
done20:;
    if (arg2 == value9) goto done15;
    if (arg2 == arg3) goto done15;
    if (U32(load<U8>(arg2, 0)) != 125u) goto done15;
    if (S32(value7) > S32(value8)) goto done6;
    value9 = arg2 + 1u;
    if (value6 != 512u) goto done23;
    if (arg3 == value9) goto done23;
    if (U32(load<U8>(value9, 0)) != 63u) goto done23;
    owners1986(arg1, value7, value8, arg4, arg5, arg6);
    goto done4;
done23:;
    arg3 = newblock(8u);
    arg2 = load<U32>(arg1, 36);
    value6 = load<U32>(arg2, 4);
    store<U32>(arg3, 0, 4552972u);
    store<U32>(arg3, 4, value6);
    store<U32>(arg2, 4, 0u);
    arg2 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value10 = load<U32>(arg4, 4);
    store<U32>(arg2, 8, arg3);
    store<U32>(arg2, 4, value10);
    store<U8>(arg2, 32, 1u);
    store<U32>(arg2, 28, arg6);
    store<U32>(arg2, 24, arg5);
    store<U32>(arg2, 20, value6);
    store<U32>(arg2, 16, value8);
    store<U32>(arg2, 12, value7);
    store<U32>(arg2, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg3 = newblock(8u);
    store<U32>(arg3, 0, 4553404u);
    store<U32>(arg3, 4, arg2);
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, load<U32>(arg2, 8));
    store<U32>(arg4, 4, arg2);
    store<U32>(arg1, 20, (value6 + 1u));
    return value9;
done15:;
    browserhooks413();
    __builtin_trap();
done10:;
    value7 = arg2 + 1u;
    if (value6 != 512u) goto done24;
    if (arg3 == value7) goto done24;
    if (U32(load<U8>(value7, 0)) != 63u) goto done24;
    value7 = newblock(8u);
    arg3 = load<U32>(arg1, 36);
    value6 = load<U32>(arg3, 4);
    store<U32>(value7, 0, 4552972u);
    store<U32>(value7, 4, value6);
    store<U32>(arg3, 4, 0u);
    arg3 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg3, 8, value7);
    store<U32>(arg3, 4, value8);
    store<U8>(arg3, 32, 0u);
    store<U32>(arg3, 28, arg6);
    store<U32>(arg3, 24, arg5);
    store<U32>(arg3, 20, value6);
    store<U64>(arg3, 12, 4294967296ull);
    goto done5;
done24:;
    arg3 = newblock(8u);
    arg2 = load<U32>(arg1, 36);
    value6 = load<U32>(arg2, 4);
    store<U32>(arg3, 0, 4552972u);
    store<U32>(arg3, 4, value6);
    store<U32>(arg2, 4, 0u);
    arg2 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg2, 8, arg3);
    store<U32>(arg2, 4, value8);
    store<U8>(arg2, 32, 1u);
    store<U32>(arg2, 28, arg6);
    store<U32>(arg2, 24, arg5);
    store<U32>(arg2, 20, value6);
    store<U64>(arg2, 12, 4294967296ull);
    goto done2;
done9:;
    value7 = arg2 + 1u;
    if (value6 != 512u) goto done25;
    if (arg3 == value7) goto done25;
    if (U32(load<U8>(value7, 0)) != 63u) goto done25;
    value7 = newblock(8u);
    arg3 = load<U32>(arg1, 36);
    value6 = load<U32>(arg3, 4);
    store<U32>(value7, 0, 4552972u);
    store<U32>(value7, 4, value6);
    store<U32>(arg3, 4, 0u);
    arg3 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg3, 8, value7);
    store<U32>(arg3, 4, value8);
    store<U8>(arg3, 32, 0u);
    store<U32>(arg3, 28, arg6);
    store<U32>(arg3, 24, arg5);
    store<U32>(arg3, 20, value6);
    store<U64>(arg3, 12, 18446744069414584321ull);
    goto done5;
done25:;
    arg3 = newblock(8u);
    arg2 = load<U32>(arg1, 36);
    value6 = load<U32>(arg2, 4);
    store<U32>(arg3, 0, 4552972u);
    store<U32>(arg3, 4, value6);
    store<U32>(arg2, 4, 0u);
    arg2 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg2, 8, arg3);
    store<U32>(arg2, 4, value8);
    store<U8>(arg2, 32, 1u);
    store<U32>(arg2, 28, arg6);
    store<U32>(arg2, 24, arg5);
    store<U32>(arg2, 20, value6);
    store<U64>(arg2, 12, 18446744069414584321ull);
    goto done2;
done8:;
    value7 = arg2 + 1u;
    if (value6 != 512u) goto done26;
    if (arg3 == value7) goto done26;
    if (U32(load<U8>(value7, 0)) != 63u) goto done26;
    value7 = newblock(8u);
    arg3 = load<U32>(arg1, 36);
    value6 = load<U32>(arg3, 4);
    store<U32>(value7, 0, 4552972u);
    store<U32>(value7, 4, value6);
    store<U32>(arg3, 4, 0u);
    arg3 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg3, 8, value7);
    store<U32>(arg3, 4, value8);
    store<U8>(arg3, 32, 0u);
    store<U32>(arg3, 28, arg6);
    store<U32>(arg3, 24, arg5);
    store<U32>(arg3, 20, value6);
    store<U64>(arg3, 12, 18446744069414584320ull);
    goto done5;
done26:;
    arg3 = newblock(8u);
    arg2 = load<U32>(arg1, 36);
    value6 = load<U32>(arg2, 4);
    store<U32>(arg3, 0, 4552972u);
    store<U32>(arg3, 4, value6);
    store<U32>(arg2, 4, 0u);
    arg2 = newblock(36u);
    value6 = load<U32>(arg1, 20);
    value8 = load<U32>(arg4, 4);
    store<U32>(arg2, 8, arg3);
    store<U32>(arg2, 4, value8);
    store<U8>(arg2, 32, 1u);
    store<U32>(arg2, 28, arg6);
    store<U32>(arg2, 24, arg5);
    store<U32>(arg2, 20, value6);
    store<U64>(arg2, 12, 18446744069414584320ull);
    store<U32>(arg2, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg3 = newblock(8u);
    store<U32>(arg3, 0, 4553404u);
    store<U32>(arg3, 4, arg2);
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, load<U32>(arg2, 8));
    store<U32>(arg4, 4, arg2);
    store<U32>(arg1, 20, (value6 + 1u));
    arg2 = value7;
done7:;
    return arg2;
done6:;
    browserhooks413();
    __builtin_trap();
done5:;
    store<U32>(arg3, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg5 = newblock(8u);
    store<U32>(arg5, 0, 4553404u);
    store<U32>(arg5, 4, arg3);
    store<U32>(load<U32>(arg1, 36), 4u, arg5);
    store<U32>(arg1, 36, load<U32>(arg3, 8));
    store<U32>(arg4, 4, arg3);
    store<U32>(arg1, 20, (value6 + 1u));
done4:;
    return (arg2 + 2u);
done3:;
    store<U32>(arg2, 12, value7);
    store<U32>(arg2, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg3 = newblock(8u);
    store<U32>(arg3, 0, 4553404u);
    store<U32>(arg3, 4, arg2);
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, load<U32>(arg2, 8));
    store<U32>(arg4, 4, arg2);
    store<U32>(arg1, 20, (value6 + 1u));
    return value8;
done2:;
    store<U32>(arg2, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg3 = newblock(8u);
    store<U32>(arg3, 0, 4553404u);
    store<U32>(arg3, 4, arg2);
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, load<U32>(arg2, 8));
    store<U32>(arg4, 4, arg2);
    store<U32>(arg1, 20, (value6 + 1u));
    return value7;
}

// 原函式 1437
U32 owners1437(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 allocatedblock;
    U32 word5;
    if (arg2 == arg3) {
        return arg2;
    }
    if (U32(load<U8>(arg2, 0)) == 94u) {
        allocatedblock = newblock(12u);
        value4 = load<U32>(arg1, 12);
        value5 = load<U32>(arg1, 36);
        value6 = load<U32>(value5, 4);
        store<U32>(allocatedblock, 0, 4553020u);
        store<U32>(allocatedblock, 4, value6);
        store<U8>(allocatedblock, 8, U32((value4 & 2032u) == 1536u));
        store<U32>(value5, 4, allocatedblock);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
        ++arg2;
    }
    if (arg2 == arg3) goto done5;
    do {
        value3 = arg2;
        if (value3 == arg3) goto done5;
        arg2 = load<U32>(arg1, 16);
        value4 = load<U32>(arg1, 36);
        value5 = owners1993(arg1, value3, arg3);
        if (!(value3 != value5)) goto branch7;
        word5 = load<U32>(arg1, 16) + 1u;
        arg2 = owners1992(arg1, value5, arg3, value4, (arg2 + 1u), word5);
        word0 = arg2;
    } while (word0 != value3);
branch7:;
    if ((value3 + 1u) != arg3) goto done4;
    if (U32(load<U8>(value3, 0)) != 36u) goto done4;
    arg2 = newblock(12u);
    value3 = load<U32>(arg1, 12);
    value4 = load<U32>(arg1, 36);
    value5 = load<U32>(value4, 4);
    store<U32>(arg2, 0, 4553044u);
    store<U32>(arg2, 4, value5);
    store<U8>(arg2, 8, U32((value3 & 2032u) == 1536u));
    store<U32>(value4, 4, arg2);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
done5:;
    return arg3;
done4:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1438
U32 owners1438(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 word0, word1, word5;
    value7 = load<U32>(arg1, 36);
    value3 = arg2;
    do {
        value4 = value3;
        word0 = value4;
        value3 = owners1995(arg1, value3, arg3);
        if (word0 == value3) {
            value3 = load<U32>(arg1, 16);
            value5 = load<U32>(arg1, 36);
            value6 = owners1994(arg1, value4, arg3);
            if (value6 == value4) goto done3;
            word5 = load<U32>(arg1, 16) + 1u;
            value3 = owners1436(arg1, value6, arg3, value5, (value3 + 1u), word5);
        }
    } while (value3 != value4);
done3:;
    if (arg2 == value4) {
        arg2 = newblock(8u);
        value3 = load<U32>(arg1, 36);
        value5 = load<U32>(value3, 4);
        store<U32>(arg2, 0, 4552972u);
        store<U32>(arg2, 4, value5);
        store<U32>(value3, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    }
    if (arg3 != value4) {
        do {
            if (U32(load<U8>(value4, 0)) != 124u) {
                return value4;
            }
            arg2 = load<U32>(arg1, 36);
            value5 = value4 + 1u;
            value3 = value5;
            word0 = value3;
            do {
                value4 = value3;
                word0 = value4;
                value3 = owners1995(arg1, value3, arg3);
                if (word0 == value3) {
                    value3 = load<U32>(arg1, 16);
                    value6 = load<U32>(arg1, 36);
                    value8 = owners1994(arg1, value4, arg3);
                    if (value8 == value4) goto done10;
                    word5 = load<U32>(arg1, 16) + 1u;
                    value3 = owners1436(arg1, value8, arg3, value6, (value3 + 1u), word5);
                }
            } while (value3 != value4);
        done10:;
            if (value4 == value5) {
                allocatedblock = newblock(8u);
                value5 = load<U32>(arg1, 36);
                value6 = load<U32>(value5, 4);
                store<U32>(allocatedblock, 0, 4552972u);
                store<U32>(allocatedblock, 4, value6);
                store<U32>(value5, 4, allocatedblock);
                word1 = load<U32>(arg1, 36);
                store<U32>(arg1, 36, load<U32>(word1, 4));
            }
            allocatedblock2 = newblock(12u);
            value5 = load<U32>(value7, 4);
            store<U32>(allocatedblock2, 8, load<U32>(arg2, 4));
            store<U32>(allocatedblock2, 4, value5);
            store<U32>(allocatedblock2, 0, 4553428u);
            store<U32>(value7, 4, allocatedblock2);
            store<U32>(arg2, 4, 0u);
            allocatedblock3 = newblock(8u);
            word0 = load<U32>(arg1, 36);
            value5 = load<U32>(word0, 4);
            store<U32>(allocatedblock3, 0, 4552972u);
            store<U32>(allocatedblock3, 4, value5);
            store<U32>(arg2, 4, allocatedblock3);
            store<U32>(load<U32>(arg1, 36), 4u, 0u);
            allocatedblock4 = newblock(8u);
            value5 = load<U32>(arg2, 4);
            store<U32>(allocatedblock4, 0, 4553452u);
            store<U32>(allocatedblock4, 4, value5);
            store<U32>(load<U32>(arg1, 36), 4u, allocatedblock4);
            store<U32>(arg1, 36, load<U32>(arg2, 4));
        } while (arg3 != value4);
    }
    return arg3;
}

// 原函式 1454
void owners1454(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    value6 = load<U32>(arg3, 0);
    value5 = load<U8>(value6, 7);
    if (value5) {
        value4 = U32(load<U8>(value6, 6));
        goto done2;
    }
    word1 = (value6 + (load<U32>(arg3, 4) << 2)) + 28616u;
    value6 = load<U32>(word1, 0);
    store<U32>(arg3, 0, value6);
    value5 = load<U8>(value6, 7);
    if (!value5) {
        do {
            word0 = (value6 + (U32(load<U8>(value6, 6)) << 2)) + 28616u;
            value6 = load<U32>(word0, 0);
            value5 = load<U8>(value6, 7);
            word0 = value5;
        } while (!word0);
        store<U32>(arg3, 0, value6);
    }
    value4 = load<U8>(value6, 6);
    store<U32>(arg3, 4, value4);
done2:;
    value4 = value4 & 255u;
    if (value4 != value5) goto done6;
    if (value4 <= 2u) {
        value4 = value5 << 1;
        value4 = U32(value4 < 3u) ? value4 : 3u;
        value6 = newblock(((value4 * 9536u) | 8u));
        store<U8>(value6, 7, value4);
        value5 = 0u;
        store<U8>(value6, 6, 0u);
        store<U16>(value6, 4, 0u);
        store<U32>(value6, 0, value6);
        store<U32>(arg3, 0, value6);
        value12 = load<U32>(arg2, 0);
        value7 = load<U8>(value12, 6);
        if (value7) {
            value5 = value12 + 8u;
            value9 = value5 + (value7 * 9536u);
            value4 = value6 + 8u;
            do {
                store<U8>(value4, 0, U32(load<U8>(value5, 0)));
                recordwriters566((value4 + 8u), (value5 + 8u));
                value4 = value4 + 9536u;
                value5 = value5 + 9536u;
                word0 = value5;
            } while (word0 != value9);
            value5 = U32(load<U8>(value6, 6));
        }
        actions877(value12, value5, value7);
        if (load<U8>(value6, 7)) {
            value4 = U32(load<U8>(value12, 6));
            goto done10;
        }
        value9 = value12 + 28616u;
        value5 = value9;
        word0 = value5;
        value7 = value6 + 28616u;
        value4 = value7;
        word0 = value4;
        value13 = load<U8>(value6, 6);
        value14 = value13 + 1u;
        value11 = value14 & 3u;
        if (value11) {
            value5 = value9;
            value4 = value7;
            do {
                value10 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value10);
                value5 = value5 + 4u;
                value4 = value4 + 4u;
                ++value8;
                word0 = value8;
            } while (word0 != value11);
        }
        value8 = 0u;
        if (value13 >= 3u) {
            value11 = value7 + (value14 << 2);
            do {
                value10 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value10);
                value10 = load<U32>(value4, 4);
                store<U32>(value4, 4, load<U32>(value5, 4));
                store<U32>(value5, 4, value10);
                value10 = load<U32>(value4, 8);
                store<U32>(value4, 8, load<U32>(value5, 8));
                store<U32>(value5, 8, value10);
                value10 = load<U32>(value4, 12);
                store<U32>(value4, 12, load<U32>(value5, 12));
                store<U32>(value5, 12, value10);
                value5 = value5 + 16u;
                value4 = value4 + 16u;
                word0 = value4;
            } while (word0 != value11);
        }
        do {
            value5 = value8;
            value4 = value5 << 2;
            store<U32>((load<U32>((value7 + value4), 0u)), 0u, value6);
            store<U32>((load<U32>((value4 + value9), 0u)), 0u, value12);
            value8 = value5 + 1u;
        } while (value5 < U32(load<U8>(value6, 6)));
        value4 = load<U8>(value12, 6);
        if (value5 >= value4) goto done10;
        do {
            value4 = value8 << 2;
            word0 = value7 + value4;
            value4 = load<U32>((value4 + value9), 0u);
            store<U32>(word0, 0, value4);
            store<U32>(value4, 0, value6);
            store<U8>(value4, 4, value8);
            value4 = load<U8>(value12, 6);
            value5 = U32(value8 < value4);
            ++value8;
        } while (value5);
    done10:;
        value5 = U32(load<U8>(value6, 6));
        store<U8>(value6, 6, value4);
        store<U8>(value12, 6, value5);
        value4 = load<U32>(arg2, 0);
        recordreaders1033(value4);
        freeblock(value4);
        store<U32>(arg2, 4, value6);
        store<U32>(arg2, 0, value6);
        goto done6;
    }
    owners2047(arg2, arg3);
    value6 = load<U32>(arg3, 0);
done6:;
    value8 = load<U32>(arg3, 4);
    word0 = value8;
    value4 = load<U8>(value6, 6);
    if (word0 < value4) {
        value9 = value6 + 8u;
        value4 = value9 + (value4 * 9536u);
        store<U8>(value4, 0, U32(load<U8>((value4 - 9536u), 0u)));
        recordwriters566((value4 + 8u), (value4 - 9528u));
        value4 = load<U8>(value6, 6);
        value5 = value4 - 1u;
        if (value8 < value5) {
            do {
                value7 = value9 + (value5 * 9536u);
                word0 = indirect384((value7 + 8608u));
                word0 = indirect384((value7 + 7656u));
                word0 = indirect384((value7 + 6704u));
                word0 = indirect384((value7 + 5752u));
                word0 = indirect384((value7 + 4800u));
                word0 = indirect384((value7 + 3848u));
                word0 = indirect384((value7 + 2896u));
                word0 = indirect384((value7 + 1944u));
                word0 = indirect384((value7 + 992u));
                word0 = indirect384((value7 + 40u));
                value4 = (value4 * 9536u) + value9;
                store<U8>(value7, 0, U32(load<U8>((value4 - 19072u), 0u)));
                recordwriters566((value7 + 8u), (value4 - 19064u));
                value4 = value5;
                value5 = value4 - 1u;
                word0 = value5;
            } while (word0 > value8);
        }
        value4 = value9 + (value8 * 9536u);
        word0 = indirect384((value4 + 8608u));
        word0 = indirect384((value4 + 7656u));
        word0 = indirect384((value4 + 6704u));
        word0 = indirect384((value4 + 5752u));
        word0 = indirect384((value4 + 4800u));
        word0 = indirect384((value4 + 3848u));
        word0 = indirect384((value4 + 2896u));
        word0 = indirect384((value4 + 1944u));
        word0 = indirect384((value4 + 992u));
        word0 = indirect384((value4 + 40u));
    }
    value4 = value6 + (value8 * 9536u);
    store<U8>(value4, 8, U32(load<U8>(arg4, 0)));
    recordwriters566((value4 + 16u), (arg4 + 8u));
    arg4 = U32(load<U8>(value6, 6)) + 1u;
    store<U8>(value6, 6, arg4);
    if (load<U8>(value6, 7)) goto done21;
    value10 = value8 + 1u;
    word0 = value10;
    value4 = arg4 & 255u;
    if (U32(word0 >= value4) | U32(S32(value4) <= S32(value10))) goto done21;
    value11 = value6 + 28616u;
    value7 = (value4 - value8) - 2u;
    value9 = ((value8 ^ 4294967295u) + value4) & 3u;
    if (!value9) {
        value5 = value4;
        goto done22;
    }
    value8 = 0u;
    do {
        value5 = value4 - 1u;
        arg4 = load<U32>((value11 + (value5 << 2)), 0u);
        store<U32>((value11 + (value4 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value4);
        value4 = value5;
        ++value8;
        word0 = value8;
    } while (word0 != value9);
done22:;
    if (value7 < 3u) goto done21;
    do {
        value9 = value5 - 1u;
        value4 = value11 + (value9 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>((value11 + (value5 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value5);
        word0 = value4;
        value7 = value5 - 2u;
        value4 = value11 + (value7 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value9);
        word0 = value4;
        value9 = value5 - 3u;
        value4 = value11 + (value9 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value7);
        value5 = value5 - 4u;
        arg4 = load<U32>((value11 + (value5 << 2)), 0u);
        store<U32>(value4, 0, arg4);
        store<U8>(arg4, 4, value9);
    } while (S32(value5) > S32(value10));
done21:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
}

// 原函式 1455
void owners1455(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    value6 = load<U32>(arg3, 0);
    value4 = load<U8>(value6, 7);
    if (value4) {
        value5 = U32(load<U8>(value6, 6));
        goto done2;
    }
    word1 = (value6 + (load<U32>(arg3, 4) << 2)) + 2888u;
    value6 = load<U32>(word1, 0);
    store<U32>(arg3, 0, value6);
    value4 = load<U8>(value6, 7);
    word0 = value4;
    if (!word0) {
        do {
            word0 = (value6 + (U32(load<U8>(value6, 6)) << 2)) + 2888u;
            value6 = load<U32>(word0, 0);
            value4 = load<U8>(value6, 7);
            word0 = value4;
        } while (!word0);
        store<U32>(arg3, 0, value6);
    }
    value5 = load<U8>(value6, 6);
    store<U32>(arg3, 4, value5);
done2:;
    value5 = value5 & 255u;
    if (value5 != value4) goto done6;
    if (value5 <= 2u) {
        value4 = value4 << 1;
        value4 = U32(value4 < 3u) ? value4 : 3u;
        value6 = newblock(((value4 * 960u) | 8u));
        store<U8>(value6, 7, value4);
        value5 = 0u;
        store<U8>(value6, 6, 0u);
        store<U16>(value6, 4, 0u);
        store<U32>(value6, 0, value6);
        store<U32>(arg3, 0, value6);
        value10 = load<U32>(arg2, 0);
        value8 = load<U8>(value10, 6);
        if (!value8) goto done8;
        value7 = value10 + 8u;
        value9 = value7 + (value8 * 960u);
        value4 = value6 + 8u;
        value5 = value7;
        do {
            store<U8>(value4, 0, U32(load<U8>(value5, 0)));
            store<U16>(value4, 8, U32(load<U16>(value5, 8)));
            store<U16>(value4, 32, U32(load<U16>(value5, 32)));
            store<U8>(value4, 34, U32(load<U8>(value5, 34)));
            store<U32>((recordwriters367((value4 + 40u), (value5 + 40u))), 0u, 4428252u);
            store<U16>(value4, 668, U32(load<U16>(value5, 668)));
            recordwriters432((value4 + 672u), (value5 + 672u));
            store<F64>(value4, 952, load<F64>(value5, 952));
            value4 = value4 + 960u;
            value5 = value5 + 960u;
            word0 = value5;
        } while (word0 != value9);
        value5 = U32(load<U8>(value6, 6));
        value4 = 0u;
        do {
            word0 = indirect384(((value7 + ((value4 + value5) * 960u)) + 32u));
            ++value4;
            word0 = value4;
        } while (word0 != value8);
        if (load<U8>(value6, 7)) {
            value5 = U32(load<U8>(value10, 6));
            goto done8;
        }
        value9 = value10 + 2888u;
        value4 = value9;
        word0 = value4;
        value8 = value6 + 2888u;
        value5 = value8;
        word0 = value5;
        value12 = load<U8>(value6, 6);
        value11 = value12 + 1u;
        value13 = value11 & 3u;
        if (value13) {
            value7 = 0u;
            value4 = value9;
            value5 = value8;
            do {
                value14 = load<U32>(value5, 0);
                store<U32>(value5, 0, load<U32>(value4, 0));
                store<U32>(value4, 0, value14);
                value4 = value4 + 4u;
                value5 = value5 + 4u;
                ++value7;
                word0 = value7;
            } while (word0 != value13);
        }
        value7 = 0u;
        if (value12 >= 3u) {
            value12 = value8 + (value11 << 2);
            do {
                value11 = load<U32>(value5, 0);
                store<U32>(value5, 0, load<U32>(value4, 0));
                store<U32>(value4, 0, value11);
                value11 = load<U32>(value5, 4);
                store<U32>(value5, 4, load<U32>(value4, 4));
                store<U32>(value4, 4, value11);
                value11 = load<U32>(value5, 8);
                store<U32>(value5, 8, load<U32>(value4, 8));
                store<U32>(value4, 8, value11);
                value11 = load<U32>(value5, 12);
                store<U32>(value5, 12, load<U32>(value4, 12));
                store<U32>(value4, 12, value11);
                value4 = value4 + 16u;
                value5 = value5 + 16u;
                word0 = value5;
            } while (word0 != value12);
        }
        do {
            value4 = value7;
            value5 = value4 << 2;
            store<U32>((load<U32>((value8 + value5), 0u)), 0u, value6);
            store<U32>((load<U32>((value5 + value9), 0u)), 0u, value10);
            value7 = value4 + 1u;
        } while (value4 < U32(load<U8>(value6, 6)));
        value5 = load<U8>(value10, 6);
        if (value4 >= value5) goto done8;
        do {
            value4 = value7 << 2;
            word0 = value8 + value4;
            value4 = load<U32>((value4 + value9), 0u);
            store<U32>(word0, 0, value4);
            store<U32>(value4, 0, value6);
            store<U8>(value4, 4, value7);
            value5 = load<U8>(value10, 6);
            value4 = U32(value7 < value5);
            ++value7;
        } while (value4);
    done8:;
        value4 = U32(load<U8>(value6, 6));
        store<U8>(value6, 6, value5);
        store<U8>(value10, 6, value4);
        value5 = load<U32>(arg2, 0);
        if (load<U8>(value5, 6)) {
            value7 = value5 + 8u;
            value4 = 0u;
            do {
                word0 = indirect384(((value7 + (value4 * 960u)) + 32u));
                ++value4;
                word0 = value4;
            } while (word0 < U32(load<U8>(value5, 6)));
        }
        freeblock(value5);
        store<U32>(arg2, 4, value6);
        store<U32>(arg2, 0, value6);
        goto done6;
    }
    owners2045(arg2, arg3);
    value6 = load<U32>(arg3, 0);
done6:;
    value8 = load<U32>(arg3, 4);
    word0 = value8;
    value4 = load<U8>(value6, 6);
    word1 = value4;
    if (word0 < word1) {
        value9 = value6 + 8u;
        value4 = value9 + (value4 * 960u);
        value5 = value4 - 960u;
        store<U8>(value4, 0, U32(load<U8>(value5, 0)));
        store<U16>(value4, 8, U32(load<U16>(value5, 8)));
        store<U8>(value4, 34, U32(load<U8>(value5, 34)));
        store<U16>(value4, 32, U32(load<U16>(value5, 32)));
        store<U32>((recordwriters367((value4 + 40u), (value4 - 920u))), 0u, 4428252u);
        store<U16>(value4, 668, U32(load<U16>(value5, 668)));
        recordwriters432((value4 + 672u), (value4 - 288u));
        store<F64>(value4, 952, load<F64>(value5, 952));
        value5 = load<U8>(value6, 6);
        value4 = value5 - 1u;
        word1 = value4;
        if (value8 < word1) {
            do {
                value7 = value9 + (value4 * 960u);
                value10 = indirect384((value7 + 32u));
                value12 = (value5 * 960u) + value9;
                value5 = value12 - 1920u;
                store<U8>(value7, 0, U32(load<U8>(value5, 0)));
                store<U16>(value7, 8, U32(load<U16>(value5, 8)));
                store<U8>(value10, 2, U32(load<U8>(value5, 34)));
                store<U16>(value10, 0, U32(load<U16>(value5, 32)));
                store<U32>((recordwriters367((value7 + 40u), (value12 - 1880u))), 0u, 4428252u);
                store<U16>(value7, 668, U32(load<U16>(value5, 668)));
                recordwriters432((value7 + 672u), (value12 - 1248u));
                store<F64>(value7, 952, load<F64>(value5, 952));
                value5 = value4;
                value4 = value5 - 1u;
                word0 = value4;
            } while (word0 > value8);
        }
        word0 = indirect384(((value9 + (value8 * 960u)) + 32u));
    }
    value4 = value6 + (value8 * 960u);
    store<U8>(value4, 8, U32(load<U8>(arg4, 0)));
    store<U16>(value4, 16, U32(load<U16>(arg4, 8)));
    store<U16>(value4, 40, U32(load<U16>(arg4, 32)));
    store<U8>(value4, 42, U32(load<U8>(arg4, 34)));
    store<U32>((recordwriters367((value4 + 48u), (arg4 + 40u))), 0u, 4428252u);
    store<U16>(value4, 676, U32(load<U16>(arg4, 668)));
    recordwriters432((value4 + 680u), (arg4 + 672u));
    store<F64>(value4, 960, load<F64>(arg4, 952));
    arg4 = U32(load<U8>(value6, 6)) + 1u;
    store<U8>(value6, 6, arg4);
    if (load<U8>(value6, 7)) goto done23;
    value5 = value8 + 1u;
    word0 = value5;
    value7 = arg4 & 255u;
    word1 = value7;
    if (U32(word0 >= word1) | U32(S32(value5) >= S32(value7))) goto done23;
    arg4 = value6 + 2888u;
    value9 = (value7 - value8) - 2u;
    value8 = ((value8 ^ 4294967295u) + value7) & 3u;
    if (!value8) {
        value4 = value7;
        goto done24;
    }
    value6 = 0u;
    do {
        value4 = value7 - 1u;
        value10 = load<U32>((arg4 + (value4 << 2)), 0u);
        store<U32>((arg4 + (value7 << 2)), 0u, value10);
        store<U8>(value10, 4, value7);
        value7 = value4;
        ++value6;
        word0 = value6;
    } while (word0 != value8);
done24:;
    if (value9 < 3u) goto done23;
    do {
        value7 = value4 - 1u;
        value8 = arg4 + (value7 << 2);
        value9 = load<U32>(value8, 0);
        store<U32>((arg4 + (value4 << 2)), 0u, value9);
        store<U8>(value9, 4, value4);
        word0 = value8;
        value8 = value4 - 2u;
        value9 = arg4 + (value8 << 2);
        value6 = load<U32>(value9, 0);
        store<U32>(word0, 0, value6);
        store<U8>(value6, 4, value7);
        word0 = value9;
        value7 = value4 - 3u;
        value9 = arg4 + (value7 << 2);
        value6 = load<U32>(value9, 0);
        store<U32>(word0, 0, value6);
        store<U8>(value6, 4, value8);
        value4 = value4 - 4u;
        value8 = load<U32>((arg4 + (value4 << 2)), 0u);
        store<U32>(value9, 0, value8);
        store<U8>(value8, 4, value7);
    } while (S32(value4) > S32(value5));
done23:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
}

// 原函式 1462
void owners1462(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    value7 = load<U32>(arg3, 0);
    value4 = load<U8>(value7, 7);
    if (value4) {
        value6 = U32(load<U8>(value7, 6));
        goto done2;
    }
    word1 = (value7 + (load<U32>(arg3, 4) << 2)) + 37376u;
    value7 = load<U32>(word1, 0);
    store<U32>(arg3, 0, value7);
    value4 = load<U8>(value7, 7);
    word0 = value4;
    if (!word0) {
        do {
            word0 = (value7 + (U32(load<U8>(value7, 6)) << 2)) + 37376u;
            value7 = load<U32>(word0, 0);
            value4 = load<U8>(value7, 7);
            word0 = value4;
        } while (!word0);
        store<U32>(arg3, 0, value7);
    }
    value6 = load<U8>(value7, 6);
    store<U32>(arg3, 4, value6);
done2:;
    value5 = value6 & 255u;
    word0 = value5;
    if (word0 != value4) goto done6;
    if (value5 <= 2u) {
        value5 = value4 << 1;
        value5 = U32(value5 < 3u) ? value5 : 3u;
        value7 = newblock((((value5 * 12456u) + 15u) & 131064u));
        store<U8>(value7, 7, value5);
        value6 = 0u;
        store<U8>(value7, 6, 0u);
        store<U16>(value7, 4, 0u);
        store<U32>(value7, 0, value7);
        store<U32>(arg3, 0, value7);
        value13 = load<U32>(arg2, 0);
        value10 = load<U8>(value13, 6);
        if (!value10) goto done8;
        value5 = value13 + 8u;
        value9 = value5 + (value10 * 12456u);
        value4 = value7 + 8u;
        value6 = value5;
        do {
            store<U8>(value4, 0, U32(load<U8>(value6, 0)));
            store<U8>(value4, 8, U32(load<U8>(value6, 8)));
            store<U8>(value4, 24, U32(load<U8>(value6, 24)));
            word0 = buffers524((value4 + 40u), (value6 + 40u));
            word0 = buffers523((value4 + 6160u), (value6 + 6160u));
            value4 = value4 + 12456u;
            value6 = value6 + 12456u;
            word0 = value6;
        } while (word0 != value9);
        value9 = U32(load<U8>(value7, 6));
        value4 = 0u;
        do {
            value6 = value5 + ((value4 + value9) * 12456u);
            word0 = owners515((value6 + 6160u));
            word0 = owners514((value6 + 40u));
            ++value4;
            word0 = value4;
        } while (word0 != value10);
        if (load<U8>(value7, 7)) {
            value6 = U32(load<U8>(value13, 6));
            goto done8;
        }
        value9 = value13 + 37376u;
        value4 = value9;
        word0 = value4;
        value10 = value7 + 37376u;
        value6 = value10;
        word0 = value6;
        value14 = load<U8>(value7, 6);
        value11 = value14 + 1u;
        value12 = value11 & 3u;
        if (value12) {
            value5 = 0u;
            value4 = value9;
            value6 = value10;
            do {
                value8 = load<U32>(value6, 0);
                store<U32>(value6, 0, load<U32>(value4, 0));
                store<U32>(value4, 0, value8);
                value4 = value4 + 4u;
                value6 = value6 + 4u;
                ++value5;
                word0 = value5;
            } while (word0 != value12);
        }
        value5 = 0u;
        if (value14 >= 3u) {
            value12 = value10 + (value11 << 2);
            do {
                value8 = load<U32>(value6, 0);
                store<U32>(value6, 0, load<U32>(value4, 0));
                store<U32>(value4, 0, value8);
                value8 = load<U32>(value6, 4);
                store<U32>(value6, 4, load<U32>(value4, 4));
                store<U32>(value4, 4, value8);
                value8 = load<U32>(value6, 8);
                store<U32>(value6, 8, load<U32>(value4, 8));
                store<U32>(value4, 8, value8);
                value8 = load<U32>(value6, 12);
                store<U32>(value6, 12, load<U32>(value4, 12));
                store<U32>(value4, 12, value8);
                value4 = value4 + 16u;
                value6 = value6 + 16u;
                word0 = value6;
            } while (word0 != value12);
        }
        do {
            value4 = value5;
            value5 = value4 << 2;
            store<U32>((load<U32>((value10 + value5), 0u)), 0u, value7);
            store<U32>((load<U32>((value5 + value9), 0u)), 0u, value13);
            value5 = value4 + 1u;
        } while (value4 < U32(load<U8>(value7, 6)));
        value6 = load<U8>(value13, 6);
        if (value4 >= value6) goto done8;
        do {
            value4 = value5 << 2;
            word0 = value10 + value4;
            value4 = load<U32>((value4 + value9), 0u);
            store<U32>(word0, 0, value4);
            store<U32>(value4, 0, value7);
            store<U8>(value4, 4, value5);
            value6 = load<U8>(value13, 6);
            value4 = U32(value5 < value6);
            ++value5;
        } while (value4);
    done8:;
        value5 = U32(load<U8>(value7, 6));
        store<U8>(value7, 6, value6);
        store<U8>(value13, 6, value5);
        value9 = load<U32>(arg2, 0);
        if (load<U8>(value9, 6)) {
            value6 = value9 + 8u;
            value4 = 0u;
            do {
                value5 = value6 + (value4 * 12456u);
                word0 = owners515((value5 + 6160u));
                word0 = owners514((value5 + 40u));
                ++value4;
                word0 = value4;
            } while (word0 < U32(load<U8>(value9, 6)));
        }
        freeblock(value9);
        store<U32>(arg2, 4, value7);
        store<U32>(arg2, 0, value7);
        goto done6;
    }
    owners2070(arg2, arg3);
    value7 = load<U32>(arg3, 0);
done6:;
    value11 = load<U32>(arg3, 4);
    word0 = value11;
    value6 = value7;
    value5 = load<U8>(value6, 6);
    word1 = value5;
    if (word0 < word1) {
        value8 = value6 + 8u;
        value4 = value8 + (value5 * 12456u);
        value5 = value4 - 12456u;
        store<U8>(value4, 0, U32(load<U8>(value5, 0)));
        store<U8>(value4, 8, U32(load<U8>(value5, 8)));
        store<U8>(value4, 24, U32(load<U8>(value5, 24)));
        word0 = buffers524((value4 + 40u), (value4 - 12416u));
        word0 = buffers523((value4 + 6160u), (value4 - 6296u));
        value5 = load<U8>(value6, 6);
        value4 = value5 - 1u;
        word1 = value4;
        if (value11 < word1) {
            do {
                value12 = value8 + (value4 * 12456u);
                value10 = owners515((value12 + 6160u));
                value9 = owners514((value12 + 40u));
                value7 = (value5 * 12456u) + value8;
                value5 = value7 - 24912u;
                store<U8>(value12, 0, U32(load<U8>(value5, 0)));
                store<U8>(value12, 8, U32(load<U8>(value5, 8)));
                store<U8>(value12, 24, U32(load<U8>(value5, 24)));
                word0 = buffers524(value9, (value7 - 24872u));
                word0 = buffers523(value10, (value7 - 18752u));
                value5 = value4;
                value4 = value5 - 1u;
                word0 = value4;
            } while (word0 > value11);
        }
        value5 = value8 + (value11 * 12456u);
        word0 = owners515((value5 + 6160u));
        word0 = owners514((value5 + 40u));
    }
    value5 = value6 + (value11 * 12456u);
    store<U8>(value5, 8, U32(load<U8>(arg4, 0)));
    store<U8>(value5, 16, U32(load<U8>(arg4, 8)));
    store<U8>(value5, 32, U32(load<U8>(arg4, 24)));
    word0 = buffers524((value5 + 48u), (arg4 + 40u));
    word0 = buffers523((value5 + 6168u), (arg4 + 6160u));
    arg4 = U32(load<U8>(value6, 6)) + 1u;
    store<U8>(value6, 6, arg4);
    if (load<U8>(value6, 7)) goto done23;
    value10 = value11 + 1u;
    word0 = value10;
    value5 = arg4 & 255u;
    word1 = value5;
    if (U32(word0 >= word1) | U32(S32(value5) <= S32(value10))) goto done23;
    value8 = value6 + 37376u;
    value9 = (value5 - value11) - 2u;
    value6 = ((value11 ^ 4294967295u) + value5) & 3u;
    if (!value6) {
        value4 = value5;
        goto done24;
    }
    value7 = 0u;
    do {
        value4 = value5 - 1u;
        arg4 = load<U32>((value8 + (value4 << 2)), 0u);
        store<U32>((value8 + (value5 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value5);
        value5 = value4;
        ++value7;
        word0 = value7;
    } while (word0 != value6);
done24:;
    if (value9 < 3u) goto done23;
    do {
        value6 = value4 - 1u;
        value5 = value8 + (value6 << 2);
        arg4 = load<U32>(value5, 0);
        store<U32>((value8 + (value4 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value4);
        word0 = value5;
        value9 = value4 - 2u;
        value5 = value8 + (value9 << 2);
        arg4 = load<U32>(value5, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value6);
        word0 = value5;
        value6 = value4 - 3u;
        value5 = value8 + (value6 << 2);
        arg4 = load<U32>(value5, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value9);
        value4 = value4 - 4u;
        arg4 = load<U32>((value8 + (value4 << 2)), 0u);
        store<U32>(value5, 0, arg4);
        store<U8>(arg4, 4, value6);
    } while (S32(value4) > S32(value10));
done23:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
}

// 原函式 1472
void owners1472(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 maximum3;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 maximum;
    F32 maximum2;
    F32 value26 = 0, value27 = 0, value28 = 0, real1, real2, real3;
    F32 real0;
    F64 value29 = 0;
    frame = clientmem::pushframe(640);
    value4 = load<U32>(arg2, 24);
    value3 = value4;
    store<U64>(frame, 96, load<U64>(value3, 16));
    store<U64>(frame, 88, load<U64>(value4, 8));
    store<U64>(frame, 80, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value15 = load<F32>(value3, 16);
    value8 = load<F32>(value4, 0);
    value9 = load<F32>(value4, 8);
    store<F32>(value3, 16, (value15 + ((value8 * 10.0f) + (value9 * 10.0f))));
    value15 = value15 * 0.0f;
    store<F32>(value4, 8, (value15 + (value9 + (value8 * 0.0f))));
    store<F32>(value4, 0, (value15 + (value8 + (value9 * 0.0f))));
    value15 = load<F32>(value4, 20);
    value13 = value15 * 0.0f;
    value8 = load<F32>(value4, 4);
    value9 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value13 + (value8 + (value9 * 0.0f))));
    store<F32>(value4, 12, (value13 + (value9 + (value8 * 0.0f))));
    store<F32>(value4, 20, (value15 + ((value8 * 10.0f) + (value9 * 10.0f))));
    store<U64>(frame, 72, load<U64>(arg2, 56));
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 48));
    store<U64>(frame, 56, load<U64>(arg2, 40));
    store<U64>(frame, 48, load<U64>(arg2, 32));
    store<U64>(frame, 40, load<U64>(arg2, 24));
    store<U64>(frame, 32, load<U64>(arg2, 16));
    store<U64>(frame, 24, load<U64>(arg2, 8));
    store<U64>(frame, 16, load<U64>(arg2, 0));
    value8 = load<F32>(arg2, 8);
    value9 = load<F32>(arg2, 12);
    value15 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    value13 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 72, value13);
    value15 = __builtin_wasm_max_f32((value15 + -20.0f), 0.0f);
    store<F32>(frame, 68, value15);
    store<F32>(frame, 24, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    store<F32>(frame, 28, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<F32>(frame, 20, value13);
    store<F32>(frame, 16, value15);
    value17 = load<F32>(frame, 60) + 10.0f;
    store<F32>(frame, 60, value17);
    value14 = load<F32>(value3, 0) + 10.0f;
    store<F32>(value3, 0, value14);
    value6 = arg1 + 8u;
    buffers1041((frame + 176u), value6, (frame + 16u));
    arg2 = load<U32>(frame, 40);
    store<U64>(frame, 120, load<U64>(arg2, 16));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    value5 = arg1 + 1072u;
    value9 = load<F32>((arg1 + 1052u), 0u);
    value3 = load<U32>((arg1 + 1044u), 0u);
    switch ((value3 - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>((arg1 + 1092u), 0u);
    goto done2;
done4:;
    value8 = load<F32>((arg1 + 1092u), 0u);
    value12 = (value9 * 0.5f) - (value8 * 0.5f);
    goto done2;
done3:;
    value8 = load<F32>((arg1 + 1092u), 0u);
    value12 = value9 - value8;
done2:;
    store<U32>(frame, 168, load<U32>(frame, 56));
    store<U64>(frame, 160, load<U64>(frame, 48));
    store<U64>(frame, 152, load<U64>(frame, 40));
    store<U64>(frame, 144, load<U64>(frame, 32));
    store<U64>(frame, 136, load<U64>(frame, 24));
    store<U64>(frame, 128, load<U64>(frame, 16));
    store<U64>(frame, 136, load<U64>(value5, 8));
    store<U64>(frame, 128, load<U64>(value5, 0));
    value13 = load<F32>((arg1 + 1076u), 0u);
    value10 = load<F32>(arg1, 1072);
    value15 = load<F32>(arg1, 1088);
    value5 = load<U32>(frame, 76);
    store<U32>(frame, 216, load<U32>(frame, 168));
    store<U64>(frame, 208, load<U64>(frame, 160));
    store<U64>(frame, 200, load<U64>(frame, 152));
    store<U64>(frame, 192, load<U64>(frame, 144));
    store<U64>(frame, 184, load<U64>(frame, 136));
    store<U32>(frame, 236, value5);
    value11 = value12 + value14;
    store<F32>(frame, 224, value11);
    value19 = value17 + 0.0f;
    store<F32>(frame, 220, value19);
    store<U64>(frame, 176, load<U64>(frame, 128));
    value8 = U32(value8 < value13) ? value8 : value13;
    store<F32>(frame, 232, value8);
    value13 = U32(value10 > value15) ? value15 : value10;
    store<F32>(frame, 228, value13);
    value10 = load<F32>(frame, 204);
    real0 = value10;
    if (real0 > (value19 + value13)) goto done6;
    if ((value10 + load<F32>(frame, 212)) < value19) goto done6;
    value13 = load<F32>(frame, 208);
    real0 = value13;
    if (real0 > (value11 + value8)) goto done6;
    if ((value13 + load<F32>(frame, 216)) < value11) goto done6;
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value11 = value10 * 0.0f;
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value13 + (value11 + (value12 * value8))));
    value19 = load<F32>(arg2, 20);
    value21 = value19 * 0.0f;
    value16 = load<F32>(arg2, 4);
    value18 = value16 * 0.0f;
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value21 + (value18 + value15)));
    value13 = value13 * 0.0f;
    store<F32>(arg2, 8, (value13 + (value11 + value8)));
    store<F32>(arg2, 0, (value13 + (value10 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value19 + (value18 + (value12 * value15))));
    store<F32>(arg2, 4, (value21 + (value16 + (value15 * 0.0f))));
    buffers2121(value6, (frame + 176u));
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value11 + ((value8 * -0.0f) - (value15 * value12))));
    value19 = load<F32>(arg2, 16);
    value13 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value19 + ((value13 * -0.0f) - (value10 * value12))));
    value12 = value11 * 0.0f;
    store<F32>(arg2, 12, (value12 + (value15 + (value8 * 0.0f))));
    value11 = value19 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value10 + (value13 * 0.0f))));
    store<F32>(arg2, 4, (value12 + (value8 + (value15 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value13 + (value10 * 0.0f))));
    value15 = load<F32>(arg1, 1088);
    value3 = load<U32>(arg1, 1044);
done6:;
    value12 = value15 + 0.0f;
    switch ((value3 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value13 = load<F32>((arg1 + 1132u), 0u);
    real0 = 0.0f;
    goto done7;
done9:;
    value13 = load<F32>((arg1 + 1132u), 0u);
    real0 = (value9 * 0.5f) - (value13 * 0.5f);
    goto done7;
done8:;
    value13 = load<F32>((arg1 + 1132u), 0u);
    real0 = value9 - value13;
done7:;
    value15 = real0;
    value10 = load<F32>(frame, 48);
    value25 = load<F32>(frame, 56);
    value19 = value10 + value25;
    value11 = load<F32>(frame, 44);
    value28 = load<F32>(frame, 52);
    value21 = value11 + value28;
    value16 = value12 + value17;
    real1 = value16;
    value8 = load<F32>(arg1, 1128);
    real2 = value8;
    value18 = load<F32>(arg1, 1112);
    real3 = value18;
    if (value11 > (real1 + (U32(value8 < value18) ? real2 : real3))) goto done11;
    if (value16 > value21) goto done11;
    value16 = value15 + value14;
    real1 = value16;
    value18 = load<F32>((arg1 + 1116u), 0u);
    real3 = value18;
    if (value10 > (real1 + (U32(value13 < value18) ? value13 : real3))) goto done11;
    if (value16 > value19) goto done11;
    store<U8>(arg2, 48, 1u);
    value16 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    value18 = value16 + ((value8 * value12) + (value15 * value13));
    value20 = value16 * 0.0f;
    value16 = value20 + (value8 + (value13 * 0.0f));
    value24 = -value12;
    value8 = value20 + ((value8 * 0.0f) + value13);
    store<F32>(arg2, 16, (value18 + ((value16 * value24) - (value8 * value15))));
    value23 = value18 * 0.0f;
    store<F32>(arg2, 8, (value23 + ((value16 * 0.0f) + value8)));
    value20 = load<F32>(arg2, 20);
    value13 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    value22 = value20 + ((value13 * value12) + (value15 * value18));
    value26 = value22 * 0.0f;
    value27 = value20 * 0.0f;
    value20 = value27 + (value13 + (value18 * 0.0f));
    value13 = value27 + ((value13 * 0.0f) + value18);
    store<F32>(arg2, 4, (value26 + (value20 + (value13 * 0.0f))));
    store<F32>(arg2, 0, (value23 + (value16 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value22 + ((value20 * value24) - (value13 * value15))));
    store<F32>(arg2, 12, (value26 + ((value20 * 0.0f) + value13)));
    value3 = load<U32>(arg1, 1044);
    value8 = load<F32>(arg1, 1128);
done11:;
    value13 = value12 + value8;
    switch ((value3 - 1u)) {
        case 0: goto done14;
        case 1: goto done13;
        default: goto done15;
    }
done15:;
    value8 = load<F32>((arg1 + 1172u), 0u);
    real0 = 0.0f;
    goto done12;
done14:;
    value8 = load<F32>((arg1 + 1172u), 0u);
    real0 = (value9 * 0.5f) - (value8 * 0.5f);
    goto done12;
done13:;
    value8 = load<F32>((arg1 + 1172u), 0u);
    real0 = value9 - value8;
done12:;
    value15 = real0;
    value9 = value13 + value17;
    real1 = value9;
    value17 = load<F32>(arg1, 1168);
    real2 = value17;
    value12 = load<F32>(arg1, 1152);
    real3 = value12;
    if (value11 > (real1 + (U32(value12 > value17) ? real2 : real3))) goto done16;
    if (value9 > value21) goto done16;
    value17 = value15 + value14;
    real1 = value17;
    value14 = load<F32>((arg1 + 1156u), 0u);
    real3 = value14;
    if (value10 > (real1 + (U32(value8 < value14) ? value8 : real3))) goto done16;
    if (value17 > value19) goto done16;
    value29 = load<F64>(frame, 32);
    value24 = load<F32>((arg1 + 1160u), 0u);
    value23 = load<F32>((arg1 + 1164u), 0u);
    store<U8>(arg2, 48, 1u);
    value22 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value16 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value22 + ((value8 * value13) + (value15 * value16))));
    value26 = load<F32>(arg2, 20);
    value27 = value26 * 0.0f;
    value18 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value27 + ((value18 * 0.0f) + value20)));
    value22 = value22 * 0.0f;
    store<F32>(arg2, 8, (value22 + (value16 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value22 + (value8 + (value16 * 0.0f))));
    store<F32>(arg2, 20, (value26 + ((value18 * value13) + (value15 * value20))));
    store<F32>(arg2, 4, (value27 + (value18 + (value20 * 0.0f))));
    maximum = __builtin_wasm_max_f32((value23 + -10.0f), 0.0f);
    store<F32>(frame, 140, maximum);
    maximum2 = __builtin_wasm_max_f32((value24 + -10.0f), 0.0f);
    store<F32>(frame, 136, maximum2);
    value8 = __builtin_wasm_max_f32((value14 + -10.0f), 0.0f);
    store<F32>(frame, 132, value8);
    maximum3 = __builtin_wasm_max_f32((value12 + -10.0f), 0.0f);
    store<F32>(frame, 128, maximum3);
    value3 = frame + 176u;
    value6 = arg1 + 868u;
    recordwriters1471(value3, value6, (frame + 128u));
    value12 = load<F32>(frame, 176);
    value16 = load<F32>(frame, 180);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    value12 = value12 + 10.0f;
    value16 = value16 + 10.0f;
    roundedrect(load<U32>(arg2, 228), 0.0f, 0.0f, value12, value16, 5.0f, 5.0f, 5.0f, 5.0f);
    store<U8>(frame, 14, 88u);
    store<U8>(frame, 130, 88u);
    store<U16>(frame, 128, 49766u);
    store<U16>(frame, 12, 49766u);
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    owners418(value3, arg2, 0.0f, 0.0f, value12, value16);
    store<U8>(arg1, 860, 1u);
    owners426((arg1 + 232u), value3);
    if (!load<U8>(frame, 604)) goto done17;
    value3 = load<U32>(frame, 600);
    if (value3 == 4294967295u) goto done17;
    releasepathid(value3);
    store<U32>(frame, 600, 4294967295u);
done17:;
    if (!load<U8>(frame, 596)) goto done18;
    value3 = load<U32>(frame, 588);
    if (!value3) goto done18;
    value7 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value7 - 1u));
    if (value7 != 1u) goto done18;
    indirect371((value3 + 4u));
    freeblock(value3);
done18:;
    if (!(U32(load<U8>(frame, 564)) & 1u)) goto done19;
    value3 = load<U32>(frame, 556);
    if (!value3) goto done19;
    freeblock(value3);
done19:;
    if (!(U32(load<U8>(frame, 488)) & 1u)) goto done20;
    value3 = load<U32>(frame, 480);
    if (!value3) goto done20;
    freeblock(value3);
done20:;
    if (!(U32(load<U8>(frame, 444)) & 1u)) goto done21;
    value3 = load<U32>(frame, 436);
    if (!value3) goto done21;
    freeblock(value3);
done21:;
    word0 = load<U32>(arg1, 680);
    if (word0 != load<U32>(5438104u, 0)) goto done22;
    if (!load<U8>(arg1, 672)) {
        if (!load<U32>(arg1, 744)) goto done22;
    }
    store<U8>(5338786u, 0, 1u);
done22:;
    store<U64>(frame, 624, load<U64>(arg2, 16));
    store<U64>(frame, 616, load<U64>(arg2, 8));
    store<U64>(frame, 608, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value12 = 0.0f;
    value23 = load<F32>(arg2, 16);
    value22 = value23 * 0.0f;
    value16 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value22 + (value16 + (value18 * 0.0f))));
    store<F32>(arg2, 8, (value22 + (value18 + (value16 * 0.0f))));
    store<F32>(arg2, 16, (value23 + ((value16 * 5.0f) + (value18 * 5.0f))));
    value23 = load<F32>(arg2, 20);
    value22 = value23 * 0.0f;
    value16 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value22 + (value16 + (value18 * 0.0f))));
    store<F32>(arg2, 12, (value22 + (value18 + (value16 * 0.0f))));
    store<F32>(arg2, 20, (value23 + ((value16 * 5.0f) + (value18 * 5.0f))));
    store<U32>(frame, 236, value5);
    store<F32>(frame, 216, value25);
    store<F32>(frame, 212, value28);
    store<F32>(frame, 208, value10);
    store<F32>(frame, 204, value11);
    store<U32>(frame, 200, arg2);
    store<F64>(frame, 192, value29);
    store<F32>(frame, 232, value8);
    store<F32>(frame, 228, maximum3);
    store<F32>(frame, 188, maximum);
    store<F32>(frame, 184, maximum2);
    store<F32>(frame, 180, value8);
    store<F32>(frame, 176, maximum3);
    value14 = value17 + 5.0f;
    store<F32>(frame, 224, value14);
    value9 = value9 + 5.0f;
    store<F32>(frame, 220, value9);
    recordwriters1471((frame + 128u), value6, (frame + 176u));
    value17 = load<F32>(arg1, 932);
    value3 = load<U32>(arg1, 924);
    switch ((value3 - 1u)) {
        case 0: goto done26;
        case 1: goto done25;
        default: goto done27;
    }
done27:;
    value8 = load<F32>(arg1, 972);
    goto done24;
done26:;
    value8 = load<F32>(arg1, 972);
    value12 = (value17 * 0.5f) - (value8 * 0.5f);
    goto done24;
done25:;
    value8 = load<F32>(arg1, 972);
    value12 = value17 - value8;
done24:;
    value16 = value9 + 0.0f;
    real1 = value16;
    value9 = load<F32>(arg1, 968);
    real2 = value9;
    value18 = load<F32>(arg1, 952);
    real3 = value18;
    if (value11 > (real1 + (U32(value9 < value18) ? real2 : real3))) goto done28;
    if (value16 > value21) goto done28;
    value11 = value12 + value14;
    real1 = value11;
    value14 = load<F32>(arg1, 956);
    real3 = value14;
    if (value10 > (real1 + (U32(value8 < value14) ? value8 : real3))) goto done28;
    if (value11 > value19) goto done28;
    value8 = load<F32>(arg2, 20);
    value19 = load<F32>(arg2, 4);
    value9 = value19 * 0.0f;
    value10 = load<F32>(arg2, 12);
    value14 = value8 + (value9 + (value12 * value10));
    store<F32>(arg2, 20, value14);
    value21 = value8 * 0.0f;
    value8 = value21 + (value9 + value10);
    store<F32>(arg2, 12, value8);
    value16 = load<F32>(arg2, 16);
    value18 = value16 * 0.0f;
    value20 = load<F32>(arg2, 0);
    value25 = value20 * 0.0f;
    value11 = load<F32>(arg2, 8);
    value9 = value18 + (value25 + value11);
    store<F32>(arg2, 8, value9);
    value10 = value21 + (value19 + (value10 * 0.0f));
    store<F32>(arg2, 4, value10);
    value19 = value16 + (value25 + (value12 * value11));
    store<F32>(arg2, 16, value19);
    value11 = value18 + (value20 + (value11 * 0.0f));
    store<F32>(arg2, 0, value11);
    store<U64>(frame, 144, load<U64>(arg2, 16));
    store<U64>(frame, 136, load<U64>(arg2, 8));
    store<U64>(frame, 128, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value21 = value14 + ((value10 * 10.0f) + (value8 * 10.0f));
    value14 = value14 * 0.0f;
    value16 = value14 + (value10 + (value8 * 0.0f));
    value18 = value16 * 0.0f;
    value8 = value14 + ((value10 * 0.0f) + value8);
    value10 = value8 * 0.0f;
    store<F32>(arg2, 20, (value21 + (value18 + value10)));
    value14 = value21 * 0.0f;
    store<F32>(arg2, 12, (value14 + (value18 + (value8 * 10.0f))));
    store<F32>(arg2, 4, (value14 + ((value16 * 10.0f) + value10)));
    value8 = value19 + ((value11 * 10.0f) + (value9 * 10.0f));
    value10 = value19 * 0.0f;
    value14 = value10 + (value11 + (value9 * 0.0f));
    value19 = value14 * 0.0f;
    value9 = value10 + ((value11 * 0.0f) + value9);
    value10 = value9 * 0.0f;
    store<F32>(arg2, 16, (value8 + (value19 + value10)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + (value19 + (value9 * 10.0f))));
    store<F32>(arg2, 0, (value8 + ((value14 * 10.0f) + value10)));
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 634, 255u);
    store<U16>(frame, 632, 65535u);
    store<U16>(frame, 8, 65535u);
    setfillcolor(arg2, (frame + 8u));
    recordwriters986(arg2, 0u);
    store<U64>(arg2, 16, load<U64>(frame, 144));
    store<U64>(arg2, 8, load<U64>(frame, 136));
    store<U64>(arg2, 0, load<U64>(frame, 128));
    store<U8>(arg2, 48, 1u);
    value14 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value14 + ((value8 * -0.0f) - (value9 * value12))));
    value19 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value19 + ((value10 * -0.0f) - (value11 * value12))));
    value12 = value14 * 0.0f;
    store<F32>(arg2, 12, (value12 + (value9 + (value8 * 0.0f))));
    value14 = value19 * 0.0f;
    store<F32>(arg2, 8, (value14 + (value11 + (value10 * 0.0f))));
    store<F32>(arg2, 4, (value12 + (value8 + (value9 * 0.0f))));
    store<F32>(arg2, 0, (value14 + (value10 + (value11 * 0.0f))));
    value3 = load<U32>(arg1, 924);
    value9 = load<F32>(arg1, 968);
done28:;
    value12 = value9 + 0.0f;
    switch ((value3 - 1u)) {
        case 0: goto done31;
        case 1: goto done30;
        default: goto done32;
    }
done32:;
    value9 = load<F32>(arg1, 1012);
    real0 = 0.0f;
    goto done29;
done31:;
    value9 = load<F32>(arg1, 1012);
    real0 = (value17 * 0.5f) - (value9 * 0.5f);
    goto done29;
done30:;
    value9 = load<F32>(arg1, 1012);
    real0 = value17 - value9;
done29:;
    value8 = real0;
    value10 = load<F32>(frame, 204);
    real0 = value10;
    value11 = value12 + load<F32>(frame, 220);
    real1 = value11;
    value17 = load<F32>(arg1, 1008);
    real2 = value17;
    value14 = load<F32>(arg1, 992);
    real3 = value14;
    if (real0 > (real1 + (U32(value14 > value17) ? real2 : real3))) goto done33;
    if ((value10 + load<F32>(frame, 212)) < value11) goto done33;
    value10 = load<F32>(frame, 208);
    real0 = value10;
    value11 = value8 + load<F32>(frame, 224);
    real1 = value11;
    value17 = load<F32>(arg1, 996);
    real3 = value17;
    if (real0 > (real1 + (U32(value9 < value17) ? value9 : real3))) goto done33;
    if ((value10 + load<F32>(frame, 216)) < value11) goto done33;
    value3 = load<U32>(frame, 200);
    store<U8>(value3, 48, 1u);
    value14 = load<F32>(value3, 20);
    value19 = value14 * 0.0f;
    value9 = load<F32>(value3, 4);
    value10 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value19 + ((value9 * 0.0f) + value10)));
    value21 = load<F32>(value3, 16);
    value16 = value21 * 0.0f;
    value11 = load<F32>(value3, 0);
    value17 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value16 + ((value11 * 0.0f) + value17)));
    store<F32>(value3, 20, (value14 + ((value9 * value12) + (value8 * value10))));
    store<F32>(value3, 16, (value21 + ((value11 * value12) + (value8 * value17))));
    store<F32>(value3, 4, (value19 + (value9 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value16 + (value11 + (value17 * 0.0f))));
    arg1 = arg1 + 872u;
    strings2120(arg1);
    store<U64>(frame, 144, load<U64>(value3, 16));
    store<U64>(frame, 136, load<U64>(value3, 8));
    store<U64>(frame, 128, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value9 = load<F32>(value3, 16);
    value10 = value9 * 0.0f;
    value11 = load<F32>(value3, 0);
    value17 = load<F32>(value3, 8);
    value14 = value17 * 0.0f;
    store<F32>(value3, 0, (value10 + (value11 + value14)));
    real1 = value10;
    value10 = value11 * 0.0f;
    store<F32>(value3, 8, (real1 + (value17 + value10)));
    store<F32>(value3, 16, (value9 + (value10 + value14)));
    value9 = load<F32>(value3, 20);
    value10 = value9 * 0.0f;
    value11 = load<F32>(value3, 4);
    value17 = load<F32>(value3, 12);
    value14 = value17 * 0.0f;
    store<F32>(value3, 4, (value10 + (value11 + value14)));
    real1 = value10;
    value10 = value11 * 0.0f;
    store<F32>(value3, 12, (real1 + (value17 + value10)));
    store<F32>(value3, 20, (value9 + (value10 + value14)));
    paths401(arg1, value3);
    store<U64>(value3, 16, load<U64>(frame, 144));
    store<U64>(value3, 8, load<U64>(frame, 136));
    store<U64>(value3, 0, load<U64>(frame, 128));
    store<U8>(value3, 48, 1u);
    value17 = load<F32>(value3, 20);
    value9 = load<F32>(value3, 4);
    value11 = -value12;
    value12 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value17 + ((value9 * value11) - (value12 * value8))));
    value14 = load<F32>(value3, 16);
    value10 = load<F32>(value3, 0);
    real2 = value10 * value11;
    value11 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value14 + (real2 - (value11 * value8))));
    value8 = value17 * 0.0f;
    store<F32>(value3, 12, (value8 + (value12 + (value9 * 0.0f))));
    value17 = value14 * 0.0f;
    store<F32>(value3, 8, (value17 + (value11 + (value10 * 0.0f))));
    store<F32>(value3, 4, (value8 + (value9 + (value12 * 0.0f))));
    store<F32>(value3, 0, (value17 + (value10 + (value11 * 0.0f))));
done33:;
    store<U64>(arg2, 0, load<U64>(frame, 608));
    store<U64>(arg2, 16, load<U64>(frame, 624));
    store<U64>(arg2, 8, load<U64>(frame, 616));
    arg1 = load<U32>(frame, 40);
    store<U8>(arg1, 48, 1u);
    value10 = load<F32>(arg1, 16);
    value8 = load<F32>(arg1, 0);
    value11 = -value13;
    value12 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value10 + ((value8 * value11) - (value12 * value15))));
    value17 = load<F32>(arg1, 20);
    value14 = value17 * 0.0f;
    value9 = load<F32>(arg1, 4);
    value13 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value14 + ((value9 * 0.0f) + value13)));
    value10 = value10 * 0.0f;
    store<F32>(arg1, 8, (value10 + (value12 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value10 + (value8 + (value12 * 0.0f))));
    store<F32>(arg1, 20, (value17 + ((value9 * value11) - (value13 * value15))));
    store<F32>(arg1, 4, (value14 + (value9 + (value13 * 0.0f))));
done16:;
    store<U64>(arg2, 0, load<U64>(frame, 104));
    store<U64>(arg2, 16, load<U64>(frame, 120));
    store<U64>(arg2, 8, load<U64>(frame, 112));
    store<U8>(arg2, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 96));
    store<U64>(value4, 8, load<U64>(frame, 88));
    store<U64>(value4, 0, load<U64>(frame, 80));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 640);
}

// 原函式 1495
void owners1495(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0;
    U64 value14 = 0;
    frame = clientmem::pushframe(1424);
    store<U32>(frame, 8, load<U32>(arg2, 8));
    value4 = recordwriters367((frame + 16u), (arg2 + 16u));
    store<U32>(value4, 0, 4428252u);
    store<U16>(frame, 644, U32(load<U16>(arg2, 644)));
    store<U32>(frame, 651, load<U32>(arg2, 651));
    store<U32>(frame, 648, load<U32>(arg2, 648));
    store<U8>(frame, 676, U32(load<U8>(arg2, 676)));
    store<U64>(frame, 668, load<U64>(arg2, 668));
    store<U64>(frame, 660, load<U64>(arg2, 660));
    store<U32>(frame, 688, load<U32>(arg2, 688));
    store<U64>(frame, 680, load<U64>(arg2, 680));
    store<U64>(arg2, 680, 0ull);
    store<U32>(arg2, 688, 0u);
    store<U64>(frame, 700, load<U64>(arg2, 700));
    store<U64>(frame, 692, load<U64>(arg2, 692));
    store<U32>(frame, 720, load<U32>(frame, 8));
    arg2 = recordwriters367((frame + 728u), value4);
    store<U32>(arg2, 0, 4428252u);
    value7 = frame + 1356u;
    store<U16>(value7, 0, U32(load<U16>(frame, 644)));
    value8 = frame + 1360u;
    store<U32>(value8, 0, load<U32>(frame, 648));
    value9 = frame + 1363u;
    store<U32>(value9, 0, load<U32>(frame, 651));
    value10 = frame + 1372u;
    store<U64>(value10, 0, load<U64>(frame, 660));
    value11 = frame + 1380u;
    store<U64>(value11, 0, load<U64>(frame, 668));
    value12 = frame + 1388u;
    store<U8>(value12, 0, U32(load<U8>(frame, 676)));
    value14 = load<U64>(frame, 680);
    store<U64>(frame, 680, 0ull);
    value5 = frame + 1392u;
    store<U64>(value5, 0, value14);
    value3 = load<U32>(frame, 688);
    store<U32>(frame, 688, 0u);
    value6 = frame + 1400u;
    store<U32>(value6, 0, value3);
    value3 = frame + 1412u;
    store<U64>(value3, 0, load<U64>(frame, 700));
    value13 = frame + 1404u;
    store<U64>(value13, 0, load<U64>(frame, 692));
    store<U32>(arg1, 16, load<U32>(frame, 720));
    store<U32>((recordwriters367((arg1 + 24u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 652, U32(load<U16>(value7, 0)));
    store<U32>(arg1, 659, load<U32>(value9, 0));
    store<U32>(arg1, 656, load<U32>(value8, 0));
    store<U8>(arg1, 684, U32(load<U8>(value12, 0)));
    store<U64>(arg1, 676, load<U64>(value11, 0));
    store<U64>(arg1, 668, load<U64>(value10, 0));
    store<U32>(arg1, 696, load<U32>(value6, 0));
    store<U64>(arg1, 688, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value6, 0, 0u);
    store<U64>(arg1, 708, load<U64>(value3, 0));
    store<U64>(arg1, 700, load<U64>(value13, 0));
    word0 = owners370(arg2);
    textview{frame, 680}.release();
    word0 = owners370(value4);
    clientmem::popframe(frame, 1424);
}

// 原函式 1499
void owners1499(U32 input) {
    U32 word0;
    textview{input, 676}.release();
    word0 = owners370((input + 24u));
}

// 原函式 1501
void owners1501(U32 input) {
    U32 value1 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 value7 = 0, value9 = 0, value10 = 0, word0;
    U32 allocatedblock3;
    F64 time_ms;
    F64 time_ms2;
    if (!load<U8>(6303256u, 0)) goto done6;
    time_ms = clockms();
    if (!(time_ms < load<F64>(6303248u, 0))) {
        if (!load<U8>(6303256u, 0)) goto done6;
        store<U8>(6303256u, 0, 0u);
    done6:;
        worldactive2 = load<U8>(clientmem::worldactive, 0);
        if (!worldactive2) goto done7;
        if (!load<U32>(5440920u, 0)) goto done7;
        word0 = load<U32>(5440928u, 0);
        value3 = load<U32>(word0, 0);
        if (!value3) goto done7;
        word0 = U32(load<U8>(value3, 164)) & 2u;
        goto done4;
    done7:;
        if (!input) goto done2;
        if (!(worldactive2 ^ 1u)) goto done3;
        goto done2;
    }
    word0 = load<U8>(6303240u, 0);
done4:;
    if (U32((word0 & 255u) != 0u) == input) goto done2;
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
done3:;
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    allocatedblock2 = allocblock(64u);
    store<U32>(allocatedblock, 24, allocatedblock2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(allocatedblock2, 1, input);
    store<U8>(allocatedblock2, 0, 93u);
    store<U64>(allocatedblock, 12, 8589934593ull);
    value9 = load<U32>(5441764u, 0);
    store<U32>(5441764u, 0, (value9 + 1u));
    value1 = load<U32>(5441756u, 0);
    word0 = value1;
    value10 = load<U32>(5441752u, 0);
    value6 = value10 + 1u;
    if (word0 < value6) {
        value1 = value1 ? (value1 << 1) : 4u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value6);
        value7 = load<U32>(5441760u, 0);
        allocatedblock3 = allocblock((value3 << 4));
        if (load<U32>(5441752u, 0)) {
            do {
                value1 = value4 << 4;
                value5 = allocatedblock3 + value1;
                value1 = value1 + value7;
                store<U32>(value5, 0, load<U32>(value1, 0));
                store<U32>(value5, 4, load<U32>(value1, 4));
                store<U32>(value5, 8, load<U32>(value1, 8));
                store<U64>(value1, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(value1, 12)));
                indirect534(value1);
                ++value4;
                word0 = value4;
            } while (word0 < load<U32>(5441752u, 0));
        }
        freeblock(value7);
        store<U32>(5441760u, 0, allocatedblock3);
        store<U32>(5441756u, 0, value3);
    }
    value1 = load<U32>(5441760u, 0) + (value10 << 4);
    store<U32>(value1, 4, (allocatedblock + 12u));
    store<U32>(value1, 0, value9);
    store<U8>(value1, 12, 1u);
    store<U32>(value1, 8, allocatedblock);
    store<U32>(5441752u, 0, value6);
    time_ms2 = clockms();
    store<U8>(6303240u, 0, input);
    store<U8>(6303256u, 0, 1u);
    store<F64>(6303248u, 0, (time_ms2 + 1000.0));
done2:;
}

// 原函式 1507
void owners1507(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    value6 = load<U32>(arg3, 0);
    value5 = load<U8>(value6, 7);
    if (value5) {
        value4 = U32(load<U8>(value6, 6));
        goto done2;
    }
    word1 = (value6 + (load<U32>(arg3, 4) << 2)) + 25160u;
    value6 = load<U32>(word1, 0);
    store<U32>(arg3, 0, value6);
    value5 = load<U8>(value6, 7);
    if (!value5) {
        do {
            word0 = (value6 + (U32(load<U8>(value6, 6)) << 2)) + 25160u;
            value6 = load<U32>(word0, 0);
            value5 = load<U8>(value6, 7);
            word0 = value5;
        } while (!word0);
        store<U32>(arg3, 0, value6);
    }
    value4 = load<U8>(value6, 6);
    store<U32>(arg3, 4, value4);
done2:;
    value4 = value4 & 255u;
    if (value4 != value5) goto done6;
    if (value4 <= 2u) {
        value4 = value5 << 1;
        value4 = U32(value4 < 3u) ? value4 : 3u;
        value6 = newblock(((value4 * 8384u) | 8u));
        store<U8>(value6, 7, value4);
        value5 = 0u;
        store<U8>(value6, 6, 0u);
        store<U16>(value6, 4, 0u);
        store<U32>(value6, 0, value6);
        store<U32>(arg3, 0, value6);
        value12 = load<U32>(arg2, 0);
        value9 = load<U8>(value12, 6);
        if (value9) {
            value5 = value12 + 8u;
            value10 = value5 + (value9 * 8384u);
            value4 = value6 + 8u;
            do {
                store<U8>(value4, 0, U32(load<U8>(value5, 0)));
                store<U8>(value4, 8, U32(load<U8>(value5, 8)));
                word0 = buffers550((value4 + 24u), (value5 + 24u));
                value4 = value4 + 8384u;
                value5 = value5 + 8384u;
                word0 = value5;
            } while (word0 != value10);
            value5 = U32(load<U8>(value6, 6));
        }
        actions893(value12, value5, value9);
        if (load<U8>(value6, 7)) {
            value4 = U32(load<U8>(value12, 6));
            goto done10;
        }
        value10 = value12 + 25160u;
        value5 = value10;
        word0 = value5;
        value9 = value6 + 25160u;
        value4 = value9;
        word0 = value4;
        value13 = load<U8>(value6, 6);
        value14 = value13 + 1u;
        value11 = value14 & 3u;
        if (value11) {
            value5 = value10;
            value4 = value9;
            do {
                value7 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value7);
                value5 = value5 + 4u;
                value4 = value4 + 4u;
                ++value8;
                word0 = value8;
            } while (word0 != value11);
        }
        value8 = 0u;
        if (value13 >= 3u) {
            value11 = value9 + (value14 << 2);
            do {
                value7 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value7);
                value7 = load<U32>(value4, 4);
                store<U32>(value4, 4, load<U32>(value5, 4));
                store<U32>(value5, 4, value7);
                value7 = load<U32>(value4, 8);
                store<U32>(value4, 8, load<U32>(value5, 8));
                store<U32>(value5, 8, value7);
                value7 = load<U32>(value4, 12);
                store<U32>(value4, 12, load<U32>(value5, 12));
                store<U32>(value5, 12, value7);
                value5 = value5 + 16u;
                value4 = value4 + 16u;
                word0 = value4;
            } while (word0 != value11);
        }
        do {
            value5 = value8;
            value4 = value5 << 2;
            store<U32>((load<U32>((value9 + value4), 0u)), 0u, value6);
            store<U32>((load<U32>((value4 + value10), 0u)), 0u, value12);
            value8 = value5 + 1u;
        } while (value5 < U32(load<U8>(value6, 6)));
        value4 = load<U8>(value12, 6);
        if (value5 >= value4) goto done10;
        do {
            value4 = value8 << 2;
            word0 = value9 + value4;
            value4 = load<U32>((value4 + value10), 0u);
            store<U32>(word0, 0, value4);
            store<U32>(value4, 0, value6);
            store<U8>(value4, 4, value8);
            value4 = load<U8>(value12, 6);
            value5 = U32(value8 < value4);
            ++value8;
        } while (value5);
    done10:;
        value5 = U32(load<U8>(value6, 6));
        store<U8>(value6, 6, value4);
        store<U8>(value12, 6, value5);
        value4 = load<U32>(arg2, 0);
        recordreaders1055(value4);
        freeblock(value4);
        store<U32>(arg2, 4, value6);
        store<U32>(arg2, 0, value6);
        goto done6;
    }
    owners2260(arg2, arg3);
    value6 = load<U32>(arg3, 0);
done6:;
    value8 = load<U32>(arg3, 4);
    word0 = value8;
    value4 = load<U8>(value6, 6);
    if (word0 < value4) {
        value9 = value6 + 8u;
        value5 = value9 + (value4 * 8384u);
        value4 = value5 - 8384u;
        store<U8>(value5, 0, U32(load<U8>(value4, 0)));
        store<U8>(value5, 8, U32(load<U8>(value4, 8)));
        word0 = buffers550((value5 + 24u), (value5 - 8360u));
        value4 = load<U8>(value6, 6);
        value5 = value4 - 1u;
        if (value8 < value5) {
            do {
                value7 = value9 + (value5 * 8384u);
                word0 = indirect384((value7 + 7048u));
                word0 = indirect384((value7 + 6048u));
                word0 = indirect384((value7 + 5048u));
                word0 = indirect384((value7 + 4048u));
                word0 = indirect384((value7 + 3048u));
                word0 = indirect384((value7 + 2048u));
                word0 = indirect384((value7 + 1048u));
                word0 = indirect384((value7 + 48u));
                value10 = (value4 * 8384u) + value9;
                value4 = value10 - 16768u;
                store<U8>(value7, 0, U32(load<U8>(value4, 0)));
                store<U8>(value7, 8, U32(load<U8>(value4, 8)));
                word0 = buffers550((value7 + 24u), (value10 - 16744u));
                value4 = value5;
                value5 = value4 - 1u;
                word0 = value5;
            } while (word0 > value8);
        }
        value4 = value9 + (value8 * 8384u);
        word0 = indirect384((value4 + 7048u));
        word0 = indirect384((value4 + 6048u));
        word0 = indirect384((value4 + 5048u));
        word0 = indirect384((value4 + 4048u));
        word0 = indirect384((value4 + 3048u));
        word0 = indirect384((value4 + 2048u));
        word0 = indirect384((value4 + 1048u));
        word0 = indirect384((value4 + 48u));
    }
    value4 = value6 + (value8 * 8384u);
    store<U8>(value4, 8, U32(load<U8>(arg4, 0)));
    store<U8>(value4, 16, U32(load<U8>(arg4, 8)));
    word0 = buffers550((value4 + 32u), (arg4 + 24u));
    arg4 = U32(load<U8>(value6, 6)) + 1u;
    store<U8>(value6, 6, arg4);
    if (load<U8>(value6, 7)) goto done21;
    value7 = value8 + 1u;
    word0 = value7;
    value4 = arg4 & 255u;
    if (U32(word0 >= value4) | U32(S32(value4) <= S32(value7))) goto done21;
    value11 = value6 + 25160u;
    value9 = (value4 - value8) - 2u;
    value10 = ((value8 ^ 4294967295u) + value4) & 3u;
    if (!value10) {
        value5 = value4;
        goto done22;
    }
    value8 = 0u;
    do {
        value5 = value4 - 1u;
        arg4 = load<U32>((value11 + (value5 << 2)), 0u);
        store<U32>((value11 + (value4 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value4);
        value4 = value5;
        ++value8;
        word0 = value8;
    } while (word0 != value10);
done22:;
    if (value9 < 3u) goto done21;
    do {
        value10 = value5 - 1u;
        value4 = value11 + (value10 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>((value11 + (value5 << 2)), 0u, arg4);
        store<U8>(arg4, 4, value5);
        word0 = value4;
        value9 = value5 - 2u;
        value4 = value11 + (value9 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value10);
        word0 = value4;
        value10 = value5 - 3u;
        value4 = value11 + (value10 << 2);
        arg4 = load<U32>(value4, 0);
        store<U32>(word0, 0, arg4);
        store<U8>(arg4, 4, value9);
        value5 = value5 - 4u;
        arg4 = load<U32>((value11 + (value5 << 2)), 0u);
        store<U32>(value4, 0, arg4);
        store<U8>(arg4, 4, value10);
    } while (S32(value5) > S32(value7));
done21:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U64>(arg1, 0, load<U64>(arg3, 0));
}

// 原函式 1517
U32 owners1517(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    U64 value3 = 0;
    word0 = 0u;
    if (!arg1) goto done3;
    value3 = U64(arg1) * U64(arg2);
    value2 = U32(value3);
    word0 = value2;
    if ((arg1 | arg2) < 65536u) goto done3;
    word0 = (U32((value3 >> (32ull & 63)))) ? 4294967295u : value2;
done3:;
    value2 = word0;
    arg1 = allocblock(word0);
    if (!arg1) goto done2;
    if (!(U32(load<U8>((arg1 - 4u), 0u)) & 3u)) goto done2;
    word0 = fillmemory(arg1, 0u, value2);
done2:;
    return arg1;
}

// 原函式 1520
void owners1520(U32 input) {
    freeblock(browserhooks967(input));
}

// 原函式 1524
void owners1524(U32 input) {
    if (input) {
        owners1524(load<U32>(input, 0));
        owners1524(load<U32>(input, 4));
        store<U32>(input, 32, 0u);
        freeblock(load<U32>(input, 40));
        freeblock(input);
    }
}

// 原函式 1534
void owners1534(U32 arg1, U32 arg2) {
    textview{arg2}.release();
}

// 原函式 1535
void owners1535() {
    store<U8>(4663825u, 0, 0u);
    store<U8>(4655592u, 0, 0u);
    if (load<U8>(6245296u, 0)) {
        store<U8>(6245296u, 0, 0u);
    }
    if (load<U8>(4655652u, 0)) {
        textview{4655640u}.release();
        textview{4655628u}.release();
        textview{4655616u}.release();
        textview{4655604u}.release();
        store<U8>(4655652u, 0, 0u);
    }
    recordwriters839();
}

// 原函式 1538
void owners1538(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, frame = 0;
    U32 value14 = 0, value15 = 0, word0, word1, word2, word3;
    U64 value16 = 0, value17 = 0;
    F32 value18 = 0, real0;
    F32 magnitude;
    F64 value20 = 0, decimal0;
    F64 magnitude2;
    frame = clientmem::pushframe(32);
    value6 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value4 = load<U32>(arg1, 8);
        value3 = value4 + 1u;
        store<U32>(arg1, 8, value3);
        value2 = value4 + 2u;
        word0 = value2;
        if (word0 > value5) goto done3;
        store<U32>(arg1, 8, value2);
        value3 = load<S8>((value3 + value6), 0u);
        value9 = value3 & 127u;
        if (S32(value3) >= 0) goto done4;
        if (value2 == value5) goto done4;
        value3 = 0u;
        value4 = value4 + 3u;
        if (value4 <= value5) goto done6;
        value4 = value2;
        goto done5;
    }
    value4 = load<U32>(arg1, 8);
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value5) goto done3;
    store<U32>(arg1, 8, value2);
    value3 = load<S8>((value4 + value6), 0u);
    value9 = value3 & 127u;
    if (S32(value3) >= 0) goto done4;
    if (value2 == value5) goto done4;
    value3 = 0u;
    value8 = value4 + 2u;
    word1 = value8;
    if (value5 < word1) {
        value8 = value2;
        goto done8;
    }
    store<U32>(arg1, 8, value8);
    value3 = U32(load<U8>((value2 + value6), 0u));
done8:;
    value9 = ((value3 & 127u) << 7) | value9;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value5 == value8) goto done4;
    value3 = 0u;
    value4 = value8 + 1u;
    if (value5 < value4) {
        value4 = value8;
        goto done10;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value6 + value8), 0u));
done10:;
    value9 = ((value3 & 127u) << 14) | value9;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value4 == value5) goto done4;
    value8 = 0u;
    value3 = value4 + 1u;
    if (value5 < value3) {
        value3 = value4;
        goto done12;
    }
    store<U32>(arg1, 8, value3);
    value8 = U32(load<U8>((value4 + value6), 0u));
done12:;
    value9 = ((value8 & 127u) << 21) | value9;
    if (S32(S8(value8)) >= 0) goto done4;
    if (value3 == value5) goto done4;
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 >= word1) {
        store<U32>(arg1, 8, value2);
        word0 = U32(load<U8>((value3 + value6), 0u)) << 28;
        goto done14;
    }
    word0 = 0u;
done14:;
    value9 = word0 | value9;
    goto done4;
done6:;
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value6), 0u));
done5:;
    value9 = ((value3 & 127u) << 7) | value9;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value4 == value5) goto done4;
    value3 = 0u;
    value8 = value4 + 1u;
    word1 = value8;
    if (value5 < word1) {
        value8 = value4;
        goto done15;
    }
    store<U32>(arg1, 8, value8);
    value3 = U32(load<U8>((value4 + value6), 0u));
done15:;
    value9 = ((value3 & 127u) << 14) | value9;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value5 == value8) goto done4;
    value4 = 0u;
    value3 = value8 + 1u;
    if (value5 < value3) {
        value3 = value8;
        goto done17;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value6 + value8), 0u));
done17:;
    value9 = ((value4 & 127u) << 21) | value9;
    if (S32(S8(value4)) >= 0) goto done4;
    if (value3 == value5) goto done4;
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 >= word1) {
        store<U32>(arg1, 8, value2);
        word0 = U32(load<U8>((value3 + value6), 0u)) << 28;
        goto done19;
    }
    word0 = 0u;
done19:;
    value9 = word0 | value9;
done4:;
    if (!value9) goto done3;
    value4 = load<U32>(arg2, 0);
    if (value9 > value4) {
        value3 = load<U32>(arg2, 4);
        do {
            value8 = value4 + 1u;
            if (value3 > value4) {
                value2 = load<U32>(arg2, 8);
                goto done23;
            }
            value2 = value3 ? (value3 << 1) : 4u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 <= value4);
            value5 = load<U32>(arg2, 8);
            value2 = allocblock((value3 << 4));
            copydest = copymemory(value2, value5, (value4 << 4));
            freeblock(value5);
            store<U32>(arg2, 8, copydest);
            store<U32>(arg2, 4, value3);
        done23:;
            value2 = value2 + (value4 << 4);
            store<U8>(value2, 8, 0u);
            store<U8>(value2, 0, 0u);
            store<U32>(arg2, 0, value8);
            value4 = value8;
            word0 = value4;
        } while (word0 != value9);
        goto done20;
    }
    if (value4 <= value9) goto done20;
    store<U32>(arg2, 0, value9);
done20:;
    value8 = 0u;
repeat26:;
    value14 = load<U32>(arg2, 8) + (value8 << 4);
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value15 = load<U32>(arg1, 8);
        value3 = value15 + 1u;
        store<U32>(arg1, 8, value3);
        value2 = value15 + 2u;
        word1 = value2;
        if (value6 < word1) {
            value2 = value3;
            goto done28;
        }
        store<U32>(arg1, 8, value2);
        value3 = load<S8>((value3 + value7), 0u);
        value4 = value3 & 127u;
        if (S32(value3) >= 0) goto done29;
        if (value2 == value6) goto done29;
        value5 = 0u;
        value3 = value15 + 3u;
        if (value3 <= value6) goto done31;
        value3 = value2;
        goto done30;
    }
    value3 = load<U32>(arg1, 8);
    value2 = value3 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value3;
        goto done28;
    }
    store<U32>(arg1, 8, value2);
    value5 = load<S8>((value3 + value7), 0u);
    value4 = value5 & 127u;
    if (S32(value5) >= 0) goto done29;
    if (value2 == value6) goto done29;
    value5 = 0u;
    value3 = value3 + 2u;
    if (value6 < value3) {
        value3 = value2;
        goto done35;
    }
    store<U32>(arg1, 8, value3);
    value5 = U32(load<U8>((value2 + value7), 0u));
done35:;
    value4 = ((value5 & 127u) << 7) | value4;
    if (S32(S8(value5)) >= 0) {
        value2 = value3;
        goto done29;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done29;
    }
    value5 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value3;
        goto done39;
    }
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done39:;
    value4 = ((value5 & 127u) << 14) | value4;
    if (S32(S8(value5)) >= 0) goto done29;
    if (value2 == value6) goto done29;
    value5 = 0u;
    value3 = value2 + 1u;
    if (value6 < value3) {
        value3 = value2;
        goto done41;
    }
    store<U32>(arg1, 8, value3);
    value5 = U32(load<U8>((value2 + value7), 0u));
done41:;
    value4 = ((value5 & 127u) << 21) | value4;
    if (S32(S8(value5)) >= 0) {
        value2 = value3;
        goto done29;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done29;
    }
    value2 = value3 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value3;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value4 = (U32(load<U8>((value3 + value7), 0u)) << 28) | value4;
    goto done29;
done31:;
    store<U32>(arg1, 8, value3);
    value5 = U32(load<U8>((value2 + value7), 0u));
done30:;
    value4 = ((value5 & 127u) << 7) | value4;
    if (S32(S8(value5)) >= 0) {
        value2 = value3;
        goto done29;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done29;
    }
    value5 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value3;
        goto done48;
    }
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done48:;
    value4 = ((value5 & 127u) << 14) | value4;
    if (S32(S8(value5)) >= 0) goto done29;
    if (value2 == value6) goto done29;
    value5 = 0u;
    value3 = value2 + 1u;
    if (value6 < value3) {
        value3 = value2;
        goto done50;
    }
    store<U32>(arg1, 8, value3);
    value5 = U32(load<U8>((value2 + value7), 0u));
done50:;
    value4 = ((value5 & 127u) << 21) | value4;
    if (S32(S8(value5)) >= 0) {
        value2 = value3;
        goto done29;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done29;
    }
    value5 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value3;
        goto done54;
    }
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u)) << 28;
done54:;
    value4 = value4 | value5;
done29:;
    value3 = 0u;
    if (value4 > 17u) {
        value5 = 0u;
        goto done27;
    }
    value17 = 0ull;
    value16 = 0ull;
    value5 = 0u;
    switch (value4) {
        case 0: goto done28;
        case 1: goto done73;
        case 2: goto done72;
        case 3: goto done71;
        case 4: goto done70;
        case 5: goto done69;
        case 6: goto done68;
        case 7: goto done67;
        case 8: goto done66;
        case 9: goto done65;
        case 10: goto done64;
        case 11: goto done63;
        case 12: goto done62;
        case 13: goto done61;
        case 14: goto done60;
        case 15: goto done59;
        case 16: goto done58;
        case 17: goto done57;
        default: goto done27;
    }
done73:;
    value5 = 1u;
    value4 = value2 + 1u;
    if (value4 > value6) goto done27;
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
    goto done27;
done72:;
    value3 = recordwriters1234(arg1);
    value10 = value3 >> 8;
    value5 = 2u;
    goto done27;
done71:;
    value3 = recordwriters1234(arg1);
    value10 = value3 >> 8;
    value12 = value3 >> 16;
    value5 = 3u;
    goto done27;
done70:;
    value16 = recordwriters1283(arg1);
    value10 = U32((value16 >> (8ull & 63)));
    value12 = U32((value16 >> (16ull & 63)));
    value11 = U32((value16 >> (32ull & 63)));
    value3 = U32(value16);
    value5 = 4u;
    goto done27;
done69:;
    value5 = 5u;
    value4 = value2 + 1u;
    if (value4 > value6) goto done27;
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
    goto done27;
done68:;
    value5 = value2 + 1u;
    if (value5 > value6) goto done74;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done74;
    if (value5 == value6) goto done74;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done75;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done75:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done74;
    if (value2 == value6) goto done74;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done77;
    }
    store<U32>(arg1, 8, value4);
    value5 = U32(load<U8>((value2 + value7), 0u));
done77:;
    value3 = ((value5 & 127u) << 14) | value3;
    if (S32(S8(value5)) >= 0) goto done74;
    if (value4 == value6) goto done74;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value6) goto done74;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) goto done74;
    if (value2 == value6) goto done74;
    ++value2;
    word0 = value2;
    if (word0 > value6) goto done74;
    store<U32>(arg1, 8, value2);
done74:;
    value10 = value3 >> 8;
    value5 = 6u;
    goto done27;
done67:;
    value5 = value2 + 1u;
    if (value5 > value6) goto done79;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done79;
    if (value5 == value6) goto done79;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done80;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done80:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done79;
    if (value2 == value6) goto done79;
    value4 = 0u;
    value5 = value2 + 1u;
    if (value6 < value5) {
        value5 = value2;
        goto done82;
    }
    store<U32>(arg1, 8, value5);
    value4 = U32(load<U8>((value2 + value7), 0u));
done82:;
    value3 = ((value4 & 127u) << 14) | value3;
    if (S32(S8(value4)) >= 0) goto done79;
    if (value5 == value6) goto done79;
    value2 = 0u;
    value4 = value5 + 1u;
    if (value6 < value4) {
        value4 = value5;
        goto done84;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value5 + value7), 0u));
done84:;
    value3 = ((value2 & 127u) << 21) | value3;
    if (S32(S8(value2)) >= 0) goto done79;
    if (value4 == value6) goto done79;
    value2 = 0u;
    value5 = value4 + 1u;
    if (value6 >= value5) {
        store<U32>(arg1, 8, value5);
        word0 = U32(load<U8>((value4 + value7), 0u)) << 28;
        goto done86;
    }
    word0 = 0u;
done86:;
    value3 = word0 | value3;
done79:;
    value10 = value3 >> 8;
    value12 = value3 >> 16;
    value5 = 7u;
    goto done27;
done66:;
    do {
        value3 = 0u;
        value4 = value2 + 1u;
        if (value6 >= value4) {
            store<U32>(arg1, 8, value4);
            value3 = U32(load<U8>((value2 + value7), 0u));
            value2 = value4;
        }
        value16 = ((U64(value3) & 127ull) << (value17 & 63)) | value16;
        if (S32(S8(value3)) >= 0) goto done89;
        if (value17 > 56ull) goto done89;
        value17 = value17 + 7ull;
    } while (value2 != value6);
done89:;
    value11 = U32((value16 >> (32ull & 63)));
    value12 = U32((value16 >> (16ull & 63)));
    value10 = U32((value16 >> (8ull & 63)));
    value3 = U32(value16);
    value5 = 8u;
    goto done27;
done65:;
    value18 = 0.0f;
    value3 = value2 + 4u;
    if (value6 >= value3) {
        value18 = load<F32>((value2 + value7), 0u);
        store<U32>(arg1, 8, value3);
        magnitude = __builtin_fabsf(value18);
        word3 = magnitude >= __builtin_inff();
        word2 = magnitude < 1.1754944e-38f;
        real0 = word2 ? 0.0f : (U32(value18 == value18) ? (word3 ? 0.0f : value18) : 0.0f);
        goto done90;
    }
    real0 = 0.0f;
done90:;
    value3 = __builtin_bit_cast(U32, real0);
    value10 = value3 >> 8;
    value12 = value3 >> 16;
    value5 = 9u;
    goto done27;
done64:;
    value20 = 0.0;
    value3 = value2 + 8u;
    if (value6 >= value3) {
        value20 = load<F64>((value2 + value7), 0u);
        store<U32>(arg1, 8, value3);
        magnitude2 = __builtin_fabs(value20);
        word3 = magnitude2 >= __builtin_inf();
        word2 = magnitude2 < 2.2250738585072014e-308;
        decimal0 = word2 ? 0.0 : (U32(value20 == value20) ? (word3 ? 0.0 : value20) : 0.0);
        goto done91;
    }
    decimal0 = 0.0;
done91:;
    value16 = __builtin_bit_cast(U64, decimal0);
    value10 = U32((value16 >> (8ull & 63)));
    value12 = U32((value16 >> (16ull & 63)));
    value11 = U32((value16 >> (32ull & 63)));
    value3 = U32(value16);
    value5 = 10u;
    goto done27;
done63:;
    value3 = value2 + value7;
    if (value2 >= value6) {
        value12 = value3 >> 16;
        value10 = value3 >> 8;
        value5 = 11u;
        value11 = 0u;
        goto done27;
    }
    value10 = value6 + value7;
    value11 = value3;
    do {
        value5 = value2 + 1u;
        store<U32>(arg1, 8, value5);
        word0 = value5;
        if (!U32(load<U8>((value2 + value7), 0u))) goto done93;
        ++value11;
        value2 = value5;
        word0 = value2;
    } while (word0 != value6);
    value11 = value10;
    word0 = value6;
done93:;
    value2 = word0;
    value12 = value3 >> 16;
    value10 = value3 >> 8;
    value11 = value11 - value3;
    value5 = 11u;
    switch ((value4 - 12u)) {
        case 0: goto done62;
        case 1: goto done61;
        case 2: goto done60;
        case 3: goto done59;
        case 4: goto done58;
        case 5: goto done57;
        default: goto done27;
    }
done62:;
    recordwriters856((frame + 16u), arg1);
    value3 = load<U16>(frame, 16);
    value10 = value3 >> 8;
    value5 = 12u;
    goto done27;
done61:;
    value3 = 0u;
    value5 = value2 + 1u;
    if (value5 > value6) goto done95;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done95;
    if (value5 == value6) goto done95;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done96;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done96:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done95;
    if (value2 == value6) goto done95;
    value4 = value2 + 1u;
    if (value4 > value6) goto done95;
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done95;
    if (value4 == value6) goto done95;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value6) goto done95;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) goto done95;
    if (value2 == value6) goto done95;
    ++value2;
    word0 = value2;
    if (word0 > value6) goto done95;
    store<U32>(arg1, 8, value2);
done95:;
    value5 = 13u;
    goto done27;
done60:;
    value3 = 0u;
    value5 = value2 + 1u;
    if (value5 > value6) goto done98;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done98;
    if (value5 == value6) goto done98;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done99;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done99:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done98;
    if (value2 == value6) goto done98;
    value4 = value2 + 1u;
    if (value4 > value6) goto done98;
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done98;
    if (value4 == value6) goto done98;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value6) goto done98;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) goto done98;
    if (value2 == value6) goto done98;
    ++value2;
    word0 = value2;
    if (word0 > value6) goto done98;
    store<U32>(arg1, 8, value2);
done98:;
    value5 = 14u;
    goto done27;
done59:;
    recordwriters479((frame + 24u), arg1);
    value3 = load<U16>(frame, 24);
    value10 = value3 >> 8;
    value5 = 15u;
    goto done27;
done58:;
    value3 = 0u;
    value5 = value2 + 1u;
    if (value5 > value6) goto done101;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done101;
    if (value5 == value6) goto done101;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done102;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done102:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done101;
    if (value2 == value6) goto done101;
    value4 = value2 + 1u;
    if (value4 > value6) goto done101;
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done101;
    if (value4 == value6) goto done101;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value6) goto done101;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) goto done101;
    if (value2 == value6) goto done101;
    ++value2;
    word0 = value2;
    if (word0 > value6) goto done101;
    store<U32>(arg1, 8, value2);
done101:;
    value5 = 16u;
    goto done27;
done57:;
    value3 = 0u;
    value5 = value2 + 1u;
    if (value5 > value6) goto done104;
    store<U32>(arg1, 8, value5);
    value4 = load<S8>((value2 + value7), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) goto done104;
    if (value5 == value6) goto done104;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value5;
        goto done105;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value7), 0u));
done105:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done104;
    if (value2 == value6) goto done104;
    value4 = value2 + 1u;
    if (value4 > value6) goto done104;
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done104;
    if (value4 == value6) goto done104;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 > value6) goto done104;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) goto done104;
    if (value2 == value6) goto done104;
    ++value2;
    word0 = value2;
    if (word0 > value6) goto done104;
    store<U32>(arg1, 8, value2);
done104:;
    value5 = 17u;
    goto done27;
done28:;
    value5 = 0u;
    value3 = 0u;
    if ((value2 + 1u) > value6) goto done27;
    value2 = U32(load<U8>((value2 + value7), 0u));
    store<U32>(arg1, 12, 1u);
    value3 = value2 & 1u;
done27:;
    store<U8>(value14, 8, value5);
    store<U32>(value14, 4, value11);
    store<U32>(value14, 0, (((value3 & 255u) | ((value10 & 255u) << 8)) | (value12 << 16)));
    store<U32>(value14, 9, load<U32>(frame, 9));
    store<U32>(value14, 12, load<U32>(frame, 12));
    ++value8;
    word0 = value8;
    if (word0 != value9) goto repeat26;
    goto done2;
done3:;
    store<U32>(arg2, 0, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1540
U32 owners1540(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    value3 = load<U32>(input, 108);
    if (value3) {
        word0 = value3;
        goto done2;
    }
    value4 = load<U32>(input, 0);
    value2 = load<U32>((value4 + 1204u), 0u);
    if (value2) {
        value3 = 1u;
        value5 = load<U32>((value4 + 1212u), 0u);
        value6 = load<U32>(value5, 0);
        if (S32(value2) <= 1) {
            store<U32>(value4, 1204, (value2 - 1u));
            goto done3;
        }
        value1 = (value5 + (value2 << 2)) - 4u;
        store<U32>(value5, 0, load<U32>(value1, 0));
        store<U32>(value1, 0, value6);
        word0 = value4;
        value9 = value2 - 1u;
        if (value9 >= 2u) {
            value1 = value5 + 4u;
            value3 = load<U32>(value5, 4);
            if (value9 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value4 = load<U32>(value5, 8);
            value7 = value3 < value4;
            value1 = value7 ? (value5 + 8u) : value1;
            value3 = value7 ? value4 : value3;
            word1 = value7 ? 2u : 1u;
        done7:;
            value8 = word1;
            value4 = load<U32>(value5, 0);
            word1 = value4;
            if (word1 <= value3) {
                value10 = (value2 - 3u) >> 1;
                value2 = value5;
                do {
                    value7 = value1;
                    store<U32>(value2, 0, value3);
                    if (S32(value8) > S32(value10)) goto done10;
                    value2 = value8 << 1;
                    value8 = value2 | 1u;
                    value1 = value5 + (value8 << 2);
                    value3 = load<U32>(value1, 0);
                    value11 = value2 + 2u;
                    word2 = value11;
                    if (S32(value9) > S32(word2)) {
                        value12 = load<U32>(value1, 4);
                        value2 = value3 < value12;
                        value1 = value2 ? (value1 + 4u) : value1;
                        value8 = value2 ? value11 : value8;
                        value3 = value2 ? value12 : value3;
                    }
                    value2 = value7;
                } while (value3 >= value4);
            done10:;
                store<U32>(value7, 0, value4);
            }
            word1 = value9;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 1204, word1);
        goto done3;
    }
    value1 = load<U32>(value4, 1188);
    if (value1 <= 127u) {
        word0 = load<U32>((value4 + 1200u), 0u);
        word0 = (word0 + ((load<U32>((value4 + 1192u), 0u)) << 2)) - 4u;
        value2 = load<U32>(word0, 0);
        store<U32>(value4, 1188, (value1 + 1u));
        value6 = value2 + (value1 * 28u);
        goto done3;
    }
    value6 = allocblock(3584u);
    value1 = load<U32>((value4 + 1196u), 0u);
    word0 = value1;
    value7 = load<U32>((value4 + 1192u), 0u);
    value3 = value7 + 1u;
    word1 = value3;
    if (word0 >= word1) {
        value1 = load<U32>((value4 + 1200u), 0u);
        goto done13;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value9 = value4 + 1200u;
    value5 = load<U32>(value9, 0);
    value1 = allocblock((value2 << 2));
    value8 = copymemory(value1, value5, (value7 << 2));
    freeblock(value5);
    store<U32>(value9, 0, value8);
    store<U32>(value4, 1196, value2);
done13:;
    store<U32>((value1 + (value7 << 2)), 0u, value6);
    store<U32>(value4, 1188, 1u);
    store<U32>(value4, 1192, value3);
done3:;
    store<U32>(input, 108, value6);
    store<U32>(value6, 8, 0u);
    store<U32>(value6, 0, input);
    value7 = load<U32>(input, 0);
    value1 = load<U32>(value7, 1344);
    store<U32>(value6, 24, 0u);
    value2 = value6 + 12u;
    store<U32>(value6, 20, value2);
    store<U32>(value6, 16, value2);
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value1);
    store<U8>(input, 60, (U32(load<U8>(input, 60)) | 8u));
    value3 = load<U32>(value7, 1220);
    store<U16>(value6, 4, value3);
    value1 = load<U32>((value7 + 1224u), 0u);
    word0 = value1;
    value5 = value3 + 1u;
    if (word0 >= value5) {
        value1 = load<U32>((value7 + 1228u), 0u);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value4 = value7 + 1228u;
    value9 = load<U32>(value4, 0);
    value1 = allocblock((value2 << 2));
    value8 = copymemory(value1, value9, (value3 << 2));
    freeblock(value9);
    store<U32>(value4, 0, value8);
    store<U32>(value7, 1224, value2);
done16:;
    store<U32>((value1 + (value3 << 2)), 0u, value6);
    store<U32>(value7, 1220, value5);
    word0 = load<U32>(input, 108);
done2:;
    return word0;
}

// 原函式 1541
U32 owners1541(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value2 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 59)) & 8u) {
        value2 = load<U32>(value2, 0);
        value15 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        input = U32(value15) >> 7;
        value7 = load<U32>(value1, 928);
        value3 = load<U32>(value1, 936);
        value5 = load<U32>(value1, 924);
        value1 = 0u;
    repeat4:;
        input = input & value3;
        value15 = (load<U64>((value5 + input), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value8 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + input) & value3) << 3);
                if (load<U32>(value8, 0) == value2) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value1 = value1 + 8u;
        input = value1 + input;
        goto repeat4;
    done5:;
        value4 = load<U32>(value8, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 924u), value2);
    value12 = load<U32>(frame, 4);
    value6 = load<U32>(input, 0);
    value3 = load<U32>(value6, 908);
    if (value3) {
        value1 = 1u;
        value5 = load<U32>(value6, 916);
        value4 = load<U32>(value5, 0);
        if (S32(value3) <= 1) {
            store<U32>(value6, 908, (value3 - 1u));
            goto done8;
        }
        value2 = (value5 + (value3 << 2)) - 4u;
        store<U32>(value5, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        word0 = value6;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value2 = value5 + 4u;
            value1 = load<U32>(value5, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value10 = load<U32>(value5, 8);
            value7 = value1 < value10;
            value2 = value7 ? (value5 + 8u) : value2;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done12:;
            value9 = word1;
            value10 = load<U32>(value5, 0);
            word1 = value10;
            if (word1 <= value1) {
                value13 = (value3 - 3u) >> 1;
                value3 = value5;
                do {
                    value7 = value2;
                    store<U32>(value3, 0, value1);
                    if (S32(value9) > S32(value13)) goto done15;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value2 = value5 + (value9 << 2);
                    value1 = load<U32>(value2, 0);
                    value14 = value3 + 2u;
                    word2 = value14;
                    if (S32(value8) > S32(word2)) {
                        value6 = load<U32>(value2, 4);
                        value3 = value1 < value6;
                        value2 = value3 ? (value2 + 4u) : value2;
                        value9 = value3 ? value14 : value9;
                        value1 = value3 ? value6 : value1;
                    }
                    value3 = value7;
                } while (value1 >= value10);
            done15:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 908, word1);
        goto done8;
    }
    value1 = load<U32>(value6, 892);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value6, 904);
        word0 = (word0 + (load<U32>(value6, 896) << 2)) - 4u;
        value2 = load<U32>(word0, 0);
        store<U32>(value6, 892, (value1 + 1u));
        value4 = value2 + (value1 * 5184u);
        goto done8;
    }
    value4 = allocblock(663552u);
    value1 = load<U32>(value6, 900);
    word0 = value1;
    value3 = load<U32>(value6, 896);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value2 = load<U32>(value6, 904);
        goto done18;
    }
    value2 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value7);
    value5 = load<U32>(value6, 904);
    value2 = allocblock((value1 << 2));
    copydest = copymemory(value2, value5, (value3 << 2));
    freeblock(value5);
    store<U32>(value6, 904, copydest);
    store<U32>(value6, 900, value1);
done18:;
    store<U32>((value2 + (value3 << 2)), 0u, value4);
    store<U32>(value6, 892, 1u);
    store<U32>(value6, 896, value7);
done8:;
    store<U32>(value12, 4, value4);
    store<U32>(value4, 8, 0u);
    store<U32>(value4, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U32>(value4, 5168, 0u);
    store<U8>((value4 + 5164u), 0u, 0u);
    store<U8>(value4, 5160, 0u);
    store<U32>(value4, 5156, 0u);
    store<U16>(value4, 32, 0u);
    store<U64>(value4, 24, 0ull);
    store<U32>(value4, 16, 0u);
    store<U8>(value4, 14, 0u);
    store<U16>(value4, 12, 0u);
    store<U32>(value4, 8, value1);
    store<F64>(value4, 5176, clockms());
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 8u));
    value2 = load<U32>(input, 0);
    value3 = load<U32>(value2, 948);
    store<U16>(value4, 4, value3);
    input = load<U32>(value2, 952);
    word0 = input;
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value1 = load<U32>(value2, 956);
        goto done21;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value5 = load<U32>(value2, 956);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value5, (value3 << 2));
    freeblock(value5);
    store<U32>(value2, 956, copydest2);
    store<U32>(value2, 952, input);
done21:;
    store<U32>((value1 + (value3 << 2)), 0u, value4);
    store<U32>(value2, 948, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 1542
U32 owners1542(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value2 = input + 28u;
    value1 = load<U32>(input, 0);
    if (S32(load<S8>(input, 58)) < 0) {
        value2 = load<U32>(value2, 0);
        value15 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        input = U32(value15) >> 7;
        value7 = load<U32>(value1, 736);
        value3 = load<U32>(value1, 744);
        value4 = load<U32>(value1, 732);
        value1 = 0u;
    repeat4:;
        input = input & value3;
        value15 = (load<U64>((value4 + input), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value8 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + input) & value3) << 3);
                if (load<U32>(value8, 0) == value2) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value1 = value1 + 8u;
        input = value1 + input;
        goto repeat4;
    done5:;
        value6 = load<U32>(value8, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 732u), value2);
    value12 = load<U32>(frame, 4);
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 716);
    if (value3) {
        value1 = 1u;
        value4 = load<U32>(value5, 724);
        value6 = load<U32>(value4, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 716, (value3 - 1u));
            goto done8;
        }
        value2 = (value4 + (value3 << 2)) - 4u;
        store<U32>(value4, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        word0 = value5;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value2 = value4 + 4u;
            value1 = load<U32>(value4, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value10 = load<U32>(value4, 8);
            value7 = value1 < value10;
            value2 = value7 ? (value4 + 8u) : value2;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done12:;
            value9 = word1;
            value10 = load<U32>(value4, 0);
            word1 = value10;
            if (word1 <= value1) {
                value13 = (value3 - 3u) >> 1;
                value3 = value4;
                do {
                    value7 = value2;
                    store<U32>(value3, 0, value1);
                    if (S32(value9) > S32(value13)) goto done15;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value2 = value4 + (value9 << 2);
                    value1 = load<U32>(value2, 0);
                    value14 = value3 + 2u;
                    word2 = value14;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value2, 4);
                        value3 = value1 < value5;
                        value2 = value3 ? (value2 + 4u) : value2;
                        value9 = value3 ? value14 : value9;
                        value1 = value3 ? value5 : value1;
                    }
                    value3 = value7;
                } while (value1 >= value10);
            done15:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 716, word1);
        goto done8;
    }
    value1 = load<U32>(value5, 700);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 712);
        word0 = (word0 + (load<U32>(value5, 704) << 2)) - 4u;
        value2 = load<U32>(word0, 0);
        store<U32>(value5, 700, (value1 + 1u));
        value6 = value2 + (value1 * 460u);
        goto done8;
    }
    value6 = allocblock(58880u);
    value1 = load<U32>(value5, 708);
    word0 = value1;
    value3 = load<U32>(value5, 704);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value2 = load<U32>(value5, 712);
        goto done18;
    }
    value2 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value7);
    value4 = load<U32>(value5, 712);
    value2 = allocblock((value1 << 2));
    copydest = copymemory(value2, value4, (value3 << 2));
    freeblock(value4);
    store<U32>(value5, 712, copydest);
    store<U32>(value5, 708, value1);
done18:;
    store<U32>((value2 + (value3 << 2)), 0u, value6);
    store<U32>(value5, 700, 1u);
    store<U32>(value5, 704, value7);
done8:;
    store<U32>(value12, 4, value6);
    store<U32>(value6, 8, 0u);
    store<U32>(value6, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U8>(value6, 456, 0u);
    store<U8>(value6, 12, 0u);
    store<U32>(value6, 8, value1);
    store<U64>(value6, 16, 0ull);
    store<U64>(value6, 21, 0ull);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 128u));
    value2 = load<U32>(input, 0);
    value3 = load<U32>(value2, 756);
    store<U16>(value6, 4, value3);
    input = load<U32>(value2, 760);
    word0 = input;
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value1 = load<U32>(value2, 764);
        goto done21;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value4 = load<U32>(value2, 764);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value4, (value3 << 2));
    freeblock(value4);
    store<U32>(value2, 764, copydest2);
    store<U32>(value2, 760, input);
done21:;
    store<U32>((value1 + (value3 << 2)), 0u, value6);
    store<U32>(value2, 756, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 1544
U32 owners1544(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value2 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 58)) & 2u) {
        value2 = load<U32>(value2, 0);
        value15 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        input = U32(value15) >> 7;
        value7 = load<U32>(value1, 432);
        value3 = load<U32>(value1, 440);
        value4 = load<U32>(value1, 428);
        value1 = 0u;
    repeat4:;
        input = input & value3;
        value15 = (load<U64>((value4 + input), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value8 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + input) & value3) << 3);
                if (load<U32>(value8, 0) == value2) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value1 = value1 + 8u;
        input = value1 + input;
        goto repeat4;
    done5:;
        value6 = load<U32>(value8, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 428u), value2);
    value12 = load<U32>(frame, 4);
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 412);
    if (value3) {
        value1 = 1u;
        value4 = load<U32>(value5, 420);
        value6 = load<U32>(value4, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 412, (value3 - 1u));
            goto done8;
        }
        value2 = (value4 + (value3 << 2)) - 4u;
        store<U32>(value4, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        word0 = value5;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value2 = value4 + 4u;
            value1 = load<U32>(value4, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value10 = load<U32>(value4, 8);
            value7 = value1 < value10;
            value2 = value7 ? (value4 + 8u) : value2;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done12:;
            value9 = word1;
            value10 = load<U32>(value4, 0);
            word1 = value10;
            if (word1 <= value1) {
                value13 = (value3 - 3u) >> 1;
                value3 = value4;
                do {
                    value7 = value2;
                    store<U32>(value3, 0, value1);
                    if (S32(value9) > S32(value13)) goto done15;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value2 = value4 + (value9 << 2);
                    value1 = load<U32>(value2, 0);
                    value14 = value3 + 2u;
                    word2 = value14;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value2, 4);
                        value3 = value1 < value5;
                        value2 = value3 ? (value2 + 4u) : value2;
                        value9 = value3 ? value14 : value9;
                        value1 = value3 ? value5 : value1;
                    }
                    value3 = value7;
                } while (value1 >= value10);
            done15:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 412, word1);
        goto done8;
    }
    value1 = load<U32>(value5, 396);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 408);
        word0 = (word0 + (load<U32>(value5, 400) << 2)) - 4u;
        value2 = load<U32>(word0, 0);
        store<U32>(value5, 396, (value1 + 1u));
        value6 = value2 + (value1 * 20u);
        goto done8;
    }
    value6 = allocblock(2560u);
    value1 = load<U32>(value5, 404);
    word0 = value1;
    value3 = load<U32>(value5, 400);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value2 = load<U32>(value5, 408);
        goto done18;
    }
    value2 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value7);
    value4 = load<U32>(value5, 408);
    value2 = allocblock((value1 << 2));
    copydest = copymemory(value2, value4, (value3 << 2));
    freeblock(value4);
    store<U32>(value5, 408, copydest);
    store<U32>(value5, 404, value1);
done18:;
    store<U32>((value2 + (value3 << 2)), 0u, value6);
    store<U32>(value5, 396, 1u);
    store<U32>(value5, 400, value7);
done8:;
    store<U32>(value12, 4, value6);
    store<U32>(value6, 8, 0u);
    store<U32>(value6, 0, input);
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 1344);
    store<U32>(value6, 16, 0u);
    store<U8>(value6, 12, 0u);
    store<U32>(value6, 8, value1);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 2u));
    value3 = load<U32>(value2, 452);
    store<U16>(value6, 4, value3);
    input = load<U32>(value2, 456);
    word0 = input;
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value1 = load<U32>(value2, 460);
        goto done21;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value4 = load<U32>(value2, 460);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value4, (value3 << 2));
    freeblock(value4);
    store<U32>(value2, 460, copydest2);
    store<U32>(value2, 456, input);
done21:;
    store<U32>((value1 + (value3 << 2)), 0u, value6);
    store<U32>(value2, 452, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 1564
void owners1564(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 word0;
    value3 = load<U32>(arg1, 24);
    if (value3 == 4294967295u) goto done2;
    value5 = load<U32>(arg2, 32) + (value3 * 12u);
    value3 = load<U32>(value5, 8);
    value6 = load<U32>(value5, 0);
    value4 = value3 + (value6 << 2);
    if (!value6) goto done3;
    do {
        if (load<U32>(value3, 0) == arg3) goto done3;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != value4);
    goto done2;
done3:;
    if (value3 == value4) goto done2;
    value7 = load<U32>(value3, 0);
    word0 = value3;
    value3 = value4 - 4u;
    store<U32>(word0, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, value7);
    value3 = value6 - 1u;
    store<U32>(value5, 0, value3);
    store<U32>(arg3, 84, 4294967295u);
    if (value3) goto done2;
    value7 = load<U32>(arg1, 24);
    arg3 = load<U32>(arg2, 40);
    word0 = arg3;
    value4 = load<U32>(arg2, 36);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg3 = load<U32>(arg2, 44);
        goto done5;
    }
    arg3 = arg3 ? (arg3 << 1) : 16u;
    do {
        value3 = arg3;
        arg3 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 44);
    arg3 = allocblock((value3 << 2));
    copydest = copymemory(arg3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(arg2, 44, copydest);
    store<U32>(arg2, 40, value3);
done5:;
    store<U32>((arg3 + (value4 << 2)), 0u, value7);
    store<U32>(arg2, 36, value5);
    store<U32>(arg1, 24, 4294967295u);
done2:;
}

// 原函式 1565
void owners1565(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 word0;
    value3 = load<U32>(arg1, 24);
    if (value3 == 4294967295u) goto done2;
    value5 = load<U32>(arg2, 32) + (value3 * 12u);
    value3 = load<U32>(value5, 8);
    value6 = load<U32>(value5, 0);
    value4 = value3 + (value6 << 2);
    if (!value6) goto done3;
    do {
        if (load<U32>(value3, 0) == arg3) goto done3;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != value4);
    goto done2;
done3:;
    if (value3 == value4) goto done2;
    value7 = load<U32>(value3, 0);
    word0 = value3;
    value3 = value4 - 4u;
    store<U32>(word0, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, value7);
    value3 = value6 - 1u;
    store<U32>(value5, 0, value3);
    store<U32>(arg3, 80, 4294967295u);
    if (value3) goto done2;
    value7 = load<U32>(arg1, 24);
    arg3 = load<U32>(arg2, 40);
    word0 = arg3;
    value4 = load<U32>(arg2, 36);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg3 = load<U32>(arg2, 44);
        goto done5;
    }
    arg3 = arg3 ? (arg3 << 1) : 16u;
    do {
        value3 = arg3;
        arg3 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 44);
    arg3 = allocblock((value3 << 2));
    copydest = copymemory(arg3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(arg2, 44, copydest);
    store<U32>(arg2, 40, value3);
done5:;
    store<U32>((arg3 + (value4 << 2)), 0u, value7);
    store<U32>(arg2, 36, value5);
    store<U32>(arg1, 24, 4294967295u);
done2:;
}

// 原函式 1566
void owners1566(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 word0;
    value3 = load<U32>(arg1, 24);
    if (value3 == 4294967295u) goto done2;
    value5 = load<U32>(arg2, 32) + (value3 * 12u);
    value3 = load<U32>(value5, 8);
    value6 = load<U32>(value5, 0);
    value4 = value3 + (value6 << 2);
    if (!value6) goto done3;
    do {
        if (load<U32>(value3, 0) == arg3) goto done3;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != value4);
    goto done2;
done3:;
    if (value3 == value4) goto done2;
    value7 = load<U32>(value3, 0);
    word0 = value3;
    value3 = value4 - 4u;
    store<U32>(word0, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, value7);
    value3 = value6 - 1u;
    store<U32>(value5, 0, value3);
    store<U32>(arg3, 76, 4294967295u);
    if (value3) goto done2;
    value7 = load<U32>(arg1, 24);
    arg3 = load<U32>(arg2, 40);
    word0 = arg3;
    value4 = load<U32>(arg2, 36);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg3 = load<U32>(arg2, 44);
        goto done5;
    }
    arg3 = arg3 ? (arg3 << 1) : 16u;
    do {
        value3 = arg3;
        arg3 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 44);
    arg3 = allocblock((value3 << 2));
    copydest = copymemory(arg3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(arg2, 44, copydest);
    store<U32>(arg2, 40, value3);
done5:;
    store<U32>((arg3 + (value4 << 2)), 0u, value7);
    store<U32>(arg2, 36, value5);
    store<U32>(arg1, 24, 4294967295u);
done2:;
}

// 原函式 1567
void owners1567(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 word0;
    value3 = load<U32>(arg1, 24);
    if (value3 == 4294967295u) goto done2;
    value5 = load<U32>(arg2, 32) + (value3 * 12u);
    value3 = load<U32>(value5, 8);
    value6 = load<U32>(value5, 0);
    value4 = value3 + (value6 << 2);
    if (!value6) goto done3;
    do {
        if (load<U32>(value3, 0) == arg3) goto done3;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != value4);
    goto done2;
done3:;
    if (value3 == value4) goto done2;
    value7 = load<U32>(value3, 0);
    word0 = value3;
    value3 = value4 - 4u;
    store<U32>(word0, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, value7);
    value3 = value6 - 1u;
    store<U32>(value5, 0, value3);
    store<U32>(arg3, 68, 4294967295u);
    if (value3) goto done2;
    value7 = load<U32>(arg1, 24);
    arg3 = load<U32>(arg2, 40);
    word0 = arg3;
    value4 = load<U32>(arg2, 36);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg3 = load<U32>(arg2, 44);
        goto done5;
    }
    arg3 = arg3 ? (arg3 << 1) : 16u;
    do {
        value3 = arg3;
        arg3 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 44);
    arg3 = allocblock((value3 << 2));
    copydest = copymemory(arg3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(arg2, 44, copydest);
    store<U32>(arg2, 40, value3);
done5:;
    store<U32>((arg3 + (value4 << 2)), 0u, value7);
    store<U32>(arg2, 36, value5);
    store<U32>(arg1, 24, 4294967295u);
done2:;
}

// 原函式 1573
void owners1573(U32 input) {
    U32 value1 = 0, value2 = 0;
    if (!load<U8>(input, 908)) goto done2;
    value1 = load<U32>(input, 904);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 904, 4294967295u);
done2:;
    if (!load<U8>(input, 900)) goto done3;
    value1 = load<U32>(input, 892);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 868)) & 1u)) goto done4;
    value1 = load<U32>(input, 860);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 792)) & 1u)) goto done5;
    value1 = load<U32>(input, 784);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 748)) & 1u)) goto done6;
    value1 = load<U32>(input, 740);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!load<U8>(input, 480)) goto done7;
    value1 = load<U32>(input, 476);
    if (value1 == 4294967295u) goto done7;
    releasepathid(value1);
    store<U32>(input, 476, 4294967295u);
done7:;
    if (!load<U8>(input, 472)) goto done8;
    value1 = load<U32>(input, 464);
    if (!value1) goto done8;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done8;
    indirect371((value1 + 4u));
    freeblock(value1);
done8:;
    if (!(U32(load<U8>(input, 440)) & 1u)) goto done9;
    value1 = load<U32>(input, 432);
    if (!value1) goto done9;
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 364)) & 1u)) goto done10;
    value1 = load<U32>(input, 356);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 320)) & 1u)) goto done11;
    value1 = load<U32>(input, 312);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    textview{input, 20}.release();
}

// 原函式 1575
void owners1575(U32 input) {
    freeblock(owners370(input));
}

// 原函式 1576
void owners1576(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    word0 = !textview{arg2, 64}.size();
    if (!(!word0)) {
        owners1082(arg1, arg2, arg3);
        goto done2;
    }
    owners1082(frame, arg2, arg3);
    arg3 = load<U32>(frame, 4);
    arg2 = U32(load<U8>(frame, 11));
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    reservetext(arg1, U32(U32(U32(S32(S8(arg2)) < 0) ? arg3 : arg2) + 24u));
    word0 = arg1;
    word1 = load<U32>(frame, 0);
    arg1 = load<U8>(frame, 11);
    arg2 = S32(S8(arg1)) < 0;
    word2 = load<U32>(frame, 4);
    word0 = appendtextbytes(word0, (arg2 ? word1 : frame), (arg2 ? word2 : arg1));
    word0 = appendcstring(word0, 369734u);
    textview{frame}.release();
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1578
void owners1578(U32 input) {
    U32 value1 = 0, value2 = 0, scratch3 = 0, frame = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0;
    frame = clientmem::pushframe(32);
    if (!(!load<U8>(5448416u, 0))) goto branch2;
    scratch3 = clientmem::pushframe(16);
    store<U32>(5448388u, 0, 4294967295u);
    store<U32>(5448364u, 0, 5448300u);
    store<U32>(5448288u, 0, 5448256u);
    store<U32>(5448244u, 0, 5447988u);
    store<U64>(5448380u, 0, 4ull);
    store<U64>(5448368u, 0, 137438953472ull);
    store<U64>(5448292u, 0, 274877906944ull);
    store<U64>(5448248u, 0, 274877906944ull);
    store<U8>(5448394u, 0, 0u);
    store<U16>(5448376u, 0, 0u);
    store<U16>(5448392u, 0, 0u);
    store<U8>(5448412u, 0, 0u);
    store<U8>(5448408u, 0, 0u);
    store<U8>(5448404u, 0, 0u);
    store<U8>(5448396u, 0, 0u);
    store<U32>(5448388u, 0, 0u);
    store<U64>(scratch3, 0, 4655801479770172162ull);
    browserhooks395(5448244u, scratch3);
    store<U8>(scratch3, 15, 0u);
    browserhooks380(5448288u, (scratch3 + 15u));
    if (((U32(load<U8>(5448392u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5448392u, 0, 0u);
    }
    store<U32>(5448380u, 0, 4u);
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done5;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done5;
        indirect371((value2 + 4u));
        freeblock(value2);
    done5:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4527439162285399133ull);
    store<U64>(value1, 8, 4586163219332786160ull);
    store<U64>(value1, 0, 4626483045164011802ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done9;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done9;
        indirect371((value2 + 4u));
        freeblock(value2);
    done9:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4541450689929653885ull);
    store<U64>(value1, 8, 4531092336913276731ull);
    store<U64>(value1, 0, 4525002176366788031ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done13;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done13;
        indirect371((value2 + 4u));
        freeblock(value2);
    done13:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4649710812413197261ull);
    store<U64>(value1, 8, 4631202819082316677ull);
    store<U64>(value1, 0, 4598546318715203433ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done17;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done17;
        indirect371((value2 + 4u));
        freeblock(value2);
    done17:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4649710812407733525ull);
    store<U64>(value1, 8, 4636989041970180129ull);
    store<U64>(value1, 0, 4636989041971603361ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done21;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done21;
        indirect371((value2 + 4u));
        freeblock(value2);
    done21:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4541450689922760285ull);
    store<U64>(value1, 8, 4598546318708802113ull);
    store<U64>(value1, 0, 4630747054326889841ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done25;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done25;
        indirect371((value2 + 4u));
        freeblock(value2);
    done25:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4527439162278322844ull);
    store<U64>(value1, 8, 4525408579050233817ull);
    store<U64>(value1, 0, 4531498743891762400ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done29;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done29;
        indirect371((value2 + 4u));
        freeblock(value2);
    done29:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4655801479749044902ull);
    store<U64>(value1, 8, 4626432605052894655ull);
    store<U64>(value1, 0, 4586062339129872692ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done33;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done33;
        indirect371((value2 + 4u));
        freeblock(value2);
    done33:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4656537366560539935ull);
    store<U64>(value1, 8, 4656207706345758838ull);
    store<U64>(value1, 0, 4655953701979908630ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done37;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done37;
        indirect371((value2 + 4u));
        freeblock(value2);
    done37:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4770878582871701907ull);
    store<U64>(value1, 8, 4755963675443039543ull);
    store<U64>(value1, 0, 4725921850239613508ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done41;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done41;
        indirect371((value2 + 4u));
        freeblock(value2);
    done41:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4771065706009952887ull);
    store<U64>(value1, 8, 4771021347586029495ull);
    store<U64>(value1, 0, 4770951541481346863ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done45;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done45;
        indirect371((value2 + 4u));
        freeblock(value2);
    done45:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4781155911380036328ull);
    store<U64>(value1, 8, 4779135369780491767ull);
    store<U64>(value1, 0, 4776086995259534680ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done49;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done49;
        indirect371((value2 + 4u));
        freeblock(value2);
    done49:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4781063926065588496ull);
    store<U64>(value1, 8, 4781149606368145572ull);
    store<U64>(value1, 0, 4781187659778336804ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done53;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done53;
        indirect371((value2 + 4u));
        freeblock(value2);
    done53:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4774421677539847412ull);
    store<U64>(value1, 8, 4776750039440003904ull);
    store<U64>(value1, 0, 4778964120850257412ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done57;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done57;
        indirect371((value2 + 4u));
        freeblock(value2);
    done57:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4774069610480595160ull);
    store<U64>(value1, 8, 4774123538090029744ull);
    store<U64>(value1, 0, 4774285329508100892ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done61;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done61;
        indirect371((value2 + 4u));
        freeblock(value2);
    done61:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4771097458749121076ull);
    store<U64>(value1, 8, 4772239344525166720ull);
    store<U64>(value1, 0, 4773244886564437544ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done65;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done65;
        indirect371((value2 + 4u));
        freeblock(value2);
    done65:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4770672317116347476ull);
    store<U64>(value1, 8, 4770780180924951744ull);
    store<U64>(value1, 0, 4771005473434469296ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done69;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done69;
        indirect371((value2 + 4u));
        freeblock(value2);
    done69:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4769701680277831916ull);
    store<U64>(value1, 8, 4770031568125716752ull);
    store<U64>(value1, 0, 4770358303467597464ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done73;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done73;
        indirect371((value2 + 4u));
        freeblock(value2);
    done73:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4769666779373704944ull);
    store<U64>(value1, 8, 4769628721668455452ull);
    store<U64>(value1, 0, 4769641443361539228ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done77;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done77;
        indirect371((value2 + 4u));
        freeblock(value2);
    done77:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4769666779386824072ull);
    store<U64>(value1, 8, 4775639790402361203ull);
    store<U64>(value1, 0, 4775639790398344161ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done81;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done81;
        indirect371((value2 + 4u));
        freeblock(value2);
    done81:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4769698527785137000ull);
    store<U64>(value1, 8, 4769638290868793010ull);
    store<U64>(value1, 0, 4769625569175638770ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done85;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done85;
        indirect371((value2 + 4u));
        freeblock(value2);
    done85:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4770672317130513554ull);
    store<U64>(value1, 8, 4770358303481470098ull);
    store<U64>(value1, 0, 4770028415633301360ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done89;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done89;
        indirect371((value2 + 4u));
        freeblock(value2);
    done89:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4771097458763270272ull);
    store<U64>(value1, 8, 4771005473448728514ull);
    store<U64>(value1, 0, 4770780180939219036ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done93;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done93;
        indirect371((value2 + 4u));
        freeblock(value2);
    done93:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4774066457984392783ull);
    store<U64>(value1, 8, 4773244886575749766ull);
    store<U64>(value1, 0, 4772261528044008794ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done97;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done97;
        indirect371((value2 + 4u));
        freeblock(value2);
    done97:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4774421677549544224ull);
    store<U64>(value1, 8, 4774285329517749259ull);
    store<U64>(value1, 0, 4774120385593728356ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done101;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done101;
        indirect371((value2 + 4u));
        freeblock(value2);
    done101:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4781060773572141620ull);
    store<U64>(value1, 8, 4778960856686593416ull);
    store<U64>(value1, 0, 4776746775275382505ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done105;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done105;
        indirect371((value2 + 4u));
        freeblock(value2);
    done105:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4781155911392780616ull);
    store<U64>(value1, 8, 4781187659791008426ull);
    store<U64>(value1, 0, 4781149606380739468ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done109;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done109;
        indirect371((value2 + 4u));
        freeblock(value2);
    done109:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4771065706073371692ull);
    store<U64>(value1, 8, 4776086995288002265ull);
    store<U64>(value1, 0, 4779135369799701994ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done113;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done113;
        indirect371((value2 + 4u));
        freeblock(value2);
    done113:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4770881735444226939ull);
    store<U64>(value1, 8, 4770954694053683357ull);
    store<U64>(value1, 0, 4771021347651145577ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done117;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done117;
        indirect371((value2 + 4u));
        freeblock(value2);
    done117:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4656562586629753222ull);
    store<U64>(value1, 8, 4721519130850127341ull);
    store<U64>(value1, 0, 4751475724581362034ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done121;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done121;
        indirect371((value2 + 4u));
        freeblock(value2);
    done121:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4655801479770172162ull);
    store<U64>(value1, 8, 4655953702001087270ull);
    store<U64>(value1, 0, 4656207706366981492ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done125;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done125;
        indirect371((value2 + 4u));
        freeblock(value2);
    done125:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    value1 = load<U32>(5448292u, 0);
    if (!value1) goto done128;
    word0 = (value1 + load<U32>(5448288u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done128;
    recordwriters387(5447988u);
    store<U8>(scratch3, 0, 5u);
    browserhooks380(5448288u, scratch3);
done128:;
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done130;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done130;
        indirect371((value2 + 4u));
        freeblock(value2);
    done130:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    store<U64>(scratch3, 0, 4761796960476581541ull);
    value1 = load<U32>(5448292u, 0);
    if (!value1) goto done136;
    word0 = (value1 + load<U32>(5448288u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done136;
    value1 = load<U32>(5448248u, 0);
    if (!value1) goto done134;
    word0 = (load<U32>(5448244u, 0) + (value1 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch3, 0));
    goto done135;
done136:;
    store<U32>(5448388u, 0, load<U32>(5448248u, 0));
    browserhooks395(5448244u, scratch3);
    store<U8>(scratch3, 15, 0u);
    browserhooks380(5448288u, (scratch3 + 15u));
    if (((U32(load<U8>(5448392u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5448392u, 0, 0u);
    }
    store<U32>(5448380u, 0, 4u);
done135:;
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done139;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done139;
        indirect371((value2 + 4u));
        freeblock(value2);
    done139:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4751678837862613700ull);
    store<U64>(value1, 8, 4758180911542616772ull);
    store<U64>(value1, 0, 4761796960474747424ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done143;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done143;
        indirect371((value2 + 4u));
        freeblock(value2);
    done143:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4735564958089989797ull);
    store<U64>(value1, 8, 4735564958088126372ull);
    store<U64>(value1, 0, 4742797064537817796ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done147;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done147;
        indirect371((value2 + 4u));
        freeblock(value2);
    done147:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4751678837869304401ull);
    store<U64>(value1, 8, 4742860565636009217ull);
    store<U64>(value1, 0, 4735564958091867849ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done151;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done151;
        indirect371((value2 + 4u));
        freeblock(value2);
    done151:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4761796960476581541ull);
    store<U64>(value1, 8, 4761796960478444913ull);
    store<U64>(value1, 0, 4758180911549307473ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done155;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done155;
        indirect371((value2 + 4u));
        freeblock(value2);
    done155:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    value1 = load<U32>(5448292u, 0);
    if (!value1) goto done158;
    word0 = (value1 + load<U32>(5448288u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done158;
    recordwriters387(5447988u);
    store<U8>(scratch3, 0, 5u);
    browserhooks380(5448288u, scratch3);
done158:;
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done160;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done160;
        indirect371((value2 + 4u));
        freeblock(value2);
    done160:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    store<U64>(scratch3, 0, 4761796960484935021ull);
    value1 = load<U32>(5448292u, 0);
    if (!value1) goto done164;
    word0 = (value1 + load<U32>(5448288u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done164;
    value1 = load<U32>(5448248u, 0);
    if (!value1) goto done134;
    word0 = (load<U32>(5448244u, 0) + (value1 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch3, 0));
    goto done163;
done164:;
    store<U32>(5448388u, 0, load<U32>(5448248u, 0));
    browserhooks395(5448244u, scratch3);
    store<U8>(scratch3, 15, 0u);
    browserhooks380(5448288u, (scratch3 + 15u));
    if (((U32(load<U8>(5448392u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5448392u, 0, 0u);
    }
    store<U32>(5448380u, 0, 4u);
done163:;
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done167;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done167;
        indirect371((value2 + 4u));
        freeblock(value2);
    done167:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4751678837872639895ull);
    store<U64>(value1, 8, 4758180911552642967ull);
    store<U64>(value1, 0, 4761796960484017989ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done171;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done171;
        indirect371((value2 + 4u));
        freeblock(value2);
    done171:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4735564958098343277ull);
    store<U64>(value1, 8, 4735564958097411565ull);
    store<U64>(value1, 0, 4742797064547843991ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done175;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done175;
        indirect371((value2 + 4u));
        freeblock(value2);
    done175:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4751678837875985246ull);
    store<U64>(value1, 8, 4742860565642675356ull);
    store<U64>(value1, 0, 4735564958099282330ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done179;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done179;
        indirect371((value2 + 4u));
        freeblock(value2);
    done179:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    recordwriters387(5447988u);
    value1 = browserhooks421(5448244u, 3u);
    store<U64>(value1, 16, 4761796960484935021ull);
    store<U64>(value1, 8, 4761796960485874074ull);
    store<U64>(value1, 0, 4758180911555988318ull);
    store<U8>(scratch3, 0, 4u);
    browserhooks380(5448288u, scratch3);
    store<U32>(5448384u, 0, (load<U32>(5448384u, 0) | 8u));
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done183;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done183;
        indirect371((value2 + 4u));
        freeblock(value2);
    done183:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    value1 = load<U32>(5448292u, 0);
    if (!value1) goto done186;
    word0 = (value1 + load<U32>(5448288u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done186;
    recordwriters387(5447988u);
    store<U8>(scratch3, 0, 5u);
    browserhooks380(5448288u, scratch3);
done186:;
    if (load<U8>(5448404u, 0)) {
        value2 = load<U32>(5448396u, 0);
        if (!value2) goto done188;
        value1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value1 - 1u));
        if (value1 != 1u) goto done188;
        indirect371((value2 + 4u));
        freeblock(value2);
    done188:;
        store<U8>(5448404u, 0, 0u);
    }
    if (load<U8>(5448412u, 0)) {
        value1 = load<U32>(5448408u, 0);
        if (value1 != 4294967295u) {
            releasepathid(value1);
            store<U32>(5448408u, 0, 4294967295u);
        }
        store<U8>(5448412u, 0, 0u);
    }
    clientmem::popframe(scratch3, 16);
    goto done133;
done134:;
    __builtin_trap();
done133:;
    store<U8>(5448416u, 0, 1u);
branch2:;
    store<U64>(frame, 24, load<U64>(input, 16));
    store<U64>(frame, 16, load<U64>(input, 8));
    store<U64>(frame, 8, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value5 = load<F32>(input, 16);
    value7 = load<F32>(input, 0);
    value8 = value7 * 0.0f;
    value9 = load<F32>(input, 8);
    value6 = value9 * 0.0f;
    value10 = value5 + (value8 + value6);
    value11 = value10 * 0.0f;
    value5 = value5 * 0.0f;
    value6 = value5 + ((value7 * 0.014084506779909134f) + value6);
    value5 = value5 + (value8 + (value9 * 0.014084506779909134f));
    store<F32>(input, 0, (value11 + (value6 + (value5 * 0.0f))));
    store<F32>(input, 8, (value11 + ((value6 * 0.0f) + value5)));
    store<F32>(input, 16, (value10 + ((value6 * -35.5f) + (value5 * -27.5f))));
    value5 = load<F32>(input, 20);
    value7 = load<F32>(input, 4);
    value8 = value7 * 0.0f;
    value9 = load<F32>(input, 12);
    value6 = value9 * 0.0f;
    value10 = value5 + (value8 + value6);
    value11 = value10 * 0.0f;
    value5 = value5 * 0.0f;
    value6 = value5 + ((value7 * 0.014084506779909134f) + value6);
    value5 = value5 + (value8 + (value9 * 0.014084506779909134f));
    store<F32>(input, 4, (value11 + (value6 + (value5 * 0.0f))));
    store<F32>(input, 12, (value11 + ((value6 * 0.0f) + value5)));
    store<F32>(input, 20, (value10 + ((value6 * -35.5f) + (value5 * -27.5f))));
    value1 = owners382(5447988u);
    if (load<U32>(value1, 0) != 4294967295u) {
        applytransform(input);
        word0 = load<U32>(input, 228);
        word1 = load<U32>(value1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5448376u, 0)));
    }
    store<U64>(input, 0, load<U64>(frame, 8));
    store<U64>(input, 16, load<U64>(frame, 24));
    store<U64>(input, 8, load<U64>(frame, 16));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 1580
void owners1580(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0;
    U64 value9 = 0;
    value1 = load<U32>(5664960u, 0);
    word0 = value1;
    value4 = load<U32>(5664956u, 0);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(5664964u, 0);
        goto done2;
    }
    value2 = value1 ? (value1 << 1) : 3u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value7);
    value8 = load<U32>(5664964u, 0);
    value3 = allocblock((value1 * 20u));
    if (value4) {
        do {
            value2 = value5 * 20u;
            value6 = value3 + value2;
            value2 = value2 + value8;
            store<U64>(value6, 0, load<U64>(value2, 0));
            store<U32>(value6, 8, load<U32>(value2, 8));
            store<U32>(value6, 12, load<U32>(value2, 12));
            store<U32>(value6, 16, load<U32>(value2, 16));
            store<U32>(value2, 16, 0u);
            store<U64>(value2, 8, 0ull);
            ++value5;
            word0 = value5;
        } while (word0 != value4);
    }
    freeblock(value8);
    store<U32>(5664964u, 0, value3);
    store<U32>(5664960u, 0, value1);
done2:;
    value9 = load<U64>(input, 0);
    value1 = value3 + (value4 * 20u);
    store<U64>(value1, 8, 0ull);
    store<U64>(value1, 0, value9);
    store<U32>(value1, 16, 0u);
    store<U32>(value1, 8, load<U32>(input, 8));
    store<U32>(value1, 12, load<U32>(input, 12));
    store<U32>(value1, 16, load<U32>(input, 16));
    store<U32>(input, 16, 0u);
    store<U64>(input, 8, 0ull);
    store<U32>(5664956u, 0, value7);
}

// 原函式 1581
void owners1581(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    if (!load<U8>(input, 7)) {
        value2 = input + 256u;
        do {
            owners1581((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = U32(value1 < U32(load<U8>(input, 6)));
            ++value1;
        } while (value3);
    }
    freeblock(input);
}

// 原函式 1590
U32 owners1590() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    U32 copydest;
    U32 word0, word1;
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    if (!load<U32>(5440920u, 0)) goto done2;
    word0 = load<U32>(5440928u, 0);
    value0 = load<U32>(word0, 0);
    word0 = value0;
    if (!word0) goto done2;
    value0 = load<U32>(value0, 12);
    word0 = value0;
    if (!word0) goto done2;
    return load<U32>(value0, 68);
done2:;
    if (!load<U8>(5328824u, 0)) {
        store<U64>(5328424u, 0, 4294967296ull);
        store<U64>(5328592u, 0, 0ull);
        store<U64>(5328616u, 0, 0ull);
        store<U64>(5328624u, 0, 0ull);
        store<U64>(5328632u, 0, 0ull);
        store<U64>(5328640u, 0, 0ull);
        store<U64>(5328648u, 0, 0ull);
        store<U64>(5328656u, 0, 0ull);
        store<U64>(5328452u, 0, 0ull);
        store<U64>(5328444u, 0, 0ull);
        store<U8>(5328608u, 0, 0u);
        store<U8>(5328440u, 0, 0u);
        store<U32>(5328436u, 0, 0u);
        store<U8>(5328432u, 0, 0u);
        store<U32>(5328416u, 0, 0u);
        store<U8>(5328600u, 0, 0u);
        store<U32>(5328664u, 0, 0u);
        store<U32>(5328459u, 0, 0u);
        word0 = fillmemory(5328464u, 0u, 125u);
        store<U64>(5328688u, 0, 0ull);
        store<U64>(5328672u, 0, 0ull);
        store<U64>(5328696u, 0, 0ull);
        store<U64>(5328704u, 0, 0ull);
        store<U64>(5328712u, 0, 0ull);
        store<U64>(5328720u, 0, 0ull);
        store<U64>(5328728u, 0, 0ull);
        store<U64>(5328736u, 0, 0ull);
        store<U8>(5328744u, 0, 1u);
        store<U8>(5328680u, 0, 0u);
        store<U32>(5328808u, 0, 0u);
        store<U8>(5328800u, 0, 0u);
        store<U8>(5328752u, 0, 0u);
        store<F64>(5328816u, 0, clockms());
        store<U8>(5328824u, 0, 1u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done6;
    if (!comparebytes(5328449u, 5655584u, 14u)) goto done6;
    store<U64>(5708028u, 0, 0ull);
    store<U64>(5708044u, 0, 0ull);
    value0 = load<U32>(5708036u, 0);
    word0 = value0;
    if (word0 >= 14u) {
        value0 = load<U32>(5708040u, 0);
        goto done7;
    }
    value0 = value0 ? (value0 << 1) : 64u;
    do {
        value1 = value0;
        value0 = value1 << 1;
    } while (value1 < 14u);
    value2 = load<U32>(5708040u, 0);
    value0 = allocblock(value1);
    freeblock(value2);
    store<U32>(5708040u, 0, value0);
    store<U32>(5708036u, 0, value1);
done7:;
    store<U64>(value0, 6, load<U64>(5328455u, 0));
    store<U64>(value0, 0, load<U64>(5328449u, 0));
    store<U32>(5708032u, 0, 14u);
    store<U64>(5328449u, 0, load<U64>(5655584u, 0));
    store<U64>(5328455u, 0, load<U64>(5655590u, 0));
    if (load<U32>(5708044u, 0)) {
        store<U32>(5708044u, 0, 0u);
    }
    value0 = load<U32>(5708052u, 0);
    word0 = value0;
    value3 = load<U32>(5708048u, 0);
    value2 = value3 + 14u;
    if (word0 >= value2) {
        value0 = load<U32>(5708056u, 0);
        goto done11;
    }
    value0 = value0 ? (value0 << 1) : 64u;
    do {
        value1 = value0;
        value0 = value1 << 1;
    } while (value1 < value2);
    value4 = load<U32>(5708056u, 0);
    value0 = allocblock(value1);
    copydest = copymemory(value0, value4, value3);
    freeblock(value4);
    store<U32>(5708056u, 0, copydest);
    store<U32>(5708052u, 0, value1);
done11:;
    value0 = value0 + value3;
    store<U64>(value0, 0, load<U64>(5328449u, 0));
    store<U64>(value0, 6, load<U64>(5328455u, 0));
    store<U32>(5708048u, 0, value2);
    if (load<U32>(5708032u, 0) != value2) goto done14;
    if (!value2) goto done6;
    value1 = load<U32>(5708040u, 0);
    word0 = load<U8>(value1, 0);
    value3 = load<U32>(5708056u, 0);
    if (word0 != U32(load<U8>(value3, 0))) goto done14;
    value0 = 0u;
    do {
        ++value0;
        word0 = value0;
        if (word0 == value2) goto done6;
        word0 = load<U8>((value0 + value1), 0u);
    } while (word0 == U32(load<U8>((value0 + value3), 0u)));
    if (value0 >= value2) goto done6;
done14:;
    value0 = load<U32>(5328416u, 0);
    word0 = value0;
    if (!word0) goto done6;
    word1 = load<U32>(value0, 0);
    store<U32>(5328648u, 0, load<U32>(word1, 1344));
done6:;
    return 5328416u;
}

// 原函式 1591
void owners1591(U32 arg1, U32 arg2) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 allocatedblock2;
    U32 word1, word2;
    const U32 allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    value3 = allocblock(64u);
    store<U32>(allocatedblock, 24, value3);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(value3, 0, 48u);
    store<U32>(allocatedblock, 16, 1u);
    value9 = allocatedblock + 12u;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(arg2, 11);
    value4 = S32(S8(value3)) < 0;
    word2 = load<U32>(arg2, 4);
    owners544(value9, (value4 ? word1 : arg2), (value4 ? word2 : value3));
    value10 = load<U32>(arg1, 1420);
    store<U32>(arg1, 1420, (value10 + 1u));
    arg2 = load<U32>((arg1 + 1412u), 0u);
    word0 = arg2;
    value11 = load<U32>(arg1, 1408);
    value6 = value11 + 1u;
    word1 = value6;
    if (word0 < word1) {
        arg2 = arg2 ? (arg2 << 1) : 4u;
        do {
            value3 = arg2;
            arg2 = value3 << 1;
        } while (value3 < value6);
        value7 = load<U32>((arg1 + 1416u), 0u);
        allocatedblock2 = allocblock((value3 << 4));
        value12 = load<U32>(arg1, 1408);
        if (value12) {
            value4 = 0u;
            do {
                arg2 = value4 << 4;
                value5 = allocatedblock2 + arg2;
                arg2 = arg2 + value7;
                store<U32>(value5, 0, load<U32>(arg2, 0));
                store<U32>(value5, 4, load<U32>(arg2, 4));
                store<U32>(value5, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(arg2, 12)));
                ++value4;
                word0 = value4;
            } while (word0 != value12);
        }
        freeblock(value7);
        store<U32>(arg1, 1416, allocatedblock2);
        store<U32>(arg1, 1412, value3);
    }
    arg2 = (load<U32>((arg1 + 1416u), 0u)) + (value11 << 4);
    store<U32>(arg2, 4, value9);
    store<U32>(arg2, 0, value10);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, allocatedblock);
    store<U32>(arg1, 1408, value6);
}

// 原函式 1594
void owners1594(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    arg3 = U32(load<U8>(arg3, 8));
    arg2 = U32(load<U8>(arg2, 8));
    arg4 = allocblock(64u);
    store<U32>(arg1, 8, arg4);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg4, 8, 10u);
    value4 = (arg3 & 2u) ? 50.0 : 0.0;
    value4 = (arg3 & 4u) ? (value4 + 50.0) : value4;
    decimal1 = (arg3 & 8u) ? (value4 + 50.0) : value4;
    value4 = (arg2 & 2u) ? 50.0 : 0.0;
    value4 = (arg2 & 4u) ? (value4 + 50.0) : value4;
    store<F64>(arg4, 0, (decimal1 - ((arg2 & 8u) ? (value4 + 50.0) : value4)));
}

// 原函式 1595
void owners1595(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(128);
    value5 = load<F32>(arg2, 12);
    value6 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    value9 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 4);
    store<U64>(frame, 88, 550821167104ull);
    store<U64>(frame, 80, 0ull);
    store<F32>(frame, 76, value6);
    store<F32>(frame, 72, value5);
    store<F32>(frame, 68, value10);
    store<F32>(frame, 64, value9);
    store<F32>(frame, 60, value8);
    store<F32>(frame, 56, value7);
    if (load<U8>(arg3, 416)) {
        arg2 = load<U32>(arg3, 408);
        goto done2;
    }
    owners471((frame + 96u), arg3, 0u);
    if (!load<U8>(arg3, 416)) goto done4;
    arg2 = load<U32>(arg3, 408);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    arg2 = load<U32>(frame, 96);
    store<U32>(frame, 96, 0u);
    store<U32>(arg3, 408, arg2);
    value4 = U32(load<U16>(frame, 100));
    store<U8>(arg3, 416, 1u);
    store<U16>(arg3, 412, value4);
done2:;
    if (load<U8>(6563216u, 0)) {
        value4 = load<U32>(6563212u, 0);
        goto done5;
    }
    store<U8>(frame, 112, 0u);
    store<U64>(frame, 40, load<U64>(frame, 104));
    store<U32>(frame, 48, load<U32>(frame, 112));
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 32, load<U64>(frame, 96));
    owners541((frame + 120u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 32u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value4 = load<U32>(frame, 120);
    store<U32>(6563212u, 0, value4);
done5:;
    if (arg2 == value4) {
        arg2 = load<U32>(arg3, 408);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(frame, 96, arg2);
        store<U16>(frame, 100, U32(load<U16>(arg3, 412)));
        goto done7;
    }
    recordwriters2488((frame + 96u), load<U32>(arg3, 408), (frame + 56u));
    arg2 = load<U32>(frame, 96);
    if (arg2) {
        arg3 = U32(load<U16>(arg3, 412));
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        store<U16>(frame, 100, arg3);
        store<U32>(frame, 96, arg2);
        arg3 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (arg3 - 1u));
        if (arg3 != 1u) goto done7;
        indirect371((arg2 + 4u));
        freeblock(arg2);
        goto done7;
    }
    if (load<U8>(6563216u, 0)) {
        arg2 = load<U32>(6563212u, 0);
        goto done11;
    }
    store<U8>(frame, 112, 0u);
    store<U64>(frame, 16, load<U64>(frame, 104));
    store<U32>(frame, 24, load<U32>(frame, 112));
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 8, load<U64>(frame, 96));
    owners541((frame + 120u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    arg2 = load<U32>(frame, 120);
    store<U32>(6563212u, 0, arg2);
done11:;
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
    }
    arg3 = U32(load<U8>(arg3, 412));
    store<U8>(frame, 101, 0u);
    store<U8>(frame, 100, arg3);
    store<U32>(frame, 96, arg2);
done7:;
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
    value4 = recordwriters731(arg1, (frame + 96u));
    if (load<U8>(arg1, 416)) {
        if ((frame - 312u) == arg1) goto done16;
        arg3 = load<U32>(frame, 96);
        if (arg3) {
            store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
        }
        arg2 = load<U32>(arg1, 408);
        store<U32>(arg1, 408, arg3);
        if (!arg2) goto done16;
        arg1 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done16;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done16:;
        store<U16>(value4, 412, U32(load<U16>(frame, 100)));
        goto done14;
    }
    arg2 = load<U32>(frame, 96);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
    }
    store<U32>(arg1, 408, arg2);
    store<U16>(value4, 412, U32(load<U16>(frame, 100)));
    store<U8>(arg1, 416, 1u);
done14:;
    arg1 = load<U32>(frame, 96);
    if (!arg1) goto done19;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done19;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done19:;
    clientmem::popframe(frame, 128);
}

// 原函式 1598
void owners1598(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    U64 value13 = 0, wide0;
    value7 = load<U32>(5582788u, 0);
    value10 = load<U32>(5582780u, 0);
    value8 = load<U32>(5582776u, 0);
    value2 = (input + 12u) & 4294967292u;
    allocatedblock = newblock((value2 + (input * 12u)));
    store<U32>(5582776u, 0, allocatedblock);
    value11 = allocatedblock + value2;
    store<U32>(5582780u, 0, value11);
    value5 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value5 + input), 0u, 255u);
    store<U32>(5582788u, 0, input);
    store<U32>(5582792u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(5582784u, 0)));
    if (!value7) goto branch2;
    value12 = (input & 7u) + 1u;
repeat3:;
    if (!(S32(U32(load<S8>((value6 + value8), 0u))) >= 0)) goto branch4;
    value9 = value10 + (value6 * 12u);
    value13 = load<U64>(value9, 0);
    value3 = U32(value13);
    value1 = U32((value13 >> (32ull & 63)));
    if (value1 < 4u) {
        value2 = value1;
        value4 = value2;
        word0 = value4;
        goto done5;
    }
    value4 = value1 - 4u;
    if (value4 & 4u) {
        value2 = value1;
        goto done7;
    }
    value2 = load<U32>(value3, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value1 * 1540483477u);
    value3 = value3 + 4u;
    value1 = value4;
done7:;
    if (value4 < 4u) goto done5;
    do {
        value4 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value3, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value1 = value1 - 8u;
        value4 = value1;
        word0 = value4;
    } while (value1 > 3u);
done5:;
    switch ((value4 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value2 = (U32(load<U8>(value3, 2)) << 16) ^ value2;
done12:;
    value2 = (U32(load<U8>(value3, 1)) << 8) ^ value2;
done11:;
    value2 = (value2 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done10:;
    value1 = ((value2 >> 13) ^ value2) * 1540483477u;
    value13 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value2 = U32(((value13 >> (32ull & 63)) ^ value13));
    value3 = (value2 >> 7) & input;
    value13 = load<U64>((value5 + value3), 0u);
    value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value13) {
        value1 = 0u;
        do {
            value1 = value1 + 8u;
            value3 = (value1 + value3) & input;
            value13 = load<U64>((value5 + value3), 0u);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value13;
        } while (!wide0);
    }
    value1 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & input;
    value2 = value2 & 127u;
    store<U8>((value5 + value1), 0u, value2);
    store<U8>((value5 + (value12 + ((value1 - 8u) & input))), 0u, value2);
    value1 = value11 + (value1 * 12u);
    store<U32>(value1, 8, load<U32>(value9, 8));
    store<U64>(value1, 0, load<U64>(value9, 0));
branch4:;
    ++value6;
    word0 = value6;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 1613
void owners1613(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    U64 value13 = 0, wide0;
    value7 = load<U32>(6553264u, 0);
    value10 = load<U32>(6553256u, 0);
    value8 = load<U32>(6553252u, 0);
    value2 = (input + 12u) & 4294967292u;
    allocatedblock = newblock((value2 + (input * 12u)));
    store<U32>(6553252u, 0, allocatedblock);
    value11 = allocatedblock + value2;
    store<U32>(6553256u, 0, value11);
    value5 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value5 + input), 0u, 255u);
    store<U32>(6553264u, 0, input);
    store<U32>(6553268u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(6553260u, 0)));
    if (!value7) goto branch2;
    value12 = (input & 7u) + 1u;
repeat3:;
    if (!(S32(U32(load<S8>((value6 + value8), 0u))) >= 0)) goto branch4;
    value9 = value10 + (value6 * 12u);
    value13 = load<U64>(value9, 0);
    value3 = U32(value13);
    value1 = U32((value13 >> (32ull & 63)));
    if (value1 < 4u) {
        value2 = value1;
        value4 = value2;
        word0 = value4;
        goto done5;
    }
    value4 = value1 - 4u;
    if (value4 & 4u) {
        value2 = value1;
        goto done7;
    }
    value2 = load<U32>(value3, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value1 * 1540483477u);
    value3 = value3 + 4u;
    value1 = value4;
done7:;
    if (value4 < 4u) goto done5;
    do {
        value4 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value3, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value1 = value1 - 8u;
        value4 = value1;
        word0 = value4;
    } while (value1 > 3u);
done5:;
    switch ((value4 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value2 = (U32(load<U8>(value3, 2)) << 16) ^ value2;
done12:;
    value2 = (U32(load<U8>(value3, 1)) << 8) ^ value2;
done11:;
    value2 = (value2 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done10:;
    value1 = ((value2 >> 13) ^ value2) * 1540483477u;
    value13 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value2 = U32(((value13 >> (32ull & 63)) ^ value13));
    value3 = (value2 >> 7) & input;
    value13 = load<U64>((value5 + value3), 0u);
    value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value13) {
        value1 = 0u;
        do {
            value1 = value1 + 8u;
            value3 = (value1 + value3) & input;
            value13 = load<U64>((value5 + value3), 0u);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value13;
        } while (!wide0);
    }
    value1 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & input;
    value2 = value2 & 127u;
    store<U8>((value5 + value1), 0u, value2);
    store<U8>((value5 + (value12 + ((value1 - 8u) & input))), 0u, value2);
    value1 = value11 + (value1 * 12u);
    store<U32>(value1, 8, load<U32>(value9, 8));
    store<U64>(value1, 0, load<U64>(value9, 0));
branch4:;
    ++value6;
    word0 = value6;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 1614
void owners1614(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    U64 value13 = 0, wide0;
    value7 = load<U32>(5721036u, 0);
    value10 = load<U32>(5721028u, 0);
    value8 = load<U32>(5721024u, 0);
    value2 = (input + 12u) & 4294967292u;
    allocatedblock = newblock((value2 + (input * 12u)));
    store<U32>(5721024u, 0, allocatedblock);
    value11 = allocatedblock + value2;
    store<U32>(5721028u, 0, value11);
    value5 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value5 + input), 0u, 255u);
    store<U32>(5721036u, 0, input);
    store<U32>(5721040u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(5721032u, 0)));
    if (!value7) goto branch2;
    value12 = (input & 7u) + 1u;
repeat3:;
    if (!(S32(U32(load<S8>((value6 + value8), 0u))) >= 0)) goto branch4;
    value9 = value10 + (value6 * 12u);
    value13 = load<U64>(value9, 0);
    value3 = U32(value13);
    value1 = U32((value13 >> (32ull & 63)));
    if (value1 < 4u) {
        value2 = value1;
        value4 = value2;
        word0 = value4;
        goto done5;
    }
    value4 = value1 - 4u;
    if (value4 & 4u) {
        value2 = value1;
        goto done7;
    }
    value2 = load<U32>(value3, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value1 * 1540483477u);
    value3 = value3 + 4u;
    value1 = value4;
done7:;
    if (value4 < 4u) goto done5;
    do {
        value4 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value3, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value1 = value1 - 8u;
        value4 = value1;
        word0 = value4;
    } while (value1 > 3u);
done5:;
    switch ((value4 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value2 = (U32(load<U8>(value3, 2)) << 16) ^ value2;
done12:;
    value2 = (U32(load<U8>(value3, 1)) << 8) ^ value2;
done11:;
    value2 = (value2 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done10:;
    value1 = ((value2 >> 13) ^ value2) * 1540483477u;
    value13 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value2 = U32(((value13 >> (32ull & 63)) ^ value13));
    value3 = (value2 >> 7) & input;
    value13 = load<U64>((value5 + value3), 0u);
    value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value13) {
        value1 = 0u;
        do {
            value1 = value1 + 8u;
            value3 = (value1 + value3) & input;
            value13 = load<U64>((value5 + value3), 0u);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value13;
        } while (!wide0);
    }
    value1 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & input;
    value2 = value2 & 127u;
    store<U8>((value5 + value1), 0u, value2);
    store<U8>((value5 + (value12 + ((value1 - 8u) & input))), 0u, value2);
    value1 = value11 + (value1 * 12u);
    store<U32>(value1, 8, load<U32>(value9, 8));
    store<U64>(value1, 0, load<U64>(value9, 0));
branch4:;
    ++value6;
    word0 = value6;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 1618
void owners1618(U32 input) {
    if (input) {
        owners1618(load<U32>(input, 0));
        owners1618(load<U32>(input, 4));
        textview{input, 16}.release();
        freeblock(input);
    }
}

// 原函式 1619
void owners1619(U32 input) {
    if (input) {
        owners1619(load<U32>(input, 0));
        owners1619(load<U32>(input, 4));
        textview{input, 16}.release();
        freeblock(input);
    }
}

// 原函式 1620
U32 owners1620(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    U32 copydest;
    U32 copydest6;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    value4 = load<U32>(arg2, 8);
    do {
        value3 = arg1;
        arg1 = load<U32>(value3, 16);
        word0 = arg1;
        if (word0 == 4294967295u) goto done3;
        real0 = load<F32>(value3, 0);
        value12 = real0 + (load<F32>(value3, 8) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 4);
        if (real0 > (value13 + load<F32>(arg3, 12))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 8);
            if (real0 > (value13 + load<F32>(arg3, 16))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 8);
        if (real0 > (value13 + load<F32>(arg3, 16))) {
            ++arg1;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        arg1 = arg1 + 3u;
    done6:;
        arg1 = value4 + (arg1 * 28u);
        word0 = arg1;
    } while (word0 != value3);
done5:;
    value7 = load<U32>(value3, 24);
    word0 = value7;
    if (word0 == 4294967295u) {
        value7 = owners615(arg2);
        store<U32>(value3, 24, value7);
    }
    value6 = load<U32>(arg2, 32);
    value4 = value6 + (value7 * 12u);
    arg1 = load<U32>(value4, 4);
    word0 = arg1;
    value3 = load<U32>(value4, 0);
    value5 = value3 + 1u;
    if (word0 >= value5) {
        store<U32>((load<U32>(value4, 8) + (value3 << 2)), 0u, arg3);
        goto done2;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value5);
    value7 = value6 + (value7 * 12u);
    arg1 = load<U32>(value7, 8);
    word0 = allocblock((arg2 << 2));
    value6 = value3 << 2;
    value3 = copymemory(word0, arg1, value6);
    freeblock(arg1);
    store<U32>(value4, 4, arg2);
    store<U32>(value7, 8, value3);
    store<U32>((value3 + value6), 0u, arg3);
    goto done2;
done3:;
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 == 4294967295u) {
        value5 = owners615(arg2);
        store<U32>(value3, 24, value5);
    }
    value9 = load<U32>(arg2, 32);
    value7 = value9 + (value5 * 12u);
    arg1 = load<U32>(value7, 4);
    word0 = arg1;
    value8 = load<U32>(value7, 0);
    value6 = value8 + 1u;
    if (word0 >= value6) {
        value4 = load<U32>(value7, 8);
        goto done13;
    }
    value4 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value6);
    value9 = value9 + (value5 * 12u);
    value5 = load<U32>(value9, 8);
    value4 = allocblock((arg1 << 2));
    copydest = copymemory(value4, value5, (value8 << 2));
    freeblock(value5);
    store<U32>(value7, 4, arg1);
    store<U32>(value9, 8, copydest);
done13:;
    store<U32>((value4 + (value8 << 2)), 0u, arg3);
    store<U32>(value7, 0, value6);
    word0 = 0u;
    if (value6 < 5u) goto done16;
    value4 = load<U32>(arg2, 8);
    arg1 = load<U32>(value3, 20);
    word0 = arg1;
    if (word0 != 4294967295u) {
        arg3 = 0u;
        do {
            ++arg3;
            arg1 = load<U32>((value4 + (arg1 * 28u)), 20u);
            word0 = arg1;
        } while (word0 != 4294967295u);
        word0 = 0u;
        if (arg3 > 16u) goto done16;
    }
    value7 = sdiv<S32>((value3 - value4), 28u);
    value12 = load<F32>(value3, 12) * 0.5f;
    value13 = load<F32>(value3, 8) * 0.5f;
    arg1 = load<U32>(arg2, 12);
    word0 = arg1;
    if (!word0) {
        arg3 = load<U32>(arg2, 0);
        word0 = arg3;
        if (word0 <= 4294967291u) {
            value5 = arg3 + 1u;
            arg1 = load<U32>(arg2, 4);
            word1 = arg1;
            if (arg3 < word1) {
                arg1 = value4;
                goto done22;
            }
            arg1 = arg1 ? (arg1 << 1) : 2u;
            do {
                value3 = arg1;
                arg1 = value3 << 1;
            } while (arg3 >= value3);
            arg1 = allocblock((value3 * 28u));
            copydest2 = copymemory(arg1, value4, (arg3 * 28u));
            freeblock(value4);
            store<U32>(arg2, 8, copydest2);
            store<U32>(arg2, 4, value3);
        done22:;
            arg1 = arg1 + (arg3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value3 = arg3 + 2u;
            arg1 = load<U32>(arg2, 4);
            word1 = arg1;
            if (value5 >= word1) {
                arg1 = arg1 ? (arg1 << 1) : 2u;
                do {
                    value4 = arg1;
                    arg1 = value4 << 1;
                } while (value4 <= value5);
                value6 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest3 = copymemory(arg1, value6, (value5 * 28u));
                freeblock(value6);
                store<U32>(arg2, 8, copydest3);
                store<U32>(arg2, 4, value4);
                goto done25;
            }
            arg1 = load<U32>(arg2, 8);
        done25:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value3);
            value5 = arg3 + 3u;
            arg1 = load<U32>(arg2, 4);
            word1 = arg1;
            if (value3 >= word1) {
                arg1 = arg1 ? (arg1 << 1) : 2u;
                do {
                    value4 = arg1;
                    arg1 = value4 << 1;
                } while (value3 >= value4);
                value6 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest4 = copymemory(arg1, value6, (value3 * 28u));
                freeblock(value6);
                store<U32>(arg2, 8, copydest4);
                store<U32>(arg2, 4, value4);
                goto done28;
            }
            arg1 = load<U32>(arg2, 8);
        done28:;
            arg1 = arg1 + (value3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value6 = arg3 + 4u;
            arg1 = load<U32>(arg2, 4);
            word1 = arg1;
            if (value5 >= word1) {
                arg1 = arg1 ? (arg1 << 1) : 2u;
                do {
                    value4 = arg1;
                    arg1 = value4 << 1;
                } while (value4 <= value5);
                value3 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest5 = copymemory(arg1, value3, (value5 * 28u));
                freeblock(value3);
                store<U32>(arg2, 8, copydest5);
                store<U32>(arg2, 4, value4);
                goto done31;
            }
            arg1 = load<U32>(arg2, 8);
        done31:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value6);
            value4 = load<U32>(arg2, 8);
            goto done19;
        }
        store<U32>(arg2, 0, (arg3 + 4u));
        goto done19;
    }
    word0 = (load<U32>(arg2, 20) + (arg1 << 2)) - 4u;
    arg3 = load<U32>(word0, 0);
    store<U32>(arg2, 12, (arg1 - 1u));
done19:;
    value3 = value4 + (value7 * 28u);
    store<U32>(value3, 16, arg3);
    value15 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 4);
    arg1 = value4 + (arg3 * 28u);
    store<U32>(arg1, 24, 4294967295u);
    store<U32>(arg1, 20, value7);
    store<U32>(arg1, 16, 4294967295u);
    store<F32>(arg1, 12, value12);
    store<F32>(arg1, 8, value13);
    store<F32>(arg1, 4, value14);
    store<F32>(arg1, 0, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 52, 4294967295u);
    store<U32>(arg1, 48, value7);
    store<U32>(arg1, 44, 4294967295u);
    store<F32>(arg1, 40, value12);
    store<F32>(arg1, 36, value13);
    store<F32>(arg1, 32, value14);
    value16 = value13 + value15;
    store<F32>(arg1, 28, value16);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 80, 4294967295u);
    store<U32>(arg1, 76, value7);
    store<U32>(arg1, 72, 4294967295u);
    store<F32>(arg1, 68, value12);
    store<F32>((arg1 + 64u), 0u, value13);
    value14 = value12 + value14;
    store<F32>(arg1, 60, value14);
    store<F32>(arg1, 56, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 108, 4294967295u);
    store<U32>(arg1, 104, value7);
    store<U32>(arg1, 100, 4294967295u);
    store<F32>(arg1, 96, value12);
    store<F32>(arg1, 92, value13);
    store<F32>(arg1, 88, value14);
    store<F32>(arg1, 84, value16);
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 != 4294967295u) {
        arg1 = load<U32>(arg2, 32) + (value5 * 12u);
        value6 = load<U32>(arg1, 0);
        store<U64>(arg1, 0, 0ull);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, 0u);
        arg1 = load<U32>(arg2, 40);
        word0 = arg1;
        value8 = load<U32>(arg2, 36);
        value9 = value8 + 1u;
        if (word0 >= value9) {
            arg1 = load<U32>(arg2, 44);
            goto done35;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg3 = arg1;
            arg1 = arg3 << 1;
        } while (arg3 < value9);
        value10 = load<U32>(arg2, 44);
        arg1 = allocblock((arg3 << 2));
        copydest6 = copymemory(arg1, value10, (value8 << 2));
        freeblock(value10);
        store<U32>(arg2, 44, copydest6);
        store<U32>(arg2, 40, arg3);
    done35:;
        store<U32>((arg1 + (value8 << 2)), 0u, value5);
        store<U32>(arg2, 36, value9);
        store<U32>(value3, 24, 4294967295u);
        if (value6) {
            arg1 = value4 + (value6 << 2);
            value7 = value7 * 28u;
            arg3 = value4;
            do {
                word2 = load<U32>(arg3, 0);
                value5 = owners1620(value3, arg2, word2);
                word0 = load<U32>(arg2, 8) + value7;
                value3 = value5 ? word0 : value3;
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg1);
        }
        freeblock(value4);
    }
    word0 = 1u;
done16:;
    return word0;
done2:;
    store<U32>(value4, 0, value5);
    return 0u;
}

// 原函式 1624
void owners1624() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 copydest;
    U32 word1, word2;
    frame = clientmem::pushframe(80);
    store<U32>(5664960u, 0, 0u);
    store<U32>(5664956u, 0, 0u);
    store<U32>(5664964u, 0, 0u);
    store<U32>((frame + 64u), 0u, 0u);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    strings610((frame + 32u), 391875u);
    if (load<U8>(frame, 44)) {
        if (!load<U8>(6370636u, 0)) {
            store<U64>(6370624u, 0, 0ull);
            store<U32>(6370632u, 0, 0u);
            store<U8>(6370636u, 0, 1u);
        }
        value4 = load<U8>(frame, 43);
        value1 = U32(S32((value4 << 24)) >> (24 & 31));
        if (S32(load<S8>(6370635u, 0)) >= 0) {
            if (S32(value1) >= 0) {
                store<U64>(6370624u, 0, load<U64>(frame, 32));
                store<U32>(6370632u, 0, load<U32>(frame, 40));
                goto done6;
            }
            word1 = load<U32>(frame, 32);
            word2 = load<U32>(frame, 36);
            word0 = assigninlinetext(6370624u, word1, word2);
            goto done6;
        }
        word1 = load<U32>(frame, 32);
        value1 = S32(value1) < 0;
        word2 = load<U32>(frame, 36);
        word0 = assignheaptext(6370624u, (value1 ? word1 : (frame + 32u)), (value1 ? word2 : value4));
    done6:;
        browserhooks732(391875u);
        word0 = load<U32>(6370628u, 0);
        value1 = load<U8>(6370635u, 0);
        word1 = value1;
        value1 = S32(S8(value1)) < 0;
        value5 = value1 ? word0 : word1;
        word0 = load<U32>(6370624u, 0);
        value2 = value1 ? word0 : 6370624u;
        goto done3;
    }
    if (!load<U8>(5989568u, 0)) {
        strings1259();
        store<U8>(5989568u, 0, 1u);
    }
    store<U32>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    value1 = load<U32>(5989556u, 0);
    value4 = frame + 16u;
    word1 = load<U32>(5989560u, 0);
    value3 = load<U8>(5989567u, 0);
    word2 = value3;
    value3 = S32(S8(value3)) < 0;
    value2 = value3 ? word1 : word2;
    reservetext(value4, (value2 + 19u));
    word0 = appendcstring(value4, 423588u);
    word0 = appendtextbytes(word0, (value3 ? value1 : 5989556u), value2);
    value1 = appendcstring(word0, 369280u);
    value4 = load<U32>(value1, 0);
    word1 = value1;
    value1 = load<S8>(value1, 11);
    value3 = U32(S32(value1) < 0) ? value4 : word1;
    strings788(value3, (frame + 76u), (frame + 72u));
    value2 = load<U32>(frame, 76);
    word0 = value2;
    if (!(!word0)) {
        value3 = load<U32>(frame, 72);
        if (S32(value1) < 0) {
            freeblock(value4);
        }
        value5 = value3 - value2;
    done3:;
        if (!load<U8>(frame, 44)) goto done11;
        textview{frame, 32}.release();
    done11:;
        if (!value5) goto done14;
        value4 = 0u;
        do {
            if (S32(value5) <= 0) goto done18;
            value9 = value2 + value5;
            value3 = value5;
            value1 = value2;
            do {
                value1 = recordreaders492(value1, 10u, value3);
                word0 = value1;
                if (!word0) goto done18;
                if (!(U32(load<U8>(value1, 0)) != 10u)) goto branch20;
                ++value1;
                value3 = value9 - value1;
                word0 = value3;
            } while (S32(word0) > 0);
            goto done18;
        branch20:;
            if (value1 == value9) goto done18;
            value9 = value1 - value2;
            word0 = value9;
            if (!(word0 != 4294967295u)) {
            done18:;
                value1 = load<U8>(value2, 0);
                word0 = value1;
                if (word0 == 35u) goto done16;
                if (value1 == 9u) {
                    --value5;
                    value8 = value2 + 1u;
                    value3 = value7 + 1u;
                    word0 = value3;
                    if (word0 <= value6) {
                        value1 = value4;
                        goto done22;
                    }
                    value1 = value6 ? (value6 << 1) : 8u;
                    do {
                        value2 = value1;
                        value1 = value2 << 1;
                    } while (value2 < value3);
                    value1 = allocblock((value2 << 3));
                    copydest = copymemory(value1, value4, (value7 << 3));
                    freeblock(value4);
                    store<U32>(frame, 64, copydest);
                    store<U32>(frame, 60, value2);
                done22:;
                    value1 = value1 + (value7 << 3);
                    store<U32>(value1, 4, value5);
                    store<U32>(value1, 0, value8);
                    store<U32>(frame, 56, value3);
                    value7 = value3;
                    goto done16;
                }
                if (value7) {
                    owners1580((frame + 48u));
                    freeblock(load<U32>(frame, 64));
                    store<U32>(frame, 64, 0u);
                    store<U64>(frame, 56, 0ull);
                }
                store<U32>(frame, 52, value5);
                store<U32>(frame, 48, value2);
                goto done14;
            }
            value10 = U32(value5 < value9) ? value5 : value9;
            word0 = value10;
            if (!word0) goto done26;
            value1 = load<U8>(value2, 0);
            word0 = value1;
            if (word0 == 35u) goto done26;
            if (value1 == 9u) {
                value7 = value8 + 1u;
                word0 = value7;
                if (word0 > value6) {
                    value3 = value6 ? (value6 << 1) : 8u;
                    do {
                        value6 = value3;
                        value3 = value6 << 1;
                    } while (value6 < value7);
                    word0 = allocblock((value6 << 3));
                    value1 = copymemory(word0, value4, (value8 << 3));
                    freeblock(value4);
                    store<U32>(frame, 64, value1);
                    store<U32>(frame, 60, value6);
                    value4 = value1;
                }
                value1 = value4 + (value8 << 3);
                store<U32>(value1, 4, (value10 - 1u));
                store<U32>(value1, 0, (value2 + 1u));
                store<U32>(frame, 56, value7);
                value8 = value7;
                goto done26;
            }
            if (value8) {
                owners1580((frame + 48u));
                freeblock(load<U32>(frame, 64));
                store<U32>(frame, 64, 0u);
                store<U64>(frame, 56, 0ull);
                value6 = 0u;
                value4 = 0u;
                value7 = 0u;
            }
            store<U32>(frame, 52, value10);
            store<U32>(frame, 48, value2);
            value8 = 0u;
        done26:;
            value1 = value9 + 1u;
            value2 = value2 + value1;
            value5 = value5 - value1;
        } while (value5);
    done16:;
        if (!value7) {
        done14:;
            word0 = load<U32>((frame + 64u), 0u);
            goto done12;
        }
        owners1580((frame + 48u));
        freeblock((load<U32>((frame + 64u), 0u)));
        word0 = 0u;
    done12:;
        freeblock(word0);
        clientmem::popframe(frame, 80);
        return;
    }
    store<U32>(frame, 0, value3);
    browserhooks436(377788u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1626
U32 owners1626(U32 arg1, U64 arg2, U32 arg3, U64 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value14 = 0, word0, word1;
    U32 allocatedblock;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, arg2);
    browserhooks2576((frame + 8u), (arg1 + 48u), (frame + 24u));
    word0 = load<U32>(frame, 12);
    store<U64>(word0, 12, load<U64>(arg3, 0));
    value5 = load<U32>(arg1, 40);
    word0 = value5;
    value9 = load<U32>(arg1, 36);
    value11 = value9 + 1u;
    if (word0 < value11) {
        value5 = value5 ? (value5 << 1) : 1u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value11);
        value12 = load<U32>(arg1, 44);
        allocatedblock = allocblock((value8 * 44u));
        if (load<U32>(arg1, 36)) {
            do {
                value5 = value14 * 44u;
                value6 = allocatedblock + value5;
                value5 = value5 + value12;
                store<U64>(value6, 0, load<U64>(value5, 0));
                store<U16>(value6, 16, U32(load<U16>(value5, 16)));
                store<U64>(value6, 8, load<U64>(value5, 8));
                store<U32>(value6, 28, load<U32>(value5, 28));
                store<U64>(value6, 20, load<U64>(value5, 20));
                store<U64>(value5, 20, 0ull);
                store<U32>(value5, 28, 0u);
                store<U32>(value6, 32, load<U32>(value5, 32));
                store<U32>(value6, 36, load<U32>(value5, 36));
                store<U32>(value6, 40, load<U32>(value5, 40));
                store<U32>(value5, 40, 0u);
                store<U64>(value5, 32, 0ull);
                value6 = load<U32>(value5, 40);
                value10 = load<U32>(value5, 32);
                if (value10) {
                    value10 = value6 + (value10 * 12u);
                    do {
                        textview{value6}.release();
                        value6 = value6 + 12u;
                        word0 = value6;
                    } while (word0 != value10);
                    value6 = load<U32>(value5, 40);
                }
                store<U32>(value5, 32, 0u);
                freeblock(value6);
                textview{value5, 20}.release();
                ++value14;
                word0 = value14;
            } while (word0 < load<U32>(arg1, 36));
        }
        freeblock(value12);
        store<U32>(arg1, 44, allocatedblock);
        store<U32>(arg1, 40, value8);
    }
    value6 = load<U32>(arg1, 44);
    value8 = value6 + (value9 * 44u);
    store<U64>(value8, 0, 0ull);
    store<U64>(value8, 24, 0ull);
    store<U64>(value8, 16, 0ull);
    store<U64>(value8, 32, 0ull);
    value5 = 0u;
    store<U32>(value8, 40, 0u);
    store<U64>(value8, 8, 0ull);
    store<U32>(value8, 4, 1120403456u);
    store<U8>(value8, 3, 255u);
    store<U16>(value8, 1, 65535u);
    store<U64>(value8, 20, 0ull);
    store<U64>(value8, 28, 0ull);
    store<U64>(value8, 36, 0ull);
    store<U32>(arg1, 36, value11);
    store<U64>(value8, 8, load<U64>(arg3, 0));
    if (!load<U8>(5328408u, 0)) {
        store<U64>(5328388u, 0, 0ull);
        store<U32>(5328384u, 0, 4429664u);
        store<U32>(5328404u, 0, 0u);
        store<U32>(5328396u, 0, 0u);
        arg1 = (frame + 24u) | 4u;
        do {
            store<U16>(frame, 22, value5);
            arg3 = (value5 << 2) + 4611024u;
            store<U32>(frame, 24, arg3);
            store<U32>(frame, 28, (frame + 22u));
            strings2566((frame + 8u), load<U32>(arg3, 0), (frame + 24u), arg1);
            ++value5;
            word0 = value5;
        } while (word0 != 30u);
        store<U8>(5328408u, 0, 1u);
    }
    arg3 = U32((arg4 >> (32ull & 63)));
    value5 = U32(arg4);
    buffers2586((frame + 8u), arg4);
    word0 = load<U32>(frame, 8);
    word1 = load<U32>(5328384u, 0);
    if (word0 != (word1 + load<U32>(5328396u, 0))) {
        arg1 = value6 + (value9 * 44u);
        word1 = load<U32>(frame, 12);
        store<U16>(arg1, 16, U32(load<U16>(word1, 8)));
        assigntextbytes((value8 + 20u), value5, arg3);
        if (arg5 != (arg1 + 32u)) {
            value5 = load<U32>(arg1, 40);
            arg3 = load<U32>(arg1, 32);
            if (arg3) {
                arg3 = value5 + (arg3 * 12u);
                do {
                    textview{value5}.release();
                    value5 = value5 + 12u;
                    word0 = value5;
                } while (word0 != arg3);
                value5 = load<U32>(arg1, 40);
            }
            store<U32>(arg1, 32, 0u);
            freeblock(value5);
            store<U32>(arg1, 32, 0u);
            arg3 = value6 + (value9 * 44u);
            store<U32>(arg3, 36, 0u);
            store<U32>(arg1, 40, 0u);
            store<U32>(arg1, 32, load<U32>(arg5, 0));
            store<U32>(arg3, 36, load<U32>(arg5, 4));
            store<U32>(arg1, 40, load<U32>(arg5, 8));
            store<U32>(arg5, 8, 0u);
            store<U64>(arg5, 0, 0ull);
        }
        clientmem::popframe(frame, 32);
        return value8;
    }
    store<U32>(frame, 4, value5);
    store<U32>(frame, 0, arg3);
    browserhooks436(377248u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1628
void owners1628(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 word1;
    value5 = load<U32>(arg1, 8);
    word1 = value5;
    value4 = load<U32>(arg1, 0);
    if (arg2 == (word1 + (value4 << 3))) {
        arg2 = load<U32>(arg1, 4);
        word0 = arg2;
        value6 = value4 + 1u;
        if (word0 >= value6) {
            value3 = value5;
            goto done3;
        }
        value3 = arg2 ? (arg2 << 1) : 8u;
        do {
            arg2 = value3;
            value3 = arg2 << 1;
        } while (arg2 < value6);
        value3 = allocblock((arg2 << 3));
        copydest = copymemory(value3, value5, (value4 << 3));
        freeblock(value5);
        store<U32>(arg1, 8, copydest);
        store<U32>(arg1, 4, arg2);
    done3:;
        store<U64>((value3 + (value4 << 3)), 0u, load<U64>(arg3, 0));
        store<U32>(arg1, 0, value6);
        return;
    }
    value6 = U32(S32((arg2 - value5)) >> (3 & 31));
    arg2 = load<U32>(arg1, 4);
    word0 = arg2;
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = value5;
        goto done6;
    }
    value3 = arg2 ? (arg2 << 1) : 8u;
    do {
        arg2 = value3;
        value3 = arg2 << 1;
    } while (arg2 < value7);
    value3 = allocblock((arg2 << 3));
    copydest2 = copymemory(value3, value5, (value4 << 3));
    freeblock(value5);
    store<U32>(arg1, 8, copydest2);
    store<U32>(arg1, 4, arg2);
    value4 = load<U32>(arg1, 0);
done6:;
    arg2 = value3 + (value4 << 3);
    word0 = arg2;
    arg2 = arg2 - 8u;
    store<U64>(word0, 0, load<U64>(arg2, 0));
    value3 = value3 + (value6 << 3);
    if (arg2 != value3) {
        do {
            word0 = arg2;
            arg2 = arg2 - 8u;
            store<U64>(word0, 0, load<U64>(arg2, 0));
        } while (arg2 != value3);
    }
    store<U64>(value3, 0, load<U64>(arg3, 0));
    store<U32>(arg1, 0, (load<U32>(arg1, 0) + 1u));
}

// 原函式 1637
void owners1637(U32 input) {
    U64 value1 = 0, wide2, wide0;
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    F32 value13 = 0;
    value6 = load<U32>(4649496u, 0);
    value9 = load<U32>(4649488u, 0);
    value7 = load<U32>(4649484u, 0);
    value4 = (input + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value4 + (input * 12u)));
    store<U32>(4649484u, 0, allocatedblock);
    value10 = allocatedblock + value4;
    store<U32>(4649488u, 0, value10);
    value3 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value3 + input), 0u, 255u);
    store<U32>(4649496u, 0, input);
    store<U32>(4649500u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(4649492u, 0)));
    if (value6) {
        value11 = (input & 7u) + 1u;
        value4 = 0u;
        do {
            if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) {
                value8 = value9 + (value4 * 12u);
                value13 = load<F32>(value8, 0);
                wide2 = U64(U32(__builtin_bit_cast(U32, value13))) * 3432918353ull;
                value1 = U32(value13 == 0.0f) ? 0ull : wide2;
                value12 = U32(((value1 >> (32ull & 63)) ^ value1));
                value2 = (value12 >> 7) & input;
                value1 = load<U64>((value3 + value2), 0u);
                value1 = (value1 & ((value1 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value1) {
                    value5 = 0u;
                    do {
                        value5 = value5 + 8u;
                        value2 = (value5 + value2) & input;
                        value1 = load<U64>((value3 + value2), 0u);
                        value1 = (value1 & ((value1 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value1;
                    } while (!wide0);
                }
                value2 = ((U32(U64(__builtin_ctzg(value1, 64))) >> 3) + value2) & input;
                value5 = value12 & 127u;
                store<U8>((value3 + value2), 0u, value5);
                store<U8>((value3 + (value11 + ((value2 - 8u) & input))), 0u, value5);
                value2 = value10 + (value2 * 12u);
                store<U32>(value2, 8, load<U32>(value8, 8));
                store<U64>(value2, 0, load<U64>(value8, 0));
            }
            ++value4;
            word0 = value4;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 1638
void owners1638(U32 arg1, U64 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 word0;
    U32 copydest2;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = clientstate::commandcapacity::get();
    word0 = value4;
    value8 = clientstate::commandbytes::get();
    value6 = value8 + 1u;
    if (word0 >= value6) {
        value4 = clientstate::commanddata::get();
        goto done3;
    }
    value4 = value4 ? (value4 << 1) : 64u;
    do {
        value5 = value4;
        value4 = value5 << 1;
    } while (value5 < value6);
    value7 = clientstate::commanddata::get();
    value4 = allocblock(value5);
    copydest = copymemory(value4, value7, value8);
    freeblock(value7);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value5);
done3:;
    store<U8>((value4 + value8), 0u, 40u);
    clientstate::commandbytes::set(value6);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = clientstate::commandcapacity::get();
    word0 = value4;
    value7 = value8 + 5u;
    if (word0 >= value7) {
        value4 = clientstate::commanddata::get();
        goto done7;
    }
    value4 = value4 ? (value4 << 1) : 64u;
    do {
        value5 = value4;
        value4 = value5 << 1;
    } while (value5 < value7);
    value9 = clientstate::commanddata::get();
    value4 = allocblock(value5);
    copydest2 = copymemory(value4, value9, value6);
    freeblock(value9);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value5);
done7:;
    store<U32>((value4 + value6), 0u, arg1);
    clientstate::commandbytes::set(value7);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = value8 + 9u;
    if (word0 >= value5) {
        value4 = clientstate::commanddata::get();
        goto done11;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value5);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest3 = copymemory(value4, value6, value7);
    freeblock(value6);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(arg1);
done11:;
    store<F32>((value4 + value7), 0u, arg3);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value8 = value8 + 13u;
    if (word0 >= value8) {
        value4 = clientstate::commanddata::get();
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest4 = copymemory(value4, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(arg1);
done15:;
    store<F32>((value4 + value5), 0u, arg4);
    clientstate::commandbytes::set(value8);
    owners544(4648940u, U32(arg2), (U32((arg2 >> (32ull & 63)))));
}

// 原函式 1639
void owners1639(U32 arg1, U64 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 word0;
    U32 copydest2;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = clientstate::commandcapacity::get();
    word0 = value4;
    value8 = clientstate::commandbytes::get();
    value6 = value8 + 1u;
    if (word0 >= value6) {
        value4 = clientstate::commanddata::get();
        goto done3;
    }
    value4 = value4 ? (value4 << 1) : 64u;
    do {
        value5 = value4;
        value4 = value5 << 1;
    } while (value5 < value6);
    value7 = clientstate::commanddata::get();
    value4 = allocblock(value5);
    copydest = copymemory(value4, value7, value8);
    freeblock(value7);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value5);
done3:;
    store<U8>((value4 + value8), 0u, 41u);
    clientstate::commandbytes::set(value6);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = clientstate::commandcapacity::get();
    word0 = value4;
    value7 = value8 + 5u;
    if (word0 >= value7) {
        value4 = clientstate::commanddata::get();
        goto done7;
    }
    value4 = value4 ? (value4 << 1) : 64u;
    do {
        value5 = value4;
        value4 = value5 << 1;
    } while (value5 < value7);
    value9 = clientstate::commanddata::get();
    value4 = allocblock(value5);
    copydest2 = copymemory(value4, value9, value6);
    freeblock(value9);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value5);
done7:;
    store<U32>((value4 + value6), 0u, arg1);
    clientstate::commandbytes::set(value7);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = value8 + 9u;
    if (word0 >= value5) {
        value4 = clientstate::commanddata::get();
        goto done11;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value5);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest3 = copymemory(value4, value6, value7);
    freeblock(value6);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(arg1);
done11:;
    store<F32>((value4 + value7), 0u, arg3);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value8 = value8 + 13u;
    if (word0 >= value8) {
        value4 = clientstate::commanddata::get();
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest4 = copymemory(value4, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(arg1);
done15:;
    store<F32>((value4 + value5), 0u, arg4);
    clientstate::commandbytes::set(value8);
    owners544(4648940u, U32(arg2), (U32((arg2 >> (32ull & 63)))));
}

// 原函式 1643
void owners1643(U32 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, word0;
    frame = clientmem::pushframe(16);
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
    store<F32>(frame, 12, (F32((arg3 + arg5))));
    store<F32>(frame, 8, (F32((arg2 + arg4))));
    store<F32>(frame, 4, F32(arg3));
    store<F32>(frame, 0, F32(arg2));
    word0 = recordwriters519(arg1, frame, 0u, 0u);
    if (load<U8>(arg1, 416)) {
        value6 = load<U32>(arg1, 408);
        if (!value6) goto done3;
        value7 = load<U32>(value6, 0);
        store<U32>(value6, 0, (value7 - 1u));
        if (value7 != 1u) goto done3;
        indirect371((value6 + 4u));
        freeblock(value6);
    done3:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value6 = load<U32>(arg1, 420);
        if (value6 != 4294967295u) {
            releasepathid(value6);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1651
void owners1651(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (arg3 <= (1073741806u - arg2)) {
        value9 = textview{arg1}.data();
        value10 = 1073741807u;
        if (arg2 <= 536870886u) {
            store<U32>(frame, 8, (arg2 << 1));
            store<U32>(frame, 12, (arg2 + arg3));
            word2 = load<U32>(frame, 12);
            word2 = word2 < load<U32>(frame, 8);
            arg3 = load<U32>((word2 ? (frame + 8u) : (frame + 12u)), 0u);
            word0 = arg3;
            if (word0 >= 2u) {
                arg3 = (arg3 + 4u) & 4294967292u;
                word0 = arg3;
                --arg3;
                word0 = U32(arg3 == 2u) ? word0 : arg3;
                goto done4;
            }
            word0 = 1u;
        done4:;
            value10 = word0 + 1u;
        }
        arg3 = owners863(value10);
        if (arg5) {
            recordwriters810(arg3, value9, arg5);
        }
        if (arg7) {
            recordwriters810((arg3 + (arg5 << 2)), arg8, arg7);
        }
        value11 = arg5 + arg6;
        arg8 = arg4 - value11;
        if (arg4 != value11) {
            arg4 = arg5 << 2;
            recordwriters810(((arg3 + arg4) + (arg7 << 2)), ((arg4 + value9) + (arg6 << 2)), arg8);
        }
        if (arg2 != 1u) {
            freeblock(value9);
        }
        store<U32>(arg1, 0, arg3);
        store<U32>(arg1, 8, (value10 | 2147483648u));
        word0 = arg1;
        arg1 = (arg5 + arg7) + arg8;
        store<U32>(word0, 4, arg1);
        store<U32>((arg3 + (arg1 << 2)), 0u, 0u);
        clientmem::popframe(frame, 16);
        return;
    }
    actions630();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1656
U32 owners1656(U32 input) {
    U32 value1 = 0;
    store<U32>(input, 0, 4602204u);
    value1 = load<U32>(input, 8);
    if (!value1) goto done2;
    if (!load<U8>(input, 12)) goto done2;
    freeblock(value1);
done2:;
    return input;
}

// 原函式 1670
void owners1670(U32 input) {
    freeblock(recordreaders1315(input));
}

// 原函式 1672
void owners1672(U32 arg1, U32 arg2, U32 arg3) {
    if (arg1 == arg2) {
        store<U8>(arg2, 120, 0u);
        goto done2;
    }
    freeblock(arg2);
done2:;
}

// 原函式 1680
void owners1680(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    value6 = 1073741807u;
    if (arg3 <= (1073741807u - arg2)) {
        value7 = textview{arg1}.data();
        if (arg2 <= 536870886u) {
            store<U32>(frame, 8, (arg2 << 1));
            store<U32>(frame, 12, (arg2 + arg3));
            word2 = load<U32>(frame, 12);
            word2 = word2 < load<U32>(frame, 8);
            arg3 = load<U32>((word2 ? (frame + 8u) : (frame + 12u)), 0u);
            word0 = arg3;
            if (word0 >= 2u) {
                arg3 = (arg3 + 4u) & 4294967292u;
                word0 = arg3;
                --arg3;
                word0 = U32(arg3 == 2u) ? word0 : arg3;
                goto done4;
            }
            word0 = 1u;
        done4:;
            value6 = word0 + 1u;
        }
        arg3 = owners863(value6);
        if (arg5) {
            recordwriters810(arg3, value7, arg5);
        }
        if (arg4 != arg5) {
            value8 = arg5 << 2;
            recordwriters810((arg3 + value8), (value7 + value8), (arg4 - arg5));
        }
        if (arg2 != 1u) {
            freeblock(value7);
        }
        store<U32>(arg1, 0, arg3);
        store<U32>(arg1, 8, (value6 | 2147483648u));
        clientmem::popframe(frame, 16);
        return;
    }
    actions630();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1719
void owners1719(U32 input) {
    U32 word0;
    word0 = U32(U32(U32(input != 0u) & U32(input != 4609868u)) & U32(input != 4609892u)) & U32(input != 6579620u);
    if (word0 & U32(input != 6579644u)) {
        freeblock(input);
    }
}

// 原函式 1732
void owners1732(U32 input) {
    freeblock(values1328(input));
}

// 原函式 1783
void owners1783(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0;
    U64 value11 = 0;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value7 = load<U32>(arg1, 0);
    value10 = value7 + 1u;
    if (word0 >= value10) {
        value5 = load<U32>(arg1, 8);
        goto done2;
    }
    value3 = value3 ? (value3 << 1) : 4u;
    do {
        value6 = value3;
        value3 = value6 << 1;
    } while (value6 < value10);
    value8 = load<U32>(arg1, 8);
    value5 = allocblock((value6 << 4));
    if (value7) {
        do {
            value3 = value9 << 4;
            value4 = value5 + value3;
            value3 = value3 + value8;
            store<U32>(value4, 0, load<U32>(value3, 0));
            store<U32>(value4, 4, load<U32>(value3, 4));
            store<U32>(value4, 8, load<U32>(value3, 8));
            store<U32>(value4, 12, load<U32>(value3, 12));
            store<U32>(value3, 12, 0u);
            store<U64>(value3, 4, 0ull);
            ++value9;
            word0 = value9;
        } while (word0 != value7);
    }
    freeblock(value8);
    store<U32>(arg1, 8, value5);
    store<U32>(arg1, 4, value6);
done2:;
    value3 = 4u;
    value6 = value5 + (value7 << 4);
    store<U32>(value6, 0, load<U32>(arg2, 0));
    value11 = load<U64>(arg3, 0);
    store<U64>(value6, 8, 0ull);
    value5 = U32((value11 >> (32ull & 63)));
    if (value5) {
        value7 = U32(value11);
        do {
            arg2 = value3;
            value3 = arg2 << 1;
        } while (arg2 < value5);
        arg3 = allocblock((arg2 << 4));
        store<U32>(value6, 8, arg2);
        store<U32>(value6, 12, arg3);
        store<U32>(value6, 4, value5);
        value6 = 0u;
        value3 = 0u;
        if ((value5 - 1u) >= 3u) {
            value9 = value5 & 4294967292u;
            do {
                arg2 = value3 << 4;
                value4 = arg3 + arg2;
                value8 = arg2 + value7;
                store<U64>(value4, 0, load<U64>(value8, 0));
                store<U64>(value4, 8, load<U64>(value8, 8));
                value4 = arg2 | 16u;
                value8 = arg3 + value4;
                value4 = value4 + value7;
                store<U64>(value8, 8, load<U64>(value4, 8));
                store<U64>(value8, 0, load<U64>(value4, 0));
                value4 = arg2 | 32u;
                value8 = arg3 + value4;
                value4 = value4 + value7;
                store<U64>(value8, 8, load<U64>(value4, 8));
                store<U64>(value8, 0, load<U64>(value4, 0));
                arg2 = arg2 | 48u;
                value4 = arg3 + arg2;
                arg2 = arg2 + value7;
                store<U64>(value4, 8, load<U64>(arg2, 8));
                store<U64>(value4, 0, load<U64>(arg2, 0));
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value9);
        }
        arg2 = value5 & 3u;
        if (arg2) {
            do {
                value5 = value3 << 4;
                value9 = arg3 + value5;
                value5 = value5 + value7;
                store<U64>(value9, 0, load<U64>(value5, 0));
                store<U64>(value9, 8, load<U64>(value5, 8));
                ++value3;
                ++value6;
                word0 = value6;
            } while (word0 != arg2);
        }
        store<U32>(arg1, 0, value10);
        return;
    }
    store<U32>(value6, 4, 0u);
    store<U32>(arg1, 0, value10);
}

// 原函式 1830
U32 owners1830(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word3;
    frame = clientmem::pushframe(16);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 4ull);
    value5 = load<U32>(arg1, 0);
    do {
        if (load<U32>(value5, 244)) {
            word3 = load<U8>(value5, 253);
            store<U8>(value5, 256, (word3 ? arg2 : arg3));
            if (S32(load<U32>(frame, 8)) > S32(value3)) {
                ++value3;
                store<U32>(frame, 12, value3);
                goto done4;
            }
            browserhooks506(frame, value3, 1u, 0u);
            value3 = load<U32>(frame, 12);
            value6 = load<U32>(frame, 4);
        done4:;
            store<U32>(((value6 + (value3 << 2)) - 4u), 0u, value5);
        }
        value5 = load<U32>(value5, 220);
    } while (value5);
    if (value3) {
        if (S32(value3) >= 2) {
            arg3 = value3 & 1073741823u;
            word0 = 64u - (U32(__builtin_clzg((arg3 - 2u), 32)) << 1);
            arg2 = load<U32>(frame, 4);
            recordwriters1829(word0, arg2, arg3);
            arg3 = load<U32>(arg2, 0);
            store<U32>(load<U32>(arg3, 0), 8u, arg3);
            store<U32>(arg1, 0, arg3);
            value5 = 1u;
            do {
                value6 = load<U32>((arg2 + (value5 << 2)), 0u);
                store<U32>(arg3, 220, value6);
                arg3 = value6;
                ++value5;
                word0 = value5;
            } while (word0 != value3);
            goto done10;
        }
        if (value3 != 1u) goto done6;
        arg2 = load<U32>(frame, 4);
        value6 = load<U32>(arg2, 0);
        store<U32>(load<U32>(value6, 0), 8u, value6);
        store<U32>(arg1, 0, value6);
    done10:;
        store<U32>(value6, 220, 0u);
        goto done8;
    }
    arg2 = load<U32>(frame, 4);
    word0 = arg2;
    if (!(!word0)) {
    done8:;
        freeblock(arg2);
    }
    clientmem::popframe(frame, 16);
    return U32(value3 != 0u);
done6:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1859
U32 owners1859(U32 arg1, U32 arg2, U32 arg3, F64 arg4, F64 arg5, F64 arg6, F64 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, frame = 0, value18 = 0, word0;
    U32 word1, word2, word3;
    F64 value19 = 0, value20 = 0, value21 = 0, value22 = 0, decimal0, decimal1;
    F64 decimal2;
    frame = clientmem::pushframe(16);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 4ull);
    value8 = load<U32>(arg1, 4);
    word0 = value8;
    if (!word0) goto done2;
    if (!recordwriters1858(value8, arg2, arg3, arg4, arg5, arg6, arg7, frame)) {
        value16 = 1u;
        goto done2;
    }
    value8 = load<U32>(arg1, 0);
    word0 = value8;
    if (!word0) goto done4;
    if (recordwriters1858(value8, arg2, arg3, arg4, arg5, arg6, arg7, frame)) goto done4;
    value16 = 1u;
    goto done2;
done4:;
    value11 = load<U32>(frame, 12);
    word0 = value11;
    if (!word0) goto done5;
    if (S32(value11) > 0) {
        word0 = load<U32>(frame, 4);
        value14 = load<U32>(word0, 0);
        if (value11 == 1u) goto done5;
        value9 = arg1 + 4u;
        value13 = 1u;
        do {
            word0 = load<U32>(value14, 4);
            decimal0 = load<F64>(word0, 0);
            word1 = load<U32>(frame, 4) + (value13 << 2);
            value10 = load<U32>(word1, 0);
            value8 = load<U32>(value10, 4);
            word1 = value8;
            if (decimal0 > load<F64>(word1, 0)) {
                store<U32>(value14, 4, value8);
                store<U8>(value8, 26, 1u);
            }
            word0 = load<U32>(value14, 8);
            decimal0 = load<F64>(word0, 0);
            value8 = load<U32>(value10, 8);
            word1 = value8;
            if (decimal0 < load<F64>(word1, 0)) {
                store<U32>(value14, 8, value8);
                store<U8>(value8, 26, 1u);
            }
            value8 = load<U32>(value10, 12);
            value19 = load<F64>(value8, 0);
            word0 = load<U32>(value14, 12);
            value21 = load<F64>(word0, 0);
            decimal0 = value21;
            word1 = load<U32>(value14, 16);
            value20 = load<F64>(word1, 0);
            decimal1 = value20;
            if (decimal0 > decimal1) {
                if (value19 > value21) goto done11;
                goto done10;
            }
            if (!U32(value19 < value21)) goto done10;
        done11:;
            store<U32>(value14, 12, value8);
            store<U8>(value8, 26, 1u);
            value21 = value19;
        done10:;
            value8 = load<U32>(value10, 16);
            value19 = load<F64>(value8, 0);
            if (value20 < value21) {
                if (value19 < value20) goto done14;
                goto done13;
            }
            if (!U32(value19 > value20)) goto done13;
        done14:;
            store<U32>(value14, 16, value8);
            store<U8>(value8, 26, 1u);
        done13:;
            value16 = value9;
            value12 = load<U32>(arg1, 0);
            word0 = value12;
            if (!word0) goto done18;
            value8 = arg1;
            if (value10 == value12) goto done17;
            do {
                value8 = value12;
                value12 = load<U32>(value8, 0);
                word0 = value12;
                if (!word0) goto done18;
            } while (value10 != value12);
            goto done17;
        done18:;
            do {
                value8 = value16;
                value16 = load<U32>(value8, 0);
                if (!value16) goto done16;
            } while (value10 != value16);
        done17:;
            store<U32>(value8, 0, load<U32>(value10, 0));
        done16:;
            ++value13;
            word1 = value13;
        } while (value11 != word1);
        goto done5;
    }
    __builtin_trap();
done5:;
    value11 = indirect816(arg2, arg4, arg3);
    value12 = indirect816(arg2, arg5, arg3);
    if (!value14) goto done21;
    if (!value11) goto done21;
    if (!value12) goto done21;
    value21 = load<F64>(value11, 0);
    value19 = load<F64>(value12, 0);
    value9 = value21 > value19;
    value16 = value9 ? value12 : value11;
    word0 = load<U32>(value16, 16);
    word0 = load<U32>(word0, 32);
    value8 = load<U32>(value14, 4);
    word1 = load<U32>(value8, 16);
    if (word0 == load<U32>(word1, 32)) {
        decimal0 = load<F64>(value8, 0);
        if (!U32(decimal0 <= load<F64>(value16, 0))) goto done21;
        word0 = load<U32>(value14, 8);
        decimal0 = load<F64>(word0, 0);
        goto done22;
    }
    decimal0 = load<F64>(value16, 0);
    word1 = load<U32>(value14, 16);
    value22 = load<F64>(word1, 0);
    decimal1 = value22;
    word2 = load<U32>(value14, 12);
    value20 = load<F64>(word2, 0);
    decimal2 = value20;
    value8 = value20 > value22;
    word3 = value8;
    if (!U32(decimal0 >= (word3 ? decimal1 : decimal2))) goto done21;
    decimal0 = value8 ? value20 : value22;
done22:;
    if (!U32(decimal0 >= (value9 ? value21 : value19))) goto done21;
    value16 = 1u;
    goto done2;
done21:;
    value16 = 0u;
    if (U32(value11 == value12) ? value11 : 0u) goto done2;
    value8 = indirect816(arg3, arg6, arg2);
    value13 = indirect816(arg3, arg7, arg2);
    if (!value14) goto done24;
    if (!value8) goto done24;
    if (!value13) goto done24;
    value21 = load<F64>(value8, 0);
    value19 = load<F64>(value13, 0);
    value10 = value21 > value19;
    value15 = value10 ? value13 : value8;
    word0 = load<U32>(value15, 16);
    word0 = load<U32>(word0, 32);
    value9 = load<U32>(value14, 4);
    word1 = load<U32>(value9, 16);
    if (word0 == load<U32>(word1, 32)) {
        decimal0 = load<F64>(value9, 0);
        if (!U32(decimal0 <= load<F64>(value15, 0))) goto done24;
        word0 = load<U32>(value14, 8);
        decimal0 = load<F64>(word0, 0);
        goto done25;
    }
    decimal0 = load<F64>(value15, 0);
    word1 = load<U32>(value14, 16);
    value22 = load<F64>(word1, 0);
    decimal1 = value22;
    word2 = load<U32>(value14, 12);
    value20 = load<F64>(word2, 0);
    decimal2 = value20;
    value9 = value20 > value22;
    word3 = value9;
    if (!U32(decimal0 >= (word3 ? decimal1 : decimal2))) goto done24;
    decimal0 = value9 ? value20 : value22;
done25:;
    if (!U32(decimal0 >= (value10 ? value21 : value19))) goto done24;
    value16 = 1u;
    goto done2;
done24:;
    if (value11) {
        if (load<U8>(value11, 24)) goto done2;
    }
    if (value8) {
        if (load<U8>(value8, 24)) goto done2;
    }
    if (value12) {
        if (load<U8>(value12, 24)) goto done2;
    }
    if (value13) {
        if (load<U8>(value13, 24)) goto done2;
    }
    value9 = 0u;
    if (!value11) {
        value9 = indirect816(arg2, arg4, 0u);
    }
    if (value12) goto done32;
    value10 = indirect816(arg2, arg5, 0u);
    word2 = value10;
    if (U32(word2 == value9) ? value9 : 0u) goto done2;
    if (!value10) goto done32;
    if (value10 == value11) goto done2;
    value15 = value9 ? value9 : value11;
    value9 = value10;
    do {
        value9 = load<U32>(value9, 20);
        word1 = value9;
    } while (U32(value10 != word1) & U32(value9 != value15));
    if (value9 != value10) goto done2;
done32:;
    value10 = 0u;
    value15 = 0u;
    if (!value8) {
        value15 = indirect816(arg3, arg6, 0u);
    }
    if (!value13) {
        value10 = indirect816(arg3, arg7, 0u);
    }
    if (U32(value10 == value15) ? value15 : 0u) goto done2;
    if (value15) {
        if (value13 == value15) goto done2;
        value18 = value10 ? value10 : value13;
        value9 = value15;
        do {
            value9 = load<U32>(value9, 20);
            word1 = value9;
        } while (U32(value15 != word1) & U32(value9 != value18));
        if (value9 != value15) goto done2;
    }
    if (value10) {
        if (value8 == value10) goto done2;
        value15 = value15 ? value15 : value8;
        value9 = value10;
        do {
            value9 = load<U32>(value9, 20);
            word1 = value9;
        } while (U32(value10 != word1) & U32(value9 != value15));
        if (value9 != value10) goto done2;
    }
    if ((value8 ? value11 : 0u)) goto done40;
    if (!value11) {
        value11 = indirect1149(arg2, arg4);
    }
    if (value11 == value12) {
        value16 = 1u;
        goto done2;
    }
    if (!value8) {
        value8 = indirect1149(arg3, arg6);
    }
    if (!value11) goto done2;
    if (!value8) goto done2;
    word0 = load<U32>(value11, 16);
    word1 = load<U32>(value8, 16);
    word0 = recordwriters1150(word0, word1);
    if (load<U8>(value8, 24)) {
        value10 = load<U32>(value8, 20);
        word1 = value10;
        if (value8 != word1) {
            value9 = load<U32>(value8, 16);
            do {
                if (load<U32>(value10, 16) != value9) goto done48;
                if (load<U8>(value10, 24)) goto done48;
                word0 = value10;
                goto done45;
            done48:;
                value10 = load<U32>(value10, 20);
                word0 = value10;
            } while (word0 != value8);
        }
        word0 = 0u;
    done45:;
        value8 = word0;
    }
    if (!value8) goto done2;
    if (value12) {
        if (load<U8>(value12, 24)) goto done2;
    }
    if (!value13) goto done40;
    if (load<U8>(value13, 24)) goto done2;
done40:;
    if (!(value13 ? value12 : 0u)) {
        if (!value12) {
            value12 = indirect1149(arg2, arg5);
        }
        if (!value13) {
            value13 = indirect1149(arg3, arg7);
        }
        word0 = load<U32>(value12, 16);
        word1 = load<U32>(value13, 16);
        if (!recordwriters1150(word0, word1)) goto done2;
    }
    if (load<U8>(value11, 24)) goto done2;
    if (load<U8>(value8, 24)) goto done2;
    if (load<U8>(value12, 24)) goto done2;
    if (load<U8>(value13, 24)) goto done2;
    value9 = value11;
    do {
        value9 = load<U32>(value9, 20);
        word1 = value9;
    } while (U32(value11 != word1) & U32(value9 != value12));
    if (value9 != value11) goto done2;
    value9 = value8;
    do {
        value9 = load<U32>(value9, 20);
        word1 = value9;
    } while (U32(value8 != word1) & U32(value9 != value13));
    if (value8 != value9) goto done2;
    if (value14) {
        word1 = load<U32>(value14, 4);
        word1 = load<U32>(word1, 16);
        if (arg2 == load<U32>(word1, 32)) {
            value16 = 1u;
            if (recordwriters1860(value14, value11, value12, value8, value13)) goto done55;
            goto done2;
        }
        decimal0 = load<F64>(value8, 0);
        if (decimal0 > load<F64>(value13, 0)) goto done57;
        arg1 = value11;
        value11 = value12;
        value12 = value8;
        value8 = value13;
        goto done56;
    }
    recordwriters1159(arg1, value11, value12, value8, value13);
    goto done55;
done57:;
    arg1 = value12;
    value12 = value13;
done56:;
    value16 = 1u;
    if (!recordwriters1860(value14, value12, value8, arg1, value11)) goto done2;
done55:;
    value16 = 1u;
    store<U8>(arg8, 0, 1u);
done2:;
    arg1 = load<U32>(frame, 4);
    if (arg1) {
        freeblock(arg1);
    }
    clientmem::popframe(frame, 16);
    return value16;
}

// 原函式 1904
void owners1904(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    if (load<U32>(arg2, 0)) goto done2;
    if (load<U8>(6563216u, 0)) {
        value5 = load<U32>(6563212u, 0);
        goto done3;
    }
    store<U8>(value4, 48, 0u);
    store<U64>(value4, 16, load<U64>(value4, 40));
    store<U32>(value4, 24, load<U32>(value4, 48));
    store<U8>(value4, 32, 0u);
    store<U64>(value4, 8, load<U64>(value4, 32));
    owners541((value4 + 56u), 0u, 0u, 0u, 0u, 0u, 0u, (value4 + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value5 = load<U32>(value4, 56);
    store<U32>(6563212u, 0, value5);
done3:;
    if (value5) {
        store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
    }
    value6 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, value5);
    if (!value6) goto done2;
    value5 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value5 - 1u));
    if (value5 != 1u) goto done2;
    indirect371((value6 + 4u));
    freeblock(value6);
done2:;
    value5 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    store<U8>(arg1, 5, arg4);
    store<U8>(arg1, 4, arg3);
    store<U32>(arg1, 0, value5);
    clientmem::popframe(value4, 64);
}

// 原函式 1928
void owners1928(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    value4 = load<U32>(arg2, 0);
    if (value4) {
        value3 = 1u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value4);
        value6 = allocblock((value2 * 48u));
        store<U32>(arg1, 8, value6);
        store<U32>(arg1, 4, value2);
    }
    store<U32>(arg1, 0, value4);
    if (load<U32>(arg2, 0)) {
        value4 = load<U32>(arg2, 8);
        do {
            arg1 = value5 * 48u;
            value2 = value6 + arg1;
            arg1 = arg1 + value4;
            if (S32(load<S8>(arg1, 11)) >= 0) {
                store<U64>(value2, 0, load<U64>(arg1, 0));
                store<U32>(value2, 8, load<U32>(arg1, 8));
                goto done6;
            }
            word1 = load<U32>(arg1, 0);
            initterminatedtext(value2, word1, load<U32>(arg1, 4));
        done6:;
            value3 = value2 + 12u;
            if (S32(load<S8>(arg1, 23)) >= 0) {
                store<U64>(value3, 0, load<U64>(arg1, 12));
                store<U32>(value3, 8, load<U32>(arg1, 20));
                goto done8;
            }
            word1 = load<U32>(arg1, 12);
            initterminatedtext(value3, word1, load<U32>(arg1, 16));
        done8:;
            value3 = value2 + 24u;
            if (S32(load<S8>(arg1, 35)) >= 0) {
                store<U64>(value3, 0, load<U64>(arg1, 24));
                store<U32>(value3, 8, load<U32>(arg1, 32));
                goto done10;
            }
            word1 = load<U32>(arg1, 24);
            initterminatedtext(value3, word1, load<U32>(arg1, 28));
        done10:;
            value2 = value2 + 36u;
            if (S32(load<S8>(arg1, 47)) >= 0) {
                store<U64>(value2, 0, load<U64>(arg1, 36));
                store<U32>(value2, 8, load<U32>(arg1, 44));
                goto done12;
            }
            word1 = load<U32>(arg1, 36);
            initterminatedtext(value2, word1, load<U32>(arg1, 40));
        done12:;
            ++value5;
            word0 = value5;
        } while (word0 < load<U32>(arg2, 0));
    }
}

// 原函式 1937
U32 owners1937(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, 0u);
    if (value1) {
        textview{value1, 1180}.release();
        textview{value1, 1168}.release();
        word0 = owners370((value1 + 536u));
        textview{value1, 404}.release();
        textview{value1, 356}.release();
        textview{value1, 308}.release();
        textview{value1, 68}.release();
        textview{value1, 20}.release();
        freeblock(value1);
    }
    return input;
}

// 原函式 1938
void owners1938() {
    U32 word0;
    word0 = owners370(5480968u);
    textview{5480836u}.release();
    textview{5480788u}.release();
    textview{5480740u}.release();
    textview{5480500u}.release();
    textview{5480452u}.release();
    word0 = owners370(5479800u);
    textview{5479668u}.release();
    textview{5479620u}.release();
    textview{5479572u}.release();
    textview{5479332u}.release();
    textview{5479284u}.release();
    word0 = owners370(5478632u);
    textview{5478500u}.release();
    textview{5478452u}.release();
    textview{5478404u}.release();
    textview{5478164u}.release();
    textview{5478116u}.release();
    word0 = owners370(5477464u);
    textview{5477332u}.release();
    textview{5477284u}.release();
    textview{5477236u}.release();
    textview{5476996u}.release();
    textview{5476948u}.release();
}

// 原函式 1941
void owners1941(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(input, 0);
    value2 = load<U32>(value3, 0);
    if (load<U32>(5474496u, 0) != value3) {
        value7 = load<U8>(value3, 4);
        if (!value7) goto done6;
        value1 = load<U32>((((value7 << 2) + value2) + 2884u), 0u);
        value5 = load<U8>(value1, 6);
        if (value5 > 2u) goto done6;
        value4 = load<U32>(input, 4);
        word0 = value4;
        value4 = ((3u - value5) & 255u) >> (U32(S32(value4) < 3) & 31);
        value4 = U32(value4 > 1u) ? value4 : 1u;
        if (U32(S32(word0) < S32(value4)) & U32((value4 + value5) > 2u)) goto done6;
        recordwriters1946(value1, value4, value3);
        value2 = load<U32>(input, 4) - value4;
        store<U32>(input, 4, value2);
        if (S32(value2) >= 0) goto done2;
        word0 = (value2 + U32(load<U8>(value1, 6))) + 1u;
        goto done3;
    done6:;
        value8 = load<U8>(value2, 6);
        if (value7 >= value8) goto done7;
        value1 = load<U32>((((value7 << 2) + value2) + 2892u), 0u);
        value4 = load<U8>(value1, 6);
        if (value4 > 2u) goto done7;
        value5 = load<U32>(input, 4);
        word0 = value5;
        value5 = ((3u - value4) & 255u) >> (U32(S32(value5) > 0) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value3, 6)) - value5))) & U32((value4 + value5) > 2u)) goto done7;
        recordwriters1945(value3, value5, value1);
        value2 = load<U32>(input, 4);
        word0 = value2;
        word1 = load<U32>(input, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = value2 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value8 != 3u) goto done4;
        store<U32>(frame, 12, value7);
        store<U32>(frame, 8, value2);
        owners1941((frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(2904u);
    store<U32>(allocatedblock, 2888, value3);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value2);
    store<U32>(value3, 0, allocatedblock);
    store<U8>(value3, 4, 0u);
    store<U32>(5474496u, 0, allocatedblock);
    value2 = allocatedblock;
done4:;
    value3 = load<U32>(input, 0);
    if (load<U8>(value3, 7)) {
        value1 = newblock(2888u);
        store<U32>(value1, 4, 50331648u);
        store<U32>(value1, 0, value2);
        recordwriters1940(value3, load<U32>(input, 4), value1);
        word0 = load<U32>(5474500u, 0);
        if (word0 != load<U32>(input, 0)) goto done8;
        store<U32>(5474500u, 0, value1);
        goto done8;
    }
    value1 = newblock(2904u);
    store<U32>(value1, 4, 0u);
    store<U32>(value1, 0, value2);
    recordwriters1940(value3, load<U32>(input, 4), value1);
done8:;
    value2 = load<U32>(input, 4);
    word0 = value2;
    word1 = load<U32>(input, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = value2 + (value3 ^ 4294967295u);
done3:;
    value2 = word0;
    store<U32>(input, 0, value1);
    store<U32>(input, 4, value2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1942
void owners1942(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 copydest;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, word0, word1, word2, word3;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, real0;
    if (!(!load<U8>(5474552u, 0))) goto branch2;
    value33 = load<F32>(arg2, 12);
    value35 = load<F32>(arg2, 8);
    value34 = load<F32>(arg2, 4);
    value36 = load<F32>(arg2, 0);
    store<U32>(5474556u, 0, 0u);
    value21 = load<U32>(5474504u, 0);
    if (value21) {
        do {
            if (value4 >= value13) {
                value2 = value13 ? (value13 << 1) : 1u;
                do {
                    value13 = value2;
                    value2 = value13 << 1;
                } while (value4 >= value13);
                word0 = allocblock((value13 * 40u));
                value2 = copymemory(word0, value15, (value4 * 40u));
                freeblock(value15);
                value15 = value2;
            }
            value2 = value15 + (value4 * 40u);
            store<U64>(value2, 0, 0ull);
            store<U64>(value2, 32, 0ull);
            store<U64>(value2, 24, 0ull);
            store<U64>(value2, 16, 0ull);
            store<U64>(value2, 8, 0ull);
            value2 = value4 + 1u;
            value4 = value2;
            word0 = value4;
        } while (value2 != value21);
    }
    value16 = load<U32>(5474500u, 0);
    value17 = U32(load<U8>(value16, 6));
    word2 = load<U32>(5474496u, 0);
    value6 = load<U32>(word2, 0);
    word1 = value16 == value6;
    if ((value17 ? 0u : word1)) goto done7;
repeat8:;
    value11 = value20;
    value29 = 0.0f;
    value28 = 0.0f;
repeat11:;
    value30 = value28;
    value2 = value6 + (value7 * 960u);
    mathusers1944((value2 + 16u));
    value10 = value15 + (value11 * 40u);
    store<F32>(value10, 12, value33);
    store<F32>(value10, 8, value35);
    store<F32>(value10, 4, value34);
    store<F32>(value10, 0, value36);
    value28 = 0.0f;
    value27 = load<F32>(value2, 948);
    real0 = value27;
    if (F64(real0) < 0.0001) {
        value27 = 0.0f;
        goto done12;
    }
    value2 = load<U16>(value2, 944);
    value14 = value2 >> 8;
    value22 = value2 & 255u;
    value23 = (value22 << 2) + 5708540u;
    value2 = 5471208u;
repeat15:;
    value8 = load<U32>(value2, 0);
    value2 = load<U8>(value8, 6);
    word0 = value2;
    if (!word0) {
        value2 = 0u;
        goto done16;
    }
    value25 = value8 + 8u;
    value4 = 0u;
    value5 = U32(load<U8>(5709016u, 0));
    do {
        value19 = S32((value2 + value4)) >> (1 & 31);
        value12 = value25 + (value19 << 3);
        if (!(value5 & 1u)) {
            value3 = fillmemory(5708540u, 0u, 476u);
            sortpetals();
            value9 = load<U8>(5721065u, 0);
            word0 = value9;
            if (!word0) goto done20;
            value24 = 0u;
            value5 = 0u;
            if ((value9 - 1u) >= 3u) {
                value26 = value9 & 252u;
                do {
                    store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value3), 0u, value5);
                    value18 = value5 | 1u;
                    store<U32>(((U32(load<U8>((value18 + 5721066u), 0u)) << 2) + value3), 0u, value18);
                    value18 = value5 | 2u;
                    store<U32>(((U32(load<U8>((value18 + 5721066u), 0u)) << 2) + value3), 0u, value18);
                    value18 = value5 | 3u;
                    store<U32>(((U32(load<U8>((value18 + 5721066u), 0u)) << 2) + value3), 0u, value18);
                    value5 = value5 + 4u;
                    word0 = value5;
                } while (word0 != value26);
            }
            value9 = value9 & 3u;
            word0 = value9;
            if (!word0) goto done20;
            do {
                store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value3), 0u, value5);
                ++value5;
                ++value24;
                word0 = value24;
            } while (word0 != value9);
        done20:;
            store<U8>(5709016u, 0, 1u);
        }
        value5 = 1u;
        word0 = value19 + 1u;
        word1 = value4;
        value3 = load<U8>(value12, 1);
        word3 = value3;
        if (value14 != word3) {
            word2 = value3 > value14;
            goto done24;
        }
        value3 = load<U8>(value12, 0);
        value4 = load<U32>(((value3 << 2) + 5708540u), 0u);
        word2 = value4;
        value9 = load<U32>(value23, 0);
        if (word2 != value9) {
            word2 = value4 < value9;
            goto done24;
        }
        word2 = value3 < value22;
    done24:;
        value3 = word2;
        value4 = word2 ? word0 : word1;
        word0 = value4;
        value2 = value3 ? value2 : value19;
        word1 = value2;
    } while (word0 != word1);
done16:;
    if (load<U8>(value8, 7)) {
        value27 = value27 * 60.0f;
        do {
            if (!(U32(load<U8>(value8, 6)) == value2)) goto branch30;
            value2 = U32(load<U8>(value8, 4));
            value8 = load<U32>(value8, 0);
            word0 = value8;
        } while (!load<U8>(word0, 7));
        goto done27;
    branch30:;
        if (!load<U8>(5709016u, 0)) {
            value4 = fillmemory(5708540u, 0u, 476u);
            sortpetals();
            value9 = load<U8>(5721065u, 0);
            word0 = value9;
            if (!word0) goto done32;
            value5 = 0u;
            value3 = 0u;
            if ((value9 - 1u) >= 3u) {
                value19 = value9 & 252u;
                do {
                    store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value4), 0u, value3);
                    value12 = value3 | 1u;
                    store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value4), 0u, value12);
                    value12 = value3 | 2u;
                    store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value4), 0u, value12);
                    value12 = value3 | 3u;
                    store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + value4), 0u, value12);
                    value3 = value3 + 4u;
                    word0 = value3;
                } while (word0 != value19);
            }
            value9 = value9 & 3u;
            word0 = value9;
            if (!word0) goto done32;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value4), 0u, value3);
                ++value3;
                ++value5;
                word0 = value5;
            } while (word0 != value9);
        done32:;
            store<U8>(5709016u, 0, 1u);
        }
        value3 = value8 + (value2 << 3);
        value5 = load<U8>(value3, 9);
        word1 = value5;
        if (value14 != word1) {
            if (value5 >= value14) goto done36;
            goto done27;
        }
        value5 = load<U32>(value23, 0);
        word0 = value5;
        value3 = load<U8>(value3, 8);
        value4 = load<U32>(((value3 << 2) + 5708540u), 0u);
        word1 = value4;
        if (word0 != word1) {
            if (value4 > value5) goto done27;
            goto done36;
        }
        if (value3 > value22) goto done27;
    done36:;
        value4 = load<U32>(5471212u, 0);
        value3 = U32(load<U8>(value4, 6));
        goto done14;
    }
    value2 = (value8 + (value2 << 2)) + 256u;
    goto repeat15;
done27:;
    value4 = load<U32>(5471212u, 0);
    value8 = value4;
    word0 = value8;
    value3 = load<U8>(value4, 6);
    value2 = value3;
    word0 = value2;
done14:;
    if (U32(value4 == value8) & U32(value2 == value3)) goto done12;
    if (!(load<U32>((value8 + (value2 << 3)), 12u))) goto done12;
    value28 = 60.0f;
done12:;
    store<F32>(value10, 16, value27);
    store<F32>(value10, 36, value28);
    store<F32>(value10, 32, value28);
    store<F32>(value10, 28, value27);
    store<F32>(value10, 24, value27);
    store<F32>(value10, 20, value27);
    value2 = value11 == value20;
    value28 = value30 + (value2 ? value27 : (value27 + 0.0f));
    if (value2) goto done39;
    if (!U32(value28 > load<F32>(arg2, 0))) goto done39;
    value8 = value11 - 1u;
    if (load<U8>(value6, 7)) {
        value5 = value7 - 1u;
        value2 = value6;
        if (S32(value7) > 0) {
            value3 = value6;
            goto done9;
        }
        do {
            value3 = load<U32>(value2, 0);
            word0 = value3;
            if (!(!load<U8>(word0, 7))) goto branch43;
            value7 = value2;
            value2 = value3;
            value7 = load<U8>(value7, 4);
            word0 = value7;
        } while (!word0);
        goto done10;
    branch43:;
        value3 = value6;
        goto done9;
    }
    value3 = load<U32>(((value6 + (value7 << 2)) + 2888u), 0u);
    word0 = value3;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = (value3 + (U32(load<U8>(value3, 6)) << 2)) + 2888u;
            value3 = load<U32>(word0, 0);
            word0 = value3;
        } while (!load<U8>(word0, 7));
    }
    value5 = U32(load<U8>(value3, 6)) - 1u;
    goto done9;
done39:;
    value4 = U32(value27 > value29);
    value3 = value7 + 1u;
    if (load<U8>(value6, 7)) {
        value2 = value6;
        word0 = value2;
        if (U32(load<U8>(word0, 6)) != value3) {
            value7 = value3;
            goto done46;
        }
        do {
            value5 = load<U32>(value2, 0);
            word0 = value5;
            if (!(!load<U8>(word0, 7))) goto branch51;
            value7 = load<U8>(value2, 4);
            word0 = value7;
            value2 = value5;
            word1 = value2;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done47;
    branch51:;
        value7 = value3;
        goto done46;
    }
    value2 = (value6 + (value3 << 2)) + 2888u;
    do {
        value6 = load<U32>(value2, 0);
        value2 = value6 + 2888u;
    } while (!load<U8>(value6, 7));
    value7 = 0u;
    goto done46;
done47:;
    value6 = value2;
done46:;
    value29 = value4 ? value27 : value29;
    ++value11;
    if (value6 != value16) goto repeat11;
    if (value7 != value17) goto repeat11;
    value5 = value17;
    value3 = value16;
    value8 = value11;
    value30 = value28;
    goto done9;
done10:;
    value5 = value7 - 1u;
done9:;
    value2 = load<U32>(5474560u, 0);
    word0 = value2;
    value6 = load<U32>(5474556u, 0);
    value7 = value6 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value4 = load<U32>(5474564u, 0);
        goto done53;
    }
    value4 = value2 ? (value2 << 1) : 4u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value7);
    value10 = load<U32>(5474564u, 0);
    value4 = allocblock((value2 << 4));
    copydest = copymemory(value4, value10, (value6 << 4));
    freeblock(value10);
    store<U32>(5474564u, 0, copydest);
    store<U32>(5474560u, 0, value2);
done53:;
    value2 = value4 + (value6 << 4);
    store<F32>(value2, 12, value29);
    store<F32>(value2, 8, value30);
    store<U32>(value2, 4, value11);
    store<U32>(value2, 0, value20);
    store<U32>(5474556u, 0, value7);
    value31 = U32(value30 > value31) ? value30 : value31;
    value32 = value32 + value29;
    if (U32(value3 == value16) & U32(value5 == value17)) goto done7;
    value28 = value33 - value29;
    value30 = value34 - value29;
    value11 = value5 + 1u;
    if (load<U8>(value3, 7)) {
        value2 = value3;
        word1 = value2;
        if (value11 != U32(load<U8>(word1, 6))) goto done57;
        do {
            value6 = load<U32>(value2, 0);
            word0 = value6;
            if (load<U8>(word0, 7)) goto done57;
            value7 = load<U8>(value2, 4);
            word0 = value7;
            value2 = value6;
            word1 = value2;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done56;
    }
    value2 = (value3 + (value11 << 2)) + 2888u;
    do {
        value6 = load<U32>(value2, 0);
        value2 = value6 + 2888u;
    } while (!load<U8>(value6, 7));
    value7 = 0u;
    goto done56;
done57:;
    value7 = value11;
    value6 = value3;
done56:;
    value33 = __builtin_wasm_max_f32(value28, 0.0f);
    value34 = __builtin_wasm_max_f32(value30, 0.0f);
    value20 = value8 + 1u;
    if (value6 != value16) goto repeat8;
    if (value7 != value17) goto repeat8;
done7:;
    store<F32>(5474536u, 0, value32);
    store<F32>(5474532u, 0, value31);
    store<F32>(5474528u, 0, value32);
    store<F32>(5474524u, 0, value31);
    store<F32>(5474520u, 0, value32);
    store<F32>(5474516u, 0, value31);
    if (load<U8>(5474552u, 0)) {
        store<U32>(5474540u, 0, 0u);
        freeblock(load<U32>(5474548u, 0));
        goto done61;
    }
    store<U8>(5474552u, 0, 1u);
done61:;
    store<U32>(5474548u, 0, value15);
    store<U32>(5474544u, 0, value13);
    store<U32>(5474540u, 0, value21);
branch2:;
    store<U64>(arg1, 0, load<U64>(5474516u, 0));
    store<U64>(arg1, 16, load<U64>(5474532u, 0));
    store<U64>(arg1, 8, load<U64>(5474524u, 0));
}

// 原函式 1947
void owners1947(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1;
    value5 = arg1 + 8u;
    value2 = value5 + (U32(load<U8>(arg1, 6)) * 960u);
    word1 = load<U32>(arg1, 0);
    value3 = word1 + (U32(load<U8>(arg1, 4)) * 960u);
    store<U16>(value2, 0, U32(load<U16>(value3, 8)));
    store<U32>((recordwriters367((value2 + 24u), (value3 + 32u))), 0u, 4428252u);
    store<U16>(value2, 652, U32(load<U16>(value3, 660)));
    recordwriters432((value2 + 656u), (value3 + 664u));
    store<U16>(value2, 936, U32(load<U16>(value3, 944)));
    store<U64>(value2, 952, load<U64>(value3, 960));
    store<U64>(value2, 946, load<U64>(value3, 954));
    store<U64>(value2, 938, load<U64>(value3, 946));
    value7 = arg2 + 8u;
    value2 = load<U8>(arg2, 6);
    word0 = value2;
    if (!word0) goto done2;
    value4 = value7 + (value2 * 960u);
    value2 = ((U32(load<U8>(arg1, 6)) * 960u) + value5) + 960u;
    value3 = value7;
    do {
        store<U16>(value2, 0, U32(load<U16>(value3, 0)));
        store<U32>((recordwriters367((value2 + 24u), (value3 + 24u))), 0u, 4428252u);
        store<U16>(value2, 652, U32(load<U16>(value3, 652)));
        recordwriters432((value2 + 656u), (value3 + 656u));
        store<U16>(value2, 936, U32(load<U16>(value3, 936)));
        store<U64>(value2, 938, load<U64>(value3, 938));
        store<U64>(value2, 946, load<U64>(value3, 946));
        store<U64>(value2, 952, load<U64>(value3, 952));
        value2 = value2 + 960u;
        value3 = value3 + 960u;
        word0 = value3;
    } while (word0 != value4);
    value3 = load<U8>(arg2, 6);
    if (!value3) goto done2;
    value2 = 0u;
    do {
        word0 = indirect510(((value7 + (value2 * 960u)) + 24u));
        ++value2;
        word0 = value2;
    } while (word0 != value3);
done2:;
    if (load<U8>(arg1, 7)) {
        value4 = U32(load<U8>(arg2, 6));
        goto done5;
    }
    value6 = arg1 + 2888u;
    value8 = arg2 + 2888u;
    value2 = 0u;
    do {
        value3 = value2 + 1u;
        value4 = value3 + U32(load<U8>(arg1, 6));
        value5 = load<U32>((value8 + (value2 << 2)), 0u);
        store<U32>((value6 + (value4 << 2)), 0u, value5);
        store<U32>(value5, 0, arg1);
        store<U8>(value5, 4, value4);
        value4 = load<U8>(arg2, 6);
        value5 = U32(value2 < value4);
        value2 = value3;
    } while (value5);
done5:;
    store<U8>(arg1, 6, ((value4 + U32(load<U8>(arg1, 6))) + 1u));
    store<U8>(arg2, 6, 0u);
    value8 = U32(load<U8>(arg1, 4));
    value6 = load<U32>(arg1, 0);
    value4 = U32(load<U8>(value6, 6));
    if (load<U8>(value6, 7)) {
        value3 = value8 + 1u;
        goto done8;
    }
    value3 = value8 + 1u;
    if (value3 >= value4) goto done8;
    value9 = value6 + 2888u;
    value2 = value3;
    do {
        value5 = value2 + 1u;
        value4 = load<U32>((value9 + (value5 << 2)), 0u);
        store<U32>((value9 + (value2 << 2)), 0u, value4);
        store<U8>(value4, 4, value2);
        value4 = load<U8>(value6, 6);
        word0 = value4;
        value2 = value5;
        word1 = value2;
    } while (word0 > word1);
done8:;
    value5 = value6 + 8u;
    word0 = value5;
    if (value3 != value4) {
        value4 = value5 + (value4 * 960u);
        value2 = value5 + (value3 * 960u);
        value3 = value5 + (value8 * 960u);
        do {
            value5 = indirect510((value3 + 24u));
            store<U16>(value3, 0, U32(load<U16>(value2, 0)));
            store<U32>((recordwriters367(value5, (value2 + 24u))), 0u, 4428252u);
            store<U16>(value3, 652, U32(load<U16>(value2, 652)));
            recordwriters432((value3 + 656u), (value2 + 656u));
            store<U16>(value3, 936, U32(load<U16>(value2, 936)));
            store<U64>(value3, 938, load<U64>(value2, 938));
            store<U64>(value3, 946, load<U64>(value2, 946));
            store<U64>(value3, 952, load<U64>(value2, 952));
            value3 = value3 + 960u;
            value2 = value2 + 960u;
            word1 = value2;
        } while (word1 != value4);
        word1 = load<U8>(value6, 6);
        goto done11;
    }
    word1 = value4;
done11:;
    word0 = indirect510(((word0 + (word1 * 960u)) - 936u));
    store<U8>(value6, 6, (U32(load<U8>(value6, 6)) - 1u));
    if (load<U8>(arg2, 7)) {
        value2 = 0u;
        if (arg2 == load<U32>(5474500u, 0)) {
            store<U32>(5474500u, 0, arg1);
        }
        if (!load<U8>(arg2, 6)) goto done13;
        do {
            word0 = indirect510(((value7 + (value2 * 960u)) + 24u));
            ++value2;
            word0 = value2;
        } while (word0 < U32(load<U8>(arg2, 6)));
        goto done13;
    }
    if (!load<U8>(arg2, 6)) goto done13;
    value2 = 0u;
    do {
        word0 = indirect510(((value7 + (value2 * 960u)) + 24u));
        ++value2;
        word0 = value2;
    } while (word0 < U32(load<U8>(arg2, 6)));
done13:;
    freeblock(arg2);
}

// 原函式 1948
void owners1948(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    U32 word2;
    U64 value15 = 0;
    frame = clientmem::pushframe(1008);
    store<U16>(frame, 32, arg4);
    value12 = recordwriters367((frame + 56u), (arg5 + 16u));
    store<U32>(value12, 0, 4428252u);
    store<U16>(frame, 684, U32(load<U16>(arg5, 644)));
    store<U64>(frame, 688, load<U64>(arg5, 648));
    store<U64>(frame, 696, load<U64>(arg5, 656));
    store<U64>(frame, 704, load<U64>(arg5, 664));
    store<U32>(frame, 712, load<U32>(arg5, 672));
    store<U8>(frame, 716, U32(load<U8>(arg5, 676)));
    value7 = frame + 720u;
    value9 = arg5 + 680u;
    arg4 = load<U32>(value9, 0);
    store<U32>(value7, 0, arg4);
    value8 = load<U32>(arg5, 688);
    store<U32>(frame, 728, value8);
    value6 = load<U32>(arg5, 684);
    store<U32>(frame, 724, value6);
    if (value8) {
        store<U32>(value8, 4, value7);
        value6 = load<U32>(frame, 724);
    }
    if (value6) {
        store<U32>(value6, 8, value7);
    }
    if (!arg4) goto done4;
    if (value9 == load<U32>(arg4, 4)) {
        store<U32>(arg4, 4, value7);
    }
    if (load<U32>(arg4, 8) != value9) goto done4;
    store<U32>(arg4, 8, value7);
done4:;
    store<U32>(arg5, 688, 0u);
    store<U64>(arg5, 680, 0ull);
    store<U8>(frame, 748, U32(load<U8>(arg5, 708)));
    store<U64>(frame, 740, load<U64>(arg5, 700));
    store<U64>(frame, 732, load<U64>(arg5, 692));
    store<U32>(frame, 760, (load<U32>((arg5 + 720u), 0u)));
    store<U64>(frame, 752, (load<U64>((arg5 + 712u), 0u)));
    store<U32>(arg5, 720, 0u);
    store<U64>(arg5, 712, 0ull);
    store<U64>(frame, 772, load<U64>(arg5, 732));
    store<U64>(frame, 764, load<U64>(arg5, 724));
    store<U64>(frame, 780, load<U64>(arg5, 740));
    store<U32>(frame, 788, load<U32>(arg5, 748));
    store<U64>(frame, 792, load<U64>(arg5, 752));
    store<U64>(frame, 800, load<U64>(arg5, 760));
    store<U8>(frame, 808, U32(load<U8>(arg5, 768)));
    store<U64>(frame, 812, (load<U64>((arg5 + 772u), 0u)));
    store<U32>(frame, 820, (load<U32>((arg5 + 780u), 0u)));
    store<U32>(arg5, 780, 0u);
    store<U64>(arg5, 772, 0ull);
    store<U64>(frame, 832, load<U64>(arg5, 792));
    store<U64>(frame, 824, load<U64>(arg5, 784));
    store<F32>(frame, 840, load<F32>(arg5, 800));
    store<U8>(frame, 860, U32(load<U8>(arg5, 820)));
    store<U64>(frame, 852, load<U64>(arg5, 812));
    store<U64>(frame, 844, load<U64>(arg5, 804));
    store<U32>(frame, 872, (load<U32>((arg5 + 832u), 0u)));
    store<U64>(frame, 864, (load<U64>((arg5 + 824u), 0u)));
    store<U64>(arg5, 824, 0ull);
    store<U32>(arg5, 832, 0u);
    store<U64>(frame, 884, load<U64>(arg5, 844));
    store<U64>(frame, 876, load<U64>(arg5, 836));
    store<F32>(frame, 892, load<F32>(arg5, 852));
    arg4 = load<U32>((arg5 + 856u), 0u);
    store<U32>(arg5, 856, 0u);
    store<U32>(frame, 896, arg4);
    store<U64>(frame, 900, load<U64>(arg5, 860));
    store<U64>(frame, 908, load<U64>(arg5, 868));
    store<U64>(frame, 916, load<U64>(arg5, 876));
    store<U64>(frame, 921, load<U64>(arg5, 881));
    store<U32>(frame, 932, (load<U32>((arg5 + 892u), 0u)));
    store<U32>(frame, 936, load<U32>(arg5, 896));
    store<U32>(frame, 940, (load<U32>((arg5 + 900u), 0u)));
    store<U32>(arg5, 900, 0u);
    store<U64>(arg5, 892, 0ull);
    store<U16>(frame, 960, U32(load<U16>(arg5, 920)));
    store<U64>(frame, 952, load<U64>(arg5, 912));
    store<U64>(frame, 944, load<U64>(arg5, 904));
    store<U16>(frame, 968, U32(load<U16>(arg5, 928)));
    store<U64>(frame, 970, load<U64>(arg5, 930));
    store<U64>(frame, 978, load<U64>(arg5, 938));
    store<U64>(frame, 984, load<U64>(arg5, 944));
    if (!load<U32>(5474504u, 0)) goto branch8;
    arg4 = load<U32>(5474500u, 0);
    word1 = arg4;
    if (arg2 == word1) {
        if (U32(load<U8>(arg4, 6)) == arg3) goto done15;
    }
    value9 = arg2 + (arg3 * 960u);
    if (!load<U8>(5709016u, 0)) {
        word0 = fillmemory(5708540u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        if (!arg5) goto done18;
        value6 = 0u;
        arg4 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value7 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
                value8 = arg4 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                arg4 = arg4 + 4u;
                word0 = arg4;
            } while (word0 != value7);
        }
        arg5 = arg5 & 3u;
        if (!arg5) goto done18;
        do {
            store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
            ++arg4;
            ++value6;
            word0 = value6;
        } while (word0 != arg5);
    done18:;
        store<U8>(5709016u, 0, 1u);
    }
    value7 = load<U8>(frame, 33);
    word0 = value7;
    arg4 = load<U8>(value9, 9);
    word1 = arg4;
    if (word0 != word1) {
        if (arg4 < value7) goto done15;
        if (arg4 > value7) goto done13;
        goto done6;
    }
    arg4 = load<U8>(frame, 32);
    arg5 = load<U32>(((arg4 << 2) + 5708540u), 0u);
    word0 = arg5;
    value6 = load<U8>(value9, 8);
    value9 = load<U32>(((value6 << 2) + 5708540u), 0u);
    word1 = value9;
    if (word0 != word1) {
        if (arg5 < value9) goto done15;
        if (arg5 > value9) goto done13;
        goto done6;
    }
    if (!(arg4 >= value6)) {
    done15:;
        word2 = load<U32>(5474496u, 0);
        word1 = arg2 == load<U32>(word2, 0);
        if ((arg3 ? 0u : word1)) goto done10;
        if (!load<U8>(arg2, 7)) goto done12;
        arg5 = arg2;
        value6 = arg3;
        word0 = value6;
        if (S32(word0) > 0) goto done11;
        arg4 = arg2;
        do {
            arg5 = load<U32>(arg4, 0);
            if (load<U8>(arg5, 7)) {
                arg5 = arg2;
                value6 = arg3;
                goto done11;
            }
            value6 = arg4;
            arg4 = arg5;
            value6 = load<U8>(value6, 4);
            word0 = value6;
        } while (!word0);
        goto done11;
    }
    if (arg4 <= value6) goto done6;
done13:;
    value6 = arg3 + 1u;
    if (load<U8>(arg2, 7)) {
        if (value6 != U32(load<U8>(arg2, 6))) goto done27;
        arg5 = arg2;
        do {
            arg3 = load<U32>(arg5, 0);
            word0 = arg3;
            if (load<U8>(word0, 7)) goto done27;
            arg4 = load<U8>(arg5, 4);
            word0 = arg4;
            arg5 = arg3;
            word1 = arg5;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done26;
    }
    arg5 = (arg2 + (value6 << 2)) + 2888u;
    do {
        arg3 = load<U32>(arg5, 0);
        arg5 = arg3 + 2888u;
    } while (!load<U8>(arg3, 7));
    arg4 = 0u;
    goto done26;
done27:;
    arg3 = arg2;
    arg4 = value6;
done26:;
    arg2 = load<U32>(5474500u, 0);
    if (arg2 == arg3) {
        if (arg4 == U32(load<U8>(arg2, 6))) goto done31;
    }
    arg2 = arg3 + (arg4 * 960u);
    arg5 = load<U8>(arg2, 9);
    if (arg5 != value7) {
        if (arg5 < value7) goto done31;
        goto done9;
    }
    arg5 = load<U8>(frame, 32);
    value6 = load<U32>(((arg5 << 2) + 5708540u), 0u);
    word0 = value6;
    arg2 = load<U8>(arg2, 8);
    value7 = load<U32>(((arg2 << 2) + 5708540u), 0u);
    word1 = value7;
    if (word0 != word1) {
        if (value6 >= value7) goto done9;
        goto done31;
    }
    if (arg2 <= arg5) goto done9;
done31:;
    store<U32>(frame, 996, arg4);
    store<U32>(frame, 992, arg3);
    store<U64>(frame, 24, load<U64>(frame, 992));
    owners1419((frame + 1000u), (frame + 24u), (frame + 32u));
    value15 = load<U64>(frame, 1000);
    arg3 = U32((value15 >> (32ull & 63)));
    arg2 = U32(value15);
    goto done6;
done12:;
    arg5 = load<U32>(((arg2 + (arg3 << 2)) + 2888u), 0u);
    if (!load<U8>(arg5, 7)) {
        do {
            word0 = (arg5 + (U32(load<U8>(arg5, 6)) << 2)) + 2888u;
            arg5 = load<U32>(word0, 0);
            word0 = arg5;
        } while (!load<U8>(word0, 7));
    }
    value6 = U32(load<U8>(arg5, 6));
done11:;
    value7 = ((value6 * 960u) + arg5) - 952u;
    if (!load<U8>(5709016u, 0)) {
        word0 = fillmemory(5708540u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        if (!arg5) goto done38;
        value6 = 0u;
        arg4 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value9 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
                value8 = arg4 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                arg4 = arg4 + 4u;
                word0 = arg4;
            } while (word0 != value9);
        }
        arg5 = arg5 & 3u;
        if (!arg5) goto done38;
        do {
            store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
            ++arg4;
            ++value6;
            word0 = value6;
        } while (word0 != arg5);
    done38:;
        store<U8>(5709016u, 0, 1u);
    }
    arg4 = load<U8>(value7, 1);
    word0 = arg4;
    arg5 = load<U8>(frame, 33);
    if (word0 != arg5) {
        if (arg4 > arg5) goto done10;
        goto done9;
    }
    arg4 = load<U8>(value7, 0);
    arg5 = load<U32>(((arg4 << 2) + 5708540u), 0u);
    word0 = arg5;
    value6 = load<U8>(frame, 32);
    value7 = load<U32>(((value6 << 2) + 5708540u), 0u);
    word1 = value7;
    if (word0 != word1) {
        if (arg5 < value7) goto done10;
        goto done9;
    }
    if (arg4 >= value6) goto done9;
done10:;
    store<U32>(frame, 996, arg3);
    store<U32>(frame, 992, arg2);
    store<U64>(frame, 16, load<U64>(frame, 992));
    owners1419((frame + 1000u), (frame + 16u), (frame + 32u));
    value15 = load<U64>(frame, 1000);
    arg3 = U32((value15 >> (32ull & 63)));
    arg2 = U32(value15);
    goto done6;
done9:;
    if (!(load<U32>(5474504u, 0))) {
    branch8:;
        arg2 = newblock(968u);
        store<U32>(arg2, 4, 16777216u);
        store<U32>(arg2, 0, arg2);
        store<U32>(5474496u, 0, arg2);
        store<U32>(5474500u, 0, arg2);
    }
    arg5 = 5474496u;
repeat44:;
    arg3 = 0u;
    arg2 = load<U32>(arg5, 0);
    arg4 = load<U8>(arg2, 6);
    if (arg4) {
        value13 = arg2 + 8u;
        arg5 = 0u;
        value7 = U32(load<U8>(5709016u, 0));
        arg3 = arg4;
        do {
            value9 = S32((arg3 + arg5)) >> (1 & 31);
            value8 = value13 + (value9 * 960u);
            if (!(value7 & 1u)) {
                arg4 = fillmemory(5708540u, 0u, 476u);
                sortpetals();
                value6 = load<U8>(5721065u, 0);
                word0 = value6;
                if (!word0) goto done48;
                value11 = 0u;
                value7 = 0u;
                if ((value6 - 1u) >= 3u) {
                    value14 = value6 & 252u;
                    do {
                        store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg4), 0u, value7);
                        value10 = value7 | 1u;
                        store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + arg4), 0u, value10);
                        value10 = value7 | 2u;
                        store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + arg4), 0u, value10);
                        value10 = value7 | 3u;
                        store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + arg4), 0u, value10);
                        value7 = value7 + 4u;
                        word0 = value7;
                    } while (word0 != value14);
                }
                value6 = value6 & 3u;
                word0 = value6;
                if (!word0) goto done48;
                do {
                    store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg4), 0u, value7);
                    ++value7;
                    ++value11;
                    word0 = value11;
                } while (word0 != value6);
            done48:;
                store<U8>(5709016u, 0, 1u);
            }
            arg4 = load<U8>(value8, 1);
            word0 = arg4;
            value6 = load<U8>(frame, 33);
            word1 = value6;
            if (word0 != word1) {
                word0 = arg4 > value6;
                goto done52;
            }
            arg4 = load<U8>(value8, 0);
            value6 = load<U32>(((arg4 << 2) + 5708540u), 0u);
            word0 = value6;
            value7 = load<U8>(frame, 32);
            value8 = load<U32>(((value7 << 2) + 5708540u), 0u);
            if (word0 != value8) {
                word0 = value6 < value8;
                goto done52;
            }
            word0 = arg4 < value7;
        done52:;
            value6 = word0;
            value7 = 1u;
            arg5 = value6 ? (value9 + 1u) : arg5;
            word0 = arg5;
            arg3 = value6 ? arg3 : value9;
            word1 = arg3;
        } while (word0 != word1);
    }
    if (!load<U8>(arg2, 7)) {
        arg5 = (arg2 + (arg3 << 2)) + 2888u;
        goto repeat44;
    }
    value15 = U64(arg2) | (U64(arg3) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg2, 6)) == arg3)) goto branch58;
        arg3 = U32(load<U8>(arg2, 4));
        arg2 = load<U32>(arg2, 0);
        word0 = arg2;
    } while (!load<U8>(word0, 7));
    goto done56;
branch58:;
    value7 = arg2 + (arg3 * 960u);
    if (!load<U8>(5709016u, 0)) {
        word0 = fillmemory(5708540u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        if (!arg5) goto done60;
        value6 = 0u;
        arg4 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value9 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
                value8 = arg4 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                value8 = arg4 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708540u), 0u, value8);
                arg4 = arg4 + 4u;
                word0 = arg4;
            } while (word0 != value9);
        }
        arg5 = arg5 & 3u;
        if (!arg5) goto done60;
        do {
            store<U32>(((U32(load<U8>((arg4 + 5721066u), 0u)) << 2) + 5708540u), 0u, arg4);
            ++arg4;
            ++value6;
            word0 = value6;
        } while (word0 != arg5);
    done60:;
        store<U8>(5709016u, 0, 1u);
    }
    arg4 = load<U8>(frame, 33);
    word0 = arg4;
    arg5 = load<U8>(value7, 9);
    if (word0 != arg5) {
        if (arg4 > arg5) goto done56;
        goto done6;
    }
    arg4 = load<U8>(frame, 32);
    arg5 = load<U32>(((arg4 << 2) + 5708540u), 0u);
    word0 = arg5;
    value6 = load<U8>(value7, 8);
    value7 = load<U32>(((value6 << 2) + 5708540u), 0u);
    word1 = value7;
    if (word0 != word1) {
        if (arg5 < value7) goto done56;
        goto done6;
    }
    if (arg4 >= value6) goto done6;
done56:;
    store<U64>(frame, 992, value15);
    store<U64>(frame, 8, value15);
    owners1419((frame + 1000u), (frame + 8u), (frame + 32u));
    value15 = load<U64>(frame, 1000);
    arg3 = U32((value15 >> (32ull & 63)));
    arg2 = U32(value15);
done6:;
    store<U64>(arg1, 0, (U64(arg2) | (U64(arg3) << (32ull & 63))));
    word0 = indirect510(value12);
    clientmem::popframe(frame, 1008);
}

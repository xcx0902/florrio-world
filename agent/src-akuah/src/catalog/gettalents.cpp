#include "functions.hpp"

// 原函式 6998
U32 utilgettalents() {
    U32 value0 = 0, frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 copydest;
    U32 allocatedblock2;
    U32 allocatedblock4;
    U32 allocatedblock5;
    U32 allocatedblock6;
    U32 allocatedblock8;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 allocatedblock;
    U32 allocatedblock3;
    U32 allocatedblock7;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, word0, word1;
    U32 word2, word3, word4;
    F64 value22 = 0;
    U64 value23 = 0, value24 = 0, value25 = 0, value26 = 0, wide0;
    if (!(!load<U8>(5310112u, 0))) goto branch2;
    frame = clientmem::pushframe(1536);
    store<U32>(frame, 1432, 4598368u);
    store<U32>(frame, 1368, 4598348u);
    store<U32>(frame, 1376, 4598308u);
    store<U32>(frame, 1372, 0u);
    value17 = frame + 1432u;
    value0 = frame + 1380u;
    buffers735(value17, value0);
    store<U32>(frame, 1432, 4598328u);
    store<U32>(frame, 1368, 4598288u);
    store<U64>(frame, 1504, 18446744069414584320ull);
    store<U32>(frame, 1376, 4598308u);
    value15 = recordwriters734(value0);
    store<U32>(value15, 0, 4597800u);
    store<U64>((frame + 1420u), 0u, 0ull);
    store<U64>((frame + 1412u), 0u, 0ull);
    store<U32>((frame + 1428u), 0u, 24u);
    value0 = owners438((frame + 88u), 0u, 0u);
    store<U16>(frame, 228, 0u);
    store<U32>(frame, 224, 395079u);
    value2 = load<U8>(value0, 0);
    if (value2) {
        word0 = copymemory((frame + 240u), (value0 + 8u), (value2 << 4));
    }
    value18 = frame + 1376u;
    store<U8>((frame + 1360u), 0u, 0u);
    store<U8>((frame + 1304u), 0u, 0u);
    store<U8>((frame + 1296u), 0u, 0u);
    store<U8>((frame + 1240u), 0u, 0u);
    store<U8>((frame + 1232u), 0u, 0u);
    store<U8>((frame + 1176u), 0u, 0u);
    store<U8>((frame + 1168u), 0u, 0u);
    store<U8>((frame + 1112u), 0u, 0u);
    store<U8>((frame + 1104u), 0u, 0u);
    store<U8>((frame + 1048u), 0u, 0u);
    store<U8>((frame + 1040u), 0u, 0u);
    store<U8>(frame, 984, 0u);
    store<U8>(frame, 976, 0u);
    store<U8>(frame, 920, 0u);
    store<U8>(frame, 912, 0u);
    store<U8>(frame, 856, 0u);
    store<U8>(frame, 848, 0u);
    store<U8>(frame, 792, 0u);
    store<U8>(frame, 784, 0u);
    store<U8>(frame, 720, 0u);
    store<U8>(frame, 712, 0u);
    store<U8>(frame, 704, 0u);
    store<U8>(frame, 696, 0u);
    store<U8>(frame, 688, 0u);
    store<U8>(frame, 680, 0u);
    store<U8>(frame, 672, 0u);
    store<U8>(frame, 664, 0u);
    store<U8>(frame, 656, 0u);
    store<U8>(frame, 648, 0u);
    store<U8>(frame, 640, 0u);
    store<U8>(frame, 632, 0u);
    store<U8>(frame, 624, 0u);
    store<U8>(frame, 616, 0u);
    store<U8>(frame, 608, 0u);
    store<U8>(frame, 600, 0u);
    store<U8>(frame, 592, 0u);
    store<U8>(frame, 584, 0u);
    store<U8>(frame, 576, 0u);
    store<U8>(frame, 568, 0u);
    store<U8>(frame, 560, 0u);
    store<U8>(frame, 552, 0u);
    store<U8>(frame, 544, 0u);
    store<U8>(frame, 536, 0u);
    store<U8>(frame, 528, 0u);
    store<U8>(frame, 520, 0u);
    store<U8>(frame, 512, 0u);
    store<U8>(frame, 504, 0u);
    store<U8>(frame, 496, 0u);
    store<U8>(frame, 488, 0u);
    store<U8>(frame, 480, 0u);
    store<U8>(frame, 472, 0u);
    store<U8>(frame, 464, 0u);
    store<U8>(frame, 456, 0u);
    store<U8>(frame, 448, 0u);
    store<U8>(frame, 440, 0u);
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 416, 0u);
    store<U8>(frame, 728, 0u);
    store<U8>(frame, 394, 0u);
    store<U16>(frame, 392, 5u);
    store<U64>(frame, 384, 18446744069414584321ull);
    store<U64>(frame, 376, 4311744513ull);
    store<U64>(frame, 368, 4646399597676068864ull);
    store<U8>(frame, 232, value2);
    store<U64>(frame, 401, 0ull);
    store<U64>(frame, 396, 0ull);
    store<U8>(value0, 0, 0u);
    value19 = frame + 728u;
    value23 = 1ull;
repeat8:;
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    value16 = U32(value23);
    value9 = value16 * 56u;
    word0 = value9;
    if (!U32(load<U8>((word0 + 5709376u), 0u))) goto done11;
    store<U32>(frame, 84, 0u);
    store<U32>(frame, 76, 0u);
    store<U64>(frame, 68, 0ull);
    store<U32>(frame, 64, 4428592u);
    store<U64>(frame, 56, value23);
    store<U32>(frame, 48, 6u);
    buffers904((frame + 1520u), (frame + 64u));
    value0 = load<U32>(frame, 1524);
    word0 = value0;
    if (word0 != (frame + 32u)) {
        value2 = browserhooks450((frame + 1520u), (frame + 48u));
        value6 = load<U32>(value0, 16);
        store<U32>(value0, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        value22 = load<F64>(value0, 24);
        store<U64>(value0, 24, load<U64>(frame, 1528));
        store<F64>(frame, 1528, value22);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 48u));
    value20 = value9 + 5709364u;
    value6 = load<U32>(value20, 0);
    store<U32>(frame, 48, 3u);
    value0 = newblock(12u);
    value2 = textlength(value6);
    word0 = value2;
    if (word0 >= 4294967280u) goto done5;
    if (value2 >= 11u) {
        value4 = (value2 + 16u) & 4294967280u;
        value7 = newblock(value4);
        store<U32>(value0, 8, (value4 | 2147483648u));
        store<U32>(value0, 0, value7);
        store<U32>(value0, 4, value2);
        goto done14;
    }
    store<U8>(value0, 11, value2);
    value7 = value0;
    if (value2) {
    done14:;
        word0 = copymemory(value7, value6, value2);
    }
    store<U8>((value2 + value7), 0u, 0u);
    store<U32>(frame, 56, value0);
    strings579((frame + 1520u), (frame + 64u), 399299u);
    value0 = load<U32>(frame, 1524);
    word0 = value0;
    if (word0 != (frame + 32u)) {
        value2 = browserhooks450((frame + 1520u), (frame + 48u));
        value6 = load<U32>(value0, 16);
        store<U32>(value0, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        value22 = load<F64>(value0, 24);
        store<U64>(value0, 24, load<U64>(frame, 1528));
        store<F64>(frame, 1528, value22);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 48u));
    store<U64>(frame, 56, U64(load<U32>((value9 + 5709380u), 0u)));
    store<U32>(frame, 48, 6u);
    strings579((frame + 1520u), (frame + 64u), 369775u);
    value0 = load<U32>(frame, 1524);
    word0 = value0;
    if (word0 != (frame + 32u)) {
        value2 = browserhooks450((frame + 1520u), (frame + 48u));
        value6 = load<U32>(value0, 16);
        store<U32>(value0, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        value22 = load<F64>(value0, 24);
        store<U64>(value0, 24, load<U64>(frame, 1528));
        store<F64>(frame, 1528, value22);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 48u));
    value0 = load<U8>((value9 + 5709397u), 0u);
    word0 = value0;
    if (word0 > 9u) {
        value0 = 1u;
        word0 = 418247u;
        goto done18;
    }
    value2 = value0 << 2;
    value0 = load<U32>((value2 + 4559492u), 0u);
    word0 = load<U32>((value2 + 4559452u), 0u);
done18:;
    value2 = word0;
    store<U32>(frame, 48, 3u);
    allocatedblock = newblock(12u);
    store<U8>(allocatedblock, 11, value0);
    value4 = 0u;
    copydest = copymemory(allocatedblock, value2, value0);
    store<U8>((value0 + copydest), 0u, 0u);
    store<U32>(frame, 56, copydest);
    value0 = 4629621u;
    value2 = load<U32>(frame, 68);
    value3 = load<U32>(frame, 64);
    value6 = load<U32>(frame, 76);
repeat22:;
    value5 = value0 & value6;
    value25 = load<U64>((value3 + value5), 0u);
    value26 = value25 & 9259542123273814144ull;
    value24 = (value26 ^ 9259542123273814144ull) & ((value25 ^ 3399988123389603631ull) - 72340172838076673ull);
    if (!U32(!value24)) {
        do {
            value7 = ((U32(U64(__builtin_ctzg(value24, 64))) >> 3) + value5) & value6;
            value0 = value2 + (value7 << 5);
            word0 = load<U32>(value0, 4);
            value10 = load<U8>(value0, 11);
            word1 = value10;
            value10 = S32(S8(value10)) < 0;
            word2 = value10;
            if ((word2 ? word0 : word1) == 6u) {
                word0 = load<U32>(value0, 0);
                if (!(comparebytes((value10 ? word0 : value0), 363337u, 6u))) goto done23;
            }
            value24 = (value24 - 1ull) & value24;
            wide0 = value24;
        } while (wide0 != 0ull);
    }
    if (!((value26 & ((value25 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
        value4 = value4 + 8u;
        value0 = value4 + value5;
        goto repeat22;
    done23:;
        if (value7 != 4294967295u) goto done20;
    }
    value7 = claimtextvalueslot((frame + 64u), 592591535u);
    value2 = load<U32>(frame, 68);
    value0 = value2 + (value7 << 5);
    store<U32>(value0, 0, load<U32>(363337u, 0));
    store<U8>(value0, 11, 6u);
    store<U32>(value0, 16, 0u);
    store<U8>(value0, 6, 0u);
    store<U16>(value0, 4, U32(load<U16>(363341u, 0)));
    value0 = load<U32>(frame, 64);
    store<U8>((value7 + value0), 0u, 47u);
    value6 = load<U32>(frame, 76);
    store<U8>((value0 + ((value6 & (value7 - 8u)) + (value6 & 7u))), 1u, 47u);
done20:;
    value0 = value2 + (value7 << 5);
    word0 = value0;
    if (word0 != (frame + 32u)) {
        value2 = browserhooks450((frame + 1520u), (frame + 48u));
        value6 = load<U32>(value0, 16);
        store<U32>(value0, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value6);
        value22 = load<F64>(value0, 24);
        store<U64>(value0, 24, load<U64>(frame, 1528));
        store<F64>(frame, 1528, value22);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 48u));
    value0 = load<U8>((value9 + 5709392u), 0u);
    word0 = value0;
    if (!word0) goto done28;
    value13 = value9 + 5709393u;
    value21 = value13 + value0;
    value2 = 0u;
    value5 = 0u;
    value6 = 0u;
repeat29:;
    value0 = U32(load<U8>(value13, 0));
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    value3 = load<U32>(U32(U32(U32(U32(U32(value0 > 111u) ? 0u : value0) & 255u) * 56u) + 5709364u), 0u);
    value4 = textlength(value3);
    store<U32>(frame, 1520, 3u);
    value0 = newblock(12u);
    if (value4 >= 4294967280u) goto done5;
    if (value4 >= 11u) {
        value10 = (value4 + 16u) & 4294967280u;
        value7 = newblock(value10);
        store<U32>(value0, 8, (value10 | 2147483648u));
        store<U32>(value0, 0, value7);
        store<U32>(value0, 4, value4);
        goto done32;
    }
    store<U8>(value0, 11, value4);
    value7 = value0;
    if (value4) {
    done32:;
        word0 = copymemory(value7, value3, value4);
    }
    store<U8>((value4 + value7), 0u, 0u);
    store<U32>(frame, 1528, value0);
    if (!(value2 > value5)) goto branch35;
    value0 = load<U32>(frame, 1520);
    store<U32>(value5, 0, value0);
    switch ((value0 - 3u)) {
        case 0: goto done39;
        case 1: goto done38;
        case 2: goto done37;
        default: goto done36;
    }
done39:;
    value0 = newblock(12u);
    value4 = load<U32>(frame, 1528);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value0, 0, load<U64>(value4, 0));
        store<U32>(value0, 8, load<U32>(value4, 8));
        store<U32>(value5, 8, value0);
        value5 = value5 + 16u;
        goto done34;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value0, word1, load<U32>(value4, 4));
    store<U32>(value5, 8, value0);
    value5 = value5 + 16u;
    goto done34;
done38:;
    value4 = newblock(12u);
    value7 = load<U32>(frame, 1528);
    store<U32>(value4, 8, 0u);
    store<U64>(value4, 0, 0ull);
    value0 = load<U32>(value7, 4);
    word0 = value0;
    value3 = load<U32>(value7, 0);
    word1 = value3;
    if (word0 != word1) {
        value0 = value0 - value3;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(value4, 0, value3);
        store<U32>(value4, 4, value3);
        store<U32>(value4, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = load<U32>(value7, 0);
        word0 = value0;
        value7 = load<U32>(value7, 4);
        word1 = value7;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value0) + 16u;
                value0 = value0 + 16u;
                word0 = value0;
            } while (word0 != value7);
        }
        store<U32>(value4, 4, value3);
    }
    store<U32>(value5, 8, value4);
    value5 = value5 + 16u;
    goto done34;
done37:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 1528);
    store<U32>(value5, 8, browserhooks495(word1, word2));
    value5 = value5 + 16u;
    goto done34;
done36:;
    store<U64>(value5, 8, load<U64>(frame, 1528));
    value5 = value5 + 16u;
    goto done34;
branch35:;
    value7 = S32((value5 - value6)) >> (4 & 31);
    value4 = value7 + 1u;
    word0 = value4;
    if (word0 >= 268435456u) goto done5;
    value2 = value2 - value6;
    value3 = S32(value2) >> (3 & 31);
    value14 = U32(value2 < 2147483632u) ? U32(U32(value3 > value4) ? value3 : value4) : 268435455u;
    if (value14) {
        if (value14 >= 268435456u) goto done10;
        word0 = newblock((value14 << 4));
        goto done44;
    }
    word0 = 0u;
done44:;
    value11 = word0;
    value4 = value7 << 4;
    value7 = value11 + value4;
    value2 = load<U32>(frame, 1520);
    store<U32>(value7, 0, value2);
    switch ((value2 - 3u)) {
        case 0: goto done49;
        case 1: goto done48;
        case 2: goto done47;
        default: goto done46;
    }
done49:;
    value2 = newblock(12u);
    if (S32(load<S8>(value0, 11)) >= 0) {
        store<U64>(value2, 0, load<U64>(value0, 0));
        store<U32>(value2, 8, load<U32>(value0, 8));
        goto done50;
    }
    word1 = load<U32>(value0, 0);
    initterminatedtext(value2, word1, load<U32>(value0, 4));
done50:;
    store<U32>((value4 + value11), 8u, value2);
    goto done45;
done48:;
    allocatedblock2 = newblock(12u);
    store<U32>(allocatedblock2, 8, 0u);
    store<U64>(allocatedblock2, 0, 0ull);
    value10 = load<U32>(value0, 4);
    word0 = value10;
    value0 = load<U32>(value0, 0);
    word1 = value0;
    if (word0 != word1) {
        value8 = value10 - value0;
        word0 = value8;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value8);
        store<U32>(allocatedblock2, 0, value3);
        store<U32>(allocatedblock2, 4, value3);
        store<U32>(allocatedblock2, 8, (value3 + (U32(S32(value8) >> (4 & 31)) << 4)));
        do {
            value3 = browserhooks450(value3, value0) + 16u;
            value0 = value0 + 16u;
            word0 = value0;
        } while (word0 != value10);
        store<U32>(allocatedblock2, 4, value3);
    }
    store<U32>((value4 + value11), 8u, allocatedblock2);
    goto done45;
done47:;
    word1 = newblock(24u);
    store<U32>((value4 + value11), 8u, browserhooks495(word1, value0));
    goto done45;
done46:;
    store<U64>((value4 + value11), 8u, load<U64>(frame, 1528));
done45:;
    value2 = value7;
    value4 = value2;
    word0 = value4;
    value0 = value5;
    word0 = value0;
    if (!(word0 != value6)) goto branch54;
repeat55:;
    value4 = value2 - 16u;
    value10 = value0 - 16u;
    value3 = load<U32>(value10, 0);
    store<U32>(value4, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done60;
        case 1: goto done59;
        case 2: goto done58;
        default: goto done57;
    }
done60:;
    value3 = newblock(12u);
    value0 = load<U32>((value0 - 8u), 0u);
    word0 = value0;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value0, 0));
        store<U32>(value3, 8, load<U32>(value0, 8));
        goto done61;
    }
    word1 = load<U32>(value0, 0);
    initterminatedtext(value3, word1, load<U32>(value0, 4));
done61:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done56;
done59:;
    allocatedblock3 = newblock(12u);
    value12 = load<U32>((value0 - 8u), 0u);
    store<U32>(allocatedblock3, 8, 0u);
    store<U64>(allocatedblock3, 0, 0ull);
    value0 = load<U32>(value12, 4);
    word0 = value0;
    value3 = load<U32>(value12, 0);
    word1 = value3;
    if (word0 != word1) {
        value0 = value0 - value3;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock3, 0, value3);
        store<U32>(allocatedblock3, 4, value3);
        store<U32>(allocatedblock3, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = load<U32>(value12, 0);
        word0 = value0;
        value12 = load<U32>(value12, 4);
        word1 = value12;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value0) + 16u;
                value0 = value0 + 16u;
                word0 = value0;
            } while (word0 != value12);
        }
        store<U32>(allocatedblock3, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock3);
    goto done56;
done58:;
    word1 = newblock(24u);
    word2 = load<U32>((value0 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done56;
done57:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value0 - 8u), 0u)));
done56:;
    value2 = value4;
    value0 = value10;
    word0 = value0;
    if (word0 != value6) goto repeat55;
    do {
        value5 = owners420((value5 - 16u));
        word0 = value5;
    } while (word0 != value6);
branch54:;
    value2 = value11 + (value14 << 4);
    value5 = value7 + 16u;
    if (value6) {
        freeblock(value6);
    }
    value6 = value4;
done34:;
    word0 = owners420((frame + 1520u));
    ++value13;
    word0 = value13;
    if (word0 != value21) goto repeat29;
    if (value5 != value6) {
        store<U32>(frame, 48, 4u);
        allocatedblock4 = newblock(12u);
        store<U32>(allocatedblock4, 8, 0u);
        store<U64>(allocatedblock4, 0, 0ull);
        value0 = value5 - value6;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock4, 0, value3);
        store<U32>(allocatedblock4, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = value6;
        do {
            value3 = browserhooks450(value3, value0) + 16u;
            value0 = value0 + 16u;
            word0 = value0;
        } while (word0 != value5);
        store<U32>(allocatedblock4, 4, value3);
        store<U32>(frame, 56, allocatedblock4);
        strings579((frame + 1520u), (frame + 64u), 373706u);
        value0 = load<U32>(frame, 1524);
        word0 = value0;
        if (word0 != (frame + 32u)) {
            value2 = browserhooks450((frame + 1520u), (frame + 48u));
            value4 = load<U32>(value0, 16);
            store<U32>(value0, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value4);
            value22 = load<F64>(value0, 24);
            store<U64>(value0, 24, load<U64>(frame, 1528));
            store<F64>(frame, 1528, value22);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 48u));
        if (!value6) goto done28;
        do {
            value5 = owners420((value5 - 16u));
            word0 = value5;
        } while (word0 != value6);
        goto done68;
    }
    if (!value6) goto done28;
done68:;
    freeblock(value6);
done28:;
    value0 = value9 + 5709372u;
    word0 = value0;
    if (!load<U32>(word0, 0)) goto branch73;
    store<U64>(frame, 38, 0ull);
    store<U64>(frame, 32, 0ull);
    value2 = frame + 32u;
    recordwriters1572(value20, value2);
    store<U64>(frame, 22, load<U64>(frame, 38));
    store<U64>(frame, 16, load<U64>(frame, 32));
    value4 = frame + 16u;
    value6 = value4 + ((value16 >> 3) & 31u);
    store<U8>(value6, 0, (U32(load<U8>(value6, 0)) | (1u << ((value16 & 7u) & 31))));
    value6 = 0u;
    word0 = frame;
    word1 = value2;
    word2 = value4;
    word3 = 0u;
    word4 = load<U32>(value0, 0);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    value0 = load<U32>(frame, 0);
    word0 = value0;
    if (!word0) goto done74;
    value13 = load<U32>(frame, 8);
    value14 = value13 + (value0 << 4);
    value5 = 0u;
    value7 = 0u;
repeat75:;
    value0 = load<U8>(value13, 8);
    word0 = value0;
    if (word0 == 255u) goto done7;
    store<U32>(frame, 48, (frame + 1512u));
    word0 = frame + 1520u;
    word1 = frame + 48u;
    word2 = value13;
    word3 = load<U32>(((value0 << 2) + 4428512u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (!(value5 < value7)) goto branch77;
    value0 = load<U32>(frame, 1520);
    store<U32>(value5, 0, value0);
    switch ((value0 - 3u)) {
        case 0: goto done81;
        case 1: goto done80;
        case 2: goto done79;
        default: goto done78;
    }
done81:;
    value0 = newblock(12u);
    value2 = load<U32>(frame, 1528);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value0, 0, load<U64>(value2, 0));
        store<U32>(value0, 8, load<U32>(value2, 8));
        store<U32>(value5, 8, value0);
        value5 = value5 + 16u;
        goto done76;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value0, word1, load<U32>(value2, 4));
    store<U32>(value5, 8, value0);
    value5 = value5 + 16u;
    goto done76;
done80:;
    allocatedblock5 = newblock(12u);
    value4 = load<U32>(frame, 1528);
    store<U32>(allocatedblock5, 8, 0u);
    store<U64>(allocatedblock5, 0, 0ull);
    value0 = load<U32>(value4, 4);
    word0 = value0;
    value3 = load<U32>(value4, 0);
    word1 = value3;
    if (word0 != word1) {
        value0 = value0 - value3;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock5, 0, value3);
        store<U32>(allocatedblock5, 4, value3);
        store<U32>(allocatedblock5, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = load<U32>(value4, 0);
        word0 = value0;
        value4 = load<U32>(value4, 4);
        word1 = value4;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value0) + 16u;
                value0 = value0 + 16u;
                word0 = value0;
            } while (word0 != value4);
        }
        store<U32>(allocatedblock5, 4, value3);
    }
    store<U32>(value5, 8, allocatedblock5);
    value5 = value5 + 16u;
    goto done76;
done79:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 1528);
    store<U32>(value5, 8, browserhooks495(word1, word2));
    value5 = value5 + 16u;
    goto done76;
done78:;
    store<U64>(value5, 8, load<U64>(frame, 1528));
    value5 = value5 + 16u;
    goto done76;
branch77:;
    value2 = S32((value5 - value6)) >> (4 & 31);
    value0 = value2 + 1u;
    word0 = value0;
    if (word0 >= 268435456u) goto done5;
    value4 = value7 - value6;
    value7 = S32(value4) >> (3 & 31);
    value12 = U32(value4 < 2147483632u) ? U32(U32(value0 < value7) ? value7 : value0) : 268435455u;
    if (value12) {
        if (value12 >= 268435456u) goto done10;
        word0 = newblock((value12 << 4));
        goto done86;
    }
    word0 = 0u;
done86:;
    value9 = word0;
    value4 = value2 << 4;
    value10 = value9 + value4;
    value0 = load<U32>(frame, 1520);
    store<U32>(value10, 0, value0);
    switch ((value0 - 3u)) {
        case 0: goto done91;
        case 1: goto done90;
        case 2: goto done89;
        default: goto done88;
    }
done91:;
    value0 = newblock(12u);
    value2 = load<U32>(frame, 1528);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value0, 0, load<U64>(value2, 0));
        store<U32>(value0, 8, load<U32>(value2, 8));
        goto done92;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value0, word1, load<U32>(value2, 4));
done92:;
    store<U32>((value4 + value9), 8u, value0);
    goto done87;
done90:;
    allocatedblock6 = newblock(12u);
    value7 = load<U32>(frame, 1528);
    store<U32>(allocatedblock6, 8, 0u);
    store<U64>(allocatedblock6, 0, 0ull);
    value0 = load<U32>(value7, 4);
    word0 = value0;
    value3 = load<U32>(value7, 0);
    word1 = value3;
    if (word0 != word1) {
        value0 = value0 - value3;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock6, 0, value3);
        store<U32>(allocatedblock6, 4, value3);
        store<U32>(allocatedblock6, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = load<U32>(value7, 0);
        word0 = value0;
        value7 = load<U32>(value7, 4);
        word1 = value7;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value0) + 16u;
                value0 = value0 + 16u;
                word0 = value0;
            } while (word0 != value7);
        }
        store<U32>(allocatedblock6, 4, value3);
    }
    store<U32>((value4 + value9), 8u, allocatedblock6);
    goto done87;
done89:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 1528);
    store<U32>((value4 + value9), 8u, browserhooks495(word1, word2));
    goto done87;
done88:;
    store<U64>((value4 + value9), 8u, load<U64>(frame, 1528));
done87:;
    value2 = value10;
    value4 = value2;
    word0 = value4;
    value0 = value5;
    word0 = value0;
    if (!(word0 != value6)) goto branch97;
repeat98:;
    value4 = value2 - 16u;
    value7 = value0 - 16u;
    value3 = load<U32>(value7, 0);
    store<U32>(value4, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done103;
        case 1: goto done102;
        case 2: goto done101;
        default: goto done100;
    }
done103:;
    value3 = newblock(12u);
    value0 = load<U32>((value0 - 8u), 0u);
    word0 = value0;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value0, 0));
        store<U32>(value3, 8, load<U32>(value0, 8));
        goto done104;
    }
    word1 = load<U32>(value0, 0);
    initterminatedtext(value3, word1, load<U32>(value0, 4));
done104:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done99;
done102:;
    allocatedblock7 = newblock(12u);
    value11 = load<U32>((value0 - 8u), 0u);
    store<U32>(allocatedblock7, 8, 0u);
    store<U64>(allocatedblock7, 0, 0ull);
    value0 = load<U32>(value11, 4);
    word0 = value0;
    value3 = load<U32>(value11, 0);
    word1 = value3;
    if (word0 != word1) {
        value0 = value0 - value3;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock7, 0, value3);
        store<U32>(allocatedblock7, 4, value3);
        store<U32>(allocatedblock7, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = load<U32>(value11, 0);
        word0 = value0;
        value11 = load<U32>(value11, 4);
        word1 = value11;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value0) + 16u;
                value0 = value0 + 16u;
                word0 = value0;
            } while (word0 != value11);
        }
        store<U32>(allocatedblock7, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock7);
    goto done99;
done101:;
    word1 = newblock(24u);
    word2 = load<U32>((value0 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done99;
done100:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value0 - 8u), 0u)));
done99:;
    value2 = value4;
    value0 = value7;
    word0 = value0;
    if (word0 != value6) goto repeat98;
    do {
        value5 = owners420((value5 - 16u));
        word0 = value5;
    } while (word0 != value6);
branch97:;
    value7 = value9 + (value12 << 4);
    value5 = value10 + 16u;
    if (value6) {
        freeblock(value6);
    }
    value6 = value4;
done76:;
    word0 = owners420((frame + 1520u));
    value13 = value13 + 16u;
    word0 = value13;
    if (word0 != value14) goto repeat75;
    if (value5 != value6) {
        store<U32>(frame, 48, 4u);
        allocatedblock8 = newblock(12u);
        store<U32>(allocatedblock8, 8, 0u);
        store<U64>(allocatedblock8, 0, 0ull);
        value0 = value5 - value6;
        word0 = value0;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value0);
        store<U32>(allocatedblock8, 0, value3);
        store<U32>(allocatedblock8, 8, (value3 + (U32(S32(value0) >> (4 & 31)) << 4)));
        value0 = value6;
        do {
            value3 = browserhooks450(value3, value0) + 16u;
            value0 = value0 + 16u;
            word0 = value0;
        } while (word0 != value5);
        store<U32>(allocatedblock8, 4, value3);
        store<U32>(frame, 56, allocatedblock8);
        buffers1571((frame + 1520u), (frame + 64u));
        value0 = load<U32>(frame, 1524);
        word0 = value0;
        if (word0 != (frame + 32u)) {
            value2 = browserhooks450((frame + 1520u), (frame + 48u));
            value4 = load<U32>(value0, 16);
            store<U32>(value0, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value4);
            value22 = load<F64>(value0, 24);
            store<U64>(value0, 24, load<U64>(frame, 1528));
            store<F64>(frame, 1528, value22);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 48u));
        if (!value6) goto done74;
        do {
            value5 = owners420((value5 - 16u));
            word0 = value5;
        } while (word0 != value6);
    }
    freeblock(value6);
done74:;
    store<U32>(frame, 0, 0u);
    freeblock(load<U32>(frame, 8));
branch73:;
    store<U32>(frame, 1520, 5u);
    word0 = newblock(24u);
    value0 = browserhooks495(word0, (frame + 64u));
    store<U32>(frame, 56, 0u);
    store<U64>(frame, 48, 0ull);
    store<U32>(frame, 1528, value0);
    value0 = frame + 48u;
    owners844((frame + 1520u), value0);
    word1 = load<U32>(frame, 48);
    word2 = value0;
    value0 = load<U8>(frame, 59);
    value2 = S32(S8(value0)) < 0;
    word1 = value2 ? word1 : word2;
    word2 = load<U32>(frame, 52);
    word0 = indirect412(value18, word1, (value2 ? word2 : value0));
    word0 = indirect412(word0, 428143u, 1u);
    textview{frame, 48}.release();
    word0 = owners420((frame + 1520u));
    value4 = load<U32>(frame, 76);
    word0 = value4;
    if (!word0) goto done11;
    value0 = 0u;
    value5 = load<U32>(frame, 68);
    value2 = load<U32>(frame, 64);
    do {
        if (S32(U32(load<S8>((value0 + value2), 0u))) < 0) goto done117;
        value6 = value5 + (value0 << 5);
        word0 = owners420((value6 + 16u));
        textview{value6}.release();
    done117:;
        ++value0;
        word0 = value0;
    } while (word0 != value4);
    freeblock(value2);
done11:;
    value23 = value23 + 1ull;
    if (!(value23 == 112ull)) {
        goto repeat8;
    done10:;
        browserhooks413();
        __builtin_trap();
    done7:;
        browserhooks413();
        __builtin_trap();
    }
    textfromstreambuffer(5310100u, value15);
    value23 = load<U64>(4429136u, 0);
    value0 = frame + 1368u;
    do {
        value6 = value0 + 4294967232u;
        word0 = value6;
        if (load<U8>(word0, 56)) {
            value4 = value0 - 12u;
            value2 = load<U32>(value4, 0);
            store<U32>(value4, 0, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value4 = value0 + 4294967232u;
            value2 = load<U32>(value4, 48);
            value0 = load<U32>(value4, 40);
            if (value0) {
                value7 = value2 + (value0 << 5);
                do {
                    value3 = load<U32>(value2, 8);
                    value5 = load<U32>(value2, 0);
                    if (value5) {
                        value0 = value3;
                        if (value5 & 1u) {
                            value0 = load<U8>(value3, 52);
                            word0 = value0;
                            if (!(word0 != 255u)) goto branch125;
                            store<U64>(frame, 64, value23);
                            word0 = frame + 1520u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 64u) + (value0 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch125:;
                            store<U8>(value3, 52, 255u);
                            value0 = value3 + 56u;
                        }
                        if ((value5 - 1u) & 536870911u) {
                            value5 = value3 + (value5 * 56u);
                        repeat127:;
                            value3 = load<U8>(value0, 52);
                            word0 = value3;
                            if (!(word0 != 255u)) goto branch128;
                            store<U64>(frame, 64, value23);
                            word0 = frame + 1520u;
                            word1 = value0 + 4u;
                            word2 = load<U32>(((frame + 64u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch128:;
                            store<U8>(value0, 52, 255u);
                            value3 = load<U8>(value0, 108);
                            word0 = value3;
                            if (!(word0 != 255u)) goto branch129;
                            store<U64>(frame, 64, value23);
                            word0 = frame + 1520u;
                            word1 = value0 + 60u;
                            word2 = load<U32>(((frame + 64u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch129:;
                            store<U8>(value0, 108, 255u);
                            value0 = value0 + 112u;
                            word0 = value0;
                            if (word0 != value5) goto repeat127;
                        }
                        value3 = load<U32>(value2, 8);
                    }
                    store<U32>(value2, 0, 0u);
                    freeblock(value3);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value7);
                value2 = load<U32>(value4, 48);
            }
            store<U32>(value4, 40, 0u);
            freeblock(value2);
        }
        value0 = value6;
        word0 = value0;
    } while (word0 != value19);
    store<U32>(frame, 396, 0u);
    freeblock(load<U32>(frame, 404));
    store<U32>(frame, 1432, 4598328u);
    store<U32>(frame, 1368, 4598288u);
    store<U32>(frame, 1376, 4598308u);
    store<U32>(value15, 0, 4597800u);
    textview{frame, 1412}.release();
    word0 = indirect669(value15);
    actions685(value17);
    clientmem::popframe(frame, 1536);
    goto done4;
done5:;
    abortapp();
    __builtin_trap();
done4:;
    store<U8>(5310112u, 0, 1u);
branch2:;
    word0 = load<U32>(5310100u, 0);
    word2 = S32(load<S8>(5310111u, 0)) < 0;
    return (word2 ? word0 : 5310100u);
}

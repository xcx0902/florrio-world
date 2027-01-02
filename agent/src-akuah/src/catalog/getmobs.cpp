#include "functions.hpp"

// 原函式 7002
U32 utilgetmobs() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 allocatedblock;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 allocatedblock5;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 allocatedblock6;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 allocatedblock2;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    U32 value30 = 0, value31 = 0, word0, word1, word2, word3;
    U64 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, wide1;
    U64 wide0;
    F64 value37 = 0, value38 = 0, decimal0;
    F64 magnitude;
    F64 roundedup;
    F64 maximum;
    F64 magnitude2;
    if (!(!load<U8>(5310096u, 0))) goto branch2;
    frame = clientmem::pushframe(1664);
    store<U32>(frame, 1568, 4598368u);
    store<U32>(frame, 1504, 4598348u);
    store<U32>(frame, 1512, 4598308u);
    store<U32>(frame, 1508, 0u);
    value23 = frame + 1568u;
    value1 = frame + 1516u;
    buffers735(value23, value1);
    store<U32>(frame, 1568, 4598328u);
    store<U32>(frame, 1504, 4598288u);
    store<U64>(frame, 1640, 18446744069414584320ull);
    store<U32>(frame, 1512, 4598308u);
    value22 = recordwriters734(value1);
    store<U32>(value22, 0, 4597800u);
    store<U64>((frame + 1556u), 0u, 0ull);
    store<U64>((frame + 1548u), 0u, 0ull);
    store<U32>((frame + 1564u), 0u, 24u);
    value1 = owners438((frame + 224u), 0u, 0u);
    store<U16>(frame, 364, 0u);
    store<U32>(frame, 360, 395079u);
    value2 = load<U8>(value1, 0);
    if (value2) {
        word0 = copymemory((frame + 376u), (value1 + 8u), (value2 << 4));
    }
    value24 = frame + 1512u;
    store<U8>((frame + 1496u), 0u, 0u);
    store<U8>((frame + 1440u), 0u, 0u);
    store<U8>((frame + 1432u), 0u, 0u);
    store<U8>((frame + 1376u), 0u, 0u);
    store<U8>((frame + 1368u), 0u, 0u);
    store<U8>((frame + 1312u), 0u, 0u);
    store<U8>((frame + 1304u), 0u, 0u);
    store<U8>((frame + 1248u), 0u, 0u);
    store<U8>((frame + 1240u), 0u, 0u);
    store<U8>((frame + 1184u), 0u, 0u);
    store<U8>((frame + 1176u), 0u, 0u);
    store<U8>((frame + 1120u), 0u, 0u);
    store<U8>((frame + 1112u), 0u, 0u);
    store<U8>((frame + 1056u), 0u, 0u);
    store<U8>((frame + 1048u), 0u, 0u);
    store<U8>(frame, 992, 0u);
    store<U8>(frame, 984, 0u);
    store<U8>(frame, 928, 0u);
    store<U8>(frame, 920, 0u);
    store<U8>(frame, 856, 0u);
    store<U8>(frame, 848, 0u);
    store<U8>(frame, 840, 0u);
    store<U8>(frame, 832, 0u);
    store<U8>(frame, 824, 0u);
    store<U8>(frame, 816, 0u);
    store<U8>(frame, 808, 0u);
    store<U8>(frame, 800, 0u);
    store<U8>(frame, 792, 0u);
    store<U8>(frame, 784, 0u);
    store<U8>(frame, 776, 0u);
    store<U8>(frame, 768, 0u);
    store<U8>(frame, 760, 0u);
    store<U8>(frame, 752, 0u);
    store<U8>(frame, 744, 0u);
    store<U8>(frame, 736, 0u);
    store<U8>(frame, 728, 0u);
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
    store<U8>(frame, 864, 0u);
    store<U8>(frame, 530, 0u);
    store<U16>(frame, 528, 5u);
    store<U64>(frame, 520, 18446744069414584321ull);
    store<U64>(frame, 512, 4311744513ull);
    store<U64>(frame, 504, 4646399597676068864ull);
    store<U8>(frame, 368, value2);
    store<U64>(frame, 537, 0ull);
    store<U64>(frame, 532, 0ull);
    store<U8>(value1, 0, 0u);
    value34 = load<U64>(4429136u, 0);
    value25 = frame + 160u;
    value26 = frame + 128u;
    value27 = frame + 376u;
    value28 = frame + 864u;
    value36 = 1ull;
    value21 = 1u;
repeat6:;
    value17 = mobdefinition((value21 & 255u));
    word0 = value17;
    if (!word0) goto done7;
    if (!load<U8>(value17, 155)) {
        if (!load<U8>(value17, 159)) goto done7;
    }
    store<U32>(frame, 220, 0u);
    store<U32>(frame, 212, 0u);
    store<U64>(frame, 204, 0ull);
    store<U32>(frame, 200, 4428592u);
    store<U64>(frame, 184, value36);
    store<U32>(frame, 176, 6u);
    buffers904((frame + 112u), (frame + 200u));
    value1 = load<U32>(frame, 116);
    word0 = value1;
    if (word0 != (frame + 160u)) {
        value2 = browserhooks450((frame + 112u), (frame + 176u));
        value4 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value37 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 120));
        store<F64>(frame, 120, value37);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 176u));
    value3 = load<U32>(value17, 0);
    store<U32>(frame, 176, 3u);
    value1 = newblock(12u);
    value2 = textlength(value3);
    word0 = value2;
    if (word0 >= 4294967280u) goto done5;
    if (value2 >= 11u) {
        value5 = (value2 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(value1, 8, (value5 | 2147483648u));
        store<U32>(value1, 0, value4);
        store<U32>(value1, 4, value2);
        goto done11;
    }
    store<U8>(value1, 11, value2);
    value4 = value1;
    if (value2) {
    done11:;
        word0 = copymemory(value4, value3, value2);
    }
    store<U8>((value2 + value4), 0u, 0u);
    store<U32>(frame, 184, value1);
    strings579((frame + 112u), (frame + 200u), 399299u);
    value1 = load<U32>(frame, 116);
    word0 = value1;
    if (word0 != (frame + 160u)) {
        value2 = browserhooks450((frame + 112u), (frame + 176u));
        value4 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value37 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 120));
        store<F64>(frame, 120, value37);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 176u));
    value2 = load<U8>(value17, 8);
    word0 = value2;
    if (word0 != U32(load<U8>(frame, 368))) goto done17;
    if (!value2) goto done16;
    value1 = value17 + 16u;
    value4 = value1 + (value2 << 4);
    value3 = 0u;
    do {
        word0 = load<U8>(value1, 0);
        value5 = value27 + (value3 << 4);
        word1 = value5;
        if (word0 != U32(load<U8>(word1, 0))) goto done17;
        decimal0 = load<F64>(value1, 8);
        if (decimal0 != load<F64>(value5, 8)) goto done17;
        ++value3;
        value1 = value1 + 16u;
        word0 = value1;
    } while (word0 != value4);
    goto done16;
done17:;
    value10 = 0u;
    if (!value2) {
        value9 = 0u;
        value13 = 0u;
        goto done19;
    }
    value11 = value17 + 16u;
    value19 = value11 + (value2 << 4);
    value13 = 0u;
    value9 = 0u;
repeat21:;
    value37 = load<F64>(value11, 8);
    store<U32>(frame, 64, 2u);
    if (value37 != value37) goto done5;
    magnitude = __builtin_fabs(value37);
    if (magnitude == __builtin_inf()) goto done5;
    value8 = 0u;
    store<U16>(frame, 120, U32(load<U16>(398111u, 0)));
    store<F64>(frame, 72, value37);
    store<F64>(frame, 136, value37);
    store<U32>(frame, 128, 2u);
    store<U16>(frame, 122, 2560u);
    store<U64>(frame, 112, load<U64>(398103u, 0));
    value32 = load<U8>(value11, 0);
    store<U64>(frame, 104, value32);
    store<U32>(frame, 96, 6u);
    store<U8>(frame, 155, 4u);
    store<U64>(frame, 168, value32);
    store<U32>(frame, 160, 6u);
    store<U8>(frame, 148, 0u);
    store<U32>(frame, 144, 1701869940u);
    store<U32>(frame, 196, 0u);
    store<U32>(frame, 188, 0u);
    store<U64>(frame, 180, 0ull);
    store<U32>(frame, 176, 4428592u);
    rehashtextvalues((frame + 176u), 3u);
    value1 = 0u;
repeat22:;
    value7 = (frame + 112u) + (value1 << 5);
    word0 = load<U32>(value7, 4);
    value1 = load<U8>(value7, 11);
    value12 = S32(S8(value1)) < 0;
    value2 = value12 ? word0 : value1;
    value4 = value2;
    word0 = value4;
    value16 = load<U32>(value7, 0);
    value6 = value12 ? value16 : value7;
    value1 = value6;
    word0 = value1;
    value5 = value2;
    word0 = value5;
    if (word0 < 4u) goto done23;
    value1 = value6;
    value3 = value2;
    value4 = value3;
    word0 = value4;
    value5 = value2 - 4u;
    word0 = value5;
    if (!(word0 & 4u)) {
        value1 = load<U32>(value6, 0) * 1540483477u;
        value4 = (((value1 >> 24) ^ value1) * 1540483477u) ^ (value2 * 1540483477u);
        value3 = value5;
        value1 = value12 ? (value16 + 4u) : (value7 | 4u);
    }
    if (value5 < 4u) goto done23;
    do {
        value5 = load<U32>(value1, 4) * 1540483477u;
        word0 = ((value5 >> 24) ^ value5) * 1540483477u;
        value5 = load<U32>(value1, 0) * 1540483477u;
        value4 = word0 ^ (((((value5 >> 24) ^ value5) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value1 = value1 + 8u;
        value3 = value3 - 8u;
        value5 = value3;
        word0 = value5;
    } while (value3 > 3u);
done23:;
    switch ((value5 - 1u)) {
        case 0: goto done27;
        case 1: goto done28;
        case 2: goto done29;
        default: goto done26;
    }
done29:;
    value4 = (U32(load<U8>(value1, 2)) << 16) ^ value4;
done28:;
    value4 = (U32(load<U8>(value1, 1)) << 8) ^ value4;
done27:;
    value4 = (value4 ^ U32(load<U8>(value1, 0))) * 1540483477u;
done26:;
    value1 = ((value4 >> 13) ^ value4) * 1540483477u;
    value32 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value32 = (value32 >> (32ull & 63)) ^ value32;
    value35 = (value32 & 127ull) * 72340172838076673ull;
    value14 = U32(value32);
    value1 = value14 >> 7;
    value16 = 0u;
    value5 = load<U32>(frame, 180);
    value15 = load<U32>(frame, 176);
    value4 = load<U32>(frame, 188);
repeat32:;
    value1 = value1 & value4;
    value33 = load<U64>((value15 + value1), 0u);
    value32 = value33 ^ value35;
    value32 = ((value32 ^ 18446744073709551615ull) & (value32 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!value32) goto done34;
    if (!value2) {
        do {
            value12 = ((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value1) & value4;
            value3 = value5 + (value12 << 5);
            word0 = !textview{value3}.size();
            if (word0) goto done33;
            value32 = (value32 - 1ull) & value32;
            wide0 = value32;
        } while (!U32(!wide0));
        goto done34;
    }
    do {
        value12 = ((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value1) & value4;
        value3 = value5 + (value12 << 5);
        word1 = load<U32>(value3, 4);
        value18 = load<U8>(value3, 11);
        word2 = value18;
        value18 = S32(S8(value18)) < 0;
        if (value2 == (value18 ? word1 : word2)) {
            word0 = load<U32>(value3, 0);
            if (!(comparebytes((value18 ? word0 : value3), value6, value2))) goto done33;
        }
        value32 = (value32 - 1ull) & value32;
        wide0 = value32;
    } while (wide0 != 0ull);
done34:;
    word0 = ((value33 & ((value33 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value16 = value16 + 8u;
        value1 = value16 + value1;
        goto repeat32;
    done33:;
        if (value12 != 4294967295u) goto done30;
    }
    value6 = claimtextvalueslot((frame + 176u), value14);
    value2 = load<U32>(frame, 180) + (value6 << 5);
    if (S32(load<S8>(value7, 11)) >= 0) {
        store<U64>(value2, 0, load<U64>(value7, 0));
        store<U32>(value2, 8, load<U32>(value7, 8));
        goto done39;
    }
    word1 = load<U32>(value7, 0);
    initterminatedtext(value2, word1, load<U32>(value7, 4));
done39:;
    value1 = load<U32>(value7, 16);
    store<U32>(value2, 16, value1);
    switch ((value1 - 3u)) {
        case 0: goto done45;
        case 1: goto done44;
        case 2: goto done43;
        default: goto done42;
    }
done45:;
    value1 = newblock(12u);
    value4 = load<U32>(value7, 24);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value4, 0));
        store<U32>(value1, 8, load<U32>(value4, 8));
        store<U32>(value2, 24, value1);
        goto done41;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value1, word1, load<U32>(value4, 4));
    store<U32>(value2, 24, value1);
    goto done41;
done44:;
    allocatedblock = newblock(12u);
    value5 = load<U32>(value7, 24);
    store<U32>(allocatedblock, 8, 0u);
    store<U64>(allocatedblock, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(allocatedblock, 0, value3);
        store<U32>(allocatedblock, 4, value3);
        store<U32>(allocatedblock, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(allocatedblock, 4, value3);
    }
    store<U32>(value2, 24, allocatedblock);
    goto done41;
done43:;
    word1 = newblock(24u);
    word2 = load<U32>(value7, 24);
    store<U32>(value2, 24, browserhooks495(word1, word2));
    goto done41;
done42:;
    store<U64>(value2, 24, load<U64>(value7, 24));
done41:;
    value1 = load<U32>(frame, 176);
    value2 = value14 & 127u;
    store<U8>((value1 + value6), 0u, value2);
    value4 = load<U32>(frame, 188);
    store<U8>((value1 + ((value4 & (value6 - 8u)) + (value4 & 7u))), 1u, value2);
done30:;
    value1 = 1u;
    value2 = value8;
    value8 = 1u;
    if (!value2) goto repeat22;
    if (value10 > value13) {
        store<U32>(value13, 0, 5u);
        word1 = newblock(24u);
        store<U32>(value13, 8, (browserhooks495(word1, (frame + 176u))));
        value13 = value13 + 16u;
        goto done50;
    }
    value2 = S32((value13 - value9)) >> (4 & 31);
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 >= 268435456u) goto done5;
    value4 = value10 - value9;
    value3 = S32(value4) >> (3 & 31);
    value7 = U32(value4 < 2147483632u) ? U32(U32(value1 < value3) ? value3 : value1) : 268435455u;
    if (value7) {
        if (value7 >= 268435456u) goto done15;
        word0 = newblock((value7 << 4));
        goto done52;
    }
    word0 = 0u;
done52:;
    value12 = word0;
    value5 = word0 + (value2 << 4);
    store<U32>(value5, 0, 5u);
    word1 = newblock(24u);
    store<U32>(value5, 8, (browserhooks495(word1, (frame + 176u))));
    value2 = value5;
    value4 = value2;
    word0 = value4;
    value1 = value13;
    word0 = value1;
    if (!(word0 != value9)) goto branch53;
repeat54:;
    value4 = value2 - 16u;
    value10 = value1 - 16u;
    value3 = load<U32>(value10, 0);
    store<U32>(value4, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done59;
        case 1: goto done58;
        case 2: goto done57;
        default: goto done56;
    }
done59:;
    value3 = newblock(12u);
    value1 = load<U32>((value1 - 8u), 0u);
    word0 = value1;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value1, 0));
        store<U32>(value3, 8, load<U32>(value1, 8));
        goto done60;
    }
    word1 = load<U32>(value1, 0);
    initterminatedtext(value3, word1, load<U32>(value1, 4));
done60:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done55;
done58:;
    value6 = newblock(12u);
    value8 = load<U32>((value1 - 8u), 0u);
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value1 = load<U32>(value8, 4);
    word0 = value1;
    value3 = load<U32>(value8, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(value6, 0, value3);
        store<U32>(value6, 4, value3);
        store<U32>(value6, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value8, 0);
        word0 = value1;
        value8 = load<U32>(value8, 4);
        word1 = value8;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value8);
        }
        store<U32>(value6, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, value6);
    goto done55;
done57:;
    word1 = newblock(24u);
    word2 = load<U32>((value1 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done55;
done56:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value1 - 8u), 0u)));
done55:;
    value2 = value4;
    value1 = value10;
    word0 = value1;
    if (word0 != value9) goto repeat54;
    do {
        value13 = owners420((value13 - 16u));
        word0 = value13;
    } while (word0 != value9);
branch53:;
    value10 = value12 + (value7 << 4);
    value13 = value5 + 16u;
    if (value9) {
        freeblock(value9);
    }
    value9 = value4;
done50:;
    value3 = load<U32>(frame, 188);
    if (value3) {
        value1 = 0u;
        value5 = load<U32>(frame, 180);
        value2 = load<U32>(frame, 176);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done69;
            value4 = value5 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done69:;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
        freeblock(value2);
        store<U32>(frame, 188, 0u);
        store<U64>(frame, 180, 0ull);
        store<U32>(frame, 176, 4428592u);
    }
    word0 = owners420(value25);
    textview{frame, 144}.release();
    word0 = owners420(value26);
    textview{frame, 112}.release();
    word0 = owners420((frame + 96u));
    word0 = owners420((frame + 64u));
    value11 = value11 + 16u;
    word0 = value11;
    if (word0 != value19) goto repeat21;
done19:;
    store<U32>(frame, 176, 4u);
    value2 = newblock(12u);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value10 = value9 == value13;
    word0 = value10;
    if (!word0) {
        value1 = value13 - value9;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = value9;
        do {
            value3 = browserhooks450(value3, value1) + 16u;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value13);
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 184, value2);
    value12 = 0u;
    value1 = 3017872u;
    value2 = load<U32>(frame, 204);
    value11 = load<U32>(frame, 200);
    value3 = load<U32>(frame, 212);
repeat76:;
    value5 = value1 & value3;
    value33 = load<U64>((value11 + value5), 0u);
    value35 = value33 & 9259542123273814144ull;
    value32 = (value35 ^ 9259542123273814144ull) & ((value33 ^ 8246779703540740722ull) - 72340172838076673ull);
    if (!U32(!value32)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value5) & value3;
            value1 = value2 + (value4 << 5);
            word0 = load<U32>(value1, 4);
            value6 = load<U8>(value1, 11);
            word1 = value6;
            value6 = S32(S8(value6)) < 0;
            word2 = value6;
            if ((word2 ? word0 : word1) == 5u) {
                word0 = load<U32>(value1, 0);
                if (!(comparebytes((value6 ? word0 : value1), 373610u, 5u))) goto done77;
            }
            value32 = (value32 - 1ull) & value32;
            wide0 = value32;
        } while (wide0 != 0ull);
    }
    if (!((value35 & ((value33 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
        value12 = value12 + 8u;
        value1 = value12 + value5;
        goto repeat76;
    done77:;
        if (value4 != 4294967295u) goto done74;
    }
    value4 = claimtextvalueslot((frame + 200u), 386287730u);
    value2 = load<U32>(frame, 204);
    value1 = value2 + (value4 << 5);
    store<U32>(value1, 0, load<U32>(373610u, 0));
    store<U8>(value1, 11, 5u);
    store<U32>(value1, 16, 0u);
    store<U8>(value1, 5, 0u);
    store<U8>(value1, 4, U32(load<U8>(373614u, 0)));
    value1 = load<U32>(frame, 200);
    store<U8>((value4 + value1), 0u, 114u);
    value3 = load<U32>(frame, 212);
    store<U8>((value1 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, 114u);
done74:;
    value1 = value2 + (value4 << 5);
    word0 = value1;
    if (word0 != (frame + 160u)) {
        value2 = browserhooks450((frame + 112u), (frame + 176u));
        value4 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value37 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 120));
        store<F64>(frame, 120, value37);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 176u));
    if (!value9) goto done16;
    if (!value10) {
        do {
            value13 = owners420((value13 - 16u));
            word0 = value13;
        } while (word0 != value9);
    }
    freeblock(value9);
done16:;
    value9 = 0u;
    store<U32>(frame, 196, 0u);
    store<U32>(frame, 188, 0u);
    store<U64>(frame, 180, 0ull);
    store<U32>(frame, 176, 4428592u);
    value13 = value17 + 16u;
    value18 = 0u;
    value11 = 0u;
    value10 = 0u;
repeat84:;
    store<U8>(frame, 90, 0u);
    store<U8>(frame, 88, value21);
    store<U8>(frame, 89, value9);
    word1 = load<U32>(value17, 144);
    value19 = reinterpret_cast<U32(*)(U32)>(word1)((frame + 88u));
    store<U32>(frame, 84, 0u);
    store<U32>(frame, 76, 0u);
    store<U64>(frame, 68, 0ull);
    store<U32>(frame, 64, 4428592u);
    value1 = value17 + (value9 << 5);
    value2 = value1;
    word0 = value2;
    if (load<U8>(value1, 192)) {
        value32 = load<U64>(value2, 184);
        goto done85;
    }
    value37 = 0.0;
    value1 = load<U8>(value17, 8);
    if (!value1) goto branch87;
    value5 = value13 + (value1 << 4);
    value4 = value13;
repeat88:;
    value1 = 0u;
    value3 = load<U8>(value4, 0);
    word0 = value3;
    if (!word0) goto done89;
repeat90:;
    value3 = value3 & 255u;
    word0 = value3;
    if (!word0) goto done91;
    initpetals();
    if (value3 > 118u) goto done91;
    initpetals();
    word0 = !((U32(load<U8>((((value3 * 40u) + (value1 >> 3)) + 5716262u), 0u)) >> ((value1 & 7u) & 31)) & 1u);
    if (word0) goto done91;
    store<U8>(frame, 128, 0u);
    store<U64>(frame, 120, 11038065950720ull);
    store<U64>(frame, 112, 4607182418800017408ull);
    value3 = U32(load<U8>(value17, 4));
    value6 = U32(load<U8>(value4, 0));
    store<U8>(frame, 97, value1);
    store<U8>(frame, 96, value6);
    value38 = load<F64>(value4, 8);
    store<U16>(frame, 14, U32(load<U16>(frame, 96)));
    value38 = dropchance(value3, value9, (frame + 112u), (frame + 14u), value38);
    if (value38 == 0.0) goto done91;
    value32 = 0ull;
    value3 = load<U8>(value4, 0);
    value6 = value3 - 94u;
    word0 = value6;
    if (((1u << (value6 & 31)) & 16794625u) ? U32(word0 <= 24u) : 0u) goto done92;
    switch ((value3 - 1u)) {
        case 0: goto done92;
        case 1: goto done93;
        case 2: goto done93;
        case 3: goto done92;
        default: goto done93;
    }
done93:;
    if ((value1 & 255u) > 7u) goto done92;
    value32 = load<U64>(((value1 << 3) + 443216u), 0u);
done92:;
    value37 = (value38 * F64(S64(value32))) + value37;
done91:;
    ++value1;
    word0 = value1;
    if (word0 == 10u) goto done89;
    value3 = U32(load<U8>(value4, 0));
    goto repeat90;
done89:;
    value4 = value4 + 16u;
    word0 = value4;
    if (word0 != value5) goto repeat88;
branch87:;
    store<U8>(value2, 192, 1u);
    word0 = value2;
    roundedup = __builtin_ceil((value37 * 0.2));
    maximum = __builtin_wasm_max_f64(roundedup, 1.0);
    magnitude2 = __builtin_fabs(maximum);
    if (magnitude2 < 9.223372036854776e+18) {
        wide1 = __builtin_wasm_trunc_s_i64_f64(maximum);
        goto done94;
    }
    wide1 = 9223372036854775808ull;
done94:;
    value32 = wide1;
    store<U64>(word0, 184, wide1);
done85:;
    store<U64>(frame, 104, value32);
    store<U32>(frame, 96, 6u);
    strings579((frame + 112u), (frame + 64u), 380626u);
    value4 = load<U32>(frame, 116);
    word0 = value4;
    if (!(word0 != (frame + 80u))) goto branch96;
    value1 = load<U32>(frame, 96);
    store<U32>(frame, 112, value1);
    switch ((value1 - 3u)) {
        case 0: goto done101;
        case 1: goto done100;
        case 2: goto done99;
        default: goto done98;
    }
done101:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 104);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 120, value1);
        goto done97;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 120, value1);
    goto done97;
done100:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 104);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 120, value2);
    goto done97;
done99:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 104);
    store<U32>(frame, 120, browserhooks495(word1, word2));
    goto done97;
done98:;
    store<U64>(frame, 120, load<U64>(frame, 104));
done97:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 112));
    store<U32>(frame, 112, value1);
    value37 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 120));
    store<F64>(frame, 120, value37);
    word0 = owners420((frame + 112u));
branch96:;
    value1 = frame + 96u;
    word0 = owners420(value1);
    value2 = 0u;
    store<U32>(5582904u, 0, (frame + 48u));
    store<U32>(frame, 56, 0u);
    store<U64>(frame, 48, 0ull);
    word0 = value1;
    word1 = value19;
    word2 = 0u;
    word3 = load<U32>(value19, 0);
    word3 = load<U32>(word3, 32);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(5582904u, 0, 0u);
    store<U32>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    value3 = 0u;
    value1 = load<U32>(frame, 48);
    if (!value1) goto branch106;
    value16 = load<U32>(frame, 56);
    value29 = value16 + (value1 << 4);
repeat108:;
    value1 = load<U32>(value16, 0);
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value32 = U64(value1) * 3432918353ull;
    value32 = (value32 >> (32ull & 63)) ^ value32;
    value35 = (value32 & 127ull) * 72340172838076673ull;
    value4 = U32(value32) >> 7;
    value5 = 0u;
    value6 = load<U32>(4655544u, 0);
    value8 = load<U32>(4655540u, 0);
    value2 = load<U32>(4655552u, 0);
repeat113:;
    value4 = value2 & value4;
    value33 = load<U64>((value8 + value4), 0u);
    value32 = value33 ^ value35;
    value32 = ((value32 ^ 18446744073709551615ull) & (value32 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value32)) {
        do {
            value7 = ((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value4) & value2;
            value3 = value6 + (value7 * 12u);
            word0 = value3;
            if (load<U32>(word0, 0) == value1) goto done114;
            value32 = (value32 - 1ull) & value32;
            wide0 = value32;
        } while (wide0 != 0ull);
    }
    word0 = ((value33 & ((value33 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value5 = value5 + 8u;
        value4 = value5 + value4;
        goto repeat113;
    done114:;
        if (value2 != value7) goto done111;
    }
    store<U32>(frame, 0, value1);
    recordwriters381(366908u, frame);
    value7 = 0u;
    word0 = 4601969u;
    goto done110;
done111:;
    value7 = load<U32>(value3, 8);
    word0 = load<U32>(value3, 4);
done110:;
    value30 = word0;
    value12 = load<U32>(value16, 12);
    value2 = load<U32>(value16, 4);
    value1 = 0u;
    store<U32>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    if (!value2) goto branch118;
    value31 = value12 + (value2 << 4);
    value5 = 0u;
repeat119:;
    value2 = load<U8>(value12, 8);
    word0 = value2;
    if (word0 == 255u) goto done117;
    store<U32>(frame, 1656, (frame + 1648u));
    word0 = frame + 112u;
    word1 = frame + 1656u;
    word2 = value12;
    word3 = load<U32>(((value2 << 2) + 4428512u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value4 = load<U32>(frame, 24);
    word0 = value4;
    if (!(word0 > value1)) goto branch121;
    value2 = load<U32>(frame, 112);
    store<U32>(value1, 0, value2);
    switch ((value2 - 3u)) {
        case 0: goto done126;
        case 1: goto done125;
        case 2: goto done124;
        default: goto done123;
    }
done126:;
    value2 = newblock(12u);
    value4 = load<U32>(frame, 120);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value2, 0, load<U64>(value4, 0));
        store<U32>(value2, 8, load<U32>(value4, 8));
        store<U32>(value1, 8, value2);
        goto done122;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value2, word1, load<U32>(value4, 4));
    store<U32>(value1, 8, value2);
    goto done122;
done125:;
    value2 = newblock(12u);
    value6 = load<U32>(frame, 120);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value4 = load<U32>(value6, 4);
    word0 = value4;
    value3 = load<U32>(value6, 0);
    word1 = value3;
    if (word0 != word1) {
        value3 = value4 - value3;
        word0 = value3;
        if (S32(word0) < 0) goto done5;
        value4 = newblock(value3);
        store<U32>(value2, 0, value4);
        store<U32>(value2, 4, value4);
        store<U32>(value2, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
        value3 = load<U32>(value6, 0);
        word0 = value3;
        value6 = load<U32>(value6, 4);
        word1 = value6;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value6);
        }
        store<U32>(value2, 4, value4);
    }
    store<U32>(value1, 8, value2);
    goto done122;
done124:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 120);
    store<U32>(value1, 8, browserhooks495(word1, word2));
    goto done122;
done123:;
    store<U64>(value1, 8, load<U64>(frame, 120));
done122:;
    value1 = value1 + 16u;
    store<U32>(frame, 20, value1);
    goto done120;
branch121:;
    value3 = S32((value1 - value5)) >> (4 & 31);
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 >= 268435456u) goto done5;
    value4 = value4 - value5;
    value6 = S32(value4) >> (3 & 31);
    value20 = U32(value4 < 2147483632u) ? U32(U32(value2 < value6) ? value6 : value2) : 268435455u;
    if (value20) {
        if (value20 >= 268435456u) goto done15;
        word0 = newblock((value20 << 4));
        goto done131;
    }
    word0 = 0u;
done131:;
    value8 = word0;
    value14 = value3 << 4;
    value2 = value8 + value14;
    value4 = load<U32>(frame, 112);
    store<U32>(value2, 0, value4);
    switch ((value4 - 3u)) {
        case 0: goto done136;
        case 1: goto done135;
        case 2: goto done134;
        default: goto done133;
    }
done136:;
    value4 = newblock(12u);
    value3 = load<U32>(frame, 120);
    word0 = value3;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value4, 0, load<U64>(value3, 0));
        store<U32>(value4, 8, load<U32>(value3, 8));
        goto done137;
    }
    word1 = load<U32>(value3, 0);
    initterminatedtext(value4, word1, load<U32>(value3, 4));
done137:;
    store<U32>((value8 + value14), 8u, value4);
    goto done132;
done135:;
    value6 = newblock(12u);
    value15 = load<U32>(frame, 120);
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value4 = load<U32>(value15, 4);
    word0 = value4;
    value3 = load<U32>(value15, 0);
    word1 = value3;
    if (word0 != word1) {
        value3 = value4 - value3;
        word0 = value3;
        if (S32(word0) < 0) goto done5;
        value4 = newblock(value3);
        store<U32>(value6, 0, value4);
        store<U32>(value6, 4, value4);
        store<U32>(value6, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
        value3 = load<U32>(value15, 0);
        word0 = value3;
        value15 = load<U32>(value15, 4);
        word1 = value15;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value15);
        }
        store<U32>(value6, 4, value4);
    }
    store<U32>((value8 + value14), 8u, value6);
    goto done132;
done134:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 120);
    store<U32>((value8 + value14), 8u, browserhooks495(word1, word2));
    goto done132;
done133:;
    store<U64>((value8 + value14), 8u, load<U64>(frame, 120));
done132:;
    value20 = value8 + (value20 << 4);
    value4 = value2 + 16u;
    if (value1 == value5) {
        store<U32>(frame, 24, value20);
        store<U32>(frame, 20, value4);
        store<U32>(frame, 16, value2);
        goto done142;
    }
repeat144:;
    value6 = value2 - 16u;
    value8 = value1 - 16u;
    value3 = load<U32>(value8, 0);
    store<U32>(value6, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done149;
        case 1: goto done148;
        case 2: goto done147;
        default: goto done146;
    }
done149:;
    value3 = newblock(12u);
    value1 = load<U32>((value1 - 8u), 0u);
    word0 = value1;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value1, 0));
        store<U32>(value3, 8, load<U32>(value1, 8));
        goto done150;
    }
    word1 = load<U32>(value1, 0);
    initterminatedtext(value3, word1, load<U32>(value1, 4));
done150:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done145;
done148:;
    allocatedblock2 = newblock(12u);
    value15 = load<U32>((value1 - 8u), 0u);
    store<U32>(allocatedblock2, 8, 0u);
    store<U64>(allocatedblock2, 0, 0ull);
    value1 = load<U32>(value15, 4);
    word0 = value1;
    value3 = load<U32>(value15, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(allocatedblock2, 0, value3);
        store<U32>(allocatedblock2, 4, value3);
        store<U32>(allocatedblock2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value15, 0);
        word0 = value1;
        value15 = load<U32>(value15, 4);
        word1 = value15;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value15);
        }
        store<U32>(allocatedblock2, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock2);
    goto done145;
done147:;
    word1 = newblock(24u);
    word2 = load<U32>((value1 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done145;
done146:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value1 - 8u), 0u)));
done145:;
    value2 = value6;
    value1 = value8;
    word0 = value1;
    if (word0 != value5) goto repeat144;
    store<U32>(frame, 24, value20);
    value3 = load<U32>(frame, 20);
    store<U32>(frame, 20, value4);
    value1 = load<U32>(frame, 16);
    store<U32>(frame, 16, value2);
    if (value1 != value3) {
        do {
            value3 = owners420((value3 - 16u));
            word0 = value3;
        } while (word0 != value1);
    }
done142:;
    if (value1) {
        freeblock(value1);
    }
    value1 = value4;
    value5 = value2;
done120:;
    word0 = owners420((frame + 112u));
    value12 = value12 + 16u;
    word0 = value12;
    if (word0 != value31) goto repeat119;
    value1 = load<U32>(frame, 16);
branch118:;
    store<U32>(frame, 112, 3u);
    value2 = newblock(12u);
    if (value7 >= 4294967280u) goto done5;
    if (value7 >= 11u) {
        value3 = (value7 + 16u) & 4294967280u;
        value4 = newblock(value3);
        store<U32>(value2, 8, (value3 | 2147483648u));
        store<U32>(value2, 0, value4);
        store<U32>(value2, 4, value7);
        goto done159;
    }
    store<U8>(value2, 11, value7);
    value4 = value2;
    if (value7) {
    done159:;
        word0 = copymemory(value4, value30, value7);
    }
    store<U8>((value4 + value7), 0u, 0u);
    store<U32>(frame, 120, value2);
    word1 = value1;
    value1 = frame + 112u;
    browserhooks2436((frame + 16u), word1, value1);
    word0 = owners420(value1);
    value6 = load<U32>(frame, 36);
    word0 = value6;
    if (word0 < load<U32>(frame, 40)) {
        store<U32>(value6, 0, 4u);
        allocatedblock3 = newblock(12u);
        store<U32>(allocatedblock3, 8, 0u);
        store<U64>(allocatedblock3, 0, 0ull);
        value1 = load<U32>(frame, 20);
        word0 = value1;
        value2 = load<U32>(frame, 16);
        word1 = value2;
        if (word0 != word1) {
            value3 = value1 - value2;
            word0 = value3;
            if (S32(word0) < 0) goto done5;
            value4 = newblock(value3);
            store<U32>(allocatedblock3, 0, value4);
            store<U32>(allocatedblock3, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
            value3 = value2;
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value1);
            store<U32>(allocatedblock3, 4, value4);
        }
        store<U32>(value6, 8, allocatedblock3);
        store<U32>(frame, 36, (value6 + 16u));
        goto done161;
    }
    value2 = load<U32>(frame, 16);
    value1 = load<U32>(frame, 20);
    browserhooks2435((frame + 32u), value2, value1);
done161:;
    if (value2) {
        if (value1 != value2) {
            do {
                value1 = owners420((value1 - 16u));
                word0 = value1;
            } while (word0 != value2);
        }
        freeblock(value2);
    }
    value16 = value16 + 16u;
    word0 = value16;
    if (!(word0 == value29)) {
        goto repeat108;
    done117:;
        browserhooks413();
        __builtin_trap();
    }
    value3 = load<U32>(frame, 36);
    value2 = load<U32>(frame, 32);
branch106:;
    store<U32>(frame, 16, 4u);
    allocatedblock4 = newblock(12u);
    store<U32>(allocatedblock4, 8, 0u);
    store<U64>(allocatedblock4, 0, 0ull);
    value7 = value2 == value3;
    word0 = value7;
    if (!word0) {
        value1 = value3 - value2;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value4 = newblock(value1);
        store<U32>(allocatedblock4, 0, value4);
        store<U32>(allocatedblock4, 8, (value4 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = value2;
        do {
            value4 = browserhooks450(value4, value1) + 16u;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value3);
        store<U32>(allocatedblock4, 4, value4);
    }
    store<U32>(frame, 24, allocatedblock4);
    buffers1571((frame + 112u), (frame + 64u));
    value6 = load<U32>(frame, 116);
    word1 = value6;
    if (!(frame != word1)) goto branch170;
    value1 = load<U32>(frame, 16);
    store<U32>(frame, 112, value1);
    switch ((value1 - 3u)) {
        case 0: goto done175;
        case 1: goto done174;
        case 2: goto done173;
        default: goto done172;
    }
done175:;
    value1 = newblock(12u);
    value4 = load<U32>(frame, 24);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value4, 0));
        store<U32>(value1, 8, load<U32>(value4, 8));
        store<U32>(frame, 120, value1);
        goto done171;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value1, word1, load<U32>(value4, 4));
    store<U32>(frame, 120, value1);
    goto done171;
done174:;
    allocatedblock5 = newblock(12u);
    value8 = load<U32>(frame, 24);
    store<U32>(allocatedblock5, 8, 0u);
    store<U64>(allocatedblock5, 0, 0ull);
    value1 = load<U32>(value8, 4);
    word0 = value1;
    value4 = load<U32>(value8, 0);
    word1 = value4;
    if (word0 != word1) {
        value1 = value1 - value4;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value4 = newblock(value1);
        store<U32>(allocatedblock5, 0, value4);
        store<U32>(allocatedblock5, 4, value4);
        store<U32>(allocatedblock5, 8, (value4 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value8, 0);
        word0 = value1;
        value8 = load<U32>(value8, 4);
        word1 = value8;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value8);
        }
        store<U32>(allocatedblock5, 4, value4);
    }
    store<U32>(frame, 120, allocatedblock5);
    goto done171;
done173:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 24);
    store<U32>(frame, 120, browserhooks495(word1, word2));
    goto done171;
done172:;
    store<U64>(frame, 120, load<U64>(frame, 24));
done171:;
    value1 = load<U32>(value6, 16);
    store<U32>(value6, 16, load<U32>(frame, 112));
    store<U32>(frame, 112, value1);
    value37 = load<F64>(value6, 24);
    store<U64>(value6, 24, load<U64>(frame, 120));
    store<F64>(frame, 120, value37);
    word0 = owners420((frame + 112u));
branch170:;
    word0 = owners420((frame + 16u));
    if (value2) {
        if (!value7) {
            do {
                value3 = owners420((value3 - 16u));
                word0 = value3;
            } while (word0 != value2);
        }
        freeblock(value2);
    }
    value2 = load<U32>(frame, 108);
    value1 = load<U32>(frame, 100);
    if (value1) {
        value5 = value2 + (value1 << 5);
        do {
            value3 = load<U32>(value2, 8);
            value4 = load<U32>(value2, 0);
            if (value4) {
                value1 = value3;
                if (value4 & 1u) {
                    value1 = load<U8>(value3, 52);
                    word0 = value1;
                    if (word0 != 255u) {
                        store<U64>(frame, 112, value34);
                        word0 = frame + 16u;
                        word1 = value3 + 4u;
                        word2 = load<U32>(((frame + 112u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value3, 52, 255u);
                    value1 = value3 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value4 = value3 + (value4 * 56u);
                    do {
                        value3 = load<U8>(value1, 52);
                        word0 = value3;
                        if (word0 != 255u) {
                            store<U64>(frame, 112, value34);
                            word0 = frame + 16u;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 112u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value3 = load<U8>(value1, 108);
                        word0 = value3;
                        if (word0 != 255u) {
                            store<U64>(frame, 112, value34);
                            word0 = frame + 16u;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 112u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value4);
                }
                value3 = load<U32>(value2, 8);
            }
            store<U32>(value2, 0, 0u);
            freeblock(value3);
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value5);
        value2 = load<U32>(frame, 108);
    }
    store<U32>(frame, 100, 0u);
    freeblock(value2);
    value2 = load<U32>(frame, 56);
    value4 = load<U32>(frame, 48);
    if (value4) {
        value3 = 0u;
        value1 = value2;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 4, 0u);
                freeblock(load<U32>(value1, 12));
                value1 = value1 + 16u;
                ++value3;
                word0 = value3;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 268435455u) >= 3u) {
            value2 = value2 + (value4 << 4);
            do {
                store<U32>(value1, 4, 0u);
                freeblock(load<U32>(value1, 12));
                store<U32>(value1, 20, 0u);
                freeblock(load<U32>(value1, 28));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                store<U32>(value1, 52, 0u);
                freeblock(load<U32>(value1, 60));
                value1 = value1 + 64u;
                word0 = value1;
            } while (word0 != value2);
        }
        value2 = load<U32>(frame, 56);
    }
    store<U32>(frame, 48, 0u);
    freeblock(value2);
    owners2434((frame + 176u), (frame + 64u));
    if (value11 < value18) {
        store<U32>(value11, 0, 5u);
        word1 = newblock(24u);
        store<U32>(value11, 8, (browserhooks495(word1, (frame + 64u))));
        value11 = value11 + 16u;
        goto done197;
    }
    value2 = S32((value11 - value10)) >> (4 & 31);
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 >= 268435456u) goto done5;
    value4 = value18 - value10;
    value3 = S32(value4) >> (3 & 31);
    value12 = U32(value4 < 2147483632u) ? U32(U32(value1 < value3) ? value3 : value1) : 268435455u;
    if (value12) {
        if (value12 >= 268435456u) goto done15;
        word0 = newblock((value12 << 4));
        goto done199;
    }
    word0 = 0u;
done199:;
    value16 = word0;
    value5 = word0 + (value2 << 4);
    store<U32>(value5, 0, 5u);
    word1 = newblock(24u);
    store<U32>(value5, 8, (browserhooks495(word1, (frame + 64u))));
    value2 = value5;
    value4 = value2;
    word0 = value4;
    value1 = value11;
    word0 = value1;
    if (!(word0 != value10)) goto branch200;
repeat201:;
    value4 = value2 - 16u;
    value6 = value1 - 16u;
    value3 = load<U32>(value6, 0);
    store<U32>(value4, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done206;
        case 1: goto done205;
        case 2: goto done204;
        default: goto done203;
    }
done206:;
    value3 = newblock(12u);
    value1 = load<U32>((value1 - 8u), 0u);
    word0 = value1;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value1, 0));
        store<U32>(value3, 8, load<U32>(value1, 8));
        goto done207;
    }
    word1 = load<U32>(value1, 0);
    initterminatedtext(value3, word1, load<U32>(value1, 4));
done207:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done202;
done205:;
    allocatedblock6 = newblock(12u);
    value7 = load<U32>((value1 - 8u), 0u);
    store<U32>(allocatedblock6, 8, 0u);
    store<U64>(allocatedblock6, 0, 0ull);
    value1 = load<U32>(value7, 4);
    word0 = value1;
    value3 = load<U32>(value7, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(allocatedblock6, 0, value3);
        store<U32>(allocatedblock6, 4, value3);
        store<U32>(allocatedblock6, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value7, 0);
        word0 = value1;
        value7 = load<U32>(value7, 4);
        word1 = value7;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value7);
        }
        store<U32>(allocatedblock6, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock6);
    goto done202;
done204:;
    word1 = newblock(24u);
    word2 = load<U32>((value1 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done202;
done203:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value1 - 8u), 0u)));
done202:;
    value2 = value4;
    value1 = value6;
    word0 = value1;
    if (word0 != value10) goto repeat201;
    do {
        value11 = owners420((value11 - 16u));
        word0 = value11;
    } while (word0 != value10);
branch200:;
    value18 = value16 + (value12 << 4);
    value11 = value5 + 16u;
    if (value10) {
        freeblock(value10);
    }
    value10 = value4;
done197:;
    value3 = load<U32>(frame, 76);
    if (value3) {
        value1 = 0u;
        value5 = load<U32>(frame, 68);
        value2 = load<U32>(frame, 64);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done216;
            value4 = value5 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done216:;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
        freeblock(value2);
    }
    word0 = value19;
    word1 = load<U32>(value19, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    ++value9;
    word0 = value9;
    if (word0 != 10u) goto repeat84;
    goto done14;
done15:;
    browserhooks413();
    __builtin_trap();
done14:;
    store<U32>(frame, 64, 4u);
    value2 = newblock(12u);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value5 = value10 == value11;
    word0 = value5;
    if (!word0) {
        value1 = value11 - value10;
        word0 = value1;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = value10;
        do {
            value3 = browserhooks450(value3, value1) + 16u;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value11);
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 72, value2);
    buffers2433((frame + 112u), (frame + 200u));
    value1 = load<U32>(frame, 116);
    word0 = value1;
    if (word0 != (frame + 48u)) {
        value2 = browserhooks450((frame + 112u), (frame + 64u));
        value4 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value37 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 120));
        store<F64>(frame, 120, value37);
        word0 = owners420(value2);
    }
    value1 = frame + 64u;
    word0 = owners420(value1);
    store<U32>(frame, 112, 5u);
    word0 = newblock(24u);
    value2 = browserhooks495(word0, (frame + 200u));
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    store<U32>(frame, 120, value2);
    owners844((frame + 112u), value1);
    word1 = load<U32>(frame, 64);
    word2 = value1;
    value1 = load<U8>(frame, 75);
    value2 = S32(S8(value1)) < 0;
    word1 = value2 ? word1 : word2;
    word2 = load<U32>(frame, 68);
    word0 = indirect412(value24, word1, (value2 ? word2 : value1));
    word0 = indirect412(word0, 428143u, 1u);
    textview{frame, 64}.release();
    word0 = owners420((frame + 112u));
    value3 = load<U32>(frame, 188);
    if (value3) {
        value1 = 0u;
        value9 = load<U32>(frame, 180);
        value2 = load<U32>(frame, 176);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done223;
            value4 = value9 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done223:;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
        freeblock(value2);
    }
    if (value10) {
        if (!value5) {
            do {
                value11 = owners420((value11 - 16u));
                word0 = value11;
            } while (word0 != value10);
        }
        freeblock(value10);
    }
    value3 = load<U32>(frame, 212);
    word0 = value3;
    if (!word0) goto done7;
    value1 = 0u;
    value5 = load<U32>(frame, 204);
    value2 = load<U32>(frame, 200);
    do {
        if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done228;
        value4 = value5 + (value1 << 5);
        word0 = owners420((value4 + 16u));
        textview{value4}.release();
    done228:;
        ++value1;
        word0 = value1;
    } while (word0 != value3);
    freeblock(value2);
done7:;
    ++value21;
    value36 = value36 + 1ull;
    if (value36 != 85ull) goto repeat6;
    textfromstreambuffer(5310084u, value22);
    value1 = frame + 1504u;
    do {
        value4 = value1 + 4294967232u;
        word0 = value4;
        if (load<U8>(word0, 56)) {
            value3 = value1 - 12u;
            value2 = load<U32>(value3, 0);
            store<U32>(value3, 0, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value5 = value1 + 4294967232u;
            value2 = load<U32>(value5, 48);
            value1 = load<U32>(value5, 40);
            if (value1) {
                value10 = value2 + (value1 << 5);
                do {
                    value3 = load<U32>(value2, 8);
                    value9 = load<U32>(value2, 0);
                    if (value9) {
                        value1 = value3;
                        if (value9 & 1u) {
                            value1 = load<U8>(value3, 52);
                            word0 = value1;
                            if (!(word0 != 255u)) goto branch236;
                            store<U64>(frame, 112, value34);
                            word0 = frame + 200u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 112u) + (value1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch236:;
                            store<U8>(value3, 52, 255u);
                            value1 = value3 + 56u;
                        }
                        if ((value9 - 1u) & 536870911u) {
                            value3 = value3 + (value9 * 56u);
                        repeat238:;
                            value9 = load<U8>(value1, 52);
                            word0 = value9;
                            if (!(word0 != 255u)) goto branch239;
                            store<U64>(frame, 112, value34);
                            word0 = frame + 200u;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 112u) + (value9 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch239:;
                            store<U8>(value1, 52, 255u);
                            value9 = load<U8>(value1, 108);
                            word0 = value9;
                            if (!(word0 != 255u)) goto branch240;
                            store<U64>(frame, 112, value34);
                            word0 = frame + 200u;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 112u) + (value9 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch240:;
                            store<U8>(value1, 108, 255u);
                            value1 = value1 + 112u;
                            word0 = value1;
                            if (word0 != value3) goto repeat238;
                        }
                        value3 = load<U32>(value2, 8);
                    }
                    store<U32>(value2, 0, 0u);
                    freeblock(value3);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value10);
                value2 = load<U32>(value5, 48);
            }
            store<U32>(value5, 40, 0u);
            freeblock(value2);
        }
        value1 = value4;
        word0 = value1;
    } while (word0 != value28);
    store<U32>(frame, 532, 0u);
    freeblock(load<U32>(frame, 540));
    store<U32>(frame, 1568, 4598328u);
    store<U32>(frame, 1504, 4598288u);
    store<U32>(frame, 1512, 4598308u);
    store<U32>(value22, 0, 4597800u);
    textview{frame, 1548}.release();
    word0 = indirect669(value22);
    actions685(value23);
    clientmem::popframe(frame, 1664);
    goto done4;
done5:;
    abortapp();
    __builtin_trap();
done4:;
    store<U8>(5310096u, 0, 1u);
branch2:;
    word0 = load<U32>(5310084u, 0);
    word2 = S32(load<S8>(5310095u, 0)) < 0;
    return (word2 ? word0 : 5310084u);
}

#include "functions.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 386
void buffers386(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value7 = U32(arg2);
    value6 = U32((arg2 >> (32ull & 63)));
    if (value6 < 4u) {
        value5 = value7;
        value2 = value6;
        value3 = value2;
        word0 = value3;
        goto done3;
    }
    value3 = value6 - 4u;
    if (value3 & 4u) {
        value4 = value6;
        value2 = value4;
        word0 = value2;
        word0 = value7;
        goto done5;
    }
    value4 = load<U32>(value7, 0) * 1540483477u;
    value2 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value6 * 1540483477u);
    value4 = value3;
    word0 = value7 + 4u;
done5:;
    value5 = word0;
    if (value3 < 4u) goto done3;
    value3 = value4;
    do {
        value4 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value5, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done3:;
    switch ((value3 - 1u)) {
        case 0: goto done9;
        case 1: goto done10;
        case 2: goto done11;
        default: goto done8;
    }
done11:;
    value2 = (U32(load<U8>(value5, 2)) << 16) ^ value2;
done10:;
    value2 = (U32(load<U8>(value5, 1)) << 8) ^ value2;
done9:;
    value2 = (value2 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done8:;
    value4 = ((value2 >> 13) ^ value2) * 1540483477u;
    arg2 = (U64(((value4 >> 15) ^ value4))) * 3432918353ull;
    arg2 = (arg2 >> (32ull & 63)) ^ arg2;
    value12 = (arg2 & 127ull) * 72340172838076673ull;
    value3 = U32(arg2) >> 7;
    value5 = load<U32>(4655520u, 0);
    value9 = load<U32>(4655516u, 0);
    value2 = load<U32>(4655528u, 0);
    if (!value6) {
    repeat16:;
        value6 = value2 & value3;
        value11 = load<U64>((value9 + value6), 0u);
        arg2 = value11 ^ value12;
        arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg2)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value6) & value2;
                value4 = value5 + (value3 * 12u);
                if (load<U64>(value4, 0) < 4294967296ull) goto done14;
                arg2 = (arg2 - 1ull) & arg2;
                wide0 = arg2;
            } while (!U32(!wide0));
        }
        word0 = ((value11 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done13;
        value8 = value8 + 8u;
        value3 = value8 + value6;
        goto repeat16;
    }
repeat19:;
    value10 = value2 & value3;
    value11 = load<U64>((value9 + value10), 0u);
    arg2 = value11 ^ value12;
    arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg2)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value10) & value2;
            value4 = value5 + (value3 * 12u);
            value13 = load<U64>(value4, 0);
            if (value6 == (U32((value13 >> (32ull & 63))))) {
                if (!comparebytes(U32(value13), value7, value6)) goto done14;
            }
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (wide0 != 0ull);
    }
    word0 = ((value11 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done13;
    value8 = value8 + 8u;
    value3 = value8 + value10;
    goto repeat19;
done14:;
    if (!(value2 != value3)) {
    done13:;
        store<U8>(arg1, 0, 0u);
        store<U8>(arg1, 4, 0u);
        return;
    }
    store<U32>(arg1, 0, load<U32>(value4, 8));
    store<U8>(arg1, 4, 1u);
}

// 原函式 437
U32 comparetextbytes(U32 text, U32 bytes, U32 count) {
    const U32 frame = clientmem::pushframe(16);
    store<U32>(frame, 8, count);
    store<U32>(frame, 12, 0xffffffffu);
    if (count != 0xffffffffu) {
        const U32 stored = load<U32>(text, 4);
        const U32 tag = load<U8>(text, 11);
        store<U32>(frame, 0, tag >= 128u ? stored : tag);
        const U32 limit = frame + 12u;
        const U32 size = load<U32>(frame, 0);
        const U32 length = load<U32>(size < load<U32>(limit, 0) ? frame : limit, 0);
        store<U32>(frame, 4, length);
        const U32 data = textview{text}.data();
        const U32 right = frame + 8u;
        const U32 left = frame + 4u;
        const U32 requested = load<U32>(right, 0);
        const U32 common = load<U32>(requested < load<U32>(left, 0) ? right : left, 0);
        U32 result = 0u;
        if (common) result = comparebytes(data, bytes, common);
        if (!result) {
            result = 0xffffffffu;
            if (count <= length) result = U32(count < length);
        }
        clientmem::popframe(frame, 16);
        return result;
    }
    actions630();
    __builtin_trap();
}

// 原函式 447
U32 buffers447(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    if (arg1 == arg2) goto done2;
    value4 = arg1 + arg3;
    if ((arg2 - value4) <= (0u - (arg3 << 1))) {
        return copymemory(arg1, arg2, arg3);
    }
    value3 = (arg1 ^ arg2) & 3u;
    if (arg1 < arg2) {
        if (value3) {
            value3 = arg1;
            goto done4;
        }
        if (!(arg1 & 3u)) {
            value3 = arg1;
            goto done5;
        }
        value3 = arg1;
        do {
            if (!arg3) goto done2;
            store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
            ++arg2;
            --arg3;
            ++value3;
            word0 = value3;
        } while ((word0 & 3u));
        goto done5;
    }
    if (value3) goto done10;
    if (value4 & 3u) {
        do {
            if (!arg3) goto done2;
            --arg3;
            value3 = arg1 + arg3;
            store<U8>(value3, 0, U32(load<U8>((arg2 + arg3), 0u)));
        } while ((value3 & 3u));
    }
    if (arg3 <= 3u) goto done10;
    do {
        arg3 = arg3 - 4u;
        store<U32>((arg1 + arg3), 0u, (load<U32>((arg2 + arg3), 0u)));
    } while (arg3 > 3u);
done10:;
    if (!arg3) goto done2;
    do {
        --arg3;
        store<U8>((arg1 + arg3), 0u, U32(load<U8>((arg2 + arg3), 0u)));
    } while (arg3);
    goto done2;
done5:;
    if (arg3 <= 3u) goto done4;
    do {
        store<U32>(value3, 0, load<U32>(arg2, 0));
        arg2 = arg2 + 4u;
        value3 = value3 + 4u;
        arg3 = arg3 - 4u;
        word0 = arg3;
    } while (word0 > 3u);
done4:;
    if (!arg3) goto done2;
    do {
        store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
        ++value3;
        ++arg2;
        --arg3;
    } while (arg3);
done2:;
    return arg1;
}

// 原函式 478
U32 buffers478(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    store<U32>((recordwriters367((arg1 + 48u), (arg2 + 48u))), 0u, 4428252u);
    store<U16>(arg1, 676, U32(load<U16>(arg2, 676)));
    store<U32>(arg1, 696, load<U32>(arg2, 696));
    store<U64>(arg1, 688, load<U64>(arg2, 688));
    store<U64>(arg1, 680, load<U64>(arg2, 680));
    store<U8>(arg1, 716, U32(load<U8>(arg2, 716)));
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U32>(arg1, 728, load<U32>(arg2, 728));
    store<U64>(arg1, 720, load<U64>(arg2, 720));
    store<U64>(arg2, 720, 0ull);
    store<U32>(arg2, 728, 0u);
    store<U64>(arg1, 732, load<U64>(arg2, 732));
    store<U64>(arg1, 740, load<U64>(arg2, 740));
    store<F32>(arg1, 748, load<F32>(arg2, 748));
    store<U32>(arg1, 752, load<U32>(arg2, 752));
    store<U32>(arg1, 760, load<U32>(arg2, 760));
    store<U8>(arg1, 768, U32(load<U8>(arg2, 768)));
    store<U32>(arg1, 788, load<U32>(arg2, 788));
    store<U8>(arg1, 808, U32(load<U8>(arg2, 808)));
    store<U64>(arg1, 800, load<U64>(arg2, 800));
    store<U64>(arg1, 792, load<U64>(arg2, 792));
    store<U32>(arg1, 820, load<U32>(arg2, 820));
    store<U64>(arg1, 812, load<U64>(arg2, 812));
    store<U32>(arg2, 820, 0u);
    store<U64>(arg2, 812, 0ull);
    store<U64>(arg1, 824, load<U64>(arg2, 824));
    store<U64>(arg1, 832, load<U64>(arg2, 832));
    store<U32>(arg1, 840, load<U32>(arg2, 840));
    store<U8>(arg1, 860, U32(load<U8>(arg2, 860)));
    store<U64>(arg1, 852, load<U64>(arg2, 852));
    store<U64>(arg1, 844, load<U64>(arg2, 844));
    store<U32>(arg1, 872, load<U32>(arg2, 872));
    store<U64>(arg1, 864, load<U64>(arg2, 864));
    store<U64>(arg2, 864, 0ull);
    store<U32>(arg2, 872, 0u);
    store<U64>(arg1, 884, load<U64>(arg2, 884));
    store<U64>(arg1, 876, load<U64>(arg2, 876));
    store<U8>(arg1, 892, U32(load<U8>(arg2, 892)));
    store<U8>(arg1, 904, U32(load<U8>(arg2, 904)));
    store<U32>((recordwriters367((arg1 + 912u), (arg2 + 912u))), 0u, 4428252u);
    store<U16>((arg1 + 1540u), 0u, U32(load<U16>((arg2 + 1540u), 0u)));
    store<U32>((arg1 + 1548u), 0u, (load<U32>((arg2 + 1548u), 0u)));
    value2 = arg2 + 1552u;
    store<U32>((arg1 + 1552u), 0u, load<U32>(value2, 0));
    store<U32>((arg1 + 1556u), 0u, (load<U32>((arg2 + 1556u), 0u)));
    store<U64>(value2, 0, 0ull);
    store<U32>((arg1 + 1560u), 0u, (load<U32>((arg2 + 1560u), 0u)));
    value2 = arg2 + 1564u;
    store<U32>((arg1 + 1564u), 0u, load<U32>(value2, 0));
    store<U32>((arg1 + 1568u), 0u, (load<U32>((arg2 + 1568u), 0u)));
    store<U64>(value2, 0, 0ull);
    store<U32>((arg1 + 1576u), 0u, (load<U32>((arg2 + 1576u), 0u)));
    store<U16>((arg1 + 1588u), 0u, U32(load<U16>((arg2 + 1588u), 0u)));
    store<U32>((arg1 + 1592u), 0u, (load<U32>((arg2 + 1592u), 0u)));
    store<U8>((arg1 + 1612u), 0u, U32(load<U8>((arg2 + 1612u), 0u)));
    store<U64>((arg1 + 1604u), 0u, (load<U64>((arg2 + 1604u), 0u)));
    store<U64>((arg1 + 1596u), 0u, (load<U64>((arg2 + 1596u), 0u)));
    value2 = arg2 + 1624u;
    store<U32>((arg1 + 1624u), 0u, load<U32>(value2, 0));
    value3 = arg2 + 1616u;
    store<U64>((arg1 + 1616u), 0u, load<U64>(value3, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U64>((arg1 + 1636u), 0u, (load<U64>((arg2 + 1636u), 0u)));
    store<U64>((arg1 + 1628u), 0u, (load<U64>((arg2 + 1628u), 0u)));
    store<U32>((arg1 + 1648u), 0u, (load<U32>((arg2 + 1648u), 0u)));
    word0 = copymemory((arg1 + 1652u), (arg2 + 1652u), 108u);
    store<U8>((arg1 + 1780u), 0u, U32(load<U8>((arg2 + 1780u), 0u)));
    store<U64>((arg1 + 1772u), 0u, (load<U64>((arg2 + 1772u), 0u)));
    store<U64>((arg1 + 1764u), 0u, (load<U64>((arg2 + 1764u), 0u)));
    value2 = arg2 + 1792u;
    store<U32>((arg1 + 1792u), 0u, load<U32>(value2, 0));
    value3 = arg2 + 1784u;
    store<U64>((arg1 + 1784u), 0u, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 1804u), 0u, (load<U64>((arg2 + 1804u), 0u)));
    store<U64>((arg1 + 1796u), 0u, (load<U64>((arg2 + 1796u), 0u)));
    store<U32>((arg1 + 1820u), 0u, (load<U32>((arg2 + 1820u), 0u)));
    word0 = copymemory((arg1 + 1824u), (arg2 + 1824u), 188u);
    store<U32>((arg1 + 2020u), 0u, (load<U32>((arg2 + 2020u), 0u)));
    word0 = copymemory((arg1 + 2024u), (arg2 + 2024u), 148u);
    store<U32>(arg1, 2176, load<U32>(arg2, 2176));
    store<U32>((arg1 + 2192u), 0u, (load<U32>((arg2 + 2192u), 0u)));
    store<U8>((arg1 + 2196u), 0u, U32(load<U8>((arg2 + 2196u), 0u)));
    store<U32>((recordwriters367((arg1 + 2200u), (arg2 + 2200u))), 0u, 4428360u);
    store<U16>((arg1 + 2828u), 0u, U32(load<U16>((arg2 + 2828u), 0u)));
    value2 = U32(load<U8>((arg2 + 2832u), 0u));
    value3 = arg1 + 2844u;
    store<U32>(value3, 0, 0u);
    value4 = arg1 + 2836u;
    store<U64>(value4, 0, 0ull);
    store<U8>((arg1 + 2832u), 0u, value2);
    value2 = arg2 + 2836u;
    store<U32>(value4, 0, load<U32>(value2, 0));
    store<U32>((arg1 + 2840u), 0u, (load<U32>((arg2 + 2840u), 0u)));
    word0 = value3;
    value3 = arg2 + 2844u;
    store<U32>(word0, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U64>(value2, 0, 0ull);
    store<U32>((arg1 + 2852u), 0u, (load<U32>((arg2 + 2852u), 0u)));
    store<U32>((arg1 + 2856u), 0u, (load<U32>((arg2 + 2856u), 0u)));
    word0 = copymemory((arg1 + 2860u), (arg2 + 2860u), 76u);
    return arg1;
}

// 原函式 521
void buffers521(U64 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(32);
    value4 = load<U8>(5818032u, 0);
    if (value4 >= 100u) {
        value2 = 5818040u;
        value5 = 5819672u;
        word0 = 5818032u;
        value6 = (value4 * 1632u) + 5818040u;
        if (value6 != 5819672u) {
            do {
                word1 = value2;
                value2 = value5;
                indirect1593(word1, value2);
                value5 = value2 + 1632u;
                word1 = value5;
            } while (word1 != value6);
            word1 = load<U8>(5818032u, 0);
            goto done3;
        }
        word1 = value4;
    done3:;
        value2 = word1 - 1u;
        store<U8>(word0, 0, value2);
        word0 = indirect1255((((value2 & 255u) * 1632u) + 5818040u));
        value4 = U32(load<U8>(5818032u, 0));
    }
    value2 = value4 * 1632u;
    value5 = fillmemory((value2 + 5818040u), 0u, 1632u);
    const F64 time_ms = clockms();
    store<U64>((value2 + 5818072u), 0u, 0ull);
    store<F64>((value2 + 5818064u), 0u, time_ms);
    store<U32>((value2 + 5818080u), 0u, 0u);
    value6 = value2 + 5818088u;
    store<U32>(value6, 0, 443412u);
    store<U32>((value2 + 5818084u), 0u, 6u);
    owners424((value2 + 5818092u));
    store<U32>((value2 + 5818527u), 0u, 0u);
    store<U32>((value2 + 5818524u), 0u, 0u);
    store<U32>((value2 + 5818712u), 0u, 0u);
    store<U32>((value2 + 5818664u), 0u, 0u);
    store<U64>((value2 + 5818656u), 0u, 0ull);
    store<U32>((value2 + 5818608u), 0u, 0u);
    store<U64>((value2 + 5818600u), 0u, 0ull);
    store<U32>((value2 + 5818552u), 0u, 0u);
    store<U64>((value2 + 5818544u), 0u, 0ull);
    store<U32>((value2 + 5818536u), 0u, 4294967295u);
    store<U8>((value2 + 5818533u), 0u, 0u);
    store<U16>((value2 + 5818531u), 0u, 257u);
    store<U8>((value2 + 5819668u), 0u, 0u);
    store<U8>((value2 + 5818744u), 0u, 0u);
    store<U8>((value2 + 5818740u), 0u, 0u);
    store<U8>((value2 + 5818720u), 0u, 0u);
    store<U16>((value2 + 5818716u), 0u, 0u);
    store<U32>(value6, 0, 4428252u);
    store<U8>(5818032u, 0, (value4 + 1u));
    store<U8>((value2 + 5818059u), 0u, 1u);
    store<U64>(frame, 24, arg1);
    store<U32>(frame, 8, 1096810496u);
    store<U16>(frame, 12, U32(load<U16>(arg2, 0)));
    store<U8>(frame, 14, U32(load<U8>(arg2, 2)));
    store<U16>(frame, 19, 2u);
    store<U32>(frame, 15, 0u);
    store<U64>(frame, 0, arg1);
    indirect528(frame, value5, (frame + 8u));
    clientmem::popframe(frame, 32);
}

// 原函式 523
U32 buffers523(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U16>(arg1, 0, U32(load<U16>(arg2, 0)));
    store<U8>(arg1, 8, U32(load<U8>(arg2, 8)));
    store<U16>(arg1, 24, U32(load<U16>(arg2, 24)));
    store<U32>((recordwriters367((arg1 + 40u), (arg2 + 40u))), 0u, 4428252u);
    store<U16>(arg1, 668, U32(load<U16>(arg2, 668)));
    store<U32>(arg1, 688, load<U32>(arg2, 688));
    store<U64>(arg1, 680, load<U64>(arg2, 680));
    store<U64>(arg1, 672, load<U64>(arg2, 672));
    store<U8>(arg1, 708, U32(load<U8>(arg2, 708)));
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U64>(arg1, 692, load<U64>(arg2, 692));
    store<U32>(arg1, 720, load<U32>(arg2, 720));
    store<U64>(arg1, 712, load<U64>(arg2, 712));
    store<U64>(arg2, 712, 0ull);
    store<U32>(arg2, 720, 0u);
    store<U64>(arg1, 724, load<U64>(arg2, 724));
    store<U64>(arg1, 732, load<U64>(arg2, 732));
    store<F32>(arg1, 740, load<F32>(arg2, 740));
    store<U8>(arg1, 744, U32(load<U8>(arg2, 744)));
    store<U16>(arg1, 760, U32(load<U16>(arg2, 760)));
    store<U32>((recordwriters367((arg1 + 776u), (arg2 + 776u))), 0u, 4428252u);
    store<U16>(arg1, 1404, U32(load<U16>(arg2, 1404)));
    store<U32>((arg1 + 1424u), 0u, (load<U32>((arg2 + 1424u), 0u)));
    store<U64>((arg1 + 1416u), 0u, (load<U64>((arg2 + 1416u), 0u)));
    store<U64>(arg1, 1408, load<U64>(arg2, 1408));
    store<U8>((arg1 + 1444u), 0u, U32(load<U8>((arg2 + 1444u), 0u)));
    store<U64>((arg1 + 1436u), 0u, (load<U64>((arg2 + 1436u), 0u)));
    store<U64>(arg1, 1428, load<U64>(arg2, 1428));
    value2 = arg2 + 1456u;
    store<U32>((arg1 + 1456u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1448, load<U64>(arg2, 1448));
    store<U64>(arg2, 1448, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 1460, load<U64>(arg2, 1460));
    store<U64>((arg1 + 1468u), 0u, (load<U64>((arg2 + 1468u), 0u)));
    store<F32>(arg1, 1476, load<F32>(arg2, 1476));
    store<U8>(arg1, 1480, U32(load<U8>(arg2, 1480)));
    store<U16>(arg1, 1496, U32(load<U16>(arg2, 1496)));
    store<U32>((recordwriters367((arg1 + 1512u), (arg2 + 1512u))), 0u, 4428252u);
    store<U16>(arg1, 2140, U32(load<U16>(arg2, 2140)));
    store<U32>((arg1 + 2160u), 0u, (load<U32>((arg2 + 2160u), 0u)));
    store<U64>((arg1 + 2152u), 0u, (load<U64>((arg2 + 2152u), 0u)));
    store<U64>(arg1, 2144, load<U64>(arg2, 2144));
    store<U8>((arg1 + 2180u), 0u, U32(load<U8>((arg2 + 2180u), 0u)));
    store<U64>((arg1 + 2172u), 0u, (load<U64>((arg2 + 2172u), 0u)));
    store<U64>(arg1, 2164, load<U64>(arg2, 2164));
    value2 = arg2 + 2192u;
    store<U32>((arg1 + 2192u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2184, load<U64>(arg2, 2184));
    store<U64>(arg2, 2184, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 2196, load<U64>(arg2, 2196));
    store<U64>((arg1 + 2204u), 0u, (load<U64>((arg2 + 2204u), 0u)));
    store<F32>(arg1, 2212, load<F32>(arg2, 2212));
    store<U8>(arg1, 2216, U32(load<U8>(arg2, 2216)));
    store<U16>(arg1, 2232, U32(load<U16>(arg2, 2232)));
    store<U32>((recordwriters367((arg1 + 2248u), (arg2 + 2248u))), 0u, 4428252u);
    store<U16>(arg1, 2876, U32(load<U16>(arg2, 2876)));
    store<U32>((arg1 + 2896u), 0u, (load<U32>((arg2 + 2896u), 0u)));
    store<U64>((arg1 + 2888u), 0u, (load<U64>((arg2 + 2888u), 0u)));
    store<U64>(arg1, 2880, load<U64>(arg2, 2880));
    store<U8>((arg1 + 2916u), 0u, U32(load<U8>((arg2 + 2916u), 0u)));
    store<U64>((arg1 + 2908u), 0u, (load<U64>((arg2 + 2908u), 0u)));
    store<U64>(arg1, 2900, load<U64>(arg2, 2900));
    value2 = arg2 + 2928u;
    store<U32>((arg1 + 2928u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2920, load<U64>(arg2, 2920));
    store<U64>(arg2, 2920, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 2932, load<U64>(arg2, 2932));
    store<U64>((arg1 + 2940u), 0u, (load<U64>((arg2 + 2940u), 0u)));
    store<F32>(arg1, 2948, load<F32>(arg2, 2948));
    store<U8>(arg1, 2952, U32(load<U8>(arg2, 2952)));
    store<U16>(arg1, 2968, U32(load<U16>(arg2, 2968)));
    store<U32>((recordwriters367((arg1 + 2984u), (arg2 + 2984u))), 0u, 4428252u);
    store<U16>(arg1, 3612, U32(load<U16>(arg2, 3612)));
    store<U32>((arg1 + 3632u), 0u, (load<U32>((arg2 + 3632u), 0u)));
    store<U64>((arg1 + 3624u), 0u, (load<U64>((arg2 + 3624u), 0u)));
    store<U64>(arg1, 3616, load<U64>(arg2, 3616));
    store<U8>((arg1 + 3652u), 0u, U32(load<U8>((arg2 + 3652u), 0u)));
    store<U64>((arg1 + 3644u), 0u, (load<U64>((arg2 + 3644u), 0u)));
    store<U64>(arg1, 3636, load<U64>(arg2, 3636));
    value2 = arg2 + 3664u;
    store<U32>((arg1 + 3664u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3656, load<U64>(arg2, 3656));
    store<U64>(arg2, 3656, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 3668, load<U64>(arg2, 3668));
    store<U64>((arg1 + 3676u), 0u, (load<U64>((arg2 + 3676u), 0u)));
    store<F32>(arg1, 3684, load<F32>(arg2, 3684));
    store<U8>(arg1, 3688, U32(load<U8>(arg2, 3688)));
    store<U16>(arg1, 3704, U32(load<U16>(arg2, 3704)));
    store<U32>((recordwriters367((arg1 + 3720u), (arg2 + 3720u))), 0u, 4428252u);
    store<U16>(arg1, 4348, U32(load<U16>(arg2, 4348)));
    store<U32>((arg1 + 4368u), 0u, (load<U32>((arg2 + 4368u), 0u)));
    store<U64>((arg1 + 4360u), 0u, (load<U64>((arg2 + 4360u), 0u)));
    store<U64>(arg1, 4352, load<U64>(arg2, 4352));
    store<U8>((arg1 + 4388u), 0u, U32(load<U8>((arg2 + 4388u), 0u)));
    store<U64>((arg1 + 4380u), 0u, (load<U64>((arg2 + 4380u), 0u)));
    store<U64>(arg1, 4372, load<U64>(arg2, 4372));
    value2 = arg2 + 4400u;
    store<U32>((arg1 + 4400u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 4392, load<U64>(arg2, 4392));
    store<U64>(arg2, 4392, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 4404, load<U64>(arg2, 4404));
    store<U64>((arg1 + 4412u), 0u, (load<U64>((arg2 + 4412u), 0u)));
    store<F32>(arg1, 4420, load<F32>(arg2, 4420));
    store<U8>(arg1, 4424, U32(load<U8>(arg2, 4424)));
    store<U16>(arg1, 4440, U32(load<U16>(arg2, 4440)));
    store<U32>((recordwriters367((arg1 + 4456u), (arg2 + 4456u))), 0u, 4428252u);
    store<U16>(arg1, 5084, U32(load<U16>(arg2, 5084)));
    store<U32>((arg1 + 5104u), 0u, (load<U32>((arg2 + 5104u), 0u)));
    store<U64>((arg1 + 5096u), 0u, (load<U64>((arg2 + 5096u), 0u)));
    store<U64>(arg1, 5088, load<U64>(arg2, 5088));
    store<U8>((arg1 + 5124u), 0u, U32(load<U8>((arg2 + 5124u), 0u)));
    store<U64>((arg1 + 5116u), 0u, (load<U64>((arg2 + 5116u), 0u)));
    store<U64>(arg1, 5108, load<U64>(arg2, 5108));
    value2 = arg2 + 5136u;
    store<U32>((arg1 + 5136u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5128, load<U64>(arg2, 5128));
    store<U64>(arg2, 5128, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 5140, load<U64>(arg2, 5140));
    store<U64>((arg1 + 5148u), 0u, (load<U64>((arg2 + 5148u), 0u)));
    store<F32>(arg1, 5156, load<F32>(arg2, 5156));
    store<U8>(arg1, 5160, U32(load<U8>(arg2, 5160)));
    store<U16>(arg1, 5176, U32(load<U16>(arg2, 5176)));
    store<U32>((recordwriters367((arg1 + 5192u), (arg2 + 5192u))), 0u, 4428252u);
    store<U16>(arg1, 5820, U32(load<U16>(arg2, 5820)));
    store<U32>((arg1 + 5840u), 0u, (load<U32>((arg2 + 5840u), 0u)));
    store<U64>((arg1 + 5832u), 0u, (load<U64>((arg2 + 5832u), 0u)));
    store<U64>(arg1, 5824, load<U64>(arg2, 5824));
    store<U8>((arg1 + 5860u), 0u, U32(load<U8>((arg2 + 5860u), 0u)));
    store<U64>((arg1 + 5852u), 0u, (load<U64>((arg2 + 5852u), 0u)));
    store<U64>(arg1, 5844, load<U64>(arg2, 5844));
    value2 = arg2 + 5872u;
    store<U32>((arg1 + 5872u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5864, load<U64>(arg2, 5864));
    store<U64>(arg2, 5864, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 5876, load<U64>(arg2, 5876));
    store<U64>((arg1 + 5884u), 0u, (load<U64>((arg2 + 5884u), 0u)));
    store<F32>(arg1, 5892, load<F32>(arg2, 5892));
    store<U32>(arg1, 5900, load<U32>(arg2, 5900));
    word0 = copymemory((arg1 + 5904u), (arg2 + 5904u), 388u);
    return arg1;
}

// 原函式 524
U32 buffers524(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U16>(arg1, 0, U32(load<U16>(arg2, 0)));
    store<U32>((recordwriters367((arg1 + 16u), (arg2 + 16u))), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(arg2, 644)));
    store<U32>(arg1, 664, load<U32>(arg2, 664));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U8>(arg1, 684, U32(load<U8>(arg2, 684)));
    store<U64>(arg1, 676, load<U64>(arg2, 676));
    store<U64>(arg1, 668, load<U64>(arg2, 668));
    store<U32>(arg1, 696, load<U32>(arg2, 696));
    store<U64>(arg1, 688, load<U64>(arg2, 688));
    store<U64>(arg2, 688, 0ull);
    store<U32>(arg2, 696, 0u);
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<F32>(arg1, 716, load<F32>(arg2, 716));
    store<U16>(arg1, 720, U32(load<U16>(arg2, 720)));
    store<U32>((recordwriters367((arg1 + 736u), (arg2 + 736u))), 0u, 4428252u);
    store<U16>(arg1, 1364, U32(load<U16>(arg2, 1364)));
    store<U32>((arg1 + 1384u), 0u, (load<U32>((arg2 + 1384u), 0u)));
    store<U64>((arg1 + 1376u), 0u, (load<U64>((arg2 + 1376u), 0u)));
    store<U64>(arg1, 1368, load<U64>(arg2, 1368));
    store<U8>((arg1 + 1404u), 0u, U32(load<U8>((arg2 + 1404u), 0u)));
    store<U64>((arg1 + 1396u), 0u, (load<U64>((arg2 + 1396u), 0u)));
    store<U64>(arg1, 1388, load<U64>(arg2, 1388));
    value2 = arg2 + 1416u;
    store<U32>((arg1 + 1416u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1408, load<U64>(arg2, 1408));
    store<U64>(arg2, 1408, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 1420, load<U64>(arg2, 1420));
    store<U64>((arg1 + 1428u), 0u, (load<U64>((arg2 + 1428u), 0u)));
    store<F32>(arg1, 1436, load<F32>(arg2, 1436));
    store<U16>(arg1, 1440, U32(load<U16>(arg2, 1440)));
    store<U32>((recordwriters367((arg1 + 1456u), (arg2 + 1456u))), 0u, 4428252u);
    store<U16>(arg1, 2084, U32(load<U16>(arg2, 2084)));
    store<U32>((arg1 + 2104u), 0u, (load<U32>((arg2 + 2104u), 0u)));
    store<U64>((arg1 + 2096u), 0u, (load<U64>((arg2 + 2096u), 0u)));
    store<U64>(arg1, 2088, load<U64>(arg2, 2088));
    store<U8>((arg1 + 2124u), 0u, U32(load<U8>((arg2 + 2124u), 0u)));
    store<U64>((arg1 + 2116u), 0u, (load<U64>((arg2 + 2116u), 0u)));
    store<U64>(arg1, 2108, load<U64>(arg2, 2108));
    value2 = arg2 + 2136u;
    store<U32>((arg1 + 2136u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2128, load<U64>(arg2, 2128));
    store<U64>(arg2, 2128, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 2140, load<U64>(arg2, 2140));
    store<U64>((arg1 + 2148u), 0u, (load<U64>((arg2 + 2148u), 0u)));
    store<F32>(arg1, 2156, load<F32>(arg2, 2156));
    store<U16>(arg1, 2160, U32(load<U16>(arg2, 2160)));
    store<U32>((recordwriters367((arg1 + 2176u), (arg2 + 2176u))), 0u, 4428252u);
    store<U16>(arg1, 2804, U32(load<U16>(arg2, 2804)));
    store<U32>((arg1 + 2824u), 0u, (load<U32>((arg2 + 2824u), 0u)));
    store<U64>((arg1 + 2816u), 0u, (load<U64>((arg2 + 2816u), 0u)));
    store<U64>(arg1, 2808, load<U64>(arg2, 2808));
    store<U8>((arg1 + 2844u), 0u, U32(load<U8>((arg2 + 2844u), 0u)));
    store<U64>((arg1 + 2836u), 0u, (load<U64>((arg2 + 2836u), 0u)));
    store<U64>(arg1, 2828, load<U64>(arg2, 2828));
    value2 = arg2 + 2856u;
    store<U32>((arg1 + 2856u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2848, load<U64>(arg2, 2848));
    store<U64>(arg2, 2848, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 2860, load<U64>(arg2, 2860));
    store<U64>((arg1 + 2868u), 0u, (load<U64>((arg2 + 2868u), 0u)));
    store<F32>(arg1, 2876, load<F32>(arg2, 2876));
    store<U16>(arg1, 2880, U32(load<U16>(arg2, 2880)));
    store<U32>((recordwriters367((arg1 + 2896u), (arg2 + 2896u))), 0u, 4428252u);
    store<U16>(arg1, 3524, U32(load<U16>(arg2, 3524)));
    store<U32>((arg1 + 3544u), 0u, (load<U32>((arg2 + 3544u), 0u)));
    store<U64>((arg1 + 3536u), 0u, (load<U64>((arg2 + 3536u), 0u)));
    store<U64>(arg1, 3528, load<U64>(arg2, 3528));
    store<U8>((arg1 + 3564u), 0u, U32(load<U8>((arg2 + 3564u), 0u)));
    store<U64>((arg1 + 3556u), 0u, (load<U64>((arg2 + 3556u), 0u)));
    store<U64>(arg1, 3548, load<U64>(arg2, 3548));
    value2 = arg2 + 3576u;
    store<U32>((arg1 + 3576u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3568, load<U64>(arg2, 3568));
    store<U64>(arg2, 3568, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 3580, load<U64>(arg2, 3580));
    store<U64>((arg1 + 3588u), 0u, (load<U64>((arg2 + 3588u), 0u)));
    store<F32>(arg1, 3596, load<F32>(arg2, 3596));
    store<U16>(arg1, 3600, U32(load<U16>(arg2, 3600)));
    store<U32>((recordwriters367((arg1 + 3616u), (arg2 + 3616u))), 0u, 4428252u);
    store<U16>(arg1, 4244, U32(load<U16>(arg2, 4244)));
    store<U32>((arg1 + 4264u), 0u, (load<U32>((arg2 + 4264u), 0u)));
    store<U64>((arg1 + 4256u), 0u, (load<U64>((arg2 + 4256u), 0u)));
    store<U64>(arg1, 4248, load<U64>(arg2, 4248));
    store<U8>((arg1 + 4284u), 0u, U32(load<U8>((arg2 + 4284u), 0u)));
    store<U64>((arg1 + 4276u), 0u, (load<U64>((arg2 + 4276u), 0u)));
    store<U64>(arg1, 4268, load<U64>(arg2, 4268));
    value2 = arg2 + 4296u;
    store<U32>((arg1 + 4296u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 4288, load<U64>(arg2, 4288));
    store<U64>(arg2, 4288, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 4300, load<U64>(arg2, 4300));
    store<U64>((arg1 + 4308u), 0u, (load<U64>((arg2 + 4308u), 0u)));
    store<F32>(arg1, 4316, load<F32>(arg2, 4316));
    store<U16>(arg1, 4320, U32(load<U16>(arg2, 4320)));
    store<U32>((recordwriters367((arg1 + 4336u), (arg2 + 4336u))), 0u, 4428252u);
    store<U16>(arg1, 4964, U32(load<U16>(arg2, 4964)));
    store<U32>((arg1 + 4984u), 0u, (load<U32>((arg2 + 4984u), 0u)));
    store<U64>((arg1 + 4976u), 0u, (load<U64>((arg2 + 4976u), 0u)));
    store<U64>(arg1, 4968, load<U64>(arg2, 4968));
    store<U8>((arg1 + 5004u), 0u, U32(load<U8>((arg2 + 5004u), 0u)));
    store<U64>((arg1 + 4996u), 0u, (load<U64>((arg2 + 4996u), 0u)));
    store<U64>(arg1, 4988, load<U64>(arg2, 4988));
    value2 = arg2 + 5016u;
    store<U32>((arg1 + 5016u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5008, load<U64>(arg2, 5008));
    store<U64>(arg2, 5008, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 5020, load<U64>(arg2, 5020));
    store<U64>((arg1 + 5028u), 0u, (load<U64>((arg2 + 5028u), 0u)));
    store<F32>(arg1, 5036, load<F32>(arg2, 5036));
    store<U16>(arg1, 5040, U32(load<U16>(arg2, 5040)));
    store<U32>((recordwriters367((arg1 + 5056u), (arg2 + 5056u))), 0u, 4428252u);
    store<U16>(arg1, 5684, U32(load<U16>(arg2, 5684)));
    store<U32>((arg1 + 5704u), 0u, (load<U32>((arg2 + 5704u), 0u)));
    store<U64>((arg1 + 5696u), 0u, (load<U64>((arg2 + 5696u), 0u)));
    store<U64>(arg1, 5688, load<U64>(arg2, 5688));
    store<U8>((arg1 + 5724u), 0u, U32(load<U8>((arg2 + 5724u), 0u)));
    store<U64>((arg1 + 5716u), 0u, (load<U64>((arg2 + 5716u), 0u)));
    store<U64>(arg1, 5708, load<U64>(arg2, 5708));
    value2 = arg2 + 5736u;
    store<U32>((arg1 + 5736u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5728, load<U64>(arg2, 5728));
    store<U64>(arg2, 5728, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 5740, load<U64>(arg2, 5740));
    store<U64>((arg1 + 5748u), 0u, (load<U64>((arg2 + 5748u), 0u)));
    store<F32>(arg1, 5756, load<F32>(arg2, 5756));
    store<U32>(arg1, 5764, load<U32>(arg2, 5764));
    word0 = copymemory((arg1 + 5768u), (arg2 + 5768u), 348u);
    return arg1;
}

// 原函式 550
U32 buffers550(U32 arg1, U32 arg2) {
    U32 word0;
    store<U16>(arg1, 0, U32(load<U16>(arg2, 0)));
    store<U16>(arg1, 24, U32(load<U16>(arg2, 24)));
    store<U32>((recordwriters367((arg1 + 32u), (arg2 + 32u))), 0u, 4428252u);
    store<U16>(arg1, 660, U32(load<U16>(arg2, 660)));
    recordwriters432((arg1 + 664u), (arg2 + 664u));
    store<U64>(arg1, 960, load<U64>(arg2, 960));
    store<U64>(arg1, 952, load<U64>(arg2, 952));
    store<U64>(arg1, 944, load<U64>(arg2, 944));
    store<U16>(arg1, 968, U32(load<U16>(arg2, 968)));
    store<U64>(arg1, 984, load<U64>(arg2, 984));
    store<U64>(arg1, 978, load<U64>(arg2, 978));
    store<U64>(arg1, 970, load<U64>(arg2, 970));
    store<U16>(arg1, 1000, U32(load<U16>(arg2, 1000)));
    store<U16>(arg1, 1024, U32(load<U16>(arg2, 1024)));
    store<U32>((recordwriters367((arg1 + 1032u), (arg2 + 1032u))), 0u, 4428252u);
    store<U16>(arg1, 1660, U32(load<U16>(arg2, 1660)));
    recordwriters432((arg1 + 1664u), (arg2 + 1664u));
    store<U64>((arg1 + 1960u), 0u, (load<U64>((arg2 + 1960u), 0u)));
    store<U64>((arg1 + 1952u), 0u, (load<U64>((arg2 + 1952u), 0u)));
    store<U64>(arg1, 1944, load<U64>(arg2, 1944));
    store<U16>(arg1, 1968, U32(load<U16>(arg2, 1968)));
    store<U64>((arg1 + 1984u), 0u, (load<U64>((arg2 + 1984u), 0u)));
    store<U64>((arg1 + 1978u), 0u, (load<U64>((arg2 + 1978u), 0u)));
    store<U64>(arg1, 1970, load<U64>(arg2, 1970));
    store<U16>(arg1, 2000, U32(load<U16>(arg2, 2000)));
    store<U16>(arg1, 2024, U32(load<U16>(arg2, 2024)));
    store<U32>((recordwriters367((arg1 + 2032u), (arg2 + 2032u))), 0u, 4428252u);
    store<U16>(arg1, 2660, U32(load<U16>(arg2, 2660)));
    recordwriters432((arg1 + 2664u), (arg2 + 2664u));
    store<U64>((arg1 + 2960u), 0u, (load<U64>((arg2 + 2960u), 0u)));
    store<U64>((arg1 + 2952u), 0u, (load<U64>((arg2 + 2952u), 0u)));
    store<U64>(arg1, 2944, load<U64>(arg2, 2944));
    store<U16>(arg1, 2968, U32(load<U16>(arg2, 2968)));
    store<U64>((arg1 + 2984u), 0u, (load<U64>((arg2 + 2984u), 0u)));
    store<U64>((arg1 + 2978u), 0u, (load<U64>((arg2 + 2978u), 0u)));
    store<U64>(arg1, 2970, load<U64>(arg2, 2970));
    store<U16>(arg1, 3000, U32(load<U16>(arg2, 3000)));
    store<U16>(arg1, 3024, U32(load<U16>(arg2, 3024)));
    store<U32>((recordwriters367((arg1 + 3032u), (arg2 + 3032u))), 0u, 4428252u);
    store<U16>(arg1, 3660, U32(load<U16>(arg2, 3660)));
    recordwriters432((arg1 + 3664u), (arg2 + 3664u));
    store<U64>((arg1 + 3960u), 0u, (load<U64>((arg2 + 3960u), 0u)));
    store<U64>((arg1 + 3952u), 0u, (load<U64>((arg2 + 3952u), 0u)));
    store<U64>(arg1, 3944, load<U64>(arg2, 3944));
    store<U16>(arg1, 3968, U32(load<U16>(arg2, 3968)));
    store<U64>((arg1 + 3984u), 0u, (load<U64>((arg2 + 3984u), 0u)));
    store<U64>((arg1 + 3978u), 0u, (load<U64>((arg2 + 3978u), 0u)));
    store<U64>(arg1, 3970, load<U64>(arg2, 3970));
    store<U16>(arg1, 4000, U32(load<U16>(arg2, 4000)));
    store<U16>(arg1, 4024, U32(load<U16>(arg2, 4024)));
    store<U32>((recordwriters367((arg1 + 4032u), (arg2 + 4032u))), 0u, 4428252u);
    store<U16>(arg1, 4660, U32(load<U16>(arg2, 4660)));
    recordwriters432((arg1 + 4664u), (arg2 + 4664u));
    store<U64>((arg1 + 4960u), 0u, (load<U64>((arg2 + 4960u), 0u)));
    store<U64>((arg1 + 4952u), 0u, (load<U64>((arg2 + 4952u), 0u)));
    store<U64>(arg1, 4944, load<U64>(arg2, 4944));
    store<U16>(arg1, 4968, U32(load<U16>(arg2, 4968)));
    store<U64>((arg1 + 4984u), 0u, (load<U64>((arg2 + 4984u), 0u)));
    store<U64>((arg1 + 4978u), 0u, (load<U64>((arg2 + 4978u), 0u)));
    store<U64>(arg1, 4970, load<U64>(arg2, 4970));
    store<U16>(arg1, 5000, U32(load<U16>(arg2, 5000)));
    store<U16>(arg1, 5024, U32(load<U16>(arg2, 5024)));
    store<U32>((recordwriters367((arg1 + 5032u), (arg2 + 5032u))), 0u, 4428252u);
    store<U16>(arg1, 5660, U32(load<U16>(arg2, 5660)));
    recordwriters432((arg1 + 5664u), (arg2 + 5664u));
    store<U64>((arg1 + 5960u), 0u, (load<U64>((arg2 + 5960u), 0u)));
    store<U64>((arg1 + 5952u), 0u, (load<U64>((arg2 + 5952u), 0u)));
    store<U64>(arg1, 5944, load<U64>(arg2, 5944));
    store<U16>(arg1, 5968, U32(load<U16>(arg2, 5968)));
    store<U64>((arg1 + 5984u), 0u, (load<U64>((arg2 + 5984u), 0u)));
    store<U64>((arg1 + 5978u), 0u, (load<U64>((arg2 + 5978u), 0u)));
    store<U64>(arg1, 5970, load<U64>(arg2, 5970));
    store<U16>(arg1, 6000, U32(load<U16>(arg2, 6000)));
    store<U16>(arg1, 6024, U32(load<U16>(arg2, 6024)));
    store<U32>((recordwriters367((arg1 + 6032u), (arg2 + 6032u))), 0u, 4428252u);
    store<U16>(arg1, 6660, U32(load<U16>(arg2, 6660)));
    recordwriters432((arg1 + 6664u), (arg2 + 6664u));
    store<U64>((arg1 + 6960u), 0u, (load<U64>((arg2 + 6960u), 0u)));
    store<U64>((arg1 + 6952u), 0u, (load<U64>((arg2 + 6952u), 0u)));
    store<U64>(arg1, 6944, load<U64>(arg2, 6944));
    store<U16>(arg1, 6968, U32(load<U16>(arg2, 6968)));
    store<U64>((arg1 + 6984u), 0u, (load<U64>((arg2 + 6984u), 0u)));
    store<U64>((arg1 + 6978u), 0u, (load<U64>((arg2 + 6978u), 0u)));
    store<U64>(arg1, 6970, load<U64>(arg2, 6970));
    store<U16>(arg1, 7000, U32(load<U16>(arg2, 7000)));
    store<U16>(arg1, 7024, U32(load<U16>(arg2, 7024)));
    store<U32>((recordwriters367((arg1 + 7032u), (arg2 + 7032u))), 0u, 4428252u);
    store<U16>(arg1, 7660, U32(load<U16>(arg2, 7660)));
    recordwriters432((arg1 + 7664u), (arg2 + 7664u));
    store<U64>((arg1 + 7960u), 0u, (load<U64>((arg2 + 7960u), 0u)));
    store<U64>((arg1 + 7952u), 0u, (load<U64>((arg2 + 7952u), 0u)));
    store<U64>(arg1, 7944, load<U64>(arg2, 7944));
    store<U16>(arg1, 7968, U32(load<U16>(arg2, 7968)));
    store<U64>((arg1 + 7984u), 0u, (load<U64>((arg2 + 7984u), 0u)));
    store<U64>((arg1 + 7978u), 0u, (load<U64>((arg2 + 7978u), 0u)));
    store<U64>(arg1, 7970, load<U64>(arg2, 7970));
    store<U32>(arg1, 8004, load<U32>(arg2, 8004));
    word0 = copymemory((arg1 + 8008u), (arg2 + 8008u), 348u);
    return arg1;
}

// 原函式 594
void buffers594(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, real0, real1, real2;
    frame = clientmem::pushframe(96);
    value6 = load<F32>(arg1, 12) * 0.000244140625f;
    real0 = value6;
    real1 = load<F32>(arg1, 60);
    real1 = real1 - load<F32>(arg2, 0);
    if (!U32(real0 >= __builtin_fabsf(real1))) goto done4;
    real0 = load<F32>((arg1 + 64u), 0u);
    real0 = real0 - load<F32>(arg2, 4);
    value4 = __builtin_fabsf(real0) <= value6;
    if (value4) {
        if (load<U32>(arg1, 88) == 430u) goto done3;
    }
    if (!value4) goto done4;
    if (load<U8>(arg1, 1329)) goto done3;
    if (!arg3) goto done4;
    word0 = copymemory((frame + 24u), arg3, 68u);
    value5 = frame + 56u;
repeat6:;
    value4 = recordwriters1079((frame + 24u), value5);
    if (value4 == 6u) goto done4;
    arg3 = U32(load<U8>((value4 + 4559872u), 0u));
    switch (value4) {
        case 0: goto done4;
        case 1: goto done9;
        case 2: goto done8;
        case 3: goto done8;
        case 4: goto done7;
        case 5: goto done4;
        default: goto repeat6;
    }
done9:;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        default: goto done10;
    }
done10:;
    real0 = load<F32>(frame, 56);
    if (real0 != load<F32>(frame, 64)) goto done3;
    real0 = load<F32>(frame, 60);
    if (real0 == load<F32>(frame, 68)) goto repeat6;
    goto done3;
done8:;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        default: goto done11;
    }
done11:;
    value6 = load<F32>(frame, 56);
    if (value6 != load<F32>(frame, 64)) goto done3;
    value7 = load<F32>(frame, 60);
    if (value7 != load<F32>(frame, 68)) goto done3;
    if (arg3 <= 2u) goto done2;
    if (value6 != load<F32>(frame, 72)) goto done3;
    if (value7 == load<F32>(frame, 76)) goto repeat6;
    goto done3;
done7:;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        default: goto done12;
    }
done12:;
    value6 = load<F32>(frame, 56);
    if (value6 != load<F32>(frame, 64)) goto done3;
    value7 = load<F32>(frame, 60);
    if (value7 != load<F32>(frame, 68)) goto done3;
    if (arg3 <= 2u) goto done2;
    if (value6 != load<F32>(frame, 72)) goto done3;
    if (value7 != load<F32>(frame, 76)) goto done3;
    if (arg3 <= 3u) goto done2;
    if (value6 != load<F32>(frame, 80)) goto done3;
    if (value7 == load<F32>(frame, 84)) goto repeat6;
    goto done3;
done4:;
    real1 = load<F32>(arg2, 0);
    real2 = load<F32>(arg2, 4);
    if (!(indirect1167(arg1, real1, real2, (frame + 16u), (frame + 8u), 1u))) goto done3;
    value7 = load<F32>(arg2, 0);
    value6 = load<F32>(frame, 16);
    real1 = load<F32>(arg2, 4);
    value8 = load<F32>(frame, 20);
    store<F32>(frame, 28, (real1 + value8));
    store<F32>(frame, 24, (value7 + value6));
    recordwriters387((arg1 + 504u));
    arg3 = frame + 24u;
    browserhooks395((arg1 + 760u), arg3);
    store<U8>(frame, 95, 1u);
    value4 = frame + 95u;
    browserhooks380((arg1 + 804u), value4);
    store<U32>(arg1, 900, (load<U32>(arg1, 900) | 1u));
    value7 = load<F32>(arg2, 0);
    store<F32>(frame, 28, (load<F32>(arg2, 4) - value8));
    store<F32>(frame, 24, (value7 - value6));
    recordwriters387((arg1 + 96u));
    browserhooks395((arg1 + 352u), arg3);
    store<U8>(frame, 95, 1u);
    browserhooks380((arg1 + 396u), value4);
    store<U32>(arg1, 492, (load<U32>(arg1, 492) | 1u));
    store<U8>(arg1, 1329, 1u);
    store<U64>(arg1, 60, load<U64>(arg2, 0));
    store<U64>(arg1, 44, load<U64>(frame, 8));
    store<U64>(arg1, 28, load<U64>(frame, 16));
    store<U32>(arg1, 80, (load<U32>(arg1, 80) + 1u));
done3:;
    clientmem::popframe(frame, 96);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 603
void buffers603(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(256);
    if (S32(arg3) <= S32(arg4)) goto done2;
    if ((arg5 & 73728u)) goto done2;
    word1 = arg2 & 255u;
    arg4 = arg3 - arg4;
    arg2 = arg4 < 256u;
    word0 = fillmemory(frame, word1, (arg2 ? arg4 : 256u));
    if (!arg2) {
        do {
            recordreaders591(arg1, frame, 256u);
            arg4 = arg4 - 256u;
            word0 = arg4;
        } while (word0 > 255u);
    }
    recordreaders591(arg1, frame, arg4);
done2:;
    clientmem::popframe(frame, 256);
}

// 原函式 633
void buffers633(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, word0, word1;
    U64 value6 = 0;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(arg1, 244);
    store<U32>(arg1, 244, (value2 + 1u));
    if (value2) {
        word1 = load<U32>(arg1, 0);
        value3 = load<U32>(word1, 0);
        value2 = load<U32>(value3, 4);
        value5 = (0u - value2) & 7u;
        if ((value5 | 208u) > (load<U32>(value3, 8) - value2)) {
            browserhooks491(value3, 208u, 8u);
            value2 = load<U32>(value3, 4);
            value5 = (0u - value2) & 7u;
        }
        value2 = value2 + value5;
        store<U32>(value3, 4, (value2 + 208u));
        word0 = fillmemory(value2, 0u, 208u);
        goto done2;
    }
    value2 = arg1 + 8u;
done2:;
    value3 = load<U32>(arg1, 216);
    store<U32>(value2, 160, value3);
    if (value3) {
        store<U32>(value3, 156, value2);
    }
    store<U32>(arg1, 216, value2);
    store<U32>(value2, 196, 1u);
    store<U32>(value2, 184, 1065353216u);
    store<U32>(value2, 164, arg2);
    store<U32>(value2, 156, 0u);
    store<U32>(value2, 152, arg1);
    store<U8>(value2, 200, 0u);
    store<U64>(value2, 188, 0ull);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 32, value2);
    store<U64>(value2, 8, load<U64>(arg2, 0));
    store<U32>(value2, 60, 0u);
    store<U32>(value2, 48, 0u);
    store<U64>(value2, 40, 0ull);
    store<U8>(value2, 26, 0u);
    store<U16>(value2, 24, 0u);
    store<U32>(value2, 76, 1u);
    store<U64>(value2, 68, 9223372043297226753ull);
    store<U64>(value2, 80, 0ull);
    store<U16>(value2, 52, 1u);
    store<U32>(value2, 188, 1u);
    store<U16>(value2, 88, 0u);
    store<U32>(value2, 128, value2);
    arg1 = value2 + 96u;
    store<U32>(value2, 64, arg1);
    store<U32>(value2, 20, value2);
    store<U32>(value2, 16, value2);
    store<U32>(value2, 56, value2);
    store<U32>(value2, 36, value2);
    store<U64>(value2, 96, 4607182418800017408ull);
    value6 = load<U64>(arg2, 8);
    store<U32>(value2, 116, arg1);
    store<U32>(value2, 112, arg1);
    store<U64>(value2, 104, value6);
    store<U16>(value2, 148, 1u);
    store<U32>(value2, 144, 0u);
    store<U32>(value2, 140, value2);
    store<U32>(value2, 136, 0u);
    store<U32>(value2, 132, arg1);
    store<U8>(value2, 122, 0u);
    store<U16>(value2, 120, 0u);
    recordwriters698((frame + 8u), arg2, 2u);
    arg1 = value2 + 168u;
    if (load<U8>(frame, 24)) {
        store<U64>(arg1, 0, load<U64>(frame, 8));
        store<U64>(arg1, 8, load<U64>(frame, 16));
        goto done6;
    }
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 8, 0ull);
done6:;
    clientmem::popframe(frame, 32);
}

// 原函式 661
U32 buffers661(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U32>(arg1, 4, load<U32>(arg2, 4));
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    value2 = load<U32>(arg2, 12);
    store<U32>(arg2, 12, 4432184u);
    store<U32>(arg1, 12, value2);
    value2 = load<U32>(arg2, 16);
    store<U32>(arg2, 16, 0u);
    store<U32>(arg1, 16, value2);
    store<U32>(arg2, 8, 4432184u);
    store<U32>(arg1, 20, load<U32>(arg2, 20));
    value2 = load<U32>(arg2, 24);
    store<U8>((arg1 + 64u), 0u, 0u);
    store<U8>(arg1, 28, 0u);
    store<U32>(arg1, 24, value2);
    if (load<U8>((arg2 + 64u), 0u)) {
        store<U64>(arg1, 44, load<U64>(arg2, 44));
        store<U64>(arg1, 36, load<U64>(arg2, 36));
        store<U64>(arg1, 28, load<U64>(arg2, 28));
        store<U32>(arg1, 60, 0u);
        store<U64>(arg1, 52, 0ull);
        store<U32>(arg1, 52, load<U32>(arg2, 52));
        store<U32>(arg1, 56, load<U32>(arg2, 56));
        store<U32>(arg1, 60, load<U32>(arg2, 60));
        store<U32>(arg2, 60, 0u);
        store<U64>(arg2, 52, 0ull);
        store<U8>(arg1, 64, 1u);
    }
    store<U32>(arg1, 76, 0u);
    store<U64>(arg1, 68, 0ull);
    store<U32>(arg1, 68, load<U32>(arg2, 68));
    store<U32>(arg1, 72, load<U32>(arg2, 72));
    store<U32>(arg1, 76, load<U32>(arg2, 76));
    store<U32>(arg2, 76, 0u);
    store<U64>(arg2, 68, 0ull);
    store<U32>(arg1, 128, load<U32>(arg2, 128));
    store<U64>(arg1, 120, load<U64>(arg2, 120));
    store<U64>(arg1, 112, load<U64>(arg2, 112));
    store<U64>(arg1, 104, load<U64>(arg2, 104));
    store<U64>(arg1, 96, load<U64>(arg2, 96));
    store<U64>(arg1, 88, load<U64>(arg2, 88));
    store<U64>(arg1, 80, load<U64>(arg2, 80));
    store<U64>(arg1, 156, load<U64>(arg2, 156));
    store<U64>(arg1, 148, load<U64>(arg2, 148));
    store<U64>(arg1, 140, load<U64>(arg2, 140));
    store<U64>(arg1, 132, load<U64>(arg2, 132));
    store<U32>((recordwriters367((arg1 + 168u), (arg2 + 168u))), 0u, 4428312u);
    word0 = copymemory((arg1 + 796u), (arg2 + 796u), 149u);
    store<U32>((recordwriters367((arg1 + 952u), (arg2 + 952u))), 0u, 4428252u);
    store<U16>((arg1 + 1580u), 0u, U32(load<U16>((arg2 + 1580u), 0u)));
    store<U64>((arg1 + 1584u), 0u, (load<U64>((arg2 + 1584u), 0u)));
    store<U64>((arg1 + 1592u), 0u, (load<U64>((arg2 + 1592u), 0u)));
    store<U64>((arg1 + 1600u), 0u, (load<U64>((arg2 + 1600u), 0u)));
    store<U32>((recordwriters367((arg1 + 1608u), (arg2 + 1608u))), 0u, 4428252u);
    store<U16>((arg1 + 2236u), 0u, U32(load<U16>((arg2 + 2236u), 0u)));
    store<U64>((arg1 + 2240u), 0u, (load<U64>((arg2 + 2240u), 0u)));
    store<U64>((arg1 + 2248u), 0u, (load<U64>((arg2 + 2248u), 0u)));
    store<U64>((arg1 + 2256u), 0u, (load<U64>((arg2 + 2256u), 0u)));
    store<U8>((arg1 + 2264u), 0u, U32(load<U8>((arg2 + 2264u), 0u)));
    return arg1;
}

// 原函式 673
U32 copyifnonempty(U32 dest, U32 src, U32 length) {
    if (length) copymemory(dest, src, length);
    return dest;
}

// 原函式 675
U32 buffers675(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, word0, word1, word3;
    value2 = load<U8>(arg2, 0);
    word0 = value2;
    if (!word0) {
        return arg1;
    }
    arg1 = recordreaders592(arg1, U32(S32((value2 << 24)) >> (24 & 31)));
    word0 = arg1;
    if (!word0) goto done3;
    value4 = load<U8>(arg2, 1);
    if (!value4) {
        return arg1;
    }
    if (!load<U8>(arg1, 1)) goto done3;
    if (!load<U8>(arg2, 2)) {
        arg2 = load<U8>(arg1, 1);
        value3 = U32(arg2 != 0u);
        if (!arg2) goto done6;
        value5 = (U32(load<U8>(arg1, 0)) << 8) | arg2;
        word0 = value5;
        value4 = (value4 & 255u) | ((value2 & 255u) << 8);
        if (word0 == value4) goto done6;
        arg2 = arg1 + 1u;
        do {
            arg1 = arg2;
            value2 = load<U8>(arg1, 1);
            value3 = U32(value2 != 0u);
            if (!value2) goto done6;
            arg2 = arg1 + 1u;
            value5 = ((value5 << 8) & 65280u) | value2;
            word0 = value5;
        } while (word0 != value4);
    done6:;
        return (value3 ? arg1 : 0u);
    }
    if (!load<U8>(arg1, 2)) goto done3;
    if (!load<U8>(arg2, 3)) {
        value2 = arg1;
        arg1 = value2 + 2u;
        value4 = load<U8>(value2, 2);
        value3 = U32(value4 != 0u);
        if (!value4) goto done10;
        word0 = U32(load<U8>(value2, 1)) << 16;
        value2 = (word0 | (U32(load<U8>(value2, 0)) << 24)) | (value4 << 8);
        word0 = value2;
        word1 = U32(load<U8>(arg2, 1)) << 16;
        word1 = word1 | (U32(load<U8>(arg2, 0)) << 24);
        value5 = word1 | (U32(load<U8>(arg2, 2)) << 8);
        if (word0 == value5) goto done10;
        do {
            arg2 = arg1 + 1u;
            value4 = load<U8>(arg1, 1);
            value3 = U32(value4 != 0u);
            if (!value4) goto done9;
            arg1 = arg2;
            value2 = (value2 | value4) << 8;
            word0 = value2;
        } while (word0 != value5);
        goto done9;
    done10:;
        arg2 = arg1;
    done9:;
        return (value3 ? (arg2 - 2u) : 0u);
    }
    if (!load<U8>(arg1, 3)) goto done3;
    if (!load<U8>(arg2, 4)) {
        value2 = arg2;
        arg2 = arg1;
        arg1 = arg2 + 3u;
        value4 = load<U8>(arg2, 3);
        value3 = U32(value4 != 0u);
        if (!value4) goto done14;
        word0 = U32(load<U8>(arg2, 1)) << 16;
        word0 = word0 | (U32(load<U8>(arg2, 0)) << 24);
        value4 = (word0 | (U32(load<U8>(arg2, 2)) << 8)) | value4;
        word0 = value4;
        arg2 = load<U32>(value2, 0);
        value5 = ((arg2 << 24) | ((arg2 << 8) & 16711680u)) | (((arg2 >> 8) & 65280u) | (arg2 >> 24));
        if (word0 == value5) goto done14;
        do {
            arg2 = arg1 + 1u;
            value2 = load<U8>(arg1, 1);
            value3 = U32(value2 != 0u);
            if (!value2) goto done13;
            arg1 = arg2;
            value4 = (value4 << 8) | value2;
            word0 = value4;
        } while (word0 != value5);
        goto done13;
    done14:;
        arg2 = arg1;
    done13:;
        return (value3 ? (arg2 - 3u) : 0u);
    }
    value4 = arg1;
    value2 = 0u;
    frame = clientmem::pushframe(1056);
    store<U64>((frame + 1048u), 0u, 0ull);
    store<U64>((frame + 1040u), 0u, 0ull);
    store<U64>(frame, 1032, 0ull);
    store<U64>(frame, 1024, 0ull);
    value5 = arg2;
    arg2 = load<U8>(value5, 0);
    word0 = arg2;
    if (!word0) {
        value9 = 4294967295u;
        arg1 = 1u;
        goto done20;
    }
    do {
        if (!U32(load<U8>((value4 + value6), 0u))) goto done17;
        arg1 = arg2 & 255u;
        ++value6;
        store<U32>((frame + (arg1 << 2)), 0u, value6);
        arg1 = (frame + 1024u) + ((arg1 >> 3) & 28u);
        store<U32>(arg1, 0, (load<U32>(arg1, 0) | (1u << (arg2 & 31))));
        arg2 = load<U8>((value5 + value6), 0u);
    } while (arg2);
    arg1 = 1u;
    value9 = 4294967295u;
    if (!(value6 > 1u)) {
    done20:;
        value3 = 4294967295u;
        value7 = 1u;
        goto done18;
    }
    value10 = 1u;
    arg2 = 1u;
    do {
        value3 = load<U8>((value5 + (arg2 + value9)), 0u);
        word0 = value3;
        value7 = load<U8>((arg1 + value5), 0u);
        word1 = value7;
        if (word0 == word1) {
            if (arg2 == value10) {
                value2 = value2 + value10;
                word0 = 1u;
                goto done24;
            }
            word0 = arg2 + 1u;
            goto done24;
        }
        if (value3 > value7) {
            value10 = arg1 - value9;
            value2 = arg1;
            word0 = 1u;
            goto done24;
        }
        value9 = value2;
        value2 = value9 + 1u;
        value10 = 1u;
        word0 = 1u;
    done24:;
        arg2 = word0;
        arg1 = word0 + value2;
        word0 = arg1;
    } while (word0 < value6);
    value3 = 4294967295u;
    value2 = 0u;
    arg1 = 1u;
    value7 = 1u;
    arg2 = 1u;
    do {
        value11 = load<U8>((value5 + (arg2 + value3)), 0u);
        word0 = value11;
        value12 = load<U8>((arg1 + value5), 0u);
        if (word0 == value12) {
            if (arg2 == value7) {
                value2 = value2 + value7;
                word0 = 1u;
                goto done29;
            }
            word0 = arg2 + 1u;
            goto done29;
        }
        if (value11 < value12) {
            value7 = arg1 - value3;
            value2 = arg1;
            word0 = 1u;
            goto done29;
        }
        value3 = value2;
        value2 = value3 + 1u;
        value7 = 1u;
        word0 = 1u;
    done29:;
        arg2 = word0;
        arg1 = word0 + value2;
        word0 = arg1;
    } while (word0 < value6);
    arg1 = value10;
done18:;
    word3 = arg1;
    arg1 = (value3 + 1u) > (value9 + 1u);
    value7 = arg1 ? value7 : word3;
    word1 = value5 + value7;
    value11 = arg1 ? value3 : value9;
    value10 = value11 + 1u;
    if (!(!comparebytes(value5, word1, value10))) {
        arg1 = value6 + (value11 ^ 4294967295u);
        value7 = U32(U32(U32(arg1 < value11) ? value11 : arg1) + 1u);
        word0 = 0u;
        goto done33;
    }
    word0 = value6 - value7;
done33:;
    value13 = word0;
    value14 = value6 - 1u;
    value12 = value6 | 63u;
    value3 = 0u;
    arg1 = value4;
repeat35:;
    if ((value4 - arg1) >= value6) goto done36;
    arg2 = recordreaders492(value4, 0u, value12);
    if (arg2) {
        value4 = arg2;
        if ((value4 - arg1) < value6) goto done17;
        goto done36;
    }
    value4 = value4 + value12;
done36:;
    word0 = value6;
    arg2 = load<U8>((arg1 + value14), 0u);
    if (!(((load<U32>(((frame + 1024u) + ((arg2 >> 3) & 28u)), 0u)) >> (arg2 & 31)) & 1u)) goto done39;
    arg2 = load<U32>((frame + (arg2 << 2)), 0u);
    word0 = arg2;
    if (word0 != value6) {
        arg2 = value6 - arg2;
        word0 = U32(arg2 > value3) ? arg2 : value3;
        goto done39;
    }
    arg2 = value10;
    value2 = U32(arg2 > value3) ? arg2 : value3;
    value9 = load<U8>((value5 + value2), 0u);
    if (value9) {
        do {
            if (U32(load<U8>((arg1 + value2), 0u)) != (value9 & 255u)) goto done41;
            ++value2;
            value9 = load<U8>((value5 + value2), 0u);
        } while (value9);
    }
    do {
        if (arg2 <= value3) goto done16;
        --arg2;
        word0 = load<U8>((value5 + arg2), 0u);
    } while (word0 == U32(load<U8>((arg1 + arg2), 0u)));
    arg2 = value7;
    word0 = value13;
    goto done38;
done41:;
    word0 = value2 - value11;
done39:;
    arg2 = word0;
    word0 = 0u;
done38:;
    value3 = word0;
    arg1 = arg1 + arg2;
    goto repeat35;
done17:;
    arg1 = 0u;
done16:;
    clientmem::popframe(frame, 1056);
    value3 = arg1;
done3:;
    return value3;
}

// 原函式 717
U32 buffers717(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    store<U32>((recordwriters367((arg1 + 16u), (arg2 + 16u))), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(arg2, 644)));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U64>(arg1, 664, load<U64>(arg2, 664));
    store<U8>(arg1, 672, U32(load<U8>(arg2, 672)));
    store<U8>(arg1, 692, U32(load<U8>(arg2, 692)));
    store<U64>(arg1, 684, load<U64>(arg2, 684));
    store<U64>(arg1, 676, load<U64>(arg2, 676));
    store<U32>(arg1, 704, load<U32>(arg2, 704));
    store<U64>(arg1, 696, load<U64>(arg2, 696));
    store<U32>(arg2, 704, 0u);
    store<U64>(arg2, 696, 0ull);
    store<U64>(arg1, 716, load<U64>(arg2, 716));
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<U32>(arg1, 732, load<U32>(arg2, 732));
    word0 = copymemory((arg1 + 736u), (arg2 + 736u), 148u);
    store<U8>(arg1, 888, U32(load<U8>(arg2, 888)));
    store<U32>(arg1, 900, load<U32>(arg2, 900));
    word0 = copymemory((arg1 + 904u), (arg2 + 904u), 108u);
    store<U32>(arg1, 1024, load<U32>(arg2, 1024));
    store<U32>((recordwriters367((arg1 + 1032u), (arg2 + 1032u))), 0u, 4428252u);
    store<U16>(arg1, 1660, U32(load<U16>(arg2, 1660)));
    store<U64>(arg1, 1664, load<U64>(arg2, 1664));
    store<U64>((arg1 + 1672u), 0u, (load<U64>((arg2 + 1672u), 0u)));
    store<U64>((arg1 + 1680u), 0u, (load<U64>((arg2 + 1680u), 0u)));
    store<U8>(arg1, 1688, U32(load<U8>(arg2, 1688)));
    store<U8>((arg1 + 1708u), 0u, U32(load<U8>((arg2 + 1708u), 0u)));
    store<U64>((arg1 + 1700u), 0u, (load<U64>((arg2 + 1700u), 0u)));
    store<U64>(arg1, 1692, load<U64>(arg2, 1692));
    value2 = arg2 + 1720u;
    store<U32>((arg1 + 1720u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1712, load<U64>(arg2, 1712));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1712, 0ull);
    store<U64>((arg1 + 1732u), 0u, (load<U64>((arg2 + 1732u), 0u)));
    store<U64>(arg1, 1724, load<U64>(arg2, 1724));
    store<U32>(arg1, 1748, load<U32>(arg2, 1748));
    word0 = copymemory((arg1 + 1752u), (arg2 + 1752u), 148u);
    store<U8>(arg1, 1904, U32(load<U8>(arg2, 1904)));
    store<U32>(arg1, 1916, load<U32>(arg2, 1916));
    word0 = copymemory((arg1 + 1920u), (arg2 + 1920u), 108u);
    store<U32>(arg1, 2040, load<U32>(arg2, 2040));
    store<U32>((recordwriters367((arg1 + 2048u), (arg2 + 2048u))), 0u, 4428252u);
    store<U16>(arg1, 2676, U32(load<U16>(arg2, 2676)));
    store<U64>(arg1, 2680, load<U64>(arg2, 2680));
    store<U64>((arg1 + 2688u), 0u, (load<U64>((arg2 + 2688u), 0u)));
    store<U64>((arg1 + 2696u), 0u, (load<U64>((arg2 + 2696u), 0u)));
    store<U8>(arg1, 2704, U32(load<U8>(arg2, 2704)));
    store<U8>((arg1 + 2724u), 0u, U32(load<U8>((arg2 + 2724u), 0u)));
    store<U64>((arg1 + 2716u), 0u, (load<U64>((arg2 + 2716u), 0u)));
    store<U64>(arg1, 2708, load<U64>(arg2, 2708));
    value2 = arg2 + 2736u;
    store<U32>((arg1 + 2736u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2728, load<U64>(arg2, 2728));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2728, 0ull);
    store<U64>((arg1 + 2748u), 0u, (load<U64>((arg2 + 2748u), 0u)));
    store<U64>(arg1, 2740, load<U64>(arg2, 2740));
    store<U32>(arg1, 2764, load<U32>(arg2, 2764));
    word0 = copymemory((arg1 + 2768u), (arg2 + 2768u), 148u);
    store<U8>(arg1, 2920, U32(load<U8>(arg2, 2920)));
    store<U32>(arg1, 2928, load<U32>(arg2, 2928));
    store<U32>((recordwriters367((arg1 + 2936u), (arg2 + 2936u))), 0u, 4428252u);
    store<U16>(arg1, 3564, U32(load<U16>(arg2, 3564)));
    store<U64>(arg1, 3568, load<U64>(arg2, 3568));
    store<U64>((arg1 + 3576u), 0u, (load<U64>((arg2 + 3576u), 0u)));
    store<U64>((arg1 + 3584u), 0u, (load<U64>((arg2 + 3584u), 0u)));
    store<U8>(arg1, 3592, U32(load<U8>(arg2, 3592)));
    store<U8>((arg1 + 3612u), 0u, U32(load<U8>((arg2 + 3612u), 0u)));
    store<U64>((arg1 + 3604u), 0u, (load<U64>((arg2 + 3604u), 0u)));
    store<U64>(arg1, 3596, load<U64>(arg2, 3596));
    value2 = arg2 + 3624u;
    store<U32>((arg1 + 3624u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3616, load<U64>(arg2, 3616));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3616, 0ull);
    store<U64>((arg1 + 3636u), 0u, (load<U64>((arg2 + 3636u), 0u)));
    store<U64>(arg1, 3628, load<U64>(arg2, 3628));
    store<U32>(arg1, 3652, load<U32>(arg2, 3652));
    word0 = copymemory((arg1 + 3656u), (arg2 + 3656u), 148u);
    store<U8>(arg1, 3808, U32(load<U8>(arg2, 3808)));
    store<U32>(arg1, 3820, load<U32>(arg2, 3820));
    word0 = copymemory((arg1 + 3824u), (arg2 + 3824u), 188u);
    store<U32>(arg1, 4016, load<U32>(arg2, 4016));
    store<U32>((recordwriters367((arg1 + 4024u), (arg2 + 4024u))), 0u, 4428252u);
    store<U16>(arg1, 4652, U32(load<U16>(arg2, 4652)));
    store<U64>(arg1, 4656, load<U64>(arg2, 4656));
    store<U64>((arg1 + 4664u), 0u, (load<U64>((arg2 + 4664u), 0u)));
    store<U64>((arg1 + 4672u), 0u, (load<U64>((arg2 + 4672u), 0u)));
    store<U8>(arg1, 4680, U32(load<U8>(arg2, 4680)));
    store<U8>((arg1 + 4700u), 0u, U32(load<U8>((arg2 + 4700u), 0u)));
    store<U64>((arg1 + 4692u), 0u, (load<U64>((arg2 + 4692u), 0u)));
    store<U64>(arg1, 4684, load<U64>(arg2, 4684));
    value2 = arg2 + 4712u;
    store<U32>((arg1 + 4712u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 4704, load<U64>(arg2, 4704));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 4704, 0ull);
    store<U64>((arg1 + 4724u), 0u, (load<U64>((arg2 + 4724u), 0u)));
    store<U64>(arg1, 4716, load<U64>(arg2, 4716));
    store<U32>(arg1, 4740, load<U32>(arg2, 4740));
    word0 = copymemory((arg1 + 4744u), (arg2 + 4744u), 148u);
    store<U8>(arg1, 4896, U32(load<U8>(arg2, 4896)));
    store<U32>(arg1, 4908, load<U32>(arg2, 4908));
    word0 = copymemory((arg1 + 4912u), (arg2 + 4912u), 108u);
    store<U32>(arg1, 5024, load<U32>(arg2, 5024));
    store<U32>((recordwriters367((arg1 + 5032u), (arg2 + 5032u))), 0u, 4428252u);
    store<U16>(arg1, 5660, U32(load<U16>(arg2, 5660)));
    store<U64>(arg1, 5664, load<U64>(arg2, 5664));
    store<U64>((arg1 + 5672u), 0u, (load<U64>((arg2 + 5672u), 0u)));
    store<U64>((arg1 + 5680u), 0u, (load<U64>((arg2 + 5680u), 0u)));
    store<U8>(arg1, 5688, U32(load<U8>(arg2, 5688)));
    store<U8>((arg1 + 5708u), 0u, U32(load<U8>((arg2 + 5708u), 0u)));
    store<U64>((arg1 + 5700u), 0u, (load<U64>((arg2 + 5700u), 0u)));
    store<U64>(arg1, 5692, load<U64>(arg2, 5692));
    value2 = arg2 + 5720u;
    store<U32>((arg1 + 5720u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5712, load<U64>(arg2, 5712));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 5712, 0ull);
    store<U64>((arg1 + 5732u), 0u, (load<U64>((arg2 + 5732u), 0u)));
    store<U64>(arg1, 5724, load<U64>(arg2, 5724));
    store<U32>(arg1, 5748, load<U32>(arg2, 5748));
    word0 = copymemory((arg1 + 5752u), (arg2 + 5752u), 148u);
    store<U8>(arg1, 5904, U32(load<U8>(arg2, 5904)));
    store<U32>(arg1, 5912, load<U32>(arg2, 5912));
    store<U32>((recordwriters367((arg1 + 5920u), (arg2 + 5920u))), 0u, 4428252u);
    store<U16>(arg1, 6548, U32(load<U16>(arg2, 6548)));
    store<U64>(arg1, 6552, load<U64>(arg2, 6552));
    store<U64>((arg1 + 6560u), 0u, (load<U64>((arg2 + 6560u), 0u)));
    store<U64>((arg1 + 6568u), 0u, (load<U64>((arg2 + 6568u), 0u)));
    store<U8>(arg1, 6576, U32(load<U8>(arg2, 6576)));
    store<U8>((arg1 + 6596u), 0u, U32(load<U8>((arg2 + 6596u), 0u)));
    store<U64>((arg1 + 6588u), 0u, (load<U64>((arg2 + 6588u), 0u)));
    store<U64>(arg1, 6580, load<U64>(arg2, 6580));
    value2 = arg2 + 6608u;
    store<U32>((arg1 + 6608u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 6600, load<U64>(arg2, 6600));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 6600, 0ull);
    store<U64>((arg1 + 6620u), 0u, (load<U64>((arg2 + 6620u), 0u)));
    store<U64>(arg1, 6612, load<U64>(arg2, 6612));
    store<U32>(arg1, 6636, load<U32>(arg2, 6636));
    word0 = copymemory((arg1 + 6640u), (arg2 + 6640u), 148u);
    store<U8>(arg1, 6792, U32(load<U8>(arg2, 6792)));
    store<U32>(arg1, 6800, load<U32>(arg2, 6800));
    store<U32>((recordwriters367((arg1 + 6808u), (arg2 + 6808u))), 0u, 4428252u);
    store<U16>(arg1, 7436, U32(load<U16>(arg2, 7436)));
    store<U64>(arg1, 7440, load<U64>(arg2, 7440));
    store<U64>((arg1 + 7448u), 0u, (load<U64>((arg2 + 7448u), 0u)));
    store<U64>((arg1 + 7456u), 0u, (load<U64>((arg2 + 7456u), 0u)));
    store<U8>(arg1, 7464, U32(load<U8>(arg2, 7464)));
    store<U8>((arg1 + 7484u), 0u, U32(load<U8>((arg2 + 7484u), 0u)));
    store<U64>((arg1 + 7476u), 0u, (load<U64>((arg2 + 7476u), 0u)));
    store<U64>(arg1, 7468, load<U64>(arg2, 7468));
    value2 = arg2 + 7496u;
    store<U32>((arg1 + 7496u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 7488, load<U64>(arg2, 7488));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 7488, 0ull);
    store<U64>((arg1 + 7508u), 0u, (load<U64>((arg2 + 7508u), 0u)));
    store<U64>(arg1, 7500, load<U64>(arg2, 7500));
    store<U8>((arg1 + 7532u), 0u, U32(load<U8>((arg2 + 7532u), 0u)));
    store<U64>((arg1 + 7524u), 0u, (load<U64>((arg2 + 7524u), 0u)));
    store<U64>(arg1, 7516, load<U64>(arg2, 7516));
    store<U64>(arg1, 7536, load<U64>(arg2, 7536));
    value2 = arg2 + 7544u;
    store<U32>((arg1 + 7544u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 7536, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 7556u), 0u, (load<U64>((arg2 + 7556u), 0u)));
    store<U64>(arg1, 7548, load<U64>(arg2, 7548));
    store<U32>(arg1, 7568, load<U32>(arg2, 7568));
    word0 = copymemory((arg1 + 7572u), (arg2 + 7572u), 108u);
    store<U32>(arg1, 7684, load<U32>(arg2, 7684));
    word0 = copymemory((arg1 + 7688u), (arg2 + 7688u), 148u);
    store<U8>(arg1, 7840, U32(load<U8>(arg2, 7840)));
    store<U32>(arg1, 7852, load<U32>(arg2, 7852));
    word0 = copymemory((arg1 + 7856u), (arg2 + 7856u), 388u);
    return arg1;
}

// 原函式 719
U32 buffers719(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U8>(arg1, 16, U32(load<U8>(arg2, 16)));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U32>(arg1, 28, load<U32>(arg2, 28));
    store<U64>(arg1, 20, load<U64>(arg2, 20));
    store<U64>(arg2, 20, 0ull);
    store<U32>(arg2, 28, 0u);
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U8>(arg1, 48, U32(load<U8>(arg2, 48)));
    store<U32>(arg1, 52, load<U32>(arg2, 52));
    store<U32>(arg1, 60, load<U32>(arg2, 60));
    word0 = copymemory((arg1 + 64u), (arg2 + 64u), 148u);
    store<U8>(arg1, 212, U32(load<U8>(arg2, 212)));
    store<U32>(arg1, 216, load<U32>(arg2, 216));
    store<U32>((recordwriters367((arg1 + 224u), (arg2 + 224u))), 0u, 4428252u);
    store<U16>(arg1, 852, U32(load<U16>(arg2, 852)));
    store<U64>(arg1, 856, load<U64>(arg2, 856));
    store<U64>(arg1, 864, load<U64>(arg2, 864));
    store<U64>(arg1, 872, load<U64>(arg2, 872));
    store<U8>(arg1, 880, U32(load<U8>(arg2, 880)));
    store<U8>(arg1, 900, U32(load<U8>(arg2, 900)));
    store<U64>(arg1, 892, load<U64>(arg2, 892));
    store<U64>(arg1, 884, load<U64>(arg2, 884));
    store<U32>(arg1, 912, load<U32>(arg2, 912));
    store<U64>(arg1, 904, load<U64>(arg2, 904));
    store<U32>(arg2, 912, 0u);
    store<U64>(arg2, 904, 0ull);
    store<U64>(arg1, 924, load<U64>(arg2, 924));
    store<U64>(arg1, 916, load<U64>(arg2, 916));
    store<U32>(arg1, 940, load<U32>(arg2, 940));
    word0 = copymemory((arg1 + 944u), (arg2 + 944u), 148u);
    store<U8>(arg1, 1096, U32(load<U8>(arg2, 1096)));
    store<U32>(arg1, 1104, load<U32>(arg2, 1104));
    store<U32>((recordwriters367((arg1 + 1112u), (arg2 + 1112u))), 0u, 4428252u);
    store<U16>(arg1, 1740, U32(load<U16>(arg2, 1740)));
    store<U64>(arg1, 1744, load<U64>(arg2, 1744));
    store<U64>((arg1 + 1752u), 0u, (load<U64>((arg2 + 1752u), 0u)));
    store<U64>((arg1 + 1760u), 0u, (load<U64>((arg2 + 1760u), 0u)));
    store<U8>(arg1, 1768, U32(load<U8>(arg2, 1768)));
    store<U8>((arg1 + 1788u), 0u, U32(load<U8>((arg2 + 1788u), 0u)));
    store<U64>((arg1 + 1780u), 0u, (load<U64>((arg2 + 1780u), 0u)));
    store<U64>(arg1, 1772, load<U64>(arg2, 1772));
    value2 = arg2 + 1800u;
    store<U32>((arg1 + 1800u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1792, load<U64>(arg2, 1792));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1792, 0ull);
    store<U64>((arg1 + 1812u), 0u, (load<U64>((arg2 + 1812u), 0u)));
    store<U64>(arg1, 1804, load<U64>(arg2, 1804));
    store<U32>(arg1, 1828, load<U32>(arg2, 1828));
    word0 = copymemory((arg1 + 1832u), (arg2 + 1832u), 148u);
    store<U8>(arg1, 1984, U32(load<U8>(arg2, 1984)));
    store<U32>(arg1, 1992, load<U32>(arg2, 1992));
    store<U32>((recordwriters367((arg1 + 2000u), (arg2 + 2000u))), 0u, 4428252u);
    store<U16>(arg1, 2628, U32(load<U16>(arg2, 2628)));
    store<U64>(arg1, 2632, load<U64>(arg2, 2632));
    store<U64>((arg1 + 2640u), 0u, (load<U64>((arg2 + 2640u), 0u)));
    store<U64>((arg1 + 2648u), 0u, (load<U64>((arg2 + 2648u), 0u)));
    store<U8>(arg1, 2656, U32(load<U8>(arg2, 2656)));
    store<U8>((arg1 + 2676u), 0u, U32(load<U8>((arg2 + 2676u), 0u)));
    store<U64>((arg1 + 2668u), 0u, (load<U64>((arg2 + 2668u), 0u)));
    store<U64>(arg1, 2660, load<U64>(arg2, 2660));
    value2 = arg2 + 2688u;
    store<U32>((arg1 + 2688u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2680, load<U64>(arg2, 2680));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2680, 0ull);
    store<U64>((arg1 + 2700u), 0u, (load<U64>((arg2 + 2700u), 0u)));
    store<U64>(arg1, 2692, load<U64>(arg2, 2692));
    store<U32>(arg1, 2716, load<U32>(arg2, 2716));
    word0 = copymemory((arg1 + 2720u), (arg2 + 2720u), 148u);
    store<U8>(arg1, 2872, U32(load<U8>(arg2, 2872)));
    return arg1;
}

// 原函式 720
U32 buffers720(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    F32 value3 = 0;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U8>(arg1, 16, U32(load<U8>(arg2, 16)));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U32>(arg1, 28, load<U32>(arg2, 28));
    store<U64>(arg1, 20, load<U64>(arg2, 20));
    store<U64>(arg2, 20, 0ull);
    store<U32>(arg2, 28, 0u);
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U8>(arg1, 48, U32(load<U8>(arg2, 48)));
    store<U32>(arg1, 52, load<U32>(arg2, 52));
    store<U32>(arg1, 60, load<U32>(arg2, 60));
    word0 = copymemory((arg1 + 64u), (arg2 + 64u), 148u);
    store<F32>(arg1, 212, load<F32>(arg2, 212));
    store<U32>(arg1, 224, load<U32>(arg2, 224));
    store<U64>(arg1, 216, load<U64>(arg2, 216));
    store<U32>(arg2, 224, 0u);
    store<U64>(arg2, 216, 0ull);
    value3 = load<F32>(arg2, 228);
    store<U64>(arg1, 232, 0ull);
    store<U32>(arg1, 240, 0u);
    store<F32>(arg1, 228, value3);
    store<U32>(arg1, 232, load<U32>(arg2, 232));
    store<U32>(arg1, 236, load<U32>(arg2, 236));
    store<U32>(arg1, 240, load<U32>(arg2, 240));
    store<U32>(arg2, 240, 0u);
    store<U64>(arg2, 232, 0ull);
    store<U8>(arg1, 244, U32(load<U8>(arg2, 244)));
    store<U8>(arg1, 264, U32(load<U8>(arg2, 264)));
    store<U64>(arg1, 256, load<U64>(arg2, 256));
    store<U64>(arg1, 248, load<U64>(arg2, 248));
    store<U32>(arg1, 276, load<U32>(arg2, 276));
    store<U64>(arg1, 268, load<U64>(arg2, 268));
    store<U64>(arg2, 268, 0ull);
    store<U32>(arg2, 276, 0u);
    store<U64>(arg1, 288, load<U64>(arg2, 288));
    store<U64>(arg1, 280, load<U64>(arg2, 280));
    store<U8>(arg1, 296, U32(load<U8>(arg2, 296)));
    store<U32>(arg1, 300, load<U32>(arg2, 300));
    store<U32>(arg1, 308, load<U32>(arg2, 308));
    word0 = copymemory((arg1 + 312u), (arg2 + 312u), 148u);
    store<U8>(arg1, 460, U32(load<U8>(arg2, 460)));
    store<U32>(arg1, 464, load<U32>(arg2, 464));
    store<U32>((recordwriters367((arg1 + 472u), (arg2 + 472u))), 0u, 4428252u);
    store<U16>(arg1, 1100, U32(load<U16>(arg2, 1100)));
    store<U64>(arg1, 1104, load<U64>(arg2, 1104));
    store<U64>((arg1 + 1112u), 0u, (load<U64>((arg2 + 1112u), 0u)));
    store<U64>((arg1 + 1120u), 0u, (load<U64>((arg2 + 1120u), 0u)));
    store<U8>(arg1, 1128, U32(load<U8>(arg2, 1128)));
    store<U8>((arg1 + 1148u), 0u, U32(load<U8>((arg2 + 1148u), 0u)));
    store<U64>((arg1 + 1140u), 0u, (load<U64>((arg2 + 1140u), 0u)));
    store<U64>(arg1, 1132, load<U64>(arg2, 1132));
    value2 = arg2 + 1160u;
    store<U32>((arg1 + 1160u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1152, load<U64>(arg2, 1152));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1152, 0ull);
    store<U64>((arg1 + 1172u), 0u, (load<U64>((arg2 + 1172u), 0u)));
    store<U64>(arg1, 1164, load<U64>(arg2, 1164));
    store<U32>(arg1, 1188, load<U32>(arg2, 1188));
    word0 = copymemory((arg1 + 1192u), (arg2 + 1192u), 148u);
    store<U8>(arg1, 1344, U32(load<U8>(arg2, 1344)));
    store<U32>(arg1, 1352, load<U32>(arg2, 1352));
    store<U32>((recordwriters367((arg1 + 1360u), (arg2 + 1360u))), 0u, 4428252u);
    store<U16>(arg1, 1988, U32(load<U16>(arg2, 1988)));
    store<U64>(arg1, 1992, load<U64>(arg2, 1992));
    store<U64>((arg1 + 2000u), 0u, (load<U64>((arg2 + 2000u), 0u)));
    store<U64>((arg1 + 2008u), 0u, (load<U64>((arg2 + 2008u), 0u)));
    store<U8>(arg1, 2016, U32(load<U8>(arg2, 2016)));
    store<U8>((arg1 + 2036u), 0u, U32(load<U8>((arg2 + 2036u), 0u)));
    store<U64>((arg1 + 2028u), 0u, (load<U64>((arg2 + 2028u), 0u)));
    store<U64>(arg1, 2020, load<U64>(arg2, 2020));
    value2 = arg2 + 2048u;
    store<U32>((arg1 + 2048u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2040, load<U64>(arg2, 2040));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2040, 0ull);
    store<U64>((arg1 + 2060u), 0u, (load<U64>((arg2 + 2060u), 0u)));
    store<U64>(arg1, 2052, load<U64>(arg2, 2052));
    store<U32>(arg1, 2076, load<U32>(arg2, 2076));
    word0 = copymemory((arg1 + 2080u), (arg2 + 2080u), 148u);
    store<U8>(arg1, 2232, U32(load<U8>(arg2, 2232)));
    store<U32>(arg1, 2240, load<U32>(arg2, 2240));
    store<U32>((recordwriters367((arg1 + 2248u), (arg2 + 2248u))), 0u, 4428252u);
    store<U16>(arg1, 2876, U32(load<U16>(arg2, 2876)));
    store<U64>(arg1, 2880, load<U64>(arg2, 2880));
    store<U64>((arg1 + 2888u), 0u, (load<U64>((arg2 + 2888u), 0u)));
    store<U64>((arg1 + 2896u), 0u, (load<U64>((arg2 + 2896u), 0u)));
    store<U8>(arg1, 2904, U32(load<U8>(arg2, 2904)));
    store<U8>((arg1 + 2924u), 0u, U32(load<U8>((arg2 + 2924u), 0u)));
    store<U64>((arg1 + 2916u), 0u, (load<U64>((arg2 + 2916u), 0u)));
    store<U64>(arg1, 2908, load<U64>(arg2, 2908));
    value2 = arg2 + 2936u;
    store<U32>((arg1 + 2936u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2928, load<U64>(arg2, 2928));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2928, 0ull);
    store<U64>((arg1 + 2948u), 0u, (load<U64>((arg2 + 2948u), 0u)));
    store<U64>(arg1, 2940, load<U64>(arg2, 2940));
    store<U32>(arg1, 2964, load<U32>(arg2, 2964));
    word0 = copymemory((arg1 + 2968u), (arg2 + 2968u), 148u);
    store<U8>(arg1, 3120, U32(load<U8>(arg2, 3120)));
    store<U32>(arg1, 3128, load<U32>(arg2, 3128));
    store<U32>((recordwriters367((arg1 + 3136u), (arg2 + 3136u))), 0u, 4428252u);
    store<U16>(arg1, 3764, U32(load<U16>(arg2, 3764)));
    store<U64>(arg1, 3768, load<U64>(arg2, 3768));
    store<U64>((arg1 + 3776u), 0u, (load<U64>((arg2 + 3776u), 0u)));
    store<U64>((arg1 + 3784u), 0u, (load<U64>((arg2 + 3784u), 0u)));
    store<U8>(arg1, 3792, U32(load<U8>(arg2, 3792)));
    store<U8>((arg1 + 3812u), 0u, U32(load<U8>((arg2 + 3812u), 0u)));
    store<U64>((arg1 + 3804u), 0u, (load<U64>((arg2 + 3804u), 0u)));
    store<U64>(arg1, 3796, load<U64>(arg2, 3796));
    value2 = arg2 + 3824u;
    store<U32>((arg1 + 3824u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3816, load<U64>(arg2, 3816));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3816, 0ull);
    store<U64>((arg1 + 3836u), 0u, (load<U64>((arg2 + 3836u), 0u)));
    store<U64>(arg1, 3828, load<U64>(arg2, 3828));
    store<U32>(arg1, 3852, load<U32>(arg2, 3852));
    word0 = copymemory((arg1 + 3856u), (arg2 + 3856u), 148u);
    store<U8>(arg1, 4008, U32(load<U8>(arg2, 4008)));
    return arg1;
}

// 原函式 735
void buffers735(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 20, 0u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 12, 0u);
    store<U64>(arg1, 4, 25769807874ull);
    store<U32>(arg1, 16, U32(!arg2));
    word0 = fillmemory((arg1 + 32u), 0u, 40u);
    word0 = recordwriters1190((arg1 + 28u));
}

// 原函式 736
U32 buffers736(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0;
    frame = clientmem::pushframe(160);
    value5 = 4294967295u;
    store<U32>(frame, 148, (arg2 ? (arg2 - 1u) : 0u));
    arg1 = arg2 ? arg1 : (frame + 158u);
    store<U32>(frame, 144, arg1);
    frame = fillmemory(frame, 0u, 144u);
    store<U32>(frame, 76, 4294967295u);
    store<U32>(frame, 36, 1000u);
    store<U32>(frame, 80, 4294967295u);
    store<U32>(frame, 44, (frame + 159u));
    store<U32>(frame, 84, (frame + 144u));
    if (S32(arg2) < 0) {
        store<U32>(6568180u, 0, 61u);
        goto done2;
    }
    store<U8>(arg1, 0, 0u);
    value5 = values976(frame, arg3, arg4);
done2:;
    clientmem::popframe(frame, 160);
    return value5;
}

// 原函式 773
void buffers773(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    if (arg1 >= 65u) {
        store<U32>(6568180u, 0, 28u);
        return;
    }
    if (arg3) {
        word0 = copymemory(arg3, ((arg1 * 140u) + 6568960u), 140u);
    }
    if (arg2) {
        word0 = copymemory(((arg1 * 140u) + 6568960u), arg2, 140u);
    }
}

// 原函式 825
U32 buffers825(U32 arg1, U32 arg2) {
    F32 value2 = 0;
    U32 value3 = 0, word0;
    store<F32>(arg1, 0, load<F32>(arg2, 0));
    store<U32>(arg1, 12, load<U32>(arg2, 12));
    store<U64>(arg1, 4, load<U64>(arg2, 4));
    store<U32>(arg2, 12, 0u);
    store<U64>(arg2, 4, 0ull);
    value2 = load<F32>(arg2, 16);
    store<U64>(arg1, 20, 0ull);
    store<U32>(arg1, 28, 0u);
    store<F32>(arg1, 16, value2);
    store<U32>(arg1, 20, load<U32>(arg2, 20));
    store<U32>(arg1, 24, load<U32>(arg2, 24));
    store<U32>(arg1, 28, load<U32>(arg2, 28));
    store<U32>(arg2, 28, 0u);
    store<U64>(arg2, 20, 0ull);
    store<U8>(arg1, 32, U32(load<U8>(arg2, 32)));
    store<F32>(arg1, 36, load<F32>(arg2, 36));
    store<U32>(arg1, 48, load<U32>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U32>(arg2, 48, 0u);
    store<U64>(arg2, 40, 0ull);
    value2 = load<F32>(arg2, 52);
    store<U64>(arg1, 56, 0ull);
    store<U32>(arg1, 64, 0u);
    store<F32>(arg1, 52, value2);
    store<U32>(arg1, 56, load<U32>(arg2, 56));
    store<U32>(arg1, 60, load<U32>(arg2, 60));
    store<U32>(arg1, 64, load<U32>(arg2, 64));
    store<U32>(arg2, 64, 0u);
    store<U64>(arg2, 56, 0ull);
    store<U8>(arg1, 68, U32(load<U8>(arg2, 68)));
    store<F32>(arg1, 72, load<F32>(arg2, 72));
    store<U32>(arg1, 84, load<U32>(arg2, 84));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U32>(arg2, 84, 0u);
    store<U64>(arg2, 76, 0ull);
    value2 = load<F32>(arg2, 88);
    store<U64>(arg1, 92, 0ull);
    store<U32>(arg1, 100, 0u);
    store<F32>(arg1, 88, value2);
    store<U32>(arg1, 92, load<U32>(arg2, 92));
    store<U32>(arg1, 96, load<U32>(arg2, 96));
    store<U32>(arg1, 100, load<U32>(arg2, 100));
    store<U32>(arg2, 100, 0u);
    store<U64>(arg2, 92, 0ull);
    store<U8>(arg1, 104, U32(load<U8>(arg2, 104)));
    store<F32>(arg1, 108, load<F32>(arg2, 108));
    store<U32>(arg1, 120, load<U32>(arg2, 120));
    store<U64>(arg1, 112, load<U64>(arg2, 112));
    store<U32>(arg2, 120, 0u);
    store<U64>(arg2, 112, 0ull);
    value2 = load<F32>(arg2, 124);
    store<U64>(arg1, 128, 0ull);
    store<U32>(arg1, 136, 0u);
    store<F32>(arg1, 124, value2);
    store<U32>(arg1, 128, load<U32>(arg2, 128));
    store<U32>(arg1, 132, load<U32>(arg2, 132));
    store<U32>(arg1, 136, load<U32>(arg2, 136));
    store<U32>(arg2, 136, 0u);
    store<U64>(arg2, 128, 0ull);
    store<U8>(arg1, 140, U32(load<U8>(arg2, 140)));
    store<F32>(arg1, 144, load<F32>(arg2, 144));
    store<U32>(arg1, 156, load<U32>(arg2, 156));
    store<U64>(arg1, 148, load<U64>(arg2, 148));
    store<U32>(arg2, 156, 0u);
    store<U64>(arg2, 148, 0ull);
    value2 = load<F32>(arg2, 160);
    store<U64>(arg1, 164, 0ull);
    store<U32>(arg1, 172, 0u);
    store<F32>(arg1, 160, value2);
    store<U32>(arg1, 164, load<U32>(arg2, 164));
    store<U32>(arg1, 168, load<U32>(arg2, 168));
    store<U32>(arg1, 172, load<U32>(arg2, 172));
    store<U32>(arg2, 172, 0u);
    store<U64>(arg2, 164, 0ull);
    store<U8>(arg1, 176, U32(load<U8>(arg2, 176)));
    store<U8>(arg1, 196, U32(load<U8>(arg2, 196)));
    store<U64>(arg1, 188, load<U64>(arg2, 188));
    store<U64>(arg1, 180, load<U64>(arg2, 180));
    store<U32>(arg1, 208, load<U32>(arg2, 208));
    store<U64>(arg1, 200, load<U64>(arg2, 200));
    store<U32>(arg2, 208, 0u);
    store<U64>(arg2, 200, 0ull);
    store<U64>(arg1, 220, load<U64>(arg2, 220));
    store<U64>(arg1, 212, load<U64>(arg2, 212));
    store<U8>(arg1, 244, U32(load<U8>(arg2, 244)));
    store<U64>(arg1, 236, load<U64>(arg2, 236));
    store<U64>(arg1, 228, load<U64>(arg2, 228));
    store<U64>(arg1, 248, load<U64>(arg2, 248));
    store<U32>(arg1, 256, load<U32>(arg2, 256));
    store<U64>(arg2, 248, 0ull);
    store<U32>(arg2, 256, 0u);
    store<U64>(arg1, 268, load<U64>(arg2, 268));
    store<U64>(arg1, 260, load<U64>(arg2, 260));
    store<U64>(arg1, 276, load<U64>(arg2, 276));
    store<U64>(arg1, 284, load<U64>(arg2, 284));
    store<U8>(arg1, 292, U32(load<U8>(arg2, 292)));
    store<U64>(arg1, 296, load<U64>(arg2, 296));
    store<U32>(arg1, 304, load<U32>(arg2, 304));
    store<U32>(arg2, 304, 0u);
    store<U64>(arg2, 296, 0ull);
    store<U64>(arg1, 316, load<U64>(arg2, 316));
    store<U64>(arg1, 308, load<U64>(arg2, 308));
    store<U64>(arg1, 324, load<U64>(arg2, 324));
    store<U64>(arg1, 332, load<U64>(arg2, 332));
    store<U8>(arg1, 340, U32(load<U8>(arg2, 340)));
    store<U64>(arg1, 344, load<U64>(arg2, 344));
    store<U32>(arg1, 352, load<U32>(arg2, 352));
    store<U32>(arg2, 352, 0u);
    store<U64>(arg2, 344, 0ull);
    store<U64>(arg1, 364, load<U64>(arg2, 364));
    store<U64>(arg1, 356, load<U64>(arg2, 356));
    store<U64>(arg1, 372, load<U64>(arg2, 372));
    store<U64>(arg1, 380, load<U64>(arg2, 380));
    store<U8>(arg1, 388, U32(load<U8>(arg2, 388)));
    store<U64>(arg1, 392, load<U64>(arg2, 392));
    store<U32>(arg1, 400, load<U32>(arg2, 400));
    store<U32>(arg2, 400, 0u);
    store<U64>(arg2, 392, 0ull);
    store<U64>(arg1, 412, load<U64>(arg2, 412));
    store<U64>(arg1, 404, load<U64>(arg2, 404));
    store<U64>(arg1, 420, load<U64>(arg2, 420));
    store<U64>(arg1, 428, load<U64>(arg2, 428));
    store<U8>(arg1, 436, U32(load<U8>(arg2, 436)));
    store<U64>(arg1, 440, load<U64>(arg2, 440));
    store<U32>(arg1, 448, load<U32>(arg2, 448));
    store<U32>(arg2, 448, 0u);
    store<U64>(arg2, 440, 0ull);
    store<U64>(arg1, 460, load<U64>(arg2, 460));
    store<U64>(arg1, 452, load<U64>(arg2, 452));
    store<U64>(arg1, 468, load<U64>(arg2, 468));
    store<U64>(arg1, 476, load<U64>(arg2, 476));
    store<U8>(arg1, 484, U32(load<U8>(arg2, 484)));
    store<U64>(arg1, 488, load<U64>(arg2, 488));
    store<U32>(arg1, 496, load<U32>(arg2, 496));
    store<U32>(arg2, 496, 0u);
    store<U64>(arg2, 488, 0ull);
    store<U64>(arg1, 508, load<U64>(arg2, 508));
    store<U64>(arg1, 500, load<U64>(arg2, 500));
    store<U64>(arg1, 516, load<U64>(arg2, 516));
    store<U64>(arg1, 524, load<U64>(arg2, 524));
    store<U8>(arg1, 532, U32(load<U8>(arg2, 532)));
    store<U64>(arg1, 536, load<U64>(arg2, 536));
    store<U32>(arg1, 544, load<U32>(arg2, 544));
    store<U32>(arg2, 544, 0u);
    store<U64>(arg2, 536, 0ull);
    store<U64>(arg1, 556, load<U64>(arg2, 556));
    store<U64>(arg1, 548, load<U64>(arg2, 548));
    store<U64>(arg1, 564, load<U64>(arg2, 564));
    store<U64>(arg1, 572, load<U64>(arg2, 572));
    store<U8>(arg1, 580, U32(load<U8>(arg2, 580)));
    store<U64>(arg1, 584, load<U64>(arg2, 584));
    store<U32>(arg1, 592, load<U32>(arg2, 592));
    store<U32>(arg2, 592, 0u);
    store<U64>(arg2, 584, 0ull);
    store<U64>(arg1, 604, load<U64>(arg2, 604));
    store<U64>(arg1, 596, load<U64>(arg2, 596));
    store<U64>(arg1, 612, load<U64>(arg2, 612));
    store<U64>(arg1, 620, load<U64>(arg2, 620));
    store<U8>(arg1, 628, U32(load<U8>(arg2, 628)));
    store<U64>(arg1, 632, load<U64>(arg2, 632));
    store<U32>(arg1, 640, load<U32>(arg2, 640));
    store<U32>(arg2, 640, 0u);
    store<U64>(arg2, 632, 0ull);
    store<U64>(arg1, 652, load<U64>(arg2, 652));
    store<U64>(arg1, 644, load<U64>(arg2, 644));
    store<U64>(arg1, 660, load<U64>(arg2, 660));
    store<U64>(arg1, 668, load<U64>(arg2, 668));
    store<U8>(arg1, 676, U32(load<U8>(arg2, 676)));
    store<U64>(arg1, 680, load<U64>(arg2, 680));
    store<U32>(arg1, 688, load<U32>(arg2, 688));
    store<U32>(arg2, 688, 0u);
    store<U64>(arg2, 680, 0ull);
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U64>(arg1, 692, load<U64>(arg2, 692));
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<U64>(arg1, 716, load<U64>(arg2, 716));
    store<U8>(arg1, 724, U32(load<U8>(arg2, 724)));
    store<U64>(arg1, 728, load<U64>(arg2, 728));
    store<U32>(arg1, 736, load<U32>(arg2, 736));
    store<U32>(arg2, 736, 0u);
    store<U64>(arg2, 728, 0ull);
    store<U64>(arg1, 748, load<U64>(arg2, 748));
    store<U64>(arg1, 740, load<U64>(arg2, 740));
    store<U32>(arg1, 760, load<U32>(arg2, 760));
    word0 = copymemory((arg1 + 764u), (arg2 + 764u), 588u);
    store<U8>(arg1, 1356, U32(load<U8>(arg2, 1356)));
    store<F32>(arg1, 1360, load<F32>(arg2, 1360));
    value3 = arg2 + 1372u;
    store<U32>((arg1 + 1372u), 0u, load<U32>(value3, 0));
    store<U64>(arg1, 1364, load<U64>(arg2, 1364));
    store<U32>(value3, 0, 0u);
    store<U64>(arg2, 1364, 0ull);
    value2 = load<F32>(arg2, 1376);
    store<U64>(arg1, 1380, 0ull);
    store<U32>(arg1, 1388, 0u);
    store<F32>(arg1, 1376, value2);
    store<U32>(arg1, 1380, load<U32>(arg2, 1380));
    store<U32>(arg1, 1384, load<U32>(arg2, 1384));
    store<U32>(arg1, 1388, load<U32>(arg2, 1388));
    store<U32>(arg2, 1388, 0u);
    store<U64>(arg2, 1380, 0ull);
    store<U8>(arg1, 1392, U32(load<U8>(arg2, 1392)));
    value3 = U32(load<U8>(arg2, 1396));
    store<U32>(arg1, 1408, 0u);
    store<U64>(arg1, 1400, 0ull);
    store<U8>(arg1, 1396, value3);
    store<U32>(arg1, 1400, load<U32>(arg2, 1400));
    store<U32>(arg1, 1404, load<U32>(arg2, 1404));
    store<U32>(arg1, 1408, load<U32>(arg2, 1408));
    store<U32>(arg2, 1408, 0u);
    store<U64>(arg2, 1400, 0ull);
    store<U32>(arg1, 1416, load<U32>(arg2, 1416));
    word0 = copymemory((arg1 + 1420u), (arg2 + 1420u), 188u);
    store<U8>(arg1, 1624, U32(load<U8>(arg2, 1624)));
    store<U32>(arg1, 1640, load<U32>(arg2, 1640));
    store<U32>((recordwriters367((arg1 + 1648u), (arg2 + 1648u))), 0u, 4428252u);
    store<U16>(arg1, 2276, U32(load<U16>(arg2, 2276)));
    store<U32>((arg1 + 2283u), 0u, (load<U32>((arg2 + 2283u), 0u)));
    store<U32>(arg1, 2280, load<U32>(arg2, 2280));
    store<U8>((arg1 + 2308u), 0u, U32(load<U8>((arg2 + 2308u), 0u)));
    store<U64>((arg1 + 2300u), 0u, (load<U64>((arg2 + 2300u), 0u)));
    store<U64>(arg1, 2292, load<U64>(arg2, 2292));
    value3 = arg2 + 2320u;
    store<U32>((arg1 + 2320u), 0u, load<U32>(value3, 0));
    store<U64>(arg1, 2312, load<U64>(arg2, 2312));
    store<U64>(arg2, 2312, 0ull);
    store<U32>(value3, 0, 0u);
    store<U64>(arg1, 2324, load<U64>(arg2, 2324));
    store<U64>((arg1 + 2332u), 0u, (load<U64>((arg2 + 2332u), 0u)));
    store<U8>(arg1, 2344, U32(load<U8>(arg2, 2344)));
    store<U32>(arg1, 2360, load<U32>(arg2, 2360));
    store<U32>((recordwriters367((arg1 + 2368u), (arg2 + 2368u))), 0u, 4428252u);
    store<U16>(arg1, 2996, U32(load<U16>(arg2, 2996)));
    store<U32>((arg1 + 3003u), 0u, (load<U32>((arg2 + 3003u), 0u)));
    store<U32>(arg1, 3000, load<U32>(arg2, 3000));
    store<U8>((arg1 + 3028u), 0u, U32(load<U8>((arg2 + 3028u), 0u)));
    store<U64>((arg1 + 3020u), 0u, (load<U64>((arg2 + 3020u), 0u)));
    store<U64>(arg1, 3012, load<U64>(arg2, 3012));
    value3 = arg2 + 3040u;
    store<U32>((arg1 + 3040u), 0u, load<U32>(value3, 0));
    store<U64>(arg1, 3032, load<U64>(arg2, 3032));
    store<U64>(arg2, 3032, 0ull);
    store<U32>(value3, 0, 0u);
    store<U64>(arg1, 3044, load<U64>(arg2, 3044));
    store<U64>((arg1 + 3052u), 0u, (load<U64>((arg2 + 3052u), 0u)));
    store<U32>(arg1, 3068, load<U32>(arg2, 3068));
    word0 = copymemory((arg1 + 3072u), (arg2 + 3072u), 188u);
    store<U32>(arg1, 3268, load<U32>(arg2, 3268));
    word0 = copymemory((arg1 + 3272u), (arg2 + 3272u), 468u);
    return arg1;
}

// 原函式 842
void buffers842(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2, word3;
    value3 = arg1 + 20u;
    word0 = load<U32>(arg1, 24);
    value5 = load<U8>(arg1, 31);
    value6 = S32((value5 << 24)) >> (24 & 31);
    value7 = S32(value6) < 0;
    value8 = value7 ? word0 : value5;
    word0 = value8;
    word1 = load<U32>(arg2, 4);
    value2 = load<U8>(arg2, 11);
    word2 = value2;
    value2 = S32(S8(value2)) < 0;
    word3 = value2;
    if (word0 != (word3 ? word1 : word2)) goto done3;
    word0 = load<U32>(arg2, 0);
    value4 = value2 ? word0 : arg2;
    if (!value7) {
        if (!value6) goto done2;
        value2 = value3;
        do {
            word0 = load<U8>(value2, 0);
            if (word0 != U32(load<U8>(value4, 0))) goto done3;
            ++value4;
            ++value2;
            --value5;
        } while (value5);
        goto done2;
    }
    if (!value8) goto done2;
    word0 = load<U32>(value3, 0);
    if (!(comparebytes((value7 ? word0 : value3), value4, value8))) goto done2;
done3:;
    if (load<U8>(arg1, 4)) {
        store<U8>(arg1, 4, 0u);
    }
    if (load<U8>(arg1, 16)) {
        store<U8>(arg1, 16, 0u);
    }
    if (arg2 == value3) goto done2;
    value2 = load<U8>(arg2, 11);
    arg1 = U32(S32((value2 << 24)) >> (24 & 31));
    if (S32(value6) >= 0) {
        if (S32(arg1) >= 0) {
            store<U64>(value3, 0, load<U64>(arg2, 0));
            store<U32>(value3, 8, load<U32>(arg2, 8));
            return;
        }
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg2, 4);
        word0 = assigninlinetext(value3, word1, word2);
        return;
    }
    word1 = load<U32>(arg2, 0);
    arg1 = S32(arg1) < 0;
    word2 = load<U32>(arg2, 4);
    word0 = assignheaptext(value3, (arg1 ? word1 : arg2), (arg1 ? word2 : value2));
done2:;
}

// 原函式 845
void buffers845(U32 arg1, U32 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, wide0;
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, word0, word2;
    F32 value18 = 0, value19 = 0;
    value11 = load<U8>(arg2, 0);
    value12 = load<U8>(arg2, 1);
    value13 = arg2 + 2u;
    value14 = load<U8>(arg2, 16);
    value5 = recordreaders686(value11, value12, value13, value14);
    word0 = __builtin_rotateleft32(((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u), 13u);
    value9 = load<U32>(arg2, 28);
    word0 = ((word0 * 5u) - 430675100u) ^ ((((value9 * 3432918353u) >> 17) | (value9 * 380141568u)) * 461845907u);
    word0 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
    value10 = load<U8>(arg2, 32);
    word0 = word0 ^ ((((value10 * 3432918353u) >> 17) | (value10 * 380141568u)) * 461845907u);
    word0 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
    value18 = load<F32>(arg2, 36);
    word2 = __builtin_bit_cast(U32, value18);
    value5 = U32(value18 == 0.0f) ? 0u : word2;
    word0 = word0 ^ ((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u);
    value2 = (U64(((U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value2 = (value2 >> (32ull & 63)) ^ value2;
    value4 = (value2 & 127ull) * 72340172838076673ull;
    value6 = U32(value2) >> 7;
    value19 = load<F32>(arg2, 20);
    value15 = load<U32>(5189024u, 0);
    value5 = load<U32>(5189020u, 0);
    value7 = load<U32>(5189032u, 0);
    value16 = U32(load<U8>(arg2, 24));
repeat3:;
    value6 = value6 & value7;
    value3 = load<U64>((value5 + value6), 0u);
    value2 = value3 ^ value4;
    value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value2)) {
        do {
            value17 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value6) & value7;
            arg2 = value15 + (value17 * 44u);
            word0 = arg2;
            if (U32(load<U8>(word0, 0)) != value11) goto done7;
            if (U32(load<U8>(arg2, 1)) != value12) goto done7;
            if ((comparebytes((arg2 + 2u), value13, 14u))) goto done7;
            if (U32(load<U8>(arg2, 16)) != value14) goto done7;
            if (load<F32>(arg2, 20) != value19) goto done7;
            if (U32(load<U8>(arg2, 24)) != value16) goto done7;
            if (load<U32>(arg2, 28) != value9) goto done7;
            if (U32(load<U8>(arg2, 32)) != value10) goto done7;
            if (load<F32>(arg2, 36) == value18) goto done4;
        done7:;
            value2 = (value2 - 1ull) & value2;
            wide0 = value2;
        } while (wide0 != 0ull);
    }
    word0 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value8 = value8 + 8u;
        value6 = value8 + value6;
        goto repeat3;
    done4:;
        store<U32>(arg1, 4, arg2);
        store<U32>(arg1, 0, (value5 + value17));
        return;
    }
    store<U32>(arg1, 0, (value5 + value7));
}

// 原函式 853
void buffers853(U32 arg1, U32 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, wide0;
    U32 value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    value11 = load<U32>(arg1, 0);
    word0 = load<U32>(value11, 0);
    value8 = load<U32>(word0, 0);
    word0 = value8;
    if (!(load<U32>(word0, 0) == 5u)) goto branch3;
    value2 = load<U64>(arg2, 0);
    arg1 = U32(value2);
    value5 = U32((value2 >> (32ull & 63)));
    word0 = value5;
    if (word0 < 4u) {
        arg2 = value5;
        value6 = arg2;
        word0 = value6;
        goto done4;
    }
    value6 = value5 - 4u;
    word0 = value6;
    if (word0 & 4u) {
        arg2 = value5;
        goto done6;
    }
    arg2 = load<U32>(arg1, 0) * 1540483477u;
    arg2 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value5 * 1540483477u);
    arg1 = arg1 + 4u;
    value5 = value6;
done6:;
    if (value6 < 4u) goto done4;
    value6 = value5;
    do {
        value5 = load<U32>(arg1, 4) * 1540483477u;
        word0 = ((value5 >> 24) ^ value5) * 1540483477u;
        value5 = load<U32>(arg1, 0) * 1540483477u;
        arg2 = word0 ^ (((((value5 >> 24) ^ value5) * 1540483477u) ^ (arg2 * 1540483477u)) * 1540483477u);
        arg1 = arg1 + 8u;
        value6 = value6 - 8u;
        word0 = value6;
    } while (word0 > 3u);
done4:;
    value8 = load<U32>(value8, 8);
    switch ((value6 - 1u)) {
        case 0: goto done10;
        case 1: goto done11;
        case 2: goto done12;
        default: goto done9;
    }
done12:;
    arg2 = (U32(load<U8>(arg1, 2)) << 16) ^ arg2;
done11:;
    arg2 = (U32(load<U8>(arg1, 1)) << 8) ^ arg2;
done10:;
    arg2 = (arg2 ^ U32(load<U8>(arg1, 0))) * 1540483477u;
done9:;
    value6 = 0u;
    arg1 = ((arg2 >> 13) ^ arg2) * 1540483477u;
    value4 = (U64(((arg1 >> 15) ^ arg1))) * 3432918353ull;
    arg1 = U32(((value4 >> (32ull & 63)) ^ value4));
    arg2 = arg1 >> 7;
    value4 = (U64((arg1 & 127u))) * 72340172838076673ull;
    arg1 = value8;
    value14 = load<U32>(arg1, 4);
    value12 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 12);
    value9 = U32((value2 >> (32ull & 63)));
    word0 = value9;
    if (!word0) {
    repeat16:;
        value9 = arg2 & value5;
        value3 = load<U64>((value12 + value9), 0u);
        value2 = value3 ^ value4;
        value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value2)) {
            do {
                arg2 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value9) & value5;
                arg1 = value14 + (arg2 << 5);
                word0 = !textview{arg1}.size();
                if (word0) goto done13;
                value2 = (value2 - 1ull) & value2;
                wide0 = value2;
            } while (!U32(!wide0));
        }
        word0 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done14;
        value6 = value6 + 8u;
        arg2 = value6 + value9;
        goto repeat16;
    }
    value15 = U32(value2);
repeat19:;
    value10 = arg2 & value5;
    value3 = load<U64>((value12 + value10), 0u);
    value2 = value3 ^ value4;
    value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value2)) {
        do {
            arg2 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value10) & value5;
            arg1 = value14 + (arg2 << 5);
            word1 = textview{arg1}.size(value13);
            if (value9 == word1) {
                word0 = load<U32>(arg1, 0);
                if (!(comparebytes((value13 ? word0 : arg1), value15, value9))) goto done13;
            }
            value2 = (value2 - 1ull) & value2;
            wide0 = value2;
        } while (wide0 != 0ull);
    }
    word0 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done14;
    value6 = value6 + 8u;
    arg2 = value6 + value10;
    goto repeat19;
done14:;
    arg2 = value5;
done13:;
    store<U32>(frame, 12, arg1);
    store<U32>(frame, 8, (arg2 + value12));
    word0 = load<U32>(frame, 8);
    word1 = load<U32>(value8, 0);
    if (word0 == (word1 + load<U32>(value8, 12))) {
        store<U8>(load<U32>(value11, 4), 0u, 1u);
        goto done2;
    }
    word0 = load<U32>(value11, 0);
    store<U32>(word0, 0, (load<U32>(frame, 12) + 16u));
    goto done2;
branch3:;
    store<U8>(load<U32>(value11, 4), 0u, 1u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 875
U32 buffers875(U32 arg1, U32 arg2, U64 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0;
    frame = clientmem::pushframe(112);
    value5 = U32(arg3);
    value7 = U32((arg3 >> (32ull & 63)));
    if (value7 == 9u) {
        if (comparebytes(value5, 384477u, 9u)) goto done3;
        arg2 = load<U32>(arg1, 128);
        value5 = load<U32>(arg1, 120);
        arg3 = load<U64>(arg4, 0);
        store<U32>(frame, 32, (frame + 92u));
        store<U32>(frame, 36, (frame + 88u));
        store<U32>(frame, 16, (frame + 108u));
        store<U32>(frame, 20, (frame + 104u));
        store<U32>(frame, 24, (frame + 100u));
        store<U32>(frame, 28, (frame + 96u));
        arg4 = U32(arg3);
        if ((recordwriters951(arg4, 426393u, (frame + 16u))) != 6u) goto done2;
        value11 = load<F32>(frame, 108);
        value12 = load<F32>(frame, 104);
        value13 = load<F32>(frame, 100);
        value14 = load<F32>(frame, 96);
        arg2 = (arg2 + (value5 * 36u)) - 36u;
        value8 = load<F32>(arg2, 24);
        value15 = load<F32>(arg2, 0);
        value16 = load<F32>(arg2, 12);
        value9 = load<F32>(arg2, 28);
        value17 = load<F32>(arg2, 4);
        value18 = load<F32>(arg2, 16);
        word0 = load<U32>(arg1, 128);
        arg1 = (word0 + (load<U32>(arg1, 120) * 36u)) - 36u;
        value19 = load<F32>(arg2, 8);
        value10 = load<F32>(frame, 92);
        value20 = load<F32>(frame, 88);
        value21 = load<F32>(arg2, 20);
        value22 = load<F32>(arg2, 32);
        store<F32>(arg1, 32, (((value19 * value10) + (value20 * value21)) + value22));
        store<F32>(arg1, 28, (value9 + ((value17 * value10) + (value20 * value18))));
        store<F32>(arg1, 24, (value8 + ((value15 * value10) + (value20 * value16))));
        value10 = value22 * 0.0f;
        store<F32>(arg1, 20, (value10 + ((value19 * value13) + (value14 * value21))));
        value9 = value9 * 0.0f;
        store<F32>(arg1, 16, (value9 + ((value17 * value13) + (value14 * value18))));
        value8 = value8 * 0.0f;
        store<F32>(arg1, 12, (value8 + ((value15 * value13) + (value14 * value16))));
        store<F32>(arg1, 8, (value10 + ((value19 * value11) + (value12 * value21))));
        store<F32>(arg1, 4, (value9 + ((value17 * value11) + (value12 * value18))));
        store<F32>(arg1, 0, (value8 + ((value15 * value11) + (value12 * value16))));
        goto done4;
    }
    switch ((value7 - 4u)) {
        case 0: goto done12;
        case 1: goto done10;
        case 2: goto done10;
        case 3: goto done10;
        case 4: goto done10;
        case 5: goto done10;
        case 6: goto done10;
        case 7: goto done10;
        case 8: goto done11;
        default: goto done10;
    }
done12:;
    if (comparebytes(value5, 385094u, 4u)) goto done3;
    buffers2000(load<U64>(arg4, 0), (arg2 + 16u));
    goto done4;
done11:;
    if (comparebytes(value5, 363597u, 12u)) goto done9;
    if (!load<U8>(arg2, 24)) {
        store<U8>(arg2, 24, 1u);
        store<U64>(arg2, 16, 4575657221408423936ull);
    }
    word1 = load<U32>(arg4, 0);
    store<F32>(arg2, 20, F32(values460(word1)));
    goto done4;
done10:;
    switch ((value7 - 6u)) {
        case 0: goto done15;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done3;
        case 8: goto done14;
        case 9: goto done7;
        case 10: goto done3;
        case 11: goto done6;
        default: goto done3;
    }
done15:;
    if (comparebytes(value5, 396853u, 6u)) goto done3;
    buffers2000(load<U64>(arg4, 0), (arg2 + 28u));
    goto done4;
done14:;
    if (!(comparebytes(value5, 363610u, 14u))) {
        if (!load<U8>(arg2, 36)) {
            store<U8>(arg2, 36, 1u);
            store<U64>(arg2, 28, 4575657221408423936ull);
        }
        word1 = load<U32>(arg4, 0);
        store<F32>(arg2, 32, F32(values460(word1)));
        goto done4;
    done9:;
        if (comparebytes(value5, 388407u, 12u)) goto done3;
        word1 = load<U32>(arg4, 0);
        store<F32>(arg2, 40, F32(values460(word1)));
        goto done4;
    }
    if (comparebytes(value5, 381314u, 14u)) goto done3;
    arg3 = load<U64>(arg4, 0);
    arg1 = U32(arg3);
    arg4 = U32((arg3 >> (32ull & 63)));
    switch ((arg4 - 4u)) {
        case 0: goto done20;
        case 1: goto done19;
        case 2: goto done18;
        default: goto done17;
    }
done20:;
    if (comparebytes(arg1, 369717u, 4u)) goto done17;
    store<U32>(arg2, 44, 0u);
    goto done4;
done19:;
    if (comparebytes(arg1, 398857u, 5u)) goto done17;
    value6 = 1u;
    store<U32>(arg2, 44, 1u);
    goto done3;
done18:;
    if (comparebytes(arg1, 394723u, 6u)) goto done17;
    store<U32>(arg2, 44, 2u);
    goto done4;
done17:;
    store<U32>(frame, 52, arg1);
    store<U32>(frame, 48, arg4);
    recordwriters381(376790u, (frame + 48u));
    goto done4;
done7:;
    if (comparebytes(value5, 383600u, 15u)) goto done3;
    arg3 = load<U64>(arg4, 0);
    arg1 = U32(arg3);
    arg4 = U32((arg3 >> (32ull & 63)));
    if (arg4 != 5u) {
        store<U32>(frame, 84, arg1);
        store<U32>(frame, 80, arg4);
        recordwriters381(376870u, (frame + 80u));
        goto done4;
    }
    if (!comparebytes(arg1, 385284u, 5u)) {
        store<U8>(arg2, 48, 2u);
        goto done4;
    }
    if (!comparebytes(arg1, 398857u, 5u)) {
        value6 = 1u;
        store<U8>(arg2, 48, 1u);
        goto done3;
    }
    if (!(!comparebytes(arg1, 378820u, 5u))) {
        store<U32>(frame, 68, arg1);
        store<U32>(frame, 64, 5u);
        recordwriters381(376870u, (frame + 64u));
        goto done4;
    }
    store<U8>(arg2, 48, 0u);
    goto done4;
done6:;
    if (comparebytes(value5, 370561u, 17u)) goto done3;
    word1 = load<U32>(arg4, 0);
    store<F32>(arg2, 52, F32(values460(word1)));
done4:;
    value6 = 1u;
done3:;
    clientmem::popframe(frame, 112);
    return value6;
done2:;
    store<U32>(frame, 4, arg4);
    store<U32>(frame, 0, (arg3 >> (32ull & 63)));
    browserhooks436(376349u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 880
U32 buffers880(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U32>((recordwriters367((arg1 + 24u), (arg2 + 24u))), 0u, 4428360u);
    store<U16>(arg1, 652, U32(load<U16>(arg2, 652)));
    word0 = indirect574((arg1 + 672u), (arg2 + 672u));
    word0 = indirect574((arg1 + 3256u), (arg2 + 3256u));
    store<U32>(arg1, 5848, load<U32>(arg2, 5848));
    store<U32>((recordwriters367((arg1 + 5856u), (arg2 + 5856u))), 0u, 4428252u);
    store<U16>(arg1, 6484, U32(load<U16>(arg2, 6484)));
    store<U64>((arg1 + 6504u), 0u, (load<U64>((arg2 + 6504u), 0u)));
    store<U64>((arg1 + 6496u), 0u, (load<U64>((arg2 + 6496u), 0u)));
    store<U64>(arg1, 6488, load<U64>(arg2, 6488));
    store<U8>((arg1 + 6528u), 0u, U32(load<U8>((arg2 + 6528u), 0u)));
    store<U64>((arg1 + 6520u), 0u, (load<U64>((arg2 + 6520u), 0u)));
    store<U64>(arg1, 6512, load<U64>(arg2, 6512));
    value2 = arg2 + 6540u;
    store<U32>((arg1 + 6540u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 6532, load<U64>(arg2, 6532));
    store<U64>(arg2, 6532, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 6544, load<U64>(arg2, 6544));
    store<U64>((arg1 + 6552u), 0u, (load<U64>((arg2 + 6552u), 0u)));
    store<U32>(arg1, 6564, load<U32>(arg2, 6564));
    word0 = copymemory((arg1 + 6568u), (arg2 + 6568u), 108u);
    store<U8>(arg1, 6680, U32(load<U8>(arg2, 6680)));
    store<U32>(arg1, 6696, load<U32>(arg2, 6696));
    store<U32>((recordwriters367((arg1 + 6704u), (arg2 + 6704u))), 0u, 4428252u);
    store<U16>(arg1, 7332, U32(load<U16>(arg2, 7332)));
    store<U32>((arg1 + 7339u), 0u, (load<U32>((arg2 + 7339u), 0u)));
    store<U32>(arg1, 7336, load<U32>(arg2, 7336));
    store<U8>((arg1 + 7364u), 0u, U32(load<U8>((arg2 + 7364u), 0u)));
    store<U64>((arg1 + 7356u), 0u, (load<U64>((arg2 + 7356u), 0u)));
    store<U64>(arg1, 7348, load<U64>(arg2, 7348));
    value2 = arg2 + 7376u;
    store<U32>((arg1 + 7376u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 7368, load<U64>(arg2, 7368));
    store<U64>(arg2, 7368, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>(arg1, 7380, load<U64>(arg2, 7380));
    store<U64>((arg1 + 7388u), 0u, (load<U64>((arg2 + 7388u), 0u)));
    store<U32>(arg1, 7404, load<U32>(arg2, 7404));
    word0 = copymemory((arg1 + 7408u), (arg2 + 7408u), 188u);
    store<U8>(arg1, 7600, U32(load<U8>(arg2, 7600)));
    store<U64>(arg1, 7616, load<U64>(arg2, 7616));
    store<U32>((recordwriters367((arg1 + 7624u), (arg2 + 7624u))), 0u, 4428360u);
    store<U16>(arg1, 8252, U32(load<U16>(arg2, 8252)));
    value2 = U32(load<U8>(arg2, 8260));
    store<U32>(arg1, 8272, 0u);
    store<U64>(arg1, 8264, 0ull);
    store<U8>(arg1, 8260, value2);
    store<U32>(arg1, 8264, load<U32>(arg2, 8264));
    store<U32>(arg1, 8268, load<U32>(arg2, 8268));
    store<U32>(arg1, 8272, load<U32>(arg2, 8272));
    store<U32>(arg2, 8272, 0u);
    store<U64>(arg2, 8264, 0ull);
    store<U32>(arg1, 8284, load<U32>(arg2, 8284));
    word0 = copymemory((arg1 + 8288u), (arg2 + 8288u), 188u);
    return arg1;
}

// 原函式 904
void buffers904(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0, value11 = 0, value12 = 0, wide1;
    value4 = load<U32>(arg2, 4);
    value5 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 12);
    value2 = 21502207u;
    word0 = arg1;
repeat5:;
    value9 = value2 & value7;
    value11 = load<U64>((value5 + value9), 0u);
    value12 = value11 & 9259542123273814144ull;
    value10 = (value12 ^ 9259542123273814144ull) & ((value11 ^ 7234017283807667300ull) - 72340172838076673ull);
    if (!U32(!value10)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + value9) & value7;
            value2 = value4 + (value3 << 5);
            word1 = load<U32>(value2, 4);
            value6 = load<U8>(value2, 11);
            word2 = value6;
            value6 = S32(S8(value6)) < 0;
            if ((value6 ? word1 : word2) == 2u) {
                word1 = load<U32>(value2, 0);
                if (!(comparebytes((value6 ? word1 : value2), 399539u, 2u))) goto done6;
            }
            value10 = (value10 - 1ull) & value10;
            wide1 = value10;
        } while (wide1 != 0ull);
    }
    if (!((value12 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
        value8 = value8 + 8u;
        value2 = value8 + value9;
        goto repeat5;
    done6:;
        if (value3 != 4294967295u) goto done3;
    }
    value3 = claimtextvalueslot(arg2, 2752282596u);
    value2 = load<U32>(arg2, 4) + (value3 << 5);
    store<U32>(value2, 16, 0u);
    store<U8>(value2, 2, 0u);
    store<U16>(value2, 0, 25705u);
    store<U8>(value2, 11, 2u);
    store<U8>((value3 + load<U32>(arg2, 0)), 0u, 100u);
    word1 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 12);
    store<U8>((word1 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, 100u);
    value5 = value3 + load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    word1 = 1u;
    goto done2;
done3:;
    value5 = value3 + value5;
    word1 = 0u;
done2:;
    store<U8>(word0, 8, word1);
    store<U32>(arg1, 0, value5);
    store<U32>(arg1, 4, (value4 + (value3 << 5)));
}

// 原函式 944
void buffers944(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    frame = clientmem::pushframe(160);
    if (load<U8>(arg2, 832)) goto done2;
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    value7 = load<F32>(arg3, 12);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value7 + -4.0f), 0.0f)));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value6 + -4.0f), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value5 + -4.0f), 0.0f)));
    store<F32>(frame, 32, (__builtin_wasm_max_f32((value4 + -4.0f), 0.0f)));
    store<U32>(frame, 28, 4294967295u);
    arg3 = frame + 48u;
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters943((frame + 152u), (arg2 + 672u));
    word0 = copymemory((arg2 + 728u), arg3, 104u);
    if (load<U8>(arg2, 832)) goto done2;
    store<U8>(arg2, 832, 1u);
done2:;
    value4 = load<F32>(arg2, 732);
    value5 = load<F32>(arg2, 736);
    value6 = load<F32>(arg2, 740);
    value7 = load<F32>(arg2, 744);
    value8 = load<F32>(arg2, 748);
    store<F32>(arg1, 0, (load<F32>(arg2, 728) + 4.0f));
    store<F32>(arg1, 20, (value8 + 4.0f));
    store<F32>(arg1, 16, (value7 + 4.0f));
    store<F32>(arg1, 12, (value6 + 4.0f));
    store<F32>(arg1, 8, (value5 + 4.0f));
    store<F32>(arg1, 4, (value4 + 4.0f));
    clientmem::popframe(frame, 160);
}

// 原函式 950
void buffers950(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, word0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    frame = clientmem::pushframe(304);
    if (load<U8>(arg2, 104)) goto done2;
    value5 = load<F32>(arg4, 0);
    value6 = load<F32>(arg4, 4);
    value7 = load<F32>(arg4, 8);
    value13 = load<F32>(arg4, 12);
    store<F32>(frame, 44, value13);
    store<F32>(frame, 40, value7);
    store<F32>(frame, 36, value6);
    store<F32>(frame, 32, value5);
    if (load<U8>(arg3, 872)) goto done3;
    store<U64>(frame, 168, 0ull);
    store<U64>(frame, 160, 0ull);
    store<U64>(frame, 152, 0ull);
    store<F32>(frame, 148, value13);
    store<F32>(frame, 144, value7);
    store<F32>(frame, 140, value6);
    store<F32>(frame, 136, value5);
    store<U32>(frame, 132, 4294967295u);
    arg4 = frame + 152u;
    store<U32>(frame, 124, arg4);
    store<U32>(frame, 120, (frame + 136u));
    store<U32>(frame, 116, arg4);
    store<U32>(frame, 112, (frame + 132u));
    store<U32>(frame, 296, (frame + 112u));
    recordwriters542((frame + 296u), (arg3 + 668u));
    word0 = copymemory((arg3 + 728u), arg4, 144u);
    if (load<U8>(arg3, 872)) goto done3;
    store<U8>(arg3, 872, 1u);
done3:;
    value8 = load<F32>(arg3, 728);
    value9 = load<F32>(arg3, 732);
    value10 = load<F32>(arg3, 736);
    value14 = load<F32>(arg3, 740);
    value11 = load<F32>(arg3, 744);
    value12 = load<F32>(arg3, 748);
    store<U64>(frame, 104, 4692750811720056832ull);
    store<U64>(frame, 96, 4692750811720056832ull);
    store<U64>(frame, 88, 4692750811720056832ull);
    store<F32>(frame, 80, value7);
    store<F32>(frame, 72, value5);
    store<F32>(frame, 68, value12);
    store<F32>((frame + 64u), 0u, value11);
    store<F32>(frame, 60, value14);
    store<F32>(frame, 56, value10);
    store<F32>(frame, 52, value9);
    store<F32>(frame, 48, value8);
    store<F32>(frame, 84, (__builtin_wasm_max_f32((value13 - value12), 0.0f)));
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value6 - value9), 0.0f)));
    store<F32>(frame, 24, (U32(value11 > 0.0f) ? value11 : 0.0f));
    store<F32>(frame, 8, (U32(value8 > 0.0f) ? value8 : 0.0f));
    store<F32>(frame, 16, (U32(value10 > 0.0f) ? value10 : 0.0f));
    store<F32>(frame, 28, ((value12 + 0.0f) + 10.0f));
    store<F32>(frame, 12, ((value9 + 0.0f) + 10.0f));
    store<F32>(frame, 20, ((value14 + 0.0f) + 10.0f));
    arg3 = copymemory(arg2, (frame + 8u), 104u);
    if (load<U8>(arg3, 104)) goto done2;
    store<U8>(arg3, 104, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    clientmem::popframe(frame, 304);
}

// 原函式 952
void buffers952() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    word0 = fillmemory(5709020u, 0u, 340u);
    if (!load<U8>(5582816u, 0)) {
        store<U8>(5582800u, 0, 1u);
        store<U32>(5582804u, 0, 5989544u);
        value0 = load<U32>(5989552u, 0);
        store<U32>(5582808u, 0, value0);
        store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
        store<U32>(5582812u, 0, 0u);
        if (!load<U32>(5989548u, 0)) {
            store<U32>(5989548u, 0, 5582804u);
        }
        if (value0) {
            store<U32>(value0, 8, 5582804u);
        }
        store<U32>(5989552u, 0, 5582804u);
        store<U8>(5582816u, 0, 1u);
    }
    if (!load<U8>(5582903u, 0)) {
        store<U8>(5582817u, 0, 0u);
        store<U8>(5582903u, 0, 1u);
    }
    value0 = 0u;
    if (load<U8>(5582800u, 0)) {
        store<U8>(5582800u, 0, 0u);
        value1 = 1u;
        do {
            store<U8>((value0 + 5582818u), 0u, value1);
            store<U8>((value0 + 5582819u), 0u, (value1 + 1u));
            store<U8>((value0 + 5582820u), 0u, (value1 + 2u));
            store<U8>((value0 + 5582821u), 0u, (value1 + 3u));
            store<U8>((value0 + 5582822u), 0u, (value1 + 4u));
            store<U8>((value0 + 5582823u), 0u, (value1 + 5u));
            store<U8>((value0 + 5582824u), 0u, (value1 + 6u));
            value1 = value1 + 7u;
            value0 = value0 + 7u;
            word0 = value0;
        } while (word0 != 84u);
        store<U8>(5582817u, 0, 84u);
        recordwriters1035(5582818u, 5582902u, 12u);
    }
    value0 = 0u;
    value1 = load<U8>(5582817u, 0);
    word0 = value1;
    if (!word0) goto done8;
    if ((value1 - 1u) >= 3u) {
        value3 = value1 & 252u;
        do {
            store<U32>(((U32(load<U8>((value0 + 5582818u), 0u)) << 2) + 5709020u), 0u, value0);
            value2 = value0 | 1u;
            store<U32>(((U32(load<U8>((value2 + 5582818u), 0u)) << 2) + 5709020u), 0u, value2);
            value2 = value0 | 2u;
            store<U32>(((U32(load<U8>((value2 + 5582818u), 0u)) << 2) + 5709020u), 0u, value2);
            value2 = value0 | 3u;
            store<U32>(((U32(load<U8>((value2 + 5582818u), 0u)) << 2) + 5709020u), 0u, value2);
            value0 = value0 + 4u;
            word0 = value0;
        } while (word0 != value3);
    }
    value3 = value1 & 3u;
    if (!value3) goto done8;
    value1 = 0u;
    do {
        store<U32>(((U32(load<U8>((value0 + 5582818u), 0u)) << 2) + 5709020u), 0u, value0);
        ++value0;
        ++value1;
        word0 = value1;
    } while (word0 != value3);
done8:;
}

// 原函式 992
void buffers992(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 4);
    value6 = load<U32>(arg2, 12);
    value4 = load<U32>(arg2, 8);
    arg2 = 0u;
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    value5 = value5 + (value6 ? (value4 ^ 4294967295u) : (0u - value4));
    word0 = value5;
    if (!word0) goto done2;
    value6 = U32((value4 + value7) + U32(value6 != 0u));
repeat3:;
    value4 = arg2;
    store<U8>((value4 + (frame + 13u)), 0u, U32(load<U8>(value6, 0)));
    ++value6;
    --value5;
    ++arg2;
    word0 = arg2;
    if (word0 != 3u) {
        if (value5) goto repeat3;
        if (!arg2) goto done2;
        value5 = 0u;
        word0 = fillmemory(((frame + 13u) + arg2), 0u, (2u - value4));
        value4 = load<U8>(frame, 13);
        store<U8>(frame, 9, (value4 >> 2));
        value6 = load<U8>(frame, 15);
        store<U8>(frame, 12, (value6 & 63u));
        word1 = (value4 << 4) & 48u;
        value4 = load<U8>(frame, 14);
        store<U8>(frame, 10, (word1 | (value4 >> 4)));
        store<U8>(frame, 11, (((value4 << 2) & 60u) | (value6 >> 6)));
        do {
            word1 = U32(load<U8>(((frame + 9u) + value5), 0u)) + 4431936u;
            appendtextbyte(arg1, U32(load<S8>(word1, 0)));
            value4 = U32(arg2 != value5);
            ++value5;
        } while (value4);
        if (!arg3) goto done2;
        do {
            appendtextbyte(arg1, 61u);
            ++arg2;
            word0 = arg2;
        } while (word0 != 3u);
        goto done2;
    }
    arg2 = U32(load<U8>(frame, 15));
    value4 = U32(load<U8>(frame, 14));
    value7 = load<U8>(frame, 13);
    appendtextbyte(arg1, U32(load<S8>(((value7 >> 2) + 4431936u), 0u)));
    appendtextbyte(arg1, U32(load<S8>(((((value7 << 4) & 48u) | (value4 >> 4)) + 4431936u), 0u)));
    appendtextbyte(arg1, U32(load<S8>(((((value4 << 2) & 60u) | (arg2 >> 6)) + 4431936u), 0u)));
    appendtextbyte(arg1, U32(load<S8>(((arg2 & 63u) + 4431936u), 0u)));
    arg2 = 0u;
    if (value5) goto repeat3;
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1041
void buffers1041(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    frame = clientmem::pushframe(160);
    value4 = arg2 + 1040u;
    if (load<U8>(arg2, 1184)) goto done2;
    value5 = load<F32>(arg3, 12);
    value9 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    value10 = load<F32>(arg3, 0);
    if (load<U8>(arg2, 208)) goto done3;
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<F32>(frame, 156, value5);
    store<F32>(frame, 152, value9);
    store<F32>(frame, 148, value6);
    store<F32>(frame, 144, value10);
    store<U32>(frame, 28, 4294967295u);
    arg3 = frame + 32u;
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 144u));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 136, (frame + 8u));
    recordwriters1470((frame + 136u), arg2, (arg2 + 48u));
    word0 = copymemory((arg2 + 104u), arg3, 104u);
    if (load<U8>(arg2, 208)) goto done3;
    store<U8>(arg2, 208, 1u);
done3:;
    value11 = load<F32>(arg2, 108);
    value19 = load<F32>(arg2, 112);
    value12 = load<F32>(arg2, 116);
    value13 = load<F32>(arg2, 124);
    value14 = load<F32>(arg2, 104);
    value15 = load<F32>(arg2, 120);
    store<F32>(frame, 156, (__builtin_wasm_max_f32((value5 + -10.0f), 0.0f)));
    store<F32>(frame, 148, (__builtin_wasm_max_f32((value6 + -10.0f), 0.0f)));
    maximum = __builtin_wasm_max_f32((value9 - value15), 0.0f);
    maximum2 = __builtin_wasm_max_f32((maximum + -10.0f), 0.0f);
    store<F32>(frame, 152, (__builtin_wasm_max_f32((maximum2 + -10.0f), 0.0f)));
    maximum3 = __builtin_wasm_max_f32((value10 - value14), 0.0f);
    maximum4 = __builtin_wasm_max_f32((maximum3 + -10.0f), 0.0f);
    store<F32>(frame, 144, (__builtin_wasm_max_f32((maximum4 + -10.0f), 0.0f)));
    recordwriters1471((frame + 32u), (arg2 + 860u), (frame + 144u));
    value16 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value17 = load<F32>(frame, 40);
    value8 = load<F32>(frame, 44);
    value18 = load<F32>(frame, 48);
    value20 = load<F32>(frame, 52) + 10.0f;
    store<F32>(arg2, 1180, value20);
    value18 = value18 + 10.0f;
    store<F32>(arg2, 1176, value18);
    value8 = value8 + 10.0f;
    store<F32>(arg2, 1172, value8);
    value17 = value17 + 10.0f;
    store<F32>(arg2, 1168, value17);
    value7 = value7 + 10.0f;
    store<F32>(arg2, 1164, value7);
    value16 = value16 + 10.0f;
    store<F32>(arg2, 1160, value16);
    store<F32>(arg2, 1156, value5);
    store<F32>(arg2, 1152, maximum2);
    store<F32>(arg2, 1148, value6);
    store<F32>(arg2, 1144, maximum4);
    store<U64>(arg2, 1136, 1092616192ull);
    store<U64>(arg2, 1128, 1092616192ull);
    store<U64>(arg2, 1120, 1092616192ull);
    store<F32>(arg2, 1116, value5);
    store<F32>(arg2, 1112, maximum);
    store<F32>(arg2, 1108, value6);
    store<F32>(arg2, 1104, maximum3);
    store<F32>(arg2, 1100, value13);
    store<F32>(arg2, 1096, value15);
    store<F32>(arg2, 1092, value12);
    store<F32>(arg2, 1088, value19);
    store<F32>(arg2, 1084, value11);
    store<F32>(arg2, 1080, value14);
    store<F32>(arg2, 1076, value5);
    store<F32>(arg2, 1072, value9);
    store<F32>(arg2, 1068, value6);
    store<F32>(arg2, 1064, value10);
    store<F32>(arg2, 1056, (((value15 + 0.0f) + 10.0f) + value18));
    store<F32>(arg2, 1048, (((value19 + 0.0f) + 10.0f) + value17));
    store<F32>(arg2, 1040, (((value14 + 0.0f) + 10.0f) + value16));
    value5 = U32(value13 > 0.0f) ? value13 : 0.0f;
    store<F32>(arg2, 1060, (U32(value5 < value20) ? value20 : value5));
    value5 = U32(value12 > 0.0f) ? value12 : 0.0f;
    store<F32>(arg2, 1052, (U32(value5 < value8) ? value8 : value5));
    value5 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(arg2, 1044, (U32(value5 < value7) ? value7 : value5));
    if (load<U8>(arg2, 1184)) goto done2;
    store<U8>(arg2, 1184, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 160);
}

// 原函式 1151
void buffers1151(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0, word1, word2;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 magnitude;
    F32 magnitude2;
    F32 value13 = 0, value14 = 0, real1;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F64 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F64 value27 = 0, value28 = 0, decimal1, decimal0;
    U64 value29 = 0, value30 = 0;
    frame = clientmem::pushframe(640);
    store<F64>(arg4, 0, F64(load<F32>(arg2, 8)));
    store<F64>(arg4, 8, F64(load<F32>(arg2, 12)));
    value5 = load<U32>(arg1, 196);
    value6 = arg4 + ((value5 - ((value5 + 1u) >> 2)) << 4);
    store<F64>(value6, 0, F64(load<F32>(arg3, 8)));
    store<F64>(value6, 8, F64(load<F32>(arg3, 12)));
    if (value5 == 1u) goto done2;
    value18 = load<F64>(arg2, 0);
    decimal0 = value18;
    value19 = load<F64>(arg3, 0);
    if (U32(decimal0 != 0.0) & U32(value19 != 0.0)) goto done3;
    if (U32(value18 != 1.0) & U32(value19 != 1.0)) goto done3;
    switch ((value5 - 2u)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done4;
    }
done6:;
    arg1 = load<U32>(arg1, 164);
    store<F64>(arg4, 16, F64(load<F32>(arg1, 8)));
    store<F64>(arg4, 24, F64(load<F32>(arg1, 12)));
    goto done2;
done5:;
    arg2 = load<U32>(arg1, 164);
    store<F64>(arg4, 16, F64(load<F32>(arg2, 8)));
    store<F64>(arg4, 24, F64(load<F32>(arg2, 12)));
    store<F32>(arg4, 48, load<F32>(arg1, 184));
    goto done2;
done4:;
    arg1 = load<U32>(arg1, 164);
    if (value18 == 0.0) {
        store<F64>(arg4, 16, F64(load<F32>(arg1, 8)));
        store<F64>(arg4, 24, F64(load<F32>(arg1, 12)));
        store<F64>(arg4, 32, F64(load<F32>(arg1, 16)));
        store<F64>(arg4, 40, F64(load<F32>(arg1, 20)));
        goto done2;
    }
    store<F64>(arg4, 16, F64(load<F32>(arg1, 16)));
    store<F64>(arg4, 24, F64(load<F32>(arg1, 20)));
    store<F64>(arg4, 32, F64(load<F32>(arg1, 8)));
    store<F64>(arg4, 40, F64(load<F32>(arg1, 12)));
    goto done2;
done3:;
    switch ((value5 - 2u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done10;
    }
done12:;
    arg1 = load<U32>(arg1, 164);
    value9 = load<F32>(arg1, 0);
    value27 = F64(value9);
    store<F64>(frame, 0, value27);
    value10 = load<F32>(arg1, 4);
    value20 = F64(value10);
    store<F64>(frame, 8, value20);
    value7 = load<F32>(arg1, 8);
    store<F64>(frame, 16, F64(value7));
    value8 = load<F32>(arg1, 12);
    store<F64>(frame, 24, F64(value8));
    value11 = load<F32>(arg1, 16);
    value28 = F64(value11);
    store<F64>(frame, 32, value28);
    value12 = load<F32>(arg1, 20);
    value22 = F64(value12);
    store<F64>(frame, 40, value22);
    recordwriters1845((frame + 48u), frame, value18, value19);
    store<U64>(frame, 616, load<U64>(arg4, 8));
    store<U64>(frame, 608, load<U64>(arg4, 0));
    value15 = load<F64>(arg4, 8);
    value17 = load<F64>(arg4, 0);
    store<U64>(frame, 632, load<U64>(frame, 72));
    decimal1 = value15 - load<F64>(frame, 56);
    value21 = decimal1 + load<F64>(frame, 632);
    store<F64>(frame, 632, value21);
    store<U64>(frame, 624, load<U64>(frame, 64));
    decimal1 = value17 - load<F64>(frame, 48);
    value16 = decimal1 + load<F64>(frame, 624);
    store<F64>(frame, 624, value16);
    store<U64>(frame, 584, load<U64>(arg4, 40));
    store<U64>(frame, 576, load<U64>(arg4, 32));
    value23 = load<F64>(arg4, 40);
    value24 = load<F64>(arg4, 32);
    value25 = load<F64>(frame, 88);
    value26 = load<F64>(frame, 80);
    store<U64>(frame, 600, load<U64>(frame, 72));
    value25 = (value23 - value25) + load<F64>(frame, 600);
    store<F64>(frame, 600, value25);
    store<U64>(frame, 592, load<U64>(frame, 64));
    value26 = (value24 - value26) + load<F64>(frame, 592);
    store<F64>(frame, 592, value26);
    store<U16>(frame, 564, 0u);
    store<U8>(frame, 569, 0u);
    arg1 = frame + 112u;
    word0 = fillmemory(arg1, 0u, 448u);
    store<U8>(frame, 566, 0u);
    store<U16>(frame, 567, 256u);
    store<U32>(frame, 560, 0u);
    recordwriters1379(arg1, (frame + 608u), (frame + 576u));
    if (U32(load<U8>(frame, 566)) != 1u) goto done9;
    if (!U32(load<F64>(frame, 352) >= 0.0)) goto done9;
    if (!U32(load<F64>(frame, 456) >= 0.0)) goto done9;
    value21 = load<F64>(frame, 120);
    value16 = load<F64>(frame, 112);
    if (!U32(U32(value18 != 0.0) & U32(value19 != 0.0))) {
        value16 = U32(value7 == value9) ? value27 : value16;
        if (value8 == value10) goto done13;
    }
    value20 = value21;
done13:;
    if (!U32(U32(value18 != 1.0) & U32(value19 != 1.0))) {
        value16 = U32(value7 == value11) ? value28 : value16;
        if (value8 == value12) goto done15;
    }
    value22 = value20;
done15:;
    value8 = F32(value16);
    magnitude = __builtin_fabsf(value8);
    value7 = F32(value17);
    word0 = U32(magnitude <= 1.1920928955078125e-07f) & U32(__builtin_fabsf(value7) <= 1.1920928955078125e-07f);
    if (word0) goto done17;
    arg1 = __builtin_bit_cast(U32, value8);
    arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    arg2 = arg1 + 2u;
    arg3 = __builtin_bit_cast(U32, value7);
    arg3 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
    if (U32(S32((arg3 + 2u)) > S32(arg1)) & U32(S32(arg2) > S32(arg3))) goto done17;
    value7 = F32(value24);
    if (!U32(magnitude <= 1.1920928955078125e-07f)) goto done18;
    if (!U32(__builtin_fabsf(value7) <= 1.1920928955078125e-07f)) goto done18;
    value17 = value24;
    goto done17;
done18:;
    word2 = arg2;
    arg2 = __builtin_bit_cast(U32, value7);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    value17 = U32(S32(arg1) < S32((arg2 + 2u))) ? (U32(S32(word2) > S32(arg2)) ? value24 : value16) : value16;
done17:;
    value8 = F32(value22);
    magnitude2 = __builtin_fabsf(value8);
    value7 = F32(value15);
    word0 = U32(magnitude2 <= 1.1920928955078125e-07f) & U32(__builtin_fabsf(value7) <= 1.1920928955078125e-07f);
    if (word0) goto done8;
    arg1 = __builtin_bit_cast(U32, value8);
    arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    arg2 = arg1 + 2u;
    arg3 = __builtin_bit_cast(U32, value7);
    arg3 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
    if (U32(S32((arg3 + 2u)) > S32(arg1)) & U32(S32(arg2) > S32(arg3))) goto done8;
    value7 = F32(value23);
    if (!U32(magnitude2 <= 1.1920928955078125e-07f)) goto done19;
    if (!U32(__builtin_fabsf(value7) <= 1.1920928955078125e-07f)) goto done19;
    value15 = value23;
    goto done8;
done19:;
    word2 = arg2;
    arg2 = __builtin_bit_cast(U32, value7);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    value15 = U32(S32(arg1) < S32((arg2 + 2u))) ? (U32(S32(word2) > S32(arg2)) ? value23 : value22) : value22;
    goto done8;
done11:;
    value7 = load<F32>(arg1, 184);
    arg1 = load<U32>(arg1, 164);
    store<F64>(frame, 48, F64(load<F32>(arg1, 0)));
    store<F64>(frame, 56, F64(load<F32>(arg1, 4)));
    store<F64>(frame, 64, F64(load<F32>(arg1, 8)));
    store<F64>(frame, 72, F64(load<F32>(arg1, 12)));
    store<F64>(frame, 80, F64(load<F32>(arg1, 16)));
    store<F64>(frame, 88, F64(load<F32>(arg1, 20)));
    store<F32>(frame, 96, value7);
    recordwriters1844((frame + 112u), (frame + 48u), value18, value19);
    store<F32>(arg4, 48, load<F32>(frame, 160));
    value29 = load<U64>(frame, 136);
    store<U64>(frame, 8, value29);
    value30 = load<U64>(frame, 128);
    store<U64>(frame, 0, value30);
    store<U64>(arg4, 24, value29);
    store<U64>(arg4, 16, value30);
    goto done2;
done10:;
    arg1 = load<U32>(arg1, 164);
    value7 = load<F32>(arg1, 0);
    value17 = F64(value7);
    store<F64>(frame, 48, value17);
    value8 = load<F32>(arg1, 4);
    value22 = F64(value8);
    store<F64>(frame, 56, value22);
    value9 = load<F32>(arg1, 8);
    store<F64>(frame, 64, F64(value9));
    value10 = load<F32>(arg1, 12);
    store<F64>(frame, 72, F64(value10));
    value11 = load<F32>(arg1, 16);
    store<F64>(frame, 80, F64(value11));
    value12 = load<F32>(arg1, 20);
    store<F64>(frame, 88, F64(value12));
    value13 = load<F32>(arg1, 24);
    value23 = F64(value13);
    store<F64>(frame, 96, value23);
    value14 = load<F32>(arg1, 28);
    value24 = F64(value14);
    store<F64>(frame, 104, value24);
    recordwriters1359((frame + 112u), (frame + 48u), value18, value19);
    value15 = load<F64>(frame, 128);
    value21 = load<F64>(frame, 112);
    value20 = load<F64>(arg4, 8);
    decimal1 = value20 - load<F64>(frame, 120);
    store<F64>(arg4, 24, (decimal1 + load<F64>(frame, 136)));
    store<F64>(arg4, 16, (value15 + (load<F64>(arg4, 0) - value21)));
    value21 = load<F64>(frame, 152);
    value16 = load<F64>(frame, 168);
    value15 = load<F64>(arg4, 48);
    decimal1 = value15 - load<F64>(frame, 160);
    store<F64>(arg4, 32, (decimal1 + load<F64>(frame, 144)));
    store<F64>(arg4, 40, (value21 + (load<F64>(arg4, 56) - value16)));
    arg1 = arg4 + 32u;
    arg2 = arg4 + 16u;
    arg3 = value18 == 0.0;
    if (U32(!arg3) & U32(value19 != 0.0)) goto done20;
    arg3 = arg3 ? arg2 : arg1;
    if (value7 == value9) {
        store<F64>(arg3, 0, value17);
    }
    if (value8 != value10) goto done20;
    store<F64>(arg3, 8, value22);
done20:;
    arg3 = value18 == 1.0;
    if (U32(!arg3) & U32(value19 != 1.0)) goto done22;
    arg3 = arg3 ? arg2 : arg1;
    if (value11 == value13) {
        store<F64>(arg3, 0, value23);
    }
    if (value12 != value14) goto done22;
    store<F64>(arg3, 8, value24);
done22:;
    value8 = F32(load<F64>(arg4, 16));
    word0 = __builtin_fabsf(value8) <= 1.1920928955078125e-07f;
    value17 = load<F64>(arg4, 0);
    value7 = F32(value17);
    real1 = value7;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        arg3 = __builtin_bit_cast(U32, value8);
        value5 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
        word0 = value5;
        arg3 = __builtin_bit_cast(U32, value7);
        arg3 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
        if (S32(word0) >= S32((arg3 + 2u))) goto done24;
        if (S32(arg3) >= S32((value5 + 2u))) goto done24;
    }
    store<F64>(arg2, 0, value17);
done24:;
    value8 = F32(load<F64>(arg4, 24));
    word0 = __builtin_fabsf(value8) <= 1.1920928955078125e-07f;
    value7 = F32(value20);
    real1 = value7;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        arg2 = __builtin_bit_cast(U32, value8);
        arg3 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        word0 = arg3;
        arg2 = __builtin_bit_cast(U32, value7);
        arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        word1 = arg2;
        if (S32(word0) >= S32((word1 + 2u))) goto done26;
        if (S32(arg2) >= S32((arg3 + 2u))) goto done26;
    }
    store<F64>(arg4, 24, value20);
done26:;
    value8 = F32(load<F64>(arg1, 0));
    word0 = __builtin_fabsf(value8) <= 1.1920928955078125e-07f;
    value7 = F32(value15);
    real1 = value7;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        arg2 = __builtin_bit_cast(U32, value8);
        arg3 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        word0 = arg3;
        arg2 = __builtin_bit_cast(U32, value7);
        arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        word1 = arg2;
        if (S32(word0) >= S32((word1 + 2u))) goto done28;
        if (S32(arg2) >= S32((arg3 + 2u))) goto done28;
    }
    store<F64>(arg1, 0, value15);
done28:;
    value8 = F32(load<F64>(arg4, 40));
    word0 = __builtin_fabsf(value8) <= 1.1920928955078125e-07f;
    value20 = load<F64>(arg4, 56);
    value7 = F32(value20);
    real1 = value7;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        arg1 = __builtin_bit_cast(U32, value8);
        arg2 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        word0 = arg2;
        arg1 = __builtin_bit_cast(U32, value7);
        arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        word1 = arg1;
        if (S32(word0) >= S32((word1 + 2u))) goto done2;
        if (S32(arg1) >= S32((arg2 + 2u))) goto done2;
    }
    store<F64>(arg4, 40, value20);
    goto done2;
done9:;
    value15 = (value21 + value25) * 0.5;
    value17 = (value16 + value26) * 0.5;
done8:;
    store<F64>(arg4, 24, value15);
    store<F64>(arg4, 16, value17);
done2:;
    clientmem::popframe(frame, 640);
}

// 原函式 1182
void buffers1182(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0;
    frame = clientmem::pushframe(848);
    store<U32>(frame, 16, load<U32>(arg2, 8));
    value3 = recordwriters367((frame + 24u), (arg2 + 16u));
    store<U32>(value3, 0, 4428252u);
    store<U16>(frame, 652, U32(load<U16>(arg2, 644)));
    store<U64>(frame, 672, load<U64>(arg2, 664));
    store<U64>(frame, 664, load<U64>(arg2, 656));
    store<U64>(frame, 656, load<U64>(arg2, 648));
    store<U8>(frame, 696, U32(load<U8>(arg2, 688)));
    store<U64>(frame, 688, load<U64>(arg2, 680));
    store<U64>(frame, 680, load<U64>(arg2, 672));
    store<U32>(frame, 708, load<U32>(arg2, 700));
    store<U64>(frame, 700, load<U64>(arg2, 692));
    store<U64>(arg2, 692, 0ull);
    store<U32>(arg2, 700, 0u);
    store<U64>(frame, 712, load<U64>(arg2, 704));
    store<U64>(frame, 720, load<U64>(arg2, 712));
    store<U32>(frame, 732, load<U32>(arg2, 724));
    arg2 = copymemory((frame + 736u), (arg2 + 728u), 108u);
    store<U32>(arg1, 1, 1291845632u);
    store<U32>(arg1, 16, load<U32>(frame, 16));
    store<U32>((recordwriters367((arg1 + 24u), value3)), 0u, 4428252u);
    store<U16>(arg1, 652, U32(load<U16>(frame, 652)));
    store<U64>(arg1, 672, load<U64>(frame, 672));
    store<U64>(arg1, 664, load<U64>(frame, 664));
    store<U64>(arg1, 656, load<U64>(frame, 656));
    store<U8>(arg1, 696, U32(load<U8>(frame, 696)));
    store<U64>(arg1, 688, load<U64>(frame, 688));
    store<U64>(arg1, 680, load<U64>(frame, 680));
    store<U32>(arg1, 708, load<U32>(frame, 708));
    store<U64>(arg1, 700, load<U64>(frame, 700));
    store<U64>(frame, 700, 0ull);
    store<U32>(frame, 708, 0u);
    store<U64>(arg1, 712, load<U64>(frame, 712));
    store<U64>(arg1, 720, load<U64>(frame, 720));
    store<U32>(arg1, 732, load<U32>(frame, 732));
    word0 = copymemory((arg1 + 736u), arg2, 108u);
    word0 = owners370(value3);
    clientmem::popframe(frame, 848);
}

// 原函式 1198
void buffers1198(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 real1;
    frame = clientmem::pushframe(144);
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(arg1, 4) + (value2 * 40u);
    value4 = load<U32>(arg1, 8);
    store<U64>(value2, 32, load<U64>(value4, 8));
    store<U64>(value2, 24, load<U64>(value4, 0));
    if (load<U8>(arg2, 124)) goto done2;
    value2 = load<U32>(arg1, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(value2, 8));
    store<U64>(frame, 24, load<U64>(value2, 0));
    store<U32>(frame, 20, 4294967295u);
    value2 = frame + 40u;
    store<U32>(frame, 12, value2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value2);
    store<U32>(frame, 0, (frame + 20u));
    recordwriters2118(frame);
    word0 = copymemory((arg2 + 20u), value2, 104u);
    if (load<U8>(arg2, 124)) goto done2;
    store<U8>(arg2, 124, 1u);
done2:;
    value5 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 24);
    value8 = load<F32>(arg2, 28);
    value6 = load<F32>(arg2, 32);
    value9 = load<F32>(arg2, 36);
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    value10 = load<F32>(arg2, 40);
    store<F32>(value2, 60, value10);
    store<F32>(value2, 56, value9);
    store<F32>(value2, 52, value6);
    store<F32>(value2, 48, value8);
    store<F32>(value2, 44, value7);
    store<F32>(value2, 40, value5);
    arg2 = load<U32>(arg1, 12);
    store<F32>(arg2, 4, (value7 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value10 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value6 + load<F32>(arg2, 12)));
    value6 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value5 > value6) ? value5 : value6));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value5 < value9) ? value9 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value5 < value8) ? value8 : value5));
    arg1 = load<U32>(arg1, 8);
    real1 = load<F32>(arg1, 4) - value7;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value10;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 144);
}

// 原函式 1209
U32 buffers1209(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    store<U8>(arg1, 20, U32(load<U8>(arg2, 20)));
    store<U64>(arg1, 12, load<U64>(arg2, 12));
    store<U64>(arg1, 4, load<U64>(arg2, 4));
    store<U32>(arg1, 32, load<U32>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg2, 24, 0ull);
    store<U32>(arg2, 32, 0u);
    store<U64>(arg1, 44, load<U64>(arg2, 44));
    store<U64>(arg1, 36, load<U64>(arg2, 36));
    store<U32>(arg1, 56, load<U32>(arg2, 56));
    store<U32>(arg1, 60, load<U32>(arg2, 60));
    word0 = copymemory((arg1 + 64u), (arg2 + 64u), 76u);
    store<U8>(arg1, 144, U32(load<U8>(arg2, 144)));
    store<U8>(arg1, 176, U32(load<U8>(arg2, 176)));
    store<U64>(arg1, 168, load<U64>(arg2, 168));
    store<U64>(arg1, 160, load<U64>(arg2, 160));
    store<U32>(arg1, 188, load<U32>(arg2, 188));
    store<U64>(arg1, 180, load<U64>(arg2, 180));
    store<U32>(arg2, 188, 0u);
    store<U64>(arg2, 180, 0ull);
    store<U64>(arg1, 200, load<U64>(arg2, 200));
    store<U64>(arg1, 192, load<U64>(arg2, 192));
    store<U8>(arg1, 208, U32(load<U8>(arg2, 208)));
    store<U8>(arg1, 228, U32(load<U8>(arg2, 228)));
    store<U64>(arg1, 220, load<U64>(arg2, 220));
    store<U64>(arg1, 212, load<U64>(arg2, 212));
    store<U32>(arg1, 240, load<U32>(arg2, 240));
    store<U64>(arg1, 232, load<U64>(arg2, 232));
    store<U64>(arg2, 232, 0ull);
    store<U32>(arg2, 240, 0u);
    store<U64>(arg1, 252, load<U64>(arg2, 252));
    store<U64>(arg1, 244, load<U64>(arg2, 244));
    store<U8>(arg1, 276, U32(load<U8>(arg2, 276)));
    store<U64>(arg1, 268, load<U64>(arg2, 268));
    store<U64>(arg1, 260, load<U64>(arg2, 260));
    store<U64>(arg1, 280, load<U64>(arg2, 280));
    store<U32>(arg1, 288, load<U32>(arg2, 288));
    store<U64>(arg2, 280, 0ull);
    store<U32>(arg2, 288, 0u);
    store<U64>(arg1, 300, load<U64>(arg2, 300));
    store<U64>(arg1, 292, load<U64>(arg2, 292));
    store<U8>(arg1, 308, U32(load<U8>(arg2, 308)));
    store<U32>(arg1, 320, load<U32>(arg2, 320));
    store<U32>((recordwriters367((arg1 + 328u), (arg2 + 328u))), 0u, 4428252u);
    store<U16>(arg1, 956, U32(load<U16>(arg2, 956)));
    store<U32>(arg1, 963, load<U32>(arg2, 963));
    store<U32>(arg1, 960, load<U32>(arg2, 960));
    store<U8>(arg1, 988, U32(load<U8>(arg2, 988)));
    store<U64>(arg1, 980, load<U64>(arg2, 980));
    store<U64>(arg1, 972, load<U64>(arg2, 972));
    store<U32>(arg1, 1000, load<U32>(arg2, 1000));
    store<U64>(arg1, 992, load<U64>(arg2, 992));
    store<U64>(arg2, 992, 0ull);
    store<U32>(arg2, 1000, 0u);
    store<U64>(arg1, 1004, load<U64>(arg2, 1004));
    store<U64>(arg1, 1012, load<U64>(arg2, 1012));
    store<U8>(arg1, 1024, U32(load<U8>(arg2, 1024)));
    store<U8>((arg1 + 1044u), 0u, U32(load<U8>((arg2 + 1044u), 0u)));
    store<U64>((arg1 + 1036u), 0u, (load<U64>((arg2 + 1036u), 0u)));
    store<U64>(arg1, 1028, load<U64>(arg2, 1028));
    value2 = arg2 + 1056u;
    store<U32>((arg1 + 1056u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1048, load<U64>(arg2, 1048));
    store<U64>(arg2, 1048, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 1068u), 0u, (load<U64>((arg2 + 1068u), 0u)));
    store<U64>(arg1, 1060, load<U64>(arg2, 1060));
    store<U32>(arg1, 1084, load<U32>(arg2, 1084));
    word0 = copymemory((arg1 + 1088u), (arg2 + 1088u), 348u);
    store<U32>(arg1, 1444, load<U32>(arg2, 1444));
    store<U32>(arg1, 1448, load<U32>(arg2, 1448));
    word0 = copymemory((arg1 + 1452u), (arg2 + 1452u), 76u);
    store<U32>(arg1, 1536, load<U32>(arg2, 1536));
    store<U32>(arg1, 1540, load<U32>(arg2, 1540));
    store<U8>(arg1, 1544, U32(load<U8>(arg2, 1544)));
    store<U32>(arg1, 1592, load<U32>(arg2, 1592));
    store<U64>(arg1, 1596, load<U64>(arg2, 1596));
    store<U64>((arg1 + 1604u), 0u, (load<U64>((arg2 + 1604u), 0u)));
    store<U64>((arg1 + 1612u), 0u, (load<U64>((arg2 + 1612u), 0u)));
    store<U64>((arg1 + 1620u), 0u, (load<U64>((arg2 + 1620u), 0u)));
    store<U64>((arg1 + 1628u), 0u, (load<U64>((arg2 + 1628u), 0u)));
    store<U64>((arg1 + 1636u), 0u, (load<U64>((arg2 + 1636u), 0u)));
    store<U32>((arg1 + 1644u), 0u, (load<U32>((arg2 + 1644u), 0u)));
    store<U64>(arg1, 1648, load<U64>(arg2, 1648));
    store<U64>((arg1 + 1656u), 0u, (load<U64>((arg2 + 1656u), 0u)));
    store<U64>((arg1 + 1664u), 0u, (load<U64>((arg2 + 1664u), 0u)));
    store<U64>((arg1 + 1672u), 0u, (load<U64>((arg2 + 1672u), 0u)));
    store<U32>((recordwriters367((arg1 + 1680u), (arg2 + 1680u))), 0u, 4428312u);
    word0 = copymemory((arg1 + 2308u), (arg2 + 2308u), 149u);
    store<U32>((recordwriters367((arg1 + 2464u), (arg2 + 2464u))), 0u, 4428252u);
    store<U16>(arg1, 3092, U32(load<U16>(arg2, 3092)));
    store<U64>(arg1, 3096, load<U64>(arg2, 3096));
    store<U64>((arg1 + 3104u), 0u, (load<U64>((arg2 + 3104u), 0u)));
    store<U64>((arg1 + 3112u), 0u, (load<U64>((arg2 + 3112u), 0u)));
    store<U32>((recordwriters367((arg1 + 3120u), (arg2 + 3120u))), 0u, 4428252u);
    store<U16>(arg1, 3748, U32(load<U16>(arg2, 3748)));
    store<U64>(arg1, 3752, load<U64>(arg2, 3752));
    store<U64>((arg1 + 3760u), 0u, (load<U64>((arg2 + 3760u), 0u)));
    store<U64>((arg1 + 3768u), 0u, (load<U64>((arg2 + 3768u), 0u)));
    store<U8>((arg1 + 3776u), 0u, U32(load<U8>((arg2 + 3776u), 0u)));
    store<U8>(arg1, 3784, U32(load<U8>(arg2, 3784)));
    store<U32>(arg1, 3796, load<U32>(arg2, 3796));
    word0 = copymemory((arg1 + 3800u), (arg2 + 3800u), 108u);
    store<U32>(arg1, 3912, load<U32>(arg2, 3912));
    store<U8>(arg1, 3916, U32(load<U8>(arg2, 3916)));
    store<U32>(arg1, 3944, load<U32>(arg2, 3944));
    store<U64>(arg1, 3948, load<U64>(arg2, 3948));
    store<U64>((arg1 + 3956u), 0u, (load<U64>((arg2 + 3956u), 0u)));
    store<U64>((arg1 + 3964u), 0u, (load<U64>((arg2 + 3964u), 0u)));
    store<U64>((arg1 + 3972u), 0u, (load<U64>((arg2 + 3972u), 0u)));
    store<U64>((arg1 + 3980u), 0u, (load<U64>((arg2 + 3980u), 0u)));
    store<U64>((arg1 + 3988u), 0u, (load<U64>((arg2 + 3988u), 0u)));
    store<U32>((arg1 + 3996u), 0u, (load<U32>((arg2 + 3996u), 0u)));
    store<U64>(arg1, 4000, load<U64>(arg2, 4000));
    store<U64>((arg1 + 4008u), 0u, (load<U64>((arg2 + 4008u), 0u)));
    store<U64>((arg1 + 4016u), 0u, (load<U64>((arg2 + 4016u), 0u)));
    store<U64>((arg1 + 4024u), 0u, (load<U64>((arg2 + 4024u), 0u)));
    store<U32>((recordwriters367((arg1 + 4032u), (arg2 + 4032u))), 0u, 4428312u);
    word0 = copymemory((arg1 + 4660u), (arg2 + 4660u), 149u);
    store<U32>((recordwriters367((arg1 + 4816u), (arg2 + 4816u))), 0u, 4428252u);
    store<U16>(arg1, 5444, U32(load<U16>(arg2, 5444)));
    store<U64>(arg1, 5448, load<U64>(arg2, 5448));
    store<U64>((arg1 + 5456u), 0u, (load<U64>((arg2 + 5456u), 0u)));
    store<U64>((arg1 + 5464u), 0u, (load<U64>((arg2 + 5464u), 0u)));
    store<U32>((recordwriters367((arg1 + 5472u), (arg2 + 5472u))), 0u, 4428252u);
    store<U16>(arg1, 6100, U32(load<U16>(arg2, 6100)));
    store<U64>(arg1, 6104, load<U64>(arg2, 6104));
    store<U64>((arg1 + 6112u), 0u, (load<U64>((arg2 + 6112u), 0u)));
    store<U64>((arg1 + 6120u), 0u, (load<U64>((arg2 + 6120u), 0u)));
    store<U8>((arg1 + 6128u), 0u, U32(load<U8>((arg2 + 6128u), 0u)));
    store<U64>(arg1, 6136, load<U64>(arg2, 6136));
    store<U32>(arg1, 6148, load<U32>(arg2, 6148));
    word0 = copymemory((arg1 + 6152u), (arg2 + 6152u), 348u);
    store<U32>((arg1 + 6512u), 0u, (load<U32>((arg2 + 6512u), 0u)));
    store<U64>(arg1, 6504, load<U64>(arg2, 6504));
    return arg1;
}

// 原函式 1216
U32 buffers1216(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U32>(arg1, 24, load<U32>(arg2, 24));
    store<U32>((recordwriters367((arg1 + 32u), (arg2 + 32u))), 0u, 4428252u);
    store<U16>(arg1, 660, U32(load<U16>(arg2, 660)));
    store<U8>(arg1, 680, U32(load<U8>(arg2, 680)));
    store<U64>(arg1, 672, load<U64>(arg2, 672));
    store<U64>(arg1, 664, load<U64>(arg2, 664));
    store<U32>(arg1, 692, load<U32>(arg2, 692));
    store<U64>(arg1, 684, load<U64>(arg2, 684));
    store<U32>(arg2, 692, 0u);
    store<U64>(arg2, 684, 0ull);
    store<U64>(arg1, 704, load<U64>(arg2, 704));
    store<U64>(arg1, 696, load<U64>(arg2, 696));
    store<U16>(arg1, 712, U32(load<U16>(arg2, 712)));
    store<U64>(arg1, 720, load<U64>(arg2, 720));
    store<U64>(arg1, 744, load<U64>(arg2, 744));
    store<U64>(arg1, 736, load<U64>(arg2, 736));
    store<U64>(arg1, 728, load<U64>(arg2, 728));
    store<U32>(arg1, 768, load<U32>(arg2, 768));
    store<U32>((recordwriters367((arg1 + 776u), (arg2 + 776u))), 0u, 4428252u);
    store<U16>(arg1, 1404, U32(load<U16>(arg2, 1404)));
    store<U8>((arg1 + 1424u), 0u, U32(load<U8>((arg2 + 1424u), 0u)));
    store<U64>((arg1 + 1416u), 0u, (load<U64>((arg2 + 1416u), 0u)));
    store<U64>(arg1, 1408, load<U64>(arg2, 1408));
    value2 = arg2 + 1436u;
    store<U32>((arg1 + 1436u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1428, load<U64>(arg2, 1428));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1428, 0ull);
    store<U64>((arg1 + 1448u), 0u, (load<U64>((arg2 + 1448u), 0u)));
    store<U64>(arg1, 1440, load<U64>(arg2, 1440));
    store<U16>(arg1, 1456, U32(load<U16>(arg2, 1456)));
    store<U64>(arg1, 1464, load<U64>(arg2, 1464));
    store<U32>(arg1, 1488, load<U32>(arg2, 1488));
    store<U32>((recordwriters367((arg1 + 1496u), (arg2 + 1496u))), 0u, 4428252u);
    store<U16>(arg1, 2124, U32(load<U16>(arg2, 2124)));
    store<U8>((arg1 + 2144u), 0u, U32(load<U8>((arg2 + 2144u), 0u)));
    store<U64>((arg1 + 2136u), 0u, (load<U64>((arg2 + 2136u), 0u)));
    store<U64>(arg1, 2128, load<U64>(arg2, 2128));
    value2 = arg2 + 2156u;
    store<U32>((arg1 + 2156u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2148, load<U64>(arg2, 2148));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2148, 0ull);
    store<U64>((arg1 + 2168u), 0u, (load<U64>((arg2 + 2168u), 0u)));
    store<U64>(arg1, 2160, load<U64>(arg2, 2160));
    store<U16>(arg1, 2176, U32(load<U16>(arg2, 2176)));
    store<U64>(arg1, 2184, load<U64>(arg2, 2184));
    store<U8>(arg1, 2192, U32(load<U8>(arg2, 2192)));
    store<U8>(arg1, 2196, U32(load<U8>(arg2, 2196)));
    store<U32>(arg1, 2208, 0u);
    store<U64>(arg1, 2200, 0ull);
    store<U32>(arg1, 2200, load<U32>(arg2, 2200));
    store<U32>(arg1, 2204, load<U32>(arg2, 2204));
    store<U32>(arg1, 2208, load<U32>(arg2, 2208));
    store<U64>(arg2, 2200, 0ull);
    store<U32>(arg2, 2208, 0u);
    store<U8>(arg1, 2212, U32(load<U8>(arg2, 2212)));
    store<U8>(arg1, 2224, U32(load<U8>(arg2, 2224)));
    store<U32>((recordwriters367((arg1 + 2232u), (arg2 + 2232u))), 0u, 4428252u);
    store<U16>(arg1, 2860, U32(load<U16>(arg2, 2860)));
    store<U32>(arg1, 2864, load<U32>(arg2, 2864));
    store<U8>((arg1 + 2892u), 0u, U32(load<U8>((arg2 + 2892u), 0u)));
    store<U64>((arg1 + 2884u), 0u, (load<U64>((arg2 + 2884u), 0u)));
    store<U64>(arg1, 2876, load<U64>(arg2, 2876));
    value2 = arg2 + 2904u;
    store<U32>((arg1 + 2904u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2896, load<U64>(arg2, 2896));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2896, 0ull);
    store<U64>((arg1 + 2916u), 0u, (load<U64>((arg2 + 2916u), 0u)));
    store<U64>(arg1, 2908, load<U64>(arg2, 2908));
    store<U8>(arg1, 2928, U32(load<U8>(arg2, 2928)));
    store<U32>(arg1, 2940, load<U32>(arg2, 2940));
    word0 = copymemory((arg1 + 2944u), (arg2 + 2944u), 108u);
    store<U8>(arg1, 3056, U32(load<U8>(arg2, 3056)));
    store<U8>((arg1 + 3076u), 0u, U32(load<U8>((arg2 + 3076u), 0u)));
    store<U64>((arg1 + 3068u), 0u, (load<U64>((arg2 + 3068u), 0u)));
    store<U64>(arg1, 3060, load<U64>(arg2, 3060));
    value2 = arg2 + 3088u;
    store<U32>((arg1 + 3088u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3080, load<U64>(arg2, 3080));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3080, 0ull);
    store<U64>((arg1 + 3100u), 0u, (load<U64>((arg2 + 3100u), 0u)));
    store<U64>(arg1, 3092, load<U64>(arg2, 3092));
    store<U8>((arg1 + 3124u), 0u, U32(load<U8>((arg2 + 3124u), 0u)));
    store<U64>((arg1 + 3116u), 0u, (load<U64>((arg2 + 3116u), 0u)));
    store<U64>(arg1, 3108, load<U64>(arg2, 3108));
    store<U64>(arg1, 3128, load<U64>(arg2, 3128));
    value2 = arg2 + 3136u;
    store<U32>((arg1 + 3136u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 3128, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 3148u), 0u, (load<U64>((arg2 + 3148u), 0u)));
    store<U64>(arg1, 3140, load<U64>(arg2, 3140));
    store<U64>(arg1, 3156, load<U64>(arg2, 3156));
    store<U64>((arg1 + 3164u), 0u, (load<U64>((arg2 + 3164u), 0u)));
    store<U8>((arg1 + 3172u), 0u, U32(load<U8>((arg2 + 3172u), 0u)));
    store<U64>(arg1, 3176, load<U64>(arg2, 3176));
    value2 = arg2 + 3184u;
    store<U32>((arg1 + 3184u), 0u, load<U32>(value2, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3176, 0ull);
    store<U64>((arg1 + 3196u), 0u, (load<U64>((arg2 + 3196u), 0u)));
    store<U64>(arg1, 3188, load<U64>(arg2, 3188));
    store<U64>(arg1, 3212, load<U64>(arg2, 3212));
    store<U64>((arg1 + 3220u), 0u, (load<U64>((arg2 + 3220u), 0u)));
    store<U8>((arg1 + 3228u), 0u, U32(load<U8>((arg2 + 3228u), 0u)));
    store<U64>(arg1, 3232, load<U64>(arg2, 3232));
    value2 = arg2 + 3240u;
    store<U32>((arg1 + 3240u), 0u, load<U32>(value2, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3232, 0ull);
    store<U64>((arg1 + 3252u), 0u, (load<U64>((arg2 + 3252u), 0u)));
    store<U64>(arg1, 3244, load<U64>(arg2, 3244));
    store<U32>((recordwriters367((arg1 + 3264u), (arg2 + 3264u))), 0u, 4428252u);
    store<U16>(arg1, 3892, U32(load<U16>(arg2, 3892)));
    store<U8>((arg1 + 3912u), 0u, U32(load<U8>((arg2 + 3912u), 0u)));
    store<U64>((arg1 + 3904u), 0u, (load<U64>((arg2 + 3904u), 0u)));
    store<U64>(arg1, 3896, load<U64>(arg2, 3896));
    value2 = arg2 + 3924u;
    store<U32>((arg1 + 3924u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3916, load<U64>(arg2, 3916));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3916, 0ull);
    store<U64>((arg1 + 3936u), 0u, (load<U64>((arg2 + 3936u), 0u)));
    store<U64>(arg1, 3928, load<U64>(arg2, 3928));
    store<U8>((arg1 + 3960u), 0u, U32(load<U8>((arg2 + 3960u), 0u)));
    store<U64>((arg1 + 3952u), 0u, (load<U64>((arg2 + 3952u), 0u)));
    store<U64>(arg1, 3944, load<U64>(arg2, 3944));
    store<U64>(arg1, 3964, load<U64>(arg2, 3964));
    value2 = arg2 + 3972u;
    store<U32>((arg1 + 3972u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 3964, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 3984u), 0u, (load<U64>((arg2 + 3984u), 0u)));
    store<U64>(arg1, 3976, load<U64>(arg2, 3976));
    store<U32>(arg1, 3996, load<U32>(arg2, 3996));
    word0 = copymemory((arg1 + 4000u), (arg2 + 4000u), 588u);
    return arg1;
}

// 原函式 1363
void buffers1363(U32 arg1, U32 arg2, F32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U64 value13 = 0;
    frame = clientmem::pushframe(160);
    value3 = load<U32>(arg1, 244);
    store<U32>(arg1, 244, (value3 + 1u));
    if (value3) {
        word1 = load<U32>(arg1, 0);
        value5 = load<U32>(word1, 0);
        value3 = load<U32>(value5, 4);
        value6 = (0u - value3) & 7u;
        if ((value6 | 208u) > (load<U32>(value5, 8) - value3)) {
            browserhooks491(value5, 208u, 8u);
            value3 = load<U32>(value5, 4);
            value6 = (0u - value3) & 7u;
        }
        value3 = value3 + value6;
        store<U32>(value5, 4, (value3 + 208u));
        word0 = fillmemory(value3, 0u, 208u);
        goto done2;
    }
    value3 = arg1 + 8u;
done2:;
    value5 = load<U32>(arg1, 216);
    store<U32>(value3, 160, value5);
    if (value5) {
        store<U32>(value5, 156, value3);
    }
    store<U32>(arg1, 216, value3);
    store<U32>(value3, 196, 3u);
    store<F32>(value3, 184, arg3);
    store<U32>(value3, 164, arg2);
    store<U32>(value3, 156, 0u);
    store<U32>(value3, 152, arg1);
    store<U8>(value3, 200, 0u);
    store<U64>(value3, 188, 0ull);
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 32, value3);
    store<U64>(value3, 8, load<U64>(arg2, 0));
    store<U32>(value3, 60, 0u);
    store<U32>(value3, 48, 0u);
    store<U64>(value3, 40, 0ull);
    store<U8>(value3, 26, 0u);
    store<U16>(value3, 24, 0u);
    store<U32>(value3, 76, 1u);
    store<U64>(value3, 68, 9223372043297226753ull);
    store<U64>(value3, 80, 0ull);
    store<U16>(value3, 52, 1u);
    store<U32>(value3, 188, 1u);
    store<U16>(value3, 88, 0u);
    store<U32>(value3, 128, value3);
    arg1 = value3 + 96u;
    store<U32>(value3, 64, arg1);
    store<U32>(value3, 20, value3);
    store<U32>(value3, 16, value3);
    store<U32>(value3, 56, value3);
    store<U32>(value3, 36, value3);
    store<U64>(value3, 96, 4607182418800017408ull);
    value13 = load<U64>(arg2, 16);
    store<U32>(value3, 116, arg1);
    store<U32>(value3, 112, arg1);
    store<U64>(value3, 104, value13);
    store<U16>(value3, 148, 1u);
    store<U32>(value3, 144, 0u);
    store<U32>(value3, 140, value3);
    store<U32>(value3, 136, 0u);
    store<U32>(value3, 132, arg1);
    store<U8>(value3, 122, 0u);
    store<U16>(value3, 120, 0u);
    value7 = F64(load<F32>(arg2, 0));
    store<F64>(frame, 8, value7);
    value8 = F64(load<F32>(arg2, 4));
    store<F64>(frame, 16, value8);
    value9 = F64(load<F32>(arg2, 8));
    store<F64>(frame, 24, value9);
    value10 = F64(load<F32>(arg2, 12));
    store<F64>(frame, 32, value10);
    value11 = F64(load<F32>(arg2, 16));
    store<F64>(frame, 40, value11);
    value12 = F64(load<F32>(arg2, 20));
    store<F64>(frame, 48, value12);
    store<F32>(frame, 56, arg3);
    store<F64>(frame, 144, value12);
    store<F64>(frame, 128, value10);
    store<F32>(frame, 152, arg3);
    store<F64>(frame, 136, value11);
    store<F64>(frame, 120, value9);
    store<F64>(frame, 112, value8);
    store<F64>(frame, 104, value7);
    recordwriters1852((frame + 72u), (frame + 104u), (frame + 8u));
    value7 = load<F64>(frame, 72);
    value8 = load<F64>(frame, 80);
    value9 = load<F64>(frame, 88);
    store<F32>(value3, 180, F32(load<F64>(frame, 96)));
    store<F32>(value3, 176, F32(value9));
    store<F32>(value3, 172, F32(value8));
    store<F32>(value3, 168, F32(value7));
    clientmem::popframe(frame, 160);
}

// 原函式 1443
void buffers1443(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real1;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0;
    U32 worldbase2;
    U32 word1, word2;
    U32 worldactive2;
    F64 decimal1;
    frame = clientmem::pushframe(672);
    value19 = arg2 + 11920u;
    if (load<U8>(arg2, 12584)) goto done2;
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    value7 = load<F32>(arg3, 12);
    value10 = load<F32>(arg3, 8);
    value8 = load<F32>(arg3, 4);
    value11 = load<F32>(arg3, 0);
    store<U8>(arg2, 12588, 0u);
    if (load<U8>(arg2, 0)) {
        value22 = arg2 + 12592u;
        value23 = arg2 + 8u;
        value12 = __builtin_wasm_max_f32((value10 + -10.0f), 0.0f);
        value13 = __builtin_wasm_max_f32((value11 + -10.0f), 0.0f);
        do {
            value18 = value21;
            value4 = 0.0f;
            value5 = 0.0f;
            do {
                value15 = (frame + 8u) + (value18 * 40u);
                store<F32>(value15, 36, value7);
                store<F32>(value15, 32, value10);
                store<F32>(value15, 28, value8);
                store<F32>(value15, 24, value11);
                clientstate::ensurediscovery();
                value3 = 0.0f;
                word0 = value15;
                if (!clientstate::discoveryactive::get()) goto done10;
                worldactive2 = load<U8>(clientmem::worldactive, 0);
                worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
                if (!load<U8>(worldbase2, 12)) goto done10;
                value16 = load<U32>((value23 + (value17 * 744u)), 0u);
                if (load<U8>(5661296u, 0)) {
                    decimal1 = load<F64>(5661288u, 0);
                    word2 = load<U32>(worldbase2, 1396);
                    if (decimal1 > load<F64>(word2, 536)) goto done12;
                }
                recordwriters480();
                if (value16 > 4u) goto done10;
                if (((U32(load<U8>(5661164u, 0)) >> (value16 & 31)) & 1u)) goto done11;
                if (value16) goto done10;
                recordwriters480();
                if ((U32(load<U8>(5661164u, 0)) & 1u)) goto done11;
                recordwriters480();
                if ((U32(load<U8>(5661164u, 0)) & 2u)) goto done11;
                recordwriters480();
                if ((U32(load<U8>(5661164u, 0)) & 4u)) goto done11;
                recordwriters480();
                if ((U32(load<U8>(5661164u, 0)) & 8u)) goto done11;
                recordwriters480();
                if ((U32(load<U8>(5661164u, 0)) & 16u)) goto done11;
                recordwriters480();
                goto done10;
            done12:;
                value9 = 0.0f;
                real1 = 0.0f;
                if (value16 != 4u) goto done9;
            done11:;
                recordwriters480();
                recordwriters480();
                value3 = load<F32>(5636012u, 0);
                value16 = value3 < 0.0f;
                value9 = (value16 ? value12 : value3) + 10.0f;
                value3 = (value16 ? value13 : value3) + 10.0f;
                real1 = 34.0f;
                goto done9;
            done10:;
                value9 = 0.0f;
                real1 = 0.0f;
            done9:;
                value6 = real1;
                store<F32>(word0, 60, real1);
                store<F32>(value15, 56, value9);
                store<F32>(value15, 52, value6);
                store<F32>(value15, 48, value3);
                store<F32>(value15, 44, value6);
                store<F32>(value15, 40, value3);
                value15 = value18 == value21;
                value3 = value5 + (value15 ? value3 : (value3 + 0.0f));
                if (value15) goto done15;
                if (!U32(value3 > load<F32>(arg3, 0))) goto done15;
                --value17;
                value20 = value18 - 1u;
                value15 = U32(load<U8>(arg2, 0));
                value3 = value5;
                goto done14;
            done15:;
                value4 = U32(value4 < value6) ? value6 : value4;
                value5 = value3;
                ++value18;
                value20 = value18;
                word0 = value20;
                ++value17;
                word0 = value17;
                value15 = load<U8>(arg2, 0);
                word1 = value15;
            } while (word0 < word1);
        done14:;
            value24 = load<U8>(arg2, 12588);
            value16 = value22 + (value24 * 12u);
            store<F32>(value16, 8, value4);
            store<F32>(value16, 4, value3);
            store<U8>(value16, 1, value18);
            store<U8>(value16, 0, value21);
            store<U8>(arg2, 12588, (value24 + 1u));
            value5 = value4 + load<F32>(frame, 12);
            store<F32>(frame, 12, value5);
            value6 = load<F32>(frame, 8);
            value3 = U32(value3 > value6) ? value3 : value6;
            store<F32>(frame, 8, value3);
            if (!(value15 > value17)) goto branch16;
            value21 = value20 + 1u;
            value8 = __builtin_wasm_max_f32((value8 - value4), 0.0f);
            value7 = __builtin_wasm_max_f32((value7 - value4), 0.0f);
            ++value17;
            word0 = value17;
        } while (word0 < value15);
    branch16:;
        arg3 = U32(load<U8>(arg2, 12584));
        store<F32>(frame, 28, value5);
        store<F32>(frame, 24, value3);
        store<F32>(frame, 20, value5);
        store<F32>(frame, 16, value3);
        word0 = copymemory(value19, (frame + 8u), 664u);
        if (!arg3) goto done3;
        goto done2;
    }
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    word0 = copymemory(value19, (frame + 8u), 664u);
done3:;
    store<U8>(arg2, 12584, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value19, 0));
    store<U64>(arg1, 16, load<U64>(value19, 16));
    store<U64>(arg1, 8, load<U64>(value19, 8));
    clientmem::popframe(frame, 672);
}

// 原函式 1451
U32 buffers1451(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0;
    U64 value12 = 0;
    store<U32>(arg1, 0, 443412u);
    owners424((arg1 + 4u));
    store<U32>(arg1, 439, 0u);
    store<U32>(arg1, 436, 0u);
    store<U32>(arg1, 624, 0u);
    store<U32>(arg1, 576, 0u);
    store<U64>(arg1, 568, 0ull);
    store<U32>(arg1, 520, 0u);
    store<U64>(arg1, 512, 0ull);
    store<U32>(arg1, 464, 0u);
    store<U64>(arg1, 456, 0ull);
    store<U32>(arg1, 448, 4294967295u);
    store<U8>(arg1, 445, 0u);
    store<U16>(arg1, 443, 257u);
    store<U32>(arg1, 652, 0u);
    store<U64>(arg1, 644, 0ull);
    store<U8>(arg1, 640, 0u);
    store<U8>(arg1, 636, 0u);
    store<U32>(arg1, 632, 0u);
    store<U8>(arg1, 630, 0u);
    store<U16>(arg1, 628, 256u);
    store<U32>(arg1, 0, 443532u);
    word0 = recordwriters644((arg1 + 656u));
    store<U32>(arg1, 2763, 0u);
    store<U8>((arg1 + 2762u), 0u, 255u);
    store<U16>(arg1, 2760, 65535u);
    store<U16>((arg1 + 2767u), 0u, 0u);
    store<U32>(arg1, 2772, 1077936128u);
    store<U8>((arg1 + 2752u), 0u, 1u);
    if (arg3) {
        value8 = arg1 + 644u;
        value9 = arg2 + (arg3 << 3);
        do {
            value12 = load<U64>(arg2, 0);
            owners876(value8);
            value4 = load<U32>(arg1, 652);
            value5 = load<U32>(arg1, 644);
            arg3 = (value4 + (value5 * 52u)) - 52u;
            value6 = arg3 + 20u;
            value7 = U32(value12);
            value3 = textview{arg3, 20}.size(value10);
            word0 = value3;
            value11 = U32((value12 >> (32ull & 63)));
            if (word0 == value11) {
                if (!value3) goto done4;
                word0 = load<U32>(arg3, 20);
                if (!(comparebytes((value10 ? word0 : value6), value7, value3))) goto done4;
            }
            if (load<U8>(arg3, 4)) {
                store<U8>(arg3, 4, 0u);
            }
            if (load<U8>(arg3, 16)) {
                store<U8>(arg3, 16, 0u);
            }
            assigntextbytes(value6, value7, value11);
            value5 = load<U32>(arg1, 644);
            value4 = load<U32>(arg1, 652);
        done4:;
            store<U32>(((value4 + (value5 * 52u)) - 4u), 0u, 0u);
            arg2 = arg2 + 8u;
            word0 = arg2;
        } while (word0 != value9);
    }
    return arg1;
}

// 原函式 1456
void buffers1456(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    frame = clientmem::pushframe(464);
    value4 = arg2 + 2568u;
    if (load<U8>(arg2, 2992)) goto done2;
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    arg3 = load<U8>(arg2, 0);
    if (!arg3) {
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        store<U64>(value4, 0, 0ull);
        goto done3;
    }
    value5 = arg2 + 4u;
    value7 = value5 + (arg3 << 8);
    value6 = 4294967295u;
    value10 = load<F32>(frame, 12);
    value11 = load<F32>(frame, 4);
    do {
        ++value6;
        arg3 = (frame + 16u) + (value6 * 40u);
        store<U64>(arg3, 32, load<U64>(frame, 8));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        widgets2051((frame + 440u), value5, frame);
        store<U64>(arg3, 56, load<U64>(frame, 456));
        store<U64>(arg3, 48, load<U64>(frame, 448));
        store<U64>(arg3, 40, load<U64>(frame, 440));
        value12 = load<F32>(frame, 444);
        store<F32>(frame, 20, (value12 + load<F32>(frame, 20)));
        value8 = load<F32>(frame, 440);
        value9 = load<F32>(frame, 16);
        store<F32>(frame, 16, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 456);
        value9 = load<F32>(frame, 32);
        store<F32>(frame, 32, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 448);
        value9 = load<F32>(frame, 24);
        store<F32>(frame, 24, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 460);
        store<F32>(frame, 36, (value8 + load<F32>(frame, 36)));
        real1 = load<F32>(frame, 452);
        store<F32>(frame, 28, (real1 + load<F32>(frame, 28)));
        value10 = __builtin_wasm_max_f32((value10 - value8), 0.0f);
        store<F32>(frame, 12, value10);
        value11 = __builtin_wasm_max_f32((value11 - value12), 0.0f);
        store<F32>(frame, 4, value11);
        value5 = value5 + 256u;
        word0 = value5;
    } while (word0 != value7);
    arg3 = U32(load<U8>(arg2, 2992));
    word0 = copymemory(value4, (frame + 16u), 424u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 2992, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 464);
}

// 原函式 1476
void buffers1476(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 maximum7;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 maximum5;
    F32 maximum6;
    F32 maximum8;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 real0, real1;
    U32 frame = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    U32 value27 = 0, word0, word2;
    frame = clientmem::pushframe(160);
    value25 = arg2 + 6744u;
    if (load<U8>(arg2, 6928)) goto done2;
    value5 = load<F32>(arg3, 12);
    value4 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    value3 = load<F32>(arg3, 0);
    if (load<U8>(5338787u, 0)) {
        arg3 = arg2 + 5024u;
        value22 = arg2 + 5168u;
        word0 = value22;
        if (load<U8>(word0, 0)) goto done3;
        store<U64>(arg2, 5024, 4853754499536388096ull);
        store<U32>((arg2 + 5160u), 0u, 1124859904u);
        store<U64>((arg2 + 5152u), 0u, 4853754499523411968ull);
        store<U64>((arg2 + 5144u), 0u, 4853754499523411968ull);
        store<F32>((arg2 + 5140u), 0u, value5);
        store<F32>((arg2 + 5132u), 0u, value6);
        store<U64>((arg2 + 5120u), 0u, 4853754499523411968ull);
        store<U64>((arg2 + 5112u), 0u, 4853754499523411968ull);
        store<U64>((arg2 + 5104u), 0u, 4853754499523411968ull);
        store<F32>((arg2 + 5100u), 0u, value5);
        store<F32>((arg2 + 5092u), 0u, value6);
        store<U64>((arg2 + 5080u), 0u, 4853754499523411968ull);
        store<U64>((arg2 + 5072u), 0u, 4853754499523411968ull);
        store<U64>((arg2 + 5064u), 0u, 4853754499523411968ull);
        store<F32>((arg2 + 5060u), 0u, value5);
        store<F32>((arg2 + 5056u), 0u, value4);
        store<F32>((arg2 + 5052u), 0u, value6);
        store<F32>((arg2 + 5048u), 0u, value3);
        store<U64>((arg2 + 5040u), 0u, 4853754499536388096ull);
        store<U64>((arg2 + 5032u), 0u, 4853754499536388096ull);
        maximum = __builtin_wasm_max_f32((value4 + -140.0f), 0.0f);
        store<F32>((arg2 + 5096u), 0u, maximum);
        maximum2 = __builtin_wasm_max_f32((value3 + -140.0f), 0.0f);
        store<F32>((arg2 + 5088u), 0u, maximum2);
        store<F32>((arg2 + 5136u), 0u, (__builtin_wasm_max_f32((maximum + -140.0f), 0.0f)));
        store<F32>((arg2 + 5128u), 0u, (__builtin_wasm_max_f32((maximum2 + -140.0f), 0.0f)));
        word0 = arg2 + 5164u;
        goto done4;
    }
    arg3 = arg2 + 2440u;
    value22 = arg2 + 2584u;
    word0 = value22;
    if (load<U8>(word0, 0)) goto done3;
    store<U64>(arg2, 2440, 4853754499536388096ull);
    store<U32>((arg2 + 2576u), 0u, 1124859904u);
    store<U64>((arg2 + 2568u), 0u, 4853754499523411968ull);
    store<U64>((arg2 + 2560u), 0u, 4853754499523411968ull);
    store<F32>((arg2 + 2556u), 0u, value5);
    store<F32>((arg2 + 2548u), 0u, value6);
    store<U64>((arg2 + 2536u), 0u, 4853754499523411968ull);
    store<U64>((arg2 + 2528u), 0u, 4853754499523411968ull);
    store<U64>((arg2 + 2520u), 0u, 4853754499523411968ull);
    store<F32>((arg2 + 2516u), 0u, value5);
    store<F32>((arg2 + 2508u), 0u, value6);
    store<U64>((arg2 + 2496u), 0u, 4853754499523411968ull);
    store<U64>((arg2 + 2488u), 0u, 4853754499523411968ull);
    store<U64>((arg2 + 2480u), 0u, 4853754499523411968ull);
    store<F32>((arg2 + 2476u), 0u, value5);
    store<F32>((arg2 + 2472u), 0u, value4);
    store<F32>((arg2 + 2468u), 0u, value6);
    store<F32>((arg2 + 2464u), 0u, value3);
    store<U64>((arg2 + 2456u), 0u, 4853754499536388096ull);
    store<U64>((arg2 + 2448u), 0u, 4853754499536388096ull);
    maximum3 = __builtin_wasm_max_f32((value4 + -140.0f), 0.0f);
    store<F32>((arg2 + 2512u), 0u, maximum3);
    maximum4 = __builtin_wasm_max_f32((value3 + -140.0f), 0.0f);
    store<F32>((arg2 + 2504u), 0u, maximum4);
    store<F32>((arg2 + 2552u), 0u, (__builtin_wasm_max_f32((maximum3 + -140.0f), 0.0f)));
    store<F32>((arg2 + 2544u), 0u, (__builtin_wasm_max_f32((maximum4 + -140.0f), 0.0f)));
    word0 = arg2 + 2580u;
done4:;
    store<U32>(word0, 0, 1130102784u);
    store<U8>(value22, 0, 1u);
done3:;
    value8 = load<F32>(arg3, 20);
    value10 = load<F32>(arg3, 4);
    value11 = load<F32>(arg3, 16);
    value19 = load<F32>(arg3, 12);
    value12 = load<F32>(arg3, 8);
    value13 = load<F32>(arg3, 0);
    clientstate::ensurediscovery();
    maximum5 = __builtin_wasm_max_f32((value5 - value8), 0.0f);
    maximum6 = __builtin_wasm_max_f32((value6 - value10), 0.0f);
    value22 = 0u;
    value7 = 0.0f;
    real0 = 0.0f;
    if (!clientstate::discoveryactive::get()) goto done8;
    value24 = 1u;
    do {
        if (value24 == 1u) goto done10;
        value23 = value22 & 255u;
        word0 = value23;
        if (word0 > 8u) goto done10;
        value26 = value24 * 10u;
        arg3 = value23 + 1u;
        if ((1u - value22) & 1u) {
            arg3 = arg3 & 255u;
            word2 = load<U32>((((arg3 + value26) << 2) + 5650824u), 0u);
            value22 = U32(word2 ? U32(U32(arg3 < value23) ? value23 : arg3) : value22);
            arg3 = value23 + 2u;
        }
        if (value23 == 8u) goto done10;
        do {
            value27 = value22 & 255u;
            value23 = arg3 & 255u;
            word2 = load<U32>((((value23 + value26) << 2) + 5650824u), 0u);
            value23 = word2 ? U32(U32(value23 < value27) ? value27 : value23) : value22;
            value27 = value23 & 255u;
            value22 = (arg3 + 1u) & 255u;
            word2 = load<U32>((((value22 + value26) << 2) + 5650824u), 0u);
            value22 = U32(word2 ? U32(U32(value22 < value27) ? value27 : value22) : value23);
            arg3 = arg3 + 2u;
            word0 = arg3;
        } while (word0 != 10u);
    done10:;
        ++value24;
        word0 = value24;
    } while (word0 != 119u);
    real0 = 0.0f;
    if ((value22 & 255u) < 5u) goto done8;
    if (load<U8>(arg2, 6008)) goto done13;
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<F32>(frame, 44, maximum5);
    store<F32>(frame, 40, value4);
    store<F32>(frame, 36, maximum6);
    store<F32>(frame, 32, value3);
    store<U32>(frame, 28, 4294967295u);
    arg3 = frame + 48u;
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters1201((frame + 152u), (arg2 + 5848u));
    word0 = copymemory((arg2 + 5904u), arg3, 104u);
    if (load<U8>(arg2, 6008)) goto done13;
    store<U8>(arg2, 6008, 1u);
done13:;
    value15 = load<F32>(arg2, 5924);
    value16 = load<F32>(arg2, 5920);
    value20 = load<F32>(arg2, 5916);
    value17 = load<F32>(arg2, 5912);
    value7 = load<F32>(arg2, 5908);
    real0 = load<F32>(arg2, 5904);
done8:;
    value18 = real0;
    store<U32>(arg2, 6924, 1106247680u);
    store<U32>(arg2, 6916, 1106247680u);
    store<U32>(arg2, 6908, 1106247680u);
    store<F32>(arg2, 6896, value4);
    store<F32>(arg2, 6888, value3);
    store<U64>(arg2, 6880, 4692750811720056832ull);
    store<U64>(arg2, 6872, 4692750811720056832ull);
    store<U64>(arg2, 6864, 4692750811720056832ull);
    store<F32>(arg2, 6856, value4);
    store<F32>(arg2, 6848, value3);
    store<F32>(arg2, 6844, value15);
    store<F32>(arg2, 6840, value16);
    store<F32>(arg2, 6836, value20);
    store<F32>(arg2, 6832, value17);
    store<F32>(arg2, 6828, value7);
    store<F32>(arg2, 6824, value18);
    store<F32>(arg2, 6820, maximum5);
    store<F32>(arg2, 6816, value4);
    store<F32>(arg2, 6812, maximum6);
    store<F32>(arg2, 6808, value3);
    store<F32>(arg2, 6804, value8);
    store<F32>(arg2, 6800, value11);
    store<F32>(arg2, 6796, value19);
    store<F32>(arg2, 6792, value12);
    store<F32>(arg2, 6788, value10);
    store<F32>(arg2, 6784, value13);
    store<F32>(arg2, 6780, value5);
    store<F32>(arg2, 6776, value4);
    store<F32>(arg2, 6772, value6);
    store<F32>(arg2, 6768, value3);
    maximum7 = __builtin_wasm_max_f32((maximum5 - value15), 0.0f);
    store<F32>(arg2, 6860, maximum7);
    maximum8 = __builtin_wasm_max_f32((maximum6 - value7), 0.0f);
    store<F32>(arg2, 6852, maximum8);
    real1 = value4;
    value4 = load<F32>((arg2 + 6032u), 0u);
    arg3 = value4 < 0.0f;
    value5 = arg3 ? real1 : value4;
    store<F32>(arg2, 6920, value5);
    value4 = arg3 ? value3 : value4;
    store<F32>(arg2, 6912, value4);
    store<F32>(arg2, 6904, value4);
    store<F32>(arg2, 6900, (__builtin_wasm_max_f32((maximum7 + -10.0f), 0.0f)));
    store<F32>(arg2, 6892, (__builtin_wasm_max_f32((maximum8 + -10.0f), 0.0f)));
    store<F32>(arg2, 6764, ((((value8 + 0.0f) + value15) + 10.0f) + 30.0f));
    store<F32>(arg2, 6756, ((((value19 + 0.0f) + value20) + 10.0f) + 30.0f));
    store<F32>(arg2, 6748, ((((value10 + 0.0f) + value7) + 10.0f) + 30.0f));
    value3 = U32(value11 > 0.0f) ? value11 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value16) ? value16 : value3), 0.0f);
    store<F32>(arg2, 6760, (U32(value3 < value5) ? value5 : value3));
    value3 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value17) ? value17 : value3), 0.0f);
    store<F32>(arg2, 6752, (U32(value3 < value4) ? value4 : value3));
    value3 = U32(value13 > 0.0f) ? value13 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value18) ? value18 : value3), 0.0f);
    store<F32>(arg2, 6744, (U32(value3 < value4) ? value4 : value3));
    if (load<U8>(arg2, 6928)) goto done2;
    store<U8>(arg2, 6928, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value25, 0));
    store<U64>(arg1, 16, load<U64>(value25, 16));
    store<U64>(arg1, 8, load<U64>(value25, 8));
    clientmem::popframe(frame, 160);
}

// 原函式 1479
U32 buffers1479() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 word0, word1, word2, word3;
    value0 = load<U8>(clientmem::worldactive, 0);
    word2 = value0;
    if (!(load<U32>((word2 ? clientmem::worldbase : 0u), 1036u))) goto done2;
    word0 = load<U32>((value0 ? clientmem::worldbase : 0u), 1044u);
    value0 = load<U32>(word0, 0);
    word0 = value0;
    if (!word0) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    word0 = load<U32>((value0 + 3560u), 0u);
    value4 = load<U8>(value0, 3567);
    value2 = S32((value4 << 24)) >> (24 & 31);
    value3 = U32(S32(value2) < 0) ? word0 : value4;
    word0 = value3;
    word1 = load<U32>(5650740u, 0);
    value1 = load<U8>(5650747u, 0);
    word2 = value1;
    value1 = S32((value1 << 24)) >> (24 & 31);
    word3 = value1;
    if (word0 != U32(U32(S32(word3) < 0) ? word1 : word2)) goto done2;
    value0 = value0 + 3556u;
    word0 = load<U32>(5650736u, 0);
    value1 = U32(U32(S32(value1) < 0) ? word0 : 5650736u);
    value5 = S32(value2) < 0;
    word0 = value5;
    if (!word0) {
        if (value2) goto done5;
        return 1u;
    }
    if (!value3) {
        return 1u;
    }
    word0 = load<U32>(value0, 0);
    return U32(!(comparebytes((value5 ? word0 : value0), value1, value3)));
done5:;
    do {
        value2 = load<U8>(value0, 0);
        value3 = load<U8>(value1, 0);
        value5 = U32(value2 == value3);
        if (value2 != value3) goto done2;
        ++value1;
        ++value0;
        --value4;
    } while (value4);
done2:;
    return value5;
}

// 原函式 1488
U32 buffers1488(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U8>(arg1, 24, U32(load<U8>(arg2, 24)));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U32>(arg1, 36, load<U32>(arg2, 36));
    store<U64>(arg1, 28, load<U64>(arg2, 28));
    store<U32>(arg2, 36, 0u);
    store<U64>(arg2, 28, 0ull);
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U8>(arg1, 72, U32(load<U8>(arg2, 72)));
    store<U64>((arg1 + 64u), 0u, (load<U64>((arg2 + 64u), 0u)));
    store<U64>(arg1, 56, load<U64>(arg2, 56));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U32>(arg1, 84, load<U32>(arg2, 84));
    store<U64>(arg2, 76, 0ull);
    store<U32>(arg2, 84, 0u);
    store<U64>(arg1, 96, load<U64>(arg2, 96));
    store<U64>(arg1, 88, load<U64>(arg2, 88));
    store<U64>(arg1, 104, load<U64>(arg2, 104));
    store<U32>(arg1, 129, load<U32>(arg2, 129));
    word0 = buffers478((arg1 + 136u), (arg2 + 136u));
    store<U32>((arg1 + 3089u), 0u, (load<U32>((arg2 + 3089u), 0u)));
    word0 = buffers478((arg1 + 3096u), (arg2 + 3096u));
    store<U32>((arg1 + 6044u), 0u, (load<U32>((arg2 + 6044u), 0u)));
    word0 = copymemory((arg1 + 6048u), (arg2 + 6048u), 108u);
    store<U32>((arg1 + 6169u), 0u, (load<U32>((arg2 + 6169u), 0u)));
    word0 = buffers478((arg1 + 6176u), (arg2 + 6176u));
    store<U32>((arg1 + 9129u), 0u, (load<U32>((arg2 + 9129u), 0u)));
    word0 = buffers478((arg1 + 9136u), (arg2 + 9136u));
    store<U32>((arg1 + 12084u), 0u, (load<U32>((arg2 + 12084u), 0u)));
    word0 = copymemory((arg1 + 12088u), (arg2 + 12088u), 108u);
    store<U32>((arg1 + 12204u), 0u, (load<U32>((arg2 + 12204u), 0u)));
    word0 = copymemory((arg1 + 12208u), (arg2 + 12208u), 108u);
    store<U32>((arg1 + 12324u), 0u, (load<U32>((arg2 + 12324u), 0u)));
    store<U32>((arg1 + 12328u), 0u, (load<U32>((arg2 + 12328u), 0u)));
    word0 = copymemory((arg1 + 12332u), (arg2 + 12332u), 76u);
    store<U32>((arg1 + 12412u), 0u, (load<U32>((arg2 + 12412u), 0u)));
    word0 = copymemory((arg1 + 12416u), (arg2 + 12416u), 148u);
    store<U8>((arg1 + 12592u), 0u, U32(load<U8>((arg2 + 12592u), 0u)));
    store<U64>((arg1 + 12584u), 0u, (load<U64>((arg2 + 12584u), 0u)));
    store<U64>(arg1, 12576, load<U64>(arg2, 12576));
    value2 = arg2 + 12604u;
    store<U32>((arg1 + 12604u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 12596, load<U64>(arg2, 12596));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 12596, 0ull);
    store<U64>((arg1 + 12616u), 0u, (load<U64>((arg2 + 12616u), 0u)));
    store<U64>(arg1, 12608, load<U64>(arg2, 12608));
    store<U8>((arg1 + 12640u), 0u, U32(load<U8>((arg2 + 12640u), 0u)));
    store<U64>((arg1 + 12632u), 0u, (load<U64>((arg2 + 12632u), 0u)));
    store<U64>(arg1, 12624, load<U64>(arg2, 12624));
    store<U64>(arg1, 12644, load<U64>(arg2, 12644));
    value2 = arg2 + 12652u;
    store<U32>((arg1 + 12652u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 12644, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 12664u), 0u, (load<U64>((arg2 + 12664u), 0u)));
    store<U64>(arg1, 12656, load<U64>(arg2, 12656));
    store<U32>(arg1, 12676, load<U32>(arg2, 12676));
    word0 = copymemory((arg1 + 12680u), (arg2 + 12680u), 108u);
    store<U8>(arg1, 12788, U32(load<U8>(arg2, 12788)));
    store<U32>((recordwriters367((arg1 + 12800u), (arg2 + 12800u))), 0u, 4428252u);
    store<U16>(arg1, 13428, U32(load<U16>(arg2, 13428)));
    store<U16>(arg1, 13436, U32(load<U16>(arg2, 13436)));
    store<U8>((arg1 + 13456u), 0u, U32(load<U8>((arg2 + 13456u), 0u)));
    store<U64>((arg1 + 13448u), 0u, (load<U64>((arg2 + 13448u), 0u)));
    store<U64>(arg1, 13440, load<U64>(arg2, 13440));
    value2 = arg2 + 13468u;
    store<U32>((arg1 + 13468u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 13460, load<U64>(arg2, 13460));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 13460, 0ull);
    store<U64>((arg1 + 13480u), 0u, (load<U64>((arg2 + 13480u), 0u)));
    store<U64>(arg1, 13472, load<U64>(arg2, 13472));
    store<U32>(arg1, 13492, load<U32>(arg2, 13492));
    word0 = copymemory((arg1 + 13496u), (arg2 + 13496u), 108u);
    store<U32>(arg1, 13612, load<U32>(arg2, 13612));
    word0 = copymemory((arg1 + 13616u), (arg2 + 13616u), 148u);
    store<U32>(arg1, 13772, load<U32>(arg2, 13772));
    word0 = copymemory((arg1 + 13776u), (arg2 + 13776u), 108u);
    return arg1;
}

// 原函式 1489
U32 buffers1489(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>((recordwriters367((arg1 + 8u), (arg2 + 8u))), 0u, 4428252u);
    store<U16>(arg1, 636, U32(load<U16>(arg2, 636)));
    store<U64>(arg1, 640, load<U64>(arg2, 640));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U8>(arg1, 664, U32(load<U8>(arg2, 664)));
    store<U8>(arg1, 684, U32(load<U8>(arg2, 684)));
    store<U64>(arg1, 676, load<U64>(arg2, 676));
    store<U64>(arg1, 668, load<U64>(arg2, 668));
    store<U32>(arg1, 696, load<U32>(arg2, 696));
    store<U64>(arg1, 688, load<U64>(arg2, 688));
    store<U32>(arg2, 696, 0u);
    store<U64>(arg2, 688, 0ull);
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U32>(arg1, 724, load<U32>(arg2, 724));
    word0 = copymemory((arg1 + 728u), (arg2 + 728u), 148u);
    store<U8>(arg1, 880, U32(load<U8>(arg2, 880)));
    store<U32>(arg1, 892, load<U32>(arg2, 892));
    word0 = copymemory((arg1 + 896u), (arg2 + 896u), 108u);
    return arg1;
}

// 原函式 1490
U32 buffers1490(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>((recordwriters367((arg1 + 8u), (arg2 + 8u))), 0u, 4428252u);
    store<U16>(arg1, 636, U32(load<U16>(arg2, 636)));
    store<U64>(arg1, 640, load<U64>(arg2, 640));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U8>(arg1, 664, U32(load<U8>(arg2, 664)));
    store<U8>(arg1, 684, U32(load<U8>(arg2, 684)));
    store<U64>(arg1, 676, load<U64>(arg2, 676));
    store<U64>(arg1, 668, load<U64>(arg2, 668));
    store<U32>(arg1, 696, load<U32>(arg2, 696));
    store<U64>(arg1, 688, load<U64>(arg2, 688));
    store<U32>(arg2, 696, 0u);
    store<U64>(arg2, 688, 0ull);
    store<U64>(arg1, 708, load<U64>(arg2, 708));
    store<U64>(arg1, 700, load<U64>(arg2, 700));
    store<U32>(arg1, 724, load<U32>(arg2, 724));
    word0 = copymemory((arg1 + 728u), (arg2 + 728u), 148u);
    store<U8>(arg1, 1000, 0u);
    store<U8>(arg1, 896, 0u);
    store<U32>(arg1, 892, 1u);
    return arg1;
}

// 原函式 1571
void buffers1571(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0, value11 = 0, value12 = 0, wide1;
    value4 = load<U32>(arg2, 4);
    value5 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 12);
    value2 = 10469921u;
    word0 = arg1;
repeat5:;
    value9 = value2 & value7;
    value11 = load<U64>((value5 + value9), 0u);
    value12 = value11 & 9259542123273814144ull;
    value10 = (value12 ^ 9259542123273814144ull) & ((value11 ^ 3038287259199220266ull) - 72340172838076673ull);
    if (!U32(!value10)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + value9) & value7;
            value2 = value4 + (value3 << 5);
            word1 = load<U32>(value2, 4);
            value6 = load<U8>(value2, 11);
            word2 = value6;
            value6 = S32(S8(value6)) < 0;
            if ((value6 ? word1 : word2) == 7u) {
                word1 = load<U32>(value2, 0);
                if (!(comparebytes((value6 ? word1 : value2), 381126u, 7u))) goto done6;
            }
            value10 = (value10 - 1ull) & value10;
            wide1 = value10;
        } while (wide1 != 0ull);
    }
    if (!((value12 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
        value8 = value8 + 8u;
        value2 = value8 + value9;
        goto repeat5;
    done6:;
        if (value3 != 4294967295u) goto done3;
    }
    value3 = claimtextvalueslot(arg2, 1340149930u);
    value2 = load<U32>(arg2, 4) + (value3 << 5);
    store<U32>(value2, 0, load<U32>(381126u, 0));
    store<U8>(value2, 11, 7u);
    store<U32>(value2, 16, 0u);
    store<U8>(value2, 7, 0u);
    store<U32>(value2, 3, load<U32>(381129u, 0));
    store<U8>((value3 + load<U32>(arg2, 0)), 0u, 42u);
    word1 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 12);
    store<U8>((word1 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, 42u);
    value5 = value3 + load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    word1 = 1u;
    goto done2;
done3:;
    value5 = value3 + value5;
    word1 = 0u;
done2:;
    store<U8>(word0, 8, word1);
    store<U32>(arg1, 0, value5);
    store<U32>(arg1, 4, (value4 + (value3 << 5)));
}

// 原函式 1615
void buffers1615(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, scratch6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, word0, word1, word2;
    U64 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, wide0;
    U64 wide1;
    frame = clientmem::pushframe(48);
    if (!(!load<U8>(5721044u, 0))) goto branch2;
    scratch6 = clientmem::pushframe(144);
    store<U8>(scratch6, 140, 4u);
    store<U32>(scratch6, 136, 3u);
    store<U8>(scratch6, 128, 9u);
    store<U32>(scratch6, 124, 1u);
    store<U8>(scratch6, 116, 8u);
    store<U32>(scratch6, 112, 1u);
    store<U8>(scratch6, 104, 7u);
    store<U32>(scratch6, 100, 1u);
    store<U8>(scratch6, 92, 6u);
    store<U32>(scratch6, 88, 1u);
    store<U8>(scratch6, 80, 5u);
    store<U32>(scratch6, 76, 1u);
    store<U8>(scratch6, 68, 4u);
    store<U32>((scratch6 + 64u), 0u, 1u);
    store<U8>(scratch6, 56, 3u);
    store<U32>(scratch6, 52, 1u);
    store<U8>(scratch6, 44, 2u);
    store<U32>(scratch6, 40, 1u);
    store<U8>(scratch6, 32, 1u);
    store<U32>(scratch6, 28, 2u);
    store<U8>(scratch6, 20, 1u);
    store<U32>(scratch6, 16, 1u);
    store<U32>(scratch6, 132, 392748u);
    store<U32>(scratch6, 120, 380624u);
    store<U32>(scratch6, 108, 372064u);
    store<U32>(scratch6, 96, 378082u);
    store<U32>(scratch6, 84, 367042u);
    store<U32>(scratch6, 72, 384970u);
    store<U32>(scratch6, 60, 386045u);
    store<U32>(scratch6, 48, 398597u);
    store<U32>(scratch6, 36, 380621u);
    store<U32>(scratch6, 24, 381972u);
    store<U32>(scratch6, 12, 384400u);
    store<U8>(scratch6, 8, 0u);
    store<U32>(scratch6, 4, 1u);
    store<U32>(scratch6, 0, 401648u);
    store<U32>(5721024u, 0, 4545280u);
    store<U32>(5721028u, 0, 0u);
    store<U32>(5721032u, 0, 0u);
    store<U32>(5721036u, 0, 0u);
    store<U32>(5721040u, 0, 0u);
    owners1614(15u);
repeat3:;
    value9 = scratch6 + (value12 * 12u);
    value19 = load<U64>(value9, 0);
    value8 = U32(value19);
    value17 = value19 >> (32ull & 63);
    value2 = U32(value17);
    word0 = value2;
    if (word0 < 4u) {
        value5 = value2;
        value3 = value5;
        word0 = value3;
        goto done4;
    }
    value3 = value2 - 4u;
    if (value3 & 4u) {
        value5 = value2;
        goto done6;
    }
    value4 = load<U32>(value8, 0) * 1540483477u;
    value5 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value8 = value8 + 4u;
    value2 = value3;
done6:;
    if (value3 < 4u) goto done4;
    do {
        value4 = load<U32>(value8, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value8, 0) * 1540483477u;
        value5 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value8 = value8 + 8u;
        value2 = value2 - 8u;
        value3 = value2;
        word0 = value3;
    } while (value2 > 3u);
done4:;
    switch ((value3 - 1u)) {
        case 0: goto done10;
        case 1: goto done11;
        case 2: goto done12;
        default: goto done9;
    }
done12:;
    value5 = (U32(load<U8>(value8, 2)) << 16) ^ value5;
done11:;
    value5 = (U32(load<U8>(value8, 1)) << 8) ^ value5;
done10:;
    value5 = (value5 ^ U32(load<U8>(value8, 0))) * 1540483477u;
done9:;
    value2 = ((value5 >> 13) ^ value5) * 1540483477u;
    value18 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value20 = (value18 >> (32ull & 63)) ^ value18;
    value18 = (value20 & 127ull) * 72340172838076673ull;
    value4 = U32(value20);
    value3 = value4 >> 7;
    value2 = 0u;
    value5 = load<U32>(5721028u, 0);
    value13 = load<U32>(5721024u, 0);
    value8 = load<U32>(5721036u, 0);
    value7 = U32(value17);
    if (value7) {
        value14 = U32(value19);
    repeat17:;
        value11 = value3 & value8;
        value20 = load<U64>((value13 + value11), 0u);
        value17 = value20 ^ value18;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value11) & value8;
                value21 = load<U64>((value5 + (value3 * 12u)), 0u);
                if (value7 == (U32((value21 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value21), value14, value7)) goto done15;
                }
                value17 = (value17 - 1ull) & value17;
                wide0 = value17;
            } while (wide0 != 0ull);
        }
        word0 = ((value20 & ((value20 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done14;
        value2 = value2 + 8u;
        value3 = value2 + value11;
        goto repeat17;
    }
repeat21:;
    value7 = value3 & value8;
    value20 = load<U64>((value13 + value7), 0u);
    value17 = value20 ^ value18;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value7) & value8;
            if ((load<U64>((value5 + (value3 * 12u)), 0u)) < 4294967296ull) goto done15;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (!U32(!wide0));
    }
    word0 = ((value20 & ((value20 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done14;
    value2 = value2 + 8u;
    value3 = value2 + value7;
    goto repeat21;
done15:;
    if (!(value3 != 4294967295u)) {
    done14:;
        value2 = recordwriters2564(value4);
        value5 = load<U32>(5721028u, 0);
        value3 = value5 + (value2 * 12u);
        store<U64>(value3, 0, value19);
        store<U8>(value3, 8, U32(load<U8>(value9, 8)));
        value13 = load<U32>(5721024u, 0);
        value4 = value4 & 127u;
        store<U8>((value2 + value13), 0u, value4);
        value8 = load<U32>(5721036u, 0);
        store<U8>((value13 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value4);
    }
    ++value12;
    word0 = value12;
    if (word0 != 12u) goto repeat3;
    value12 = 0u;
repeat24:;
    if ((value12 & 255u) > 9u) {
        value2 = 418247u;
        value17 = 4295385543ull;
        value7 = 1u;
        value11 = 418247u;
        value3 = 1u;
        goto done26;
    }
    value2 = S32((value12 << 24)) >> (22 & 31);
    value7 = load<U32>((value2 + 4559492u), 0u);
    value17 = U64(value7) << (32ull & 63);
    value11 = load<U32>((value2 + 4559452u), 0u);
    value19 = U64(value11);
    if (value7 < 4u) {
        value2 = value11;
        value3 = value7;
        value9 = value3;
        word0 = value9;
        goto done28;
    }
    value2 = value11;
    value4 = value7;
    value3 = value4;
    value9 = value3 - 4u;
    if (!(value9 & 4u)) {
        value2 = load<U32>(value11, 0) * 1540483477u;
        value3 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value7 * 1540483477u);
        value4 = value9;
        value2 = value11 + 4u;
    }
    if (value9 < 4u) goto done28;
    do {
        value9 = load<U32>(value2, 4) * 1540483477u;
        word0 = ((value9 >> 24) ^ value9) * 1540483477u;
        value9 = load<U32>(value2, 0) * 1540483477u;
        value3 = word0 ^ (((((value9 >> 24) ^ value9) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value2 = value2 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
    value9 = value4;
done28:;
    value17 = value17 | value19;
    switch ((value9 - 1u)) {
        case 0: goto done26;
        case 1: goto done32;
        case 2: goto done33;
        default: goto done25;
    }
done33:;
    value3 = (U32(load<U8>(value2, 2)) << 16) ^ value3;
done32:;
    value3 = (U32(load<U8>(value2, 1)) << 8) ^ value3;
done26:;
    value3 = (value3 ^ U32(load<U8>(value2, 0))) * 1540483477u;
done25:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value19 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value18 = (value19 >> (32ull & 63)) ^ value19;
    value19 = (value18 & 127ull) * 72340172838076673ull;
    value4 = U32(value18);
    value3 = value4 >> 7;
    value2 = 0u;
    value9 = U32((value17 >> (32ull & 63)));
    if (value9) {
        value16 = U32(value17);
    repeat38:;
        value14 = value3 & value8;
        value18 = load<U64>((value13 + value14), 0u);
        value17 = value18 ^ value19;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value14) & value8;
                value20 = load<U64>((value5 + (value3 * 12u)), 0u);
                if (value9 == (U32((value20 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value20), value16, value9)) goto done36;
                }
                value17 = (value17 - 1ull) & value17;
                wide0 = value17;
            } while (wide0 != 0ull);
        }
        word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done35;
        value2 = value2 + 8u;
        value3 = value2 + value14;
        goto repeat38;
    }
repeat42:;
    value9 = value3 & value8;
    value18 = load<U64>((value13 + value9), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value9) & value8;
            if ((load<U64>((value5 + (value3 * 12u)), 0u)) < 4294967296ull) goto done36;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (!U32(!wide0));
    }
    word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done35;
    value2 = value2 + 8u;
    value3 = value2 + value9;
    goto repeat42;
done36:;
    if (!(value3 != 4294967295u)) {
    done35:;
        value2 = recordwriters2564(value4);
        value5 = load<U32>(5721028u, 0);
        value3 = value5 + (value2 * 12u);
        store<U8>(value3, 8, value12);
        store<U32>(value3, 4, value7);
        store<U32>(value3, 0, value11);
        value13 = load<U32>(5721024u, 0);
        value4 = value4 & 127u;
        store<U8>((value2 + value13), 0u, value4);
        value8 = load<U32>(5721036u, 0);
        store<U8>((value13 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value4);
    }
    ++value12;
    word0 = value12;
    if (word0 != 10u) goto repeat24;
    clientmem::popframe(scratch6, 144);
    store<U8>(5721044u, 0, 1u);
branch2:;
    value4 = load<U32>(arg2, 0);
    value2 = load<U32>(arg2, 4);
    value3 = value4 + value2;
    word0 = arg1;
    if (!value2) goto done49;
    value2 = value4;
    do {
        value5 = load<U8>(value2, 0);
        if (!(value5 == 48u)) goto branch51;
        ++value2;
        word1 = value2;
    } while (word1 != value3);
    goto done49;
branch51:;
    if (value2 == value3) goto done49;
    if (!(((value5 - 48u) & 255u) < 10u)) {
        value3 = value2;
    done49:;
        value2 = 0u;
        if (value3 == value4) goto done47;
        goto done46;
    }
    value4 = 10u;
    do {
        value5 = U32(load<U8>(value2, 0)) - 48u;
        if ((value5 & 255u) >= 10u) {
            value5 = load<U32>((frame + (value4 << 2)), 0u);
            goto done53;
        }
        --value4;
        store<U32>((frame + (value4 << 2)), 0u, value5);
        ++value2;
        word1 = value2;
        if (word1 == value3) goto done53;
    } while (value4);
done53:;
    if (S32(value4) > 7) goto done55;
    value7 = value4 + 1u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 2u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 100u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 3u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 1000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 4u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 5u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 100000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 6u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 1000000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 7u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10000000u) + value5;
    if (value7 == 8u) goto done55;
    value5 = ((load<U32>(((value4 << 2) + frame), 32u)) * 100000000u) + value5;
done55:;
    wide1 = load<U32>(frame, 36);
    value17 = wide1 * U64(load<U32>((((0u - value4) << 2) + 4610164u), 0u));
    value4 = U32(value17);
    value2 = value2 - U32((U32((value17 >> (32ull & 63)))) != 0u);
    word2 = value2;
    if (value3 != word2) {
        if (((U32(load<U8>(value2, 0)) - 48u) & 255u) < 10u) goto done47;
        if (value4 <= (value5 ^ 4294967295u)) goto done56;
        goto done47;
    }
    if (value4 > (value5 ^ 4294967295u)) goto done47;
done56:;
    value2 = value4 + value5;
    word1 = value2;
    if (word1 <= 9u) goto done46;
done47:;
    value17 = load<U64>(arg2, 0);
    value7 = U32(value17);
    value5 = U32((value17 >> (32ull & 63)));
    if (value5 < 4u) {
        value2 = value7;
        value3 = value5;
        value4 = value3;
        word1 = value4;
        goto done58;
    }
    value4 = value5 - 4u;
    word1 = value4;
    if (word1 & 4u) {
        arg2 = value5;
        value3 = arg2;
        word1 = value3;
        word1 = value7;
        goto done60;
    }
    arg2 = load<U32>(value7, 0) * 1540483477u;
    value3 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value5 * 1540483477u);
    arg2 = value4;
    word1 = value7 + 4u;
done60:;
    value2 = word1;
    if (value4 < 4u) goto done58;
    value4 = arg2;
    do {
        arg2 = load<U32>(value2, 4) * 1540483477u;
        word1 = ((arg2 >> 24) ^ arg2) * 1540483477u;
        arg2 = load<U32>(value2, 0) * 1540483477u;
        value3 = word1 ^ (((((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value2 = value2 + 8u;
        value4 = value4 - 8u;
        word1 = value4;
    } while (word1 > 3u);
done58:;
    switch ((value4 - 1u)) {
        case 0: goto done64;
        case 1: goto done65;
        case 2: goto done66;
        default: goto done63;
    }
done66:;
    value3 = (U32(load<U8>(value2, 2)) << 16) ^ value3;
done65:;
    value3 = (U32(load<U8>(value2, 1)) << 8) ^ value3;
done64:;
    value3 = (value3 ^ U32(load<U8>(value2, 0))) * 1540483477u;
done63:;
    arg2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value17 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value17 = (value17 >> (32ull & 63)) ^ value17;
    value19 = (value17 & 127ull) * 72340172838076673ull;
    value4 = U32(value17) >> 7;
    value11 = load<U32>(5721028u, 0);
    value9 = load<U32>(5721024u, 0);
    value3 = load<U32>(5721036u, 0);
    if (!value5) {
    repeat69:;
        value5 = value3 & value4;
        value18 = load<U64>((value9 + value5), 0u);
        value17 = value18 ^ value19;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value5) & value3;
                arg2 = value11 + (value4 * 12u);
                if (load<U64>(arg2, 0) < 4294967296ull) goto done67;
                value17 = (value17 - 1ull) & value17;
                wide1 = value17;
            } while (!U32(!wide1));
        }
        value2 = 0u;
        word1 = 0u;
        word2 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word2) goto done45;
        value15 = value15 + 8u;
        value4 = value15 + value5;
        goto repeat69;
    }
repeat72:;
    scratch6 = value3 & value4;
    value18 = load<U64>((value9 + scratch6), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + scratch6) & value3;
            arg2 = value11 + (value4 * 12u);
            value20 = load<U64>(arg2, 0);
            if (value5 == (U32((value20 >> (32ull & 63))))) {
                if (!comparebytes(U32(value20), value7, value5)) goto done67;
            }
            value17 = (value17 - 1ull) & value17;
            wide1 = value17;
        } while (wide1 != 0ull);
    }
    value2 = 0u;
    word1 = 0u;
    word2 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word2) goto done45;
    value15 = value15 + 8u;
    value4 = value15 + scratch6;
    goto repeat72;
done67:;
    value2 = 0u;
    word1 = 0u;
    if (value3 == value4) goto done45;
    value2 = U32(load<U8>(arg2, 8));
done46:;
    word1 = 1u;
done45:;
    store<U8>(word0, 1, word1);
    store<U8>(arg1, 0, value2);
    clientmem::popframe(frame, 48);
}

// 原函式 1692
U32 fillbytecount(U32 dest, U32 count, U32 byte) {
    return fillmemory(dest, byte & 255u, count);
}

// 原函式 1751
void buffers1751(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(256);
    if (S32(arg2) >= 2) {
        store<U32>((arg1 + (arg2 << 2)), 0u, frame);
        word1 = load<U32>(arg1, 0);
        word0 = copymemory(frame, word1, 20u);
        do {
            value4 = arg1 + (value2 << 2);
            word0 = load<U32>(value4, 0);
            ++value2;
            word1 = load<U32>((arg1 + (value2 << 2)), 0u);
            word0 = copymemory(word0, word1, 20u);
            store<U32>(value4, 0, (load<U32>(value4, 0) + 20u));
        } while (arg2 != value2);
    }
    clientmem::popframe(frame, 256);
}

// 原函式 1785
U32 buffers1785(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    U32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6;
    value16 = load<U32>(arg1, 8);
    if (U32(load<U8>(arg3, 0)) & 2u) {
        word0 = arg3;
        value5 = load<U32>(arg3, 28);
        if (value5) {
            word1 = value5;
            goto done3;
        }
        indirect814(arg3);
        store<U32>(arg3, 0, (load<U32>(arg3, 0) | 2u));
        word1 = load<U32>(arg3, 28);
    done3:;
        store<U32>(word0, 28, (word1 + 1u));
    }
    value9 = load<U32>(arg4, 0);
    value7 = load<U32>(arg1, 4);
    value11 = U32(load<U8>(value7, 9));
    value8 = load<U32>(arg4, 4);
    value12 = load<U32>(arg3, 16);
    value10 = load<U32>(arg3, 20);
    value13 = load<U32>(arg1, 52);
    value4 = load<U32>(value13, 12);
    value6 = load<U32>(arg2, 4);
    word0 = value6;
    if (!word0) goto done5;
    switch ((value11 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        case 2: goto done7;
        case 3: goto done6;
        default: goto done5;
    }
done9:;
    do {
        arg4 = 0u;
        do {
            value5 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                arg4 = arg4 + value4;
                value4 = value4 + value5;
                goto done12;
            }
            value4 = value5;
            if (!arg4) goto done4;
        done12:;
        } while (arg4 != value16);
        --value6;
    } while (value6);
    goto done5;
done8:;
    do {
        arg4 = 0u;
        do {
            value5 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                arg4 = arg4 + value4;
                value4 = value5 + (value4 << 1);
                goto done16;
            }
            value4 = value5;
            if (!arg4) goto done4;
        done16:;
        } while (arg4 != value16);
        --value6;
    } while (value6);
    goto done5;
done7:;
    do {
        arg4 = 0u;
        do {
            value5 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                arg4 = arg4 + value4;
                value4 = value5 + (value4 * 3u);
                goto done20;
            }
            value4 = value5;
            if (!arg4) goto done4;
        done20:;
        } while (arg4 != value16);
        --value6;
    } while (value6);
    goto done5;
done6:;
    do {
        arg4 = 0u;
        do {
            value5 = value4 + 4u;
            arg4 = arg4 + U32(load<U16>(value4, 0));
            value4 = load<U16>(value4, 2);
            if (value4) {
                arg4 = arg4 + value4;
                value4 = value5 + (value4 << 2);
                goto done24;
            }
            value4 = value5;
            if (!arg4) goto done4;
        done24:;
        } while (arg4 != value16);
        --value6;
    } while (value6);
done5:;
    value9 = (value10 + (value8 * value12)) + (value9 * value11);
    value6 = U32(load<U8>(value13, 79));
    value8 = load<U32>(arg2, 0);
    if (!value8) {
        word0 = load<U32>(arg2, 8);
        if (word0 == load<U32>(arg1, 8)) goto done29;
    }
    value5 = load<U32>(arg3, 4);
    arg1 = U32(load<U8>(value5, 9));
    if (!(value6 == 255u)) goto branch31;
    switch ((arg1 - 1u)) {
        case 0: goto done35;
        case 1: goto done34;
        case 2: goto done33;
        case 3: goto done32;
        default: goto done4;
    }
done35:;
    value11 = value9 - value8;
    value5 = load<U32>(arg2, 8) + value8;
    value10 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            arg1 = load<U8>(value4, 1);
            if (arg1) {
                if (S32(arg4) >= S32(value5)) goto done40;
                value4 = value8 - arg4;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    value6 = arg1;
                    goto done41;
                }
                value6 = arg1 - value4;
                word0 = value6;
                if (S32(word0) <= 0) goto done40;
            done41:;
                value7 = arg4 + value4;
                word1 = arg2 + value4;
                value4 = value5 - value7;
                word0 = copymemory((value11 + value7), word1, U32(U32(S32(value4) > S32(value6)) ? value6 : value4));
            done40:;
                arg4 = arg1 + arg4;
                value4 = arg1 + arg2;
                goto done38;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done38:;
        } while (arg4 != value16);
        value11 = value11 + load<U32>(arg3, 16);
        --value10;
    } while (value10);
    goto done4;
done34:;
    value11 = value9 - (value8 << 1);
    value5 = load<U32>(arg2, 8) + value8;
    value10 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            arg1 = load<U8>(value4, 1);
            if (arg1) {
                if (S32(arg4) >= S32(value5)) goto done47;
                value4 = value8 - arg4;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    value6 = arg1;
                    goto done48;
                }
                value6 = arg1 - value4;
                word0 = value6;
                if (S32(word0) <= 0) goto done47;
            done48:;
                value7 = arg4 + value4;
                word1 = arg2 + (value4 << 1);
                value4 = value5 - value7;
                word0 = copymemory((value11 + (value7 << 1)), word1, U32(U32(U32(S32(value4) > S32(value6)) ? value6 : value4) << 1));
            done47:;
                arg4 = arg1 + arg4;
                value4 = arg2 + (arg1 << 1);
                goto done45;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done45:;
        } while (arg4 != value16);
        value11 = value11 + load<U32>(arg3, 16);
        --value10;
    } while (value10);
    goto done4;
done33:;
    value11 = value9 + (value8 * 4294967293u);
    value5 = load<U32>(arg2, 8) + value8;
    value10 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            arg1 = load<U8>(value4, 1);
            if (arg1) {
                if (S32(arg4) >= S32(value5)) goto done54;
                value4 = value8 - arg4;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    value6 = arg1;
                    goto done55;
                }
                value6 = arg1 - value4;
                word0 = value6;
                if (S32(word0) <= 0) goto done54;
            done55:;
                value7 = arg4 + value4;
                word1 = arg2 + (value4 * 3u);
                value4 = value5 - value7;
                word0 = copymemory((value11 + (value7 * 3u)), word1, U32(U32(U32(S32(value4) > S32(value6)) ? value6 : value4) * 3u));
            done54:;
                arg4 = arg1 + arg4;
                value4 = arg2 + (arg1 * 3u);
                goto done52;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done52:;
        } while (arg4 != value16);
        value11 = value11 + load<U32>(arg3, 16);
        --value10;
    } while (value10);
    goto done4;
done32:;
    value11 = value9 - (value8 << 2);
    value5 = load<U32>(arg2, 8) + value8;
    value10 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 4u;
            arg4 = arg4 + U32(load<U16>(value4, 0));
            arg1 = load<U16>(value4, 2);
            if (arg1) {
                if (S32(arg4) >= S32(value5)) goto done61;
                value4 = value8 - arg4;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    value6 = arg1;
                    goto done62;
                }
                value6 = arg1 - value4;
                word0 = value6;
                if (S32(word0) <= 0) goto done61;
            done62:;
                value7 = arg4 + value4;
                word1 = arg2 + (value4 << 2);
                value4 = value5 - value7;
                word0 = copymemory((value11 + (value7 << 2)), word1, U32(U32(U32(S32(value4) > S32(value6)) ? value6 : value4) << 2));
            done61:;
                arg4 = arg1 + arg4;
                value4 = arg2 + (arg1 << 2);
                goto done59;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done59:;
        } while (arg4 != value16);
        value11 = value11 + load<U32>(arg3, 16);
        --value10;
    } while (value10);
    goto done4;
branch31:;
    switch ((arg1 - 2u)) {
        case 0: goto done66;
        case 1: goto done65;
        case 2: goto done64;
        default: goto done4;
    }
done66:;
    value11 = load<U32>(value5, 20);
    value13 = load<U32>(value5, 16);
    value14 = load<U32>(value5, 12);
    arg1 = value11 | (value13 | value14);
    word0 = arg1;
    if (!(word0 != 32767u)) goto branch68;
    if (arg1 != 65535u) goto done67;
    if (value13 == 2016u) goto done69;
    if (value14 == 2016u) goto done69;
    if (value11 != 2016u) goto done67;
done69:;
    value11 = value9 - (value8 << 1);
    value10 = load<U32>(arg2, 8) + value8;
    value9 = load<U32>(arg2, 12);
    if (value6 == 128u) {
        do {
            arg2 = 0u;
            do {
                value7 = value4 + 2u;
                arg2 = arg2 + U32(load<U8>(value4, 0));
                value6 = load<U8>(value4, 1);
                if (value6) {
                    if (S32(arg2) >= S32(value10)) goto done75;
                    value5 = value8 - arg2;
                    word0 = value5;
                    if (S32(word0) <= 0) {
                        value5 = 0u;
                        arg4 = value6;
                        goto done76;
                    }
                    arg4 = value6 - value5;
                    word0 = arg4;
                    if (S32(word0) <= 0) goto done75;
                done76:;
                    arg1 = arg2 + value5;
                    value4 = value10 - arg1;
                    value4 = U32(U32(S32(arg4) < S32(value4)) ? arg4 : value4);
                    arg4 = value11 + (arg1 << 1);
                    word0 = arg4;
                    value5 = value7 + (value5 << 1);
                    word1 = value5;
                    if ((word0 ^ word1) & 3u) {
                        if (!value4) goto done75;
                        if (value4 & 1u) {
                            arg1 = load<U16>(arg4, 0);
                            value12 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((arg1 & 63454u) + (value12 & 63454u)) >> 1) + ((arg1 & value12) & 2081u)));
                            arg4 = arg4 + 2u;
                            value5 = value5 + 2u;
                            word0 = value4 - 1u;
                            goto done79;
                        }
                        word0 = value4;
                    done79:;
                        arg1 = word0;
                        if (value4 == 1u) goto done75;
                        do {
                            value4 = load<U16>(arg4, 0);
                            value12 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((value4 & 63454u) + (value12 & 63454u)) >> 1) + ((value4 & value12) & 2081u)));
                            value4 = load<U16>(arg4, 2);
                            value12 = load<U16>(value5, 2);
                            store<U16>(arg4, 2, ((((value4 & 63454u) + (value12 & 63454u)) >> 1) + ((value4 & value12) & 2081u)));
                            arg4 = arg4 + 4u;
                            value5 = value5 + 4u;
                            arg1 = arg1 - 2u;
                        } while (arg1);
                        goto done75;
                    }
                    if (value5 & 3u) {
                        arg1 = load<U16>(arg4, 0);
                        value12 = load<U16>(value5, 0);
                        store<U16>(arg4, 0, ((((arg1 & 63454u) + (value12 & 63454u)) >> 1) + ((arg1 & value12) & 2081u)));
                        --value4;
                        value5 = value5 + 2u;
                        arg4 = arg4 + 2u;
                    }
                    if (value4 < 2u) {
                        arg1 = value4;
                        goto done82;
                    }
                    arg1 = value4 - 2u;
                    word0 = arg1;
                    if (!(word0 & 2u)) {
                        value4 = load<U32>(value5, 0);
                        value12 = load<U32>(arg4, 0);
                        word1 = (((value4 & value12) & 136382497u) + ((value4 >> 1) & 2079292399u)) + ((value12 >> 1) & 2079292399u);
                        store<U32>(arg4, 0, word1);
                        value5 = value5 + 4u;
                        value4 = arg1;
                        arg4 = arg4 + 4u;
                    }
                    if (arg1 < 2u) goto done82;
                    do {
                        arg1 = load<U32>(value5, 0);
                        value12 = load<U32>(arg4, 0);
                        word1 = (((arg1 & value12) & 136382497u) + ((arg1 >> 1) & 2079292399u)) + ((value12 >> 1) & 2079292399u);
                        store<U32>(arg4, 0, word1);
                        arg1 = load<U32>(value5, 4);
                        value12 = load<U32>(arg4, 4);
                        word1 = (((arg1 & value12) & 136382497u) + ((arg1 >> 1) & 2079292399u)) + ((value12 >> 1) & 2079292399u);
                        store<U32>(arg4, 4, word1);
                        arg4 = arg4 + 8u;
                        value5 = value5 + 8u;
                        value4 = value4 - 4u;
                        arg1 = value4;
                        word0 = arg1;
                    } while (value4 > 1u);
                done82:;
                    if (!arg1) goto done75;
                    word0 = arg4;
                    arg1 = load<U16>(arg4, 0);
                    arg4 = load<U16>(value5, 0);
                    store<U16>(word0, 0, ((((arg1 & 63454u) + (arg4 & 63454u)) >> 1) + ((arg1 & arg4) & 2081u)));
                done75:;
                    arg2 = arg2 + value6;
                    value4 = value7 + (value6 << 1);
                    goto done73;
                }
                value4 = value7;
                if (!arg2) goto done4;
            done73:;
            } while (arg2 != value16);
            value11 = value11 + load<U32>(arg3, 16);
            --value9;
        } while (value9);
        goto done4;
    }
    value7 = value6 >> 3;
    do {
        arg1 = 0u;
        do {
            value6 = value4 + 2u;
            arg1 = arg1 + U32(load<U8>(value4, 0));
            arg2 = load<U8>(value4, 1);
            if (arg2) {
                if (S32(arg1) >= S32(value10)) goto done90;
                arg4 = value8 - arg1;
                word0 = arg4;
                if (S32(word0) <= 0) {
                    arg4 = 0u;
                    value5 = arg2;
                    goto done91;
                }
                value5 = arg2 - arg4;
                word0 = value5;
                if (S32(word0) <= 0) goto done90;
            done91:;
                value4 = arg1 + arg4;
                value13 = value10 - value4;
                value13 = U32(S32(value5) < S32(value13)) ? value5 : value13;
                word0 = value13;
                if (S32(word0) <= 0) goto done90;
                value5 = value6 + (arg4 << 1);
                arg4 = value11 + (value4 << 1);
                value4 = 0u;
                do {
                    value14 = load<U16>(value5, 0);
                    word1 = ((value14 << 16) | value14) & 132184095u;
                    value14 = load<U16>(arg4, 0);
                    value14 = ((value14 << 16) | value14) & 132184095u;
                    value14 = ((((word1 - value14) * value7) >> 5) + value14) & 132184095u;
                    store<U16>(arg4, 0, ((value14 >> 16) | value14));
                    arg4 = arg4 + 2u;
                    value5 = value5 + 2u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value13);
            done90:;
                arg1 = arg1 + arg2;
                value4 = value6 + (arg2 << 1);
                goto done88;
            }
            value4 = value6;
            if (!arg1) goto done4;
        done88:;
        } while (arg1 != value16);
        value11 = value11 + value12;
        --value9;
    } while (value9);
    goto done4;
branch68:;
    if (value13 == 992u) goto done94;
    if (value14 == 992u) goto done94;
    if (value11 != 992u) goto done67;
done94:;
    value11 = value9 - (value8 << 1);
    value10 = load<U32>(arg2, 8) + value8;
    value9 = load<U32>(arg2, 12);
    if (value6 == 128u) {
        do {
            arg2 = 0u;
            do {
                value7 = value4 + 2u;
                arg2 = arg2 + U32(load<U8>(value4, 0));
                value6 = load<U8>(value4, 1);
                if (value6) {
                    if (S32(arg2) >= S32(value10)) goto done100;
                    value5 = value8 - arg2;
                    word0 = value5;
                    if (S32(word0) <= 0) {
                        value5 = 0u;
                        arg4 = value6;
                        goto done101;
                    }
                    arg4 = value6 - value5;
                    word0 = arg4;
                    if (S32(word0) <= 0) goto done100;
                done101:;
                    arg1 = arg2 + value5;
                    value4 = value10 - arg1;
                    value4 = U32(U32(S32(arg4) < S32(value4)) ? arg4 : value4);
                    arg4 = value11 + (arg1 << 1);
                    word0 = arg4;
                    value5 = value7 + (value5 << 1);
                    word1 = value5;
                    if ((word0 ^ word1) & 3u) {
                        if (!value4) goto done100;
                        if (value4 & 1u) {
                            arg1 = load<U16>(arg4, 0);
                            value12 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((arg1 & 64478u) + (value12 & 64478u)) >> 1) + ((arg1 & value12) & 1057u)));
                            arg4 = arg4 + 2u;
                            value5 = value5 + 2u;
                            word0 = value4 - 1u;
                            goto done104;
                        }
                        word0 = value4;
                    done104:;
                        arg1 = word0;
                        if (value4 == 1u) goto done100;
                        do {
                            value4 = load<U16>(arg4, 0);
                            value12 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((value4 & 64478u) + (value12 & 64478u)) >> 1) + ((value4 & value12) & 1057u)));
                            value4 = load<U16>(arg4, 2);
                            value12 = load<U16>(value5, 2);
                            store<U16>(arg4, 2, ((((value4 & 64478u) + (value12 & 64478u)) >> 1) + ((value4 & value12) & 1057u)));
                            arg4 = arg4 + 4u;
                            value5 = value5 + 4u;
                            arg1 = arg1 - 2u;
                        } while (arg1);
                        goto done100;
                    }
                    if (value5 & 3u) {
                        arg1 = load<U16>(arg4, 0);
                        value12 = load<U16>(value5, 0);
                        store<U16>(arg4, 0, ((((arg1 & 64478u) + (value12 & 64478u)) >> 1) + ((arg1 & value12) & 1057u)));
                        --value4;
                        value5 = value5 + 2u;
                        arg4 = arg4 + 2u;
                    }
                    if (value4 < 2u) {
                        arg1 = value4;
                        goto done107;
                    }
                    arg1 = value4 - 2u;
                    word0 = arg1;
                    if (!(word0 & 2u)) {
                        value4 = load<U32>(value5, 0);
                        value12 = load<U32>(arg4, 0);
                        word1 = (((value4 & value12) & 69272609u) + ((value4 >> 1) & 2112847343u)) + ((value12 >> 1) & 2112847343u);
                        store<U32>(arg4, 0, word1);
                        value5 = value5 + 4u;
                        value4 = arg1;
                        arg4 = arg4 + 4u;
                    }
                    if (arg1 < 2u) goto done107;
                    do {
                        arg1 = load<U32>(value5, 0);
                        value12 = load<U32>(arg4, 0);
                        word1 = (((arg1 & value12) & 69272609u) + ((arg1 >> 1) & 2112847343u)) + ((value12 >> 1) & 2112847343u);
                        store<U32>(arg4, 0, word1);
                        arg1 = load<U32>(value5, 4);
                        value12 = load<U32>(arg4, 4);
                        word1 = (((arg1 & value12) & 69272609u) + ((arg1 >> 1) & 2112847343u)) + ((value12 >> 1) & 2112847343u);
                        store<U32>(arg4, 4, word1);
                        arg4 = arg4 + 8u;
                        value5 = value5 + 8u;
                        value4 = value4 - 4u;
                        arg1 = value4;
                        word0 = arg1;
                    } while (value4 > 1u);
                done107:;
                    if (!arg1) goto done100;
                    word0 = arg4;
                    arg1 = load<U16>(arg4, 0);
                    arg4 = load<U16>(value5, 0);
                    store<U16>(word0, 0, ((((arg1 & 64478u) + (arg4 & 64478u)) >> 1) + ((arg1 & arg4) & 1057u)));
                done100:;
                    arg2 = arg2 + value6;
                    value4 = value7 + (value6 << 1);
                    goto done98;
                }
                value4 = value7;
                if (!arg2) goto done4;
            done98:;
            } while (arg2 != value16);
            value11 = value11 + load<U32>(arg3, 16);
            --value9;
        } while (value9);
        goto done4;
    }
    value7 = value6 >> 3;
    do {
        arg1 = 0u;
        do {
            value6 = value4 + 2u;
            arg1 = arg1 + U32(load<U8>(value4, 0));
            arg2 = load<U8>(value4, 1);
            if (arg2) {
                if (S32(arg1) >= S32(value10)) goto done115;
                arg4 = value8 - arg1;
                word0 = arg4;
                if (S32(word0) <= 0) {
                    arg4 = 0u;
                    value5 = arg2;
                    goto done116;
                }
                value5 = arg2 - arg4;
                word0 = value5;
                if (S32(word0) <= 0) goto done115;
            done116:;
                value4 = arg1 + arg4;
                value13 = value10 - value4;
                value13 = U32(S32(value5) < S32(value13)) ? value5 : value13;
                word0 = value13;
                if (S32(word0) <= 0) goto done115;
                value5 = value6 + (arg4 << 1);
                arg4 = value11 + (value4 << 1);
                value4 = 0u;
                do {
                    value14 = load<U16>(value5, 0);
                    word1 = ((value14 << 16) | value14) & 65043487u;
                    value14 = load<U16>(arg4, 0);
                    value14 = ((value14 << 16) | value14) & 65043487u;
                    value14 = ((((word1 - value14) * value7) >> 5) + value14) & 65043487u;
                    store<U16>(arg4, 0, ((value14 >> 16) | value14));
                    arg4 = arg4 + 2u;
                    value5 = value5 + 2u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value13);
            done115:;
                arg1 = arg1 + arg2;
                value4 = value6 + (arg2 << 1);
                goto done113;
            }
            value4 = value6;
            if (!arg1) goto done4;
        done113:;
        } while (arg1 != value16);
        value11 = value11 + value12;
        --value9;
    } while (value9);
    goto done4;
done67:;
    value9 = value9 - (value8 << 1);
    value18 = load<U32>(arg2, 8) + value8;
    value20 = load<U32>(arg2, 12);
    do {
        value7 = 0u;
        do {
            arg4 = value4 + 2u;
            value7 = value7 + U32(load<U8>(value4, 0));
            arg1 = load<U8>(value4, 1);
            if (arg1) {
                if (S32(value7) >= S32(value18)) goto done123;
                value4 = value8 - value7;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    arg2 = arg1;
                    goto done124;
                }
                arg2 = arg1 - value4;
                word0 = arg2;
                if (S32(word0) <= 0) goto done123;
            done124:;
                value10 = value4 + value7;
                value15 = value18 - value10;
                value22 = U32(S32(arg2) < S32(value15)) ? arg2 : value15;
                if (S32(value22) <= 0) goto done123;
                arg2 = arg4 + (value4 << 1);
                value4 = value9 + (value10 << 1);
                value28 = load<U8>(value5, 30);
                value24 = load<U32>(((value28 << 2) + 4575584u), 0u);
                value27 = load<U8>(value5, 29);
                value23 = load<U32>(((value27 << 2) + 4575584u), 0u);
                value30 = load<U8>(value5, 28);
                value21 = load<U32>(((value30 << 2) + 4575584u), 0u);
                value31 = load<U32>(value5, 24);
                value15 = U32(load<U8>(value5, 34));
                value19 = U32(load<U8>(value5, 33));
                value17 = U32(load<U8>(value5, 32));
                value10 = 0u;
                do {
                    value25 = load<U16>(arg2, 0);
                    word1 = load<U8>((value21 + ((value14 & value25) >> (value17 & 31))), 0u);
                    value26 = load<U16>(value4, 0);
                    value29 = load<U8>((value21 + ((value14 & value26) >> (value17 & 31))), 0u);
                    word1 = ((((((word1 - value29) * value6) >> 8) + value29) >> (value30 & 31)) << (value17 & 31)) | value31;
                    word2 = load<U8>((value23 + ((value13 & value25) >> (value19 & 31))), 0u);
                    value29 = load<U8>((value23 + ((value13 & value26) >> (value19 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value29) * value6) >> 8) + value29) >> (value27 & 31)) << (value19 & 31));
                    word2 = load<U8>((value24 + ((value11 & value25) >> (value15 & 31))), 0u);
                    value25 = load<U8>((value24 + ((value11 & value26) >> (value15 & 31))), 0u);
                    store<U16>(value4, 0, (word1 | ((((((word2 - value25) * value6) >> 8) + value25) >> (value28 & 31)) << (value15 & 31))));
                    value4 = value4 + 2u;
                    arg2 = arg2 + 2u;
                    ++value10;
                    word0 = value10;
                } while (word0 != value22);
            done123:;
                value7 = arg1 + value7;
                value4 = arg4 + (arg1 << 1);
                goto done121;
            }
            value4 = arg4;
            if (!value7) goto done4;
        done121:;
        } while (value7 != value16);
        value9 = value9 + value12;
        --value20;
    } while (value20);
    goto done4;
done65:;
    value10 = value9 + (value8 * 4294967293u);
    value12 = load<U32>(arg2, 8) + value8;
    value7 = load<U32>(arg2, 12);
    do {
        value9 = 0u;
        do {
            arg4 = value4 + 2u;
            value9 = value9 + U32(load<U8>(value4, 0));
            arg1 = load<U8>(value4, 1);
            if (arg1) {
                if (S32(value9) >= S32(value12)) goto done131;
                value4 = value8 - value9;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    arg2 = arg1;
                    goto done132;
                }
                arg2 = arg1 - value4;
                word0 = arg2;
                if (S32(word0) <= 0) goto done131;
            done132:;
                value11 = value4 + value9;
                value13 = value12 - value11;
                value19 = U32(S32(arg2) < S32(value13)) ? arg2 : value13;
                if (S32(value19) <= 0) goto done131;
                arg2 = arg4 + (value4 * 3u);
                value4 = value10 + (value11 * 3u);
                value11 = 0u;
                do {
                    word1 = load<U32>(value5, 24);
                    value17 = load<U8>(value5, 28);
                    value18 = load<U32>(((value17 << 2) + 4575584u), 0u);
                    value15 = load<U32>(value5, 12);
                    word4 = load<U8>(arg2, 0);
                    word5 = U32(load<U8>(arg2, 1)) << 8;
                    value13 = word4 | (word5 | (U32(load<U8>(arg2, 2)) << 16));
                    value14 = load<U8>(value5, 32);
                    word2 = load<U8>((value18 + ((value15 & value13) >> (value14 & 31))), 0u);
                    word4 = value15;
                    word5 = load<U8>(value4, 0);
                    word6 = U32(load<U8>(value4, 1)) << 8;
                    value15 = word5 | (word6 | (U32(load<U8>(value4, 2)) << 16));
                    value18 = load<U8>((value18 + ((word4 & value15) >> (value14 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value18) * value6) >> 8) + value18) >> (value17 & 31)) << (value14 & 31));
                    value17 = load<U8>(value5, 29);
                    value18 = load<U32>(((value17 << 2) + 4575584u), 0u);
                    value20 = load<U32>(value5, 16);
                    value14 = load<U8>(value5, 33);
                    word2 = load<U8>((value18 + ((value20 & value13) >> (value14 & 31))), 0u);
                    value18 = load<U8>((value18 + ((value15 & value20) >> (value14 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value18) * value6) >> 8) + value18) >> (value17 & 31)) << (value14 & 31));
                    value14 = load<U8>(value5, 30);
                    value17 = load<U32>(((value14 << 2) + 4575584u), 0u);
                    value18 = load<U32>(value5, 20);
                    word3 = value18 & value13;
                    value13 = load<U8>(value5, 34);
                    word2 = load<U8>((value17 + (word3 >> (value13 & 31))), 0u);
                    value15 = load<U8>((value17 + ((value15 & value18) >> (value13 & 31))), 0u);
                    value13 = word1 | ((((((word2 - value15) * value6) >> 8) + value15) >> (value14 & 31)) << (value13 & 31));
                    store<U8>(value4, 0, value13);
                    store<U8>(value4, 2, (value13 >> 16));
                    store<U8>(value4, 1, (value13 >> 8));
                    value4 = value4 + 3u;
                    arg2 = arg2 + 3u;
                    ++value11;
                    word0 = value11;
                } while (word0 != value19);
            done131:;
                value9 = arg1 + value9;
                value4 = arg4 + (arg1 * 3u);
                goto done129;
            }
            value4 = arg4;
            if (!value9) goto done4;
        done129:;
        } while (value9 != value16);
        value10 = value10 + load<U32>(arg3, 16);
        --value7;
    } while (value7);
    goto done4;
done64:;
    arg1 = load<U32>(value5, 20);
    word0 = arg1;
    arg4 = load<U32>(value5, 16);
    word1 = arg4;
    value7 = load<U32>(value5, 12);
    word2 = value7;
    if ((word0 | (word1 | word2)) != 16777215u) goto done135;
    if (arg4 == 65280u) goto done136;
    if (value7 == 65280u) goto done136;
    if (arg1 != 65280u) goto done135;
done136:;
    value10 = value9 - (value8 << 2);
    value7 = load<U32>(arg2, 8) + value8;
    value9 = load<U32>(arg2, 12);
    if (value6 != 128u) goto done28;
    do {
        arg2 = 0u;
        do {
            value6 = value4 + 4u;
            arg2 = arg2 + U32(load<U16>(value4, 0));
            arg1 = load<U16>(value4, 2);
            if (arg1) {
                if (S32(arg2) >= S32(value7)) goto done141;
                arg4 = value8 - arg2;
                word0 = arg4;
                if (S32(word0) <= 0) {
                    arg4 = 0u;
                    value5 = arg1;
                    goto done142;
                }
                value5 = arg1 - arg4;
                word0 = value5;
                if (S32(word0) <= 0) goto done141;
            done142:;
                value11 = arg2 + arg4;
                value4 = value7 - value11;
                value4 = U32(S32(value4) > S32(value5)) ? value5 : value4;
                word0 = value4;
                if (S32(word0) <= 0) goto done141;
                value5 = value6 + (arg4 << 2);
                arg4 = value10 + (value11 << 2);
                if (value4 != 1u) {
                    value11 = value4 & 1u;
                    value12 = value4 & 4294967294u;
                    value4 = 0u;
                    do {
                        value13 = load<U32>(arg4, 0);
                        value14 = load<U32>(value5, 0);
                        store<U32>(arg4, 0, ((((value13 & 16711422u) + (value14 & 16711422u)) >> 1) + ((value13 & value14) & 65793u)));
                        value13 = load<U32>(arg4, 4);
                        value14 = load<U32>(value5, 4);
                        store<U32>(arg4, 4, ((((value13 & 16711422u) + (value14 & 16711422u)) >> 1) + ((value13 & value14) & 65793u)));
                        arg4 = arg4 + 8u;
                        value5 = value5 + 8u;
                        value4 = value4 + 2u;
                        word0 = value4;
                    } while (word0 != value12);
                    if (!value11) goto done141;
                }
                word0 = arg4;
                arg4 = load<U32>(arg4, 0);
                value4 = load<U32>(value5, 0);
                store<U32>(word0, 0, ((((arg4 & 16711422u) + (value4 & 16711422u)) >> 1) + ((arg4 & value4) & 65793u)));
            done141:;
                arg2 = arg1 + arg2;
                value4 = value6 + (arg1 << 2);
                goto done139;
            }
            value4 = value6;
            if (!arg2) goto done4;
        done139:;
        } while (arg2 != value16);
        value10 = value10 + load<U32>(arg3, 16);
        --value9;
    } while (value9);
    goto done4;
done135:;
    value9 = value9 - (value8 << 2);
    value15 = load<U32>(arg2, 8) + value8;
    value11 = load<U32>(arg2, 12);
    do {
        value12 = 0u;
        do {
            arg4 = value4 + 4u;
            value12 = value12 + U32(load<U16>(value4, 0));
            arg1 = load<U16>(value4, 2);
            if (arg1) {
                if (S32(value12) >= S32(value15)) goto done150;
                value4 = value8 - value12;
                word0 = value4;
                if (S32(word0) <= 0) {
                    value4 = 0u;
                    arg2 = arg1;
                    goto done151;
                }
                arg2 = arg1 - value4;
                word0 = arg2;
                if (S32(word0) <= 0) goto done150;
            done151:;
                value7 = value4 + value12;
                value10 = value15 - value7;
                value23 = U32(S32(arg2) < S32(value10)) ? arg2 : value10;
                if (S32(value23) <= 0) goto done150;
                arg2 = arg4 + (value4 << 2);
                value4 = value9 + (value7 << 2);
                value21 = load<U8>(value5, 30);
                value19 = load<U32>(((value21 << 2) + 4575584u), 0u);
                value25 = load<U8>(value5, 29);
                value17 = load<U32>(((value25 << 2) + 4575584u), 0u);
                value26 = load<U8>(value5, 28);
                value18 = load<U32>(((value26 << 2) + 4575584u), 0u);
                value7 = U32(load<U8>(value5, 34));
                value13 = U32(load<U8>(value5, 33));
                value14 = U32(load<U8>(value5, 32));
                value10 = 0u;
                do {
                    word1 = load<U32>(value5, 24);
                    value22 = load<U32>(value5, 12);
                    value20 = load<U32>(arg2, 0);
                    word2 = load<U8>((value18 + ((value22 & value20) >> (value14 & 31))), 0u);
                    value24 = load<U32>(value4, 0);
                    value22 = load<U8>((value18 + ((value22 & value24) >> (value14 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value22) * value6) >> 8) + value22) >> (value26 & 31)) << (value14 & 31));
                    value22 = load<U32>(value5, 16);
                    word2 = load<U8>((value17 + ((value22 & value20) >> (value13 & 31))), 0u);
                    value22 = load<U8>((value17 + ((value22 & value24) >> (value13 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value22) * value6) >> 8) + value22) >> (value25 & 31)) << (value13 & 31));
                    word3 = value20;
                    value20 = load<U32>(value5, 20);
                    word2 = load<U8>((value19 + ((word3 & value20) >> (value7 & 31))), 0u);
                    value20 = load<U8>((value19 + ((value20 & value24) >> (value7 & 31))), 0u);
                    store<U32>(value4, 0, (word1 | ((((((word2 - value20) * value6) >> 8) + value20) >> (value21 & 31)) << (value7 & 31))));
                    value4 = value4 + 4u;
                    arg2 = arg2 + 4u;
                    ++value10;
                    word0 = value10;
                } while (word0 != value23);
            done150:;
                value12 = arg1 + value12;
                value4 = arg4 + (arg1 << 2);
                goto done148;
            }
            value4 = arg4;
            if (!value12) goto done4;
        done148:;
        } while (value12 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --value11;
    } while (value11);
    goto done4;
done29:;
    if (!(value6 == 255u)) goto branch154;
    switch ((value11 - 1u)) {
        case 0: goto done158;
        case 1: goto done157;
        case 2: goto done156;
        case 3: goto done155;
        default: goto done4;
    }
done158:;
    arg1 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                word0 = copymemory((arg4 + value9), arg2, value4);
                arg4 = arg4 + value4;
                value4 = arg2 + value4;
                goto done161;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done161:;
        } while (arg4 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --arg1;
    } while (arg1);
    goto done4;
done157:;
    arg1 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                value5 = value4 << 1;
                word0 = copymemory((value9 + (arg4 << 1)), arg2, value5);
                arg4 = arg4 + value4;
                value4 = arg2 + value5;
                goto done165;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done165:;
        } while (arg4 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --arg1;
    } while (arg1);
    goto done4;
done156:;
    arg1 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value4 = load<U8>(value4, 1);
            if (value4) {
                value5 = value4 * 3u;
                word0 = copymemory((value9 + (arg4 * 3u)), arg2, value5);
                arg4 = arg4 + value4;
                value4 = arg2 + value5;
                goto done169;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done169:;
        } while (arg4 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --arg1;
    } while (arg1);
    goto done4;
done155:;
    arg1 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg2 = value4 + 4u;
            arg4 = arg4 + U32(load<U16>(value4, 0));
            value4 = load<U16>(value4, 2);
            if (value4) {
                value5 = value4 << 2;
                word0 = copymemory((value9 + (arg4 << 2)), arg2, value5);
                arg4 = arg4 + value4;
                value4 = arg2 + value5;
                goto done173;
            }
            value4 = arg2;
            if (!arg4) goto done4;
        done173:;
        } while (arg4 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --arg1;
    } while (arg1);
    goto done4;
branch154:;
    switch ((value11 - 2u)) {
        case 0: goto done177;
        case 1: goto done176;
        case 2: goto done175;
        default: goto done4;
    }
done177:;
    value5 = load<U32>(value7, 20);
    value8 = load<U32>(value7, 16);
    value13 = load<U32>(value7, 12);
    arg1 = value5 | (value8 | value13);
    word0 = arg1;
    if (word0 != 32767u) {
        if (arg1 != 65535u) goto done178;
        if (value8 == 2016u) goto done180;
        if (value13 == 2016u) goto done180;
        if (value5 != 2016u) goto done178;
    done180:;
        value10 = load<U32>(arg2, 12);
        if (value6 == 128u) {
            do {
                value6 = 0u;
                do {
                    arg1 = value4 + 2u;
                    value6 = value6 + U32(load<U8>(value4, 0));
                    value7 = load<U8>(value4, 1);
                    if (value7) {
                        arg4 = value9 + (value6 << 1);
                        word0 = arg4;
                        if ((word0 ^ arg1) & 3u) {
                            if (!(!(value7 & 1u))) goto branch189;
                            value5 = arg1;
                            word0 = value7;
                            goto done188;
                        branch189:;
                            arg2 = load<U16>(arg4, 0);
                            value5 = load<U16>(value4, 2);
                            store<U16>(arg4, 0, ((((arg2 & 63454u) + (value5 & 63454u)) >> 1) + ((arg2 & value5) & 2081u)));
                            arg4 = arg4 + 2u;
                            value5 = value4 + 4u;
                            word0 = value7 - 1u;
                        done188:;
                            value4 = word0;
                            if (value7 == 1u) goto done186;
                        repeat190:;
                            arg2 = load<U16>(arg4, 0);
                            value8 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((arg2 & 63454u) + (value8 & 63454u)) >> 1) + ((arg2 & value8) & 2081u)));
                            arg2 = load<U16>(arg4, 2);
                            value8 = load<U16>(value5, 2);
                            store<U16>(arg4, 2, ((((arg2 & 63454u) + (value8 & 63454u)) >> 1) + ((arg2 & value8) & 2081u)));
                            arg4 = arg4 + 4u;
                            value5 = value5 + 4u;
                            value4 = value4 - 2u;
                            if (value4) goto repeat190;
                            goto done186;
                        }
                        if (!(arg1 & 3u)) {
                            value5 = arg1;
                            word0 = value7;
                            goto done192;
                        }
                        arg2 = load<U16>(arg4, 0);
                        value5 = load<U16>(value4, 2);
                        store<U16>(arg4, 0, ((((arg2 & 63454u) + (value5 & 63454u)) >> 1) + ((arg2 & value5) & 2081u)));
                        arg4 = arg4 + 2u;
                        value5 = value4 + 4u;
                        word0 = value7 - 1u;
                    done192:;
                        arg2 = word0;
                        if (word0 < 2u) {
                            value4 = arg2;
                            goto done191;
                        }
                        value4 = arg2 - 2u;
                        word0 = value4;
                        if (!(word0 & 2u)) {
                            arg2 = load<U32>(value5, 0);
                            value8 = load<U32>(arg4, 0);
                            word1 = (((arg2 & value8) & 136382497u) + ((arg2 >> 1) & 2079292399u)) + ((value8 >> 1) & 2079292399u);
                            store<U32>(arg4, 0, word1);
                            arg4 = arg4 + 4u;
                            value5 = value5 + 4u;
                            arg2 = value4;
                        }
                        if (value4 < 2u) goto done191;
                        do {
                            value4 = load<U32>(value5, 0);
                            value8 = load<U32>(arg4, 0);
                            word1 = (((value4 & value8) & 136382497u) + ((value4 >> 1) & 2079292399u)) + ((value8 >> 1) & 2079292399u);
                            store<U32>(arg4, 0, word1);
                            value4 = load<U32>(value5, 4);
                            value8 = load<U32>(arg4, 4);
                            word1 = (((value4 & value8) & 136382497u) + ((value4 >> 1) & 2079292399u)) + ((value8 >> 1) & 2079292399u);
                            store<U32>(arg4, 4, word1);
                            arg4 = arg4 + 8u;
                            value5 = value5 + 8u;
                            arg2 = arg2 - 4u;
                            value4 = arg2;
                            word0 = value4;
                        } while (arg2 > 1u);
                    done191:;
                        if (!value4) goto done186;
                        word0 = arg4;
                        arg2 = load<U16>(arg4, 0);
                        arg4 = load<U16>(value5, 0);
                        store<U16>(word0, 0, ((((arg2 & 63454u) + (arg4 & 63454u)) >> 1) + ((arg2 & arg4) & 2081u)));
                    done186:;
                        value6 = value6 + value7;
                        value4 = arg1 + (value7 << 1);
                        goto done184;
                    }
                    value4 = arg1;
                    if (!value6) goto done4;
                done184:;
                } while (value6 != value16);
                value9 = value9 + load<U32>(arg3, 16);
                --value10;
            } while (value10);
            goto done4;
        }
        value7 = value6 >> 3;
        do {
            arg2 = 0u;
            do {
                arg1 = value4 + 2u;
                arg2 = arg2 + U32(load<U8>(value4, 0));
                value6 = load<U8>(value4, 1);
                if (value6) {
                    arg4 = value9 + (arg2 << 1);
                    value4 = 0u;
                    value5 = arg1;
                    do {
                        value8 = load<U16>(value5, 0);
                        word1 = ((value8 << 16) | value8) & 132184095u;
                        value8 = load<U16>(arg4, 0);
                        value8 = ((value8 << 16) | value8) & 132184095u;
                        value8 = ((((word1 - value8) * value7) >> 5) + value8) & 132184095u;
                        store<U16>(arg4, 0, ((value8 >> 16) | value8));
                        arg4 = arg4 + 2u;
                        value5 = value5 + 2u;
                        ++value4;
                        word0 = value4;
                    } while (word0 != value6);
                    arg2 = arg2 + value6;
                    value4 = arg1 + (value6 << 1);
                    goto done199;
                }
                value4 = arg1;
                if (!arg2) goto done4;
            done199:;
            } while (arg2 != value16);
            value9 = value9 + value12;
            --value10;
        } while (value10);
        goto done4;
    }
    if (value8 == 992u) goto done202;
    if (value13 == 992u) goto done202;
    if (value5 != 992u) goto done178;
done202:;
    value10 = load<U32>(arg2, 12);
    if (value6 == 128u) {
        do {
            value6 = 0u;
            do {
                arg1 = value4 + 2u;
                value6 = value6 + U32(load<U8>(value4, 0));
                value7 = load<U8>(value4, 1);
                if (value7) {
                    arg4 = value9 + (value6 << 1);
                    word0 = arg4;
                    if ((word0 ^ arg1) & 3u) {
                        if (!(value7 & 1u)) {
                            value5 = arg1;
                            word0 = value7;
                            goto done210;
                        }
                        arg2 = load<U16>(arg4, 0);
                        value5 = load<U16>(value4, 2);
                        store<U16>(arg4, 0, ((((arg2 & 64478u) + (value5 & 64478u)) >> 1) + ((arg2 & value5) & 1057u)));
                        arg4 = arg4 + 2u;
                        value5 = value4 + 4u;
                        word0 = value7 - 1u;
                    done210:;
                        value4 = word0;
                        if (value7 == 1u) goto done208;
                        do {
                            arg2 = load<U16>(arg4, 0);
                            value8 = load<U16>(value5, 0);
                            store<U16>(arg4, 0, ((((arg2 & 64478u) + (value8 & 64478u)) >> 1) + ((arg2 & value8) & 1057u)));
                            arg2 = load<U16>(arg4, 2);
                            value8 = load<U16>(value5, 2);
                            store<U16>(arg4, 2, ((((arg2 & 64478u) + (value8 & 64478u)) >> 1) + ((arg2 & value8) & 1057u)));
                            arg4 = arg4 + 4u;
                            value5 = value5 + 4u;
                            value4 = value4 - 2u;
                        } while (value4);
                        goto done208;
                    }
                    if (!(arg1 & 3u)) {
                        value5 = arg1;
                        word0 = value7;
                        goto done214;
                    }
                    arg2 = load<U16>(arg4, 0);
                    value5 = load<U16>(value4, 2);
                    store<U16>(arg4, 0, ((((arg2 & 64478u) + (value5 & 64478u)) >> 1) + ((arg2 & value5) & 1057u)));
                    arg4 = arg4 + 2u;
                    value5 = value4 + 4u;
                    word0 = value7 - 1u;
                done214:;
                    arg2 = word0;
                    if (word0 < 2u) {
                        value4 = arg2;
                        goto done213;
                    }
                    value4 = arg2 - 2u;
                    word0 = value4;
                    if (!(word0 & 2u)) {
                        arg2 = load<U32>(value5, 0);
                        value8 = load<U32>(arg4, 0);
                        word1 = (((arg2 & value8) & 69272609u) + ((arg2 >> 1) & 2112847343u)) + ((value8 >> 1) & 2112847343u);
                        store<U32>(arg4, 0, word1);
                        arg4 = arg4 + 4u;
                        value5 = value5 + 4u;
                        arg2 = value4;
                    }
                    if (value4 < 2u) goto done213;
                    do {
                        value4 = load<U32>(value5, 0);
                        value8 = load<U32>(arg4, 0);
                        word1 = (((value4 & value8) & 69272609u) + ((value4 >> 1) & 2112847343u)) + ((value8 >> 1) & 2112847343u);
                        store<U32>(arg4, 0, word1);
                        value4 = load<U32>(value5, 4);
                        value8 = load<U32>(arg4, 4);
                        word1 = (((value4 & value8) & 69272609u) + ((value4 >> 1) & 2112847343u)) + ((value8 >> 1) & 2112847343u);
                        store<U32>(arg4, 4, word1);
                        arg4 = arg4 + 8u;
                        value5 = value5 + 8u;
                        arg2 = arg2 - 4u;
                        value4 = arg2;
                        word0 = value4;
                    } while (arg2 > 1u);
                done213:;
                    if (!value4) goto done208;
                    word0 = arg4;
                    arg2 = load<U16>(arg4, 0);
                    arg4 = load<U16>(value5, 0);
                    store<U16>(word0, 0, ((((arg2 & 64478u) + (arg4 & 64478u)) >> 1) + ((arg2 & arg4) & 1057u)));
                done208:;
                    value6 = value6 + value7;
                    value4 = arg1 + (value7 << 1);
                    goto done206;
                }
                value4 = arg1;
                if (!value6) goto done4;
            done206:;
            } while (value6 != value16);
            value9 = value9 + load<U32>(arg3, 16);
            --value10;
        } while (value10);
        goto done4;
    }
    value7 = value6 >> 3;
    do {
        arg2 = 0u;
        do {
            arg1 = value4 + 2u;
            arg2 = arg2 + U32(load<U8>(value4, 0));
            value6 = load<U8>(value4, 1);
            if (value6) {
                arg4 = value9 + (arg2 << 1);
                value4 = 0u;
                value5 = arg1;
                do {
                    value8 = load<U16>(value5, 0);
                    word1 = ((value8 << 16) | value8) & 65043487u;
                    value8 = load<U16>(arg4, 0);
                    value8 = ((value8 << 16) | value8) & 65043487u;
                    value8 = ((((word1 - value8) * value7) >> 5) + value8) & 65043487u;
                    store<U16>(arg4, 0, ((value8 >> 16) | value8));
                    arg4 = arg4 + 2u;
                    value5 = value5 + 2u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value6);
                arg2 = arg2 + value6;
                value4 = arg1 + (value6 << 1);
                goto done221;
            }
            value4 = arg1;
            if (!arg2) goto done4;
        done221:;
        } while (arg2 != value16);
        value9 = value9 + value12;
        --value10;
    } while (value10);
    goto done4;
done178:;
    value11 = load<U32>(arg2, 12);
    do {
        arg4 = 0u;
        do {
            arg1 = value4 + 2u;
            arg4 = arg4 + U32(load<U8>(value4, 0));
            value14 = load<U8>(value4, 1);
            if (value14) {
                value4 = value9 + (arg4 << 1);
                value25 = load<U8>(value7, 30);
                value18 = load<U32>(((value25 << 2) + 4575584u), 0u);
                value26 = load<U8>(value7, 29);
                value20 = load<U32>(((value26 << 2) + 4575584u), 0u);
                value22 = load<U8>(value7, 28);
                value24 = load<U32>(((value22 << 2) + 4575584u), 0u);
                value28 = load<U32>(value7, 24);
                value15 = U32(load<U8>(value7, 34));
                value19 = U32(load<U8>(value7, 33));
                value17 = U32(load<U8>(value7, 32));
                value10 = 0u;
                arg2 = arg1;
                do {
                    value23 = load<U16>(arg2, 0);
                    word1 = load<U8>((value24 + ((value13 & value23) >> (value17 & 31))), 0u);
                    value21 = load<U16>(value4, 0);
                    value27 = load<U8>((value24 + ((value13 & value21) >> (value17 & 31))), 0u);
                    word1 = ((((((word1 - value27) * value6) >> 8) + value27) >> (value22 & 31)) << (value17 & 31)) | value28;
                    word2 = load<U8>((value20 + ((value8 & value23) >> (value19 & 31))), 0u);
                    value27 = load<U8>((value20 + ((value8 & value21) >> (value19 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value27) * value6) >> 8) + value27) >> (value26 & 31)) << (value19 & 31));
                    word2 = load<U8>((value18 + ((value5 & value23) >> (value15 & 31))), 0u);
                    value23 = load<U8>((value18 + ((value5 & value21) >> (value15 & 31))), 0u);
                    store<U16>(value4, 0, (word1 | ((((((word2 - value23) * value6) >> 8) + value23) >> (value25 & 31)) << (value15 & 31))));
                    value4 = value4 + 2u;
                    arg2 = arg2 + 2u;
                    ++value10;
                    word0 = value10;
                } while (word0 != value14);
                arg4 = arg4 + value14;
                value4 = arg1 + (value14 << 1);
                goto done226;
            }
            value4 = arg1;
            if (!arg4) goto done4;
        done226:;
        } while (arg4 != value16);
        value9 = value9 + value12;
        --value11;
    } while (value11);
    goto done4;
done176:;
    value12 = load<U32>(arg2, 12);
    do {
        value10 = 0u;
        do {
            arg1 = value4 + 2u;
            value10 = value10 + U32(load<U8>(value4, 0));
            arg4 = load<U8>(value4, 1);
            if (arg4) {
                value4 = value9 + (value10 * 3u);
                value11 = 0u;
                arg2 = arg1;
                do {
                    word1 = load<U32>(value7, 24);
                    value14 = load<U8>(value7, 28);
                    value15 = load<U32>(((value14 << 2) + 4575584u), 0u);
                    value13 = load<U32>(value7, 12);
                    word4 = load<U8>(arg2, 0);
                    word5 = U32(load<U8>(arg2, 1)) << 8;
                    value5 = word4 | (word5 | (U32(load<U8>(arg2, 2)) << 16));
                    value8 = load<U8>(value7, 32);
                    word2 = load<U8>((value15 + ((value13 & value5) >> (value8 & 31))), 0u);
                    word4 = value13;
                    word5 = load<U8>(value4, 0);
                    word6 = U32(load<U8>(value4, 1)) << 8;
                    value13 = word5 | (word6 | (U32(load<U8>(value4, 2)) << 16));
                    value15 = load<U8>((value15 + ((word4 & value13) >> (value8 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value15) * value6) >> 8) + value15) >> (value14 & 31)) << (value8 & 31));
                    value14 = load<U8>(value7, 29);
                    value15 = load<U32>(((value14 << 2) + 4575584u), 0u);
                    value19 = load<U32>(value7, 16);
                    value8 = load<U8>(value7, 33);
                    word2 = load<U8>((value15 + ((value19 & value5) >> (value8 & 31))), 0u);
                    value15 = load<U8>((value15 + ((value13 & value19) >> (value8 & 31))), 0u);
                    word1 = word1 | ((((((word2 - value15) * value6) >> 8) + value15) >> (value14 & 31)) << (value8 & 31));
                    value8 = load<U8>(value7, 30);
                    value14 = load<U32>(((value8 << 2) + 4575584u), 0u);
                    value15 = load<U32>(value7, 20);
                    word3 = value15 & value5;
                    value5 = load<U8>(value7, 34);
                    word2 = load<U8>((value14 + (word3 >> (value5 & 31))), 0u);
                    value13 = load<U8>((value14 + ((value13 & value15) >> (value5 & 31))), 0u);
                    value5 = word1 | ((((((word2 - value13) * value6) >> 8) + value13) >> (value8 & 31)) << (value5 & 31));
                    store<U8>(value4, 0, value5);
                    store<U8>(value4, 2, (value5 >> 16));
                    store<U8>(value4, 1, (value5 >> 8));
                    value4 = value4 + 3u;
                    arg2 = arg2 + 3u;
                    ++value11;
                    word0 = value11;
                } while (word0 != arg4);
                value10 = arg4 + value10;
                value4 = arg1 + (arg4 * 3u);
                goto done231;
            }
            value4 = arg1;
            if (!value10) goto done4;
        done231:;
        } while (value10 != value16);
        value9 = value9 + load<U32>(arg3, 16);
        --value12;
    } while (value12);
    goto done4;
done175:;
    arg1 = load<U32>(value7, 20);
    word0 = arg1;
    arg4 = load<U32>(value7, 16);
    word1 = arg4;
    value5 = load<U32>(value7, 12);
    word2 = value5;
    if ((word0 | (word1 | word2)) != 16777215u) goto done234;
    if (arg4 == 65280u) goto done235;
    if (value5 == 65280u) goto done235;
    if (arg1 != 65280u) goto done234;
done235:;
    value11 = load<U32>(arg2, 12);
    if (!(value6 != 128u)) {
        do {
            arg2 = 0u;
            do {
                arg1 = value4 + 4u;
                arg2 = arg2 + U32(load<U16>(value4, 0));
                value6 = load<U16>(value4, 2);
                if (value6) {
                    value7 = value6 & 1u;
                    arg4 = value9 + (arg2 << 2);
                    if (value6 == 1u) {
                        value5 = arg1;
                        goto done240;
                    }
                    value8 = value6 & 65534u;
                    value4 = 0u;
                    value5 = arg1;
                    do {
                        value10 = load<U32>(arg4, 0);
                        value12 = load<U32>(value5, 0);
                        store<U32>(arg4, 0, ((((value10 & 16711422u) + (value12 & 16711422u)) >> 1) + ((value10 & value12) & 65793u)));
                        value10 = load<U32>(arg4, 4);
                        value12 = load<U32>(value5, 4);
                        store<U32>(arg4, 4, ((((value10 & 16711422u) + (value12 & 16711422u)) >> 1) + ((value10 & value12) & 65793u)));
                        arg4 = arg4 + 8u;
                        value5 = value5 + 8u;
                        value4 = value4 + 2u;
                        word0 = value4;
                    } while (word0 != value8);
                done240:;
                    if (value7) {
                        word0 = arg4;
                        arg4 = load<U32>(arg4, 0);
                        value4 = load<U32>(value5, 0);
                        store<U32>(word0, 0, ((((arg4 & 16711422u) + (value4 & 16711422u)) >> 1) + ((arg4 & value4) & 65793u)));
                    }
                    arg2 = arg2 + value6;
                    value4 = arg1 + (value6 << 2);
                    goto done238;
                }
                value4 = arg1;
                if (!arg2) goto done4;
            done238:;
            } while (arg2 != value16);
            value9 = value9 + load<U32>(arg3, 16);
            --value11;
        } while (value11);
        goto done4;
    done234:;
        value13 = load<U32>(arg2, 12);
        do {
            arg4 = 0u;
            do {
                arg1 = value4 + 4u;
                arg4 = arg4 + U32(load<U16>(value4, 0));
                value5 = load<U16>(value4, 2);
                if (value5) {
                    value4 = value9 + (arg4 << 2);
                    value20 = load<U8>(value7, 30);
                    value14 = load<U32>(((value20 << 2) + 4575584u), 0u);
                    value24 = load<U8>(value7, 29);
                    value15 = load<U32>(((value24 << 2) + 4575584u), 0u);
                    value23 = load<U8>(value7, 28);
                    value19 = load<U32>(((value23 << 2) + 4575584u), 0u);
                    value8 = U32(load<U8>(value7, 34));
                    value11 = U32(load<U8>(value7, 33));
                    value12 = U32(load<U8>(value7, 32));
                    value10 = 0u;
                    arg2 = arg1;
                    do {
                        word1 = load<U32>(value7, 24);
                        value21 = load<U32>(value7, 12);
                        value17 = load<U32>(arg2, 0);
                        word2 = load<U8>((value19 + ((value21 & value17) >> (value12 & 31))), 0u);
                        value18 = load<U32>(value4, 0);
                        value21 = load<U8>((value19 + ((value21 & value18) >> (value12 & 31))), 0u);
                        word1 = word1 | ((((((word2 - value21) * value6) >> 8) + value21) >> (value23 & 31)) << (value12 & 31));
                        value21 = load<U32>(value7, 16);
                        word2 = load<U8>((value15 + ((value21 & value17) >> (value11 & 31))), 0u);
                        value21 = load<U8>((value15 + ((value18 & value21) >> (value11 & 31))), 0u);
                        word1 = word1 | ((((((word2 - value21) * value6) >> 8) + value21) >> (value24 & 31)) << (value11 & 31));
                        word3 = value17;
                        value17 = load<U32>(value7, 20);
                        word2 = load<U8>((value14 + ((word3 & value17) >> (value8 & 31))), 0u);
                        value17 = load<U8>((value14 + ((value17 & value18) >> (value8 & 31))), 0u);
                        store<U32>(value4, 0, (word1 | ((((((word2 - value17) * value6) >> 8) + value17) >> (value20 & 31)) << (value8 & 31))));
                        value4 = value4 + 4u;
                        arg2 = arg2 + 4u;
                        ++value10;
                        word0 = value10;
                    } while (word0 != value5);
                    arg4 = arg4 + value5;
                    value4 = arg1 + (value5 << 2);
                    goto done246;
                }
                value4 = arg1;
                if (!arg4) goto done4;
            done246:;
            } while (arg4 != value16);
            value9 = value9 + load<U32>(arg3, 16);
            --value13;
        } while (value13);
        goto done4;
    done28:;
        value11 = 0u;
        goto done26;
    }
    value10 = 0u;
repeat249:;
    arg1 = value4 + 4u;
    value10 = value10 + U32(load<U16>(value4, 0));
    arg4 = load<U16>(value4, 2);
    if (arg4) {
        value5 = value9 + (value10 << 2);
        arg2 = 0u;
        value4 = arg1;
        do {
            value7 = load<U32>(value4, 0);
            value8 = load<U32>(value5, 0);
            value12 = value8 & 16711935u;
            word1 = (((((value7 & 16711935u) - value12) * value6) >> 8) + value12) & 16711935u;
            word2 = value7 & 65280u;
            value7 = value8 & 65280u;
            store<U32>(value5, 0, (word1 | (((((word2 - value7) * value6) >> 8) + value7) & 65280u)));
            value5 = value5 + 4u;
            value4 = value4 + 4u;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg4);
        value10 = arg4 + value10;
        value4 = arg1 + (arg4 << 2);
        goto done250;
    }
    value4 = arg1;
    if (!value10) goto done4;
done250:;
    if (value10 != value16) goto repeat249;
    value9 = value9 + load<U32>(arg3, 16);
    --value11;
    word0 = value11;
    if (!word0) goto done4;
    value10 = 0u;
    goto repeat249;
done26:;
repeat253:;
    arg4 = value4 + 4u;
    value11 = value11 + U32(load<U16>(value4, 0));
    arg1 = load<U16>(value4, 2);
    if (arg1) {
        if (S32(value7) <= S32(value11)) goto done256;
        value5 = value8 - value11;
        word0 = value5;
        if (S32(word0) <= 0) {
            value5 = 0u;
            value4 = arg1;
            goto done257;
        }
        value4 = arg1 - value5;
        word0 = value4;
        if (S32(word0) <= 0) goto done256;
    done257:;
        arg2 = value5 + value11;
        value12 = value7 - arg2;
        value12 = U32(S32(value4) < S32(value12)) ? value4 : value12;
        word0 = value12;
        if (S32(word0) <= 0) goto done256;
        value4 = arg4 + (value5 << 2);
        value5 = value10 + (arg2 << 2);
        arg2 = 0u;
        do {
            value13 = load<U32>(value4, 0);
            value14 = load<U32>(value5, 0);
            value15 = value14 & 16711935u;
            word1 = (((((value13 & 16711935u) - value15) * value6) >> 8) + value15) & 16711935u;
            word2 = value13 & 65280u;
            value13 = value14 & 65280u;
            store<U32>(value5, 0, (word1 | (((((word2 - value13) * value6) >> 8) + value13) & 65280u)));
            value5 = value5 + 4u;
            value4 = value4 + 4u;
            ++arg2;
            word0 = arg2;
        } while (word0 != value12);
    done256:;
        value11 = arg1 + value11;
        value4 = arg4 + (arg1 << 2);
        goto done254;
    }
    value4 = arg4;
    if (!value11) goto done4;
done254:;
    if (value11 != value16) goto repeat253;
    value10 = value10 + load<U32>(arg3, 16);
    --value9;
    word0 = value9;
    if (!word0) goto done4;
    value11 = 0u;
    goto repeat253;
done4:;
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    if (!(word0 & 2u)) goto done260;
    arg1 = load<U32>(arg3, 28);
    word0 = arg1;
    if (!word0) goto done260;
    store<U32>(arg3, 28, (arg1 - 1u));
    if (S32(arg1) > 1) goto done260;
    store<U32>(arg3, 0, (arg2 & 4294967293u));
    word0 = indirect866(arg3);
done260:;
    return 0u;
}

// 原函式 1801
U32 buffers1801(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, word0, word1;
    U32 copydest;
    frame = clientmem::pushframe(32);
    if (!arg1) {
        store<U32>(frame, 0, 384955u);
        sdlerror(399335u, frame);
        value3 = 4294967295u;
        goto done2;
    }
    if (!arg2) {
        store<U32>(frame, 16, 392844u);
        sdlerror(399335u, (frame + 16u));
        value3 = 4294967295u;
        goto done2;
    }
    if (S32(arg3) <= 0) goto done2;
    word1 = load<U32>(arg1, 208);
    if (!(!srem<S32>(arg3, word1))) {
        sdlerror(375555u, 0u);
        value3 = 4294967295u;
        goto done2;
    }
    value4 = load<U32>(arg1, 168);
    if (!value4) goto done2;
    arg1 = arg2;
    do {
        value3 = load<U32>(value4, 0);
        if (!value3) goto done7;
        word0 = arg1;
        arg1 = load<U32>(value3, 4);
        word1 = (value3 + arg1) + 12u;
        arg1 = load<U32>(value3, 0) - arg1;
        arg1 = U32(arg1 > arg3) ? arg3 : arg1;
        copydest = copymemory(word0, word1, arg1);
        store<U32>(value3, 4, (load<U32>(value3, 4) + arg1));
        store<U32>(value4, 16, (load<U32>(value4, 16) - arg1));
        arg3 = arg3 - arg1;
        word0 = load<U32>(value3, 4);
        if (word0 == load<U32>(value3, 0)) {
            store<U32>(value4, 0, load<U32>(value3, 8));
            store<U32>(value3, 8, load<U32>(value4, 8));
            store<U32>(value4, 8, value3);
        }
        arg1 = arg1 + copydest;
    } while (arg3);
    if (!(load<U32>(value4, 0))) {
    done7:;
        store<U32>(value4, 4, 0u);
    }
    value3 = arg1 - arg2;
done2:;
    clientmem::popframe(frame, 32);
    return value3;
}

// 原函式 1804
U32 buffers1804(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    if (!arg1) {
        store<U32>(frame, 0, 384955u);
        sdlerror(399335u, frame);
        value3 = 4294967295u;
        goto done2;
    }
    if (!arg2) {
        store<U32>(frame, 16, 392844u);
        sdlerror(399335u, (frame + 16u));
        value3 = 4294967295u;
        goto done2;
    }
    if (!arg3) goto done2;
    word1 = load<U32>(arg1, 196);
    if (!(!srem<S32>(arg3, word1))) {
        sdlerror(375591u, 0u);
        value3 = 4294967295u;
        goto done2;
    }
    if (load<U32>(arg1, 0)) goto done6;
    word0 = load<U32>(arg1, 216);
    if (word0 != load<U32>(arg1, 204)) goto done6;
    if (load<U32>(arg1, 84)) goto done6;
    word0 = load<U32>(arg1, 168);
    value3 = indirect1803(word0, arg2, arg3);
    goto done2;
done6:;
    if (S32(arg3) <= 0) goto done2;
    do {
        value4 = load<U32>(arg1, 180);
        value3 = load<U32>(arg1, 184);
        if (value3) goto done8;
        if (S32(arg3) < S32(value4)) goto done8;
        value3 = indirect1802(arg1, arg2, arg3);
        goto done2;
    done8:;
        if (S32(value4) > S32((arg3 + value3))) {
            word0 = load<U32>(arg1, 176) + value3;
            word0 = copymemory(word0, arg2, arg3);
            store<U32>(arg1, 184, (load<U32>(arg1, 184) + arg3));
            value3 = 0u;
            goto done2;
        }
        word0 = load<U32>(arg1, 176) + value3;
        value4 = value4 - value3;
        word0 = copymemory(word0, arg2, value4);
        store<U32>(arg1, 184, 0u);
        word1 = load<U32>(arg1, 176);
        word2 = load<U32>(arg1, 180);
        if (S32(indirect1802(arg1, word1, word2)) < 0) {
            value3 = 4294967295u;
            goto done2;
        }
        arg2 = arg2 + value4;
        value3 = 0u;
        arg3 = arg3 - value4;
        word0 = arg3;
    } while (S32(word0) > 0);
done2:;
    clientmem::popframe(frame, 32);
    return value3;
}

// 原函式 1849
void buffers1849(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U64 value12 = 0;
    frame = clientmem::pushframe(144);
    value2 = load<U32>(arg1, 244);
    store<U32>(arg1, 244, (value2 + 1u));
    if (value2) {
        word1 = load<U32>(arg1, 0);
        value4 = load<U32>(word1, 0);
        value2 = load<U32>(value4, 4);
        value5 = (0u - value2) & 7u;
        if ((value5 | 208u) > (load<U32>(value4, 8) - value2)) {
            browserhooks491(value4, 208u, 8u);
            value2 = load<U32>(value4, 4);
            value5 = (0u - value2) & 7u;
        }
        value2 = value2 + value5;
        store<U32>(value4, 4, (value2 + 208u));
        word0 = fillmemory(value2, 0u, 208u);
        goto done2;
    }
    value2 = arg1 + 8u;
done2:;
    value4 = load<U32>(arg1, 216);
    store<U32>(value2, 160, value4);
    if (value4) {
        store<U32>(value4, 156, value2);
    }
    store<U32>(arg1, 216, value2);
    store<U32>(value2, 196, 2u);
    store<U32>(value2, 184, 1065353216u);
    store<U32>(value2, 164, arg2);
    store<U32>(value2, 156, 0u);
    store<U32>(value2, 152, arg1);
    store<U8>(value2, 200, 0u);
    store<U64>(value2, 188, 0ull);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 32, value2);
    store<U64>(value2, 8, load<U64>(arg2, 0));
    store<U32>(value2, 60, 0u);
    store<U32>(value2, 48, 0u);
    store<U64>(value2, 40, 0ull);
    store<U8>(value2, 26, 0u);
    store<U16>(value2, 24, 0u);
    store<U32>(value2, 76, 1u);
    store<U64>(value2, 68, 9223372043297226753ull);
    store<U64>(value2, 80, 0ull);
    store<U16>(value2, 52, 1u);
    store<U32>(value2, 188, 1u);
    store<U16>(value2, 88, 0u);
    store<U32>(value2, 128, value2);
    arg1 = value2 + 96u;
    store<U32>(value2, 64, arg1);
    store<U32>(value2, 20, value2);
    store<U32>(value2, 16, value2);
    store<U32>(value2, 56, value2);
    store<U32>(value2, 36, value2);
    store<U64>(value2, 96, 4607182418800017408ull);
    value12 = load<U64>(arg2, 16);
    store<U32>(value2, 116, arg1);
    store<U32>(value2, 112, arg1);
    store<U64>(value2, 104, value12);
    store<U16>(value2, 148, 1u);
    store<U32>(value2, 144, 0u);
    store<U32>(value2, 140, value2);
    store<U32>(value2, 136, 0u);
    store<U32>(value2, 132, arg1);
    store<U8>(value2, 122, 0u);
    store<U16>(value2, 120, 0u);
    value6 = F64(load<F32>(arg2, 0));
    store<F64>(frame, 0, value6);
    value7 = F64(load<F32>(arg2, 4));
    store<F64>(frame, 8, value7);
    value8 = F64(load<F32>(arg2, 8));
    store<F64>(frame, 16, value8);
    value9 = F64(load<F32>(arg2, 12));
    store<F64>(frame, 24, value9);
    value10 = F64(load<F32>(arg2, 16));
    store<F64>(frame, 32, value10);
    value11 = F64(load<F32>(arg2, 20));
    store<F64>(frame, 40, value11);
    store<F64>(frame, 136, value11);
    store<F64>(frame, 120, value9);
    store<F64>(frame, 128, value10);
    store<F64>(frame, 112, value8);
    store<F64>(frame, 104, value7);
    store<F64>(frame, 96, value6);
    recordwriters1848((frame + 64u), (frame + 96u), frame);
    value6 = load<F64>(frame, 64);
    value7 = load<F64>(frame, 72);
    value8 = load<F64>(frame, 80);
    store<F32>(value2, 180, F32(load<F64>(frame, 88)));
    store<F32>(value2, 176, F32(value8));
    store<F32>(value2, 172, F32(value7));
    store<F32>(value2, 168, F32(value6));
    clientmem::popframe(frame, 144);
}

// 原函式 1851
void buffers1851(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0;
    U64 value14 = 0;
    frame = clientmem::pushframe(160);
    value2 = load<U32>(arg1, 244);
    store<U32>(arg1, 244, (value2 + 1u));
    if (value2) {
        word1 = load<U32>(arg1, 0);
        value4 = load<U32>(word1, 0);
        value2 = load<U32>(value4, 4);
        value5 = (0u - value2) & 7u;
        if ((value5 | 208u) > (load<U32>(value4, 8) - value2)) {
            browserhooks491(value4, 208u, 8u);
            value2 = load<U32>(value4, 4);
            value5 = (0u - value2) & 7u;
        }
        value2 = value2 + value5;
        store<U32>(value4, 4, (value2 + 208u));
        word0 = fillmemory(value2, 0u, 208u);
        goto done2;
    }
    value2 = arg1 + 8u;
done2:;
    value4 = load<U32>(arg1, 216);
    store<U32>(value2, 160, value4);
    if (value4) {
        store<U32>(value4, 156, value2);
    }
    store<U32>(arg1, 216, value2);
    store<U32>(value2, 196, 4u);
    store<U32>(value2, 184, 1065353216u);
    store<U32>(value2, 164, arg2);
    store<U32>(value2, 156, 0u);
    store<U32>(value2, 152, arg1);
    store<U8>(value2, 200, 0u);
    store<U64>(value2, 188, 0ull);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 32, value2);
    store<U64>(value2, 8, load<U64>(arg2, 0));
    store<U32>(value2, 60, 0u);
    store<U32>(value2, 48, 0u);
    store<U64>(value2, 40, 0ull);
    store<U8>(value2, 26, 0u);
    store<U16>(value2, 24, 0u);
    store<U32>(value2, 76, 1u);
    store<U64>(value2, 68, 9223372043297226753ull);
    store<U64>(value2, 80, 0ull);
    store<U16>(value2, 52, 1u);
    store<U32>(value2, 188, 1u);
    store<U16>(value2, 88, 0u);
    store<U32>(value2, 128, value2);
    arg1 = value2 + 96u;
    store<U32>(value2, 64, arg1);
    store<U32>(value2, 20, value2);
    store<U32>(value2, 16, value2);
    store<U32>(value2, 56, value2);
    store<U32>(value2, 36, value2);
    store<U64>(value2, 96, 4607182418800017408ull);
    value14 = load<U64>(arg2, 24);
    store<U32>(value2, 116, arg1);
    store<U32>(value2, 112, arg1);
    store<U64>(value2, 104, value14);
    store<U16>(value2, 148, 1u);
    store<U32>(value2, 144, 0u);
    store<U32>(value2, 140, value2);
    store<U32>(value2, 136, 0u);
    store<U32>(value2, 132, arg1);
    store<U8>(value2, 122, 0u);
    store<U16>(value2, 120, 0u);
    value6 = F64(load<F32>(arg2, 0));
    store<F64>(frame, 0, value6);
    value7 = F64(load<F32>(arg2, 4));
    store<F64>(frame, 8, value7);
    value8 = F64(load<F32>(arg2, 8));
    store<F64>(frame, 16, value8);
    value9 = F64(load<F32>(arg2, 12));
    store<F64>(frame, 24, value9);
    value10 = F64(load<F32>(arg2, 16));
    store<F64>(frame, 32, value10);
    value11 = F64(load<F32>(arg2, 20));
    store<F64>(frame, 40, value11);
    value12 = F64(load<F32>(arg2, 24));
    store<F64>(frame, 48, value12);
    value13 = F64(load<F32>(arg2, 28));
    store<F64>(frame, 56, value13);
    store<F64>(frame, 152, value13);
    store<F64>(frame, 136, value11);
    store<F64>(frame, 120, value9);
    store<F64>(frame, 144, value12);
    store<F64>(frame, 128, value10);
    store<F64>(frame, 112, value8);
    store<F64>(frame, 104, value7);
    store<F64>(frame, 96, value6);
    recordwriters1850((frame + 64u), (frame + 96u), frame);
    value6 = load<F64>(frame, 64);
    value7 = load<F64>(frame, 72);
    value8 = load<F64>(frame, 80);
    store<F32>(value2, 180, F32(load<F64>(frame, 88)));
    store<F32>(value2, 176, F32(value8));
    store<F32>(value2, 172, F32(value7));
    store<F32>(value2, 168, F32(value6));
    clientmem::popframe(frame, 160);
}

// 原函式 1913
U32 buffers1913(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real0, real1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, decimal0;
    frame = clientmem::pushframe(48);
    value11 = load<F32>(arg2, 4);
    real0 = value11;
    value9 = load<F32>(arg1, 4);
    value12 = load<F32>(arg1, 12);
    value6 = value9 < value12;
    if (real0 >= (load<F32>((arg1 + (value6 << 3)), 4u))) goto done2;
    value7 = !value6;
    value10 = load<F32>((arg1 + (value7 << 3)), 4u);
    real0 = value10;
    value13 = load<F32>(arg2, 12);
    if (real0 >= value13) goto done2;
    store<U64>(frame, 32, load<U64>(arg1, 0));
    store<U64>(frame, 40, load<U64>(arg1, 8));
    if (value10 < value11) {
        value5 = (frame + 32u) | (value7 << 3);
        value10 = load<F32>(arg1, 0);
        if ((__builtin_fabsf((value12 - value9))) <= 0.000244140625f) {
            value16 = (F64(value10) + F64(load<F32>(arg1, 8))) * 0.5;
            goto done4;
        }
        value14 = load<F32>(arg1, 8);
        value19 = F64(value14);
        value18 = F64(value10);
        value8 = value10 > value14;
        value16 = value8 ? value19 : value18;
        decimal0 = value16;
        value17 = F64(value9);
        value17 = (((F64(value11) - value17) * (value19 - value18)) / (F64(value12) - value17)) + value18;
        if (decimal0 > value17) goto done4;
        value16 = value17;
        decimal0 = value16;
        value17 = value8 ? value18 : value19;
        if (!U32(decimal0 > value17)) goto done4;
        value16 = value17;
    done4:;
        store<F32>(value5, 0, F32(value16));
        store<F32>(((frame + 32u) | (value7 << 3)), 4u, value11);
    }
    value5 = (frame + 32u) | (value6 << 3);
    if (!U32(load<F32>(value5, 4) > value13)) {
        value10 = load<F32>(arg1, 8);
        value11 = load<F32>(arg1, 0);
        goto done6;
    }
    value6 = value5 | 4u;
    value11 = load<F32>(arg1, 0);
    if ((__builtin_fabsf((value12 - value9))) <= 0.000244140625f) {
        value10 = load<F32>(arg1, 8);
        value16 = (F64(value11) + F64(value10)) * 0.5;
        goto done8;
    }
    value10 = load<F32>(arg1, 8);
    value19 = F64(value10);
    value18 = F64(value11);
    arg1 = value10 < value11;
    value16 = arg1 ? value19 : value18;
    decimal0 = value16;
    value17 = F64(value9);
    value17 = (((F64(value13) - value17) * (value19 - value18)) / (F64(value12) - value17)) + value18;
    if (decimal0 > value17) goto done8;
    value16 = arg1 ? value18 : value19;
    if (value16 < value17) goto done8;
    value16 = value17;
done8:;
    store<F32>(value5, 0, F32(value16));
    store<F32>(value6, 0, value13);
done6:;
    arg1 = value10 > value11;
    value5 = (frame + 32u) | (arg1 << 3);
    value15 = load<F32>(value5, 0);
    real0 = value15;
    value13 = load<F32>(arg2, 0);
    if (real0 <= value13) {
        store<F32>(frame, 32, value13);
        store<F32>(frame, 40, value13);
        goto done11;
    }
    value6 = !arg1;
    value7 = (frame + 32u) | (value6 << 3);
    value9 = load<F32>(value7, 0);
    real0 = value9;
    value14 = load<F32>(arg2, 8);
    if (real0 >= value14) {
        value5 = 0u;
        if (arg4) goto done2;
        store<F32>(frame, 32, value14);
        store<F32>(frame, 40, value14);
        goto done11;
    }
    if (value9 < value13) {
        store<F32>(frame, 0, value13);
        store<F32>(frame, 4, (load<F32>(((frame + 32u) | (value6 << 3)), 4u)));
        value12 = load<F32>(frame, 40);
        real0 = value12;
        value9 = load<F32>(frame, 32);
        real1 = value9;
        if ((__builtin_fabsf((real0 - real1))) <= 0.000244140625f) {
            value9 = load<F32>(frame, 36);
            value10 = load<F32>(frame, 44);
            decimal0 = (F64(value9) + F64(value10)) * 0.5;
            goto done16;
        }
        value16 = F64(value9);
        value10 = load<F32>(frame, 44);
        value9 = load<F32>(frame, 36);
        value17 = F64(value9);
        decimal0 = (((F64(value13) - value16) * (F64(value10) - value17)) / (F64(value12) - value16)) + value17;
    done16:;
        value16 = decimal0;
        arg2 = value9 > value10;
        value12 = arg2 ? value10 : value9;
        real0 = value12;
        value11 = F32(value16);
        real1 = value11;
        if (real0 > real1) goto done18;
        value12 = value11;
        real0 = value12;
        value9 = arg2 ? value9 : value10;
        real1 = value9;
        if (!U32(real0 > real1)) goto done18;
        value12 = value9;
    done18:;
        store<F32>(frame, 12, value12);
        store<F32>(frame, 8, value13);
        word0 = frame | 8u;
        goto done14;
    }
    store<U64>(frame, 0, load<U64>(value7, 0));
    word0 = frame;
done14:;
    arg2 = word0;
    if (value14 < value15) {
        value9 = load<F32>(frame, 40);
        real0 = value9;
        value12 = load<F32>(frame, 32);
        if ((__builtin_fabsf((real0 - value12))) <= 0.000244140625f) {
            value11 = load<F32>(frame, 36);
            value10 = load<F32>(frame, 44);
            decimal0 = (F64(value11) + F64(value10)) * 0.5;
            goto done21;
        }
        value16 = F64(value12);
        value10 = load<F32>(frame, 44);
        value11 = load<F32>(frame, 36);
        value17 = F64(value11);
        decimal0 = (((F64(value14) - value16) * (F64(value10) - value17)) / (F64(value9) - value16)) + value17;
    done21:;
        value16 = decimal0;
        arg4 = value10 < value11;
        value9 = arg4 ? value10 : value11;
        real0 = value9;
        value12 = F32(value16);
        if (real0 > value12) goto done23;
        value9 = value12;
        real0 = value9;
        value12 = arg4 ? value11 : value10;
        if (!U32(real0 > value12)) goto done23;
        value9 = value12;
    done23:;
        store<F32>(arg2, 8, value14);
        store<F32>(arg2, 12, value9);
        store<F32>(arg2, 20, (load<F32>(((frame + 32u) | (arg1 << 3)), 4u)));
        store<F32>(arg2, 16, value14);
        arg2 = arg2 + 16u;
        goto done19;
    }
    arg2 = arg2 + 8u;
    store<U64>(arg2, 0, load<U64>(value5, 0));
done19:;
    arg4 = arg2 - frame;
    value5 = U32(S32(arg4) >> (3 & 31));
    arg2 = frame;
    if (!arg1) {
        arg1 = 0u;
        if (S32(arg4) < 0) goto done2;
        arg2 = U32(S32(value5) > 0) ? value5 : 0u;
        value6 = arg2 + 1u;
        arg4 = value6 & 3u;
        if (arg2 >= 3u) {
            arg2 = value6 & 2147483644u;
            do {
                store<U64>((arg3 + ((value5 - arg1) << 3)), 0u, (load<U64>((frame + (arg1 << 3)), 0u)));
                value6 = arg1 | 1u;
                store<U64>((arg3 + ((value5 - value6) << 3)), 0u, (load<U64>((frame + (value6 << 3)), 0u)));
                value6 = arg1 | 2u;
                store<U64>((arg3 + ((value5 - value6) << 3)), 0u, (load<U64>((frame + (value6 << 3)), 0u)));
                value6 = arg1 | 3u;
                store<U64>((arg3 + ((value5 - value6) << 3)), 0u, (load<U64>((frame + (value6 << 3)), 0u)));
                arg1 = arg1 + 4u;
                word0 = arg1;
            } while (word0 != arg2);
        }
        if (!arg4) goto done2;
        arg2 = 0u;
        do {
            store<U64>((arg3 + ((value5 - arg1) << 3)), 0u, (load<U64>((frame + (arg1 << 3)), 0u)));
            ++arg1;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg4);
        goto done2;
    done11:;
        arg2 = frame + 32u;
        value5 = 1u;
    }
    word0 = copymemory(arg3, arg2, ((value5 << 3) + 8u));
done2:;
    clientmem::popframe(frame, 48);
    return value5;
}

// 原函式 1957
void buffers1957(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    frame = clientmem::pushframe(160);
    if (load<U8>(5986600u, 0)) goto done2;
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 8);
    value6 = load<F32>(arg2, 12);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value6 + -4.0f), 0.0f)));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value5 + -4.0f), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value4 + -4.0f), 0.0f)));
    store<F32>(frame, 32, (__builtin_wasm_max_f32((value3 + -4.0f), 0.0f)));
    store<U32>(frame, 28, 4294967295u);
    arg2 = frame + 48u;
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters943((frame + 152u), 5986440u);
    word0 = copymemory(5986496u, arg2, 104u);
    if (load<U8>(5986600u, 0)) goto done2;
    store<U8>(5986600u, 0, 1u);
done2:;
    value3 = load<F32>(5986496u, 0);
    value4 = load<F32>(5986500u, 0);
    value5 = load<F32>(5986504u, 0);
    value6 = load<F32>(5986508u, 0);
    value7 = load<F32>(5986512u, 0);
    store<F32>(arg1, 20, (load<F32>(5986516u, 0) + 4.0f));
    store<F32>(arg1, 16, (value7 + 4.0f));
    store<F32>(arg1, 12, (value6 + 4.0f));
    store<F32>(arg1, 8, (value5 + 4.0f));
    store<F32>(arg1, 4, (value4 + 4.0f));
    store<F32>(arg1, 0, (value3 + 4.0f));
    clientmem::popframe(frame, 160);
}

// 原函式 1999
void buffers1999(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    F64 time_ms;
    value3 = 4601969u;
    word0 = 0u;
    if (!load<U8>(5325464u, 0)) goto done2;
    word0 = 0u;
    time_ms = clockms();
    if ((time_ms - load<F64>(5325440u, 0)) > 10000.0) goto done2;
    word0 = load<U32>(5325448u, 0);
    value1 = load<U8>(5325459u, 0);
    value2 = S32(S8(value1)) < 0;
    value3 = value2 ? word0 : 5325448u;
    word0 = load<U32>(5325452u, 0);
    word0 = value2 ? word0 : value1;
done2:;
    value1 = word0;
    value2 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value1 == word1) {
        if (!value1) goto done3;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value2), value3, value1))) goto done3;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value2, value3, value1);
done3:;
    if (load<F32>(input, 44) == 14.0f) goto done7;
    store<U32>(input, 44, 1096810496u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done7;
    store<U8>(input, 16, 0u);
done7:;
}

// 原函式 2000
void buffers2000(U64 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    frame = clientmem::pushframe(16);
    value4 = U32(arg1);
    value5 = U32((arg1 >> (32ull & 63)));
    word0 = value5;
    if (word0 != 4u) goto done3;
    if (comparebytes(value4, 395079u, 4u)) goto done3;
    if (!load<U8>(arg2, 8)) goto done2;
    store<U8>(arg2, 8, 0u);
    goto done2;
done3:;
    if (!load<U8>(arg2, 8)) {
        store<U8>(arg2, 8, 1u);
        store<U64>(arg2, 0, 4575657221408423936ull);
    }
    if (!value5) goto done6;
    if (U32(load<U8>(value4, 0)) != 35u) {
        value3 = 140u;
        value6 = 4554672u;
        do {
            value7 = value3 >> 1;
            value10 = value6 + (value7 << 3);
            arg1 = load<U64>(value10, 0);
            value9 = U32((arg1 >> (32ull & 63)));
            value8 = U32(value5 < value9) ? value5 : value9;
            if (value8) {
                value8 = comparebytes(U32(arg1), value4, value8);
                if (value8) goto done11;
            }
            if (value5 > value9) goto done10;
            word0 = value7;
            goto done9;
        done11:;
            if (S32(value8) < 0) goto done10;
            word0 = value7;
            goto done9;
        done10:;
            value6 = value10 + 8u;
            word0 = value3 + (value7 ^ 4294967295u);
        done9:;
            value3 = word0;
        } while (word0);
        if (value6 == 4555792u) goto done6;
        arg1 = load<U64>(value6, 0);
        if ((U32((arg1 >> (32ull & 63)))) != value5) goto done6;
        if (comparebytes(U32(arg1), value4, value5)) goto done6;
        value3 = U32(S32((value6 - 4554672u)) >> (3 & 31)) * 3u;
        store<U16>(arg2, 1, U32(load<U16>((value3 + 4555793u), 0u)));
        store<U8>(arg2, 0, U32(load<U8>((value3 + 4555792u), 0u)));
        goto done2;
    }
    switch ((value5 - 4u)) {
        case 0: goto done13;
        case 1: goto done6;
        case 2: goto done6;
        case 3: goto done5;
        default: goto done6;
    }
done13:;
    store<U8>(frame, 10, U32(load<U8>(value4, 3)));
    store<U16>(frame, 8, U32(load<U16>(value4, 1)));
    store<U8>(frame, 11, 0u);
    value3 = values1187((frame + 8u));
    store<U8>(arg2, 2, ((value3 & 15u) * 17u));
    store<U8>(arg2, 1, (((value3 & 240u) >> 4) * 17u));
    word0 = arg2;
    arg2 = value3 >> 8;
    store<U8>(word0, 0, ((arg2 << 4) | (arg2 & 15u)));
    goto done2;
done6:;
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value5);
    browserhooks436(377121u, frame);
    __builtin_trap();
done5:;
    store<U16>(frame, 12, U32(load<U16>(value4, 5)));
    store<U32>(frame, 8, load<U32>(value4, 1));
    store<U8>(frame, 14, 0u);
    value3 = values1187((frame + 8u));
    store<U8>(arg2, 2, value3);
    store<U8>(arg2, 1, (value3 >> 8));
    store<U8>(arg2, 0, (value3 >> 16));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2012
void buffers2012(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2, word4;
    U32 word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 real1, real2, real0, real3, real4;
    U64 value29 = 0;
    F64 decimal3;
    frame = clientmem::pushframe(304);
    value4 = arg2 + 1416u;
    if (load<U8>(arg2, 1680)) goto done2;
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    store<U64>(frame, 144, load<U64>(arg3, 8));
    value29 = load<U64>(arg3, 0);
    real1 = load<F32>(frame, 20) + -50.0f;
    value7 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 20, value7);
    store<U64>(frame, 128, load<U64>(frame, 16));
    store<U64>(frame, 136, value29);
    real1 = load<F32>(frame, 12) + -50.0f;
    value8 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 12, value8);
    store<U64>(frame, 120, load<U64>(frame, 8));
    recordwriters2011((frame + 192u), (arg2 + 8u), (frame + 8u));
    store<U64>(frame, 112, load<U64>(frame, 208));
    store<U64>(frame, 104, load<U64>(frame, 200));
    value25 = load<F32>(frame, 212);
    value7 = __builtin_wasm_max_f32((value7 - value25), 0.0f);
    store<F32>(frame, 20, value7);
    store<U64>(frame, 88, load<U64>(frame, 16));
    store<U64>(frame, 96, load<U64>(frame, 192));
    value7 = __builtin_wasm_max_f32((value7 + -30.0f), 0.0f);
    store<F32>(frame, 20, value7);
    value26 = load<F32>(frame, 196);
    value8 = __builtin_wasm_max_f32((value8 - value26), 0.0f);
    store<F32>(frame, 12, value8);
    store<U64>(frame, 80, load<U64>(frame, 8));
    value8 = __builtin_wasm_max_f32((value8 + -30.0f), 0.0f);
    store<F32>(frame, 12, value8);
    value9 = load<F32>(frame, 208);
    value16 = load<F32>(frame, 200);
    value17 = load<F32>(frame, 192);
    value27 = load<F32>(frame, 204);
    store<U64>(frame, 72, load<U64>(frame, 16));
    store<U64>(frame, 64, load<U64>(frame, 8));
    if (!(!recordwriters2009())) {
        recordwriters2008((frame + 192u), (arg2 + 968u), (frame + 8u));
        value28 = load<F32>(frame, 204);
        value18 = load<F32>(frame, 212);
        value19 = load<F32>(frame, 196);
        value20 = load<F32>(frame, 200);
        value21 = load<F32>(frame, 208);
        real0 = load<F32>(frame, 192);
        goto done3;
    }
    store<U64>(frame, 208, 0ull);
    store<U64>(frame, 200, 0ull);
    store<U64>(frame, 192, 0ull);
    real0 = 0.0f;
done3:;
    value22 = real0;
    store<U64>(frame, 56, load<U64>(frame, 208));
    store<U64>(frame, 48, load<U64>(frame, 200));
    value10 = __builtin_wasm_max_f32((value7 - value18), 0.0f);
    store<F32>(frame, 20, value10);
    store<U64>(frame, 32, load<U64>(frame, 16));
    value12 = __builtin_wasm_max_f32((value8 - value19), 0.0f);
    store<F32>(frame, 12, value12);
    store<U64>(frame, 40, load<U64>(frame, 192));
    store<U64>(frame, 24, load<U64>(frame, 8));
    clientstate::ensurediscovery();
    value7 = 0.0f;
    value8 = 0.0f;
    word0 = frame;
    real1 = value10;
    real2 = 0.0f;
    if (!clientstate::discoveryactive::get()) goto done7;
    real2 = 0.0f;
    arg3 = load<U8>(clientmem::worldactive, 0);
    word5 = arg3;
    if (!U32(load<U8>((word5 ? clientmem::worldbase : 0u), 12u))) goto done7;
    real2 = 0.0f;
    if (!load<U8>(5661296u, 0)) goto done7;
    real2 = 0.0f;
    decimal3 = load<F64>(5661288u, 0);
    word4 = load<U32>((arg3 ? clientmem::worldbase : 0u), 1396u);
    if (!U32(decimal3 > load<F64>(word4, 536))) goto done7;
    if (load<U8>(arg2, 1228)) {
        value11 = load<F32>(arg2, 1180);
        value8 = load<F32>(arg2, 1176);
        value7 = load<F32>(arg2, 1172);
        value6 = load<F32>(arg2, 1168);
        value5 = load<F32>(arg2, 1164);
        real2 = load<F32>(arg2, 1184);
        goto done7;
    }
    value6 = load<F32>(frame, 8);
    value5 = load<F32>(frame, 16);
    arg3 = arg2 + 1108u;
    localization1442(arg3);
    value7 = paths389(arg3);
    store<F32>(arg2, 1200, value10);
    store<F32>(arg2, 1196, value5);
    store<F32>(arg2, 1192, value12);
    store<F32>(arg2, 1188, value6);
    value5 = load<F32>(arg2, 1152);
    value6 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 1224, value6);
    store<F32>(arg2, 1216, value6);
    store<F32>(arg2, 1208, value6);
    value6 = value6 + 0.0f;
    store<F32>(arg2, 1184, value6);
    store<F32>(arg2, 1176, value6);
    store<F32>(arg2, 1168, value6);
    word2 = arg2;
    real3 = value7;
    value5 = value5 * load<F32>(arg2, 1148);
    value5 = value5 + value5;
    real4 = value5;
    if (__builtin_fabsf(real4) < 2147483648.0f) {
        word4 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done9;
    }
    word4 = 2147483648u;
done9:;
    value5 = real3 + (F32(S32((word4 << 1))));
    store<F32>(word2, 1220, value5);
    store<F32>(arg2, 1212, value5);
    store<F32>(arg2, 1204, value5);
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(arg2, 1180, value5);
    store<F32>(arg2, 1172, value5);
    store<F32>(arg2, 1164, value5);
    if (!load<U8>(arg2, 1228)) {
        store<U8>(arg2, 1228, 1u);
    }
    value7 = value5;
    value11 = value7;
    real2 = value11;
    value8 = value6;
    real2 = value8;
done7:;
    value23 = real2;
    store<F32>(word0, 20, (__builtin_wasm_max_f32((real1 - real2), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value12 - value6), 0.0f)));
    clientstate::ensurediscovery();
    value10 = 0.0f;
    real0 = 0.0f;
    if (!clientstate::discoveryactive::get()) goto done14;
    real0 = 0.0f;
    word1 = load<U32>(5650764u, 0);
    arg3 = load<U8>(5650771u, 0);
    if (U32(S32(S8(arg3)) < 0) ? word1 : arg3) goto done14;
    real0 = 0.0f;
    if (load<U8>(5662361u, 0)) goto done14;
    real0 = 0.0f;
    if (load<U8>(5662362u, 0)) goto done14;
    real0 = 0.0f;
    if (load<U32>(5662388u, 0) > 10u) goto done14;
    if (load<U8>(arg2, 1400)) goto done15;
    store<U64>(frame, 208, 0ull);
    store<U64>(frame, 200, 0ull);
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, load<U64>(frame, 16));
    store<U64>(frame, 176, load<U64>(frame, 8));
    store<U32>(frame, 172, 4294967295u);
    arg3 = frame + 192u;
    store<U32>(frame, 164, arg3);
    store<U32>(frame, 160, (frame + 176u));
    store<U32>(frame, 156, arg3);
    store<U32>(frame, 152, (frame + 172u));
    store<U32>(frame, 296, (frame + 152u));
    recordwriters2006((frame + 296u), (arg2 + 1240u));
    word0 = copymemory((arg2 + 1296u), arg3, 104u);
    if (load<U8>(arg2, 1400)) goto done15;
    store<U8>(arg2, 1400, 1u);
done15:;
    value13 = load<F32>(arg2, 1312);
    value10 = load<F32>(arg2, 1308);
    value14 = load<F32>(arg2, 1304);
    value24 = load<F32>(arg2, 1300);
    value15 = load<F32>(arg2, 1296);
    real0 = load<F32>(arg2, 1316);
done14:;
    value12 = real0;
    store<U64>(arg2, 1440, load<U64>(frame, 136));
    store<U64>((arg2 + 1448u), 0u, load<U64>(frame, 144));
    store<U64>((arg2 + 1488u), 0u, load<U64>(frame, 128));
    store<U64>(arg2, 1480, load<U64>(frame, 120));
    store<U64>((arg2 + 1512u), 0u, load<U64>(frame, 112));
    store<U64>((arg2 + 1504u), 0u, load<U64>(frame, 104));
    store<U64>(arg2, 1496, load<U64>(frame, 96));
    store<U64>((arg2 + 1528u), 0u, load<U64>(frame, 88));
    store<U64>(arg2, 1520, load<U64>(frame, 80));
    store<U64>(arg2, 1560, load<U64>(frame, 64));
    store<U64>((arg2 + 1568u), 0u, load<U64>(frame, 72));
    store<U64>(arg2, 1576, load<U64>(frame, 40));
    store<U64>((arg2 + 1584u), 0u, load<U64>(frame, 48));
    store<U64>((arg2 + 1592u), 0u, load<U64>(frame, 56));
    store<U64>(arg2, 1600, load<U64>(frame, 24));
    store<U64>((arg2 + 1608u), 0u, load<U64>(frame, 32));
    store<U64>(arg2, 1640, load<U64>(frame, 8));
    store<U64>((arg2 + 1648u), 0u, load<U64>(frame, 16));
    store<F32>(arg2, 1676, value12);
    store<F32>(arg2, 1672, value13);
    store<F32>(arg2, 1668, value10);
    store<F32>(arg2, 1664, value14);
    store<F32>(arg2, 1660, value24);
    store<F32>(arg2, 1656, value15);
    store<F32>(arg2, 1636, value23);
    store<F32>(arg2, 1632, value11);
    store<F32>(arg2, 1628, value8);
    store<F32>(arg2, 1624, value7);
    store<F32>(arg2, 1620, value6);
    store<F32>(arg2, 1616, value5);
    store<U64>(arg2, 1552, 4751297606875873280ull);
    store<U64>(arg2, 1544, 4751297606875873280ull);
    store<U64>(arg2, 1536, 4751297606875873280ull);
    store<U64>(arg2, 1472, 4776067404826411008ull);
    store<U64>(arg2, 1464, 4776067404826411008ull);
    store<U64>(arg2, 1456, 4776067404826411008ull);
    store<F32>(arg2, 1436, (((((value25 + 50.0f) + 30.0f) + value18) + value23) + value12));
    value9 = U32(value9 > 0.0f) ? value9 : 0.0f;
    value9 = U32(value9 < value21) ? value21 : value9;
    value11 = U32(value9 < value11) ? value11 : value9;
    store<F32>(arg2, 1432, (U32(value11 < value13) ? value13 : value11));
    store<F32>(arg2, 1428, (((((value27 + 50.0f) + 30.0f) + value28) + value8) + value10));
    value8 = U32(value16 > 0.0f) ? value16 : 0.0f;
    value8 = U32(value8 < value20) ? value20 : value8;
    value7 = U32(value7 > value8) ? value7 : value8;
    store<F32>(arg2, 1424, (U32(value7 < value14) ? value14 : value7));
    store<F32>(arg2, 1420, (((((value26 + 50.0f) + 30.0f) + value19) + value6) + value24));
    value6 = U32(value17 > 0.0f) ? value17 : 0.0f;
    value6 = U32(value6 < value22) ? value22 : value6;
    value6 = U32(value5 > value6) ? value5 : value6;
    store<F32>(arg2, 1416, (U32(value6 < value15) ? value15 : value6));
    if (load<U8>(arg2, 1680)) goto done2;
    store<U8>(arg2, 1680, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 304);
}

// 原函式 2015
void buffers2015(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 real1;
    frame = clientmem::pushframe(192);
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    value3 = load<U32>(value3, 0) + 1u;
    store<U32>(word0, 0, value3);
    value3 = load<U32>(arg1, 4) + (value3 * 40u);
    value4 = load<U32>(arg1, 8);
    store<U64>(value3, 32, load<U64>(value4, 8));
    store<U64>(value3, 24, load<U64>(value4, 0));
    if (load<U8>(arg2, 208)) goto done2;
    value3 = load<U32>(arg1, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(value3, 8));
    store<U64>(frame, 24, load<U64>(value3, 0));
    store<U32>(frame, 20, 4294967295u);
    value3 = frame + 40u;
    store<U32>(frame, 12, value3);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value3);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters1446((frame + 184u), arg2, (arg2 + 52u));
    word0 = copymemory((arg2 + 64u), value3, 144u);
    if (load<U8>(arg2, 208)) goto done2;
    store<U8>(arg2, 208, 1u);
done2:;
    value5 = load<F32>(arg2, 64);
    value7 = load<F32>(arg2, 68);
    value8 = load<F32>(arg2, 72);
    value6 = load<F32>(arg2, 76);
    value9 = load<F32>(arg2, 80);
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    value3 = word0 + (load<U32>(word1, 0) * 40u);
    value10 = load<F32>(arg2, 84);
    store<F32>(value3, 60, value10);
    store<F32>(value3, 56, value9);
    store<F32>(value3, 52, value6);
    store<F32>(value3, 48, value8);
    store<F32>(value3, 44, value7);
    store<F32>(value3, 40, value5);
    arg2 = load<U32>(arg1, 12);
    store<F32>(arg2, 4, (value7 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value10 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value6 + load<F32>(arg2, 12)));
    value6 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value5 > value6) ? value5 : value6));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value5 < value9) ? value9 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value5 < value8) ? value8 : value5));
    arg1 = load<U32>(arg1, 8);
    real1 = load<F32>(arg1, 4) - value7;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value10;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 192);
}

// 原函式 2016
void buffers2016(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 frame = 0, value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1, real0;
    frame = clientmem::pushframe(192);
    buffers2015(load<U32>(arg1, 0), arg2);
    value9 = load<U32>(arg1, 0);
    arg2 = load<U32>(value9, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value9, 4) + (arg2 * 40u);
    value10 = load<U32>(value9, 8);
    store<U64>(arg2, 32, load<U64>(value10, 8));
    store<U64>(arg2, 24, load<U64>(value10, 0));
    word1 = load<U32>(value9, 8);
    owners789(arg3, load<F32>(word1, 0));
    arg2 = load<U32>(arg3, 20);
    if (arg2) {
        arg3 = load<U32>(arg3, 28);
        value10 = arg3 + (arg2 * 48u);
        do {
            real0 = paths389(arg3);
            value15 = load<F32>(arg3, 44);
            value13 = value15 * load<F32>(arg3, 40);
            value13 = value13 + value13;
            real1 = value13;
            if (__builtin_fabsf(real1) < 2147483648.0f) {
                word1 = __builtin_wasm_trunc_s_i32_f32(value13);
                goto done4;
            }
            word1 = 2147483648u;
        done4:;
            value14 = real0 + (F32(S32((word1 << 1))));
            value11 = U32(value11 < value14) ? value14 : value11;
            value12 = value12 + (F32((F64(value15) * 1.4)));
            arg3 = arg3 + 48u;
            word0 = arg3;
        } while (word0 != value10);
    }
    word0 = load<U32>(value9, 4);
    word1 = load<U32>(value9, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<F32>(arg2, 60, value12);
    store<F32>(arg2, 56, value11);
    store<F32>(arg2, 52, value12);
    store<F32>(arg2, 48, value11);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(value9, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value12 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value12 + load<F32>(arg2, 12)));
    value14 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value14) ? value11 : value14));
    value14 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value11 > value14) ? value11 : value14));
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value11 > value14) ? value11 : value14));
    arg2 = load<U32>(value9, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value12;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    value9 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(value9, 8));
    store<U64>(arg2, 24, load<U64>(value9, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4728779608739020800ull);
    store<U64>(arg2, 48, 4728779608739020800ull);
    store<U64>(arg2, 40, 4728779608739020800ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 20.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 20.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 20.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -20.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -20.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    buffers2015(load<U32>(arg1, 0), arg4);
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4728779608739020800ull);
    store<U64>(arg2, 48, 4728779608739020800ull);
    store<U64>(arg2, 40, 4728779608739020800ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 20.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 20.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 20.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -20.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -20.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    if (load<U8>(arg5, 872)) goto done6;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg5 + 668u));
    word0 = copymemory((arg5 + 728u), arg2, 144u);
    if (load<U8>(arg5, 872)) goto done6;
    store<U8>(arg5, 872, 1u);
done6:;
    value11 = load<F32>(arg5, 728);
    value12 = load<F32>(arg5, 732);
    value14 = load<F32>(arg5, 736);
    value13 = load<F32>(arg5, 740);
    value15 = load<F32>(arg5, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value16 = load<F32>(arg5, 748);
    store<F32>(arg2, 60, value16);
    store<F32>(arg2, 56, value15);
    store<F32>(arg2, 52, value13);
    store<F32>(arg2, 48, value14);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value16 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value13) ? value11 : value13));
    value11 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value11 < value15) ? value15 : value11));
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value11 < value14) ? value14 : value11));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value16;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    if (load<U8>(arg6, 872)) goto done7;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg6 + 668u));
    word0 = copymemory((arg6 + 728u), arg2, 144u);
    if (load<U8>(arg6, 872)) goto done7;
    store<U8>(arg6, 872, 1u);
done7:;
    value11 = load<F32>(arg6, 728);
    value12 = load<F32>(arg6, 732);
    value14 = load<F32>(arg6, 736);
    value13 = load<F32>(arg6, 740);
    value15 = load<F32>(arg6, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value16 = load<F32>(arg6, 748);
    store<F32>(arg2, 60, value16);
    store<F32>(arg2, 56, value15);
    store<F32>(arg2, 52, value13);
    store<F32>(arg2, 48, value14);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value16 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value13) ? value11 : value13));
    value11 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value11 < value15) ? value15 : value11));
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value11 < value14) ? value14 : value11));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value16;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    if (load<U8>(arg7, 872)) goto done8;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg7 + 668u));
    word0 = copymemory((arg7 + 728u), arg2, 144u);
    if (load<U8>(arg7, 872)) goto done8;
    store<U8>(arg7, 872, 1u);
done8:;
    value11 = load<F32>(arg7, 728);
    value12 = load<F32>(arg7, 732);
    value14 = load<F32>(arg7, 736);
    value13 = load<F32>(arg7, 740);
    value15 = load<F32>(arg7, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value16 = load<F32>(arg7, 748);
    store<F32>(arg2, 60, value16);
    store<F32>(arg2, 56, value15);
    store<F32>(arg2, 52, value13);
    store<F32>(arg2, 48, value14);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value16 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value13) ? value11 : value13));
    value11 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value11 < value15) ? value15 : value11));
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value11 < value14) ? value14 : value11));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value16;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    if (load<U8>(arg8, 872)) goto done9;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg8 + 668u));
    word0 = copymemory((arg8 + 728u), arg2, 144u);
    if (load<U8>(arg8, 872)) goto done9;
    store<U8>(arg8, 872, 1u);
done9:;
    value11 = load<F32>(arg8, 728);
    value12 = load<F32>(arg8, 732);
    value14 = load<F32>(arg8, 736);
    value13 = load<F32>(arg8, 740);
    value15 = load<F32>(arg8, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value16 = load<F32>(arg8, 748);
    store<F32>(arg2, 60, value16);
    store<F32>(arg2, 56, value15);
    store<F32>(arg2, 52, value13);
    store<F32>(arg2, 48, value14);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value16 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value13) ? value11 : value13));
    value11 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value11 < value15) ? value15 : value11));
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value11 < value14) ? value14 : value11));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value16;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    arg3 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg1, 56, 4692750811720056832ull);
    store<U64>(arg1, 48, 4692750811720056832ull);
    store<U64>(arg1, 40, 4692750811720056832ull);
    arg1 = load<U32>(arg2, 12);
    real1 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + 10.0f));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + 10.0f));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + 10.0f));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) + -10.0f;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) + -10.0f;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 192);
}

// 原函式 2017
void buffers2017(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, real0, real1, real2;
    frame = clientmem::pushframe(592);
    value8 = __builtin_inff();
    value6 = __builtin_inff();
    value7 = __builtin_inff();
    value11 = __builtin_inff();
    value2 = load<U32>(arg2, 0);
    value9 = load<F32>(value2, 4664);
    real0 = value9;
    if (!U32(real0 >= 0.0f)) goto done2;
    value4 = load<U32>(arg2, 4);
    value5 = load<U32>(value2, 4636);
    if (value5 <= 1u) {
        real1 = load<F32>(value4, 8);
        real2 = load<F32>((value2 + 5316u), 0u);
        value6 = (load<F32>((value2 + 5308u), 0u)) * 0.5f;
        value7 = real2 + (value6 + (value6 + (load<F32>((value2 + 5312u), 0u))));
        value6 = value9 * (real1 - value7);
        value11 = value9 * (load<F32>(value4, 0) - value7);
    }
    value7 = __builtin_inff();
    switch (value5) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done2;
    }
done4:;
    real1 = load<F32>(value4, 12);
    real2 = load<F32>((value2 + 5316u), 0u);
    value8 = (load<F32>((value2 + 5308u), 0u)) * 0.5f;
    value7 = real2 + (value8 + (value8 + (load<F32>((value2 + 5312u), 0u))));
    value8 = value9 * (real1 - value7);
    value7 = value9 * (load<F32>(value4, 4) - value7);
done2:;
    if (load<U8>((value2 + 4576u), 0u)) goto done5;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<F32>(frame, 36, value8);
    store<F32>(frame, 32, value6);
    store<F32>(frame, 28, value7);
    store<F32>(frame, 24, value11);
    store<U32>(frame, 20, 4294967295u);
    value4 = frame + 40u;
    store<U32>(frame, 12, value4);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 584, frame);
    word0 = frame + 584u;
    buffers2016(word0, (value2 + 8u), (value2 + 220u), (value2 + 256u), (value2 + 472u), (value2 + 1360u), (value2 + 2248u), (value2 + 3136u));
    word0 = copymemory((value2 + 4032u), value4, 544u);
    if (load<U8>(value2, 4576)) goto done5;
    store<U8>(value2, 4576, 1u);
done5:;
    value8 = 0.0f;
    value12 = load<F32>((value2 + 4052u), 0u);
    value10 = load<F32>((value2 + 4048u), 0u);
    value16 = load<F32>((value2 + 4044u), 0u);
    value17 = load<F32>((value2 + 4040u), 0u);
    value13 = load<F32>((value2 + 4036u), 0u);
    value14 = load<F32>(value2, 4032);
    if (!U32(load<F32>(value2, 4664) >= 0.0f)) goto done6;
    value4 = load<U32>(value2, 4636);
    if (value4 <= 1u) {
        real1 = load<F32>((value2 + 5316u), 0u);
        value6 = (load<F32>((value2 + 5308u), 0u)) * 0.5f;
        value6 = real1 + (value6 + (value6 + (load<F32>((value2 + 5312u), 0u))));
        value17 = value17 + value6;
        value14 = value14 + value6;
        value10 = value10 + value6;
    }
    switch (value4) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>((value2 + 5316u), 0u);
    value6 = (load<F32>((value2 + 5308u), 0u)) * 0.5f;
    value6 = real1 + (value6 + (value6 + (load<F32>((value2 + 5312u), 0u))));
    value16 = value16 + value6;
    value12 = value12 + value6;
    value13 = value13 + value6;
done6:;
    arg2 = load<U32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    do {
        value18 = value9;
        value9 = value8;
        real0 = value9;
        value8 = value18;
        real1 = value8;
    } while (real0 > real1);
    value8 = load<F32>(arg2, 4);
    value7 = 0.0f;
    do {
        value19 = value8;
        value8 = value7;
        real0 = value8;
        value7 = value19;
        real1 = value7;
    } while (real0 > real1);
    value7 = load<F32>(arg2, 8);
    value6 = 0.0f;
    do {
        value20 = value7;
        value7 = value6;
        real0 = value7;
        value6 = value20;
        real1 = value6;
    } while (real0 > real1);
    value6 = load<F32>(arg2, 12);
    do {
        value11 = value6;
        value6 = value15;
        real0 = value6;
        value15 = value11;
        real1 = value15;
    } while (real0 > real1);
    store<F32>(arg1, 44, value12);
    store<F32>(arg1, 40, value10);
    store<F32>(arg1, 36, value16);
    store<F32>(arg1, 32, value17);
    store<F32>(arg1, 28, value13);
    store<F32>(arg1, 24, value14);
    store<U64>(arg1, 8, 0ull);
    store<F32>(arg1, 20, (U32(value6 > value12) ? value6 : (U32(value12 > value15) ? value15 : value12)));
    store<F32>(arg1, 16, (U32(value7 > value10) ? value7 : (U32(value10 > value20) ? value20 : value10)));
    store<F32>(arg1, 4, (U32(value8 > value13) ? value8 : (U32(value13 > value19) ? value19 : value13)));
    store<F32>(arg1, 0, (U32(value9 > value14) ? value9 : (U32(value14 > value18) ? value18 : value14)));
    clientmem::popframe(frame, 592);
}

// 原函式 2021
void buffers2021(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 real1;
    frame = clientmem::pushframe(192);
    value6 = load<U32>(arg1, 0);
    value7 = load<U32>(value6, 0);
    word0 = value7;
    value7 = load<U32>(value7, 0) + 1u;
    store<U32>(word0, 0, value7);
    value7 = load<U32>(value6, 4) + (value7 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(value7, 32, load<U64>(value8, 8));
    store<U64>(value7, 24, load<U64>(value8, 0));
    if (load<U8>(arg2, 208)) goto done2;
    value7 = load<U32>(value6, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(value7, 8));
    store<U64>(frame, 24, load<U64>(value7, 0));
    store<U32>(frame, 20, 4294967295u);
    value7 = frame + 40u;
    store<U32>(frame, 12, value7);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value7);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters1446((frame + 184u), arg2, (arg2 + 52u));
    word0 = copymemory((arg2 + 64u), value7, 144u);
    if (load<U8>(arg2, 208)) goto done2;
    store<U8>(arg2, 208, 1u);
done2:;
    value9 = load<F32>(arg2, 64);
    value11 = load<F32>(arg2, 68);
    value12 = load<F32>(arg2, 72);
    value10 = load<F32>(arg2, 76);
    value13 = load<F32>(arg2, 80);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    value7 = word0 + (load<U32>(word1, 0) * 40u);
    value14 = load<F32>(arg2, 84);
    store<F32>(value7, 60, value14);
    store<F32>(value7, 56, value13);
    store<F32>(value7, 52, value10);
    store<F32>(value7, 48, value12);
    store<F32>(value7, 44, value11);
    store<F32>(value7, 40, value9);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (value11 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value14 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value10 + load<F32>(arg2, 12)));
    value10 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value9 > value10) ? value9 : value10));
    value9 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value9 < value13) ? value13 : value9));
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value9 < value12) ? value12 : value9));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value11;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value14;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value7 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value7, 8));
    store<U64>(arg2, 24, load<U64>(value7, 0));
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4728779608739020800ull);
    store<U64>(arg2, 48, 4728779608739020800ull);
    store<U64>(arg2, 40, 4728779608739020800ull);
    arg2 = load<U32>(value6, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 20.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 20.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 20.0f));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) + -20.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -20.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value7 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value7, 8));
    store<U64>(arg2, 24, load<U64>(value7, 0));
    if (load<U8>(arg3, 872)) goto done3;
    arg2 = load<U32>(value6, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg3 + 668u));
    word0 = copymemory((arg3 + 728u), arg2, 144u);
    if (load<U8>(arg3, 872)) goto done3;
    store<U8>(arg3, 872, 1u);
done3:;
    value9 = load<F32>(arg3, 728);
    value11 = load<F32>(arg3, 732);
    value12 = load<F32>(arg3, 736);
    value10 = load<F32>(arg3, 740);
    value13 = load<F32>(arg3, 744);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value14 = load<F32>(arg3, 748);
    store<F32>(arg2, 60, value14);
    store<F32>(arg2, 56, value13);
    store<F32>(arg2, 52, value10);
    store<F32>(arg2, 48, value12);
    store<F32>(arg2, 44, value11);
    store<F32>(arg2, 40, value9);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (value11 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value14 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value10 + load<F32>(arg2, 12)));
    value10 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value9 > value10) ? value9 : value10));
    value9 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value9 < value13) ? value13 : value9));
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value9 < value12) ? value12 : value9));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value11;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value14;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    value6 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(value6, 8));
    store<U64>(arg2, 24, load<U64>(value6, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    value6 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(value6, 8));
    store<U64>(arg2, 24, load<U64>(value6, 0));
    if (load<U8>(arg4, 872)) goto done4;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg4 + 668u));
    word0 = copymemory((arg4 + 728u), arg2, 144u);
    if (load<U8>(arg4, 872)) goto done4;
    store<U8>(arg4, 872, 1u);
done4:;
    value9 = load<F32>(arg4, 728);
    value11 = load<F32>(arg4, 732);
    value12 = load<F32>(arg4, 736);
    value10 = load<F32>(arg4, 740);
    value13 = load<F32>(arg4, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value14 = load<F32>(arg4, 748);
    store<F32>(arg2, 60, value14);
    store<F32>(arg2, 56, value13);
    store<F32>(arg2, 52, value10);
    store<F32>(arg2, 48, value12);
    store<F32>(arg2, 44, value11);
    store<F32>(arg2, 40, value9);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value11 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value14 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value10 + load<F32>(arg2, 12)));
    value10 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value9 > value10) ? value9 : value10));
    value9 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value9 < value13) ? value13 : value9));
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value9 < value12) ? value12 : value9));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value11;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value14;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(arg3, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(arg3, 4) + (arg2 * 40u);
    arg4 = load<U32>(arg3, 8);
    store<U64>(arg2, 32, load<U64>(arg4, 8));
    store<U64>(arg2, 24, load<U64>(arg4, 0));
    if (load<U8>(arg5, 872)) goto done5;
    arg2 = load<U32>(arg3, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg5 + 668u));
    word0 = copymemory((arg5 + 728u), arg2, 144u);
    if (load<U8>(arg5, 872)) goto done5;
    store<U8>(arg5, 872, 1u);
done5:;
    value9 = load<F32>(arg5, 728);
    value11 = load<F32>(arg5, 732);
    value12 = load<F32>(arg5, 736);
    value10 = load<F32>(arg5, 740);
    value13 = load<F32>(arg5, 744);
    word0 = load<U32>(arg3, 4);
    word1 = load<U32>(arg3, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value14 = load<F32>(arg5, 748);
    store<F32>(arg2, 60, value14);
    store<F32>(arg2, 56, value13);
    store<F32>(arg2, 52, value10);
    store<F32>(arg2, 48, value12);
    store<F32>(arg2, 44, value11);
    store<F32>(arg2, 40, value9);
    arg2 = load<U32>(arg3, 12);
    store<F32>(arg2, 4, (value11 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value14 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value10 + load<F32>(arg2, 12)));
    value10 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value9 > value10) ? value9 : value10));
    value9 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value9 < value13) ? value13 : value9));
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value9 < value12) ? value12 : value9));
    arg2 = load<U32>(arg3, 8);
    real1 = load<F32>(arg2, 4) - value11;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value14;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    arg3 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg1, 56, 4692750811720056832ull);
    store<U64>(arg1, 48, 4692750811720056832ull);
    store<U64>(arg1, 40, 4692750811720056832ull);
    arg1 = load<U32>(arg2, 12);
    real1 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + 10.0f));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + 10.0f));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + 10.0f));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) + -10.0f;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) + -10.0f;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 192);
}

// 原函式 2022
void buffers2022(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, real0, real1, real2;
    frame = clientmem::pushframe(400);
    value8 = __builtin_inff();
    value6 = __builtin_inff();
    value7 = __builtin_inff();
    value11 = __builtin_inff();
    value2 = load<U32>(arg2, 0);
    value9 = load<F32>(value2, 3328);
    real0 = value9;
    if (!U32(real0 >= 0.0f)) goto done2;
    value4 = load<U32>(arg2, 4);
    value5 = load<U32>(value2, 3300);
    if (value5 <= 1u) {
        real1 = load<F32>(value4, 8);
        real2 = load<F32>((value2 + 3980u), 0u);
        value6 = (load<F32>((value2 + 3972u), 0u)) * 0.5f;
        value7 = real2 + (value6 + (value6 + (load<F32>((value2 + 3976u), 0u))));
        value6 = value9 * (real1 - value7);
        value11 = value9 * (load<F32>(value4, 0) - value7);
    }
    value7 = __builtin_inff();
    switch (value5) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done2;
    }
done4:;
    real1 = load<F32>(value4, 12);
    real2 = load<F32>((value2 + 3980u), 0u);
    value8 = (load<F32>((value2 + 3972u), 0u)) * 0.5f;
    value7 = real2 + (value8 + (value8 + (load<F32>((value2 + 3976u), 0u))));
    value8 = value9 * (real1 - value7);
    value7 = value9 * (load<F32>(value4, 4) - value7);
done2:;
    if (load<U8>((value2 + 3240u), 0u)) goto done5;
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<F32>(frame, 44, value8);
    store<F32>(frame, 40, value6);
    store<F32>(frame, 36, value7);
    store<F32>(frame, 32, value11);
    store<U32>(frame, 28, 4294967295u);
    value4 = frame + 48u;
    store<U32>(frame, 20, value4);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, value4);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 392, (frame + 8u));
    buffers2021((frame + 392u), (value2 + 8u), (value2 + 224u), (value2 + 1112u), (value2 + 2000u));
    word0 = copymemory((value2 + 2896u), value4, 344u);
    if (load<U8>(value2, 3240)) goto done5;
    store<U8>(value2, 3240, 1u);
done5:;
    value8 = 0.0f;
    value12 = load<F32>((value2 + 2916u), 0u);
    value10 = load<F32>((value2 + 2912u), 0u);
    value16 = load<F32>((value2 + 2908u), 0u);
    value17 = load<F32>((value2 + 2904u), 0u);
    value13 = load<F32>((value2 + 2900u), 0u);
    value14 = load<F32>(value2, 2896);
    if (!U32(load<F32>(value2, 3328) >= 0.0f)) goto done6;
    value4 = load<U32>(value2, 3300);
    if (value4 <= 1u) {
        real1 = load<F32>((value2 + 3980u), 0u);
        value6 = (load<F32>((value2 + 3972u), 0u)) * 0.5f;
        value6 = real1 + (value6 + (value6 + (load<F32>((value2 + 3976u), 0u))));
        value17 = value17 + value6;
        value14 = value14 + value6;
        value10 = value10 + value6;
    }
    switch (value4) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>((value2 + 3980u), 0u);
    value6 = (load<F32>((value2 + 3972u), 0u)) * 0.5f;
    value6 = real1 + (value6 + (value6 + (load<F32>((value2 + 3976u), 0u))));
    value16 = value16 + value6;
    value12 = value12 + value6;
    value13 = value13 + value6;
done6:;
    arg2 = load<U32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    do {
        value18 = value9;
        value9 = value8;
        real0 = value9;
        value8 = value18;
        real1 = value8;
    } while (real0 > real1);
    value8 = load<F32>(arg2, 4);
    value7 = 0.0f;
    do {
        value19 = value8;
        value8 = value7;
        real0 = value8;
        value7 = value19;
        real1 = value7;
    } while (real0 > real1);
    value7 = load<F32>(arg2, 8);
    value6 = 0.0f;
    do {
        value20 = value7;
        value7 = value6;
        real0 = value7;
        value6 = value20;
        real1 = value6;
    } while (real0 > real1);
    value6 = load<F32>(arg2, 12);
    do {
        value11 = value6;
        value6 = value15;
        real0 = value6;
        value15 = value11;
        real1 = value15;
    } while (real0 > real1);
    store<F32>(arg1, 44, value12);
    store<F32>(arg1, 40, value10);
    store<F32>(arg1, 36, value16);
    store<F32>(arg1, 32, value17);
    store<F32>(arg1, 28, value13);
    store<F32>(arg1, 24, value14);
    store<U64>(arg1, 8, 0ull);
    store<F32>(arg1, 20, (U32(value6 > value12) ? value6 : (U32(value12 > value15) ? value15 : value12)));
    store<F32>(arg1, 16, (U32(value7 > value10) ? value7 : (U32(value10 > value20) ? value20 : value10)));
    store<F32>(arg1, 4, (U32(value8 > value13) ? value8 : (U32(value13 > value19) ? value19 : value13)));
    store<F32>(arg1, 0, (U32(value9 > value14) ? value9 : (U32(value14 > value18) ? value18 : value14)));
    clientmem::popframe(frame, 400);
}

// 原函式 2024
void buffers2024(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real1;
    frame = clientmem::pushframe(192);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(value4, 0);
    word0 = value5;
    value5 = load<U32>(value5, 0) + 1u;
    store<U32>(word0, 0, value5);
    value5 = load<U32>(value4, 4) + (value5 * 40u);
    value6 = load<U32>(value4, 8);
    store<U64>(value5, 32, load<U64>(value6, 8));
    store<U64>(value5, 24, load<U64>(value6, 0));
    if (load<U8>(arg2, 872)) goto done2;
    value5 = load<U32>(value4, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(value5, 8));
    store<U64>(frame, 24, load<U64>(value5, 0));
    store<U32>(frame, 20, 4294967295u);
    value5 = frame + 40u;
    store<U32>(frame, 12, value5);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value5);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg2 + 668u));
    word0 = copymemory((arg2 + 728u), value5, 144u);
    if (load<U8>(arg2, 872)) goto done2;
    store<U8>(arg2, 872, 1u);
done2:;
    value7 = load<F32>(arg2, 728);
    value9 = load<F32>(arg2, 732);
    value10 = load<F32>(arg2, 736);
    value8 = load<F32>(arg2, 740);
    value11 = load<F32>(arg2, 744);
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    value5 = word0 + (load<U32>(word1, 0) * 40u);
    value12 = load<F32>(arg2, 748);
    store<F32>(value5, 60, value12);
    store<F32>(value5, 56, value11);
    store<F32>(value5, 52, value8);
    store<F32>(value5, 48, value10);
    store<F32>(value5, 44, value9);
    store<F32>(value5, 40, value7);
    arg2 = load<U32>(value4, 12);
    store<F32>(arg2, 4, (value9 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value12 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value8 + load<F32>(arg2, 12)));
    value8 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value7 > value8) ? value7 : value8));
    value7 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value7 < value11) ? value11 : value7));
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value7 < value10) ? value10 : value7));
    arg2 = load<U32>(value4, 8);
    real1 = load<F32>(arg2, 4) - value9;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value12;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value4 = load<U32>(arg1, 0);
    arg2 = load<U32>(value4, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value4, 4) + (arg2 * 40u);
    value5 = load<U32>(value4, 8);
    store<U64>(arg2, 32, load<U64>(value5, 8));
    store<U64>(arg2, 24, load<U64>(value5, 0));
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 4692750811720056832ull);
    store<U64>(arg2, 48, 4692750811720056832ull);
    store<U64>(arg2, 40, 4692750811720056832ull);
    arg2 = load<U32>(value4, 12);
    real1 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + 10.0f));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + 10.0f));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + 10.0f));
    arg2 = load<U32>(value4, 8);
    real1 = load<F32>(arg2, 4) + -10.0f;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) + -10.0f;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value4 = load<U32>(arg1, 0);
    arg2 = load<U32>(value4, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value4, 4) + (arg2 * 40u);
    value5 = load<U32>(value4, 8);
    store<U64>(arg2, 32, load<U64>(value5, 8));
    store<U64>(arg2, 24, load<U64>(value5, 0));
    if (load<U8>(arg3, 872)) goto done3;
    arg2 = load<U32>(value4, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters542((frame + 184u), (arg3 + 668u));
    word0 = copymemory((arg3 + 728u), arg2, 144u);
    if (load<U8>(arg3, 872)) goto done3;
    store<U8>(arg3, 872, 1u);
done3:;
    value7 = load<F32>(arg3, 728);
    value9 = load<F32>(arg3, 732);
    value10 = load<F32>(arg3, 736);
    value8 = load<F32>(arg3, 740);
    value11 = load<F32>(arg3, 744);
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value12 = load<F32>(arg3, 748);
    store<F32>(arg2, 60, value12);
    store<F32>(arg2, 56, value11);
    store<F32>(arg2, 52, value8);
    store<F32>(arg2, 48, value10);
    store<F32>(arg2, 44, value9);
    store<F32>(arg2, 40, value7);
    arg2 = load<U32>(value4, 12);
    store<F32>(arg2, 4, (value9 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value12 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value8 + load<F32>(arg2, 12)));
    value8 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value7 > value8) ? value7 : value8));
    value7 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value7 < value11) ? value11 : value7));
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value7 < value10) ? value10 : value7));
    arg2 = load<U32>(value4, 8);
    real1 = load<F32>(arg2, 4) - value9;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value12;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    arg3 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg1, 56, 4692750811720056832ull);
    store<U64>(arg1, 48, 4692750811720056832ull);
    store<U64>(arg1, 40, 4692750811720056832ull);
    arg1 = load<U32>(arg2, 12);
    real1 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + 10.0f));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + 10.0f));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + 10.0f));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) + -10.0f;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) + -10.0f;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 192);
}

// 原函式 2025
void buffers2025(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 real1;
    frame = clientmem::pushframe(160);
    value4 = load<U32>(arg1, 0);
    value2 = load<U32>(value4, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(value4, 4) + (value2 * 40u);
    value5 = load<U32>(value4, 8);
    store<U64>(value2, 32, load<U64>(value5, 8));
    store<U64>(value2, 24, load<U64>(value5, 0));
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value2, 56, 4759178907331854336ull);
    store<U64>(value2, 48, 4759178907331854336ull);
    store<U64>(value2, 40, 4759178907331854336ull);
    value2 = load<U32>(value4, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 35.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 35.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 35.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 35.0f));
    value2 = load<U32>(value4, 8);
    real1 = load<F32>(value2, 0) + -35.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -35.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value4 = load<U32>(arg1, 0);
    value2 = load<U32>(value4, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(value4, 4) + (value2 * 40u);
    value5 = load<U32>(value4, 8);
    store<U64>(value2, 32, load<U64>(value5, 8));
    store<U64>(value2, 24, load<U64>(value5, 0));
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value2, 56, 1084227584ull);
    store<U64>(value2, 48, 1084227584ull);
    store<U64>(value2, 40, 1084227584ull);
    value2 = load<U32>(value4, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 5.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 5.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 5.0f));
    value2 = load<U32>(value4, 8);
    real1 = load<F32>(value2, 0) + -5.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -5.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(value2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(value2, 4) + (arg1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(arg1, 32, load<U64>(value4, 8));
    store<U64>(arg1, 24, load<U64>(value4, 0));
    if (load<U8>(arg2, 208)) goto done2;
    arg1 = load<U32>(value2, 8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, load<U64>(arg1, 8));
    store<U64>(frame, 32, load<U64>(arg1, 0));
    store<U32>(frame, 28, 4294967295u);
    arg1 = frame + 48u;
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg1);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters1470((frame + 152u), arg2, (arg2 + 48u));
    word0 = copymemory((arg2 + 104u), arg1, 104u);
    if (load<U8>(arg2, 208)) goto done2;
    store<U8>(arg2, 208, 1u);
done2:;
    value8 = load<F32>(arg2, 104);
    value6 = load<F32>(arg2, 108);
    value7 = load<F32>(arg2, 112);
    value9 = load<F32>(arg2, 116);
    value10 = load<F32>(arg2, 120);
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value11 = load<F32>(arg2, 124);
    store<F32>(arg1, 60, value11);
    store<F32>(arg1, 56, value10);
    store<F32>(arg1, 52, value9);
    store<F32>(arg1, 48, value7);
    store<F32>(arg1, 44, value6);
    store<F32>(arg1, 40, value8);
    arg1 = load<U32>(value2, 12);
    store<F32>(arg1, 0, (value8 + load<F32>(arg1, 0)));
    store<F32>(arg1, 16, (value10 + load<F32>(arg1, 16)));
    store<F32>(arg1, 8, (value7 + load<F32>(arg1, 8)));
    value7 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value6 < value11) ? value11 : value6));
    value6 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value6 < value9) ? value9 : value6));
    arg1 = load<U32>(value2, 8);
    real1 = load<F32>(arg1, 0) - value8;
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8) - value10;
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 160);
}

// 原函式 2108
void buffers2108(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    U32 worldactive2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, real0;
    frame = clientmem::pushframe(144);
    value4 = arg2 + 12228u;
    if (load<U8>(arg2, 12300)) goto done2;
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 0);
    clientstate::ensurediscovery();
    real0 = 0.0f;
    if (!clientstate::discoveryactive::get()) goto done5;
    real0 = 0.0f;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive2 ? clientmem::worldbase : 0u), 9u))) goto done5;
    if (load<U8>(arg2, 12208)) goto done6;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 0));
    store<U32>(frame, 20, 4294967295u);
    arg3 = frame + 40u;
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, (frame + 20u));
    recordwriters1197(frame, (arg2 + 16u));
    recordwriters1197(frame, (arg2 + 6056u));
    word0 = copymemory((arg2 + 12104u), arg3, 104u);
    if (load<U8>(arg2, 12208)) goto done6;
    store<U8>(arg2, 12208, 1u);
done6:;
    value7 = load<F32>(arg2, 12124);
    value8 = load<F32>(arg2, 12120);
    value9 = load<F32>(arg2, 12116);
    value10 = load<F32>(arg2, 12112);
    value11 = load<F32>(arg2, 12108);
    real0 = load<F32>(arg2, 12104);
done5:;
    value12 = real0;
    store<F32>(arg2, 12296, value7);
    store<F32>(arg2, 12292, value8);
    store<F32>(arg2, 12288, value9);
    store<F32>(arg2, 12284, value10);
    store<F32>(arg2, 12280, value11);
    store<F32>(arg2, 12276, value12);
    store<F32>(arg2, 12272, value5);
    store<F32>(arg2, 12268, value6);
    store<F32>(arg2, 12264, value5);
    store<F32>(arg2, 12260, value6);
    store<F32>(arg2, 12256, value5);
    store<F32>(arg2, 12252, value6);
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(arg2, 12248, (U32(value5 < value7) ? value7 : value5));
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 12244, (U32(value6 < value8) ? value8 : value6));
    store<F32>(arg2, 12240, (U32(value5 < value9) ? value9 : value5));
    store<F32>(arg2, 12236, (U32(value6 < value10) ? value10 : value6));
    store<F32>(arg2, 12232, (U32(value5 < value11) ? value11 : value5));
    store<F32>(arg2, 12228, (U32(value6 < value12) ? value12 : value6));
    if (load<U8>(arg2, 12300)) goto done2;
    store<U8>(arg2, 12300, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 144);
}

// 原函式 2121
void buffers2121(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(160);
    value4 = arg1 + 104u;
    if (load<U8>(arg1, 208)) goto done2;
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 8, load<U64>(arg2, 8));
    store<U64>(frame, 0, load<U64>(arg2, 0));
    store<U32>(frame, 44, 4294967295u);
    value3 = frame + 48u;
    store<U32>(frame, 36, value3);
    store<U32>(frame, 32, frame);
    store<U32>(frame, 28, value3);
    store<U32>(frame, 24, (frame + 44u));
    store<U32>(frame, 152, (frame + 24u));
    recordwriters1470((frame + 152u), arg1, (arg1 + 48u));
    word0 = copymemory(value4, value3, 104u);
    if (load<U8>(arg1, 208)) goto done2;
    store<U8>(arg1, 208, 1u);
done2:;
    store<F32>(frame, 24, load<F32>(arg1, 104));
    value5 = frame + 64u;
    value3 = load<U32>(arg2, 24);
    store<U64>(value5, 0, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 56, load<U64>(value3, 8));
    store<U64>(frame, 48, load<U64>(value3, 0));
    store<U32>(frame, 152, 4294967295u);
    store<U32>(frame, 44, 0u);
    store<U32>(frame, 16, arg2);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 20, (frame + 44u));
    store<U32>(frame, 12, (frame + 24u));
    store<U32>(frame, 0, (frame + 152u));
    recordwriters2119(frame, arg1);
    recordwriters2119(frame, (arg1 + 48u));
    store<U64>(value3, 16, load<U64>(value5, 0));
    store<U64>(value3, 8, load<U64>(frame, 56));
    store<U64>(value3, 0, load<U64>(frame, 48));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 160);
}

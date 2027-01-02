#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 2438
void strings2438(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1;
    U64 value5 = 0, value6 = 0;
    F64 value7 = 0, value8 = 0, decimal2;
    F64 magnitude;
    frame = clientmem::pushframe(288);
    switch (load<U32>(arg2, 0)) {
        case 0: goto done4;
        case 1: goto done10;
        case 2: goto done8;
        case 3: goto done7;
        case 4: goto done6;
        case 5: goto done5;
        case 6: goto done9;
        default: goto done2;
    }
done10:;
    value2 = load<U8>(arg2, 8);
    arg2 = value2 ? 4u : 5u;
    store<U8>(arg1, 11, arg2);
    store<U8>(((copymemory(arg1, (value2 ? 393705u : 394568u), arg2)) + arg2), 0u, 0u);
    goto done3;
done9:;
    store<U64>(frame, 0, load<U64>(arg2, 8));
    arg2 = frame + 32u;
    word0 = recordwriters440(arg2, 21u, 399209u, frame);
    value2 = textlength(arg2);
    word0 = value2;
    if (word0 >= 4294967280u) goto done2;
    if (value2 >= 11u) {
        value4 = (value2 + 16u) & 4294967280u;
        arg2 = newblock(value4);
        store<U32>(arg1, 8, (value4 | 2147483648u));
        store<U32>(arg1, 0, arg2);
        store<U32>(arg1, 4, value2);
        arg1 = arg2;
        goto done12;
    }
    store<U8>(arg1, 11, value2);
    if (value2) {
    done12:;
        word0 = copymemory(arg1, (frame + 32u), value2);
    }
    store<U8>((arg1 + value2), 0u, 0u);
    goto done3;
done8:;
    value2 = 392838u;
    value8 = load<F64>(arg2, 8);
    magnitude = __builtin_fabs(value8);
    if (magnitude < 9007199254740992.0) {
        word0 = 393307u;
        word1 = 392838u;
        value7 = value8;
        value5 = __builtin_bit_cast(U64, value7);
        arg2 = (U32((value5 >> (52ull & 63)))) & 2047u;
        value2 = arg2 - 1023u;
        if (arg2 >= 1075u) {
            store<F64>(frame, 24, value7);
            if (U32(!U32(!(value5 & 4503599627370495ull))) & U32(value2 == 1024u)) goto done16;
            decimal2 = __builtin_bit_cast(F64, (value5 & 9223372036854775808ull));
            goto done15;
        }
        if (arg2 <= 1022u) {
            store<U64>(frame, 24, (value5 & 9223372036854775808ull));
            decimal2 = value7;
            goto done15;
        }
        value6 = U64(value2);
        if (!((value5 << (value6 & 63)) & 4503599627370495ull)) {
            store<F64>(frame, 24, value7);
            decimal2 = __builtin_bit_cast(F64, (value5 & 9223372036854775808ull));
            goto done15;
        }
        value5 = U64(S64(18442240474082181120ull) >> (S64(value6) & 63)) & value5;
        store<U64>(frame, 24, value5);
        value7 = value7 - __builtin_bit_cast(F64, value5);
    done16:;
        decimal2 = value7;
    done15:;
        value2 = U32(U32(decimal2 == 0.0) ? word0 : word1);
    }
    store<F64>(frame, 16, value8);
    value2 = recordwriters440((frame + 32u), 256u, value2, (frame + 16u));
    word0 = value2;
    if (word0 >= 4294967280u) goto done2;
    if (value2 >= 11u) {
        value4 = (value2 + 16u) & 4294967280u;
        arg2 = newblock(value4);
        store<U32>(arg1, 8, (value4 | 2147483648u));
        store<U32>(arg1, 0, arg2);
        store<U32>(arg1, 4, value2);
        arg1 = arg2;
        goto done21;
    }
    store<U8>(arg1, 11, value2);
    if (value2) {
    done21:;
        arg1 = (copymemory(arg1, (frame + 32u), value2)) + value2;
    }
    store<U8>(arg1, 0, 0u);
    goto done3;
done7:;
    arg2 = load<U32>(arg2, 8);
    word0 = arg2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        goto done3;
    }
    word1 = load<U32>(arg2, 0);
    initterminatedtext(arg1, word1, load<U32>(arg2, 4));
    goto done3;
done6:;
    store<U8>(arg1, 11, 5u);
    store<U8>(arg1, 5, 0u);
    store<U32>(arg1, 0, load<U32>(364518u, 0));
    store<U8>(arg1, 4, U32(load<U8>(364522u, 0)));
    goto done3;
done5:;
    store<U8>(arg1, 11, 6u);
    store<U8>(arg1, 6, 0u);
    store<U32>(arg1, 0, load<U32>(371711u, 0));
    store<U16>(arg1, 4, U32(load<U16>(371715u, 0)));
    goto done3;
done4:;
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, 1819047278u);
    store<U8>(arg1, 11, 4u);
done3:;
    clientmem::popframe(frame, 288);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2442
void strings2442(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, scratch9 = 0, value10 = 0, frame = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1, word2;
    U64 value16 = 0, value17 = 0, value18 = 0, wide1, wide2;
    value6 = load<U32>(arg2, 0);
    value2 = textlength(value6);
    word0 = value2;
    if (word0 < 4u) {
        value5 = value6;
        value4 = value2;
        value3 = value4;
        word0 = value3;
        goto done2;
    }
    value3 = value2 - 4u;
    if (value3 & 4u) {
        value4 = value2;
        word0 = value6;
        goto done4;
    }
    value4 = load<U32>(value6, 0) * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value2 = value3;
    word0 = value6 + 4u;
done4:;
    value5 = word0;
    if (value3 < 4u) goto done2;
    value3 = value2;
    do {
        value2 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value5, 0) * 1540483477u;
        value4 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done2:;
    switch ((value3 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value4 = (U32(load<U8>(value5, 2)) << 16) ^ value4;
done9:;
    value4 = (U32(load<U8>(value5, 1)) << 8) ^ value4;
done8:;
    value4 = (value4 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done7:;
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value16 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value16 = (value16 >> (32ull & 63)) ^ value16;
    value18 = (value16 & 127ull) * 72340172838076673ull;
    value12 = U32(value16);
    value5 = value12 >> 7;
    value8 = load<U32>(6377640u, 0);
    scratch9 = load<U32>(6377636u, 0);
    value10 = load<U32>(6377648u, 0);
    word0 = arg1;
repeat15:;
    value5 = value5 & value10;
    value17 = load<U64>((scratch9 + value5), 0u);
    value16 = value17 ^ value18;
    value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value16)) {
        value3 = textlength(value6);
        do {
            value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value5) & value10;
            value4 = value8 + (value2 * 24u);
            word2 = textview{value4}.size(frame);
            if (value3 == word2) {
                if (!value3) goto done16;
                word1 = load<U32>(value4, 0);
                if (!(comparebytes((frame ? word1 : value4), value6, value3))) goto done16;
            }
            value16 = (value16 - 1ull) & value16;
            wide1 = value16;
        } while (wide1 != 0ull);
    }
    word1 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word1)) {
        value7 = value7 + 8u;
        value5 = value7 + value5;
        goto repeat15;
    done16:;
        if (value2 != 4294967295u) goto done13;
    }
    value5 = 0u;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(6377636u, 0);
    value3 = load<U32>(6377648u, 0);
    value7 = value3 & (value12 >> 7);
    value16 = load<U64>((value2 + value7), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value5 = value5 + 8u;
            value7 = (value5 + value7) & value3;
            value16 = load<U64>((value2 + value7), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value16;
        } while (!wide1);
    }
    value7 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value7) & value3;
    value5 = load<U32>(6377652u, 0);
    if (value5) goto done22;
    value5 = 0u;
    if (U32(load<U8>((value2 + value7), 0u)) == 254u) goto done22;
    value2 = load<U32>(6377648u, 0);
    word1 = value2;
    if (!word1) {
        owners2441(1u);
        goto done23;
    }
    word1 = load<U32>(6377644u, 0);
    if (!(word1 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch25;
    value2 = 0u;
    scratch9 = stackptr - 32u;
    word1 = 6377652u;
    value5 = load<U32>(6377636u, 0);
    value8 = load<U32>(6377648u, 0);
    value4 = value5 + value8;
    value7 = value4 + 1u;
    word2 = value7;
    if (word2 != value5) {
        value3 = value5;
        value6 = value8 - 7u;
        value10 = ((value6 >> 3) + 1u) & 3u;
        if (value10) {
            do {
                value16 = load<U64>(value3, 0) & 9259542123273814144ull;
                store<U64>(value3, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value3 = value3 + 8u;
                ++value2;
                word2 = value2;
            } while (word2 != value10);
        }
        if (value6 <= 23u) goto done28;
        do {
            value16 = load<U64>(value3, 0) & 9259542123273814144ull;
            store<U64>(value3, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(value3, 8) & 9259542123273814144ull;
            store<U64>(value3, 8, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(value3, 16) & 9259542123273814144ull;
            store<U64>(value3, 16, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(value3, 24) & 9259542123273814144ull;
            store<U64>(value3, 24, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value3 = value3 + 32u;
            word2 = value3;
        } while (word2 != value7);
    }
    value16 = load<U64>(value5, 0);
    store<U8>(value4, 0, 255u);
    store<U64>(value4, 1, value16);
    if (!value8) {
        word2 = 0u;
        goto done26;
    done28:;
        value16 = load<U64>(value5, 0);
        store<U8>(value4, 0, 255u);
        store<U64>(value4, 1, value16);
    }
    value13 = value8 & 7u;
    value14 = load<U32>(6377640u, 0);
    value10 = 0u;
repeat33:;
    value15 = value5 + value10;
    word2 = value15;
    if (U32(load<U8>(word2, 0)) != 254u) goto done34;
    value6 = value14 + (value10 * 24u);
    word2 = load<U32>(value6, 0);
    value2 = load<U8>(value6, 11);
    value4 = S32(S8(value2)) < 0;
    value3 = value4 ? word2 : value6;
    word2 = load<U32>(value6, 4);
    value2 = value4 ? word2 : value2;
    word2 = value2;
    if (word2 < 4u) {
        value4 = value2;
        value7 = value4;
        word2 = value7;
        goto done35;
    }
    value7 = value2 - 4u;
    word2 = value7;
    if (word2 & 4u) {
        value4 = value2;
        goto done37;
    }
    value4 = load<U32>(value3, 0) * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value3 = value3 + 4u;
    value2 = value7;
done37:;
    if (value7 < 4u) goto done35;
    do {
        value7 = load<U32>(value3, 4) * 1540483477u;
        word2 = ((value7 >> 24) ^ value7) * 1540483477u;
        value7 = load<U32>(value3, 0) * 1540483477u;
        value4 = word2 ^ (((((value7 >> 24) ^ value7) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        value7 = value2;
        word2 = value7;
    } while (value2 > 3u);
done35:;
    switch ((value7 - 1u)) {
        case 0: goto done41;
        case 1: goto done42;
        case 2: goto done43;
        default: goto done40;
    }
done43:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done42:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done41:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done40:;
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value16 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value7 = U32(((value16 >> (32ull & 63)) ^ value16));
    value4 = (value7 >> 7) & value8;
    value3 = value4;
    word2 = value3;
    value16 = load<U64>((value4 + value5), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        value2 = 0u;
        value3 = value4;
        do {
            value2 = value2 + 8u;
            value3 = (value2 + value3) & value8;
            value16 = load<U64>((value5 + value3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide2 = value16;
        } while (!wide2);
    }
    value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value3) & value8;
    word2 = value2;
    if ((((word2 - value4) ^ (value10 - value4)) & value8) <= 7u) {
        value2 = value7 & 127u;
        store<U8>(value15, 0, value2);
        store<U8>((((value8 & (value10 - 8u)) + value13) + value5), 1u, value2);
        goto done34;
    }
    value3 = value2 + value5;
    value4 = U32(load<U8>(value3, 0));
    word2 = value3;
    value3 = value7 & 127u;
    store<U8>(word2, 0, value3);
    store<U8>((((value8 & (value2 - 8u)) + value13) + value5), 1u, value3);
    if (value4 == 128u) {
        value2 = value14 + (value2 * 24u);
        store<U64>(value2, 0, load<U64>(value6, 0));
        store<U32>(value2, 8, load<U32>(value6, 8));
        store<U64>(value6, 0, 0ull);
        store<U32>(value6, 8, 0u);
        store<U32>(value2, 20, load<U32>(value6, 20));
        store<U64>(value2, 12, load<U64>(value6, 12));
        store<U64>(value6, 12, 0ull);
        store<U32>(value6, 20, 0u);
        store<U8>(value15, 0, 128u);
        store<U8>((((value8 & (value10 - 8u)) + value13) + value5), 1u, 128u);
        goto done34;
    }
    value3 = load<U32>(value6, 0);
    store<U32>(scratch9, 24, load<U32>(value6, 4));
    store<U32>(scratch9, 27, load<U32>(value6, 7));
    store<U64>(value6, 0, 0ull);
    value4 = U32(load<U8>(value6, 11));
    store<U32>(value6, 8, 0u);
    store<U32>(scratch9, 16, load<U32>(value6, 20));
    store<U64>(scratch9, 8, load<U64>(value6, 12));
    store<U64>(value6, 12, 0ull);
    store<U32>(value6, 20, 0u);
    value2 = value14 + (value2 * 24u);
    store<U32>(value6, 8, load<U32>(value2, 8));
    store<U64>(value6, 0, load<U64>(value2, 0));
    store<U64>(value6, 12, load<U64>(value2, 12));
    store<U32>(value6, 20, load<U32>(value2, 20));
    store<U32>(value2, 0, value3);
    value3 = load<U32>(scratch9, 27);
    value7 = load<U32>(scratch9, 24);
    store<U8>(value2, 11, value4);
    store<U32>(value2, 4, value7);
    store<U32>(value2, 7, value3);
    store<U32>(scratch9, 24, 0u);
    store<U32>(scratch9, 27, 0u);
    store<U32>(value2, 20, load<U32>(scratch9, 16));
    store<U64>(value2, 12, load<U64>(scratch9, 8));
    store<U32>(scratch9, 16, 0u);
    store<U64>(scratch9, 8, 0ull);
    --value10;
done34:;
    ++value10;
    word2 = value10;
    if (word2 != value8) goto repeat33;
    word2 = U32(value8 == 7u) ? 6u : (value8 - (value8 >> 3));
done26:;
    store<U32>(word1, 0, (word2 - load<U32>(6377644u, 0)));
    goto done23;
branch25:;
    owners2441(((value2 << 1) | 1u));
done23:;
    value2 = 0u;
    value5 = load<U32>(6377636u, 0);
    value4 = load<U32>(6377648u, 0);
    value3 = value4 & (value12 >> 7);
    value16 = load<U64>((value5 + value3), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value2 = value2 + 8u;
            value3 = (value2 + value3) & value4;
            value16 = load<U64>((value5 + value3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value16;
        } while (!wide1);
    }
    store<U32>(frame, 12, value2);
    store<U32>(frame, 8, (((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value3) & value4));
    value7 = load<U32>(frame, 8);
    value5 = load<U32>(6377652u, 0);
    value2 = load<U32>(6377636u, 0);
done22:;
    store<U32>(6377644u, 0, (load<U32>(6377644u, 0) + 1u));
    store<U32>(6377652u, 0, U32(value5 - U32(U32(load<U8>((value2 + value7), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    value2 = value7;
    value8 = load<U32>(6377640u, 0);
    value5 = load<U32>(arg2, 0);
    value4 = textlength(value5);
    word1 = value4;
    if (!(word1 >= 4294967280u)) {
        arg2 = value8 + (value2 * 24u);
        if (value4 >= 11u) {
            value7 = (value4 + 16u) & 4294967280u;
            value3 = newblock(value7);
            store<U32>(arg2, 8, (value7 | 2147483648u));
            store<U32>(arg2, 0, value3);
            store<U32>(arg2, 4, value4);
            goto done51;
        }
        store<U8>(arg2, 11, value4);
        value3 = arg2;
        if (value4) {
        done51:;
            word1 = copymemory(value3, value5, value4);
        }
        store<U8>((value3 + value4), 0u, 0u);
        store<U32>(arg2, 20, 0u);
        store<U64>(arg2, 12, 0ull);
        arg2 = load<U32>(6377636u, 0);
        value5 = arg2 + value2;
        value3 = value12 & 127u;
        store<U8>(value5, 0, value3);
        value4 = load<U32>(6377648u, 0);
        store<U8>((arg2 + ((value4 & (value2 - 8u)) + (value4 & 7u))), 1u, value3);
        word1 = 1u;
        goto done12;
    done13:;
        value5 = value2 + scratch9;
        word1 = 0u;
    done12:;
        store<U8>(word0, 8, word1);
        store<U32>(arg1, 0, value5);
        store<U32>(arg1, 4, (value8 + (value2 * 24u)));
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2446
void strings2446() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, word0;
    U64 value8 = 0;
    frame = clientmem::pushframe(128);
    if (!load<U8>(5664968u, 0)) {
        owners1624();
        store<U8>(5664968u, 0, 1u);
    }
    value5 = load<U32>(5664964u, 0);
    store<U32>(frame, 120, 0u);
    store<U64>(frame, 112, 0ull);
    value8 = load<U64>(value5, 0);
    value3 = U32(value8);
    value0 = U32((value8 >> (32ull & 63)));
    if (value0 < 4u) {
        value1 = value0;
        value2 = value1;
        word0 = value2;
        goto done3;
    }
    value2 = value0 - 4u;
    if (value2 & 4u) {
        value1 = value0;
        goto done5;
    }
    value1 = load<U32>(value3, 0) * 1540483477u;
    value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ (value0 * 1540483477u);
    value3 = value3 + 4u;
    value0 = value2;
done5:;
    if (value2 < 4u) goto done3;
    value2 = value0;
    do {
        value0 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value0 >> 24) ^ value0) * 1540483477u;
        value0 = load<U32>(value3, 0) * 1540483477u;
        value1 = word0 ^ (((((value0 >> 24) ^ value0) * 1540483477u) ^ (value1 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        word0 = value2;
    } while (word0 > 3u);
done3:;
    switch ((value2 - 1u)) {
        case 0: goto done9;
        case 1: goto done10;
        case 2: goto done11;
        default: goto done8;
    }
done11:;
    value1 = (U32(load<U8>(value3, 2)) << 16) ^ value1;
done10:;
    value1 = (U32(load<U8>(value3, 1)) << 8) ^ value1;
done9:;
    value1 = (value1 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done8:;
    value0 = ((value1 >> 13) ^ value1) * 1540483477u;
    store<U32>(frame, 32, ((value0 >> 15) ^ value0));
    value0 = frame + 48u;
    word0 = recordwriters440(value0, 64u, 427662u, (frame + 32u));
    value6 = appendcstring((frame + 112u), value0);
    value0 = load<U32>(value5, 8);
    if (!value0) goto branch12;
    value5 = load<U32>(value5, 16);
    value7 = value5 + (value0 << 3);
repeat13:;
    value8 = load<U64>(value5, 0);
    value3 = U32(value8);
    value1 = U32((value8 >> (32ull & 63)));
    if (value1 < 4u) {
        value2 = value1;
        value0 = value2;
        word0 = value0;
        goto done14;
    }
    value0 = value1 - 4u;
    if (value0 & 4u) {
        value2 = value1;
        goto done16;
    }
    value2 = load<U32>(value3, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value1 * 1540483477u);
    value3 = value3 + 4u;
    value1 = value0;
done16:;
    if (value0 < 4u) goto done14;
    do {
        value0 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value0 >> 24) ^ value0) * 1540483477u;
        value0 = load<U32>(value3, 0) * 1540483477u;
        value2 = word0 ^ (((((value0 >> 24) ^ value0) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value1 = value1 - 8u;
        value0 = value1;
        word0 = value0;
    } while (value1 > 3u);
done14:;
    switch ((value0 - 1u)) {
        case 0: goto done20;
        case 1: goto done21;
        case 2: goto done22;
        default: goto done19;
    }
done22:;
    value2 = (U32(load<U8>(value3, 2)) << 16) ^ value2;
done21:;
    value2 = (U32(load<U8>(value3, 1)) << 8) ^ value2;
done20:;
    value2 = (value2 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done19:;
    value0 = ((value2 >> 13) ^ value2) * 1540483477u;
    store<U32>(frame, 16, ((value0 >> 15) ^ value0));
    value0 = frame + 48u;
    word0 = recordwriters440(value0, 64u, 427662u, (frame + 16u));
    word0 = appendcstring(value6, value0);
    value5 = value5 + 8u;
    word0 = value5;
    if (word0 != value7) goto repeat13;
branch12:;
    value5 = load<U32>(value6, 0);
    value7 = load<S8>(value6, 11);
    value3 = U32(S32(value7) < 0) ? value5 : value6;
    value0 = textlength(value3);
    if (value0 < 4u) {
        value1 = value0;
        value2 = value1;
        word0 = value2;
        goto done23;
    }
    value2 = value0 - 4u;
    if (value2 & 4u) {
        value1 = value0;
        goto done25;
    }
    value1 = load<U32>(value3, 0) * 1540483477u;
    value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ (value0 * 1540483477u);
    value3 = U32(U32(U32(S32(value7) < 0) ? value5 : value6) + 4u);
    value0 = value2;
done25:;
    if (value2 < 4u) goto done23;
    value2 = value0;
    do {
        value0 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value0 >> 24) ^ value0) * 1540483477u;
        value0 = load<U32>(value3, 0) * 1540483477u;
        value1 = word0 ^ (((((value0 >> 24) ^ value0) * 1540483477u) ^ (value1 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        word0 = value2;
    } while (word0 > 3u);
done23:;
    switch ((value2 - 1u)) {
        case 0: goto done29;
        case 1: goto done30;
        case 2: goto done31;
        default: goto done28;
    }
done31:;
    value1 = (U32(load<U8>(value3, 2)) << 16) ^ value1;
done30:;
    value1 = (U32(load<U8>(value3, 1)) << 8) ^ value1;
done29:;
    value1 = (value1 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done28:;
    value0 = ((value1 >> 13) ^ value1) * 1540483477u;
    store<U32>(frame, 0, ((value0 >> 15) ^ value0));
    value0 = frame + 48u;
    word0 = recordwriters440(value0, 64u, 366949u, frame);
    value0 = textlength(value0);
    if (value0 < 4294967280u) {
        if (value0 >= 11u) {
            value2 = (value0 + 16u) & 4294967280u;
            value1 = newblock(value2);
            store<U32>(5664980u, 0, (value2 | 2147483648u));
            store<U32>(5664972u, 0, value1);
            store<U32>(5664976u, 0, value0);
            goto done34;
        }
        store<U8>(5664983u, 0, value0);
        value1 = 5664972u;
        if (value0) {
        done34:;
            word0 = copymemory(value1, (frame + 48u), value0);
        }
        store<U8>((value0 + value1), 0u, 0u);
        textview{value6}.release();
        clientmem::popframe(frame, 128);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2493
void strings2493(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest3;
    U32 copydest4;
    U32 frame = 0, value9 = 0, value11 = 0, word0;
    U32 copydest;
    U32 copydest2;
    frame = clientmem::pushframe(16);
    value3 = textlength(arg2);
    if (!(value3 < 4294967280u)) goto branch2;
    if (value3 >= 11u) {
        value4 = (value3 + 16u) & 4294967280u;
        value2 = newblock(value4);
        store<U32>(arg1, 8, (value4 | 2147483648u));
        store<U32>(arg1, 0, value2);
        store<U32>(arg1, 4, value3);
        goto done4;
    }
    store<U8>(arg1, 11, value3);
    value2 = arg1;
    if (value3) {
    done4:;
        word0 = copymemory(value2, arg2, value3);
    }
    store<U8>((value2 + value3), 0u, 0u);
    store<U64>(arg1, 20, 0ull);
    store<U8>(arg1, 16, 0u);
    store<U32>(arg1, 12, 4294967295u);
    value4 = arg1 + 28u;
    store<U64>(value4, 0, 0ull);
    store<U32>(arg1, 36, 0u);
    if (load<U8>(5634176u, 0)) goto done6;
    store<U64>(5634164u, 0, 0ull);
    store<U32>(5634172u, 0, 0u);
    store<U8>(5634176u, 0, 1u);
    value3 = load<U32>(arg1, 28);
    if (!value3) goto done6;
    store<U32>(value3, 0, (load<U32>(value3, 0) - 1u));
    value2 = load<U32>(arg1, 36);
    value5 = load<U32>(arg1, 32);
    if (value5) {
        store<U32>(value5, 8, value2);
        value2 = load<U32>(arg1, 36);
        goto done7;
    }
    store<U32>(value3, 4, value2);
done7:;
    store<U32>((value2 ? (value2 + 4u) : (value3 + 8u)), 0u, value5);
done6:;
    store<U32>(5634164u, 0, (load<U32>(5634164u, 0) + 1u));
    store<U32>(arg1, 28, 5634164u);
    value2 = load<U32>(5634172u, 0);
    store<U32>(arg1, 36, 0u);
    store<U32>(arg1, 32, value2);
    if (!load<U32>(5634168u, 0)) {
        store<U32>(5634168u, 0, value4);
    }
    if (value2) {
        store<U32>(value2, 8, value4);
    }
    store<U32>(5634172u, 0, value4);
    store<U32>(frame, 12, 0u);
    store<U32>(frame, 8, 0u);
    value5 = 0u;
    if (!comparebytes(arg2, 423620u, 7u)) {
        strings788((arg2 + 7u), (frame + 12u), (frame + 8u));
        value11 = load<U32>(frame, 12);
        value5 = load<U32>(frame, 8);
    }
    value2 = clientstate::imagefreecount::get();
    if (value2) {
        word0 = (clientstate::imagefreeids::get() + (value2 << 2)) - 4u;
        value9 = load<U32>(word0, 0);
        clientstate::imagefreecount::set((value2 - 1u));
        goto done12;
    }
    value9 = clientstate::imagenextid::get();
    clientstate::imagenextid::set((value9 + 1u));
done12:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value6 = clientstate::commandbytes::get();
    value4 = value6 + 1u;
    if (word0 >= value4) {
        value2 = clientstate::commanddata::get();
        goto done15;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value4);
    value7 = clientstate::commanddata::get();
    value2 = allocblock(value3);
    copydest = copymemory(value2, value7, value6);
    freeblock(value7);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value3);
done15:;
    store<U8>((value2 + value6), 0u, 71u);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value6 = value6 + 5u;
    if (word0 >= value6) {
        value2 = clientstate::commanddata::get();
        goto done19;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value6);
    value7 = clientstate::commanddata::get();
    value2 = allocblock(value3);
    copydest2 = copymemory(value2, value7, value4);
    freeblock(value7);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value3);
done19:;
    store<U32>((value2 + value4), 0u, value9);
    clientstate::commandbytes::set(value6);
    owners544(4648940u, arg2, textlength(arg2));
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value4 = value5 ? (value5 - value11) : 0u;
    arg2 = clientstate::commandcapacity::get();
    word0 = arg2;
    value5 = clientstate::commandbytes::get();
    value3 = value5 + 4u;
    if (word0 >= value3) {
        value2 = clientstate::commanddata::get();
        goto done23;
    }
    value2 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = value2;
        value2 = arg2 << 1;
    } while (arg2 < value3);
    value6 = clientstate::commanddata::get();
    value2 = allocblock(arg2);
    copydest3 = copymemory(value2, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(arg2);
done23:;
    store<U32>((value2 + value5), 0u, value4);
    clientstate::commandbytes::set(value3);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg2 = clientstate::commandcapacity::get();
    word0 = arg2;
    value5 = value3 + value4;
    if (word0 >= value5) {
        value2 = clientstate::commanddata::get();
        goto done27;
    }
    value2 = arg2 ? (arg2 << 1) : 64u;
    do {
        arg2 = value2;
        value2 = arg2 << 1;
    } while (arg2 < value5);
    value6 = clientstate::commanddata::get();
    value2 = allocblock(arg2);
    copydest4 = copymemory(value2, value6, value3);
    freeblock(value6);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(arg2);
done27:;
    word0 = copymemory((value2 + value3), value11, value4);
    clientstate::commandbytes::set(value5);
    store<U32>(arg1, 12, value9);
    clientmem::popframe(frame, 16);
    return;
branch2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2495
U32 strings2495() {
    U32 value0 = 0, value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, word0;
    frame = clientmem::pushframe(144);
    strings610((frame + 112u), 399519u);
    if (load<U8>(frame, 124)) {
        store<U32>(frame, 136, load<U32>(frame, 120));
        store<U32>(frame, 120, 0u);
        store<U64>(frame, 128, load<U64>(frame, 112));
        store<U64>(frame, 112, 0ull);
        value3 = load<U32>(frame, 132);
        word0 = load<U8>(frame, 139);
        goto done2;
    }
    store<U8>(frame, 128, 0u);
    store<U8>(frame, 139, 0u);
    word0 = 0u;
done2:;
    value7 = word0;
    word0 = load<U32>(frame, 128);
    value0 = S32(S8(value7)) < 0;
    value4 = value0 ? word0 : (frame + 128u);
    value6 = value0 ? value3 : (value7 & 255u);
    if (!value6) {
        value0 = 0u;
        goto done5;
    }
    value3 = value4 + value6;
    value0 = value4;
    do {
        value5 = value1 + 1u;
        if (!load<U8>(value0, 0)) {
            value3 = 64u;
            do {
                value0 = value3;
                value3 = value0 << 1;
            } while (value0 <= value1);
            value7 = allocblock(value0);
            freeblock(0u);
            word0 = copymemory(value7, value4, value5);
            goto done4;
        }
        value1 = value5;
        ++value0;
        word0 = value0;
    } while (word0 != value3);
    value0 = 64u;
    do {
        value1 = value0;
        value0 = value1 << 1;
    } while (value1 < value6);
    value0 = allocblock(value1);
    freeblock(0u);
done5:;
    value3 = copymemory(value0, value4, value6);
    value5 = value6 + 1u;
    word0 = value5;
    if (word0 <= value1) {
        value0 = value1;
        value7 = value3;
        goto done11;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value5);
    value7 = allocblock(value0);
    word0 = copymemory(value7, value3, value6);
    freeblock(value3);
done11:;
    store<U8>((value6 + value7), 0u, 0u);
done4:;
    textview{frame, 128}.release();
    if (!load<U8>(frame, 124)) goto done15;
    textview{frame, 112}.release();
done15:;
    if (U32(load<U8>(6370540u, 0)) & 1u) {
        value4 = load<U32>(6370536u, 0);
        goto done16;
    }
    store<U32>(frame, 96, 0u);
    value4 = browserint(4642221u, 303300u, (frame + 96u));
    store<U8>(6370540u, 0, 1u);
    store<U32>(6370536u, 0, value4);
done16:;
    value6 = textlength(value4) + 1u;
    value8 = value5 + value6;
    if (value8 <= value0) {
        value3 = value7;
        goto done18;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value8);
    value3 = allocblock(value0);
    word0 = copymemory(value3, value7, value5);
    freeblock(value7);
done18:;
    word0 = copymemory((value3 + value5), value4, value6);
    if (U32(load<U8>(6370548u, 0)) & 1u) {
        value5 = load<U32>(6370544u, 0);
        goto done21;
    }
    store<U32>(frame, 80, 0u);
    value5 = browserint(4642282u, 303300u, (frame + 80u));
    store<U8>(6370548u, 0, 1u);
    store<U32>(6370544u, 0, value5);
done21:;
    value7 = textlength(value5) + 1u;
    value6 = value8 + value7;
    if (value6 <= value0) {
        value4 = value3;
        goto done23;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value6);
    value4 = allocblock(value0);
    word0 = copymemory(value4, value3, value8);
    freeblock(value3);
done23:;
    word0 = copymemory((value4 + value8), value5, value7);
    if (U32(load<U8>(6370556u, 0)) & 1u) {
        value1 = load<U32>(6370552u, 0);
        goto done26;
    }
    store<U32>(frame, 64, 0u);
    value1 = browserint(4642354u, 303300u, (frame + 64u));
    store<U8>(6370556u, 0, 1u);
    store<U32>(6370552u, 0, value1);
done26:;
    value1 = (value1 << 1) ^ U32(S32(value1) >> (31 & 31));
    value5 = 0u;
    do {
        value3 = value1 > 127u;
        store<U8>(((frame + 112u) + value5), 0u, ((value1 & 127u) | (value3 << 7)));
        ++value5;
        value1 = value1 >> 7;
    } while (value3);
    value8 = value5 + value6;
    if (value8 <= value0) {
        value3 = value4;
        goto done29;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value8);
    value3 = allocblock(value0);
    word0 = copymemory(value3, value4, value6);
    freeblock(value4);
done29:;
    word0 = copymemory((value3 + value6), (frame + 112u), value5);
    if (U32(load<U8>(6370564u, 0)) & 1u) {
        value4 = load<U32>(6370560u, 0);
        goto done32;
    }
    store<U32>(frame, 48, 0u);
    value4 = browserint(4642397u, 303300u, (frame + 48u));
    store<U8>(6370564u, 0, 1u);
    store<U32>(6370560u, 0, value4);
done32:;
    value5 = textlength(value4) + 1u;
    value6 = value8 + value5;
    if (value6 <= value0) {
        value7 = value3;
        goto done34;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value6);
    value7 = allocblock(value0);
    word0 = copymemory(value7, value3, value8);
    freeblock(value3);
done34:;
    word0 = copymemory((value7 + value8), value4, value5);
    if (U32(load<U8>(6370572u, 0)) & 1u) {
        value4 = load<U32>(6370568u, 0);
        goto done37;
    }
    store<U32>(frame, 32, 0u);
    value4 = browserint(4642458u, 303300u, (frame + 32u));
    store<U8>(6370572u, 0, 1u);
    store<U32>(6370568u, 0, value4);
done37:;
    value5 = textlength(value4) + 1u;
    value8 = value6 + value5;
    if (value8 <= value0) {
        value3 = value7;
        goto done39;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value8);
    value3 = allocblock(value0);
    word0 = copymemory(value3, value7, value6);
    freeblock(value7);
done39:;
    word0 = copymemory((value3 + value6), value4, value5);
    if (U32(load<U8>(6370580u, 0)) & 1u) {
        value5 = load<U32>(6370576u, 0);
        goto done42;
    }
    store<U32>(frame, 16, 0u);
    value5 = browserint(4642546u, 303300u, (frame + 16u));
    store<U8>(6370580u, 0, 1u);
    store<U32>(6370576u, 0, value5);
done42:;
    value7 = textlength(value5) + 1u;
    value6 = value8 + value7;
    if (value6 <= value0) {
        value4 = value3;
        goto done44;
    }
    value1 = value0 ? (value0 << 1) : 64u;
    do {
        value0 = value1;
        value1 = value0 << 1;
    } while (value0 < value6);
    value4 = allocblock(value0);
    word0 = copymemory(value4, value3, value8);
    freeblock(value3);
done44:;
    word0 = copymemory((value4 + value8), value5, value7);
    if (U32(load<U8>(6370588u, 0)) & 1u) {
        value1 = load<U32>(6370584u, 0);
        goto done47;
    }
    store<U32>(frame, 0, 0u);
    value1 = browserint(4642605u, 303300u, frame);
    store<U8>(6370588u, 0, 1u);
    store<U32>(6370584u, 0, value1);
done47:;
    value1 = (value1 << 1) ^ U32(S32(value1) >> (31 & 31));
    value5 = 0u;
    do {
        value3 = value1 > 127u;
        store<U8>(((frame + 112u) + value5), 0u, ((value1 & 127u) | (value3 << 7)));
        ++value5;
        value1 = value1 >> 7;
    } while (value3);
    value8 = value5 + value6;
    if (value8 <= value0) {
        value3 = value4;
        goto done50;
    }
    value0 = value0 ? (value0 << 1) : 64u;
    do {
        value1 = value0;
        value0 = value1 << 1;
    } while (value1 < value8);
    value3 = allocblock(value1);
    word0 = copymemory(value3, value4, value6);
    freeblock(value4);
done50:;
    word0 = copymemory((value3 + value6), (frame + 112u), value5);
    value0 = sdiv<S32>(value8, 4u);
    value4 = value3 + (value0 << 2);
    value1 = 27u;
    if ((value8 + 3u) >= 7u) {
        value0 = 0u - value0;
        do {
            value7 = load<U32>((value4 + (value0 << 2)), 0u);
            word0 = value1 ^ ((((value7 * 3432918353u) >> 17) | (value7 * 380141568u)) * 461845907u);
            value1 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
            ++value0;
        } while (value0);
    }
    value0 = 0u;
    switch (((value8 & 3u) - 1u)) {
        case 0: goto done56;
        case 1: goto done57;
        case 2: goto done58;
        default: goto done55;
    }
done58:;
    value0 = U32(load<U8>(value4, 2)) << 16;
done57:;
    value0 = (U32(load<U8>(value4, 1)) << 8) | value0;
done56:;
    value0 = value0 ^ U32(load<U8>(value4, 0));
    value1 = ((((value0 * 3432918353u) >> 17) | (value0 * 380141568u)) * 461845907u) ^ value1;
done55:;
    freeblock(value3);
    clientmem::popframe(frame, 144);
    value0 = value1 ^ value8;
    value0 = ((value0 >> 16) ^ value0) * 2246822507u;
    value0 = ((value0 >> 13) ^ value0) * 3266489909u;
    return ((value0 >> 16) ^ value0);
}

// 原函式 2496
U32 strings2496(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, F64 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 value11 = 0, value12 = 0, word0;
    if (arg3 >= 4294967280u) goto done2;
    if (arg3 >= 11u) {
        value12 = (arg3 + 16u) & 4294967280u;
        value11 = newblock(value12);
        store<U32>(arg1, 8, (value12 | 2147483648u));
        store<U32>(arg1, 0, value11);
        store<U32>(arg1, 4, arg3);
        goto done4;
    }
    store<U8>(arg1, 11, arg3);
    value11 = arg1;
    if (arg3) {
    done4:;
        word0 = copymemory(value11, arg2, arg3);
    }
    store<U8>((arg3 + value11), 0u, 0u);
    if (arg5 >= 4294967280u) goto done2;
    if (arg5 >= 11u) {
        arg2 = (arg5 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 20, (arg2 | 2147483648u));
        store<U32>(arg1, 12, arg3);
        store<U32>(arg1, 16, arg5);
        goto done7;
    }
    arg3 = arg1 + 12u;
    store<U8>(arg1, 23, arg5);
    if (arg5) {
    done7:;
        word0 = copymemory(arg3, arg4, arg5);
    }
    store<U8>((arg3 + arg5), 0u, 0u);
    if (arg7 >= 4294967280u) goto done2;
    if (arg7 >= 11u) {
        arg2 = (arg7 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 32, (arg2 | 2147483648u));
        store<U32>(arg1, 24, arg3);
        store<U32>(arg1, 28, arg7);
        goto done10;
    }
    arg3 = arg1 + 24u;
    store<U8>(arg1, 35, arg7);
    if (arg7) {
    done10:;
        word0 = copymemory(arg3, arg6, arg7);
    }
    store<U8>((arg3 + arg7), 0u, 0u);
    if (arg10 >= 4294967280u) goto done2;
    if (arg10 >= 11u) {
        arg2 = (arg10 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 44, (arg2 | 2147483648u));
        store<U32>(arg1, 36, arg3);
        store<U32>(arg1, 40, arg10);
        goto done13;
    }
    arg3 = arg1 + 36u;
    store<U8>(arg1, 47, arg10);
    if (arg10) {
    done13:;
        word0 = copymemory(arg3, arg9, arg10);
    }
    store<U8>((arg3 + arg10), 0u, 0u);
    store<F64>(arg1, 48, arg8);
    arg2 = textlength(arg11);
    if (arg2 >= 4294967280u) goto done2;
    if (arg2 >= 11u) {
        arg3 = (arg2 + 16u) & 4294967280u;
        arg5 = newblock(arg3);
        store<U32>((arg1 + 64u), 0u, (arg3 | 2147483648u));
        store<U32>(arg1, 56, arg5);
        store<U32>(arg1, 60, arg2);
        goto done16;
    }
    arg5 = arg1 + 56u;
    store<U8>(arg1, 67, arg2);
    if (arg2) {
    done16:;
        word0 = copymemory(arg5, arg11, arg2);
    }
    store<U8>((arg2 + arg5), 0u, 0u);
    store<U8>(arg1, 108, 0u);
    store<U8>(arg1, 68, 0u);
    if (load<U8>(arg11, 0)) {
        strings2493((arg1 + 68u), arg11);
        store<U8>(arg1, 108, 1u);
    }
    return arg1;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2545
void strings2545(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, word0, word1, word2, word3;
    U64 value21 = 0, value22 = 0;
    F64 value23 = 0;
    F64 magnitude;
    frame = clientmem::pushframe(12320);
    if (clientstate::discoveryactive::get()) {
        indirect1284();
        clientstate::discoveryactive::set(0u);
    }
    value7 = load<U32>(input, 0);
    value4 = load<U32>(input, 4);
    if (load<U32>(input, 12)) {
        store<U32>(input, 12, 0u);
        value2 = load<U32>(input, 8);
        value3 = value2 + 1u;
        store<U32>(input, 8, value3);
        value1 = value2 + 2u;
        word0 = value1;
        if (word0 > value4) goto done3;
        store<U32>(input, 8, value1);
        value6 = load<S8>((value3 + value7), 0u);
        value3 = value6 & 127u;
        if (S32(value6) >= 0) goto done4;
        if (value1 == value4) goto done4;
        value2 = value2 + 3u;
        if (value2 <= value4) goto done6;
        value2 = value1;
        goto done5;
    }
    value2 = load<U32>(input, 8);
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 > value4) goto done3;
    store<U32>(input, 8, value1);
    value6 = load<S8>((value2 + value7), 0u);
    value3 = value6 & 127u;
    if (S32(value6) >= 0) goto done4;
    if (value1 == value4) goto done4;
    value2 = value2 + 2u;
    if (value4 < value2) {
        value2 = value1;
        goto done8;
    }
    store<U32>(input, 8, value2);
    value8 = U32(load<U8>((value1 + value7), 0u));
done8:;
    value3 = ((value8 & 127u) << 7) | value3;
    if (S32(S8(value8)) >= 0) {
        value1 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done4;
    }
    value8 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done12;
    }
    store<U32>(input, 8, value1);
    value8 = U32(load<U8>((value2 + value7), 0u));
done12:;
    value3 = ((value8 & 127u) << 14) | value3;
    if (S32(S8(value8)) >= 0) goto done4;
    if (value1 == value4) goto done4;
    value8 = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done14;
    }
    store<U32>(input, 8, value2);
    value8 = U32(load<U8>((value1 + value7), 0u));
done14:;
    value3 = ((value8 & 127u) << 21) | value3;
    if (S32(S8(value8)) >= 0) {
        value1 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done4;
    }
    value8 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done18;
    }
    store<U32>(input, 8, value1);
    value8 = U32(load<U8>((value2 + value7), 0u));
done18:;
    value3 = (value8 << 28) | value3;
    goto done4;
done6:;
    store<U32>(input, 8, value2);
    value8 = U32(load<U8>((value1 + value7), 0u));
done5:;
    value3 = ((value8 & 127u) << 7) | value3;
    if (S32(S8(value8)) >= 0) {
        value1 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done4;
    }
    value8 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done22;
    }
    store<U32>(input, 8, value1);
    value8 = U32(load<U8>((value2 + value7), 0u));
done22:;
    value3 = ((value8 & 127u) << 14) | value3;
    if (S32(S8(value8)) >= 0) goto done4;
    if (value1 == value4) goto done4;
    value8 = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done24;
    }
    store<U32>(input, 8, value2);
    value8 = U32(load<U8>((value1 + value7), 0u));
done24:;
    value3 = ((value8 & 127u) << 21) | value3;
    if (S32(S8(value8)) >= 0) {
        value1 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done4;
    }
    value8 = 0u;
    value1 = value2 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done28;
    }
    store<U32>(input, 8, value1);
    value8 = U32(load<U8>((value2 + value7), 0u));
done28:;
    value3 = (value8 << 28) | value3;
done4:;
    if (value3 != 12u) goto done3;
    if (value1 == value4) goto done3;
    value4 = U32(U32(value1 > value4) ? value1 : value4);
    value3 = value1 + value7;
    do {
        if (value1 == value4) goto done3;
        value2 = value1 + 1u;
        store<U32>(input, 8, value2);
        value8 = value1 + value7;
        value1 = value2;
    } while (load<U8>(value8, 0));
    value1 = textlength(value3);
    store<U64>(5650728u, 0, 0ull);
    if (!(value1 < 4294967280u)) goto branch33;
    if (value1 >= 11u) {
        value2 = (value1 + 16u) & 4294967280u;
        value4 = newblock(value2);
        store<U32>(5650744u, 0, (value2 | 2147483648u));
        store<U32>(5650736u, 0, value4);
        store<U32>(5650740u, 0, value1);
        goto done35;
    }
    store<U8>(5650747u, 0, value1);
    value4 = 5650736u;
    if (value1) {
    done35:;
        word0 = copymemory(value4, value3, value1);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U64>(5650748u, 0, 0ull);
    store<U64>(5650756u, 0, 0ull);
    store<U64>(5650764u, 0, 0ull);
    store<U16>(5650792u, 0, 0u);
    store<U8>(5650784u, 0, 0u);
    store<U8>(5650776u, 0, 0u);
    word0 = fillmemory(5650800u, 0u, 4784u);
    store<U64>(5655584u, 0, 0ull);
    store<U64>(5655591u, 0, 0ull);
    word0 = fillmemory(5655600u, 0u, 5529u);
    store<U8>(5661138u, 0, 0u);
    store<U16>(5661136u, 0, 0u);
    store<U16>(5661344u, 0, 1u);
    store<U8>(5661336u, 0, 0u);
    store<U8>(5661328u, 0, 0u);
    store<U8>(5661312u, 0, 0u);
    store<U8>(5661304u, 0, 0u);
    store<U8>(5661296u, 0, 0u);
    store<U8>(5661288u, 0, 0u);
    store<U8>(5661284u, 0, 0u);
    store<U32>(5661280u, 0, 0u);
    store<U8>(5661272u, 0, 0u);
    store<U8>(5661264u, 0, 0u);
    store<U8>(5661256u, 0, 0u);
    store<U16>(5661254u, 0, 0u);
    store<U8>(5661216u, 0, 0u);
    store<U8>(5661208u, 0, 0u);
    store<U8>(5661200u, 0, 0u);
    store<U8>(5661192u, 0, 0u);
    store<U8>(5661184u, 0, 0u);
    store<U8>(5661176u, 0, 0u);
    store<U8>(5661172u, 0, 0u);
    store<U32>(5661168u, 0, 0u);
    store<U8>(5661166u, 0, 0u);
    store<U16>(5661164u, 0, 0u);
    store<U16>(5661159u, 0, 0u);
    store<U8>(5661156u, 0, 0u);
    store<U8>(5661153u, 0, 0u);
    store<U8>(5661150u, 0, 0u);
    store<U32>(5661144u, 0, 0u);
    store<U8>(5661140u, 0, 0u);
    store<U64>(5662241u, 0, 0ull);
    store<U64>(5662236u, 0, 0ull);
    store<U64>(5662228u, 0, 0ull);
    store<U64>(5662184u, 0, 0ull);
    store<U64>(5662192u, 0, 0ull);
    store<U64>(5662200u, 0, 0ull);
    store<U64>(5662208u, 0, 0ull);
    store<U64>(5662216u, 0, 0ull);
    store<U64>(5661348u, 0, 0ull);
    store<U64>(5661356u, 0, 0ull);
    store<U64>(5661364u, 0, 0ull);
    store<U64>(5661372u, 0, 0ull);
    store<U64>(5661380u, 0, 0ull);
    store<U32>(5661388u, 0, 1065353216u);
    store<U64>(5661392u, 0, 0ull);
    store<U64>(5661400u, 0, 0ull);
    store<U64>(5661408u, 0, 0ull);
    store<U64>(5661416u, 0, 0ull);
    store<U64>(5661424u, 0, 0ull);
    store<U64>(5661436u, 0, 0ull);
    store<U32>(5661432u, 0, 1065353216u);
    store<U64>(5661444u, 0, 0ull);
    store<U64>(5661452u, 0, 0ull);
    store<U64>(5661460u, 0, 0ull);
    store<U64>(5661468u, 0, 0ull);
    store<U64>(5661480u, 0, 0ull);
    store<U32>(5661476u, 0, 1065353216u);
    store<U64>(5661488u, 0, 0ull);
    store<U64>(5661496u, 0, 0ull);
    store<U64>(5661504u, 0, 0ull);
    store<U64>(5661512u, 0, 0ull);
    store<U64>(5661524u, 0, 0ull);
    store<U32>(5661520u, 0, 1065353216u);
    store<U64>(5661532u, 0, 0ull);
    store<U64>(5661540u, 0, 0ull);
    store<U64>(5661548u, 0, 0ull);
    store<U64>(5661556u, 0, 0ull);
    store<U32>(5661564u, 0, 1065353216u);
    store<U64>(5661600u, 0, 0ull);
    store<U64>(5661592u, 0, 0ull);
    store<U64>(5661584u, 0, 0ull);
    store<U64>(5661576u, 0, 0ull);
    store<U64>(5661568u, 0, 0ull);
    store<U32>(5661608u, 0, 1065353216u);
    store<U64>(5661644u, 0, 0ull);
    store<U64>(5661636u, 0, 0ull);
    store<U64>(5661628u, 0, 0ull);
    store<U64>(5661620u, 0, 0ull);
    store<U64>(5661612u, 0, 0ull);
    store<U32>(5661652u, 0, 1065353216u);
    store<U64>(5661688u, 0, 0ull);
    store<U64>(5661680u, 0, 0ull);
    store<U64>(5661672u, 0, 0ull);
    store<U64>(5661664u, 0, 0ull);
    store<U64>(5661656u, 0, 0ull);
    store<U32>(5661696u, 0, 1065353216u);
    store<U64>(5661732u, 0, 0ull);
    store<U64>(5661724u, 0, 0ull);
    store<U64>(5661716u, 0, 0ull);
    store<U64>(5661708u, 0, 0ull);
    store<U64>(5661700u, 0, 0ull);
    store<U32>(5661740u, 0, 1065353216u);
    store<U64>(5661776u, 0, 0ull);
    store<U64>(5661768u, 0, 0ull);
    store<U64>(5661760u, 0, 0ull);
    store<U64>(5661752u, 0, 0ull);
    store<U64>(5661744u, 0, 0ull);
    store<U32>(5661784u, 0, 1065353216u);
    store<U64>(5661820u, 0, 0ull);
    store<U64>(5661812u, 0, 0ull);
    store<U64>(5661804u, 0, 0ull);
    store<U64>(5661796u, 0, 0ull);
    store<U64>(5661788u, 0, 0ull);
    store<U32>(5661828u, 0, 1065353216u);
    store<U64>(5661864u, 0, 0ull);
    store<U64>(5661856u, 0, 0ull);
    store<U64>(5661848u, 0, 0ull);
    store<U64>(5661840u, 0, 0ull);
    store<U64>(5661832u, 0, 0ull);
    store<U32>(5661872u, 0, 1065353216u);
    store<U64>(5661908u, 0, 0ull);
    store<U64>(5661900u, 0, 0ull);
    store<U64>(5661892u, 0, 0ull);
    store<U64>(5661884u, 0, 0ull);
    store<U64>(5661876u, 0, 0ull);
    store<U32>(5661916u, 0, 1065353216u);
    store<U64>(5661952u, 0, 0ull);
    store<U64>(5661944u, 0, 0ull);
    store<U64>(5661936u, 0, 0ull);
    store<U64>(5661928u, 0, 0ull);
    store<U64>(5661920u, 0, 0ull);
    store<U32>(5661960u, 0, 1065353216u);
    store<U64>(5661996u, 0, 0ull);
    store<U64>(5661988u, 0, 0ull);
    store<U64>(5661980u, 0, 0ull);
    store<U64>(5661972u, 0, 0ull);
    store<U64>(5661964u, 0, 0ull);
    store<U32>(5662004u, 0, 1065353216u);
    store<U64>(5662040u, 0, 0ull);
    store<U64>(5662032u, 0, 0ull);
    store<U64>(5662024u, 0, 0ull);
    store<U64>(5662016u, 0, 0ull);
    store<U64>(5662008u, 0, 0ull);
    store<U32>(5662048u, 0, 1065353216u);
    store<U64>(5662084u, 0, 0ull);
    store<U64>(5662076u, 0, 0ull);
    store<U64>(5662068u, 0, 0ull);
    store<U64>(5662060u, 0, 0ull);
    store<U64>(5662052u, 0, 0ull);
    store<U32>(5662092u, 0, 1065353216u);
    store<U64>(5662128u, 0, 0ull);
    store<U64>(5662120u, 0, 0ull);
    store<U64>(5662112u, 0, 0ull);
    store<U64>(5662104u, 0, 0ull);
    store<U64>(5662096u, 0, 0ull);
    store<U32>(5662136u, 0, 1065353216u);
    store<U64>(5662172u, 0, 0ull);
    store<U64>(5662164u, 0, 0ull);
    store<U64>(5662156u, 0, 0ull);
    store<U64>(5662148u, 0, 0ull);
    store<U64>(5662140u, 0, 0ull);
    store<U8>(5662274u, 0, 1u);
    store<U16>(5662272u, 0, 1u);
    store<U32>(5662268u, 0, 65537u);
    store<U8>(5662264u, 0, 0u);
    store<U8>(5662260u, 0, 0u);
    store<U8>(5662256u, 0, 0u);
    store<U16>(5662252u, 0, 1u);
    store<U32>(5662224u, 0, 1065353216u);
    store<U32>(5662180u, 0, 1065353216u);
    store<U8>(5662283u, 0, 0u);
    store<U64>(5662275u, 0, 0ull);
    store<U8>(5662288u, 0, 1u);
    store<U32>(5662284u, 0, 65537u);
    store<U8>(5662293u, 0, 0u);
    store<U32>(5662289u, 0, 0u);
    store<U8>(5662300u, 0, 1u);
    store<U16>(5662298u, 0, 1u);
    store<U32>(5662294u, 0, 1u);
    store<U8>(5662305u, 0, 0u);
    store<U32>(5662301u, 0, 0u);
    store<U8>(5662353u, 0, 0u);
    store<U8>(5662352u, 0, 1u);
    store<U8>(5662344u, 0, 0u);
    store<U8>(5662336u, 0, 0u);
    store<U8>(5662320u, 0, 0u);
    store<U8>(5662312u, 0, 0u);
    store<U8>(5662310u, 0, 0u);
    store<U32>(5662306u, 0, 65537u);
    store<U64>(5662368u, 0, 0ull);
    store<U64>(5662376u, 0, 0ull);
    store<U64>(5662384u, 0, 4294967296ull);
    store<U8>(5662364u, 0, 0u);
    store<U32>(5662360u, 0, 0u);
    word0 = fillmemory(5662392u, 0u, 150u);
    clientstate::discoveryactive::set(1u);
    store<U32>(5650864u, 0, 5u);
    if (!load<U32>(input, 12)) {
        value1 = load<U32>(input, 8);
        goto done37;
    }
    store<U32>(input, 12, 0u);
    value1 = load<U32>(input, 8) + 1u;
    store<U32>(input, 8, value1);
done37:;
    value8 = load<U32>(input, 0);
    value2 = value8 + value1;
    value3 = value2;
    word0 = value3;
    value6 = load<U32>(input, 4);
    if (value1 >= value6) goto done39;
    value4 = value6 + value8;
    value3 = value2;
    do {
        value7 = value1 + 1u;
        store<U32>(input, 8, value7);
        if (!U32(load<U8>((value1 + value8), 0u))) goto done39;
        ++value3;
        value1 = value7;
        word0 = value1;
    } while (word0 != value6);
    value3 = value4;
done39:;
    assigntextbytes(5650748u, value2, (value3 - value2));
    if (!load<U32>(input, 12)) {
        value1 = load<U32>(input, 8);
        goto done41;
    }
    store<U32>(input, 12, 0u);
    value1 = load<U32>(input, 8) + 1u;
    store<U32>(input, 8, value1);
done41:;
    value8 = load<U32>(input, 0);
    value2 = value8 + value1;
    value3 = value2;
    word0 = value3;
    value6 = load<U32>(input, 4);
    if (value1 >= value6) goto done43;
    value4 = value6 + value8;
    value3 = value2;
    do {
        value7 = value1 + 1u;
        store<U32>(input, 8, value7);
        if (!U32(load<U8>((value1 + value8), 0u))) goto done43;
        ++value3;
        value1 = value7;
        word0 = value1;
    } while (word0 != value6);
    value3 = value4;
done43:;
    assigntextbytes(5650760u, value2, (value3 - value2));
    value6 = input;
    value1 = load<U32>(value6, 8);
    input = value1 + 1u;
    word0 = input;
    value3 = load<U32>(value6, 4);
    word1 = value3;
    if (word0 > word1) goto done48;
    word0 = load<U32>(value6, 0) + value1;
    value4 = U32(load<U8>(word0, 0));
    value7 = load<U32>(value6, 12);
    value2 = value7 + 1u;
    store<U32>(value6, 12, value2);
    value4 = value4 & (1u << (value7 & 31));
    if (value2 == 8u) {
        store<U32>(value6, 8, input);
        store<U32>(value6, 12, 0u);
        if (!(value4 & 255u)) goto done48;
        store<U8>(5650784u, 0, 1u);
        store<U64>(5650776u, 0, 0ull);
        value4 = load<U32>(value6, 0);
        goto done47;
    }
    if (!(value4 & 255u)) goto done48;
    store<U8>(5650784u, 0, 1u);
    store<U64>(5650776u, 0, 0ull);
    value4 = load<U32>(value6, 0);
    if (!value2) {
        input = value1;
        goto done47;
    }
    store<U32>(value6, 8, input);
    store<U32>(value6, 12, 0u);
    value1 = value1 + 2u;
    word0 = value1;
    if (word0 > value3) goto done46;
    store<U32>(value6, 8, value1);
    input = load<S8>((input + value4), 0u);
    value22 = U64((input & 127u));
    if (S32(input) >= 0) goto done46;
    if (value1 == value3) goto done46;
    value21 = 7ull;
    do {
        value2 = 0u;
        input = value1 + 1u;
        word1 = input;
        if (value3 >= word1) {
            store<U32>(value6, 8, input);
            value2 = U32(load<U8>((value1 + value4), 0u));
            value1 = input;
        }
        value22 = ((U64(value2) & 127ull) << (value21 & 63)) | value22;
        if (S32(S8(value2)) >= 0) goto done46;
        if (value21 > 56ull) goto done46;
        value21 = value21 + 7ull;
    } while (value1 != value3);
    goto done46;
done48:;
    if (load<U8>(5650784u, 0)) {
        store<U8>(5650784u, 0, 0u);
    }
    goto done45;
done47:;
    do {
        value2 = 0u;
        value1 = input + 1u;
        word1 = value1;
        if (value3 >= word1) {
            store<U32>(value6, 8, value1);
            value2 = U32(load<U8>((input + value4), 0u));
            input = value1;
        }
        value22 = ((U64(value2) & 127ull) << (value21 & 63)) | value22;
        if (S32(S8(value2)) >= 0) goto done46;
        if (value21 > 56ull) goto done46;
        value21 = value21 + 7ull;
    } while (input != value3);
done46:;
    store<U64>(5650776u, 0, value22);
done45:;
    value7 = 0u;
    value1 = 0u;
    input = load<U32>(value6, 8);
    value2 = input + 1u;
    if (value2 > load<U32>(value6, 4)) goto done56;
    word0 = load<U32>(value6, 0) + input;
    input = U32(load<U8>(word0, 0));
    value1 = load<U32>(value6, 12);
    value3 = value1 + 1u;
    store<U32>(value6, 12, value3);
    value1 = (input >> (value1 & 31)) & 1u;
    if (value3 != 8u) goto done56;
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value2);
done56:;
    store<U8>(5650793u, 0, value1);
    store<U64>(5650800u, 0, recordwriters1283(value6));
    mathusers2544(recordwriters1283(value6));
    value9 = load<U32>(value6, 4);
    if (load<U32>(value6, 12)) {
        value2 = 5650824u;
        value3 = 0u;
        do {
            value8 = load<U32>(value6, 0);
            if (!(value7 & 1u)) {
                value1 = 0u;
                store<U32>(value6, 12, 0u);
                value7 = load<U32>(value6, 8);
                value4 = value7 + 1u;
                store<U32>(value6, 8, value4);
                input = value7 + 2u;
                word0 = input;
                if (word0 > value9) goto done58;
                store<U32>(value6, 8, input);
                value4 = load<S8>((value4 + value8), 0u);
                value1 = value4 & 127u;
                if (S32(value4) >= 0) goto done58;
                if (input == value9) goto done58;
                value4 = 0u;
                value7 = value7 + 3u;
                word0 = value7;
                if (word0 <= value9) goto done60;
                value7 = input;
                goto done59;
            }
            value1 = 0u;
            input = load<U32>(value6, 8);
            value7 = input + 1u;
            word0 = value7;
            if (word0 > value9) goto done58;
            store<U32>(value6, 8, value7);
            value4 = load<S8>((input + value8), 0u);
            value1 = value4 & 127u;
            if (S32(value4) >= 0) goto done58;
            if (value7 == value9) goto done58;
            value4 = 0u;
            input = input + 2u;
            word1 = input;
            if (value9 < word1) {
                input = value7;
                goto done62;
            }
            store<U32>(value6, 8, input);
            value4 = U32(load<U8>((value7 + value8), 0u));
        done62:;
            value1 = ((value4 & 127u) << 7) | value1;
            if (S32(S8(value4)) >= 0) goto done58;
            if (input == value9) goto done58;
            value4 = 0u;
            value7 = input + 1u;
            word1 = value7;
            if (value9 < word1) {
                value7 = input;
                goto done64;
            }
            store<U32>(value6, 8, value7);
            value4 = U32(load<U8>((input + value8), 0u));
        done64:;
            value1 = ((value4 & 127u) << 14) | value1;
            if (S32(S8(value4)) >= 0) goto done58;
            if (value7 == value9) goto done58;
            input = 0u;
            value4 = value7 + 1u;
            word1 = value4;
            if (value9 < word1) {
                value4 = value7;
                goto done66;
            }
            store<U32>(value6, 8, value4);
            input = U32(load<U8>((value7 + value8), 0u));
        done66:;
            value1 = ((input & 127u) << 21) | value1;
            if (S32(S8(input)) >= 0) goto done58;
            if (value4 == value9) goto done58;
            input = value4 + 1u;
            word1 = input;
            if (value9 >= word1) {
                store<U32>(value6, 8, input);
                word0 = load<U8>((value4 + value8), 0u);
                goto done68;
            }
            word0 = 0u;
        done68:;
            value1 = (word0 << 28) | value1;
            goto done58;
        done60:;
            store<U32>(value6, 8, value7);
            value4 = U32(load<U8>((input + value8), 0u));
        done59:;
            value1 = ((value4 & 127u) << 7) | value1;
            if (S32(S8(value4)) >= 0) goto done58;
            if (value7 == value9) goto done58;
            value4 = 0u;
            input = value7 + 1u;
            word1 = input;
            if (value9 < word1) {
                input = value7;
                goto done69;
            }
            store<U32>(value6, 8, input);
            value4 = U32(load<U8>((value7 + value8), 0u));
        done69:;
            value1 = ((value4 & 127u) << 14) | value1;
            if (S32(S8(value4)) >= 0) goto done58;
            if (input == value9) goto done58;
            value7 = 0u;
            value4 = input + 1u;
            word1 = value4;
            if (value9 < word1) {
                value4 = input;
                goto done71;
            }
            store<U32>(value6, 8, value4);
            value7 = U32(load<U8>((input + value8), 0u));
        done71:;
            value1 = ((value7 & 127u) << 21) | value1;
            if (S32(S8(value7)) >= 0) goto done58;
            if (value4 == value9) goto done58;
            input = value4 + 1u;
            word1 = input;
            if (value9 >= word1) {
                store<U32>(value6, 8, input);
                word0 = load<U8>((value4 + value8), 0u);
                goto done73;
            }
            word0 = 0u;
        done73:;
            value1 = (word0 << 28) | value1;
        done58:;
            store<U32>(value2, 0, value1);
            value7 = 1u;
            ++value3;
            value2 = (value3 << 2) + 5650824u;
            value1 = 0u;
        } while (value3 != 1190u);
        goto done31;
    branch33:;
        abortapp();
        __builtin_trap();
    }
    value3 = load<U32>(value6, 8);
    value8 = 5650824u;
    do {
        input = value3 + 1u;
        word1 = input;
        if (value9 < word1) {
            value1 = 0u;
            goto done75;
        }
        value10 = load<U32>(value6, 0);
        store<U32>(value6, 8, input);
        value2 = load<S8>((value3 + value10), 0u);
        value1 = value2 & 127u;
        if (S32(value2) >= 0) {
            value3 = input;
            goto done75;
        }
        if (input == value9) {
            value3 = input;
            goto done75;
        }
        value4 = 0u;
        value3 = value3 + 2u;
        word1 = value3;
        if (value9 < word1) {
            value3 = input;
            goto done79;
        }
        store<U32>(value6, 8, value3);
        value4 = U32(load<U8>((input + value10), 0u));
    done79:;
        value1 = ((value4 & 127u) << 7) | value1;
        if (S32(S8(value4)) >= 0) goto done75;
        if (value3 == value9) goto done75;
        value4 = 0u;
        value2 = value3 + 1u;
        if (value9 < value2) {
            value2 = value3;
            goto done81;
        }
        store<U32>(value6, 8, value2);
        value4 = U32(load<U8>((value3 + value10), 0u));
    done81:;
        value1 = ((value4 & 127u) << 14) | value1;
        if (S32(S8(value4)) >= 0) {
            value3 = value2;
            goto done75;
        }
        if (value2 == value9) {
            value3 = value2;
            goto done75;
        }
        value3 = 0u;
        value4 = value2 + 1u;
        word1 = value4;
        if (value9 < word1) {
            value4 = value2;
            goto done85;
        }
        store<U32>(value6, 8, value4);
        value3 = U32(load<U8>((value2 + value10), 0u));
    done85:;
        value1 = ((value3 & 127u) << 21) | value1;
        if (S32(S8(value3)) >= 0) {
            value3 = value4;
            goto done75;
        }
        if (value4 == value9) {
            value3 = value4;
            goto done75;
        }
        value2 = 0u;
        value3 = value4 + 1u;
        word1 = value3;
        if (value9 < word1) {
            value3 = value4;
            goto done89;
        }
        store<U32>(value6, 8, value3);
        value2 = U32(load<U8>((value4 + value10), 0u));
    done89:;
        value1 = (value2 << 28) | value1;
    done75:;
        store<U32>(value8, 0, value1);
        ++value7;
        value8 = (value7 << 2) + 5650824u;
        value1 = 0u;
    } while (value7 != 1190u);
done31:;
    do {
        if (!load<U32>(value6, 12)) {
            value4 = load<U32>(value6, 8);
            goto done92;
        }
        store<U32>(value6, 12, 0u);
        value4 = load<U32>(value6, 8) + 1u;
        store<U32>(value6, 8, value4);
    done92:;
        word0 = value1 + 5662400u;
        input = value4 + 1u;
        word1 = input;
        if (word1 <= load<U32>(value6, 4)) {
            store<U32>(value6, 8, input);
            word1 = load<U32>(value6, 0) + value4;
            word1 = load<U8>(word1, 0);
            goto done94;
        }
        word1 = 0u;
    done94:;
        store<U8>(word0, 0, word1);
        ++value1;
        word0 = value1;
    } while (word0 != 142u);
    value3 = load<U32>(value6, 0);
    value8 = 0u;
    value2 = load<U32>(value6, 8);
    value7 = value2 + 1u;
    word0 = value7;
    value9 = load<U32>(value6, 4);
    if (word0 > value9) {
        value1 = value7;
        value7 = value2;
        input = 0u;
        goto done95;
    }
    input = U32(load<U8>((value2 + value3), 0u));
    value1 = load<U32>(value6, 12);
    value4 = value1 + 1u;
    store<U32>(value6, 12, value4);
    input = (input >> (value1 & 31)) & 1u;
    if (value4 != 8u) {
        value1 = value7;
        value7 = value2;
        goto done95;
    }
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value7);
    value1 = value2 + 2u;
done95:;
    store<U8>(5662360u, 0, input);
    if (value1 > value9) goto done99;
    input = U32(load<U8>((value3 + value7), 0u));
    value2 = load<U32>(value6, 12);
    value4 = value2 + 1u;
    store<U32>(value6, 12, value4);
    value8 = (input >> (value2 & 31)) & 1u;
    if (value4 != 8u) goto done99;
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value1);
    value4 = value1 + 1u;
    goto done98;
done99:;
    value4 = value1;
    value1 = value7;
done98:;
    value7 = 0u;
    store<U8>(5662361u, 0, value8);
    if (value4 > value9) {
        value8 = value4;
        value4 = value1;
        input = 0u;
        goto done100;
    }
    input = U32(load<U8>((value1 + value3), 0u));
    value2 = load<U32>(value6, 12);
    value8 = value2 + 1u;
    store<U32>(value6, 12, value8);
    input = (input >> (value2 & 31)) & 1u;
    if (value8 != 8u) {
        value8 = value4;
        value4 = value1;
        goto done100;
    }
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value4);
    value8 = value4 + 1u;
done100:;
    store<U8>(5662362u, 0, input);
    if (value8 > value9) goto done103;
    input = U32(load<U8>((value3 + value4), 0u));
    value1 = load<U32>(value6, 12);
    value2 = value1 + 1u;
    store<U32>(value6, 12, value2);
    value7 = (input >> (value1 & 31)) & 1u;
    if (value2 != 8u) goto done103;
    store<U32>(value6, 12, 0u);
    store<U32>(value6, 8, value8);
done103:;
    store<U8>(5662363u, 0, value7);
    store<U64>(5650816u, 0, recordwriters1283(value6));
    value1 = load<U32>(value6, 0);
    input = load<U32>(value6, 4);
    if (load<U32>(value6, 12)) {
        store<U32>(value6, 12, 0u);
        value2 = load<U32>(value6, 8);
        value4 = value2 + 1u;
        store<U32>(value6, 8, value4);
        value3 = value2 + 2u;
        word0 = value3;
        if (word0 > input) goto done104;
        store<U32>(value6, 8, value3);
        if (S32(U32(load<S8>((value1 + value4), 0u))) >= 0) goto done104;
        if (input == value3) goto done104;
        value4 = value2 + 3u;
        word0 = value4;
        if (word0 > input) goto done104;
        store<U32>(value6, 8, value4);
        if (S32(U32(load<S8>((value1 + value3), 0u))) >= 0) goto done104;
        if (input == value4) goto done104;
        value3 = value2 + 4u;
        word0 = value3;
        if (word0 > input) goto done104;
        store<U32>(value6, 8, value3);
        if (S32(U32(load<S8>((value1 + value4), 0u))) >= 0) goto done104;
        if (input == value3) goto done104;
        value4 = value2 + 5u;
        word0 = value4;
        if (word0 > input) goto done104;
        store<U32>(value6, 8, value4);
        if (S32(U32(load<S8>((value1 + value3), 0u))) >= 0) goto done104;
        if (input == value4) goto done104;
        value4 = value2 + 6u;
        word0 = value4;
        if (word0 <= input) goto done105;
        goto done104;
    }
    value2 = load<U32>(value6, 8);
    value3 = value2 + 1u;
    word0 = value3;
    if (word0 > input) goto done104;
    store<U32>(value6, 8, value3);
    if (S32(U32(load<S8>((value1 + value2), 0u))) >= 0) goto done104;
    if (input == value3) goto done104;
    value4 = value2 + 2u;
    word0 = value4;
    if (word0 > input) goto done104;
    store<U32>(value6, 8, value4);
    if (S32(U32(load<S8>((value1 + value3), 0u))) >= 0) goto done104;
    if (input == value4) goto done104;
    value3 = value2 + 3u;
    word0 = value3;
    if (word0 > input) goto done104;
    store<U32>(value6, 8, value3);
    if (S32(U32(load<S8>((value1 + value4), 0u))) >= 0) goto done104;
    if (input == value3) goto done104;
    value4 = value2 + 4u;
    word0 = value4;
    if (word0 > input) goto done104;
    store<U32>(value6, 8, value4);
    if (S32(U32(load<S8>((value1 + value3), 0u))) >= 0) goto done104;
    if (input == value4) goto done104;
    value4 = value2 + 5u;
    word0 = value4;
    if (word0 > input) goto done104;
done105:;
    store<U32>(value6, 8, value4);
done104:;
    store<U64>(frame, 7, 0ull);
    store<U64>(frame, 0, 0ull);
    value13 = fillmemory((frame + 16u), 0u, 5529u);
    store<U8>((frame + 5554u), 0u, 0u);
    store<U8>((frame + 5752u), 0u, 0u);
    store<U8>((frame + 5744u), 0u, 0u);
    store<U8>((frame + 5720u), 0u, 0u);
    store<U8>((frame + 5712u), 0u, 0u);
    store<U8>((frame + 5700u), 0u, 0u);
    store<U8>((frame + 5688u), 0u, 0u);
    store<U8>((frame + 5680u), 0u, 0u);
    store<U16>((frame + 5670u), 0u, 0u);
    store<U8>((frame + 5632u), 0u, 0u);
    store<U8>((frame + 5624u), 0u, 0u);
    store<U8>((frame + 5608u), 0u, 0u);
    store<U8>((frame + 5600u), 0u, 0u);
    store<U8>((frame + 5588u), 0u, 0u);
    store<U8>((frame + 5582u), 0u, 0u);
    store<U16>((frame + 5575u), 0u, 0u);
    store<U8>((frame + 5572u), 0u, 0u);
    store<U8>((frame + 5569u), 0u, 0u);
    store<U8>((frame + 5566u), 0u, 0u);
    store<U8>((frame + 5556u), 0u, 0u);
    store<U16>(frame, 5552, 0u);
    store<U16>(frame, 5760, 1u);
    store<U8>(frame, 5728, 0u);
    store<U8>(frame, 5704, 0u);
    store<U32>(frame, 5696, 0u);
    store<U8>(frame, 5672, 0u);
    store<U8>(frame, 5616, 0u);
    store<U8>(frame, 5592, 0u);
    store<U32>(frame, 5584, 0u);
    store<U16>(frame, 5580, 0u);
    store<U32>(frame, 5560, 0u);
    store<U64>((frame + 6657u), 0u, 0ull);
    store<U64>((frame + 6652u), 0u, 0ull);
    store<U64>((frame + 6644u), 0u, 0ull);
    store<U64>((frame + 6600u), 0u, 0ull);
    store<U64>((frame + 6608u), 0u, 0ull);
    store<U64>((frame + 6616u), 0u, 0ull);
    store<U64>((frame + 6624u), 0u, 0ull);
    store<U64>((frame + 6632u), 0u, 0ull);
    store<U64>((frame + 5764u), 0u, 0ull);
    store<U64>((frame + 5772u), 0u, 0ull);
    store<U64>((frame + 5780u), 0u, 0ull);
    store<U64>((frame + 5788u), 0u, 0ull);
    store<U64>((frame + 5796u), 0u, 0ull);
    store<U32>((frame + 5804u), 0u, 1065353216u);
    store<U64>((frame + 5808u), 0u, 0ull);
    store<U64>((frame + 5816u), 0u, 0ull);
    store<U64>((frame + 5824u), 0u, 0ull);
    store<U64>((frame + 5832u), 0u, 0ull);
    store<U64>((frame + 5840u), 0u, 0ull);
    store<U64>((frame + 5852u), 0u, 0ull);
    store<U32>((frame + 5848u), 0u, 1065353216u);
    store<U64>((frame + 5860u), 0u, 0ull);
    store<U64>((frame + 5868u), 0u, 0ull);
    store<U64>((frame + 5876u), 0u, 0ull);
    store<U64>((frame + 5884u), 0u, 0ull);
    store<U64>((frame + 5896u), 0u, 0ull);
    store<U32>((frame + 5892u), 0u, 1065353216u);
    store<U64>((frame + 5904u), 0u, 0ull);
    store<U64>((frame + 5912u), 0u, 0ull);
    store<U64>((frame + 5920u), 0u, 0ull);
    store<U64>((frame + 5928u), 0u, 0ull);
    store<U64>((frame + 5940u), 0u, 0ull);
    store<U32>((frame + 5936u), 0u, 1065353216u);
    store<U64>((frame + 5948u), 0u, 0ull);
    store<U64>((frame + 5956u), 0u, 0ull);
    store<U64>((frame + 5964u), 0u, 0ull);
    store<U64>((frame + 5972u), 0u, 0ull);
    store<U32>((frame + 5980u), 0u, 1065353216u);
    store<U64>((frame + 6016u), 0u, 0ull);
    store<U64>((frame + 6008u), 0u, 0ull);
    store<U64>((frame + 6000u), 0u, 0ull);
    store<U64>((frame + 5992u), 0u, 0ull);
    store<U64>((frame + 5984u), 0u, 0ull);
    store<U32>((frame + 6024u), 0u, 1065353216u);
    store<U64>((frame + 6060u), 0u, 0ull);
    store<U64>((frame + 6052u), 0u, 0ull);
    store<U64>((frame + 6044u), 0u, 0ull);
    store<U64>((frame + 6036u), 0u, 0ull);
    store<U64>((frame + 6028u), 0u, 0ull);
    store<U32>((frame + 6068u), 0u, 1065353216u);
    store<U64>((frame + 6104u), 0u, 0ull);
    store<U64>((frame + 6096u), 0u, 0ull);
    store<U64>((frame + 6088u), 0u, 0ull);
    store<U64>((frame + 6080u), 0u, 0ull);
    store<U64>((frame + 6072u), 0u, 0ull);
    store<U32>((frame + 6112u), 0u, 1065353216u);
    store<U64>((frame + 6148u), 0u, 0ull);
    store<U64>((frame + 6140u), 0u, 0ull);
    store<U64>((frame + 6132u), 0u, 0ull);
    store<U64>((frame + 6124u), 0u, 0ull);
    store<U64>((frame + 6116u), 0u, 0ull);
    store<U32>((frame + 6156u), 0u, 1065353216u);
    store<U64>((frame + 6192u), 0u, 0ull);
    store<U64>((frame + 6184u), 0u, 0ull);
    store<U64>((frame + 6176u), 0u, 0ull);
    store<U64>((frame + 6168u), 0u, 0ull);
    store<U64>((frame + 6160u), 0u, 0ull);
    store<U32>((frame + 6200u), 0u, 1065353216u);
    store<U64>((frame + 6236u), 0u, 0ull);
    store<U64>((frame + 6228u), 0u, 0ull);
    store<U64>((frame + 6220u), 0u, 0ull);
    store<U64>((frame + 6212u), 0u, 0ull);
    store<U64>((frame + 6204u), 0u, 0ull);
    store<U32>((frame + 6244u), 0u, 1065353216u);
    store<U64>((frame + 6280u), 0u, 0ull);
    store<U64>((frame + 6272u), 0u, 0ull);
    store<U64>((frame + 6264u), 0u, 0ull);
    store<U64>((frame + 6256u), 0u, 0ull);
    store<U64>((frame + 6248u), 0u, 0ull);
    store<U32>((frame + 6288u), 0u, 1065353216u);
    store<U64>((frame + 6324u), 0u, 0ull);
    store<U64>((frame + 6316u), 0u, 0ull);
    store<U64>((frame + 6308u), 0u, 0ull);
    store<U64>((frame + 6300u), 0u, 0ull);
    store<U64>((frame + 6292u), 0u, 0ull);
    store<U32>((frame + 6332u), 0u, 1065353216u);
    store<U64>((frame + 6368u), 0u, 0ull);
    store<U64>((frame + 6360u), 0u, 0ull);
    store<U64>((frame + 6352u), 0u, 0ull);
    store<U64>((frame + 6344u), 0u, 0ull);
    store<U64>((frame + 6336u), 0u, 0ull);
    store<U32>((frame + 6376u), 0u, 1065353216u);
    store<U64>((frame + 6412u), 0u, 0ull);
    store<U64>((frame + 6404u), 0u, 0ull);
    store<U64>((frame + 6396u), 0u, 0ull);
    store<U64>((frame + 6388u), 0u, 0ull);
    store<U64>((frame + 6380u), 0u, 0ull);
    store<U32>((frame + 6420u), 0u, 1065353216u);
    store<U64>((frame + 6456u), 0u, 0ull);
    store<U64>((frame + 6448u), 0u, 0ull);
    store<U64>((frame + 6440u), 0u, 0ull);
    store<U64>((frame + 6432u), 0u, 0ull);
    store<U64>((frame + 6424u), 0u, 0ull);
    store<U32>((frame + 6464u), 0u, 1065353216u);
    store<U64>((frame + 6500u), 0u, 0ull);
    store<U64>((frame + 6492u), 0u, 0ull);
    store<U64>((frame + 6484u), 0u, 0ull);
    store<U64>((frame + 6476u), 0u, 0ull);
    store<U64>((frame + 6468u), 0u, 0ull);
    store<U32>((frame + 6508u), 0u, 1065353216u);
    store<U64>((frame + 6544u), 0u, 0ull);
    store<U64>((frame + 6536u), 0u, 0ull);
    store<U64>((frame + 6528u), 0u, 0ull);
    store<U64>((frame + 6520u), 0u, 0ull);
    store<U64>((frame + 6512u), 0u, 0ull);
    store<U32>((frame + 6552u), 0u, 1065353216u);
    store<U64>((frame + 6588u), 0u, 0ull);
    store<U64>((frame + 6580u), 0u, 0ull);
    store<U64>((frame + 6572u), 0u, 0ull);
    store<U64>((frame + 6564u), 0u, 0ull);
    store<U64>((frame + 6556u), 0u, 0ull);
    store<U8>((frame + 6690u), 0u, 1u);
    store<U16>((frame + 6688u), 0u, 1u);
    store<U32>((frame + 6684u), 0u, 65537u);
    store<U8>((frame + 6680u), 0u, 0u);
    store<U8>((frame + 6676u), 0u, 0u);
    store<U8>((frame + 6672u), 0u, 0u);
    store<U16>((frame + 6668u), 0u, 1u);
    store<U32>((frame + 6640u), 0u, 1065353216u);
    store<U32>((frame + 6596u), 0u, 1065353216u);
    store<U8>((frame + 6699u), 0u, 0u);
    store<U64>((frame + 6691u), 0u, 0ull);
    store<U8>((frame + 6704u), 0u, 1u);
    store<U32>((frame + 6700u), 0u, 65537u);
    store<U8>((frame + 6709u), 0u, 0u);
    store<U32>((frame + 6705u), 0u, 0u);
    store<U8>((frame + 6716u), 0u, 1u);
    store<U16>((frame + 6714u), 0u, 1u);
    store<U32>((frame + 6710u), 0u, 1u);
    store<U8>((frame + 6721u), 0u, 0u);
    store<U32>((frame + 6717u), 0u, 0u);
    store<U8>((frame + 6760u), 0u, 0u);
    store<U8>((frame + 6752u), 0u, 0u);
    store<U8>((frame + 6728u), 0u, 0u);
    store<U8>((frame + 6726u), 0u, 0u);
    store<U32>((frame + 6722u), 0u, 65537u);
    store<U16>(frame, 6768, 0u);
    store<U8>(frame, 6736, 0u);
    value10 = frame + 5672u;
    value4 = load<U32>(value6, 4);
    word0 = value4;
    value3 = load<U32>(value6, 8);
    word1 = value3;
    value1 = load<U32>(value6, 12);
    word2 = value1;
    if (word0 == U32(word1 + U32(word2 != 0u))) goto done107;
    value11 = frame + 6736u;
    value14 = frame + 5760u;
    value9 = frame + 5728u;
    value15 = frame + 5704u;
    value16 = frame + 5696u;
    value17 = frame + 5616u;
    value18 = frame + 5592u;
    value19 = frame + 5584u;
    value12 = frame + 5560u;
    value20 = frame + 5640u;
    value8 = 0u;
repeat108:;
    value7 = load<U32>(value6, 0);
    if (value1) {
        store<U32>(value6, 12, 0u);
        value2 = 1u;
        input = value3 + 1u;
        store<U32>(value6, 8, input);
        value1 = value3 + 2u;
        word1 = value1;
        if (value4 < word1) {
            value1 = input;
            goto done109;
        }
        store<U32>(value6, 8, value1);
        input = load<S8>((input + value7), 0u);
        value2 = input & 127u;
        if (S32(input) >= 0) goto done110;
        if (value1 == value4) goto done110;
        input = 0u;
        value3 = value3 + 3u;
        word0 = value3;
        if (word0 <= value4) goto done112;
        value3 = value1;
        goto done111;
    }
    value2 = 1u;
    value1 = value3 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value3;
        goto done109;
    }
    store<U32>(value6, 8, value1);
    input = load<S8>((value3 + value7), 0u);
    value2 = input & 127u;
    if (S32(input) >= 0) goto done110;
    if (value1 == value4) goto done110;
    input = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (value4 < word1) {
        value3 = value1;
        goto done116;
    }
    store<U32>(value6, 8, value3);
    input = U32(load<U8>((value1 + value7), 0u));
done116:;
    value2 = ((input & 127u) << 7) | value2;
    if (S32(S8(input)) >= 0) {
        value1 = value3;
        goto done110;
    }
    if (value3 == value4) {
        value1 = value3;
        goto done110;
    }
    input = 0u;
    value1 = value3 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value3;
        goto done120;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value3 + value7), 0u));
done120:;
    value2 = ((input & 127u) << 14) | value2;
    if (S32(S8(input)) >= 0) goto done110;
    if (value1 == value4) goto done110;
    input = 0u;
    value3 = value1 + 1u;
    word1 = value3;
    if (value4 < word1) {
        value3 = value1;
        goto done122;
    }
    store<U32>(value6, 8, value3);
    input = U32(load<U8>((value1 + value7), 0u));
done122:;
    value2 = ((input & 127u) << 21) | value2;
    if (S32(S8(input)) >= 0) {
        value1 = value3;
        goto done110;
    }
    if (value3 == value4) {
        value1 = value3;
        goto done110;
    }
    input = 0u;
    value1 = value3 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value3;
        goto done126;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value3 + value7), 0u));
done126:;
    value2 = (input << 28) | value2;
    goto done110;
done112:;
    store<U32>(value6, 8, value3);
    input = U32(load<U8>((value1 + value7), 0u));
done111:;
    value2 = ((input & 127u) << 7) | value2;
    if (S32(S8(input)) >= 0) {
        value1 = value3;
        goto done110;
    }
    if (value3 == value4) {
        value1 = value3;
        goto done110;
    }
    input = 0u;
    value1 = value3 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value3;
        goto done130;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value3 + value7), 0u));
done130:;
    value2 = ((input & 127u) << 14) | value2;
    if (S32(S8(input)) >= 0) goto done110;
    if (value1 == value4) goto done110;
    input = 0u;
    value3 = value1 + 1u;
    word1 = value3;
    if (value4 < word1) {
        value3 = value1;
        goto done132;
    }
    store<U32>(value6, 8, value3);
    input = U32(load<U8>((value1 + value7), 0u));
done132:;
    value2 = ((input & 127u) << 21) | value2;
    if (S32(S8(input)) >= 0) {
        value1 = value3;
        goto done110;
    }
    if (value3 == value4) {
        value1 = value3;
        goto done110;
    }
    input = 0u;
    value1 = value3 + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value3;
        goto done136;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value3 + value7), 0u));
done136:;
    value2 = (input << 28) | value2;
done110:;
    value2 = value2 ^ 1u;
    if (!value2) goto done107;
done109:;
    value8 = value2 + value8;
    switch ((value8 - 1u)) {
        case 0: goto done154;
        case 1: goto done153;
        case 2: goto done152;
        case 3: goto done151;
        case 4: goto done150;
        case 5: goto done149;
        case 6: goto done148;
        case 7: goto done147;
        case 8: goto done146;
        case 9: goto done145;
        case 10: goto done144;
        case 11: goto done143;
        case 12: goto done142;
        case 13: goto done141;
        case 14: goto done140;
        case 15: goto done139;
        default: goto done138;
    }
done154:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done155;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done155;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done155;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done158;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done158:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done155;
    if (value1 == value4) goto done155;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done160;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done160:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done155;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done155;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done164;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done164:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done155;
    }
    if (input == value4) {
        value1 = input;
        goto done155;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done168;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u));
done168:;
    value3 = (value2 << 28) | value3;
done155:;
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(value6, 8, (input + value1));
    store<U64>(frame, 6782, 0ull);
    store<U64>(frame, 6776, 0ull);
    value1 = value1 + value7;
    if (input <= 13u) {
        value2 = frame + 6776u;
        word0 = fillmemory((value2 + input), 0u, (14u - input));
        word0 = copymemory(value2, value1, input);
        goto done170;
    }
    store<U64>(frame, 6776, load<U64>(value1, 0));
    store<U64>(frame, 6782, load<U64>(value1, 6));
done170:;
    store<U64>(frame, 6, load<U64>(frame, 6782));
    store<U64>(frame, 0, load<U64>(frame, 6776));
    goto done138;
done153:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done172;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done172;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done172;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done175;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done175:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done172;
    if (value1 == value4) goto done172;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done177;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done177:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done172;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done172;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done181;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done181:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done172;
    }
    if (input == value4) {
        value1 = input;
        goto done172;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done185;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done185:;
    value3 = value2 | value3;
done172:;
    store<U64>(frame, 12312, 0ull);
    store<U32>(frame, 12304, (value1 + value7));
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(frame, 12308, input);
    store<U32>(value6, 8, (input + value1));
    input = frame + 6776u;
    buffers2543(input, (frame + 12304u));
    word0 = copymemory(value13, input, 5528u);
    goto done138;
done152:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done187;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done187;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done187;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done190;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done190:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done187;
    if (value1 == value4) goto done187;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done192;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done192:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done187;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done187;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done196;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done196:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done187;
    }
    if (input == value4) {
        value1 = input;
        goto done187;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done200;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u));
done200:;
    value3 = (value2 << 28) | value3;
done187:;
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(value6, 8, (input + value1));
    if (!input) goto done202;
    if (!(U32(load<U8>((value1 + value7), 0u)) & 1u)) goto done202;
    store<U8>(frame, 5553, 1u);
    goto done138;
done202:;
    if (!load<U8>(frame, 5553)) goto done138;
    store<U8>(frame, 5553, 0u);
    goto done138;
done151:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done203;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done203;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done203;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done206;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done206:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done203;
    if (value1 == value4) goto done203;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done208;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done208:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done203;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done203;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done212;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done212:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done203;
    }
    if (input == value4) {
        value1 = input;
        goto done203;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done216;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u));
done216:;
    value3 = (value2 << 28) | value3;
done203:;
    input = value4 - value1;
    store<U32>(value6, 8, U32(value1 + U32(U32(input < value3) ? input : value3)));
    goto done138;
done150:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done218;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done218;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done218;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done221;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done221:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done218;
    if (value1 == value4) goto done218;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done223;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done223:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done218;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done218;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done227;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done227:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done218;
    }
    if (input == value4) {
        value1 = input;
        goto done218;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done231;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done231:;
    value3 = value2 | value3;
done218:;
    store<U64>(frame, 12312, 0ull);
    store<U32>(frame, 12304, (value1 + value7));
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(frame, 12308, input);
    store<U32>(value6, 8, (input + value1));
    recordwriters2542((frame + 6776u), (frame + 12304u));
    store<U64>(value12, 8, (load<U64>((frame + 6784u), 0u)));
    store<U64>(value12, 0, load<U64>(frame, 6776));
    goto done138;
done149:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done233;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done233;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done233;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done236;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done236:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done233;
    if (value1 == value4) goto done233;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done238;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done238:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done233;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done233;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done242;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done242:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done233;
    }
    if (input == value4) {
        value1 = input;
        goto done233;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done246;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u));
done246:;
    value3 = (value2 << 28) | value3;
done233:;
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(value6, 8, (input + value1));
    store<U16>(frame, 6776, 0u);
    value1 = value1 + value7;
    word0 = frame;
    if (input <= 1u) {
        value2 = frame + 6776u;
        word1 = fillmemory((value2 + input), 0u, (2u - input));
        word1 = copymemory(value2, value1, input);
        word1 = value2;
        goto done248;
    }
    word1 = value1;
done248:;
    store<U16>(word0, 5580, U32(load<U16>(word1, 0)));
    goto done138;
done148:;
    recordwriters2541(value6, value19);
    goto done138;
done147:;
    recordwriters1282(value6, value18);
    goto done138;
done146:;
    recordwriters1282(value6, value17);
    goto done138;
done145:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done249;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done249;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done249;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done252;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done252:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done249;
    if (value1 == value4) goto done249;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done254;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done254:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done249;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done249;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done258;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done258:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done249;
    }
    if (input == value4) {
        value1 = input;
        goto done249;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done262;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done262:;
    value3 = value2 | value3;
done249:;
    store<U64>(frame, 6784, 0ull);
    store<U32>(frame, 6776, (value1 + value7));
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(frame, 6780, input);
    store<U32>(value6, 8, (input + value1));
    recordwriters2540((frame + 6776u), value20);
    goto done138;
done144:;
    recordwriters1282(value6, value10);
    goto done138;
done143:;
    recordwriters2541(value6, value16);
    goto done138;
done142:;
    recordwriters1282(value6, value15);
    goto done138;
done141:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done264;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done264;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done264;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done267;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done267:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done264;
    if (value1 == value4) goto done264;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done269;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done269:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done264;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done264;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done273;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done273:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done264;
    }
    if (input == value4) {
        value1 = input;
        goto done264;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done277;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done277:;
    value3 = value2 | value3;
done264:;
    store<U32>(frame, 12312, 0u);
    value2 = value1 + value7;
    store<U32>(frame, 12304, value2);
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(frame, 12308, input);
    store<U32>(value6, 8, (input + value1));
    if (!input) goto done279;
    input = U32(load<U8>(value2, 0));
    store<U32>(frame, 12316, 1u);
    if (!(input & 1u)) goto done279;
    store<U64>(value9, 0, 0ull);
    store<U64>(value9, 8, 0ull);
    store<U8>(frame, 5744, 1u);
    recordwriters2539((frame + 6776u), (frame + 12304u));
    store<U32>(value9, 8, (load<U32>((frame + 6784u), 0u)));
    store<U64>(value9, 0, load<U64>(frame, 6776));
    goto done138;
done279:;
    if (!load<U8>(frame, 5744)) goto done138;
    store<U8>(frame, 5744, 0u);
    goto done138;
done140:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done280;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done280;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done280;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done283;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done283:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done280;
    if (value1 == value4) goto done280;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done285;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done285:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done280;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done280;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done289;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done289:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done280;
    }
    if (input == value4) {
        value1 = input;
        goto done280;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done293;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done293:;
    value3 = value2 | value3;
done280:;
    store<U64>(frame, 12312, 0ull);
    store<U32>(frame, 12304, (value1 + value7));
    input = value4 - value1;
    input = U32(input < value3) ? input : value3;
    store<U32>(frame, 12308, input);
    store<U32>(value6, 8, (input + value1));
    input = frame + 6776u;
    recordwriters1281(input, (frame + 12304u));
    word0 = copymemory(value14, input, 967u);
    goto done138;
done139:;
    value3 = 0u;
    value2 = value1 + 1u;
    if (value2 > value4) goto done295;
    store<U32>(value6, 8, value2);
    input = load<S8>((value1 + value7), 0u);
    value3 = input & 127u;
    if (S32(input) >= 0) {
        value1 = value2;
        goto done295;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done295;
    }
    input = 0u;
    value1 = value1 + 2u;
    word1 = value1;
    if (value4 < word1) {
        value1 = value2;
        goto done298;
    }
    store<U32>(value6, 8, value1);
    input = U32(load<U8>((value2 + value7), 0u));
done298:;
    value3 = ((input & 127u) << 7) | value3;
    if (S32(S8(input)) >= 0) goto done295;
    if (value1 == value4) goto done295;
    input = 0u;
    value2 = value1 + 1u;
    if (value4 < value2) {
        value2 = value1;
        goto done300;
    }
    store<U32>(value6, 8, value2);
    input = U32(load<U8>((value1 + value7), 0u));
done300:;
    value3 = ((input & 127u) << 14) | value3;
    if (S32(S8(input)) >= 0) {
        value1 = value2;
        goto done295;
    }
    if (value2 == value4) {
        value1 = value2;
        goto done295;
    }
    value1 = 0u;
    input = value2 + 1u;
    word1 = input;
    if (value4 < word1) {
        input = value2;
        goto done304;
    }
    store<U32>(value6, 8, input);
    value1 = U32(load<U8>((value2 + value7), 0u));
done304:;
    value3 = ((value1 & 127u) << 21) | value3;
    if (S32(S8(value1)) >= 0) {
        value1 = input;
        goto done295;
    }
    if (input == value4) {
        value1 = input;
        goto done295;
    }
    value2 = 0u;
    value1 = input + 1u;
    word1 = value1;
    if (value4 < word1) {
        value1 = input;
        goto done308;
    }
    store<U32>(value6, 8, value1);
    value2 = U32(load<U8>((input + value7), 0u)) << 28;
done308:;
    value3 = value2 | value3;
done295:;
    input = value4 - value1;
    value2 = U32(input < value3) ? input : value3;
    store<U32>(value6, 8, (value2 + value1));
    if (!value2) goto done310;
    value3 = value1 + value7;
    word0 = value3;
    if (!(U32(load<U8>(word0, 0)) & 1u)) goto done310;
    store<U64>(value11, 0, 0ull);
    store<U64>(value11, 8, 0ull);
    value4 = 1u;
    store<U8>(frame, 6752, 1u);
    value23 = 0.0;
    if (value2 >= 9u) {
        value23 = load<F64>(value3, 1);
        magnitude = __builtin_fabs(value23);
        word3 = magnitude >= __builtin_inf();
        word2 = magnitude < 2.2250738585072014e-308;
        value23 = word2 ? 0.0 : (U32(value23 == value23) ? (word3 ? 0.0 : value23) : 0.0);
        value4 = 9u;
    }
    value21 = 0ull;
    value22 = 0ull;
    do {
        value1 = 0u;
        input = value4 + 1u;
        word1 = input;
        if (value2 >= word1) {
            value1 = U32(load<U8>((value3 + value4), 0u));
            value4 = input;
        }
        value22 = ((U64(value1) & 127ull) << (value21 & 63)) | value22;
        if (S32(S8(value1)) >= 0) goto done314;
        if (value21 > 56ull) goto done314;
        value21 = value21 + 7ull;
    } while (value2 != value4);
done314:;
    store<F64>(frame, 6736, value23);
    store<U64>(frame, 6744, ((0ull - (value22 & 1ull)) ^ (value22 >> (1ull & 63))));
    goto done138;
done310:;
    if (!load<U8>(frame, 6752)) goto done138;
    store<U8>(frame, 6752, 0u);
done138:;
    value4 = load<U32>(value6, 4);
    word0 = value4;
    value3 = load<U32>(value6, 8);
    word1 = value3;
    value1 = load<U32>(value6, 12);
    word2 = value1;
    if (word0 != U32(word1 + U32(word2 != 0u))) goto repeat108;
done107:;
    word0 = copymemory(5655584u, frame, 5633u);
    word0 = U32(load<U8>(5661254u, 0)) == 255u;
    input = load<U8>(frame, 5670);
    word1 = input;
    if (word0 & U32(word1 == 255u)) goto done315;
    if (input == 255u) {
        store<U8>(5661254u, 0, 255u);
        goto done315;
    }
    store<U32>(frame, 12304, 5661224u);
    store<U64>(frame, 6776, load<U64>(4432128u, 0));
    word0 = frame + 12304u;
    word1 = 5661224u;
    word2 = frame + 5640u;
    word3 = load<U32>(((frame + 6776u) + (input << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done315:;
    store<U8>(5661255u, 0, U32(load<U8>(frame, 5671)));
    word0 = copymemory(5661256u, value10, 1098u);
    store<U8>(5662352u, 0, 1u);
done3:;
    clientmem::popframe(frame, 12320);
}

// 原函式 2566
void strings2566(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, word0, word1;
    U64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, wide0;
    value6 = textlength(arg2);
    word0 = value6;
    if (word0 < 4u) {
        value5 = arg2;
        value4 = value6;
        value7 = value4;
        word0 = value7;
        goto done2;
    }
    value7 = value6 - 4u;
    word0 = value7;
    if (word0 & 4u) {
        value4 = value6;
        word0 = arg2;
        goto done4;
    }
    value4 = load<U32>(arg2, 0) * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value6 * 1540483477u);
    value6 = value7;
    word0 = arg2 + 4u;
done4:;
    value5 = word0;
    if (value7 < 4u) goto done2;
    value7 = value6;
    do {
        value6 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value5, 0) * 1540483477u;
        value4 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value7 = value7 - 8u;
        word0 = value7;
    } while (word0 > 3u);
done2:;
    switch ((value7 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value4 = (U32(load<U8>(value5, 2)) << 16) ^ value4;
done9:;
    value4 = (U32(load<U8>(value5, 1)) << 8) ^ value4;
done8:;
    value4 = (value4 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done7:;
    value6 = ((value4 >> 13) ^ value4) * 1540483477u;
    value12 = (U64(((value6 >> 15) ^ value6))) * 3432918353ull;
    value12 = (value12 >> (32ull & 63)) ^ value12;
    value14 = (value12 & 127ull) * 72340172838076673ull;
    value8 = U32(value12);
    value5 = value8 >> 7;
    value7 = load<U32>(5328388u, 0);
    value9 = load<U32>(5328384u, 0);
    value6 = load<U32>(5328396u, 0);
repeat14:;
    value5 = value5 & value6;
    value13 = load<U64>((value9 + value5), 0u);
    value12 = value13 ^ value14;
    value12 = ((value12 ^ 18446744073709551615ull) & (value12 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!value12) goto done16;
    value10 = textlength(arg2);
    word0 = value10;
    if (!word0) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value5) & value6;
            if ((load<U64>((value7 + (value4 * 12u)), 0u)) < 4294967296ull) goto done15;
            value12 = (value12 - 1ull) & value12;
            wide0 = value12;
        } while (!U32(!wide0));
        goto done16;
    }
    do {
        value4 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value5) & value6;
        value15 = load<U64>((value7 + (value4 * 12u)), 0u);
        if ((U32((value15 >> (32ull & 63)))) == value10) {
            if (!comparebytes(U32(value15), arg2, value10)) goto done15;
        }
        value12 = (value12 - 1ull) & value12;
        wide0 = value12;
    } while (wide0 != 0ull);
done16:;
    word0 = ((value13 & ((value13 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value11 = value11 + 8u;
        value5 = value11 + value5;
        goto repeat14;
    done15:;
        if (value4 != 4294967295u) goto done12;
    }
    value4 = claimsliceslot(5328384u, value8);
    arg4 = load<U32>(arg4, 0);
    arg2 = load<U32>(5328388u, 0) + (value4 * 12u);
    word1 = load<U32>(arg3, 0);
    arg3 = load<U32>(word1, 0);
    store<U32>(arg2, 0, arg3);
    store<U32>(arg2, 4, textlength(arg3));
    store<U16>(arg2, 8, U32(load<U16>(arg4, 0)));
    arg2 = value8 & 127u;
    store<U8>((value4 + load<U32>(5328384u, 0)), 0u, arg2);
    value5 = 1u;
    word0 = load<U32>(5328384u, 0);
    arg3 = load<U32>(5328396u, 0);
    store<U8>((word0 + ((arg3 & (value4 - 8u)) + (arg3 & 7u))), 1u, arg2);
    value7 = load<U32>(5328388u, 0);
    word0 = value4 + load<U32>(5328384u, 0);
    goto done11;
done12:;
    value5 = 0u;
    word0 = value4 + value9;
done11:;
    arg2 = word0;
    store<U8>(arg1, 8, value5);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg1, 4, (value7 + (value4 * 12u)));
}

// 原函式 3024
U32 strings3024(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word4;
    F32 value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, decimal1, decimal2;
    frame = clientmem::pushframe(160);
    word2 = clientstate::callochook::get();
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 36u);
    if (!value3) {
        sdlerror(363739u, 0u);
        value2 = 4294967295u;
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(8u);
    if (value2) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U64>(value2, 0, 32476783607636771ull);
    }
    store<U32>(value3, 12, value2);
    value8 = 1.0f;
    if (U32(load<U8>(arg2, 49)) & 32u) {
        value8 = F32(browsercall7());
        value2 = load<U32>(value3, 12);
    }
    store<F32>(value3, 16, value8);
    value5 = load<U32>(arg2, 24);
    value6 = load<U32>(arg2, 28);
    word0 = browsercall6(value2, 1u, 1u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall5(word0, (frame + 88u), (frame + 80u));
    value11 = load<F64>(frame, 88);
    word1 = __builtin_floor(value11) != 1.0;
    decimal2 = load<F64>(frame, 80);
    value2 = word1 | U32(__builtin_floor(decimal2) != 1.0);
    store<U32>(value3, 20, value2);
    value9 = F64((__builtin_floorf((value8 * F32(S32(value6))))));
    value10 = F64((__builtin_floorf((value8 * F32(S32(value5))))));
    if (!(U32(load<U8>(arg2, 48)) & 32u)) goto done6;
    if (!value2) goto done6;
    value8 = load<F32>(value3, 16);
    value9 = load<F64>(frame, 80);
    if (__builtin_fabs(value9) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value9);
        goto done7;
    }
    word0 = 2147483648u;
done7:;
    value2 = word0;
    word0 = arg2;
    word1 = 5u;
    if (__builtin_fabs(value11) < 2147483648.0) {
        word2 = __builtin_wasm_trunc_s_i32_f64(value11);
        goto done9;
    }
    word2 = 2147483648u;
done9:;
    strings646(word0, word1, word2, value2);
    value10 = F64(value8);
    value9 = value9 * value10;
    value10 = value11 * value10;
done6:;
    value2 = load<U32>(value3, 12);
    if (__builtin_fabs(value9) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value9);
        goto done11;
    }
    word0 = 2147483648u;
done11:;
    value5 = word0;
    word0 = value2;
    if (__builtin_fabs(value10) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(value10);
        goto done13;
    }
    word1 = 2147483648u;
done13:;
    word0 = browsercall6(word0, word1, value5);
    if (load<U32>(value3, 20)) goto done15;
    if (load<F32>(value3, 16) == 1.0f) goto done15;
    word0 = load<U32>(value3, 12);
    decimal1 = F64(S32(load<U32>(arg2, 24)));
    decimal2 = F64(S32(load<U32>(arg2, 28)));
    word0 = browsercall10(word0, decimal1, decimal2);
done15:;
    if (U32(load<U8>(arg2, 48)) & 2u) {
        if (load<U32>(arg1, 1076)) goto done19;
        value2 = load<U32>(6568176u, 0);
        if (!value2) {
            sdlerror(399562u, 0u);
            value2 = 4294967295u;
            goto done2;
        }
        value5 = load<U32>(value2, 512);
        if (!value5) {
            value5 = load<U32>(value2, 192);
            if (!value5) {
                store<U32>(frame, 0, load<U32>(value2, 0));
                sdlerror(425844u, frame);
                value2 = 4294967295u;
                goto done2;
            }
            value5 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value2, 0u);
            value2 = load<U32>(6568176u, 0);
            if (value5) goto done22;
            value5 = load<U32>(value2, 512);
        }
        store<U32>(value2, 512, (value5 + 1u));
        goto done21;
    done22:;
        value6 = load<U32>(value2, 200);
        if (value6) {
            reinterpret_cast<void(*)(U32)>(value6)(value2);
        }
        if (S32(value5) >= 0) goto done21;
        value2 = 4294967295u;
        goto done2;
    done21:;
        if (load<U32>(arg1, 1076)) goto done19;
        sdlerror(399542u, 0u);
        goto done18;
    done19:;
        if (!(!indirect1762(arg1, 1u))) {
            if (indirect1762(arg1, 0u)) goto done29;
            recordwriters1345(392607u, 0u);
        }
        if (!(load<U32>(arg1, 500))) {
            word0 = 0u;
            goto done27;
        done29:;
            arg2 = 4601969u;
            word0 = load<U32>(arg1, 1076);
            word0 = load<U32>(word0, 128);
            arg1 = reinterpret_cast<U32(*)()>(word0)();
            value2 = arg1 - 12288u;
            if (value2 <= 14u) {
                arg2 = load<U32>(((value2 << 2) + 4575748u), 0u);
            }
            word0 = frame;
            if (load<U8>(arg2, 0)) {
                word1 = arg2;
                goto done32;
            }
            store<U32>(frame, 64, arg1);
            arg1 = frame + 128u;
            recordwriters473(arg1, 32u, 365050u, (frame + 64u));
            word1 = arg1;
        done32:;
            store<U32>(word0, 56, word1);
            store<U32>(frame, 52, 392696u);
            store<U32>(frame, 48, 392653u);
            sdlerror(425899u, (frame + 48u));
            goto done18;
        }
        if (!(!strings926(arg1, 398295u))) {
            store<U64>(frame, 96, 53364968665245ull);
            word0 = 2u;
        done27:;
            value5 = word0;
            value7 = frame + 96u;
            word0 = value7;
            if (!(!strings926(arg1, 393724u))) {
                value6 = readenv(413930u);
                value2 = load<U32>(6564616u, 0);
                if (!value2) goto done37;
                do {
                    word2 = load<U32>(value2, 0);
                    if (!comparetext(413930u, word2)) {
                        if (value6) {
                            if (load<U32>(value2, 8) != 2u) goto done36;
                        }
                        value6 = load<U32>(value2, 4);
                        goto done37;
                    }
                    value2 = load<U32>(value2, 16);
                } while (value2);
            done37:;
                if (!value6) goto done35;
            done36:;
                word1 = 1u;
                value2 = load<U8>(value6, 0);
                if (!value2) goto done34;
                if (value2 == 48u) goto done35;
                word1 = 0u;
                if (recordreaders522(value6, 394568u)) goto done34;
            done35:;
                word1 = 1u;
            done34:;
                value2 = word1;
                value6 = (frame + 96u) | (value5 << 2);
                store<U32>(value6, 0, 12767u);
                store<U32>((value6 | 4u), 0u, value2);
                word1 = value5 + 2u;
                goto done33;
            }
            word1 = value5;
        done33:;
            store<U32>((word0 + (word1 << 2)), 0u, 12344u);
            value2 = load<U32>(arg1, 1076);
            word0 = load<U32>(value2, 8);
            word1 = load<U32>(value2, 12);
            word4 = load<U32>(value2, 84);
            value2 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, 0u, value7);
            if (value2) goto done17;
            arg2 = 4601969u;
            word0 = load<U32>(arg1, 1076);
            word0 = load<U32>(word0, 128);
            arg1 = reinterpret_cast<U32(*)()>(word0)();
            value2 = arg1 - 12288u;
            if (value2 <= 14u) {
                arg2 = load<U32>(((value2 << 2) + 4575748u), 0u);
            }
            word0 = frame;
            if (load<U8>(arg2, 0)) {
                word1 = arg2;
                goto done42;
            }
            store<U32>(frame, 32, arg1);
            arg1 = frame + 128u;
            recordwriters473(arg1, 32u, 365050u, (frame + 32u));
            word1 = arg1;
        done42:;
            store<U32>(word0, 24, word1);
            store<U32>(frame, 20, 398497u);
            store<U32>(frame, 16, 398382u);
            sdlerror(425899u, (frame + 16u));
            goto done18;
        }
        sdlerror(373330u, 0u);
    done18:;
        store<U32>(value3, 0, 0u);
        sdlerror(398345u, 0u);
        value2 = 4294967295u;
        goto done2;
    done17:;
        store<U32>(value3, 0, value2);
    }
    store<U32>(value3, 4, arg2);
    store<U32>(arg2, 164, value3);
    indirect1131(arg2);
    indirect1790(arg2);
    value2 = 0u;
    word0 = load<U32>(value3, 12);
    word0 = browsercall34(word0, value3, 0u, 1526u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall33(word0, value3, 0u, 1527u, 2u);
    word0 = browsercall32(1u, value3, 0u, 1527u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall31(word0, value3, 0u, 1528u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall30(word0, value3, 0u, 1528u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall29(word0, value3, 0u, 1529u, 2u);
    word0 = browsercall28(2u, value3, 0u, 1530u, 2u);
    word0 = browsercall27(2u, value3, 0u, 1530u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall26(word0, value3, 0u, 1531u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall25(word0, value3, 0u, 1531u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall24(word0, value3, 0u, 1531u, 2u);
    word0 = load<U32>(value3, 12);
    word0 = browsercall23(word0, value3, 0u, 1531u, 2u);
    word0 = browsercall22(1u, value3, 0u, 1532u, 2u);
    arg1 = readenv(414722u);
    arg2 = load<U32>(6564616u, 0);
    if (!arg2) goto done43;
    do {
        word1 = load<U32>(arg2, 0);
        if (!comparetext(414722u, word1)) {
            if (arg1) {
                if (load<U32>(arg2, 8) != 2u) goto done43;
            }
            arg1 = load<U32>(arg2, 4);
            goto done43;
        }
        arg2 = load<U32>(arg2, 16);
    } while (arg2);
done43:;
    arg1 = arg1 ? arg1 : 2u;
    word0 = browsercall21(arg1, value3, 0u, 1533u, 2u);
    word0 = browsercall20(arg1, value3, 0u, 1533u, 2u);
    word0 = browsercall19(arg1, value3, 0u, 1534u, 2u);
    word0 = browsercall18(1u, value3, 0u, 1535u, 2u);
    word0 = browsercall17(2u, value3, 0u, 1536u, 2u);
    word0 = browsercall16(value3, 0u, 1537u, 2u);
    word0 = browsercall15(value3, 1538u, 1u);
done2:;
    clientmem::popframe(frame, 160);
    return value2;
}

// 原函式 3028
void strings3028(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    value2 = load<U32>(arg2, 164);
    if (value2) {
        word0 = load<U32>(value2, 12);
        word0 = browsercall34(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall33(word0, 0u, 0u, 0u, 2u);
        word0 = browsercall32(1u, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall31(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall30(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall29(word0, 0u, 0u, 0u, 2u);
        word0 = browsercall28(2u, 0u, 0u, 0u, 2u);
        word0 = browsercall27(2u, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall26(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall25(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall24(word0, 0u, 0u, 0u, 2u);
        word0 = load<U32>(value2, 12);
        word0 = browsercall23(word0, 0u, 0u, 0u, 2u);
        word0 = browsercall22(1u, 0u, 0u, 0u, 2u);
        value4 = readenv(414722u);
        value3 = load<U32>(6564616u, 0);
        if (!value3) goto done3;
        do {
            word1 = load<U32>(value3, 0);
            if (!comparetext(414722u, word1)) {
                if (value4) {
                    if (load<U32>(value3, 8) != 2u) goto done3;
                }
                value4 = load<U32>(value3, 4);
                goto done3;
            }
            value3 = load<U32>(value3, 16);
        } while (value3);
    done3:;
        value3 = value4 ? value4 : 2u;
        word0 = browsercall21(value3, 0u, 0u, 0u, 2u);
        word0 = browsercall20(value3, 0u, 0u, 0u, 2u);
        word0 = browsercall19(value3, 0u, 0u, 0u, 2u);
        word0 = browsercall18(1u, 0u, 0u, 0u, 2u);
        word0 = browsercall17(2u, 0u, 0u, 0u, 2u);
        word0 = browsercall16(0u, 0u, 0u, 2u);
        word0 = browsercall15(0u, 0u, 1u);
        value3 = load<U32>(value2, 0);
        if (value3) {
            arg1 = load<U32>(arg1, 1076);
            if (arg1) {
                word0 = load<U32>(arg1, 8);
                word2 = load<U32>(arg1, 88);
                word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, value3);
            }
            store<U32>(value2, 0, 0u);
        }
        word0 = load<U32>(value2, 12);
        word0 = browsercall6(word0, 0u, 0u);
        arg1 = load<U32>(value2, 12);
        if (arg1) {
            word0 = arg1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        arg1 = load<U32>(arg2, 164);
        if (arg1) {
            word0 = arg1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(arg2, 164, 0u);
    }
}

// 原函式 3029
U32 strings3029(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    U64 value13 = 0;
    frame = clientmem::pushframe(144);
    store<U32>(frame, 8, 370546692u);
    browsercall79(((frame + 8u) | 4u), (frame + 16u));
    store<U64>(frame, 20, 0ull);
    store<U32>(frame, 104, 0u);
    value13 = load<U64>(frame, 16);
    store<U64>(frame, 80, value13);
    store<U32>(frame, 88, 0u);
    store<U32>((frame + 64u), 0u, 0u);
    store<U64>(frame, 56, value13);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 96, 0ull);
    value13 = load<U64>(frame, 8);
    store<U64>(frame, 72, value13);
    store<U64>(frame, 48, value13);
    store<U64>(frame, 32, 0ull);
    value1 = load<U32>(6568176u, 0);
    value2 = load<U32>(value1, 376);
    value1 = (load<U32>(value1, 372) * 72u) + 72u;
    word2 = clientstate::reallochook::get();
    value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, ((value1 | value2) ? value1 : 1u));
    if (value2) goto done6;
    if (!value1) goto done6;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done5;
done6:;
    if (value1) {
    done5:;
        value2 = load<U32>(6568176u, 0);
        value8 = load<U32>(value2, 372);
        store<U32>(value2, 372, (value8 + 1u));
        value7 = value1 + (value8 * 72u);
        store<U32>(value7, 0, 0u);
        store<U32>(value7, 12, load<U32>(frame, 104));
        store<U64>(value7, 4, load<U64>(frame, 96));
        store<U32>(value7, 32, load<U32>(frame, 88));
        store<U64>(value7, 24, load<U64>(frame, 80));
        store<U64>(value7, 16, load<U64>(frame, 72));
        store<U32>(value7, 52, (load<U32>((frame + 64u), 0u)));
        store<U64>(value7, 44, load<U64>(frame, 56));
        store<U64>(value7, 36, load<U64>(frame, 48));
        value4 = value7 + 64u;
        store<U64>(value4, 0, load<U64>(frame, 40));
        store<U64>(value7, 56, load<U64>(frame, 32));
        store<U32>(value4, 0, value2);
        store<U32>(value2, 376, value1);
        if (S32(value8) < 0) {
            store<U8>(frame, 112, 45u);
            value1 = 0u - value8;
            value2 = (frame + 112u) | 1u;
            value5 = value2;
            word0 = value5;
            do {
                value4 = udiv(value1, 10u);
                store<U8>(value5, 0, U32(load<U8>((((value4 * 4294967286u) + value1) + 4563648u), 0u)));
                ++value5;
                value6 = U32(value1 > 9u);
                value1 = value4;
            } while (value6);
            value4 = 0u;
            store<U8>(value5, 0, 0u);
            value6 = textlength(value2);
            if (value6 < 2u) goto done7;
            value5 = value6 >> 1;
            value10 = value5 - 1u;
            value1 = (frame + 112u) + value6;
            value11 = value5 & 3u;
            if (value11) {
                do {
                    value5 = U32(load<U8>(value2, 0));
                    store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                    store<U8>(value1, 0, value5);
                    --value1;
                    ++value2;
                    ++value4;
                    word0 = value4;
                } while (word0 != value11);
                value5 = (value6 >> 1) & 2147483644u;
            }
            if (value10 < 3u) goto done7;
            do {
                value4 = U32(load<U8>(value2, 0));
                store<U8>(value2, 0, U32(load<U8>(value1, 0)));
                store<U8>(value1, 0, value4);
                value4 = U32(load<U8>(value2, 1));
                value6 = value1 - 1u;
                store<U8>(value2, 1, U32(load<U8>(value6, 0)));
                store<U8>(value6, 0, value4);
                value4 = U32(load<U8>(value2, 2));
                value6 = value1 - 2u;
                store<U8>(value2, 2, U32(load<U8>(value6, 0)));
                store<U8>(value6, 0, value4);
                value4 = U32(load<U8>(value2, 3));
                value6 = value1 - 3u;
                store<U8>(value2, 3, U32(load<U8>(value6, 0)));
                store<U8>(value6, 0, value4);
                value1 = value1 - 4u;
                value2 = value2 + 4u;
                value5 = value5 - 4u;
            } while (value5);
            goto done7;
        }
        if (value8) {
            value2 = frame + 112u;
            value1 = value8;
            do {
                value4 = udiv(value1, 10u);
                store<U8>(value2, 0, U32(load<U8>((((value4 * 4294967286u) + value1) + 4563648u), 0u)));
                ++value2;
                value5 = U32(value1 < 10u);
                value1 = value4;
            } while (!value5);
            goto done13;
        }
        store<U8>(frame, 112, 48u);
        value2 = (frame + 112u) | 1u;
    done13:;
        value5 = 0u;
        store<U8>(value2, 0, 0u);
        value6 = textlength((frame + 112u));
        if (value6 < 2u) goto done7;
        value4 = value6 >> 1;
        value10 = value4 - 1u;
        value2 = (frame + value6) + 111u;
        value1 = frame + 112u;
        value11 = value4 & 3u;
        if (value11) {
            do {
                value4 = U32(load<U8>(value1, 0));
                store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                store<U8>(value2, 0, value4);
                --value2;
                ++value1;
                ++value5;
                word0 = value5;
            } while (word0 != value11);
            value4 = (value6 >> 1) & 2147483644u;
        }
        if (value10 < 3u) goto done7;
        do {
            value5 = U32(load<U8>(value1, 0));
            store<U8>(value1, 0, U32(load<U8>(value2, 0)));
            store<U8>(value2, 0, value5);
            value5 = U32(load<U8>(value1, 1));
            value6 = value2 - 1u;
            store<U8>(value1, 1, U32(load<U8>(value6, 0)));
            store<U8>(value6, 0, value5);
            value5 = U32(load<U8>(value1, 2));
            value6 = value2 - 2u;
            store<U8>(value1, 2, U32(load<U8>(value6, 0)));
            store<U8>(value6, 0, value5);
            value5 = U32(load<U8>(value1, 3));
            value6 = value2 - 3u;
            store<U8>(value1, 3, U32(load<U8>(value6, 0)));
            store<U8>(value6, 0, value5);
            value2 = value2 - 4u;
            value1 = value1 + 4u;
            value4 = value4 - 4u;
        } while (value4);
    done7:;
        value1 = (textlength((frame + 112u))) + 1u;
        word1 = clientstate::allocatehook::get();
        value2 = reinterpret_cast<U32(*)(U32)>(word1)((value1 ? value1 : 1u));
        if (value2) {
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            word0 = copymemory(value2, (frame + 112u), value1);
        }
        store<U32>(value7, 0, value2);
        if (S32(value8) >= 0) goto done3;
        value1 = 4294967295u;
        goto done2;
    }
    sdlerror(363739u, 0u);
    value1 = 4294967295u;
    goto done2;
done3:;
    value2 = load<U32>(input, 376);
    input = load<U32>(value2, 12);
    value8 = load<U32>(value2, 8);
    if (S32(value8) > 0) {
        value1 = load<U32>(frame, 8);
        value5 = (value1 >> 16) & 15u;
        value7 = (value1 >> 8) & 255u;
        value1 = 0u;
        value6 = load<U32>(frame, 20);
        value10 = load<U32>(frame, 16);
        value11 = load<U32>(frame, 12);
        do {
            value4 = input + (value1 * 20u);
            word0 = value4;
            if (word0 == (frame + 8u)) goto done20;
            value9 = load<U32>(value4, 4);
            if (value11 != value9) {
                if ((value9 - value11)) goto done23;
                goto done20;
            }
            value9 = load<U32>(value4, 8);
            if (value10 != value9) {
                if ((value9 - value10)) goto done23;
                goto done20;
            }
            value9 = load<U32>(value4, 0);
            value12 = (value9 >> 8) & 255u;
            if (value7 != value12) {
                if ((value12 - value7)) goto done23;
                goto done20;
            }
            value9 = (value9 >> 16) & 15u;
            if (value5 != value9) {
                if ((value9 - value5)) goto done23;
                goto done20;
            }
            value4 = load<U32>(value4, 12);
            word0 = value4;
            if (word0 == value6) goto done20;
            if (value4 == value6) goto done20;
        done23:;
            ++value1;
            word0 = value1;
        } while (word0 != value8);
    }
    if (load<U32>(value2, 4) != value8) {
        value1 = input;
        goto done28;
    }
    value1 = (value8 * 20u) + 640u;
    word2 = clientstate::reallochook::get();
    value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(input, ((input | value1) ? value1 : 1u));
    if (input) goto done31;
    if (!value1) goto done31;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done30;
done31:;
    if (!value1) goto done20;
done30:;
    store<U32>(value2, 12, value1);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 32u));
done28:;
    input = value1 + (value8 * 20u);
    store<U64>(input, 0, load<U64>(frame, 8));
    store<U32>(input, 16, load<U32>(frame, 24));
    store<U64>(input, 8, load<U64>(frame, 16));
    input = load<U32>(value2, 8) + 1u;
    store<U32>(value2, 8, input);
    recordwriters1761(load<U32>(value2, 12), input);
done20:;
    value2 = 0u;
    store<U32>(6567744u, 0, 1520u);
    store<U32>(6567740u, 0, 1521u);
    store<U32>(6567732u, 0, 1522u);
    store<U32>(6567724u, 0, 1523u);
    store<U32>(6567752u, 0, 1524u);
    store<U32>(6567728u, 0, 1525u);
    word2 = clientstate::callochook::get();
    input = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
    if (input) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word2 = clientstate::callochook::get();
        value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
        word0 = value1;
        if (!word0) {
            sdlerror(363739u, 0u);
            word0 = input;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            goto done32;
        }
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U32>(value1, 4, 0u);
        store<U32>(value1, 0, 370543u);
        store<U32>(input, 4, value1);
        value2 = input;
        goto done32;
    }
    sdlerror(363739u, 0u);
done32:;
    value1 = 0u;
    store<U32>(6567884u, 0, value2);
    if (load<U32>(6567888u, 0)) goto done2;
    if (value2) {
        store<U32>(6567888u, 0, value2);
    }
    input = load<U32>(6567732u, 0);
    if (!value2) goto done36;
    if (!load<U32>(6567892u, 0)) goto done36;
    if (load<U32>(6567808u, 0)) goto done36;
    if (!input) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(input)(value2);
    goto done2;
done36:;
    if (!input) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(input)(0u);
done2:;
    clientmem::popframe(frame, 144);
    return value1;
}

// 原函式 3037
U32 strings3037(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    arg3 = stackptr + 4294967232u;
    stackptr = arg3;
    arg2 = load<U32>(arg2, 32);
    word0 = arg2;
    if (word0 <= 127u) {
        store<U8>(arg3, 3, arg2);
        word0 = 1u;
        goto done3;
    }
    if (arg2 <= 2047u) {
        store<U8>(arg3, 4, ((arg2 & 63u) | 128u));
        arg2 = (arg2 >> 6) | 4294967232u;
        store<U8>(arg3, 3, arg2);
        word0 = 2u;
        goto done3;
    }
    if (arg2 <= 65535u) {
        store<U8>(arg3, 5, ((arg2 & 63u) | 128u));
        arg1 = (arg2 >> 12) | 4294967264u;
        store<U8>(arg3, 3, arg1);
        store<U8>(arg3, 4, (((arg2 >> 6) & 63u) | 128u));
        arg2 = arg1;
        word0 = 3u;
        goto done3;
    }
    if (arg2 > 1114111u) goto done2;
    store<U8>(arg3, 6, ((arg2 & 63u) | 128u));
    arg1 = (arg2 >> 18) | 4294967280u;
    store<U8>(arg3, 3, arg1);
    store<U8>(arg3, 5, (((arg2 >> 6) & 63u) | 128u));
    store<U8>(arg3, 4, (((arg2 >> 12) & 63u) | 128u));
    arg2 = arg1;
    word0 = 4u;
done3:;
    store<U8>((word0 + (arg3 + 3u)), 0u, 0u);
    arg1 = arg2 & 255u;
    word0 = arg1;
    if (word0 < 32u) goto done2;
    if (arg1 == 127u) goto done2;
    arg2 = 0u;
    arg1 = load<U32>(6563516u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 8u)) goto done2;
    }
    value6 = textlength((arg3 + 3u));
    store<U32>(arg3, 8, 771u);
    word0 = arg3;
    arg1 = load<U32>(6564640u, 0);
    if (arg1) {
        word1 = load<U32>(arg1, 4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U32>(word0, 16, word1);
    if (!value6) goto done2;
    value7 = arg3 + 20u;
    do {
        arg2 = 0u;
        value5 = (arg3 + 3u) + value4;
        arg1 = textlength(value5);
        arg1 = U32(arg1 < 31u) ? arg1 : 31u;
        if (arg1) {
            arg2 = arg1 - 1u;
            value3 = load<S8>((value5 + arg2), 0u);
            if (((value3 + 64u) & 255u) < 53u) goto done11;
            if (S32(value3) > (-65)) goto done12;
            if (!arg2) goto done12;
            do {
                value8 = load<U8>((arg2 + value5), 0u);
                if ((value8 & 224u) == 192u) {
                    value3 = 2u;
                    goto done15;
                }
                if ((value8 & 240u) == 224u) {
                    value3 = 3u;
                    goto done15;
                }
                value3 = 4u;
                if (!(((value8 + 16u) & 255u) > 4u)) {
                done15:;
                    arg2 = U32(U32((arg1 - arg2) == value3) ? arg1 : arg2);
                    goto done11;
                }
                --arg2;
            } while (arg2);
        done12:;
            arg2 = arg1;
        done11:;
            word0 = copymemory(value7, value5, arg2);
        }
        store<U8>((arg2 + value7), 0u, 0u);
        word0 = pushevent((arg3 + 8u));
        value4 = arg2 + value4;
        word0 = value4;
    } while (word0 < value6);
done2:;
    arg2 = 0u;
    arg1 = load<U32>(6563516u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 8u)) goto done18;
    }
    arg2 = 1u;
done18:;
    clientmem::popframe(arg3, 64);
    return arg2;
}

// 原函式 3055
U32 strings3055(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value4 = load<U32>(arg1, 1076);
    word0 = load<U32>(value4, 8);
    word1 = load<U32>(arg2, 164);
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value4, 96);
    if (!reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, word1)) {
        arg2 = 4601969u;
        word0 = load<U32>(arg1, 1076);
        word0 = load<U32>(word0, 128);
        arg1 = reinterpret_cast<U32(*)()>(word0)();
        value3 = arg1 - 12288u;
        if (value3 <= 14u) {
            arg2 = load<U32>(((value3 << 2) + 4575748u), 0u);
        }
        word0 = value2;
        if (load<U8>(arg2, 0)) {
            word1 = arg2;
            goto done4;
        }
        store<U32>(value2, 16, arg1);
        arg1 = value2 + 32u;
        recordwriters473(arg1, 32u, 365050u, (value2 + 16u));
        word1 = arg1;
    done4:;
        store<U32>(word0, 8, word1);
        store<U32>(value2, 4, 373444u);
        store<U32>(value2, 0, 365240u);
        sdlerror(425899u, value2);
        value3 = 4294967295u;
    }
    if (!browsercall13()) goto done5;
    arg2 = readenv(413906u);
    arg1 = load<U32>(6564616u, 0);
    if (!arg1) goto done8;
    do {
        word1 = load<U32>(arg1, 0);
        if (!comparetext(413906u, word1)) {
            if (arg2) {
                if (load<U32>(arg1, 8) != 2u) goto done7;
            }
            arg2 = load<U32>(arg1, 4);
            goto done8;
        }
        arg1 = load<U32>(arg1, 16);
    } while (arg1);
done8:;
    if (!arg2) goto done6;
done7:;
    arg1 = load<U8>(arg2, 0);
    if (arg1 == 48u) goto done5;
    if (!arg1) goto done6;
    if (!recordreaders522(arg2, 394568u)) goto done5;
done6:;
    abortapp();
    __builtin_trap();
done5:;
    clientmem::popframe(value2, 64);
    return value3;
}

// 原函式 3057
U32 strings3057(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2, word4;
    frame = clientmem::pushframe(176);
    if (!load<U32>(arg1, 1076)) {
        arg2 = 0u;
        sdlerror(399542u, 0u);
        goto done2;
    }
    word0 = load<U32>(arg2, 164);
    value8 = load<U32>(word0, 0);
    value7 = load<U32>(arg1, 476);
    value2 = load<U32>(arg1, 472);
    value3 = load<U32>(arg1, 484);
    if (!load<U32>(arg1, 488)) {
        goto done4;
    }
    value6 = load<U32>(6568176u, 0);
    if (!value6) {
        sdlerror(399562u, 0u);
        goto done4;
    }
    arg2 = load<U32>(6567996u, 0);
    if (!arg2) goto done4;
    value6 = load<U32>(value6, 788);
    do {
        if (!load<U32>(arg2, 0)) goto branch8;
        arg2 = load<U32>(arg2, 8);
    } while (arg2);
    goto done4;
branch8:;
    if (!value6) goto done4;
    arg2 = load<U32>(arg2, 4);
    if (!arg2) goto done4;
    if (load<U32>(arg2, 0) < value6) goto done4;
    value5 = load<U32>((((value6 << 3) + arg2) - 4u), 0u);
done4:;
    if (U32(U32(!value7) & U32(value3 == 4u)) ? 0u : U32(S32(value2) >= 3)) goto done11;
    if (load<U32>(arg1, 480)) goto done11;
    switch (value3) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done12;
        default: goto done11;
    }
done12:;
    arg2 = 0u;
    if (value3 != 4u) goto done9;
    store<U32>(frame, 80, 12440u);
    value6 = 1u;
    value7 = U32(U32(S32(value2) > 1) ? value2 : 1u);
    word0 = 2u;
    goto done10;
done11:;
    if (!(!strings926(arg1, 369364u))) {
        store<U32>(frame, 92, value7);
        store<U32>(frame, 88, 12539u);
        store<U32>(frame, 84, value2);
        store<U32>(frame, 80, 12440u);
        if (value3 & 4294967291u) {
            store<U32>(frame, 100, value3);
            store<U32>(frame, 96, 12541u);
            word0 = 6u;
            goto done15;
        }
        word0 = 4u;
    done15:;
        value2 = word0;
        value7 = load<U32>(arg1, 480);
        if (value7) goto done13;
        arg2 = value2;
        goto done9;
    }
    arg2 = 0u;
    sdlerror(426419u, 0u);
    goto done2;
done13:;
    store<U32>(((frame + 80u) + (value2 << 2)), 0u, 12540u);
    value6 = value2 | 1u;
    word0 = value2 + 2u;
done10:;
    arg2 = word0;
    store<U32>(((frame + 80u) + (value6 << 2)), 0u, value7);
done9:;
    if (!load<U32>(arg1, 504)) goto done16;
    if (!strings926(arg1, 378164u)) goto done16;
    value2 = (frame + 80u) + (arg2 << 2);
    store<U32>(value2, 0, 12723u);
    store<U32>(value2, 4, load<U32>(arg1, 504));
    arg2 = arg2 + 2u;
done16:;
    value6 = frame + 80u;
    store<U32>((value6 + (arg2 << 2)), 0u, 12344u);
    arg2 = load<U32>(arg1, 1076);
    value2 = U32(value3 == 4u) ? 12448u : 12450u;
    store<U32>(arg2, 40, value2);
    word1 = load<U32>(arg2, 124);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(value2);
    arg2 = load<U32>(arg1, 1076);
    word0 = load<U32>(arg2, 8);
    word1 = load<U32>(arg2, 12);
    word4 = load<U32>(arg2, 72);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(word0, word1, value5, value6);
    value2 = load<U32>(arg1, 1076);
    if (!arg2) {
        arg1 = 4601969u;
        word0 = load<U32>(value2, 128);
        arg2 = reinterpret_cast<U32(*)()>(word0)();
        value2 = arg2 - 12288u;
        if (value2 <= 14u) {
            arg1 = load<U32>(((value2 << 2) + 4575748u), 0u);
        }
        if (!load<U8>(arg1, 0)) {
            store<U32>(frame, 16, arg2);
            arg1 = frame + 144u;
            recordwriters473(arg1, 32u, 365050u, (frame + 16u));
        }
        store<U32>(frame, 8, arg1);
        store<U32>(frame, 4, 369416u);
        store<U32>(frame, 0, 369387u);
        sdlerror(425899u, frame);
        arg2 = 0u;
        goto done2;
    }
    store<U32>(value2, 16, 0u);
    value5 = indirect1336(arg1, value8, arg2);
    value2 = load<U32>(arg1, 1076);
    if (S32(value5) < 0) {
        if (!value2) {
            arg2 = 0u;
            goto done2;
        }
        word0 = load<U32>(value2, 8);
        word2 = load<U32>(value2, 76);
        word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, arg2);
        arg2 = 0u;
        goto done2;
    }
    value5 = load<U32>(value2, 24);
    if (S32(value5) > 1) goto done23;
    if (value5 == 1u) {
        if (S32(load<U32>(value2, 28)) > 4) goto done23;
    }
    if (!strings926(arg1, 369336u)) goto done2;
    if (!(value3 == 4u)) {
        goto done2;
    done23:;
        if (value3 != 4u) goto done2;
    }
    if (recordreaders592(369309u, 32u)) goto done2;
    value2 = readenv(369309u);
    if (value2) {
        if (U32(load<U8>(value2, 0)) == 48u) goto done2;
    }
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    value3 = load<U32>(value2, 196);
    if (value3) {
        if (load<U32>(value2, 512)) goto done27;
        sdlerror(400637u, 0u);
        goto done2;
    }
    store<U32>(frame, 32, load<U32>(value2, 0));
    sdlerror(425844u, (frame + 32u));
    goto done2;
done27:;
    value2 = reinterpret_cast<U32(*)(U32, U32)>(value3)(value2, 392136u);
    if (!value2) goto done2;
    value3 = reinterpret_cast<U32(*)(U32)>(value2)(7938u);
    word0 = value3;
    if (!word0) goto done31;
    if (S32(recordreaders695(value3)) < 3) goto done31;
    value2 = 0u;
    store<U32>(frame, 144, 0u);
    value3 = load<U32>(6568176u, 0);
    word0 = value3;
    if (!word0) {
        sdlerror(399562u, 0u);
        goto done32;
    }
    value2 = load<U32>(value3, 196);
    if (value2) {
        if (load<U32>(value3, 512)) {
            value2 = reinterpret_cast<U32(*)(U32, U32)>(value2)(value3, 387835u);
            goto done32;
        }
        value2 = 0u;
        sdlerror(400637u, 0u);
        goto done32;
    }
    store<U32>(frame, 64, load<U32>(value3, 0));
    sdlerror(425844u, (frame + 64u));
    value2 = 0u;
done32:;
    value3 = load<U32>(6568176u, 0);
    word0 = value3;
    if (!word0) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    value5 = load<U32>(value3, 196);
    if (!(!value5)) {
        if (!load<U32>(value3, 512)) {
            sdlerror(400637u, 0u);
            goto done2;
        }
        value3 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value3, 365577u);
        if (!value2) goto done2;
        if (!value3) goto done2;
        word0 = 33309u;
        word1 = frame + 144u;
        word2 = value3;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = 0u;
        if (S32(load<U32>(frame, 144)) <= 0) goto done2;
        do {
            word0 = reinterpret_cast<U32(*)(U32, U32)>(value2)(7939u, value3);
            if (!comparetext(word0, 369309u)) goto done30;
            ++value3;
            word0 = value3;
        } while (S32(word0) < S32(load<U32>(frame, 144)));
        goto done2;
    done31:;
        value3 = reinterpret_cast<U32(*)(U32)>(value2)(7939u);
        word0 = value3;
        if (!word0) goto done2;
        value2 = value3;
    repeat39:;
        value5 = buffers675(value2, 369309u);
        if (!value5) goto done2;
        value2 = value5 + 26u;
        if (value3 != value5) {
            if (U32(load<U8>((value5 - 1u), 0u)) != 32u) goto repeat39;
        }
        if ((U32(load<U8>(value2, 0)) | 32u) != 32u) goto repeat39;
    done30:;
        store<U32>(arg1, 792, 1u);
        goto done2;
    }
    store<U32>(frame, 48, load<U32>(value3, 0));
    sdlerror(425844u, (frame + 48u));
done2:;
    clientmem::popframe(frame, 176);
    return arg2;
}

// 原函式 3058
U32 strings3058(U32 input) {
    U32 value1 = 0, word0, word2;
    U32 allocatedblock;
    word0 = textlength(input) + 1u;
    allocatedblock = allocblock(word0);
    input = recordwriters1518(allocatedblock, input);
    value1 = buffers675(input, 414512u);
    if (value1) {
        store<U8>(value1, 0, 0u);
    }
    value1 = buffers675(input, 418223u);
    if (value1) {
        store<U8>(value1, 0, 0u);
    }
    value1 = buffers675(input, 415240u);
    if (value1) {
        store<U8>(value1, 0, 0u);
    }
    value1 = buffers675(input, 416941u);
    if (value1) {
        store<U8>(value1, 0, 0u);
    }
    value1 = buffers675(input, 416221u);
    if (value1) {
        store<U8>(value1, 0, 0u);
    }
    word0 = 1540u;
    if (!comparetext(input, 394658u)) goto done8;
    word0 = 1541u;
    if (!comparetext(input, 380434u)) goto done8;
    word0 = 1542u;
    if (!comparetext(input, 383289u)) goto done8;
    word0 = 1543u;
    if (!comparetext(input, 380217u)) goto done8;
    word0 = 1544u;
    if (!comparetext(input, 380161u)) goto done8;
    word0 = 1545u;
    if (!comparetext(input, 380084u)) goto done8;
    word0 = 1546u;
    if (!comparetext(input, 394674u)) goto done8;
    word0 = 1547u;
    if (!comparetext(input, 378467u)) goto done8;
    word0 = 1548u;
    if (!comparetext(input, 382967u)) goto done8;
    word0 = 1549u;
    if (!comparetext(input, 394370u)) goto done8;
    word0 = 1550u;
    if (!comparetext(input, 401464u)) goto done8;
    word0 = 1551u;
    if (!comparetext(input, 394438u)) goto done8;
    word0 = 1552u;
    if (!comparetext(input, 402020u)) goto done8;
    word0 = 1553u;
    if (!comparetext(input, 402053u)) goto done8;
    word0 = 1554u;
    if (!comparetext(input, 372266u)) goto done8;
    word0 = 1555u;
    if (!comparetext(input, 380611u)) goto done8;
    word0 = 1556u;
    if (!comparetext(input, 378454u)) goto done8;
    word0 = 1557u;
    if (!comparetext(input, 392954u)) goto done8;
    word0 = 1558u;
    if (!comparetext(input, 385189u)) goto done8;
    word0 = 1559u;
    if (!comparetext(input, 386070u)) goto done8;
    word0 = 1560u;
    if (!comparetext(input, 380494u)) goto done8;
    word0 = 1561u;
    if (!comparetext(input, 418051u)) goto done8;
    word0 = 1562u;
    if (!comparetext(input, 418110u)) goto done8;
    word0 = 1563u;
    if (!comparetext(input, 418021u)) goto done8;
    word0 = 1564u;
    if (!comparetext(input, 418074u)) goto done8;
    word0 = 1565u;
    if (!comparetext(input, 384761u)) goto done8;
    word0 = 1566u;
    if (!comparetext(input, 380479u)) goto done8;
    word0 = 1567u;
    if (!comparetext(input, 398532u)) goto done8;
    word0 = 1568u;
    if (!comparetext(input, 373472u)) goto done8;
    word0 = 1569u;
    if (!comparetext(input, 373409u)) goto done8;
    word0 = 1570u;
    if (!comparetext(input, 384745u)) goto done8;
    word0 = 1571u;
    if (!comparetext(input, 373308u)) goto done8;
    word0 = 1572u;
    if (!comparetext(input, 380464u)) goto done8;
    word0 = 1573u;
    if (!comparetext(input, 375439u)) goto done8;
    word0 = 1574u;
    if (!comparetext(input, 401452u)) goto done8;
    word0 = 1575u;
    if (!comparetext(input, 386096u)) goto done8;
    word0 = 1576u;
    if (!comparetext(input, 393106u)) goto done8;
    word0 = 1577u;
    if (!comparetext(input, 380449u)) goto done8;
    word0 = 1578u;
    if (!comparetext(input, 396624u)) goto done8;
    word0 = 1579u;
    if (!comparetext(input, 364558u)) goto done8;
    word0 = 1580u;
    if (!comparetext(input, 372105u)) goto done8;
    word0 = 1581u;
    if (!comparetext(input, 372718u)) goto done8;
    word0 = 1582u;
    if (!comparetext(input, 396691u)) goto done8;
    word0 = 1583u;
    if (!comparetext(input, 364585u)) goto done8;
    word0 = 1584u;
    if (!comparetext(input, 388569u)) goto done8;
    word0 = 1585u;
    if (!comparetext(input, 388556u)) goto done8;
    word0 = 1586u;
    if (!comparetext(input, 380058u)) goto done8;
    word0 = 1587u;
    if (!comparetext(input, 417983u)) goto done8;
    word0 = 1588u;
    if (!comparetext(input, 398520u)) goto done8;
    word0 = 1589u;
    if (!comparetext(input, 373459u)) goto done8;
    word0 = 1590u;
    if (!comparetext(input, 381206u)) goto done8;
    word0 = 1591u;
    if (!comparetext(input, 373391u)) goto done8;
    word0 = 1592u;
    if (!comparetext(input, 373289u)) goto done8;
    word0 = 1593u;
    if (!comparetext(input, 375425u)) goto done8;
    word0 = 1594u;
    if (!comparetext(input, 401843u)) goto done8;
    word0 = 1595u;
    if (!comparetext(input, 384487u)) goto done8;
    word0 = 1596u;
    if (!comparetext(input, 373488u)) goto done8;
    word0 = 1597u;
    if (!comparetext(input, 383269u)) goto done8;
    word0 = 1598u;
    if (!comparetext(input, 365595u)) goto done8;
    word0 = 1599u;
    if (!comparetext(input, 365985u)) goto done8;
    word0 = 1600u;
    if (!comparetext(input, 378238u)) goto done8;
    word0 = 1601u;
    if (!comparetext(input, 365535u)) goto done8;
    word0 = 1602u;
    if (!comparetext(input, 365873u)) goto done8;
    word0 = 1603u;
    if (!comparetext(input, 365577u)) goto done8;
    word0 = 1604u;
    if (!comparetext(input, 366053u)) goto done8;
    word0 = 1605u;
    if (!comparetext(input, 391935u)) goto done8;
    word0 = 1606u;
    if (!comparetext(input, 365956u)) goto done8;
    word0 = 1607u;
    if (!comparetext(input, 366024u)) goto done8;
    word0 = 1608u;
    if (!comparetext(input, 391916u)) goto done8;
    word0 = 1609u;
    if (!comparetext(input, 371961u)) goto done8;
    word0 = 1610u;
    if (!comparetext(input, 397901u)) goto done8;
    word0 = 1611u;
    if (!comparetext(input, 392136u)) goto done8;
    word0 = 1612u;
    if (!comparetext(input, 366218u)) goto done8;
    word0 = 1613u;
    if (!comparetext(input, 365836u)) goto done8;
    word0 = 1614u;
    if (!comparetext(input, 366316u)) goto done8;
    word0 = 1615u;
    if (!comparetext(input, 366038u)) goto done8;
    word0 = 1616u;
    if (!comparetext(input, 383248u)) goto done8;
    word0 = 1617u;
    if (!comparetext(input, 366331u)) goto done8;
    word0 = 1618u;
    if (!comparetext(input, 366106u)) goto done8;
    word0 = 1619u;
    if (!comparetext(input, 365551u)) goto done8;
    word0 = 1620u;
    if (!comparetext(input, 370336u)) goto done8;
    word0 = 1621u;
    if (!comparetext(input, 380206u)) goto done8;
    word0 = 1622u;
    if (!comparetext(input, 400334u)) goto done8;
    word0 = 1623u;
    if (!comparetext(input, 380121u)) goto done8;
    word0 = 1624u;
    if (!comparetext(input, 384719u)) goto done8;
    word0 = 1625u;
    if (!comparetext(input, 380041u)) goto done8;
    word0 = 1626u;
    if (!comparetext(input, 380423u)) goto done8;
    word0 = 1627u;
    if (!comparetext(input, 394646u)) goto done8;
    word0 = 1628u;
    if (!comparetext(input, 388420u)) goto done8;
    word0 = 1629u;
    if (!comparetext(input, 384731u)) goto done8;
    word0 = 1630u;
    if (!comparetext(input, 387864u)) goto done8;
    word0 = 1631u;
    if (!comparetext(input, 370954u)) goto done8;
    word0 = 1632u;
    if (!comparetext(input, 374609u)) goto done8;
    word0 = 1633u;
    if (!comparetext(input, 379846u)) goto done8;
    word0 = 1634u;
    if (!comparetext(input, 397255u)) goto done8;
    word0 = 1635u;
    if (!comparetext(input, 397277u)) goto done8;
    word0 = 1636u;
    if (!comparetext(input, 378132u)) goto done8;
    word0 = 1637u;
    if (!comparetext(input, 363829u)) goto done8;
    word0 = 1638u;
    if (!comparetext(input, 397919u)) goto done8;
    word0 = 1639u;
    if (!comparetext(input, 401438u)) goto done8;
    word0 = 1640u;
    if (!comparetext(input, 394416u)) goto done8;
    word0 = 1641u;
    if (!comparetext(input, 386082u)) goto done8;
    word0 = 1642u;
    if (!comparetext(input, 394394u)) goto done8;
    word0 = 1643u;
    if (!comparetext(input, 381364u)) goto done8;
    word0 = 1644u;
    if (!comparetext(input, 394350u)) goto done8;
    word0 = 1645u;
    if (!comparetext(input, 418038u)) goto done8;
    word0 = 1646u;
    if (!comparetext(input, 392848u)) goto done8;
    word0 = 1647u;
    if (!comparetext(input, 366238u)) goto done8;
    word0 = 1648u;
    if (!comparetext(input, 387715u)) goto done8;
    word0 = 1649u;
    if (!comparetext(input, 365856u)) goto done8;
    word0 = 1650u;
    if (!comparetext(input, 418094u)) goto done8;
    word0 = 1651u;
    if (!comparetext(input, 393266u)) goto done8;
    word0 = 1652u;
    if (!comparetext(input, 366627u)) goto done8;
    word0 = 1653u;
    if (!comparetext(input, 387932u)) goto done8;
    word0 = 1654u;
    if (!comparetext(input, 366205u)) goto done8;
    word0 = 1655u;
    if (!comparetext(input, 393232u)) goto done8;
    word0 = 1656u;
    if (!comparetext(input, 366596u)) goto done8;
    word0 = 1657u;
    if (!comparetext(input, 387920u)) goto done8;
    word0 = 1658u;
    if (!comparetext(input, 366192u)) goto done8;
    word0 = 1659u;
    if (!comparetext(input, 393198u)) goto done8;
    word0 = 1660u;
    if (!comparetext(input, 366504u)) goto done8;
    word0 = 1661u;
    if (!comparetext(input, 387908u)) goto done8;
    word0 = 1662u;
    if (!comparetext(input, 366179u)) goto done8;
    word0 = 1663u;
    if (!comparetext(input, 393169u)) goto done8;
    word0 = 1664u;
    if (!comparetext(input, 366412u)) goto done8;
    word0 = 1665u;
    if (!comparetext(input, 387878u)) goto done8;
    word0 = 1666u;
    if (!comparetext(input, 366147u)) goto done8;
    word0 = 1667u;
    if (!comparetext(input, 366535u)) goto done8;
    word0 = 1668u;
    if (!comparetext(input, 366443u)) goto done8;
    word0 = 1669u;
    if (!comparetext(input, 366351u)) goto done8;
    word0 = 1670u;
    if (!comparetext(input, 384795u)) goto done8;
    word0 = 1671u;
    if (!comparetext(input, 384777u)) goto done8;
    word0 = 1672u;
    if (!comparetext(input, 393278u)) goto done8;
    word0 = 1673u;
    if (!comparetext(input, 366640u)) goto done8;
    word0 = 1674u;
    if (!comparetext(input, 393244u)) goto done8;
    word0 = 1675u;
    if (!comparetext(input, 366609u)) goto done8;
    word0 = 1676u;
    if (!comparetext(input, 393210u)) goto done8;
    word0 = 1677u;
    if (!comparetext(input, 366517u)) goto done8;
    word0 = 1678u;
    if (!comparetext(input, 393181u)) goto done8;
    word0 = 1679u;
    if (!comparetext(input, 366425u)) goto done8;
    word0 = 1680u;
    if (!comparetext(input, 378775u)) goto done8;
    word0 = 1681u;
    if (!comparetext(input, 370016u)) goto done8;
    word0 = 1682u;
    if (!comparetext(input, 414330u)) goto done8;
    word0 = 1683u;
    if (!comparetext(input, 414346u)) goto done8;
    word0 = 1684u;
    if (!comparetext(input, 414160u)) goto done8;
    word0 = 1685u;
    if (!comparetext(input, 414173u)) goto done8;
    word0 = 1686u;
    if (!comparetext(input, 414189u)) goto done8;
    word0 = 1687u;
    if (!comparetext(input, 414390u)) goto done8;
    word0 = 1688u;
    if (!comparetext(input, 414203u)) goto done8;
    word0 = 1689u;
    if (!comparetext(input, 414242u)) goto done8;
    word0 = 1690u;
    if (!comparetext(input, 414219u)) goto done8;
    word0 = 1691u;
    if (!comparetext(input, 414289u)) goto done8;
    word0 = 1692u;
    if (!comparetext(input, 414264u)) goto done8;
    word0 = 1693u;
    if (!comparetext(input, 415178u)) goto done8;
    word0 = 1694u;
    if (!comparetext(input, 415220u)) goto done8;
    word0 = 1695u;
    if (!comparetext(input, 415199u)) goto done8;
    word0 = 1696u;
    if (!comparetext(input, 415159u)) goto done8;
    word0 = 1697u;
    if (!comparetext(input, 416208u)) goto done8;
    word0 = 1698u;
    if (!comparetext(input, 416891u)) goto done8;
    word0 = 1699u;
    if (!comparetext(input, 416918u)) goto done8;
    word2 = comparetext(input, 416864u);
    word0 = word2 ? 0u : 1700u;
done8:;
    value1 = word0;
    if (word0) goto done7;
    word0 = 1682u;
    if (!comparetext(input, 375772u)) goto done9;
    word0 = 1683u;
    if (!comparetext(input, 375785u)) goto done9;
    word0 = 1684u;
    if (!comparetext(input, 363753u)) goto done9;
    word0 = 1685u;
    if (!comparetext(input, 363763u)) goto done9;
    word0 = 1686u;
    if (!comparetext(input, 363776u)) goto done9;
    word0 = 1687u;
    if (!comparetext(input, 378752u)) goto done9;
    word0 = 1688u;
    if (!comparetext(input, 365609u)) goto done9;
    word0 = 1689u;
    if (!comparetext(input, 365773u)) goto done9;
    word0 = 1690u;
    if (!comparetext(input, 365622u)) goto done9;
    word0 = 1691u;
    if (!comparetext(input, 366730u)) goto done9;
    word0 = 1692u;
    if (!comparetext(input, 366708u)) goto done9;
    word0 = 1693u;
    if (!comparetext(input, 364540u)) goto done9;
    word0 = 1694u;
    if (!comparetext(input, 372084u)) goto done9;
    word0 = 1695u;
    if (!comparetext(input, 372066u)) goto done9;
    word0 = 1696u;
    if (!comparetext(input, 364524u)) goto done9;
    word0 = 1697u;
    if (!comparetext(input, 373430u)) goto done9;
    word0 = 1698u;
    if (!comparetext(input, 400676u)) goto done9;
    word0 = 1699u;
    if (!comparetext(input, 400698u)) goto done9;
    word2 = comparetext(input, 378142u);
    word0 = word2 ? 0u : 1700u;
done9:;
    value1 = word0;
    if (word0) goto done7;
    word0 = 1701u;
    if (!comparetext(input, 380230u)) goto done10;
    word0 = 1702u;
    if (!comparetext(input, 372733u)) goto done10;
    word0 = 1703u;
    if (!comparetext(input, 417860u)) goto done10;
    word0 = 1704u;
    if (!comparetext(input, 417916u)) goto done10;
    word0 = 1705u;
    if (!comparetext(input, 417896u)) goto done10;
    word0 = 1706u;
    if (!comparetext(input, 417873u)) goto done10;
    word0 = 1707u;
    if (!comparetext(input, 417932u)) goto done10;
    word0 = 1708u;
    if (!comparetext(input, 375772u)) goto done10;
    word0 = 1709u;
    if (!comparetext(input, 375785u)) goto done10;
    word0 = 1710u;
    if (!comparetext(input, 363753u)) goto done10;
    word0 = 1711u;
    if (!comparetext(input, 363763u)) goto done10;
    word0 = 1712u;
    if (!comparetext(input, 363776u)) goto done10;
    word0 = 1713u;
    if (!comparetext(input, 365609u)) goto done10;
    word0 = 1714u;
    if (!comparetext(input, 365622u)) goto done10;
    word0 = 1715u;
    if (!comparetext(input, 373430u)) goto done10;
    word0 = 1716u;
    if (!comparetext(input, 366483u)) goto done10;
    word0 = 1717u;
    if (!comparetext(input, 366575u)) goto done10;
    word0 = 1718u;
    if (!comparetext(input, 366391u)) goto done10;
    word0 = 1719u;
    if (!comparetext(input, 366554u)) goto done10;
    word0 = 1720u;
    if (!comparetext(input, 366370u)) goto done10;
    word0 = 1721u;
    if (!comparetext(input, 366462u)) goto done10;
    word0 = 1722u;
    if (!comparetext(input, 380103u)) goto done10;
    word0 = 1723u;
    if (!comparetext(input, 396425u)) goto done10;
    word0 = 1724u;
    if (!comparetext(input, 378558u)) goto done10;
    word0 = 1725u;
    if (!comparetext(input, 364540u)) goto done10;
    word0 = 1726u;
    if (!comparetext(input, 372084u)) goto done10;
    word0 = 1727u;
    if (!comparetext(input, 372066u)) goto done10;
    word0 = 1728u;
    if (!comparetext(input, 364524u)) goto done10;
    word0 = 1729u;
    if (!comparetext(input, 366658u)) goto done10;
    word0 = 1730u;
    if (!comparetext(input, 386941u)) goto done10;
    word0 = 1731u;
    if (!comparetext(input, 387041u)) goto done10;
    word0 = 1732u;
    if (!comparetext(input, 396973u)) goto done10;
    word0 = 1733u;
    if (!comparetext(input, 394623u)) goto done10;
    word0 = 1734u;
    if (!comparetext(input, 375195u)) goto done10;
    word0 = 1735u;
    if (!comparetext(input, 391988u)) goto done10;
    word0 = 1736u;
    if (!comparetext(input, 378797u)) goto done10;
    word0 = 1737u;
    if (!comparetext(input, 366126u)) goto done10;
    word0 = 1738u;
    if (!comparetext(input, 365675u)) goto done10;
    word0 = 1739u;
    if (!comparetext(input, 387890u)) goto done10;
    word0 = 1740u;
    if (!comparetext(input, 387657u)) goto done10;
    word0 = 1741u;
    if (!comparetext(input, 366160u)) goto done10;
    word0 = 1742u;
    if (!comparetext(input, 365711u)) goto done10;
    word0 = 1743u;
    if (!comparetext(input, 365659u)) goto done10;
    word0 = 1744u;
    if (!comparetext(input, 383310u)) goto done10;
    word0 = 1745u;
    if (!comparetext(input, 387702u)) goto done10;
    word0 = 1746u;
    if (!comparetext(input, 387689u)) goto done10;
    word0 = 1747u;
    if (!comparetext(input, 387676u)) goto done10;
    word0 = 1748u;
    if (!comparetext(input, 387644u)) goto done10;
    word0 = 1749u;
    if (!comparetext(input, 365759u)) goto done10;
    word0 = 1750u;
    if (!comparetext(input, 365745u)) goto done10;
    word0 = 1751u;
    if (!comparetext(input, 365731u)) goto done10;
    word0 = 1752u;
    if (!comparetext(input, 365697u)) goto done10;
    word0 = 1753u;
    if (!comparetext(input, 366008u)) goto done10;
    word0 = 1754u;
    if (!comparetext(input, 365642u)) goto done10;
    word0 = 1755u;
    if (!comparetext(input, 366300u)) goto done10;
    word0 = 1756u;
    if (!comparetext(input, 387848u)) goto done10;
    word0 = 1757u;
    if (!comparetext(input, 387835u)) goto done10;
    word0 = 1758u;
    if (!comparetext(input, 402033u)) goto done10;
    word0 = 1759u;
    if (!comparetext(input, 375929u)) goto done10;
    word0 = 1760u;
    if (!comparetext(input, 365814u)) goto done10;
    word0 = 1761u;
    if (!comparetext(input, 364984u)) goto done10;
    word0 = 1762u;
    if (!comparetext(input, 366068u)) goto done10;
    word0 = 1763u;
    if (!comparetext(input, 395557u)) goto done10;
    word0 = 1764u;
    if (!comparetext(input, 392517u)) goto done10;
    word0 = 1765u;
    if (!comparetext(input, 400676u)) goto done10;
    word0 = 1766u;
    if (!comparetext(input, 400698u)) goto done10;
    word0 = 1767u;
    if (!comparetext(input, 401426u)) goto done10;
    word0 = 1768u;
    if (!comparetext(input, 401404u)) goto done10;
    word0 = 1769u;
    if (!comparetext(input, 401413u)) goto done10;
    word0 = 1770u;
    if (!comparetext(input, 401376u)) goto done10;
    word0 = 1771u;
    if (!comparetext(input, 401393u)) goto done10;
    word0 = 1772u;
    if (!comparetext(input, 366692u)) goto done10;
    word0 = 1773u;
    if (!comparetext(input, 366094u)) goto done10;
    word0 = 1774u;
    if (!comparetext(input, 366674u)) goto done10;
    word0 = 1775u;
    if (!comparetext(input, 366751u)) goto done10;
    word0 = 1776u;
    if (!comparetext(input, 373238u)) goto done10;
    word0 = 1777u;
    if (!comparetext(input, 373252u)) goto done10;
    word0 = 1778u;
    if (!comparetext(input, 378949u)) goto done10;
    word0 = 1779u;
    if (!comparetext(input, 378961u)) goto done10;
    word0 = 1780u;
    if (!comparetext(input, 387731u)) goto done10;
    word0 = 1781u;
    if (!comparetext(input, 365935u)) goto done10;
    word0 = 1782u;
    if (!comparetext(input, 392864u)) goto done10;
    word0 = 1783u;
    if (!comparetext(input, 366279u)) goto done10;
    word0 = 1784u;
    if (!comparetext(input, 365911u)) goto done10;
    word0 = 1785u;
    if (!comparetext(input, 366255u)) goto done10;
    word0 = 1786u;
    if (!comparetext(input, 378142u)) goto done10;
    word0 = 1787u;
    if (!comparetext(input, 387017u)) goto done10;
    word0 = 1788u;
    if (!comparetext(input, 374872u)) goto done10;
    word0 = 1789u;
    if (!comparetext(input, 374848u)) goto done10;
    word0 = 1790u;
    if (!comparetext(input, 386919u)) goto done10;
    word0 = 1791u;
    if (!comparetext(input, 386966u)) goto done10;
    word0 = 1792u;
    if (!comparetext(input, 386991u)) goto done10;
    word0 = 1793u;
    if (!comparetext(input, 363844u)) goto done10;
    word0 = 1794u;
    if (!comparetext(input, 363863u)) goto done10;
    word0 = 1795u;
    if (!comparetext(input, 387751u)) goto done10;
    word0 = 1796u;
    if (!comparetext(input, 380137u)) goto done10;
    word0 = 1797u;
    if (!comparetext(input, 380179u)) goto done10;
    word0 = 1798u;
    if (!comparetext(input, 418006u)) goto done10;
    word0 = 1799u;
    if (!comparetext(input, 417845u)) goto done10;
    word0 = 1800u;
    if (!comparetext(input, 365792u)) goto done10;
    word0 = 1801u;
    if (!comparetext(input, 414053u)) goto done10;
    word0 = 1802u;
    if (!comparetext(input, 414365u)) goto done10;
    word0 = 1803u;
    if (!comparetext(input, 418150u)) goto done10;
    word0 = 1700u;
    if (!comparetext(input, 416864u)) goto done10;
    word0 = 1804u;
    if (!comparetext(input, 414077u)) goto done10;
    word0 = 1805u;
    if (!comparetext(input, 414408u)) goto done10;
    word0 = 1806u;
    if (!comparetext(input, 418175u)) goto done10;
    word0 = 1698u;
    if (!comparetext(input, 416891u)) goto done10;
    word0 = 1807u;
    if (!comparetext(input, 414101u)) goto done10;
    word0 = 1808u;
    if (!comparetext(input, 414433u)) goto done10;
    word0 = 1809u;
    if (!comparetext(input, 418200u)) goto done10;
    word0 = 1699u;
    if (!comparetext(input, 416918u)) goto done10;
    word0 = 1693u;
    if (!comparetext(input, 415178u)) goto done10;
    word0 = 1694u;
    if (!comparetext(input, 415220u)) goto done10;
    word0 = 1695u;
    if (!comparetext(input, 415199u)) goto done10;
    word0 = 1696u;
    if (!comparetext(input, 415159u)) goto done10;
    word0 = 1810u;
    if (!comparetext(input, 414313u)) goto done10;
    word2 = comparetext(input, 416208u);
    word0 = word2 ? 0u : 1697u;
done10:;
    value1 = word0;
    if (word0) goto done7;
    word0 = 1802u;
    if (!comparetext(input, 378142u)) goto done11;
    word0 = 1805u;
    if (!comparetext(input, 400676u)) goto done11;
    word0 = 1807u;
    if (!comparetext(input, 400698u)) goto done11;
    word0 = 1693u;
    if (!comparetext(input, 364540u)) goto done11;
    word0 = 1694u;
    if (!comparetext(input, 372084u)) goto done11;
    word0 = 1695u;
    if (!comparetext(input, 372066u)) goto done11;
    word0 = 1696u;
    if (!comparetext(input, 364524u)) goto done11;
    word2 = comparetext(input, 373430u);
    word0 = word2 ? 0u : 1810u;
done11:;
    value1 = word0;
done7:;
    freeblock(input);
    return value1;
}

// 原函式 3067
U32 strings3067(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U64 value4 = 0;
    U32 word0, word1;
    arg1 = clientmem::pushframe(16);
    word0 = load<U32>(arg2, 164);
    arg2 = load<U32>(word0, 8);
    if (!arg2) {
        sdlerror(365195u, 0u);
        arg2 = 4294967295u;
        goto done2;
    }
    store<U32>(arg1, 12, 6908265u);
    value4 = load<U64>(arg2, 8);
    store<U32>(arg1, 8, load<U32>(arg2, 20));
    store<U64>(arg1, 0, value4);
    word0 = browsercall3(4639187u, (arg1 + 12u), arg1);
    if (!browsercall13()) {
        arg2 = 0u;
        goto done2;
    }
    arg3 = readenv(413906u);
    arg2 = load<U32>(6564616u, 0);
    if (!arg2) goto done7;
    do {
        word1 = load<U32>(arg2, 0);
        if (!comparetext(413906u, word1)) {
            if (arg3) {
                if (load<U32>(arg2, 8) != 2u) goto done6;
            }
            arg3 = load<U32>(arg2, 4);
            goto done7;
        }
        arg2 = load<U32>(arg2, 16);
    } while (arg2);
done7:;
    if (!arg3) goto done5;
done6:;
    arg2 = 0u;
    arg4 = load<U8>(arg3, 0);
    if (arg4 == 48u) goto done2;
    if (!arg4) goto done5;
    if (!recordreaders522(arg3, 394568u)) goto done2;
done5:;
    abortapp();
    __builtin_trap();
done2:;
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 3290
void strings3290(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = 1u;
    if (!arg4) goto done2;
    arg3 = load<U8>(arg4, 0);
    if (!arg3) goto done2;
    if (arg3 != 48u) {
        if (recordreaders522(arg4, 394568u)) goto done2;
    }
    arg2 = 0u;
done2:;
    if (load<U32>(arg1, 128) != arg2) {
        store<U32>(arg1, 128, arg2);
        indirect1015();
    }
}

// 原函式 3291
void strings3291(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0;
    if (!arg4) goto done3;
    arg2 = load<U8>(arg4, 0);
    if (!arg2) goto done3;
    if (arg2 == 48u) goto done3;
    if (!(recordreaders522(arg4, 394568u))) {
    done3:;
        store<U32>(arg1, 120, 0u);
        return;
    }
    store<U32>(arg1, 120, 1u);
    word0 = strings1788(18446744073709551615ull, 369565u);
}

// 原函式 3292
void strings3292(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = 1u;
    if (!arg4) goto done2;
    arg3 = load<U8>(arg4, 0);
    if (!arg3) goto done2;
    if (arg3 != 48u) {
        if (recordreaders522(arg4, 394568u)) goto done2;
    }
    arg2 = 0u;
done2:;
    store<U32>(arg1, 116, arg2);
}

// 原函式 3299
void strings3299(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg1 = 1u;
    if (!arg4) goto done2;
    arg2 = load<U8>(arg4, 0);
    if (!arg2) goto done2;
    if (arg2 != 48u) {
        if (recordreaders522(arg4, 394568u)) goto done2;
    }
    arg1 = 0u;
done2:;
    strings752(32512u, arg1);
}

// 原函式 3301
void strings3301(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word1;
    arg3 = 0u;
    arg1 = readenv(415022u);
    arg2 = load<U32>(6564616u, 0);
    if (!arg2) goto done4;
    do {
        word1 = load<U32>(arg2, 0);
        if (!comparetext(415022u, word1)) {
            if (arg1) {
                if (load<U32>(arg2, 8) != 2u) goto done3;
            }
            arg1 = load<U32>(arg2, 4);
            goto done4;
        }
        arg2 = load<U32>(arg2, 16);
    } while (arg2);
done4:;
    if (!arg1) goto done2;
done3:;
    arg2 = load<U8>(arg1, 0);
    if (!arg2) goto done2;
    if (arg2 != 48u) {
        if (recordreaders522(arg1, 394568u)) goto done2;
    }
    arg3 = 1u;
done2:;
    store<U8>(6564564u, 0, U32(arg3 | U32(load<U32>(6563576u, 0) != 0u)));
}

// 原函式 3302
void strings3302(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word1;
    arg2 = readenv(415111u);
    arg1 = load<U32>(6564616u, 0);
    if (!arg1) goto done6;
    do {
        word1 = load<U32>(arg1, 0);
        if (!comparetext(415111u, word1)) {
            if (arg2) {
                if (load<U32>(arg1, 8) != 2u) goto done5;
            }
            arg2 = load<U32>(arg1, 4);
            goto done6;
        }
        arg1 = load<U32>(arg1, 16);
    } while (arg1);
done6:;
    if (!arg2) goto done4;
done5:;
    arg1 = load<U8>(arg2, 0);
    if (!arg1) goto done4;
    if (arg1 == 48u) goto done3;
    if (!recordreaders522(arg2, 394568u)) goto done3;
done4:;
    arg1 = 0u;
    if (!load<U32>(6563528u, 0)) goto done2;
    if (recordreaders1798()) goto done2;
done3:;
    arg1 = 1u;
done2:;
    store<U8>(6564560u, 0, arg1);
}

// 原函式 4941
void strings4941(U32 arg1, U32 arg2) {
    U32 word0, word2;
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 4);
    if (!load<U32>(word0, 0)) {
        arg1 = load<U32>(arg1, 0);
        arg2 = load<U8>(arg2, 0);
        if (!arg2) goto done3;
        initpetals();
        if (arg2 > 118u) goto done3;
        initpetals();
        word0 = arg1 + 8u;
        arg1 = load<U32>(((arg2 * 40u) + 5716256u), 0u);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        return;
    done3:;
        word0 = indirect412((arg1 + 8u), 395079u, 4u);
        return;
    }
    recordwriters381(394851u, 0u);
}

// 原函式 4962
void strings4962(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U64 value5 = 0;
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value2 = load<U32>(value4, 0);
    if (!value2) {
        recordwriters381(394891u, 0u);
        return;
    }
    value3 = load<U32>(arg1, 0);
    word0 = load<U32>(value4, 8);
    value5 = load<U64>(word0, 0);
    arg1 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done4;
        default: goto done3;
    }
done5:;
    if (comparebytes(arg1, 394618u, 4u)) goto done3;
    if (value2 == 1u) {
        arg1 = load<U8>(arg2, 0);
        if (!arg1) goto done7;
        initpetals();
        if (arg1 > 118u) goto done7;
        initpetals();
        arg1 = load<U32>(((arg1 * 40u) + 5716256u), 0u);
        word2 = textlength(arg1);
        word0 = indirect412((value3 + 8u), arg1, word2);
        return;
    done7:;
        word0 = indirect412((value3 + 8u), 395079u, 4u);
        return;
    }
    recordwriters381(394851u, 0u);
    return;
done4:;
    if (comparebytes(arg1, 363337u, 6u)) goto done3;
    arg1 = 1u;
    if (value2 == 1u) {
        value2 = 418247u;
        word0 = value3 + 8u;
        arg2 = load<U8>(arg2, 1);
        if (arg2 <= 9u) {
            arg2 = arg2 << 2;
            arg1 = load<U32>((arg2 + 4559492u), 0u);
            word1 = load<U32>((arg2 + 4559452u), 0u);
            goto done9;
        }
        word1 = 418247u;
    done9:;
        word0 = indirect412(word0, word1, arg1);
        return;
    }
    recordwriters381(394851u, 0u);
done3:;
}

// 原函式 5036
void strings5036(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2, word3;
    U64 value6 = 0, wide1;
    F64 value7 = 0, decimal1;
    F64 magnitude;
    F64 magnitude2;
    frame = clientmem::pushframe(176);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(value4, 4);
    arg1 = load<U32>(value5, 8);
    value3 = load<U32>(value4, 0);
    switch (load<U32>(value5, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value6 = load<U64>(arg1, 0);
    arg1 = U32(value6);
    value4 = U32((value6 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(arg1, 381126u, 7u)) goto done7;
    decimal1 = load<F64>(arg2, 0);
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412((value3 + 8u), arg1, word2);
    goto done2;
done13:;
    if (comparebytes(arg1, 370112u, 5u)) goto done7;
    arg1 = frame + 32u;
    localization637(arg1, 128u, load<F64>(arg2, 0));
    word2 = textlength(arg1);
    word0 = indirect412((value3 + 8u), arg1, word2);
    goto done2;
done12:;
    if (!comparebytes(arg1, 401286u, 4u)) {
        value7 = load<F64>(arg2, 0) * 100.0;
        if (!U32(value7 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        arg1 = strings568(value7);
        word2 = textlength(arg1);
        word0 = indirect412((value3 + 8u), arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 16, value7);
        arg1 = frame + 32u;
        word0 = recordwriters440(arg1, 128u, 393302u, (frame + 16u));
        word2 = textlength(arg1);
        word0 = indirect412((value3 + 8u), arg1, word2);
        goto done2;
    }
    if (!(comparebytes(arg1, 415698u, 4u))) {
        word3 = load<F64>(arg2, 0) == 1.0;
        word0 = indirect412((value3 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(arg1, 370608u, 9u)) goto done7;
        word0 = value3 + 8u;
        value7 = load<F64>(arg2, 0);
        magnitude = __builtin_fabs(value7);
        if (magnitude < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value7);
            goto done18;
        }
        wide1 = 9223372036854775808ull;
    done18:;
        value6 = srem<S64>(wide1, 10ull);
        wide1 = value6;
        value6 = S64(value6) >> (S64(63ull) & 63);
        indirect559(word0, ((wide1 ^ value6) - value6));
        goto done2;
    done10:;
        if (comparebytes(arg1, 370618u, 17u)) goto done7;
        word0 = value3 + 8u;
        value7 = load<F64>(arg2, 0);
        magnitude2 = __builtin_fabs(value7);
        if (magnitude2 < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value7);
            goto done20;
        }
        wide1 = 9223372036854775808ull;
    done20:;
        word1 = S32((U32(srem<S64>(wide1, 100ull)) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(arg1, 395209u, 4u)) goto done7;
    localization567((frame + 32u), load<F64>(arg2, 0), 4601969ull);
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value3 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(arg1, 395236u, 11u)) goto done7;
    localization577((frame + 32u), load<F64>(arg2, 0), 4601969ull);
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value3 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 32u), arg1, (arg1 + value4), (frame + 172u));
    arg1 = load<U32>(frame, 36);
    if (arg1 == 68u) goto done3;
    if (arg1 == 28u) goto done3;
    arg1 = load<U32>(frame, 172);
    store<F64>(frame, 8, load<F64>(arg2, 0));
    store<U32>(frame, 0, arg1);
    arg1 = frame + 32u;
    word0 = recordwriters440(arg1, 32u, 393311u, frame);
    arg2 = 0u;
    arg1 = textlength(arg1);
    if (!arg1) goto done22;
    do {
        value4 = arg1 - 1u;
        value5 = load<U8>((value4 + (frame + 32u)), 0u);
        if (!(value5 == 48u)) goto branch24;
        arg1 = value4;
    } while (arg1);
    goto done22;
branch24:;
    arg2 = U32(arg1 - U32(value5 == 46u));
done22:;
    word0 = indirect412((value3 + 8u), (frame + 32u), arg2);
    goto done3;
done5:;
    value6 = load<U64>(arg1, 0);
    value4 = U32(value6);
    switch (((U32((value6 >> (32ull & 63)))) - 4u)) {
        case 0: goto done26;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done25;
        default: goto done3;
    }
done26:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = load<F64>(arg2, 0);
    localization567((frame + 32u), decimal1, load<U64>(arg1, 8));
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value3 + 8u), word1, word2);
    goto done2;
done25:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = load<F64>(arg2, 0);
    localization577((frame + 32u), decimal1, load<U64>(arg1, 8));
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value3 + 8u), word1, word2);
    goto done2;
done4:;
    indirect968((value3 + 8u), load<F64>(arg2, 0));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 176);
}

// 原函式 5047
void strings5047(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3, word5;
    U64 value7 = 0, wide1;
    F32 value8 = 0;
    F32 magnitude;
    F32 magnitude2;
    F64 value9 = 0, decimal1;
    frame = clientmem::pushframe(176);
    value3 = load<U32>(arg1, 0);
    value5 = load<U32>(value3, 4);
    arg1 = load<U32>(value5, 8);
    value4 = load<U32>(value3, 0);
    switch (load<U32>(value5, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value7 = load<U64>(arg1, 0);
    arg1 = U32(value7);
    value3 = U32((value7 >> (32ull & 63)));
    switch ((value3 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(arg1, 381126u, 7u)) goto done7;
    decimal1 = F64(load<F32>(arg2, 0));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412((value4 + 8u), arg1, word2);
    goto done2;
done13:;
    if (comparebytes(arg1, 370112u, 5u)) goto done7;
    arg1 = frame + 32u;
    localization637(arg1, 128u, F64(load<F32>(arg2, 0)));
    word2 = textlength(arg1);
    word0 = indirect412((value4 + 8u), arg1, word2);
    goto done2;
done12:;
    if (!comparebytes(arg1, 401286u, 4u)) {
        value9 = F64(load<F32>(arg2, 0)) * 100.0;
        if (!U32(value9 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        arg1 = strings568(value9);
        word2 = textlength(arg1);
        word0 = indirect412((value4 + 8u), arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 16, value9);
        arg1 = frame + 32u;
        word0 = recordwriters440(arg1, 128u, 393302u, (frame + 16u));
        word2 = textlength(arg1);
        word0 = indirect412((value4 + 8u), arg1, word2);
        goto done2;
    }
    if (!(comparebytes(arg1, 415698u, 4u))) {
        word3 = load<F32>(arg2, 0) == 1.0f;
        word0 = indirect412((value4 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(arg1, 370608u, 9u)) goto done7;
        word0 = value4 + 8u;
        value8 = load<F32>(arg2, 0);
        magnitude = __builtin_fabsf(value8);
        if (magnitude < 9.223372e+18f) {
            wide1 = __builtin_wasm_trunc_s_i64_f32(value8);
            goto done18;
        }
        wide1 = 9223372036854775808ull;
    done18:;
        value7 = srem<S64>(wide1, 10ull);
        wide1 = value7;
        value7 = S64(value7) >> (S64(63ull) & 63);
        indirect559(word0, ((wide1 ^ value7) - value7));
        goto done2;
    done10:;
        if (comparebytes(arg1, 370618u, 17u)) goto done7;
        word0 = value4 + 8u;
        value8 = load<F32>(arg2, 0);
        magnitude2 = __builtin_fabsf(value8);
        if (magnitude2 < 9.223372e+18f) {
            wide1 = __builtin_wasm_trunc_s_i64_f32(value8);
            goto done20;
        }
        wide1 = 9223372036854775808ull;
    done20:;
        word1 = S32((U32(srem<S64>(wide1, 100ull)) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(arg1, 395209u, 4u)) goto done7;
    localization567((frame + 32u), F64(load<F32>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value4 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(arg1, 395236u, 11u)) goto done7;
    localization577((frame + 32u), F64(load<F32>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value4 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 32u), arg1, (arg1 + value3), (frame + 172u));
    arg1 = load<U32>(frame, 36);
    if (arg1 == 68u) goto done3;
    if (arg1 == 28u) goto done3;
    value8 = load<F32>(arg2, 0);
    store<U32>(frame, 0, load<U32>(frame, 172));
    store<F64>(frame, 8, F64(value8));
    arg1 = frame + 32u;
    word0 = recordwriters440(arg1, 32u, 393311u, frame);
    arg2 = 0u;
    arg1 = textlength(arg1);
    if (!arg1) goto done22;
    do {
        value3 = arg1 - 1u;
        value5 = load<U8>((value3 + (frame + 32u)), 0u);
        if (!(value5 == 48u)) goto branch24;
        arg1 = value3;
    } while (arg1);
    goto done22;
branch24:;
    arg2 = U32(arg1 - U32(value5 == 46u));
done22:;
    word0 = indirect412((value4 + 8u), (frame + 32u), arg2);
    goto done3;
done5:;
    value7 = load<U64>(arg1, 0);
    value3 = U32(value7);
    switch (((U32((value7 >> (32ull & 63)))) - 4u)) {
        case 0: goto done26;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done25;
        default: goto done3;
    }
done26:;
    if (comparebytes(value3, 395209u, 4u)) goto done3;
    decimal1 = F64(load<F32>(arg2, 0));
    localization567((frame + 32u), decimal1, load<U64>(arg1, 8));
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value4 + 8u), word1, word2);
    goto done2;
done25:;
    if (comparebytes(value3, 395236u, 11u)) goto done3;
    decimal1 = F64(load<F32>(arg2, 0));
    localization577((frame + 32u), decimal1, load<U64>(arg1, 8));
    word1 = load<U32>(frame, 32);
    word2 = load<U32>(frame, 36);
    word0 = indirect412((value4 + 8u), word1, word2);
    goto done2;
done4:;
    value8 = load<F32>(arg2, 0);
    arg2 = clientmem::pushframe(32);
    arg1 = value4 + 8u;
    value5 = recordwriters728((arg2 + 24u), arg1);
    if (!load<U8>(value5, 0)) goto done27;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value3 = load<U32>(word1, 28);
    store<U32>(arg2, 16, value3);
    store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
    word0 = load<U32>(arg2, 16);
    value4 = values812(word0);
    value3 = load<U32>(arg2, 16);
    value6 = load<U32>(value3, 4) - 1u;
    store<U32>(value3, 4, value6);
    if (value6 == 4294967295u) {
        word0 = value3;
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(arg2, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value3 = arg1 + load<U32>(word1, 0);
    value6 = indirect811(value3);
    word1 = load<U32>(arg2, 8);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 32);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, F64)>(word5)(value4, word1, value3, value6, F64(value8))) goto done27;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done27:;
    indirect726(value5);
    clientmem::popframe(arg2, 32);
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 176);
}

// 原函式 5068
void strings5068(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0, wide1;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(load<U64>(arg2, 0));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(load<U64>(arg2, 0)));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(load<U64>(arg2, 0)) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = load<U64>(arg2, 0) == 1ull;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        wide1 = load<U64>(arg2, 0);
        value5 = srem<S64>(wide1, 10ull);
        wide1 = value5;
        value5 = S64(value5) >> (S64(63ull) & 63);
        indirect559((arg1 + 8u), ((wide1 ^ value5) - value5));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word0 = arg1 + 8u;
        wide1 = load<U64>(arg2, 0);
        word1 = S32((U32(srem<S64>(wide1, 100ull)) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(load<U64>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(load<U64>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    indirect2276((arg1 + 8u), load<U64>(arg2, 0));
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(load<U64>(arg2, 0));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(load<U64>(arg2, 0));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect2276((arg1 + 8u), load<U64>(arg2, 0));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5079
void strings5079(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(load<U32>(arg2, 0));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(load<U32>(arg2, 0)));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(load<U32>(arg2, 0)) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = load<U32>(arg2, 0) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word1 = load<U32>(arg2, 0);
        indirect559((arg1 + 8u), U64(urem(word1, 10u)));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word1 = load<U32>(arg2, 0);
        word1 = urem(word1, 100u);
        indirect559((arg1 + 8u), U64(udiv(word1, 10u)));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(load<U32>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(load<U32>(arg2, 0)), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    word1 = load<U32>(arg2, 0);
    word0 = indirect764((arg1 + 8u), word1);
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(load<U32>(arg2, 0));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(load<U32>(arg2, 0));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    word1 = load<U32>(arg2, 0);
    word0 = indirect764((arg1 + 8u), word1);
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5090
void strings5090(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(U32(load<U16>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(U32(load<U16>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(U32(load<U16>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = U32(load<U16>(arg2, 0)) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word1 = load<U16>(arg2, 0);
        indirect559((arg1 + 8u), U64(urem(word1, 10u)));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word1 = load<U16>(arg2, 0);
        word1 = urem(word1, 100u);
        indirect559((arg1 + 8u), U64(udiv(word1, 10u)));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(U32(load<U16>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(U32(load<U16>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    word1 = load<U16>(arg2, 0);
    word0 = indirect764((arg1 + 8u), word1);
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(U32(load<U16>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(U32(load<U16>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    word1 = load<U16>(arg2, 0);
    word0 = indirect764((arg1 + 8u), word1);
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5101
void strings5101(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(U32(load<U8>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(U32(load<U8>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(U32(load<U8>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = U32(load<U8>(arg2, 0)) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word1 = load<U8>(arg2, 0);
        indirect559((arg1 + 8u), U64(urem(word1, 10u)));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word1 = load<U8>(arg2, 0);
        word1 = urem(word1, 100u);
        indirect559((arg1 + 8u), U64(udiv(word1, 10u)));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(U32(load<U8>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(U32(load<U8>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    store<U8>(frame, 16, U32(load<U8>(arg2, 0)));
    word0 = indirect412((arg1 + 8u), (frame + 16u), 1u);
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(U32(load<U8>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(U32(load<U8>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect1063((arg1 + 8u), U32(load<U8>(arg2, 0)));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5112
void strings5112(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0, wide1;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(S64(load<U64>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(S64(load<U64>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(S64(load<U64>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = load<U64>(arg2, 0) == 1ull;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        wide1 = load<U64>(arg2, 0);
        value5 = srem<S64>(wide1, 10ull);
        wide1 = value5;
        value5 = S64(value5) >> (S64(63ull) & 63);
        indirect559((arg1 + 8u), ((wide1 ^ value5) - value5));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word0 = arg1 + 8u;
        wide1 = load<U64>(arg2, 0);
        word1 = S32((U32(srem<S64>(wide1, 100ull)) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(S64(load<U64>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(S64(load<U64>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    indirect559((arg1 + 8u), load<U64>(arg2, 0));
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(S64(load<U64>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(S64(load<U64>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect559((arg1 + 8u), load<U64>(arg2, 0));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5122
void strings5122(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(S32(load<U32>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(S32(load<U32>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(S32(load<U32>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = load<U32>(arg2, 0) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<U32>(arg2, 0);
        arg1 = srem<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32(arg1) >> (31 & 31);
        indirect559(word0, (U64(((word1 ^ arg1) - arg1))));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<U32>(arg2, 0);
        word1 = S32((srem<S32>(word1, 100u) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(S32(load<U32>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(S32(load<U32>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    indirect1063((arg1 + 8u), load<U32>(arg2, 0));
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(S32(load<U32>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(S32(load<U32>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect1063((arg1 + 8u), load<U32>(arg2, 0));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5138
void strings5138(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(S32(load<S16>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(S32(load<S16>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(S32(load<S16>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = U32(load<U16>(arg2, 0)) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<S16>(arg2, 0);
        arg1 = srem<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 16)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 65535ull));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<S16>(arg2, 0);
        word1 = S32((srem<S32>(word1, 100u) << 24)) >> (24 & 31);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(S32(load<S16>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(S32(load<S16>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    indirect2279((arg1 + 8u), U32(load<S16>(arg2, 0)));
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(S32(load<S16>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(S32(load<S16>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect2279((arg1 + 8u), U32(load<S16>(arg2, 0)));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5146
void strings5146(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    U64 value5 = 0;
    F64 value6 = 0, decimal1;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    decimal1 = F64(S32(load<S8>(arg2, 0)));
    arg1 = strings568(decimal1);
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    localization637(value3, 128u, F64(S32(load<S8>(arg2, 0))));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        value6 = F64(S32(load<S8>(arg2, 0))) * 100.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = U32(load<U8>(arg2, 0)) == 1u;
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<S8>(arg2, 0);
        arg1 = srem<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        word0 = arg1 + 8u;
        word1 = load<S8>(arg2, 0);
        word1 = srem<S32>(word1, 100u);
        arg1 = sdiv<S32>(word1, 10u);
        word1 = arg1;
        arg1 = S32((arg1 << 24)) >> (31 & 31);
        indirect559(word0, ((U64(((word1 ^ arg1) - arg1))) & 255ull));
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    localization567((frame + 16u), F64(S32(load<S8>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    localization577((frame + 16u), F64(S32(load<S8>(arg2, 0))), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    store<U8>(frame, 16, U32(load<U8>(arg2, 0)));
    word0 = indirect412((arg1 + 8u), (frame + 16u), 1u);
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    decimal1 = F64(S32(load<S8>(arg2, 0)));
    localization567((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    decimal1 = F64(S32(load<S8>(arg2, 0)));
    localization577((frame + 16u), decimal1, load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect1063((arg1 + 8u), U32(load<S8>(arg2, 0)));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5194
void strings5194(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3, word4;
    U64 value5 = 0;
    F64 value6 = 0;
    frame = clientmem::pushframe(160);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    value3 = load<U32>(value4, 8);
    arg1 = load<U32>(arg1, 0);
    switch (load<U32>(value4, 0)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done3;
    }
done6:;
    value5 = load<U64>(value3, 0);
    value3 = U32(value5);
    value4 = U32((value5 >> (32ull & 63)));
    switch ((value4 - 4u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done7;
        case 3: goto done14;
        case 4: goto done7;
        case 5: goto done11;
        case 6: goto done7;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done10;
        default: goto done7;
    }
done14:;
    if (comparebytes(value3, 381126u, 7u)) goto done7;
    word0 = arg1 + 8u;
    word3 = load<U8>(arg2, 0);
    arg1 = strings568((word3 ? 1.0 : 0.0));
    word2 = textlength(arg1);
    word0 = indirect412(word0, arg1, word2);
    goto done2;
done13:;
    if (comparebytes(value3, 370112u, 5u)) goto done7;
    value3 = frame + 16u;
    word4 = load<U8>(arg2, 0);
    localization637(value3, 128u, (word4 ? 1.0 : 0.0));
    word2 = textlength(value3);
    word0 = indirect412((arg1 + 8u), value3, word2);
    goto done2;
done12:;
    if (!comparebytes(value3, 401286u, 4u)) {
        word2 = load<U8>(arg2, 0);
        value6 = word2 ? 100.0 : 0.0;
        if (!U32(value6 < 1000.0)) {
            word0 = load<U8>(5774226u, 0);
            if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done16;
        }
        word0 = arg1 + 8u;
        arg1 = strings568(value6);
        word2 = textlength(arg1);
        word0 = indirect412(word0, arg1, word2);
        goto done2;
    done16:;
        store<F64>(frame, 0, value6);
        arg2 = frame + 16u;
        word0 = recordwriters440(arg2, 128u, 393302u, frame);
        word2 = textlength(arg2);
        word0 = indirect412((arg1 + 8u), arg2, word2);
        goto done2;
    }
    if (!(comparebytes(value3, 415698u, 4u))) {
        word3 = load<U8>(arg2, 0);
        word0 = indirect412((arg1 + 8u), (word3 ? 423031u : 416152u), 1u);
        goto done2;
    done11:;
        if (comparebytes(value3, 370608u, 9u)) goto done7;
        indirect559((arg1 + 8u), U64(load<U8>(arg2, 0)));
        goto done2;
    done10:;
        if (comparebytes(value3, 370618u, 17u)) goto done7;
        indirect559((arg1 + 8u), 0ull);
        goto done2;
    }
    if (comparebytes(value3, 395209u, 4u)) goto done7;
    word3 = load<U8>(arg2, 0);
    localization567((frame + 16u), (word3 ? 1.0 : 0.0), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done8:;
    if (comparebytes(value3, 395236u, 11u)) goto done7;
    word3 = load<U8>(arg2, 0);
    localization577((frame + 16u), (word3 ? 1.0 : 0.0), 4601969ull);
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done7:;
    recordwriters596((frame + 16u), value3, (value3 + value4), (frame + 156u));
    value3 = load<U32>(frame, 20);
    if (value3 == 68u) goto done3;
    if (value3 == 28u) goto done3;
    indirect2289((arg1 + 8u), U32(load<U8>(arg2, 0)));
    goto done3;
done5:;
    value5 = load<U64>(value3, 0);
    value4 = U32(value5);
    switch (((U32((value5 >> (32ull & 63)))) - 4u)) {
        case 0: goto done19;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done18;
        default: goto done3;
    }
done19:;
    if (comparebytes(value4, 395209u, 4u)) goto done3;
    word3 = load<U8>(arg2, 0);
    localization567((frame + 16u), (word3 ? 1.0 : 0.0), load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done18:;
    if (comparebytes(value4, 395236u, 11u)) goto done3;
    word3 = load<U8>(arg2, 0);
    localization577((frame + 16u), (word3 ? 1.0 : 0.0), load<U64>(value3, 8));
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 20);
    word0 = indirect412((arg1 + 8u), word1, word2);
    goto done2;
done4:;
    indirect2289((arg1 + 8u), U32(load<U8>(arg2, 0)));
    goto done2;
done3:;
    recordwriters381(374984u, 0u);
done2:;
    clientmem::popframe(frame, 160);
}

// 原函式 5457
void strings5457(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    frame = clientmem::pushframe(32);
    word0 = 0u;
    arg3 = load<U8>(arg3, 0);
    if (!arg3) goto done2;
    initpetals();
    word0 = 0u;
    if (arg3 > 118u) goto done2;
    initpetals();
    word0 = (arg3 * 40u) + 5716256u;
done2:;
    arg2 = word0;
    store<U32>(frame, 0, 3u);
    arg3 = newblock(12u);
    store<U8>(arg3, 2, 0u);
    store<U16>(arg3, 0, 25200u);
    store<U8>(arg3, 11, 2u);
    store<U32>(frame, 8, arg3);
    if (arg2) {
        word0 = load<U32>(arg2, 0);
        goto done3;
    }
    word0 = 395079u;
done3:;
    value5 = word0;
    value4 = textlength(word0);
    store<U32>(frame, 16, 3u);
    arg2 = newblock(12u);
    if (value4 < 4294967280u) {
        value6 = frame + 16u;
        if (value4 >= 11u) {
            value7 = (value4 + 16u) & 4294967280u;
            arg3 = newblock(value7);
            store<U32>(arg2, 8, (value7 | 2147483648u));
            store<U32>(arg2, 0, arg3);
            store<U32>(arg2, 4, value4);
            goto done6;
        }
        store<U8>(arg2, 11, value4);
        arg3 = arg2;
        if (value4) {
        done6:;
            word0 = copymemory(arg3, value5, value4);
        }
        store<U8>((arg3 + value4), 0u, 0u);
        store<U32>(frame, 24, arg2);
        browserhooks984(arg1, (U64(frame) | 8589934592ull));
        word0 = owners420(value6);
        word0 = owners420(frame);
        clientmem::popframe(frame, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5458
void strings5458(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 allocatedblock;
    frame = clientmem::pushframe(48);
    arg2 = 0u;
    value5 = load<U16>(arg3, 0);
    arg3 = value5 & 255u;
    if (!arg3) goto done2;
    initpetals();
    if (arg3 > 118u) goto done2;
    arg2 = (arg3 * 40u) + 5716256u;
    initpetals();
done2:;
    store<U32>(frame, 0, 3u);
    arg3 = newblock(12u);
    store<U16>(arg3, 0, 112u);
    store<U8>(arg3, 11, 1u);
    store<U32>(frame, 8, arg3);
    if (arg2) {
        word0 = load<U32>(arg2, 0);
        goto done3;
    }
    word0 = 395079u;
done3:;
    value6 = word0;
    value4 = textlength(word0);
    store<U32>(frame, 16, 3u);
    arg3 = newblock(12u);
    if (value4 < 4294967280u) {
        value5 = value5 >> 8;
        if (value4 >= 11u) {
            value7 = (value4 + 16u) & 4294967280u;
            arg2 = newblock(value7);
            store<U32>(arg3, 8, (value7 | 2147483648u));
            store<U32>(arg3, 0, arg2);
            store<U32>(arg3, 4, value4);
            goto done6;
        }
        store<U8>(arg3, 11, value4);
        arg2 = arg3;
        if (value4) {
        done6:;
            word0 = copymemory(arg2, value6, value4);
        }
        value6 = frame + 16u;
        store<U8>((arg2 + value4), 0u, 0u);
        store<U32>(frame, 24, arg3);
        if (value5 > 9u) {
            arg3 = 1u;
            word0 = 418247u;
            goto done8;
        }
        arg2 = value5 << 2;
        arg3 = load<U32>((arg2 + 4559492u), 0u);
        word0 = load<U32>((arg2 + 4559452u), 0u);
    done8:;
        arg2 = word0;
        store<U32>(frame, 32, 3u);
        allocatedblock = newblock(12u);
        store<U8>(allocatedblock, 11, arg3);
        arg2 = copymemory(allocatedblock, arg2, arg3);
        store<U8>((arg2 + arg3), 0u, 0u);
        store<U32>(frame, 40, arg2);
        browserhooks984(arg1, (U64(frame) | 12884901888ull));
        word0 = owners420((frame + 32u));
        word0 = owners420(value6);
        word0 = owners420(frame);
        clientmem::popframe(frame, 48);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

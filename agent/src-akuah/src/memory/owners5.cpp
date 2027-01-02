#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2347
void owners2347(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    F64 value15 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(input, 0)) goto done2;
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    value2 = U32(load<U8>(5650720u, 0));
    value3 = load<U8>(5650632u, 0);
    if (value3) goto done4;
    if (load<U8>(4655652u, 0)) goto done4;
    if (value2 == 1u) goto done4;
    if (!(U32(load<U8>(4655592u, 0)) & 1u)) goto done2;
done4:;
    store<U8>(input, 0, 1u);
    if (value2 == 1u) {
        localization1233(input);
        goto done2;
    }
    if (value3) {
        value2 = value3 ? 5650520u : 0u;
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 16, 0ull);
        store<U64>(frame, 24, 0ull);
        store<U32>(frame, 32, 0u);
        store<U64>(frame, 0, 0ull);
        store<U64>(frame, 40, 0ull);
        if (S32(load<S8>(5650531u, 0)) >= 0) {
            store<U32>(frame, 8, load<U32>(value2, 8));
            store<U64>(frame, 0, load<U64>(value2, 0));
            value12 = frame + 23u;
            value6 = frame + 12u;
            if (S32(load<S8>(5650543u, 0)) >= 0) goto done11;
            goto done8;
        }
        word1 = load<U32>(value2, 0);
        word2 = load<U32>(5650524u, 0);
        value2 = assigninlinetext(frame, word1, word2);
        value12 = value2 + 23u;
        value6 = value2 + 12u;
        value4 = load<U8>(5650543u, 0);
        value3 = U32(S32((value4 << 24)) >> (24 & 31));
        if (!(S32(load<S8>(value2, 23)) < 0)) {
            if (S32(value3) < 0) goto done8;
        done11:;
            store<U32>(value6, 8, load<U32>(5650540u, 0));
            store<U64>(value6, 0, load<U64>(5650532u, 0));
            goto done7;
        }
        word1 = load<U32>(5650532u, 0);
        value2 = S32(value3) < 0;
        word2 = load<U32>(5650536u, 0);
        value6 = assignheaptext(value6, (value2 ? word1 : 5650532u), (value2 ? word2 : value4));
        goto done7;
    }
    input = load<U32>((input - 24900u), 0u);
    value2 = newblock(28u);
    store<U32>(value2, 12, 0u);
    store<U32>(value2, 0, 4429636u);
    store<U64>(value2, 4, 0ull);
    value3 = allocblock(64u);
    store<U32>(value2, 24, value3);
    store<U32>(value2, 20, 64u);
    store<U8>(value3, 0, 27u);
    store<U32>(value2, 16, 1u);
    value6 = load<U32>(input, 1420);
    store<U32>(input, 1420, (value6 + 1u));
    value3 = load<U32>(input, 1408);
    value4 = value3 + 1u;
    word0 = value4;
    if (word0 > (load<U32>((input + 1412u), 0u))) {
        owners545((input + 1408u), value4);
    }
    value3 = (load<U32>((input + 1416u), 0u)) + (value3 << 4);
    store<U32>(value3, 4, (value2 + 12u));
    store<U32>(value3, 0, value6);
    store<U8>(value3, 12, 1u);
    store<U32>(value3, 8, value2);
    store<U32>(input, 1408, value4);
    goto done6;
done8:;
    word1 = load<U32>(5650532u, 0);
    word2 = load<U32>(5650536u, 0);
    value6 = assigninlinetext(value6, word1, word2);
done7:;
    value4 = load<U8>(5650555u, 0);
    value3 = U32(S32((value4 << 24)) >> (24 & 31));
    value2 = frame + 24u;
    if (S32(load<S8>(frame, 35)) >= 0) {
        if (S32(value3) >= 0) {
            store<U32>(value2, 8, load<U32>(5650552u, 0));
            store<U64>(value2, 0, load<U64>(5650544u, 0));
            goto done14;
        }
        word1 = load<U32>(5650544u, 0);
        word2 = load<U32>(5650548u, 0);
        word0 = assigninlinetext(value2, word1, word2);
        goto done14;
    }
    word1 = load<U32>(5650544u, 0);
    value3 = S32(value3) < 0;
    word2 = load<U32>(5650548u, 0);
    word0 = assignheaptext(value2, (value3 ? word1 : 5650544u), (value3 ? word2 : value4));
done14:;
    store<F64>(frame, 40, load<F64>(5650568u, 0));
    value4 = load<U32>((input - 24900u), 0u);
    value3 = newblock(28u);
    store<U32>(value3, 12, 0u);
    store<U32>(value3, 0, 4429636u);
    store<U64>(value3, 4, 0ull);
    input = allocblock(64u);
    store<U32>(value3, 24, input);
    store<U32>(value3, 20, 64u);
    store<U8>(input, 0, 92u);
    store<U32>(value3, 16, 1u);
    value8 = value3 + 12u;
    word1 = load<U32>(frame, 0);
    input = load<U8>(frame, 11);
    value5 = S32(S8(input)) < 0;
    word2 = load<U32>(frame, 4);
    owners544(value8, (value5 ? word1 : frame), (value5 ? word2 : input));
    word1 = load<U32>(value6, 0);
    input = load<U8>(value12, 0);
    value5 = S32(S8(input)) < 0;
    word2 = load<U32>(frame, 16);
    owners544(value8, (value5 ? word1 : value6), (value5 ? word2 : input));
    word1 = load<U32>(frame, 24);
    word2 = value2;
    input = load<U8>(frame, 35);
    value2 = S32(S8(input)) < 0;
    word1 = value2 ? word1 : word2;
    word2 = load<U32>(frame, 28);
    owners544(value8, word1, (value2 ? word2 : input));
    if (load<U32>(value3, 12)) {
        store<U32>(value8, 0, 0u);
    }
    value15 = load<F64>(frame, 40);
    input = load<U32>(value3, 20);
    word0 = input;
    value5 = load<U32>(value3, 16);
    value7 = value5 + 8u;
    word1 = value7;
    if (word0 >= word1) {
        input = load<U32>(value3, 24);
        goto done18;
    }
    input = input ? (input << 1) : 64u;
    do {
        value2 = input;
        input = value2 << 1;
    } while (value2 < value7);
    value9 = load<U32>(value3, 24);
    input = allocblock(value2);
    value10 = copymemory(input, value9, value5);
    freeblock(value9);
    store<U32>(value3, 24, value10);
    store<U32>(value3, 20, value2);
done18:;
    store<F64>((input + value5), 0u, value15);
    store<U32>(value3, 16, value7);
    value11 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value11 + 1u));
    input = load<U32>((value4 + 1412u), 0u);
    word0 = input;
    value14 = load<U32>(value4, 1408);
    value9 = value14 + 1u;
    word1 = value9;
    if (word0 < word1) {
        input = input ? (input << 1) : 4u;
        do {
            value2 = input;
            input = value2 << 1;
        } while (value2 < value9);
        value10 = load<U32>((value4 + 1416u), 0u);
        value13 = allocblock((value2 << 4));
        if (load<U32>(value4, 1408)) {
            input = 0u;
            do {
                value5 = input << 4;
                value7 = value13 + value5;
                value5 = value5 + value10;
                store<U32>(value7, 0, load<U32>(value5, 0));
                store<U32>(value7, 4, load<U32>(value5, 4));
                store<U32>(value7, 8, load<U32>(value5, 8));
                store<U64>(value5, 4, 0ull);
                store<U8>(value7, 12, U32(load<U8>(value5, 12)));
                indirect534(value5);
                ++input;
                word0 = input;
            } while (word0 < load<U32>(value4, 1408));
        }
        freeblock(value10);
        store<U32>(value4, 1416, value13);
        store<U32>(value4, 1412, value2);
    }
    input = (load<U32>((value4 + 1416u), 0u)) + (value14 << 4);
    store<U32>(input, 4, value8);
    store<U32>(input, 0, value11);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value3);
    store<U32>(value4, 1408, value9);
    textview{frame, 24}.release();
    if (S32(load<S8>(value12, 0)) < 0) {
        freeblock(load<U32>(value6, 0));
    }
    textview{frame}.release();
done6:;
    if (!load<U8>(4655652u, 0)) goto done2;
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    value5 = load<U32>(5441732u, 0);
    value8 = load<U32>(4655640u, 0);
    value12 = load<U32>(4655644u, 0);
    value2 = U32(load<U8>(4655651u, 0));
    value7 = load<U32>(4655628u, 0);
    value9 = load<U32>(4655632u, 0);
    value3 = U32(load<U8>(4655639u, 0));
    value10 = load<U32>(4655616u, 0);
    value13 = load<U32>(4655620u, 0);
    value4 = U32(load<U8>(4655627u, 0));
    value11 = load<U32>(4655604u, 0);
    value14 = load<U32>(4655608u, 0);
    value6 = U32(load<U8>(4655615u, 0));
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    input = frame + 24u;
    store<U64>(input, 0, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    word1 = value11;
    value11 = S32(S8(value6)) < 0;
    assigntextbytes(frame, (value11 ? word1 : 4655604u), (value11 ? value14 : value6));
    value11 = frame + 12u;
    value6 = S32(S8(value4)) < 0;
    assigntextbytes(value11, (value6 ? value10 : 4655616u), (value6 ? value13 : value4));
    value10 = frame + 36u;
    value4 = S32(S8(value3)) < 0;
    assigntextbytes(value10, (value4 ? value7 : 4655628u), (value4 ? value9 : value3));
    value3 = S32(S8(value2)) < 0;
    assigntextbytes(input, (value3 ? value8 : 4655640u), (value3 ? value12 : value2));
    value3 = load<U32>(value5, 0);
    value4 = newblock(28u);
    store<U32>(value4, 12, 0u);
    store<U32>(value4, 0, 4429636u);
    store<U64>(value4, 4, 0ull);
    value2 = allocblock(64u);
    store<U32>(value4, 24, value2);
    store<U32>(value4, 20, 64u);
    store<U8>(value2, 0, 24u);
    store<U32>(value4, 16, 1u);
    value6 = value4 + 12u;
    word1 = load<U32>(frame, 0);
    value2 = load<U8>(frame, 11);
    value5 = S32(S8(value2)) < 0;
    word2 = load<U32>(frame, 4);
    owners544(value6, (value5 ? word1 : frame), (value5 ? word2 : value2));
    word1 = load<U32>(frame, 12);
    value2 = load<U8>(frame, 23);
    value5 = S32(S8(value2)) < 0;
    word2 = load<U32>(frame, 16);
    owners544(value6, (value5 ? word1 : value11), (value5 ? word2 : value2));
    word1 = load<U32>(input, 0);
    word2 = input;
    input = load<U8>(frame, 35);
    value2 = S32(S8(input)) < 0;
    word1 = value2 ? word1 : word2;
    word2 = load<U32>(frame, 28);
    owners544(value6, word1, (value2 ? word2 : input));
    word1 = load<U32>(frame, 36);
    input = load<U8>(frame, 47);
    value2 = S32(S8(input)) < 0;
    word2 = load<U32>(frame, 40);
    owners544(value6, (value2 ? word1 : value10), (value2 ? word2 : input));
    value10 = load<U32>(value3, 1420);
    store<U32>(value3, 1420, (value10 + 1u));
    input = load<U32>((value3 + 1412u), 0u);
    word0 = input;
    value13 = load<U32>(value3, 1408);
    value12 = value13 + 1u;
    word1 = value12;
    if (word0 < word1) {
        input = input ? (input << 1) : 4u;
        do {
            value2 = input;
            input = value2 << 1;
        } while (value2 < value12);
        value7 = load<U32>((value3 + 1416u), 0u);
        value9 = allocblock((value2 << 4));
        value11 = load<U32>(value3, 1408);
        if (value11) {
            input = 0u;
            do {
                value5 = input << 4;
                value8 = value9 + value5;
                value5 = value5 + value7;
                store<U32>(value8, 0, load<U32>(value5, 0));
                store<U32>(value8, 4, load<U32>(value5, 4));
                store<U32>(value8, 8, load<U32>(value5, 8));
                store<U64>(value5, 4, 0ull);
                store<U8>(value8, 12, U32(load<U8>(value5, 12)));
                ++input;
                word0 = input;
            } while (word0 != value11);
        }
        freeblock(value7);
        store<U32>(value3, 1416, value9);
        store<U32>(value3, 1412, value2);
    }
    input = (load<U32>((value3 + 1416u), 0u)) + (value13 << 4);
    store<U32>(input, 4, value6);
    store<U32>(input, 0, value10);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value4);
    store<U32>(value3, 1408, value12);
    textview{frame, 36}.release();
    textview{frame, 24}.release();
    textview{frame, 12}.release();
    textview{frame}.release();
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 2354
void owners2354(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    F32 value9 = 0, value10 = 0;
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 20, 1056964608ull);
    store<U32>(arg1, 16, 0u);
    store<U64>(arg1, 8, 0ull);
    store<F64>(arg1, 32, clockms());
    value7 = (arg2 >> 1) + 2u;
    do {
        value9 = owners425(0.20000000298023224f, 0.800000011920929f);
        value10 = F32(((F64((F32(value2) * 0.699999988079071f))) + 0.6));
        arg2 = load<U32>(arg1, 8);
        word0 = arg2;
        value4 = load<U32>(arg1, 4);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            arg2 = load<U32>(arg1, 12);
            goto done3;
        }
        arg2 = arg2 ? (arg2 << 1) : 8u;
        do {
            value3 = arg2;
            arg2 = value3 << 1;
        } while (value3 < value5);
        value6 = load<U32>(arg1, 12);
        arg2 = allocblock((value3 << 3));
        copydest = copymemory(arg2, value6, (value4 << 3));
        freeblock(value6);
        store<U32>(arg1, 12, copydest);
        store<U32>(arg1, 8, value3);
    done3:;
        arg2 = arg2 + (value4 << 3);
        store<F32>(arg2, 4, value9);
        store<F32>(arg2, 0, value10);
        store<U32>(arg1, 4, value5);
        arg2 = U32(value2 == value7);
        ++value2;
    } while (!arg2);
}

// 原函式 2355
void owners2355(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, frame = 0;
    U32 value13 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(input, 0);
    value2 = load<U32>(value7, 0);
    if (!(load<U32>(5471208u, 0) != value7)) goto branch9;
    value1 = load<U8>(value7, 4);
    word0 = value1;
    if (!word0) goto done10;
    value5 = load<U32>(((value1 << 2) + value2), 252u);
    value3 = load<U8>(value5, 6);
    if (value3 > 30u) goto done10;
    value4 = load<U32>(input, 4);
    word0 = value4;
    value4 = ((31u - value3) & 255u) >> (U32(S32(value4) < 31) & 31);
    value4 = U32(value4 > 1u) ? value4 : 1u;
    if (U32(S32(word0) < S32(value4)) & U32((value3 + value4) > 30u)) goto done10;
    value9 = (value5 + 8u) + (value3 << 3);
    value2 = load<U32>(value5, 0);
    value1 = load<U8>(value5, 4);
    store<U64>(value9, 0, (load<U64>((value2 + (value1 << 3)), 8u)));
    value3 = value7 + 8u;
    value6 = value4 - 1u;
    value8 = value3 + (value6 << 3);
    if (value6) {
        value11 = (value4 + 536870910u) & 536870911u;
        value2 = value9 + 8u;
        value10 = value6 & 7u;
        if (!value10) {
            value1 = value3;
            goto done12;
        }
        value9 = 0u;
        value1 = value3;
        do {
            store<U64>(value2, 0, load<U64>(value1, 0));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            ++value9;
            word0 = value9;
        } while (word0 != value10);
    done12:;
        if (value11 >= 7u) {
            do {
                store<U64>(value2, 0, load<U64>(value1, 0));
                store<U64>(value2, 8, load<U64>(value1, 8));
                store<U64>(value2, 16, load<U64>(value1, 16));
                store<U64>(value2, 24, load<U64>(value1, 24));
                store<U64>(value2, 32, load<U64>(value1, 32));
                store<U64>(value2, 40, load<U64>(value1, 40));
                store<U64>(value2, 48, load<U64>(value1, 48));
                store<U64>(value2, 56, load<U64>(value1, 56));
                value2 = value2 + 64u;
                value1 = value1 + 64u;
                word0 = value1;
            } while (word0 != value8);
        }
        value2 = load<U32>(value5, 0);
        word0 = load<U8>(value5, 4);
        goto done11;
    }
    word0 = value1;
done11:;
    value1 = (word0 << 3) + value2;
    store<U16>(value1, 8, U32(load<U16>(value8, 0)));
    store<U32>(value1, 12, load<U32>(value8, 4));
    value1 = load<U8>(value7, 6);
    word1 = value1;
    if (value4 != word1) {
        value1 = value3 + (value1 << 3);
        value2 = value3 + (value4 << 3);
        do {
            store<U16>(value3, 0, U32(load<U16>(value2, 0)));
            store<U32>(value3, 4, load<U32>(value2, 4));
            value3 = value3 + 8u;
            value2 = value2 + 8u;
            word0 = value2;
        } while (word0 != value1);
    }
    if (load<U8>(value5, 7)) goto done4;
    value3 = value5 + 256u;
    value1 = value7 + 256u;
    if (!value6) {
        value2 = 0u;
        goto done6;
    }
    value8 = value4 & 1u;
    value9 = value4 & 254u;
    value2 = 0u;
    do {
        value11 = value2 | 1u;
        value10 = value11 + U32(load<U8>(value5, 6));
        value6 = load<U32>((value1 + (value2 << 2)), 0u);
        store<U32>((value3 + (value10 << 2)), 0u, value6);
        store<U32>(value6, 0, value5);
        store<U8>(value6, 4, value10);
        value2 = value2 + 2u;
        value10 = value2 + U32(load<U8>(value5, 6));
        value6 = load<U32>((value1 + (value11 << 2)), 0u);
        store<U32>((value3 + (value10 << 2)), 0u, value6);
        store<U32>(value6, 0, value5);
        store<U8>(value6, 4, value10);
    } while (value2 != value9);
    goto done7;
done10:;
    value3 = load<U8>(value2, 6);
    if (value1 >= value3) goto done21;
    value5 = load<U32>(((value1 << 2) + value2), 260u);
    value4 = load<U8>(value5, 6);
    if (value4 > 30u) goto done21;
    value6 = load<U32>(input, 4);
    word0 = value6;
    value11 = ((31u - value4) & 255u) >> (U32(S32(value6) > 0) & 31);
    value6 = U32(value11 > 1u) ? value11 : 1u;
    if (U32(S32(word0) > S32((U32(load<U8>(value7, 6)) - value6))) & U32((value4 + value6) > 30u)) goto done21;
    if (value4 >= value6) {
        value3 = value5 + 8u;
        value2 = value3 + (value4 << 3);
        value4 = value3 + ((value4 - value6) << 3);
        value9 = (value6 - 1u) & 536870911u;
        value10 = value6 & 7u;
        if (!value10) {
            value1 = value4;
            goto done24;
        }
        value1 = value4;
        do {
            store<U64>(value2, 0, load<U64>(value1, 0));
            value2 = value2 + 8u;
            value1 = value1 + 8u;
            ++value8;
            word0 = value8;
        } while (word0 != value10);
    done24:;
        if (value9 >= 7u) {
            value4 = value4 + (value6 << 3);
            do {
                store<U64>(value2, 0, load<U64>(value1, 0));
                store<U64>(value2, 8, load<U64>(value1, 8));
                store<U64>(value2, 16, load<U64>(value1, 16));
                store<U64>(value2, 24, load<U64>(value1, 24));
                store<U64>(value2, 32, load<U64>(value1, 32));
                store<U64>(value2, 40, load<U64>(value1, 40));
                store<U64>(value2, 48, load<U64>(value1, 48));
                store<U64>(value2, 56, load<U64>(value1, 56));
                value2 = value2 + 64u;
                value1 = value1 + 64u;
                word0 = value1;
            } while (word0 != value4);
        }
        value1 = load<U8>(value5, 6);
        word0 = value1;
        if (word0 <= value6) goto done29;
        value4 = value1 + (value6 ^ 4294967295u);
        if (S32(value4) < 0) goto done29;
        value2 = value3 + (value4 << 3);
        value1 = ((value1 << 3) + value3) - 8u;
        do {
            store<U16>(value1, 0, U32(load<U16>(value2, 0)));
            store<U32>(value1, 4, load<U32>(value2, 4));
            value1 = value1 - 8u;
            value2 = value2 - 8u;
            word0 = value2;
        } while (word0 >= value3);
    done29:;
        value1 = value6 - 1u;
        value4 = value3 + (value1 << 3);
        word1 = load<U32>(value7, 0);
        value2 = word1 + (U32(load<U8>(value7, 4)) << 3);
        store<U16>(value4, 0, U32(load<U16>(value2, 8)));
        store<U32>(value4, 4, load<U32>(value2, 12));
        if (!value1) goto done22;
        value4 = value7 + 8u;
        value8 = load<U8>(value7, 6);
        value2 = value4 + ((value8 - value1) << 3);
        value9 = value1 & 3u;
        if (value9) {
            value1 = 0u;
            do {
                store<U16>(value3, 0, U32(load<U16>(value2, 0)));
                store<U32>(value3, 4, load<U32>(value2, 4));
                value3 = value3 + 8u;
                value2 = value2 + 8u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value6 + 536870910u) & 536870911u) < 3u) goto done22;
        value1 = value4 + (value8 << 3);
        do {
            store<U16>(value3, 0, U32(load<U16>(value2, 0)));
            store<U32>(value3, 4, load<U32>(value2, 4));
            store<U16>(value3, 8, U32(load<U16>(value2, 8)));
            store<U32>(value3, 12, load<U32>(value2, 12));
            store<U16>(value3, 16, U32(load<U16>(value2, 16)));
            store<U32>(value3, 20, load<U32>(value2, 20));
            store<U16>(value3, 24, U32(load<U16>(value2, 24)));
            store<U32>(value3, 28, load<U32>(value2, 28));
            value3 = value3 + 32u;
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value1);
        goto done22;
    }
    value3 = value5 + 8u;
    if (!value4) goto done34;
    value9 = (value4 - 1u) & 536870911u;
    value2 = value3 + (value6 << 3);
    value10 = value4 & 7u;
    if (!value10) {
        value1 = value3;
        goto done35;
    }
    value1 = value3;
    do {
        store<U64>(value2, 0, load<U64>(value1, 0));
        value2 = value2 + 8u;
        value1 = value1 + 8u;
        ++value8;
        word0 = value8;
    } while (word0 != value10);
done35:;
    if (value9 < 7u) goto done34;
    value4 = value3 + (value4 << 3);
    do {
        store<U64>(value2, 0, load<U64>(value1, 0));
        store<U64>(value2, 8, load<U64>(value1, 8));
        store<U64>(value2, 16, load<U64>(value1, 16));
        store<U64>(value2, 24, load<U64>(value1, 24));
        store<U64>(value2, 32, load<U64>(value1, 32));
        store<U64>(value2, 40, load<U64>(value1, 40));
        store<U64>(value2, 48, load<U64>(value1, 48));
        store<U64>(value2, 56, load<U64>(value1, 56));
        value2 = value2 + 64u;
        value1 = value1 + 64u;
        word0 = value1;
    } while (word0 != value4);
done34:;
    value13 = value6 - 1u;
    word1 = load<U32>(value7, 0);
    word1 = word1 + (U32(load<U8>(value7, 4)) << 3);
    store<U64>((value3 + (value13 << 3)), 0u, load<U64>(word1, 8));
    value4 = value7 + 8u;
    value8 = load<U8>(value7, 6);
    value10 = load<U8>(value5, 6);
    value9 = (value10 ^ 4294967295u) + value6;
    value2 = value8 - value9;
    if (value9) {
        value2 = value4 + (value2 << 3);
        value8 = value2 + (value9 << 3);
        value1 = value3 + (value10 << 3);
        do {
            store<U64>(value1, 0, load<U64>(value2, 0));
            value1 = value1 + 8u;
            value2 = value2 + 8u;
            word0 = value2;
        } while (word0 != value8);
        value8 = load<U8>(value7, 6);
        value2 = value8 - value9;
    }
    if (!value10) goto done22;
    value1 = value4 + (value2 << 3);
    value2 = value4 + ((value8 - value13) << 3);
    do {
        store<U16>(value3, 0, U32(load<U16>(value2, 0)));
        store<U32>(value3, 4, load<U32>(value2, 4));
        value3 = value3 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value1);
done22:;
    word0 = load<U32>(value7, 0);
    value1 = word0 + (U32(load<U8>(value7, 4)) << 3);
    value3 = value7 + ((U32(load<U8>(value7, 6)) - value6) << 3);
    store<U16>(value1, 8, U32(load<U16>(value3, 8)));
    store<U32>(value1, 12, load<U32>(value3, 12));
    if (load<U8>(value7, 7)) goto done42;
    value4 = value5 + 256u;
    value3 = load<U8>(value5, 6);
    if (value3 & 1u) {
        word0 = value3;
        goto done43;
    }
    value2 = value3 + value6;
    value1 = load<U32>((value4 + (value3 << 2)), 0u);
    store<U32>((value4 + (value2 << 2)), 0u, value1);
    store<U32>(value1, 0, value5);
    store<U8>(value1, 4, value2);
    word0 = value3 - 1u;
done43:;
    value1 = word0;
    if (value3) {
        do {
            value2 = value1 + value6;
            value3 = load<U32>((value4 + (value1 << 2)), 0u);
            store<U32>((value4 + (value2 << 2)), 0u, value3);
            store<U32>(value3, 0, value5);
            store<U8>(value3, 4, value2);
            value3 = value1 - 1u;
            value8 = value3 + value6;
            value2 = load<U32>((value4 + (value3 << 2)), 0u);
            store<U32>((value4 + (value8 << 2)), 0u, value2);
            store<U32>(value2, 0, value5);
            store<U8>(value2, 4, value8);
            value1 = value1 - 2u;
        } while (value3);
    }
    value1 = 1u;
    value3 = value7 + 256u;
    if (value11 >= 2u) {
        value9 = value6 & 254u;
        value2 = 0u;
        do {
            value11 = value1 - 1u;
            value10 = value1 - value6;
            word1 = value3 + ((value10 + U32(load<U8>(value7, 6))) << 2);
            value8 = load<U32>(word1, 0);
            store<U32>((value4 + (value11 << 2)), 0u, value8);
            store<U32>(value8, 0, value5);
            store<U8>(value8, 4, value11);
            word1 = ((value10 + U32(load<U8>(value7, 6))) << 2) + value3;
            value8 = load<U32>(word1, 4);
            store<U32>((value4 + (value1 << 2)), 0u, value8);
            store<U32>(value8, 0, value5);
            store<U8>(value8, 4, value1);
            value1 = value1 + 2u;
            value2 = value2 + 2u;
            word0 = value2;
        } while (word0 != value9);
    }
    if (!(value6 & 1u)) goto done42;
    value2 = value1 - 1u;
    word1 = value3 + ((U32(load<U8>(value7, 6)) + (value1 - value6)) << 2);
    value1 = load<U32>(word1, 0);
    store<U32>((value4 + (value2 << 2)), 0u, value1);
    store<U32>(value1, 0, value5);
    store<U8>(value1, 4, value2);
done42:;
    store<U8>(value7, 6, (U32(load<U8>(value7, 6)) - value6));
    store<U8>(value5, 6, (U32(load<U8>(value5, 6)) + value6));
    value1 = load<U32>(input, 4);
    word0 = value1;
    word1 = load<U32>(input, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = value1 + (value3 ^ 4294967295u);
    goto done3;
done21:;
    if (value3 != 31u) goto done8;
    store<U32>(frame, 12, value1);
    store<U32>(frame, 8, value2);
    owners2355((frame + 8u));
    goto done8;
branch9:;
    value1 = newblock(384u);
    store<U32>(value1, 256, value7);
    store<U32>(value1, 4, 0u);
    store<U32>(value1, 0, value2);
    store<U32>(value7, 0, value1);
    store<U8>(value7, 4, 0u);
    store<U32>(5471208u, 0, value1);
    value2 = value1;
done8:;
    value1 = load<U32>(input, 0);
    word0 = value1;
    if (load<U8>(word0, 7)) {
        value5 = newblock(256u);
        store<U32>(value5, 4, 520093696u);
        store<U32>(value5, 0, value2);
        recordwriters2324(value1, load<U32>(input, 4), value5);
        word0 = load<U32>(5471212u, 0);
        if (word0 != load<U32>(input, 0)) goto done49;
        store<U32>(5471212u, 0, value5);
        goto done49;
    }
    value5 = newblock(384u);
    store<U32>(value5, 4, 0u);
    store<U32>(value5, 0, value2);
    recordwriters2324(value1, load<U32>(input, 4), value5);
done49:;
    value1 = load<U32>(input, 4);
    word0 = value1;
    word1 = load<U32>(input, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = value1 + (value3 ^ 4294967295u);
    goto done3;
done7:;
    if (value8) {
    done6:;
        value6 = (value2 + U32(load<U8>(value5, 6))) + 1u;
        word0 = value3 + (value6 << 2);
        value3 = load<U32>((value1 + (value2 << 2)), 0u);
        store<U32>(word0, 0, value3);
        store<U32>(value3, 0, value5);
        store<U8>(value3, 4, value6);
    }
    if (U32(load<U8>(value7, 6)) < value4) goto done4;
    value2 = 0u;
    do {
        value3 = load<U32>((value1 + ((value2 + value4) << 2)), 0u);
        store<U32>((value1 + (value2 << 2)), 0u, value3);
        store<U32>(value3, 0, value7);
        store<U8>(value3, 4, value2);
        value3 = U32(S32(value2) < S32((U32(load<U8>(value7, 6)) - value4)));
        ++value2;
    } while (value3);
done4:;
    store<U8>(value5, 6, (U32(load<U8>(value5, 6)) + value4));
    store<U8>(value7, 6, (U32(load<U8>(value7, 6)) - value4));
    value1 = load<U32>(input, 4) - value4;
    store<U32>(input, 4, value1);
    if (S32(value1) >= 0) goto done2;
    word0 = (value1 + U32(load<U8>(value5, 6))) + 1u;
done3:;
    value2 = word0;
    store<U32>(input, 0, value5);
    store<U32>(input, 4, value2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2357
void owners2357(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0;
    value4 = load<U32>(arg1, 4);
    word0 = value4;
    value7 = load<U32>(arg1, 0);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value6 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value4 ? (value4 << 1) : 1u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value8);
    value9 = load<U32>(arg1, 8);
    value6 = allocblock((value4 * 440u));
    if (value7) {
        do {
            value3 = value10 * 440u;
            value2 = value9 + value3;
            value11 = load<U64>(value2, 0);
            value3 = value3 + value6;
            store<U64>(value3, 268, 274877906944ull);
            value5 = value3 + 264u;
            store<U32>(value5, 0, (value3 + 8u));
            store<U64>(value3, 0, value11);
            word0 = browserhooks502(value5, (value2 + 264u));
            store<U64>(value3, 312, 274877906944ull);
            value5 = value3 + 308u;
            store<U32>(value5, 0, (value3 + 276u));
            word0 = browserhooks501(value5, (value2 + 308u));
            store<U64>(value3, 388, 137438953472ull);
            value5 = value3 + 384u;
            store<U32>(value5, 0, (value3 + 320u));
            word0 = browserhooks500(value5, (value2 + 384u));
            store<U32>(value3, 411, load<U32>(value2, 411));
            store<U64>(value3, 404, load<U64>(value2, 404));
            store<U64>(value3, 396, load<U64>(value2, 396));
            store<U8>(value3, 424, 0u);
            store<U8>(value3, 416, 0u);
            if (load<U8>(value2, 424)) {
                value5 = load<U32>(value2, 416);
                store<U32>(value2, 416, 0u);
                store<U32>(value3, 416, value5);
                store<U16>(value3, 420, U32(load<U16>(value2, 420)));
                store<U8>(value3, 424, 1u);
            }
            store<U8>(value3, 432, 0u);
            store<U8>(value3, 428, 0u);
            if (load<U8>(value2, 432)) {
                store<U32>(value3, 428, load<U32>(value2, 428));
                store<U32>(value2, 428, 4294967295u);
                store<U8>(value3, 432, 1u);
            }
            if (!load<U8>(value2, 424)) goto done9;
            value3 = load<U32>(value2, 416);
            if (!value3) goto done9;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done9;
            indirect371((value3 + 4u));
            freeblock(value3);
        done9:;
            if (!(U32(load<U8>(value2, 392)) & 1u)) goto done10;
            value3 = load<U32>(value2, 384);
            if (!value3) goto done10;
            freeblock(value3);
        done10:;
            if (!(U32(load<U8>(value2, 316)) & 1u)) goto done11;
            value3 = load<U32>(value2, 308);
            if (!value3) goto done11;
            freeblock(value3);
        done11:;
            if (!(U32(load<U8>(value2, 272)) & 1u)) goto done12;
            value2 = load<U32>(value2, 264);
            if (!value2) goto done12;
            freeblock(value2);
        done12:;
            ++value10;
            word0 = value10;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value9);
    store<U32>(arg1, 8, value6);
    store<U32>(arg1, 4, value4);
done2:;
    value4 = value6 + (value7 * 440u);
    store<U64>(value4, 0, load<U64>(arg2, 0));
    store<U64>(value4, 268, 274877906944ull);
    value2 = value4 + 264u;
    store<U32>(value2, 0, (value4 + 8u));
    word0 = browserhooks502(value2, (arg2 + 264u));
    store<U64>(value4, 312, 274877906944ull);
    value2 = value4 + 308u;
    store<U32>(value2, 0, (value4 + 276u));
    word0 = browserhooks501(value2, (arg2 + 308u));
    store<U64>(value4, 388, 137438953472ull);
    value2 = value4 + 384u;
    store<U32>(value2, 0, (value4 + 320u));
    word0 = browserhooks500(value2, (arg2 + 384u));
    store<U32>(value4, 411, load<U32>(arg2, 411));
    store<U64>(value4, 404, load<U64>(arg2, 404));
    store<U64>(value4, 396, load<U64>(arg2, 396));
    store<U8>(value4, 424, 0u);
    store<U8>(value4, 416, 0u);
    if (load<U8>(arg2, 424)) {
        value2 = load<U32>(arg2, 416);
        store<U32>(arg2, 416, 0u);
        store<U32>(value4, 416, value2);
        store<U16>(value4, 420, U32(load<U16>(arg2, 420)));
        store<U8>(value4, 424, 1u);
    }
    store<U8>(value4, 432, 0u);
    store<U8>(value4, 428, 0u);
    if (load<U8>(arg2, 432)) {
        store<U32>(value4, 428, load<U32>(arg2, 428));
        store<U32>(arg2, 428, 4294967295u);
        store<U8>(value4, 432, 1u);
    }
    store<U32>(arg1, 0, value8);
}

// 原函式 2367
void owners2367(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    value1 = load<U32>(input, 4);
    word0 = value1;
    value4 = load<U32>(input, 0);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(input, 8);
        goto done2;
    }
    value1 = value1 ? (value1 << 1) : 5u;
    do {
        value5 = value1;
        value1 = value5 << 1;
    } while (value5 < value7);
    value8 = load<U32>(input, 8);
    value3 = allocblock((value5 * 12u));
    if (value4) {
        do {
            value2 = value6 * 12u;
            value1 = value3 + value2;
            store<U32>(value1, 8, value1);
            value2 = value2 + value8;
            value9 = load<U32>(value2, 4);
            store<U32>(value1, 0, load<U32>(value2, 0));
            value10 = value1 + 8u;
            if (value2 == value9) {
                store<U32>(value1, 4, value1);
                goto done7;
            }
            store<U32>(value1, 4, value9);
            store<U32>(value1, 8, load<U32>(value2, 8));
            store<U32>(load<U32>(value2, 4), 8u, value1);
            value10 = load<U32>(value2, 8) + 4u;
        done7:;
            store<U32>(value10, 0, value1);
            store<U32>(value2, 0, 0u);
            store<U32>(value2, 8, value2);
            store<U32>(value2, 4, value2);
            ++value6;
            word0 = value6;
        } while (word0 != value4);
    }
    freeblock(value8);
    store<U32>(input, 8, value3);
    store<U32>(input, 4, value5);
done2:;
    value1 = value3 + (value4 * 12u);
    store<U32>(value1, 0, 0u);
    store<U32>(value1, 8, value1);
    store<U32>(value1, 4, value1);
    store<U32>(input, 0, value7);
}

// 原函式 2377
void owners2377(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        owners978((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners978(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners978(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners978(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value3 = load<U32>(arg2, 20);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value6 = load<U32>(arg2, 20);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest);
        store<U32>(arg2, 16, value2);
    done3:;
        store<U32>((value3 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 2378
void owners2378(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        owners979((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners979(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners979(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners979(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value3 = load<U32>(arg2, 20);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value6 = load<U32>(arg2, 20);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest);
        store<U32>(arg2, 16, value2);
    done3:;
        store<U32>((value3 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 2379
void owners2379(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        owners980((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners980(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners980(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners980(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value3 = load<U32>(arg2, 20);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value6 = load<U32>(arg2, 20);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest);
        store<U32>(arg2, 16, value2);
    done3:;
        store<U32>((value3 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 2380
void owners2380(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        owners981((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners981(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners981(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners981(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value3 = load<U32>(arg2, 20);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value6 = load<U32>(arg2, 20);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest);
        store<U32>(arg2, 16, value2);
    done3:;
        store<U32>((value3 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 2381
void owners2381(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        owners982((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners982(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners982(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners982(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value3 = load<U32>(arg2, 20);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value6 = load<U32>(arg2, 20);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest);
        store<U32>(arg2, 16, value2);
    done3:;
        store<U32>((value3 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 2382
void owners2382(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U64 value12 = 0, wide0;
    value6 = load<U32>(5319104u, 0);
    value8 = load<U32>(5319096u, 0);
    value7 = load<U32>(5319092u, 0);
    value3 = (input + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (input * 28u)));
    store<U32>(5319092u, 0, allocatedblock);
    value9 = allocatedblock + value3;
    store<U32>(5319096u, 0, value9);
    value2 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value2 + input), 0u, 255u);
    store<U32>(5319104u, 0, input);
    store<U32>(5319108u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(5319100u, 0)));
    if (value6) {
        value10 = (input & 7u) + 1u;
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value4 = value8 + (value3 * 28u);
                value1 = load<U32>(value4, 0);
                value12 = (U64(((value1 & 32767u) ^ (value1 >> 15)))) * 3432918353ull;
                value11 = U32(((value12 >> (32ull & 63)) ^ value12));
                value1 = (value11 >> 7) & input;
                value12 = load<U64>((value2 + value1), 0u);
                value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value12) {
                    value5 = 0u;
                    do {
                        value5 = value5 + 8u;
                        value1 = (value5 + value1) & input;
                        value12 = load<U64>((value2 + value1), 0u);
                        value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value12;
                    } while (!wide0);
                }
                value1 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value1) & input;
                value5 = value11 & 127u;
                store<U8>((value2 + value1), 0u, value5);
                store<U8>((value2 + (value10 + ((value1 - 8u) & input))), 0u, value5);
                value1 = value9 + (value1 * 28u);
                store<U32>(value1, 24, load<U32>(value4, 24));
                store<U64>(value1, 16, load<U64>(value4, 16));
                store<U64>(value1, 8, load<U64>(value4, 8));
                store<U64>(value1, 0, load<U64>(value4, 0));
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2383
void owners2383(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word5;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    value6 = load<U32>(arg1, 12);
    value9 = load<U32>(arg1, 4);
    value7 = load<U32>(arg1, 0);
    value3 = (arg2 + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (arg2 * 68u)));
    store<U32>(arg1, 0, allocatedblock);
    store<U32>(arg1, 4, (allocatedblock + value3));
    store<U8>(((fillmemory(allocatedblock, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (value6) {
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value4 = load<U32>(arg1, 0);
                value2 = value9 + (value3 * 68u);
                arg2 = load<U8>(value2, 0);
                word1 = __builtin_rotateleft32(((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u), 13u);
                arg2 = load<U8>(value2, 1);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                arg2 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                word1 = __builtin_rotateleft32(((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u), 13u);
                word2 = load<U8>(value2, 4);
                word3 = load<U8>(value2, 5);
                word5 = load<U8>(value2, 20);
                arg2 = recordreaders686(word2, word3, (value2 + 6u), word5);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                arg2 = load<U32>(value2, 32);
                word1 = word1 ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                value11 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value10 = U32(((value11 >> (32ull & 63)) ^ value11));
                value5 = load<U32>(arg1, 12);
                arg2 = (value10 >> 7) & value5;
                value11 = load<U64>((value4 + arg2), 0u);
                value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value11) {
                    value8 = 0u;
                    do {
                        value8 = value8 + 8u;
                        arg2 = (value8 + arg2) & value5;
                        value11 = load<U64>((value4 + arg2), 0u);
                        value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value11;
                    } while (!wide0);
                }
                arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value5;
                word0 = value4 + arg2;
                value4 = value10 & 127u;
                store<U8>(word0, 0, value4);
                word0 = load<U32>(arg1, 0);
                value5 = load<U32>(arg1, 12);
                store<U8>((word0 + ((value5 & 7u) + ((arg2 - 8u) & value5))), 1u, value4);
                arg2 = load<U32>(arg1, 4) + (arg2 * 68u);
                store<U64>(arg2, 0, load<U64>(value2, 0));
                value11 = load<U64>(value2, 8);
                value12 = load<U64>(value2, 16);
                value13 = load<U64>(value2, 24);
                value4 = load<U32>(value2, 32);
                store<U64>(arg2, 36, 0ull);
                store<U32>(arg2, 32, value4);
                store<U64>(arg2, 24, value13);
                store<U64>(arg2, 16, value12);
                store<U64>(arg2, 8, value11);
                store<U32>(arg2, 44, 0u);
                store<U32>(arg2, 36, load<U32>(value2, 36));
                store<U32>(arg2, 40, load<U32>(value2, 40));
                store<U32>(arg2, 44, load<U32>(value2, 44));
                store<U32>(value2, 44, 0u);
                store<U64>(value2, 36, 0ull);
                store<U16>((arg2 + 64u), 0u, U32(load<U16>((value2 + 64u), 0u)));
                store<U64>(arg2, 56, load<U64>(value2, 56));
                store<U64>(arg2, 48, load<U64>(value2, 48));
                word0 = browserhooks398((value2 + 36u));
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2393
void owners2393() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 allocatedblock;
    U32 copydest;
    U32 word1;
    store<U32>(6485076u, 0, 0u);
    store<U32>(6485072u, 0, 0u);
    store<U32>(6485080u, 0, 0u);
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value2 = load<U32>(4655524u, 0);
    if (!value2) goto done4;
    value0 = load<U32>(6485072u, 0);
    word1 = value0;
    if (value2 > word1) {
        value4 = load<U32>(6485080u, 0);
        value1 = load<U32>(6485076u, 0);
        do {
            if (value0 >= value1) {
                value3 = value1 ? (value1 << 1) : 64u;
                do {
                    value1 = value3;
                    value3 = value1 << 1;
                } while (value0 >= value1);
                allocatedblock = allocblock(value1);
                copydest = copymemory(allocatedblock, value4, value0);
                freeblock(value4);
                store<U32>(6485080u, 0, copydest);
                store<U32>(6485076u, 0, value1);
                value4 = copydest;
            }
            store<U8>((value0 + value4), 0u, 0u);
            ++value0;
            word0 = value0;
        } while (word0 != value2);
        goto done4;
    }
    if (!(value0 <= value2)) {
    done4:;
        store<U32>(6485072u, 0, value2);
        value0 = value2;
    }
    if (value0) {
        word0 = load<U32>(6485080u, 0);
        word0 = fillmemory(word0, 0u, value0);
    }
}

// 原函式 2397
void rehashwordpairs(U32 base, U32 mask) {
    flatset::rehash<flatset::layout::wordpair>(base, mask);
}

// 原函式 2410
U32 owners2410(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 value9 = 0, value10 = 0, word0, word1;
    U32 copydest2;
    U32 copydest7;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    value6 = load<U32>(arg2, 8);
    do {
        value3 = arg1;
        arg1 = load<U32>(value3, 16);
        word0 = arg1;
        if (word0 == 4294967295u) goto done3;
        real0 = load<F32>(value3, 0);
        value12 = real0 + (load<F32>(value3, 8) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 52);
        if (real0 > (value13 + load<F32>(arg3, 60))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 56);
            if (real0 > (value13 + load<F32>(arg3, 64))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 56);
        if (real0 > (value13 + load<F32>(arg3, 64))) {
            ++arg1;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        arg1 = arg1 + 3u;
    done6:;
        arg1 = value6 + (arg1 * 28u);
        word0 = arg1;
    } while (word0 != value3);
done5:;
    arg1 = load<U32>(arg3, 84);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1564((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done9;
    }
    word1 = value4;
done9:;
    store<U32>(word0, 84, word1);
    value4 = load<U32>(value3, 24);
    word0 = value4;
    if (word0 == 4294967295u) {
        value4 = owners615(arg2);
        store<U32>(value3, 24, value4);
    }
    value7 = load<U32>(arg2, 32);
    value3 = value7 + (value4 * 12u);
    arg1 = load<U32>(value3, 4);
    word0 = arg1;
    value5 = load<U32>(value3, 0);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        store<U32>((load<U32>(value3, 8) + (value5 << 2)), 0u, arg3);
        store<U32>(value3, 0, value6);
        return 0u;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value6);
    value7 = value7 + (value4 * 12u);
    arg1 = load<U32>(value7, 8);
    word0 = allocblock((arg2 << 2));
    value5 = value5 << 2;
    copydest = copymemory(word0, arg1, value5);
    freeblock(arg1);
    store<U32>(value3, 4, arg2);
    store<U32>(value7, 8, copydest);
    store<U32>((copydest + value5), 0u, arg3);
    store<U32>(value3, 0, value6);
    return 0u;
done3:;
    arg1 = load<U32>(arg3, 84);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1564((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done13;
    }
    word1 = value4;
done13:;
    store<U32>(word0, 84, word1);
    value7 = load<U32>(value3, 24);
    word0 = value7;
    if (word0 == 4294967295u) {
        value7 = owners615(arg2);
        store<U32>(value3, 24, value7);
    }
    value9 = load<U32>(arg2, 32);
    value6 = value9 + (value7 * 12u);
    arg1 = load<U32>(value6, 4);
    word0 = arg1;
    value10 = load<U32>(value6, 0);
    value8 = value10 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value6, 8);
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value9 = value9 + (value7 * 12u);
    value7 = load<U32>(value9, 8);
    value4 = allocblock((arg1 << 2));
    copydest2 = copymemory(value4, value7, (value10 << 2));
    freeblock(value7);
    store<U32>(value6, 4, arg1);
    store<U32>(value9, 8, copydest2);
done15:;
    store<U32>((value4 + (value10 << 2)), 0u, arg3);
    store<U32>(value6, 0, value8);
    if (value8 < 5u) goto done2;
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
        if (arg3 > 16u) goto done2;
    }
    value6 = sdiv<S32>((value3 - value4), 28u);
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
                goto done23;
            }
            arg1 = arg1 ? (arg1 << 1) : 2u;
            do {
                value3 = arg1;
                arg1 = value3 << 1;
            } while (arg3 >= value3);
            arg1 = allocblock((value3 * 28u));
            copydest3 = copymemory(arg1, value4, (arg3 * 28u));
            freeblock(value4);
            store<U32>(arg2, 8, copydest3);
            store<U32>(arg2, 4, value3);
        done23:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest4 = copymemory(arg1, value7, (value5 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest4);
                store<U32>(arg2, 4, value4);
                goto done26;
            }
            arg1 = load<U32>(arg2, 8);
        done26:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest5 = copymemory(arg1, value7, (value3 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest5);
                store<U32>(arg2, 4, value4);
                goto done29;
            }
            arg1 = load<U32>(arg2, 8);
        done29:;
            arg1 = arg1 + (value3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value7 = arg3 + 4u;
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
                copydest6 = copymemory(arg1, value3, (value5 * 28u));
                freeblock(value3);
                store<U32>(arg2, 8, copydest6);
                store<U32>(arg2, 4, value4);
                goto done32;
            }
            arg1 = load<U32>(arg2, 8);
        done32:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value7);
            value4 = load<U32>(arg2, 8);
            goto done20;
        }
        store<U32>(arg2, 0, (arg3 + 4u));
        goto done20;
    }
    word0 = (load<U32>(arg2, 20) + (arg1 << 2)) - 4u;
    arg3 = load<U32>(word0, 0);
    store<U32>(arg2, 12, (arg1 - 1u));
done20:;
    value3 = value4 + (value6 * 28u);
    store<U32>(value3, 16, arg3);
    value15 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 4);
    arg1 = value4 + (arg3 * 28u);
    store<U32>(arg1, 24, 4294967295u);
    store<U32>(arg1, 20, value6);
    store<U32>(arg1, 16, 4294967295u);
    store<F32>(arg1, 12, value12);
    store<F32>(arg1, 8, value13);
    store<F32>(arg1, 4, value14);
    store<F32>(arg1, 0, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 52, 4294967295u);
    store<U32>(arg1, 48, value6);
    store<U32>(arg1, 44, 4294967295u);
    store<F32>(arg1, 40, value12);
    store<F32>(arg1, 36, value13);
    store<F32>(arg1, 32, value14);
    value16 = value13 + value15;
    store<F32>(arg1, 28, value16);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 80, 4294967295u);
    store<U32>(arg1, 76, value6);
    store<U32>(arg1, 72, 4294967295u);
    store<F32>(arg1, 68, value12);
    store<F32>((arg1 + 64u), 0u, value13);
    value14 = value12 + value14;
    store<F32>(arg1, 60, value14);
    store<F32>(arg1, 56, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 108, 4294967295u);
    store<U32>(arg1, 104, value6);
    store<U32>(arg1, 100, 4294967295u);
    store<F32>(arg1, 96, value12);
    store<F32>(arg1, 92, value13);
    store<F32>(arg1, 88, value14);
    store<F32>(arg1, 84, value16);
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 != 4294967295u) {
        arg1 = load<U32>(arg2, 32) + (value5 * 12u);
        value7 = load<U32>(arg1, 0);
        store<U64>(arg1, 0, 0ull);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, 0u);
        arg1 = load<U32>(arg2, 40);
        word0 = arg1;
        value8 = load<U32>(arg2, 36);
        value10 = value8 + 1u;
        if (word0 >= value10) {
            arg1 = load<U32>(arg2, 44);
            goto done36;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg3 = arg1;
            arg1 = arg3 << 1;
        } while (arg3 < value10);
        value9 = load<U32>(arg2, 44);
        arg1 = allocblock((arg3 << 2));
        copydest7 = copymemory(arg1, value9, (value8 << 2));
        freeblock(value9);
        store<U32>(arg2, 44, copydest7);
        store<U32>(arg2, 40, arg3);
    done36:;
        store<U32>((arg1 + (value8 << 2)), 0u, value5);
        store<U32>(arg2, 36, value10);
        store<U32>(value3, 24, 4294967295u);
        if (value7) {
            arg1 = value4 + (value7 << 2);
            value6 = value6 * 28u;
            arg3 = value4;
            do {
                value5 = load<U32>(arg3, 0);
                store<U32>(value5, 84, 4294967295u);
                value5 = owners2410(value3, arg2, value5);
                word0 = load<U32>(arg2, 8) + value6;
                value3 = value5 ? word0 : value3;
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg1);
        }
        freeblock(value4);
    }
    value5 = 1u;
done2:;
    return value5;
}

// 原函式 2411
U32 owners2411(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 value9 = 0, value10 = 0, word0, word1;
    U32 copydest2;
    U32 copydest7;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    value6 = load<U32>(arg2, 8);
    do {
        value3 = arg1;
        arg1 = load<U32>(value3, 16);
        word0 = arg1;
        if (word0 == 4294967295u) goto done3;
        real0 = load<F32>(value3, 0);
        value12 = real0 + (load<F32>(value3, 8) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 52);
        if (real0 > (value13 + load<F32>(arg3, 60))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 56);
            if (real0 > (value13 + load<F32>(arg3, 64))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 56);
        if (real0 > (value13 + load<F32>(arg3, 64))) {
            ++arg1;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        arg1 = arg1 + 3u;
    done6:;
        arg1 = value6 + (arg1 * 28u);
        word0 = arg1;
    } while (word0 != value3);
done5:;
    arg1 = load<U32>(arg3, 80);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1565((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done9;
    }
    word1 = value4;
done9:;
    store<U32>(word0, 80, word1);
    value4 = load<U32>(value3, 24);
    word0 = value4;
    if (word0 == 4294967295u) {
        value4 = owners615(arg2);
        store<U32>(value3, 24, value4);
    }
    value7 = load<U32>(arg2, 32);
    value3 = value7 + (value4 * 12u);
    arg1 = load<U32>(value3, 4);
    word0 = arg1;
    value5 = load<U32>(value3, 0);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        store<U32>((load<U32>(value3, 8) + (value5 << 2)), 0u, arg3);
        store<U32>(value3, 0, value6);
        return 0u;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value6);
    value7 = value7 + (value4 * 12u);
    arg1 = load<U32>(value7, 8);
    word0 = allocblock((arg2 << 2));
    value5 = value5 << 2;
    copydest = copymemory(word0, arg1, value5);
    freeblock(arg1);
    store<U32>(value3, 4, arg2);
    store<U32>(value7, 8, copydest);
    store<U32>((copydest + value5), 0u, arg3);
    store<U32>(value3, 0, value6);
    return 0u;
done3:;
    arg1 = load<U32>(arg3, 80);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1565((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done13;
    }
    word1 = value4;
done13:;
    store<U32>(word0, 80, word1);
    value7 = load<U32>(value3, 24);
    word0 = value7;
    if (word0 == 4294967295u) {
        value7 = owners615(arg2);
        store<U32>(value3, 24, value7);
    }
    value9 = load<U32>(arg2, 32);
    value6 = value9 + (value7 * 12u);
    arg1 = load<U32>(value6, 4);
    word0 = arg1;
    value10 = load<U32>(value6, 0);
    value8 = value10 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value6, 8);
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value9 = value9 + (value7 * 12u);
    value7 = load<U32>(value9, 8);
    value4 = allocblock((arg1 << 2));
    copydest2 = copymemory(value4, value7, (value10 << 2));
    freeblock(value7);
    store<U32>(value6, 4, arg1);
    store<U32>(value9, 8, copydest2);
done15:;
    store<U32>((value4 + (value10 << 2)), 0u, arg3);
    store<U32>(value6, 0, value8);
    if (value8 < 5u) goto done2;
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
        if (arg3 > 16u) goto done2;
    }
    value6 = sdiv<S32>((value3 - value4), 28u);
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
                goto done23;
            }
            arg1 = arg1 ? (arg1 << 1) : 2u;
            do {
                value3 = arg1;
                arg1 = value3 << 1;
            } while (arg3 >= value3);
            arg1 = allocblock((value3 * 28u));
            copydest3 = copymemory(arg1, value4, (arg3 * 28u));
            freeblock(value4);
            store<U32>(arg2, 8, copydest3);
            store<U32>(arg2, 4, value3);
        done23:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest4 = copymemory(arg1, value7, (value5 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest4);
                store<U32>(arg2, 4, value4);
                goto done26;
            }
            arg1 = load<U32>(arg2, 8);
        done26:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest5 = copymemory(arg1, value7, (value3 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest5);
                store<U32>(arg2, 4, value4);
                goto done29;
            }
            arg1 = load<U32>(arg2, 8);
        done29:;
            arg1 = arg1 + (value3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value7 = arg3 + 4u;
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
                copydest6 = copymemory(arg1, value3, (value5 * 28u));
                freeblock(value3);
                store<U32>(arg2, 8, copydest6);
                store<U32>(arg2, 4, value4);
                goto done32;
            }
            arg1 = load<U32>(arg2, 8);
        done32:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value7);
            value4 = load<U32>(arg2, 8);
            goto done20;
        }
        store<U32>(arg2, 0, (arg3 + 4u));
        goto done20;
    }
    word0 = (load<U32>(arg2, 20) + (arg1 << 2)) - 4u;
    arg3 = load<U32>(word0, 0);
    store<U32>(arg2, 12, (arg1 - 1u));
done20:;
    value3 = value4 + (value6 * 28u);
    store<U32>(value3, 16, arg3);
    value15 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 4);
    arg1 = value4 + (arg3 * 28u);
    store<U32>(arg1, 24, 4294967295u);
    store<U32>(arg1, 20, value6);
    store<U32>(arg1, 16, 4294967295u);
    store<F32>(arg1, 12, value12);
    store<F32>(arg1, 8, value13);
    store<F32>(arg1, 4, value14);
    store<F32>(arg1, 0, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 52, 4294967295u);
    store<U32>(arg1, 48, value6);
    store<U32>(arg1, 44, 4294967295u);
    store<F32>(arg1, 40, value12);
    store<F32>(arg1, 36, value13);
    store<F32>(arg1, 32, value14);
    value16 = value13 + value15;
    store<F32>(arg1, 28, value16);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 80, 4294967295u);
    store<U32>(arg1, 76, value6);
    store<U32>(arg1, 72, 4294967295u);
    store<F32>(arg1, 68, value12);
    store<F32>((arg1 + 64u), 0u, value13);
    value14 = value12 + value14;
    store<F32>(arg1, 60, value14);
    store<F32>(arg1, 56, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 108, 4294967295u);
    store<U32>(arg1, 104, value6);
    store<U32>(arg1, 100, 4294967295u);
    store<F32>(arg1, 96, value12);
    store<F32>(arg1, 92, value13);
    store<F32>(arg1, 88, value14);
    store<F32>(arg1, 84, value16);
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 != 4294967295u) {
        arg1 = load<U32>(arg2, 32) + (value5 * 12u);
        value7 = load<U32>(arg1, 0);
        store<U64>(arg1, 0, 0ull);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, 0u);
        arg1 = load<U32>(arg2, 40);
        word0 = arg1;
        value8 = load<U32>(arg2, 36);
        value10 = value8 + 1u;
        if (word0 >= value10) {
            arg1 = load<U32>(arg2, 44);
            goto done36;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg3 = arg1;
            arg1 = arg3 << 1;
        } while (arg3 < value10);
        value9 = load<U32>(arg2, 44);
        arg1 = allocblock((arg3 << 2));
        copydest7 = copymemory(arg1, value9, (value8 << 2));
        freeblock(value9);
        store<U32>(arg2, 44, copydest7);
        store<U32>(arg2, 40, arg3);
    done36:;
        store<U32>((arg1 + (value8 << 2)), 0u, value5);
        store<U32>(arg2, 36, value10);
        store<U32>(value3, 24, 4294967295u);
        if (value7) {
            arg1 = value4 + (value7 << 2);
            value6 = value6 * 28u;
            arg3 = value4;
            do {
                value5 = load<U32>(arg3, 0);
                store<U32>(value5, 80, 4294967295u);
                value5 = owners2411(value3, arg2, value5);
                word0 = load<U32>(arg2, 8) + value6;
                value3 = value5 ? word0 : value3;
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg1);
        }
        freeblock(value4);
    }
    value5 = 1u;
done2:;
    return value5;
}

// 原函式 2412
U32 owners2412(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 value9 = 0, value10 = 0, word0, word1;
    U32 copydest2;
    U32 copydest7;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    value6 = load<U32>(arg2, 8);
    do {
        value3 = arg1;
        arg1 = load<U32>(value3, 16);
        word0 = arg1;
        if (word0 == 4294967295u) goto done3;
        real0 = load<F32>(value3, 0);
        value12 = real0 + (load<F32>(value3, 8) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 52);
        if (real0 > (value13 + load<F32>(arg3, 60))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 56);
            if (real0 > (value13 + load<F32>(arg3, 64))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 56);
        if (real0 > (value13 + load<F32>(arg3, 64))) {
            ++arg1;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        arg1 = arg1 + 3u;
    done6:;
        arg1 = value6 + (arg1 * 28u);
        word0 = arg1;
    } while (word0 != value3);
done5:;
    arg1 = load<U32>(arg3, 76);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1566((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done9;
    }
    word1 = value4;
done9:;
    store<U32>(word0, 76, word1);
    value4 = load<U32>(value3, 24);
    word0 = value4;
    if (word0 == 4294967295u) {
        value4 = owners615(arg2);
        store<U32>(value3, 24, value4);
    }
    value7 = load<U32>(arg2, 32);
    value3 = value7 + (value4 * 12u);
    arg1 = load<U32>(value3, 4);
    word0 = arg1;
    value5 = load<U32>(value3, 0);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        store<U32>((load<U32>(value3, 8) + (value5 << 2)), 0u, arg3);
        store<U32>(value3, 0, value6);
        return 0u;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value6);
    value7 = value7 + (value4 * 12u);
    arg1 = load<U32>(value7, 8);
    word0 = allocblock((arg2 << 2));
    value5 = value5 << 2;
    copydest = copymemory(word0, arg1, value5);
    freeblock(arg1);
    store<U32>(value3, 4, arg2);
    store<U32>(value7, 8, copydest);
    store<U32>((copydest + value5), 0u, arg3);
    store<U32>(value3, 0, value6);
    return 0u;
done3:;
    arg1 = load<U32>(arg3, 76);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1566((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done13;
    }
    word1 = value4;
done13:;
    store<U32>(word0, 76, word1);
    value7 = load<U32>(value3, 24);
    word0 = value7;
    if (word0 == 4294967295u) {
        value7 = owners615(arg2);
        store<U32>(value3, 24, value7);
    }
    value9 = load<U32>(arg2, 32);
    value6 = value9 + (value7 * 12u);
    arg1 = load<U32>(value6, 4);
    word0 = arg1;
    value10 = load<U32>(value6, 0);
    value8 = value10 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value6, 8);
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value9 = value9 + (value7 * 12u);
    value7 = load<U32>(value9, 8);
    value4 = allocblock((arg1 << 2));
    copydest2 = copymemory(value4, value7, (value10 << 2));
    freeblock(value7);
    store<U32>(value6, 4, arg1);
    store<U32>(value9, 8, copydest2);
done15:;
    store<U32>((value4 + (value10 << 2)), 0u, arg3);
    store<U32>(value6, 0, value8);
    if (value8 < 5u) goto done2;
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
        if (arg3 > 16u) goto done2;
    }
    value6 = sdiv<S32>((value3 - value4), 28u);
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
                goto done23;
            }
            arg1 = arg1 ? (arg1 << 1) : 2u;
            do {
                value3 = arg1;
                arg1 = value3 << 1;
            } while (arg3 >= value3);
            arg1 = allocblock((value3 * 28u));
            copydest3 = copymemory(arg1, value4, (arg3 * 28u));
            freeblock(value4);
            store<U32>(arg2, 8, copydest3);
            store<U32>(arg2, 4, value3);
        done23:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest4 = copymemory(arg1, value7, (value5 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest4);
                store<U32>(arg2, 4, value4);
                goto done26;
            }
            arg1 = load<U32>(arg2, 8);
        done26:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest5 = copymemory(arg1, value7, (value3 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest5);
                store<U32>(arg2, 4, value4);
                goto done29;
            }
            arg1 = load<U32>(arg2, 8);
        done29:;
            arg1 = arg1 + (value3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value7 = arg3 + 4u;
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
                copydest6 = copymemory(arg1, value3, (value5 * 28u));
                freeblock(value3);
                store<U32>(arg2, 8, copydest6);
                store<U32>(arg2, 4, value4);
                goto done32;
            }
            arg1 = load<U32>(arg2, 8);
        done32:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value7);
            value4 = load<U32>(arg2, 8);
            goto done20;
        }
        store<U32>(arg2, 0, (arg3 + 4u));
        goto done20;
    }
    word0 = (load<U32>(arg2, 20) + (arg1 << 2)) - 4u;
    arg3 = load<U32>(word0, 0);
    store<U32>(arg2, 12, (arg1 - 1u));
done20:;
    value3 = value4 + (value6 * 28u);
    store<U32>(value3, 16, arg3);
    value15 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 4);
    arg1 = value4 + (arg3 * 28u);
    store<U32>(arg1, 24, 4294967295u);
    store<U32>(arg1, 20, value6);
    store<U32>(arg1, 16, 4294967295u);
    store<F32>(arg1, 12, value12);
    store<F32>(arg1, 8, value13);
    store<F32>(arg1, 4, value14);
    store<F32>(arg1, 0, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 52, 4294967295u);
    store<U32>(arg1, 48, value6);
    store<U32>(arg1, 44, 4294967295u);
    store<F32>(arg1, 40, value12);
    store<F32>(arg1, 36, value13);
    store<F32>(arg1, 32, value14);
    value16 = value13 + value15;
    store<F32>(arg1, 28, value16);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 80, 4294967295u);
    store<U32>(arg1, 76, value6);
    store<U32>(arg1, 72, 4294967295u);
    store<F32>(arg1, 68, value12);
    store<F32>((arg1 + 64u), 0u, value13);
    value14 = value12 + value14;
    store<F32>(arg1, 60, value14);
    store<F32>(arg1, 56, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 108, 4294967295u);
    store<U32>(arg1, 104, value6);
    store<U32>(arg1, 100, 4294967295u);
    store<F32>(arg1, 96, value12);
    store<F32>(arg1, 92, value13);
    store<F32>(arg1, 88, value14);
    store<F32>(arg1, 84, value16);
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 != 4294967295u) {
        arg1 = load<U32>(arg2, 32) + (value5 * 12u);
        value7 = load<U32>(arg1, 0);
        store<U64>(arg1, 0, 0ull);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, 0u);
        arg1 = load<U32>(arg2, 40);
        word0 = arg1;
        value8 = load<U32>(arg2, 36);
        value10 = value8 + 1u;
        if (word0 >= value10) {
            arg1 = load<U32>(arg2, 44);
            goto done36;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg3 = arg1;
            arg1 = arg3 << 1;
        } while (arg3 < value10);
        value9 = load<U32>(arg2, 44);
        arg1 = allocblock((arg3 << 2));
        copydest7 = copymemory(arg1, value9, (value8 << 2));
        freeblock(value9);
        store<U32>(arg2, 44, copydest7);
        store<U32>(arg2, 40, arg3);
    done36:;
        store<U32>((arg1 + (value8 << 2)), 0u, value5);
        store<U32>(arg2, 36, value10);
        store<U32>(value3, 24, 4294967295u);
        if (value7) {
            arg1 = value4 + (value7 << 2);
            value6 = value6 * 28u;
            arg3 = value4;
            do {
                value5 = load<U32>(arg3, 0);
                store<U32>(value5, 76, 4294967295u);
                value5 = owners2412(value3, arg2, value5);
                word0 = load<U32>(arg2, 8) + value6;
                value3 = value5 ? word0 : value3;
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg1);
        }
        freeblock(value4);
    }
    value5 = 1u;
done2:;
    return value5;
}

// 原函式 2414
U32 owners2414(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 value9 = 0, value10 = 0, word0, word1;
    U32 copydest2;
    U32 copydest7;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    value6 = load<U32>(arg2, 8);
    do {
        value3 = arg1;
        arg1 = load<U32>(value3, 16);
        word0 = arg1;
        if (word0 == 4294967295u) goto done3;
        real0 = load<F32>(value3, 0);
        value12 = real0 + (load<F32>(value3, 8) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 52);
        if (real0 > (value13 + load<F32>(arg3, 60))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 56);
            if (real0 > (value13 + load<F32>(arg3, 64))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 56);
        if (real0 > (value13 + load<F32>(arg3, 64))) {
            ++arg1;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        arg1 = arg1 + 3u;
    done6:;
        arg1 = value6 + (arg1 * 28u);
        word0 = arg1;
    } while (word0 != value3);
done5:;
    arg1 = load<U32>(arg3, 68);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1567((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done9;
    }
    word1 = value4;
done9:;
    store<U32>(word0, 68, word1);
    value4 = load<U32>(value3, 24);
    word0 = value4;
    if (word0 == 4294967295u) {
        value4 = owners615(arg2);
        store<U32>(value3, 24, value4);
    }
    value7 = load<U32>(arg2, 32);
    value3 = value7 + (value4 * 12u);
    arg1 = load<U32>(value3, 4);
    word0 = arg1;
    value5 = load<U32>(value3, 0);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        store<U32>((load<U32>(value3, 8) + (value5 << 2)), 0u, arg3);
        store<U32>(value3, 0, value6);
        return 0u;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg2 = arg1;
        arg1 = arg2 << 1;
    } while (arg2 < value6);
    value7 = value7 + (value4 * 12u);
    arg1 = load<U32>(value7, 8);
    word0 = allocblock((arg2 << 2));
    value5 = value5 << 2;
    copydest = copymemory(word0, arg1, value5);
    freeblock(arg1);
    store<U32>(value3, 4, arg2);
    store<U32>(value7, 8, copydest);
    store<U32>((copydest + value5), 0u, arg3);
    store<U32>(value3, 0, value6);
    return 0u;
done3:;
    arg1 = load<U32>(arg3, 68);
    word0 = arg1;
    value4 = sdiv<S32>((value3 - value6), 28u);
    if (word0 == value4) goto done2;
    word0 = arg3;
    if (arg1 != 4294967295u) {
        owners1567((value6 + (arg1 * 28u)), arg2, arg3);
        word1 = value3 - load<U32>(arg2, 8);
        word1 = sdiv<S32>(word1, 28u);
        goto done13;
    }
    word1 = value4;
done13:;
    store<U32>(word0, 68, word1);
    value7 = load<U32>(value3, 24);
    word0 = value7;
    if (word0 == 4294967295u) {
        value7 = owners615(arg2);
        store<U32>(value3, 24, value7);
    }
    value9 = load<U32>(arg2, 32);
    value6 = value9 + (value7 * 12u);
    arg1 = load<U32>(value6, 4);
    word0 = arg1;
    value10 = load<U32>(value6, 0);
    value8 = value10 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value6, 8);
        goto done15;
    }
    value4 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value8);
    value9 = value9 + (value7 * 12u);
    value7 = load<U32>(value9, 8);
    value4 = allocblock((arg1 << 2));
    copydest2 = copymemory(value4, value7, (value10 << 2));
    freeblock(value7);
    store<U32>(value6, 4, arg1);
    store<U32>(value9, 8, copydest2);
done15:;
    store<U32>((value4 + (value10 << 2)), 0u, arg3);
    store<U32>(value6, 0, value8);
    if (value8 < 5u) goto done2;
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
        if (arg3 > 16u) goto done2;
    }
    value6 = sdiv<S32>((value3 - value4), 28u);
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
                goto done23;
            }
            arg1 = arg1 ? (arg1 << 1) : 2u;
            do {
                value3 = arg1;
                arg1 = value3 << 1;
            } while (arg3 >= value3);
            arg1 = allocblock((value3 * 28u));
            copydest3 = copymemory(arg1, value4, (arg3 * 28u));
            freeblock(value4);
            store<U32>(arg2, 8, copydest3);
            store<U32>(arg2, 4, value3);
        done23:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest4 = copymemory(arg1, value7, (value5 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest4);
                store<U32>(arg2, 4, value4);
                goto done26;
            }
            arg1 = load<U32>(arg2, 8);
        done26:;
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
                value7 = load<U32>(arg2, 8);
                arg1 = allocblock((value4 * 28u));
                copydest5 = copymemory(arg1, value7, (value3 * 28u));
                freeblock(value7);
                store<U32>(arg2, 8, copydest5);
                store<U32>(arg2, 4, value4);
                goto done29;
            }
            arg1 = load<U32>(arg2, 8);
        done29:;
            arg1 = arg1 + (value3 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value5);
            value7 = arg3 + 4u;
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
                copydest6 = copymemory(arg1, value3, (value5 * 28u));
                freeblock(value3);
                store<U32>(arg2, 8, copydest6);
                store<U32>(arg2, 4, value4);
                goto done32;
            }
            arg1 = load<U32>(arg2, 8);
        done32:;
            arg1 = arg1 + (value5 * 28u);
            store<U64>(arg1, 0, 0ull);
            store<U32>(arg1, 24, 0u);
            store<U64>(arg1, 16, 0ull);
            store<U64>(arg1, 8, 0ull);
            store<U32>(arg2, 0, value7);
            value4 = load<U32>(arg2, 8);
            goto done20;
        }
        store<U32>(arg2, 0, (arg3 + 4u));
        goto done20;
    }
    word0 = (load<U32>(arg2, 20) + (arg1 << 2)) - 4u;
    arg3 = load<U32>(word0, 0);
    store<U32>(arg2, 12, (arg1 - 1u));
done20:;
    value3 = value4 + (value6 * 28u);
    store<U32>(value3, 16, arg3);
    value15 = load<F32>(value3, 0);
    value14 = load<F32>(value3, 4);
    arg1 = value4 + (arg3 * 28u);
    store<U32>(arg1, 24, 4294967295u);
    store<U32>(arg1, 20, value6);
    store<U32>(arg1, 16, 4294967295u);
    store<F32>(arg1, 12, value12);
    store<F32>(arg1, 8, value13);
    store<F32>(arg1, 4, value14);
    store<F32>(arg1, 0, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 52, 4294967295u);
    store<U32>(arg1, 48, value6);
    store<U32>(arg1, 44, 4294967295u);
    store<F32>(arg1, 40, value12);
    store<F32>(arg1, 36, value13);
    store<F32>(arg1, 32, value14);
    value16 = value13 + value15;
    store<F32>(arg1, 28, value16);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 80, 4294967295u);
    store<U32>(arg1, 76, value6);
    store<U32>(arg1, 72, 4294967295u);
    store<F32>(arg1, 68, value12);
    store<F32>((arg1 + 64u), 0u, value13);
    value14 = value12 + value14;
    store<F32>(arg1, 60, value14);
    store<F32>(arg1, 56, value15);
    arg1 = (load<U32>(value3, 16) * 28u) + value4;
    store<U32>(arg1, 108, 4294967295u);
    store<U32>(arg1, 104, value6);
    store<U32>(arg1, 100, 4294967295u);
    store<F32>(arg1, 96, value12);
    store<F32>(arg1, 92, value13);
    store<F32>(arg1, 88, value14);
    store<F32>(arg1, 84, value16);
    value5 = load<U32>(value3, 24);
    word0 = value5;
    if (word0 != 4294967295u) {
        arg1 = load<U32>(arg2, 32) + (value5 * 12u);
        value7 = load<U32>(arg1, 0);
        store<U64>(arg1, 0, 0ull);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, 0u);
        arg1 = load<U32>(arg2, 40);
        word0 = arg1;
        value8 = load<U32>(arg2, 36);
        value10 = value8 + 1u;
        if (word0 >= value10) {
            arg1 = load<U32>(arg2, 44);
            goto done36;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg3 = arg1;
            arg1 = arg3 << 1;
        } while (arg3 < value10);
        value9 = load<U32>(arg2, 44);
        arg1 = allocblock((arg3 << 2));
        copydest7 = copymemory(arg1, value9, (value8 << 2));
        freeblock(value9);
        store<U32>(arg2, 44, copydest7);
        store<U32>(arg2, 40, arg3);
    done36:;
        store<U32>((arg1 + (value8 << 2)), 0u, value5);
        store<U32>(arg2, 36, value10);
        store<U32>(value3, 24, 4294967295u);
        if (value7) {
            arg1 = value4 + (value7 << 2);
            value6 = value6 * 28u;
            arg3 = value4;
            do {
                value5 = load<U32>(arg3, 0);
                store<U32>(value5, 68, 4294967295u);
                value5 = owners2414(value3, arg2, value5);
                word0 = load<U32>(arg2, 8) + value6;
                value3 = value5 ? word0 : value3;
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg1);
        }
        freeblock(value4);
    }
    value5 = 1u;
done2:;
    return value5;
}

// 原函式 2415
void owners2415(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0;
    U32 copydest;
    U32 copydest2;
    frame = clientmem::pushframe(16);
    value1 = U32(load<U8>(6245032u, 0));
    value3 = allocblock(64u);
    freeblock(0u);
    if (value1) {
        store<U8>(value3, 0, 1u);
        value1 = load<U32>(6245028u, 0);
        do {
            value4 = value2;
            value5 = value1 > 127u;
            store<U8>((value4 + (frame + 8u)), 0u, ((value1 & 127u) | (value5 << 7)));
            ++value2;
            value1 = value1 >> 7;
        } while (value5);
        value5 = value4 + 2u;
        if (value4 < 63u) {
            value4 = value3;
            goto done5;
        }
        value1 = 128u;
        do {
            value4 = value1;
            value1 = value4 << 1;
        } while (value4 < value5);
        value4 = allocblock(value4);
        store<U8>(value4, 0, U32(load<U8>(value3, 0)));
        freeblock(value3);
    done5:;
        word0 = copymemory((value4 + 1u), (frame + 8u), value2);
        goto done2;
    }
    store<U8>(value3, 0, 0u);
    value5 = 1u;
    value4 = value3;
done2:;
    value2 = 0u;
    value1 = value5;
    do {
        value3 = value1 > 127u;
        store<U8>(((frame + 8u) + value2), 0u, ((value1 & 127u) | (value3 << 7)));
        ++value2;
        value1 = value1 >> 7;
    } while (value3);
    if (load<U32>(input, 0)) {
        store<U32>(input, 0, 0u);
    }
    value1 = load<U32>(input, 8);
    word0 = value1;
    value7 = load<U32>(input, 4);
    value8 = value7 + value2;
    if (word0 >= value8) {
        value1 = load<U32>(input, 12);
        goto done10;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value8);
    value9 = load<U32>(input, 12);
    value1 = allocblock(value3);
    copydest = copymemory(value1, value9, value7);
    freeblock(value9);
    store<U32>(input, 12, copydest);
    store<U32>(input, 8, value3);
done10:;
    word0 = copymemory((value1 + value7), (frame + 8u), value2);
    store<U32>(input, 4, value8);
    if (load<U32>(input, 0)) {
        store<U32>(input, 0, 0u);
    }
    value2 = load<U32>(input, 8);
    word0 = value2;
    value3 = value5 + value8;
    if (word0 >= value3) {
        value2 = load<U32>(input, 12);
        goto done14;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value3);
    value7 = load<U32>(input, 12);
    value2 = allocblock(value1);
    copydest2 = copymemory(value2, value7, value8);
    freeblock(value7);
    store<U32>(input, 12, copydest2);
    store<U32>(input, 8, value1);
done14:;
    word0 = copymemory((value2 + value8), value4, value5);
    store<U32>(input, 4, value3);
    freeblock(value4);
    clientmem::popframe(frame, 16);
}

// 原函式 2423
void owners2423(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U64 value12 = 0, wide0;
    value5 = load<U32>(6236024u, 0);
    value7 = load<U32>(6236016u, 0);
    value6 = load<U32>(6236012u, 0);
    value3 = (input + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (input << 2)));
    store<U32>(6236012u, 0, allocatedblock);
    value8 = allocatedblock + value3;
    store<U32>(6236016u, 0, value8);
    value2 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value2 + input), 0u, 255u);
    store<U32>(6236024u, 0, input);
    store<U32>(6236028u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(6236020u, 0)));
    if (value5) {
        value9 = (input & 7u) + 1u;
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) {
                value10 = value7 + (value3 << 2);
                value1 = load<U32>(value10, 0) * 1540483477u;
                value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ 1866966612u;
                value1 = ((value1 >> 13) ^ value1) * 1540483477u;
                value12 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
                value11 = U32(((value12 >> (32ull & 63)) ^ value12));
                value1 = (value11 >> 7) & input;
                value12 = load<U64>((value2 + value1), 0u);
                value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value12) {
                    value4 = 0u;
                    do {
                        value4 = value4 + 8u;
                        value1 = (value4 + value1) & input;
                        value12 = load<U64>((value2 + value1), 0u);
                        value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value12;
                    } while (!wide0);
                }
                value1 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value1) & input;
                value4 = value11 & 127u;
                store<U8>((value2 + value1), 0u, value4);
                store<U8>((value2 + (value9 + ((value1 - 8u) & input))), 0u, value4);
                store<U32>((value8 + (value1 << 2)), 0u, load<U32>(value10, 0));
            }
            ++value3;
            word0 = value3;
        } while (word0 != value5);
        freeblock(value6);
    }
}

// 原函式 2434
void owners2434(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2;
    U64 value12 = 0, value13 = 0, wide1;
    frame = clientmem::pushframe(32);
    value5 = browserhooks495((frame + 8u), arg2);
    value3 = load<U32>(arg2, 4);
    value4 = load<U32>(arg2, 0);
    if (S32(load<S8>(value4, 0)) > (-2)) {
        value2 = value4;
        goto done2;
    }
    value2 = value4;
    do {
        value12 = load<U64>(value2, 0);
        wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value3 = value3 + (value7 << 5);
        value2 = value2 + value7;
        word0 = value2;
    } while (S32(load<S8>(word0, 0)) < (-1));
done2:;
    if ((value4 + load<U32>(arg2, 12)) != value2) {
        do {
            buffers2432(frame, arg1, value3);
            word0 = load<U32>(frame, 0);
            word1 = load<U32>(arg1, 0);
            if (word0 == (word1 + load<U32>(arg1, 12))) goto done8;
            word0 = load<U32>(frame, 4) + 16u;
            value8 = value3 + 16u;
            if (!browserhooks1252(word0, value8)) goto done8;
            value7 = value3 + 32u;
            value4 = value2 + 1u;
            if (S32(load<S8>(value2, 1)) <= (-2)) {
                do {
                    value12 = load<U64>(value4, 0);
                    wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value9 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    value7 = value7 + (value9 << 5);
                    value4 = value4 + value9;
                    word0 = value4;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            word0 = owners420(value8);
            textview{value3}.release();
            store<U32>(arg2, 8, (load<U32>(arg2, 8) - 1u));
            value3 = 254u;
            value8 = 0u;
            value9 = load<U32>(arg2, 0);
            value10 = value2 - value9;
            value11 = value10 - 8u;
            word0 = value9 + (value11 & load<U32>(arg2, 12));
            value12 = load<U64>(word0, 0);
            value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
            if (!value12) goto done12;
            value13 = load<U64>(value2, 0);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
            if (!value13) goto done12;
            word2 = U32(U64(__builtin_clzg(value12, 64))) >> 3;
            value8 = (word2 + (U32(U64(__builtin_ctzg(value13, 64))) >> 3)) < 8u;
            value3 = value8 ? 4294967168u : 4294967294u;
        done12:;
            store<U8>((value9 + value10), 0u, value3);
            word0 = load<U32>(arg2, 0);
            value2 = load<U32>(arg2, 12);
            store<U8>((word0 + ((value2 & value11) + (value2 & 7u))), 1u, value3);
            store<U32>(arg2, 20, (load<U32>(arg2, 20) + value8));
            value2 = value4;
            value3 = value7;
            goto done7;
        done8:;
            value3 = value3 + 32u;
            value4 = U32(load<S8>(value2, 1));
            ++value2;
            if (S32(value4) > (-2)) goto done7;
            do {
                value12 = load<U64>(value2, 0);
                wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                value3 = value3 + (value4 << 5);
                value2 = value2 + value4;
                word0 = value2;
            } while (S32(load<S8>(word0, 0)) < (-1));
        done7:;
            word1 = load<U32>(arg2, 0);
        } while (value2 != (word1 + load<U32>(arg2, 12)));
    }
    value12 = load<U64>(value5, 0);
    store<U32>(value5, 0, 4428592u);
    value2 = 0u;
    store<U32>(value5, 4, 0u);
    value13 = load<U64>(value5, 8);
    store<U64>(value5, 8, 0ull);
    arg2 = load<U32>(value5, 20);
    store<U32>(value5, 20, 0u);
    store<U32>(arg1, 20, arg2);
    value3 = load<U32>(arg1, 4);
    arg2 = load<U32>(arg1, 0);
    store<U64>(arg1, 0, value12);
    value4 = load<U32>(arg1, 12);
    store<U64>(arg1, 8, value13);
    if (!value4) goto done14;
    do {
        if (S32(U32(load<S8>((arg2 + value2), 0u))) < 0) goto done16;
        arg1 = value3 + (value2 << 5);
        word0 = owners420((arg1 + 16u));
        textview{arg1}.release();
    done16:;
        ++value2;
        word0 = value2;
    } while (word0 != value4);
    freeblock(arg2);
    if (!load<U32>(value5, 12)) goto done14;
    value2 = 0u;
    do {
        word0 = load<U32>(value5, 0) + value2;
        if (S32(load<S8>(word0, 0)) < 0) goto done18;
        arg1 = load<U32>(value5, 4) + (value2 << 5);
        word0 = owners420((arg1 + 16u));
        textview{arg1}.release();
    done18:;
        ++value2;
        word0 = value2;
    } while (word0 != load<U32>(value5, 12));
    freeblock(load<U32>(value5, 0));
done14:;
    clientmem::popframe(frame, 32);
}

// 原函式 2441
void owners2441(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0;
    U64 value10 = 0, wide0;
    value7 = load<U32>(6377648u, 0);
    value9 = load<U32>(6377640u, 0);
    value8 = load<U32>(6377636u, 0);
    value1 = (input + 12u) & 4294967292u;
    value2 = newblock((value1 + (input * 24u)));
    store<U32>(6377636u, 0, value2);
    store<U32>(6377640u, 0, (value1 + value2));
    store<U8>(((fillmemory(value2, 128u, (input + 8u))) + input), 0u, 255u);
    store<U32>(6377648u, 0, input);
    store<U32>(6377652u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(6377644u, 0)));
    if (!value7) goto branch2;
repeat3:;
    if (S32(U32(load<S8>((value5 + value8), 0u))) < 0) goto done4;
    value4 = value9 + (value5 * 24u);
    word0 = load<U32>(value4, 0);
    value2 = load<U8>(value4, 11);
    value1 = S32(S8(value2)) < 0;
    input = value1 ? word0 : value4;
    word0 = load<U32>(value4, 4);
    value2 = value1 ? word0 : value2;
    word0 = value2;
    if (word0 < 4u) {
        value1 = value2;
        value3 = value1;
        word0 = value3;
        goto done5;
    }
    value3 = value2 - 4u;
    word0 = value3;
    if (word0 & 4u) {
        value1 = value2;
        goto done7;
    }
    value1 = load<U32>(input, 0) * 1540483477u;
    value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ (value2 * 1540483477u);
    input = input + 4u;
    value2 = value3;
done7:;
    if (value3 < 4u) goto done5;
    do {
        value3 = load<U32>(input, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(input, 0) * 1540483477u;
        value1 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value1 * 1540483477u)) * 1540483477u);
        input = input + 8u;
        value2 = value2 - 8u;
        value3 = value2;
        word0 = value3;
    } while (value2 > 3u);
done5:;
    switch ((value3 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value1 = (U32(load<U8>(input, 2)) << 16) ^ value1;
done12:;
    value1 = (U32(load<U8>(input, 1)) << 8) ^ value1;
done11:;
    value1 = (value1 ^ U32(load<U8>(input, 0))) * 1540483477u;
done10:;
    value2 = 0u;
    value6 = load<U32>(6377636u, 0);
    value3 = load<U32>(6377648u, 0);
    input = ((value1 >> 13) ^ value1) * 1540483477u;
    value10 = (U64(((input >> 15) ^ input))) * 3432918353ull;
    value1 = U32(((value10 >> (32ull & 63)) ^ value10));
    input = value3 & (value1 >> 7);
    value10 = load<U64>((value6 + input), 0u);
    value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value10) {
        do {
            value2 = value2 + 8u;
            input = (value2 + input) & value3;
            value10 = load<U64>((value6 + input), 0u);
            value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value10;
        } while (!wide0);
    }
    input = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + input) & value3;
    value2 = value1 & 127u;
    store<U8>((value6 + input), 0u, value2);
    store<U8>((((value3 & 7u) + ((input - 8u) & value3)) + value6), 1u, value2);
    input = load<U32>(6377640u, 0) + (input * 24u);
    store<U64>(input, 0, load<U64>(value4, 0));
    store<U32>(input, 8, load<U32>(value4, 8));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U32>(input, 20, load<U32>(value4, 20));
    store<U64>(input, 12, load<U64>(value4, 12));
    store<U64>(value4, 12, 0ull);
    store<U32>(value4, 20, 0u);
    textview{value4}.release();
done4:;
    ++value5;
    word0 = value5;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 2443
void owners2443(U32 input) {
    freeblock(owners985(input));
}

// 原函式 2445
void owners2445() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word3;
    frame = clientmem::pushframe(32);
    if (!load<U8>(5664985u, 0)) {
        if (!load<U8>(5989568u, 0)) {
            strings1259();
            store<U8>(5989568u, 0, 1u);
        }
        word0 = load<U32>(5989556u, 0);
        value0 = load<U8>(5989567u, 0);
        value2 = S32(S8(value0)) < 0;
        value7 = value2 ? word0 : 5989556u;
        word0 = load<U32>(5989560u, 0);
        value3 = value2 ? word0 : value0;
        word0 = value3;
        if (!word0) {
            value0 = 0u;
            goto done5;
        }
        value2 = value3 + value7;
        value0 = value7;
        do {
            value6 = value1 + 1u;
            if (!load<U8>(value0, 0)) {
                value4 = 64u;
                do {
                    value0 = value4;
                    value4 = value0 << 1;
                } while (value0 <= value1);
                value2 = allocblock(value0);
                freeblock(0u);
                word0 = copymemory(value2, value7, value6);
                goto done4;
            }
            value1 = value6;
            ++value0;
            word0 = value0;
        } while (word0 != value2);
        value0 = 64u;
        do {
            value1 = value0;
            value0 = value1 << 1;
        } while (value1 < value3);
        value0 = allocblock(value1);
        freeblock(0u);
    done5:;
        value4 = copymemory(value0, value7, value3);
        value6 = value3 + 1u;
        word0 = value6;
        if (word0 <= value1) {
            value0 = value1;
            value2 = value4;
            goto done11;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value0 = value1;
            value1 = value0 << 1;
        } while (value0 < value6);
        value2 = allocblock(value0);
        word0 = copymemory(value2, value4, value3);
        freeblock(value4);
    done11:;
        store<U8>((value2 + value3), 0u, 0u);
    done4:;
        value4 = 0u;
        if (!load<U8>(5664984u, 0)) {
            strings2446();
            store<U8>(5664984u, 0, 1u);
        }
        word0 = load<U32>(5664972u, 0);
        value1 = load<U8>(5664983u, 0);
        value3 = S32(S8(value1)) < 0;
        value7 = value3 ? word0 : 5664972u;
        word0 = load<U32>(5664976u, 0);
        value3 = value3 ? word0 : value1;
        if (value3) {
            value8 = value3 + value7;
            value1 = value7;
            do {
                ++value4;
                if (!load<U8>(value1, 0)) {
                    value3 = value4 + value6;
                    word0 = value3;
                    if (word0 <= value0) {
                        word0 = copymemory((value2 + value6), value7, value4);
                        goto done15;
                    }
                    value1 = value0 ? (value0 << 1) : 64u;
                    do {
                        value0 = value1;
                        value1 = value0 << 1;
                    } while (value0 < value3);
                    word0 = allocblock(value0);
                    value1 = copymemory(word0, value2, value6);
                    freeblock(value2);
                    word0 = copymemory((value1 + value6), value7, value4);
                    value2 = value1;
                    goto done15;
                }
                ++value1;
                word0 = value1;
            } while (word0 != value8);
        }
        value4 = value3 + value6;
        word0 = value4;
        if (word0 <= value0) {
            value1 = value2;
            goto done21;
        }
        value1 = value0 ? (value0 << 1) : 64u;
        do {
            value0 = value1;
            value1 = value0 << 1;
        } while (value0 < value4);
        value1 = allocblock(value0);
        word0 = copymemory(value1, value2, value6);
        freeblock(value2);
    done21:;
        word0 = copymemory((value1 + value6), value7, value3);
        value3 = value4 + 1u;
        word0 = value3;
        if (word0 <= value0) {
            value2 = value1;
            goto done24;
        }
        value0 = value0 ? (value0 << 1) : 64u;
        do {
            value2 = value0;
            value0 = value2 << 1;
        } while (value2 < value3);
        value2 = allocblock(value2);
        word0 = copymemory(value2, value1, value4);
        freeblock(value1);
    done24:;
        store<U8>((value2 + value4), 0u, 0u);
    done15:;
        store<U64>(frame, 24, 0ull);
        store<U32>(frame, 20, value3);
        store<U32>(frame, 16, value2);
        buffers992(frame, (frame + 16u), 1u);
        word1 = load<U32>(frame, 0);
        word3 = S32(load<S8>(frame, 11)) < 0;
        strings706(391890u, (word3 ? word1 : frame));
        textview{frame}.release();
        store<U8>(5664985u, 0, 1u);
        freeblock(value2);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 2458
void owners2458(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word5;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    value6 = load<U32>(arg1, 12);
    value9 = load<U32>(arg1, 4);
    value7 = load<U32>(arg1, 0);
    value3 = (arg2 + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (arg2 << 6)));
    store<U32>(arg1, 0, allocatedblock);
    store<U32>(arg1, 4, (allocatedblock + value3));
    store<U8>(((fillmemory(allocatedblock, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (value6) {
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value4 = load<U32>(arg1, 0);
                value2 = value9 + (value3 << 6);
                arg2 = load<U8>(value2, 0);
                word1 = __builtin_rotateleft32(((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u), 13u);
                arg2 = load<U8>(value2, 1);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                word2 = load<U8>(value2, 4);
                word3 = load<U8>(value2, 5);
                word5 = load<U8>(value2, 20);
                arg2 = recordreaders686(word2, word3, (value2 + 6u), word5);
                word1 = word1 ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                value11 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value10 = U32(((value11 >> (32ull & 63)) ^ value11));
                value5 = load<U32>(arg1, 12);
                arg2 = (value10 >> 7) & value5;
                value11 = load<U64>((value4 + arg2), 0u);
                value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value11) {
                    value8 = 0u;
                    do {
                        value8 = value8 + 8u;
                        arg2 = (value8 + arg2) & value5;
                        value11 = load<U64>((value4 + arg2), 0u);
                        value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value11;
                    } while (!wide0);
                }
                arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value5;
                word0 = value4 + arg2;
                value4 = value10 & 127u;
                store<U8>(word0, 0, value4);
                word0 = load<U32>(arg1, 0);
                value5 = load<U32>(arg1, 12);
                store<U8>((word0 + ((value5 & 7u) + ((arg2 - 8u) & value5))), 1u, value4);
                arg2 = load<U32>(arg1, 4) + (arg2 << 6);
                store<U64>(arg2, 0, load<U64>(value2, 0));
                value11 = load<U64>(value2, 8);
                value12 = load<U64>(value2, 16);
                value13 = load<U64>(value2, 24);
                store<U64>(arg2, 32, 0ull);
                store<U64>(arg2, 24, value13);
                store<U64>(arg2, 16, value12);
                store<U64>(arg2, 8, value11);
                store<U32>(arg2, 40, 0u);
                store<U32>(arg2, 32, load<U32>(value2, 32));
                store<U32>(arg2, 36, load<U32>(value2, 36));
                store<U32>(arg2, 40, load<U32>(value2, 40));
                store<U32>(value2, 40, 0u);
                store<U64>(value2, 32, 0ull);
                store<U16>(arg2, 60, U32(load<U16>(value2, 60)));
                store<U64>(arg2, 52, load<U64>(value2, 52));
                store<U64>(arg2, 44, load<U64>(value2, 44));
                word0 = browserhooks398((value2 + 32u));
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2459
void owners2459(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word4;
    U64 value11 = 0, wide0;
    F32 value12 = 0;
    value6 = load<U32>(arg1, 12);
    value9 = load<U32>(arg1, 4);
    value7 = load<U32>(arg1, 0);
    value3 = (arg2 + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (arg2 * 44u)));
    store<U32>(arg1, 0, allocatedblock);
    store<U32>(arg1, 4, (allocatedblock + value3));
    store<U8>(((fillmemory(allocatedblock, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (value6) {
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value4 = 0u;
                value5 = load<U32>(arg1, 0);
                value2 = value9 + (value3 * 44u);
                word1 = load<U8>(value2, 0);
                word2 = load<U8>(value2, 1);
                word4 = load<U8>(value2, 16);
                arg2 = recordreaders686(word1, word2, (value2 + 2u), word4);
                word1 = __builtin_rotateleft32(((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u), 13u);
                arg2 = load<U32>(value2, 28);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                arg2 = load<U8>(value2, 32);
                word1 = word1 ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                value12 = load<F32>(value2, 36);
                word3 = __builtin_bit_cast(U32, value12);
                arg2 = U32(value12 == 0.0f) ? 0u : word3;
                word1 = word1 ^ ((((arg2 * 3432918353u) >> 17) | (arg2 * 380141568u)) * 461845907u);
                value11 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value10 = U32(((value11 >> (32ull & 63)) ^ value11));
                value8 = load<U32>(arg1, 12);
                arg2 = (value10 >> 7) & value8;
                value11 = load<U64>((value5 + arg2), 0u);
                value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value11) {
                    do {
                        value4 = value4 + 8u;
                        arg2 = (value4 + arg2) & value8;
                        value11 = load<U64>((value5 + arg2), 0u);
                        value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value11;
                    } while (!wide0);
                }
                arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value8;
                value4 = value10 & 127u;
                store<U8>((value5 + arg2), 0u, value4);
                word0 = load<U32>(arg1, 0);
                value5 = load<U32>(arg1, 12);
                store<U8>((word0 + ((value5 & 7u) + ((arg2 - 8u) & value5))), 1u, value4);
                arg2 = load<U32>(arg1, 4) + (arg2 * 44u);
                store<U64>(arg2, 0, load<U64>(value2, 0));
                store<U64>(arg2, 32, load<U64>(value2, 32));
                store<U64>(arg2, 24, load<U64>(value2, 24));
                store<U64>(arg2, 16, load<U64>(value2, 16));
                store<U64>(arg2, 8, load<U64>(value2, 8));
                value4 = load<U32>(value2, 40);
                store<U32>(value2, 40, 0u);
                store<U32>(arg2, 40, value4);
                indirect766((value2 + 40u), 0u);
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2477
void owners2477(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    F32 value10 = 0;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value6 = load<U32>(arg1, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value5 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(arg1, 8);
    value5 = allocblock((value3 * 48u));
    if (value6) {
        do {
            value2 = value9 * 48u;
            value4 = value5 + value2;
            value2 = value2 + value8;
            store<U64>(value4, 0, load<U64>(value2, 0));
            store<U8>(value4, 16, U32(load<U8>(value2, 16)));
            store<U64>(value4, 8, load<U64>(value2, 8));
            store<U32>(value4, 28, load<U32>(value2, 28));
            store<U64>(value4, 20, load<U64>(value2, 20));
            store<U64>(value2, 20, 0ull);
            store<U32>(value2, 28, 0u);
            store<U64>(value4, 40, load<U64>(value2, 40));
            store<U64>(value4, 32, load<U64>(value2, 32));
            textview{value2, 20}.release();
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value8);
    store<U32>(arg1, 8, value5);
    store<U32>(arg1, 4, value3);
done2:;
    value10 = load<F32>(arg2, 0);
    arg2 = value5 + (value6 * 48u);
    store<U8>(arg2, 31, 0u);
    store<U8>(arg2, 8, 0u);
    store<U8>(arg2, 4, 0u);
    store<U8>(arg2, 0, 0u);
    store<F32>(arg2, 44, value10);
    store<U32>(arg2, 40, 1039516303u);
    store<U32>(arg2, 32, 16777215u);
    store<U8>(arg2, 20, 0u);
    store<U8>(arg2, 16, 0u);
    store<U16>(arg2, 36, 0u);
    store<U32>(arg1, 0, value7);
}

// 原函式 2485
void owners2485(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869186ull);
    store<U64>(arg2, 24, load<U64>(4521616u, 0));
    store<U64>(arg2, 16, load<U64>(4521608u, 0));
    store<U64>(arg2, 8, load<U64>(4521600u, 0));
    store<U64>(arg2, 0, load<U64>(4521592u, 0));
}

// 原函式 2486
void owners2486(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(arg2, 8, 3u);
    store<U32>(arg2, 0, 2u);
}

// 原函式 2489
void owners2489(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    if (arg1 == arg2) goto done2;
    if (!load<U8>(arg1, 424)) goto done3;
    value2 = load<U32>(arg1, 420);
    if (value2 == 4294967295u) goto done3;
    releasepathid(value2);
    store<U32>(arg1, 420, 4294967295u);
done3:;
    if (!load<U8>(arg1, 416)) goto done4;
    value2 = load<U32>(arg1, 408);
    if (!value2) goto done4;
    value3 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value3 - 1u));
    if (value3 != 1u) goto done4;
    indirect371((value2 + 4u));
    freeblock(value2);
done4:;
    if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done5;
    value2 = load<U32>(arg1, 376);
    if (!value2) goto done5;
    freeblock(value2);
done5:;
    if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done6;
    value2 = load<U32>(arg1, 300);
    if (!value2) goto done6;
    freeblock(value2);
done6:;
    if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done7;
    value2 = load<U32>(arg1, 256);
    if (!value2) goto done7;
    freeblock(value2);
done7:;
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U32>(arg1, 256, arg1);
    value4 = browserhooks546(arg1, arg2);
    value2 = load<U8>(arg1, 416);
    if (value2 == U32(load<U8>(arg2, 416))) {
        if (!value2) goto done2;
        value3 = load<U32>(arg2, 408);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        }
        value2 = load<U32>(arg1, 408);
        store<U32>(arg1, 408, value3);
        if (!value2) goto done10;
        arg1 = load<U32>(value2, 0);
        store<U32>(value2, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done10;
        indirect371((value2 + 4u));
        freeblock(value2);
    done10:;
        store<U16>(value4, 412, U32(load<U16>(arg2, 412)));
        return;
    }
    if (value2) {
        arg2 = load<U32>(arg1, 408);
        if (!arg2) goto done12;
        value2 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value2 - 1u));
        if (value2 != 1u) goto done12;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done12:;
        store<U8>(arg1, 416, 0u);
        return;
    }
    value2 = load<U32>(arg2, 408);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) + 1u));
    }
    store<U32>(arg1, 408, value2);
    store<U16>(value4, 412, U32(load<U16>(arg2, 412)));
    store<U8>(arg1, 416, 1u);
done2:;
}

// 原函式 2491
void owners2491(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4558328u);
    word0 = owners370((input + 640u));
    word0 = owners370((input + 8u));
    freeblock(input);
}

// 原函式 2498
void owners2498(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    U64 value13 = 0, wide0;
    value7 = load<U32>(4655504u, 0);
    value10 = load<U32>(4655496u, 0);
    value8 = load<U32>(4655492u, 0);
    value2 = (input + 12u) & 4294967292u;
    allocatedblock = newblock((value2 + (input << 4)));
    store<U32>(4655492u, 0, allocatedblock);
    value11 = allocatedblock + value2;
    store<U32>(4655496u, 0, value11);
    value5 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value5 + input), 0u, 255u);
    store<U32>(4655504u, 0, input);
    store<U32>(4655508u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(4655500u, 0)));
    if (!value7) goto branch2;
    value12 = (input & 7u) + 1u;
repeat3:;
    if (!(S32(U32(load<S8>((value6 + value8), 0u))) >= 0)) goto branch4;
    value9 = value10 + (value6 << 4);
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
    value1 = value11 + (value1 << 4);
    store<U64>(value1, 8, load<U64>(value9, 8));
    store<U64>(value1, 0, load<U64>(value9, 0));
branch4:;
    ++value6;
    word0 = value6;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 2504
void owners2504(U32 input) {
    U32 value1 = 0;
    store<U32>(input, 0, 4522632u);
    value1 = load<U32>(input, 88);
    store<U32>(value1, 8, load<U32>(input, 92));
    store<U32>(load<U32>(input, 92), 4u, value1);
    freeblock(input);
}

// 原函式 2506
void owners2506(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, wide3, wide0;
    F32 value12 = 0;
    value6 = load<U32>(arg1, 12);
    value9 = load<U32>(arg1, 4);
    value7 = load<U32>(arg1, 0);
    value3 = (arg2 + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (arg2 << 4)));
    store<U32>(arg1, 0, allocatedblock);
    store<U32>(arg1, 4, (allocatedblock + value3));
    store<U8>(((fillmemory(allocatedblock, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (value6) {
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value4 = load<U32>(arg1, 0);
                value5 = load<U32>(arg1, 12);
                value2 = value9 + (value3 << 4);
                value12 = load<F32>(value2, 0);
                wide3 = U64(U32(__builtin_bit_cast(U32, value12))) * 3432918353ull;
                value11 = U32(value12 == 0.0f) ? 0ull : wide3;
                value10 = U32(((value11 >> (32ull & 63)) ^ value11));
                arg2 = value5 & (value10 >> 7);
                value11 = load<U64>((value4 + arg2), 0u);
                value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value11) {
                    value8 = 0u;
                    do {
                        value8 = value8 + 8u;
                        arg2 = (value8 + arg2) & value5;
                        value11 = load<U64>((value4 + arg2), 0u);
                        value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value11;
                    } while (!wide0);
                }
                arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value5;
                word0 = value4 + arg2;
                value4 = value10 & 127u;
                store<U8>(word0, 0, value4);
                word0 = load<U32>(arg1, 0);
                value5 = load<U32>(arg1, 12);
                store<U8>((word0 + ((value5 & 7u) + ((arg2 - 8u) & value5))), 1u, value4);
                value12 = load<F32>(value2, 0);
                arg2 = load<U32>(arg1, 4) + (arg2 << 4);
                store<U64>(arg2, 4, 0ull);
                store<F32>(arg2, 0, value12);
                store<U32>(arg2, 12, 0u);
                store<U32>(arg2, 4, load<U32>(value2, 4));
                store<U32>(arg2, 8, load<U32>(value2, 8));
                store<U32>(arg2, 12, load<U32>(value2, 12));
                store<U32>(value2, 12, 0u);
                store<U64>(value2, 4, 0ull);
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2507
void owners2507(U32 arg1, U32 arg2, U32 arg3) {
    arg2 = allocblock(64u);
    store<U8>(arg2, 32, 67u);
    store<U8>(arg2, 16, 79u);
    store<U64>(arg2, 8, 4621819117588971520ull);
    store<U8>(arg2, 0, 77u);
    store<U64>(arg2, 40, 4607182418800017408ull);
    store<U64>(arg2, 24, 4607182418800017408ull);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
}

// 原函式 2508
void owners2508(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    value2 = load<U32>(arg1, 12);
    if (!(arg2 | value2)) goto done2;
    value3 = load<U32>(arg1, 8);
    word1 = value3;
    if (!(arg2 | word1)) {
        if (!value2) goto done2;
        arg2 = 0u;
        do {
            word0 = load<U32>(arg1, 0) + arg2;
            if (S32(load<S8>(word0, 0)) < 0) goto done5;
            value2 = load<U32>(arg1, 4) + (arg2 << 5);
            word0 = owners420((value2 + 16u));
            textview{value2}.release();
        done5:;
            ++arg2;
            word0 = arg2;
        } while (word0 != load<U32>(arg1, 12));
        freeblock(load<U32>(arg1, 0));
        store<U32>(arg1, 20, 0u);
        store<U32>(arg1, 12, 0u);
        store<U64>(arg1, 4, 0ull);
        store<U32>(arg1, 0, 4428592u);
        return;
    }
    word0 = arg2;
    arg2 = U32(arg2 < value3) ? value3 : arg2;
    word2 = 4294967295u >> (U32(__builtin_clzg(arg2, 32)) & 31);
    arg2 = arg2 ? word2 : 1u;
    word2 = arg2;
    if (U32(word2 <= value2) ? word0 : 0u) goto done2;
    rehashtextvalues(arg1, arg2);
done2:;
}

// 原函式 2512
void owners2512(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value4 = load<U32>(arg1, 0);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        value2 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value2 ? (value2 << 1) : 1u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg1, 8);
    value2 = allocblock((value3 * 296u));
    copydest = copymemory(value2, value6, (value4 * 296u));
    freeblock(value6);
    store<U32>(arg1, 8, copydest);
    store<U32>(arg1, 4, value3);
done2:;
    const U32 copydest2 = copymemory((value2 + (value4 * 296u)), arg2, 264u);
    store<U64>(copydest2, 272, 0ull);
    value3 = 1u;
    store<U8>(copydest2, 264, 1u);
    store<U64>(copydest2, 280, 0ull);
    store<U8>(copydest2, 288, 0u);
    value16 = load<F64>(arg2, 16);
    value17 = load<F64>(arg2, 8);
    store<U64>(copydest2, 280, 0ull);
    value9 = F32(value16);
    store<F32>(copydest2, 276, value9);
    value8 = F32(value17);
    store<F32>(copydest2, 272, value8);
    if (load<U32>(arg2, 0) >= 2u) {
        do {
            value4 = arg2 + (value3 << 4);
            value16 = load<F64>(value4, 16);
            value10 = F32(load<F64>(value4, 8));
            value13 = U32(value8 > value10) ? value10 : value8;
            store<F32>(copydest2, 272, value13);
            value14 = F32(value16);
            value15 = U32(value9 > value14) ? value14 : value9;
            store<F32>(copydest2, 276, value15);
            value10 = value10 + 0.0f;
            value8 = value12 + value8;
            value12 = (U32(value8 < value10) ? value10 : value8) - value13;
            store<F32>(copydest2, 280, value12);
            value8 = value14 + 0.0f;
            value9 = value11 + value9;
            value11 = (U32(value8 > value9) ? value8 : value9) - value15;
            store<F32>(copydest2, 284, value11);
            value9 = value15;
            value8 = value13;
            ++value3;
            word0 = value3;
        } while (word0 < load<U32>(arg2, 0));
    }
    store<U32>(arg1, 0, value5);
}

// 原函式 2515
U32 owners2515(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 word0;
    F64 value10 = 0, value11 = 0;
    value5 = load<U32>(arg1, 4);
    word0 = value5;
    value4 = load<U32>(arg1, 8);
    if (word0 >= value4) {
        if (value4 >= 89478486u) goto done2;
        value5 = newblock((value4 * 48u));
        store<U32>(arg1, 0, value5);
        value4 = load<U32>(arg1, 16);
        word0 = value4;
        value6 = load<U32>(arg1, 12);
        value7 = value6 + 1u;
        if (word0 >= value7) {
            value4 = load<U32>(arg1, 20);
            goto done4;
        }
        value4 = value4 ? (value4 << 1) : 16u;
        do {
            value5 = value4;
            value4 = value5 << 1;
        } while (value5 < value7);
        value8 = load<U32>(arg1, 20);
        value4 = allocblock((value5 << 2));
        copydest = copymemory(value4, value8, (value6 << 2));
        freeblock(value8);
        store<U32>(arg1, 20, copydest);
        store<U32>(arg1, 16, value5);
        value5 = load<U32>(arg1, 0);
    done4:;
        store<U32>((value4 + (value6 << 2)), 0u, value5);
        store<U32>(arg1, 12, value7);
        value5 = 0u;
    }
    store<U32>(arg1, 4, (value5 + 1u));
    arg2 = load<U32>(arg2, 0);
    value10 = load<F64>(arg3, 0);
    value11 = load<F64>(arg4, 0);
    arg1 = load<U32>(arg1, 0) + (value5 * 48u);
    store<U64>(arg1, 24, 0ull);
    store<F64>(arg1, 16, value11);
    store<F64>(arg1, 8, value10);
    store<U32>(arg1, 0, arg2);
    store<U64>(arg1, 32, 0ull);
    store<U64>(arg1, 37, 0ull);
    return arg1;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2517
U32 owners2517(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 word0;
    F32 value10 = 0, value11 = 0;
    value5 = load<U32>(arg1, 4);
    word0 = value5;
    value4 = load<U32>(arg1, 8);
    if (word0 >= value4) {
        if (value4 >= 89478486u) goto done2;
        value5 = newblock((value4 * 48u));
        store<U32>(arg1, 0, value5);
        value4 = load<U32>(arg1, 16);
        word0 = value4;
        value6 = load<U32>(arg1, 12);
        value7 = value6 + 1u;
        if (word0 >= value7) {
            value4 = load<U32>(arg1, 20);
            goto done4;
        }
        value4 = value4 ? (value4 << 1) : 16u;
        do {
            value5 = value4;
            value4 = value5 << 1;
        } while (value5 < value7);
        value8 = load<U32>(arg1, 20);
        value4 = allocblock((value5 << 2));
        copydest = copymemory(value4, value8, (value6 << 2));
        freeblock(value8);
        store<U32>(arg1, 20, copydest);
        store<U32>(arg1, 16, value5);
        value5 = load<U32>(arg1, 0);
    done4:;
        store<U32>((value4 + (value6 << 2)), 0u, value5);
        store<U32>(arg1, 12, value7);
        value5 = 0u;
    }
    store<U32>(arg1, 4, (value5 + 1u));
    value10 = load<F32>(arg3, 0);
    value11 = load<F32>(arg4, 0);
    arg2 = load<U32>(arg2, 0);
    arg1 = load<U32>(arg1, 0) + (value5 * 48u);
    store<U64>(arg1, 24, 0ull);
    store<U32>(arg1, 0, arg2);
    store<U64>(arg1, 32, 0ull);
    store<U64>(arg1, 37, 0ull);
    store<F64>(arg1, 16, F64(value11));
    store<F64>(arg1, 8, F64(value10));
    return arg1;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2527
void owners2527(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, real0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(arg2, 36)) goto done2;
    if (load<U8>(arg2, 904)) {
        value3 = load<U32>(arg2, 896);
        goto done3;
    }
    owners471(frame, (arg2 + 488u), 0u);
    if (!load<U8>(arg2, 904)) goto done5;
    value3 = load<U32>(arg2, 896);
    if (!value3) goto done5;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done5;
    indirect371((value3 + 4u));
    freeblock(value3);
done5:;
    value3 = load<U32>(frame, 0);
    store<U32>(frame, 0, 0u);
    store<U32>(arg2, 896, value3);
    value4 = U32(load<U16>(frame, 4));
    store<U8>(arg2, 904, 1u);
    store<U16>(arg2, 900, value4);
done3:;
    recordwriters940(frame, value3);
    real0 = load<F32>(frame, 12);
    value5 = load<F32>(frame, 4);
    value7 = real0 - value5;
    real0 = load<F32>(frame, 8);
    value6 = load<F32>(frame, 0);
    value8 = real0 - value6;
    if (load<U8>(arg1, 16)) {
        value9 = load<F32>(arg1, 4);
        value11 = U32(value5 < value9) ? value5 : value9;
        store<F32>(arg1, 4, value11);
        value10 = load<F32>(arg1, 0);
        value12 = U32(value6 < value10) ? value6 : value10;
        store<F32>(arg1, 0, value12);
        value5 = value5 + value7;
        value7 = value9 + load<F32>(arg1, 12);
        store<F32>(arg1, 12, ((U32(value5 > value7) ? value5 : value7) - value11));
        value5 = value6 + value8;
        value6 = value10 + load<F32>(arg1, 8);
        store<F32>(arg1, 8, ((U32(value5 > value6) ? value5 : value6) - value12));
        goto done2;
    }
    store<U8>(arg1, 16, 1u);
    store<F32>(arg1, 12, value7);
    store<F32>(arg1, 8, value8);
    store<F32>(arg1, 4, value5);
    store<F32>(arg1, 0, value6);
done2:;
    if (!load<U8>(arg2, 24)) goto done7;
    if (load<U8>(arg2, 476)) {
        value3 = load<U32>(arg2, 468);
        goto done8;
    }
    owners471(frame, (arg2 + 60u), 0u);
    if (!load<U8>(arg2, 476)) goto done10;
    value3 = load<U32>(arg2, 468);
    if (!value3) goto done10;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done10;
    indirect371((value3 + 4u));
    freeblock(value3);
done10:;
    value3 = load<U32>(frame, 0);
    store<U32>(frame, 0, 0u);
    store<U32>(arg2, 468, value3);
    value4 = U32(load<U16>(frame, 4));
    store<U8>(arg2, 476, 1u);
    store<U16>(arg2, 472, value4);
done8:;
    recordwriters940(frame, value3);
    real0 = load<F32>(frame, 12);
    value5 = load<F32>(frame, 4);
    value7 = real0 - value5;
    real0 = load<F32>(frame, 8);
    value6 = load<F32>(frame, 0);
    value8 = real0 - value6;
    if (load<U8>(arg1, 16)) {
        value9 = load<F32>(arg1, 4);
        value11 = U32(value5 < value9) ? value5 : value9;
        store<F32>(arg1, 4, value11);
        value10 = load<F32>(arg1, 0);
        value12 = U32(value6 < value10) ? value6 : value10;
        store<F32>(arg1, 0, value12);
        value5 = value5 + value7;
        value7 = value9 + load<F32>(arg1, 12);
        store<F32>(arg1, 12, ((U32(value5 > value7) ? value5 : value7) - value11));
        value5 = value6 + value8;
        value6 = value10 + load<F32>(arg1, 8);
        store<F32>(arg1, 8, ((U32(value5 > value6) ? value5 : value6) - value12));
        goto done7;
    }
    store<U8>(arg1, 16, 1u);
    store<F32>(arg1, 12, value7);
    store<F32>(arg1, 8, value8);
    store<F32>(arg1, 4, value5);
    store<F32>(arg1, 0, value6);
done7:;
    clientmem::popframe(frame, 16);
}

// 原函式 2528
void owners2528(U32 arg1, F32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    F32 value7 = 0;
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
    value4 = arg1 + 300u;
    store<U32>(value4, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    store<U32>(frame, 4, 3248488448u);
    store<F32>(frame, 0, arg2);
    store<U32>(arg1, 400, 0u);
    value5 = arg1 + 256u;
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(value4, (frame + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done4;
        value6 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value6 - 1u));
        if (value6 != 1u) goto done4;
        indirect371((value2 + 4u));
        freeblock(value2);
    done4:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U32>(frame, 4, 1101004800u);
    value7 = arg2 + -30.0f;
    store<F32>(frame, 0, value7);
    recordwriters387(arg1);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value4, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done8;
        value6 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value6 - 1u));
        if (value6 != 1u) goto done8;
        indirect371((value2 + 4u));
        freeblock(value2);
    done8:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U32>(frame, 4, 1101004800u);
    store<F32>(frame, 0, (value7 + 10.0f));
    recordwriters387(arg1);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value4, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done12;
        value6 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value6 - 1u));
        if (value6 != 1u) goto done12;
        indirect371((value2 + 4u));
        freeblock(value2);
    done12:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U32>(frame, 4, 3248488448u);
    store<F32>(frame, 0, (arg2 + 10.0f));
    recordwriters387(arg1);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value4, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done16;
        value5 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value5 - 1u));
        if (value5 != 1u) goto done16;
        indirect371((value2 + 4u));
        freeblock(value2);
    done16:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value2 = load<U32>(arg1, 304);
    if (!value2) goto done19;
    word0 = (value2 + load<U32>(value4, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done19;
    recordwriters387(arg1);
    store<U8>(frame, 0, 5u);
    browserhooks380(value4, frame);
done19:;
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done21;
        value2 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value2 - 1u));
        if (value2 != 1u) goto done21;
        indirect371((value4 + 4u));
        freeblock(value4);
    done21:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2561
void owners2561(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, frame = 0, scratch12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1;
    U64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, wide1, wide0;
    value2 = load<U32>(6553260u, 0);
    value4 = value2 + (sdiv<S32>((arg2 - arg1), 12u));
    if (value4 == 7u) {
        value4 = load<U32>(6553264u, 0);
        value5 = 8u;
        goto done3;
    }
    value5 = value4 + (U32((sdiv<S64>((U64(value4) - 1ull), 7ull))));
    word0 = value5;
    value4 = load<U32>(6553264u, 0);
    if (!(word0 | value4)) goto done2;
    if (value2 | value5) {
        value3 = U32(!value5);
        goto done3;
    }
    if (!value4) goto done2;
    freeblock(load<U32>(6553252u, 0));
    store<U32>(6553252u, 0, 4557408u);
    store<U32>(6553256u, 0, 0u);
    store<U32>(6553260u, 0, 0u);
    store<U32>(6553264u, 0, 0u);
    store<U32>(6553268u, 0, 0u);
    goto done2;
done3:;
    value2 = U32(value2 > value5) ? value2 : value5;
    word1 = 4294967295u >> (U32(__builtin_clzg(value2, 32)) & 31);
    value2 = value2 ? word1 : 1u;
    word1 = value2;
    if (U32(!value3) & U32(word1 <= value4)) goto done2;
    owners1613(value2);
done2:;
    if (!(arg1 != arg2)) goto branch6;
repeat7:;
    value16 = load<U64>(arg1, 0);
    value5 = U32(value16);
    value17 = value16 >> (32ull & 63);
    value2 = U32(value17);
    word0 = value2;
    if (word0 < 4u) {
        value3 = value2;
        value4 = value3;
        word0 = value4;
        goto done8;
    }
    value4 = value2 - 4u;
    if (value4 & 4u) {
        value3 = value2;
        goto done10;
    }
    value3 = load<U32>(value5, 0) * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u);
    value5 = value5 + 4u;
    value2 = value4;
done10:;
    if (value4 < 4u) goto done8;
    do {
        value4 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value5, 0) * 1540483477u;
        value3 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value2 = value2 - 8u;
        value4 = value2;
        word0 = value4;
    } while (value2 > 3u);
done8:;
    switch ((value4 - 1u)) {
        case 0: goto done14;
        case 1: goto done15;
        case 2: goto done16;
        default: goto done13;
    }
done16:;
    value3 = (U32(load<U8>(value5, 2)) << 16) ^ value3;
done15:;
    value3 = (U32(load<U8>(value5, 1)) << 8) ^ value3;
done14:;
    value3 = (value3 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done13:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value18 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value19 = (value18 >> (32ull & 63)) ^ value18;
    value18 = (value19 & 127ull) * 72340172838076673ull;
    value13 = U32(value19);
    value4 = value13 >> 7;
    value2 = 0u;
    value5 = load<U32>(6553256u, 0);
    value7 = load<U32>(6553252u, 0);
    value3 = load<U32>(6553264u, 0);
    value6 = U32(value17);
    if (value6) {
        value9 = U32(value16);
    repeat21:;
        value8 = value3 & value4;
        value17 = load<U64>((value7 + value8), 0u);
        value16 = value17 ^ value18;
        value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value16)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value8) & value3;
                value19 = load<U64>((value5 + (value4 * 12u)), 0u);
                if (value6 == (U32((value19 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value19), value9, value6)) goto done19;
                }
                value16 = (value16 - 1ull) & value16;
                wide0 = value16;
            } while (wide0 != 0ull);
        }
        word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done18;
        value2 = value2 + 8u;
        value4 = value2 + value8;
        goto repeat21;
    }
repeat25:;
    value6 = value3 & value4;
    value17 = load<U64>((value7 + value6), 0u);
    value16 = value17 ^ value18;
    value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value16)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value6) & value3;
            if ((load<U64>((value5 + (value4 * 12u)), 0u)) < 4294967296ull) goto done19;
            value16 = (value16 - 1ull) & value16;
            wide0 = value16;
        } while (!U32(!wide0));
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done18;
    value2 = value2 + 8u;
    value4 = value2 + value6;
    goto repeat25;
done19:;
    if (value4 != 4294967295u) goto done17;
done18:;
    value4 = 0u;
    frame = clientmem::pushframe(16);
    value5 = load<U32>(6553252u, 0);
    value3 = load<U32>(6553264u, 0);
    value2 = value3 & (value13 >> 7);
    value16 = load<U64>((value5 + value2), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value4 = value4 + 8u;
            value2 = (value4 + value2) & value3;
            value16 = load<U64>((value5 + value2), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value16;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value2) & value3;
    value4 = load<U32>(6553268u, 0);
    if (value4) goto done30;
    value4 = 0u;
    if (U32(load<U8>((value2 + value5), 0u)) == 254u) goto done30;
    value8 = 0u;
    value2 = load<U32>(6553264u, 0);
    word0 = value2;
    if (!word0) {
        owners1613(1u);
        goto done31;
    }
    word0 = load<U32>(6553260u, 0);
    if (!(word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch33;
    value2 = 0u;
    scratch12 = stackptr - 16u;
    word0 = 6553268u;
    value5 = load<U32>(6553252u, 0);
    value6 = load<U32>(6553264u, 0);
    value4 = value5 + value6;
    value7 = value4 + 1u;
    if (value7 != value5) {
        value3 = value5;
        value9 = value6 - 7u;
        value10 = ((value9 >> 3) + 1u) & 3u;
        if (value10) {
            do {
                value16 = load<U64>(value3, 0) & 9259542123273814144ull;
                store<U64>(value3, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value3 = value3 + 8u;
                ++value2;
                word1 = value2;
            } while (word1 != value10);
        }
        if (value9 <= 23u) goto done36;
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
            word1 = value3;
        } while (word1 != value7);
    }
    value16 = load<U64>(value5, 0);
    store<U8>(value4, 0, 255u);
    store<U64>(value4, 1, value16);
    if (!value6) {
        word1 = 0u;
        goto done34;
    done36:;
        value16 = load<U64>(value5, 0);
        store<U8>(value4, 0, 255u);
        store<U64>(value4, 1, value16);
    }
    value10 = value6 & 7u;
    value14 = load<U32>(6553256u, 0);
repeat41:;
    value15 = value5 + value8;
    if (U32(load<U8>(value15, 0)) != 254u) goto done42;
    value9 = value14 + (value8 * 12u);
    value16 = load<U64>(value9, 0);
    value3 = U32(value16);
    value2 = U32((value16 >> (32ull & 63)));
    word1 = value2;
    if (word1 < 4u) {
        value4 = value2;
        value7 = value4;
        word1 = value7;
        goto done43;
    }
    value7 = value2 - 4u;
    if (value7 & 4u) {
        value4 = value2;
        goto done45;
    }
    value4 = load<U32>(value3, 0) * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value3 = value3 + 4u;
    value2 = value7;
done45:;
    if (value7 < 4u) goto done43;
    do {
        value7 = load<U32>(value3, 4) * 1540483477u;
        word1 = ((value7 >> 24) ^ value7) * 1540483477u;
        value7 = load<U32>(value3, 0) * 1540483477u;
        value4 = word1 ^ (((((value7 >> 24) ^ value7) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        value7 = value2;
        word1 = value7;
    } while (value2 > 3u);
done43:;
    switch ((value7 - 1u)) {
        case 0: goto done49;
        case 1: goto done50;
        case 2: goto done51;
        default: goto done48;
    }
done51:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done50:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done49:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done48:;
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value16 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value7 = U32(((value16 >> (32ull & 63)) ^ value16));
    value4 = (value7 >> 7) & value6;
    value3 = value4;
    word1 = value3;
    value16 = load<U64>((value4 + value5), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        value2 = 0u;
        value3 = value4;
        do {
            value2 = value2 + 8u;
            value3 = (value2 + value3) & value6;
            value16 = load<U64>((value5 + value3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value16;
        } while (!wide1);
    }
    value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value3) & value6;
    word1 = value2;
    if ((((word1 - value4) ^ (value8 - value4)) & value6) <= 7u) {
        value2 = value7 & 127u;
        store<U8>(value15, 0, value2);
        store<U8>((((value6 & (value8 - 8u)) + value10) + value5), 1u, value2);
        goto done42;
    }
    value3 = value2 + value5;
    value4 = U32(load<U8>(value3, 0));
    word1 = value3;
    value3 = value7 & 127u;
    store<U8>(word1, 0, value3);
    store<U8>((((value6 & (value2 - 8u)) + value10) + value5), 1u, value3);
    if (value4 == 128u) {
        value2 = value14 + (value2 * 12u);
        store<U64>(value2, 0, load<U64>(value9, 0));
        store<U32>(value2, 8, load<U32>(value9, 8));
        store<U8>(value15, 0, 128u);
        store<U8>((((value6 & (value8 - 8u)) + value10) + value5), 1u, 128u);
        goto done42;
    }
    store<U32>(scratch12, 8, load<U32>(value9, 8));
    store<U64>(scratch12, 0, load<U64>(value9, 0));
    value2 = value14 + (value2 * 12u);
    store<U32>(value9, 8, load<U32>(value2, 8));
    store<U64>(value9, 0, load<U64>(value2, 0));
    store<U32>(value2, 8, load<U32>(scratch12, 8));
    store<U64>(value2, 0, load<U64>(scratch12, 0));
    --value8;
done42:;
    ++value8;
    word1 = value8;
    if (word1 != value6) goto repeat41;
    word1 = U32(value6 == 7u) ? 6u : (value6 - (value6 >> 3));
done34:;
    store<U32>(word0, 0, (word1 - load<U32>(6553260u, 0)));
    goto done31;
branch33:;
    owners1613(((value2 << 1) | 1u));
done31:;
    value2 = 0u;
    value5 = load<U32>(6553252u, 0);
    value4 = load<U32>(6553264u, 0);
    value3 = value4 & (value13 >> 7);
    value16 = load<U64>((value5 + value3), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value2 = value2 + 8u;
            value3 = (value2 + value3) & value4;
            value16 = load<U64>((value5 + value3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value16;
        } while (!wide0);
    }
    store<U32>(frame, 12, value2);
    store<U32>(frame, 8, (((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value3) & value4));
    value2 = load<U32>(frame, 8);
    value4 = load<U32>(6553268u, 0);
    value5 = load<U32>(6553252u, 0);
done30:;
    store<U32>(6553260u, 0, (load<U32>(6553260u, 0) + 1u));
    store<U32>(6553268u, 0, U32(value4 - U32(U32(load<U8>((value2 + value5), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    value3 = load<U32>(6553256u, 0) + (value2 * 12u);
    store<U64>(value3, 0, load<U64>(arg1, 0));
    store<U32>(value3, 8, load<U32>(arg1, 8));
    value3 = load<U32>(6553252u, 0);
    value4 = value13 & 127u;
    store<U8>((value2 + value3), 0u, value4);
    value5 = load<U32>(6553264u, 0);
    store<U8>((value3 + ((value5 & (value2 - 8u)) + (value5 & 7u))), 1u, value4);
done17:;
    arg1 = arg1 + 12u;
    if (arg1 != arg2) goto repeat7;
branch6:;
}

// 原函式 2562
void owners2562(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1;
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    value5 = load<U32>(arg2, 0);
    if (value5) {
        value3 = 4u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value3 = allocblock((value2 << 4));
        store<U32>(arg1, 8, value3);
        store<U32>(arg1, 4, value2);
    }
    store<U32>(arg1, 0, value5);
    value7 = load<U32>(arg2, 0);
    if (!value7) goto done4;
    value5 = load<U32>(arg2, 8);
    value2 = 0u;
    if ((value7 - 1u) >= 3u) {
        value10 = value7 & 4294967292u;
        do {
            value4 = value2 << 4;
            value6 = value3 + value4;
            value8 = value4 + value5;
            store<U64>(value6, 0, load<U64>(value8, 0));
            store<U64>(value6, 8, load<U64>(value8, 8));
            value6 = value4 | 16u;
            value8 = value3 + value6;
            value6 = value5 + value6;
            store<U64>(value8, 8, load<U64>(value6, 8));
            store<U64>(value8, 0, load<U64>(value6, 0));
            value6 = value4 | 32u;
            value8 = value3 + value6;
            value6 = value5 + value6;
            store<U64>(value8, 8, load<U64>(value6, 8));
            store<U64>(value8, 0, load<U64>(value6, 0));
            value4 = value4 | 48u;
            value6 = value3 + value4;
            value4 = value4 + value5;
            store<U64>(value6, 8, load<U64>(value4, 8));
            store<U64>(value6, 0, load<U64>(value4, 0));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value10);
    }
    value4 = value7 & 3u;
    if (!value4) goto done4;
    do {
        value7 = value2 << 4;
        value10 = value3 + value7;
        value7 = value5 + value7;
        store<U64>(value10, 0, load<U64>(value7, 0));
        store<U64>(value10, 8, load<U64>(value7, 8));
        ++value2;
        ++value9;
        word0 = value9;
    } while (word0 != value4);
done4:;
    store<U64>(arg1, 12, 0ull);
    value5 = 0u;
    store<U32>(arg1, 20, 0u);
    value9 = 0u;
    value4 = load<U32>(arg2, 12);
    if (value4) {
        value3 = 4u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value4);
        value9 = allocblock((value2 << 4));
        store<U32>(arg1, 20, value9);
        store<U32>(arg1, 16, value2);
    }
    store<U32>(arg1, 12, value4);
    value2 = load<U32>(arg2, 12);
    if (value2) {
        value4 = load<U32>(arg2, 20);
        do {
            arg1 = value5 << 4;
            value3 = value9 + arg1;
            arg1 = arg1 + value4;
            if (S32(load<S8>(arg1, 11)) >= 0) {
                store<U64>(value3, 0, load<U64>(arg1, 0));
                store<U32>(value3, 8, load<U32>(arg1, 8));
                goto done12;
            }
            word1 = load<U32>(arg1, 0);
            initterminatedtext(value3, word1, load<U32>(arg1, 4));
            value2 = load<U32>(arg2, 12);
        done12:;
            store<F32>(value3, 12, load<F32>(arg1, 12));
            ++value5;
            word0 = value5;
        } while (word0 < value2);
    }
}

// 原函式 2563
void owners2563(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 allocatedblock2;
    U32 value8 = 0, word0;
    U32 allocatedblock;
    value8 = load<U32>(arg2, 68);
    if (value8) {
        value7 = load<U32>(arg2, 76);
        value5 = value7 + (value8 << 4);
        arg2 = 0u;
        do {
            value4 = value6;
            if (value4 >= arg2) {
                value3 = arg2 ? (arg2 << 1) : 64u;
                do {
                    arg2 = value3;
                    value3 = arg2 << 1;
                } while (arg2 <= value4);
                allocatedblock = allocblock(arg2);
                copydest = copymemory(allocatedblock, value2, value4);
                freeblock(value2);
                value2 = copydest;
            }
            value6 = value4 + 1u;
            store<U8>((value2 + value4), 0u, U32(load<U8>(value7, 0)));
            value7 = value7 + 16u;
            word0 = value7;
        } while (word0 != value5);
        value3 = 64u;
        do {
            arg2 = value3;
            value3 = arg2 << 1;
        } while (arg2 <= value4);
        allocatedblock2 = allocblock(arg2);
        store<U32>(arg1, 8, allocatedblock2);
        store<U32>(arg1, 4, arg2);
        store<U32>(arg1, 0, value6);
        value3 = (value8 - 1u) & 268435455u;
        arg1 = value3 + 1u;
        value4 = arg1 & 3u;
        value6 = 0u;
        arg2 = 0u;
        if (value3 >= 3u) {
            value3 = arg1 & 536870908u;
            do {
                store<U8>((arg2 + allocatedblock2), 0u, U32(load<U8>((arg2 + value2), 0u)));
                arg1 = arg2 | 1u;
                store<U8>((allocatedblock2 + arg1), 0u, U32(load<U8>((arg1 + value2), 0u)));
                arg1 = arg2 | 2u;
                store<U8>((allocatedblock2 + arg1), 0u, U32(load<U8>((arg1 + value2), 0u)));
                arg1 = arg2 | 3u;
                store<U8>((allocatedblock2 + arg1), 0u, U32(load<U8>((arg1 + value2), 0u)));
                arg2 = arg2 + 4u;
                word0 = arg2;
            } while (word0 != value3);
        }
        if (value4) {
            do {
                store<U8>((arg2 + allocatedblock2), 0u, U32(load<U8>((arg2 + value2), 0u)));
                ++arg2;
                ++value6;
                word0 = value6;
            } while (word0 != value4);
        }
        freeblock(value2);
        return;
    }
    store<U64>(arg1, 0, 0ull);
    store<U32>(arg1, 8, 0u);
    freeblock(0u);
}

// 原函式 2565
void owners2565(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, wide0;
    value7 = load<U32>(arg1, 12);
    value10 = load<U32>(arg1, 4);
    value8 = load<U32>(arg1, 0);
    value2 = (arg2 + 12u) & 4294967292u;
    value3 = newblock((value2 + (arg2 * 20u)));
    store<U32>(arg1, 0, value3);
    store<U32>(arg1, 4, (value2 + value3));
    store<U8>(((fillmemory(value3, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (!value7) goto branch2;
repeat3:;
    if (S32(U32(load<S8>((value6 + value8), 0u))) < 0) goto done4;
    value5 = value10 + (value6 * 20u);
    word0 = load<U32>(value5, 0);
    value3 = load<U8>(value5, 11);
    value2 = S32(S8(value3)) < 0;
    arg2 = value2 ? word0 : value5;
    word0 = load<U32>(value5, 4);
    value3 = value2 ? word0 : value3;
    word0 = value3;
    if (word0 < 4u) {
        value2 = value3;
        value4 = value2;
        word0 = value4;
        goto done5;
    }
    value4 = value3 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value2 = value3;
        goto done7;
    }
    value2 = load<U32>(arg2, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value3 * 1540483477u);
    arg2 = arg2 + 4u;
    value3 = value4;
done7:;
    if (value4 < 4u) goto done5;
    do {
        value4 = load<U32>(arg2, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(arg2, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        arg2 = arg2 + 8u;
        value3 = value3 - 8u;
        value4 = value3;
        word0 = value4;
    } while (value3 > 3u);
done5:;
    switch ((value4 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value2 = (U32(load<U8>(arg2, 2)) << 16) ^ value2;
done12:;
    value2 = (U32(load<U8>(arg2, 1)) << 8) ^ value2;
done11:;
    value2 = (value2 ^ U32(load<U8>(arg2, 0))) * 1540483477u;
done10:;
    value4 = load<U32>(arg1, 0);
    value9 = load<U32>(arg1, 12);
    arg2 = ((value2 >> 13) ^ value2) * 1540483477u;
    value11 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value2 = U32(((value11 >> (32ull & 63)) ^ value11));
    arg2 = value9 & (value2 >> 7);
    value11 = load<U64>((value4 + arg2), 0u);
    value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value11) {
        value3 = 0u;
        do {
            value3 = value3 + 8u;
            arg2 = (value3 + arg2) & value9;
            value11 = load<U64>((value4 + arg2), 0u);
            value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value11;
        } while (!wide0);
    }
    arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value9;
    value3 = value2 & 127u;
    store<U8>((value4 + arg2), 0u, value3);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(arg1, 12);
    store<U8>((word0 + ((value2 & 7u) + ((arg2 - 8u) & value2))), 1u, value3);
    arg2 = load<U32>(arg1, 4) + (arg2 * 20u);
    store<U64>(arg2, 0, load<U64>(value5, 0));
    store<U32>(arg2, 8, load<U32>(value5, 8));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>(arg2, 12, load<U64>(value5, 12));
    textview{value5}.release();
done4:;
    ++value6;
    word0 = value6;
    if (word0 != value7) goto repeat3;
    freeblock(value8);
branch2:;
}

// 原函式 2570
U32 owners2570(U32 arg1, U32 arg2, U32 arg3) {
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
        value13 = load<F32>(arg3, 0);
        if (real0 > (value13 + load<F32>(arg3, 8))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 4);
            if (real0 > (value13 + load<F32>(arg3, 12))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 4);
        if (real0 > (value13 + load<F32>(arg3, 12))) {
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
                value5 = owners2570(value3, arg2, word2);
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

// 原函式 2571
U32 owners2571(U32 arg1, U32 arg2, U32 arg3) {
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
        value13 = load<F32>(arg3, 0);
        if (real0 > (value13 + load<F32>(arg3, 8))) {
            real0 = load<F32>(value3, 4);
            value12 = real0 + (load<F32>(value3, 12) * 0.5f);
            real0 = value12;
            value13 = load<F32>(arg3, 4);
            if (real0 > (value13 + load<F32>(arg3, 12))) goto done6;
            if (!U32(value12 <= value13)) goto done5;
            arg1 = arg1 + 2u;
            goto done6;
        }
        if (!U32(value12 <= value13)) goto done5;
        real0 = load<F32>(value3, 4);
        value12 = real0 + (load<F32>(value3, 12) * 0.5f);
        real0 = value12;
        value13 = load<F32>(arg3, 4);
        if (real0 > (value13 + load<F32>(arg3, 12))) {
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
                value5 = owners2571(value3, arg2, word2);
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

// 原函式 2575
U32 owners2575(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, word0;
    value6 = load<U32>(input, 8);
    value7 = load<U32>(value6, 24);
    if (value7 != 4294967295u) {
        store<U32>((load<U32>(input, 32) + (value7 * 12u)), 0u, 0u);
        value2 = load<U32>(input, 40);
        word0 = value2;
        value8 = load<U32>(input, 36);
        value4 = value8 + 1u;
        if (word0 >= value4) {
            value3 = load<U32>(input, 44);
            goto done3;
        }
        value3 = value2 ? (value2 << 1) : 16u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value4);
        value5 = load<U32>(input, 44);
        value3 = allocblock((value2 << 2));
        copydest = copymemory(value3, value5, (value8 << 2));
        freeblock(value5);
        store<U32>(input, 44, copydest);
        store<U32>(input, 40, value2);
    done3:;
        store<U32>((value3 + (value8 << 2)), 0u, value7);
        store<U32>(input, 36, value4);
        store<U32>(value6, 24, 4294967295u);
    }
    owners999(value6, input);
    value3 = 0u;
    store<U32>(input, 36, 0u);
    freeblock(load<U32>(input, 44));
    value2 = load<U32>(input, 32);
    value4 = load<U32>(input, 24);
    if (value4) {
        value1 = value2;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                value1 = value1 + 12u;
                ++value3;
                word0 = value3;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 1073741823u) >= 3u) {
            value2 = value2 + (value4 * 12u);
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                store<U32>(value1, 12, 0u);
                freeblock(load<U32>(value1, 20));
                store<U32>(value1, 24, 0u);
                freeblock(load<U32>(value1, 32));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                value1 = value1 + 48u;
                word0 = value1;
            } while (word0 != value2);
        }
        value2 = load<U32>(input, 32);
    }
    store<U32>(input, 24, 0u);
    freeblock(value2);
    store<U32>(input, 12, 0u);
    freeblock(load<U32>(input, 20));
    store<U32>(input, 0, 0u);
    freeblock(load<U32>(input, 8));
    return input;
}

// 原函式 2579
void owners2579(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U64 value9 = 0;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value6 = load<U32>(arg1, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(arg1, 8);
        goto done2;
    }
    value3 = value2 ? (value2 << 1) : 1u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value7);
    value8 = load<U32>(arg1, 8);
    value4 = allocblock((value2 * 904u));
    if (value6) {
        value3 = 0u;
        do {
            value5 = value3 * 904u;
            word0 = value4 + value5;
            value5 = value5 + value8;
            indirect1616(word0, value5);
            word0 = indirect1288(value5);
            ++value3;
            word0 = value3;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value8);
    store<U32>(arg1, 8, value4);
    store<U32>(arg1, 4, value2);
done2:;
    value2 = load<U32>(arg2, 8);
    store<U32>(arg2, 8, 0u);
    value9 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    arg2 = value4 + (value6 * 904u);
    store<U8>(arg2, 40, 0u);
    store<U8>(arg2, 32, 1u);
    store<U32>(arg2, 8, value2);
    store<U64>(arg2, 0, value9);
    store<U8>(arg2, 900, 0u);
    store<U8>(arg2, 472, 0u);
    store<U8>(arg2, 468, 0u);
    store<U32>(arg1, 0, value7);
}

// 原函式 2580
void owners2580(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 allocatedblock4;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, frame = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, word0, word1, word2;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock5;
    F64 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, decimal0;
    F64 decimal1, decimal2, decimal3;
    U64 value27 = 0;
    frame = clientmem::pushframe(272);
    value5 = load<U32>(arg3, 0);
    if (value5 >= 3u) {
        value3 = 2u;
        do {
            value8 = load<U32>(arg2, 8);
            value7 = load<U32>(arg3, 8);
            value10 = value7 + (value6 << 2);
            value9 = load<U32>(value10, 4);
            value16 = value8 + (value9 << 3);
            value22 = F64(load<F32>(value16, 0));
            value10 = load<U32>(value10, 0);
            value11 = value8 + (value10 << 3);
            decimal0 = value22 - F64(load<F32>(value11, 0));
            value3 = load<U32>((value7 + (value3 << 2)), 0u);
            value8 = value8 + (value3 << 3);
            decimal1 = F64(load<F32>(value8, 4));
            value23 = F64(load<F32>(value16, 4));
            decimal0 = decimal0 * (decimal1 - value23);
            decimal1 = F64(load<F32>(value8, 0)) - value22;
            value22 = decimal0 - (decimal1 * (value23 - F64(load<F32>(value11, 4))));
            if (value22 != 0.0) {
                value5 = value22 < 0.0;
                value16 = value5 ? value3 : value9;
                value11 = value5 ? value9 : value3;
                value8 = value12 + 1u;
                if (value8 <= value4) {
                    value5 = value15;
                    goto done5;
                }
                value3 = value4 ? (value4 << 1) : 5u;
                do {
                    value4 = value3;
                    value3 = value4 << 1;
                } while (value4 < value8);
                value5 = allocblock((value4 * 12u));
                if (!value12) goto done8;
                value3 = 0u;
                if (value12 != 1u) {
                    value14 = value12 & 1u;
                    value13 = value12 & 4294967294u;
                    do {
                        value9 = value3 * 12u;
                        value7 = value5 + value9;
                        value9 = value9 + value15;
                        store<U32>(value7, 0, load<U32>(value9, 0));
                        store<U32>(value7, 4, load<U32>(value9, 4));
                        store<U32>(value7, 8, load<U32>(value9, 8));
                        store<U32>(value9, 8, 0u);
                        store<U64>(value9, 0, 0ull);
                        value9 = (value3 | 1u) * 12u;
                        value7 = value5 + value9;
                        value9 = value9 + value15;
                        store<U32>(value7, 0, load<U32>(value9, 0));
                        store<U32>(value7, 4, load<U32>(value9, 4));
                        store<U32>(value7, 8, load<U32>(value9, 8));
                        store<U32>(value9, 8, 0u);
                        store<U64>(value9, 0, 0ull);
                        value3 = value3 + 2u;
                        word0 = value3;
                    } while (word0 != value13);
                    if (!value14) goto done8;
                }
                value3 = value3 * 12u;
                value9 = value5 + value3;
                value3 = value3 + value15;
                store<U32>(value9, 0, load<U32>(value3, 0));
                store<U32>(value9, 4, load<U32>(value3, 4));
                store<U32>(value9, 8, load<U32>(value3, 8));
                store<U32>(value3, 8, 0u);
                store<U64>(value3, 0, 0ull);
            done8:;
                freeblock(value15);
                value15 = value5;
            done5:;
                value3 = value5 + (value12 * 12u);
                allocatedblock = allocblock(64u);
                store<U32>(value3, 8, allocatedblock);
                store<U32>(value3, 4, 16u);
                store<U32>(allocatedblock, 8, value11);
                store<U32>(allocatedblock, 4, value16);
                store<U32>(allocatedblock, 0, value10);
                store<U32>(value3, 0, 3u);
                value12 = value8;
                value5 = load<U32>(arg3, 0);
            }
            value3 = value6 + 5u;
            value6 = value6 + 3u;
        } while (value3 < value5);
    }
repeat12:;
    value6 = 0u;
    value4 = 0u;
    value9 = 0u;
    if (!value12) {
        store<U32>(arg1, 8, 0u);
        store<U64>(arg1, 0, 0ull);
        goto done11;
    }
repeat14:;
    arg3 = value9;
    value9 = arg3 + 1u;
    word0 = value9;
    if (word0 >= value12) goto done15;
    value14 = value15 + (arg3 * 12u);
    value7 = load<U32>(value14, 0);
    word0 = value7;
    if (!word0) goto done15;
    value16 = value9;
repeat16:;
    if (!value7) goto done17;
    value8 = value15 + (value16 * 12u);
    value13 = load<U32>(value8, 0);
    if (!value13) goto done17;
    value17 = load<U32>(value8, 8);
    value19 = load<U32>(value14, 8);
    value3 = 0u;
    do {
        value11 = value3 + 1u;
        value20 = value7 == value11;
        value21 = load<U32>((value19 + ((value20 ? 0u : value11) << 2)), 0u);
        value3 = load<U32>((value19 + (value3 << 2)), 0u);
        value10 = 0u;
        do {
            value5 = value10 + 1u;
            if (value21 == (load<U32>((value17 + (value10 << 2)), 0u))) {
                arg3 = 0u;
                word0 = U32(load<U32>(U32(value17 + U32(U32(U32(value5 == value13) ? 0u : value5) << 2)), 0u)) == value3;
                if (word0) goto done19;
            }
            value10 = value5;
            word0 = value10;
        } while (word0 != value13);
        value3 = value11;
    } while (!value20);
    goto done17;
done19:;
    do {
        value5 = arg3 + 1u;
        word0 = load<U32>(value14, 8);
        value13 = word0 + ((urem((arg3 + value11), value7)) << 2);
        if (arg3 >= value4) {
            value3 = value4 ? (value4 << 1) : 16u;
            do {
                value4 = value3;
                value3 = value4 << 1;
            } while (arg3 >= value4);
            allocatedblock2 = allocblock((value4 << 2));
            value3 = copymemory(allocatedblock2, value6, (arg3 << 2));
            freeblock(value6);
            value7 = load<U32>(value14, 0);
            value6 = value3;
        }
        store<U32>((value6 + (arg3 << 2)), 0u, load<U32>(value13, 0));
        arg3 = value5;
    } while (value5 < value7);
    value3 = load<U32>(value8, 0);
    word0 = value3;
    if (word0 < 3u) {
        goto done25;
    }
    value11 = value10 + 2u;
    value10 = 0u;
    do {
        word0 = load<U32>(value8, 8);
        value13 = word0 + ((urem((value10 + value11), value3)) << 2);
        arg3 = value5 + 1u;
        word0 = arg3;
        if (word0 > value4) {
            value3 = value4 ? (value4 << 1) : 16u;
            do {
                value4 = value3;
                value3 = value4 << 1;
            } while (arg3 > value4);
            allocatedblock3 = allocblock((value4 << 2));
            value7 = copymemory(allocatedblock3, value6, (value5 << 2));
            freeblock(value6);
            value6 = value7;
            value3 = load<U32>(value8, 0);
        }
        store<U32>((value6 + (value5 << 2)), 0u, load<U32>(value13, 0));
        value7 = value10 + 3u;
        value5 = arg3;
        ++value10;
    } while (value3 > value7);
done25:;
    value13 = value6 - 4u;
    value7 = load<U32>(arg2, 8);
    do {
        if (!(arg3 >= 4u)) goto branch32;
        value5 = arg3 - 1u;
        value3 = 0u;
        value10 = 1u;
    repeat33:;
        value11 = value6 + (value3 << 2);
        value17 = value7 + (load<U32>(value11, 0) << 3);
        value23 = F64(load<F32>(value17, 0));
        word2 = value6 + ((urem((value3 + value5), arg3)) << 2);
        value19 = value7 + (load<U32>(word2, 0) << 3);
        value22 = value23 - F64(load<F32>(value19, 0));
        ++value3;
        value20 = arg3 == value3;
        value21 = value7 + ((load<U32>((value6 + ((value20 ? 0u : value3) << 2)), 0u)) << 3);
        value23 = F64(load<F32>(value21, 0)) - value23;
        decimal0 = value22 * value23;
        value24 = F64(load<F32>(value17, 4));
        value25 = value24 - F64(load<F32>(value19, 4));
        decimal1 = value25;
        value24 = F64(load<F32>(value21, 4)) - value24;
        if ((decimal0 + (decimal1 * value24)) < 0.0) goto done34;
        value26 = (value22 * value24) - (value23 * value25);
        decimal0 = value26;
        decimal1 = (((value22 * value22) + (value25 * value25)) * 1e-08) * ((value23 * value23) + (value24 * value24));
        if (!U32((decimal0 * value26) <= decimal1)) goto done34;
        value3 = value11 + 4u;
        word0 = value3;
        arg3 = arg3 << 2;
        word2 = arg3;
        if (word0 != (value6 + word2)) {
            word0 = buffers447(value11, value3, (((arg3 + value13) - value11) & 4294967292u));
        }
        arg3 = value5;
    } while ((value10 & 1u));
    goto done30;
done34:;
    value10 = U32(arg3 > value3);
    if (!value20) goto repeat33;
branch32:;
    value5 = arg3;
done30:;
    if ((value5 - 9u) < 4294967290u) goto done17;
    value7 = value5 - 1u;
    arg3 = load<U32>(arg2, 8);
    value3 = 0u;
repeat36:;
    if (value3 != value5) {
        value10 = arg3 + ((load<U32>((value6 + (value3 << 2)), 0u)) << 3);
        value22 = F64(load<F32>(value10, 0));
        word2 = value6 + ((urem((value3 + value7), value5)) << 2);
        value11 = arg3 + (load<U32>(word2, 0) << 3);
        value23 = value22 - F64(load<F32>(value11, 0));
        ++value3;
        word2 = value6 + (urem(value3, value5) << 2);
        value13 = arg3 + (load<U32>(word2, 0) << 3);
        decimal1 = F64(load<F32>(value13, 4));
        value26 = F64(load<F32>(value10, 4));
        value25 = decimal1 - value26;
        value24 = F64(load<F32>(value13, 0)) - value22;
        value26 = value26 - F64(load<F32>(value11, 4));
        value22 = (value23 * value25) - (value24 * value26);
        if (!U32(((value23 * value24) + (value26 * value25)) < 0.0)) {
            decimal1 = (((value23 * value23) + (value26 * value26)) * 1e-08) * ((value24 * value24) + (value25 * value25));
            if ((value22 * value22) <= decimal1) goto done17;
            if (value22 <= 0.0) goto done17;
            goto repeat36;
        }
        if (!U32(value22 <= 0.0)) goto repeat36;
        goto done17;
    }
    store<U32>(value14, 0, 0u);
    freeblock(load<U32>(value14, 8));
    store<U32>(value14, 4, 0u);
    store<U32>(value14, 8, 0u);
    if (value5) {
        value3 = 16u;
        do {
            arg3 = value3;
            value3 = arg3 << 1;
        } while (arg3 < value5);
        allocatedblock4 = allocblock((arg3 << 2));
        store<U32>(value14, 4, arg3);
        store<U32>(value14, 8, allocatedblock4);
        store<U32>(value14, 0, value5);
        store<U32>(allocatedblock4, 0, load<U32>(value6, 0));
        if (value5 == 1u) goto done39;
        store<U32>(allocatedblock4, 4, load<U32>(value6, 4));
        if (value5 == 2u) goto done39;
        store<U32>(allocatedblock4, 8, load<U32>(value6, 8));
        if (value5 == 3u) goto done39;
        store<U32>(allocatedblock4, 12, load<U32>(value6, 12));
        if (value5 == 4u) goto done39;
        store<U32>(allocatedblock4, 16, load<U32>(value6, 16));
        if (value5 == 5u) goto done39;
        store<U32>(allocatedblock4, 20, load<U32>(value6, 20));
        if (value5 == 6u) goto done39;
        store<U32>(allocatedblock4, 24, load<U32>(value6, 24));
        if (value5 == 7u) goto done39;
        store<U32>(allocatedblock4, 28, load<U32>(value6, 28));
        goto done39;
    }
    store<U32>(value14, 0, 0u);
done39:;
    value4 = value8 + 12u;
    word0 = value4;
    arg3 = value15 + (value12 * 12u);
    word1 = arg3;
    if (word0 != word1) {
        do {
            store<U32>(value8, 0, 0u);
            freeblock(load<U32>(value8, 8));
            store<U32>(value8, 0, load<U32>(value8, 12));
            value27 = load<U64>(value8, 16);
            store<U32>(value8, 20, 0u);
            store<U64>(value8, 12, 0ull);
            store<U64>(value8, 4, value27);
            value8 = value4;
            value4 = value8 + 12u;
            word0 = value4;
        } while (word0 != arg3);
    }
    --value12;
    arg3 = value15 + (value12 * 12u);
    store<U32>(arg3, 0, 0u);
    freeblock(load<U32>(arg3, 8));
    freeblock(value6);
    goto repeat12;
done17:;
    ++value16;
    word0 = value16;
    if (word0 == value12) goto done15;
    value7 = load<U32>(value14, 0);
    goto repeat16;
done15:;
    if (value9 != value12) goto repeat14;
    freeblock(value6);
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    value12 = value15 + (value12 * 12u);
    value16 = frame + 144u;
    value3 = frame + 16u;
    value5 = 0u;
    value6 = 0u;
    value7 = 0u;
    value10 = value15;
    do {
        arg3 = load<U32>(value10, 0);
        store<U32>(frame, 8, arg3);
        if (!arg3) goto done45;
        value8 = load<U32>(arg2, 8);
        value9 = load<U32>(value10, 8);
        value4 = 0u;
        if (arg3 != 1u) {
            value11 = arg3 & 1u;
            value14 = arg3 & 4294967294u;
            do {
                value13 = value3 + (value4 << 4);
                value17 = value8 + ((load<U32>((value9 + (value4 << 2)), 0u)) << 3);
                store<F64>(value13, 0, F64(load<F32>(value17, 0)));
                store<F64>(value13, 8, F64(load<F32>(value17, 4)));
                value13 = value4 | 1u;
                value17 = value3 + (value13 << 4);
                value13 = value8 + ((load<U32>((value9 + (value13 << 2)), 0u)) << 3);
                store<F64>(value17, 0, F64(load<F32>(value13, 0)));
                store<F64>(value17, 8, F64(load<F32>(value13, 4)));
                value4 = value4 + 2u;
                word0 = value4;
            } while (word0 != value14);
            if (!value11) goto done45;
        }
        value11 = (frame + 8u) + (value4 << 4);
        value4 = value8 + ((load<U32>((value9 + (value4 << 2)), 0u)) << 3);
        store<F64>(value11, 8, F64(load<F32>(value4, 0)));
        store<F64>(value11, 16, F64(load<F32>(value4, 4)));
    done45:;
        value4 = buffers2569(value3, arg3);
        store<U32>(frame, 8, value4);
        arg3 = 0u;
        if (S32(value4) > 0) {
            do {
                value8 = arg3 << 4;
                value9 = value16 + value8;
                ++arg3;
                value11 = value3 + U32(U32(U32(S32(arg3) < S32(value4)) ? arg3 : 0u) << 4);
                decimal2 = load<F64>(value11, 8);
                value8 = value3 + value8;
                value22 = decimal2 - load<F64>(value8, 8);
                decimal3 = load<F64>(value11, 0);
                value23 = decimal3 - load<F64>(value8, 0);
                value25 = 1.0 / (F64((__builtin_sqrtf((F32(((value22 * value22) + (value23 * value23))))))));
                store<F64>(value9, 8, (value25 * (-value23)));
                store<F64>(value9, 0, (value22 * value25));
            } while (arg3 != value4);
        }
        if (value6 <= value7) {
            value4 = value6 ? (value6 << 1) : 1u;
            do {
                value6 = value4;
                value4 = value6 << 1;
            } while (value6 <= value7);
            allocatedblock5 = allocblock((value6 * 264u));
            arg3 = copymemory(allocatedblock5, value5, (value7 * 264u));
            freeblock(value5);
            store<U32>(arg1, 8, arg3);
            store<U32>(arg1, 4, value6);
            value5 = arg3;
        }
        word0 = copymemory((value5 + (value7 * 264u)), (frame + 8u), 264u);
        ++value7;
        store<U32>(arg1, 0, value7);
        value10 = value10 + 12u;
        word0 = value10;
    } while (word0 != value12);
    value4 = value15;
    do {
        store<U32>(value4, 0, 0u);
        freeblock(load<U32>(value4, 8));
        value4 = value4 + 12u;
        word0 = value4;
    } while (word0 != value12);
done11:;
    freeblock(value15);
    clientmem::popframe(frame, 272);
}

// 原函式 2581
void owners2581(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U64 value9 = 0, value10 = 0, value11 = 0;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value6 = load<U32>(arg1, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value2 ? (value2 << 1) : 1u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value7);
    value8 = load<U32>(arg1, 8);
    value3 = allocblock((value4 * 904u));
    if (value6) {
        value2 = 0u;
        do {
            value5 = value2 * 904u;
            word0 = value3 + value5;
            value5 = value5 + value8;
            indirect1616(word0, value5);
            word0 = indirect1288(value5);
            ++value2;
            word0 = value2;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value8);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, value4);
done2:;
    value9 = load<U64>(arg2, 8);
    value10 = load<U64>(arg2, 16);
    value11 = load<U64>(arg2, 24);
    value2 = value3 + (value6 * 904u);
    store<U64>(value2, 0, load<U64>(arg2, 0));
    store<U8>(value2, 40, 0u);
    store<U8>(value2, 32, 0u);
    store<U64>(value2, 24, value11);
    store<U64>(value2, 16, value10);
    store<U64>(value2, 8, value9);
    store<U8>(value2, 900, 0u);
    store<U8>(value2, 472, 0u);
    store<U8>(value2, 468, 0u);
    store<U32>(arg1, 0, value7);
}

// 原函式 2585
U32 owners2585(U32 arg1, U32 arg2, U32 arg3) {
    return (allocblock((arg2 * arg3)));
}

// 原函式 2590
void resizetextset(U32 base, U32 requested) {
    U32 mask, size, request, used, next, needed, entry;
    mask = load<U32>(base, 12);
    if (!(requested | mask)) goto finish;
    size = load<U32>(base, 8);
    used = size;
    if (!(requested | used)) {
        if (!mask) goto finish;
        requested = 0u;
        do {
            request = load<U32>(base, 0) + requested;
            if (S32(load<S8>(request, 0)) < 0) goto advance;
            entry = load<U32>(base, 4) + (requested * 12u);
            request = entry;
            if (S32(load<S8>(request, 11)) >= 0) goto advance;
            freeblock(load<U32>(entry, 0));
            mask = load<U32>(base, 12);
        advance:;
            ++requested;
            request = requested;
        } while (request != mask);
        freeblock(load<U32>(base, 0));
        store<U32>(base, 20, 0u);
        store<U32>(base, 12, 0u);
        store<U64>(base, 4, 0ull);
        store<U32>(base, 0, flatset::emptycontrol);
        return;
    }
    request = requested;
    needed = U32(requested < size) ? size : requested;
    next = 0xffffffffu >> (U32(__builtin_clzg(needed, 32)) & 31);
    requested = needed ? next : 1u;
    next = requested;
    if (U32(next <= mask) ? request : 0u) goto finish;
    rehashtextset(base, requested);
finish:;
}

// 原函式 2591
void owners2591(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6434024u, 0)) goto done2;
    input = load<U32>(6434020u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6434020u, 0, 4294967295u);
done2:;
    if (!load<U8>(6434016u, 0)) goto done3;
    input = load<U32>(6434008u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6433984u, 0)) & 1u)) goto done4;
    input = load<U32>(6433976u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6433908u, 0)) & 1u)) goto done5;
    input = load<U32>(6433900u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6433864u, 0)) & 1u)) goto done6;
    input = load<U32>(6433856u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2592
void owners2592(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6433592u, 0)) goto done2;
    input = load<U32>(6433588u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6433588u, 0, 4294967295u);
done2:;
    if (!load<U8>(6433584u, 0)) goto done3;
    input = load<U32>(6433576u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6433552u, 0)) & 1u)) goto done4;
    input = load<U32>(6433544u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6433476u, 0)) & 1u)) goto done5;
    input = load<U32>(6433468u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6433432u, 0)) & 1u)) goto done6;
    input = load<U32>(6433424u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2593
void owners2593(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6433160u, 0)) goto done2;
    input = load<U32>(6433156u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6433156u, 0, 4294967295u);
done2:;
    if (!load<U8>(6433152u, 0)) goto done3;
    input = load<U32>(6433144u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6433120u, 0)) & 1u)) goto done4;
    input = load<U32>(6433112u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6433044u, 0)) & 1u)) goto done5;
    input = load<U32>(6433036u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6433000u, 0)) & 1u)) goto done6;
    input = load<U32>(6432992u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!load<U8>(6432732u, 0)) goto done7;
    input = load<U32>(6432728u, 0);
    if (input == 4294967295u) goto done7;
    releasepathid(input);
    store<U32>(6432728u, 0, 4294967295u);
done7:;
    if (!load<U8>(6432724u, 0)) goto done8;
    input = load<U32>(6432716u, 0);
    if (!input) goto done8;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done8;
    indirect371((input + 4u));
    freeblock(input);
done8:;
    if (!(U32(load<U8>(6432692u, 0)) & 1u)) goto done9;
    input = load<U32>(6432684u, 0);
    if (!input) goto done9;
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6432616u, 0)) & 1u)) goto done10;
    input = load<U32>(6432608u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6432572u, 0)) & 1u)) goto done11;
    input = load<U32>(6432564u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!load<U8>(6432304u, 0)) goto done12;
    input = load<U32>(6432300u, 0);
    if (input == 4294967295u) goto done12;
    releasepathid(input);
    store<U32>(6432300u, 0, 4294967295u);
done12:;
    if (!load<U8>(6432296u, 0)) goto done13;
    input = load<U32>(6432288u, 0);
    if (!input) goto done13;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done13;
    indirect371((input + 4u));
    freeblock(input);
done13:;
    if (!(U32(load<U8>(6432264u, 0)) & 1u)) goto done14;
    input = load<U32>(6432256u, 0);
    if (!input) goto done14;
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6432188u, 0)) & 1u)) goto done15;
    input = load<U32>(6432180u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6432144u, 0)) & 1u)) goto done16;
    input = load<U32>(6432136u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!load<U8>(6431876u, 0)) goto done17;
    input = load<U32>(6431872u, 0);
    if (input == 4294967295u) goto done17;
    releasepathid(input);
    store<U32>(6431872u, 0, 4294967295u);
done17:;
    if (!load<U8>(6431868u, 0)) goto done18;
    input = load<U32>(6431860u, 0);
    if (!input) goto done18;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done18;
    indirect371((input + 4u));
    freeblock(input);
done18:;
    if (!(U32(load<U8>(6431836u, 0)) & 1u)) goto done19;
    input = load<U32>(6431828u, 0);
    if (!input) goto done19;
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6431760u, 0)) & 1u)) goto done20;
    input = load<U32>(6431752u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6431716u, 0)) & 1u)) goto done21;
    input = load<U32>(6431708u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!load<U8>(6431448u, 0)) goto done22;
    input = load<U32>(6431444u, 0);
    if (input == 4294967295u) goto done22;
    releasepathid(input);
    store<U32>(6431444u, 0, 4294967295u);
done22:;
    if (!load<U8>(6431440u, 0)) goto done23;
    input = load<U32>(6431432u, 0);
    if (!input) goto done23;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done23;
    indirect371((input + 4u));
    freeblock(input);
done23:;
    if (!(U32(load<U8>(6431408u, 0)) & 1u)) goto done24;
    input = load<U32>(6431400u, 0);
    if (!input) goto done24;
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6431332u, 0)) & 1u)) goto done25;
    input = load<U32>(6431324u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6431288u, 0)) & 1u)) goto done26;
    input = load<U32>(6431280u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
}

// 原函式 2596
void owners2596(U32 input) {
    textview{5440284u}.release();
    textview{5440272u}.release();
    textview{5440260u}.release();
}

// 原函式 2599
void owners2599(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4537036u);
    if (!load<U8>(input, 916)) goto done2;
    value1 = load<U32>(input, 912);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 912, 4294967295u);
done2:;
    if (!load<U8>(input, 908)) goto done3;
    value1 = load<U32>(input, 900);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 876)) & 1u)) goto done4;
    value1 = load<U32>(input, 868);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 800)) & 1u)) goto done5;
    value1 = load<U32>(input, 792);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 756)) & 1u)) goto done6;
    value1 = load<U32>(input, 748);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!load<U8>(input, 488)) goto done7;
    value1 = load<U32>(input, 484);
    if (value1 == 4294967295u) goto done7;
    releasepathid(value1);
    store<U32>(input, 484, 4294967295u);
done7:;
    if (!load<U8>(input, 480)) goto done8;
    value1 = load<U32>(input, 472);
    if (!value1) goto done8;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done8;
    indirect371((value1 + 4u));
    freeblock(value1);
done8:;
    if (!(U32(load<U8>(input, 448)) & 1u)) goto done9;
    value1 = load<U32>(input, 440);
    if (!value1) goto done9;
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 372)) & 1u)) goto done10;
    value1 = load<U32>(input, 364);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 328)) & 1u)) goto done11;
    value1 = load<U32>(input, 320);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    freeblock(input);
}

// 原函式 2600
U32 owners2600(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4537036u);
    if (!load<U8>(input, 916)) goto done2;
    value1 = load<U32>(input, 912);
    if (value1 == 4294967295u) goto done2;
    releasepathid(value1);
    store<U32>(input, 912, 4294967295u);
done2:;
    if (!load<U8>(input, 908)) goto done3;
    value1 = load<U32>(input, 900);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done3;
    indirect371((value1 + 4u));
    freeblock(value1);
done3:;
    if (!(U32(load<U8>(input, 876)) & 1u)) goto done4;
    value1 = load<U32>(input, 868);
    if (!value1) goto done4;
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 800)) & 1u)) goto done5;
    value1 = load<U32>(input, 792);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 756)) & 1u)) goto done6;
    value1 = load<U32>(input, 748);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!load<U8>(input, 488)) goto done7;
    value1 = load<U32>(input, 484);
    if (value1 == 4294967295u) goto done7;
    releasepathid(value1);
    store<U32>(input, 484, 4294967295u);
done7:;
    if (!load<U8>(input, 480)) goto done8;
    value1 = load<U32>(input, 472);
    if (!value1) goto done8;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done8;
    indirect371((value1 + 4u));
    freeblock(value1);
done8:;
    if (!(U32(load<U8>(input, 448)) & 1u)) goto done9;
    value1 = load<U32>(input, 440);
    if (!value1) goto done9;
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 372)) & 1u)) goto done10;
    value1 = load<U32>(input, 364);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 328)) & 1u)) goto done11;
    value1 = load<U32>(input, 320);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    return input;
}

// 原函式 2602
void owners2602(U32 input) {
    U32 value1 = 0;
    store<U32>(5440144u, 0, 0u);
    freeblock(load<U32>(5440152u, 0));
    if (!load<U8>(5440140u, 0)) goto done2;
    if (!load<U8>(5440136u, 0)) goto done3;
    input = load<U32>(5440132u, 0);
    if (input == 4294967295u) goto done3;
    releasepathid(input);
    store<U32>(5440132u, 0, 4294967295u);
done3:;
    if (!load<U8>(5440128u, 0)) goto done4;
    input = load<U32>(5440120u, 0);
    if (!input) goto done4;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done4;
    indirect371((input + 4u));
    freeblock(input);
done4:;
    if (!(U32(load<U8>(5440096u, 0)) & 1u)) goto done5;
    input = load<U32>(5440088u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(5440020u, 0)) & 1u)) goto done6;
    input = load<U32>(5440012u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!(U32(load<U8>(5439976u, 0)) & 1u)) goto done2;
    input = load<U32>(5439968u, 0);
    if (!input) goto done2;
    freeblock(input);
done2:;
    freeblock(load<U32>(5438168u, 0));
    store<U64>(5438160u, 0, 0ull);
    store<U32>(5438168u, 0, 0u);
    store<U32>(5438148u, 0, 0u);
    freeblock(load<U32>(5438156u, 0));
    store<U32>(5438136u, 0, 0u);
    freeblock(load<U32>(5438144u, 0));
    store<U32>(5438124u, 0, 0u);
    freeblock(load<U32>(5438132u, 0));
}

// 原函式 2606
void owners2606(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4537428u);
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
    freeblock(input);
}

// 原函式 2607
U32 owners2607(U32 input) {
    U32 value1 = 0, value2 = 0;
    store<U32>(input, 0, 4537428u);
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
    return input;
}

// 原函式 2608
void owners2608(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6435376u, 0)) goto done2;
    input = load<U32>(6435372u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6435372u, 0, 4294967295u);
done2:;
    if (!load<U8>(6435368u, 0)) goto done3;
    input = load<U32>(6435360u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6435336u, 0)) & 1u)) goto done4;
    input = load<U32>(6435328u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6435260u, 0)) & 1u)) goto done5;
    input = load<U32>(6435252u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6435216u, 0)) & 1u)) goto done6;
    input = load<U32>(6435208u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2616
void owners2616(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6436272u, 0)) goto done2;
    input = load<U32>(6436268u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6436268u, 0, 4294967295u);
done2:;
    if (!load<U8>(6436264u, 0)) goto done3;
    input = load<U32>(6436256u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6436232u, 0)) & 1u)) goto done4;
    input = load<U32>(6436224u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6436156u, 0)) & 1u)) goto done5;
    input = load<U32>(6436148u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6436112u, 0)) & 1u)) goto done6;
    input = load<U32>(6436104u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2617
void owners2617(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6435840u, 0)) goto done2;
    input = load<U32>(6435836u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6435836u, 0, 4294967295u);
done2:;
    if (!load<U8>(6435832u, 0)) goto done3;
    input = load<U32>(6435824u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6435800u, 0)) & 1u)) goto done4;
    input = load<U32>(6435792u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6435724u, 0)) & 1u)) goto done5;
    input = load<U32>(6435716u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6435680u, 0)) & 1u)) goto done6;
    input = load<U32>(6435672u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2625
void owners2625(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6437160u, 0)) goto done2;
    input = load<U32>(6437156u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6437156u, 0, 4294967295u);
done2:;
    if (!load<U8>(6437152u, 0)) goto done3;
    input = load<U32>(6437144u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6437120u, 0)) & 1u)) goto done4;
    input = load<U32>(6437112u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6437044u, 0)) & 1u)) goto done5;
    input = load<U32>(6437036u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6437000u, 0)) & 1u)) goto done6;
    input = load<U32>(6436992u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2626
void owners2626(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6436728u, 0)) goto done2;
    input = load<U32>(6436724u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6436724u, 0, 4294967295u);
done2:;
    if (!load<U8>(6436720u, 0)) goto done3;
    input = load<U32>(6436712u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6436688u, 0)) & 1u)) goto done4;
    input = load<U32>(6436680u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6436612u, 0)) & 1u)) goto done5;
    input = load<U32>(6436604u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6436568u, 0)) & 1u)) goto done6;
    input = load<U32>(6436560u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2629
void owners2629(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6437608u, 0)) goto done2;
    input = load<U32>(6437604u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6437604u, 0, 4294967295u);
done2:;
    if (!load<U8>(6437600u, 0)) goto done3;
    input = load<U32>(6437592u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6437568u, 0)) & 1u)) goto done4;
    input = load<U32>(6437560u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6437492u, 0)) & 1u)) goto done5;
    input = load<U32>(6437484u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6437448u, 0)) & 1u)) goto done6;
    input = load<U32>(6437440u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2636
void owners2636(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6438944u, 0)) goto done2;
    input = load<U32>(6438940u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6438940u, 0, 4294967295u);
done2:;
    if (!load<U8>(6438936u, 0)) goto done3;
    input = load<U32>(6438928u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6438904u, 0)) & 1u)) goto done4;
    input = load<U32>(6438896u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6438828u, 0)) & 1u)) goto done5;
    input = load<U32>(6438820u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6438784u, 0)) & 1u)) goto done6;
    input = load<U32>(6438776u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2637
void owners2637(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6438512u, 0)) goto done2;
    input = load<U32>(6438508u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6438508u, 0, 4294967295u);
done2:;
    if (!load<U8>(6438504u, 0)) goto done3;
    input = load<U32>(6438496u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6438472u, 0)) & 1u)) goto done4;
    input = load<U32>(6438464u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6438396u, 0)) & 1u)) goto done5;
    input = load<U32>(6438388u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6438352u, 0)) & 1u)) goto done6;
    input = load<U32>(6438344u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2638
void owners2638(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6438080u, 0)) goto done2;
    input = load<U32>(6438076u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6438076u, 0, 4294967295u);
done2:;
    if (!load<U8>(6438072u, 0)) goto done3;
    input = load<U32>(6438064u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6438040u, 0)) & 1u)) goto done4;
    input = load<U32>(6438032u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6437964u, 0)) & 1u)) goto done5;
    input = load<U32>(6437956u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6437920u, 0)) & 1u)) goto done6;
    input = load<U32>(6437912u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2641
void owners2641(U32 input) {
    if (load<U32>(5401444u, 0)) {
        freeblock(load<U32>(5401432u, 0));
        store<U32>(5401432u, 0, 4430128u);
        store<U32>(5401436u, 0, 0u);
        store<U32>(5401440u, 0, 0u);
        store<U32>(5401444u, 0, 0u);
        store<U32>(5401448u, 0, 0u);
    }
}

// 原函式 2642
void owners2642(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6442832u, 0)) goto done2;
    input = load<U32>(6442828u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6442828u, 0, 4294967295u);
done2:;
    if (!load<U8>(6442824u, 0)) goto done3;
    input = load<U32>(6442816u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6442792u, 0)) & 1u)) goto done4;
    input = load<U32>(6442784u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6442716u, 0)) & 1u)) goto done5;
    input = load<U32>(6442708u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6442672u, 0)) & 1u)) goto done6;
    input = load<U32>(6442664u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2643
void owners2643(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6442400u, 0)) goto done2;
    input = load<U32>(6442396u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6442396u, 0, 4294967295u);
done2:;
    if (!load<U8>(6442392u, 0)) goto done3;
    input = load<U32>(6442384u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6442360u, 0)) & 1u)) goto done4;
    input = load<U32>(6442352u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6442284u, 0)) & 1u)) goto done5;
    input = load<U32>(6442276u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6442240u, 0)) & 1u)) goto done6;
    input = load<U32>(6442232u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2644
void owners2644(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6441968u, 0)) goto done2;
    input = load<U32>(6441964u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6441964u, 0, 4294967295u);
done2:;
    if (!load<U8>(6441960u, 0)) goto done3;
    input = load<U32>(6441952u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6441928u, 0)) & 1u)) goto done4;
    input = load<U32>(6441920u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6441852u, 0)) & 1u)) goto done5;
    input = load<U32>(6441844u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6441808u, 0)) & 1u)) goto done6;
    input = load<U32>(6441800u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2645
void owners2645(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6441536u, 0)) goto done2;
    input = load<U32>(6441532u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6441532u, 0, 4294967295u);
done2:;
    if (!load<U8>(6441528u, 0)) goto done3;
    input = load<U32>(6441520u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6441496u, 0)) & 1u)) goto done4;
    input = load<U32>(6441488u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6441420u, 0)) & 1u)) goto done5;
    input = load<U32>(6441412u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6441376u, 0)) & 1u)) goto done6;
    input = load<U32>(6441368u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2646
void owners2646(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6441104u, 0)) goto done2;
    input = load<U32>(6441100u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6441100u, 0, 4294967295u);
done2:;
    if (!load<U8>(6441096u, 0)) goto done3;
    input = load<U32>(6441088u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6441064u, 0)) & 1u)) goto done4;
    input = load<U32>(6441056u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6440988u, 0)) & 1u)) goto done5;
    input = load<U32>(6440980u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6440944u, 0)) & 1u)) goto done6;
    input = load<U32>(6440936u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2647
void owners2647(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6440672u, 0)) goto done2;
    input = load<U32>(6440668u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6440668u, 0, 4294967295u);
done2:;
    if (!load<U8>(6440664u, 0)) goto done3;
    input = load<U32>(6440656u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6440632u, 0)) & 1u)) goto done4;
    input = load<U32>(6440624u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6440556u, 0)) & 1u)) goto done5;
    input = load<U32>(6440548u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6440512u, 0)) & 1u)) goto done6;
    input = load<U32>(6440504u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2648
void owners2648(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6440240u, 0)) goto done2;
    input = load<U32>(6440236u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6440236u, 0, 4294967295u);
done2:;
    if (!load<U8>(6440232u, 0)) goto done3;
    input = load<U32>(6440224u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6440200u, 0)) & 1u)) goto done4;
    input = load<U32>(6440192u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6440124u, 0)) & 1u)) goto done5;
    input = load<U32>(6440116u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6440080u, 0)) & 1u)) goto done6;
    input = load<U32>(6440072u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2649
void owners2649(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6439808u, 0)) goto done2;
    input = load<U32>(6439804u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6439804u, 0, 4294967295u);
done2:;
    if (!load<U8>(6439800u, 0)) goto done3;
    input = load<U32>(6439792u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6439768u, 0)) & 1u)) goto done4;
    input = load<U32>(6439760u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6439692u, 0)) & 1u)) goto done5;
    input = load<U32>(6439684u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6439648u, 0)) & 1u)) goto done6;
    input = load<U32>(6439640u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2650
void owners2650(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6439376u, 0)) goto done2;
    input = load<U32>(6439372u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6439372u, 0, 4294967295u);
done2:;
    if (!load<U8>(6439368u, 0)) goto done3;
    input = load<U32>(6439360u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6439336u, 0)) & 1u)) goto done4;
    input = load<U32>(6439328u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6439260u, 0)) & 1u)) goto done5;
    input = load<U32>(6439252u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6439216u, 0)) & 1u)) goto done6;
    input = load<U32>(6439208u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2652
void owners2652(U32 input) {
    store<U32>(5338760u, 0, 0u);
    freeblock(load<U32>(5338768u, 0));
}

// 原函式 2656
void owners2656(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6444568u, 0)) goto done2;
    input = load<U32>(6444564u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6444564u, 0, 4294967295u);
done2:;
    if (!load<U8>(6444560u, 0)) goto done3;
    input = load<U32>(6444552u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6444528u, 0)) & 1u)) goto done4;
    input = load<U32>(6444520u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6444452u, 0)) & 1u)) goto done5;
    input = load<U32>(6444444u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6444408u, 0)) & 1u)) goto done6;
    input = load<U32>(6444400u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2657
void owners2657(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6444136u, 0)) goto done2;
    input = load<U32>(6444132u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6444132u, 0, 4294967295u);
done2:;
    if (!load<U8>(6444128u, 0)) goto done3;
    input = load<U32>(6444120u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6444096u, 0)) & 1u)) goto done4;
    input = load<U32>(6444088u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6444020u, 0)) & 1u)) goto done5;
    input = load<U32>(6444012u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6443976u, 0)) & 1u)) goto done6;
    input = load<U32>(6443968u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2658
void owners2658(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6443704u, 0)) goto done2;
    input = load<U32>(6443700u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6443700u, 0, 4294967295u);
done2:;
    if (!load<U8>(6443696u, 0)) goto done3;
    input = load<U32>(6443688u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6443664u, 0)) & 1u)) goto done4;
    input = load<U32>(6443656u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6443588u, 0)) & 1u)) goto done5;
    input = load<U32>(6443580u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6443544u, 0)) & 1u)) goto done6;
    input = load<U32>(6443536u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2659
void owners2659(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6443272u, 0)) goto done2;
    input = load<U32>(6443268u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6443268u, 0, 4294967295u);
done2:;
    if (!load<U8>(6443264u, 0)) goto done3;
    input = load<U32>(6443256u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6443232u, 0)) & 1u)) goto done4;
    input = load<U32>(6443224u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6443156u, 0)) & 1u)) goto done5;
    input = load<U32>(6443148u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6443112u, 0)) & 1u)) goto done6;
    input = load<U32>(6443104u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2664
void owners2664(U32 input) {
    if (load<U32>(4649496u, 0)) {
        freeblock(load<U32>(4649484u, 0));
        store<U32>(4649484u, 0, 4428448u);
        store<U32>(4649488u, 0, 0u);
        store<U32>(4649492u, 0, 0u);
        store<U32>(4649496u, 0, 0u);
        store<U32>(4649500u, 0, 0u);
    }
}

// 原函式 2667
void owners2667(U32 input) {
    textview{6444596u}.release();
}

// 原函式 2671
void owners2671(U32 input) {
    if (!load<U8>(5325464u, 0)) goto done2;
    textview{5325448u}.release();
done2:;
}

// 原函式 2673
void owners2673(U32 input) {
    store<U32>(input, 0, 4540320u);
    owners805((input + 56u));
    freeblock(input);
}

// 原函式 2676
void owners2676(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6389660u, 0)) goto done2;
    input = load<U32>(6389656u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6389656u, 0, 4294967295u);
done2:;
    if (!load<U8>(6389652u, 0)) goto done3;
    input = load<U32>(6389644u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6389620u, 0)) & 1u)) goto done4;
    input = load<U32>(6389612u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6389544u, 0)) & 1u)) goto done5;
    input = load<U32>(6389536u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6389500u, 0)) & 1u)) goto done6;
    input = load<U32>(6389492u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2677
void owners2677(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6389228u, 0)) goto done2;
    input = load<U32>(6389224u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6389224u, 0, 4294967295u);
done2:;
    if (!load<U8>(6389220u, 0)) goto done3;
    input = load<U32>(6389212u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6389188u, 0)) & 1u)) goto done4;
    input = load<U32>(6389180u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6389112u, 0)) & 1u)) goto done5;
    input = load<U32>(6389104u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6389068u, 0)) & 1u)) goto done6;
    input = load<U32>(6389060u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2678
void owners2678(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6446348u, 0)) goto done2;
    input = load<U32>(6446344u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6446344u, 0, 4294967295u);
done2:;
    if (!load<U8>(6446340u, 0)) goto done3;
    input = load<U32>(6446332u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6446308u, 0)) & 1u)) goto done4;
    input = load<U32>(6446300u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6446232u, 0)) & 1u)) goto done5;
    input = load<U32>(6446224u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6446188u, 0)) & 1u)) goto done6;
    input = load<U32>(6446180u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2679
void owners2679(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6445916u, 0)) goto done2;
    input = load<U32>(6445912u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6445912u, 0, 4294967295u);
done2:;
    if (!load<U8>(6445908u, 0)) goto done3;
    input = load<U32>(6445900u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6445876u, 0)) & 1u)) goto done4;
    input = load<U32>(6445868u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6445800u, 0)) & 1u)) goto done5;
    input = load<U32>(6445792u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6445756u, 0)) & 1u)) goto done6;
    input = load<U32>(6445748u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2680
void owners2680(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6445484u, 0)) goto done2;
    input = load<U32>(6445480u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6445480u, 0, 4294967295u);
done2:;
    if (!load<U8>(6445476u, 0)) goto done3;
    input = load<U32>(6445468u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6445444u, 0)) & 1u)) goto done4;
    input = load<U32>(6445436u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6445368u, 0)) & 1u)) goto done5;
    input = load<U32>(6445360u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6445324u, 0)) & 1u)) goto done6;
    input = load<U32>(6445316u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2681
void owners2681(U32 input) {
    if (load<U32>(5319104u, 0)) {
        freeblock(load<U32>(5319092u, 0));
        store<U32>(5319092u, 0, 4429440u);
        store<U32>(5319096u, 0, 0u);
        store<U32>(5319100u, 0, 0u);
        store<U32>(5319104u, 0, 0u);
        store<U32>(5319108u, 0, 0u);
    }
}

// 原函式 2682
void owners2682(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6445052u, 0)) goto done2;
    input = load<U32>(6445048u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6445048u, 0, 4294967295u);
done2:;
    if (!load<U8>(6445044u, 0)) goto done3;
    input = load<U32>(6445036u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6445012u, 0)) & 1u)) goto done4;
    input = load<U32>(6445004u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6444936u, 0)) & 1u)) goto done5;
    input = load<U32>(6444928u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6444892u, 0)) & 1u)) goto done6;
    input = load<U32>(6444884u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2686
void owners2686(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6321952u, 0)) goto done2;
    input = load<U32>(6321948u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6321948u, 0, 4294967295u);
done2:;
    if (!load<U8>(6321944u, 0)) goto done3;
    input = load<U32>(6321936u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6321912u, 0)) & 1u)) goto done4;
    input = load<U32>(6321904u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6321836u, 0)) & 1u)) goto done5;
    input = load<U32>(6321828u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6321792u, 0)) & 1u)) goto done6;
    input = load<U32>(6321784u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2687
void owners2687(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6321520u, 0)) goto done2;
    input = load<U32>(6321516u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6321516u, 0, 4294967295u);
done2:;
    if (!load<U8>(6321512u, 0)) goto done3;
    input = load<U32>(6321504u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6321480u, 0)) & 1u)) goto done4;
    input = load<U32>(6321472u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6321404u, 0)) & 1u)) goto done5;
    input = load<U32>(6321396u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6321360u, 0)) & 1u)) goto done6;
    input = load<U32>(6321352u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2688
void owners2688(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6321088u, 0)) goto done2;
    input = load<U32>(6321084u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6321084u, 0, 4294967295u);
done2:;
    if (!load<U8>(6321080u, 0)) goto done3;
    input = load<U32>(6321072u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6321048u, 0)) & 1u)) goto done4;
    input = load<U32>(6321040u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6320972u, 0)) & 1u)) goto done5;
    input = load<U32>(6320964u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6320928u, 0)) & 1u)) goto done6;
    input = load<U32>(6320920u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2689
void owners2689(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6320656u, 0)) goto done2;
    input = load<U32>(6320652u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6320652u, 0, 4294967295u);
done2:;
    if (!load<U8>(6320648u, 0)) goto done3;
    input = load<U32>(6320640u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6320616u, 0)) & 1u)) goto done4;
    input = load<U32>(6320608u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6320540u, 0)) & 1u)) goto done5;
    input = load<U32>(6320532u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6320496u, 0)) & 1u)) goto done6;
    input = load<U32>(6320488u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2690
void owners2690(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6320224u, 0)) goto done2;
    input = load<U32>(6320220u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6320220u, 0, 4294967295u);
done2:;
    if (!load<U8>(6320216u, 0)) goto done3;
    input = load<U32>(6320208u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6320184u, 0)) & 1u)) goto done4;
    input = load<U32>(6320176u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6320108u, 0)) & 1u)) goto done5;
    input = load<U32>(6320100u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6320064u, 0)) & 1u)) goto done6;
    input = load<U32>(6320056u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2691
void owners2691(U32 input) {
    U32 word0;
    input = 5315584u;
    do {
        if (S32(U32(load<S8>((input - 9u), 0u))) < 0) {
            freeblock((load<U32>((input - 20u), 0u)));
        }
        if (S32(U32(load<S8>((input - 37u), 0u))) < 0) {
            freeblock((load<U32>((input - 48u), 0u)));
        }
        input = input - 80u;
        word0 = input;
    } while (word0 != 5311984u);
}

// 原函式 2692
void owners2692(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6319792u, 0)) goto done2;
    input = load<U32>(6319788u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6319788u, 0, 4294967295u);
done2:;
    if (!load<U8>(6319784u, 0)) goto done3;
    input = load<U32>(6319776u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6319752u, 0)) & 1u)) goto done4;
    input = load<U32>(6319744u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6319676u, 0)) & 1u)) goto done5;
    input = load<U32>(6319668u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6319632u, 0)) & 1u)) goto done6;
    input = load<U32>(6319624u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2693
void owners2693(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6455884u, 0)) goto done2;
    input = load<U32>(6455880u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6455880u, 0, 4294967295u);
done2:;
    if (!load<U8>(6455876u, 0)) goto done3;
    input = load<U32>(6455868u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6455844u, 0)) & 1u)) goto done4;
    input = load<U32>(6455836u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6455768u, 0)) & 1u)) goto done5;
    input = load<U32>(6455760u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6455724u, 0)) & 1u)) goto done6;
    input = load<U32>(6455716u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2694
void owners2694(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6455452u, 0)) goto done2;
    input = load<U32>(6455448u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6455448u, 0, 4294967295u);
done2:;
    if (!load<U8>(6455444u, 0)) goto done3;
    input = load<U32>(6455436u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6455412u, 0)) & 1u)) goto done4;
    input = load<U32>(6455404u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6455336u, 0)) & 1u)) goto done5;
    input = load<U32>(6455328u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6455292u, 0)) & 1u)) goto done6;
    input = load<U32>(6455284u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2695
void owners2695(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6455020u, 0)) goto done2;
    if (!load<U8>(6455016u, 0)) goto done3;
    input = load<U32>(6455012u, 0);
    if (input == 4294967295u) goto done3;
    releasepathid(input);
    store<U32>(6455012u, 0, 4294967295u);
done3:;
    if (!load<U8>(6455008u, 0)) goto done4;
    input = load<U32>(6455000u, 0);
    if (!input) goto done4;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done4;
    indirect371((input + 4u));
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6454976u, 0)) & 1u)) goto done5;
    input = load<U32>(6454968u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6454900u, 0)) & 1u)) goto done6;
    input = load<U32>(6454892u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!(U32(load<U8>(6454856u, 0)) & 1u)) goto done2;
    input = load<U32>(6454848u, 0);
    if (!input) goto done2;
    freeblock(input);
done2:;
    if (!load<U8>(6454588u, 0)) goto done7;
    if (!load<U8>(6454584u, 0)) goto done8;
    input = load<U32>(6454580u, 0);
    if (input == 4294967295u) goto done8;
    releasepathid(input);
    store<U32>(6454580u, 0, 4294967295u);
done8:;
    if (!load<U8>(6454576u, 0)) goto done9;
    input = load<U32>(6454568u, 0);
    if (!input) goto done9;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done9;
    indirect371((input + 4u));
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6454544u, 0)) & 1u)) goto done10;
    input = load<U32>(6454536u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6454468u, 0)) & 1u)) goto done11;
    input = load<U32>(6454460u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!(U32(load<U8>(6454424u, 0)) & 1u)) goto done7;
    input = load<U32>(6454416u, 0);
    if (!input) goto done7;
    freeblock(input);
done7:;
    if (!load<U8>(6454156u, 0)) goto done12;
    if (!load<U8>(6454152u, 0)) goto done13;
    input = load<U32>(6454148u, 0);
    if (input == 4294967295u) goto done13;
    releasepathid(input);
    store<U32>(6454148u, 0, 4294967295u);
done13:;
    if (!load<U8>(6454144u, 0)) goto done14;
    input = load<U32>(6454136u, 0);
    if (!input) goto done14;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done14;
    indirect371((input + 4u));
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6454112u, 0)) & 1u)) goto done15;
    input = load<U32>(6454104u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6454036u, 0)) & 1u)) goto done16;
    input = load<U32>(6454028u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!(U32(load<U8>(6453992u, 0)) & 1u)) goto done12;
    input = load<U32>(6453984u, 0);
    if (!input) goto done12;
    freeblock(input);
done12:;
    if (!load<U8>(6453724u, 0)) goto done17;
    if (!load<U8>(6453720u, 0)) goto done18;
    input = load<U32>(6453716u, 0);
    if (input == 4294967295u) goto done18;
    releasepathid(input);
    store<U32>(6453716u, 0, 4294967295u);
done18:;
    if (!load<U8>(6453712u, 0)) goto done19;
    input = load<U32>(6453704u, 0);
    if (!input) goto done19;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done19;
    indirect371((input + 4u));
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6453680u, 0)) & 1u)) goto done20;
    input = load<U32>(6453672u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6453604u, 0)) & 1u)) goto done21;
    input = load<U32>(6453596u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!(U32(load<U8>(6453560u, 0)) & 1u)) goto done17;
    input = load<U32>(6453552u, 0);
    if (!input) goto done17;
    freeblock(input);
done17:;
    if (!load<U8>(6453292u, 0)) goto done22;
    if (!load<U8>(6453288u, 0)) goto done23;
    input = load<U32>(6453284u, 0);
    if (input == 4294967295u) goto done23;
    releasepathid(input);
    store<U32>(6453284u, 0, 4294967295u);
done23:;
    if (!load<U8>(6453280u, 0)) goto done24;
    input = load<U32>(6453272u, 0);
    if (!input) goto done24;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done24;
    indirect371((input + 4u));
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6453248u, 0)) & 1u)) goto done25;
    input = load<U32>(6453240u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6453172u, 0)) & 1u)) goto done26;
    input = load<U32>(6453164u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!(U32(load<U8>(6453128u, 0)) & 1u)) goto done22;
    input = load<U32>(6453120u, 0);
    if (!input) goto done22;
    freeblock(input);
done22:;
    if (!load<U8>(6452860u, 0)) goto done27;
    if (!load<U8>(6452856u, 0)) goto done28;
    input = load<U32>(6452852u, 0);
    if (input == 4294967295u) goto done28;
    releasepathid(input);
    store<U32>(6452852u, 0, 4294967295u);
done28:;
    if (!load<U8>(6452848u, 0)) goto done29;
    input = load<U32>(6452840u, 0);
    if (!input) goto done29;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done29;
    indirect371((input + 4u));
    freeblock(input);
done29:;
    if (!(U32(load<U8>(6452816u, 0)) & 1u)) goto done30;
    input = load<U32>(6452808u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(6452740u, 0)) & 1u)) goto done31;
    input = load<U32>(6452732u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
    if (!(U32(load<U8>(6452696u, 0)) & 1u)) goto done27;
    input = load<U32>(6452688u, 0);
    if (!input) goto done27;
    freeblock(input);
done27:;
    if (!load<U8>(6452428u, 0)) goto done32;
    if (!load<U8>(6452424u, 0)) goto done33;
    input = load<U32>(6452420u, 0);
    if (input == 4294967295u) goto done33;
    releasepathid(input);
    store<U32>(6452420u, 0, 4294967295u);
done33:;
    if (!load<U8>(6452416u, 0)) goto done34;
    input = load<U32>(6452408u, 0);
    if (!input) goto done34;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done34;
    indirect371((input + 4u));
    freeblock(input);
done34:;
    if (!(U32(load<U8>(6452384u, 0)) & 1u)) goto done35;
    input = load<U32>(6452376u, 0);
    if (!input) goto done35;
    freeblock(input);
done35:;
    if (!(U32(load<U8>(6452308u, 0)) & 1u)) goto done36;
    input = load<U32>(6452300u, 0);
    if (!input) goto done36;
    freeblock(input);
done36:;
    if (!(U32(load<U8>(6452264u, 0)) & 1u)) goto done32;
    input = load<U32>(6452256u, 0);
    if (!input) goto done32;
    freeblock(input);
done32:;
    if (!load<U8>(6451996u, 0)) goto done37;
    if (!load<U8>(6451992u, 0)) goto done38;
    input = load<U32>(6451988u, 0);
    if (input == 4294967295u) goto done38;
    releasepathid(input);
    store<U32>(6451988u, 0, 4294967295u);
done38:;
    if (!load<U8>(6451984u, 0)) goto done39;
    input = load<U32>(6451976u, 0);
    if (!input) goto done39;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done39;
    indirect371((input + 4u));
    freeblock(input);
done39:;
    if (!(U32(load<U8>(6451952u, 0)) & 1u)) goto done40;
    input = load<U32>(6451944u, 0);
    if (!input) goto done40;
    freeblock(input);
done40:;
    if (!(U32(load<U8>(6451876u, 0)) & 1u)) goto done41;
    input = load<U32>(6451868u, 0);
    if (!input) goto done41;
    freeblock(input);
done41:;
    if (!(U32(load<U8>(6451832u, 0)) & 1u)) goto done37;
    input = load<U32>(6451824u, 0);
    if (!input) goto done37;
    freeblock(input);
done37:;
    if (!load<U8>(6451564u, 0)) goto done42;
    if (!load<U8>(6451560u, 0)) goto done43;
    input = load<U32>(6451556u, 0);
    if (input == 4294967295u) goto done43;
    releasepathid(input);
    store<U32>(6451556u, 0, 4294967295u);
done43:;
    if (!load<U8>(6451552u, 0)) goto done44;
    input = load<U32>(6451544u, 0);
    if (!input) goto done44;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done44;
    indirect371((input + 4u));
    freeblock(input);
done44:;
    if (!(U32(load<U8>(6451520u, 0)) & 1u)) goto done45;
    input = load<U32>(6451512u, 0);
    if (!input) goto done45;
    freeblock(input);
done45:;
    if (!(U32(load<U8>(6451444u, 0)) & 1u)) goto done46;
    input = load<U32>(6451436u, 0);
    if (!input) goto done46;
    freeblock(input);
done46:;
    if (!(U32(load<U8>(6451400u, 0)) & 1u)) goto done42;
    input = load<U32>(6451392u, 0);
    if (!input) goto done42;
    freeblock(input);
done42:;
    if (!load<U8>(6451132u, 0)) goto done47;
    if (!load<U8>(6451128u, 0)) goto done48;
    input = load<U32>(6451124u, 0);
    if (input == 4294967295u) goto done48;
    releasepathid(input);
    store<U32>(6451124u, 0, 4294967295u);
done48:;
    if (!load<U8>(6451120u, 0)) goto done49;
    input = load<U32>(6451112u, 0);
    if (!input) goto done49;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done49;
    indirect371((input + 4u));
    freeblock(input);
done49:;
    if (!(U32(load<U8>(6451088u, 0)) & 1u)) goto done50;
    input = load<U32>(6451080u, 0);
    if (!input) goto done50;
    freeblock(input);
done50:;
    if (!(U32(load<U8>(6451012u, 0)) & 1u)) goto done51;
    input = load<U32>(6451004u, 0);
    if (!input) goto done51;
    freeblock(input);
done51:;
    if (!(U32(load<U8>(6450968u, 0)) & 1u)) goto done47;
    input = load<U32>(6450960u, 0);
    if (!input) goto done47;
    freeblock(input);
done47:;
}

// 原函式 2696
void owners2696(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6450684u, 0)) goto done2;
    if (!load<U8>(6450680u, 0)) goto done3;
    input = load<U32>(6450676u, 0);
    if (input == 4294967295u) goto done3;
    releasepathid(input);
    store<U32>(6450676u, 0, 4294967295u);
done3:;
    if (!load<U8>(6450672u, 0)) goto done4;
    input = load<U32>(6450664u, 0);
    if (!input) goto done4;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done4;
    indirect371((input + 4u));
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6450640u, 0)) & 1u)) goto done5;
    input = load<U32>(6450632u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6450564u, 0)) & 1u)) goto done6;
    input = load<U32>(6450556u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
    if (!(U32(load<U8>(6450520u, 0)) & 1u)) goto done2;
    input = load<U32>(6450512u, 0);
    if (!input) goto done2;
    freeblock(input);
done2:;
    if (!load<U8>(6450252u, 0)) goto done7;
    if (!load<U8>(6450248u, 0)) goto done8;
    input = load<U32>(6450244u, 0);
    if (input == 4294967295u) goto done8;
    releasepathid(input);
    store<U32>(6450244u, 0, 4294967295u);
done8:;
    if (!load<U8>(6450240u, 0)) goto done9;
    input = load<U32>(6450232u, 0);
    if (!input) goto done9;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done9;
    indirect371((input + 4u));
    freeblock(input);
done9:;
    if (!(U32(load<U8>(6450208u, 0)) & 1u)) goto done10;
    input = load<U32>(6450200u, 0);
    if (!input) goto done10;
    freeblock(input);
done10:;
    if (!(U32(load<U8>(6450132u, 0)) & 1u)) goto done11;
    input = load<U32>(6450124u, 0);
    if (!input) goto done11;
    freeblock(input);
done11:;
    if (!(U32(load<U8>(6450088u, 0)) & 1u)) goto done7;
    input = load<U32>(6450080u, 0);
    if (!input) goto done7;
    freeblock(input);
done7:;
    if (!load<U8>(6449820u, 0)) goto done12;
    if (!load<U8>(6449816u, 0)) goto done13;
    input = load<U32>(6449812u, 0);
    if (input == 4294967295u) goto done13;
    releasepathid(input);
    store<U32>(6449812u, 0, 4294967295u);
done13:;
    if (!load<U8>(6449808u, 0)) goto done14;
    input = load<U32>(6449800u, 0);
    if (!input) goto done14;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done14;
    indirect371((input + 4u));
    freeblock(input);
done14:;
    if (!(U32(load<U8>(6449776u, 0)) & 1u)) goto done15;
    input = load<U32>(6449768u, 0);
    if (!input) goto done15;
    freeblock(input);
done15:;
    if (!(U32(load<U8>(6449700u, 0)) & 1u)) goto done16;
    input = load<U32>(6449692u, 0);
    if (!input) goto done16;
    freeblock(input);
done16:;
    if (!(U32(load<U8>(6449656u, 0)) & 1u)) goto done12;
    input = load<U32>(6449648u, 0);
    if (!input) goto done12;
    freeblock(input);
done12:;
    if (!load<U8>(6449388u, 0)) goto done17;
    if (!load<U8>(6449384u, 0)) goto done18;
    input = load<U32>(6449380u, 0);
    if (input == 4294967295u) goto done18;
    releasepathid(input);
    store<U32>(6449380u, 0, 4294967295u);
done18:;
    if (!load<U8>(6449376u, 0)) goto done19;
    input = load<U32>(6449368u, 0);
    if (!input) goto done19;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done19;
    indirect371((input + 4u));
    freeblock(input);
done19:;
    if (!(U32(load<U8>(6449344u, 0)) & 1u)) goto done20;
    input = load<U32>(6449336u, 0);
    if (!input) goto done20;
    freeblock(input);
done20:;
    if (!(U32(load<U8>(6449268u, 0)) & 1u)) goto done21;
    input = load<U32>(6449260u, 0);
    if (!input) goto done21;
    freeblock(input);
done21:;
    if (!(U32(load<U8>(6449224u, 0)) & 1u)) goto done17;
    input = load<U32>(6449216u, 0);
    if (!input) goto done17;
    freeblock(input);
done17:;
    if (!load<U8>(6448956u, 0)) goto done22;
    if (!load<U8>(6448952u, 0)) goto done23;
    input = load<U32>(6448948u, 0);
    if (input == 4294967295u) goto done23;
    releasepathid(input);
    store<U32>(6448948u, 0, 4294967295u);
done23:;
    if (!load<U8>(6448944u, 0)) goto done24;
    input = load<U32>(6448936u, 0);
    if (!input) goto done24;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done24;
    indirect371((input + 4u));
    freeblock(input);
done24:;
    if (!(U32(load<U8>(6448912u, 0)) & 1u)) goto done25;
    input = load<U32>(6448904u, 0);
    if (!input) goto done25;
    freeblock(input);
done25:;
    if (!(U32(load<U8>(6448836u, 0)) & 1u)) goto done26;
    input = load<U32>(6448828u, 0);
    if (!input) goto done26;
    freeblock(input);
done26:;
    if (!(U32(load<U8>(6448792u, 0)) & 1u)) goto done22;
    input = load<U32>(6448784u, 0);
    if (!input) goto done22;
    freeblock(input);
done22:;
    if (!load<U8>(6448524u, 0)) goto done27;
    if (!load<U8>(6448520u, 0)) goto done28;
    input = load<U32>(6448516u, 0);
    if (input == 4294967295u) goto done28;
    releasepathid(input);
    store<U32>(6448516u, 0, 4294967295u);
done28:;
    if (!load<U8>(6448512u, 0)) goto done29;
    input = load<U32>(6448504u, 0);
    if (!input) goto done29;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done29;
    indirect371((input + 4u));
    freeblock(input);
done29:;
    if (!(U32(load<U8>(6448480u, 0)) & 1u)) goto done30;
    input = load<U32>(6448472u, 0);
    if (!input) goto done30;
    freeblock(input);
done30:;
    if (!(U32(load<U8>(6448404u, 0)) & 1u)) goto done31;
    input = load<U32>(6448396u, 0);
    if (!input) goto done31;
    freeblock(input);
done31:;
    if (!(U32(load<U8>(6448360u, 0)) & 1u)) goto done27;
    input = load<U32>(6448352u, 0);
    if (!input) goto done27;
    freeblock(input);
done27:;
    if (!load<U8>(6448092u, 0)) goto done32;
    if (!load<U8>(6448088u, 0)) goto done33;
    input = load<U32>(6448084u, 0);
    if (input == 4294967295u) goto done33;
    releasepathid(input);
    store<U32>(6448084u, 0, 4294967295u);
done33:;
    if (!load<U8>(6448080u, 0)) goto done34;
    input = load<U32>(6448072u, 0);
    if (!input) goto done34;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done34;
    indirect371((input + 4u));
    freeblock(input);
done34:;
    if (!(U32(load<U8>(6448048u, 0)) & 1u)) goto done35;
    input = load<U32>(6448040u, 0);
    if (!input) goto done35;
    freeblock(input);
done35:;
    if (!(U32(load<U8>(6447972u, 0)) & 1u)) goto done36;
    input = load<U32>(6447964u, 0);
    if (!input) goto done36;
    freeblock(input);
done36:;
    if (!(U32(load<U8>(6447928u, 0)) & 1u)) goto done32;
    input = load<U32>(6447920u, 0);
    if (!input) goto done32;
    freeblock(input);
done32:;
    if (!load<U8>(6447660u, 0)) goto done37;
    if (!load<U8>(6447656u, 0)) goto done38;
    input = load<U32>(6447652u, 0);
    if (input == 4294967295u) goto done38;
    releasepathid(input);
    store<U32>(6447652u, 0, 4294967295u);
done38:;
    if (!load<U8>(6447648u, 0)) goto done39;
    input = load<U32>(6447640u, 0);
    if (!input) goto done39;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done39;
    indirect371((input + 4u));
    freeblock(input);
done39:;
    if (!(U32(load<U8>(6447616u, 0)) & 1u)) goto done40;
    input = load<U32>(6447608u, 0);
    if (!input) goto done40;
    freeblock(input);
done40:;
    if (!(U32(load<U8>(6447540u, 0)) & 1u)) goto done41;
    input = load<U32>(6447532u, 0);
    if (!input) goto done41;
    freeblock(input);
done41:;
    if (!(U32(load<U8>(6447496u, 0)) & 1u)) goto done37;
    input = load<U32>(6447488u, 0);
    if (!input) goto done37;
    freeblock(input);
done37:;
    if (!load<U8>(6447228u, 0)) goto done42;
    if (!load<U8>(6447224u, 0)) goto done43;
    input = load<U32>(6447220u, 0);
    if (input == 4294967295u) goto done43;
    releasepathid(input);
    store<U32>(6447220u, 0, 4294967295u);
done43:;
    if (!load<U8>(6447216u, 0)) goto done44;
    input = load<U32>(6447208u, 0);
    if (!input) goto done44;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done44;
    indirect371((input + 4u));
    freeblock(input);
done44:;
    if (!(U32(load<U8>(6447184u, 0)) & 1u)) goto done45;
    input = load<U32>(6447176u, 0);
    if (!input) goto done45;
    freeblock(input);
done45:;
    if (!(U32(load<U8>(6447108u, 0)) & 1u)) goto done46;
    input = load<U32>(6447100u, 0);
    if (!input) goto done46;
    freeblock(input);
done46:;
    if (!(U32(load<U8>(6447064u, 0)) & 1u)) goto done42;
    input = load<U32>(6447056u, 0);
    if (!input) goto done42;
    freeblock(input);
done42:;
    if (!load<U8>(6446796u, 0)) goto done47;
    if (!load<U8>(6446792u, 0)) goto done48;
    input = load<U32>(6446788u, 0);
    if (input == 4294967295u) goto done48;
    releasepathid(input);
    store<U32>(6446788u, 0, 4294967295u);
done48:;
    if (!load<U8>(6446784u, 0)) goto done49;
    input = load<U32>(6446776u, 0);
    if (!input) goto done49;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done49;
    indirect371((input + 4u));
    freeblock(input);
done49:;
    if (!(U32(load<U8>(6446752u, 0)) & 1u)) goto done50;
    input = load<U32>(6446744u, 0);
    if (!input) goto done50;
    freeblock(input);
done50:;
    if (!(U32(load<U8>(6446676u, 0)) & 1u)) goto done51;
    input = load<U32>(6446668u, 0);
    if (!input) goto done51;
    freeblock(input);
done51:;
    if (!(U32(load<U8>(6446632u, 0)) & 1u)) goto done47;
    input = load<U32>(6446624u, 0);
    if (!input) goto done47;
    freeblock(input);
done47:;
}

// 原函式 2701
void owners2701(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6456844u, 0)) goto done2;
    input = load<U32>(6456840u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6456840u, 0, 4294967295u);
done2:;
    if (!load<U8>(6456836u, 0)) goto done3;
    input = load<U32>(6456828u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6456804u, 0)) & 1u)) goto done4;
    input = load<U32>(6456796u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6456728u, 0)) & 1u)) goto done5;
    input = load<U32>(6456720u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6456684u, 0)) & 1u)) goto done6;
    input = load<U32>(6456676u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2702
void owners2702(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6456412u, 0)) goto done2;
    input = load<U32>(6456408u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6456408u, 0, 4294967295u);
done2:;
    if (!load<U8>(6456404u, 0)) goto done3;
    input = load<U32>(6456396u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6456372u, 0)) & 1u)) goto done4;
    input = load<U32>(6456364u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6456296u, 0)) & 1u)) goto done5;
    input = load<U32>(6456288u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6456252u, 0)) & 1u)) goto done6;
    input = load<U32>(6456244u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2704
void owners2704(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6458580u, 0)) goto done2;
    input = load<U32>(6458576u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6458576u, 0, 4294967295u);
done2:;
    if (!load<U8>(6458572u, 0)) goto done3;
    input = load<U32>(6458564u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6458540u, 0)) & 1u)) goto done4;
    input = load<U32>(6458532u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6458464u, 0)) & 1u)) goto done5;
    input = load<U32>(6458456u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6458420u, 0)) & 1u)) goto done6;
    input = load<U32>(6458412u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2705
void owners2705(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6458148u, 0)) goto done2;
    input = load<U32>(6458144u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6458144u, 0, 4294967295u);
done2:;
    if (!load<U8>(6458140u, 0)) goto done3;
    input = load<U32>(6458132u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6458108u, 0)) & 1u)) goto done4;
    input = load<U32>(6458100u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6458032u, 0)) & 1u)) goto done5;
    input = load<U32>(6458024u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6457988u, 0)) & 1u)) goto done6;
    input = load<U32>(6457980u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2706
void owners2706(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6457716u, 0)) goto done2;
    input = load<U32>(6457712u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6457712u, 0, 4294967295u);
done2:;
    if (!load<U8>(6457708u, 0)) goto done3;
    input = load<U32>(6457700u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6457676u, 0)) & 1u)) goto done4;
    input = load<U32>(6457668u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6457600u, 0)) & 1u)) goto done5;
    input = load<U32>(6457592u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6457556u, 0)) & 1u)) goto done6;
    input = load<U32>(6457548u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2707
void owners2707(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6457284u, 0)) goto done2;
    input = load<U32>(6457280u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6457280u, 0, 4294967295u);
done2:;
    if (!load<U8>(6457276u, 0)) goto done3;
    input = load<U32>(6457268u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6457244u, 0)) & 1u)) goto done4;
    input = load<U32>(6457236u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6457168u, 0)) & 1u)) goto done5;
    input = load<U32>(6457160u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6457124u, 0)) & 1u)) goto done6;
    input = load<U32>(6457116u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2708
void owners2708(U32 input) {
    U32 word0;
    input = 5311976u;
    do {
        if (S32(U32(load<S8>((input - 17u), 0u))) < 0) {
            freeblock((load<U32>((input - 28u), 0u)));
        }
        if (S32(U32(load<S8>((input - 45u), 0u))) < 0) {
            freeblock((load<U32>((input - 56u), 0u)));
        }
        input = input - 88u;
        word0 = input;
    } while (word0 != 5310128u);
}

// 原函式 2711
void owners2711(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6459460u, 0)) goto done2;
    input = load<U32>(6459456u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6459456u, 0, 4294967295u);
done2:;
    if (!load<U8>(6459452u, 0)) goto done3;
    input = load<U32>(6459444u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6459420u, 0)) & 1u)) goto done4;
    input = load<U32>(6459412u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6459344u, 0)) & 1u)) goto done5;
    input = load<U32>(6459336u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6459300u, 0)) & 1u)) goto done6;
    input = load<U32>(6459292u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2712
void owners2712(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6459028u, 0)) goto done2;
    input = load<U32>(6459024u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6459024u, 0, 4294967295u);
done2:;
    if (!load<U8>(6459020u, 0)) goto done3;
    input = load<U32>(6459012u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6458988u, 0)) & 1u)) goto done4;
    input = load<U32>(6458980u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6458912u, 0)) & 1u)) goto done5;
    input = load<U32>(6458904u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6458868u, 0)) & 1u)) goto done6;
    input = load<U32>(6458860u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2715
void owners2715(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6461196u, 0)) goto done2;
    input = load<U32>(6461192u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6461192u, 0, 4294967295u);
done2:;
    if (!load<U8>(6461188u, 0)) goto done3;
    input = load<U32>(6461180u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6461156u, 0)) & 1u)) goto done4;
    input = load<U32>(6461148u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6461080u, 0)) & 1u)) goto done5;
    input = load<U32>(6461072u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6461036u, 0)) & 1u)) goto done6;
    input = load<U32>(6461028u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2716
void owners2716(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6460764u, 0)) goto done2;
    input = load<U32>(6460760u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6460760u, 0, 4294967295u);
done2:;
    if (!load<U8>(6460756u, 0)) goto done3;
    input = load<U32>(6460748u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6460724u, 0)) & 1u)) goto done4;
    input = load<U32>(6460716u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6460648u, 0)) & 1u)) goto done5;
    input = load<U32>(6460640u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6460604u, 0)) & 1u)) goto done6;
    input = load<U32>(6460596u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2717
void owners2717(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6460332u, 0)) goto done2;
    input = load<U32>(6460328u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6460328u, 0, 4294967295u);
done2:;
    if (!load<U8>(6460324u, 0)) goto done3;
    input = load<U32>(6460316u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6460292u, 0)) & 1u)) goto done4;
    input = load<U32>(6460284u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6460216u, 0)) & 1u)) goto done5;
    input = load<U32>(6460208u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6460172u, 0)) & 1u)) goto done6;
    input = load<U32>(6460164u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2718
void owners2718(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6459900u, 0)) goto done2;
    input = load<U32>(6459896u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6459896u, 0, 4294967295u);
done2:;
    if (!load<U8>(6459892u, 0)) goto done3;
    input = load<U32>(6459884u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6459860u, 0)) & 1u)) goto done4;
    input = load<U32>(6459852u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6459784u, 0)) & 1u)) goto done5;
    input = load<U32>(6459776u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6459740u, 0)) & 1u)) goto done6;
    input = load<U32>(6459732u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2719
void owners2719(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, wide0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1;
    arg1 = clientmem::pushframe(160);
    value9 = arg1 + 28u;
    arg2 = arg1 + 24u;
    value10 = arg1 + 80u;
repeat2:;
    if (!(U32(load<U8>(6245724u, 0)) & 1u)) {
        store<U8>(6245724u, 0, 1u);
        store<U8>(6245720u, 0, 1u);
    }
    if (!(U32(load<U8>(6245728u, 0)) & 1u)) {
        arg3 = newblock(16u);
        store<U32>(arg1, 16, arg3);
        store<U64>(arg1, 20, 9223372105574252556ull);
        store<U32>(arg3, 8, load<U32>(384583u, 0));
        store<U64>(arg3, 0, load<U64>(384575u, 0));
        store<U8>(arg3, 12, 0u);
        actions611((arg1 + 16u));
        textview{arg1, 16}.release();
        store<U8>(6245728u, 0, 1u);
    }
    if (!(U32(load<U8>(6248240u, 0)) & 1u)) {
        value3 = U64(browserhooks586());
        store<U64>(6245736u, 0, value3);
        value4 = 1ull;
    repeat7:;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value4;
        store<U64>(((U32(value4) << 3) + 6245736u), 0u, value3);
        value5 = value4 + 1ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6245736u), 0u, value3);
        value5 = value4 + 2ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6245736u), 0u, value3);
        value5 = value4 + 3ull;
        if (value5 != 312ull) {
            value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
            store<U64>(((U32(value5) << 3) + 6245736u), 0u, value3);
            value4 = value4 + 4ull;
            goto repeat7;
        }
        store<U8>(6248240u, 0, 1u);
        store<U32>(6248232u, 0, 0u);
    }
    if (!(U32(load<U8>(6250752u, 0)) & 1u)) {
        value3 = U64(browserhooks586());
        store<U64>(6248248u, 0, value3);
        value4 = 1ull;
    repeat10:;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value4;
        store<U64>(((U32(value4) << 3) + 6248248u), 0u, value3);
        value5 = value4 + 1ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6248248u), 0u, value3);
        value5 = value4 + 2ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6248248u), 0u, value3);
        value5 = value4 + 3ull;
        if (value5 != 312ull) {
            value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
            store<U64>(((U32(value5) << 3) + 6248248u), 0u, value3);
            value4 = value4 + 4ull;
            goto repeat10;
        }
        store<U8>(6250752u, 0, 1u);
        store<U32>(6250744u, 0, 0u);
    }
    if (!(U32(load<U8>(6253264u, 0)) & 1u)) {
        value3 = U64(browserhooks586());
        store<U64>(6250760u, 0, value3);
        value4 = 1ull;
    repeat13:;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value4;
        store<U64>(((U32(value4) << 3) + 6250760u), 0u, value3);
        value5 = value4 + 1ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6250760u), 0u, value3);
        value5 = value4 + 2ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6250760u), 0u, value3);
        value5 = value4 + 3ull;
        if (value5 != 312ull) {
            value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
            store<U64>(((U32(value5) << 3) + 6250760u), 0u, value3);
            value4 = value4 + 4ull;
            goto repeat13;
        }
        store<U8>(6253264u, 0, 1u);
        store<U32>(6253256u, 0, 0u);
    }
    if (!(U32(load<U8>(6255776u, 0)) & 1u)) {
        value3 = U64(browserhooks586());
        store<U64>(6253272u, 0, value3);
        value4 = 1ull;
    repeat16:;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value4;
        store<U64>(((U32(value4) << 3) + 6253272u), 0u, value3);
        value5 = value4 + 1ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6253272u), 0u, value3);
        value5 = value4 + 2ull;
        value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
        store<U64>(((U32(value5) << 3) + 6253272u), 0u, value3);
        value5 = value4 + 3ull;
        if (value5 != 312ull) {
            value3 = (((value3 >> (62ull & 63)) ^ value3) * 6364136223846793005ull) + value5;
            store<U64>(((U32(value5) << 3) + 6253272u), 0u, value3);
            value4 = value4 + 4ull;
            goto repeat16;
        }
        store<U8>(6255776u, 0, 1u);
        store<U32>(6255768u, 0, 0u);
    }
    value4 = recordwriters1260(6245736u);
    value3 = recordwriters1260(6248248u);
    value5 = recordwriters1260(6250760u);
    value6 = recordwriters1260(6253272u);
    store<U32>(arg1, 80, 4598368u);
    store<U32>(arg1, 16, 4598348u);
    store<U32>(arg1, 24, 4598308u);
    store<U32>(arg1, 20, 0u);
    buffers735(value10, value9);
    store<U32>(arg1, 80, 4598328u);
    store<U32>(arg1, 16, 4598288u);
    store<U64>(arg1, 152, 18446744069414584320ull);
    store<U32>(arg1, 24, 4598308u);
    arg3 = recordwriters734(value9);
    store<U32>(arg3, 0, 4597800u);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 60, 0ull);
    store<U32>(arg1, 76, 24u);
    value7 = load<U32>(arg1, 24) - 12u;
    value8 = arg2 + load<U32>(value7, 0);
    store<U32>(value8, 4, ((load<U32>(value8, 4) & 4294967221u) | 8u));
    value8 = arg2 + load<U32>(value7, 0);
    store<U32>(value8, 4, (load<U32>(value8, 4) & 4294950911u));
    store<U32>((arg2 + load<U32>(value7, 0)), 76u, 48u);
    store<U32>((arg2 + load<U32>(value7, 0)), 12u, 8u);
    value4 = value3 ^ value4;
    value7 = indirect764(arg2, (U32((value4 >> (32ull & 63)))));
    store<U8>(arg1, 0, 45u);
    value7 = indirect412(value7, arg1, 1u);
    word1 = load<U32>(value7, 0) - 12u;
    store<U32>((value7 + load<U32>(word1, 0)), 12u, 4u);
    value8 = U32(value4);
    value7 = indirect764(value7, (value8 >> 16));
    store<U8>(arg1, 0, 45u);
    value7 = indirect412(value7, arg1, 1u);
    word1 = load<U32>(value7, 0) - 12u;
    store<U32>((value7 + load<U32>(word1, 0)), 12u, 4u);
    value7 = indirect764(value7, ((value8 & 4095u) | 16384u));
    store<U8>(arg1, 0, 45u);
    value7 = indirect412(value7, arg1, 1u);
    word1 = load<U32>(value7, 0) - 12u;
    store<U32>((value7 + load<U32>(word1, 0)), 12u, 4u);
    value4 = value5 ^ value6;
    value7 = indirect764(value7, (((U32((value4 >> (48ull & 63)))) & 16383u) | 32768u));
    store<U8>(arg1, 0, 45u);
    value7 = indirect412(value7, arg1, 1u);
    word1 = load<U32>(value7, 0) - 12u;
    store<U32>((value7 + load<U32>(word1, 0)), 12u, 4u);
    value7 = indirect764(value7, ((U32((value4 >> (32ull & 63)))) & 65535u));
    word1 = load<U32>(value7, 0) - 12u;
    store<U32>((value7 + load<U32>(word1, 0)), 12u, 8u);
    value7 = indirect764(value7, U32(value4));
    textfromstreambuffer(arg1, arg3);
    store<U32>(arg1, 80, 4598328u);
    store<U32>(arg1, 16, 4598288u);
    store<U32>(value7, 0, 4598308u);
    store<U32>(arg3, 0, 4597800u);
    textview{arg1, 60}.release();
    word0 = indirect669(arg3);
    actions685(value10);
    word0 = load<U32>(arg1, 4);
    arg3 = load<S8>(arg1, 11);
    word1 = arg3;
    arg3 = S32(arg3) < 0;
    wide0 = (U64((arg3 ? word0 : (word1 & 255u)))) << (32ull & 63);
    word1 = load<U32>(arg1, 0);
    buffers521((wide0 | (U64((arg3 ? word1 : arg1)))), 443317u);
    textview{arg1}.release();
    ++value11;
    word0 = value11;
    if (word0 != 100u) goto repeat2;
    clientmem::popframe(arg1, 160);
}

// 原函式 2723
void owners2723(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6462508u, 0)) goto done2;
    input = load<U32>(6462504u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6462504u, 0, 4294967295u);
done2:;
    if (!load<U8>(6462500u, 0)) goto done3;
    input = load<U32>(6462492u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6462468u, 0)) & 1u)) goto done4;
    input = load<U32>(6462460u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6462392u, 0)) & 1u)) goto done5;
    input = load<U32>(6462384u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6462348u, 0)) & 1u)) goto done6;
    input = load<U32>(6462340u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2724
void owners2724(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6462076u, 0)) goto done2;
    input = load<U32>(6462072u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6462072u, 0, 4294967295u);
done2:;
    if (!load<U8>(6462068u, 0)) goto done3;
    input = load<U32>(6462060u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6462036u, 0)) & 1u)) goto done4;
    input = load<U32>(6462028u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6461960u, 0)) & 1u)) goto done5;
    input = load<U32>(6461952u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6461916u, 0)) & 1u)) goto done6;
    input = load<U32>(6461908u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2725
void owners2725(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    arg1 = clientmem::pushframe(32);
    arg2 = 1u;
    if (load<U32>(arg3, 0) < 2u) goto done3;
    arg2 = load<U32>(arg3, 8);
    arg3 = load<U32>(arg2, 8);
    recordwriters596((arg1 + 16u), arg3, (arg3 + load<U32>(arg2, 12)), (arg1 + 12u));
    arg2 = load<U32>(arg1, 20);
    if (!U32(U32(arg2 != 68u) & U32(arg2 != 28u))) {
        arg2 = 1u;
        goto done3;
    }
    arg2 = load<U32>(arg1, 12);
    if (!(S32(arg2) <= 0)) {
    done3:;
        do {
            if (!load<U8>(5221888u, 0)) {
                if (!load<U8>(5221881u, 0)) {
                    arg3 = newblock(16u);
                    store<U32>(arg1, 16, arg3);
                    store<U64>(arg1, 20, 9223372105574252556ull);
                    store<U32>(arg3, 8, load<U32>(384583u, 0));
                    store<U64>(arg3, 0, load<U64>(384575u, 0));
                    store<U8>(arg3, 12, 0u);
                    actions611((arg1 + 16u));
                    textview{arg1, 16}.release();
                    owners626();
                    store<U8>(5221881u, 0, 1u);
                }
                arg3 = browserhooks586();
                store<U8>(5221888u, 0, 1u);
                arg3 = urem(arg3, 2147483647u);
                store<U32>(5221884u, 0, (arg3 ? arg3 : 1u));
            }
            arg3 = recordwriters988(5221884u, 0u, 141u);
            if (load<U8>((arg3 + 4429248u), 0u)) {
                do {
                    arg3 = recordwriters988(5221884u, 0u, 141u);
                    word0 = arg3;
                } while (load<U8>((word0 + 4429248u), 0u));
            }
            if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
                paths451();
                store<U8>(6243840u, 0, 1u);
            }
            indirect2452(arg3);
            ++value3;
            word0 = value3;
        } while (word0 != arg2);
    }
    clientmem::popframe(arg1, 32);
}

// 原函式 2726
void owners2726(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6461644u, 0)) goto done2;
    input = load<U32>(6461640u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6461640u, 0, 4294967295u);
done2:;
    if (!load<U8>(6461636u, 0)) goto done3;
    input = load<U32>(6461628u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6461604u, 0)) & 1u)) goto done4;
    input = load<U32>(6461596u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6461528u, 0)) & 1u)) goto done5;
    input = load<U32>(6461520u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6461484u, 0)) & 1u)) goto done6;
    input = load<U32>(6461476u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2729
void owners2729(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6464640u, 0)) goto done2;
    input = load<U32>(6464636u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6464636u, 0, 4294967295u);
done2:;
    if (!load<U8>(6464632u, 0)) goto done3;
    input = load<U32>(6464624u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6464600u, 0)) & 1u)) goto done4;
    input = load<U32>(6464592u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6464524u, 0)) & 1u)) goto done5;
    input = load<U32>(6464516u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6464480u, 0)) & 1u)) goto done6;
    input = load<U32>(6464472u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2730
void owners2730(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6464208u, 0)) goto done2;
    input = load<U32>(6464204u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6464204u, 0, 4294967295u);
done2:;
    if (!load<U8>(6464200u, 0)) goto done3;
    input = load<U32>(6464192u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6464168u, 0)) & 1u)) goto done4;
    input = load<U32>(6464160u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6464092u, 0)) & 1u)) goto done5;
    input = load<U32>(6464084u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6464048u, 0)) & 1u)) goto done6;
    input = load<U32>(6464040u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2731
void owners2731(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6463776u, 0)) goto done2;
    input = load<U32>(6463772u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6463772u, 0, 4294967295u);
done2:;
    if (!load<U8>(6463768u, 0)) goto done3;
    input = load<U32>(6463760u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6463736u, 0)) & 1u)) goto done4;
    input = load<U32>(6463728u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6463660u, 0)) & 1u)) goto done5;
    input = load<U32>(6463652u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6463616u, 0)) & 1u)) goto done6;
    input = load<U32>(6463608u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2732
void owners2732(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6463344u, 0)) goto done2;
    input = load<U32>(6463340u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6463340u, 0, 4294967295u);
done2:;
    if (!load<U8>(6463336u, 0)) goto done3;
    input = load<U32>(6463328u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6463304u, 0)) & 1u)) goto done4;
    input = load<U32>(6463296u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6463228u, 0)) & 1u)) goto done5;
    input = load<U32>(6463220u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6463184u, 0)) & 1u)) goto done6;
    input = load<U32>(6463176u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2737
void owners2737(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6468976u, 0)) goto done2;
    input = load<U32>(6468972u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6468972u, 0, 4294967295u);
done2:;
    if (!load<U8>(6468968u, 0)) goto done3;
    input = load<U32>(6468960u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6468936u, 0)) & 1u)) goto done4;
    input = load<U32>(6468928u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6468860u, 0)) & 1u)) goto done5;
    input = load<U32>(6468852u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6468816u, 0)) & 1u)) goto done6;
    input = load<U32>(6468808u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2738
void owners2738(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6468544u, 0)) goto done2;
    input = load<U32>(6468540u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6468540u, 0, 4294967295u);
done2:;
    if (!load<U8>(6468536u, 0)) goto done3;
    input = load<U32>(6468528u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6468504u, 0)) & 1u)) goto done4;
    input = load<U32>(6468496u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6468428u, 0)) & 1u)) goto done5;
    input = load<U32>(6468420u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6468384u, 0)) & 1u)) goto done6;
    input = load<U32>(6468376u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2739
void owners2739(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6468112u, 0)) goto done2;
    input = load<U32>(6468108u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6468108u, 0, 4294967295u);
done2:;
    if (!load<U8>(6468104u, 0)) goto done3;
    input = load<U32>(6468096u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6468072u, 0)) & 1u)) goto done4;
    input = load<U32>(6468064u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6467996u, 0)) & 1u)) goto done5;
    input = load<U32>(6467988u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6467952u, 0)) & 1u)) goto done6;
    input = load<U32>(6467944u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2740
void owners2740(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6467680u, 0)) goto done2;
    input = load<U32>(6467676u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6467676u, 0, 4294967295u);
done2:;
    if (!load<U8>(6467672u, 0)) goto done3;
    input = load<U32>(6467664u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6467640u, 0)) & 1u)) goto done4;
    input = load<U32>(6467632u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6467564u, 0)) & 1u)) goto done5;
    input = load<U32>(6467556u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6467520u, 0)) & 1u)) goto done6;
    input = load<U32>(6467512u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2741
void owners2741(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6467248u, 0)) goto done2;
    input = load<U32>(6467244u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6467244u, 0, 4294967295u);
done2:;
    if (!load<U8>(6467240u, 0)) goto done3;
    input = load<U32>(6467232u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6467208u, 0)) & 1u)) goto done4;
    input = load<U32>(6467200u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6467132u, 0)) & 1u)) goto done5;
    input = load<U32>(6467124u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6467088u, 0)) & 1u)) goto done6;
    input = load<U32>(6467080u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2742
void owners2742(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6466816u, 0)) goto done2;
    input = load<U32>(6466812u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6466812u, 0, 4294967295u);
done2:;
    if (!load<U8>(6466808u, 0)) goto done3;
    input = load<U32>(6466800u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6466776u, 0)) & 1u)) goto done4;
    input = load<U32>(6466768u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6466700u, 0)) & 1u)) goto done5;
    input = load<U32>(6466692u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6466656u, 0)) & 1u)) goto done6;
    input = load<U32>(6466648u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2743
void owners2743(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6466384u, 0)) goto done2;
    input = load<U32>(6466380u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6466380u, 0, 4294967295u);
done2:;
    if (!load<U8>(6466376u, 0)) goto done3;
    input = load<U32>(6466368u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6466344u, 0)) & 1u)) goto done4;
    input = load<U32>(6466336u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6466268u, 0)) & 1u)) goto done5;
    input = load<U32>(6466260u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6466224u, 0)) & 1u)) goto done6;
    input = load<U32>(6466216u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2744
void owners2744(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6465952u, 0)) goto done2;
    input = load<U32>(6465948u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6465948u, 0, 4294967295u);
done2:;
    if (!load<U8>(6465944u, 0)) goto done3;
    input = load<U32>(6465936u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6465912u, 0)) & 1u)) goto done4;
    input = load<U32>(6465904u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6465836u, 0)) & 1u)) goto done5;
    input = load<U32>(6465828u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6465792u, 0)) & 1u)) goto done6;
    input = load<U32>(6465784u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2745
void owners2745(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6465520u, 0)) goto done2;
    input = load<U32>(6465516u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6465516u, 0, 4294967295u);
done2:;
    if (!load<U8>(6465512u, 0)) goto done3;
    input = load<U32>(6465504u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6465480u, 0)) & 1u)) goto done4;
    input = load<U32>(6465472u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6465404u, 0)) & 1u)) goto done5;
    input = load<U32>(6465396u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6465360u, 0)) & 1u)) goto done6;
    input = load<U32>(6465352u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2746
void owners2746(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6465088u, 0)) goto done2;
    input = load<U32>(6465084u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6465084u, 0, 4294967295u);
done2:;
    if (!load<U8>(6465080u, 0)) goto done3;
    input = load<U32>(6465072u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6465048u, 0)) & 1u)) goto done4;
    input = load<U32>(6465040u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6464972u, 0)) & 1u)) goto done5;
    input = load<U32>(6464964u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6464928u, 0)) & 1u)) goto done6;
    input = load<U32>(6464920u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2753
void owners2753(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6469884u, 0)) goto done2;
    input = load<U32>(6469880u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6469880u, 0, 4294967295u);
done2:;
    if (!load<U8>(6469876u, 0)) goto done3;
    input = load<U32>(6469868u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6469844u, 0)) & 1u)) goto done4;
    input = load<U32>(6469836u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6469768u, 0)) & 1u)) goto done5;
    input = load<U32>(6469760u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6469724u, 0)) & 1u)) goto done6;
    input = load<U32>(6469716u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2754
void owners2754(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6469452u, 0)) goto done2;
    input = load<U32>(6469448u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6469448u, 0, 4294967295u);
done2:;
    if (!load<U8>(6469444u, 0)) goto done3;
    input = load<U32>(6469436u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6469412u, 0)) & 1u)) goto done4;
    input = load<U32>(6469404u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6469336u, 0)) & 1u)) goto done5;
    input = load<U32>(6469328u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6469292u, 0)) & 1u)) goto done6;
    input = load<U32>(6469284u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2758
void owners2758(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6380836u, 0)) goto done2;
    input = load<U32>(6380832u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6380832u, 0, 4294967295u);
done2:;
    if (!load<U8>(6380828u, 0)) goto done3;
    input = load<U32>(6380820u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6380796u, 0)) & 1u)) goto done4;
    input = load<U32>(6380788u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6380720u, 0)) & 1u)) goto done5;
    input = load<U32>(6380712u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6380676u, 0)) & 1u)) goto done6;
    input = load<U32>(6380668u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2759
void owners2759(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6380404u, 0)) goto done2;
    input = load<U32>(6380400u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6380400u, 0, 4294967295u);
done2:;
    if (!load<U8>(6380396u, 0)) goto done3;
    input = load<U32>(6380388u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6380364u, 0)) & 1u)) goto done4;
    input = load<U32>(6380356u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6380288u, 0)) & 1u)) goto done5;
    input = load<U32>(6380280u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6380244u, 0)) & 1u)) goto done6;
    input = load<U32>(6380236u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2762
void owners2762(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6470764u, 0)) goto done2;
    input = load<U32>(6470760u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6470760u, 0, 4294967295u);
done2:;
    if (!load<U8>(6470756u, 0)) goto done3;
    input = load<U32>(6470748u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6470724u, 0)) & 1u)) goto done4;
    input = load<U32>(6470716u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6470648u, 0)) & 1u)) goto done5;
    input = load<U32>(6470640u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6470604u, 0)) & 1u)) goto done6;
    input = load<U32>(6470596u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2763
void owners2763(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6470332u, 0)) goto done2;
    input = load<U32>(6470328u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6470328u, 0, 4294967295u);
done2:;
    if (!load<U8>(6470324u, 0)) goto done3;
    input = load<U32>(6470316u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6470292u, 0)) & 1u)) goto done4;
    input = load<U32>(6470284u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6470216u, 0)) & 1u)) goto done5;
    input = load<U32>(6470208u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6470172u, 0)) & 1u)) goto done6;
    input = load<U32>(6470164u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

// 原函式 2767
void owners2767(U32 input) {
    U32 value1 = 0;
    if (!load<U8>(6471628u, 0)) goto done2;
    input = load<U32>(6471624u, 0);
    if (input == 4294967295u) goto done2;
    releasepathid(input);
    store<U32>(6471624u, 0, 4294967295u);
done2:;
    if (!load<U8>(6471620u, 0)) goto done3;
    input = load<U32>(6471612u, 0);
    if (!input) goto done3;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, (value1 - 1u));
    if (value1 != 1u) goto done3;
    indirect371((input + 4u));
    freeblock(input);
done3:;
    if (!(U32(load<U8>(6471588u, 0)) & 1u)) goto done4;
    input = load<U32>(6471580u, 0);
    if (!input) goto done4;
    freeblock(input);
done4:;
    if (!(U32(load<U8>(6471512u, 0)) & 1u)) goto done5;
    input = load<U32>(6471504u, 0);
    if (!input) goto done5;
    freeblock(input);
done5:;
    if (!(U32(load<U8>(6471468u, 0)) & 1u)) goto done6;
    input = load<U32>(6471460u, 0);
    if (!input) goto done6;
    freeblock(input);
done6:;
}

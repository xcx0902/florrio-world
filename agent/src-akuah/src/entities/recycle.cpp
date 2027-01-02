#include "functions.hpp"
#include "entities/textstorage.hpp"

// 原函式 2420
void recyclecomponents(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, frame = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest7;
    U32 copydest8;
    U32 copydest9;
    U32 copydest10;
    U32 copydest11;
    U32 copydest12;
    U32 copydest13;
    U32 copydest14;
    U32 copydest15;
    U32 copydest16;
    U32 copydest17;
    U32 copydest18;
    U32 copydest20;
    U32 copydest21;
    U32 copydest22;
    U32 copydest23;
    U32 value13 = 0, word0, word1, word2;
    U32 copydest19;
    U64 value14 = 0, value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(input, 64);
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 254u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 48);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 40);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 48) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 40, (value5 - 1u));
        value4 = load<U32>(input, 64);
        textview{value4, 316}.release();
        textview{value4, 268}.release();
        textview{value4, 220}.release();
        value1 = load<U32>(value4, 116);
        store<U32>(value1, 8, load<U32>(value4, 120));
        store<U32>(load<U32>(value4, 120), 4u, value1);
        value3 = load<U32>(value4, 48);
        value1 = load<U32>(value4, 40);
        word0 = value1;
        if (!word0) goto done6;
        value2 = value3;
        value5 = value1 * 12u;
        value6 = value5 - 12u;
        value7 = (udiv(value6, 12u) + 1u) & 3u;
        if (value7) {
            value1 = 0u;
            do {
                value8 = load<U32>(value2, 4);
                store<U32>(value8, 8, load<U32>(value2, 8));
                store<U32>(load<U32>(value2, 8), 4u, value8);
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value7);
        }
        if (value6 < 36u) goto done6;
        value1 = value3 + value5;
        do {
            value5 = load<U32>(value2, 4);
            store<U32>(value5, 8, load<U32>(value2, 8));
            store<U32>(load<U32>(value2, 8), 4u, value5);
            value5 = load<U32>(value2, 16);
            store<U32>(value5, 8, load<U32>(value2, 20));
            store<U32>(load<U32>(value2, 20), 4u, value5);
            value5 = load<U32>(value2, 28);
            store<U32>(value5, 8, load<U32>(value2, 32));
            store<U32>(load<U32>(value2, 32), 4u, value5);
            value5 = load<U32>(value2, 40);
            store<U32>(value5, 8, load<U32>(value2, 44));
            store<U32>(load<U32>(value2, 44), 4u, value5);
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value1);
    done6:;
        store<U32>(value4, 40, 0u);
        freeblock(value3);
        value1 = load<U32>(value4, 32);
        store<U32>(value1, 8, load<U32>(value4, 36));
        store<U32>(load<U32>(value4, 36), 4u, value1);
        value7 = load<U32>(input, 64);
        if (!value7) goto done10;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 28);
        word0 = value1;
        value5 = load<U32>(value2, 24);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 32);
            goto done11;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 32);
        value1 = allocblock((value3 << 2));
        copydest = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 32, copydest);
        store<U32>(value2, 28, value3);
    done11:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 24, value4);
        if (S32(value4) < 2) goto done10;
        value6 = load<U32>(value2, 32);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done10;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done15;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done15:;
        store<U32>(value4, 0, value7);
    done10:;
        store<U32>(input, 64, 0u);
    }
    value3 = load<U32>(input, 68);
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 253u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 92);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 84);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 92) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 84, (value5 - 1u));
        value7 = load<U32>(input, 68);
        if (!value7) goto done17;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 72);
        word0 = value1;
        value5 = load<U32>(value2, 68);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 76);
            goto done18;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 76);
        value1 = allocblock((value3 << 2));
        copydest2 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 76, copydest2);
        store<U32>(value2, 72, value3);
    done18:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 68, value4);
        if (S32(value4) < 2) goto done17;
        value6 = load<U32>(value2, 76);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done17;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done22;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done22:;
        store<U32>(value4, 0, value7);
    done17:;
        store<U32>(input, 68, 0u);
    }
    value3 = load<U32>(input, 72);
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 251u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 136);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 128);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 136) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 128, (value5 - 1u));
        value1 = load<U32>(input, 72);
        word0 = value1;
        if (!load<U8>(word0, 724)) goto done24;
        textview{value1, 696}.release();
    done24:;
        store<U8>(value1, 32, 0u);
        value3 = load<U32>(value1, 24);
        store<U32>(value1, 24, 0u);
        if (value3) {
            word0 = value3;
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value7 = load<U32>(input, 72);
        if (!value7) goto done26;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 116);
        word0 = value1;
        value5 = load<U32>(value2, 112);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 120);
            goto done27;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 120);
        value1 = allocblock((value3 << 2));
        copydest3 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 120, copydest3);
        store<U32>(value2, 116, value3);
    done27:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 112, value4);
        if (S32(value4) < 2) goto done26;
        value6 = load<U32>(value2, 120);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done26;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done31;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done31:;
        store<U32>(value4, 0, value7);
    done26:;
        store<U32>(input, 72, 0u);
    }
    value3 = entities::entityview{input}.radius();
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 247u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 180);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 172);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 180) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 172, (value5 - 1u));
        value7 = entities::entityview{input}.radius();
        if (!value7) goto done33;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 160);
        word0 = value1;
        value5 = load<U32>(value2, 156);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 164);
            goto done34;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 164);
        value1 = allocblock((value3 << 2));
        copydest4 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 164, copydest4);
        store<U32>(value2, 160, value3);
    done34:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 156, value4);
        if (S32(value4) < 2) goto done33;
        value6 = load<U32>(value2, 164);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done33;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done38;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done38:;
        store<U32>(value4, 0, value7);
    done33:;
        entities::entityview{input}.setradius(0u);
    }
    value4 = entities::entityview{input}.handle();
    value14 = (U64(((value4 & 32767u) ^ (value4 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value15 = (value14 & 127ull) * 72340172838076673ull;
    value3 = U32(value14) >> 7;
    value2 = entities::entityview{input}.registry();
    value10 = value2 + 216u;
    value9 = load<U32>(value2, 220);
    value1 = load<U32>(value2, 228);
    value5 = load<U32>(value2, 216);
    value7 = 0u;
repeat40:;
    value3 = value1 & value3;
    value16 = load<U64>((value5 + value3), 0u);
    value14 = value16 ^ value15;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value3) & value1;
            value6 = value9 + (value8 << 3);
            if (load<U32>(value6, 0) == value4) goto done41;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done39;
    value7 = value7 + 8u;
    value3 = value7 + value3;
    goto repeat40;
done41:;
    if (value1 == value8) goto done39;
    value1 = load<U32>(value6, 4);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) & 239u));
    value3 = load<U32>(value2, 248);
    value4 = load<U16>(value1, 4);
    value7 = value4 << 2;
    value9 = load<U32>(value2, 240);
    store<U32>((value3 + value7), 0u, (load<U32>(((value3 + (value9 << 2)) - 4u), 0u)));
    word0 = load<U32>(value2, 248) + value7;
    store<U16>(load<U32>(word0, 0), 4u, value4);
    store<U32>(value2, 240, (value9 - 1u));
    value3 = load<U32>(value1, 112);
    store<U32>(value3, 8, load<U32>(value1, 116));
    store<U32>(load<U32>(value1, 116), 4u, value3);
    value3 = load<U32>(value1, 100);
    store<U32>(value3, 8, load<U32>(value1, 104));
    store<U32>(load<U32>(value1, 104), 4u, value3);
    value3 = load<U32>(value1, 88);
    store<U32>(value3, 8, load<U32>(value1, 92));
    store<U32>(load<U32>(value1, 92), 4u, value3);
    value3 = load<U32>(value1, 76);
    store<U32>(value3, 8, load<U32>(value1, 80));
    store<U32>(load<U32>(value1, 80), 4u, value3);
    value3 = load<U32>((value1 + 64u), 0u);
    store<U32>(value3, 8, load<U32>(value1, 68));
    store<U32>(load<U32>(value1, 68), 4u, value3);
    value3 = load<U32>(value1, 52);
    store<U32>(value3, 8, load<U32>(value1, 56));
    store<U32>(load<U32>(value1, 56), 4u, value3);
    value3 = load<U32>(value1, 40);
    store<U32>(value3, 8, load<U32>(value1, 44));
    store<U32>(load<U32>(value1, 44), 4u, value3);
    value3 = load<U32>(value1, 28);
    store<U32>(value3, 8, load<U32>(value1, 32));
    store<U32>(load<U32>(value1, 32), 4u, value3);
    value9 = value5 + value8;
    value8 = load<U32>(value6, 4);
    if (!value8) goto done44;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 204);
    word0 = value1;
    value5 = load<U32>(value2, 200);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 208);
        goto done45;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value7 = load<U32>(value2, 208);
    value1 = allocblock((value3 << 2));
    copydest5 = copymemory(value1, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value2, 208, copydest5);
    store<U32>(value2, 204, value3);
done45:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 200, value4);
    if (S32(value4) < 2) goto done44;
    value7 = load<U32>(value2, 208);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value7 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value7 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done44;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done49;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done49:;
    store<U32>(value4, 0, value8);
done44:;
    recordwriters684((frame + 8u), value10, (U64(value9) | (U64(value6) << (32ull & 63))));
done39:;
    value3 = entities::entityview{input}.flash();
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 223u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 292);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 284);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 292) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 284, (value5 - 1u));
        value1 = entities::entityview{input}.flash();
        entities::flashview{value1}.setcount(0u);
        freeblock(entities::flashview{value1}.entries());
        value7 = entities::entityview{input}.flash();
        if (!value7) goto done51;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 272);
        word0 = value1;
        value5 = load<U32>(value2, 268);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 276);
            goto done52;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 276);
        value1 = allocblock((value3 << 2));
        copydest6 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 276, copydest6);
        store<U32>(value2, 272, value3);
    done52:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 268, value4);
        if (S32(value4) < 2) goto done51;
        value6 = load<U32>(value2, 276);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done51;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done56;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done56:;
        store<U32>(value4, 0, value7);
    done51:;
        entities::entityview{input}.setflash(0u);
    }
    value3 = entities::entityview{input}.pose();
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 191u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 336);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 328);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 336) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 328, (value5 - 1u));
        value4 = entities::entityview{input}.pose();
        value1 = load<U32>(value4, 296);
        store<U32>(value1, 8, load<U32>(value4, 300));
        store<U32>(load<U32>(value4, 300), 4u, value1);
        value1 = load<U32>(value4, 24);
        store<U32>(value1, 8, load<U32>(value4, 28));
        store<U32>(load<U32>(value4, 28), 4u, value1);
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 316);
        word0 = value1;
        value5 = load<U32>(value2, 312);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value1 = load<U32>(value2, 320);
            goto done58;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value6);
        value7 = load<U32>(value2, 320);
        value1 = allocblock((value3 << 2));
        copydest7 = copymemory(value1, value7, (value5 << 2));
        freeblock(value7);
        store<U32>(value2, 320, copydest7);
        store<U32>(value2, 316, value3);
    done58:;
        store<U32>((value1 + (value5 << 2)), 0u, value4);
        store<U32>(value2, 312, value6);
        if (S32(value6) < 2) goto done61;
        value7 = load<U32>(value2, 320);
        value2 = ((value6 & 1073741823u) - 2u) >> 1;
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value7 + (value6 << 2)) - 4u;
        value6 = load<U32>(value3, 0);
        if (word0 >= value6) goto done61;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done63;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value7 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value6);
    done63:;
        store<U32>(value4, 0, value6);
    done61:;
        entities::entityview{input}.setpose(0u);
    }
    value3 = load<U32>(input, 88);
    if (value3) {
        store<U8>(input, 57, (U32(load<U8>(input, 57)) & 127u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 380);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 372);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 380) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 372, (value5 - 1u));
        value3 = load<U32>(input, 88);
        value1 = load<U32>(value3, 32);
        store<U32>(value3, 32, 0u);
        if (value1) {
            freeblock(value1);
        }
        value7 = load<U32>(input, 88);
        if (!value7) goto done66;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 360);
        word0 = value1;
        value5 = load<U32>(value2, 356);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 364);
            goto done67;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 364);
        value1 = allocblock((value3 << 2));
        copydest8 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 364, copydest8);
        store<U32>(value2, 360, value3);
    done67:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 356, value4);
        if (S32(value4) < 2) goto done66;
        value6 = load<U32>(value2, 364);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done66;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done71;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done71:;
        store<U32>(value4, 0, value7);
    done66:;
        store<U32>(input, 88, 0u);
    }
    value1 = entities::entityview{input}.registry();
    value3 = load<U8>(input, 58);
    if (value3 & 1u) {
        value2 = load<U32>(value1, 1388);
        store<U8>(input, 58, (value3 & 254u));
        value3 = load<U32>(value1, 392);
        value2 = load<U16>(value2, 12);
        value4 = value2 << 2;
        value5 = load<U32>(value1, 384);
        store<U32>((value3 + value4), 0u, (load<U32>(((value3 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 392) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value2);
        store<U32>(value1, 384, (value5 - 1u));
        value1 = entities::entityview{input}.registry();
        store<U8>(value1, 0, 0u);
    }
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value9 = value1 + 428u;
    value11 = load<U32>(value1, 432);
    value3 = load<U32>(value1, 440);
    value8 = load<U32>(value1, 428);
    value4 = 0u;
    value6 = U32(value14) >> 7;
    value5 = value6;
    word0 = value5;
repeat74:;
    value5 = value3 & value5;
    value15 = load<U64>((value8 + value5), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value5) & value3;
            value7 = value11 + (value10 << 3);
            if (load<U32>(value7, 0) == value2) goto done75;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done73;
    value4 = value4 + 8u;
    value5 = value4 + value5;
    goto repeat74;
done75:;
    if (value3 == value10) goto done73;
    value3 = load<U32>(value7, 4);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) & 253u));
    value2 = load<U32>(value1, 460);
    value3 = load<U16>(value3, 4);
    value4 = value3 << 2;
    value5 = load<U32>(value1, 452);
    store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 460) + value4;
    store<U16>(load<U32>(word0, 0), 4u, value3);
    store<U32>(value1, 452, (value5 - 1u));
    value10 = value8 + value10;
    value8 = load<U32>(value7, 4);
    if (!value8) goto done78;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 416);
    word0 = value1;
    value5 = load<U32>(value2, 412);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 420);
        goto done79;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(value2, 420);
    value1 = allocblock((value3 << 2));
    copydest9 = copymemory(value1, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value2, 420, copydest9);
    store<U32>(value2, 416, value3);
done79:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 412, value4);
    if (S32(value4) < 2) goto done78;
    value6 = load<U32>(value2, 420);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value6 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value6 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done78;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done83;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done83:;
    store<U32>(value4, 0, value8);
done78:;
    recordwriters684((frame + 8u), value9, (U64(value10) | (U64(value7) << (32ull & 63))));
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value6 = U32(value14) >> 7;
    value1 = entities::entityview{input}.registry();
done73:;
    value10 = value1 + 496u;
    value9 = load<U32>(value1, 500);
    value3 = load<U32>(value1, 508);
    value7 = load<U32>(value1, 496);
    value4 = 0u;
repeat85:;
    value5 = value3 & value6;
    value15 = load<U64>((value7 + value5), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value5) & value3;
            value6 = value9 + (value8 << 3);
            if (load<U32>(value6, 0) == value2) goto done86;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done84;
    value4 = value4 + 8u;
    value6 = value4 + value5;
    goto repeat85;
done86:;
    if (value3 == value8) goto done84;
    value4 = load<U32>(value6, 4);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) & 251u));
    value3 = load<U32>(value1, 528);
    value2 = load<U16>(value4, 4);
    value5 = value2 << 2;
    value9 = load<U32>(value1, 520);
    store<U32>((value3 + value5), 0u, (load<U32>(((value3 + (value9 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 528) + value5;
    store<U16>(load<U32>(word0, 0), 4u, value2);
    store<U32>(value1, 520, (value9 - 1u));
    owners978(load<U32>(value4, 260), (value4 + 252u));
    value1 = 0u;
    store<U32>(value4, 288, 0u);
    freeblock(load<U32>(value4, 296));
    value3 = load<U32>(value4, 284);
    value5 = load<U32>(value4, 276);
    if (value5) {
        value2 = value3;
        value9 = value5 & 3u;
        if (value9) {
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value1 = value3 + (value5 * 12u);
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                store<U32>(value2, 12, 0u);
                freeblock(load<U32>(value2, 20));
                store<U32>(value2, 24, 0u);
                freeblock(load<U32>(value2, 32));
                store<U32>(value2, 36, 0u);
                freeblock(load<U32>(value2, 44));
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value1);
        }
        value3 = load<U32>(value4, 284);
    }
    value1 = 0u;
    store<U32>(value4, 276, 0u);
    freeblock(value3);
    store<U32>(value4, 264, 0u);
    freeblock(load<U32>(value4, 272));
    store<U32>(value4, 252, 0u);
    freeblock(load<U32>(value4, 260));
    owners979(load<U32>(value4, 212), (value4 + 204u));
    store<U32>(value4, 240, 0u);
    freeblock(load<U32>(value4, 248));
    value3 = load<U32>(value4, 236);
    value5 = load<U32>(value4, 228);
    if (value5) {
        value2 = value3;
        value9 = value5 & 3u;
        if (value9) {
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value1 = value3 + (value5 * 12u);
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                store<U32>(value2, 12, 0u);
                freeblock(load<U32>(value2, 20));
                store<U32>(value2, 24, 0u);
                freeblock(load<U32>(value2, 32));
                store<U32>(value2, 36, 0u);
                freeblock(load<U32>(value2, 44));
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value1);
        }
        value3 = load<U32>(value4, 236);
    }
    value1 = 0u;
    store<U32>(value4, 228, 0u);
    freeblock(value3);
    store<U32>(value4, 216, 0u);
    freeblock(load<U32>(value4, 224));
    store<U32>(value4, 204, 0u);
    freeblock(load<U32>(value4, 212));
    owners980(load<U32>(value4, 164), (value4 + 156u));
    store<U32>(value4, 192, 0u);
    freeblock(load<U32>(value4, 200));
    value3 = load<U32>(value4, 188);
    value5 = load<U32>(value4, 180);
    if (value5) {
        value2 = value3;
        value9 = value5 & 3u;
        if (value9) {
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value1 = value3 + (value5 * 12u);
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                store<U32>(value2, 12, 0u);
                freeblock(load<U32>(value2, 20));
                store<U32>(value2, 24, 0u);
                freeblock(load<U32>(value2, 32));
                store<U32>(value2, 36, 0u);
                freeblock(load<U32>(value2, 44));
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value1);
        }
        value3 = load<U32>(value4, 188);
    }
    value1 = 0u;
    store<U32>(value4, 180, 0u);
    freeblock(value3);
    store<U32>(value4, 168, 0u);
    freeblock(load<U32>(value4, 176));
    store<U32>(value4, 156, 0u);
    freeblock(load<U32>(value4, 164));
    owners981(load<U32>(value4, 116), (value4 + 108u));
    store<U32>(value4, 144, 0u);
    freeblock(load<U32>(value4, 152));
    value3 = load<U32>(value4, 140);
    value5 = load<U32>(value4, 132);
    if (value5) {
        value2 = value3;
        value9 = value5 & 3u;
        if (value9) {
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value1 = value3 + (value5 * 12u);
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                store<U32>(value2, 12, 0u);
                freeblock(load<U32>(value2, 20));
                store<U32>(value2, 24, 0u);
                freeblock(load<U32>(value2, 32));
                store<U32>(value2, 36, 0u);
                freeblock(load<U32>(value2, 44));
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value1);
        }
        value3 = load<U32>(value4, 140);
    }
    value1 = 0u;
    store<U32>(value4, 132, 0u);
    freeblock(value3);
    store<U32>(value4, 120, 0u);
    freeblock(load<U32>(value4, 128));
    store<U32>(value4, 108, 0u);
    freeblock(load<U32>(value4, 116));
    owners982(load<U32>(value4, 68), (value4 + 60u));
    store<U32>(value4, 96, 0u);
    freeblock(load<U32>(value4, 104));
    value3 = load<U32>(value4, 92);
    value5 = load<U32>(value4, 84);
    if (value5) {
        value2 = value3;
        value9 = value5 & 3u;
        if (value9) {
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value9);
        }
        if (((value5 - 1u) & 1073741823u) >= 3u) {
            value1 = value3 + (value5 * 12u);
            do {
                store<U32>(value2, 0, 0u);
                freeblock(load<U32>(value2, 8));
                store<U32>(value2, 12, 0u);
                freeblock(load<U32>(value2, 20));
                store<U32>(value2, 24, 0u);
                freeblock(load<U32>(value2, 32));
                store<U32>(value2, 36, 0u);
                freeblock(load<U32>(value2, 44));
                value2 = value2 + 48u;
                word0 = value2;
            } while (word0 != value1);
        }
        value3 = load<U32>(value4, 92);
    }
    store<U32>(value4, 84, 0u);
    freeblock(value3);
    store<U32>(value4, 72, 0u);
    freeblock(load<U32>(value4, 80));
    store<U32>(value4, 60, 0u);
    freeblock(load<U32>(value4, 68));
    value1 = load<U32>(value4, 36);
    word0 = value1;
    if (!word0) goto done114;
    value3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value3 - 1u));
    if (value3) goto done114;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done114:;
    value9 = value7 + value8;
    value1 = load<U32>(value4, 16);
    store<U32>(value1, 8, load<U32>(value4, 20));
    store<U32>(load<U32>(value4, 20), 4u, value1);
    value8 = load<U32>(value6, 4);
    if (!value8) goto done115;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 484);
    word0 = value1;
    value5 = load<U32>(value2, 480);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 488);
        goto done116;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value7 = load<U32>(value2, 488);
    value1 = allocblock((value3 << 2));
    copydest10 = copymemory(value1, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value2, 488, copydest10);
    store<U32>(value2, 484, value3);
done116:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 480, value4);
    if (S32(value4) < 2) goto done115;
    value7 = load<U32>(value2, 488);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value7 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value7 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done115;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done120;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done120:;
    store<U32>(value4, 0, value8);
done115:;
    recordwriters684((frame + 8u), value10, (U64(value9) | (U64(value6) << (32ull & 63))));
done84:;
    value3 = load<U8>(input, 58);
    if (value3 & 8u) {
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 1388);
        store<U8>(input, 58, (value3 & 247u));
        value3 = load<U32>(value1, 540);
        value2 = load<U16>(value2, 76);
        value4 = value2 << 2;
        value5 = load<U32>(value1, 532);
        store<U32>((value3 + value4), 0u, (load<U32>(((value3 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 540) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value2);
        store<U32>(value1, 532, (value5 - 1u));
        store<U8>(entities::entityview{input}.registry(), 1u, 0u);
    }
    value3 = load<U32>(input, 92);
    if (value3) {
        store<U8>(input, 58, (U32(load<U8>(input, 58)) & 239u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 584);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 576);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 584) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 576, (value5 - 1u));
        value4 = load<U32>(input, 92);
        value1 = load<U32>(value4, 352);
        store<U32>(value1, 8, load<U32>(value4, 356));
        store<U32>(load<U32>(value4, 356), 4u, value1);
        value1 = load<U32>(value4, 340);
        store<U32>(value1, 8, load<U32>(value4, 344));
        store<U32>(load<U32>(value4, 344), 4u, value1);
        if (!load<U8>(value4, 128)) goto done123;
        textview{value4, 116}.release();
        textview{value4, 104}.release();
    done123:;
        value1 = 0u;
        store<U32>(value4, 92, 0u);
        freeblock(load<U32>(value4, 100));
        value3 = load<U32>(value4, 88);
        value5 = load<U32>(value4, 80);
        if (!value5) goto done125;
        value2 = value3;
        value5 = value5 * 12u;
        value6 = value5 - 12u;
        value7 = (udiv(value6, 12u) + 1u) & 3u;
        if (value7) {
            do {
                value8 = load<U32>(value2, 4);
                store<U32>(value8, 8, load<U32>(value2, 8));
                store<U32>(load<U32>(value2, 8), 4u, value8);
                value2 = value2 + 12u;
                ++value1;
                word0 = value1;
            } while (word0 != value7);
        }
        if (value6 < 36u) goto done125;
        value1 = value3 + value5;
        do {
            value5 = load<U32>(value2, 4);
            store<U32>(value5, 8, load<U32>(value2, 8));
            store<U32>(load<U32>(value2, 8), 4u, value5);
            value5 = load<U32>(value2, 16);
            store<U32>(value5, 8, load<U32>(value2, 20));
            store<U32>(load<U32>(value2, 20), 4u, value5);
            value5 = load<U32>(value2, 28);
            store<U32>(value5, 8, load<U32>(value2, 32));
            store<U32>(load<U32>(value2, 32), 4u, value5);
            value5 = load<U32>(value2, 40);
            store<U32>(value5, 8, load<U32>(value2, 44));
            store<U32>(load<U32>(value2, 44), 4u, value5);
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value1);
    done125:;
        store<U32>(value4, 80, 0u);
        freeblock(value3);
        if (!load<U8>(value4, 52)) goto done129;
        textview{value4, 40}.release();
    done129:;
        value1 = load<U8>(value4, 36);
        word0 = value1;
        if (word0 != 255u) {
            word0 = frame + 8u;
            word1 = value4 + 24u;
            word2 = load<U32>(((value1 << 2) + 4428400u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 36, 255u);
        value1 = load<U32>(value4, 16);
        store<U32>(value1, 8, load<U32>(value4, 20));
        store<U32>(load<U32>(value4, 20), 4u, value1);
        value7 = load<U32>(input, 92);
        if (!value7) goto done131;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 564);
        word0 = value1;
        value5 = load<U32>(value2, 560);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 568);
            goto done132;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 568);
        value1 = allocblock((value3 << 2));
        copydest11 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 568, copydest11);
        store<U32>(value2, 564, value3);
    done132:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 560, value4);
        if (S32(value4) < 2) goto done131;
        value6 = load<U32>(value2, 568);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done131;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done136;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done136:;
        store<U32>(value4, 0, value7);
    done131:;
        store<U32>(input, 92, 0u);
    }
    value3 = load<U32>(input, 96);
    if (value3) {
        store<U8>(input, 58, (U32(load<U8>(input, 58)) & 223u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 628);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 620);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 628) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 620, (value5 - 1u));
        value7 = load<U32>(input, 96);
        if (!value7) goto done138;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 608);
        word0 = value1;
        value5 = load<U32>(value2, 604);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 612);
            goto done139;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 612);
        value1 = allocblock((value3 << 2));
        copydest12 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 612, copydest12);
        store<U32>(value2, 608, value3);
    done139:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 604, value4);
        if (S32(value4) < 2) goto done138;
        value6 = load<U32>(value2, 612);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done138;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done143;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done143:;
        store<U32>(value4, 0, value7);
    done138:;
        store<U32>(input, 96, 0u);
    }
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value1 = entities::entityview{input}.registry();
    value9 = value1 + 664u;
    value11 = load<U32>(value1, 668);
    value5 = load<U32>(value1, 676);
    value8 = load<U32>(value1, 664);
    value4 = 0u;
    value6 = U32(value14) >> 7;
    value3 = value6;
    word0 = value3;
repeat145:;
    value3 = value3 & value5;
    value15 = load<U64>((value8 + value3), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value3) & value5;
            value7 = value11 + (value10 << 3);
            if (load<U32>(value7, 0) == value2) goto done146;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done144;
    value4 = value4 + 8u;
    value3 = value4 + value3;
    goto repeat145;
done146:;
    if (value5 == value10) goto done144;
    value3 = load<U32>(value7, 4);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) & 191u));
    value2 = load<U32>(value1, 696);
    value4 = load<U16>(value3, 4);
    value5 = value4 << 2;
    value6 = load<U32>(value1, 688);
    store<U32>((value2 + value5), 0u, (load<U32>(((value2 + (value6 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 696) + value5;
    store<U16>(load<U32>(word0, 0), 4u, value4);
    store<U32>(value1, 688, (value6 - 1u));
    if (S32(load<S8>(value3, 75)) < 0) {
        freeblock((load<U32>((value3 + 64u), 0u)));
    }
    textview{value3, 24}.release();
    textview{value3, 12}.release();
    value10 = value8 + value10;
    value8 = load<U32>(value7, 4);
    if (!value8) goto done152;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 652);
    word0 = value1;
    value5 = load<U32>(value2, 648);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 656);
        goto done153;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(value2, 656);
    value1 = allocblock((value3 << 2));
    copydest13 = copymemory(value1, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value2, 656, copydest13);
    store<U32>(value2, 652, value3);
done153:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 648, value4);
    if (S32(value4) < 2) goto done152;
    value6 = load<U32>(value2, 656);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value6 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value6 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done152;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done157;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done157:;
    store<U32>(value4, 0, value8);
done152:;
    recordwriters684((frame + 8u), value9, (U64(value10) | (U64(value7) << (32ull & 63))));
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value6 = U32(value14) >> 7;
    value1 = entities::entityview{input}.registry();
done144:;
    value10 = value1 + 732u;
    value9 = load<U32>(value1, 736);
    value3 = load<U32>(value1, 744);
    value5 = load<U32>(value1, 732);
    value4 = 0u;
repeat159:;
    value7 = value3 & value6;
    value15 = load<U64>((value5 + value7), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value7) & value3;
            value6 = value9 + (value8 << 3);
            if (load<U32>(value6, 0) == value2) goto done160;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done158;
    value4 = value4 + 8u;
    value6 = value4 + value7;
    goto repeat159;
done160:;
    if (value3 == value8) goto done158;
    value3 = load<U32>(value6, 4);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) & 127u));
    value2 = load<U32>(value1, 764);
    value4 = load<U16>(value3, 4);
    value7 = value4 << 2;
    value9 = load<U32>(value1, 756);
    store<U32>((value2 + value7), 0u, (load<U32>(((value2 + (value9 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 764) + value7;
    store<U16>(load<U32>(word0, 0), 4u, value4);
    store<U32>(value1, 756, (value9 - 1u));
    if (!load<U8>(value3, 456)) goto done163;
    if (!load<U8>(value3, 452)) goto done164;
    value1 = load<U32>(value3, 448);
    word0 = value1;
    if (word0 == 4294967295u) goto done164;
    releasepathid(value1);
    store<U32>(value3, 448, 4294967295u);
done164:;
    if (!load<U8>(value3, 444)) goto done165;
    value1 = load<U32>(value3, 436);
    word0 = value1;
    if (!word0) goto done165;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done165;
    indirect371((value1 + 4u));
    freeblock(value1);
done165:;
    if (!(U32(load<U8>(value3, 412)) & 1u)) goto done166;
    value1 = load<U32>(value3, 404);
    word0 = value1;
    if (!word0) goto done166;
    freeblock(value1);
done166:;
    if (!(U32(load<U8>(value3, 336)) & 1u)) goto done167;
    value1 = load<U32>(value3, 328);
    word0 = value1;
    if (!word0) goto done167;
    freeblock(value1);
done167:;
    if (!(U32(load<U8>(value3, 292)) & 1u)) goto done163;
    value1 = load<U32>(value3, 284);
    word0 = value1;
    if (!word0) goto done163;
    freeblock(value1);
done163:;
    value9 = value5 + value8;
    value8 = load<U32>(value6, 4);
    if (!value8) goto done168;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 720);
    word0 = value1;
    value5 = load<U32>(value2, 716);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 724);
        goto done169;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value7 = load<U32>(value2, 724);
    value1 = allocblock((value3 << 2));
    copydest14 = copymemory(value1, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value2, 724, copydest14);
    store<U32>(value2, 720, value3);
done169:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 716, value4);
    if (S32(value4) < 2) goto done168;
    value7 = load<U32>(value2, 724);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value7 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value7 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done168;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done173;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done173:;
    store<U32>(value4, 0, value8);
done168:;
    recordwriters684((frame + 8u), value10, (U64(value9) | (U64(value6) << (32ull & 63))));
done158:;
    value3 = load<U32>(input, 100);
    if (value3) {
        store<U8>(input, 59, (U32(load<U8>(input, 59)) & 254u));
        value1 = entities::entityview{input}.registry();
        value2 = load<U32>(value1, 808);
        value3 = load<U16>(value3, 4);
        value4 = value3 << 2;
        value5 = load<U32>(value1, 800);
        store<U32>((value2 + value4), 0u, (load<U32>(((value2 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 808) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 800, (value5 - 1u));
        value3 = load<U32>(input, 100);
        value1 = load<U32>(value3, 32);
        store<U32>(value3, 32, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value7 = load<U32>(input, 100);
        if (!value7) goto done176;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>(value2, 788);
        word0 = value1;
        value5 = load<U32>(value2, 784);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>(value2, 792);
            goto done177;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(value2, 792);
        value1 = allocblock((value3 << 2));
        copydest15 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value2, 792, copydest15);
        store<U32>(value2, 788, value3);
    done177:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 784, value4);
        if (S32(value4) < 2) goto done176;
        value6 = load<U32>(value2, 792);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done176;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done181;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done181:;
        store<U32>(value4, 0, value7);
    done176:;
        store<U32>(input, 100, 0u);
    }
    value1 = entities::entityview{input}.registry();
    value2 = load<U8>(input, 59);
    if (value2 & 2u) {
        value3 = load<U32>(value1, 1388);
        store<U8>(input, 59, (value2 & 253u));
        value2 = load<U32>(value1, 820);
        value4 = load<U16>(value3, 108);
        value5 = value4 << 2;
        value6 = load<U32>(value1, 812);
        store<U32>((value2 + value5), 0u, (load<U32>(((value2 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 820) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value4);
        store<U32>(value1, 812, (value6 - 1u));
        entities::releaserostertexts(value3);
        value1 = entities::entityview{input}.registry();
        store<U8>(value1, 2, 0u);
    }
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value9 = value1 + 856u;
    value11 = load<U32>(value1, 860);
    value3 = load<U32>(value1, 868);
    value8 = load<U32>(value1, 856);
    value4 = 0u;
    value6 = U32(value14) >> 7;
    value5 = value6;
    word0 = value5;
repeat194:;
    value5 = value3 & value5;
    value15 = load<U64>((value8 + value5), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value5) & value3;
            value7 = value11 + (value10 << 3);
            if (load<U32>(value7, 0) == value2) goto done195;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done193;
    value4 = value4 + 8u;
    value5 = value4 + value5;
    goto repeat194;
done195:;
    if (value3 == value10) goto done193;
    value3 = load<U32>(value7, 4);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) & 251u));
    value2 = load<U32>(value1, 888);
    value4 = load<U16>(value3, 4);
    value5 = value4 << 2;
    value6 = load<U32>(value1, 880);
    store<U32>((value2 + value5), 0u, (load<U32>(((value2 + (value6 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 888) + value5;
    store<U16>(load<U32>(word0, 0), 4u, value4);
    store<U32>(value1, 880, (value6 - 1u));
    textview{value3, 156}.release();
    textview{value3, 108}.release();
    textview{value3, 60}.release();
    value10 = value8 + value10;
    value8 = load<U32>(value7, 4);
    if (!value8) goto done201;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 844);
    word0 = value1;
    value5 = load<U32>(value2, 840);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 848);
        goto done202;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(value2, 848);
    value1 = allocblock((value3 << 2));
    copydest16 = copymemory(value1, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value2, 848, copydest16);
    store<U32>(value2, 844, value3);
done202:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 840, value4);
    if (S32(value4) < 2) goto done201;
    value6 = load<U32>(value2, 848);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value6 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value6 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done201;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done206;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done206:;
    store<U32>(value4, 0, value8);
done201:;
    recordwriters684((frame + 8u), value9, (U64(value10) | (U64(value7) << (32ull & 63))));
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value6 = U32(value14) >> 7;
    value1 = entities::entityview{input}.registry();
done193:;
    value10 = value1 + 924u;
    value9 = load<U32>(value1, 928);
    value3 = load<U32>(value1, 936);
    value7 = load<U32>(value1, 924);
    value4 = 0u;
repeat208:;
    value5 = value3 & value6;
    value15 = load<U64>((value7 + value5), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value5) & value3;
            value6 = value9 + (value8 << 3);
            if (load<U32>(value6, 0) == value2) goto done209;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done207;
    value4 = value4 + 8u;
    value6 = value4 + value5;
    goto repeat208;
done209:;
    if (value3 == value8) goto done207;
    value4 = load<U32>(value6, 4);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) & 247u));
    value3 = load<U32>(value1, 956);
    value2 = load<U16>(value4, 4);
    value5 = value2 << 2;
    value9 = load<U32>(value1, 948);
    store<U32>((value3 + value5), 0u, (load<U32>(((value3 + (value9 << 2)) - 4u), 0u)));
    word0 = load<U32>(value1, 956) + value5;
    store<U16>(load<U32>(word0, 0), 4u, value2);
    store<U32>(value1, 948, (value9 - 1u));
    if (!U32(load<U8>((value4 + 5164u), 0u))) goto done212;
    value1 = load<U32>(value4, 5160);
    word0 = value1;
    if (word0 == 4294967295u) goto done212;
    releasegradientid(value1);
    store<U32>(value4, 5160, 4294967295u);
done212:;
    value5 = load<U32>(value4, 5156);
    store<U32>(value4, 5156, 0u);
    if (value5) {
        value1 = load<U8>(value5, 0);
        word0 = value1;
        if (!word0) goto done214;
        value3 = value5 + 4u;
        value2 = value3;
        word0 = value2;
        value9 = value1 * 84u;
        value11 = value9 - 84u;
        value13 = (udiv(value11, 84u) + 1u) & 7u;
        if (value13) {
            value1 = 0u;
            value2 = value3;
            do {
                store<U8>(value2, 0, 0u);
                value2 = value2 + 84u;
                ++value1;
                word0 = value1;
            } while (word0 != value13);
        }
        if (value11 < 588u) goto done214;
        value1 = value3 + value9;
        do {
            store<U8>(value2, 588, 0u);
            store<U8>(value2, 504, 0u);
            store<U8>(value2, 420, 0u);
            store<U8>(value2, 336, 0u);
            store<U8>(value2, 252, 0u);
            store<U8>(value2, 168, 0u);
            store<U8>(value2, 84, 0u);
            store<U8>(value2, 0, 0u);
            value2 = value2 + 672u;
            word0 = value2;
        } while (word0 != value1);
    done214:;
        freeblock(value5);
    }
    value9 = value7 + value8;
    store<U16>(value4, 32, 0u);
    value8 = load<U32>(value6, 4);
    if (!value8) goto done218;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 912);
    word0 = value1;
    value5 = load<U32>(value2, 908);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 916);
        goto done219;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value7 = load<U32>(value2, 916);
    value1 = allocblock((value3 << 2));
    copydest17 = copymemory(value1, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value2, 916, copydest17);
    store<U32>(value2, 912, value3);
done219:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 908, value4);
    if (S32(value4) < 2) goto done218;
    value7 = load<U32>(value2, 916);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value7 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value7 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done218;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done223;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done223:;
    store<U32>(value4, 0, value8);
done218:;
    recordwriters684((frame + 8u), value10, (U64(value9) | (U64(value6) << (32ull & 63))));
done207:;
    value1 = entities::entityview{input}.registry();
    value3 = load<U8>(input, 59);
    if (value3 & 16u) {
        value2 = load<U32>(value1, 1388);
        store<U8>(input, 59, (value3 & 239u));
        value3 = load<U32>(value1, 968);
        value2 = load<U16>(value2, 484);
        value4 = value2 << 2;
        value5 = load<U32>(value1, 960);
        store<U32>((value3 + value4), 0u, (load<U32>(((value3 + (value5 << 2)) - 4u), 0u)));
        word0 = load<U32>(value1, 968) + value4;
        store<U16>(load<U32>(word0, 0), 4u, value2);
        store<U32>(value1, 960, (value5 - 1u));
        value1 = entities::entityview{input}.registry();
        store<U8>(value1, 3, 0u);
    }
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value9 = value1 + 1004u;
    value11 = load<U32>(value1, 1008);
    value3 = load<U32>(value1, 1016);
    value8 = load<U32>(value1, 1004);
    value4 = 0u;
    value6 = U32(value14) >> 7;
    value5 = value6;
    word0 = value5;
repeat226:;
    value5 = value3 & value5;
    value15 = load<U64>((value8 + value5), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value5) & value3;
            value7 = value11 + (value10 << 3);
            if (load<U32>(value7, 0) == value2) goto done227;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done225;
    value4 = value4 + 8u;
    value5 = value4 + value5;
    goto repeat226;
done227:;
    if (value3 == value10) goto done225;
    value4 = load<U32>(value7, 4);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) & 223u));
    value3 = value1 + 1036u;
    value2 = load<U32>(value3, 0);
    value5 = load<U16>(value4, 4);
    value6 = value5 << 2;
    value11 = load<U32>(value1, 1028);
    store<U32>((value2 + value6), 0u, (load<U32>(((value2 + (value11 << 2)) - 4u), 0u)));
    word0 = load<U32>(value3, 0) + value6;
    store<U16>(load<U32>(word0, 0), 4u, value5);
    store<U32>(value1, 1028, (value11 - 1u));
    textview{value4, 6780}.release();
    value1 = value4 + 6380u;
    value2 = value4 + 5180u;
    do {
        value3 = value1 - 12u;
        if (S32(U32(load<S8>((value1 - 1u), 0u))) < 0) {
            freeblock(load<U32>(value3, 0));
        }
        value1 = value3;
        word0 = value1;
    } while (word0 != value2);
    textview{value4, 5168}.release();
    value2 = value4 + 4768u;
    value3 = value4 + 3568u;
    do {
        value1 = value2 - 12u;
        value5 = load<U32>(value1, 4);
        store<U32>(value5, 8, load<U32>(value1, 8));
        store<U32>(load<U32>(value1, 8), 4u, value5);
        value2 = value2 - 24u;
        value1 = load<U32>(value2, 4);
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(load<U32>(value2, 8), 4u, value1);
    } while (value2 != value3);
    textview{value4, 3556}.release();
    textview{value4, 2944}.release();
    textview{value4, 2432}.release();
    value10 = value8 + value10;
    value1 = value4 + 1232u;
    value2 = value4 + 32u;
    do {
        value3 = value1 - 12u;
        if (S32(U32(load<S8>((value1 - 1u), 0u))) < 0) {
            freeblock(load<U32>(value3, 0));
        }
        value1 = value3;
        word0 = value1;
    } while (word0 != value2);
    value1 = load<U32>(value4, 28);
    word0 = value1;
    if (!word0) goto done240;
    value3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value3 - 1u));
    if (value3) goto done240;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done240:;
    value8 = load<U32>(value7, 4);
    if (!value8) goto done241;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>(value2, 992);
    word0 = value1;
    value5 = load<U32>(value2, 988);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>(value2, 996);
        goto done242;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(value2, 996);
    value1 = allocblock((value3 << 2));
    copydest18 = copymemory(value1, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value2, 996, copydest18);
    store<U32>(value2, 992, value3);
done242:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 988, value4);
    if (S32(value4) < 2) goto done241;
    value6 = load<U32>(value2, 996);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value6 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value6 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done241;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done246;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done246:;
    store<U32>(value4, 0, value8);
done241:;
    recordwriters684((frame + 8u), value9, (U64(value10) | (U64(value7) << (32ull & 63))));
    value2 = entities::entityview{input}.handle();
    value14 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    value6 = U32(value14) >> 7;
    value1 = entities::entityview{input}.registry();
done225:;
    value10 = value1 + 1072u;
    value9 = load<U32>((value1 + 1076u), 0u);
    value3 = load<U32>((value1 + 1084u), 0u);
    value5 = load<U32>(value1, 1072);
    value4 = 0u;
repeat248:;
    value7 = value3 & value6;
    value15 = load<U64>((value5 + value7), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value7) & value3;
            value6 = value9 + (value8 << 3);
            if (load<U32>(value6, 0) == value2) goto done249;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done247;
    value4 = value4 + 8u;
    value6 = value4 + value7;
    goto repeat248;
done249:;
    if (value3 == value8) goto done247;
    value3 = load<U32>(value6, 4);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) & 191u));
    value2 = value1 + 1104u;
    value4 = load<U32>(value2, 0);
    value7 = load<U16>(value3, 4);
    value9 = value7 << 2;
    value11 = load<U32>(value1, 1096);
    store<U32>((value4 + value9), 0u, (load<U32>(((value4 + (value11 << 2)) - 4u), 0u)));
    word0 = load<U32>(value2, 0) + value9;
    store<U16>(load<U32>(word0, 0), 4u, value7);
    store<U32>(value1, 1096, (value11 - 1u));
    entities::releasepairedtexts(value3);
    value9 = value5 + value8;
    value8 = load<U32>(value6, 4);
    if (!value8) goto done260;
    value2 = entities::entityview{input}.registry();
    value1 = load<U32>((value2 + 1060u), 0u);
    word0 = value1;
    value5 = load<U32>((value2 + 1056u), 0u);
    value4 = value5 + 1u;
    if (word0 >= value4) {
        value1 = load<U32>((value2 + 1064u), 0u);
        goto done261;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value11 = value2 + 1064u;
    value7 = load<U32>(value11, 0);
    value1 = allocblock((value3 << 2));
    copydest19 = copymemory(value1, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value11, 0, copydest19);
    store<U32>(value2, 1060, value3);
done261:;
    store<U32>((value1 + (value5 << 2)), 0u, value8);
    store<U32>(value2, 1056, value4);
    if (S32(value4) < 2) goto done260;
    value7 = load<U32>((value2 + 1064u), 0u);
    value2 = ((value4 & 1073741823u) - 2u) >> 1;
    value1 = value7 + (value2 << 2);
    value5 = load<U32>(value1, 0);
    word0 = value5;
    value3 = (value7 + (value4 << 2)) - 4u;
    value8 = load<U32>(value3, 0);
    if (word0 >= value8) goto done260;
    do {
        value4 = value1;
        store<U32>(value3, 0, value5);
        if (!value2) goto done265;
        value3 = value4;
        value2 = sdiv<S32>((value2 - 1u), 2u);
        value1 = value7 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
    } while (word0 < value8);
done265:;
    store<U32>(value4, 0, value8);
done260:;
    recordwriters684((frame + 8u), value10, (U64(value9) | (U64(value6) << (32ull & 63))));
done247:;
    value3 = load<U32>(input, 104);
    if (value3) {
        store<U8>(input, 59, (U32(load<U8>(input, 59)) & 127u));
        value1 = entities::entityview{input}.registry();
        value2 = value1 + 1148u;
        value4 = load<U32>(value2, 0);
        value3 = load<U16>(value3, 4);
        value5 = value3 << 2;
        value6 = load<U32>(value1, 1140);
        store<U32>((value4 + value5), 0u, (load<U32>(((value4 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 1140, (value6 - 1u));
        value3 = load<U32>(input, 104);
        value1 = load<U32>(value3, 24);
        store<U32>(value3, 24, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value7 = load<U32>(input, 104);
        if (!value7) goto done268;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>((value2 + 1128u), 0u);
        word0 = value1;
        value5 = load<U32>((value2 + 1124u), 0u);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>((value2 + 1132u), 0u);
            goto done269;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value8 = value2 + 1132u;
        value6 = load<U32>(value8, 0);
        value1 = allocblock((value3 << 2));
        copydest20 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value8, 0, copydest20);
        store<U32>(value2, 1128, value3);
    done269:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 1124, value4);
        if (S32(value4) < 2) goto done268;
        value6 = load<U32>((value2 + 1132u), 0u);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done268;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done273;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done273:;
        store<U32>(value4, 0, value7);
    done268:;
        store<U32>(input, 104, 0u);
    }
    value2 = entities::entityview{input}.parentflags();
    if (value2 & 1u) {
        value3 = entities::entityview{input}.registry();
        value1 = load<U32>(value3, 1388);
        entities::entityview{input}.setparentflags((value2 & 254u));
        value2 = value3 + 1160u;
        value4 = load<U32>(value2, 0);
        value5 = load<U16>(value1, 508);
        value6 = value5 << 2;
        value7 = load<U32>(value3, 1152);
        store<U32>((value4 + value6), 0u, (load<U32>(((value4 + (value7 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value6;
        store<U16>(load<U32>(word0, 0), 4u, value5);
        store<U32>(value3, 1152, (value7 - 1u));
        textview{value1, 544}.release();
        textview{value1, 516}.release();
        store<U8>(entities::entityview{input}.registry(), 4u, 0u);
        value2 = U32(entities::entityview{input}.parentflags());
    }
    if (value2 & 2u) {
        value1 = entities::entityview{input}.registry();
        value3 = load<U32>(value1, 1388);
        entities::entityview{input}.setparentflags((value2 & 253u));
        value2 = value1 + 1172u;
        value4 = load<U32>(value2, 0);
        value3 = load<U16>(value3, 596);
        value5 = value3 << 2;
        value6 = load<U32>(value1, 1164);
        store<U32>((value4 + value5), 0u, (load<U32>(((value4 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 1164, (value6 - 1u));
        store<U8>(entities::entityview{input}.registry(), 5u, 0u);
        value2 = U32(entities::entityview{input}.parentflags());
    }
    if (value2 & 4u) {
        entities::entityview{input}.setparentflags((value2 & 251u));
        value1 = entities::entityview{input}.registry();
        value3 = value1 + 1184u;
        value2 = load<U32>(value3, 0);
        value4 = load<U16>(input, 124);
        value5 = value4 << 2;
        value6 = load<U32>(value1, 1176);
        store<U32>((value2 + value5), 0u, (load<U32>(((value2 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value3, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value4);
        store<U32>(value1, 1176, (value6 - 1u));
        value1 = load<U32>(input, 152);
        store<U32>(value1, 8, load<U32>(input, 156));
        store<U32>(load<U32>(input, 156), 4u, value1);
        value1 = load<U32>(input, 140);
        store<U32>(value1, 8, load<U32>(input, 144));
        store<U32>(load<U32>(input, 144), 4u, value1);
    }
    value3 = load<U32>(input, 108);
    if (value3) {
        entities::entityview{input}.setparentflags((U32(entities::entityview{input}.parentflags()) & 247u));
        value1 = entities::entityview{input}.registry();
        value2 = value1 + 1228u;
        value4 = load<U32>(value2, 0);
        value3 = load<U16>(value3, 4);
        value5 = value3 << 2;
        value6 = load<U32>(value1, 1220);
        store<U32>((value4 + value5), 0u, (load<U32>(((value4 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 1220, (value6 - 1u));
        value5 = load<U32>(input, 108);
        value1 = load<U32>(value5, 16);
        store<U32>(value1, 8, load<U32>(value5, 20));
        store<U32>(load<U32>(value5, 20), 4u, value1);
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>((value2 + 1208u), 0u);
        word0 = value1;
        value6 = load<U32>((value2 + 1204u), 0u);
        value4 = value6 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>((value2 + 1212u), 0u);
            goto done280;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value8 = value2 + 1212u;
        value7 = load<U32>(value8, 0);
        value1 = allocblock((value3 << 2));
        copydest21 = copymemory(value1, value7, (value6 << 2));
        freeblock(value7);
        store<U32>(value8, 0, copydest21);
        store<U32>(value2, 1208, value3);
    done280:;
        store<U32>((value1 + (value6 << 2)), 0u, value5);
        store<U32>(value2, 1204, value4);
        if (S32(value4) < 2) goto done283;
        value6 = load<U32>((value2 + 1212u), 0u);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done283;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done285;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done285:;
        store<U32>(value4, 0, value7);
    done283:;
        store<U32>(input, 108, 0u);
    }
    value2 = entities::entityview{input}.parentflags();
    if (value2 & 16u) {
        value1 = entities::entityview{input}.registry();
        value4 = load<U32>(value1, 1388);
        entities::entityview{input}.setparentflags((value2 & 239u));
        value3 = value1 + 1240u;
        value2 = load<U32>(value3, 0);
        value5 = load<U16>((value4 + 7444u), 0u);
        value6 = value5 << 2;
        value7 = load<U32>(value1, 1232);
        store<U32>((value2 + value6), 0u, (load<U32>(((value2 + (value7 << 2)) - 4u), 0u)));
        word0 = load<U32>(value3, 0) + value6;
        store<U16>(load<U32>(word0, 0), 4u, value5);
        store<U32>(value1, 1232, (value7 - 1u));
        value1 = value4 + 16268u;
        value2 = value4 + 13628u;
        do {
            value3 = value1 - 12u;
            if (S32(U32(load<S8>((value1 - 1u), 0u))) < 0) {
                freeblock(load<U32>(value3, 0));
            }
            value1 = value3;
            word0 = value1;
        } while (word0 != value2);
        value1 = value4 + 10100u;
        value2 = value4 + 7460u;
        do {
            value3 = value1 - 12u;
            if (S32(U32(load<S8>((value1 - 1u), 0u))) < 0) {
                freeblock(load<U32>(value3, 0));
            }
            value1 = value3;
            word0 = value1;
        } while (word0 != value2);
        store<U8>(entities::entityview{input}.registry(), 6u, 0u);
        value2 = U32(entities::entityview{input}.parentflags());
    }
    if (value2 & 32u) {
        value1 = entities::entityview{input}.registry();
        value3 = load<U32>(value1, 1388);
        entities::entityview{input}.setparentflags((value2 & 223u));
        value2 = value1 + 1252u;
        value4 = load<U32>(value2, 0);
        value5 = load<U16>((value3 + 20972u), 0u);
        value6 = value5 << 2;
        value7 = load<U32>(value1, 1244);
        store<U32>((value4 + value6), 0u, (load<U32>(((value4 + (value7 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value6;
        store<U16>(load<U32>(word0, 0), 4u, value5);
        store<U32>(value1, 1244, (value7 - 1u));
        value2 = value3 + 22884u;
        value3 = value3 + 20980u;
        do {
            value1 = value2;
            value2 = value1 - 16u;
            if (!load<U8>(value2, 12)) goto done293;
            if (S32(U32(load<S8>((value1 - 5u), 0u))) >= 0) goto done293;
            freeblock(load<U32>(value2, 0));
        done293:;
        } while (value2 != value3);
        store<U8>(entities::entityview{input}.registry(), 7u, 0u);
    }
    value3 = load<U32>(input, 112);
    if (value3) {
        entities::entityview{input}.setparentflags((U32(entities::entityview{input}.parentflags()) & 191u));
        value1 = entities::entityview{input}.registry();
        value2 = value1 + 1296u;
        value4 = load<U32>(value2, 0);
        value3 = load<U16>(value3, 4);
        value5 = value3 << 2;
        value6 = load<U32>(value1, 1288);
        store<U32>((value4 + value5), 0u, (load<U32>(((value4 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 1288, (value6 - 1u));
        value7 = load<U32>(input, 112);
        if (!value7) goto done295;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>((value2 + 1276u), 0u);
        word0 = value1;
        value5 = load<U32>((value2 + 1272u), 0u);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>((value2 + 1280u), 0u);
            goto done296;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value8 = value2 + 1280u;
        value6 = load<U32>(value8, 0);
        value1 = allocblock((value3 << 2));
        copydest22 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value8, 0, copydest22);
        store<U32>(value2, 1276, value3);
    done296:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 1272, value4);
        if (S32(value4) < 2) goto done295;
        value6 = load<U32>((value2 + 1280u), 0u);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done295;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done300;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done300:;
        store<U32>(value4, 0, value7);
    done295:;
        store<U32>(input, 112, 0u);
    }
    value3 = load<U32>(input, 116);
    if (value3) {
        entities::entityview{input}.setparentflags((U32(entities::entityview{input}.parentflags()) & 127u));
        value1 = entities::entityview{input}.registry();
        value2 = value1 + 1340u;
        value4 = load<U32>(value2, 0);
        value3 = load<U16>(value3, 4);
        value5 = value3 << 2;
        value6 = load<U32>(value1, 1332);
        store<U32>((value4 + value5), 0u, (load<U32>(((value4 + (value6 << 2)) - 4u), 0u)));
        word0 = load<U32>(value2, 0) + value5;
        store<U16>(load<U32>(word0, 0), 4u, value3);
        store<U32>(value1, 1332, (value6 - 1u));
        value7 = load<U32>(input, 116);
        if (!value7) goto done302;
        value2 = entities::entityview{input}.registry();
        value1 = load<U32>((value2 + 1320u), 0u);
        word0 = value1;
        value5 = load<U32>((value2 + 1316u), 0u);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value1 = load<U32>((value2 + 1324u), 0u);
            goto done303;
        }
        value1 = value1 ? (value1 << 1) : 16u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value4);
        value8 = value2 + 1324u;
        value6 = load<U32>(value8, 0);
        value1 = allocblock((value3 << 2));
        copydest23 = copymemory(value1, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(value8, 0, copydest23);
        store<U32>(value2, 1320, value3);
    done303:;
        store<U32>((value1 + (value5 << 2)), 0u, value7);
        store<U32>(value2, 1316, value4);
        if (S32(value4) < 2) goto done302;
        value6 = load<U32>((value2 + 1324u), 0u);
        value2 = ((value4 & 1073741823u) - 2u) >> 1;
        value1 = value6 + (value2 << 2);
        value5 = load<U32>(value1, 0);
        word0 = value5;
        value3 = (value6 + (value4 << 2)) - 4u;
        value7 = load<U32>(value3, 0);
        if (word0 >= value7) goto done302;
        do {
            value4 = value1;
            store<U32>(value3, 0, value5);
            if (!value2) goto done307;
            value3 = value4;
            value2 = sdiv<S32>((value2 - 1u), 2u);
            value1 = value6 + (value2 << 2);
            value5 = load<U32>(value1, 0);
            word0 = value5;
        } while (word0 < value7);
    done307:;
        store<U32>(value4, 0, value7);
    done302:;
        store<U32>(input, 116, 0u);
    }
    clientmem::popframe(frame, 16);
}

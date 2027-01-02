#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "statearrays.hpp"
#include "textgrowth.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 778
U32 owners778(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 word1, word3;
    if (!arg1) {
        return allocblock(arg2);
    }
    if (!(arg2 <= 4294967231u)) goto branch4;
    value4 = U32(U32(arg2 < 11u) ? 16u : ((arg2 + 11u) & 4294967288u));
    value7 = arg1 - 4u;
    value8 = load<U32>(value7, 0);
    value2 = value8 & 4294967288u;
    if (!(value8 & 3u)) {
        if (value4 < 256u) goto done5;
        if (value2 < (value4 | 4u)) goto done5;
        if ((value2 - value4) > (load<U32>(6579600u, 0) << 1)) goto done5;
        goto done3;
    }
    value6 = arg1 - 8u;
    value5 = value6 + value2;
    if (value2 >= value4) {
        arg2 = value2 - value4;
        word0 = arg2;
        if (word0 < 16u) goto done3;
        store<U32>(value7, 0, (((value8 & 1u) | value4) | 2u));
        value2 = value4 + value6;
        store<U32>(value2, 4, (arg2 | 3u));
        store<U32>(value5, 4, (load<U32>(value5, 4) | 1u));
        recordwriters1734(value2, arg2);
        goto done3;
    }
    if (load<U32>(6579144u, 0) == value5) {
        value2 = load<U32>(6579132u, 0) + value2;
        if (value2 <= value4) goto done5;
        store<U32>(value7, 0, (((value8 & 1u) | value4) | 2u));
        arg2 = value4 + value6;
        value2 = value2 - value4;
        store<U32>(arg2, 4, (value2 | 1u));
        store<U32>(6579132u, 0, value2);
        store<U32>(6579144u, 0, arg2);
        goto done3;
    }
    if (load<U32>(6579140u, 0) == value5) {
        value3 = load<U32>(6579128u, 0) + value2;
        word0 = value3;
        if (word0 < value4) goto done5;
        arg2 = value3 - value4;
        word0 = arg2;
        if (word0 >= 16u) {
            store<U32>(value7, 0, (((value8 & 1u) | value4) | 2u));
            value2 = value4 + value6;
            store<U32>(value2, 4, (arg2 | 1u));
            value3 = value3 + value6;
            store<U32>(value3, 0, arg2);
            store<U32>(value3, 4, (load<U32>(value3, 4) & 4294967294u));
            goto done10;
        }
        store<U32>(value7, 0, (((value8 & 1u) | value3) | 2u));
        arg2 = value3 + value6;
        store<U32>(arg2, 4, (load<U32>(arg2, 4) | 1u));
        arg2 = 0u;
        value2 = 0u;
    done10:;
        store<U32>(6579140u, 0, value2);
        store<U32>(6579128u, 0, arg2);
        goto done3;
    }
    value3 = load<U32>(value5, 4);
    word0 = value3;
    if ((word0 & 2u)) goto done5;
    value9 = (value3 & 4294967288u) + value2;
    if (value9 < value4) goto done5;
    value11 = value9 - value4;
    if (value3 <= 255u) {
        arg2 = load<U32>(value5, 8);
        value3 = value3 >> 3;
        word0 = arg2 == ((value3 << 3) + 6579160u);
        value2 = load<U32>(value5, 12);
        if (arg2 == value2) {
            word1 = load<U32>(6579120u, 0);
            store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value3))));
            goto done12;
        }
        store<U32>(arg2, 12, value2);
        store<U32>(value2, 8, arg2);
        goto done12;
    }
    value10 = load<U32>(value5, 24);
    value2 = load<U32>(value5, 12);
    if (value5 != value2) {
        arg2 = load<U32>(value5, 8);
        word0 = arg2 < load<U32>(6579136u, 0);
        store<U32>(arg2, 12, value2);
        store<U32>(value2, 8, arg2);
        goto done15;
    }
    arg2 = value5 + 20u;
    value3 = load<U32>(arg2, 0);
    if (value3) goto done17;
    arg2 = value5 + 16u;
    value3 = load<U32>(arg2, 0);
    if (value3) goto done17;
    value2 = 0u;
    goto done15;
done17:;
repeat18:;
    value12 = arg2;
    value2 = value3;
    arg2 = value2 + 20u;
    value3 = load<U32>(arg2, 0);
    if (value3) goto repeat18;
    arg2 = value2 + 16u;
    value3 = load<U32>(value2, 16);
    if (value3) goto repeat18;
    store<U32>(value12, 0, 0u);
done15:;
    if (!value10) goto done12;
    arg2 = load<U32>(value5, 28);
    value3 = (arg2 << 2) + 6579424u;
    word0 = value3;
    if (load<U32>(word0, 0) == value5) {
        store<U32>(value3, 0, value2);
        if (value2) goto done19;
        word1 = load<U32>(6579124u, 0);
        store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, arg2))));
        goto done12;
    }
    word3 = load<U32>(value10, 16) == value5;
    store<U32>((value10 + (word3 ? 16u : 20u)), 0u, value2);
    if (!value2) goto done12;
done19:;
    store<U32>(value2, 24, value10);
    arg2 = load<U32>(value5, 16);
    if (arg2) {
        store<U32>(value2, 16, arg2);
        store<U32>(arg2, 24, value2);
    }
    arg2 = load<U32>(value5, 20);
    word0 = arg2;
    if (!word0) goto done12;
    store<U32>(value2, 20, arg2);
    store<U32>(arg2, 24, value2);
done12:;
    if (value11 <= 15u) {
        store<U32>(value7, 0, (((value8 & 1u) | value9) | 2u));
        arg2 = value6 + value9;
        store<U32>(arg2, 4, (load<U32>(arg2, 4) | 1u));
        goto done3;
    }
    store<U32>(value7, 0, (((value8 & 1u) | value4) | 2u));
    arg2 = value4 + value6;
    store<U32>(arg2, 4, (value11 | 3u));
    value2 = value6 + value9;
    store<U32>(value2, 4, (load<U32>(value2, 4) | 1u));
    recordwriters1734(arg2, value11);
    goto done3;
done5:;
    value2 = allocblock(arg2);
    if (!value2) {
        return 0u;
    }
    value3 = load<U32>(value7, 0);
    value3 = ((value3 & 3u) ? 4294967292u : 4294967288u) + (value3 & 4294967288u);
    word0 = copymemory(value2, arg1, U32(U32(arg2 > value3) ? value3 : arg2));
    freeblock(arg1);
branch4:;
    return value2;
done3:;
    return arg1;
}

// 原函式 783
U32 owners783(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1, word2;
    U32 copydest;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(input, 0);
    if (U32(load<U8>(input, 59)) & 2u) {
        value7 = load<U32>(value3, 1388) + entities::rosterlayout::inowner;
        goto done2;
    }
    store<U8>(value3, 2, 1u);
    value1 = load<U32>(value3, 1388);
    store<U32>(value1, entities::rosterlayout::inowner, input);
    store<U32>(value1, 112, 0u);
    store<U32>(value1, 112, load<U32>(value3, 1344));
    word0 = fillmemory((value1 + (entities::rosterlayout::inowner + entities::rosterlayout::handles)), 0u, 165u);
    word0 = fillmemory((value1 + 284u), 0u, 168u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    value4 = entities::rosterownerview{value1}.texts();
    value7 = value1 + entities::rosterlayout::inowner;
    value3 = entities::rosterlayout::count;
    do {
        if (frame == value4) goto done5;
        value6 = load<U8>(frame, 11);
        value5 = U32(S32((value6 << 24)) >> (24 & 31));
        if (S32(load<S8>(value4, 11)) >= 0) {
            if (S32(value5) >= 0) {
                store<U64>(value4, 0, load<U64>(frame, 0));
                store<U32>(value4, 8, load<U32>(frame, 8));
                goto done5;
            }
            word1 = load<U32>(frame, 0);
            word2 = load<U32>(frame, 4);
            word0 = assigninlinetext(value4, word1, word2);
            goto done5;
        }
        word1 = load<U32>(frame, 0);
        value5 = S32(value5) < 0;
        word2 = load<U32>(frame, 4);
        word0 = assignheaptext(value4, (value5 ? word1 : frame), (value5 ? word2 : value6));
    done5:;
        value4 = value4 + 12u;
        --value3;
    } while (value3);
    textview{frame}.release();
    store<U32>(value1, 476, 0u);
    store<U64>(value1, 468, 0ull);
    store<U64>(value1, 460, 0ull);
    store<U64>(value1, 452, 0ull);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 2u));
    word0 = value1;
    value1 = load<U32>(input, 0);
    value4 = load<U32>(value1, 812);
    store<U16>(word0, 108, value4);
    input = load<U32>(value1, 816);
    word0 = input;
    value5 = value4 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(value1, 820);
        goto done9;
    }
    value3 = input ? (input << 1) : 16u;
    do {
        input = value3;
        value3 = input << 1;
    } while (input < value5);
    value6 = load<U32>(value1, 820);
    value3 = allocblock((input << 2));
    copydest = copymemory(value3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value1, 820, copydest);
    store<U32>(value1, 816, input);
done9:;
    store<U32>((value3 + (value4 << 2)), 0u, value7);
    store<U32>(value1, 812, value5);
done2:;
    clientmem::popframe(frame, 16);
    return value7;
}

// 原函式 789
void owners789(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F32 real0;
    frame = clientmem::pushframe(32);
    store<F32>(frame, 28, arg2);
    real0 = load<F32>(arg1, 16) - arg2;
    if (__builtin_fabsf(real0) < 1.1920928955078125e-07f) goto done2;
    store<F32>(arg1, 16, arg2);
    store<U32>(frame, 24, 0u);
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, (frame + 24u));
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 4, (frame + 28u));
    store<U32>(frame, 0, (frame + 16u));
    word0 = load<U32>(arg1, 8);
    value3 = load<U8>(arg1, 15);
    word1 = value3;
    value3 = S32(S8(value3)) < 0;
    value5 = value3 ? word0 : word1;
    word0 = value5;
    if (!word0) goto done3;
    word0 = load<U32>(arg1, 4);
    value3 = value3 ? word0 : (arg1 + 4u);
    do {
        value6 = value3 + value5;
        value7 = value3;
        value2 = value5;
        word0 = value2;
        if (S32(word0) <= 0) goto done6;
        do {
            value2 = recordreaders492(value7, 10u, value2);
            word0 = value2;
            if (!word0) goto done6;
            if (!(U32(load<U8>(value2, 0)) != 10u)) goto branch8;
            value7 = value2 + 1u;
            value2 = value6 - value7;
            word0 = value2;
        } while (S32(word0) > 0);
        goto done6;
    branch8:;
        if (value2 == value6) goto done6;
        value2 = value2 - value3;
        word0 = value2;
        if (!(word0 != 4294967295u)) {
        done6:;
            browserhooks2478(frame, value3, value6);
            goto done3;
        }
        browserhooks2478(frame, value3, U32(value3 + U32(U32(value2 > value5) ? value5 : value2)));
        ++value2;
        value3 = value3 + value2;
        value5 = value5 - value2;
    } while (value5);
done3:;
    value9 = load<U32>(frame, 24);
    if (value9) {
        value3 = load<U32>(arg1, 20);
        word1 = value3;
        if (value9 > word1) {
            do {
                value6 = value3 + 1u;
                value2 = load<U32>(arg1, 24);
                word1 = value2;
                if (value3 < word1) {
                    value10 = load<U32>(arg1, 28);
                    goto done12;
                }
                value2 = value2 ? (value2 << 1) : 1u;
                do {
                    value7 = value2;
                    value2 = value7 << 1;
                } while (value3 >= value7);
                value11 = load<U32>(arg1, 28);
                value5 = 0u;
                value10 = allocblock((value7 * 48u));
                if (value3) {
                    do {
                        value2 = value5 * 48u;
                        value8 = value10 + value2;
                        value2 = value2 + value11;
                        store<U64>(value8, 0, load<U64>(value2, 0));
                        store<U8>(value8, 16, U32(load<U8>(value2, 16)));
                        store<U64>(value8, 8, load<U64>(value2, 8));
                        store<U32>(value8, 28, load<U32>(value2, 28));
                        store<U64>(value8, 20, load<U64>(value2, 20));
                        store<U64>(value2, 20, 0ull);
                        store<U32>(value2, 28, 0u);
                        store<U64>(value8, 40, load<U64>(value2, 40));
                        store<U64>(value8, 32, load<U64>(value2, 32));
                        textview{value2, 20}.release();
                        ++value5;
                        word0 = value5;
                    } while (word0 < load<U32>(arg1, 20));
                }
                freeblock(value11);
                store<U32>(arg1, 28, value10);
                store<U32>(arg1, 24, value7);
            done12:;
                value3 = value10 + (value3 * 48u);
                store<U8>(value3, 31, 0u);
                store<U8>(value3, 8, 0u);
                store<U8>(value3, 4, 0u);
                store<U8>(value3, 0, 0u);
                store<U64>(value3, 40, 4719772410523796111ull);
                store<U32>(value3, 32, 16777215u);
                store<U8>(value3, 20, 0u);
                store<U8>(value3, 16, 0u);
                store<U16>(value3, 36, 0u);
                store<U32>(arg1, 20, value6);
                value3 = value6;
                word0 = value3;
            } while (word0 != value9);
            goto done2;
        }
        if (value3 <= value9) goto done2;
        do {
            --value3;
            store<U32>(arg1, 20, value3);
            value2 = load<U32>(arg1, 28) + (value3 * 48u);
            word0 = value2;
            if (S32(load<S8>(word0, 31)) < 0) {
                freeblock(load<U32>(value2, 20));
                value3 = load<U32>(arg1, 20);
            }
        } while (value3 > value9);
        goto done2;
    }
    value3 = load<U32>(arg1, 20);
    if (value3) {
        value2 = load<U32>(arg1, 28);
        value3 = value2 + (value3 * 48u);
        do {
            textview{value2, 20}.release();
            value2 = value2 + 48u;
            word0 = value2;
        } while (word0 != value3);
    }
    store<U32>(arg1, 20, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 790
void owners790(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    U32 copydest;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(arg1, 0);
    value2 = load<U8>(arg1, 11);
    value3 = S32(S8(value2)) < 0;
    word2 = load<U32>(arg1, 4);
    owners544(arg2, (value3 ? word1 : arg1), (value3 ? word2 : value2));
    value2 = load<U32>(arg1, 12);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 8u) + value4), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value4;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(arg2, 0)) {
        store<U32>(arg2, 0, 0u);
    }
    value2 = load<U32>(arg2, 8);
    word0 = value2;
    value6 = load<U32>(arg2, 4);
    value7 = value6 + value4;
    word1 = value7;
    if (word0 >= word1) {
        value2 = load<U32>(arg2, 12);
        goto done4;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(arg2, 12);
    value2 = allocblock(value3);
    copydest = copymemory(value2, value8, value6);
    freeblock(value8);
    store<U32>(arg2, 12, copydest);
    store<U32>(arg2, 8, value3);
done4:;
    word0 = copymemory((value2 + value6), (frame + 8u), value4);
    store<U32>(arg2, 4, value7);
    word0 = arg2;
    word1 = load<U32>(arg1, 16);
    arg2 = load<U8>(arg1, 27);
    value2 = S32(S8(arg2)) < 0;
    word2 = load<U32>(arg1, 20);
    owners544(word0, (value2 ? word1 : (arg1 + 16u)), (value2 ? word2 : arg2));
    clientmem::popframe(frame, 16);
}

// 原函式 791
void owners791(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0;
    arg4 = U32(load<U8>(arg2, 13));
    value7 = U32(load<S8>(arg2, 12));
    value6 = U32(load<U8>(arg3, 13));
    arg3 = U32(load<S8>(arg3, 12));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
    store<U8>(arg2, 40, 10u);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    value4 = (arg3 & 16u) ? 1.149999976158142 : 1.0;
    value4 = (arg3 & 32u) ? (value4 * 1.149999976158142) : value4;
    value4 = (arg3 & 64u) ? (value4 * 1.149999976158142) : value4;
    value4 = U32(S32(arg3) < 0) ? (value4 * 1.149999976158142) : value4;
    value4 = (value6 & 1u) ? (value4 * 1.149999976158142) : value4;
    value4 = (value6 & 2u) ? (value4 * 1.149999976158142) : value4;
    value4 = (value6 & 4u) ? (value4 * 1.149999976158142) : value4;
    value4 = (value6 & 8u) ? (value4 * 1.149999976158142) : value4;
    value4 = (value6 & 16u) ? (value4 * 1.3224999904632568) : value4;
    store<F64>(arg2, 32, value4);
    value5 = (value7 & 16u) ? 1.149999976158142 : 1.0;
    value5 = (value7 & 32u) ? (value5 * 1.149999976158142) : value5;
    value5 = (value7 & 64u) ? (value5 * 1.149999976158142) : value5;
    value5 = U32(S32(value7) < 0) ? (value5 * 1.149999976158142) : value5;
    value5 = (arg4 & 1u) ? (value5 * 1.149999976158142) : value5;
    value5 = (arg4 & 2u) ? (value5 * 1.149999976158142) : value5;
    value5 = (arg4 & 4u) ? (value5 * 1.149999976158142) : value5;
    value5 = (arg4 & 8u) ? (value5 * 1.149999976158142) : value5;
    value5 = (arg4 & 16u) ? (value5 * 1.3224999904632568) : value5;
    store<F64>(arg2, 16, value5);
    store<F64>(arg2, 0, ((value4 / value5) + -1.0));
}

// 原函式 792
void owners792(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    U32 value5 = 0, value7 = 0, value8 = 0;
    value7 = U32(load<S8>(arg3, 13));
    arg4 = U32(load<U8>(arg3, 10));
    arg3 = U32(load<S8>(arg3, 9));
    value8 = U32(load<S8>(arg2, 13));
    value5 = U32(load<U8>(arg2, 10));
    arg2 = U32(load<S8>(arg2, 9));
    const U32 allocatedblock = allocblock(64u);
    store<U32>(arg1, 8, allocatedblock);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(allocatedblock, 8, 10u);
    value4 = (arg3 & 8u) ? 1.0625 : 1.0;
    value4 = (arg3 & 16u) ? (value4 + 0.0625) : value4;
    value4 = (arg3 & 32u) ? (value4 + 0.0625) : value4;
    value4 = (arg3 & 64u) ? (value4 + 0.0625) : value4;
    value4 = U32(S32(arg3) < 0) ? (value4 + 0.0625) : value4;
    value4 = (arg4 & 1u) ? (value4 + 0.0625) : value4;
    value4 = (arg4 & 2u) ? (value4 + 0.0625) : value4;
    value4 = (arg4 & 4u) ? (value4 + 0.0625) : value4;
    decimal1 = U32(S32(value7) < 0) ? (value4 + 0.0625) : value4;
    value4 = (arg2 & 8u) ? 1.0625 : 1.0;
    value4 = (arg2 & 16u) ? (value4 + 0.0625) : value4;
    value4 = (arg2 & 32u) ? (value4 + 0.0625) : value4;
    value4 = (arg2 & 64u) ? (value4 + 0.0625) : value4;
    value4 = U32(S32(arg2) < 0) ? (value4 + 0.0625) : value4;
    value4 = (value5 & 1u) ? (value4 + 0.0625) : value4;
    value4 = (value5 & 2u) ? (value4 + 0.0625) : value4;
    value4 = (value5 & 4u) ? (value4 + 0.0625) : value4;
    store<F64>(allocatedblock, 0, (decimal1 - (U32(S32(value8) < 0) ? (value4 + 0.0625) : value4)));
}

// 原函式 793
void owners793(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    value8 = U32(load<U8>(arg2, 13));
    value6 = U32(load<S8>(arg2, 7));
    arg4 = U32(load<S8>(arg2, 3));
    value9 = U32(load<U8>(arg3, 13));
    value7 = U32(load<S8>(arg3, 7));
    arg3 = U32(load<S8>(arg3, 3));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
    store<U8>(arg2, 40, 10u);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    value4 = (arg3 & 8u) ? 1.15 : 1.0;
    value4 = (arg3 & 16u) ? (value4 * 1.15) : value4;
    value4 = (arg3 & 32u) ? (value4 * 1.15) : value4;
    value4 = (arg3 & 64u) ? (value4 * 1.15) : value4;
    value4 = U32(S32(arg3) < 0) ? (value4 * 1.15) : value4;
    value4 = (value7 & 32u) ? (value4 * 1.15) : value4;
    value4 = (value7 & 64u) ? (value4 * 1.15) : value4;
    value4 = U32(S32(value7) < 0) ? (value4 * 1.15) : value4;
    value4 = (value9 & 32u) ? (value4 * 1.3224999999999998) : value4;
    store<F64>(arg2, 32, value4);
    value5 = (arg4 & 8u) ? 1.15 : 1.0;
    value5 = (arg4 & 16u) ? (value5 * 1.15) : value5;
    value5 = (arg4 & 32u) ? (value5 * 1.15) : value5;
    value5 = (arg4 & 64u) ? (value5 * 1.15) : value5;
    value5 = U32(S32(arg4) < 0) ? (value5 * 1.15) : value5;
    value5 = (value6 & 32u) ? (value5 * 1.15) : value5;
    value5 = (value6 & 64u) ? (value5 * 1.15) : value5;
    value5 = U32(S32(value6) < 0) ? (value5 * 1.15) : value5;
    value5 = (value8 & 32u) ? (value5 * 1.3224999999999998) : value5;
    store<F64>(arg2, 16, value5);
    store<F64>(arg2, 0, (value4 - value5));
}

// 原函式 794
void owners794(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    value8 = U32(load<U8>(arg2, 13));
    value9 = U32(load<U8>(arg2, 8));
    value10 = U32(load<U8>(arg2, 5));
    value11 = U32(load<S8>(arg2, 4));
    arg4 = U32(load<U8>(arg2, 3));
    value7 = U32(load<S8>(arg2, 2));
    value12 = U32(load<U8>(arg3, 13));
    value13 = U32(load<U8>(arg3, 8));
    value14 = U32(load<U8>(arg3, 5));
    value15 = U32(load<S8>(arg3, 4));
    value6 = U32(load<U8>(arg3, 3));
    arg3 = U32(load<S8>(arg3, 2));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
    store<U8>(arg2, 40, 10u);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    value4 = (arg3 & 64u) ? 1.15 : 1.0;
    value4 = U32(S32(arg3) < 0) ? (value4 * 1.15) : value4;
    value4 = (value6 & 1u) ? (value4 * 1.15) : value4;
    value4 = (value6 & 2u) ? (value4 * 1.15) : value4;
    value4 = (value6 & 4u) ? (value4 * 1.15) : value4;
    value4 = U32(S32(value15) < 0) ? (value4 * 1.15) : value4;
    value4 = (value14 & 1u) ? (value4 * 1.15) : value4;
    value4 = (value13 & 1u) ? (value4 * 1.15) : value4;
    value4 = (value12 & 64u) ? (value4 * 1.3224999999999998) : value4;
    store<F64>(arg2, 32, value4);
    value5 = (value7 & 64u) ? 1.15 : 1.0;
    value5 = U32(S32(value7) < 0) ? (value5 * 1.15) : value5;
    value5 = (arg4 & 1u) ? (value5 * 1.15) : value5;
    value5 = (arg4 & 2u) ? (value5 * 1.15) : value5;
    value5 = (arg4 & 4u) ? (value5 * 1.15) : value5;
    value5 = U32(S32(value11) < 0) ? (value5 * 1.15) : value5;
    value5 = (value10 & 1u) ? (value5 * 1.15) : value5;
    value5 = (value9 & 1u) ? (value5 * 1.15) : value5;
    value5 = (value8 & 64u) ? (value5 * 1.3224999999999998) : value5;
    store<F64>(arg2, 16, value5);
    store<F64>(arg2, 0, (value4 - value5));
}

// 原函式 795
void owners795(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0;
    U32 value5 = 0, value6 = 0, value7 = 0, value9 = 0, value10 = 0;
    F64 decimal1;
    arg4 = U32(load<U8>(arg3, 12));
    value6 = U32(load<S8>(arg3, 11));
    value9 = U32(load<U8>(arg3, 7));
    arg3 = U32(load<U8>(arg3, 2));
    value5 = U32(load<U8>(arg2, 12));
    value7 = U32(load<S8>(arg2, 11));
    value10 = U32(load<U8>(arg2, 7));
    arg2 = U32(load<U8>(arg2, 2));
    const U32 allocatedblock = allocblock(64u);
    store<U32>(arg1, 8, allocatedblock);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(allocatedblock, 8, 10u);
    value4 = (arg3 & 2u) ? 0.10000000149011612f : 0.0f;
    value4 = (arg3 & 4u) ? (F32((F64(value4) + 0.15))) : value4;
    value4 = (arg3 & 8u) ? (F32((F64(value4) + 0.2))) : value4;
    value4 = (value9 & 16u) ? (value4 + 0.25f) : value4;
    value4 = (value6 & 64u) ? (F32((F64(value4) + 0.3))) : value4;
    value4 = U32(S32(value6) < 0) ? (F32((F64(value4) + 0.35))) : value4;
    value4 = (arg4 & 1u) ? (F32((F64(value4) + 0.4))) : value4;
    value4 = (arg4 & 2u) ? (F32((F64(value4) + 0.45))) : value4;
    decimal1 = F64(((arg4 & 4u) ? (value4 + 0.5f) : value4));
    value4 = (arg2 & 2u) ? 0.10000000149011612f : 0.0f;
    value4 = (arg2 & 4u) ? (F32((F64(value4) + 0.15))) : value4;
    value4 = (arg2 & 8u) ? (F32((F64(value4) + 0.2))) : value4;
    value4 = (value10 & 16u) ? (value4 + 0.25f) : value4;
    value4 = (value7 & 64u) ? (F32((F64(value4) + 0.3))) : value4;
    value4 = U32(S32(value7) < 0) ? (F32((F64(value4) + 0.35))) : value4;
    value4 = (value5 & 1u) ? (F32((F64(value4) + 0.4))) : value4;
    value4 = (value5 & 2u) ? (F32((F64(value4) + 0.45))) : value4;
    store<F64>(allocatedblock, 0, (decimal1 - (F64(((value5 & 4u) ? (value4 + 0.5f) : value4)))));
}

// 原函式 796
void owners796(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    value8 = U32(load<U8>(arg2, 12));
    value6 = U32(load<S8>(arg2, 8));
    value9 = U32(load<U8>(arg2, 2));
    arg4 = U32(load<S8>(arg2, 1));
    value10 = U32(load<U8>(arg3, 12));
    value7 = U32(load<S8>(arg3, 8));
    value11 = U32(load<U8>(arg3, 2));
    arg3 = U32(load<S8>(arg3, 1));
    arg2 = allocblock(64u);
    store<U32>(arg1, 8, arg2);
    store<U64>(arg1, 0, 17179869187ull);
    store<U8>(arg2, 40, 10u);
    store<U8>(arg2, 24, 10u);
    store<U8>(arg2, 8, 10u);
    value4 = (arg3 & 16u) ? 130.0 : 100.0;
    value4 = (arg3 & 32u) ? (value4 * 1.3) : value4;
    value4 = (arg3 & 64u) ? (value4 * 1.3) : value4;
    value4 = U32(S32(arg3) < 0) ? (value4 * 1.3) : value4;
    value4 = (value11 & 1u) ? (value4 * 1.3) : value4;
    value4 = (value7 & 32u) ? (value4 * 1.3) : value4;
    value4 = (value7 & 64u) ? (value4 * 1.3) : value4;
    value4 = U32(S32(value7) < 0) ? (value4 * 1.3) : value4;
    value4 = values379(((value10 & 8u) ? (value4 * 1.3) : value4));
    value4 = (values379((value4 + value4))) / 200.0;
    store<F64>(arg2, 32, value4);
    value5 = (arg4 & 16u) ? 130.0 : 100.0;
    value5 = (arg4 & 32u) ? (value5 * 1.3) : value5;
    value5 = (arg4 & 64u) ? (value5 * 1.3) : value5;
    value5 = U32(S32(arg4) < 0) ? (value5 * 1.3) : value5;
    value5 = (value9 & 1u) ? (value5 * 1.3) : value5;
    value5 = (value6 & 32u) ? (value5 * 1.3) : value5;
    value5 = (value6 & 64u) ? (value5 * 1.3) : value5;
    value5 = U32(S32(value6) < 0) ? (value5 * 1.3) : value5;
    value5 = values379(((value8 & 8u) ? (value5 * 1.3) : value5));
    value5 = (values379((value5 + value5))) / 200.0;
    store<F64>(arg2, 16, value5);
    store<F64>(arg2, 0, (value4 - value5));
}

// 原函式 805
void owners805(U32 input) {
    U32 value1 = 0, value2 = 0;
    if (!load<U8>(input, 856)) goto done2;
    if (!load<U8>(input, 852)) goto done3;
    value1 = load<U32>(input, 848);
    if (value1 == 4294967295u) goto done3;
    releasepathid(value1);
    store<U32>(input, 848, 4294967295u);
done3:;
    if (!load<U8>(input, 844)) goto done4;
    value1 = load<U32>(input, 836);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done4;
    indirect371((value1 + 4u));
    freeblock(value1);
done4:;
    if (!(U32(load<U8>(input, 812)) & 1u)) goto done5;
    value1 = load<U32>(input, 804);
    if (!value1) goto done5;
    freeblock(value1);
done5:;
    if (!(U32(load<U8>(input, 736)) & 1u)) goto done6;
    value1 = load<U32>(input, 728);
    if (!value1) goto done6;
    freeblock(value1);
done6:;
    if (!(U32(load<U8>(input, 692)) & 1u)) goto done7;
    value1 = load<U32>(input, 684);
    if (!value1) goto done7;
    freeblock(value1);
done7:;
    if (!load<U8>(input, 424)) goto done8;
    value1 = load<U32>(input, 420);
    if (value1 == 4294967295u) goto done8;
    releasepathid(value1);
    store<U32>(input, 420, 4294967295u);
done8:;
    if (!load<U8>(input, 416)) goto done9;
    value1 = load<U32>(input, 408);
    if (!value1) goto done9;
    value2 = load<U32>(value1, 0);
    store<U32>(value1, 0, (value2 - 1u));
    if (value2 != 1u) goto done9;
    indirect371((value1 + 4u));
    freeblock(value1);
done9:;
    if (!(U32(load<U8>(input, 384)) & 1u)) goto done10;
    value1 = load<U32>(input, 376);
    if (!value1) goto done10;
    freeblock(value1);
done10:;
    if (!(U32(load<U8>(input, 308)) & 1u)) goto done11;
    value1 = load<U32>(input, 300);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    if (!(U32(load<U8>(input, 264)) & 1u)) goto done2;
    input = load<U32>(input, 256);
    if (!input) goto done2;
    freeblock(input);
done2:;
}

// 原函式 840
U32 owners840(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value4 = input + 28u;
    value2 = load<U32>(input, 0);
    if (U32(load<U8>(input, 57)) & 16u) {
        input = load<U32>(value4, 0);
        value15 = (U64(((input & 32767u) ^ (input >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        value1 = U32(value15) >> 7;
        value8 = load<U32>(value2, 220);
        value4 = load<U32>(value2, 228);
        value6 = load<U32>(value2, 216);
        value2 = 0u;
    repeat4:;
        value5 = value1 & value4;
        value15 = (load<U64>((value6 + value5), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value9 = value8 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value5) & value4) << 3);
                if (load<U32>(value9, 0) == input) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value2 = value2 + 8u;
        value1 = value2 + value5;
        goto repeat4;
    done5:;
        value1 = load<U32>(value9, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value2 + 216u), value4);
    value12 = load<U32>(frame, 4);
    value7 = load<U32>(input, 0);
    value5 = load<U32>(value7, 200);
    if (value5) {
        value2 = 1u;
        value6 = load<U32>(value7, 208);
        value1 = load<U32>(value6, 0);
        if (S32(value5) <= 1) {
            store<U32>(value7, 200, (value5 - 1u));
            goto done8;
        }
        value4 = (value6 + (value5 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value4, 0));
        store<U32>(value4, 0, value1);
        word0 = value7;
        value9 = value5 - 1u;
        if (value9 >= 2u) {
            value4 = value6 + 4u;
            value2 = load<U32>(value6, 4);
            if (value9 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value11 = load<U32>(value6, 8);
            value8 = value2 < value11;
            value4 = value8 ? (value6 + 8u) : value4;
            value2 = value8 ? value11 : value2;
            word1 = value8 ? 2u : 1u;
        done12:;
            value10 = word1;
            value11 = load<U32>(value6, 0);
            word1 = value11;
            if (word1 <= value2) {
                value7 = (value5 - 3u) >> 1;
                value5 = value6;
                do {
                    value8 = value4;
                    store<U32>(value5, 0, value2);
                    if (S32(value7) < S32(value10)) goto done15;
                    value5 = value10 << 1;
                    value10 = value5 | 1u;
                    value4 = value6 + (value10 << 2);
                    value2 = load<U32>(value4, 0);
                    value13 = value5 + 2u;
                    word2 = value13;
                    if (S32(value9) > S32(word2)) {
                        value14 = load<U32>(value4, 4);
                        value5 = value2 < value14;
                        value4 = value5 ? (value4 + 4u) : value4;
                        value10 = value5 ? value13 : value10;
                        value2 = value5 ? value14 : value2;
                    }
                    value5 = value8;
                } while (value2 >= value11);
            done15:;
                store<U32>(value8, 0, value11);
            }
            word1 = value9;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 200, word1);
        goto done8;
    }
    value2 = load<U32>(value7, 184);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value7, 196);
        word0 = (word0 + (load<U32>(value7, 188) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value7, 184, (value2 + 1u));
        value1 = value4 + (value2 * 180u);
        goto done8;
    }
    value1 = allocblock(23040u);
    value2 = load<U32>(value7, 192);
    word0 = value2;
    value5 = load<U32>(value7, 188);
    value8 = value5 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(value7, 196);
        goto done18;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value8);
    value6 = load<U32>(value7, 196);
    value4 = allocblock((value2 << 2));
    copydest = copymemory(value4, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value7, 196, copydest);
    store<U32>(value7, 192, value2);
done18:;
    store<U32>((value4 + (value5 << 2)), 0u, value1);
    store<U32>(value7, 184, 1u);
    store<U32>(value7, 188, value8);
done8:;
    store<U32>(value12, 4, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value11 = load<U32>(word0, 1344);
    value8 = value1 + 108u;
    store<U32>(value1, 116, value8);
    store<U32>(value1, 112, value8);
    store<U32>(value8, 0, 0u);
    value6 = value1 + 96u;
    store<U32>(value1, 104, value6);
    store<U32>(value1, 100, value6);
    store<U32>(value6, 0, 0u);
    value9 = value1 + 84u;
    store<U32>(value1, 92, value9);
    store<U32>(value1, 88, value9);
    store<U32>(value9, 0, 0u);
    value7 = value1 + 72u;
    store<U32>(value1, 80, value7);
    store<U32>(value1, 76, value7);
    store<U32>(value7, 0, 0u);
    value10 = value1 + 60u;
    store<U32>(value1, 68, value10);
    store<U32>((value1 + 64u), 0u, value10);
    store<U32>(value10, 0, 0u);
    value5 = value1 + 48u;
    store<U32>(value1, 56, value5);
    store<U32>(value1, 52, value5);
    store<U32>(value5, 0, 0u);
    value2 = value1 + 36u;
    store<U32>(value1, 44, value2);
    store<U32>(value1, 40, value2);
    store<U32>(value2, 0, 0u);
    value4 = value1 + 24u;
    store<U32>(value1, 32, value4);
    store<U32>(value1, 28, value4);
    store<U32>(value4, 0, 0u);
    store<U8>(value1, 20, 0u);
    store<U64>(value1, 12, 18374686479671623680ull);
    store<U32>(value1, 8, value11);
    store<U64>(value1, 144, 0ull);
    store<U64>(value1, 136, 0ull);
    store<U64>(value1, 128, 0ull);
    store<U64>(value1, 120, 0ull);
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 8, frame);
    store<U32>(frame, 4, frame);
    if (frame == value4) {
        value4 = frame;
        goto done21;
    }
    store<U32>(value1, 24, 0u);
    store<U32>(value1, 32, frame);
    store<U32>(frame, 4, value4);
    store<U32>(value1, 28, frame);
    store<U32>(frame, 8, value4);
done21:;
    if (value2 == frame) {
        value2 = value4;
        goto done23;
    }
    store<U32>(value1, 44, value4);
    store<U32>(value1, 36, 0u);
    store<U32>(value4, 4, value2);
    store<U32>(value1, 40, frame);
    store<U32>(frame, 8, value2);
done23:;
    if (frame != value5) {
        value2 = load<U32>(value1, 52);
        store<U32>(value2, 8, value5);
        store<U32>(load<U32>(value1, 56), 4u, value2);
        store<U32>(value1, 48, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 56, value2);
        store<U32>(value2, 4, value5);
        store<U32>(value1, 52, frame);
        store<U32>(frame, 8, value5);
        value2 = value5;
    }
    if (frame != value10) {
        value2 = load<U32>(value1, 64);
        store<U32>(value2, 8, load<U32>(value1, 68));
        store<U32>(load<U32>(value1, 68), 4u, value2);
        store<U32>(value1, 60, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 68, value2);
        store<U32>(value2, 4, value10);
        store<U32>(value1, 64, frame);
        store<U32>(frame, 8, value10);
        value2 = value10;
    }
    if (frame != value7) {
        value2 = load<U32>(value1, 76);
        store<U32>(value2, 8, load<U32>(value1, 80));
        store<U32>(load<U32>(value1, 80), 4u, value2);
        store<U32>(value1, 72, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 80, value2);
        store<U32>(value2, 4, value7);
        store<U32>(value1, 76, frame);
        store<U32>(frame, 8, value7);
        value2 = value7;
    }
    if (frame != value9) {
        value2 = load<U32>(value1, 88);
        store<U32>(value2, 8, load<U32>(value1, 92));
        store<U32>(load<U32>(value1, 92), 4u, value2);
        store<U32>(value1, 84, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 92, value2);
        store<U32>(value2, 4, value9);
        store<U32>(value1, 88, frame);
        store<U32>(frame, 8, value9);
        value2 = value9;
    }
    if (frame != value6) {
        value2 = load<U32>(value1, 100);
        store<U32>(value2, 8, load<U32>(value1, 104));
        store<U32>(load<U32>(value1, 104), 4u, value2);
        store<U32>(value1, 96, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 104, value2);
        store<U32>(value2, 4, value6);
        store<U32>(value1, 100, frame);
        store<U32>(frame, 8, value6);
        value2 = value6;
    }
    if (frame != value8) {
        value2 = load<U32>(value1, 112);
        store<U32>(value2, 8, load<U32>(value1, 116));
        store<U32>(load<U32>(value1, 116), 4u, value2);
        store<U32>(value1, 108, 0u);
        value2 = load<U32>(frame, 8);
        store<U32>(value1, 116, value2);
        store<U32>(value2, 4, value8);
        store<U32>(value1, 112, frame);
        store<U32>(frame, 8, value8);
        value2 = value8;
    }
    value4 = load<U32>(frame, 4);
    store<U32>(value4, 8, value2);
    store<U32>(load<U32>(frame, 8), 4u, value4);
    store<U64>(value1, 172, 0ull);
    store<U64>(value1, 164, 0ull);
    store<U64>(value1, 156, 0ull);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 16u));
    value4 = load<U32>(input, 0);
    value5 = load<U32>(value4, 240);
    store<U16>(value1, 4, value5);
    input = load<U32>(value4, 244);
    word0 = input;
    value8 = value5 + 1u;
    if (word0 >= value8) {
        value2 = load<U32>(value4, 248);
        goto done31;
    }
    value2 = input ? (input << 1) : 16u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value8);
    value6 = load<U32>(value4, 248);
    value2 = allocblock((input << 2));
    copydest2 = copymemory(value2, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value4, 248, copydest2);
    store<U32>(value4, 244, input);
done31:;
    store<U32>((value2 + (value5 << 2)), 0u, value1);
    store<U32>(value4, 240, value8);
done2:;
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 841
void owners841() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0;
    U64 value7 = 0;
    frame = clientmem::pushframe(336);
    if (!load<U8>(4655488u, 0)) {
        store<U32>(frame, 108, 2u);
        store<U32>(frame, 104, 384324u);
        value2 = owners1060((frame + 112u), (frame + 104u));
        value1 = load<U32>(value2, 8);
        store<U32>(value2, 8, 0u);
        value7 = load<U64>(value2, 0);
        store<U64>(value2, 0, 0ull);
        store<U64>(frame, 164, 0ull);
        store<U32>(frame, 160, 5u);
        store<U32>(frame, 152, value1);
        store<U64>(frame, 144, value7);
        store<U64>(frame, 172, 0ull);
        store<U32>(frame, 180, 0u);
        store<U64>(frame, 192, 0ull);
        store<U32>(frame, 188, 5u);
        store<U64>(frame, 200, 0ull);
        store<U32>(frame, 208, 0u);
        store<U32>(frame, 156, 416138u);
        store<U64>(frame, 136, 0ull);
        store<U32>(frame, 132, 5u);
        store<U32>(frame, 128, 414816u);
        store<U32>(frame, 184, 414025u);
        store<U32>(frame, 84, 2u);
        store<U32>(frame, 80, 381938u);
        value3 = owners1060((frame + 88u), (frame + 80u));
        value1 = load<U32>(value3, 8);
        store<U32>(value3, 8, 0u);
        value7 = load<U64>(value3, 0);
        store<U64>(value3, 0, 0ull);
        store<U32>(frame, 236, value1);
        store<U64>(frame, 228, value7);
        store<U64>(frame, 220, 0ull);
        store<U32>(frame, 216, 5u);
        store<U32>(frame, 212, 415881u);
        store<U32>(frame, 60, 2u);
        store<U32>(frame, 56, 370172u);
        value4 = owners1060((frame + 64u), (frame + 56u));
        value1 = load<U32>(value4, 8);
        store<U32>(value4, 8, 0u);
        value7 = load<U64>(value4, 0);
        store<U64>(value4, 0, 0ull);
        store<U32>(frame, 264, value1);
        store<U64>(frame, 256, value7);
        store<U64>(frame, 248, 0ull);
        store<U32>(frame, 244, 5u);
        store<U32>(frame, 240, 415430u);
        store<U32>(frame, 36, 2u);
        store<U32>(frame, 32, 402325u);
        value5 = owners1060((frame + 40u), (frame + 32u));
        value1 = load<U32>(value5, 8);
        store<U32>(value5, 8, 0u);
        value7 = load<U64>(value5, 0);
        store<U64>(value5, 0, 0ull);
        store<U32>(frame, 292, value1);
        store<U64>(frame, 284, value7);
        store<U64>(frame, 276, 0ull);
        store<U32>(frame, 272, 5u);
        store<U32>(frame, 268, 415661u);
        store<U32>(frame, 12, 2u);
        store<U32>(frame, 8, 366955u);
        value6 = owners1060((frame + 16u), (frame + 8u));
        value1 = load<U32>(value6, 8);
        store<U32>(value6, 8, 0u);
        value7 = load<U64>(value6, 0);
        store<U64>(value6, 0, 0ull);
        store<U32>(frame, 320, value1);
        store<U64>(frame, 312, value7);
        store<U64>(frame, 304, 0ull);
        store<U32>(frame, 300, 5u);
        store<U64>(4655480u, 0, 0ull);
        store<U32>(4655476u, 0, 4655480u);
        store<U32>(frame, 296, 414127u);
        value1 = frame + 328u;
        owners898(value1, load<U64>(frame, 128), (frame + 128u));
        owners898(value1, load<U64>(frame, 156), (frame + 156u));
        owners898(value1, load<U64>(frame, 184), (frame + 184u));
        owners898(value1, load<U64>(frame, 212), (frame + 212u));
        owners898(value1, load<U64>(frame, 240), (frame + 240u));
        owners898(value1, load<U64>(frame, 268), (frame + 268u));
        owners898(value1, load<U64>(frame, 296), (frame + 296u));
        store<U32>(frame, 312, 0u);
        freeblock(load<U32>(frame, 320));
        store<U32>(frame, 284, 0u);
        freeblock(load<U32>(frame, 292));
        store<U32>(frame, 256, 0u);
        freeblock(load<U32>(frame, 264));
        store<U32>(frame, 228, 0u);
        freeblock(load<U32>(frame, 236));
        store<U32>(frame, 200, 0u);
        freeblock(load<U32>(frame, 208));
        store<U32>(frame, 172, 0u);
        freeblock(load<U32>(frame, 180));
        store<U32>(frame, 144, 0u);
        freeblock(load<U32>(frame, 152));
        store<U32>(value6, 0, 0u);
        freeblock(load<U32>(value6, 8));
        store<U32>(value5, 0, 0u);
        freeblock(load<U32>(value5, 8));
        store<U32>(value4, 0, 0u);
        freeblock(load<U32>(value4, 8));
        store<U32>(value3, 0, 0u);
        freeblock(load<U32>(value3, 8));
        store<U32>(value2, 0, 0u);
        freeblock(load<U32>(value2, 8));
        store<U8>(4655488u, 0, 1u);
    }
    clientmem::popframe(frame, 336);
}

// 原函式 844
void owners844(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    U64 value8 = 0, wide1;
    frame = clientmem::pushframe(16);
    switch ((load<U32>(arg1, 0) - 3u)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done4;
        default: goto done3;
    }
done6:;
    recordwriters2439(load<U32>(arg1, 8), arg2);
    goto done2;
done5:;
    appendtextbyte(arg2, 91u);
    value3 = load<U32>(arg1, 8);
    value2 = load<U32>(value3, 0);
    word0 = value2;
    if (word0 != load<U32>(value3, 4)) {
        do {
            if (load<U32>(value3, 0) != value2) {
                appendtextbyte(arg2, 44u);
            }
            owners844(value2, arg2);
            value2 = value2 + 16u;
            word0 = value2;
            value3 = load<U32>(arg1, 8);
            word1 = value3;
        } while (word0 != load<U32>(word1, 4));
    }
    appendtextbyte(arg2, 93u);
    goto done2;
done4:;
    appendtextbyte(arg2, 123u);
    value3 = load<U32>(arg1, 8);
    value6 = load<U32>(value3, 4);
    value2 = load<U32>(value3, 0);
    word0 = value2;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value4 = value2;
        goto done10;
    }
    value4 = value2;
    do {
        value8 = load<U64>(value4, 0);
        wide1 = (((value8 >> (7ull & 63)) & (value8 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value6 = value6 + (value7 << 5);
        value4 = value4 + value7;
        word0 = value4;
    } while (S32(load<S8>(word0, 0)) < (-1));
done10:;
    if ((value2 + load<U32>(value3, 12)) != value4) {
        do {
            if (S32(load<S8>(value2, 0)) <= (-2)) {
                do {
                    value8 = load<U64>(value2, 0);
                    wide1 = (((value8 >> (7ull & 63)) & (value8 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value2 = value2 + ((U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3);
                    word0 = value2;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            if (value2 != value4) {
                appendtextbyte(arg2, 44u);
            }
            recordwriters2439(value6, arg2);
            appendtextbyte(arg2, 58u);
            owners844((value6 + 16u), arg2);
            value6 = value6 + 32u;
            value3 = value4 + 1u;
            if (S32(load<S8>(value4, 1)) <= (-2)) {
                do {
                    value8 = load<U64>(value3, 0);
                    wide1 = (((value8 >> (7ull & 63)) & (value8 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    value6 = value6 + (value4 << 5);
                    value3 = value3 + value4;
                    word0 = value3;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value4 = value3;
            word0 = value4;
            value3 = load<U32>(arg1, 8);
            value2 = load<U32>(value3, 0);
            word1 = value2;
        } while (word0 != (word1 + load<U32>(value3, 12)));
    }
    appendtextbyte(arg2, 125u);
    goto done2;
done3:;
    strings2438(frame, arg1);
    word0 = load<U32>(frame, 4);
    arg1 = load<U8>(frame, 11);
    word1 = arg1;
    arg1 = S32((arg1 << 24)) >> (24 & 31);
    value4 = S32(arg1) < 0;
    value2 = value4 ? word0 : word1;
    if (value2) {
        word0 = value2;
        word1 = load<U32>(frame, 0);
        value2 = value4 ? word1 : frame;
        arg1 = word0 + value2;
        do {
            appendtextbyte(arg2, U32(load<S8>(value2, 0)));
            ++value2;
            word0 = value2;
        } while (word0 != arg1);
        word0 = load<U8>(frame, 11);
        goto done20;
    }
    word0 = arg1;
done20:;
    if (S32(S8(word0)) >= 0) goto done2;
    freeblock(load<U32>(frame, 0));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 849
void owners849(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    U32 value5 = 0, value7 = 0, value8 = 0;
    arg4 = U32(load<U8>(arg3, 7));
    value7 = U32(load<S8>(arg3, 5));
    arg3 = U32(load<U8>(arg3, 6));
    value5 = U32(load<U8>(arg2, 7));
    value8 = U32(load<S8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    const U32 allocatedblock = allocblock(64u);
    store<U32>(arg1, 8, allocatedblock);
    store<U64>(arg1, 0, 17179869185ull);
    store<U8>(allocatedblock, 8, 10u);
    value4 = U32(S32(value7) >= 0) ? 1.0 : 1.38;
    value4 = (arg3 & 1u) ? (value4 * 1.38) : value4;
    value4 = (arg3 & 2u) ? (value4 * 1.38) : value4;
    value4 = (arg3 & 4u) ? (value4 * 1.38) : value4;
    value4 = (arg3 & 8u) ? (value4 * 1.38) : value4;
    value4 = (arg4 & 2u) ? (value4 * 1.38) : value4;
    value4 = (arg4 & 4u) ? (value4 * 1.38) : value4;
    decimal1 = (arg4 & 8u) ? (value4 * 1.38) : value4;
    value4 = U32(S32(value8) >= 0) ? 1.0 : 1.38;
    value4 = (arg2 & 1u) ? (value4 * 1.38) : value4;
    value4 = (arg2 & 2u) ? (value4 * 1.38) : value4;
    value4 = (arg2 & 4u) ? (value4 * 1.38) : value4;
    value4 = (arg2 & 8u) ? (value4 * 1.38) : value4;
    value4 = (value5 & 2u) ? (value4 * 1.38) : value4;
    value4 = (value5 & 4u) ? (value4 * 1.38) : value4;
    store<F64>(allocatedblock, 0, ((decimal1 / ((value5 & 8u) ? (value4 * 1.38) : value4)) + -1.0));
}

// 原函式 860
void owners860(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    frame = clientmem::pushframe(112);
    value7 = arg1 + 12u;
    if (arg3 == 2u) goto done2;
    if (load<U32>(arg1, 24)) goto done2;
    if (load<U8>(6563224u, 0)) {
        value5 = load<U32>(6563220u, 0);
        goto done3;
    }
    store<U8>(frame, 96, 0u);
    store<U64>((frame + 64u), 0u, load<U64>(frame, 88));
    store<U32>(frame, 72, load<U32>(frame, 96));
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 56, load<U64>(frame, 80));
    owners541((frame + 104u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 56u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value5 = load<U32>(frame, 104);
    store<U32>(6563220u, 0, value5);
done3:;
    if (value5) {
        store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
    }
    value6 = browserhooks1861(arg1);
    if (load<U8>(6563224u, 0)) {
        value4 = load<U32>(6563220u, 0);
        goto done6;
    }
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<U32>(frame, 48, load<U32>(frame, 96));
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 32, load<U64>(frame, 80));
    owners541((frame + 104u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 32u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value4 = load<U32>(frame, 104);
    store<U32>(6563220u, 0, value4);
done6:;
    if (!value4) {
        store<U32>(value6, 0, value5);
        store<U16>(value6, 4, 0u);
        value5 = value6 + 4u;
        goto done8;
    }
    store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
    store<U32>(value6, 0, value5);
    store<U16>(value6, 4, 0u);
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    value5 = value6 + 4u;
    if (value8 != 1u) goto done8;
    indirect371((value4 + 4u));
    freeblock(value4);
done8:;
    store<U16>(value5, 0, 0u);
    value4 = load<U32>(arg1, 24);
    word0 = value4;
    if (S32(word0) < S32(load<U32>(arg1, 20))) {
        ++value4;
        store<U32>(arg1, 24, value4);
        goto done10;
    }
    browserhooks506(value7, value4, 1u, 0u);
    value4 = load<U32>(arg1, 24);
done10:;
    store<U32>(((load<U32>(arg1, 16) + (value4 << 2)) - 4u), 0u, 2u);
done2:;
    value5 = browserhooks1861(arg1);
    if (load<U8>(6563224u, 0)) {
        value4 = load<U32>(6563220u, 0);
        goto done12;
    }
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 16, load<U64>(frame, 88));
    store<U32>(frame, 24, load<U32>(frame, 96));
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 8, load<U64>(frame, 80));
    owners541((frame + 104u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value4 = load<U32>(frame, 104);
    store<U32>(6563220u, 0, value4);
done12:;
    if (value4) {
        store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
    }
    store<U16>(value5, 4, 0u);
    store<U32>(value5, 0, value4);
    if (arg2 == value5) goto done15;
    value6 = load<U32>(arg2, 0);
    if (value6) {
        store<U32>(value6, 0, (load<U32>(value6, 0) + 1u));
        value4 = load<U32>(value5, 0);
    }
    store<U32>(value5, 0, value6);
    if (!value4) goto done15;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done15;
    indirect371((value4 + 4u));
    freeblock(value4);
done15:;
    store<U16>(value5, 4, U32(load<U16>(arg2, 4)));
    arg2 = load<U32>(arg1, 24);
    if (S32(arg2) < S32(load<U32>(arg1, 20))) {
        value4 = arg2 + 1u;
        store<U32>(arg1, 24, value4);
        goto done17;
    }
    browserhooks506(value7, arg2, 1u, 0u);
    value4 = load<U32>(arg1, 24);
done17:;
    store<U32>(((load<U32>(arg1, 16) + (value4 << 2)) - 4u), 0u, arg3);
    clientmem::popframe(frame, 112);
}

// 原函式 863
U32 owners863(U32 input) {
    if (input >= 1073741824u) {
        browserhooks413();
        __builtin_trap();
    }
    return (newblock((input << 2)));
}

// 原函式 864
U32 inittextrange(U32 dest, U32 begin, U32 end) {
    U32 allocated, bytes;
    U32 data = dest;
    const U32 length = end - begin;
    if (length < 4294967280u) {
        if (length < 11u) {
            store<U8>(data, 11, length);
            goto copy;
        }
        bytes = textallocationbytes(length);
        allocated = newblock(bytes);
        store<U32>(dest, 0, allocated);
        store<U32>(data, 8, bytes | 0x80000000u);
        store<U32>(data, 4, length);
        data = allocated;
    copy:;
        while (begin != end) {
            store<U8>(data, 0, U32(load<U8>(begin, 0)));
            ++data;
            ++begin;
        }
        store<U8>(data, 0, 0u);
        goto finished;
    }
    actions630();
    __builtin_trap();
finished:;
    return dest;
}

// 原函式 871
void owners871(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word4, word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, real1, real3;
    frame = clientmem::pushframe(432);
    arg1 = (arg2 + (arg1 * 36u)) - 36u;
    value5 = load<F32>(arg1, 0);
    value6 = load<F32>(arg1, 12);
    value7 = load<F32>(arg1, 24);
    value8 = load<F32>(arg1, 4);
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 28);
    value11 = load<F32>(arg1, 8);
    value12 = load<F32>(arg1, 20);
    value13 = load<F32>(arg1, 32);
    store<U32>(frame, 36, 128u);
    store<F32>(frame, 32, value13);
    store<F32>(frame, 28, value12);
    store<F32>(frame, 24, value11);
    store<F32>(frame, 20, value10);
    store<F32>(frame, 16, value9);
    store<F32>(frame, 12, value8);
    store<F32>(frame, 8, value7);
    store<F32>(frame, 4, value6);
    store<F32>(frame, 0, value5);
    arg2 = browserhooks624((arg3 + 60u), frame);
    if (load<U8>(arg3, 476)) {
        arg1 = load<U32>(arg3, 468);
        if (!arg1) goto done3;
        value4 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (value4 - 1u));
        if (value4 != 1u) goto done3;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done3:;
        store<U8>(arg3, 476, 0u);
    }
    if (load<U8>(arg3, 484)) {
        arg1 = load<U32>(arg3, 480);
        if (arg1 != 4294967295u) {
            releasepathid(arg1);
            store<U32>(arg3, 480, 4294967295u);
        }
        store<U8>(arg3, 484, 0u);
    }
    word0 = arg3;
    if (load<U8>(arg3, 36)) {
        real3 = load<F32>(arg3, 40);
        word4 = load<U32>(arg3, 44);
        word5 = load<U8>(arg3, 48);
        browserhooks403(frame, arg2, real3, word4, word5, load<F32>(arg3, 52));
        arg2 = owners516((arg3 + 488u), frame);
        if (!load<U8>(frame, 424)) goto done8;
        arg1 = load<U32>(frame, 420);
        if (arg1 == 4294967295u) goto done8;
        releasepathid(arg1);
        store<U32>(frame, 420, 4294967295u);
    done8:;
        if (!load<U8>(frame, 416)) goto done9;
        arg1 = load<U32>(frame, 408);
        if (!arg1) goto done9;
        value4 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (value4 - 1u));
        if (value4 != 1u) goto done9;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done9:;
        if (!(U32(load<U8>(frame, 384)) & 1u)) goto done10;
        arg1 = load<U32>(frame, 376);
        if (!arg1) goto done10;
        freeblock(arg1);
    done10:;
        if (!(U32(load<U8>(frame, 308)) & 1u)) goto done11;
        arg1 = load<U32>(frame, 300);
        if (!arg1) goto done11;
        freeblock(arg1);
    done11:;
        if (!(U32(load<U8>(frame, 264)) & 1u)) goto done12;
        arg1 = load<U32>(frame, 256);
        if (!arg1) goto done12;
        freeblock(arg1);
    done12:;
        if (load<U8>(arg3, 904)) {
            arg1 = load<U32>(arg3, 896);
            goto done13;
        }
        owners471(frame, arg2, 0u);
        if (!load<U8>(arg3, 904)) goto done15;
        arg1 = load<U32>(arg3, 896);
        if (!arg1) goto done15;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done15;
        indirect371((arg1 + 4u));
        freeblock(arg1);
    done15:;
        arg1 = load<U32>(frame, 0);
        store<U32>(frame, 0, 0u);
        store<U32>(arg3, 896, arg1);
        arg2 = U32(load<U16>(frame, 4));
        store<U8>(arg3, 904, 1u);
        store<U16>(arg3, 900, arg2);
    done13:;
        recordwriters940(frame, arg1);
        real1 = load<F32>(frame, 8);
        value5 = load<F32>(frame, 0);
        value6 = real1 - value5;
        real1 = load<F32>(frame, 12);
        value7 = load<F32>(frame, 4);
        real1 = real1 - value7;
        goto done6;
    }
    if (load<U8>(arg3, 476)) {
        arg1 = load<U32>(arg3, 468);
        goto done16;
    }
    owners471(frame, arg2, 0u);
    if (!load<U8>(arg3, 476)) goto done18;
    arg1 = load<U32>(arg3, 468);
    if (!arg1) goto done18;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done18;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done18:;
    arg1 = load<U32>(frame, 0);
    store<U32>(frame, 0, 0u);
    store<U32>(arg3, 468, arg1);
    arg2 = U32(load<U16>(frame, 4));
    store<U8>(arg3, 476, 1u);
    store<U16>(arg3, 472, arg2);
done16:;
    recordwriters940(frame, arg1);
    real1 = load<F32>(frame, 8);
    value5 = load<F32>(frame, 0);
    value6 = real1 - value5;
    real1 = load<F32>(frame, 12);
    value7 = load<F32>(frame, 4);
    real1 = real1 - value7;
done6:;
    store<F32>(word0, 12, real1);
    store<F32>(arg3, 8, value6);
    store<F32>(arg3, 4, value7);
    store<F32>(arg3, 0, value5);
    clientmem::popframe(frame, 432);
}

// 原函式 873
void owners873(U32 input) {
    U32 word0;
    textview{input, 2900}.release();
    textview{input, 2856}.release();
    word0 = owners370((input + 2224u));
    textview{input, 2180}.release();
    textview{input, 2136}.release();
    word0 = owners370((input + 1504u));
    textview{input, 1460}.release();
    textview{input, 1416}.release();
    word0 = owners370((input + 784u));
    textview{input, 740}.release();
    textview{input, 696}.release();
    word0 = owners370((input + 64u));
    textview{input, 24}.release();
}

// 原函式 876
void owners876(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0;
    value2 = load<U32>(input, 4);
    word0 = value2;
    value5 = load<U32>(input, 0);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value4 = load<U32>(input, 8);
        goto done2;
    }
    value1 = value2 ? (value2 << 1) : 1u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value6);
    value7 = load<U32>(input, 8);
    value4 = allocblock((value2 * 52u));
    if (value5) {
        do {
            value1 = value8 * 52u;
            value3 = value4 + value1;
            value1 = value1 + value7;
            store<U64>(value3, 0, load<U64>(value1, 0));
            store<U8>(value3, 16, U32(load<U8>(value1, 16)));
            store<U64>(value3, 8, load<U64>(value1, 8));
            store<U32>(value3, 28, load<U32>(value1, 28));
            store<U64>(value3, 20, load<U64>(value1, 20));
            store<U64>(value1, 20, 0ull);
            store<U32>(value1, 28, 0u);
            store<U64>(value3, 40, load<U64>(value1, 40));
            store<U64>(value3, 32, load<U64>(value1, 32));
            store<U32>(value3, 48, load<U32>(value1, 48));
            textview{value1, 20}.release();
            ++value8;
            word0 = value8;
        } while (word0 < load<U32>(input, 0));
    }
    freeblock(value7);
    store<U32>(input, 8, value4);
    store<U32>(input, 4, value2);
done2:;
    value2 = value4 + (value5 * 52u);
    store<U64>(value2, 32, 0ull);
    store<U64>(value2, 0, 0ull);
    store<U64>(value2, 24, 0ull);
    store<U64>(value2, 16, 0ull);
    store<U64>(value2, 8, 0ull);
    store<U32>(value2, 48, 0u);
    store<U64>(value2, 40, 4719772410523796111ull);
    store<U8>(value2, 34, 255u);
    store<U16>(value2, 32, 65535u);
    store<U32>(input, 0, value6);
}

// 原函式 881
void owners881(U32 input) {
    textview{input, 12}.release();
    textview{input}.release();
}

// 原函式 883
void owners883(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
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

// 原函式 886
void owners886(U32 input) {
    U32 word0;
    store<U32>(input, 4032, 4428312u);
    word0 = owners370((input + 5472u));
    word0 = owners370((input + 4816u));
    word0 = owners370((input + 4032u));
    store<U32>(input, 1680, 4428312u);
    word0 = owners370((input + 3120u));
    word0 = owners370((input + 2464u));
    word0 = owners370((input + 1680u));
    textview{input, 1048}.release();
    textview{input, 992}.release();
    word0 = owners370((input + 328u));
    textview{input, 280}.release();
    textview{input, 232}.release();
    textview{input, 180}.release();
    textview{input, 24}.release();
}

// 原函式 887
void owners887(U32 input) {
    U32 word0;
    word0 = owners370((input + 72u));
    textview{input, 24}.release();
}

// 原函式 892
U32 owners892(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    store<U8>(arg1, 0, 0u);
    value4 = arg2 + 8u;
    word0 = arg1;
    value2 = load<U8>(arg2, 0);
    if (value2) {
        value5 = value4 + (value2 * 1872u);
        value3 = arg1 + 8u;
        value2 = value4;
        do {
            store<U8>(value3, 8, U32(load<U8>(value2, 8)));
            recordwriters432((value3 + 32u), (value2 + 32u));
            store<U32>((recordwriters367((value3 + 312u), (value2 + 312u))), 0u, 4428252u);
            store<U16>(value3, 940, U32(load<U16>(value2, 940)));
            store<U64>(value3, 944, load<U64>(value2, 944));
            store<U8>(value3, 952, U32(load<U8>(value2, 952)));
            store<U8>(value3, 960, U32(load<U8>(value2, 960)));
            store<U64>(value3, 976, load<U64>(value2, 976));
            store<U64>(value3, 969, load<U64>(value2, 969));
            store<U64>(value3, 961, load<U64>(value2, 961));
            store<U8>(value3, 992, U32(load<U8>(value2, 992)));
            store<U32>(value3, 1008, load<U32>(value2, 1008));
            store<U32>((recordwriters367((value3 + 1016u), (value2 + 1016u))), 0u, 4428252u);
            store<U16>(value3, 1644, U32(load<U16>(value2, 1644)));
            store<U32>((value3 + 1651u), 0u, (load<U32>((value2 + 1651u), 0u)));
            store<U32>(value3, 1648, load<U32>(value2, 1648));
            store<U8>((value3 + 1676u), 0u, U32(load<U8>((value2 + 1676u), 0u)));
            store<U64>((value3 + 1668u), 0u, (load<U64>((value2 + 1668u), 0u)));
            store<U64>(value3, 1660, load<U64>(value2, 1660));
            value6 = value2 + 1688u;
            store<U32>((value3 + 1688u), 0u, load<U32>(value6, 0));
            store<U64>(value3, 1680, load<U64>(value2, 1680));
            store<U64>(value2, 1680, 0ull);
            store<U32>(value6, 0, 0u);
            store<U64>(value3, 1692, load<U64>(value2, 1692));
            store<U64>((value3 + 1700u), 0u, (load<U64>((value2 + 1700u), 0u)));
            store<U32>(value3, 1716, load<U32>(value2, 1716));
            word1 = copymemory((value3 + 1720u), (value2 + 1720u), 148u);
            value3 = value3 + 1872u;
            value2 = value2 + 1872u;
            word1 = value2;
        } while (word1 != value5);
        word1 = load<U8>(arg2, 0);
        goto done2;
    }
    word1 = 0u;
done2:;
    store<U8>(word0, 0, word1);
    value2 = load<U8>(arg2, 0);
    if (value2) {
        value2 = value4 + (value2 * 1872u);
        do {
            textview{value4, 1680}.release();
            word0 = owners370((value4 + 1016u));
            indirect538((value4 + 32u));
            value4 = value4 + 1872u;
            word0 = value4;
        } while (word0 != value2);
    }
    store<U8>(arg2, 0, 0u);
    store<U32>(arg1, 14984, load<U32>(arg2, 14984));
    word0 = copymemory((arg1 + 14988u), (arg2 + 14988u), 348u);
    return arg1;
}

// 原函式 898
void owners898(U32 arg1, U64 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 allocatedblock;
    U64 value13 = 0;
    value8 = 4655480u;
    value4 = load<U32>(4655480u, 0);
    value3 = 4655480u;
    word0 = arg1;
    if (load<U32>(4655476u, 0) == 4655480u) goto done6;
    if (!value4) {
        value5 = 4655480u;
        do {
            value3 = load<U32>(value5, 8);
            value6 = U32(load<U32>(value3, 0) == value5);
            value5 = value3;
        } while (value6);
        goto done7;
    }
    value5 = value4;
    do {
        value3 = value5;
        value5 = load<U32>(value3, 4);
    } while (value5);
done7:;
    value7 = U32((arg2 >> (32ull & 63)));
    value13 = load<U64>(value3, 16);
    value5 = U32((value13 >> (32ull & 63)));
    value6 = U32(value5 > value7) ? value7 : value5;
    if (value6) {
        value6 = comparebytes(U32(value13), U32(arg2), value6);
        if (value6) goto done11;
    }
    if (value5 < value7) goto done6;
    goto done5;
done11:;
    if (S32(value6) >= 0) goto done5;
done6:;
    value6 = 4655480u;
    if (!value4) goto done4;
    word1 = 0u;
    value4 = load<U32>(value3, 4);
    if (value4) goto done2;
    value8 = value3 + 4u;
    value6 = value3;
    goto done4;
done5:;
    if (!value4) {
        value6 = 4655480u;
        goto done4;
    }
    value10 = U32(arg2);
repeat14:;
    value6 = value4;
    arg2 = load<U64>(value6, 16);
    value9 = U32((arg2 >> (32ull & 63)));
    value4 = value7 > value9;
    value8 = value4 ? value9 : value7;
    if (value8) {
        value3 = U32(arg2);
        value5 = comparebytes(value10, value3, value8);
        word1 = value5;
        if (!word1) {
            if (value7 < value9) goto done19;
            goto done18;
        }
        if (S32(value5) >= 0) goto done18;
        goto done19;
    }
    if (!(value7 >= value9)) {
    done19:;
        value8 = value6;
        value4 = load<U32>(value6, 0);
        if (value4) goto repeat14;
        goto done4;
    done18:;
        value5 = comparebytes(value3, value10, value8);
        if (value5) goto done16;
    }
    if (!value4) {
        goto done3;
    done16:;
        if (S32(value5) >= 0) goto done3;
    }
    value4 = load<U32>(value6, 4);
    if (value4) goto repeat14;
    value8 = value6 + 4u;
done4:;
    value4 = newblock(44u);
    store<U64>(value4, 16, load<U64>(arg3, 0));
    arg2 = load<U64>(arg3, 8);
    store<U64>(value4, 36, 0ull);
    store<U64>(value4, 24, arg2);
    value11 = load<U32>(arg3, 16);
    if (value11) {
        value5 = 8u;
        do {
            value3 = value5;
            value5 = value3 << 1;
        } while (value3 < value11);
        allocatedblock = allocblock((value3 << 3));
        store<U32>(value4, 40, allocatedblock);
        store<U32>(value4, 36, value3);
        store<U32>(value4, 32, value11);
        value7 = load<U32>(arg3, 24);
        value10 = 0u;
        value3 = 0u;
        if ((value11 - 1u) >= 3u) {
            value5 = value11 & 4294967292u;
            do {
                value9 = value3 << 3;
                store<U64>((allocatedblock + value9), 0u, (load<U64>((value7 + value9), 0u)));
                arg3 = value9 | 8u;
                store<U64>((allocatedblock + arg3), 0u, (load<U64>((arg3 + value7), 0u)));
                arg3 = value9 | 16u;
                store<U64>((allocatedblock + arg3), 0u, (load<U64>((arg3 + value7), 0u)));
                arg3 = value9 | 24u;
                store<U64>((allocatedblock + arg3), 0u, (load<U64>((arg3 + value7), 0u)));
                value3 = value3 + 4u;
                word1 = value3;
            } while (word1 != value5);
        }
        value5 = value11 & 3u;
        word1 = value5;
        if (!word1) goto done22;
        do {
            arg3 = value3 << 3;
            store<U64>((allocatedblock + arg3), 0u, (load<U64>((arg3 + value7), 0u)));
            ++value3;
            ++value10;
            word1 = value10;
        } while (word1 != value5);
        goto done22;
    }
    store<U32>(value4, 32, 0u);
done22:;
    store<U32>(value4, 8, value6);
    store<U64>(value4, 0, 0ull);
    store<U32>(value8, 0, value4);
    value3 = value4;
    word1 = load<U32>(4655476u, 0);
    arg3 = load<U32>(word1, 0);
    if (arg3) {
        store<U32>(4655476u, 0, arg3);
        value3 = load<U32>(value8, 0);
    }
    recordwriters1526(load<U32>(4655480u, 0), value3);
    store<U32>(4655484u, 0, (load<U32>(4655484u, 0) + 1u));
    word1 = 1u;
    goto done2;
done3:;
    value4 = value6;
    word1 = 0u;
done2:;
    store<U8>(word0, 4, word1);
    store<U32>(arg1, 0, value4);
}

// 原函式 899
U32 owners899(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value3 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 59)) & 64u) {
        value3 = load<U32>(value3, 0);
        value15 = (U64(((value3 & 32767u) ^ (value3 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        input = U32(value15) >> 7;
        value6 = load<U32>((value1 + 1076u), 0u);
        value4 = load<U32>((value1 + 1084u), 0u);
        value1 = load<U32>(value1, 1072);
    repeat4:;
        input = input & value4;
        value15 = (load<U64>((value1 + input), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value2 = value6 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + input) & value4) << 3);
                if (load<U32>(value2, 0) == value3) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value5 = value5 + 8u;
        input = value5 + input;
        goto repeat4;
    done5:;
        value2 = load<U32>(value2, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 1072u), value3);
    value11 = load<U32>(frame, 4);
    value4 = load<U32>(input, 0);
    value3 = load<U32>((value4 + 1056u), 0u);
    if (value3) {
        value6 = load<U32>((value4 + 1064u), 0u);
        value2 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value4, 1056, (value3 - 1u));
            goto done8;
        }
        value1 = (value6 + (value3 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value1, 0));
        store<U32>(value1, 0, value2);
        word0 = value4;
        value9 = value3 - 1u;
        if (value9 >= 2u) {
            value1 = value6 + 4u;
            value5 = load<U32>(value6, 4);
            if (value9 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value8 = load<U32>(value6, 8);
            value4 = value5 < value8;
            value1 = value4 ? (value6 + 8u) : value1;
            value5 = value4 ? value8 : value5;
            word1 = value4 ? 2u : 1u;
        done12:;
            value8 = word1;
            value10 = load<U32>(value6, 0);
            if (value10 <= value5) {
                value12 = (value3 - 3u) >> 1;
                value3 = value6;
                do {
                    value4 = value1;
                    store<U32>(value3, 0, value5);
                    if (S32(value8) > S32(value12)) goto done15;
                    value3 = value8 << 1;
                    value8 = value3 | 1u;
                    value1 = value6 + (value8 << 2);
                    value5 = load<U32>(value1, 0);
                    value13 = value3 + 2u;
                    word2 = value13;
                    if (S32(value9) > S32(word2)) {
                        value14 = load<U32>(value1, 4);
                        value3 = value5 < value14;
                        value1 = value3 ? (value1 + 4u) : value1;
                        value8 = value3 ? value13 : value8;
                        value5 = value3 ? value14 : value5;
                    }
                    value3 = value4;
                } while (value5 >= value10);
            done15:;
                store<U32>(value4, 0, value10);
            }
            word1 = value9;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 1056, word1);
        goto done8;
    }
    value1 = load<U32>(value4, 1040);
    if (value1 <= 127u) {
        word0 = load<U32>((value4 + 1052u), 0u);
        word0 = (word0 + ((load<U32>((value4 + 1044u), 0u)) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value4, 1040, (value1 + 1u));
        value2 = value3 + (value1 * 244u);
        goto done8;
    }
    value2 = allocblock(31232u);
    value1 = load<U32>((value4 + 1048u), 0u);
    word0 = value1;
    value5 = load<U32>((value4 + 1044u), 0u);
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>((value4 + 1052u), 0u);
        goto done18;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value6);
    value9 = value4 + 1052u;
    value8 = load<U32>(value9, 0);
    value1 = allocblock((value3 << 2));
    copydest = copymemory(value1, value8, (value5 << 2));
    freeblock(value8);
    store<U32>(value9, 0, copydest);
    store<U32>(value4, 1048, value3);
done18:;
    store<U32>((value1 + (value5 << 2)), 0u, value2);
    store<U32>(value4, 1040, 1u);
    store<U32>(value4, 1044, value6);
done8:;
    store<U32>(value11, 4, value2);
    store<U32>(value2, 8, 0u);
    store<U32>(value2, 0, input);
    word1 = load<U32>(input, 0);
    store<U32>(value2, 8, load<U32>(word1, 1344));
    word0 = fillmemory((value2 + entities::pairedlayout::firsthandles), 0u, 128u);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    recordwriters2287((value2 + entities::pairedlayout::firsttexts), frame);
    textview{frame}.release();
    store<U64>(value2, 140, 0ull);
    store<U64>(value2, 196, 0ull);
    store<U64>(value2, 188, 0ull);
    store<U64>(value2, 180, 0ull);
    store<U64>(value2, 172, 0ull);
    store<U64>(value2, 164, 0ull);
    store<U64>(value2, 156, 0ull);
    store<U64>(value2, 148, 0ull);
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    recordwriters2287((value2 + entities::pairedlayout::secondtexts), frame);
    textview{frame}.release();
    store<U64>(value2, entities::pairedlayout::bytes, 0ull);
    store<U64>(value2, 236, 0ull);
    store<U64>(value2, 228, 0ull);
    store<U64>(value2, 220, 0ull);
    store<U64>(value2, 212, 0ull);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 64u));
    value1 = load<U32>(input, 0);
    value3 = load<U32>(value1, 1096);
    store<U16>(value2, 4, value3);
    input = load<U32>((value1 + 1100u), 0u);
    word0 = input;
    value4 = value3 + 1u;
    if (word0 >= value4) {
        value5 = load<U32>((value1 + 1104u), 0u);
        goto done23;
    }
    value5 = input ? (input << 1) : 16u;
    do {
        input = value5;
        value5 = input << 1;
    } while (input < value4);
    value8 = value1 + 1104u;
    value6 = load<U32>(value8, 0);
    value5 = allocblock((input << 2));
    copydest2 = copymemory(value5, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value8, 0, copydest2);
    store<U32>(value1, 1100, input);
done23:;
    store<U32>((value5 + (value3 << 2)), 0u, value2);
    store<U32>(value1, 1096, value4);
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 900
U32 owners900(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value1 = load<U32>(input, 96);
    if (value1) {
        word0 = value1;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 604);
    if (value3) {
        value2 = 1u;
        value6 = load<U32>(value5, 612);
        value1 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 604, (value3 - 1u));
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
        store<U32>(word0, 604, word1);
        goto done3;
    }
    value2 = load<U32>(value5, 588);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 600);
        word0 = (word0 + (load<U32>(value5, 592) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value5, 588, (value2 + 1u));
        value1 = value4 + (value2 * 444u);
        goto done3;
    }
    value1 = allocblock(56832u);
    value2 = load<U32>(value5, 596);
    word0 = value2;
    value3 = load<U32>(value5, 592);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(value5, 600);
        goto done13;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value7);
    value6 = load<U32>(value5, 600);
    value4 = allocblock((value2 << 2));
    copydest = copymemory(value4, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value5, 600, copydest);
    store<U32>(value5, 596, value2);
done13:;
    store<U32>((value4 + (value3 << 2)), 0u, value1);
    store<U32>(value5, 588, 1u);
    store<U32>(value5, 592, value7);
done3:;
    store<U32>(input, 96, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U8>(value1, 340, 0u);
    store<U8>(value1, 324, 0u);
    store<U8>(value1, 320, 0u);
    store<U8>(value1, 304, 0u);
    store<U8>(value1, 300, 0u);
    store<U8>(value1, 284, 0u);
    store<U8>(value1, 280, 0u);
    store<U8>(value1, 264, 0u);
    store<U8>(value1, 260, 0u);
    store<U8>(value1, 244, 0u);
    store<U8>(value1, 240, 0u);
    store<U8>(value1, 224, 0u);
    store<U8>(value1, 220, 0u);
    store<U8>(value1, 204, 0u);
    store<U8>(value1, 200, 0u);
    store<U8>(value1, 184, 0u);
    store<U8>(value1, 180, 0u);
    store<U8>(value1, 164, 0u);
    store<U8>(value1, 160, 0u);
    store<U8>(value1, 144, 0u);
    store<U8>(value1, 140, 0u);
    store<U8>(value1, 124, 0u);
    store<U8>(value1, 120, 0u);
    store<U8>(value1, 104, 0u);
    store<U8>(value1, 100, 0u);
    store<U8>(value1, 84, 0u);
    store<U8>(value1, 80, 0u);
    store<U8>((value1 + 64u), 0u, 0u);
    store<U8>(value1, 60, 0u);
    store<U8>(value1, 44, 0u);
    store<U8>(value1, 40, 0u);
    store<U8>(value1, 24, 0u);
    store<U32>(value1, 20, 1065353216u);
    store<U8>(value1, 16, 0u);
    store<U8>(value1, 14, 0u);
    store<U16>(value1, 12, 0u);
    store<U32>(value1, 8, value2);
    store<U32>(value1, 440, 0u);
    store<U64>(value1, 432, 0ull);
    store<U64>(value1, 424, 0ull);
    word0 = fillmemory((value1 + 344u), 0u, 68u);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 32u));
    value1 = load<U32>(input, 96);
    value3 = load<U32>(input, 0);
    value7 = load<U32>(value3, 620);
    store<U16>(value1, 4, value7);
    value2 = load<U32>(value3, 624);
    word0 = value2;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value2 = load<U32>(value3, 628);
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 16u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value6);
    value8 = load<U32>(value3, 628);
    value2 = allocblock((value4 << 2));
    value5 = copymemory(value2, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value3, 628, value5);
    store<U32>(value3, 624, value4);
done16:;
    store<U32>((value2 + (value7 << 2)), 0u, value1);
    store<U32>(value3, 620, value6);
    word0 = load<U32>(input, 96);
done2:;
    return word0;
}

// 原函式 902
void owners902() {
    U32 value0 = 0, frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 word0, word1, word2;
    U64 value12 = 0, wide2;
    frame = clientmem::pushframe(48);
    store<U64>(4655544u, 0, 0ull);
    store<U32>(4655540u, 0, 4428496u);
    store<U64>(4655520u, 0, 0ull);
    store<U32>(4655516u, 0, 4428480u);
    store<U32>(4655560u, 0, 0u);
    store<U32>(4655552u, 0, 0u);
    store<U32>(4655536u, 0, 0u);
    store<U32>(4655528u, 0, 0u);
    store<U64>(frame, 36, 0ull);
    store<U32>(frame, 32, 4601969u);
    store<U32>(frame, 28, (frame + 40u));
    value12 = load<U64>(frame, 32);
    store<U32>(frame, 24, (frame + 32u));
    value3 = U32(value12);
    value2 = U32((value12 >> (32ull & 63)));
    word0 = value2;
    if (word0 < 4u) {
        value0 = value2;
        value4 = value0;
        word0 = value4;
        goto done2;
    }
    value4 = value2 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value0 = value2;
        goto done4;
    }
    value0 = load<U32>(value3, 0) * 1540483477u;
    value0 = (((value0 >> 24) ^ value0) * 1540483477u) ^ (value2 * 1540483477u);
    value3 = value3 + 4u;
    value2 = value4;
done4:;
    if (value4 < 4u) goto done2;
    value4 = value2;
    do {
        value2 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value3, 0) * 1540483477u;
        value0 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value0 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done2:;
    value5 = (frame + 24u) | 4u;
    switch ((value4 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value0 = (U32(load<U8>(value3, 2)) << 16) ^ value0;
done9:;
    value0 = (U32(load<U8>(value3, 1)) << 8) ^ value0;
done8:;
    value0 = (value0 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done7:;
    value3 = frame + 8u;
    wide2 = value12;
    value2 = ((value0 >> 13) ^ value0) * 1540483477u;
    value12 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value2 = frame + 24u;
    buffers2346(value3, 4655516u, wide2, (U32(((value12 >> (32ull & 63)) ^ value12))), value2, value5);
    store<U32>(frame, 40, 0u);
    store<U32>(frame, 36, 4601969u);
    store<U32>(frame, 32, 0u);
    value0 = frame + 32u;
    store<U32>(frame, 28, (value0 | 4u));
    store<U32>(frame, 24, value0);
    recordwriters2344(value3, 4655540u, 0u, 0u, value2, (value2 | 4u));
    owners841();
    value5 = load<U32>(4655476u, 0);
    word0 = value5;
    if (word0 != 4655480u) {
        do {
            strings788(369295u, (frame + 32u), (frame + 8u));
            value2 = load<U32>(frame, 32);
            word0 = value2;
            if (!word0) goto done11;
            value0 = load<U32>(frame, 8);
            value10 = value5 + 24u;
            store<U32>(frame, 8, value10);
            store<U32>(frame, 40, 4655540u);
            store<U32>(frame, 36, 4655516u);
            store<U32>(frame, 32, (frame + 8u));
            value4 = value0 - value2;
            word0 = value4;
            if (!word0) goto done14;
            do {
                if (S32(value4) <= 0) goto done17;
                value6 = value2 + value4;
                value3 = value4;
                value0 = value2;
                do {
                    value0 = recordreaders492(value0, 10u, value3);
                    word0 = value0;
                    if (!word0) goto done17;
                    if (!(U32(load<U8>(value0, 0)) != 10u)) goto branch19;
                    ++value0;
                    value3 = value6 - value0;
                    word0 = value3;
                } while (S32(word0) > 0);
                goto done17;
            branch19:;
                if (value0 == value6) goto done17;
                value0 = value0 - value2;
                word0 = value0;
                if (!(word0 != 4294967295u)) {
                done17:;
                    browserhooks1230((frame + 32u), (U64(value2) | (U64(value4) << (32ull & 63))));
                    goto done14;
                }
                browserhooks1230((frame + 32u), U64(U64(value2) | U64(U64(U64(U32(U32(value0 > value4) ? value4 : value0))) << (32ull & 63))));
                ++value0;
                value2 = value2 + value0;
                value4 = value4 - value0;
            } while (value4);
        done14:;
            value2 = load<U32>(value5, 20);
            store<U32>(frame, 16, 0u);
            store<U64>(frame, 8, 0ull);
            value3 = frame + 8u;
            reservetext(value3, (value2 + 6u));
            value0 = 16u;
            word0 = appendcstring(value3, 423588u);
            word1 = load<U32>(value5, 16);
            word2 = load<U32>(value5, 20);
            word0 = appendtextbytes(word0, word1, word2);
            value8 = appendcstring(word0, 423639u);
            word0 = load<U32>(value8, 0);
            value2 = load<U8>(frame, 19);
            value3 = S32(S8(value2)) < 0;
            value11 = value3 ? word0 : value8;
            word0 = load<U32>(frame, 12);
            value7 = value3 ? word0 : value2;
            value4 = 4418320u;
            do {
                value6 = value4;
                if (value0 < value7) goto done21;
                if (value7) {
                    value4 = load<U32>(value6, 0);
                    word0 = value4;
                    if (comparebytes(word0, value11, value7)) goto done21;
                    if (value0 >= 4u) goto done22;
                    goto done21;
                }
                if (value0 < 4u) goto done21;
                value4 = load<U32>(value6, 0);
            done22:;
                value2 = value0 + value4;
                word0 = value2;
                if ((comparebytes((word0 - 4u), 369304u, 4u))) goto done21;
                if (value0 >= 14u) {
                    if (!(comparebytes((value2 - 14u), 369280u, 14u))) goto done21;
                }
                value12 = load<U64>(value6, 8);
                store<U32>(frame, 24, value10);
                store<U32>(frame, 40, 4655540u);
                store<U32>(frame, 36, 4655516u);
                store<U32>(frame, 32, (frame + 24u));
                value2 = U32((value12 >> (32ull & 63)));
                word0 = value2;
                if (!word0) goto done21;
                value3 = U32(value12);
                do {
                    if (S32(value2) <= 0) goto done27;
                    value9 = value2 + value3;
                    value0 = value2;
                    value4 = value3;
                    do {
                        value0 = recordreaders492(value4, 10u, value0);
                        word0 = value0;
                        if (!word0) goto done27;
                        if (!(U32(load<U8>(value0, 0)) != 10u)) goto branch29;
                        value4 = value0 + 1u;
                        value0 = value9 - value4;
                        word0 = value0;
                    } while (S32(word0) > 0);
                    goto done27;
                branch29:;
                    if (value0 == value9) goto done27;
                    value0 = value0 - value3;
                    word0 = value0;
                    if (!(word0 != 4294967295u)) {
                    done27:;
                        browserhooks1230((frame + 32u), (U64(value3) | (U64(value2) << (32ull & 63))));
                        goto done21;
                    }
                    browserhooks1230((frame + 32u), U64(U64(value3) | U64(U64(U64(U32(U32(value0 > value2) ? value2 : value0))) << (32ull & 63))));
                    ++value0;
                    value3 = value3 + value0;
                    value2 = value2 - value0;
                } while (value2);
            done21:;
                value4 = value6 + 16u;
                value0 = load<U32>(value6, 20);
            } while (value0);
            if (S32(load<S8>(frame, 19)) < 0) {
                freeblock(load<U32>(value8, 0));
            }
            value0 = load<U32>(value5, 4);
            if (value0) {
                do {
                    value3 = value0;
                    value0 = load<U32>(value3, 0);
                } while (value0);
                goto done31;
            }
            do {
                value3 = load<U32>(value5, 8);
                value2 = U32(load<U32>(value3, 0) != value5);
                value5 = value3;
            } while (value2);
        done31:;
            value5 = value3;
            word0 = value5;
        } while (word0 != 4655480u);
    }
    clientmem::popframe(frame, 48);
    return;
done11:;
    store<U32>(frame, 0, 369295u);
    browserhooks436(377788u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 957
void owners957(U32 input) {
    U32 word0;
    textview{input, 13460}.release();
    word0 = owners370((input + 12800u));
    textview{input, 12644}.release();
    textview{input, 12596}.release();
    indirect475((input + 9136u));
    indirect475((input + 6176u));
    indirect475((input + 3096u));
    indirect475((input + 136u));
    textview{input, 76}.release();
    textview{input, 28}.release();
}

// 原函式 958
void owners958(U32 input) {
    U32 word0;
    textview{input, 2060}.release();
    word0 = owners370((input + 1400u));
    textview{input, 1244}.release();
    textview{input, 1196}.release();
    textview{input, 920}.release();
    word0 = owners370((input + 256u));
    textview{input, 84}.release();
    textview{input, 36}.release();
}

// 原函式 961
void owners961(U32 input) {
    U32 word0;
    textview{input, 684}.release();
    word0 = owners370((input + 8u));
}

// 原函式 969
void owners969(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    U32 copydest;
    value7 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value2 = load<U32>(arg1, 8);
        value3 = value2 + 1u;
        store<U32>(arg1, 8, value3);
        value4 = value2 + 2u;
        if (value4 > value5) goto done3;
        store<U32>(arg1, 8, value4);
        value3 = load<S8>((value3 + value7), 0u);
        value6 = value3 & 127u;
        if (S32(value3) >= 0) goto done4;
        if (value4 == value5) goto done4;
        value3 = 0u;
        value2 = value2 + 3u;
        if (value2 <= value5) goto done6;
        value2 = value4;
        goto done5;
    }
    value4 = load<U32>(arg1, 8);
    value2 = value4 + 1u;
    if (value2 > value5) goto done3;
    store<U32>(arg1, 8, value2);
    value3 = load<S8>((value4 + value7), 0u);
    value6 = value3 & 127u;
    if (S32(value3) >= 0) goto done4;
    if (value2 == value5) goto done4;
    value3 = 0u;
    value4 = value4 + 2u;
    if (value5 < value4) {
        value4 = value2;
        goto done8;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done8:;
    value6 = ((value3 & 127u) << 7) | value6;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value4 == value5) goto done4;
    value3 = 0u;
    value2 = value4 + 1u;
    if (value5 < value2) {
        value2 = value4;
        goto done10;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done10:;
    value6 = ((value3 & 127u) << 14) | value6;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value2 == value5) goto done4;
    value4 = 0u;
    value3 = value2 + 1u;
    word1 = value3;
    if (value5 < word1) {
        value3 = value2;
        goto done12;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done12:;
    value6 = ((value4 & 127u) << 21) | value6;
    if (S32(S8(value4)) >= 0) goto done4;
    if (value3 == value5) goto done4;
    value2 = 0u;
    value4 = value3 + 1u;
    if (value5 >= value4) {
        store<U32>(arg1, 8, value4);
        word0 = U32(load<U8>((value3 + value7), 0u)) << 28;
        goto done14;
    }
    word0 = 0u;
done14:;
    value6 = word0 | value6;
    goto done4;
done6:;
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done5:;
    value6 = ((value3 & 127u) << 7) | value6;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value2 == value5) goto done4;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value5 < value4) {
        value4 = value2;
        goto done15;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done15:;
    value6 = ((value3 & 127u) << 14) | value6;
    if (S32(S8(value3)) >= 0) goto done4;
    if (value4 == value5) goto done4;
    value2 = 0u;
    value3 = value4 + 1u;
    word1 = value3;
    if (value5 < word1) {
        value3 = value4;
        goto done17;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done17:;
    value6 = ((value2 & 127u) << 21) | value6;
    if (S32(S8(value2)) >= 0) goto done4;
    if (value3 == value5) goto done4;
    value2 = 0u;
    value4 = value3 + 1u;
    if (value5 >= value4) {
        store<U32>(arg1, 8, value4);
        word0 = U32(load<U8>((value3 + value7), 0u)) << 28;
        goto done19;
    }
    word0 = 0u;
done19:;
    value6 = word0 | value6;
done4:;
    if (!value6) goto done3;
    value2 = load<U32>(arg2, 0);
    if (value6 > value2) {
        do {
            value5 = value2 + 1u;
            value4 = load<U32>(arg2, 4);
            if (value2 < value4) {
                value4 = load<U32>(arg2, 8);
                goto done23;
            }
            value4 = value4 ? (value4 << 1) : 64u;
            do {
                value3 = value4;
                value4 = value3 << 1;
            } while (value2 >= value3);
            value7 = load<U32>(arg2, 8);
            value4 = allocblock(value3);
            copydest = copymemory(value4, value7, value2);
            freeblock(value7);
            store<U32>(arg2, 8, copydest);
            store<U32>(arg2, 4, value3);
        done23:;
            store<U8>((value2 + value4), 0u, 0u);
            store<U32>(arg2, 0, value5);
            value2 = value5;
            word0 = value2;
        } while (word0 != value6);
        goto done20;
    }
    if (value2 <= value6) goto done20;
    store<U32>(arg2, 0, value6);
done20:;
    value3 = 0u;
    do {
        value5 = load<U32>(arg2, 8);
        if (!load<U32>(arg1, 12)) {
            value2 = load<U32>(arg1, 8);
            goto done27;
        }
        store<U32>(arg1, 12, 0u);
        value2 = load<U32>(arg1, 8) + 1u;
        store<U32>(arg1, 8, value2);
    done27:;
        value4 = 0u;
        word0 = value3 + value5;
        value7 = value2 + 1u;
        if (value7 <= load<U32>(arg1, 4)) {
            store<U32>(arg1, 8, value7);
            word1 = load<U32>(arg1, 0) + value2;
            word1 = load<U8>(word1, 0);
            goto done29;
        }
        word1 = 0u;
    done29:;
        store<U8>(word0, 0, word1);
        ++value3;
        word0 = value3;
    } while (word0 != value6);
    goto done2;
done3:;
    store<U32>(arg2, 0, 0u);
done2:;
}

// 原函式 970
U32 owners970(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value1 = load<U32>(input, 84);
    if (value1) {
        word0 = value1;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value4 = load<U32>(value5, 312);
    if (value4) {
        value2 = 1u;
        value6 = load<U32>(value5, 320);
        value1 = load<U32>(value6, 0);
        if (S32(value4) <= 1) {
            store<U32>(value5, 312, (value4 - 1u));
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
        store<U32>(word0, 312, word1);
        goto done3;
    }
    value2 = load<U32>(value5, 296);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 308);
        word0 = (word0 + (load<U32>(value5, 300) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value5, 296, (value2 + 1u));
        value1 = value3 + (value2 * 392u);
        goto done3;
    }
    value1 = allocblock(50176u);
    value2 = load<U32>(value5, 304);
    word0 = value2;
    value4 = load<U32>(value5, 300);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value5, 308);
        goto done13;
    }
    value3 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value7);
    value6 = load<U32>(value5, 308);
    value3 = allocblock((value2 << 2));
    copydest = copymemory(value3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value5, 308, copydest);
    store<U32>(value5, 304, value2);
done13:;
    store<U32>((value3 + (value4 << 2)), 0u, value1);
    store<U32>(value5, 296, 1u);
    store<U32>(value5, 300, value7);
done3:;
    store<U32>(input, 84, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U8>(value1, 88, 0u);
    value3 = value1 + 20u;
    store<U32>(value1, 28, value3);
    store<U32>(value1, 24, value3);
    store<U32>(value1, 20, 0u);
    store<U64>(value1, 12, 0ull);
    store<U32>(value1, 8, value2);
    store<U64>(value1, 64, 0ull);
    store<U64>(value1, 72, 0ull);
    store<U8>(value1, 80, 0u);
    store<U8>(value1, 120, 0u);
    store<U64>(value1, 96, 0ull);
    store<U64>(value1, 104, 0ull);
    store<U8>(value1, 112, 0u);
    store<U8>(value1, 152, 0u);
    store<U64>(value1, 128, 0ull);
    store<U64>(value1, 136, 0ull);
    store<U8>(value1, 144, 0u);
    store<U64>(value1, 280, 0ull);
    store<U64>(value1, 244, 0ull);
    store<U32>(value1, 240, 0u);
    store<U8>(value1, 232, 0u);
    store<U8>(value1, 208, 0u);
    store<U8>(value1, 200, 0u);
    store<U8>(value1, 192, 0u);
    store<U8>(value1, 184, 0u);
    store<U8>(value1, 176, 0u);
    store<U8>(value1, 168, 0u);
    store<U8>(value1, 160, 0u);
    store<U64>(value1, 32, 0ull);
    store<U64>(value1, 40, 0ull);
    store<U64>(value1, 48, 0ull);
    store<U8>(value1, 56, 0u);
    store<U64>(value1, 256, 0ull);
    store<U64>(value1, 264, 0ull);
    store<U32>(value1, 272, 0u);
    store<U32>(value1, 384, 0u);
    store<U8>(value1, 304, 1u);
    value2 = value1 + 292u;
    store<U32>(value1, 300, value2);
    store<U32>(value1, 296, value2);
    store<U32>(value1, 292, 0u);
    store<U8>(value1, 288, 1u);
    store<U8>(value1, 352, 0u);
    store<U64>(value1, 312, 0ull);
    store<U64>(value1, 320, 0ull);
    store<U64>(value1, 328, 0ull);
    store<U64>(value1, 336, 0ull);
    store<U64>(value1, 344, 0ull);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 64u));
    value1 = load<U32>(input, 84);
    value4 = load<U32>(input, 0);
    value7 = load<U32>(value4, 328);
    store<U16>(value1, 4, value7);
    value2 = load<U32>(value4, 332);
    word0 = value2;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value2 = load<U32>(value4, 336);
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 16u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value6);
    value8 = load<U32>(value4, 336);
    value2 = allocblock((value3 << 2));
    value5 = copymemory(value2, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value4, 336, value5);
    store<U32>(value4, 332, value3);
done16:;
    store<U32>((value2 + (value7 << 2)), 0u, value1);
    store<U32>(value4, 328, value6);
    word0 = load<U32>(input, 84);
done2:;
    return word0;
}

// 原函式 978
void owners978(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value5 = load<U32>(value6, 0);
        if (value5) {
            value3 = load<U32>(value6, 8);
            value2 = value3;
            word0 = value2;
            value8 = value5 & 7u;
            if (value8) {
                value2 = value3;
                do {
                    store<U32>(load<U32>(value2, 0), 84u, 4294967295u);
                    value2 = value2 + 4u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value8);
            }
            if (((value5 - 1u) & 1073741823u) > 6u) {
                value3 = value3 + (value5 << 2);
                do {
                    store<U32>(load<U32>(value2, 0), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 4), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 8), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 12), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 16), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 20), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 24), 84u, 4294967295u);
                    store<U32>(load<U32>(value2, 28), 84u, 4294967295u);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value7 = load<U32>(arg1, 24);
        }
        store<U32>(value6, 0, 0u);
        value3 = load<U32>(arg2, 40);
        word0 = value3;
        value5 = load<U32>(arg2, 36);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(arg2, 44);
            goto done8;
        }
        value4 = value3 ? (value3 << 1) : 16u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value6);
        value8 = load<U32>(arg2, 44);
        value4 = allocblock((value3 << 2));
        copydest = copymemory(value4, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done8:;
        store<U32>((value4 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value6);
        store<U32>(arg1, 24, 4294967295u);
    }
    owners2377(arg1, arg2);
}

// 原函式 979
void owners979(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value5 = load<U32>(value6, 0);
        if (value5) {
            value3 = load<U32>(value6, 8);
            value2 = value3;
            word0 = value2;
            value8 = value5 & 7u;
            if (value8) {
                value2 = value3;
                do {
                    store<U32>(load<U32>(value2, 0), 80u, 4294967295u);
                    value2 = value2 + 4u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value8);
            }
            if (((value5 - 1u) & 1073741823u) > 6u) {
                value3 = value3 + (value5 << 2);
                do {
                    store<U32>(load<U32>(value2, 0), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 4), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 8), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 12), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 16), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 20), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 24), 80u, 4294967295u);
                    store<U32>(load<U32>(value2, 28), 80u, 4294967295u);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value7 = load<U32>(arg1, 24);
        }
        store<U32>(value6, 0, 0u);
        value3 = load<U32>(arg2, 40);
        word0 = value3;
        value5 = load<U32>(arg2, 36);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(arg2, 44);
            goto done8;
        }
        value4 = value3 ? (value3 << 1) : 16u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value6);
        value8 = load<U32>(arg2, 44);
        value4 = allocblock((value3 << 2));
        copydest = copymemory(value4, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done8:;
        store<U32>((value4 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value6);
        store<U32>(arg1, 24, 4294967295u);
    }
    owners2378(arg1, arg2);
}

// 原函式 980
void owners980(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value5 = load<U32>(value6, 0);
        if (value5) {
            value3 = load<U32>(value6, 8);
            value2 = value3;
            word0 = value2;
            value8 = value5 & 7u;
            if (value8) {
                value2 = value3;
                do {
                    store<U32>(load<U32>(value2, 0), 76u, 4294967295u);
                    value2 = value2 + 4u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value8);
            }
            if (((value5 - 1u) & 1073741823u) > 6u) {
                value3 = value3 + (value5 << 2);
                do {
                    store<U32>(load<U32>(value2, 0), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 4), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 8), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 12), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 16), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 20), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 24), 76u, 4294967295u);
                    store<U32>(load<U32>(value2, 28), 76u, 4294967295u);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value7 = load<U32>(arg1, 24);
        }
        store<U32>(value6, 0, 0u);
        value3 = load<U32>(arg2, 40);
        word0 = value3;
        value5 = load<U32>(arg2, 36);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(arg2, 44);
            goto done8;
        }
        value4 = value3 ? (value3 << 1) : 16u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value6);
        value8 = load<U32>(arg2, 44);
        value4 = allocblock((value3 << 2));
        copydest = copymemory(value4, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done8:;
        store<U32>((value4 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value6);
        store<U32>(arg1, 24, 4294967295u);
    }
    owners2379(arg1, arg2);
}

// 原函式 981
void owners981(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value5 = load<U32>(value6, 0);
        if (value5) {
            value3 = load<U32>(value6, 8);
            value2 = value3;
            word0 = value2;
            value8 = value5 & 7u;
            if (value8) {
                value2 = value3;
                do {
                    store<U32>(load<U32>(value2, 0), 72u, 4294967295u);
                    value2 = value2 + 4u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value8);
            }
            if (((value5 - 1u) & 1073741823u) > 6u) {
                value3 = value3 + (value5 << 2);
                do {
                    store<U32>(load<U32>(value2, 0), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 4), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 8), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 12), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 16), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 20), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 24), 72u, 4294967295u);
                    store<U32>(load<U32>(value2, 28), 72u, 4294967295u);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value7 = load<U32>(arg1, 24);
        }
        store<U32>(value6, 0, 0u);
        value3 = load<U32>(arg2, 40);
        word0 = value3;
        value5 = load<U32>(arg2, 36);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(arg2, 44);
            goto done8;
        }
        value4 = value3 ? (value3 << 1) : 16u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value6);
        value8 = load<U32>(arg2, 44);
        value4 = allocblock((value3 << 2));
        copydest = copymemory(value4, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done8:;
        store<U32>((value4 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value6);
        store<U32>(arg1, 24, 4294967295u);
    }
    owners2380(arg1, arg2);
}

// 原函式 982
void owners982(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value5 = load<U32>(value6, 0);
        if (value5) {
            value3 = load<U32>(value6, 8);
            value2 = value3;
            word0 = value2;
            value8 = value5 & 7u;
            if (value8) {
                value2 = value3;
                do {
                    store<U32>(load<U32>(value2, 0), 68u, 4294967295u);
                    value2 = value2 + 4u;
                    ++value4;
                    word0 = value4;
                } while (word0 != value8);
            }
            if (((value5 - 1u) & 1073741823u) > 6u) {
                value3 = value3 + (value5 << 2);
                do {
                    store<U32>(load<U32>(value2, 0), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 4), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 8), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 12), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 16), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 20), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 24), 68u, 4294967295u);
                    store<U32>(load<U32>(value2, 28), 68u, 4294967295u);
                    value2 = value2 + 32u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value7 = load<U32>(arg1, 24);
        }
        store<U32>(value6, 0, 0u);
        value3 = load<U32>(arg2, 40);
        word0 = value3;
        value5 = load<U32>(arg2, 36);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(arg2, 44);
            goto done8;
        }
        value4 = value3 ? (value3 << 1) : 16u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value6);
        value8 = load<U32>(arg2, 44);
        value4 = allocblock((value3 << 2));
        copydest = copymemory(value4, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done8:;
        store<U32>((value4 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value6);
        store<U32>(arg1, 24, 4294967295u);
    }
    owners2381(arg1, arg2);
}

// 原函式 985
U32 owners985(U32 input) {
    store<U32>(input, 0, 4423752u);
    if (!load<U8>(input, 104)) goto done2;
    if (!load<U8>(input, 100)) goto done2;
    textview{input, 88}.release();
done2:;
    textview{input, 76}.release();
    textview{input, 64}.release();
    textview{input, 52}.release();
    textview{input, 40}.release();
    textview{input, 28}.release();
    textview{input, 16}.release();
    textview{input, 4}.release();
    return input;
}

// 原函式 990
void owners990(U32 input) {
    freeblock(indirect737(input));
}

// 原函式 991
void owners991(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    if (!load<U8>(input, 108)) goto done2;
    value1 = load<U32>(input, 80);
    if (value1 != 4294967295u) {
        releaseimageid(value1);
    }
    value2 = load<U32>(input, 96);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 104);
        value3 = load<U32>(input, 100);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 104);
            goto done5;
        }
        store<U32>(value2, 4, value1);
    done5:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 104, 0u);
        store<U64>(input, 96, 0ull);
    }
    textview{input, 68}.release();
done2:;
    textview{input, 56}.release();
    textview{input, 36}.release();
    textview{input, 24}.release();
    textview{input, 12}.release();
    textview{input}.release();
}

// 原函式 997
void owners997(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        value4 = load<U32>(arg2, 8) + (value2 * 28u);
        value5 = load<U32>(value4, 24);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done4;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest);
            store<U32>(arg2, 40, value3);
        done4:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners997(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 28u;
        value5 = load<U32>(value2, 52);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done8;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done8:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners997(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 56u;
        value5 = load<U32>(value2, 80);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done12;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest3 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest3);
            store<U32>(arg2, 40, value3);
        done12:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners997(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 84u;
        value5 = load<U32>(value2, 108);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest4 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest4);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners997(value4, arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value2 = load<U32>(arg2, 20);
            goto done19;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value5);
        value6 = load<U32>(arg2, 20);
        value2 = allocblock((value3 << 2));
        copydest5 = copymemory(value2, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest5);
        store<U32>(arg2, 16, value3);
    done19:;
        store<U32>((value2 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 998
void owners998(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        value4 = load<U32>(arg2, 8) + (value2 * 28u);
        value5 = load<U32>(value4, 24);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done4;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest);
            store<U32>(arg2, 40, value3);
        done4:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners998(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 28u;
        value5 = load<U32>(value2, 52);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done8;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done8:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners998(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 56u;
        value5 = load<U32>(value2, 80);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done12;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest3 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest3);
            store<U32>(arg2, 40, value3);
        done12:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners998(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 84u;
        value5 = load<U32>(value2, 108);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest4 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest4);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners998(value4, arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value2 = load<U32>(arg2, 20);
            goto done19;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value5);
        value6 = load<U32>(arg2, 20);
        value2 = allocblock((value3 << 2));
        copydest5 = copymemory(value2, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest5);
        store<U32>(arg2, 16, value3);
    done19:;
        store<U32>((value2 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 999
void owners999(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    value2 = load<U32>(arg1, 16);
    if (value2 != 4294967295u) {
        value4 = load<U32>(arg2, 8) + (value2 * 28u);
        value5 = load<U32>(value4, 24);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done4;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest);
            store<U32>(arg2, 40, value3);
        done4:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners999(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 28u;
        value5 = load<U32>(value2, 52);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done8;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done8:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners999(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 56u;
        value5 = load<U32>(value2, 80);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done12;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest3 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest3);
            store<U32>(arg2, 40, value3);
        done12:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners999(value4, arg2);
        word0 = load<U32>(arg2, 8);
        value2 = word0 + (load<U32>(arg1, 16) * 28u);
        value4 = value2 + 84u;
        value5 = load<U32>(value2, 108);
        if (value5 != 4294967295u) {
            store<U32>((load<U32>(arg2, 32) + (value5 * 12u)), 0u, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value6 = load<U32>(arg2, 36);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest4 = copymemory(value2, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(arg2, 44, copydest4);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value6 << 2)), 0u, value5);
            store<U32>(arg2, 36, value7);
            store<U32>(value4, 24, 4294967295u);
        }
        owners999(value4, arg2);
        value7 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value4 = load<U32>(arg2, 12);
        value5 = value4 + 1u;
        if (word0 >= value5) {
            value2 = load<U32>(arg2, 20);
            goto done19;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value5);
        value6 = load<U32>(arg2, 20);
        value2 = allocblock((value3 << 2));
        copydest5 = copymemory(value2, value6, (value4 << 2));
        freeblock(value6);
        store<U32>(arg2, 20, copydest5);
        store<U32>(arg2, 16, value3);
    done19:;
        store<U32>((value2 + (value4 << 2)), 0u, value7);
        store<U32>(arg2, 12, value5);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 1003
void owners1003(U32 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5, F64 arg6, F64 arg7, F64 arg8, F64 arg9) {
    U32 frame = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(112);
    store<U32>(frame, 104, 0u);
    store<U64>(frame, 96, 0ull);
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    value12 = F32(arg9);
    store<F32>(frame, 44, value12);
    value13 = F32(arg8);
    store<F32>(frame, 36, value13);
    store<F32>(frame, 40, value12);
    store<F32>(frame, 32, value13);
    value12 = F32(arg7);
    store<F32>(frame, 28, value12);
    store<F32>(frame, 24, value12);
    value12 = F32(arg6);
    store<F32>(frame, 20, value12);
    store<F32>(frame, 16, value12);
    value12 = F32(arg3);
    store<F32>(frame, 4, value12);
    store<F32>(frame, 12, (value12 + F32(arg5)));
    value12 = F32(arg2);
    store<F32>(frame, 0, value12);
    store<F32>(frame, 8, (value12 + F32(arg4)));
    value10 = frame + 56u;
    recordwriters1644(value10, frame, (frame + 16u));
    arg1 = recordwriters1856(arg1, value10, 0u, 6u);
    if (load<U8>(arg1, 416)) {
        value10 = load<U32>(arg1, 408);
        if (!value10) goto done3;
        value11 = load<U32>(value10, 0);
        store<U32>(value10, 0, (value11 - 1u));
        if (value11 != 1u) goto done3;
        indirect371((value10 + 4u));
        freeblock(value10);
    done3:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value10 = load<U32>(arg1, 420);
        if (value10 != 4294967295u) {
            releasepathid(value10);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(frame, 112);
}

// 原函式 1010
void owners1010(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 copydest;
    U32 copydest3;
    U32 value8 = 0, word0;
    U32 copydest2;
    frame = clientmem::pushframe(16);
    if (load<U32>(arg2, 304)) goto done2;
    if (!load<U8>(4649480u, 0)) {
        store<U16>(4649456u, 0, 0u);
        store<U32>(4649452u, 0, 4294967295u);
        store<U16>(4649440u, 0, 0u);
        store<U64>(4649312u, 0, 274877906944ull);
        store<U64>(4649444u, 0, 4ull);
        store<U8>(4649458u, 0, 0u);
        store<U32>(4649428u, 0, 4649364u);
        store<U32>(4649352u, 0, 4649320u);
        store<U64>(4649432u, 0, 137438953472ull);
        store<U64>(4649356u, 0, 274877906944ull);
        store<U32>(4649308u, 0, 4649052u);
        store<U8>(4649476u, 0, 0u);
        store<U8>(4649472u, 0, 0u);
        store<U8>(4649468u, 0, 0u);
        store<U8>(4649460u, 0, 0u);
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 0, 0ull);
        word0 = recordwriters519(4649052u, frame, 0u, 0u);
        if (load<U8>(4649468u, 0)) {
            owners555(4649460u);
            store<U8>(4649468u, 0, 0u);
        }
        if (load<U8>(4649476u, 0)) {
            arg2 = load<U32>(4649472u, 0);
            if (arg2 != 4294967295u) {
                releasepathid(arg2);
                store<U32>(4649472u, 0, 4294967295u);
            }
            store<U8>(4649476u, 0, 0u);
        }
        store<U8>(4649480u, 0, 1u);
    }
    arg2 = 4649052u;
    if (load<U32>(4649356u, 0)) goto done2;
repeat7:;
    goto repeat7;
done2:;
    arg2 = owners382(arg2);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        value7 = load<U32>(arg2, 0);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        value8 = load<U32>(arg1, 228);
        arg1 = clientstate::commandcapacity::get();
        word0 = arg1;
        value2 = clientstate::commandbytes::get();
        value3 = value2 + 1u;
        if (word0 >= value3) {
            arg1 = clientstate::commanddata::get();
            goto done10;
        }
        arg1 = arg1 ? (arg1 << 1) : 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value3);
        value4 = clientstate::commanddata::get();
        arg1 = allocblock(arg2);
        copydest = copymemory(arg1, value4, value2);
        freeblock(value4);
        clientstate::commanddata::set(copydest);
        clientstate::commandcapacity::set(arg2);
    done10:;
        store<U8>((arg1 + value2), 0u, 13u);
        clientstate::commandbytes::set(value3);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        arg1 = clientstate::commandcapacity::get();
        word0 = arg1;
        value4 = value2 + 5u;
        if (word0 >= value4) {
            arg1 = clientstate::commanddata::get();
            goto done14;
        }
        arg1 = arg1 ? (arg1 << 1) : 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value4);
        value5 = clientstate::commanddata::get();
        arg1 = allocblock(arg2);
        copydest2 = copymemory(arg1, value5, value3);
        freeblock(value5);
        clientstate::commanddata::set(copydest2);
        clientstate::commandcapacity::set(arg2);
    done14:;
        store<U32>((arg1 + value3), 0u, value8);
        clientstate::commandbytes::set(value4);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        arg1 = clientstate::commandcapacity::get();
        word0 = arg1;
        value2 = value2 + 9u;
        if (word0 >= value2) {
            arg1 = clientstate::commanddata::get();
            goto done18;
        }
        arg1 = arg1 ? (arg1 << 1) : 64u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value2);
        value3 = clientstate::commanddata::get();
        arg1 = allocblock(arg2);
        copydest3 = copymemory(arg1, value3, value4);
        freeblock(value3);
        clientstate::commanddata::set(copydest3);
        clientstate::commandcapacity::set(arg2);
    done18:;
        store<U32>((arg1 + value4), 0u, value7);
        clientstate::commandbytes::set(value2);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1013
void owners1013(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U32 copydest;
    U32 copydest2;
    value7 = load<U32>(arg1, 24);
    if (value7 != 4294967295u) {
        value6 = load<U32>(arg2, 32) + (value7 * 12u);
        value4 = load<U32>(value6, 0);
        if (!value4) goto done3;
        value5 = load<U32>(value6, 8);
        value3 = value5;
        word0 = value3;
        value8 = value4 & 7u;
        if (value8) {
            value3 = value5;
            do {
                store<U32>(load<U32>(value3, 0), 24u, 4294967295u);
                value3 = value3 + 4u;
                ++value2;
                word0 = value2;
            } while (word0 != value8);
        }
        if (((value4 - 1u) & 1073741823u) <= 6u) goto done3;
        value2 = value5 + (value4 << 2);
        do {
            store<U32>(load<U32>(value3, 0), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 4), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 8), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 12), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 16), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 20), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 24), 24u, 4294967295u);
            store<U32>(load<U32>(value3, 28), 24u, 4294967295u);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value2);
    done3:;
        store<U32>(value6, 0, 0u);
        value2 = load<U32>(arg2, 40);
        word0 = value2;
        value5 = load<U32>(arg2, 36);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value2 = load<U32>(arg2, 44);
            goto done7;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value4);
        value6 = load<U32>(arg2, 44);
        value2 = allocblock((value3 << 2));
        copydest = copymemory(value2, value6, (value5 << 2));
        freeblock(value6);
        store<U32>(arg2, 44, copydest);
        store<U32>(arg2, 40, value3);
    done7:;
        store<U32>((value2 + (value5 << 2)), 0u, value7);
        store<U32>(arg2, 36, value4);
        store<U32>(arg1, 24, 4294967295u);
    }
    value2 = load<U32>(arg1, 16);
    word0 = value2;
    if (word0 != 4294967295u) {
        owners1013((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
        word0 = load<U32>(arg2, 8);
        owners1013(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
        word0 = load<U32>(arg2, 8);
        owners1013(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
        word0 = load<U32>(arg2, 8);
        owners1013(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
        value6 = load<U32>(arg1, 16);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        value5 = load<U32>(arg2, 12);
        value4 = value5 + 1u;
        if (word0 >= value4) {
            value2 = load<U32>(arg2, 20);
            goto done11;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value4);
        value7 = load<U32>(arg2, 20);
        value2 = allocblock((value3 << 2));
        copydest2 = copymemory(value2, value7, (value5 << 2));
        freeblock(value7);
        store<U32>(arg2, 20, copydest2);
        store<U32>(arg2, 16, value3);
    done11:;
        store<U32>((value2 + (value5 << 2)), 0u, value6);
        store<U32>(arg2, 12, value4);
        store<U32>(arg1, 16, 4294967295u);
    }
}

// 原函式 1026
void owners1026(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, word0, word1;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, real0, real1;
    F32 real2, real3;
    F64 value21 = 0, decimal2;
    U64 value22 = 0, value23 = 0;
    frame = clientmem::pushframe(96);
    value3 = load<U32>(arg2, 0);
    word0 = value3;
    if (!word0) {
        goto done2;
    }
    value9 = frame + 72u;
repeat4:;
    value7 = load<U32>(value3, 0);
    word0 = load<U32>(value7, 52);
    value7 = word0 + load<U32>(value7, 56);
    if (!load<U8>(6563216u, 0)) {
        store<U8>(value9, 0, 0u);
        store<U64>(frame, 40, (load<U64>((frame + 64u), 0u)));
        store<U32>(frame, 48, load<U32>(value9, 0));
        store<U8>(frame, 56, 0u);
        store<U64>(frame, 32, load<U64>(frame, 56));
        value14 = value14 & 4294967040u;
        owners541((frame + 88u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 32u), value14, 0u);
        store<U8>(6563216u, 0, 1u);
        store<U32>(6563212u, 0, load<U32>(frame, 88));
    }
    if (value7 == load<U32>(value3, 8)) {
        value4 = 0u;
        goto done2;
    }
    value2 = load<U32>(arg2, 0);
    value3 = load<U32>(value2, 28);
    value7 = U32(load<U8>(value2, 24));
    value4 = load<U32>(value2, 32);
    if (value4) {
        freeblock(value4);
    }
    store<U64>(value2, 32, 0ull);
    store<U32>(value2, 28, value3);
    store<U32>(value2, 40, 0u);
    value3 = load<U32>(value2, 44);
    value4 = load<U32>(value2, 48);
    if (value4) {
        freeblock(value4);
    }
    store<U64>(value2, 48, 0ull);
    store<U32>(value2, 44, value3);
    store<U32>(value2, 56, 0u);
    value3 = load<U32>(value2, 0);
    word0 = load<U32>(value3, 52);
    value11 = word0 + load<U32>(value3, 56);
    if (!load<U8>(6563216u, 0)) {
        store<U8>(value9, 0, 0u);
        store<U64>(frame, 16, (load<U64>((frame + 64u), 0u)));
        store<U32>(frame, 24, load<U32>(value9, 0));
        store<U8>(frame, 56, 0u);
        store<U64>(frame, 8, load<U64>(frame, 56));
        value15 = value15 & 4294967040u;
        owners541((frame + 88u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), value15, 0u);
        store<U8>(6563216u, 0, 1u);
        store<U32>(6563212u, 0, load<U32>(frame, 88));
    }
    value12 = value2 + 28u;
    value8 = value2 + 44u;
    value3 = U32(value7 != 0u);
    value4 = load<U32>(value2, 8);
    if (value11 == value4) {
        value6 = 4294967295u;
        value17 = 0.0f;
        goto done12;
    }
    value13 = 0u;
    value17 = 0.0f;
    value6 = 4294967295u;
    value7 = value3;
repeat14:;
    value10 = 1u;
    value3 = 1u;
    switch (U32(load<U8>(value4, 0))) {
        case 0: goto done22;
        case 1: goto done21;
        case 2: goto done20;
        case 3: goto done19;
        case 4: goto done18;
        case 5: goto done15;
        default: goto done11;
    }
done22:;
    if (value13) {
        value3 = value7;
        goto done12;
    }
    value13 = 1u;
    word1 = load<U32>(value2, 56);
    browserhooks506(value8, word1, 1u, load<U32>(value2, 12));
    ++value6;
    value3 = value7;
    goto done15;
done21:;
    real0 = value17;
    real1 = value17;
    value4 = load<U32>(value2, 12);
    value22 = load<U64>((value4 - 8u), 0u);
    real2 = __builtin_bit_cast(F32, U32(value22));
    value23 = load<U64>(value4, 0);
    value18 = real2 - __builtin_bit_cast(F32, U32(value23));
    real3 = __builtin_bit_cast(F32, (U32((value22 >> (32ull & 63)))));
    value19 = real3 - (__builtin_bit_cast(F32, (U32((value23 >> (32ull & 63))))));
    value17 = (value18 * value18) + (value19 * value19);
    value20 = value17 - value17;
    if (value20 == value20) {
        real2 = __builtin_sqrtf(value17);
        goto done24;
    }
    value21 = F64(value18);
    decimal2 = value21 * value21;
    value21 = F64(value19);
    real2 = F32((__builtin_sqrt((decimal2 + (value21 * value21)))));
done24:;
    value17 = real1 + real2;
    if (!U32(real0 < value17)) goto done16;
    value3 = load<U32>(value2, 40);
    word0 = value3;
    if (S32(word0) < S32(load<U32>(value2, 36))) {
        ++value3;
        store<U32>(value2, 40, value3);
        goto done26;
    }
    browserhooks506(value12, value3, 1u, 0u);
    value3 = load<U32>(value2, 40);
done26:;
    value3 = (load<U32>(value2, 32) + (value3 * 12u)) - 12u;
    store<U32>(value3, 8, 1073741823u);
    store<U32>(value3, 4, value6);
    store<F32>(value3, 0, value17);
    browserhooks506(value8, load<U32>(value2, 56), 1u, value4);
    ++value6;
    goto done16;
done20:;
    real0 = value17;
    value3 = load<U32>(value2, 12);
    value17 = recordwriters1404(value2, (value3 - 8u), value17, 0u, 1073741823u, value6, 0u);
    if (!U32(real0 < value17)) goto done17;
    browserhooks506(value8, load<U32>(value2, 56), 2u, value3);
    value6 = value6 + 2u;
    goto done17;
done19:;
    word0 = load<U32>(value2, 16);
    value18 = load<F32>(word0, 0);
    value4 = load<U32>(value2, 12);
    store<U64>(value9, 0, load<U64>(value4, 8));
    store<U64>((frame + 64u), 0u, load<U64>(value4, 0));
    store<U64>(frame, 56, (load<U64>((value4 - 8u), 0u)));
    value19 = value18 - value18;
    store<F32>(frame, 80, (U32(value18 > 0.0f) ? (U32(value19 == value19) ? value18 : 1.0f) : 1.0f));
    value3 = frame + 56u;
    value18 = recordwriters1403(value2, value3, value17, 0u, value3, 1073741823u, value9, value6, 0u);
    if (value17 < value18) {
        value3 = load<U32>(value2, 56);
        word0 = value3;
        if (S32(word0) < S32(load<U32>(value2, 52))) {
            ++value3;
            store<U32>(value2, 56, value3);
            goto done29;
        }
        browserhooks506(value8, value3, 1u, 0u);
        value3 = load<U32>(value2, 56);
    done29:;
        value17 = load<F32>(frame, 80);
        value16 = (load<U32>(value2, 48) + (value3 << 3)) - 8u;
        store<U32>(value16, 4, 0u);
        store<F32>(value16, 0, value17);
        browserhooks506(value8, value3, 2u, value4);
        value6 = value6 + 3u;
    }
    value3 = value7;
    value17 = value18;
    goto done15;
done18:;
    value3 = load<U32>(value2, 12);
    value18 = recordwriters1402(value2, (value3 - 8u), value17, 0u, 1073741823u, value6, 0u);
    if (value17 < value18) {
        browserhooks506(value8, load<U32>(value2, 56), 3u, value3);
        value6 = value6 + 3u;
    }
    value3 = value7;
    value17 = value18;
    goto done15;
done17:;
    value3 = value7;
    goto done15;
done16:;
    value3 = value7;
done15:;
    value7 = load<U32>(value2, 8);
    value4 = value7 + 1u;
    store<U32>(value2, 8, value4);
    switch (U32(load<U8>(value7, 0))) {
        case 0: goto done34;
        case 1: goto done34;
        case 2: goto done35;
        case 3: goto done33;
        case 4: goto done37;
        case 5: goto done36;
        default: goto done11;
    }
done37:;
    value10 = 3u;
    goto done34;
done36:;
    value10 = 0u;
    goto done34;
done35:;
    value10 = 2u;
done34:;
    store<U32>(value2, 12, (load<U32>(value2, 12) + (value10 << 3)));
    goto done32;
done33:;
    store<U32>(value2, 12, (load<U32>(value2, 12) + 16u));
    store<U32>(value2, 16, (load<U32>(value2, 16) + 4u));
done32:;
    value7 = value3;
    if (value4 != value11) goto repeat14;
done12:;
    value18 = value17 - value17;
    if (value18 != value18) goto done10;
    value7 = load<U32>(value2, 40);
    if (!value7) goto done10;
    value3 = value3 & 1u;
    word0 = value3;
    if (!word0) {
        value18 = value17;
        goto done38;
    }
    arg2 = load<U32>(value2, 56);
    if (S32(arg2) <= 0) goto done11;
    if (S32(value6) < 0) goto done11;
    if (S32(arg2) <= S32(value6)) goto done11;
    real0 = value17;
    real1 = value17;
    arg2 = load<U32>(value2, 48);
    value23 = load<U64>((arg2 + (value6 << 3)), 0u);
    real2 = __builtin_bit_cast(F32, U32(value23));
    value22 = load<U64>(arg2, 0);
    value18 = real2 - __builtin_bit_cast(F32, U32(value22));
    real3 = __builtin_bit_cast(F32, (U32((value23 >> (32ull & 63)))));
    value19 = real3 - (__builtin_bit_cast(F32, (U32((value22 >> (32ull & 63))))));
    value17 = (value18 * value18) + (value19 * value19);
    value20 = value17 - value17;
    if (value20 == value20) {
        real2 = __builtin_sqrtf(value17);
        goto done40;
    }
    value21 = F64(value18);
    decimal2 = value21 * value21;
    value21 = F64(value19);
    real2 = F32((__builtin_sqrt((decimal2 + (value21 * value21)))));
done40:;
    value18 = real1 + real2;
    if (!U32(real0 < value18)) goto done38;
    if (S32(load<U32>(value2, 36)) > S32(value7)) {
        value4 = value7 + 1u;
        store<U32>(value2, 40, value4);
        goto done42;
    }
    browserhooks506(value12, value7, 1u, 0u);
    value4 = load<U32>(value2, 40);
done42:;
    arg2 = (load<U32>(value2, 32) + (value4 * 12u)) - 12u;
    store<U32>(arg2, 8, 1073741823u);
    store<U32>(arg2, 4, value6);
    store<F32>(arg2, 0, value18);
    arg2 = load<U32>(value2, 56);
    if (S32(arg2) < S32(load<U32>(value2, 52))) {
        value4 = arg2 + 1u;
        store<U32>(value2, 56, value4);
        goto done44;
    }
    browserhooks506(value8, arg2, 1u, 0u);
    value4 = load<U32>(value2, 56);
done44:;
    store<U64>(((load<U32>(value2, 48) + (value4 << 3)) - 8u), 0u, value22);
done38:;
    value4 = newblock(48u);
    store<U32>(value4, 0, 4559760u);
    store<U32>(value4, 4, 1u);
    store<U32>(value4, 8, load<U32>(value2, 28));
    arg2 = load<U32>(value2, 32);
    store<U32>(value2, 32, 0u);
    store<U32>(value4, 12, arg2);
    store<U32>(value4, 16, load<U32>(value2, 36));
    store<U32>(value4, 20, load<U32>(value2, 40));
    store<U32>(value4, 24, load<U32>(value2, 44));
    arg2 = load<U32>(value2, 48);
    store<U32>(value2, 48, 0u);
    store<U32>(value4, 28, arg2);
    store<U32>(value4, 32, load<U32>(value2, 52));
    arg2 = load<U32>(value2, 56);
    store<U8>(value4, 44, value3);
    store<F32>(value4, 40, value18);
    store<U32>(value4, 36, arg2);
    goto done2;
done11:;
    __builtin_trap();
done10:;
    value3 = load<U32>(arg2, 0);
    goto repeat4;
done2:;
    store<U32>(arg1, 0, value4);
    clientmem::popframe(frame, 96);
}

// 原函式 1032
void owners1032(U32 input) {
    U32 word0;
    textview{input, 1196}.release();
    textview{input, 1144}.release();
    textview{input, 1096}.release();
    textview{input, 1048}.release();
    textview{input, 1000}.release();
    textview{input, 740}.release();
    word0 = owners370((input + 88u));
    textview{input, 20}.release();
}

// 原函式 1044
void owners1044(U32 input) {
    U32 word0;
    if (S32(load<S8>(input, 2171)) < 0) {
        freeblock((load<U32>((input + 2160u), 0u)));
    }
    word0 = owners370((input + 1480u));
    textview{input, 928}.release();
    word0 = owners370((input + 264u));
    textview{input, 208}.release();
    textview{input, 160}.release();
    textview{input, 84}.release();
    textview{input, 36}.release();
}

// 原函式 1045
void owners1045(U32 input) {
    U32 word0;
    textview{input, 692}.release();
    word0 = owners370((input + 16u));
}

// 原函式 1046
void owners1046(U32 arg1, U32 arg2) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    frame = clientmem::pushframe(1664);
    store<U32>(frame, 0, load<U32>(arg2, 0));
    value4 = recordwriters367((frame + 8u), (arg2 + 8u));
    store<U32>(value4, 0, 4428252u);
    store<U16>(frame, 636, U32(load<U16>(arg2, 636)));
    store<U64>(frame, 656, load<U64>(arg2, 656));
    store<U64>(frame, 648, load<U64>(arg2, 648));
    store<U64>(frame, 640, load<U64>(arg2, 640));
    store<U8>(frame, 680, U32(load<U8>(arg2, 680)));
    store<U64>(frame, 672, load<U64>(arg2, 672));
    store<U64>(frame, 664, load<U64>(arg2, 664));
    store<U32>(frame, 692, load<U32>(arg2, 692));
    store<U64>(frame, 684, load<U64>(arg2, 684));
    store<U64>(arg2, 684, 0ull);
    store<U32>(arg2, 692, 0u);
    store<U64>(frame, 704, load<U64>(arg2, 704));
    store<U64>(frame, 696, load<U64>(arg2, 696));
    store<U32>(frame, 716, load<U32>(arg2, 716));
    const U32 copydest = copymemory((frame + 720u), (arg2 + 720u), 108u);
    store<U32>(frame, 832, load<U32>(frame, 0));
    arg2 = recordwriters367((frame + 840u), value4);
    store<U32>(arg2, 0, 4428252u);
    value6 = frame + 1468u;
    store<U16>(value6, 0, U32(load<U16>(frame, 636)));
    value7 = frame + 1480u;
    store<U64>(value7, 0, load<U64>(frame, 648));
    value8 = frame + 1488u;
    store<U64>(value8, 0, load<U64>(frame, 656));
    value9 = frame + 1504u;
    store<U64>(value9, 0, load<U64>(frame, 672));
    value10 = frame + 1512u;
    store<U8>(value10, 0, U32(load<U8>(frame, 680)));
    value5 = frame + 1524u;
    store<U32>(value5, 0, load<U32>(frame, 692));
    store<U32>(frame, 692, 0u);
    store<U64>(frame, 1472, load<U64>(frame, 640));
    store<U64>(frame, 1496, load<U64>(frame, 664));
    store<U64>(frame, 1516, load<U64>(frame, 684));
    store<U64>(frame, 684, 0ull);
    value11 = frame + 1536u;
    store<U64>(value11, 0, load<U64>(frame, 704));
    store<U64>(frame, 1528, load<U64>(frame, 696));
    store<U32>(frame, 1548, load<U32>(frame, 716));
    const U32 copydest2 = copymemory((frame + 1552u), copydest, 108u);
    store<U32>(arg1, 8, load<U32>(frame, 832));
    store<U32>((recordwriters367((arg1 + 16u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(value6, 0)));
    store<U64>(arg1, 664, load<U64>(value8, 0));
    store<U64>(arg1, 656, load<U64>(value7, 0));
    store<U64>(arg1, 648, load<U64>(frame, 1472));
    store<U8>(arg1, 688, U32(load<U8>(value10, 0)));
    store<U64>(arg1, 680, load<U64>(value9, 0));
    store<U64>(arg1, 672, load<U64>(frame, 1496));
    store<U32>(arg1, 700, load<U32>(value5, 0));
    store<U64>(arg1, 692, load<U64>(frame, 1516));
    store<U32>(value5, 0, 0u);
    store<U64>(frame, 1516, 0ull);
    store<U64>(arg1, 704, load<U64>(frame, 1528));
    store<U64>(arg1, 712, load<U64>(value11, 0));
    store<U32>(arg1, 724, load<U32>(frame, 1548));
    word0 = copymemory((arg1 + 728u), copydest2, 108u);
    word0 = owners370(arg2);
    textview{frame, 684}.release();
    word0 = owners370(value4);
    clientmem::popframe(frame, 1664);
}

// 原函式 1058
void owners1058(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0;
    U64 value12 = 0;
    frame = clientmem::pushframe(1296);
    store<U8>((frame + 1270u), 0u, 0u);
    value9 = frame + 1240u;
    store<U32>(value9, 0, (frame + 1176u));
    value10 = frame + 1164u;
    store<U32>(value10, 0, (frame + 1132u));
    store<U64>((frame + 1244u), 0u, 137438953472ull);
    store<U64>((frame + 1168u), 0u, 274877906944ull);
    store<U8>((frame + 1288u), 0u, 0u);
    store<U8>((frame + 1280u), 0u, 0u);
    store<U16>(frame, 1268, 0u);
    store<U32>(frame, 1264, 4294967295u);
    store<U16>(frame, 1252, 0u);
    store<U64>(frame, 1124, 274877906944ull);
    store<U8>(frame, 1284, 0u);
    store<U8>(frame, 1272, 0u);
    store<U64>(frame, 1256, 4ull);
    value6 = frame + 864u;
    store<U32>(frame, 1120, value6);
    owners677(value6, F64(arg3), F64(arg4), F64(arg5), 0.0, 6.283185307179586);
    value7 = frame + 432u;
    owners1595(value7, arg2, value6);
    value6 = owners516(value6, value7);
    if (!load<U8>(frame, 856)) goto done2;
    arg2 = load<U32>(frame, 852);
    if (arg2 == 4294967295u) goto done2;
    releasepathid(arg2);
    store<U32>(frame, 852, 4294967295u);
done2:;
    if (!load<U8>(frame, 848)) goto done3;
    arg2 = load<U32>(frame, 840);
    if (!arg2) goto done3;
    value7 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value7 - 1u));
    if (value7 != 1u) goto done3;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done3:;
    if (!(U32(load<U8>(frame, 816)) & 1u)) goto done4;
    arg2 = load<U32>(frame, 808);
    if (!arg2) goto done4;
    freeblock(arg2);
done4:;
    if (!(U32(load<U8>(frame, 740)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 732);
    if (!arg2) goto done5;
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>(frame, 696)) & 1u)) goto done6;
    arg2 = load<U32>(frame, 688);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    value7 = frame + 1252u;
    value8 = frame + 1120u;
    if (load<U8>(frame, 1280)) {
        arg2 = load<U32>(frame, 1272);
        goto done7;
    }
    owners471((frame + 432u), value6, 0u);
    if (!load<U8>(frame, 1280)) goto done9;
    arg2 = load<U32>(frame, 1272);
    if (!arg2) goto done9;
    value11 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value11 - 1u));
    if (value11 != 1u) goto done9;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done9:;
    arg2 = load<U32>(frame, 432);
    store<U32>(frame, 1272, arg2);
    store<U32>(frame, 432, 0u);
    store<U16>(value6, 412, U32(load<U16>(frame, 436)));
    store<U8>(frame, 1280, 1u);
done7:;
    arg3 = load<F32>(arg2, 68);
    arg4 = load<F32>(arg2, 60);
    store<U64>(frame, 260, 274877906944ull);
    store<U32>(frame, 256, frame);
    arg2 = browserhooks502((frame + 256u), value8);
    store<U64>(frame, 304, 274877906944ull);
    value8 = frame + 300u;
    store<U32>(value8, 0, (frame + 268u));
    value10 = browserhooks501(value8, value10);
    store<U64>(frame, 380, 137438953472ull);
    value8 = frame + 376u;
    store<U32>(value8, 0, (frame + 312u));
    value9 = browserhooks500(value8, value9);
    store<U32>(frame, 403, load<U32>(value7, 15));
    store<U64>(frame, 396, load<U64>(value7, 8));
    value12 = load<U64>(value7, 0);
    store<U8>(frame, 416, 0u);
    store<U64>(frame, 388, value12);
    store<U8>(frame, 408, 0u);
    if (load<U8>(frame, 1280)) {
        store<U32>(frame, 408, load<U32>(frame, 1272));
        store<U32>(frame, 1272, 0u);
        store<U16>(frame, 412, U32(load<U16>(value6, 412)));
        store<U8>(frame, 416, 1u);
    }
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 420, 0u);
    if (load<U8>(frame, 1288)) {
        store<U32>(frame, 420, load<U32>(frame, 1284));
        store<U32>(frame, 1284, 4294967295u);
        store<U8>(frame, 424, 1u);
    }
    store<F32>(arg1, 0, ((arg3 - arg4) / (arg5 + arg5)));
    store<U64>(arg1, 264, 274877906944ull);
    value6 = arg1 + 260u;
    store<U32>(value6, 0, (arg1 + 4u));
    word0 = browserhooks502(value6, arg2);
    store<U64>(arg1, 308, 274877906944ull);
    value6 = arg1 + 304u;
    store<U32>(value6, 0, (arg1 + 272u));
    word0 = browserhooks501(value6, value10);
    store<U64>(arg1, 384, 137438953472ull);
    value6 = arg1 + 380u;
    store<U32>(value6, 0, (arg1 + 316u));
    word0 = browserhooks500(value6, value9);
    store<U32>(arg1, 407, load<U32>(frame, 403));
    store<U64>(arg1, 400, load<U64>(frame, 396));
    store<U64>(arg1, 392, load<U64>(frame, 388));
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 412, 0u);
    value6 = load<U8>(frame, 416);
    if (value6) {
        value7 = load<U32>(frame, 408);
        store<U32>(frame, 408, 0u);
        store<U32>(arg1, 412, value7);
        value7 = U32(load<U16>(frame, 412));
        store<U8>(arg1, 420, 1u);
        store<U16>(arg1, 416, value7);
    }
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 424, 0u);
    if (load<U8>(frame, 424)) {
        store<U32>(arg1, 424, load<U32>(frame, 420));
        store<U32>(frame, 420, 4294967295u);
        store<U8>(arg1, 428, 1u);
    }
    if (!value6) goto done14;
    arg1 = load<U32>(frame, 408);
    if (!arg1) goto done14;
    value6 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (value6 - 1u));
    if (value6 != 1u) goto done14;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done14:;
    if (!(U32(load<U8>(frame, 384)) & 1u)) goto done15;
    arg1 = load<U32>(value9, 0);
    if (!arg1) goto done15;
    freeblock(arg1);
done15:;
    if (!(U32(load<U8>(frame, 308)) & 1u)) goto done16;
    arg1 = load<U32>(value10, 0);
    if (!arg1) goto done16;
    freeblock(arg1);
done16:;
    if (!(U32(load<U8>(frame, 264)) & 1u)) goto done17;
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done17;
    freeblock(arg1);
done17:;
    if (!load<U8>(frame, 1288)) goto done18;
    arg1 = load<U32>(frame, 1284);
    if (arg1 == 4294967295u) goto done18;
    releasepathid(arg1);
    store<U32>(frame, 1284, 4294967295u);
done18:;
    if (!load<U8>(frame, 1280)) goto done19;
    arg1 = load<U32>(frame, 1272);
    if (!arg1) goto done19;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done19;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done19:;
    if (!(U32(load<U8>(frame, 1248)) & 1u)) goto done20;
    arg1 = load<U32>(frame, 1240);
    if (!arg1) goto done20;
    freeblock(arg1);
done20:;
    if (!(U32(load<U8>(frame, 1172)) & 1u)) goto done21;
    arg1 = load<U32>(frame, 1164);
    if (!arg1) goto done21;
    freeblock(arg1);
done21:;
    if (!(U32(load<U8>(frame, 1128)) & 1u)) goto done22;
    arg1 = load<U32>(frame, 1120);
    if (!arg1) goto done22;
    freeblock(arg1);
done22:;
    clientmem::popframe(frame, 1296);
}

// 原函式 1060
U32 owners1060(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value5 = 0, word0;
    store<U64>(arg1, 4, 0ull);
    value3 = 8u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (!value2);
    const U32 allocatedblock = allocblock((value2 << 3));
    store<U32>(arg1, 8, allocatedblock);
    store<U32>(arg1, 4, value2);
    store<U32>(arg1, 0, 1u);
    value2 = 0u;
    do {
        value3 = value2 << 3;
        store<U64>((allocatedblock + value3), 0u, (load<U64>((arg2 + value3), 0u)));
        ++value2;
        ++value5;
        word0 = value5;
    } while (word0 != 1u);
    return arg1;
}

// 原函式 1065
U32 owners1065(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value3 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 58)) & 4u) {
        input = load<U32>(value3, 0);
        value15 = (U64(((input & 32767u) ^ (input >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        value2 = U32(value15) >> 7;
        value7 = load<U32>(value1, 500);
        value3 = load<U32>(value1, 508);
        value6 = load<U32>(value1, 496);
        value1 = 0u;
    repeat4:;
        value4 = value2 & value3;
        value15 = (load<U64>((value6 + value4), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value8 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value4) & value3) << 3);
                if (load<U32>(value8, 0) == input) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value1 = value1 + 8u;
        value2 = value1 + value4;
        goto repeat4;
    done5:;
        value2 = load<U32>(value8, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 496u), value3);
    value11 = load<U32>(frame, 4);
    value5 = load<U32>(input, 0);
    value4 = load<U32>(value5, 480);
    if (value4) {
        value1 = 1u;
        value6 = load<U32>(value5, 488);
        value2 = load<U32>(value6, 0);
        if (S32(value4) <= 1) {
            store<U32>(value5, 480, (value4 - 1u));
            goto done8;
        }
        value3 = (value6 + (value4 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value2);
        word0 = value5;
        value8 = value4 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value9 = load<U32>(value6, 8);
            value7 = value1 < value9;
            value3 = value7 ? (value6 + 8u) : value3;
            value1 = value7 ? value9 : value1;
            word1 = value7 ? 2u : 1u;
        done12:;
            value5 = word1;
            value9 = load<U32>(value6, 0);
            word1 = value9;
            if (word1 <= value1) {
                value12 = (value4 - 3u) >> 1;
                value4 = value6;
                do {
                    value7 = value3;
                    store<U32>(value4, 0, value1);
                    if (S32(value5) > S32(value12)) goto done15;
                    value4 = value5 << 1;
                    value5 = value4 | 1u;
                    value3 = value6 + (value5 << 2);
                    value1 = load<U32>(value3, 0);
                    value13 = value4 + 2u;
                    word2 = value13;
                    if (S32(value8) > S32(word2)) {
                        value14 = load<U32>(value3, 4);
                        value4 = value1 < value14;
                        value3 = value4 ? (value3 + 4u) : value3;
                        value5 = value4 ? value13 : value5;
                        value1 = value4 ? value14 : value1;
                    }
                    value4 = value7;
                } while (value1 >= value9);
            done15:;
                store<U32>(value7, 0, value9);
            }
            word1 = value8;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 480, word1);
        goto done8;
    }
    value1 = load<U32>(value5, 464);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 476);
        word0 = (word0 + (load<U32>(value5, 468) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value5, 464, (value1 + 1u));
        value2 = value3 + (value1 * 300u);
        goto done8;
    }
    value2 = allocblock(38400u);
    value1 = load<U32>(value5, 472);
    word0 = value1;
    value4 = load<U32>(value5, 468);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value5, 476);
        goto done18;
    }
    value3 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value5, 476);
    value3 = allocblock((value1 << 2));
    copydest = copymemory(value3, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value5, 476, copydest);
    store<U32>(value5, 472, value1);
done18:;
    store<U32>((value3 + (value4 << 2)), 0u, value2);
    store<U32>(value5, 464, 1u);
    store<U32>(value5, 468, value7);
done8:;
    store<U32>(value11, 4, value2);
    store<U32>(value2, 8, 0u);
    store<U32>(value2, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U64>(value2, 28, 0ull);
    store<U16>(value2, 24, 65535u);
    value3 = value2 + 12u;
    store<U32>(value2, 20, value3);
    store<U32>(value2, 16, value3);
    store<U32>(value2, 12, 0u);
    store<U32>(value2, 8, value1);
    store<U64>(value2, 33, 0ull);
    value1 = allocblock(56u);
    store<U32>(value2, 104, 0u);
    store<U64>(value2, 96, 0ull);
    store<U64>(value2, 88, 0ull);
    store<U64>(value2, 80, 0ull);
    store<U64>(value2, 72, 0ull);
    store<U64>(value2, 44, 0ull);
    store<U64>(value2, 49, 0ull);
    store<U32>(value2, 68, value1);
    store<U64>(value2, 60, 8589934593ull);
    store<U64>(value1, 8, 9205357640488583168ull);
    store<U64>(value1, 0, 9205357640488583168ull);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    value1 = allocblock(56u);
    store<U32>(value2, 152, 0u);
    store<U64>(value2, 144, 0ull);
    store<U64>(value2, 136, 0ull);
    store<U64>(value2, 128, 0ull);
    store<U64>(value2, 120, 0ull);
    store<U32>(value2, 116, value1);
    store<U64>(value2, 108, 8589934593ull);
    store<U64>(value1, 8, 9205357640488583168ull);
    store<U64>(value1, 0, 9205357640488583168ull);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    value1 = allocblock(56u);
    store<U32>(value2, 200, 0u);
    store<U64>(value2, 192, 0ull);
    store<U64>(value2, 184, 0ull);
    store<U64>(value2, 176, 0ull);
    store<U64>(value2, 168, 0ull);
    store<U32>(value2, 164, value1);
    store<U64>(value2, 156, 8589934593ull);
    store<U64>(value1, 8, 9205357640488583168ull);
    store<U64>(value1, 0, 9205357640488583168ull);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    value1 = allocblock(56u);
    store<U32>(value2, 248, 0u);
    store<U64>(value2, 240, 0ull);
    store<U64>(value2, 232, 0ull);
    store<U64>(value2, 224, 0ull);
    store<U64>(value2, 216, 0ull);
    store<U32>(value2, 212, value1);
    store<U64>(value2, 204, 8589934593ull);
    store<U64>(value1, 8, 9205357640488583168ull);
    store<U64>(value1, 0, 9205357640488583168ull);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    value1 = allocblock(56u);
    store<U32>(value2, 296, 0u);
    store<U64>(value2, 288, 0ull);
    store<U64>(value2, 280, 0ull);
    store<U64>(value2, 272, 0ull);
    store<U64>(value2, 264, 0ull);
    store<U32>(value2, 260, value1);
    store<U64>(value2, 252, 8589934593ull);
    store<U64>(value1, 8, 9205357640488583168ull);
    store<U64>(value1, 0, 9205357640488583168ull);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 4u));
    value3 = load<U32>(input, 0);
    value4 = load<U32>(value3, 520);
    store<U16>(value2, 4, value4);
    input = load<U32>(value3, 524);
    word0 = input;
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value1 = load<U32>(value3, 528);
        goto done21;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value6 = load<U32>(value3, 528);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value3, 528, copydest2);
    store<U32>(value3, 524, input);
done21:;
    store<U32>((value1 + (value4 << 2)), 0u, value2);
    store<U32>(value3, 520, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 1066
U32 owners1066(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value5 = load<U32>(input, 88);
    if (value5) {
        word0 = value5;
        goto done2;
    }
    value4 = load<U32>(input, 0);
    value2 = load<U32>(value4, 356);
    if (value2) {
        value1 = 1u;
        value6 = load<U32>(value4, 364);
        value5 = load<U32>(value6, 0);
        if (S32(value2) <= 1) {
            store<U32>(value4, 356, (value2 - 1u));
            goto done3;
        }
        value3 = (value6 + (value2 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value5);
        word0 = value4;
        value8 = value2 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value3 = value7 ? (value6 + 8u) : value3;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value2 - 3u) >> 1;
                value2 = value6;
                do {
                    value7 = value3;
                    store<U32>(value2, 0, value1);
                    if (S32(value9) > S32(value11)) goto done10;
                    value2 = value9 << 1;
                    value9 = value2 | 1u;
                    value3 = value6 + (value9 << 2);
                    value1 = load<U32>(value3, 0);
                    value12 = value2 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value4 = load<U32>(value3, 4);
                        value2 = value1 < value4;
                        value3 = value2 ? (value3 + 4u) : value3;
                        value9 = value2 ? value12 : value9;
                        value1 = value2 ? value4 : value1;
                    }
                    value2 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 356, word1);
        goto done3;
    }
    value1 = load<U32>(value4, 340);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value4, 352);
        word0 = (word0 + (load<U32>(value4, 344) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value4, 340, (value1 + 1u));
        value5 = value3 + (value1 * 40u);
        goto done3;
    }
    value5 = allocblock(5120u);
    value1 = load<U32>(value4, 348);
    word0 = value1;
    value2 = load<U32>(value4, 344);
    value7 = value2 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value4, 352);
        goto done13;
    }
    value3 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value4, 352);
    value3 = allocblock((value1 << 2));
    copydest = copymemory(value3, value6, (value2 << 2));
    freeblock(value6);
    store<U32>(value4, 352, copydest);
    store<U32>(value4, 348, value1);
done13:;
    store<U32>((value3 + (value2 << 2)), 0u, value5);
    store<U32>(value4, 340, 1u);
    store<U32>(value4, 344, value7);
done3:;
    store<U32>(input, 88, value5);
    store<U32>(value5, 8, 0u);
    store<U32>(value5, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U64>(value5, 12, 0ull);
    store<U32>(value5, 8, value1);
    store<U64>(value5, 20, 0ull);
    store<U64>(value5, 28, 0ull);
    store<U8>(value5, 36, 0u);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 128u));
    value5 = load<U32>(input, 88);
    value2 = load<U32>(input, 0);
    value7 = load<U32>(value2, 372);
    store<U16>(value5, 4, value7);
    value1 = load<U32>(value2, 376);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>(value2, 380);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value6);
    value8 = load<U32>(value2, 380);
    value1 = allocblock((value3 << 2));
    value4 = copymemory(value1, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value2, 380, value4);
    store<U32>(value2, 376, value3);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value5);
    store<U32>(value2, 372, value6);
    word0 = load<U32>(input, 88);
done2:;
    return word0;
}

// 原函式 1067
U32 owners1067(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value1 = load<U32>(input, 64);
    if (value1) {
        word0 = value1;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 24);
    if (value3) {
        value2 = 1u;
        value6 = load<U32>(value5, 32);
        value1 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 24, (value3 - 1u));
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
        store<U32>(word0, 24, word1);
        goto done3;
    }
    value2 = load<U32>(value5, 8);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 20);
        word0 = (word0 + (load<U32>(value5, 12) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value5, 8, (value2 + 1u));
        value1 = value4 + (value2 * 344u);
        goto done3;
    }
    value1 = allocblock(44032u);
    value2 = load<U32>(value5, 16);
    word0 = value2;
    value3 = load<U32>(value5, 12);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(value5, 20);
        goto done13;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value7);
    value6 = load<U32>(value5, 20);
    value4 = allocblock((value2 << 2));
    copydest = copymemory(value4, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value5, 20, copydest);
    store<U32>(value5, 16, value2);
done13:;
    store<U32>((value4 + (value3 << 2)), 0u, value1);
    store<U32>(value5, 8, 1u);
    store<U32>(value5, 12, value7);
done3:;
    store<U32>(input, 64, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U64>(value1, 16, 0ull);
    store<U8>(value1, 14, 0u);
    store<U16>(value1, 12, 0u);
    store<U32>(value1, 8, value2);
    store<U64>(value1, 24, 0ull);
    store<U8>(value1, 231, 0u);
    store<U8>(value1, 216, 0u);
    store<U8>(value1, 208, 0u);
    store<U8>(value1, 204, 0u);
    store<U8>(value1, 152, 0u);
    store<U8>(value1, 144, 0u);
    store<U8>(value1, 136, 0u);
    store<U8>(value1, 128, 0u);
    value2 = value1 + 112u;
    store<U32>(value1, 120, value2);
    store<U32>(value1, 116, value2);
    store<U32>(value1, 112, 0u);
    store<U8>(value1, 104, 0u);
    store<U8>(value1, 96, 0u);
    store<U8>(value1, 88, 0u);
    store<U8>(value1, 80, 0u);
    store<U8>(value1, 72, 0u);
    store<U8>((value1 + 64u), 0u, 0u);
    store<U8>(value1, 56, 0u);
    store<U32>(value1, 48, 0u);
    store<U64>(value1, 40, 0ull);
    value2 = value1 + 28u;
    store<U32>(value1, 36, value2);
    store<U32>(value1, 32, value2);
    store<U64>(value1, 160, 0ull);
    store<U8>(value1, 220, 0u);
    store<U64>(value1, 168, 0ull);
    store<U64>(value1, 176, 0ull);
    store<U64>(value1, 184, 0ull);
    store<U64>(value1, 192, 0ull);
    store<U8>(value1, 200, 0u);
    store<U32>(value1, 232, 16777215u);
    store<U16>(value1, 236, 0u);
    store<U64>(value1, 240, 4719772410523796111ull);
    store<U8>(value1, 279, 0u);
    store<U8>(value1, 264, 0u);
    store<U8>(value1, 256, 0u);
    store<U8>(value1, 252, 0u);
    store<U8>(value1, 248, 0u);
    store<U32>(value1, 280, 16777215u);
    store<U16>(value1, 284, 0u);
    store<U64>(value1, 288, 4710765211269055119ull);
    store<U8>(value1, 327, 0u);
    store<U8>(value1, 312, 0u);
    store<U8>(value1, 304, 0u);
    store<U8>(value1, 300, 0u);
    store<U8>(value1, 296, 0u);
    store<U8>(value1, 268, 0u);
    store<U64>(value1, 336, 4710765211269055119ull);
    store<U16>(value1, 332, 0u);
    store<U32>(value1, 328, 16777215u);
    store<U8>(value1, 316, 0u);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 1u));
    value1 = load<U32>(input, 64);
    value3 = load<U32>(input, 0);
    value7 = load<U32>(value3, 40);
    store<U16>(value1, 4, value7);
    value2 = load<U32>(value3, 44);
    word0 = value2;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value2 = load<U32>(value3, 48);
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 16u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value6);
    value8 = load<U32>(value3, 48);
    value2 = allocblock((value4 << 2));
    value5 = copymemory(value2, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value3, 48, value5);
    store<U32>(value3, 44, value4);
done16:;
    store<U32>((value2 + (value7 << 2)), 0u, value1);
    store<U32>(value3, 40, value6);
    word0 = load<U32>(input, 64);
done2:;
    return word0;
}

// 原函式 1069
void owners1069(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value6 = 0, value7 = 0, word0;
    U32 allocatedblock;
    store<U64>(arg1, 4, 0ull);
    if (arg3) {
        value3 = 8u;
        do {
            value4 = value3;
            value3 = value4 << 1;
        } while (arg3 > value4);
        allocatedblock = allocblock((value4 << 3));
        store<U32>(arg1, 8, allocatedblock);
        store<U32>(arg1, 4, value4);
        store<U32>(arg1, 0, arg3);
        value3 = 0u;
        if (arg3 != 1u) {
            value7 = arg3 & 1u;
            value4 = arg3 & 4294967294u;
            do {
                value6 = value3 << 3;
                arg3 = allocatedblock + value6;
                arg1 = arg2 + value6;
                store<U32>(arg3, 0, load<U32>(arg1, 0));
                arg1 = load<U32>(arg1, 4);
                store<U32>(arg3, 4, arg1);
                if (arg1) {
                    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
                }
                arg1 = value6 | 8u;
                arg3 = allocatedblock + arg1;
                arg1 = arg1 + arg2;
                store<U32>(arg3, 0, load<U32>(arg1, 0));
                arg1 = load<U32>(arg1, 4);
                store<U32>(arg3, 4, arg1);
                if (arg1) {
                    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
                }
                value3 = value3 + 2u;
                word0 = value3;
            } while (word0 != value4);
            if (!value7) goto done4;
        }
        arg1 = value3 << 3;
        arg3 = allocatedblock + arg1;
        arg1 = arg1 + arg2;
        store<U32>(arg3, 0, load<U32>(arg1, 0));
        arg1 = load<U32>(arg1, 4);
        store<U32>(arg3, 4, arg1);
        if (!arg1) goto done4;
        store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    done4:;
        return;
    }
    store<U32>(arg1, 0, 0u);
}

// 原函式 1074
void owners1074(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 word0, word1;
    value2 = load<U32>(arg1, 16);
    if (value2 == 4294967295u) goto done2;
    owners1074((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
    word0 = load<U32>(arg2, 8);
    owners1074(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1074(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1074(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg1, 16);
    value4 = value2 + (value3 * 28u);
    if (load<U32>(value4, 16) != 4294967295u) goto done2;
    if (load<U32>(value4, 44) != 4294967295u) goto done2;
    value6 = (value3 * 28u) + value2;
    if (load<U32>(value6, 72) != 4294967295u) goto done2;
    if (load<U32>(value6, 100) != 4294967295u) goto done2;
    value2 = 0u;
    value3 = load<U32>(arg1, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        value5 = load<U32>(word0, 0);
    }
    value3 = load<U32>(value4, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        word0 = load<U32>(word0, 0);
        goto done4;
    }
    word0 = 0u;
done4:;
    value5 = word0 + value5;
    value3 = 0u;
    value4 = load<U32>(value4, 52);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        value2 = load<U32>(word0, 0);
    }
    value4 = load<U32>(value6, 80);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        word0 = load<U32>(word0, 0);
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0 + (value2 + value5);
    value2 = load<U32>(value6, 108);
    if (value2 == 4294967295u) {
        word0 = 0u;
        goto done7;
    }
    word0 = load<U32>(arg2, 32) + (value2 * 12u);
    word0 = load<U32>(word0, 0);
done7:;
    if (S32((word0 + value3)) > 4) goto done2;
    do {
        word0 = load<U32>(arg2, 8);
        value10 = word0 + ((load<U32>(arg1, 16) + value9) * 28u);
        value5 = load<U32>(value10, 24);
        if (value5 != 4294967295u) {
            value3 = load<U32>(arg1, 24);
            if (value3 == 4294967295u) {
                value3 = owners615(arg2);
                store<U32>(arg1, 24, value3);
                value5 = load<U32>(value10, 24);
            }
            value2 = load<U32>(arg2, 32);
            value8 = value2 + (value5 * 12u);
            value4 = load<U32>(value8, 0);
            if (value4) {
                value5 = load<U32>(value8, 8);
                value12 = value5 + (value4 << 2);
                value7 = value2 + (value3 * 12u);
                value3 = load<U32>(value7, 4);
                value4 = load<U32>(value7, 0);
                do {
                    value2 = load<U32>(value5, 0);
                    word1 = arg1 - load<U32>(arg2, 8);
                    store<U32>(value2, 84, sdiv<S32>(word1, 28u));
                    value6 = value4 + 1u;
                    if (value6 <= value3) {
                        value11 = load<U32>(value7, 8);
                        goto done13;
                    }
                    value2 = value3 ? (value3 << 1) : 16u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value6);
                    value2 = load<U32>(value7, 8);
                    value11 = allocblock((value3 << 2));
                    copydest = copymemory(value11, value2, (value4 << 2));
                    freeblock(value2);
                    store<U32>(value7, 4, value3);
                    store<U32>(value7, 8, copydest);
                    value2 = load<U32>(value5, 0);
                done13:;
                    store<U32>((value11 + (value4 << 2)), 0u, value2);
                    store<U32>(value7, 0, value6);
                    value4 = value6;
                    value5 = value5 + 4u;
                    word0 = value5;
                } while (word0 != value12);
                value5 = load<U32>(value10, 24);
            }
            store<U32>(value8, 0, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value4 = load<U32>(arg2, 36);
            value6 = value4 + 1u;
            if (word0 >= value6) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value6);
            value7 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value7, (value4 << 2));
            freeblock(value7);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value4 << 2)), 0u, value5);
            store<U32>(arg2, 36, value6);
            store<U32>(value10, 24, 4294967295u);
        }
        ++value9;
        word0 = value9;
    } while (word0 != 4u);
    owners2377(arg1, arg2);
done2:;
}

// 原函式 1075
void owners1075(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 word0, word1;
    value2 = load<U32>(arg1, 16);
    if (value2 == 4294967295u) goto done2;
    owners1075((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
    word0 = load<U32>(arg2, 8);
    owners1075(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1075(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1075(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg1, 16);
    value4 = value2 + (value3 * 28u);
    if (load<U32>(value4, 16) != 4294967295u) goto done2;
    if (load<U32>(value4, 44) != 4294967295u) goto done2;
    value6 = (value3 * 28u) + value2;
    if (load<U32>(value6, 72) != 4294967295u) goto done2;
    if (load<U32>(value6, 100) != 4294967295u) goto done2;
    value2 = 0u;
    value3 = load<U32>(arg1, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        value5 = load<U32>(word0, 0);
    }
    value3 = load<U32>(value4, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        word0 = load<U32>(word0, 0);
        goto done4;
    }
    word0 = 0u;
done4:;
    value5 = word0 + value5;
    value3 = 0u;
    value4 = load<U32>(value4, 52);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        value2 = load<U32>(word0, 0);
    }
    value4 = load<U32>(value6, 80);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        word0 = load<U32>(word0, 0);
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0 + (value2 + value5);
    value2 = load<U32>(value6, 108);
    if (value2 == 4294967295u) {
        word0 = 0u;
        goto done7;
    }
    word0 = load<U32>(arg2, 32) + (value2 * 12u);
    word0 = load<U32>(word0, 0);
done7:;
    if (S32((word0 + value3)) > 4) goto done2;
    do {
        word0 = load<U32>(arg2, 8);
        value10 = word0 + ((load<U32>(arg1, 16) + value9) * 28u);
        value5 = load<U32>(value10, 24);
        if (value5 != 4294967295u) {
            value3 = load<U32>(arg1, 24);
            if (value3 == 4294967295u) {
                value3 = owners615(arg2);
                store<U32>(arg1, 24, value3);
                value5 = load<U32>(value10, 24);
            }
            value2 = load<U32>(arg2, 32);
            value8 = value2 + (value5 * 12u);
            value4 = load<U32>(value8, 0);
            if (value4) {
                value5 = load<U32>(value8, 8);
                value12 = value5 + (value4 << 2);
                value7 = value2 + (value3 * 12u);
                value3 = load<U32>(value7, 4);
                value4 = load<U32>(value7, 0);
                do {
                    value2 = load<U32>(value5, 0);
                    word1 = arg1 - load<U32>(arg2, 8);
                    store<U32>(value2, 80, sdiv<S32>(word1, 28u));
                    value6 = value4 + 1u;
                    if (value6 <= value3) {
                        value11 = load<U32>(value7, 8);
                        goto done13;
                    }
                    value2 = value3 ? (value3 << 1) : 16u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value6);
                    value2 = load<U32>(value7, 8);
                    value11 = allocblock((value3 << 2));
                    copydest = copymemory(value11, value2, (value4 << 2));
                    freeblock(value2);
                    store<U32>(value7, 4, value3);
                    store<U32>(value7, 8, copydest);
                    value2 = load<U32>(value5, 0);
                done13:;
                    store<U32>((value11 + (value4 << 2)), 0u, value2);
                    store<U32>(value7, 0, value6);
                    value4 = value6;
                    value5 = value5 + 4u;
                    word0 = value5;
                } while (word0 != value12);
                value5 = load<U32>(value10, 24);
            }
            store<U32>(value8, 0, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value4 = load<U32>(arg2, 36);
            value6 = value4 + 1u;
            if (word0 >= value6) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value6);
            value7 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value7, (value4 << 2));
            freeblock(value7);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value4 << 2)), 0u, value5);
            store<U32>(arg2, 36, value6);
            store<U32>(value10, 24, 4294967295u);
        }
        ++value9;
        word0 = value9;
    } while (word0 != 4u);
    owners2378(arg1, arg2);
done2:;
}

// 原函式 1076
void owners1076(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 word0, word1;
    value2 = load<U32>(arg1, 16);
    if (value2 == 4294967295u) goto done2;
    owners1076((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
    word0 = load<U32>(arg2, 8);
    owners1076(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1076(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1076(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg1, 16);
    value4 = value2 + (value3 * 28u);
    if (load<U32>(value4, 16) != 4294967295u) goto done2;
    if (load<U32>(value4, 44) != 4294967295u) goto done2;
    value6 = (value3 * 28u) + value2;
    if (load<U32>(value6, 72) != 4294967295u) goto done2;
    if (load<U32>(value6, 100) != 4294967295u) goto done2;
    value2 = 0u;
    value3 = load<U32>(arg1, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        value5 = load<U32>(word0, 0);
    }
    value3 = load<U32>(value4, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        word0 = load<U32>(word0, 0);
        goto done4;
    }
    word0 = 0u;
done4:;
    value5 = word0 + value5;
    value3 = 0u;
    value4 = load<U32>(value4, 52);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        value2 = load<U32>(word0, 0);
    }
    value4 = load<U32>(value6, 80);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        word0 = load<U32>(word0, 0);
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0 + (value2 + value5);
    value2 = load<U32>(value6, 108);
    if (value2 == 4294967295u) {
        word0 = 0u;
        goto done7;
    }
    word0 = load<U32>(arg2, 32) + (value2 * 12u);
    word0 = load<U32>(word0, 0);
done7:;
    if (S32((word0 + value3)) > 4) goto done2;
    do {
        word0 = load<U32>(arg2, 8);
        value10 = word0 + ((load<U32>(arg1, 16) + value9) * 28u);
        value5 = load<U32>(value10, 24);
        if (value5 != 4294967295u) {
            value3 = load<U32>(arg1, 24);
            if (value3 == 4294967295u) {
                value3 = owners615(arg2);
                store<U32>(arg1, 24, value3);
                value5 = load<U32>(value10, 24);
            }
            value2 = load<U32>(arg2, 32);
            value8 = value2 + (value5 * 12u);
            value4 = load<U32>(value8, 0);
            if (value4) {
                value5 = load<U32>(value8, 8);
                value12 = value5 + (value4 << 2);
                value7 = value2 + (value3 * 12u);
                value3 = load<U32>(value7, 4);
                value4 = load<U32>(value7, 0);
                do {
                    value2 = load<U32>(value5, 0);
                    word1 = arg1 - load<U32>(arg2, 8);
                    store<U32>(value2, 76, sdiv<S32>(word1, 28u));
                    value6 = value4 + 1u;
                    if (value6 <= value3) {
                        value11 = load<U32>(value7, 8);
                        goto done13;
                    }
                    value2 = value3 ? (value3 << 1) : 16u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value6);
                    value2 = load<U32>(value7, 8);
                    value11 = allocblock((value3 << 2));
                    copydest = copymemory(value11, value2, (value4 << 2));
                    freeblock(value2);
                    store<U32>(value7, 4, value3);
                    store<U32>(value7, 8, copydest);
                    value2 = load<U32>(value5, 0);
                done13:;
                    store<U32>((value11 + (value4 << 2)), 0u, value2);
                    store<U32>(value7, 0, value6);
                    value4 = value6;
                    value5 = value5 + 4u;
                    word0 = value5;
                } while (word0 != value12);
                value5 = load<U32>(value10, 24);
            }
            store<U32>(value8, 0, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value4 = load<U32>(arg2, 36);
            value6 = value4 + 1u;
            if (word0 >= value6) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value6);
            value7 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value7, (value4 << 2));
            freeblock(value7);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value4 << 2)), 0u, value5);
            store<U32>(arg2, 36, value6);
            store<U32>(value10, 24, 4294967295u);
        }
        ++value9;
        word0 = value9;
    } while (word0 != 4u);
    owners2379(arg1, arg2);
done2:;
}

// 原函式 1077
void owners1077(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 copydest;
    U32 copydest2;
    U32 word0, word1;
    value2 = load<U32>(arg1, 16);
    if (value2 == 4294967295u) goto done2;
    owners1077((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
    word0 = load<U32>(arg2, 8);
    owners1077(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1077(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1077(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
    value2 = load<U32>(arg2, 8);
    value5 = load<U32>(arg1, 16);
    value3 = value2 + (value5 * 28u);
    if (load<U32>(value3, 16) != 4294967295u) goto done2;
    if (load<U32>(value3, 44) != 4294967295u) goto done2;
    value7 = (value5 * 28u) + value2;
    if (load<U32>(value7, 72) != 4294967295u) goto done2;
    if (load<U32>(value7, 100) != 4294967295u) goto done2;
    value2 = 0u;
    value5 = load<U32>(arg1, 24);
    if (value5 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value5 * 12u);
        value6 = load<U32>(word0, 0);
    }
    value5 = load<U32>(value3, 24);
    if (value5 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value5 * 12u);
        word0 = load<U32>(word0, 0);
        goto done4;
    }
    word0 = 0u;
done4:;
    value6 = word0 + value6;
    value5 = 0u;
    value3 = load<U32>(value3, 52);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        value2 = load<U32>(word0, 0);
    }
    value3 = load<U32>(value7, 80);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        word0 = load<U32>(word0, 0);
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0 + (value2 + value6);
    value2 = load<U32>(value7, 108);
    if (value2 == 4294967295u) {
        word0 = 0u;
        goto done7;
    }
    word0 = load<U32>(arg2, 32) + (value2 * 12u);
    word0 = load<U32>(word0, 0);
done7:;
    if (S32((word0 + value3)) > 4) goto done2;
    do {
        word0 = load<U32>(arg2, 8);
        value11 = word0 + ((load<U32>(arg1, 16) + value10) * 28u);
        value6 = load<U32>(value11, 24);
        if (value6 != 4294967295u) {
            value3 = load<U32>(arg1, 24);
            if (value3 == 4294967295u) {
                value2 = load<U32>(arg2, 36);
                if (!value2) {
                    value2 = load<U32>(arg2, 28);
                    word0 = value2;
                    value3 = load<U32>(arg2, 24);
                    value9 = value3 + 1u;
                    if (word0 >= value9) {
                        value7 = load<U32>(arg2, 32);
                        goto done13;
                    }
                    value2 = value2 ? (value2 << 1) : 5u;
                    do {
                        value5 = value2;
                        value2 = value5 << 1;
                    } while (value5 < value9);
                    value6 = load<U32>(arg2, 32);
                    value7 = allocblock((value5 * 12u));
                    if (!value3) goto done16;
                    value2 = 0u;
                    if (value3 != 1u) {
                        value12 = value3 & 1u;
                        value13 = value3 & 4294967294u;
                        do {
                            value4 = value2 * 12u;
                            value8 = value7 + value4;
                            value4 = value4 + value6;
                            store<U32>(value8, 0, load<U32>(value4, 0));
                            store<U32>(value8, 4, load<U32>(value4, 4));
                            store<U32>(value8, 8, load<U32>(value4, 8));
                            store<U32>(value4, 8, 0u);
                            store<U64>(value4, 0, 0ull);
                            value4 = (value2 | 1u) * 12u;
                            value8 = value7 + value4;
                            value4 = value4 + value6;
                            store<U32>(value8, 0, load<U32>(value4, 0));
                            store<U32>(value8, 4, load<U32>(value4, 4));
                            store<U32>(value8, 8, load<U32>(value4, 8));
                            store<U32>(value4, 8, 0u);
                            store<U64>(value4, 0, 0ull);
                            value2 = value2 + 2u;
                            word0 = value2;
                        } while (word0 != value13);
                        if (!value12) goto done16;
                    }
                    value2 = value2 * 12u;
                    value4 = value7 + value2;
                    value2 = value2 + value6;
                    store<U32>(value4, 0, load<U32>(value2, 0));
                    store<U32>(value4, 4, load<U32>(value2, 4));
                    store<U32>(value4, 8, load<U32>(value2, 8));
                    store<U32>(value2, 8, 0u);
                    store<U64>(value2, 0, 0ull);
                done16:;
                    freeblock(value6);
                    store<U32>(arg2, 32, value7);
                    store<U32>(arg2, 28, value5);
                done13:;
                    value2 = value7 + (value3 * 12u);
                    store<U32>(value2, 8, 0u);
                    store<U64>(value2, 0, 0ull);
                    store<U32>(arg2, 24, value9);
                    goto done11;
                }
                word0 = (load<U32>(arg2, 44) + (value2 << 2)) - 4u;
                value3 = load<U32>(word0, 0);
                store<U32>(arg2, 36, (value2 - 1u));
            done11:;
                store<U32>(arg1, 24, value3);
                value6 = load<U32>(value11, 24);
            }
            value2 = load<U32>(arg2, 32);
            value9 = value2 + (value6 * 12u);
            value5 = load<U32>(value9, 0);
            if (value5) {
                value6 = load<U32>(value9, 8);
                value12 = value6 + (value5 << 2);
                value4 = value2 + (value3 * 12u);
                value5 = load<U32>(value4, 4);
                value3 = load<U32>(value4, 0);
                do {
                    value2 = load<U32>(value6, 0);
                    word1 = arg1 - load<U32>(arg2, 8);
                    store<U32>(value2, 72, sdiv<S32>(word1, 28u));
                    value7 = value3 + 1u;
                    if (value7 <= value5) {
                        value8 = load<U32>(value4, 8);
                        goto done21;
                    }
                    value2 = value5 ? (value5 << 1) : 16u;
                    do {
                        value5 = value2;
                        value2 = value5 << 1;
                    } while (value5 < value7);
                    value2 = load<U32>(value4, 8);
                    value8 = allocblock((value5 << 2));
                    copydest = copymemory(value8, value2, (value3 << 2));
                    freeblock(value2);
                    store<U32>(value4, 4, value5);
                    store<U32>(value4, 8, copydest);
                    value2 = load<U32>(value6, 0);
                done21:;
                    store<U32>((value8 + (value3 << 2)), 0u, value2);
                    store<U32>(value4, 0, value7);
                    value3 = value7;
                    value6 = value6 + 4u;
                    word0 = value6;
                } while (word0 != value12);
                value6 = load<U32>(value11, 24);
            }
            store<U32>(value9, 0, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value5 = load<U32>(arg2, 36);
            value7 = value5 + 1u;
            if (word0 >= value7) {
                value2 = load<U32>(arg2, 44);
                goto done24;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value7);
            value4 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value4, (value5 << 2));
            freeblock(value4);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done24:;
            store<U32>((value2 + (value5 << 2)), 0u, value6);
            store<U32>(arg2, 36, value7);
            store<U32>(value11, 24, 4294967295u);
        }
        ++value10;
        word0 = value10;
    } while (word0 != 4u);
    owners2380(arg1, arg2);
done2:;
}

// 原函式 1078
void owners1078(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 word0, word1;
    value2 = load<U32>(arg1, 16);
    if (value2 == 4294967295u) goto done2;
    owners1078((load<U32>(arg2, 8) + (value2 * 28u)), arg2);
    word0 = load<U32>(arg2, 8);
    owners1078(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1078(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2);
    word0 = load<U32>(arg2, 8);
    owners1078(((word0 + (load<U32>(arg1, 16) * 28u)) + 84u), arg2);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg1, 16);
    value4 = value2 + (value3 * 28u);
    if (load<U32>(value4, 16) != 4294967295u) goto done2;
    if (load<U32>(value4, 44) != 4294967295u) goto done2;
    value6 = (value3 * 28u) + value2;
    if (load<U32>(value6, 72) != 4294967295u) goto done2;
    if (load<U32>(value6, 100) != 4294967295u) goto done2;
    value2 = 0u;
    value3 = load<U32>(arg1, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        value5 = load<U32>(word0, 0);
    }
    value3 = load<U32>(value4, 24);
    if (value3 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value3 * 12u);
        word0 = load<U32>(word0, 0);
        goto done4;
    }
    word0 = 0u;
done4:;
    value5 = word0 + value5;
    value3 = 0u;
    value4 = load<U32>(value4, 52);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        value2 = load<U32>(word0, 0);
    }
    value4 = load<U32>(value6, 80);
    if (value4 != 4294967295u) {
        word0 = load<U32>(arg2, 32) + (value4 * 12u);
        word0 = load<U32>(word0, 0);
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0 + (value2 + value5);
    value2 = load<U32>(value6, 108);
    if (value2 == 4294967295u) {
        word0 = 0u;
        goto done7;
    }
    word0 = load<U32>(arg2, 32) + (value2 * 12u);
    word0 = load<U32>(word0, 0);
done7:;
    if (S32((word0 + value3)) > 4) goto done2;
    do {
        word0 = load<U32>(arg2, 8);
        value10 = word0 + ((load<U32>(arg1, 16) + value9) * 28u);
        value5 = load<U32>(value10, 24);
        if (value5 != 4294967295u) {
            value3 = load<U32>(arg1, 24);
            if (value3 == 4294967295u) {
                value3 = owners615(arg2);
                store<U32>(arg1, 24, value3);
                value5 = load<U32>(value10, 24);
            }
            value2 = load<U32>(arg2, 32);
            value8 = value2 + (value5 * 12u);
            value4 = load<U32>(value8, 0);
            if (value4) {
                value5 = load<U32>(value8, 8);
                value12 = value5 + (value4 << 2);
                value7 = value2 + (value3 * 12u);
                value3 = load<U32>(value7, 4);
                value4 = load<U32>(value7, 0);
                do {
                    value2 = load<U32>(value5, 0);
                    word1 = arg1 - load<U32>(arg2, 8);
                    store<U32>(value2, 68, sdiv<S32>(word1, 28u));
                    value6 = value4 + 1u;
                    if (value6 <= value3) {
                        value11 = load<U32>(value7, 8);
                        goto done13;
                    }
                    value2 = value3 ? (value3 << 1) : 16u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value6);
                    value2 = load<U32>(value7, 8);
                    value11 = allocblock((value3 << 2));
                    copydest = copymemory(value11, value2, (value4 << 2));
                    freeblock(value2);
                    store<U32>(value7, 4, value3);
                    store<U32>(value7, 8, copydest);
                    value2 = load<U32>(value5, 0);
                done13:;
                    store<U32>((value11 + (value4 << 2)), 0u, value2);
                    store<U32>(value7, 0, value6);
                    value4 = value6;
                    value5 = value5 + 4u;
                    word0 = value5;
                } while (word0 != value12);
                value5 = load<U32>(value10, 24);
            }
            store<U32>(value8, 0, 0u);
            value2 = load<U32>(arg2, 40);
            word0 = value2;
            value4 = load<U32>(arg2, 36);
            value6 = value4 + 1u;
            if (word0 >= value6) {
                value2 = load<U32>(arg2, 44);
                goto done16;
            }
            value2 = value2 ? (value2 << 1) : 16u;
            do {
                value3 = value2;
                value2 = value3 << 1;
            } while (value3 < value6);
            value7 = load<U32>(arg2, 44);
            value2 = allocblock((value3 << 2));
            copydest2 = copymemory(value2, value7, (value4 << 2));
            freeblock(value7);
            store<U32>(arg2, 44, copydest2);
            store<U32>(arg2, 40, value3);
        done16:;
            store<U32>((value2 + (value4 << 2)), 0u, value5);
            store<U32>(arg2, 36, value6);
            store<U32>(value10, 24, 4294967295u);
        }
        ++value9;
        word0 = value9;
    } while (word0 != 4u);
    owners2381(arg1, arg2);
done2:;
}

// 原函式 1082
void owners1082(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1, word2, word3, word4, word5;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    value3 = frame + 64u;
    reservetext(value3, 32u);
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = owners511(0u, 61u) + 4545312u;
    appendtextbyte(value3, U32(load<S8>(word1, 0)));
    word1 = load<U32>(frame, 64);
    word3 = S32(load<S8>(frame, 75)) < 0;
    strings706(394333u, (word3 ? word1 : value3));
    value9 = frame + 48u;
    word1 = load<U32>(arg2, 4);
    value5 = load<U8>(arg2, 15);
    value6 = S32(S8(value5)) < 0;
    word2 = load<U32>(arg2, 8);
    strings1254(value9, (value6 ? word1 : (arg2 + 4u)), (value6 ? word2 : value5));
    value10 = frame + 32u;
    word4 = load<U32>(arg2, 56);
    value5 = load<U8>(arg2, 63);
    value5 = U32(S32(S8(value5)) < 0) ? word4 : value5;
    word1 = load<U32>((arg2 + (value5 ? 52u : 40u)), 0u);
    value5 = value5 ? (arg2 + 52u) : (arg2 + 40u);
    value6 = load<U8>(value5, 11);
    value7 = S32(S8(value6)) < 0;
    word2 = load<U32>(value5, 4);
    strings1254(value10, (value7 ? word1 : value5), (value7 ? word2 : value6));
    value11 = frame + 16u;
    word1 = load<U32>(arg2, 64);
    value5 = load<U8>(arg2, 75);
    value6 = S32(S8(value5)) < 0;
    word2 = load<U32>(arg2, 68);
    strings1254(value11, (value6 ? word1 : (arg2 + 64u)), (value6 ? word2 : value5));
    word1 = load<U32>(frame, 64);
    word2 = value3;
    value3 = load<S8>(frame, 75);
    value5 = S32(value3) < 0;
    word1 = value5 ? word1 : word2;
    word2 = load<U32>(frame, 68);
    strings1254(frame, word1, (value5 ? word2 : (value3 & 255u)));
    value16 = load<U32>(arg2, 20);
    value3 = U32(load<U8>(arg2, 27));
    value12 = load<U32>(frame, 4);
    value5 = U32(load<U8>(frame, 11));
    value13 = load<U32>(frame, 20);
    value6 = U32(load<U8>(frame, 27));
    value14 = load<U32>(frame, 36);
    value7 = U32(load<U8>(frame, 43));
    value15 = load<U32>(frame, 52);
    value8 = U32(load<U8>(frame, 59));
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    word1 = value12;
    word2 = value5;
    value5 = S32((value5 << 24)) >> (24 & 31);
    value12 = S32(value5) < 0;
    value17 = value12 ? word1 : word2;
    word2 = value13;
    word3 = value6;
    value6 = S32((value6 << 24)) >> (24 & 31);
    value13 = S32(value6) < 0;
    value18 = value13 ? word2 : word3;
    word3 = value14;
    word4 = value7;
    value7 = S32((value7 << 24)) >> (24 & 31);
    value14 = S32(value7) < 0;
    value19 = value14 ? word3 : word4;
    word4 = value15;
    word5 = value8;
    value8 = S32((value8 << 24)) >> (24 & 31);
    value15 = S32(value8) < 0;
    value20 = value15 ? word4 : word5;
    word3 = value19 + U32(value20 + U32(U32(S32(S8(value3)) < 0) ? value16 : value3));
    reservetext(arg1, ((value17 + (value18 + word3)) + 58u));
    word0 = arg1;
    arg1 = arg2 + 16u;
    word1 = load<U32>(arg1, 0);
    word2 = arg1;
    arg1 = load<U8>(arg2, 27);
    value3 = S32(S8(arg1)) < 0;
    word1 = value3 ? word1 : word2;
    word2 = load<U32>(arg2, 20);
    word0 = appendtextbytes(word0, word1, (value3 ? word2 : arg1));
    word0 = appendcstring(word0, 397760u);
    word0 = appendcstring(word0, 418394u);
    value3 = load<U32>(frame, 48);
    word0 = appendtextbytes(word0, (value15 ? value3 : value9), value20);
    word0 = appendcstring(word0, 418363u);
    value9 = load<U32>(frame, 32);
    word0 = appendtextbytes(word0, (value14 ? value9 : value10), value19);
    word0 = appendcstring(word0, 418386u);
    value10 = load<U32>(frame, 16);
    word0 = appendtextbytes(word0, (value13 ? value10 : value11), value18);
    word0 = appendcstring(word0, 418378u);
    value11 = load<U32>(frame, 0);
    arg1 = appendtextbytes(word0, (value12 ? value11 : frame), value17);
    if (S32(value5) < 0) {
        freeblock(value11);
    }
    if (S32(value6) < 0) {
        freeblock(value10);
    }
    if (S32(value7) < 0) {
        freeblock(value9);
    }
    if (S32(value8) < 0) {
        freeblock(value3);
    }
    if (arg3) goto done6;
    if (S32(load<S8>(arg2, 87)) < 0) {
        store<U8>(load<U32>(arg2, 76), 0u, 0u);
        store<U32>(arg2, 80, 0u);
        goto done6;
    }
    store<U8>(arg2, 87, 0u);
    store<U8>(arg2, 76, 0u);
done6:;
    word0 = load<U32>(arg1, 0);
    word2 = S32(load<S8>(arg1, 11)) < 0;
    printline((word2 ? word0 : arg1));
    textview{frame, 64}.release();
    clientmem::popframe(frame, 80);
}

// 原函式 1083
void owners1083(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 copydest;
    U32 allocatedblock;
    U32 word2;
    frame = clientmem::pushframe(16);
    store<U64>(arg1, 8, 0ull);
    store<U64>(arg1, 0, 0ull);
    if (!arg3) goto done2;
repeat3:;
    value3 = load<U8>((arg2 + value11), 0u);
    if (value3 == 61u) goto done4;
    if (!(!U32(U32((value3 - 48u) < 10u) | U32(((value3 | 32u) - 97u) < 26u)))) goto branch8;
    value6 = 43u;
    switch ((value3 - 43u)) {
        case 0: goto done6;
        case 1: goto done4;
        case 2: goto done5;
        case 3: goto done4;
        case 4: goto done6;
        default: goto done9;
    }
done9:;
    if (!(value3 == 95u)) {
        goto done4;
    branch8:;
        if (value3 == 45u) {
            value6 = 43u;
            goto done5;
        }
        if (value3 != 95u) goto done6;
    }
    value6 = 47u;
    goto done5;
done6:;
    value6 = value3;
done5:;
    --arg3;
    store<U8>(((frame + 12u) + value4), 0u, value6);
    ++value4;
    word0 = value4;
    if (word0 == 4u) {
        word2 = load<U8>(frame, 12);
        value4 = recordreaders492(4431936u, word2, 64u);
        value7 = value4 ? (value4 - 4431936u) : 4294967295u;
        store<U8>(frame, 12, value7);
        word2 = load<U8>(frame, 13);
        value4 = recordreaders492(4431936u, word2, 64u);
        value4 = value4 ? (value4 - 4431936u) : 4294967295u;
        store<U8>(frame, 13, value4);
        word2 = load<U8>(frame, 14);
        value3 = recordreaders492(4431936u, word2, 64u);
        value3 = value3 ? (value3 - 4431936u) : 4294967295u;
        store<U8>(frame, 14, value3);
        word1 = load<U8>(frame, 15);
        value6 = recordreaders492(4431936u, word1, 64u);
        value10 = ((value4 >> 4) & 3u) | (value7 << 2);
        store<U8>(frame, 9, value10);
        value12 = ((value3 >> 2) & 15u) | (value4 << 4);
        store<U8>(frame, 10, value12);
        value4 = value6 ? (value6 - 4431936u) : 4294967295u;
        store<U8>(frame, 15, value4);
        store<U8>(frame, 11, (value4 + (value3 << 6)));
        value3 = load<U32>(arg1, 8);
        if (load<U32>(arg1, 0)) {
            store<U32>(arg1, 0, 0u);
        }
        value7 = load<U32>(arg1, 12);
        value9 = value8 + 1u;
        if (value9 <= value3) {
            value6 = value7;
            goto done13;
        }
        value4 = value3 ? (value3 << 1) : 64u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value9);
        value6 = allocblock(value3);
        value4 = copymemory(value6, value7, value8);
        freeblock(value7);
        store<U32>(arg1, 12, value4);
        store<U32>(arg1, 8, value3);
    done13:;
        store<U8>((value6 + value8), 0u, value10);
        value10 = value8 + 2u;
        if (value10 <= value3) {
            value7 = value6;
            goto done16;
        }
        value4 = value3 ? (value3 << 1) : 64u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value10);
        value7 = allocblock(value3);
        value4 = copymemory(value7, value6, value9);
        freeblock(value6);
        store<U32>(arg1, 12, value4);
        store<U32>(arg1, 8, value3);
    done16:;
        store<U8>((value7 + value9), 0u, value12);
        value6 = U32(load<U8>(frame, 11));
        value8 = value8 + 3u;
        if (value8 <= value3) {
            value4 = value7;
            goto done19;
        }
        value4 = value3 ? (value3 << 1) : 64u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (value3 < value8);
        value4 = allocblock(value3);
        copydest = copymemory(value4, value7, value10);
        freeblock(value7);
        store<U32>(arg1, 12, copydest);
        store<U32>(arg1, 8, value3);
    done19:;
        store<U8>((value4 + value10), 0u, value6);
        store<U32>(arg1, 4, value8);
        value4 = 0u;
    }
    ++value11;
    if (arg3) goto repeat3;
done4:;
    if (!value4) goto done2;
    if (S32(value4) <= 3) {
        word0 = fillmemory(((frame + 12u) + value4), 0u, (4u - value4));
    }
    word1 = load<U8>(frame, 12);
    arg2 = recordreaders492(4431936u, word1, 64u);
    word1 = load<U8>(frame, 13);
    arg3 = recordreaders492(4431936u, word1, 64u);
    word1 = load<U8>(frame, 14);
    value3 = recordreaders492(4431936u, word1, 64u);
    word1 = load<U8>(frame, 15);
    value6 = recordreaders492(4431936u, word1, 64u);
    arg3 = arg3 ? (arg3 - 4431936u) : 4294967295u;
    store<U8>(frame, 9, (((arg3 >> 4) & 3u) | (arg2 ? ((arg2 - 4431936u) << 2) : 4294967292u)));
    arg2 = value3 ? (value3 - 4431936u) : 4294967295u;
    store<U8>(frame, 11, ((arg2 << 6) + (value6 ? (value6 - 4431936u) : 4294967295u)));
    store<U8>(frame, 10, (((arg2 >> 2) & 15u) | (arg3 << 4)));
    if (S32(value4) < 2) goto done2;
    value7 = value4 - 2u;
    arg3 = load<U32>(arg1, 12);
    value3 = load<U32>(arg1, 8);
    value4 = U32(!load<U32>(arg1, 0));
    value6 = 0u;
    do {
        if (!(value4 & 1u)) {
            store<U32>(arg1, 0, 0u);
        }
        value9 = U32(load<U8>(((frame + 9u) + value6), 0u));
        arg2 = value8 + 1u;
        if (arg2 > value3) {
            value4 = value3 ? (value3 << 1) : 64u;
            do {
                value3 = value4;
                value4 = value3 << 1;
            } while (arg2 > value3);
            allocatedblock = allocblock(value3);
            value4 = copymemory(allocatedblock, arg3, value8);
            freeblock(arg3);
            store<U32>(arg1, 12, value4);
            store<U32>(arg1, 8, value3);
            arg3 = value4;
        }
        store<U8>((arg3 + value8), 0u, value9);
        value4 = 1u;
        value9 = U32(value6 != value7);
        value8 = arg2;
        ++value6;
    } while (value9);
    store<U32>(arg1, 4, value8);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1085
U32 owners1085(U64 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    value2 = U32(input);
    value1 = U32((input >> (32ull & 63)));
    if (value1) {
        value3 = value1 + value2;
        do {
            value4 = U32(load<U8>(value2, 0)) - 9u;
            word0 = value4;
            if (word0 > 23u) goto done5;
            if (!((1u << (value4 & 31)) & 8388635u)) goto done5;
            ++value2;
            --value1;
        } while (value1);
        value1 = 0u;
        goto done2;
    done5:;
        do {
            value3 = value1 - 1u;
            value4 = U32(load<U8>((value2 + value3), 0u)) - 9u;
            word0 = value4;
            if (word0 > 23u) goto done3;
            if (!((1u << (value4 & 31)) & 8388635u)) goto done3;
            value1 = value3;
        } while (value1);
    }
    value1 = 0u;
done3:;
    value3 = value2;
done2:;
    browserhooks1588(frame, (U64(value3) | (U64(value1) << (32ull & 63))));
    value4 = load<U32>(frame, 4);
    word0 = value4;
    value1 = load<U8>(frame, 11);
    word1 = value1;
    value2 = S32((value1 << 24)) >> (24 & 31);
    word2 = value2;
    if (!(U32(S32(word2) < 0) ? word0 : word1)) goto branch8;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
        value4 = load<U32>(frame, 4);
        value1 = load<U8>(frame, 11);
        value2 = value1;
        word0 = value2;
    }
    value7 = load<U32>(frame, 0);
    value3 = S32(S8(value2)) < 0;
    value6 = value3 ? value7 : frame;
    value3 = value3 ? value4 : value1;
    word0 = value3;
    if (word0 < 4u) {
        value2 = value6;
        value1 = value3;
        value4 = value1;
        word0 = value4;
        goto done10;
    }
    value4 = value3 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value1 = value3;
        goto done12;
    }
    value1 = load<U32>(value6, 0) * 1540483477u;
    value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ (value3 * 1540483477u);
    value3 = value4;
    value2 = U32(S32(S8(value2)) < 0) ? (value7 + 4u) : (frame | 4u);
    value6 = value2;
    word0 = value6;
done12:;
    if (value4 < 4u) goto done10;
    value4 = value3;
    value2 = value6;
    do {
        value3 = load<U32>(value2, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(value2, 0) * 1540483477u;
        value1 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value1 * 1540483477u)) * 1540483477u);
        value2 = value2 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done10:;
    switch ((value4 - 1u)) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done18;
        default: goto done15;
    }
done18:;
    value1 = (U32(load<U8>(value2, 2)) << 16) ^ value1;
done17:;
    value1 = (U32(load<U8>(value2, 1)) << 8) ^ value1;
done16:;
    value1 = (value1 ^ U32(load<U8>(value2, 0))) * 1540483477u;
done15:;
    value3 = ((value1 >> 13) ^ value1) * 1540483477u;
    input = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    if (matchglobaltextslot(frame, (U32(((input >> (32ull & 63)) ^ input))), (frame + 12u))) {
        value4 = load<U32>(6245108u, 0);
        value2 = load<U32>(6245096u, 0);
        word0 = value2 + load<U32>(frame, 12);
        goto done19;
    }
    value2 = load<U32>(6245096u, 0);
    value4 = load<U32>(6245108u, 0);
    word0 = value2 + value4;
done19:;
    value3 = word0;
    value6 = U32(value3 != (value2 + value4));
    word0 = load<U8>(frame, 11);
    goto done8;
branch8:;
    word0 = value2;
done8:;
    if (S32(S8(word0)) < 0) {
        freeblock(load<U32>(frame, 0));
    }
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 1086
void rehashtextset(U32 base, U32 mask) {
    using namespace flatset;
    const U32 oldmask = load<U32>(base, 12);
    const U32 data = load<U32>(base, 4);
    const U32 previous = load<U32>(base, 0);
    allocate(base, mask, 12u);
    if (!oldmask) return;
    U32 i = 0;
    do {
        if (load<S8>(i + previous, 0) < 0) continue;
        const U32 src = data + i * 12u;
        const U32 seed = texthashseed(src);
        const U32 control = load<U32>(base, 0);
        const U32 current = load<U32>(base, 12);
        const U32 hash = finishhash(seed);
        const U32 slot = probe(control, current, hash);
        mark(base, control, slot, hash & 127u);
        movetext(load<U32>(base, 4) + slot * 12u, src);
    } while (++i != oldmask);
    freeblock(previous);
}

// 原函式 1087
void owners1087(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0;
    U32 value5 = 0, value6 = 0;
    value5 = U32(load<U8>(arg3, 7));
    arg3 = U32(load<S8>(arg3, 6));
    value6 = U32(load<U8>(arg2, 7));
    arg2 = U32(load<S8>(arg2, 6));
    arg4 = allocblock(64u);
    store<U32>(arg1, 8, arg4);
    store<U64>(arg1, 0, 17179869186ull);
    store<U8>(arg4, 24, 10u);
    store<U8>(arg4, 8, 10u);
    value4 = (arg2 & 16u) ? 3.1 : 2.5;
    value4 = (arg2 & 32u) ? (value4 + 0.6) : value4;
    value4 = (arg2 & 64u) ? (value4 + 0.6) : value4;
    value4 = U32(S32(arg2) < 0) ? (value4 + 0.6) : value4;
    store<F64>(arg4, 16, ((value6 & 1u) ? (value4 + 0.6) : value4));
    value4 = (arg3 & 16u) ? 3.1 : 2.5;
    value4 = (arg3 & 32u) ? (value4 + 0.6) : value4;
    value4 = (arg3 & 64u) ? (value4 + 0.6) : value4;
    value4 = U32(S32(arg3) < 0) ? (value4 + 0.6) : value4;
    store<F64>(arg4, 0, ((value5 & 1u) ? (value4 + 0.6) : value4));
}

// 原函式 1093
U32 owners1093(U32 arg1, U32 arg2, U64 arg3, U64 arg4, F32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 copydest;
    U32 word0;
    value5 = load<U32>(arg1, 176);
    word0 = value5;
    value7 = load<U32>(arg1, 172);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value5 = load<U32>(arg1, 180);
        goto done2;
    }
    value5 = value5 ? (value5 << 1) : 2u;
    do {
        value6 = value5;
        value5 = value6 << 1;
    } while (value6 < value8);
    value9 = load<U32>(arg1, 180);
    value5 = allocblock((value6 << 5));
    copydest = copymemory(value5, value9, (value7 << 5));
    freeblock(value9);
    store<U32>(arg1, 180, copydest);
    store<U32>(arg1, 176, value6);
done2:;
    value5 = value5 + (value7 << 5);
    store<U64>(value5, 0, 0ull);
    store<U64>(value5, 24, 0ull);
    store<U64>(value5, 16, 0ull);
    store<U64>(value5, 8, 0ull);
    store<U32>(arg1, 172, value8);
    store<F32>(value5, 24, arg5);
    store<U64>(value5, 16, arg4);
    store<U64>(value5, 8, arg3);
    store<U8>(value5, 0, arg2);
    return arg1;
}

// 原函式 1103
void owners1103(U32 input) {
    U32 value1 = 0, value2 = 0;
    if (load<U8>(input, 856)) {
        if (!load<U8>(input, 852)) goto done3;
        value1 = load<U32>(input, 848);
        if (value1 == 4294967295u) goto done3;
        releasepathid(value1);
        store<U32>(input, 848, 4294967295u);
    done3:;
        if (!load<U8>(input, 844)) goto done4;
        value1 = load<U32>(input, 836);
        if (!value1) goto done4;
        value2 = load<U32>(value1, 0);
        store<U32>(value1, 0, (value2 - 1u));
        if (value2 != 1u) goto done4;
        indirect371((value1 + 4u));
        freeblock(value1);
    done4:;
        if (!(U32(load<U8>(input, 812)) & 1u)) goto done5;
        value1 = load<U32>(input, 804);
        if (!value1) goto done5;
        freeblock(value1);
    done5:;
        if (!(U32(load<U8>(input, 736)) & 1u)) goto done6;
        value1 = load<U32>(input, 728);
        if (!value1) goto done6;
        freeblock(value1);
    done6:;
        if (!(U32(load<U8>(input, 692)) & 1u)) goto done7;
        value1 = load<U32>(input, 684);
        if (!value1) goto done7;
        freeblock(value1);
    done7:;
        if (!load<U8>(input, 424)) goto done8;
        value1 = load<U32>(input, 420);
        if (value1 == 4294967295u) goto done8;
        releasepathid(value1);
        store<U32>(input, 420, 4294967295u);
    done8:;
        if (!load<U8>(input, 416)) goto done9;
        value1 = load<U32>(input, 408);
        if (!value1) goto done9;
        value2 = load<U32>(value1, 0);
        store<U32>(value1, 0, (value2 - 1u));
        if (value2 != 1u) goto done9;
        indirect371((value1 + 4u));
        freeblock(value1);
    done9:;
        if (!(U32(load<U8>(input, 384)) & 1u)) goto done10;
        value1 = load<U32>(input, 376);
        if (!value1) goto done10;
        freeblock(value1);
    done10:;
        if (!(U32(load<U8>(input, 308)) & 1u)) goto done11;
        value1 = load<U32>(input, 300);
        if (!value1) goto done11;
        freeblock(value1);
    done11:;
        if (!(U32(load<U8>(input, 264)) & 1u)) goto done12;
        value1 = load<U32>(input, 256);
        if (!value1) goto done12;
        freeblock(value1);
    done12:;
        store<U8>(input, 856, 0u);
    }
}

// 原函式 1107
void growandreplacetext(U32 dest, U32 capacity, U32 extra, U32 oldsize, U32 pos, U32 removed, U32 inserted, U32 src) {
    const U32 frame = clientmem::pushframe(16);
    if (extra > 4294967278u - capacity) {
        actions630();
        __builtin_trap();
    }
    const U32 olddata = textview{dest}.data();
    const U32 bytes = textgrowthbytes(frame, capacity, extra);
    const U32 data = newblock(bytes);
    // 先複製前綴、插入內容與後綴，最後才釋放原緩衝區。
    if (pos) copyifnonempty(data, olddata, pos);
    if (inserted) copyifnonempty(data + pos, src, inserted);
    const U32 suffix = oldsize - (pos + removed);
    if (suffix) copyifnonempty(data + pos + inserted, pos + olddata + removed, suffix);
    if (capacity != 10u) freeblock(olddata);
    store<U32>(dest, 0, data);
    store<U32>(dest, 8, bytes | 0x80000000u);
    const U32 length = pos + inserted + suffix;
    store<U32>(dest, 4, length);
    store<U8>(length + data, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 1174
void owners1174(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>(input, 8);
    value2 = load<U32>(input, 0);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 36}.release();
            textview{value1, 24}.release();
            textview{value1, 12}.release();
            textview{value1}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 8);
    }
    store<U32>(input, 0, 0u);
    freeblock(value1);
}

// 原函式 1181
void owners1181(U32 input) {
    U32 word0;
    textview{input, 700}.release();
    word0 = owners370((input + 24u));
}

// 原函式 1184
U32 owners1184(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 allocatedblock5;
    U32 value9 = 0, word0, word1, word2, word3, word5;
    value7 = load<U32>(arg1, 16);
    value8 = load<U32>(arg1, 36);
    if (arg2 == arg3) goto done7;
    value3 = load<S8>(arg2, 0);
    switch ((value3 - 36u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done9;
        case 3: goto done9;
        case 4: goto done8;
        case 5: goto done10;
        case 6: goto done8;
        case 7: goto done8;
        case 8: goto done9;
        case 9: goto done9;
        case 10: goto done8;
        case 11: goto done9;
        case 12: goto done9;
        case 13: goto done9;
        case 14: goto done9;
        case 15: goto done9;
        case 16: goto done9;
        case 17: goto done9;
        case 18: goto done9;
        case 19: goto done9;
        case 20: goto done9;
        case 21: goto done9;
        case 22: goto done9;
        case 23: goto done9;
        case 24: goto done9;
        case 25: goto done9;
        case 26: goto done9;
        case 27: goto done8;
        case 28: goto done9;
        case 29: goto done9;
        case 30: goto done9;
        case 31: goto done9;
        case 32: goto done9;
        case 33: goto done9;
        case 34: goto done9;
        case 35: goto done9;
        case 36: goto done9;
        case 37: goto done9;
        case 38: goto done9;
        case 39: goto done9;
        case 40: goto done9;
        case 41: goto done9;
        case 42: goto done9;
        case 43: goto done9;
        case 44: goto done9;
        case 45: goto done9;
        case 46: goto done9;
        case 47: goto done9;
        case 48: goto done9;
        case 49: goto done9;
        case 50: goto done9;
        case 51: goto done9;
        case 52: goto done9;
        case 53: goto done9;
        case 54: goto done9;
        case 55: goto done8;
        case 56: goto done8;
        case 57: goto done9;
        case 58: goto done8;
        case 59: goto done9;
        case 60: goto done9;
        case 61: goto done9;
        case 62: goto done9;
        case 63: goto done9;
        case 64: goto done9;
        case 65: goto done9;
        case 66: goto done9;
        case 67: goto done9;
        case 68: goto done9;
        case 69: goto done9;
        case 70: goto done9;
        case 71: goto done9;
        case 72: goto done9;
        case 73: goto done9;
        case 74: goto done9;
        case 75: goto done9;
        case 76: goto done9;
        case 77: goto done9;
        case 78: goto done9;
        case 79: goto done9;
        case 80: goto done9;
        case 81: goto done9;
        case 82: goto done9;
        case 83: goto done9;
        case 84: goto done9;
        case 85: goto done9;
        case 86: goto done9;
        case 87: goto done8;
        case 88: goto done8;
        default: goto done9;
    }
done10:;
    if (load<U32>(arg1, 24)) goto done8;
done9:;
    indirect556(arg1, value3);
    value3 = arg2 + 1u;
    goto done4;
done8:;
    value4 = arg2 + 1u;
    word1 = value4;
    if (!(arg3 != word1)) goto branch12;
    value3 = load<U8>(arg2, 0);
    if (value3 != 92u) goto done11;
    value3 = load<S8>(value4, 0);
    switch ((value3 - 36u)) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done13;
        case 4: goto done14;
        case 5: goto done14;
        case 6: goto done14;
        case 7: goto done14;
        case 8: goto done13;
        case 9: goto done13;
        case 10: goto done14;
        case 11: goto done13;
        case 12: goto done13;
        case 13: goto done13;
        case 14: goto done13;
        case 15: goto done13;
        case 16: goto done13;
        case 17: goto done13;
        case 18: goto done13;
        case 19: goto done13;
        case 20: goto done13;
        case 21: goto done13;
        case 22: goto done13;
        case 23: goto done13;
        case 24: goto done13;
        case 25: goto done13;
        case 26: goto done13;
        case 27: goto done14;
        case 28: goto done13;
        case 29: goto done13;
        case 30: goto done13;
        case 31: goto done13;
        case 32: goto done13;
        case 33: goto done13;
        case 34: goto done13;
        case 35: goto done13;
        case 36: goto done13;
        case 37: goto done13;
        case 38: goto done13;
        case 39: goto done13;
        case 40: goto done13;
        case 41: goto done13;
        case 42: goto done13;
        case 43: goto done13;
        case 44: goto done13;
        case 45: goto done13;
        case 46: goto done13;
        case 47: goto done13;
        case 48: goto done13;
        case 49: goto done13;
        case 50: goto done13;
        case 51: goto done13;
        case 52: goto done13;
        case 53: goto done13;
        case 54: goto done13;
        case 55: goto done14;
        case 56: goto done14;
        case 57: goto done13;
        case 58: goto done14;
        case 59: goto done13;
        case 60: goto done13;
        case 61: goto done13;
        case 62: goto done13;
        case 63: goto done13;
        case 64: goto done13;
        case 65: goto done13;
        case 66: goto done13;
        case 67: goto done13;
        case 68: goto done13;
        case 69: goto done13;
        case 70: goto done13;
        case 71: goto done13;
        case 72: goto done13;
        case 73: goto done13;
        case 74: goto done13;
        case 75: goto done13;
        case 76: goto done13;
        case 77: goto done13;
        case 78: goto done13;
        case 79: goto done13;
        case 80: goto done13;
        case 81: goto done13;
        case 82: goto done13;
        case 83: goto done13;
        case 84: goto done13;
        case 85: goto done13;
        case 86: goto done13;
        case 87: goto done14;
        case 88: goto done14;
        case 89: goto done14;
        default: goto done13;
    }
done14:;
    indirect556(arg1, value3);
    value3 = arg2 + 2u;
    goto done4;
done13:;
    if ((load<U32>(arg1, 12) & 1008u) == 64u) {
        word0 = recordreaders1434(arg1, value4, arg3, 0u);
        goto done15;
    }
    word0 = arg2;
    word1 = 2u;
    word2 = 0u;
    value4 = 0u;
    if (U32((value3 & 4294967288u) != 48u) & U32((value3 & 254u) != 56u)) goto done19;
    value3 = value3 & 255u;
    word3 = value3;
    if ((word3 - 49u) > 8u) goto done19;
    value3 = value3 - 48u;
    word3 = value3 > load<U32>(arg1, 16);
    if (!(word3)) {
        owners1430(arg1, value3);
        value4 = 1u;
    done19:;
        word3 = value4;
        goto done17;
    }
    browserhooks413();
    __builtin_trap();
done17:;
    word0 = word0 + (word3 ? word1 : word2);
done15:;
    value3 = word0;
    if (!(word0 != arg2)) {
    branch12:;
        value3 = U32(load<U8>(arg2, 0));
    done11:;
        if ((value3 & 255u) != 46u) goto done7;
        allocatedblock = newblock(8u);
        value4 = load<U32>(arg1, 36);
        value5 = load<U32>(value4, 4);
        store<U32>(allocatedblock, 0, 4553476u);
        store<U32>(allocatedblock, 4, value5);
        store<U32>(value4, 4, allocatedblock);
        goto done5;
    done7:;
        value3 = strings1433(arg1, arg2, arg3);
    }
    if (arg2 != value3) goto done21;
    if (arg3 == value3) goto done21;
    value3 = load<S8>(arg2, 0);
    switch ((value3 - 36u)) {
        case 0: goto done20;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done22;
        default: goto done23;
    }
done23:;
    if (value3 != 94u) goto done3;
    allocatedblock2 = newblock(12u);
    value4 = load<U32>(arg1, 12);
    value5 = load<U32>(arg1, 36);
    value6 = load<U32>(value5, 4);
    store<U32>(allocatedblock2, 0, 4553020u);
    store<U32>(allocatedblock2, 4, value6);
    store<U8>(allocatedblock2, 8, U32((value4 & 2032u) == 1536u));
    store<U32>(value5, 4, allocatedblock2);
    goto done5;
done22:;
    if (U32(load<U8>(arg1, 12)) & 2u) {
        value4 = load<U32>(arg1, 16);
        goto done24;
    }
    allocatedblock3 = newblock(12u);
    value4 = load<U32>(arg1, 16) + 1u;
    store<U32>(arg1, 16, value4);
    value5 = load<U32>(arg1, 36);
    value6 = load<U32>(value5, 4);
    store<U32>(allocatedblock3, 8, value4);
    store<U32>(allocatedblock3, 0, 4553308u);
    store<U32>(allocatedblock3, 4, value6);
    store<U32>(value5, 4, allocatedblock3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
done24:;
    store<U32>(arg1, 24, (load<U32>(arg1, 24) + 1u));
    value5 = owners1185(arg1, (arg2 + 1u), arg3);
    if (value5 == arg3) goto done2;
    if (U32(load<U8>(value5, 0)) != 41u) goto done2;
    if (!(U32(load<U8>(arg1, 12)) & 2u)) {
        allocatedblock4 = newblock(12u);
        value6 = load<U32>(arg1, 36);
        value9 = load<U32>(value6, 4);
        store<U32>(allocatedblock4, 8, value4);
        store<U32>(allocatedblock4, 0, 4553332u);
        store<U32>(allocatedblock4, 4, value9);
        store<U32>(value6, 4, allocatedblock4);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    }
    store<U32>(arg1, 24, (load<U32>(arg1, 24) - 1u));
    value3 = value5 + 1u;
done21:;
    if (arg2 != value3) goto done4;
    goto done3;
done20:;
    allocatedblock5 = newblock(12u);
    value4 = load<U32>(arg1, 12);
    value5 = load<U32>(arg1, 36);
    value6 = load<U32>(value5, 4);
    store<U32>(allocatedblock5, 0, 4553044u);
    store<U32>(allocatedblock5, 4, value6);
    store<U8>(allocatedblock5, 8, U32((value4 & 2032u) == 1536u));
    store<U32>(value5, 4, allocatedblock5);
done5:;
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
    value3 = arg2 + 1u;
done4:;
    word5 = load<U32>(arg1, 16) + 1u;
    arg2 = owners1436(arg1, value3, arg3, value8, (value7 + 1u), word5);
done3:;
    return arg2;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1185
U32 owners1185(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    value6 = load<U32>(arg1, 36);
    value3 = owners1184(arg1, arg2, arg3);
    if (value3 == arg2) goto done2;
    do {
        value4 = value3;
        value3 = owners1184(arg1, value4, arg3);
        word0 = value3;
    } while (word0 != value4);
    if (arg2 == value4) goto done2;
    if (arg3 != value4) {
        do {
            if (U32(load<U8>(value4, 0)) != 124u) {
                return value4;
            }
            value5 = load<U32>(arg1, 36);
            arg2 = value4 + 1u;
            value3 = owners1184(arg1, arg2, arg3);
            if (value3 == arg2) goto done2;
            do {
                value4 = value3;
                value3 = owners1184(arg1, value4, arg3);
                word0 = value3;
            } while (word0 != value4);
            if (arg2 == value4) goto done2;
            allocatedblock = newblock(12u);
            arg2 = load<U32>(value6, 4);
            store<U32>(allocatedblock, 8, load<U32>(value5, 4));
            store<U32>(allocatedblock, 4, arg2);
            store<U32>(allocatedblock, 0, 4553428u);
            store<U32>(value6, 4, allocatedblock);
            store<U32>(value5, 4, 0u);
            allocatedblock2 = newblock(8u);
            word0 = load<U32>(arg1, 36);
            arg2 = load<U32>(word0, 4);
            store<U32>(allocatedblock2, 0, 4552972u);
            store<U32>(allocatedblock2, 4, arg2);
            store<U32>(value5, 4, allocatedblock2);
            store<U32>(load<U32>(arg1, 36), 4u, 0u);
            allocatedblock3 = newblock(8u);
            arg2 = load<U32>(value5, 4);
            store<U32>(allocatedblock3, 0, 4553452u);
            store<U32>(allocatedblock3, 4, arg2);
            store<U32>(load<U32>(arg1, 36), 4u, allocatedblock3);
            store<U32>(arg1, 36, load<U32>(value5, 4));
        } while (arg3 != value4);
    }
    return arg3;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1186
void pushblockback(U32 base, U32 source) {
    using namespace statearrays;
    using queue = blockqueue_layout;

    U32 end = load<U32>(base, queue::endslot);
    if (end == load<U32>(base, queue::tablelimit)) {
        const U32 first = load<U32>(base, queue::firstslot);
        const U32 buffer = load<U32>(base, queue::blocktable);
        if (first > buffer) {
            const U32 used = end - first;
            const U32 delta = halfshift(first - buffer, 0u - 2u);
            const U32 moved = first + delta;
            if (end != first) {
                buffers447(moved, first, used);
                end = load<U32>(base, queue::firstslot);
            }
            store<U32>(base, queue::endslot, moved + used);
            store<U32>(base, queue::firstslot, end + delta);
            end = moved + used;
        } else {
            const U32 slots = end == buffer
                ? 1u
                : U32(S32(end - buffer) >> 1);
            if (slots >= 1073741824u) goto overflow;
            const U32 bytes = tobytes(slots);
            const U32 data = newblock(bytes);
            const U32 begin = data + (slots & ~3u);
            end = copyblocks(begin, first, end);
            setblocks(base, data, begin, end, data + bytes);
            if (buffer) {
                freeblock(buffer);
                end = load<U32>(base, queue::endslot);
            }
        }
    }
    store<U32>(end, 0, load<U32>(source, 0));
    store<U32>(base, queue::endslot,
               load<U32>(base, queue::endslot) + 4u);
    return;
overflow:
    browserhooks413();
    __builtin_trap();
}

// 原函式 1188
void pushblockfront(U32 base, U32 source) {
    using namespace statearrays;
    using queue = blockqueue_layout;
    U32 cursor = 0, first = 0, dest = 0;
    U32 oldfirst = 0, end = 0, next = 0;
    U32 limit, copiedbytes, last, check;
    U32 slots, delta, available, bytes, prefix, i;
    U32 data;
    oldfirst = load<U32>(base, queue::firstslot);
    if (oldfirst != load<U32>(base, queue::blocktable)) {
        first = oldfirst;
        goto insert;
    }
    end = load<U32>(base, queue::endslot);
    check = end;
    available = load<U32>(base, queue::tablelimit);
    if (check < available) {
        delta = statearrays::halfshift(available - end, 2u);
        first = end + delta;
        if (oldfirst != end) {
            cursor = end - oldfirst;
            first = first - cursor;
            check = buffers447(first, oldfirst, cursor);
            oldfirst = load<U32>(base, queue::endslot);
        }
        store<U32>(base, queue::firstslot, first);
        store<U32>(base, queue::endslot, delta + oldfirst);
        goto insert;
    }
    slots = U32(available == oldfirst) ? 1u
        : U32(S32(available - oldfirst) >> 1);
    if (!(slots >= 1073741824u)) {
        bytes = slots << 2;
        data = newblock(bytes);
        limit = data + bytes;
        first = data + ((slots + 3u) & 4294967292u);
        next = first;
        check = next;
        if (oldfirst == end) goto install;
        end = end - oldfirst;
        copiedbytes = end & 4294967292u;
        dest = first;
        cursor = oldfirst;
        last = end - 4u;
        prefix = ((last >> 2) + 1u) & 7u;
        if (prefix) {
            i = 0u;
            do {
                store<U32>(dest, 0, load<U32>(cursor, 0));
                cursor = cursor + 4u;
                dest = dest + 4u;
                ++i;
                check = i;
            } while (check != prefix);
        }
        next = first + copiedbytes;
        if (last < 28u) goto install;
        do {
            statearrays::copyeight(dest, cursor);
            cursor = cursor + 32u;
            dest = dest + 32u;
            check = dest;
        } while (check != next);
    install:;
        store<U32>(base, queue::tablelimit, limit);
        store<U32>(base, queue::endslot, next);
        store<U32>(base, queue::firstslot, first);
        store<U32>(base, queue::blocktable, data);
        if (!oldfirst) goto insert;
        freeblock(oldfirst);
        first = load<U32>(base, queue::firstslot);
    insert:;
        store<U32>((first - 4u), 0u, load<U32>(source, 0));
        store<U32>(base, queue::firstslot,
                   load<U32>(base, queue::firstslot) - 4u);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1204
void owners1204(U32 input) {
    U32 word0;
    textview{input, 892}.release();
    word0 = owners370((input + 232u));
    textview{input, 76}.release();
    textview{input, 28}.release();
}

// 原函式 1206
void owners1206(U32 input) {
    U32 word0;
    textview{input, 10136}.release();
    word0 = owners370((input + 9456u));
    textview{input, 9400}.release();
    word0 = indirect384((input + 8456u));
    textview{input, 8412}.release();
    textview{input, 8048}.release();
    word0 = owners370((input + 7368u));
    textview{input, 7312}.release();
    word0 = indirect384((input + 6368u));
    textview{input, 6324}.release();
    textview{input, 5960}.release();
    word0 = owners370((input + 5280u));
    textview{input, 5224}.release();
    word0 = indirect384((input + 4280u));
    textview{input, 4236}.release();
    textview{input, 3872}.release();
    word0 = owners370((input + 3192u));
    textview{input, 3136}.release();
    word0 = indirect384((input + 2192u));
    textview{input, 2148}.release();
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

// 原函式 1210
void owners1210(U32 input) {
    U32 word0;
    textview{input, 688}.release();
    word0 = owners370((input + 24u));
}

// 原函式 1213
void owners1213(U32 input) {
    U32 word0;
    textview{input, 696}.release();
    word0 = owners370((input + 16u));
}

// 原函式 1229
void owners1229(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 value9 = 0, word0, word1;
    U32 copydest;
    U32 copydest2;
    frame = clientmem::pushframe(16);
    value2 = U32(load<U8>(arg2, 8));
    value3 = allocblock(64u);
    freeblock(0u);
    word0 = frame;
    if (value2) {
        store<U8>(value3, 0, 1u);
        store<F64>(value3, 1, load<F64>(arg2, 0));
        word1 = 9u;
        goto done2;
    }
    store<U8>(value3, 0, 0u);
    word1 = 1u;
done2:;
    value9 = word1;
    store<U8>(word0, 8, word1);
    if (load<U32>(arg1, 0)) {
        store<U32>(arg1, 0, 0u);
    }
    arg2 = load<U32>(arg1, 8);
    word0 = arg2;
    value4 = load<U32>(arg1, 4);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg2 = load<U32>(arg1, 12);
        goto done5;
    }
    arg2 = arg2 ? (arg2 << 1) : 64u;
    do {
        value2 = arg2;
        arg2 = value2 << 1;
    } while (value2 < value5);
    value6 = load<U32>(arg1, 12);
    arg2 = allocblock(value2);
    copydest = copymemory(arg2, value6, value4);
    freeblock(value6);
    store<U32>(arg1, 12, copydest);
    store<U32>(arg1, 8, value2);
done5:;
    store<U8>((arg2 + value4), 0u, U32(load<U8>(frame, 8)));
    store<U32>(arg1, 4, value5);
    if (load<U32>(arg1, 0)) {
        store<U32>(arg1, 0, 0u);
    }
    arg2 = load<U32>(arg1, 8);
    word0 = arg2;
    value4 = value5 + value9;
    if (word0 >= value4) {
        arg2 = load<U32>(arg1, 12);
        goto done9;
    }
    arg2 = arg2 ? (arg2 << 1) : 64u;
    do {
        value2 = arg2;
        arg2 = value2 << 1;
    } while (value2 < value4);
    value6 = load<U32>(arg1, 12);
    arg2 = allocblock(value2);
    copydest2 = copymemory(arg2, value6, value5);
    freeblock(value6);
    store<U32>(arg1, 12, copydest2);
    store<U32>(arg1, 8, value2);
done9:;
    word0 = copymemory((arg2 + value5), value3, value9);
    store<U32>(arg1, 4, value4);
    freeblock(value3);
    clientmem::popframe(frame, 16);
}

// 原函式 1235
U32 owners1235(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0;
    U32 copydest;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(input, 0);
    if (U32(load<U8>(input, 60)) & 32u) {
        value6 = load<U32>(value2, 1388) + 20968u;
        goto done2;
    }
    store<U8>(value2, 7, 1u);
    value3 = load<U32>(value2, 1388);
    store<U32>(value3, 20968, input);
    value1 = value3 + 20976u;
    store<U32>(value1, 0, 0u);
    store<U32>(value1, 0, load<U32>(value2, 1344));
    value2 = value3 + 20980u;
    value6 = value3 + 20968u;
    do {
        value1 = value2 + (value5 << 4);
        store<U8>(value1, 12, 0u);
        store<U8>(value1, 0, 0u);
        store<U8>(value1, 28, 0u);
        store<U8>(value1, 16, 0u);
        store<U8>(value1, 44, 0u);
        store<U8>(value1, 32, 0u);
        store<U8>(value1, 60, 0u);
        store<U8>(value1, 48, 0u);
        store<U8>(value1, 76, 0u);
        store<U8>((value1 + 64u), 0u, 0u);
        store<U8>(value1, 92, 0u);
        store<U8>(value1, 80, 0u);
        store<U8>(value1, 108, 0u);
        store<U8>(value1, 96, 0u);
        value5 = value5 + 7u;
        word0 = value5;
    } while (word0 != 119u);
    word0 = fillmemory((value3 + 22884u), 0u, 476u);
    store<U8>(frame, 12, 0u);
    store<U8>(frame, 0, 0u);
    value1 = 119u;
    do {
        owners2286(value2, frame);
        value2 = value2 + 16u;
        --value1;
    } while (value1);
    if (!load<U8>(frame, 12)) goto done6;
    textview{frame}.release();
done6:;
    word0 = fillmemory((value3 + 23360u), 0u, 1428u);
    store<U64>((value3 + 24792u), 0u, 0ull);
    store<U8>(input, 60, (U32(load<U8>(input, 60)) | 32u));
    word0 = value3 + 20972u;
    value1 = load<U32>(input, 0);
    value3 = load<U32>(value1, 1244);
    store<U16>(word0, 0, value3);
    input = load<U32>((value1 + 1248u), 0u);
    word0 = input;
    value5 = value3 + 1u;
    if (word0 >= value5) {
        value2 = load<U32>((value1 + 1252u), 0u);
        goto done7;
    }
    value2 = input ? (input << 1) : 16u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value5);
    value8 = value1 + 1252u;
    value7 = load<U32>(value8, 0);
    value2 = allocblock((input << 2));
    copydest = copymemory(value2, value7, (value3 << 2));
    freeblock(value7);
    store<U32>(value8, 0, copydest);
    store<U32>(value1, 1248, input);
done7:;
    store<U32>((value2 + (value3 << 2)), 0u, value6);
    store<U32>(value1, 1244, value5);
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 1236
U32 owners1236(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    value5 = load<U32>(input, 104);
    if (value5) {
        word0 = value5;
        goto done2;
    }
    value4 = load<U32>(input, 0);
    value2 = load<U32>((value4 + 1124u), 0u);
    if (value2) {
        value1 = 1u;
        value6 = load<U32>((value4 + 1132u), 0u);
        value5 = load<U32>(value6, 0);
        if (S32(value2) <= 1) {
            store<U32>(value4, 1124, (value2 - 1u));
            goto done3;
        }
        value3 = (value6 + (value2 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value5);
        word0 = value4;
        value9 = value2 - 1u;
        if (value9 >= 2u) {
            value3 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value9 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value3 = value7 ? (value6 + 8u) : value3;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value8 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value2 - 3u) >> 1;
                value2 = value6;
                do {
                    value7 = value3;
                    store<U32>(value2, 0, value1);
                    if (S32(value8) > S32(value11)) goto done10;
                    value2 = value8 << 1;
                    value8 = value2 | 1u;
                    value3 = value6 + (value8 << 2);
                    value1 = load<U32>(value3, 0);
                    value12 = value2 + 2u;
                    word2 = value12;
                    if (S32(value9) > S32(word2)) {
                        value4 = load<U32>(value3, 4);
                        value2 = value1 < value4;
                        value3 = value2 ? (value3 + 4u) : value3;
                        value8 = value2 ? value12 : value8;
                        value1 = value2 ? value4 : value1;
                    }
                    value2 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value9;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 1124, word1);
        goto done3;
    }
    value1 = load<U32>(value4, 1108);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>((value4 + 1120u), 0u);
        word0 = (word0 + ((load<U32>((value4 + 1112u), 0u)) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value4, 1108, (value1 + 1u));
        value5 = value3 + (value1 * 28u);
        goto done3;
    }
    value5 = allocblock(3584u);
    value1 = load<U32>((value4 + 1116u), 0u);
    word0 = value1;
    value2 = load<U32>((value4 + 1112u), 0u);
    value7 = value2 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>((value4 + 1120u), 0u);
        goto done13;
    }
    value3 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value7);
    value9 = value4 + 1120u;
    value6 = load<U32>(value9, 0);
    value3 = allocblock((value1 << 2));
    value8 = copymemory(value3, value6, (value2 << 2));
    freeblock(value6);
    store<U32>(value9, 0, value8);
    store<U32>(value4, 1116, value1);
done13:;
    store<U32>((value3 + (value2 << 2)), 0u, value5);
    store<U32>(value4, 1108, 1u);
    store<U32>(value4, 1112, value7);
done3:;
    store<U32>(input, 104, value5);
    store<U32>(value5, 8, 0u);
    store<U32>(value5, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U32>(value5, 24, 0u);
    store<U64>(value5, 16, 0ull);
    store<U16>(value5, 12, 0u);
    store<U32>(value5, 8, value1);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 128u));
    value5 = load<U32>(input, 104);
    value2 = load<U32>(input, 0);
    value7 = load<U32>(value2, 1140);
    store<U16>(value5, 4, value7);
    value1 = load<U32>((value2 + 1144u), 0u);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>((value2 + 1148u), 0u);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value6);
    value4 = value2 + 1148u;
    value9 = load<U32>(value4, 0);
    value1 = allocblock((value3 << 2));
    value8 = copymemory(value1, value9, (value7 << 2));
    freeblock(value9);
    store<U32>(value4, 0, value8);
    store<U32>(value2, 1144, value3);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value5);
    store<U32>(value2, 1140, value6);
    word0 = load<U32>(input, 104);
done2:;
    return word0;
}

// 原函式 1237
U32 owners1237(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value5 = load<U32>(input, 100);
    if (value5) {
        word0 = value5;
        goto done2;
    }
    value4 = load<U32>(input, 0);
    value2 = load<U32>(value4, 784);
    if (value2) {
        value1 = 1u;
        value6 = load<U32>(value4, 792);
        value5 = load<U32>(value6, 0);
        if (S32(value2) <= 1) {
            store<U32>(value4, 784, (value2 - 1u));
            goto done3;
        }
        value3 = (value6 + (value2 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value5);
        word0 = value4;
        value8 = value2 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value3 = value7 ? (value6 + 8u) : value3;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value2 - 3u) >> 1;
                value2 = value6;
                do {
                    value7 = value3;
                    store<U32>(value2, 0, value1);
                    if (S32(value9) > S32(value11)) goto done10;
                    value2 = value9 << 1;
                    value9 = value2 | 1u;
                    value3 = value6 + (value9 << 2);
                    value1 = load<U32>(value3, 0);
                    value12 = value2 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value4 = load<U32>(value3, 4);
                        value2 = value1 < value4;
                        value3 = value2 ? (value3 + 4u) : value3;
                        value9 = value2 ? value12 : value9;
                        value1 = value2 ? value4 : value1;
                    }
                    value2 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 784, word1);
        goto done3;
    }
    value1 = load<U32>(value4, 768);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value4, 780);
        word0 = (word0 + (load<U32>(value4, 772) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value4, 768, (value1 + 1u));
        value5 = value3 + (value1 * 36u);
        goto done3;
    }
    value5 = allocblock(4608u);
    value1 = load<U32>(value4, 776);
    word0 = value1;
    value2 = load<U32>(value4, 772);
    value7 = value2 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value4, 780);
        goto done13;
    }
    value3 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value4, 780);
    value3 = allocblock((value1 << 2));
    copydest = copymemory(value3, value6, (value2 << 2));
    freeblock(value6);
    store<U32>(value4, 780, copydest);
    store<U32>(value4, 776, value1);
done13:;
    store<U32>((value3 + (value2 << 2)), 0u, value5);
    store<U32>(value4, 768, 1u);
    store<U32>(value4, 772, value7);
done3:;
    store<U32>(input, 100, value5);
    store<U32>(value5, 8, 0u);
    store<U32>(value5, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U32>(value5, 32, 0u);
    store<U8>(value5, 14, 0u);
    store<U16>(value5, 12, 0u);
    store<U32>(value5, 8, value1);
    store<U64>(value5, 20, 0ull);
    store<U32>(value5, 27, 0u);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 1u));
    value5 = load<U32>(input, 100);
    value2 = load<U32>(input, 0);
    value7 = load<U32>(value2, 800);
    store<U16>(value5, 4, value7);
    value1 = load<U32>(value2, 804);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>(value2, 808);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value6);
    value8 = load<U32>(value2, 808);
    value1 = allocblock((value3 << 2));
    value4 = copymemory(value1, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value2, 808, value4);
    store<U32>(value2, 804, value3);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value5);
    store<U32>(value2, 800, value6);
    word0 = load<U32>(input, 100);
done2:;
    return word0;
}

// 原函式 1238
U32 owners1238(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(16);
    value2 = input + 28u;
    value1 = load<U32>(input, 0);
    if (U32(load<U8>(input, 58)) & 64u) {
        value2 = load<U32>(value2, 0);
        value15 = (U64(((value2 & 32767u) ^ (value2 >> 15)))) * 3432918353ull;
        value15 = (value15 >> (32ull & 63)) ^ value15;
        value16 = (value15 & 127ull) * 72340172838076673ull;
        input = U32(value15) >> 7;
        value7 = load<U32>(value1, 668);
        value4 = load<U32>(value1, 676);
        value6 = load<U32>(value1, 664);
        value1 = 0u;
    repeat4:;
        input = input & value4;
        value15 = (load<U64>((value6 + input), 0u)) ^ value16;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value8 = value7 + ((((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + input) & value4) << 3);
                if (load<U32>(value8, 0) == value2) goto done5;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        value1 = value1 + 8u;
        input = value1 + input;
        goto repeat4;
    done5:;
        value3 = load<U32>(value8, 4);
        goto done2;
    }
    ensurefoldedpair(frame, (value1 + 664u), value2);
    value11 = load<U32>(frame, 4);
    value5 = load<U32>(input, 0);
    value4 = load<U32>(value5, 648);
    if (value4) {
        value1 = 1u;
        value6 = load<U32>(value5, 656);
        value3 = load<U32>(value6, 0);
        if (S32(value4) <= 1) {
            store<U32>(value5, 648, (value4 - 1u));
            goto done8;
        }
        value2 = (value6 + (value4 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value3);
        word0 = value5;
        value8 = value4 - 1u;
        if (value8 >= 2u) {
            value2 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done12;
            }
            value9 = load<U32>(value6, 8);
            value7 = value1 < value9;
            value2 = value7 ? (value6 + 8u) : value2;
            value1 = value7 ? value9 : value1;
            word1 = value7 ? 2u : 1u;
        done12:;
            value5 = word1;
            value9 = load<U32>(value6, 0);
            word1 = value9;
            if (word1 <= value1) {
                value12 = (value4 - 3u) >> 1;
                value4 = value6;
                do {
                    value7 = value2;
                    store<U32>(value4, 0, value1);
                    if (S32(value5) > S32(value12)) goto done15;
                    value4 = value5 << 1;
                    value5 = value4 | 1u;
                    value2 = value6 + (value5 << 2);
                    value1 = load<U32>(value2, 0);
                    value13 = value4 + 2u;
                    word2 = value13;
                    if (S32(value8) > S32(word2)) {
                        value14 = load<U32>(value2, 4);
                        value4 = value1 < value14;
                        value2 = value4 ? (value2 + 4u) : value2;
                        value5 = value4 ? value13 : value5;
                        value1 = value4 ? value14 : value1;
                    }
                    value4 = value7;
                } while (value1 >= value9);
            done15:;
                store<U32>(value7, 0, value9);
            }
            word1 = value8;
            goto done11;
        }
        word1 = 1u;
    done11:;
        store<U32>(word0, 648, word1);
        goto done8;
    }
    value1 = load<U32>(value5, 632);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 644);
        word0 = (word0 + (load<U32>(value5, 636) << 2)) - 4u;
        value2 = load<U32>(word0, 0);
        store<U32>(value5, 632, (value1 + 1u));
        value3 = value2 + (value1 * 92u);
        goto done8;
    }
    value3 = allocblock(11776u);
    value1 = load<U32>(value5, 640);
    word0 = value1;
    value4 = load<U32>(value5, 636);
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value2 = load<U32>(value5, 644);
        goto done18;
    }
    value2 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value5, 644);
    value2 = allocblock((value1 << 2));
    copydest = copymemory(value2, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value5, 644, copydest);
    store<U32>(value5, 640, value1);
done18:;
    store<U32>((value2 + (value4 << 2)), 0u, value3);
    store<U32>(value5, 632, 1u);
    store<U32>(value5, 636, value7);
done8:;
    store<U32>(value11, 4, value3);
    store<U32>(value3, 8, 0u);
    store<U32>(value3, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U8>(value3, 75, 0u);
    store<U8>(value3, 60, 0u);
    store<U8>(value3, 52, 0u);
    store<U8>(value3, 48, 0u);
    store<U32>(value3, 8, value1);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 12, 0ull);
    store<U64>(value3, 20, 0ull);
    store<U64>(value3, 28, 0ull);
    store<U64>(value3, 36, 0ull);
    store<U8>(value3, 44, 0u);
    store<U64>(value3, 84, 4719772410523796111ull);
    store<U16>(value3, 80, 0u);
    store<U32>(value3, 76, 16777215u);
    store<U8>(input, 58, (U32(load<U8>(input, 58)) | 64u));
    value2 = load<U32>(input, 0);
    value4 = load<U32>(value2, 688);
    store<U16>(value3, 4, value4);
    input = load<U32>(value2, 692);
    word0 = input;
    value7 = value4 + 1u;
    if (word0 >= value7) {
        value1 = load<U32>(value2, 696);
        goto done21;
    }
    value1 = input ? (input << 1) : 16u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value7);
    value6 = load<U32>(value2, 696);
    value1 = allocblock((input << 2));
    copydest2 = copymemory(value1, value6, (value4 << 2));
    freeblock(value6);
    store<U32>(value2, 696, copydest2);
    store<U32>(value2, 692, input);
done21:;
    store<U32>((value1 + (value4 << 2)), 0u, value3);
    store<U32>(value2, 688, value7);
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 1239
U32 owners1239(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value2 = load<U32>(input, 80);
    if (value2) {
        word0 = value2;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 268);
    if (value3) {
        value1 = 1u;
        value6 = load<U32>(value5, 276);
        value2 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 268, (value3 - 1u));
            goto done3;
        }
        value4 = (value6 + (value3 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value4, 0));
        store<U32>(value4, 0, value2);
        word0 = value5;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value4 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value4 = value7 ? (value6 + 8u) : value4;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value3 - 3u) >> 1;
                value3 = value6;
                do {
                    value7 = value4;
                    store<U32>(value3, 0, value1);
                    if (S32(value9) > S32(value11)) goto done10;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value4 = value6 + (value9 << 2);
                    value1 = load<U32>(value4, 0);
                    value12 = value3 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value4, 4);
                        value3 = value1 < value5;
                        value4 = value3 ? (value4 + 4u) : value4;
                        value9 = value3 ? value12 : value9;
                        value1 = value3 ? value5 : value1;
                    }
                    value3 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 268, word1);
        goto done3;
    }
    value1 = load<U32>(value5, 252);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 264);
        word0 = (word0 + (load<U32>(value5, 256) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value5, 252, (value1 + 1u));
        value2 = value4 + (value1 * 88u);
        goto done3;
    }
    value2 = allocblock(11264u);
    value1 = load<U32>(value5, 260);
    word0 = value1;
    value3 = load<U32>(value5, 256);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(value5, 264);
        goto done13;
    }
    value4 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value4;
        value4 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value5, 264);
    value4 = allocblock((value1 << 2));
    copydest = copymemory(value4, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value5, 264, copydest);
    store<U32>(value5, 260, value1);
done13:;
    store<U32>((value4 + (value3 << 2)), 0u, value2);
    store<U32>(value5, 252, 1u);
    store<U32>(value5, 256, value7);
done3:;
    store<U32>(input, 80, value2);
    store<U32>(value2, 8, 0u);
    store<U32>(value2, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U64>(value2, 80, 1065353216ull);
    store<U32>(value2, 76, 0u);
    store<U64>(value2, 68, 0ull);
    store<U16>(value2, 64, 0u);
    store<U8>(value2, 56, 0u);
    store<U8>(value2, 48, 0u);
    store<U8>(value2, 40, 0u);
    store<U8>(value2, 32, 0u);
    store<U16>(value2, 24, 1u);
    store<U64>(value2, 16, 0ull);
    store<U16>(value2, 12, 0u);
    store<U32>(value2, 8, value1);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 32u));
    value2 = load<U32>(input, 80);
    value3 = load<U32>(input, 0);
    value7 = load<U32>(value3, 284);
    store<U16>(value2, 4, value7);
    value1 = load<U32>(value3, 288);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>(value3, 292);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value4 = value1;
        value1 = value4 << 1;
    } while (value4 < value6);
    value8 = load<U32>(value3, 292);
    value1 = allocblock((value4 << 2));
    value5 = copymemory(value1, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value3, 292, value5);
    store<U32>(value3, 288, value4);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value2);
    store<U32>(value3, 284, value6);
    word0 = load<U32>(input, 80);
done2:;
    return word0;
}

// 原函式 1240
U32 owners1240(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value2 = load<U32>(input, 76);
    if (value2) {
        word0 = value2;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value3 = load<U32>(value5, 156);
    if (value3) {
        value1 = 1u;
        value6 = load<U32>(value5, 164);
        value2 = load<U32>(value6, 0);
        if (S32(value3) <= 1) {
            store<U32>(value5, 156, (value3 - 1u));
            goto done3;
        }
        value4 = (value6 + (value3 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value4, 0));
        store<U32>(value4, 0, value2);
        word0 = value5;
        value8 = value3 - 1u;
        if (value8 >= 2u) {
            value4 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value4 = value7 ? (value6 + 8u) : value4;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value3 - 3u) >> 1;
                value3 = value6;
                do {
                    value7 = value4;
                    store<U32>(value3, 0, value1);
                    if (S32(value9) > S32(value11)) goto done10;
                    value3 = value9 << 1;
                    value9 = value3 | 1u;
                    value4 = value6 + (value9 << 2);
                    value1 = load<U32>(value4, 0);
                    value12 = value3 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value4, 4);
                        value3 = value1 < value5;
                        value4 = value3 ? (value4 + 4u) : value4;
                        value9 = value3 ? value12 : value9;
                        value1 = value3 ? value5 : value1;
                    }
                    value3 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 156, word1);
        goto done3;
    }
    value1 = load<U32>(value5, 140);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 152);
        word0 = (word0 + (load<U32>(value5, 144) << 2)) - 4u;
        value4 = load<U32>(word0, 0);
        store<U32>(value5, 140, (value1 + 1u));
        value2 = value4 + (value1 * 216u);
        goto done3;
    }
    value2 = allocblock(27648u);
    value1 = load<U32>(value5, 148);
    word0 = value1;
    value3 = load<U32>(value5, 144);
    value7 = value3 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(value5, 152);
        goto done13;
    }
    value4 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value4;
        value4 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value5, 152);
    value4 = allocblock((value1 << 2));
    copydest = copymemory(value4, value6, (value3 << 2));
    freeblock(value6);
    store<U32>(value5, 152, copydest);
    store<U32>(value5, 148, value1);
done13:;
    store<U32>((value4 + (value3 << 2)), 0u, value2);
    store<U32>(value5, 140, 1u);
    store<U32>(value5, 144, value7);
done3:;
    store<U32>(input, 76, value2);
    store<U32>(value2, 8, 0u);
    store<U32>(value2, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U8>(value2, 32, 0u);
    store<U8>(value2, 12, 0u);
    store<U32>(value2, 8, value1);
    store<U64>(value2, 16, 0ull);
    store<U8>(value2, 24, 0u);
    store<U64>(value2, 52, 0ull);
    store<U8>(value2, 48, 0u);
    store<U64>(value2, 40, 0ull);
    store<U64>(value2, 60, 0ull);
    store<U64>(value2, 68, 18446744073709551615ull);
    store<U64>(value2, 76, 18446744073709551615ull);
    store<U32>(value2, 84, 4294967295u);
    store<U32>(value2, 96, 1065353216u);
    store<U64>(value2, 88, 4575657222512050176ull);
    word0 = fillmemory((value2 + 100u), 0u, 104u);
    store<U64>(value2, 204, 4575657222473777152ull);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 8u));
    value2 = load<U32>(input, 76);
    value3 = load<U32>(input, 0);
    value7 = load<U32>(value3, 172);
    store<U16>(value2, 4, value7);
    value1 = load<U32>(value3, 176);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>(value3, 180);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value4 = value1;
        value1 = value4 << 1;
    } while (value4 < value6);
    value8 = load<U32>(value3, 180);
    value1 = allocblock((value4 << 2));
    value5 = copymemory(value1, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value3, 180, value5);
    store<U32>(value3, 176, value4);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value2);
    store<U32>(value3, 172, value6);
    word0 = load<U32>(input, 76);
done2:;
    return word0;
}

// 原函式 1241
U32 owners1241(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 word0, word1, word2;
    value4 = load<U32>(input, 72);
    if (value4) {
        word0 = value4;
        goto done2;
    }
    value5 = load<U32>(input, 0);
    value2 = load<U32>(value5, 112);
    if (value2) {
        value1 = 1u;
        value6 = load<U32>(value5, 120);
        value4 = load<U32>(value6, 0);
        if (S32(value2) <= 1) {
            store<U32>(value5, 112, (value2 - 1u));
            goto done3;
        }
        value3 = (value6 + (value2 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value4);
        word0 = value5;
        value8 = value2 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value1 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value10 = load<U32>(value6, 8);
            value7 = value1 < value10;
            value3 = value7 ? (value6 + 8u) : value3;
            value1 = value7 ? value10 : value1;
            word1 = value7 ? 2u : 1u;
        done7:;
            value9 = word1;
            value10 = load<U32>(value6, 0);
            word1 = value10;
            if (word1 <= value1) {
                value11 = (value2 - 3u) >> 1;
                value2 = value6;
                do {
                    value7 = value3;
                    store<U32>(value2, 0, value1);
                    if (S32(value9) > S32(value11)) goto done10;
                    value2 = value9 << 1;
                    value9 = value2 | 1u;
                    value3 = value6 + (value9 << 2);
                    value1 = load<U32>(value3, 0);
                    value12 = value2 + 2u;
                    word2 = value12;
                    if (S32(value8) > S32(word2)) {
                        value5 = load<U32>(value3, 4);
                        value2 = value1 < value5;
                        value3 = value2 ? (value3 + 4u) : value3;
                        value9 = value2 ? value12 : value9;
                        value1 = value2 ? value5 : value1;
                    }
                    value2 = value7;
                } while (value1 >= value10);
            done10:;
                store<U32>(value7, 0, value10);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 112, word1);
        goto done3;
    }
    value1 = load<U32>(value5, 96);
    word0 = value1;
    if (word0 <= 127u) {
        word0 = load<U32>(value5, 108);
        word0 = (word0 + (load<U32>(value5, 100) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value5, 96, (value1 + 1u));
        value4 = value3 + (value1 * 728u);
        goto done3;
    }
    value4 = allocblock(93184u);
    value1 = load<U32>(value5, 104);
    word0 = value1;
    value2 = load<U32>(value5, 100);
    value7 = value2 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value5, 108);
        goto done13;
    }
    value3 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value7);
    value6 = load<U32>(value5, 108);
    value3 = allocblock((value1 << 2));
    copydest = copymemory(value3, value6, (value2 << 2));
    freeblock(value6);
    store<U32>(value5, 108, copydest);
    store<U32>(value5, 104, value1);
done13:;
    store<U32>((value3 + (value2 << 2)), 0u, value4);
    store<U32>(value5, 96, 1u);
    store<U32>(value5, 100, value7);
done3:;
    store<U32>(input, 72, value4);
    store<U32>(value4, 8, 0u);
    store<U32>(value4, 0, input);
    word0 = load<U32>(input, 0);
    value1 = load<U32>(word0, 1344);
    store<U8>(value4, 724, 0u);
    store<U8>(value4, 676, 0u);
    store<U8>(value4, 14, 0u);
    store<U16>(value4, 12, 0u);
    store<U32>(value4, 8, value1);
    store<U64>(value4, 16, 0ull);
    store<U64>(value4, 24, 0ull);
    store<U8>(value4, 32, 0u);
    store<U8>(input, 57, (U32(load<U8>(input, 57)) | 4u));
    value4 = load<U32>(input, 72);
    value2 = load<U32>(input, 0);
    value7 = load<U32>(value2, 128);
    store<U16>(value4, 4, value7);
    value1 = load<U32>(value2, 132);
    word0 = value1;
    value6 = value7 + 1u;
    if (word0 >= value6) {
        value1 = load<U32>(value2, 136);
        goto done16;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value6);
    value8 = load<U32>(value2, 136);
    value1 = allocblock((value3 << 2));
    value5 = copymemory(value1, value8, (value7 << 2));
    freeblock(value8);
    store<U32>(value2, 136, value5);
    store<U32>(value2, 132, value3);
done16:;
    store<U32>((value1 + (value7 << 2)), 0u, value4);
    store<U32>(value2, 128, value6);
    word0 = load<U32>(input, 72);
done2:;
    return word0;
}

// 原函式 1245
void owners1245(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    U32 copydest;
    U64 value10 = 0, wide0;
    frame = clientmem::pushframe(48);
    store<U64>(arg1, 4, 0ull);
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value8 = load<U32>(4655524u, 0);
    if (value8) {
        do {
            value6 = value2 + 1u;
            value3 = load<U32>(arg1, 4);
            word1 = value3;
            if (value2 < word1) {
                value3 = load<U32>(arg1, 8);
                goto done6;
            }
            value3 = value3 ? (value3 << 1) : 5u;
            do {
                value4 = value3;
                value3 = value4 << 1;
            } while (value2 >= value4);
            value7 = load<U32>(arg1, 8);
            value3 = allocblock((value4 * 12u));
            copydest = copymemory(value3, value7, (value2 * 12u));
            freeblock(value7);
            store<U32>(arg1, 8, copydest);
            store<U32>(arg1, 4, value4);
        done6:;
            value2 = value3 + (value2 * 12u);
            store<U8>(value2, 8, 0u);
            store<U8>(value2, 0, 0u);
            store<U32>(arg1, 0, value6);
            value2 = value6;
            word0 = value2;
        } while (word0 != value8);
        goto done3;
    }
    store<U32>(arg1, 0, 0u);
done3:;
    owners841();
    value4 = load<U32>(4655480u, 0);
    word0 = value4;
    if (!word0) {
        value6 = load<U32>(arg2, 0);
        value3 = load<U32>(arg2, 4);
        goto done9;
    }
    value10 = load<U64>(arg2, 0);
    value3 = U32((value10 >> (32ull & 63)));
    value6 = U32(value10);
    arg2 = 4655480u;
    do {
        value10 = load<U64>(value4, 16);
        value2 = U32((value10 >> (32ull & 63)));
        value7 = U32(value2 > value3) ? value3 : value2;
        if (value7) {
            value7 = comparebytes(U32(value10), value6, value7);
            if (value7) goto done12;
        }
        value7 = 0u;
        if (value2 == value3) goto done12;
        value7 = U32(U32(value2 < value3) ? 4294967295u : 1u);
    done12:;
        value2 = S32(value7) < 0;
        arg2 = value2 ? arg2 : value4;
        value4 = load<U32>((value2 ? (value4 + 4u) : value4), 0u);
    } while (value4);
    if (arg2 == 4655480u) goto done9;
    value10 = load<U64>(arg2, 16);
    arg2 = U32((value10 >> (32ull & 63)));
    value2 = U32(arg2 < value3) ? arg2 : value3;
    if (value2) {
        value2 = comparebytes(value6, U32(value10), value2);
        if (value2) goto done15;
    }
    if (arg2 > value3) goto done9;
    goto done14;
done15:;
    if (S32(value2) < 0) goto done9;
done14:;
    owners841();
    strings788(369295u, (frame + 32u), (frame + 44u));
    arg2 = load<U32>(frame, 32);
    if (arg2) {
        recordwriters1543((U64(arg2) | ((U64((load<U32>(frame, 44) - arg2))) << (32ull & 63))), arg1);
        store<U32>(frame, 40, 0u);
        store<U64>(frame, 32, 0ull);
        arg2 = frame + 32u;
        reservetext(arg2, (value3 + 6u));
        value2 = 4418320u;
        value4 = 16u;
        word0 = appendcstring(arg2, 423588u);
        word0 = appendtextbytes(word0, value6, value3);
        value3 = appendcstring(word0, 423639u);
        word0 = load<U32>(value3, 4);
        arg2 = load<U8>(value3, 11);
        word1 = arg2;
        arg2 = S32(S8(arg2)) < 0;
        wide0 = (U64((arg2 ? word0 : word1))) << (32ull & 63);
        word1 = load<U32>(value3, 0);
        value10 = wide0 | (U64((arg2 ? word1 : value3)));
        value6 = U32((value10 >> (32ull & 63)));
        word0 = value6;
        if (!word0) {
            do {
                arg2 = value2;
                if (value4 < 4u) goto done21;
                value2 = value4 + load<U32>(arg2, 0);
                word0 = value2;
                if ((comparebytes((word0 - 4u), 369304u, 4u))) goto done21;
                if (value4 >= 14u) {
                    if (!(comparebytes((value2 - 14u), 369280u, 14u))) goto done21;
                }
                recordwriters1543(load<U64>(arg2, 8), arg1);
            done21:;
                value2 = arg2 + 16u;
                value4 = load<U32>(arg2, 20);
            } while (value4);
            goto done18;
        }
        value7 = U32(value10);
        do {
            arg2 = value2;
            if (value4 < value6) goto done24;
            value2 = load<U32>(arg2, 0);
            word0 = value2;
            if (comparebytes(word0, value7, value6)) goto done24;
            if (value4 < 4u) goto done24;
            value2 = value2 + value4;
            word0 = value2;
            if ((comparebytes((word0 - 4u), 369304u, 4u))) goto done24;
            if (value4 >= 14u) {
                if (!(comparebytes((value2 - 14u), 369280u, 14u))) goto done24;
            }
            recordwriters1543(load<U64>(arg2, 8), arg1);
        done24:;
            value2 = arg2 + 16u;
            value4 = load<U32>(arg2, 20);
        } while (value4);
    done18:;
        textview{value3}.release();
        clientmem::popframe(frame, 48);
        return;
    }
    store<U32>(frame, 16, 369295u);
    browserhooks436(377788u, (frame + 16u));
    __builtin_trap();
done9:;
    owners841();
    store<U32>(frame, 4, value6);
    store<U32>(frame, 0, value3);
    browserhooks436(398877u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1258
void owners1258(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    store<F32>(arg1, 4, load<F32>(arg2, 4));
    word0 = owners516((arg1 + 8u), (arg2 + 8u));
    store<U8>(arg1, 436, U32(load<U8>(arg2, 436)));
    store<U8>(arg1, 437, U32(load<U8>(arg2, 437)));
    store<U8>(arg1, 438, U32(load<U8>(arg2, 438)));
    store<U8>(arg1, 439, U32(load<U8>(arg2, 439)));
    store<U8>(arg1, 440, U32(load<U8>(arg2, 440)));
    store<U8>(arg1, 441, U32(load<U8>(arg2, 441)));
    store<U8>(arg1, 442, U32(load<U8>(arg2, 442)));
    store<U8>(arg1, 443, U32(load<U8>(arg2, 443)));
    store<U8>(arg1, 444, U32(load<U8>(arg2, 444)));
    store<U8>(arg1, 445, U32(load<U8>(arg2, 445)));
    store<U32>(arg1, 448, load<U32>(arg2, 448));
    if (arg1 == arg2) goto done2;
    freeblock(load<U32>(arg1, 464));
    store<U32>(arg1, 464, 0u);
    store<U64>(arg1, 456, 0ull);
    value2 = load<U32>(arg2, 464);
    if (value2) {
        store<U32>(arg1, 456, load<U32>(arg2, 456));
        value6 = load<U32>(arg2, 460);
        store<U32>(arg1, 464, value2);
        store<U32>(arg1, 460, value6);
        store<U32>(arg2, 464, 0u);
        store<U64>(arg2, 456, 0ull);
        goto done3;
    }
    value7 = load<U32>(arg2, 456);
    if (!value7) {
        store<U64>(arg2, 456, 0ull);
        store<U32>(arg2, 464, 0u);
        goto done3;
    }
    value4 = arg2 + 472u;
    value5 = arg1 + 472u;
    value2 = 0u;
    if ((value7 - 1u) >= 3u) {
        value8 = value7 & 4294967292u;
        do {
            value3 = value2 << 3;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value9 = value3 | 8u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value9 = value3 | 16u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value3 = value3 | 24u;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value8);
    }
    value3 = value7 & 3u;
    if (value3) {
        do {
            value8 = value2 << 3;
            store<U64>((value5 + value8), 0u, (load<U64>((value4 + value8), 0u)));
            ++value2;
            ++value6;
            word0 = value6;
        } while (word0 != value3);
    }
    store<U32>(arg1, 456, value7);
    store<U64>(arg2, 456, 0ull);
    store<U32>(arg2, 464, 0u);
done3:;
    freeblock(load<U32>(arg1, 520));
    store<U32>(arg1, 520, 0u);
    store<U64>(arg1, 512, 0ull);
    value2 = load<U32>(arg2, 520);
    if (value2) {
        store<U32>(arg1, 512, load<U32>(arg2, 512));
        value6 = load<U32>(arg2, 516);
        store<U32>(arg1, 520, value2);
        store<U32>(arg1, 516, value6);
        store<U32>(arg2, 520, 0u);
        store<U64>(arg2, 512, 0ull);
        goto done10;
    }
    value7 = load<U32>(arg2, 512);
    if (!value7) {
        store<U64>(arg2, 512, 0ull);
        store<U32>(arg2, 520, 0u);
        goto done10;
    }
    value4 = arg2 + 528u;
    value5 = arg1 + 528u;
    value6 = 0u;
    value2 = 0u;
    if ((value7 - 1u) >= 3u) {
        value8 = value7 & 4294967292u;
        do {
            value3 = value2 << 3;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value9 = value3 | 8u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value9 = value3 | 16u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value3 = value3 | 24u;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value8);
    }
    value3 = value7 & 3u;
    if (value3) {
        do {
            value8 = value2 << 3;
            store<U64>((value5 + value8), 0u, (load<U64>((value4 + value8), 0u)));
            ++value2;
            ++value6;
            word0 = value6;
        } while (word0 != value3);
    }
    store<U32>(arg1, 512, value7);
    store<U64>(arg2, 512, 0ull);
    store<U32>(arg2, 520, 0u);
done10:;
    freeblock(load<U32>(arg1, 576));
    store<U32>(arg1, 576, 0u);
    store<U64>(arg1, 568, 0ull);
    value2 = load<U32>(arg2, 576);
    if (value2) {
        store<U32>(arg1, 568, load<U32>(arg2, 568));
        value6 = load<U32>(arg2, 572);
        store<U32>(arg1, 576, value2);
        store<U32>(arg1, 572, value6);
        store<U32>(arg2, 576, 0u);
        store<U64>(arg2, 568, 0ull);
        goto done2;
    }
    value7 = load<U32>(arg2, 568);
    if (!value7) goto done18;
    value4 = arg2 + 584u;
    value5 = arg1 + 584u;
    value6 = 0u;
    value2 = 0u;
    if ((value7 - 1u) >= 3u) {
        value8 = value7 & 4294967292u;
        do {
            value3 = value2 << 3;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value9 = value3 | 8u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value9 = value3 | 16u;
            store<U64>((value5 + value9), 0u, (load<U64>((value4 + value9), 0u)));
            value3 = value3 | 24u;
            store<U64>((value5 + value3), 0u, (load<U64>((value3 + value4), 0u)));
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != value8);
    }
    value3 = value7 & 3u;
    if (!value3) goto done18;
    do {
        value8 = value2 << 3;
        store<U64>((value5 + value8), 0u, (load<U64>((value4 + value8), 0u)));
        ++value2;
        ++value6;
        word0 = value6;
    } while (word0 != value3);
done18:;
    store<U32>(arg1, 568, value7);
    store<U64>(arg2, 568, 0ull);
    store<U32>(arg2, 576, 0u);
done2:;
    store<F32>(arg1, 624, load<F32>(arg2, 624));
}

// 原函式 1266
void owners1266(U32 input) {
    textview{input, 68}.release();
    textview{input, 20}.release();
}

// 原函式 1275
void movetextvalue(U32 dest, U32 src) {
    // 鍵直接移交；帶標記的值由原複製與解構函式處理。
    flatset::movetext(dest, src);
    const U32 value = src + 16u;
    browserhooks450(dest + 16u, value);
    owners420(value);
    textview{src}.release();
}

// 原函式 1278
void owners1278(U32 arg1, F32 arg2, F32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, word0;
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
    value6 = arg1 + 300u;
    store<U32>(value6, 0, (arg1 + 268u));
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
    browserhooks380(value6, (frame + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done4;
        value7 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value7 - 1u));
        if (value7 != 1u) goto done4;
        indirect371((value3 + 4u));
        freeblock(value3);
    done4:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U32>(frame, 4, 3248488448u);
    arg3 = arg2 + arg3;
    store<F32>(frame, 0, arg3);
    recordwriters387(arg1);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value6, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done8;
        value7 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value7 - 1u));
        if (value7 != 1u) goto done8;
        indirect371((value3 + 4u));
        freeblock(value3);
    done8:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    recordwriters387(arg1);
    value3 = browserhooks421(value5, 2u);
    store<U64>(value3, 8, (U64(U32(__builtin_bit_cast(U32, arg3))) | 4728779608739020800ull));
    store<U32>(value3, 4, 0u);
    store<F32>(value3, 0, (arg3 + -10.0f));
    store<U8>(frame, 0, 2u);
    browserhooks380(value6, frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done12;
        value7 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value7 - 1u));
        if (value7 != 1u) goto done12;
        indirect371((value3 + 4u));
        freeblock(value3);
    done12:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U32>(frame, 4, 1101004800u);
    store<F32>(frame, 0, arg2);
    recordwriters387(arg1);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value6, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done16;
        value7 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value7 - 1u));
        if (value7 != 1u) goto done16;
        indirect371((value3 + 4u));
        freeblock(value3);
    done16:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    recordwriters387(arg1);
    value5 = browserhooks421(value5, 2u);
    store<U64>(value5, 8, (U64(U32(__builtin_bit_cast(U32, arg2))) | 13952151645593796608ull));
    store<U32>(value5, 4, 0u);
    store<F32>(value5, 0, (arg2 + -10.0f));
    store<U8>(frame, 0, 2u);
    browserhooks380(value6, frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    if (load<U8>(arg1, 416)) {
        value5 = load<U32>(arg1, 408);
        if (!value5) goto done20;
        value3 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value3 - 1u));
        if (value3 != 1u) goto done20;
        indirect371((value5 + 4u));
        freeblock(value5);
    done20:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value5 = load<U32>(arg1, 420);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value5 = load<U32>(arg1, 304);
    if (!value5) goto done23;
    word0 = (value5 + load<U32>(value6, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done23;
    recordwriters387(arg1);
    store<U8>(frame, 0, 5u);
    browserhooks380(value6, frame);
done23:;
    if (load<U8>(arg1, 416)) {
        value6 = load<U32>(arg1, 408);
        if (!value6) goto done25;
        value5 = load<U32>(value6, 0);
        store<U32>(value6, 0, (value5 - 1u));
        if (value5 != 1u) goto done25;
        indirect371((value6 + 4u));
        freeblock(value6);
    done25:;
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

// 原函式 1285
void owners1285(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(16);
    value5 = arg2 + 408u;
    if (!load<U8>(arg2, 416)) {
        owners471((frame + 8u), arg2, 0u);
        if (!load<U8>(arg2, 416)) goto done3;
        value3 = load<U32>(value5, 0);
        if (!value3) goto done3;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done3;
        indirect371((value3 + 4u));
        freeblock(value3);
    done3:;
        value3 = load<U32>(frame, 8);
        store<U32>(frame, 8, 0u);
        store<U32>(arg2, 408, value3);
        value3 = U32(load<U16>(frame, 12));
        store<U8>(arg2, 416, 1u);
        store<U16>(arg2, 412, value3);
    }
    arg2 = indirect1091(frame, value5, arg3);
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, 0u);
    store<U32>(arg1, 4, arg3);
    store<U32>(arg2, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 1290
void owners1290(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1, word2, word3;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F64 value28 = 0, value29 = 0, value30 = 0, value31 = 0, decimal0, decimal1;
    if (!arg2) goto done2;
repeat3:;
    value14 = U32(load<U8>(arg1, 16));
    if (value11) goto done5;
    if (!value14) goto done5;
    value17 = load<F64>(arg1, 40);
    value16 = load<F64>(arg1, 56);
    value19 = load<F64>(arg1, 24);
    value3 = arg2;
    do {
        word0 = value3;
        value2 = load<U32>(value3, 32);
        if (value2) {
            word1 = value2;
            goto done7;
        }
        value18 = (load<F64>(value3, 8) - value19) * value16;
        if (__builtin_fabs(value18) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(value18);
            goto done8;
        }
        word1 = 2147483648u;
    done8:;
        value2 = word1;
        value2 = (word1 | (value2 << 8)) & 16711935u;
        value2 = ((value2 << 4) | value2) & 252645135u;
        value2 = ((value2 << 2) | value2) & 858993459u;
        word1 = ((value2 << 1) | value2) & 1431655765u;
        value18 = value16 * (load<F64>(value3, 16) - value17);
        if (__builtin_fabs(value18) < 2147483648.0) {
            word2 = __builtin_wasm_trunc_s_i32_f64(value18);
            goto done10;
        }
        word2 = 2147483648u;
    done10:;
        value2 = word2;
        value2 = (word2 | (value2 << 8)) & 16711935u;
        value2 = ((value2 << 4) | value2) & 252645135u;
        value2 = ((value2 << 2) | value2) & 858993459u;
        word1 = word1 | (((value2 << 2) | (value2 << 1)) & 2863311530u);
    done7:;
        store<U32>(word0, 32, word1);
        store<U32>(value3, 36, load<U32>(value3, 24));
        word0 = value3;
        value3 = load<U32>(value3, 28);
        store<U32>(word0, 40, value3);
    } while (arg2 != value3);
    store<U32>(load<U32>(arg2, 36), 40u, 0u);
    store<U32>(arg2, 36, 0u);
    value10 = 1u;
    value2 = arg2;
    do {
        value13 = 0u;
        value5 = 0u;
        value6 = 0u;
        do {
            value15 = value13;
            value13 = value15 + 1u;
            value4 = 0u;
            value3 = value2;
            do {
                ++value4;
                value3 = load<U32>(value3, 40);
                word0 = value3;
                if (!word0) goto done15;
            } while (value4 != value10);
            value7 = value2;
            value4 = value10;
            word0 = value3;
            goto done14;
        done15:;
            value7 = value2;
            word0 = 0u;
        done14:;
            value2 = word0;
            value8 = value10;
        repeat17:;
            if (S32(value4) > 0) goto done22;
            if (S32(value8) <= 0) goto done20;
            if (!value2) goto done20;
            if (value4) goto done22;
            value3 = load<U32>(value2, 40);
            value4 = 0u;
            word0 = value8 - 1u;
            goto done21;
        done22:;
            if (!value8) goto done19;
            if (!value2) goto done19;
            word0 = load<U32>(value7, 32);
            if (S32(word0) <= S32(load<U32>(value2, 32))) goto done19;
            value3 = load<U32>(value2, 40);
            word0 = value8 - 1u;
        done21:;
            value8 = word0;
            value9 = value7;
            word0 = value2;
            goto done18;
        done20:;
        } while (value2);
        store<U32>(value5, 40, 0u);
        value10 = value10 << 1;
        value2 = value6;
    } while (value15);
    word0 = 0u;
    goto done4;
done19:;
    --value4;
    value9 = load<U32>(value7, 40);
    value3 = value2;
    word0 = value7;
done18:;
    value12 = word0;
    value2 = word0;
    if (value5) {
        store<U32>(value5, 40, value12);
        value2 = value6;
    }
    store<U32>(value12, 36, value5);
    value6 = value2;
    value7 = value9;
    value2 = value3;
    value5 = value12;
    goto repeat17;
done5:;
    word0 = 1u;
done4:;
    value3 = word0;
repeat24:;
    if (!value3) {
        value14 = U32(load<U8>(arg1, 16));
        value3 = 1u;
        goto repeat24;
    }
    value29 = load<F64>(arg1, 40);
    value24 = load<F64>(arg1, 56);
    value27 = load<F64>(arg1, 24);
    value4 = arg2;
repeat28:;
    value7 = value4;
    value2 = load<U32>(value7, 24);
    word0 = value2;
    value4 = load<U32>(value4, 28);
    word1 = value4;
    if (word0 == word1) goto done2;
    value16 = load<F64>(value7, 16);
    value19 = load<F64>(value2, 16);
    value18 = load<F64>(value4, 8);
    value17 = load<F64>(value7, 8);
    value22 = load<F64>(value4, 16);
    value23 = load<F64>(value2, 8);
    value20 = ((value16 - value19) * (value18 - value17)) - ((value22 - value16) * (value17 - value23));
    if (value14) {
        if (value20 >= 0.0) goto done29;
        value3 = value4 + 16u;
        value5 = value2 + 16u;
        value6 = value7 + 16u;
        value10 = value4 + 8u;
        value12 = value7 + 8u;
        value8 = U32(value17 < value18) ? value10 : value12;
        value13 = value2 + 8u;
        word2 = value23 < load<F64>(value8, 0);
        value20 = ((load<F64>((word2 ? value8 : value13), 0u)) - value27) * value24;
        if (__builtin_fabs(value20) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value20);
            goto done32;
        }
        word0 = 2147483648u;
    done32:;
        value8 = word0;
        value9 = U32(value16 < value22) ? value3 : value6;
        word3 = value19 < load<F64>(value9, 0);
        value20 = value24 * ((load<F64>((word3 ? value9 : value5), 0u)) - value29);
        if (__builtin_fabs(value20) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value20);
            goto done34;
        }
        word0 = 2147483648u;
    done34:;
        value9 = word0;
        value10 = U32(value17 > value18) ? value10 : value12;
        word2 = load<F64>(value10, 0) < value23;
        value20 = ((load<F64>((word2 ? value10 : value13), 0u)) - value27) * value24;
        if (__builtin_fabs(value20) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value20);
            goto done36;
        }
        word0 = 2147483648u;
    done36:;
        value10 = word0;
        value3 = U32(value16 > value22) ? value3 : value6;
        word3 = load<F64>(value3, 0) < value19;
        value20 = value24 * ((load<F64>((word3 ? value3 : value5), 0u)) - value29);
        if (__builtin_fabs(value20) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value20);
            goto done38;
        }
        word0 = 2147483648u;
    done38:;
        value5 = word0;
        value3 = load<U32>(value7, 40);
        word0 = value3;
        if (!word0) goto done40;
        value6 = ((value9 << 8) | value9) & 16711935u;
        value6 = ((value6 << 4) | value6) & 252645135u;
        value6 = ((value6 << 2) | value6) & 858993459u;
        word0 = ((value6 << 2) | (value6 << 1)) & 2863311530u;
        value6 = ((value8 << 8) | value8) & 16711935u;
        value6 = ((value6 << 4) | value6) & 252645135u;
        value6 = ((value6 << 2) | value6) & 858993459u;
        value6 = word0 | (((value6 << 1) | value6) & 1431655765u);
        do {
            if (S32(load<U32>(value3, 32)) > S32(value6)) goto done40;
            if (value2 == value3) goto done42;
            if (value3 == value4) goto done42;
            value20 = load<F64>(value3, 8);
            value26 = value18 - value20;
            value21 = load<F64>(value3, 16);
            value30 = value19 - value21;
            decimal0 = value26 * value30;
            value25 = value23 - value20;
            decimal1 = value25;
            value28 = value22 - value21;
            if (!U32(decimal0 >= (decimal1 * value28))) goto done42;
            decimal0 = value25;
            value25 = value16 - value21;
            decimal0 = decimal0 * value25;
            value31 = value17 - value20;
            if (!U32(decimal0 >= (value31 * value30))) goto done42;
            if (!U32((value31 * value28) >= (value26 * value25))) goto done42;
            value8 = load<U32>(value3, 24);
            decimal0 = value21 - load<F64>(value8, 16);
            value9 = load<U32>(value3, 28);
            decimal0 = decimal0 * (load<F64>(value9, 8) - value20);
            decimal1 = load<F64>(value9, 16) - value21;
            if ((decimal0 - (decimal1 * (value20 - load<F64>(value8, 8)))) >= 0.0) goto done29;
        done42:;
            value3 = load<U32>(value3, 40);
        } while (value3);
    done40:;
        value3 = load<U32>(value7, 36);
        word0 = value3;
        if (!word0) goto done30;
        value5 = ((value5 << 8) | value5) & 16711935u;
        value5 = ((value5 << 4) | value5) & 252645135u;
        value5 = ((value5 << 2) | value5) & 858993459u;
        word0 = ((value5 << 2) | (value5 << 1)) & 2863311530u;
        value5 = ((value10 << 8) | value10) & 16711935u;
        value5 = ((value5 << 4) | value5) & 252645135u;
        value5 = ((value5 << 2) | value5) & 858993459u;
        value5 = word0 | (((value5 << 1) | value5) & 1431655765u);
        do {
            if (S32(load<U32>(value3, 32)) < S32(value5)) goto done30;
            if (value2 == value3) goto done44;
            if (value3 == value4) goto done44;
            value20 = load<F64>(value3, 8);
            value26 = value18 - value20;
            value21 = load<F64>(value3, 16);
            value30 = value19 - value21;
            decimal0 = value26 * value30;
            value25 = value23 - value20;
            decimal1 = value25;
            value28 = value22 - value21;
            if (!U32(decimal0 >= (decimal1 * value28))) goto done44;
            decimal0 = value25;
            value25 = value16 - value21;
            decimal0 = decimal0 * value25;
            value31 = value17 - value20;
            if (!U32(decimal0 >= (value31 * value30))) goto done44;
            if (!U32((value31 * value28) >= (value26 * value25))) goto done44;
            value6 = load<U32>(value3, 24);
            decimal0 = value21 - load<F64>(value6, 16);
            value8 = load<U32>(value3, 28);
            decimal0 = decimal0 * (load<F64>(value8, 8) - value20);
            decimal1 = load<F64>(value8, 16) - value21;
            if ((decimal0 - (decimal1 * (value20 - load<F64>(value6, 8)))) >= 0.0) goto done29;
        done44:;
            value3 = load<U32>(value3, 36);
        } while (value3);
        goto done30;
    }
    if (value20 >= 0.0) goto done29;
    value3 = load<U32>(value4, 28);
    word0 = value3;
    if (word0 == value2) goto done30;
    do {
        value20 = load<F64>(value3, 8);
        value26 = value18 - value20;
        value21 = load<F64>(value3, 16);
        value30 = value19 - value21;
        decimal0 = value26 * value30;
        value25 = value23 - value20;
        decimal1 = value25;
        value28 = value22 - value21;
        if (!U32(decimal0 >= (decimal1 * value28))) goto done46;
        decimal0 = value25;
        value25 = value16 - value21;
        decimal0 = decimal0 * value25;
        value31 = value17 - value20;
        if (!U32(decimal0 >= (value31 * value30))) goto done46;
        if (!U32((value31 * value28) >= (value26 * value25))) goto done46;
        value5 = load<U32>(value3, 24);
        decimal0 = value21 - load<F64>(value5, 16);
        value6 = load<U32>(value3, 28);
        decimal0 = decimal0 * (load<F64>(value6, 8) - value20);
        decimal1 = load<F64>(value6, 16) - value21;
        if ((decimal0 - (decimal1 * (value20 - load<F64>(value5, 8)))) >= 0.0) goto done29;
    done46:;
        value3 = load<U32>(value3, 28);
        word0 = value3;
    } while (word0 != value2);
done30:;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    arg2 = load<U32>(arg1, 0);
    value9 = arg2 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value8 = load<U32>(arg1, 8);
        goto done47;
    }
    value5 = value3 ? (value3 << 1) : 16u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value3 < value9);
    value5 = load<U32>(arg1, 8);
    value8 = allocblock((value3 << 2));
    value6 = copymemory(value8, value5, (arg2 << 2));
    freeblock(value5);
    store<U32>(arg1, 8, value6);
    store<U32>(arg1, 4, value3);
done47:;
    store<U32>((value8 + (arg2 << 2)), 0u, load<U32>(value2, 0));
    store<U32>(arg1, 0, value9);
    value5 = arg2 + 2u;
    word0 = value5;
    if (word0 <= value3) {
        value6 = value8;
        goto done50;
    }
    value2 = value3 ? (value3 << 1) : 16u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value5);
    value6 = allocblock((value3 << 2));
    value2 = copymemory(value6, value8, (value9 << 2));
    freeblock(value8);
    store<U32>(arg1, 8, value2);
    store<U32>(arg1, 4, value3);
done50:;
    store<U32>((value6 + (value9 << 2)), 0u, load<U32>(value7, 0));
    store<U32>(arg1, 0, value5);
    value8 = arg2 + 3u;
    word0 = value8;
    if (word0 <= value3) {
        value2 = value6;
        goto done53;
    }
    value2 = value3 ? (value3 << 1) : 16u;
    do {
        arg2 = value2;
        value2 = arg2 << 1;
    } while (arg2 < value8);
    value2 = allocblock((arg2 << 2));
    value3 = copymemory(value2, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, arg2);
done53:;
    store<U32>((value2 + (value5 << 2)), 0u, load<U32>(value4, 0));
    store<U32>(arg1, 0, value8);
    arg2 = load<U32>(value7, 28);
    store<U32>(arg2, 24, load<U32>(value7, 24));
    store<U32>(load<U32>(value7, 24), 28u, arg2);
    arg2 = load<U32>(value7, 36);
    if (arg2) {
        store<U32>(arg2, 40, load<U32>(value7, 40));
    }
    value2 = load<U32>(value7, 40);
    if (value2) {
        store<U32>(value2, 36, arg2);
    }
    arg2 = load<U32>(value4, 28);
    goto done27;
done29:;
    if (arg2 != value4) goto repeat28;
    if (!value11) {
        value2 = arg2;
        value3 = value2;
        word0 = value3;
    repeat60:;
        value11 = 0u;
        arg2 = load<U32>(value3, 28);
        word0 = arg2;
        if (load<U8>(value3, 44)) goto done61;
        value4 = load<U32>(value3, 24);
        value16 = load<F64>(value3, 8);
        value19 = load<F64>(arg2, 8);
        word0 = value16 == value19;
        value18 = load<F64>(arg2, 16);
        decimal1 = value18;
        value17 = load<F64>(value3, 16);
        if (word0 & U32(decimal1 == value17)) goto done62;
        decimal0 = (value17 - load<F64>(value4, 16)) * (value19 - value16);
        if ((decimal0 - ((value18 - value17) * (value16 - load<F64>(value4, 8)))) == 0.0) goto done62;
        word0 = arg2;
        goto done61;
    done62:;
        store<U32>(arg2, 24, value4);
        value2 = load<U32>(value3, 24);
        store<U32>(value2, 28, arg2);
        value4 = load<U32>(value3, 36);
        if (value4) {
            store<U32>(value4, 40, load<U32>(value3, 40));
        }
        value3 = load<U32>(value3, 40);
        if (value3) {
            store<U32>(value3, 36, value4);
        }
        value11 = 1u;
        word0 = value11;
        if (!(arg2 == value2)) {
            word0 = value2;
        done61:;
            value3 = word0;
            if (value11) goto repeat60;
            if (value2 != value3) goto repeat60;
            arg2 = value2;
            word0 = 1u;
        }
        value11 = word0;
        if (arg2) goto repeat3;
        goto done2;
    }
    if (value11 != 1u) goto done26;
    value2 = arg2;
repeat65:;
    value3 = load<U32>(value2, 28);
    value5 = 0u;
    if (load<U8>(value2, 44)) {
        value2 = value3;
        goto done67;
    }
    value4 = load<U32>(value2, 24);
    value16 = load<F64>(value2, 8);
    value19 = load<F64>(value3, 8);
    word0 = value16 == value19;
    value18 = load<F64>(value3, 16);
    decimal1 = value18;
    value17 = load<F64>(value2, 16);
    if (word0 & U32(decimal1 == value17)) goto done69;
    decimal0 = (value17 - load<F64>(value4, 16)) * (value19 - value16);
    if ((decimal0 - ((value18 - value17) * (value16 - load<F64>(value4, 8)))) == 0.0) goto done69;
    value2 = value3;
    goto done67;
done69:;
    store<U32>(value3, 24, value4);
    arg2 = load<U32>(value2, 24);
    store<U32>(arg2, 28, value3);
    value4 = load<U32>(value2, 36);
    if (value4) {
        store<U32>(value4, 40, load<U32>(value2, 40));
    }
    value2 = load<U32>(value2, 40);
    if (value2) {
        store<U32>(value2, 36, value4);
    }
    value5 = 1u;
    value4 = value3;
    value2 = arg2;
    word1 = value2;
    if (!(value3 == word1)) {
    done67:;
        if (value5) goto repeat65;
        value3 = arg2;
        value4 = value3;
        word0 = value4;
        if (value2 != value3) goto repeat65;
    }
repeat72:;
    arg2 = load<U32>(value3, 24);
    value16 = load<F64>(arg2, 8);
    decimal0 = value16;
    value2 = load<U32>(value3, 28);
    value5 = load<U32>(value2, 28);
    value17 = load<F64>(value5, 8);
    if (decimal0 != value17) goto done74;
    decimal0 = load<F64>(arg2, 16);
    if (decimal0 != load<F64>(value5, 16)) goto done74;
    value5 = value3;
    goto done73;
done74:;
    if (!recordreaders2516(arg2, value3, value2, value5)) {
        value5 = value3;
        goto done73;
    }
    value19 = load<F64>(value5, 16);
    value18 = load<F64>(arg2, 16);
    value24 = value19 - value18;
    value2 = load<U32>(arg2, 24);
    value22 = load<F64>(value2, 16);
    value6 = load<U32>(arg2, 28);
    value20 = load<F64>(value6, 8);
    value29 = value20 - value16;
    decimal0 = (value18 - value22) * value29;
    value21 = load<F64>(value6, 16);
    value27 = value21 - value18;
    decimal1 = value27;
    value23 = load<F64>(value2, 8);
    if ((decimal0 - (decimal1 * (value16 - value23))) < 0.0) {
        if (!U32(((value24 * (value20 - value17)) - ((value21 - value19) * (value17 - value16))) >= 0.0)) {
            value5 = value3;
            goto done73;
        }
        if ((((value22 - value18) * (value17 - value23)) - ((value19 - value22) * (value23 - value16))) >= 0.0) goto done76;
        value5 = value3;
        goto done73;
    }
    if (((value24 * (value23 - value17)) - ((value22 - value19) * (value17 - value16))) < 0.0) goto done76;
    if (((value27 * (value17 - value20)) - ((value19 - value21) * value29)) < 0.0) goto done76;
    value5 = value3;
    goto done73;
done76:;
    value24 = value18 - value19;
    value2 = load<U32>(value5, 24);
    value22 = load<F64>(value2, 16);
    value6 = load<U32>(value5, 28);
    value20 = load<F64>(value6, 8);
    value29 = value20 - value17;
    decimal0 = (value19 - value22) * value29;
    value21 = load<F64>(value6, 16);
    value27 = value21 - value19;
    decimal1 = value27;
    value23 = load<F64>(value2, 8);
    if ((decimal0 - (decimal1 * (value17 - value23))) < 0.0) {
        if (!U32(((value24 * (value20 - value16)) - ((value21 - value18) * (value16 - value17))) >= 0.0)) {
            value5 = value3;
            goto done73;
        }
        if ((((value22 - value19) * (value16 - value23)) - ((value18 - value22) * (value23 - value17))) >= 0.0) goto done79;
        value5 = value3;
        goto done73;
    }
    if (((value24 * (value23 - value16)) - ((value22 - value18) * (value16 - value17))) < 0.0) goto done79;
    if (((value27 * (value16 - value20)) - ((value18 - value21) * value29)) < 0.0) goto done79;
    value5 = value3;
    goto done73;
done79:;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value7 = load<U32>(arg1, 0);
    value9 = value7 + 1u;
    word1 = value9;
    if (word0 >= word1) {
        value8 = load<U32>(arg1, 8);
        goto done82;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value9);
    value4 = load<U32>(arg1, 8);
    value8 = allocblock((value2 << 2));
    value6 = copymemory(value8, value4, (value7 << 2));
    freeblock(value4);
    store<U32>(arg1, 8, value6);
    store<U32>(arg1, 4, value2);
done82:;
    store<U32>((value8 + (value7 << 2)), 0u, load<U32>(arg2, 0));
    store<U32>(arg1, 0, value9);
    value10 = value7 + 2u;
    word0 = value10;
    if (word0 <= value2) {
        value6 = value8;
        goto done85;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (value2 < value10);
    value6 = allocblock((value2 << 2));
    arg2 = copymemory(value6, value8, (value9 << 2));
    freeblock(value8);
    store<U32>(arg1, 8, arg2);
    store<U32>(arg1, 4, value2);
done85:;
    store<U32>((value6 + (value9 << 2)), 0u, load<U32>(value3, 0));
    store<U32>(arg1, 0, value10);
    value7 = value7 + 3u;
    if (value7 <= value2) {
        value4 = value6;
        goto done88;
    }
    value4 = value2 ? (value2 << 1) : 16u;
    do {
        arg2 = value4;
        value4 = arg2 << 1;
    } while (arg2 < value7);
    value4 = allocblock((arg2 << 2));
    value2 = copymemory(value4, value6, (value10 << 2));
    freeblock(value6);
    store<U32>(arg1, 8, value2);
    store<U32>(arg1, 4, arg2);
done88:;
    store<U32>((value4 + (value10 << 2)), 0u, load<U32>(value5, 0));
    store<U32>(arg1, 0, value7);
    arg2 = load<U32>(value3, 28);
    store<U32>(arg2, 24, load<U32>(value3, 24));
    store<U32>(load<U32>(value3, 24), 28u, arg2);
    arg2 = load<U32>(value3, 36);
    if (arg2) {
        store<U32>(arg2, 40, load<U32>(value3, 40));
    }
    value2 = load<U32>(value3, 40);
    if (value2) {
        store<U32>(value2, 36, arg2);
    }
    arg2 = load<U32>(value3, 28);
    value2 = load<U32>(arg2, 28);
    store<U32>(value2, 24, load<U32>(arg2, 24));
    store<U32>(load<U32>(arg2, 24), 28u, value2);
    value2 = load<U32>(arg2, 36);
    if (value2) {
        store<U32>(value2, 40, load<U32>(arg2, 40));
    }
    arg2 = load<U32>(arg2, 40);
    if (arg2) {
        store<U32>(arg2, 36, value2);
    }
    value4 = value5;
done73:;
    value2 = value4;
    word0 = value2;
    value3 = load<U32>(value5, 28);
    word1 = value3;
    if (word0 != word1) goto repeat72;
repeat95:;
    arg2 = load<U32>(value2, 28);
    value3 = 0u;
    if (load<U8>(value2, 44)) goto done97;
    value5 = load<U32>(value2, 24);
    value16 = load<F64>(value2, 8);
    value19 = load<F64>(arg2, 8);
    word0 = value16 == value19;
    value18 = load<F64>(arg2, 16);
    decimal1 = value18;
    value17 = load<F64>(value2, 16);
    if (!U32(word0 & U32(decimal1 == value17))) {
        decimal0 = (value17 - load<F64>(value5, 16)) * (value19 - value16);
        if ((decimal0 - ((value18 - value17) * (value16 - load<F64>(value5, 8)))) != 0.0) goto done97;
    }
    store<U32>(arg2, 24, value5);
    value4 = load<U32>(value2, 24);
    store<U32>(value4, 28, arg2);
    value3 = load<U32>(value2, 36);
    if (value3) {
        store<U32>(value3, 40, load<U32>(value2, 40));
    }
    value2 = load<U32>(value2, 40);
    if (value2) {
        store<U32>(value2, 36, value3);
    }
    value3 = 1u;
    value2 = value4;
    word0 = value2;
    if (!(word0 != arg2)) {
        value11 = 2u;
        if (arg2) goto repeat3;
        goto done2;
    done97:;
        value2 = arg2;
    }
    if (value3) goto repeat95;
    if (value2 != value4) goto repeat95;
    value11 = 2u;
    arg2 = value4;
    if (arg2) goto repeat3;
    goto done2;
done27:;
    value3 = 0u;
    goto repeat24;
done26:;
    if (value11 != 2u) goto done2;
    value5 = arg1;
    value10 = value5 + 64u;
    value4 = arg2;
repeat101:;
    value3 = load<U32>(arg2, 28);
    value7 = load<U32>(value3, 28);
    word0 = value7;
    value8 = load<U32>(arg2, 24);
    word1 = value8;
    if (!(word0 != word1)) goto branch103;
    value12 = arg2 + 8u;
    value13 = arg2 + 16u;
    value9 = load<U32>(arg2, 0);
repeat104:;
    value6 = load<U32>(value7, 0);
    word1 = value6;
    if (value9 == word1) goto done105;
    if (load<U32>(value3, 0) == value6) goto done105;
    arg1 = arg2;
    if (load<U32>(value8, 0) == value6) goto done105;
    do {
        value2 = arg1;
        arg1 = load<U32>(value2, 28);
        value15 = load<U32>(value2, 0);
        if (value15 == value9) goto done107;
        value11 = load<U32>(arg1, 0);
        if (value11 == value9) goto done107;
        if (value6 == value15) goto done107;
        if (value6 == value11) goto done107;
        if (recordreaders2516(value2, arg1, arg2, value7)) goto done105;
    done107:;
    } while (arg1 != arg2);
    value23 = load<F64>(value7, 16);
    value17 = load<F64>(arg2, 16);
    value24 = value23 - value17;
    value18 = load<F64>(value7, 8);
    value16 = load<F64>(value8, 16);
    value29 = value17 - value16;
    value3 = load<U32>(arg2, 28);
    value20 = load<F64>(value3, 8);
    value22 = load<F64>(arg2, 8);
    value27 = value20 - value22;
    value21 = load<F64>(value3, 16);
    value26 = value21 - value17;
    value19 = load<F64>(value8, 8);
    value30 = value22 - value19;
    value25 = (value29 * value27) - (value26 * value30);
    if (value25 < 0.0) {
        if (!U32(((value24 * (value20 - value18)) - ((value21 - value23) * (value18 - value22))) >= 0.0)) goto done109;
        if ((((value16 - value17) * (value18 - value19)) - ((value23 - value16) * (value19 - value22))) >= 0.0) goto done110;
        goto done109;
    }
    if (((value24 * (value19 - value18)) - ((value16 - value23) * (value18 - value22))) < 0.0) goto done110;
    if (!U32(((value26 * (value18 - value20)) - ((value23 - value21) * value27)) < 0.0)) goto done109;
done110:;
    value16 = value17 - value23;
    arg1 = load<U32>(value7, 24);
    value24 = load<F64>(arg1, 16);
    value27 = value23 - value24;
    value2 = load<U32>(value7, 28);
    value19 = load<F64>(value2, 8);
    value26 = value19 - value18;
    decimal0 = value27 * value26;
    value21 = load<F64>(value2, 16);
    value28 = value21 - value23;
    decimal1 = value28;
    value20 = load<F64>(arg1, 8);
    value31 = value18 - value20;
    if ((decimal0 - (decimal1 * value31)) < 0.0) {
        if (!U32(((value16 * (value19 - value22)) - ((value21 - value17) * (value22 - value18))) >= 0.0)) goto done109;
        if ((((value24 - value23) * (value22 - value20)) - ((value17 - value24) * (value20 - value18))) >= 0.0) goto done112;
        goto done109;
    }
    if (((value16 * (value20 - value22)) - ((value24 - value17) * (value22 - value18))) < 0.0) goto done112;
    if (!U32(((value28 * (value22 - value19)) - ((value17 - value21) * value26)) < 0.0)) goto done109;
done112:;
    value21 = (value17 + value23) * 0.5;
    value26 = (value22 + value18) * 0.5;
    value2 = 0u;
    value16 = value17;
    arg1 = arg2;
    do {
        value19 = value16;
        decimal0 = value19;
        value6 = arg1;
        arg1 = load<U32>(value6, 28);
        value16 = load<F64>(arg1, 16);
        if (decimal0 == value16) goto done115;
        if (!U32(U32(value19 > value21) ^ U32(value16 > value21))) goto done115;
        value28 = load<F64>(value6, 8);
        if (!U32(value26 < (value28 + (((value21 - value19) * (load<F64>(arg1, 8) - value28)) / (value16 - value19))))) goto done115;
        value2 = value2 ^ 1u;
    done115:;
    } while (arg1 != arg2);
    if (!(value2 & 1u)) goto done109;
    value16 = value20 - value22;
    decimal0 = value29 * value16;
    value19 = value24 - value17;
    if ((decimal0 + (value19 * (-value30))) != 0.0) goto done108;
    if (((value19 * value31) - (value27 * value16)) != 0.0) goto done108;
done109:;
    if (value18 != value22) goto done105;
    if (value17 != value23) goto done105;
    if (!U32(value25 > 0.0)) goto done105;
    arg1 = load<U32>(value7, 24);
    decimal0 = value23 - load<F64>(arg1, 16);
    value2 = load<U32>(value7, 28);
    decimal0 = decimal0 * (load<F64>(value2, 8) - value18);
    decimal1 = load<F64>(value2, 16) - value23;
    if (!U32((decimal0 - (decimal1 * (value18 - load<F64>(arg1, 8)))) > 0.0)) goto done105;
done108:;
    value2 = owners2515(value10, arg2, value12, value13);
    arg1 = owners2515(value10, value7, (value7 + 8u), (value7 + 16u));
    value3 = load<U32>(value7, 24);
    value4 = load<U32>(arg2, 28);
    store<U32>(arg2, 28, value7);
    store<U32>(value7, 24, arg2);
    store<U32>(value2, 28, value4);
    store<U32>(value4, 24, value2);
    store<U32>(arg1, 28, value2);
    store<U32>(value2, 24, arg1);
    store<U32>(value3, 28, arg1);
    store<U32>(arg1, 24, value3);
    value2 = load<U32>(arg2, 28);
    value2 = value2 ? value2 : arg2;
repeat116:;
    value4 = load<U32>(arg2, 28);
    value3 = 0u;
    if (load<U8>(arg2, 44)) {
        arg2 = value4;
        goto done118;
    }
    value6 = load<U32>(arg2, 24);
    value16 = load<F64>(arg2, 8);
    value19 = load<F64>(value4, 8);
    word0 = value16 == value19;
    value18 = load<F64>(value4, 16);
    decimal1 = value18;
    value17 = load<F64>(arg2, 16);
    if (word0 & U32(decimal1 == value17)) goto done120;
    decimal0 = (value17 - load<F64>(value6, 16)) * (value19 - value16);
    if ((decimal0 - ((value18 - value17) * (value16 - load<F64>(value6, 8)))) == 0.0) goto done120;
    arg2 = value4;
    goto done118;
done120:;
    store<U32>(value4, 24, value6);
    value2 = load<U32>(arg2, 24);
    store<U32>(value2, 28, value4);
    value3 = load<U32>(arg2, 36);
    if (value3) {
        store<U32>(value3, 40, load<U32>(arg2, 40));
    }
    arg2 = load<U32>(arg2, 40);
    if (arg2) {
        store<U32>(arg2, 36, value3);
    }
    value3 = 1u;
    arg2 = value2;
    word0 = arg2;
    if (!(word0 == value4)) {
    done118:;
        if (value3) goto repeat116;
        value4 = value2;
        word0 = value4;
        if (word0 != arg2) goto repeat116;
    }
    arg2 = load<U32>(arg1, 28);
    value2 = arg2 ? arg2 : arg1;
repeat123:;
    value3 = load<U32>(arg1, 28);
    arg2 = 0u;
    if (load<U8>(arg1, 44)) {
        arg1 = value3;
        goto done125;
    }
    value6 = load<U32>(arg1, 24);
    value16 = load<F64>(arg1, 8);
    value19 = load<F64>(value3, 8);
    word0 = value16 == value19;
    value18 = load<F64>(value3, 16);
    decimal1 = value18;
    value17 = load<F64>(arg1, 16);
    if (word0 & U32(decimal1 == value17)) goto done127;
    decimal0 = (value17 - load<F64>(value6, 16)) * (value19 - value16);
    if ((decimal0 - ((value18 - value17) * (value16 - load<F64>(value6, 8)))) == 0.0) goto done127;
    arg1 = value3;
    goto done125;
done127:;
    store<U32>(value3, 24, value6);
    value2 = load<U32>(arg1, 24);
    store<U32>(value2, 28, value3);
    arg2 = load<U32>(arg1, 36);
    if (arg2) {
        store<U32>(arg2, 40, load<U32>(arg1, 40));
    }
    arg1 = load<U32>(arg1, 40);
    if (arg1) {
        store<U32>(arg1, 36, arg2);
    }
    arg2 = 1u;
    arg1 = value2;
    word0 = arg1;
    if (!(word0 == value3)) {
    done125:;
        if (arg2) goto repeat123;
        value3 = value2;
        word0 = value3;
        if (word0 != arg1) goto repeat123;
    }
    owners1290(value5, value4);
    owners1290(value5, value3);
    goto done102;
done105:;
    value7 = load<U32>(value7, 28);
    if (value7 != value8) goto repeat104;
branch103:;
    arg2 = value3;
    word0 = arg2;
    if (word0 != value4) goto repeat101;
done102:;
done2:;
}

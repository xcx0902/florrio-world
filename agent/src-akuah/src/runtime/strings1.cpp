#include "functions.hpp"
#include "textgrowth.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 394
void strings394() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, word0, word1, word2, word3;
    U64 value7 = 0, value8 = 0, value9 = 0;
    frame = clientmem::pushframe(96);
    strings610((frame + 56u), 401984u);
    if (!load<U8>(frame, 68)) goto done2;
    word1 = load<U32>(frame, 56);
    value3 = load<S8>(frame, 67);
    value2 = S32(value3) < 0;
    word2 = load<U32>(frame, 60);
    owners1083((frame + 40u), (value2 ? word1 : (frame + 56u)), (value2 ? word2 : (value3 & 255u)));
    value4 = load<U32>(frame, 52);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 36, 0u);
    value3 = load<U32>(frame, 44);
    store<U32>(frame, 28, value3);
    if (!value3) goto done3;
    do {
        if (value1 == value3) goto done3;
        value2 = value1 + value4;
        ++value1;
    } while (load<U8>(value2, 0));
    store<U32>(frame, 32, value1);
    if (textlength(value4) == 40u) {
        if (!comparebytes(value4, 420808u, 40u)) goto done5;
    }
    browserhooks732(401984u);
    goto done3;
done5:;
    strings2545((frame + 24u));
    if (!clientstate::discoveryactive::get()) {
        browserhooks732(401984u);
        goto done3;
    }
    if (!load<U32>(frame, 36)) {
        value1 = load<U32>(frame, 32);
        goto done8;
    }
    store<U32>(frame, 36, 0u);
    value1 = load<U32>(frame, 32) + 1u;
    store<U32>(frame, 32, value1);
done8:;
    value6 = load<U32>(frame, 24);
    store<U32>(frame, 84, value4);
    store<U32>(frame, 80, ((value1 + value6) - value4));
    store<U32>(frame, 76, (frame + 80u));
    store<U32>(frame, 72, (frame + 84u));
    store<U32>(frame, 88, 4519748u);
    word0 = frame + 8u;
    value3 = frame + 88u;
    word1 = value3;
    word2 = frame + 72u;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value5 = load<U32>(frame, 28);
    do {
        value2 = 0u;
        value3 = value1 + 1u;
        if (value5 >= value3) {
            value2 = U32(load<U8>((value1 + value6), 0u));
            value1 = value3;
        }
        value8 = ((U64(value2) & 127ull) << (value7 & 63)) | value8;
        if (S32(S8(value2)) >= 0) goto done12;
        if (value7 > 56ull) goto done12;
        value7 = value7 + 7ull;
    } while (value1 != value5);
done12:;
    store<U32>(frame, 32, value1);
    value7 = 0ull;
    do {
        value2 = 0u;
        value3 = value1 + 1u;
        if (value5 >= value3) {
            value2 = U32(load<U8>((value1 + value6), 0u));
            value1 = value3;
        }
        value9 = ((U64(value2) & 127ull) << (value7 & 63)) | value9;
        if (S32(S8(value2)) >= 0) goto done15;
        if (value7 > 56ull) goto done15;
        value7 = value7 + 7ull;
    } while (value1 != value5);
done15:;
    if (value8 == load<U64>(frame, 8)) {
        if (load<U64>(frame, 16) == value9) goto done3;
    }
    if (clientstate::discoveryactive::get()) {
        indirect1284();
        clientstate::discoveryactive::set(0u);
    }
    browserhooks732(401984u);
done3:;
    freeblock(value4);
    if (!load<U8>(frame, 68)) goto done2;
    textview{frame, 56}.release();
done2:;
    clientmem::popframe(frame, 96);
}

// 原函式 456
U32 strings456(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    if (!arg3) {
        arg3 = arg1;
        goto done2;
    }
    value3 = arg3 - 1u;
    if ((arg1 ^ arg2) & 3u) {
        arg3 = arg1;
        goto done6;
    }
    value4 = U32(value3 != 0u);
    if (!(arg2 & 3u)) goto done10;
    if (!value3) goto done10;
    arg3 = arg1;
    do {
        value4 = load<U8>(arg2, 0);
        store<U8>(arg3, 0, value4);
        if (!value4) goto done8;
        ++arg3;
        --value3;
        value4 = U32(value3 != 0u);
        ++arg2;
        word0 = arg2;
        if (!(word0 & 3u)) goto done9;
    } while (value3);
    goto done9;
done10:;
    arg3 = arg1;
done9:;
    if (!value4) goto done4;
done8:;
    if (!load<U8>(arg2, 0)) goto done6;
    if (value3 < 4u) goto done6;
    do {
        value4 = load<U32>(arg2, 0);
        if ((((value4 ^ 4294967295u) & (value4 - 16843009u)) & 2155905152u)) goto done5;
        store<U32>(arg3, 0, value4);
        arg3 = arg3 + 4u;
        arg2 = arg2 + 4u;
        value3 = value3 - 4u;
        word0 = value3;
    } while (word0 > 3u);
done6:;
    if (!value3) goto done4;
done5:;
    do {
        value4 = load<U8>(arg2, 0);
        store<U8>(arg3, 0, value4);
        if (!value4) goto done4;
        ++arg3;
        ++arg2;
        --value3;
    } while (value3);
done4:;
    store<U8>(arg3, 0, 0u);
done2:;
    return (textlength(arg2) + (arg3 - arg1));
}

// 原函式 463
U32 strings463(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(input, 628);
    word0 = value1;
    if (word0 == 4294967295u) goto done2;
    value2 = load<U32>(input, 656);
    value4 = U32(load<S8>(input, 667));
    store<U32>(frame, 16, value1);
    value5 = input + 656u;
    store<U32>(frame, 20, U32(U32(S32(value4) < 0) ? value2 : value5));
    value1 = browserint(4622629u, 443153u, (frame + 16u));
    word0 = value1;
    if (!word0) goto done2;
    assignterminatedtext(value5, value1);
    freeblock(value1);
    word0 = load<U32>(input, 660);
    value1 = load<U8>(input, 667);
    value2 = S32((value1 << 24)) >> (24 & 31);
    value8 = U32(S32(value2) < 0) ? word0 : value1;
    word0 = value8;
    value1 = load<U32>(input, 636);
    word1 = value1;
    if (word0 <= word1) goto done2;
    word0 = load<U32>(value5, 0);
    value4 = U32(U32(S32(value2) < 0) ? word0 : value5);
repeat3:;
    value2 = value1;
    value6 = 0u;
    value7 = 0u;
    if (S32(value1) < 0) {
        value2 = textlength(value4);
    }
    if (S32(value2) <= 0) goto done5;
    do {
        word0 = U32(load<U8>((value4 + value6), 0u)) + 443904u;
        word0 = (U32(load<U8>(word0, 0)) + value7) + 444160u;
        value7 = load<U8>(word0, 0);
        word0 = value7;
        if (word0 == 12u) goto done6;
        ++value6;
        word0 = value6;
    } while (word0 != value2);
    if (!value7) goto done5;
done6:;
    --value1;
    goto repeat3;
done5:;
    if (value1 != value8) {
        assigntextbytes(value5, value4, value1);
    }
    value1 = load<U32>(input, 628);
    word0 = value1;
    if (word0 == 4294967295u) goto done2;
    value2 = load<U32>(input, 656);
    value4 = U32(load<S8>(input, 667));
    store<U32>(frame, 0, value1);
    store<U32>(frame, 4, U32(U32(S32(value4) < 0) ? value2 : value5));
    word0 = browserint(4622025u, 443153u, frame);
done2:;
    clientmem::popframe(frame, 32);
    return (input + 656u);
}

// 原函式 477
U32 appendcstring(U32 dest, U32 src) {
    return appendtextbytes(dest, src, textlength(src));
}

// 原函式 539
void strings539(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(1040);
    store<U32>(frame, 12, arg3);
    value4 = frame + 16u;
    word0 = buffers736(value4, 1024u, arg2, arg3);
    arg2 = arg1 + 20u;
    arg3 = textlength(value4);
    word1 = load<U32>(arg1, 24);
    value4 = load<U8>(arg1, 31);
    word0 = arg3 == U32(U32(S32(S8(value4)) < 0) ? word1 : value4);
    if (!(!word0)) {
        if (!(comparetextbytes(arg2, (frame + 16u), arg3))) goto done2;
    }
    if (load<U8>(arg1, 4)) {
        store<U8>(arg1, 4, 0u);
    }
    if (load<U8>(arg1, 16)) {
        store<U8>(arg1, 16, 0u);
    }
    assignterminatedtext(arg2, (frame + 16u));
done2:;
    clientmem::popframe(frame, 1040);
}

// 原函式 568
U32 strings568(F64 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0;
    frame = clientmem::pushframe(32);
    value4 = load<U32>(5438064u, 0);
    store<U32>(5438064u, 0, ((value4 + 1u) & 7u));
    value1 = (value4 << 8) + 5436016u;
    if (!U32(input < 1000.0)) {
        word0 = load<U8>(5774226u, 0);
        if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done4;
    }
    if (input == __builtin_floor(input)) {
        store<F64>(frame, 0, input);
        word0 = recordwriters440(value1, 256u, 393302u, frame);
        goto done2;
    }
    store<F64>(frame, 16, input);
    word0 = recordwriters440(value1, 256u, 393261u, (frame + 16u));
    value3 = textlength(value1);
    word0 = value3;
    if (!word0) goto done3;
    value6 = value4 << 8;
    do {
        --value3;
        value5 = (value6 + value3) + 5436016u;
        value7 = load<U8>(value5, 0);
        if (value7 != 48u) {
            if (value7 != 46u) goto done2;
            store<U8>(value5, 0, 0u);
            if (value3) goto done2;
            goto done3;
        }
        store<U8>(value5, 0, 0u);
    } while (value3);
    goto done3;
done4:;
    localization637(value1, 256u, input);
    goto done2;
done3:;
    store<U8>(value1, 0, 48u);
    store<U8>(((value4 << 8) + 5436017u), 0u, 0u);
done2:;
    clientmem::popframe(frame, 32);
    return value1;
}

// 原函式 579
void strings579(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2;
    U64 value13 = 0, value14 = 0, value15 = 0, wide0;
    value6 = textlength(arg3);
    word0 = value6;
    if (word0 < 4u) {
        value5 = arg3;
        value3 = value6;
        value4 = value3;
        word0 = value4;
        goto done2;
    }
    value4 = value6 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value3 = value6;
        word0 = arg3;
        goto done4;
    }
    value3 = load<U32>(arg3, 0) * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value6 * 1540483477u);
    value6 = value4;
    word0 = arg3 + 4u;
done4:;
    value5 = word0;
    if (value4 < 4u) goto done2;
    value4 = value6;
    do {
        value6 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value5, 0) * 1540483477u;
        value3 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done2:;
    switch ((value4 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value3 = (U32(load<U8>(value5, 2)) << 16) ^ value3;
done9:;
    value3 = (U32(load<U8>(value5, 1)) << 8) ^ value3;
done8:;
    value3 = (value3 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done7:;
    value4 = ((value3 >> 13) ^ value3) * 1540483477u;
    value13 = (U64(((value4 >> 15) ^ value4))) * 3432918353ull;
    value13 = (value13 >> (32ull & 63)) ^ value13;
    value15 = (value13 & 127ull) * 72340172838076673ull;
    value10 = U32(value13);
    value5 = value10 >> 7;
    value8 = load<U32>(arg2, 4);
    value11 = load<U32>(arg2, 0);
    value12 = load<U32>(arg2, 12);
repeat15:;
    value3 = value5 & value12;
    value14 = load<U64>((value11 + value3), 0u);
    value13 = value14 ^ value15;
    value13 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value13)) {
        value9 = textlength(arg3);
        do {
            value6 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & value12;
            value5 = value8 + (value6 << 5);
            word1 = load<U32>(value5, 4);
            value4 = load<U8>(value5, 11);
            word2 = value4;
            value4 = S32(S8(value4)) < 0;
            if (value9 == (value4 ? word1 : word2)) {
                if (!value9) goto done16;
                word0 = load<U32>(value5, 0);
                if (!(comparebytes((value4 ? word0 : value5), arg3, value9))) goto done16;
            }
            value13 = (value13 - 1ull) & value13;
            wide0 = value13;
        } while (wide0 != 0ull);
    }
    word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value7 = value7 + 8u;
        value5 = value7 + value3;
        goto repeat15;
    done16:;
        if (value6 != 4294967295u) goto done13;
    }
    value6 = claimtextvalueslot(arg2, value10);
    value4 = load<U32>(arg2, 4);
    value7 = textlength(arg3);
    word0 = value7;
    if (!(word0 >= 4294967280u)) {
        value3 = value4 + (value6 << 5);
        if (value7 >= 11u) {
            value5 = (value7 + 16u) & 4294967280u;
            value4 = newblock(value5);
            store<U32>(value3, 8, (value5 | 2147483648u));
            store<U32>(value3, 0, value4);
            store<U32>(value3, 4, value7);
            goto done21;
        }
        store<U8>(value3, 11, value7);
        value4 = value3;
        if (value7) {
        done21:;
            word0 = copymemory(value4, arg3, value7);
        }
        store<U8>((value4 + value7), 0u, 0u);
        store<U32>(value3, 16, 0u);
        value4 = value10 & 127u;
        store<U8>((load<U32>(arg2, 0) + value6), 0u, value4);
        value5 = 1u;
        word0 = load<U32>(arg2, 0);
        arg3 = load<U32>(arg2, 12);
        store<U8>((word0 + ((arg3 & (value6 - 8u)) + (arg3 & 7u))), 1u, value4);
        value8 = load<U32>(arg2, 4);
        word0 = load<U32>(arg2, 0) + value6;
        goto done12;
    done13:;
        value5 = 0u;
        word0 = value6 + value11;
    done12:;
        value3 = word0;
        store<U8>(arg1, 8, value5);
        store<U32>(arg1, 0, value3);
        store<U32>(arg1, 4, (value8 + (value6 << 5)));
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 580
void assignterminatedtext(U32 dest, U32 src) {
    assigntextbytes(dest, src, textlength(src));
}

// 原函式 610
void strings610(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 0, 0u);
    if (!load<U8>(6377656u, 0)) {
        store<U32>(6377636u, 0, 4521632u);
        store<U32>(6377640u, 0, 0u);
        store<U32>(6377644u, 0, 0u);
        store<U32>(6377648u, 0, 0u);
        store<U32>(6377652u, 0, 0u);
        store<U8>(6377656u, 0, 1u);
    }
    strings1577((frame + 32u), arg2);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(6377636u, 0);
    if (word0 != (word1 + load<U32>(6377648u, 0))) {
        arg2 = load<U32>(frame, 36);
        if (S32(load<S8>(arg2, 23)) >= 0) {
            store<U64>(arg1, 0, load<U64>(arg2, 12));
            store<U32>(arg1, 8, load<U32>(arg2, 20));
            goto done6;
        }
        word1 = load<U32>(arg2, 12);
        initterminatedtext(arg1, word1, load<U32>(arg2, 16));
    done6:;
        store<U8>(arg1, 12, 1u);
        goto done4;
    }
    if (load<U8>(5716214u, 0)) {
        value3 = U32(load<U8>(5716213u, 0));
        goto done8;
    }
    store<U32>(frame, 16, 0u);
    value3 = browserint(4632807u, 303300u, (frame + 16u));
    store<U8>(5716214u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5716213u, 0, value3);
done8:;
    if (value3) goto done4;
    store<U32>(frame, 0, arg2);
    value4 = browserint(4625006u, 4609864u, frame);
    if (!value4) goto done4;
    arg2 = textlength(value4);
    if (!(arg2 >= 4294967280u)) {
        if (arg2 >= 11u) {
            value5 = (arg2 + 16u) & 4294967280u;
            value3 = newblock(value5);
            store<U32>(frame, 40, (value5 | 2147483648u));
            store<U32>(frame, 32, value3);
            store<U32>(frame, 36, arg2);
            goto done11;
        }
        store<U8>(frame, 43, arg2);
        value3 = frame + 32u;
        if (arg2) {
        done11:;
            word0 = copymemory(value3, value4, arg2);
        }
        store<U8>((arg2 + value3), 0u, 0u);
        if (load<U8>(arg1, 12)) {
            textview{arg1}.release();
            store<U64>(arg1, 0, load<U64>(frame, 32));
            store<U32>(arg1, 8, load<U32>(frame, 40));
            goto done13;
        }
        store<U64>(arg1, 0, load<U64>(frame, 32));
        store<U32>(arg1, 8, load<U32>(frame, 40));
        store<U8>(arg1, 12, 1u);
    done13:;
        strings2442((frame + 32u), (frame + 28u));
        value5 = load<U32>(frame, 36);
        arg2 = value5 + 12u;
        if (arg2 == arg1) goto done16;
        value6 = load<U8>(arg1, 11);
        value3 = U32(S32((value6 << 24)) >> (24 & 31));
        if (S32(load<S8>(value5, 23)) >= 0) {
            if (S32(value3) >= 0) {
                store<U64>(arg2, 0, load<U64>(arg1, 0));
                store<U32>(arg2, 8, load<U32>(arg1, 8));
                goto done16;
            }
            word1 = load<U32>(arg1, 0);
            word2 = load<U32>(arg1, 4);
            word0 = assigninlinetext(arg2, word1, word2);
            goto done16;
        }
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        arg2 = S32(value3) < 0;
        word2 = load<U32>(arg1, 4);
        word0 = assignheaptext(word0, (arg2 ? word1 : arg1), (arg2 ? word2 : value6));
    done16:;
        freeblock(value4);
    done4:;
        clientmem::popframe(frame, 48);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 646
void strings646(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2;
    value7 = stackptr + 4294967232u;
    stackptr = value7;
    if (!arg1) goto done2;
    switch ((arg2 - 1u)) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done3;
        case 3: goto done12;
        case 4: goto done11;
        case 5: goto done3;
        case 6: goto done10;
        case 7: goto done9;
        case 8: goto done8;
        case 9: goto done7;
        case 10: goto done6;
        case 11: goto done5;
        case 12: goto done4;
        default: goto done3;
    }
done14:;
    value4 = load<U32>(arg1, 48);
    if ((value4 & 4u)) goto done2;
    value4 = (value4 & 4294967219u) | 4u;
    store<U32>(arg1, 48, value4);
    if ((value4 & 5u) != 5u) goto done3;
    indirect699(arg1, 1u);
    goto done3;
done13:;
    value4 = load<U32>(arg1, 48);
    if (!(value4 & 4u)) goto done2;
    store<U32>(arg1, 48, ((value4 & 4294967283u) | 8u));
    indirect699(arg1, 0u);
    goto done3;
done12:;
    if ((arg3 & 4294901760u) == 536805376u) goto done2;
    if ((arg4 & 4294901760u) == 536805376u) goto done2;
    if (!(U32(load<U8>(arg1, 48)) & 1u)) {
        store<U32>(arg1, 60, arg3);
        store<U32>((arg1 + 64u), 0u, arg4);
    }
    if (arg3 == load<U32>(arg1, 16)) {
        if (load<U32>(arg1, 20) == arg4) goto done2;
    }
    store<U32>(arg1, 20, arg4);
    store<U32>(arg1, 16, arg3);
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    value5 = displayindex(arg1);
    if (load<U32>(arg1, 124)) goto done17;
    if (value5 == 4294967295u) goto done17;
    if (value5 == load<U32>(arg1, 56)) goto done17;
    store<U32>(arg1, 56, value5);
    value6 = load<U32>(6563512u, 0);
    if (value6) {
        if ((U32(load<U8>(value6, 0)) & 1u)) goto done17;
    }
    store<U32>(value4, 28, 0u);
    store<U32>(value4, 24, value5);
    store<U8>(value4, 20, 18u);
    store<U32>(value4, 8, 512u);
    store<U32>(value4, 16, load<U32>(arg1, 4));
    word0 = pushevent((value4 + 8u));
done17:;
    clientmem::popframe(value4, 64);
    goto done3;
done11:;
    if (!(U32(load<U8>(arg1, 48)) & 1u)) {
        store<U32>(arg1, 72, arg4);
        store<U32>(arg1, 68, arg3);
    }
    if (arg3 == load<U32>(arg1, 24)) {
        if (load<U32>(arg1, 28) == arg4) goto done2;
    }
    store<U32>(arg1, 28, arg4);
    store<U32>(arg1, 24, arg3);
    value4 = displayindex(arg1);
    store<U32>(arg1, 116, 0u);
    if (load<U32>(arg1, 124)) goto done3;
    word2 = load<U32>(arg1, 24);
    strings646(arg1, 6u, word2, load<U32>(arg1, 28));
    if (value4 == 4294967295u) goto done3;
    if (value4 == load<U32>(arg1, 56)) goto done3;
    store<U32>(arg1, 56, value4);
    strings646(arg1, 18u, value4, 0u);
    goto done3;
done10:;
    value4 = load<U32>(arg1, 48);
    if ((value4 & 64u)) goto done2;
    store<U32>(arg1, 48, ((value4 & 4294967103u) | 64u));
    indirect699(arg1, 0u);
    goto done3;
done9:;
    value4 = load<U32>(arg1, 48);
    if ((value4 & 128u)) goto done2;
    store<U32>(arg1, 48, ((value4 & 4294967103u) | 128u));
    goto done3;
done8:;
    value4 = load<U32>(arg1, 48);
    if (!(value4 & 192u)) goto done2;
    store<U32>(arg1, 48, (value4 & 4294967103u));
    if ((value4 & 5u) != 5u) goto done3;
    indirect699(arg1, 1u);
    goto done3;
done7:;
    value4 = load<U32>(arg1, 48);
    if ((value4 & 1024u)) goto done2;
    store<U32>(arg1, 48, (value4 | 1024u));
    value4 = load<U32>(6568176u, 0);
    value5 = load<U32>(value4, 168);
    if (!value5) goto done3;
    reinterpret_cast<void(*)(U32, U32)>(value5)(value4, arg1);
    goto done3;
done6:;
    value4 = load<U32>(arg1, 48);
    if (!(value4 & 1024u)) goto done2;
    store<U32>(arg1, 48, (value4 & 4294966271u));
    goto done3;
done5:;
    value4 = load<U32>(arg1, 48);
    if ((value4 & 512u)) goto done2;
    store<U32>(arg1, 48, (value4 | 512u));
    value4 = load<U32>(arg1, 104);
    if (!value4) goto done21;
    value5 = load<U32>(6568176u, 0);
    value6 = load<U32>(value5, 124);
    if (!value6) goto done21;
    word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(value6)(value5, arg1, value4);
done21:;
    if (!load<U32>(6567808u, 0)) goto done22;
    indirect1131(arg1);
    if (!load<U32>(6567812u, 0)) goto done22;
    word0 = load<U32>(arg1, 24);
    value4 = sdiv<S32>(word0, 2u);
    word0 = load<U32>(arg1, 28);
    value5 = sdiv<S32>(word0, 2u);
    if (!(U32(load<U8>(arg1, 48)) & 64u)) {
        store<U32>(6567804u, 0, 0u);
        value6 = load<U32>(6567744u, 0);
        if (!value6) goto done25;
        if (load<U32>(6567808u, 0)) {
            if (!load<U32>(6567812u, 0)) goto done25;
        }
        reinterpret_cast<void(*)(U32, U32, U32)>(value6)(arg1, value4, value5);
        goto done24;
    done25:;
        indirect693(arg1, load<U32>(6567764u, 0), 0u, value4, value5);
    done24:;
    }
done22:;
    indirect1342(arg1);
    goto done3;
done4:;
    value4 = load<U32>(arg1, 48);
    if (!(value4 & 512u)) goto done2;
    store<U32>(arg1, 48, (value4 & 4294966783u));
    if (!load<U32>(arg1, 104)) goto done27;
    value4 = load<U32>(6568176u, 0);
    value5 = load<U32>(value4, 124);
    if (!value5) goto done27;
    word2 = load<U32>(arg1, 108);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(value5)(value4, arg1, word2);
done27:;
    indirect1342(arg1);
    value8 = load<U32>(arg1, 48);
    if (!(value8 & 1u)) goto done3;
    if (load<U32>(arg1, 124)) goto done3;
    if (load<U8>(414962u, 0)) {
        word0 = readenv(414962u);
        goto done32;
    }
    word0 = 0u;
done32:;
    value5 = word0;
    value4 = load<U32>(6564616u, 0);
    if (!value4) goto done33;
    do {
        word1 = load<U32>(value4, 0);
        if (!comparetext(414962u, word1)) {
            if (value5) {
                if (load<U32>(value4, 8) != 2u) goto done33;
            }
            word0 = load<U32>(value4, 4);
            goto done31;
        }
        value4 = load<U32>(value4, 16);
    } while (value4);
done33:;
    word0 = value5;
done31:;
    value4 = word0;
    if (!word0) goto done30;
    if (!load<U8>(value4, 0)) goto done30;
    if (!(recordreaders522(value4, 381454u))) {
    done30:;
        if ((value8 & 4097u) == 4097u) goto done3;
        word0 = load<U32>(6568176u, 0);
        word0 = load<U32>(word0, 404) != 1u;
        goto done28;
    }
    if (load<U8>(414962u, 0)) {
        word0 = readenv(414962u);
        goto done37;
    }
    word0 = 0u;
done37:;
    value4 = word0;
    value5 = load<U32>(6564616u, 0);
    if (!value5) goto done40;
    do {
        word1 = load<U32>(value5, 0);
        if (!comparetext(414962u, word1)) {
            if (value4) {
                if (load<U32>(value5, 8) != 2u) goto done39;
            }
            value4 = load<U32>(value5, 4);
            goto done40;
        }
        value5 = load<U32>(value5, 16);
    } while (value5);
done40:;
    if (!value4) goto done38;
done39:;
    value5 = load<U8>(value4, 0);
    if (!value5) goto done38;
    if (value5 != 48u) {
        value6 = 1u;
        if (recordreaders522(value4, 394568u)) goto done38;
    }
    value6 = 0u;
done38:;
    word0 = value6;
done28:;
    if (!word0) goto done3;
    value4 = load<U32>(6568176u, 0);
    if (!value4) {
        sdlerror(399562u, 0u);
        goto done3;
    }
    if (load<U32>(arg1, 0) != (value4 + 388u)) {
        sdlerror(365336u, 0u);
        goto done3;
    }
    if ((value8 & 64u)) goto done3;
    if (!load<U32>(value4, 100)) goto done3;
    indirect699(arg1, 0u);
    value4 = load<U32>(6568176u, 0);
    value5 = load<U32>(value4, 100);
    if (!value5) goto done3;
    reinterpret_cast<void(*)(U32, U32)>(value5)(value4, arg1);
done3:;
    value4 = load<U32>(6563512u, 0);
    if (value4) {
        if ((U32(load<U8>(value4, 0)) & 1u)) goto done47;
    }
    store<U32>(value7, 28, arg4);
    store<U32>(value7, 24, arg3);
    store<U32>(value7, 8, 512u);
    store<U8>(value7, 20, arg2);
    store<U32>(value7, 16, load<U32>(arg1, 4));
    value4 = 1365u;
    switch ((arg2 - 3u)) {
        case 0: goto done51;
        case 1: goto done52;
        case 2: goto done49;
        case 3: goto done50;
        default: goto done49;
    }
done52:;
    value4 = 1366u;
    goto done50;
done51:;
    value4 = 1367u;
done50:;
    arg3 = load<U32>(4611624u, 0);
    if (!arg3) goto done49;
    do {
        arg4 = load<U32>(arg3, 72);
        if (!(reinterpret_cast<U32(*)(U32, U32)>(value4)((value7 + 8u), arg3))) {
            value5 = load<U32>(arg3, 68);
            if (value5) {
                store<U32>(value5, 72, load<U32>(arg3, 72));
            }
            value6 = load<U32>(arg3, 72);
            if (value6) {
                store<U32>(value6, 68, value5);
            }
            if (arg3 == load<U32>(4611624u, 0)) {
                store<U32>(4611624u, 0, value6);
            }
            if (arg3 == load<U32>(4611628u, 0)) {
                store<U32>(4611628u, 0, load<U32>(arg3, 68));
            }
            if (load<U32>(arg3, 0) == 32512u) {
                store<U32>(6563496u, 0, (load<U32>(6563496u, 0) - 1u));
            }
            store<U32>(arg3, 72, load<U32>(4611632u, 0));
            store<U32>(4611632u, 0, arg3);
            store<U32>(4611616u, 0, (load<U32>(4611616u, 0) - 1u));
        }
        arg3 = arg4;
    } while (arg3);
done49:;
    word0 = pushevent((value7 + 8u));
done47:;
    if (arg2 != 14u) goto done2;
    if (load<U32>(arg1, 168)) goto done2;
    if (load<U32>(arg1, 172)) goto done2;
    arg4 = readenv(416539u);
    arg3 = load<U32>(6564616u, 0);
    if (!arg3) goto done62;
    do {
        word1 = load<U32>(arg3, 0);
        if (!comparetext(416539u, word1)) {
            if (arg4) {
                if (load<U32>(arg3, 8) != 2u) goto done61;
            }
            arg4 = load<U32>(arg3, 4);
            goto done62;
        }
        arg3 = load<U32>(arg3, 16);
    } while (arg3);
done62:;
    if (!arg4) goto done60;
done61:;
    arg1 = load<U8>(arg4, 0);
    if (!arg1) goto done60;
    if (arg1 == 48u) goto done2;
    if (!recordreaders522(arg4, 394568u)) goto done2;
done60:;
    arg1 = stackptr + 4294967232u;
    stackptr = arg1;
    store<U8>(6567904u, 0, 0u);
    arg2 = load<U32>(6563508u, 0);
    if (arg2) {
        if ((U32(load<U8>(arg2, 0)) & 1u)) goto done66;
    }
    store<U32>(arg1, 8, 256u);
    word0 = pushevent((arg1 + 8u));
done66:;
    clientmem::popframe(arg1, 64);
done2:;
    clientmem::popframe(value7, 64);
}

// 原函式 655
U32 textequalscstring(U32 text, U32 src) {
    const U32 length = textlength(src);
    if (length != textview{text}.size()) return 0u;
    return !comparetextbytes(text, src, length);
}

// 原函式 657
U32 strings657(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    if (!arg3) {
        word0 = load<U32>(arg1, 4);
        return U32(word0 == load<U32>(arg2, 4));
    }
    if (arg1 == arg2) {
        return 1u;
    }
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg2, 4);
    return U32(!comparetext(word0, word1));
}

// 原函式 660
void strings660(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 word0, word1;
    frame = clientmem::pushframe(32);
    if (arg1) {
        if (load<U8>(arg1, 0)) goto done3;
    }
    store<U32>(frame, 0, 395326u);
    sdlerror(399335u, frame);
    goto done2;
done3:;
    if (!arg2) {
        store<U32>(frame, 16, 386852u);
        sdlerror(399335u, (frame + 16u));
        goto done2;
    }
    value3 = load<U32>(6564616u, 0);
    if (!value3) goto done6;
    do {
        word1 = load<U32>(value3, 0);
        if (!comparetext(arg1, word1)) {
            value4 = load<U32>(value3, 12);
            if (!value4) goto done6;
            value5 = value3 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value4, 0) != arg2) goto done10;
                if (load<U32>(value4, 4) != arg3) goto done10;
                store<U32>((value3 ? (value3 + 8u) : value5), 0u, load<U32>(value4, 8));
                word0 = value4;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                goto done6;
            done10:;
                value3 = value4;
                value4 = load<U32>(value3, 8);
            } while (value4);
            goto done6;
        }
        value3 = load<U32>(value3, 16);
    } while (value3);
done6:;
    word1 = clientstate::allocatehook::get();
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(12u);
    if (!value5) {
        sdlerror(363739u, 0u);
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(value5, 4, arg3);
    store<U32>(value5, 0, arg2);
    value3 = load<U32>(6564616u, 0);
    if (value3) {
        value4 = value3;
        do {
            word1 = load<U32>(value4, 0);
            if (!comparetext(arg1, word1)) goto done13;
            value4 = load<U32>(value4, 16);
        } while (value4);
    }
    word1 = clientstate::allocatehook::get();
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(20u);
    if (!value3) {
        sdlerror(363739u, 0u);
        word0 = value5;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value4 = textlength(arg1) + 1u;
    word1 = clientstate::allocatehook::get();
    value8 = reinterpret_cast<U32(*)(U32)>(word1)((value4 ? value4 : 1u));
    if (!value8) {
        store<U32>(value3, 0, 0u);
        word0 = value5;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        word0 = value3;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        sdlerror(363739u, 0u);
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    copydest = copymemory(value8, arg1, value4);
    store<U32>(value3, 12, 0u);
    store<U64>(value3, 4, 0ull);
    store<U32>(value3, 0, copydest);
    store<U32>(value3, 16, load<U32>(6564616u, 0));
    store<U32>(6564616u, 0, value3);
    value4 = value3;
    goto done12;
done13:;
    value7 = load<U32>(value4, 12);
done12:;
    store<U32>(value5, 8, value7);
    store<U32>(value4, 12, value5);
    if (load<U8>(arg1, 0)) {
        word0 = readenv(arg1);
        goto done18;
    }
    word0 = 0u;
done18:;
    value4 = word0;
    do {
        word1 = load<U32>(value3, 0);
        if (!comparetext(arg1, word1)) {
            if (value4) {
                if (load<U32>(value3, 8) != 2u) goto done20;
            }
            value4 = load<U32>(value3, 4);
            goto done20;
        }
        value3 = load<U32>(value3, 16);
    } while (value3);
done20:;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(arg2)(arg3, arg1, value4, value4);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 706
void strings706(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg1);
    if (!load<U8>(6377656u, 0)) {
        store<U32>(6377636u, 0, 4521632u);
        store<U32>(6377640u, 0, 0u);
        store<U32>(6377644u, 0, 0u);
        store<U32>(6377648u, 0, 0u);
        store<U32>(6377652u, 0, 0u);
        store<U8>(6377656u, 0, 1u);
    }
    strings1577((frame + 32u), arg1);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(6377636u, 0);
    if (word0 == (word1 + load<U32>(6377648u, 0))) goto done4;
    value4 = textlength(arg2);
    value3 = load<U32>(frame, 36);
    word1 = load<U32>(value3, 16);
    value5 = load<U8>(value3, 23);
    word0 = value4 != U32(U32(S32(S8(value5)) < 0) ? word1 : value5);
    if (word0) goto done4;
    if (!(comparetextbytes((value3 + 12u), arg2, value4))) goto done3;
done4:;
    strings2442((frame + 32u), (frame + 28u));
    assignterminatedtext((load<U32>(frame, 36) + 12u), arg2);
    if (load<U8>(5716214u, 0)) {
        value3 = U32(load<U8>(5716213u, 0));
        goto done5;
    }
    store<U32>(frame, 16, 0u);
    value3 = browserint(4632807u, 303300u, (frame + 16u));
    store<U8>(5716214u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5716213u, 0, value3);
done5:;
    if (value3) goto done3;
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, arg1);
    word0 = browserint(4624894u, 443580u, frame);
done3:;
    clientmem::popframe(frame, 48);
}

// 原函式 752
void strings752(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    value3 = ((arg1 >> 6) & 1020u) + 6563504u;
    value2 = load<U32>(value3, 0);
    if (value2) {
        word0 = 0u;
        if ((((load<U32>((value2 + ((arg1 >> 3) & 28u)), 0u)) >> (arg1 & 31)) & 1u)) goto done2;
    }
    word0 = 1u;
done2:;
    value4 = word0;
    value5 = arg2 > 1u;
    if (value5) goto done4;
    if (arg2 == value4) goto done4;
    if (!arg2) {
        if (!value2) {
            word2 = clientstate::callochook::get();
            value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 32u);
            if (!value2) {
                store<U32>(value3, 0, 0u);
                goto done5;
            }
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            store<U32>(value3, 0, value2);
        }
        arg2 = value2 + ((arg1 >> 3) & 28u);
        store<U32>(arg2, 0, (load<U32>(arg2, 0) | (1u << (arg1 & 31))));
        if (!load<U32>(4611612u, 0)) goto done5;
        arg2 = load<U32>(4611624u, 0);
        if (!arg2) goto done5;
        do {
            value2 = load<U32>(arg2, 72);
            if (arg1 == load<U32>(arg2, 0)) {
                value3 = value2;
                value4 = load<U32>(arg2, 68);
                if (value4) {
                    store<U32>(value4, 72, value2);
                    value3 = load<U32>(arg2, 72);
                }
                if (value3) {
                    store<U32>(value3, 68, value4);
                }
                if (arg2 == load<U32>(4611624u, 0)) {
                    store<U32>(4611624u, 0, value3);
                }
                if (arg2 == load<U32>(4611628u, 0)) {
                    store<U32>(4611628u, 0, load<U32>(arg2, 68));
                }
                if (load<U32>(arg2, 0) == 32512u) {
                    store<U32>(6563496u, 0, (load<U32>(6563496u, 0) - 1u));
                }
                store<U32>(arg2, 72, load<U32>(4611632u, 0));
                store<U32>(4611632u, 0, arg2);
                store<U32>(4611616u, 0, (load<U32>(4611616u, 0) - 1u));
            }
            arg2 = value2;
        } while (arg2);
        goto done5;
    }
    arg2 = value2 + ((arg1 >> 3) & 28u);
    word1 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, arg1))));
done5:;
    value3 = readenv(415111u);
    arg2 = load<U32>(6564616u, 0);
    if (!arg2) goto done20;
    value2 = arg2;
    do {
        word1 = load<U32>(value2, 0);
        if (!comparetext(415111u, word1)) {
            if (value3) {
                if (load<U32>(value2, 8) != 2u) goto done19;
            }
            value3 = load<U32>(value2, 4);
            goto done20;
        }
        value2 = load<U32>(value2, 16);
    } while (value2);
done20:;
    if (!value3) goto done18;
done19:;
    value2 = load<U8>(value3, 0);
    if (!value2) goto done18;
    if (value2 == 48u) goto done17;
    if (!recordreaders522(value3, 394568u)) goto done17;
done18:;
    value2 = 0u;
    if (!load<U32>(6563528u, 0)) goto done16;
    if (recordreaders1798()) goto done16;
done17:;
    value2 = 1u;
done16:;
    value3 = 0u;
    store<U8>(6564560u, 0, value2);
    value2 = readenv(415022u);
    if (!arg2) goto done26;
    do {
        word1 = load<U32>(arg2, 0);
        if (!comparetext(415022u, word1)) {
            if (value2) {
                if (load<U32>(arg2, 8) != 2u) goto done25;
            }
            value2 = load<U32>(arg2, 4);
            goto done26;
        }
        arg2 = load<U32>(arg2, 16);
    } while (arg2);
done26:;
    if (!value2) goto done24;
done25:;
    arg2 = load<U8>(value2, 0);
    if (!arg2) goto done24;
    if (arg2 != 48u) {
        if (recordreaders522(value2, 394568u)) goto done24;
    }
    value3 = 1u;
done24:;
    store<U8>(6564564u, 0, U32(value3 | U32(load<U32>(6563576u, 0) != 0u)));
done4:;
    if (value5) goto done31;
    if ((arg1 & 4294967294u) != 4096u) goto done31;
    arg1 = load<U32>(6568176u, 0);
    if (!arg1) goto done31;
    if (!load<U32>(arg1, 344)) goto done31;
    word0 = 1u;
    arg2 = load<U32>(6563568u, 0);
    if (!arg2) goto done32;
    word0 = 1u;
    arg2 = load<U32>(arg2, 0);
    if (!(arg2 & 1u)) goto done32;
    word0 = ((arg2 ^ 4294967295u) >> 1) & 1u;
done32:;
    value2 = word0;
    arg2 = load<U32>(arg1, 380);
    if (!arg2) goto done31;
    do {
        word0 = arg2;
        word1 = value2;
        word2 = load<U32>(6568176u, 0);
        word2 = load<U32>(word2, 344);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg2 = load<U32>(arg2, 172);
    } while (arg2);
done31:;
}

// 原函式 788
void strings788(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    store<U32>(arg2, 0, 0u);
    store<U32>(arg3, 0, 0u);
    if (!comparetext(arg1, 368494u)) {
        value3 = 444928u;
        word0 = 445218u;
        goto done3;
    }
    if (!comparetext(arg1, 369295u)) {
        value3 = 445232u;
        word0 = 445744u;
        goto done3;
    }
    if (!comparetext(arg1, 367394u)) {
        value3 = 445760u;
        word0 = 462687u;
        goto done3;
    }
    if (!comparetext(arg1, 368196u)) {
        value3 = 462688u;
        word0 = 475998u;
        goto done3;
    }
    if (!comparetext(arg1, 369170u)) {
        value3 = 476000u;
        word0 = 497206u;
        goto done3;
    }
    if (!comparetext(arg1, 367238u)) {
        value3 = 497216u;
        word0 = 510738u;
        goto done3;
    }
    if (!comparetext(arg1, 368559u)) {
        value3 = 510752u;
        word0 = 513437u;
        goto done3;
    }
    if (!comparetext(arg1, 367737u)) {
        value3 = 513438u;
        word0 = 513452u;
        goto done3;
    }
    if (!comparetext(arg1, 367088u)) {
        value3 = 513456u;
        word0 = 514556u;
        goto done3;
    }
    if (!comparetext(arg1, 367882u)) {
        value3 = 514560u;
        word0 = 515274u;
        goto done3;
    }
    if (!comparetext(arg1, 368719u)) {
        value3 = 515280u;
        word0 = 523749u;
        goto done3;
    }
    if (!comparetext(arg1, 368034u)) {
        value3 = 523760u;
        word0 = 541814u;
        goto done3;
    }
    if (!comparetext(arg1, 368374u)) {
        value3 = 541824u;
        word0 = 543504u;
        goto done3;
    }
    if (!comparetext(arg1, 367580u)) {
        value3 = 543520u;
        word0 = 557544u;
        goto done3;
    }
    if (!comparetext(arg1, 368874u)) {
        value3 = 557552u;
        word0 = 558247u;
        goto done3;
    }
    if (!comparetext(arg1, 369030u)) {
        value3 = 558256u;
        word0 = 572185u;
        goto done3;
    }
    if (!comparetext(arg1, 367450u)) {
        value3 = 572192u;
        word0 = 591654u;
        goto done3;
    }
    if (!comparetext(arg1, 368248u)) {
        value3 = 591664u;
        word0 = 605684u;
        goto done3;
    }
    if (!comparetext(arg1, 369220u)) {
        value3 = 605696u;
        word0 = 635156u;
        goto done3;
    }
    if (!comparetext(arg1, 367278u)) {
        value3 = 635168u;
        word0 = 651501u;
        goto done3;
    }
    if (!comparetext(arg1, 368607u)) {
        value3 = 651504u;
        word0 = 654845u;
        goto done3;
    }
    if (!comparetext(arg1, 367779u)) {
        value3 = 654848u;
        word0 = 654865u;
        goto done3;
    }
    if (!comparetext(arg1, 367132u)) {
        value3 = 654880u;
        word0 = 655327u;
        goto done3;
    }
    if (!comparetext(arg1, 367922u)) {
        value3 = 655328u;
        word0 = 656123u;
        goto done3;
    }
    if (!comparetext(arg1, 368759u)) {
        value3 = 656128u;
        word0 = 668663u;
        goto done3;
    }
    if (!comparetext(arg1, 368078u)) {
        value3 = 668672u;
        word0 = 693048u;
        goto done3;
    }
    if (!comparetext(arg1, 368422u)) {
        value3 = 693056u;
        word0 = 694775u;
        goto done3;
    }
    if (!comparetext(arg1, 367626u)) {
        value3 = 694784u;
        word0 = 709398u;
        goto done3;
    }
    if (!comparetext(arg1, 368922u)) {
        value3 = 709408u;
        word0 = 710380u;
        goto done3;
    }
    if (!comparetext(arg1, 369066u)) {
        value3 = 710384u;
        word0 = 727126u;
        goto done3;
    }
    if (!comparetext(arg1, 367422u)) {
        value3 = 727136u;
        word0 = 744692u;
        goto done3;
    }
    if (!comparetext(arg1, 368222u)) {
        value3 = 744704u;
        word0 = 758215u;
        goto done3;
    }
    if (!comparetext(arg1, 369195u)) {
        value3 = 758224u;
        word0 = 779476u;
        goto done3;
    }
    if (!comparetext(arg1, 367258u)) {
        value3 = 779488u;
        word0 = 794431u;
        goto done3;
    }
    if (!comparetext(arg1, 368583u)) {
        value3 = 794432u;
        word0 = 797246u;
        goto done3;
    }
    if (!comparetext(arg1, 367758u)) {
        value3 = 797248u;
        word0 = 797263u;
        goto done3;
    }
    if (!comparetext(arg1, 367110u)) {
        value3 = 797264u;
        word0 = 798370u;
        goto done3;
    }
    if (!comparetext(arg1, 367902u)) {
        value3 = 798384u;
        word0 = 799129u;
        goto done3;
    }
    if (!comparetext(arg1, 368739u)) {
        value3 = 799136u;
        word0 = 810475u;
        goto done3;
    }
    if (!comparetext(arg1, 368056u)) {
        value3 = 810480u;
        word0 = 832214u;
        goto done3;
    }
    if (!comparetext(arg1, 368398u)) {
        value3 = 832224u;
        word0 = 835295u;
        goto done3;
    }
    if (!comparetext(arg1, 367603u)) {
        value3 = 835296u;
        word0 = 849488u;
        goto done3;
    }
    if (!comparetext(arg1, 368898u)) {
        value3 = 849504u;
        word0 = 850277u;
        goto done3;
    }
    if (!comparetext(arg1, 369048u)) {
        value3 = 850288u;
        word0 = 865072u;
        goto done3;
    }
    if (!comparetext(arg1, 367366u)) {
        value3 = 865088u;
        word0 = 889982u;
        goto done3;
    }
    if (!comparetext(arg1, 368170u)) {
        value3 = 889984u;
        word0 = 906618u;
        goto done3;
    }
    if (!comparetext(arg1, 369145u)) {
        value3 = 906624u;
        word0 = 939158u;
        goto done3;
    }
    if (!comparetext(arg1, 367218u)) {
        value3 = 939168u;
        word0 = 963271u;
        goto done3;
    }
    if (!comparetext(arg1, 368535u)) {
        value3 = 963280u;
        word0 = 967005u;
        goto done3;
    }
    if (!comparetext(arg1, 367716u)) {
        value3 = 967008u;
        word0 = 967029u;
        goto done3;
    }
    if (!comparetext(arg1, 367066u)) {
        value3 = 967040u;
        word0 = 971676u;
        goto done3;
    }
    if (!comparetext(arg1, 367862u)) {
        value3 = 971680u;
        word0 = 972613u;
        goto done3;
    }
    if (!comparetext(arg1, 368699u)) {
        value3 = 972624u;
        word0 = 991865u;
        goto done3;
    }
    if (!comparetext(arg1, 368012u)) {
        value3 = 991872u;
        word0 = 1028974u;
        goto done3;
    }
    if (!comparetext(arg1, 368350u)) {
        value3 = 1028976u;
        word0 = 1063146u;
        goto done3;
    }
    if (!comparetext(arg1, 367557u)) {
        value3 = 1063152u;
        word0 = 1086118u;
        goto done3;
    }
    if (!comparetext(arg1, 368850u)) {
        value3 = 1086128u;
        word0 = 1087288u;
        goto done3;
    }
    if (!comparetext(arg1, 369012u)) {
        value3 = 1087296u;
        word0 = 1107625u;
        goto done3;
    }
    if (!comparetext(arg1, 367478u)) {
        value3 = 1107632u;
        word0 = 1127863u;
        goto done3;
    }
    if (!comparetext(arg1, 368274u)) {
        value3 = 1127872u;
        word0 = 1141775u;
        goto done3;
    }
    if (!comparetext(arg1, 369245u)) {
        value3 = 1141776u;
        word0 = 1173521u;
        goto done3;
    }
    if (!comparetext(arg1, 367298u)) {
        value3 = 1173536u;
        word0 = 1190230u;
        goto done3;
    }
    if (!comparetext(arg1, 368631u)) {
        value3 = 1190240u;
        word0 = 1193288u;
        goto done3;
    }
    if (!comparetext(arg1, 367800u)) {
        value3 = 1193296u;
        word0 = 1193317u;
        goto done3;
    }
    if (!comparetext(arg1, 367154u)) {
        value3 = 1193328u;
        word0 = 1193792u;
        goto done3;
    }
    if (!comparetext(arg1, 367942u)) {
        value3 = 1193808u;
        word0 = 1194621u;
        goto done3;
    }
    if (!comparetext(arg1, 368779u)) {
        value3 = 1194624u;
        word0 = 1210116u;
        goto done3;
    }
    if (!comparetext(arg1, 368100u)) {
        value3 = 1210128u;
        word0 = 1240086u;
        goto done3;
    }
    if (!comparetext(arg1, 368446u)) {
        value3 = 1240096u;
        word0 = 1241269u;
        goto done3;
    }
    if (!comparetext(arg1, 367649u)) {
        value3 = 1241280u;
        word0 = 1256180u;
        goto done3;
    }
    if (!comparetext(arg1, 368946u)) {
        value3 = 1256192u;
        word0 = 1257086u;
        goto done3;
    }
    if (!comparetext(arg1, 369084u)) {
        value3 = 1257088u;
        word0 = 1273556u;
        goto done3;
    }
    if (!comparetext(arg1, 367506u)) {
        value3 = 1273568u;
        word0 = 1295875u;
        goto done3;
    }
    if (!comparetext(arg1, 368300u)) {
        value3 = 1295888u;
        word0 = 1309440u;
        goto done3;
    }
    if (!comparetext(arg1, 369270u)) {
        value3 = 1309456u;
        word0 = 1330771u;
        goto done3;
    }
    if (!comparetext(arg1, 367318u)) {
        value3 = 1330784u;
        word0 = 1344209u;
        goto done3;
    }
    if (!comparetext(arg1, 368655u)) {
        value3 = 1344224u;
        word0 = 1350463u;
        goto done3;
    }
    if (!comparetext(arg1, 367821u)) {
        value3 = 1350464u;
        word0 = 1350481u;
        goto done3;
    }
    if (!comparetext(arg1, 367176u)) {
        value3 = 1350496u;
        word0 = 1351985u;
        goto done3;
    }
    if (!comparetext(arg1, 367962u)) {
        value3 = 1352000u;
        word0 = 1352702u;
        goto done3;
    }
    if (!comparetext(arg1, 368799u)) {
        value3 = 1352704u;
        word0 = 1363645u;
        goto done3;
    }
    if (!comparetext(arg1, 368122u)) {
        value3 = 1363648u;
        word0 = 1384922u;
        goto done3;
    }
    if (!comparetext(arg1, 368470u)) {
        value3 = 1384928u;
        word0 = 1386701u;
        goto done3;
    }
    if (!comparetext(arg1, 367672u)) {
        value3 = 1386704u;
        word0 = 1400580u;
        goto done3;
    }
    if (!comparetext(arg1, 368970u)) {
        value3 = 1400592u;
        word0 = 1401379u;
        goto done3;
    }
    if (!comparetext(arg1, 369102u)) {
        value3 = 1401392u;
        word0 = 1415893u;
        goto done3;
    }
    if (!comparetext(arg1, 367338u)) {
        value3 = 1415904u;
        word0 = 1438295u;
        goto done3;
    }
    if (!comparetext(arg1, 368144u)) {
        value3 = 1438304u;
        word0 = 1451856u;
        goto done3;
    }
    if (!comparetext(arg1, 369120u)) {
        value3 = 1451872u;
        word0 = 1473301u;
        goto done3;
    }
    if (!comparetext(arg1, 367198u)) {
        value3 = 1473312u;
        word0 = 1486849u;
        goto done3;
    }
    if (!comparetext(arg1, 368511u)) {
        value3 = 1486864u;
        word0 = 1493100u;
        goto done3;
    }
    if (!comparetext(arg1, 367695u)) {
        value3 = 1493104u;
        word0 = 1493120u;
        goto done3;
    }
    if (!comparetext(arg1, 367044u)) {
        value3 = 1493136u;
        word0 = 1494625u;
        goto done3;
    }
    if (!comparetext(arg1, 367842u)) {
        value3 = 1494640u;
        word0 = 1495357u;
        goto done3;
    }
    if (!comparetext(arg1, 368679u)) {
        value3 = 1495360u;
        word0 = 1504126u;
        goto done3;
    }
    if (!comparetext(arg1, 367990u)) {
        value3 = 1504128u;
        word0 = 1522776u;
        goto done3;
    }
    if (!comparetext(arg1, 368326u)) {
        value3 = 1522784u;
        word0 = 1524557u;
        goto done3;
    }
    if (!comparetext(arg1, 367534u)) {
        value3 = 1524560u;
        word0 = 1538483u;
        goto done3;
    }
    if (!comparetext(arg1, 368826u)) {
        value3 = 1538496u;
        word0 = 1539310u;
        goto done3;
    }
    if (!comparetext(arg1, 368994u)) {
        value3 = 1539312u;
        word0 = 1553496u;
        goto done3;
    }
    if (!comparetext(arg1, 382318u)) {
        value3 = 1553504u;
        word0 = 1554848u;
        goto done3;
    }
    if (!comparetext(arg1, 387496u)) {
        value3 = 1554864u;
        word0 = 1559648u;
        goto done3;
    }
    if (!comparetext(arg1, 387378u)) {
        value3 = 1559664u;
        word0 = 2301366u;
        goto done3;
    }
    if (!comparetext(arg1, 387625u)) {
        value3 = 2301376u;
        word0 = 2303108u;
        goto done3;
    }
    if (!comparetext(arg1, 387592u)) {
        value3 = 2303120u;
        word0 = 2304852u;
        goto done3;
    }
    if (!comparetext(arg1, 387559u)) {
        value3 = 2304864u;
        word0 = 2306282u;
        goto done3;
    }
    if (!comparetext(arg1, 387526u)) {
        value3 = 2306288u;
        word0 = 2307600u;
        goto done3;
    }
    if (!comparetext(arg1, 387507u)) {
        value3 = 2307616u;
        word0 = 2308896u;
        goto done3;
    }
    if (!comparetext(arg1, 387485u)) {
        value3 = 2308912u;
        word0 = 2314671u;
        goto done3;
    }
    if (!comparetext(arg1, 387462u)) {
        value3 = 2314672u;
        word0 = 2317349u;
        goto done3;
    }
    if (!comparetext(arg1, 387396u)) {
        value3 = 2317360u;
        word0 = 2368680u;
        goto done3;
    }
    if (!comparetext(arg1, 387179u)) {
        value3 = 2368688u;
        word0 = 2373969u;
        goto done3;
    }
    if (!comparetext(arg1, 387430u)) {
        value3 = 2373984u;
        word0 = 2397564u;
        goto done3;
    }
    if (!comparetext(arg1, 387276u)) {
        value3 = 2397568u;
        word0 = 2503558u;
        goto done3;
    }
    if (!comparetext(arg1, 387324u)) {
        value3 = 2503568u;
        word0 = 2520333u;
        goto done3;
    }
    if (!comparetext(arg1, 387231u)) {
        value3 = 2520336u;
        word0 = 2531497u;
        goto done3;
    }
    if (!comparetext(arg1, 387142u)) {
        value3 = 2531504u;
        word0 = 2535605u;
        goto done3;
    }
    if (!comparetext(arg1, 387356u)) {
        value3 = 2535616u;
        word0 = 2539647u;
        goto done3;
    }
    if (!comparetext(arg1, 387199u)) {
        value3 = 2539648u;
        word0 = 2753993u;
        goto done3;
    }
    if (!comparetext(arg1, 387162u)) {
        value3 = 2754000u;
        word0 = 2794820u;
        goto done3;
    }
    if (!comparetext(arg1, 387293u)) {
        value3 = 2794832u;
        word0 = 3077587u;
        goto done3;
    }
    if (!comparetext(arg1, 387417u)) {
        value3 = 3077600u;
        word0 = 3137846u;
        goto done3;
    }
    if (!comparetext(arg1, 387446u)) {
        value3 = 3137856u;
        word0 = 3459943u;
        goto done3;
    }
    if (!comparetext(arg1, 387309u)) {
        value3 = 3459952u;
        word0 = 3836808u;
        goto done3;
    }
    if (!comparetext(arg1, 387611u)) {
        value3 = 3836816u;
        word0 = 3840619u;
        goto done3;
    }
    if (!comparetext(arg1, 387578u)) {
        value3 = 3840624u;
        word0 = 3844372u;
        goto done3;
    }
    if (!comparetext(arg1, 387545u)) {
        value3 = 3844384u;
        word0 = 3848131u;
        goto done3;
    }
    if (!comparetext(arg1, 387215u)) {
        value3 = 3848144u;
        word0 = 3919824u;
        goto done3;
    }
    if (!comparetext(arg1, 387250u)) {
        value3 = 3919840u;
        word0 = 3935750u;
        goto done3;
    }
    if (!comparetext(arg1, 387342u)) {
        value3 = 3935760u;
        word0 = 3937465u;
        goto done3;
    }
    if (!comparetext(arg1, 388933u)) {
        value3 = 3937472u;
        word0 = 3942523u;
        goto done3;
    }
    if (!comparetext(arg1, 388947u)) {
        value3 = 3942528u;
        word0 = 3950395u;
        goto done3;
    }
    if (!comparetext(arg1, 388880u)) {
        value3 = 3950400u;
        word0 = 3950968u;
        goto done3;
    }
    if (!comparetext(arg1, 372030u)) {
        value3 = 3950976u;
        word0 = 3951014u;
        goto done3;
    }
    if (!comparetext(arg1, 374899u)) {
        value3 = 3951024u;
        word0 = 3952060u;
        goto done3;
    }
    if (!comparetext(arg1, 388992u)) {
        value3 = 3952064u;
        word0 = 3952279u;
        goto done3;
    }
    if (!comparetext(arg1, 391680u)) {
        value3 = 3952288u;
        word0 = 3953940u;
        goto done3;
    }
    if (!comparetext(arg1, 389689u)) {
        value3 = 3953952u;
        word0 = 3955480u;
        goto done3;
    }
    if (!comparetext(arg1, 390106u)) {
        value3 = 3955488u;
        word0 = 3956744u;
        goto done3;
    }
    if (!comparetext(arg1, 391573u)) {
        value3 = 3956752u;
        word0 = 3958618u;
        goto done3;
    }
    if (!comparetext(arg1, 389880u)) {
        value3 = 3958624u;
        word0 = 3961348u;
        goto done3;
    }
    if (!comparetext(arg1, 390332u)) {
        value3 = 3961360u;
        word0 = 3963421u;
        goto done3;
    }
    if (!comparetext(arg1, 390875u)) {
        value3 = 3963424u;
        word0 = 3966363u;
        goto done3;
    }
    if (!comparetext(arg1, 391659u)) {
        value3 = 3966368u;
        word0 = 3968881u;
        goto done3;
    }
    if (!comparetext(arg1, 390748u)) {
        value3 = 3968896u;
        word0 = 3970583u;
        goto done3;
    }
    if (!comparetext(arg1, 390394u)) {
        value3 = 3970592u;
        word0 = 3971923u;
        goto done3;
    }
    if (!comparetext(arg1, 390896u)) {
        value3 = 3971936u;
        word0 = 3974782u;
        goto done3;
    }
    if (!comparetext(arg1, 388858u)) {
        value3 = 3974784u;
        word0 = 3975474u;
        goto done3;
    }
    if (!comparetext(arg1, 391633u)) {
        value3 = 3975488u;
        word0 = 3977188u;
        goto done3;
    }
    if (!comparetext(arg1, 391553u)) {
        value3 = 3977200u;
        word0 = 3980022u;
        goto done3;
    }
    if (!comparetext(arg1, 389860u)) {
        value3 = 3980032u;
        word0 = 3983635u;
        goto done3;
    }
    if (!comparetext(arg1, 390311u)) {
        value3 = 3983648u;
        word0 = 3985969u;
        goto done3;
    }
    if (!comparetext(arg1, 390853u)) {
        value3 = 3985984u;
        word0 = 3989698u;
        goto done3;
    }
    if (!comparetext(arg1, 391800u)) {
        value3 = 3989712u;
        word0 = 3990898u;
        goto done3;
    }
    if (!comparetext(arg1, 391280u)) {
        value3 = 3990912u;
        word0 = 3992197u;
        goto done3;
    }
    if (!comparetext(arg1, 389517u)) {
        value3 = 3992208u;
        word0 = 3993508u;
        goto done3;
    }
    if (!comparetext(arg1, 389343u)) {
        value3 = 3993520u;
        word0 = 3995017u;
        goto done3;
    }
    if (!comparetext(arg1, 389143u)) {
        value3 = 3995024u;
        word0 = 3996532u;
        goto done3;
    }
    if (!comparetext(arg1, 389104u)) {
        value3 = 3996544u;
        word0 = 3997961u;
        goto done3;
    }
    if (!comparetext(arg1, 390566u)) {
        value3 = 3997968u;
        word0 = 3999082u;
        goto done3;
    }
    if (!comparetext(arg1, 390085u)) {
        value3 = 3999088u;
        word0 = 4000072u;
        goto done3;
    }
    if (!comparetext(arg1, 389820u)) {
        value3 = 4000080u;
        word0 = 4001015u;
        goto done3;
    }
    if (!comparetext(arg1, 391741u)) {
        value3 = 4001024u;
        word0 = 4006605u;
        goto done3;
    }
    if (!comparetext(arg1, 389710u)) {
        value3 = 4006608u;
        word0 = 4010646u;
        goto done3;
    }
    if (!comparetext(arg1, 391261u)) {
        value3 = 4010656u;
        word0 = 4014126u;
        goto done3;
    }
    if (!comparetext(arg1, 390547u)) {
        value3 = 4014128u;
        word0 = 4016399u;
        goto done3;
    }
    if (!comparetext(arg1, 390146u)) {
        value3 = 4016400u;
        word0 = 4017869u;
        goto done3;
    }
    if (!comparetext(arg1, 390810u)) {
        value3 = 4017872u;
        word0 = 4021334u;
        goto done3;
    }
    if (!comparetext(arg1, 389010u)) {
        value3 = 4021344u;
        word0 = 4026630u;
        goto done3;
    }
    if (!comparetext(arg1, 388835u)) {
        value3 = 4026640u;
        word0 = 4027728u;
        goto done3;
    }
    if (!comparetext(arg1, 391321u)) {
        value3 = 4027744u;
        word0 = 4032767u;
        goto done3;
    }
    if (!comparetext(arg1, 389558u)) {
        value3 = 4032768u;
        word0 = 4038033u;
        goto done3;
    }
    if (!comparetext(arg1, 389384u)) {
        value3 = 4038048u;
        word0 = 4043312u;
        goto done3;
    }
    if (!comparetext(arg1, 389184u)) {
        value3 = 4043328u;
        word0 = 4048465u;
        goto done3;
    }
    if (!comparetext(arg1, 391454u)) {
        value3 = 4048480u;
        word0 = 4049861u;
        goto done3;
    }
    if (!comparetext(arg1, 390626u)) {
        value3 = 4049872u;
        word0 = 4051260u;
        goto done3;
    }
    if (!comparetext(arg1, 390227u)) {
        value3 = 4051264u;
        word0 = 4052506u;
        goto done3;
    }
    if (!comparetext(arg1, 388906u)) {
        value3 = 4052512u;
        word0 = 4054191u;
        goto done3;
    }
    if (!comparetext(arg1, 388969u)) {
        value3 = 4054192u;
        word0 = 4054407u;
        goto done3;
    }
    if (!comparetext(arg1, 391054u)) {
        value3 = 4054416u;
        word0 = 4056591u;
        goto done3;
    }
    if (!comparetext(arg1, 389918u)) {
        value3 = 4056592u;
        word0 = 4058532u;
        goto done3;
    }
    if (!comparetext(arg1, 390438u)) {
        value3 = 4058544u;
        word0 = 4059847u;
        goto done3;
    }
    if (!comparetext(arg1, 391821u)) {
        value3 = 4059856u;
        word0 = 4061164u;
        goto done3;
    }
    if (!comparetext(arg1, 391761u)) {
        value3 = 4061168u;
        word0 = 4063123u;
        goto done3;
    }
    if (!comparetext(arg1, 389730u)) {
        value3 = 4063136u;
        word0 = 4065233u;
        goto done3;
    }
    if (!comparetext(arg1, 389496u)) {
        value3 = 4065248u;
        word0 = 4067431u;
        goto done3;
    }
    if (!comparetext(arg1, 389296u)) {
        value3 = 4067440u;
        word0 = 4069387u;
        goto done3;
    }
    if (!comparetext(arg1, 389987u)) {
        value3 = 4069392u;
        word0 = 4071079u;
        goto done3;
    }
    if (!comparetext(arg1, 391301u)) {
        value3 = 4071088u;
        word0 = 4073126u;
        goto done3;
    }
    if (!comparetext(arg1, 389538u)) {
        value3 = 4073136u;
        word0 = 4075172u;
        goto done3;
    }
    if (!comparetext(arg1, 389364u)) {
        value3 = 4075184u;
        word0 = 4077232u;
        goto done3;
    }
    if (!comparetext(arg1, 389164u)) {
        value3 = 4077248u;
        word0 = 4079287u;
        goto done3;
    }
    if (!comparetext(arg1, 391613u)) {
        value3 = 4079296u;
        word0 = 4081524u;
        goto done3;
    }
    if (!comparetext(arg1, 390728u)) {
        value3 = 4081536u;
        word0 = 4081640u;
        goto done3;
    }
    if (!comparetext(arg1, 391201u)) {
        value3 = 4081648u;
        word0 = 4081798u;
        goto done3;
    }
    if (!comparetext(arg1, 390027u)) {
        value3 = 4081808u;
        word0 = 4081919u;
        goto done3;
    }
    if (!comparetext(arg1, 391535u)) {
        value3 = 4081920u;
        word0 = 4083205u;
        goto done3;
    }
    if (!comparetext(arg1, 389671u)) {
        value3 = 4083216u;
        word0 = 4084516u;
        goto done3;
    }
    if (!comparetext(arg1, 389478u)) {
        value3 = 4084528u;
        word0 = 4086025u;
        goto done3;
    }
    if (!comparetext(arg1, 389278u)) {
        value3 = 4086032u;
        word0 = 4087540u;
        goto done3;
    }
    if (!comparetext(arg1, 389125u)) {
        value3 = 4087552u;
        word0 = 4088969u;
        goto done3;
    }
    if (!comparetext(arg1, 391782u)) {
        value3 = 4088976u;
        word0 = 4091758u;
        goto done3;
    }
    if (!comparetext(arg1, 390510u)) {
        value3 = 4091760u;
        word0 = 4093439u;
        goto done3;
    }
    if (!comparetext(arg1, 391223u)) {
        value3 = 4093440u;
        word0 = 4097732u;
        goto done3;
    }
    if (!comparetext(arg1, 390048u)) {
        value3 = 4097744u;
        word0 = 4099456u;
        goto done3;
    }
    if (!comparetext(arg1, 390942u)) {
        value3 = 4099472u;
        word0 = 4103826u;
        goto done3;
    }
    if (!comparetext(arg1, 391243u)) {
        value3 = 4103840u;
        word0 = 4106948u;
        goto done3;
    }
    if (!comparetext(arg1, 390529u)) {
        value3 = 4106960u;
        word0 = 4109736u;
        goto done3;
    }
    if (!comparetext(arg1, 390067u)) {
        value3 = 4109744u;
        word0 = 4112672u;
        goto done3;
    }
    if (!comparetext(arg1, 389802u)) {
        value3 = 4112688u;
        word0 = 4115245u;
        goto done3;
    }
    if (!comparetext(arg1, 390127u)) {
        value3 = 4115248u;
        word0 = 4116945u;
        goto done3;
    }
    if (!comparetext(arg1, 391129u)) {
        value3 = 4116960u;
        word0 = 4121392u;
        goto done3;
    }
    if (!comparetext(arg1, 390008u)) {
        value3 = 4121408u;
        word0 = 4123103u;
        goto done3;
    }
    if (!comparetext(arg1, 390790u)) {
        value3 = 4123104u;
        word0 = 4126555u;
        goto done3;
    }
    if (!comparetext(arg1, 391415u)) {
        value3 = 4126560u;
        word0 = 4128081u;
        goto done3;
    }
    if (!comparetext(arg1, 389632u)) {
        value3 = 4128096u;
        word0 = 4129588u;
        goto done3;
    }
    if (!comparetext(arg1, 389458u)) {
        value3 = 4129600u;
        word0 = 4131016u;
        goto done3;
    }
    if (!comparetext(arg1, 389258u)) {
        value3 = 4131024u;
        word0 = 4132320u;
        goto done3;
    }
    if (!comparetext(arg1, 389751u)) {
        value3 = 4132336u;
        word0 = 4134306u;
        goto done3;
    }
    if (!comparetext(arg1, 391508u)) {
        value3 = 4134320u;
        word0 = 4137531u;
        goto done3;
    }
    if (!comparetext(arg1, 390680u)) {
        value3 = 4137536u;
        word0 = 4143595u;
        goto done3;
    }
    if (!comparetext(arg1, 390283u)) {
        value3 = 4143600u;
        word0 = 4149051u;
        goto done3;
    }
    if (!comparetext(arg1, 391149u)) {
        value3 = 4149056u;
        word0 = 4155983u;
        goto done3;
    }
    if (!comparetext(arg1, 391397u)) {
        value3 = 4155984u;
        word0 = 4157142u;
        goto done3;
    }
    if (!comparetext(arg1, 389614u)) {
        value3 = 4157152u;
        word0 = 4158320u;
        goto done3;
    }
    if (!comparetext(arg1, 389440u)) {
        value3 = 4158336u;
        word0 = 4159484u;
        goto done3;
    }
    if (!comparetext(arg1, 389240u)) {
        value3 = 4159488u;
        word0 = 4160655u;
        goto done3;
    }
    if (!comparetext(arg1, 389086u)) {
        value3 = 4160656u;
        word0 = 4165354u;
        goto done3;
    }
    if (!comparetext(arg1, 391349u)) {
        value3 = 4165360u;
        word0 = 4167272u;
        goto done3;
    }
    if (!comparetext(arg1, 389586u)) {
        value3 = 4167280u;
        word0 = 4169169u;
        goto done3;
    }
    if (!comparetext(arg1, 389412u)) {
        value3 = 4169184u;
        word0 = 4171066u;
        goto done3;
    }
    if (!comparetext(arg1, 389212u)) {
        value3 = 4171072u;
        word0 = 4172981u;
        goto done3;
    }
    if (!comparetext(arg1, 391004u)) {
        value3 = 4172992u;
        word0 = 4174430u;
        goto done3;
    }
    if (!comparetext(arg1, 391481u)) {
        value3 = 4174432u;
        word0 = 4175560u;
        goto done3;
    }
    if (!comparetext(arg1, 390653u)) {
        value3 = 4175568u;
        word0 = 4176598u;
        goto done3;
    }
    if (!comparetext(arg1, 390255u)) {
        value3 = 4176608u;
        word0 = 4177741u;
        goto done3;
    }
    if (!comparetext(arg1, 390962u)) {
        value3 = 4177744u;
        word0 = 4181471u;
        goto done3;
    }
    if (!comparetext(arg1, 389841u)) {
        value3 = 4181472u;
        word0 = 4184157u;
        goto done3;
    }
    if (!comparetext(arg1, 390166u)) {
        value3 = 4184160u;
        word0 = 4185653u;
        goto done3;
    }
    if (!comparetext(arg1, 391592u)) {
        value3 = 4185664u;
        word0 = 4186569u;
        goto done3;
    }
    if (!comparetext(arg1, 390707u)) {
        value3 = 4186576u;
        word0 = 4188104u;
        goto done3;
    }
    if (!comparetext(arg1, 390352u)) {
        value3 = 4188112u;
        word0 = 4189487u;
        goto done3;
    }
    if (!comparetext(arg1, 391178u)) {
        value3 = 4189488u;
        word0 = 4191082u;
        goto done3;
    }
    if (!comparetext(arg1, 391105u)) {
        value3 = 4191088u;
        word0 = 4203016u;
        goto done3;
    }
    if (!comparetext(arg1, 389965u)) {
        value3 = 4203024u;
        word0 = 4210151u;
        goto done3;
    }
    if (!comparetext(arg1, 390487u)) {
        value3 = 4210160u;
        word0 = 4214651u;
        goto done3;
    }
    if (!comparetext(arg1, 391701u)) {
        value3 = 4214656u;
        word0 = 4214761u;
        goto done3;
    }
    if (!comparetext(arg1, 390769u)) {
        value3 = 4214768u;
        word0 = 4215045u;
        goto done3;
    }
    if (!comparetext(arg1, 390416u)) {
        value3 = 4215056u;
        word0 = 4215309u;
        goto done3;
    }
    if (!comparetext(arg1, 390919u)) {
        value3 = 4215312u;
        word0 = 4215574u;
        goto done3;
    }
    if (!comparetext(arg1, 389037u)) {
        value3 = 4215584u;
        word0 = 4216222u;
        goto done3;
    }
    if (!comparetext(arg1, 389317u)) {
        value3 = 4216224u;
        word0 = 4216775u;
        goto done3;
    }
    if (!comparetext(arg1, 389062u)) {
        value3 = 4216784u;
        word0 = 4216999u;
        goto done3;
    }
    if (!comparetext(arg1, 387097u)) {
        value3 = 4217008u;
        word0 = 4352097u;
        goto done3;
    }
    if (!comparetext(arg1, 387115u)) {
        value3 = 4352112u;
        word0 = 4352295u;
        goto done3;
    }
    if (!comparetext(arg1, 391078u)) {
        value3 = 4352304u;
        word0 = 4365481u;
        goto done3;
    }
    if (!comparetext(arg1, 389940u)) {
        value3 = 4365488u;
        word0 = 4373919u;
        goto done3;
    }
    if (!comparetext(arg1, 390461u)) {
        value3 = 4373920u;
        word0 = 4377515u;
        goto done3;
    }
    if (!comparetext(arg1, 390983u)) {
        value3 = 4377520u;
        word0 = 4378492u;
        goto done3;
    }
    if (!comparetext(arg1, 390587u)) {
        value3 = 4378496u;
        word0 = 4379115u;
        goto done3;
    }
    if (!comparetext(arg1, 390186u)) {
        value3 = 4379120u;
        word0 = 4379470u;
        goto done3;
    }
    if (!comparetext(arg1, 391033u)) {
        value3 = 4379472u;
        word0 = 4388226u;
        goto done3;
    }
    if (!comparetext(arg1, 389899u)) {
        value3 = 4388240u;
        word0 = 4395949u;
        goto done3;
    }
    if (!comparetext(arg1, 390374u)) {
        value3 = 4395952u;
        word0 = 4401131u;
        goto done3;
    }
    if (!comparetext(arg1, 391377u)) {
        value3 = 4401136u;
        word0 = 4401244u;
        goto done3;
    }
    if (!comparetext(arg1, 390606u)) {
        value3 = 4401248u;
        word0 = 4401528u;
        goto done3;
    }
    if (!comparetext(arg1, 390206u)) {
        value3 = 4401536u;
        word0 = 4401792u;
        goto done3;
    }
    if (!comparetext(arg1, 390831u)) {
        value3 = 4401808u;
        word0 = 4402073u;
        goto done3;
    }
    if (!comparetext(arg1, 391722u)) {
        value3 = 4402080u;
        word0 = 4406050u;
        goto done3;
    }
    if (!comparetext(arg1, 391435u)) {
        value3 = 4406064u;
        word0 = 4411048u;
        goto done3;
    }
    if (!comparetext(arg1, 389652u)) {
        value3 = 4411056u;
        word0 = 4416027u;
        goto done3;
    }
    if (!(comparetext(arg1, 389777u))) {
        value3 = 4416032u;
        word0 = 4418311u;
    done3:;
        arg1 = word0;
        store<U32>(arg2, 0, value3);
        store<U32>(arg3, 0, arg1);
    }
}

// 原函式 858
void strings858(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    value2 = textlength(arg2);
    if (value2 < 4294967280u) {
        if (value2 >= 11u) {
            value4 = (value2 + 16u) & 4294967280u;
            value3 = newblock(value4);
            store<U32>(arg1, 8, (value4 | 2147483648u));
            store<U32>(arg1, 0, value3);
            store<U32>(arg1, 4, value2);
            goto done4;
        }
        store<U8>(arg1, 11, value2);
        value3 = arg1;
        if (value2) {
        done4:;
            word0 = copymemory(value3, arg2, value2);
        }
        store<U8>((value2 + value3), 0u, 0u);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 913
void printline(U32 input) {
    U32 word0, word2;
    word0 = load<U32>(4612436u, 0);
    word2 = input;
    input = textlength(input);
    word2 = writerecords(word2, 1u, input, 4612360u) != input;
    if (S32((word2 ? 4294967295u : 0u)) < 0) goto done2;
    if (load<U32>(4612440u, 0) == 10u) goto done3;
    input = load<U32>(4612380u, 0);
    if (input == load<U32>(4612376u, 0)) goto done3;
    store<U32>(4612380u, 0, (input + 1u));
    store<U8>(input, 0, 10u);
    goto done2;
done3:;
    indirect1632(4612360u);
done2:;
}

// 原函式 926
U32 strings926(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word2;
    if (!arg2) goto done2;
    if (!load<U8>(arg2, 0)) goto done2;
    if (recordreaders592(arg2, 32u)) goto done2;
    value2 = readenv(arg2);
    if (value2) {
        if ((recordreaders695(value2) & 1u)) goto done2;
    }
    value4 = textlength(arg2);
    arg1 = load<U32>(arg1, 1076);
    word0 = load<U32>(arg1, 8);
    word2 = load<U32>(arg1, 104);
    value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, 12373u);
    if (!value2) goto done2;
    if (!load<U8>(value2, 0)) goto done2;
    arg1 = value2;
    do {
        arg1 = buffers675(arg1, arg2);
        word0 = arg1;
        if (!word0) goto done2;
        if (arg1 != value2) {
            if (U32(load<U8>((arg1 - 1u), 0u)) != 32u) goto done5;
        }
        if ((U32(load<U8>((arg1 + value4), 0u)) | 32u) != 32u) goto done5;
        value3 = 1u;
        goto done2;
    done5:;
        arg1 = arg1 + value4;
    repeat7:;
        value5 = load<U8>(arg1, 0);
        if (!value5) {
            return value5;
        }
    } while (value5 == 32u);
    ++arg1;
    goto repeat7;
done2:;
    return value3;
}

// 原函式 931
void strings931(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, word0, word1;
    U64 value4 = 0, value5 = 0;
    F64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(16);
    if (!browsercall13()) goto done3;
    value1 = readenv(413906u);
    value2 = load<U32>(6564616u, 0);
    if (!value2) goto done5;
    do {
        word1 = load<U32>(value2, 0);
        if (!comparetext(413906u, word1)) {
            if (value1) {
                if (load<U32>(value2, 8) != 2u) goto done4;
            }
            value1 = load<U32>(value2, 4);
            goto done5;
        }
        value2 = load<U32>(value2, 16);
    } while (value2);
done5:;
    if (!value1) goto done2;
done4:;
    value2 = load<U8>(value1, 0);
    if (value2 == 48u) goto done3;
    if (!value2) goto done2;
    if (recordreaders522(value1, 394568u)) goto done2;
done3:;
    value1 = udiv(input, 1000u);
    value2 = (input + (value1 * 4294966296u)) * 1000000u;
    value4 = U64(value1);
    do {
        store<U32>(frame, 8, value2);
        store<U64>(frame, 0, value4);
        store<U32>(6568180u, 0, 0u);
        input = 28u;
        if (!frame) goto done11;
        value1 = load<U32>(frame, 8);
        if (value1 > 999999999u) goto done11;
        value5 = load<U64>(frame, 0);
        if (S64(value5) < S64(0ull)) goto done11;
        value6 = (F64(S64(value5)) * 1000.0) + (F64(S32(value1)) / 1000000.0);
        value7 = browsercall12();
        do {
        } while ((browsercall12() - value7) < value6);
        input = 0u;
    done11:;
        input = 0u - input;
        if (input >= 4294963201u) {
            store<U32>(6568180u, 0, (0u - input));
            word0 = 4294967295u;
            goto done13;
        }
        word0 = input;
    done13:;
        if (!word0) goto done10;
    } while (load<U32>(6568180u, 0) == 27u);
done10:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 966
U32 strings966(U32 input) {
    U32 value1 = 0;
    value1 = textlength(input) + 1u;
    const U32 allocatedblock = allocblock(value1);
    if (!allocatedblock) {
        return 0u;
    }
    return copymemory(allocatedblock, input, value1);
}

// 原函式 1017
void strings1017(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    frame = clientmem::pushframe(192);
    store<U32>(frame, 188, 0u);
    if (!arg1) {
        store<U32>(frame, 0, 392148u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value2 = buffers675(arg1, 418435u);
    word0 = value2;
    if (!word0) goto done4;
    value7 = load<U8>(value2, 5);
    value2 = U32((value2 + 5u) + U32(value7 == 33u));
repeat5:;
    value3 = load<U8>(value2, 0);
    if (!value3) goto done6;
    if (value3 == 44u) goto done6;
    if (value3 == 58u) goto done6;
    if (value5 > 126u) goto done6;
    store<U8>(((frame + 48u) + value5), 0u, value3);
    ++value5;
    ++value2;
    goto repeat5;
done6:;
    value3 = 0u;
    store<U8>(((frame + 48u) + value5), 0u, 0u);
    word0 = 0u;
    if (U32(load<U8>(value2, 0)) != 58u) goto done7;
    word0 = 0u;
    if (U32(load<U8>(value2, 1)) != 61u) goto done7;
    word0 = recordreaders695((value2 + 2u));
done7:;
    value2 = word0;
    if (load<U8>(frame, 48)) {
        value3 = readenv((frame + 48u));
    }
    value5 = load<U32>(6564616u, 0);
    word0 = value5;
    if (!word0) goto done11;
    do {
        word1 = load<U32>(value5, 0);
        if (!(comparetext((frame + 48u), word1))) {
            if (value3) {
                if (load<U32>(value5, 8) != 2u) goto done10;
            }
            value3 = load<U32>(value5, 4);
            goto done11;
        }
        value5 = load<U32>(value5, 16);
    } while (value5);
done11:;
    if (!value3) goto done9;
done10:;
    value5 = load<U8>(value3, 0);
    word0 = value5;
    if (!word0) goto done9;
    if (value5 != 48u) {
        value2 = 1u;
        if (recordreaders522(value3, 394568u)) goto done9;
    }
    value2 = 0u;
done9:;
    if (U32(value7 == 33u) ? U32(!value2) : value2) goto done4;
    goto done2;
done4:;
    value2 = recordreaders592(arg1, 44u);
    if (value2) {
        value8 = 1u;
        value2 = value2 - arg1;
        value3 = value2 + 1u;
        word1 = clientstate::allocatehook::get();
        value3 = reinterpret_cast<U32(*)(U32)>(word1)((value3 ? value3 : 1u));
        if (value3) goto done16;
        sdlerror(363739u, 0u);
    }
    store<U32>(frame, 16, arg1);
    sdlerror(377708u, (frame + 16u));
    goto done2;
done16:;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value7 = copymemory(value3, arg1, value2);
    store<U8>((value7 + value2), 0u, 0u);
    value9 = recordreaders522(value7, 370543u);
    if (value9) {
        value8 = U32(recordreaders522(value7, 369558u) != 0u);
    }
    value2 = textlength(value7);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    value3 = value2 & 4294967294u;
    if (value3) {
        value2 = frame + 48u;
        value3 = (value3 - 1u) >> 1;
        value10 = U32(value2 + U32(U32(value3 < 15u) ? value3 : 15u));
        value5 = 0u;
        do {
            value3 = value2;
            value6 = load<U8>((value5 + value7), 0u);
            value2 = value6 - 48u;
            word0 = value2;
            if ((word0 & 255u) < 10u) goto done21;
            if (((value6 - 65u) & 255u) <= 5u) {
                value2 = value6 - 55u;
                goto done21;
            }
            value2 = U32(U32(((value6 - 97u) & 255u) < 6u) ? (value6 - 87u) : 0u);
        done21:;
            value11 = value2 << 4;
            value6 = load<U8>((value7 + (value5 | 1u)), 0u);
            value2 = value6 - 48u;
            word0 = value2;
            if ((word0 & 255u) < 10u) goto done23;
            if (((value6 - 65u) & 255u) <= 5u) {
                value2 = value6 - 55u;
                goto done23;
            }
            value2 = U32(U32(((value6 - 97u) & 255u) < 6u) ? (value6 - 87u) : 0u);
        done23:;
            store<U8>(value3, 0, (value2 | value11));
            value2 = value3 + 1u;
            value5 = value5 + 2u;
        } while (value3 != value10);
    }
    word0 = value7;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    store<U64>(frame, 40, load<U64>(frame, 56));
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    store<U64>(frame, 32, load<U64>(frame, 48));
    arg1 = strings1133((frame + 32u), arg1, (frame + 188u), arg2);
    if (!arg1) goto done2;
    if (load<U32>(frame, 188)) goto done2;
    if (!value9) {
        store<U32>(6564600u, 0, arg1);
        goto done2;
    }
    if (value8) goto done2;
    store<U32>(6564604u, 0, arg1);
done2:;
    clientmem::popframe(frame, 192);
}

// 原函式 1132
U32 strings1132(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    value5 = (arg1 << 16) | arg2;
    value6 = readenv(416752u);
    value2 = load<U32>(6564616u, 0);
    if (!value2) goto done5;
    do {
        word1 = load<U32>(value2, 0);
        if (!comparetext(416752u, word1)) {
            if (value6) {
                if (load<U32>(value2, 8) != 2u) goto done4;
            }
            value6 = load<U32>(value2, 4);
            goto done5;
        }
        value2 = load<U32>(value2, 16);
    } while (value2);
done5:;
    if (!value6) goto done3;
done4:;
    store<U32>(value4, 16, arg1);
    store<U32>(value4, 20, arg2);
    value3 = value4 + 32u;
    recordwriters473(value3, 32u, 418295u, (value4 + 16u));
    value2 = buffers675(value6, value3);
    if (value2) goto done9;
    store<U32>(value4, 4, arg2);
    store<U32>(value4, 0, arg1);
    arg1 = value4 + 32u;
    recordwriters473(arg1, 32u, 418406u, value4);
    value2 = buffers675(value6, arg1);
    if (value2) goto done9;
    value3 = 0u;
    goto done3;
done9:;
    value3 = 0u;
    arg1 = (textlength((value4 + 32u))) + value2;
    word2 = recordreaders1127(arg1, 402412u, 18u);
    arg1 = (word2 ? 0u : 18u) + arg1;
    if (!arg1) goto done3;
    word0 = 31u;
    if (!recordreaders619(arg1, 423062u, 7u)) goto done2;
    word0 = 32u;
    if (!recordreaders619(arg1, 395186u, 7u)) goto done2;
    word0 = 33u;
    if (!recordreaders619(arg1, 421270u, 3u)) goto done2;
    word0 = 34u;
    if (!recordreaders619(arg1, 420798u, 3u)) goto done2;
    word0 = 45u;
    if (!recordreaders619(arg1, 420018u, 3u)) goto done2;
    word0 = 38u;
    if (!recordreaders619(arg1, 381512u, 9u)) goto done2;
    word2 = recordreaders619(arg1, 384808u, 5u);
    word0 = word2 ? 30u : 2u;
    goto done2;
done3:;
    do {
        if ((load<U32>(((value3 * 12u) + 4576768u), 0u)) == value5) {
            value2 = value3;
            goto done10;
        }
        value2 = value3 + 1u;
        if (value5 == (load<U32>(((value2 * 12u) + 4576768u), 0u))) goto done10;
        value2 = value3 + 2u;
        if (value5 == (load<U32>(((value2 * 12u) + 4576768u), 0u))) goto done10;
        value2 = value3 + 3u;
        if (value5 == (load<U32>(((value2 * 12u) + 4576768u), 0u))) goto done10;
        value2 = value3 + 4u;
        if (value5 == (load<U32>(((value2 * 12u) + 4576768u), 0u))) goto done10;
        value3 = value3 + 5u;
        word0 = value3;
    } while (word0 != 500u);
    word0 = 30u;
    goto done2;
done10:;
    word0 = load<U32>(((value2 * 12u) + 4576772u), 0u);
done2:;
    value2 = word0;
    clientmem::popframe(value4, 64);
    return value2;
}

// 原函式 1133
U32 strings1133(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(160);
    value5 = recordreaders592(arg2, 44u);
    if (!value5) goto done4;
    value8 = value5 + 1u;
    value7 = recordreaders592(value8, 44u);
    if (!value7) goto done4;
    value6 = value7 - value5;
    word1 = clientstate::allocatehook::get();
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(U32(U32(value5 == value7) ? 1u : value6));
    if (!value5) {
        sdlerror(363739u, 0u);
    done4:;
        store<U32>(frame, 0, arg2);
        sdlerror(377680u, frame);
        value6 = 0u;
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value7 = copymemory(value5, value8, value6);
    store<U8>(((value6 + value7) - 1u), 0u, 0u);
    value5 = recordreaders592(arg2, 44u);
    if (!value5) goto done6;
    value5 = recordreaders592((value5 + 1u), 44u);
    if (!value5) goto done6;
    value6 = value5 + 1u;
    value5 = textlength(value6) + 1u;
    word1 = clientstate::allocatehook::get();
    value8 = reinterpret_cast<U32(*)(U32)>(word1)((value5 ? value5 : 1u));
    if (!value8) {
    done6:;
        value6 = 0u;
        word0 = value7;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(frame, 16, arg2);
        sdlerror(377736u, (frame + 16u));
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    arg2 = copymemory(value8, value6, value5);
    store<U64>(frame, 72, load<U64>(arg1, 8));
    store<U64>(frame, 64, load<U64>(arg1, 0));
    word0 = arg3;
    value6 = load<U32>(6564568u, 0);
    if (value6) {
        do {
            if (!(comparebytes((frame + 64u), value6, 16u))) goto done9;
            value6 = load<U32>(value6, 28);
        } while (value6);
    }
    value6 = 0u;
    word2 = clientstate::allocatehook::get();
    value5 = reinterpret_cast<U32(*)(U32)>(word2)(32u);
    if (value5) goto done8;
    word1 = value7;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    word1 = arg2;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    sdlerror(363739u, 0u);
    goto done2;
done9:;
    if (!(arg4 >= load<U32>(value6, 24))) goto branch12;
    arg1 = load<U32>(value6, 16);
    if (arg1) {
        word1 = arg1;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value6, 16, value7);
    arg1 = load<U32>(value6, 20);
    if (arg1) {
        word1 = arg1;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(value6, 24, arg4);
    store<U32>(value6, 20, arg2);
    word1 = 1u;
    value8 = load<U32>(6564596u, 0);
    if (!value8) goto done7;
repeat15:;
    arg1 = load<U32>(value8, 0);
    if (!(!(comparebytes((arg1 + 16u), value6, 16u)))) goto branch16;
    arg2 = load<U32>(value6, 20);
    arg4 = load<U32>(value6, 16);
    store<U32>(value8, 12, 0u);
    store<U32>(value8, 8, arg4);
    arg1 = load<U32>(arg1, 36);
    if (arg1) {
        word1 = load<U32>(value8, 20);
        word1 = fillmemory(word1, 0u, (arg1 << 2));
    }
    arg1 = 0u;
    store<U32>(frame, 80, 0u);
    store<U32>(frame, 144, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 128, 0ull);
    store<U64>(frame, 136, 0ull);
    arg4 = 1u;
    if (!arg2) goto branch19;
repeat20:;
    value5 = 0u;
    value7 = 0u;
    arg3 = load<U8>(arg2, 0);
    switch ((arg3 - 32u)) {
        case 0: goto done23;
        case 1: goto done24;
        case 2: goto done24;
        case 3: goto done24;
        case 4: goto done24;
        case 5: goto done24;
        case 6: goto done24;
        case 7: goto done24;
        case 8: goto done24;
        case 9: goto done24;
        case 10: goto done24;
        case 11: goto done24;
        case 12: goto done26;
        case 13: goto done24;
        case 14: goto done24;
        case 15: goto done24;
        case 16: goto done24;
        case 17: goto done24;
        case 18: goto done24;
        case 19: goto done24;
        case 20: goto done24;
        case 21: goto done24;
        case 22: goto done24;
        case 23: goto done24;
        case 24: goto done24;
        case 25: goto done24;
        case 26: goto done22;
        default: goto done25;
    }
done26:;
    strings1796(value8, (frame + 64u), (frame + 128u));
    store<U32>(frame, 80, 0u);
    store<U32>(frame, 144, 0u);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 128, 0ull);
    store<U64>(frame, 136, 0ull);
    value5 = 1u;
    goto done22;
done25:;
    if (arg3) {
    done24:;
        if (arg4) {
            if (arg1 >= 20u) {
                store<U32>(frame, 48, (frame + 64u));
                sdlerror(378053u, (frame + 48u));
                goto done18;
            }
            store<U8>(((frame + 64u) + arg1), 0u, arg3);
            value5 = 1u;
            value7 = arg1 + 1u;
            goto done22;
        }
        if (arg1 >= 20u) {
            store<U32>(frame, 32, (frame + 128u));
            sdlerror(378018u, (frame + 32u));
            goto done18;
        }
        store<U8>(((frame + 128u) + arg1), 0u, arg3);
        value7 = arg1 + 1u;
        goto done22;
    done23:;
        value5 = arg4;
        value7 = arg1;
    done22:;
        ++arg2;
        arg1 = value7;
        arg4 = value5;
        goto repeat20;
    }
    arg1 = U32(load<U8>(frame, 128));
    word1 = load<U8>(frame, 64);
    goto done19;
branch19:;
    word1 = 0u;
done19:;
    arg2 = word1;
    if (!((arg1 | arg2) & 255u)) goto done18;
    strings1796(value8, (frame + 64u), (frame + 128u));
done18:;
    arg4 = load<U32>(value8, 12);
    if (S32(arg4) > 0) {
        value5 = load<U32>(value8, 16);
        arg2 = 0u;
        do {
            arg1 = value5 + (arg2 << 5);
            if (load<U32>(arg1, 0) != 2u) goto done32;
            if (load<U32>(arg1, 16) != 2u) goto done32;
            if ((load<U32>(arg1, 20) & 4294967294u) != 4u) goto done32;
            value7 = load<U32>(arg1, 4);
            word1 = value7;
            arg3 = load<U32>(value8, 0);
            if (S32(word1) >= S32(load<U32>(arg3, 36))) goto done32;
            arg3 = load<U32>(arg3, 40);
            word1 = arg3 + (value7 * 24u);
            value7 = load<U16>(arg1, 8);
            store<U16>(word1, 4, value7);
            store<U16>((arg3 + (load<U32>(arg1, 4) * 24u)), 2u, value7);
        done32:;
            ++arg2;
            word1 = arg2;
        } while (word1 != arg4);
    }
    store<U32>(frame, 64, 1621u);
    word2 = load<U32>(value8, 0);
    store<U32>(frame, 72, load<U32>(word2, 0));
    word1 = pushevent((frame + 64u));
branch16:;
    value8 = load<U32>(value8, 32);
    if (value8) goto repeat15;
    word1 = 1u;
    goto done7;
branch12:;
    word1 = value7;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    word1 = arg2;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    word1 = 1u;
    goto done7;
done8:;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U64>(value5, 8, load<U64>(arg1, 8));
    store<U64>(value5, 0, load<U64>(arg1, 0));
    store<U32>(value5, 28, 0u);
    store<U32>(value5, 20, arg2);
    store<U32>(value5, 16, value7);
    store<U32>(value5, 24, arg4);
    value6 = value5;
    arg2 = load<U32>(6564568u, 0);
    if (arg2) {
        do {
            arg1 = arg2;
            arg2 = load<U32>(arg1, 28);
        } while (arg2);
        store<U32>(arg1, 28, value5);
        word1 = 0u;
        goto done33;
    }
    store<U32>(6564568u, 0, value5);
    word1 = 0u;
done33:;
done7:;
    store<U32>(word0, 0, word1);
done2:;
    clientmem::popframe(frame, 160);
    return value6;
}

// 原函式 1134
U32 strings1134(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    if ((arg3 - 512u) < 4294966785u) goto done2;
    switch (arg2) {
        case 0: goto done5;
        case 1: goto done6;
        default: goto done2;
    }
done6:;
    value5 = arg3 + 6564646u;
    value6 = U32(load<U8>(value5, 0));
    if (!U32(load<U8>((arg3 + 6565158u), 0u))) goto done4;
    value8 = 1u;
    if ((arg1 & value6)) goto done4;
    store<U8>((arg3 + 6564646u), 0u, (arg1 | value6));
    goto done2;
done5:;
    if (!U32(load<U8>((arg3 + 6565158u), 0u))) goto done2;
    store<U8>((arg3 + 6564646u), 0u, 0u);
    word0 = 769u;
    goto done3;
done4:;
    store<U8>(value5, 0, (arg1 | value6));
    value5 = 1u;
    word0 = 768u;
done3:;
    value6 = word0;
    store<U8>((arg3 + 6565158u), 0u, arg2);
    value7 = load<U32>(((arg3 << 2) + 6565672u), 0u);
    if (arg1 == 2u) {
        store<U32>(6567720u, 0, 1u);
    }
    value3 = 64u;
    switch ((value7 - 1073742048u)) {
        case 0: goto done8;
        case 1: goto done16;
        case 2: goto done14;
        case 3: goto done12;
        case 4: goto done17;
        case 5: goto done15;
        case 6: goto done13;
        case 7: goto done11;
        case 8: goto done9;
        case 9: goto done9;
        case 10: goto done9;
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
        case 27: goto done9;
        case 28: goto done9;
        case 29: goto done9;
        case 30: goto done9;
        case 31: goto done9;
        case 32: goto done9;
        case 33: goto done10;
        default: goto done9;
    }
done17:;
    value3 = 128u;
    goto done8;
done16:;
    value3 = 1u;
    goto done8;
done15:;
    value3 = 2u;
    goto done8;
done14:;
    value3 = 256u;
    goto done8;
done13:;
    value3 = 512u;
    goto done8;
done12:;
    value3 = 1024u;
    goto done8;
done11:;
    value3 = 2048u;
    goto done8;
done10:;
    value3 = 16384u;
    goto done8;
done9:;
    value3 = 0u;
done8:;
    if (!value5) goto branch19;
    switch ((value7 - 1073741881u)) {
        case 0: goto done22;
        case 1: goto done20;
        case 2: goto done20;
        case 3: goto done20;
        case 4: goto done20;
        case 5: goto done20;
        case 6: goto done20;
        case 7: goto done20;
        case 8: goto done20;
        case 9: goto done20;
        case 10: goto done20;
        case 11: goto done20;
        case 12: goto done20;
        case 13: goto done20;
        case 14: goto done21;
        case 15: goto done20;
        case 16: goto done20;
        case 17: goto done20;
        case 18: goto done20;
        case 19: goto done20;
        case 20: goto done20;
        case 21: goto done20;
        case 22: goto done20;
        case 23: goto done20;
        case 24: goto done20;
        case 25: goto done20;
        case 26: goto done23;
        default: goto done20;
    }
done23:;
    word0 = U32(load<U16>(6564644u, 0)) ^ 4096u;
    goto done18;
done22:;
    word0 = U32(load<U16>(6564644u, 0)) ^ 8192u;
    goto done18;
done21:;
    word0 = U32(load<U16>(6564644u, 0)) ^ 4294934528u;
    goto done18;
done20:;
    word0 = U32(load<U16>(6564644u, 0)) | value3;
    goto done18;
branch19:;
    word0 = U32(load<U16>(6564644u, 0)) & (value3 ^ 4294967295u);
done18:;
    value5 = word0;
    value3 = 0u;
    store<U16>(6564644u, 0, value5);
    arg1 = load<U32>(6563516u, 0);
    if (arg1) {
        if (((load<U32>(arg1, 0) >> ((value6 & 1u) & 31)) & 1u)) goto done24;
    }
    store<U16>(value4, 32, value5);
    store<U32>(value4, 28, value7);
    store<U32>(value4, 24, arg3);
    store<U8>(value4, 21, value8);
    store<U8>(value4, 20, arg2);
    store<U32>(value4, 8, value6);
    word0 = value4;
    arg1 = load<U32>(6564640u, 0);
    if (arg1) {
        word1 = load<U32>(arg1, 4);
        goto done26;
    }
    word1 = 0u;
done26:;
    store<U32>(word0, 16, word1);
    value3 = U32(S32((pushevent((value4 + 8u)))) > 0);
done24:;
    if (arg2 != 1u) goto done2;
    if (value7 != 9u) goto done2;
    if (!(U32(load<U8>(6564645u, 0)) & 3u)) goto done2;
    arg2 = load<U32>(6564640u, 0);
    if (!arg2) goto done2;
    if ((load<U32>(arg2, 48) & 1048577u) != 1048577u) goto done2;
    arg1 = readenv(417813u);
    arg3 = load<U32>(6564616u, 0);
    if (!arg3) goto done29;
    do {
        word1 = load<U32>(arg3, 0);
        if (!comparetext(417813u, word1)) {
            if (arg1) {
                if (load<U32>(arg3, 8) != 2u) goto done28;
            }
            arg1 = load<U32>(arg3, 4);
            goto done29;
        }
        arg3 = load<U32>(arg3, 16);
    } while (arg3);
done29:;
    if (!arg1) goto done27;
done28:;
    arg3 = load<U8>(arg1, 0);
    if (!arg3) goto done27;
    if (arg3 == 48u) goto done2;
    if (!recordreaders522(arg1, 394568u)) goto done2;
done27:;
    arg1 = load<U32>(6568176u, 0);
    if (!arg1) {
        sdlerror(399562u, 0u);
        goto done33;
    }
    if (arg2) {
        if (load<U32>(arg2, 0) == (arg1 + 388u)) goto done35;
    }
    sdlerror(365336u, 0u);
    goto done33;
done35:;
    if ((U32(load<U8>(arg2, 48)) & 64u)) goto done37;
    if (!load<U32>(arg1, 100)) goto done37;
    indirect699(arg2, 0u);
    arg3 = load<U32>(6568176u, 0);
    arg1 = load<U32>(arg3, 100);
    if (!arg1) goto done37;
    reinterpret_cast<void(*)(U32, U32)>(arg1)(arg3, arg2);
done37:;
done33:;
done2:;
    clientmem::popframe(value4, 64);
    return value3;
}

// 原函式 1135
U32 strings1135(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0, word0;
    U32 copydest;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    word1 = clientstate::allocatehook::get();
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(44u);
    if (!value5) {
        sdlerror(363739u, 0u);
        value4 = 4294967295u;
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value4 = textlength(arg1) + 1u;
    word1 = clientstate::allocatehook::get();
    value7 = reinterpret_cast<U32(*)(U32)>(word1)((value4 ? value4 : 1u));
    if (!value7) {
        store<U32>(value5, 8, 0u);
        word0 = value5;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value4 = 4294967295u;
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        sdlerror(363739u, 0u);
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    copydest = copymemory(value7, arg1, value4);
    store<U32>(value5, 36, 0u);
    store<U32>(value5, 8, copydest);
    store<U64>(value5, 12, 0ull);
    store<U32>(value5, 4, copydest);
    store<U64>(value5, 20, 0ull);
    store<U64>(value5, 28, 0ull);
    store<U32>(value5, 0, arg2);
    word0 = value5;
    word1 = 0u;
    arg2 = load<U32>(arg3, 0);
    if (!arg2) goto done5;
    value4 = arg2;
    do {
        word2 = load<U32>(value4, 8);
        if (!comparetext(arg1, word2)) goto done6;
        value4 = load<U32>(value4, 40);
    } while (value4);
    word1 = arg2;
    goto done5;
done6:;
    word1 = arg2;
    value4 = load<U32>(value4, 36);
    value7 = value4 + 1u;
    if (!value7) goto done5;
    arg2 = textlength(arg1) + 16u;
    word2 = clientstate::allocatehook::get();
    value8 = reinterpret_cast<U32(*)(U32)>(word2)((arg2 ? arg2 : 1u));
    if (!value8) {
        arg1 = load<U32>(value5, 8);
        if (arg1) {
            word1 = arg1;
            word2 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word2)(word1);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word1 = value5;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        value4 = 4294967295u;
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        sdlerror(363739u, 0u);
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(frame, 0, arg1);
    store<U32>(frame, 4, (value4 + 2u));
    recordwriters473(value8, arg2, 426908u, frame);
    store<U32>(value5, 4, value8);
    store<U32>(value5, 36, value7);
    word1 = load<U32>(arg3, 0);
done5:;
    store<U32>(word0, 40, word1);
    store<U32>(arg3, 0, value5);
    value4 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (value4 + 1u));
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 1136
void strings1136(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    if (!(input & 32768u)) goto done2;
    value1 = load<U8>(6563296u, 0);
    word0 = value1;
    if (word0 == 1u) {
        value2 = load<U32>(6567908u, 0);
        if (value2) {
            do {
                store<U32>(value2, 88, 0u);
                if (!load<U8>(6567912u, 0)) {
                    word0 = value2;
                    word1 = load<U32>(value2, 80);
                    word1 = load<U32>(word1, 36);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    store<U32>(value2, 84, 0u);
                    value1 = load<U32>(6567908u, 0);
                    word0 = value1;
                    if (!word0) goto done7;
                    if (value1 == value2) {
                        value4 = 0u;
                        goto done8;
                    }
                    do {
                        value3 = load<U32>(value1, 92);
                        if (!value3) goto done7;
                        value4 = value1;
                        value1 = value3;
                        word0 = value1;
                    } while (word0 != value2);
                done8:;
                    store<U32>((value4 ? (value4 + 92u) : 6567908u), 0u, load<U32>(value2, 92));
                done7:;
                    value1 = load<U32>(value2, 4);
                    if (value1) {
                        word0 = value1;
                        word1 = clientstate::freehook::get();
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                        clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    }
                    word0 = value2;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    value2 = load<U32>(6567908u, 0);
                }
            } while (value2);
        }
        strings1136(16384u);
        value1 = U32(load<U8>(6563296u, 0));
    }
    if (!(value1 & 255u)) goto done2;
    store<U8>(6563296u, 0, (value1 - 1u));
done2:;
    if (!(input & 8192u)) goto done12;
    input = input | 512u;
    value1 = load<U8>(6563280u, 0);
    word0 = value1;
    if (word0 == 1u) {
        value1 = 1u;
        value2 = load<U32>(6564596u, 0);
        if (!value2) goto done13;
        do {
            store<U32>(value2, 4, 0u);
            indirect1348(load<U32>(value2, 0));
            value1 = load<U32>(6564596u, 0);
            word0 = value1;
            if (!word0) goto done16;
            if (value1 == value2) {
                value4 = 0u;
                goto done17;
            }
            do {
                value3 = load<U32>(value1, 32);
                if (!value3) goto done16;
                value4 = value1;
                value1 = value3;
                word0 = value1;
            } while (word0 != value2);
        done17:;
            store<U32>((value4 ? (value4 + 32u) : 6564596u), 0u, load<U32>(value2, 32));
        done16:;
            value1 = load<U32>(value2, 16);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value1 = load<U32>(value2, 20);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value1 = load<U32>(value2, 24);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value2 = load<U32>(6564596u, 0);
        } while (value2);
        value1 = U32(load<U8>(6563280u, 0));
    }
    if (!(value1 & 255u)) goto done12;
done13:;
    store<U8>(6563280u, 0, (value1 - 1u));
done12:;
    if (!(input & 512u)) goto done23;
    value1 = load<U8>(6563264u, 0);
    word0 = value1;
    if (!(word0 == 1u)) goto branch24;
    if (load<U8>(6564624u, 0)) {
        do {
            strings931(1u);
        } while (load<U8>(6564624u, 0));
    }
    value1 = load<U32>(6564620u, 0);
    if (value1) {
        do {
            store<U32>(value1, 136, 1u);
            indirect1348(value1);
            value1 = load<U32>(6564620u, 0);
        } while (value1);
    }
    value1 = load<U32>(6567940u, 0);
    if (value1) {
        do {
            value3 = load<U32>(value1, 1320);
            value4 = load<U32>(value1, 8);
            if (value4) {
                word0 = value4;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value4 = load<U32>(value1, 4);
            if (value4) {
                word0 = value4;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value1 = value3;
        } while (value1);
    }
    store<U32>(6567940u, 0, 0u);
    store<U32>(6567936u, 0, 0u);
    store<U32>(6567928u, 0, 0u);
    store<U32>(6567932u, 0, 0u);
    word0 = browsercall9(0u, 0u, 0u, 2u);
    word0 = browsercall8(0u, 0u, 0u, 2u);
    value1 = load<U32>(6564628u, 0);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6564628u, 0, 0u);
        store<U32>(6564632u, 0, 0u);
    }
    strings1136(16384u);
    value1 = load<U32>(6564616u, 0);
    word0 = value1;
    if (!word0) goto done34;
    do {
        word1 = load<U32>(value1, 0);
        if (!comparetext(414925u, word1)) {
            value3 = load<U32>(value1, 12);
            if (!value3) goto done34;
            value1 = value1 + 12u;
            value2 = 0u;
            do {
                if (load<U32>(value3, 0) != 1399u) goto done38;
                if (load<U32>(value3, 4)) goto done38;
                store<U32>((value2 ? (value2 + 8u) : value1), 0u, load<U32>(value3, 8));
                word0 = value3;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                goto done34;
            done38:;
                value2 = value3;
                value3 = load<U32>(value2, 8);
            } while (value3);
            goto done34;
        }
        value1 = load<U32>(value1, 16);
    } while (value1);
done34:;
    value1 = load<U32>(6564568u, 0);
    if (value1) {
        do {
            store<U32>(6564568u, 0, load<U32>(value1, 28));
            value3 = load<U32>(value1, 16);
            if (value3) {
                word0 = value3;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value3 = load<U32>(value1, 20);
            if (value3) {
                word0 = value3;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value1 = load<U32>(6564568u, 0);
        } while (value1);
    }
    value4 = load<U32>(6564532u, 0);
    word0 = value4;
    if (S32(word0) <= 0) goto done43;
    value1 = 0u;
    value3 = load<U32>(6564528u, 0);
    do {
        value2 = value3 + (value1 * 12u);
        if (load<U32>(value2, 0) != 1400u) goto done45;
        if (load<U32>(value2, 4)) goto done45;
        if (load<U8>(6564548u, 0)) {
            store<U32>((value3 + (value1 * 12u)), 8u, 1u);
            store<U8>(6564552u, 0, 1u);
            goto done43;
        }
        --value4;
        store<U32>(6564532u, 0, value4);
        if (S32(value1) >= S32(value4)) goto done43;
        word0 = buffers447(value2, (((value1 * 12u) + value3) + 12u), ((value4 - value1) * 12u));
        goto done43;
    done45:;
        ++value1;
        word0 = value1;
    } while (word0 != value4);
done43:;
    value3 = load<U32>(6564616u, 0);
    if (!value3) goto done47;
    value1 = value3;
    do {
        word1 = load<U32>(value1, 0);
        if (!comparetext(415244u, word1)) {
            value2 = load<U32>(value1, 12);
            if (!value2) goto done49;
            value1 = value1 + 12u;
            value4 = 0u;
            do {
                if (load<U32>(value2, 0) != 1408u) goto done52;
                if (load<U32>(value2, 4)) goto done52;
                store<U32>((value4 ? (value4 + 8u) : value1), 0u, load<U32>(value2, 8));
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value3 = load<U32>(6564616u, 0);
                goto done49;
            done52:;
                value4 = value2;
                value2 = load<U32>(value4, 8);
            } while (value2);
            goto done49;
        }
        value1 = load<U32>(value1, 16);
    } while (value1);
done49:;
    if (!value3) goto done47;
    do {
        word1 = load<U32>(value3, 0);
        if (!comparetext(414604u, word1)) {
            value1 = load<U32>(value3, 12);
            word0 = value1;
            if (!word0) goto done47;
            value4 = value3 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1409u) goto done56;
                if (load<U32>(value1, 4)) goto done56;
                store<U32>((value3 ? (value3 + 8u) : value4), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                goto done47;
            done56:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done47;
        }
        value3 = load<U32>(value3, 16);
    } while (value3);
done47:;
    value1 = load<U32>(6564580u, 0);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U64>(6564572u, 0, 0ull);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6564580u, 0, 0u);
    }
    value1 = load<U32>(6564592u, 0);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U64>(6564584u, 0, 0ull);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6564592u, 0, 0u);
    }
    value1 = U32(load<U8>(6563264u, 0));
branch24:;
    input = input | 16384u;
    if (!(value1 & 255u)) goto done23;
    store<U8>(6563264u, 0, (value1 - 1u));
done23:;
    if (!(input & 16u)) goto done59;
    value1 = load<U8>(6563236u, 0);
    word0 = value1;
    if (word0 == 1u) {
        indirect1808();
        value1 = U32(load<U8>(6563236u, 0));
    }
    if (!(value1 & 255u)) goto done59;
    store<U8>(6563236u, 0, (value1 - 1u));
done59:;
    if (!(input & 32u)) goto done61;
    input = input | 16384u;
    value1 = load<U8>(6563248u, 0);
    word0 = value1;
    if (word0 == 1u) {
        indirect1137();
        value1 = U32(load<U8>(6563248u, 0));
    }
    if (!(value1 & 255u)) goto done61;
    store<U8>(6563248u, 0, (value1 - 1u));
done61:;
    if (!(input & 1u)) goto done63;
    value1 = load<U8>(6563232u, 0);
    word0 = value1;
    if (!word0) goto done63;
    store<U8>(6563232u, 0, (value1 - 1u));
done63:;
    if (!(input & 16384u)) goto done64;
    value1 = load<U8>(6563282u, 0);
    word0 = value1;
    if (word0 == 1u) {
        strings1805();
        value1 = U32(load<U8>(6563282u, 0));
    }
    if (!(value1 & 255u)) goto done64;
    store<U8>(6563282u, 0, (value1 - 1u));
done64:;
}

// 原函式 1175
void strings1175(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    word0 = frame;
    if (clientstate::discoveryactive::get()) {
        word1 = load<U32>(input, 0) + 5662400u;
        word1 = load<U8>(word1, 0);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U32>(word0, 0, word1);
    word0 = recordwriters440(6562320u, 128u, 427229u, frame);
    value3 = input + 24u;
    word0 = textview{input, 24}.size(value4);
    value1 = textlength(6562320u);
    word1 = value1;
    if (word0 == word1) {
        if (!value1) goto done5;
        word0 = load<U32>(value3, 0);
        if (!(comparebytes((value4 ? word0 : value3), 6562320u, value1))) goto done5;
    }
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (load<U8>(input, 20)) {
        store<U8>(input, 20, 0u);
    }
    assigntextbytes(value3, 6562320u, value1);
done5:;
    if (load<F32>(input, 48) == 14.0f) goto done9;
    store<U32>(input, 48, 1096810496u);
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (!load<U8>(input, 20)) goto done9;
    store<U8>(input, 20, 0u);
done9:;
    clientmem::popframe(frame, 16);
}

// 原函式 1254
void strings1254(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word3;
    frame = clientmem::pushframe(32);
    if (!load<U8>(4643869u, 0)) {
        store<U8>(4643869u, 0, 1u);
    }
    if (arg3 >= 4294967280u) goto done3;
    if (arg3 >= 11u) {
        value5 = (arg3 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 24, (value5 | 2147483648u));
        store<U32>(frame, 16, value4);
        store<U32>(frame, 20, arg3);
        goto done5;
    }
    store<U8>(frame, 27, arg3);
    value4 = frame + 16u;
    if (arg3) {
    done5:;
        word0 = copymemory(value4, arg2, arg3);
    }
    store<U8>((arg3 + value4), 0u, 0u);
    word1 = load<U32>(frame, 16);
    word3 = S32(load<S8>(frame, 27)) < 0;
    store<U32>(frame, 0, (word3 ? word1 : (frame + 16u)));
    value4 = browserint(4614152u, 442896u, frame);
    textview{frame, 16}.release();
    if (!value4) goto done3;
    arg3 = textlength(value4);
    if (arg3 >= 4294967280u) goto done3;
    if (arg3 >= 11u) {
        value5 = (arg3 + 16u) & 4294967280u;
        arg2 = newblock(value5);
        store<U32>(arg1, 8, (value5 | 2147483648u));
        store<U32>(arg1, 0, arg2);
        store<U32>(arg1, 4, arg3);
        arg1 = arg2;
        goto done9;
    }
    store<U8>(arg1, 11, arg3);
    if (arg3) {
    done9:;
        word0 = copymemory(arg1, value4, arg3);
    }
    store<U8>((arg1 + arg3), 0u, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 32);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1259
void strings1259() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, word0, word1, word2, word3;
    U64 wide1;
    frame = clientmem::pushframe(96);
    strings610((frame + 80u), 392589u);
    if (load<U8>(frame, 92)) {
        word1 = load<U32>(frame, 84);
        value2 = load<S8>(frame, 91);
        word2 = value2;
        value2 = S32(value2) < 0;
        wide1 = (U64((value2 ? word1 : (word2 & 255u)))) << (32ull & 63);
        word2 = load<U32>(frame, 80);
        buffers2501((frame + 64u), (wide1 | (U64((value2 ? word2 : (frame + 80u))))));
        if (load<U8>(frame, 72)) {
            value3 = load<U32>(frame, 68);
            if (value3 >= 4294967280u) goto done2;
            value1 = load<U32>(frame, 64);
            if (value3 >= 11u) {
                value2 = (value3 + 16u) & 4294967280u;
                value5 = newblock(value2);
                store<U32>(5989564u, 0, (value2 | 2147483648u));
                store<U32>(5989556u, 0, value5);
                store<U32>(5989560u, 0, value3);
                goto done7;
            }
            store<U8>(5989567u, 0, value3);
            value5 = 5989556u;
            if (value3) {
            done7:;
                word0 = copymemory(value5, value1, value3);
            }
            store<U8>((value3 + value5), 0u, 0u);
            word1 = load<U32>(5989556u, 0);
            word3 = S32(load<S8>(5989567u, 0)) < 0;
            store<U32>(frame, 32, (word3 ? word1 : 5989556u));
            word0 = browserint(4632879u, 4609864u, (frame + 32u));
            goto done3;
        }
        word1 = load<U32>(frame, 80);
        word3 = S32(load<S8>(frame, 91)) < 0;
        store<U32>(frame, 16, (word3 ? word1 : (frame + 80u)));
        recordwriters381(398901u, (frame + 16u));
    }
    value3 = browserint(4632952u, 4601969u, 0u);
    store<U8>(frame, 64, 0u);
    store<U8>(frame, 75, 0u);
    value4 = textlength(value3);
    store<U32>(frame, 48, (frame + 64u));
    if (!value4) goto done9;
    value2 = value3;
    do {
        if (S32(value4) <= 0) goto done12;
        value6 = value2 + value4;
        value1 = value4;
        value5 = value2;
        do {
            value1 = recordreaders492(value5, 44u, value1);
            word0 = value1;
            if (!word0) goto done12;
            if (!(U32(load<U8>(value1, 0)) != 44u)) goto branch14;
            value5 = value1 + 1u;
            value1 = value6 - value5;
            word0 = value1;
        } while (S32(word0) > 0);
        goto done12;
    branch14:;
        if (value1 == value6) goto done12;
        value1 = value1 - value2;
        word0 = value1;
        if (!(word0 != 4294967295u)) {
        done12:;
            browserhooks2500((frame + 48u), value2, value4);
            goto done9;
        }
        browserhooks2500((frame + 48u), value2, U32(U32(value1 > value4) ? value4 : value1));
        ++value1;
        value2 = value2 + value1;
        value4 = value4 - value1;
    } while (value4);
done9:;
    freeblock(value3);
    value2 = load<U32>(frame, 68);
    word0 = value2;
    value1 = load<S8>(frame, 75);
    word1 = value1;
    if (!U32(U32(S32(value1) < 0) ? word0 : (word1 & 255u))) {
        store<U8>(frame, 59, 5u);
        store<U8>(frame, 53, 0u);
        store<U32>(frame, 48, load<U32>(414816u, 0));
        store<U8>(frame, 52, U32(load<U8>(414820u, 0)));
        goto done15;
    }
    if (S32(value1) >= 0) {
        store<U32>(frame, 56, load<U32>(frame, 72));
        store<U64>(frame, 48, load<U64>(frame, 64));
        goto done15;
    }
    initterminatedtext((frame + 48u), load<U32>(frame, 64), value2);
done15:;
    word1 = load<U32>(frame, 48);
    word3 = S32(load<S8>(frame, 59)) < 0;
    store<U32>(frame, 0, (word3 ? word1 : (frame + 48u)));
    word0 = browserint(4633018u, 4609864u, frame);
    store<U32>(5989564u, 0, load<U32>(frame, 56));
    store<U64>(5989556u, 0, load<U64>(frame, 48));
    textview{frame, 64}.release();
done3:;
    if (!load<U8>(frame, 92)) goto done18;
    textview{frame, 80}.release();
done18:;
    clientmem::popframe(frame, 96);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1269
void strings1269(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    word0 = frame;
    if (clientstate::discoveryactive::get()) {
        word1 = load<U32>(input, 0) + 5662400u;
        word1 = load<U8>(word1, 0);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U32>(word0, 0, word1);
    word0 = recordwriters440(6562192u, 128u, 427229u, frame);
    value3 = input + 24u;
    word0 = textview{input, 24}.size(value4);
    value1 = textlength(6562192u);
    word1 = value1;
    if (word0 == word1) {
        if (!value1) goto done5;
        word0 = load<U32>(value3, 0);
        if (!(comparebytes((value4 ? word0 : value3), 6562192u, value1))) goto done5;
    }
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (load<U8>(input, 20)) {
        store<U8>(input, 20, 0u);
    }
    assigntextbytes(value3, 6562192u, value1);
done5:;
    if (load<F32>(input, 48) == 14.0f) goto done9;
    store<U32>(input, 48, 1096810496u);
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (!load<U8>(input, 20)) goto done9;
    store<U8>(input, 20, 0u);
done9:;
    clientmem::popframe(frame, 16);
}

// 原函式 1349
U32 strings1349(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(1184);
    value2 = load<U32>(6567928u, 0);
    if (!U32(U32(S32(value2) > S32(input)) & U32(S32(input) >= 0))) {
        store<U32>(frame, 80, value2);
        sdlerror(396776u, (frame + 80u));
        goto done2;
    }
    value4 = load<U32>(6567940u, 0);
    if (S32(input) <= 0) goto done4;
    value2 = input & 7u;
    if (value2) {
        do {
            ++value3;
            word0 = value3;
        } while (word0 != value2);
        if (S32(input) <= 0) goto done4;
    }
    value5 = input - 1u;
    if (!value2) {
        value3 = input;
        goto done7;
    }
    value3 = input & 4294967288u;
    do {
        value4 = load<U32>(value4, 1320);
        ++value6;
        word0 = value6;
    } while (word0 != value2);
done7:;
    if (value5 < 7u) goto done4;
    do {
        value2 = value3 - 9u;
        word0 = load<U32>(value4, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        value4 = load<U32>(word0, 1320);
        value3 = value3 - 8u;
    } while (value2 < 4294967294u);
done4:;
    value3 = load<U32>(value4, 4);
    store<U64>(frame, 104, 0ull);
    store<U64>(frame, 96, 0ull);
    word1 = value3;
    value3 = textlength(value3);
    word0 = copymemory((frame + 96u), word1, U32(U32(value3 < 16u) ? value3 : 16u));
    value4 = load<U32>(6564568u, 0);
    store<U64>(frame, 120, load<U64>(frame, 104));
    store<U64>(frame, 112, load<U64>(frame, 96));
    if (value4) {
        do {
            if (!(comparebytes((frame + 112u), value4, 16u))) goto done11;
            value4 = load<U32>(value4, 28);
        } while (value4);
    }
    value4 = 0u;
    switch ((U32(load<U8>(frame, 126)) - 104u)) {
        case 0: goto done16;
        case 1: goto done11;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done11;
        case 5: goto done11;
        case 6: goto done11;
        case 7: goto done11;
        case 8: goto done11;
        case 9: goto done11;
        case 10: goto done15;
        case 11: goto done11;
        case 12: goto done11;
        case 13: goto done11;
        case 14: goto done11;
        case 15: goto done14;
        default: goto done11;
    }
done16:;
    store<U64>(frame, 136, load<U64>(frame, 104));
    store<U64>(frame, 128, load<U64>(frame, 96));
    word0 = strings456((frame + 144u), 425347u, 1024u);
    if (load<U16>(frame, 130)) goto done19;
    if (load<U16>(frame, 134)) goto done19;
    if (load<U16>(frame, 138)) goto done19;
    value3 = 424963u;
    value7 = load<U16>(frame, 132);
    word0 = value7;
    value4 = load<U16>(frame, 136);
    word1 = value4;
    if (U32(word0 == 1406u) & U32(word1 == 823u)) goto done18;
    if (value7 != 121u) goto done19;
    if ((value4 & 65535u) == 6214u) goto done18;
done19:;
    actions1016((frame + 144u), 425127u);
    value3 = 424705u;
    if (U32(value7 == 1118u) & U32((value4 & 65534u) == 2834u)) goto done18;
    if (value7 != 8406u) {
        if (value7 != 3695u) goto done20;
        if (((value4 - 731u) & 65535u) < 65531u) goto done20;
        if (((value4 - 727u) & 65535u) < 2u) goto done20;
        goto done18;
    }
    if (((value4 - 8193u) & 65535u) < 26u) goto done18;
    if (((value4 - 16385u) & 65535u) < 2u) goto done18;
done20:;
    if (value7 != 1118u) goto done22;
    value3 = 424156u;
    value2 = value4 & 65535u;
    switch ((value2 - 2816u)) {
        case 0: goto done18;
        case 1: goto done22;
        case 2: goto done22;
        case 3: goto done22;
        case 4: goto done22;
        case 5: goto done18;
        default: goto done23;
    }
done23:;
    if (value2 == 739u) goto done18;
done22:;
    value3 = 424680u;
    value9 = value4 & 65535u;
    word1 = value9;
    if ((strings1132(value7, word1) & 4294967294u) == 2u) goto done18;
    store<U64>(frame, 40, load<U64>(frame, 104));
    store<U64>(frame, 32, load<U64>(frame, 96));
    value3 = 424666u;
    value2 = 0u;
    word1 = load<U16>(frame, 40);
    word2 = load<U16>(frame, 42);
    word3 = load<U16>(frame, 34);
    value5 = word2 | (word3 | U32(load<U16>(frame, 38)));
    value6 = value5 ? 0u : word1;
    word0 = value6;
    word2 = load<U16>(frame, 36);
    value8 = value5 ? 0u : word2;
    word1 = value8;
    if (!((word0 | word1) & 65535u)) goto done26;
    value11 = value8 & 65535u;
    if (U32(value11 == 1u) & U32((value6 & 65535u) == 1u)) goto done26;
    value2 = 2u;
    value5 = 0u;
    value10 = value8 & 65535u;
    if (U32(value10 == 1118u) & U32((value6 & 65535u) == 766u)) goto done24;
    if (!U32(U32(value10 != 6473u) & U32(value10 != 369u))) {
        value2 = 8u;
        if ((value6 & 65535u) == 1049u) goto done24;
    }
    value8 = value8 & 65535u;
    if (value8 == 6353u) {
        value2 = 9u;
        if ((value6 & 65535u) == 37888u) goto done24;
    }
    if (value8 != 1406u) goto done30;
    if ((value6 & 65535u) != 8206u) goto done30;
    value2 = 0u;
    value6 = readenv(415082u);
    value5 = load<U32>(6564616u, 0);
    if (!value5) goto done32;
    do {
        word1 = load<U32>(value5, 0);
        if (!comparetext(415082u, word1)) {
            if (value6) {
                if (load<U32>(value5, 8) != 2u) goto done31;
            }
            value6 = load<U32>(value5, 4);
            goto done32;
        }
        value5 = load<U32>(value5, 16);
    } while (value5);
done32:;
    if (!value6) goto done26;
done31:;
    value2 = load<U8>(value6, 0);
    if (!value2) goto done26;
    if (value2 == 48u) goto done29;
    if (!recordreaders522(value6, 394568u)) goto done29;
    goto done25;
done30:;
    value2 = 1u;
    switch (((strings1132(value11, (value6 & 65535u))) - 31u)) {
        case 0: goto done24;
        case 1: goto done41;
        case 2: goto done40;
        case 3: goto done39;
        case 4: goto done29;
        case 5: goto done29;
        case 6: goto done29;
        case 7: goto done37;
        case 8: goto done36;
        case 9: goto done36;
        case 10: goto done29;
        case 11: goto done37;
        case 12: goto done29;
        case 13: goto done29;
        case 14: goto done38;
        default: goto done29;
    }
done41:;
    value2 = 2u;
    goto done24;
done40:;
    value2 = 3u;
    goto done24;
done39:;
    value2 = 4u;
    goto done24;
done38:;
    value2 = 7u;
    goto done24;
done37:;
    value2 = 5u;
    goto done24;
done36:;
    value2 = 0u;
    value6 = readenv(415082u);
    value5 = load<U32>(6564616u, 0);
    if (!value5) goto done43;
    do {
        word1 = load<U32>(value5, 0);
        if (!comparetext(415082u, word1)) {
            if (value6) {
                if (load<U32>(value5, 8) != 2u) goto done42;
            }
            value6 = load<U32>(value5, 4);
            goto done43;
        }
        value5 = load<U32>(value5, 16);
    } while (value5);
done43:;
    if (!value6) goto done26;
done42:;
    value5 = 1u;
    value2 = load<U8>(value6, 0);
    if (!value2) goto done24;
    if (value2 != 48u) {
        if (recordreaders522(value6, 394568u)) goto done25;
    }
    value2 = 0u;
    goto done24;
done29:;
    value2 = 0u;
done26:;
    value5 = 1u;
    goto done24;
done25:;
    value2 = 5u;
    value5 = 0u;
done24:;
    word2 = U32(load<U8>(frame, 46)) == 120u;
    switch (((value5 ? (word2 ? 2u : value2) : value2) - 4u)) {
        case 0: goto done18;
        case 1: goto done50;
        case 2: goto done48;
        case 3: goto done51;
        case 4: goto done49;
        case 5: goto done49;
        default: goto done48;
    }
done51:;
    value3 = 419843u;
    goto done18;
done50:;
    actions1016((frame + 144u), 424705u);
    value3 = 424131u;
    if (strings1132(value7, value9) == 39u) goto done18;
    value3 = 424205u;
    if (strings1132(value7, value9) == 40u) goto done18;
    goto done17;
done49:;
    value3 = 424705u;
    goto done18;
done48:;
    value3 = 424705u;
    if (((value4 | value7) & 65535u)) goto done17;
done18:;
    actions1016((frame + 144u), value3);
done17:;
    store<U64>(frame, 24, load<U64>(frame, 104));
    store<U64>(frame, 16, load<U64>(frame, 96));
    value4 = strings1133((frame + 16u), (frame + 144u), (frame + 1180u), 0u);
    goto done11;
done15:;
    value3 = frame + 144u;
    word0 = strings456(value3, 425347u, 1024u);
    actions1016(value3, 424442u);
    store<U64>(frame, 56, load<U64>(frame, 104));
    store<U64>(frame, 48, load<U64>(frame, 96));
    value4 = strings1133((frame + 48u), value3, (frame + 128u), 0u);
    goto done11;
done14:;
    store<U64>(frame, 136, load<U64>(frame, 104));
    store<U64>(frame, 128, load<U64>(frame, 96));
    if (U32(load<U8>(frame, 143)) != 1u) goto done11;
    value3 = frame + 144u;
    word0 = strings456(value3, 425347u, 1024u);
    actions1016(value3, 424230u);
    store<U64>(frame, 72, load<U64>(frame, 104));
    store<U64>(frame, 64, load<U64>(frame, 96));
    value4 = strings1133((frame + 64u), value3, (frame + 1180u), 0u);
done11:;
    word1 = load<U32>(6564600u, 0);
    value4 = value4 ? value4 : word1;
    if (value4) goto done2;
    value3 = load<U32>(6567928u, 0);
    word1 = value3;
    if (S32(input) >= S32(word1)) {
        store<U32>(frame, 0, value3);
        sdlerror(396776u, frame);
    }
    value4 = 0u;
done2:;
    clientmem::popframe(frame, 1184);
    return value4;
}

// 原函式 1414
void strings1414(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    frame = clientmem::pushframe(128);
    value4 = textlength(arg1);
    store<U32>(frame, 120, 0u);
    store<U64>(frame, 112, 0ull);
    value3 = frame + 112u;
    reservetext(value3, (value4 + 40u));
    word0 = appendcstring(value3, 423502u);
    word0 = appendcstring(word0, arg1);
    value4 = appendcstring(word0, 423609u);
    value7 = load<U32>(value4, 0);
    value8 = load<U32>(value4, 4);
    value5 = U32(load<U8>(value4, 11));
    store<U32>(frame, 104, 0u);
    store<U64>(frame, 96, 0ull);
    value6 = U32(S32(S8(value5)) < 0);
    arg1 = load<U32>(arg2, 16);
    if (!arg1) {
        store<U32>(frame, 64, 0u);
        arg1 = newblock(32u);
        store<U32>(arg1, 0, 4557728u);
        goto done4;
    }
    if (arg1 == arg2) {
        arg1 = frame + 48u;
        store<U32>(frame, 64, arg1);
        word0 = arg2;
        word1 = arg1;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(frame, 64);
        goto done6;
    }
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    store<U32>(frame, 64, value3);
done6:;
    arg1 = newblock(32u);
    store<U32>(arg1, 0, 4557728u);
    if (!value3) {
    done4:;
        store<U32>(arg1, 24, 0u);
        goto done2;
    }
    if ((frame + 48u) == value3) {
        value3 = arg1 + 8u;
        store<U32>(arg1, 24, value3);
        word0 = frame + 48u;
        word1 = value3;
        word2 = load<U32>(frame, 48);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg1, 24, reinterpret_cast<U32(*)(U32)>(word2)(value3));
done2:;
    value3 = value6 ? value8 : value5;
    value5 = value6 ? value7 : value4;
    store<U32>(frame, 88, arg1);
    arg1 = load<U32>(arg2, 16);
    if (!arg1) {
        store<U32>(frame, 16, 0u);
        arg2 = newblock(32u);
        store<U32>(arg2, 0, 4557764u);
        goto done11;
    }
    if (arg1 == arg2) {
        store<U32>(frame, 16, frame);
        word0 = arg2;
        word1 = frame;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg1 = load<U32>(frame, 16);
        goto done13;
    }
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    arg1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    store<U32>(frame, 16, arg1);
done13:;
    arg2 = newblock(32u);
    store<U32>(arg2, 0, 4557764u);
    if (!arg1) {
    done11:;
        store<U32>(arg2, 24, 0u);
        goto done9;
    }
    if (arg1 == frame) {
        arg1 = arg2 + 8u;
        store<U32>(arg2, 24, arg1);
        word0 = frame;
        word1 = arg1;
        word2 = load<U32>(frame, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done9;
    }
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(arg1));
done9:;
    store<U32>(frame, 40, arg2);
    arg1 = frame + 24u;
    strings1537((U64(value5) | (U64(value3) << (32ull & 63))), 414812u, 0u, (frame + 96u), (frame + 72u), arg1);
    arg2 = load<U32>(frame, 40);
    if (arg1 == arg2) {
        arg2 = frame + 24u;
        word0 = load<U32>(frame, 24) + 16u;
        goto done17;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done17:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 16);
    if (frame == arg2) {
        arg2 = frame;
        word0 = load<U32>(frame, 0) + 16u;
        goto done20;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done20:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 88);
    if (arg2 == (frame + 72u)) {
        arg2 = frame + 72u;
        word0 = load<U32>(frame, 72) + 16u;
        goto done23;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done23:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 64);
    if (arg2 == (frame + 48u)) {
        arg2 = frame + 48u;
        word0 = load<U32>(frame, 48) + 16u;
        goto done26;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done26:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{value4}.release();
    clientmem::popframe(frame, 128);
}

// 原函式 1433
U32 strings1433(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, scratch4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0, word1;
    U32 word2, word3, word4;
    U64 value19 = 0;
    frame = clientmem::pushframe(144);
    if (arg2 == arg3) goto done3;
    if (U32(load<U8>(arg2, 0)) != 91u) goto done3;
    scratch4 = arg2 + 1u;
    word0 = scratch4;
    if (word0 == arg3) goto done2;
    value5 = U32(load<U8>(arg2, 1));
    word0 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    value5 = value5 == 94u;
    value6 = load<U32>(arg1, 12);
    value8 = indirect874(word0, arg1, word2, value5, (value6 & 1u), ((value6 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, value8);
    store<U32>(arg1, 36, value8);
    value5 = value5 ? (arg2 + 2u) : scratch4;
    word0 = value5;
    if (word0 == arg3) goto done2;
    if ((load<U32>(arg1, 12) & 1008u) == 512u) goto done4;
    if (U32(load<U8>(value5, 0)) != 93u) goto done4;
    browserhooks824(value8, 93u);
    ++value5;
done4:;
    if (arg3 == value5) goto done2;
    value17 = value8 + 44u;
    value13 = arg3 - 1u;
    value15 = frame + 64u;
repeat5:;
    scratch4 = arg3;
    word0 = scratch4;
    arg2 = value5;
    word1 = arg2;
    if (word0 == word1) goto done7;
    scratch4 = arg2;
    value5 = load<U8>(scratch4, 0);
    word0 = value5;
    if (word0 == 93u) goto done7;
    store<U32>(value15, 0, 0u);
    store<U64>(frame, 56, 0ull);
    if ((arg2 + 1u) == arg3) goto done15;
    if (value5 != 91u) goto done15;
    switch ((U32(load<U8>(arg2, 1)) - 46u)) {
        case 0: goto done16;
        case 1: goto done15;
        case 2: goto done15;
        case 3: goto done15;
        case 4: goto done15;
        case 5: goto done15;
        case 6: goto done15;
        case 7: goto done15;
        case 8: goto done15;
        case 9: goto done15;
        case 10: goto done15;
        case 11: goto done15;
        case 12: goto done12;
        case 13: goto done15;
        case 14: goto done15;
        case 15: goto done17;
        default: goto done15;
    }
done17:;
    value6 = arg2 + 2u;
    word1 = value6;
    if (S32((arg3 - word1)) < 2) goto done2;
    value5 = value6;
    word0 = value5;
    if (word0 == value13) goto done2;
repeat19:;
    value7 = U32(load<U8>(value5, 0));
    do {
        scratch4 = value5 + 1u;
        if ((value7 & 255u) != 61u) goto done21;
        value7 = load<U8>(scratch4, 0);
        word0 = value7;
        if (!(word0 != 93u)) goto branch23;
        value5 = scratch4;
        word0 = value5;
    } while (word0 != value13);
    goto done2;
branch23:;
    if (arg3 == value5) goto done2;
    browserhooks1990((frame + 128u), arg1, value6, value5);
    scratch4 = textview{frame, 128}.size(value6);
    word0 = scratch4;
    if (!word0) goto done20;
    if (scratch4 >= 4294967280u) goto done11;
    word0 = load<U32>(frame, 128);
    value6 = value6 ? word0 : (frame + 128u);
    if (scratch4 <= 10u) {
        store<U8>(frame, 115, scratch4);
        value7 = frame + 104u;
        goto done24;
    }
    value9 = (scratch4 + 16u) & 4294967280u;
    value7 = newblock(value9);
    store<U32>(frame, 112, (value9 | 2147483648u));
    store<U32>(frame, 104, value7);
    store<U32>(frame, 108, scratch4);
done24:;
    store<U8>((copymemory(value7, value6, scratch4) + scratch4), 0u, 0u);
    word0 = frame + 88u;
    scratch4 = load<U32>(arg1, 8);
    word1 = scratch4;
    word2 = load<U32>(frame, 104);
    value6 = load<U8>(frame, 115);
    value9 = S32(S8(value6)) < 0;
    value7 = value9 ? word2 : (frame + 104u);
    word2 = value7;
    word4 = load<U32>(frame, 108);
    word3 = value7 + (value9 ? word4 : value6);
    word4 = load<U32>(scratch4, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    value6 = load<U32>(frame, 92);
    scratch4 = load<U8>(frame, 99);
    word1 = scratch4;
    scratch4 = S32((scratch4 << 24)) >> (24 & 31);
    value9 = S32(scratch4) < 0;
    switch (((value9 ? value6 : word1) - 1u)) {
        case 0: goto done26;
        case 1: goto done27;
        case 2: goto done27;
        case 3: goto done27;
        case 4: goto done27;
        case 5: goto done27;
        case 6: goto done27;
        case 7: goto done27;
        case 8: goto done27;
        case 9: goto done27;
        case 10: goto done27;
        case 11: goto done28;
        default: goto done27;
    }
done28:;
    word0 = load<U32>(frame, 88);
    scratch4 = value9 ? word0 : (frame + 88u);
    store<U8>(scratch4, 11, U32(load<U8>(scratch4, 3)));
    goto done26;
done27:;
    if (S32(scratch4) < 0) {
        value6 = 0u;
        store<U8>(load<U32>(frame, 88), 0u, 0u);
        store<U32>(frame, 92, 0u);
        goto done26;
    }
    store<U8>(frame, 99, 0u);
    store<U8>(frame, 88, 0u);
done26:;
    if (S32(load<S8>(frame, 115)) < 0) {
        freeblock(load<U32>(frame, 104));
        value6 = load<U32>(frame, 92);
    }
    scratch4 = load<S8>(frame, 99);
    word1 = scratch4;
    value11 = S32(scratch4) < 0;
    word2 = value11;
    if (word2 ? value6 : (word1 & 255u)) {
        scratch4 = load<U32>(value8, 72);
        word0 = scratch4;
        if (word0 != load<U32>(value8, 76)) {
            if (!value11) {
                store<U64>(scratch4, 0, load<U64>(frame, 88));
                store<U32>(scratch4, 8, load<U32>(frame, 96));
                goto done34;
            }
            initterminatedtext(scratch4, load<U32>(frame, 88), value6);
        done34:;
            store<U32>(value8, 72, (scratch4 + 12u));
            goto done31;
        }
        value9 = load<U32>(value8, 68);
        value7 = sdiv<S32>((scratch4 - value9), 12u);
        value10 = value7 + 1u;
        word0 = value10;
        if (word0 >= 357913942u) goto done11;
        value12 = value7 << 1;
        value10 = U32(value7 < 178956970u) ? U32(U32(value10 < value12) ? value12 : value10) : 357913941u;
        if (value10) {
            if (value10 >= 357913942u) goto done18;
            word0 = newblock((value10 * 12u));
            goto done36;
        }
        word0 = 0u;
    done36:;
        value12 = word0;
        value10 = value10 * 12u;
        value7 = value12 + (value7 * 12u);
        if (!value11) {
            store<U64>(value7, 0, load<U64>(frame, 88));
            store<U32>(value7, 8, load<U32>(frame, 96));
            goto done37;
        }
        initterminatedtext(value7, load<U32>(frame, 88), value6);
        scratch4 = load<U32>(value8, 72);
        value9 = load<U32>(value8, 68);
    done37:;
        value6 = value10 + value12;
        value10 = value7 + 12u;
        if (scratch4 == value9) {
            store<U32>(value8, 76, value6);
            store<U32>(value8, 72, value10);
            store<U32>(value8, 68, value7);
            goto done39;
        }
        do {
            value7 = value7 - 12u;
            scratch4 = scratch4 - 12u;
            store<U64>(value7, 0, load<U64>(scratch4, 0));
            store<U32>(value7, 8, load<U32>(scratch4, 8));
            store<U64>(scratch4, 0, 0ull);
            store<U32>(scratch4, 8, 0u);
        } while (scratch4 != value9);
        store<U32>(value8, 76, value6);
        value6 = load<U32>(value8, 72);
        store<U32>(value8, 72, value10);
        scratch4 = load<U32>(value8, 68);
        store<U32>(value8, 68, value7);
        if (scratch4 == value6) goto done39;
        do {
            value9 = value6 - 12u;
            if (S32(U32(load<S8>((value6 - 1u), 0u))) < 0) {
                freeblock(load<U32>(value9, 0));
            }
            value6 = value9;
            word0 = value6;
        } while (word0 != scratch4);
    done39:;
        if (!scratch4) goto done31;
        freeblock(scratch4);
        goto done31;
    }
    word0 = load<U32>(frame, 132);
    scratch4 = load<U8>(frame, 139);
    word1 = scratch4;
    scratch4 = S32(S8(scratch4)) < 0;
    switch (((scratch4 ? word0 : word1) - 1u)) {
        case 0: goto done44;
        case 1: goto done45;
        default: goto done20;
    }
done45:;
    word1 = load<U32>(frame, 128);
    scratch4 = scratch4 ? word1 : (frame + 128u);
    word1 = load<S8>(scratch4, 0);
    browserhooks1432(value8, word1, U32(load<S8>(scratch4, 1)));
    goto done31;
done44:;
    word1 = load<U32>(frame, 128);
    browserhooks824(value8, U32(load<S8>((scratch4 ? word1 : (frame + 128u)), 0u)));
done31:;
    textview{frame, 88}.release();
    textview{frame, 128}.release();
    value5 = value5 + 2u;
    goto done10;
done21:;
    value5 = scratch4;
    word0 = value5;
    if (word0 != value13) goto repeat19;
    goto done2;
done20:;
    browserhooks413();
    __builtin_trap();
done18:;
    browserhooks413();
    __builtin_trap();
done16:;
    scratch4 = owners1989(arg1, (arg2 + 2u), arg3, (frame + 56u));
    value5 = load<U32>(arg1, 12) & 1008u;
    word0 = load<U32>(frame, 60);
    value6 = load<U8>(frame, 67);
    if (U32(S32(S8(value6)) < 0) ? word0 : value6) goto done13;
    goto done14;
done15:;
    value5 = load<U32>(arg1, 12) & 1008u;
done14:;
    if (value5 == 64u) goto done49;
    if (value5 == 512u) goto done49;
    value7 = U32(load<U8>(scratch4, 0));
    goto done48;
done49:;
    value7 = load<U8>(scratch4, 0);
    word0 = value7;
    if (word0 != 92u) goto done48;
    ++scratch4;
    if (value5 == 512u) {
        value5 = 512u;
        scratch4 = browserhooks1988(arg1, scratch4, arg3, (frame + 56u), value8);
        goto done13;
    }
    scratch4 = recordreaders1434(arg1, scratch4, arg3, (frame + 56u));
    goto done13;
done48:;
    recordwriters565((frame + 56u), U32(S32((value7 << 24)) >> (24 & 31)));
    ++scratch4;
done13:;
    if (arg3 == scratch4) goto done55;
    value6 = load<U8>(scratch4, 0);
    word0 = value6;
    if (word0 == 93u) goto done55;
    if ((scratch4 + 1u) == arg3) goto done56;
    if (value6 != 45u) goto done56;
    if (U32(load<U8>(scratch4, 1)) == 93u) goto done56;
    store<U32>(frame, 48, 0u);
    store<U64>(frame, 40, 0ull);
    value9 = scratch4 + 2u;
    word0 = value9;
    if (word0 == arg3) goto done57;
    if (U32(load<U8>(scratch4, 1)) != 91u) goto done57;
    if (U32(load<U8>(value9, 0)) != 46u) goto done57;
    value9 = owners1989(arg1, (scratch4 + 3u), arg3, (frame + 40u));
    goto done52;
done57:;
    if (value5 == 64u) goto done58;
    if (value5 == 512u) goto done58;
    scratch4 = U32(load<U8>(scratch4, 1));
    goto done53;
done58:;
    scratch4 = load<U8>(scratch4, 1);
    word0 = scratch4;
    if (word0 != 92u) goto done53;
    if (value5 == 512u) {
        value9 = browserhooks1988(arg1, value9, arg3, (frame + 40u), value8);
        goto done52;
    }
    value9 = recordreaders1434(arg1, value9, arg3, (frame + 40u));
    goto done52;
done56:;
    value7 = 1u;
    word0 = load<U32>(frame, 60);
    value6 = load<U8>(frame, 67);
    word1 = value6;
    value6 = S32((value6 << 24)) >> (24 & 31);
    value9 = S32(value6) < 0;
    switch ((value9 ? word0 : word1)) {
        case 0: goto done8;
        case 1: goto done61;
        default: goto done60;
    }
done61:;
    word1 = load<U32>(frame, 56);
    browserhooks824(value8, U32(load<S8>((value9 ? word1 : (frame + 56u)), 0u)));
    goto done54;
done60:;
    word1 = load<U32>(frame, 56);
    value5 = value9 ? word1 : (frame + 56u);
    word1 = load<S8>(value5, 0);
    browserhooks1432(value8, word1, U32(load<S8>(value5, 1)));
    goto done54;
done55:;
    value7 = 1u;
    word0 = load<U32>(frame, 60);
    value6 = load<U8>(frame, 67);
    word1 = value6;
    value6 = S32((value6 << 24)) >> (24 & 31);
    value9 = S32(value6) < 0;
    switch ((value9 ? word0 : word1)) {
        case 0: goto done8;
        case 1: goto done63;
        default: goto done62;
    }
done63:;
    word1 = load<U32>(frame, 56);
    browserhooks824(value8, U32(load<S8>((value9 ? word1 : (frame + 56u)), 0u)));
    goto done54;
done62:;
    word1 = load<U32>(frame, 56);
    value5 = value9 ? word1 : (frame + 56u);
    word1 = load<S8>(value5, 0);
    browserhooks1432(value8, word1, U32(load<S8>(value5, 1)));
done54:;
    word0 = 1u;
    goto done51;
done53:;
    recordwriters565((frame + 40u), U32(S32((scratch4 << 24)) >> (24 & 31)));
done52:;
    store<U32>(frame, 32, load<U32>(value15, 0));
    store<U32>(value15, 0, 0u);
    scratch4 = load<U32>(frame, 48);
    store<U32>(frame, 48, 0u);
    store<U32>(frame, 16, scratch4);
    store<U64>(frame, 24, load<U64>(frame, 56));
    store<U64>(frame, 56, 0ull);
    value19 = load<U64>(frame, 40);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 8, value19);
    if (load<U8>(value8, 90)) {
        value6 = load<U8>(frame, 35);
        value5 = U32(S32((value6 << 24)) >> (24 & 31));
        if (!load<U8>(value8, 89)) {
            value10 = load<U32>(frame, 28);
            goto done65;
        }
        scratch4 = 0u;
        value10 = load<U32>(frame, 28);
        word0 = value10;
        value7 = S32(value5) < 0;
        word2 = value7;
        if ((word2 ? word0 : value6)) goto done68;
        goto done66;
    }
    word0 = load<U32>(frame, 28);
    scratch4 = load<U8>(frame, 35);
    word1 = scratch4;
    scratch4 = S32(S8(scratch4)) < 0;
    word2 = scratch4;
    if ((word2 ? word0 : word1) != 1u) goto done67;
    word0 = load<U32>(frame, 12);
    value5 = load<U8>(frame, 19);
    word1 = value5;
    value5 = S32(S8(value5)) < 0;
    word2 = value5;
    if ((word2 ? word0 : word1) != 1u) goto done67;
    if (load<U8>(value8, 89)) {
        word0 = load<U32>(frame, 24);
        scratch4 = scratch4 ? word0 : (frame + 24u);
        value6 = load<U32>(value8, 12);
        word2 = load<S8>(scratch4, 0);
        word3 = load<U32>(value6, 0);
        word3 = load<U32>(word3, 20);
        store<U8>(scratch4, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value6, word2));
        word0 = load<U32>(frame, 8);
        scratch4 = value5 ? word0 : (frame + 8u);
        value5 = load<U32>(value8, 12);
        word2 = load<S8>(scratch4, 0);
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 20);
        store<U8>(scratch4, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, word2));
    }
    scratch4 = load<U32>(frame, 32);
    store<U32>(frame, 32, 0u);
    value5 = frame + 112u;
    store<U32>(value5, 0, scratch4);
    value19 = load<U64>(frame, 24);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 104, value19);
    store<U32>(frame, 124, load<U32>(frame, 16));
    store<U64>(frame, 116, load<U64>(frame, 8));
    store<U32>(frame, 16, 0u);
    store<U64>(frame, 8, 0ull);
    scratch4 = load<U32>(value8, 48);
    word0 = scratch4;
    if (word0 < load<U32>(value8, 52)) {
        store<U64>(scratch4, 0, load<U64>(frame, 104));
        store<U32>(scratch4, 8, load<U32>(value5, 0));
        store<U32>(value5, 0, 0u);
        store<U64>(frame, 104, 0ull);
        store<U32>(scratch4, 20, load<U32>(frame, 124));
        store<U64>(scratch4, 12, load<U64>(frame, 116));
        store<U32>(value8, 48, (scratch4 + 24u));
        goto done72;
    }
    browserhooks1987(value17, (frame + 104u));
    textview{frame, 116}.release();
done72:;
    if (S32(load<S8>(frame, 115)) >= 0) goto done64;
    freeblock(load<U32>(frame, 104));
    goto done64;
done68:;
    do {
        value6 = load<U32>(frame, 24);
        value10 = frame + 24u;
        word0 = U32(U32(S32(S8(value5)) < 0) ? value6 : value10) + scratch4;
        value5 = load<U32>(value8, 12);
        word2 = load<S8>((((value7 & 1u) ? value6 : value10) + scratch4), 0u);
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 20);
        store<U8>(word0, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, word2));
        ++scratch4;
        word0 = scratch4;
        value10 = load<U32>(frame, 28);
        word1 = value10;
        value5 = load<U8>(frame, 35);
        word2 = value5;
        value5 = S32((value5 << 24)) >> (24 & 31);
        value7 = S32(value5) < 0;
        word3 = value7;
    } while (word0 < (word3 ? word1 : word2));
    goto done66;
done67:;
    browserhooks413();
    __builtin_trap();
done66:;
    scratch4 = 0u;
    word0 = load<U32>(frame, 12);
    value6 = load<U8>(frame, 19);
    word1 = value6;
    value7 = S32((value6 << 24)) >> (24 & 31);
    value6 = S32(value7) < 0;
    word2 = value6;
    if (!(word2 ? word0 : word1)) goto done65;
    do {
        value11 = load<U32>(frame, 8);
        value12 = frame + 8u;
        word0 = U32(U32(S32(S8(value7)) < 0) ? value11 : value12) + scratch4;
        value7 = load<U32>(value8, 12);
        word2 = load<S8>((((value6 & 1u) ? value11 : value12) + scratch4), 0u);
        word3 = load<U32>(value7, 0);
        word3 = load<U32>(word3, 20);
        store<U8>(word0, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value7, word2));
        ++scratch4;
        word0 = scratch4;
        word1 = load<U32>(frame, 12);
        value6 = load<U8>(frame, 19);
        word2 = value6;
        value7 = S32((value6 << 24)) >> (24 & 31);
        value6 = S32(value7) < 0;
        word3 = value6;
    } while (word0 < (word3 ? word1 : word2));
done65:;
    word0 = value10;
    value10 = S32(value5) < 0;
    scratch4 = value10 ? word0 : (value5 & 255u);
    word0 = scratch4;
    if (word0 >= 4294967280u) goto done11;
    value6 = load<U32>(frame, 24);
    if (scratch4 >= 11u) {
        value11 = (scratch4 + 16u) & 4294967280u;
        value7 = newblock(value11);
        store<U32>(frame, 136, (value11 | 2147483648u));
        store<U32>(frame, 128, value7);
        store<U32>(frame, 132, scratch4);
        goto done77;
    }
    store<U8>(frame, 139, scratch4);
    value7 = frame + 128u;
    word0 = value7;
    if (scratch4) {
    done77:;
        word0 = (copymemory(value7, (value10 ? value6 : (frame + 24u)), scratch4)) + scratch4;
    }
    store<U8>(word0, 0, 0u);
    word0 = frame + 88u;
    scratch4 = load<U32>(value8, 16);
    word1 = scratch4;
    word2 = load<U32>(frame, 128);
    value7 = load<U8>(frame, 139);
    value10 = S32(S8(value7)) < 0;
    value11 = value10 ? word2 : (frame + 128u);
    word2 = value11;
    word4 = load<U32>(frame, 132);
    word3 = value11 + (value10 ? word4 : value7);
    word4 = load<U32>(scratch4, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    textview{frame, 128}.release();
    word0 = load<U32>(frame, 12);
    value10 = load<S8>(frame, 19);
    value12 = S32(value10) < 0;
    scratch4 = value12 ? word0 : (value10 & 255u);
    word0 = scratch4;
    if (word0 >= 4294967280u) goto done11;
    value11 = load<U32>(frame, 8);
    if (scratch4 >= 11u) {
        value14 = (scratch4 + 16u) & 4294967280u;
        value7 = newblock(value14);
        store<U32>(frame, 136, (value14 | 2147483648u));
        store<U32>(frame, 128, value7);
        store<U32>(frame, 132, scratch4);
        goto done81;
    }
    store<U8>(frame, 139, scratch4);
    value7 = frame + 128u;
    word0 = value7;
    if (scratch4) {
    done81:;
        word0 = (copymemory(value7, (value12 ? value11 : (frame + 8u)), scratch4)) + scratch4;
    }
    store<U8>(word0, 0, 0u);
    word0 = frame + 72u;
    scratch4 = load<U32>(value8, 16);
    word1 = scratch4;
    word2 = load<U32>(frame, 128);
    value7 = load<U8>(frame, 139);
    value12 = S32(S8(value7)) < 0;
    value14 = value12 ? word2 : (frame + 128u);
    word2 = value14;
    word4 = load<U32>(frame, 132);
    word3 = value14 + (value12 ? word4 : value7);
    word4 = load<U32>(scratch4, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    textview{frame, 128}.release();
    scratch4 = load<U32>(frame, 96);
    store<U32>(frame, 96, 0u);
    store<U32>(frame, 112, scratch4);
    value19 = load<U64>(frame, 88);
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 104, value19);
    store<U32>(frame, 124, load<U32>(frame, 80));
    store<U64>(frame, 116, load<U64>(frame, 72));
    store<U32>(frame, 80, 0u);
    store<U64>(frame, 72, 0ull);
    scratch4 = load<U32>(value8, 48);
    word0 = scratch4;
    if (word0 < load<U32>(value8, 52)) {
        store<U64>(scratch4, 0, load<U64>(frame, 104));
        store<U32>(scratch4, 8, load<U32>(frame, 112));
        store<U32>(frame, 112, 0u);
        store<U64>(frame, 104, 0ull);
        store<U32>(scratch4, 20, load<U32>(frame, 124));
        store<U64>(scratch4, 12, load<U64>(frame, 116));
        store<U32>(value8, 48, (scratch4 + 24u));
        goto done84;
    }
    browserhooks1987(value17, (frame + 104u));
    textview{frame, 116}.release();
done84:;
    textview{frame, 104}.release();
    textview{frame, 72}.release();
    textview{frame, 88}.release();
    if (S32(value10) < 0) {
        freeblock(value11);
    }
    if (S32(value5) >= 0) goto done64;
    freeblock(value6);
done64:;
    textview{frame, 40}.release();
    scratch4 = value9;
    word0 = 1u;
done51:;
    goto done9;
done12:;
    scratch4 = 2u;
    value9 = arg2 + 2u;
    word1 = value9;
    if (S32((arg3 - word1)) < 2) goto done2;
    if (value9 == value13) goto done2;
repeat91:;
    value5 = scratch4 + 1u;
    value6 = arg2 + value5;
    value10 = arg2 + scratch4;
    word0 = value10;
    if (U32(load<U8>(word0, 0)) == 58u) {
        if (U32(load<U8>(value6, 0)) != 93u) {
            scratch4 = value5;
            if (value6 != value13) goto repeat91;
            goto done2;
        }
        if (arg3 == value10) goto done2;
        value5 = scratch4 - 2u;
        word0 = value5;
        if (word0 >= 4294967280u) goto done11;
        value12 = load<U32>(arg1, 12) & 1u;
        if (value5 >= 11u) {
            scratch4 = (scratch4 + 14u) & 4294967280u;
            value7 = newblock(scratch4);
            store<U32>(frame, 112, (scratch4 | 2147483648u));
            store<U32>(frame, 104, value7);
            store<U32>(frame, 108, value5);
            goto done96;
        }
        store<U8>(frame, 115, value5);
        value7 = frame + 104u;
        word0 = value7;
        if (!(scratch4 == 2u)) {
        done96:;
            word0 = copymemory(value7, value9, value5) + value5;
        }
        store<U8>(word0, 0, 0u);
        scratch4 = load<U32>(arg1, 4);
        word1 = load<U32>(frame, 104);
        value5 = frame + 104u;
        value6 = load<U8>(frame, 115);
        value9 = S32(S8(value6)) < 0;
        value7 = value9 ? word1 : value5;
        word3 = load<U32>(frame, 108);
        word2 = value7 + (value9 ? word3 : value6);
        word3 = load<U32>(scratch4, 0);
        word3 = load<U32>(word3, 24);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(scratch4, value7, word2);
        value6 = 0u;
        value14 = load<U32>(frame, 104);
        value18 = load<S8>(frame, 115);
        value7 = U32(U32(S32(value18) < 0) ? value14 : value5);
        scratch4 = clientmem::pushframe(16);
        value5 = 4609744u;
        value9 = 15u;
    repeat98:;
        if (value9) {
            store<U32>(scratch4, 12, value5);
            value11 = value9 >> 1;
            store<U32>(scratch4, 12, (load<U32>(scratch4, 12) + (value11 << 3)));
            value16 = load<U32>(scratch4, 12);
            word0 = value16;
            word2 = load<U32>(value16, 0);
            value16 = strings1654(word2, value7);
            value5 = value16 ? (word0 + 8u) : value5;
            value9 = value16 ? (value9 + (value11 ^ 4294967295u)) : value11;
            goto repeat98;
        }
        clientmem::popframe(scratch4, 16);
        if (value5 == 4609864u) goto done100;
        word1 = load<U32>(value5, 0);
        if (comparetext(value7, word1)) goto done100;
        scratch4 = load<U32>(value5, 4);
        value5 = scratch4 == 1024u;
        value6 = value5 ? 1144u : scratch4;
        if (value5) goto done100;
        if (!value12) goto done100;
        value6 = (scratch4 & 24u) ? (scratch4 | 32u) : scratch4;
    done100:;
        if (S32(value18) < 0) {
            freeblock(value14);
        }
        if (!value6) goto done92;
        store<U32>(value8, 80, (load<U32>(value8, 80) | value6));
        value5 = value10 + 2u;
        goto done10;
    }
    scratch4 = value5;
    if (value6 != value13) goto repeat91;
    goto done2;
done92:;
    browserhooks413();
    __builtin_trap();
done11:;
    abortapp();
    __builtin_trap();
done10:;
    scratch4 = arg2;
    word0 = 0u;
done9:;
    value7 = word0;
    value6 = U32(load<U8>(frame, 67));
done8:;
    if (S32(S8(value6)) < 0) {
        freeblock(load<U32>(frame, 56));
    }
    if (value7) {
    done7:;
        value5 = scratch4;
    }
    if (arg2 != value5) goto repeat5;
    if (arg2 == arg3) goto done2;
    if (U32(load<U8>(arg2, 0)) == 45u) {
        browserhooks824(value8, 45u);
        ++arg2;
    }
    if (arg2 == arg3) goto done2;
    if (U32(load<U8>(arg2, 0)) != 93u) goto done2;
    ++arg2;
done3:;
    clientmem::popframe(frame, 144);
    return arg2;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1475
void strings1475(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value13 = 0;
    U32 allocatedblock;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0, word1;
    U32 word2, word5;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 value30 = 0, real0, real1, real2, real3, real4;
    F32 real5;
    F64 value31 = 0, value32 = 0, decimal3;
    F64 time_ms;
    F64 time_ms2;
    F64 time_ms3;
    frame = clientmem::pushframe(112);
    value2 = load<U32>(arg1, 8);
    value4 = load<U32>(arg1, 0);
    word0 = value4;
    value4 = load<U32>(value4, 0) + 1u;
    store<U32>(word0, 0, value4);
    value5 = load<U32>(arg1, 4) + (value4 * 40u);
    value9 = value5;
    word0 = value9;
    switch ((load<U32>(value2, 2428) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value18 = load<F32>(value5, 44);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value18 = load<F32>(value5, 44);
    real0 = real0 - (value18 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value18 = load<F32>(value5, 44);
    real0 = real0 - value18;
done2:;
    value28 = real0;
    value4 = load<U32>(arg1, 16);
    value19 = load<F32>(value4, 28);
    real0 = value19;
    value21 = load<F32>(value9, 40);
    value20 = load<F32>(value5, 24);
    real1 = U32(value20 > value21) ? value21 : value20;
    real2 = load<F32>(value4, 44);
    value2 = load<U32>(arg1, 20);
    value20 = load<F32>(value2, 0);
    value22 = real2 + value20;
    if (real0 > (real1 + value22)) goto done7;
    if ((value19 + load<F32>(value4, 36)) < value22) goto done7;
    value19 = load<F32>(value4, 32);
    real0 = value19;
    value22 = value28 + load<F32>(value4, 48);
    real1 = value22;
    value23 = load<F32>(value5, 28);
    real3 = value23;
    if (real0 > (real1 + (U32(value18 < value23) ? value18 : real3))) goto done7;
    if ((value19 + load<F32>(value4, 40)) < value22) goto done7;
    value31 = load<F64>(value4, 16);
    value4 = load<U32>(value4, 24);
    value2 = value4;
    value24 = load<F32>(value4, 20);
    value27 = value24 * 0.0f;
    value19 = load<F32>(value4, 4);
    value22 = load<F32>(value2, 12);
    value18 = value27 + ((value19 * 0.0f) + value22);
    store<F32>(value2, 12, value18);
    value26 = load<F32>(value4, 16);
    value29 = value26 * 0.0f;
    value23 = load<F32>(value4, 0);
    value25 = load<F32>(value4, 8);
    value21 = value29 + ((value23 * 0.0f) + value25);
    store<F32>(value4, 8, value21);
    value24 = value24 + ((value19 * value20) + (value28 * value22));
    store<F32>(value4, 20, value24);
    value26 = value26 + ((value23 * value20) + (value28 * value25));
    store<F32>(value4, 16, value26);
    value20 = value27 + (value19 + (value22 * 0.0f));
    store<F32>(value4, 4, value20);
    value19 = value29 + (value23 + (value25 * 0.0f));
    store<F32>(value4, 0, value19);
    store<U64>(frame, 40, load<U64>(value4, 16));
    store<U64>(frame, 32, load<U64>(value4, 8));
    store<U64>(frame, 24, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    store<F32>(value4, 20, (value24 + ((value20 * 10.0f) + (value18 * 10.0f))));
    store<F32>(value4, 16, (value26 + ((value19 * 10.0f) + (value21 * 10.0f))));
    value22 = value24 * 0.0f;
    store<F32>(value2, 12, (value22 + ((value20 * 0.0f) + value18)));
    value23 = value26 * 0.0f;
    store<F32>(value4, 8, (value23 + ((value19 * 0.0f) + value21)));
    store<F32>(value4, 4, (value22 + (value20 + (value18 * 0.0f))));
    store<F32>(value4, 0, (value23 + (value19 + (value21 * 0.0f))));
    store<U32>(frame, 84, value4);
    beginpath(load<U32>(value4, 228));
    applytransform(value4);
    roundedrect(load<U32>(value4, 228), 0.0f, 0.0f, 120.0f, 200.0f, 5.0f, 5.0f, 5.0f, 5.0f);
    store<U8>(frame, 22, 88u);
    store<U8>(frame, 82, 88u);
    store<U16>(frame, 80, 49766u);
    store<U16>(frame, 20, 49766u);
    setfillcolor(value4, (frame + 20u));
    value2 = load<U32>(frame, 84);
    fillpath(load<U32>(value2, 228));
    value5 = 0u;
    store<U8>(frame, 79, 0u);
    time_ms = clockms();
    value32 = load<F64>(arg2, 168);
    if (time_ms < value32) goto done8;
    store<U8>(frame, 79, 1u);
    store<F64>(arg2, 168, (value32 + 50.0));
    time_ms2 = clockms();
    if (time_ms2 < load<F64>(arg2, 168)) goto done8;
    store<F64>(arg2, 168, clockms());
done8:;
    store<U64>(frame, 64, 4806466703425798144ull);
    value6 = arg2 + 120u;
    store<U32>(frame, 56, value6);
    store<U32>(frame, 60, (frame + 84u));
    store<U32>(frame, 52, (frame + 79u));
    store<U32>(frame, 48, (frame + 64u));
    paths614(value6, value2, F32(value31));
    value2 = load<U32>(arg2, 116);
    switch (value2) {
        case 0: goto done9;
        case 1: goto done13;
        case 2: goto done12;
        case 3: goto done11;
        default: goto done10;
    }
done13:;
    recordwriters879((frame + 48u), 0.0f, 0.0f, 30.0f);
    goto done9;
done12:;
    value2 = frame + 48u;
    recordwriters879(value2, 21.21320343017578f, -21.21320343017578f, 30.0f);
    recordwriters879(value2, -21.21320343017578f, 21.21320343017578f, 30.0f);
    goto done9;
done11:;
    value2 = frame + 48u;
    recordwriters879(value2, 25.980762481689453f, 15.0f, 30.0f);
    recordwriters879(value2, -25.980762481689453f, 15.000001907348633f, 30.0f);
    recordwriters879(value2, -1.3113416343912832e-06f, -30.0f, 35.0f);
    goto done9;
done10:;
    do {
        value18 = F32(((((F64((value5 << 1))) * 3.141592653589793) / F64(value2)) + -0.39269908169872414));
        value20 = sinef(value18);
        recordwriters879((frame + 48u), (cosinef(value18) * 30.0f), (value20 * 30.0f), 30.0f);
        ++value5;
        word0 = value5;
        value2 = load<U32>(arg2, 116);
        word1 = value2;
    } while (word0 < word1);
done9:;
    value23 = load<F32>(frame, 64);
    value25 = load<F32>(frame, 68);
    value2 = load<U32>(frame, 84);
    value5 = arg2 + 68u;
    value24 = paths389(value5);
    value26 = load<F32>(arg2, 108);
    value18 = load<F32>(arg2, 112);
    store<U64>(frame, 104, load<U64>(value2, 16));
    store<U64>(frame, 96, load<U64>(value2, 8));
    store<U64>(frame, 88, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value27 = load<F32>(value2, 16);
    value19 = value27 * 0.0f;
    value20 = load<F32>(value2, 0);
    value21 = load<F32>(value2, 8);
    store<F32>(value2, 0, (value19 + (value20 + (value21 * 0.0f))));
    store<F32>(value2, 8, (value19 + (value21 + (value20 * 0.0f))));
    value29 = load<F32>(value2, 20);
    value30 = value29 * 0.0f;
    value19 = load<F32>(value2, 4);
    value22 = load<F32>(value2, 12);
    store<F32>(value2, 4, (value30 + (value19 + (value22 * 0.0f))));
    store<F32>(value2, 12, (value30 + (value22 + (value19 * 0.0f))));
    real0 = value21;
    value21 = F32((F64(value25) + ((F64((F32((F64(value18) * -1.4))))) * 0.5)));
    value25 = real0 * value21;
    word0 = value2;
    real1 = value27;
    real2 = value20;
    decimal3 = F64(value23);
    real4 = value24;
    value18 = value18 * value26;
    value18 = value18 + value18;
    real5 = value18;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done15;
    }
    word5 = 2147483648u;
done15:;
    value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value18) + value25)));
    store<F32>(value2, 20, (value29 + ((value19 * value18) + (value22 * value21))));
    paths401(value5, value2);
    store<U64>(value2, 16, load<U64>(frame, 104));
    store<U64>(value2, 8, load<U64>(frame, 96));
    store<U64>(value2, 0, load<U64>(frame, 88));
    store<U8>(value2, 48, 1u);
    word0 = frame;
    if (load<U8>(5338784u, 0)) {
        time_ms3 = clockms();
        if ((time_ms3 - load<F64>(5338776u, 0)) < 2000.0) goto done18;
    }
    store<U32>(frame, 16, 0u);
    if ((browserint(4642654u, 303300u, (frame + 16u)))) goto done18;
    value2 = 223u;
    value8 = 252u;
    value5 = 1u;
    word1 = 3u;
    goto done17;
done18:;
    value8 = 119u;
    value5 = 0u;
    value2 = 119u;
    word1 = 119u;
done17:;
    value6 = word1;
    store<U8>(word0, 14, word1);
    value7 = load<U32>(frame, 84);
    store<U8>(frame, 89, value2);
    store<U8>(frame, 88, value8);
    store<U8>(frame, 90, value6);
    store<U16>(frame, 12, U32(load<U16>(frame, 88)));
    owners470(value7, (arg2 + 176u), (frame + 12u), 3.0f, 3.0f, 12.0f, 154.0f, 96.0f, 34.0f, value5, 0u);
    value2 = load<U32>(frame, 84);
    value6 = arg2 + 20u;
    value23 = paths389(value6);
    value25 = load<F32>(arg2, 60);
    value18 = load<F32>((arg2 + 64u), 0u);
    store<U64>(frame, 104, load<U64>(value2, 16));
    store<U64>(frame, 96, load<U64>(value2, 8));
    store<U64>(frame, 88, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value24 = load<F32>(value2, 16);
    value19 = value24 * 0.0f;
    value20 = load<F32>(value2, 0);
    value21 = load<F32>(value2, 8);
    store<F32>(value2, 0, (value19 + (value20 + (value21 * 0.0f))));
    store<F32>(value2, 8, (value19 + (value21 + (value20 * 0.0f))));
    value26 = load<F32>(value2, 20);
    value27 = value26 * 0.0f;
    value19 = load<F32>(value2, 4);
    value22 = load<F32>(value2, 12);
    store<F32>(value2, 4, (value27 + (value19 + (value22 * 0.0f))));
    store<F32>(value2, 12, (value27 + (value22 + (value19 * 0.0f))));
    real0 = value21;
    value21 = F32((((F64((F32((F64(value18) * -1.4))))) * 0.5) + 171.0));
    value27 = real0 * value21;
    word0 = value2;
    real1 = value24;
    real2 = value20;
    decimal3 = 60.0;
    real4 = value23;
    value18 = value18 * value25;
    value18 = value18 + value18;
    real5 = value18;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done20;
    }
    word5 = 2147483648u;
done20:;
    value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value18) + value27)));
    store<F32>(value2, 20, (value26 + ((value19 * value18) + (value22 * value21))));
    paths401(value6, value2);
    store<U64>(value2, 16, load<U64>(frame, 104));
    store<U64>(value2, 8, load<U64>(frame, 96));
    store<U64>(value2, 0, load<U64>(frame, 88));
    store<U8>(value2, 48, 1u);
    if (!value5) goto done22;
    word0 = load<U32>(arg2, 624);
    if (word0 != load<U32>(5438104u, 0)) goto done22;
    if (!load<U8>(arg2, 616)) {
        if (!load<U32>(arg2, 688)) goto done22;
    }
    store<F64>(5338776u, 0, clockms());
    if (!load<U8>(5338784u, 0)) {
        store<U8>(5338784u, 0, 1u);
    }
    value7 = U32(load<U8>(clientmem::worldactive, 0));
    value2 = load<U32>(arg2, 16);
    arg2 = textlength(value2);
    word0 = arg2;
    if (!(word0 >= 4294967280u)) {
        if (arg2 >= 11u) {
            value6 = (arg2 + 16u) & 4294967280u;
            value5 = newblock(value6);
            store<U32>(frame, 96, (value6 | 2147483648u));
            store<U32>(frame, 88, value5);
            store<U32>(frame, 92, arg2);
            goto done26;
        }
        store<U8>(frame, 99, arg2);
        value5 = frame + 88u;
        if (arg2) {
        done26:;
            word0 = copymemory(value5, value2, arg2);
        }
        store<U8>((arg2 + value5), 0u, 0u);
        value5 = newblock(28u);
        store<U32>(value5, 12, 0u);
        store<U32>(value5, 0, 4429636u);
        store<U64>(value5, 4, 0ull);
        arg2 = allocblock(64u);
        store<U32>(value5, 24, arg2);
        store<U32>(value5, 20, 64u);
        store<U8>(arg2, 0, 100u);
        store<U32>(value5, 16, 1u);
        value13 = value5 + 12u;
        word1 = load<U32>(frame, 88);
        arg2 = load<U8>(frame, 99);
        value2 = S32(S8(arg2)) < 0;
        word2 = load<U32>(frame, 92);
        owners544(value13, (value2 ? word1 : (frame + 88u)), (value2 ? word2 : arg2));
        value6 = (value7 & 1u) ? clientmem::worldbase : 0u;
        value14 = load<U32>(value6, 1428);
        store<U32>(value6, 1428, (value14 + 1u));
        arg2 = load<U32>(value6, 1420);
        word0 = arg2;
        value15 = load<U32>(value6, 1416);
        value10 = value15 + 1u;
        if (word0 < value10) {
            arg2 = arg2 ? (arg2 << 1) : 4u;
            do {
                value2 = arg2;
                arg2 = value2 << 1;
            } while (value2 < value10);
            value8 = 0u;
            value16 = (value7 & 1u) ? clientmem::worldbase : 0u;
            value11 = load<U32>(value16, 1424);
            allocatedblock = allocblock((value2 << 4));
            value17 = load<U32>(value6, 1416);
            if (value17) {
                do {
                    arg2 = value8 << 4;
                    value7 = allocatedblock + arg2;
                    arg2 = arg2 + value11;
                    store<U32>(value7, 0, load<U32>(arg2, 0));
                    store<U32>(value7, 4, load<U32>(arg2, 4));
                    store<U32>(value7, 8, load<U32>(arg2, 8));
                    store<U64>(arg2, 4, 0ull);
                    store<U8>(value7, 12, U32(load<U8>(arg2, 12)));
                    ++value8;
                    word0 = value8;
                } while (word0 != value17);
            }
            freeblock(value11);
            store<U32>(value6, 1420, value2);
            store<U32>(value16, 1424, allocatedblock);
        }
        arg2 = load<U32>(value6, 1424) + (value15 << 4);
        store<U32>(arg2, 4, value13);
        store<U32>(arg2, 0, value14);
        store<U8>(arg2, 12, 1u);
        store<U32>(arg2, 8, value5);
        store<U32>(value6, 1416, value10);
        textview{frame, 88}.release();
    done22:;
        store<U64>(value4, 16, load<U64>(frame, 40));
        store<U64>(value4, 8, load<U64>(frame, 32));
        store<U64>(value4, 0, load<U64>(frame, 24));
        store<U8>(value4, 48, 1u);
        word0 = load<U32>(arg1, 20);
        value20 = load<F32>(word0, 0);
        word0 = load<U32>(arg1, 16);
        arg2 = load<U32>(word0, 24);
        store<U8>(arg2, 48, 1u);
        value22 = load<F32>(arg2, 16);
        value18 = load<F32>(arg2, 0);
        value23 = -value20;
        value20 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value22 + ((value18 * value23) - (value20 * value28))));
        value25 = load<F32>(arg2, 20);
        value24 = value25 * 0.0f;
        value21 = load<F32>(arg2, 4);
        value19 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value24 + ((value21 * 0.0f) + value19)));
        value22 = value22 * 0.0f;
        store<F32>(arg2, 8, (value22 + (value20 + (value18 * 0.0f))));
        store<F32>(arg2, 0, (value22 + (value18 + (value20 * 0.0f))));
        store<F32>(arg2, 20, (value25 + ((value21 * value23) - (value19 * value28))));
        store<F32>(arg2, 4, (value24 + (value21 + (value19 * 0.0f))));
        value21 = load<F32>(value9, 40);
        value2 = load<U32>(arg1, 20);
        value20 = load<F32>(value2, 0);
    done7:;
        store<F32>(value2, 0, (value21 + value20));
        clientmem::popframe(frame, 112);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1537
void strings1537(U64 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 copydest2;
    U32 value12 = 0, value13 = 0, value14 = 0, word0, word1, word2;
    U32 copydest;
    U64 value15 = 0;
    frame = clientmem::pushframe(192);
    value9 = load<U32>(arg5, 16);
    word0 = value9;
    if (!word0) {
        store<U32>(frame, 24, 0u);
        goto done2;
    }
    if (arg5 == value9) {
        value9 = frame + 8u;
        store<U32>(frame, 24, value9);
        word0 = arg5;
        word1 = value9;
        word2 = load<U32>(arg5, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(frame, 24, reinterpret_cast<U32(*)(U32)>(word2)(value9));
done2:;
    value9 = frame + 32u;
    arg5 = load<U32>(arg6, 16);
    word0 = arg5;
    if (!word0) {
        store<U32>(frame, 48, 0u);
        goto done5;
    }
    if (arg5 == arg6) {
        store<U32>(frame, 48, value9);
        word0 = arg6;
        word1 = value9;
        word2 = load<U32>(arg6, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    word2 = load<U32>(arg5, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(frame, 48, reinterpret_cast<U32(*)(U32)>(word2)(arg5));
done5:;
    arg5 = newblock(56u);
    store<U32>(arg5, 0, 4553800u);
    value7 = load<U32>(frame, 24);
    word0 = value7;
    if (!word0) {
        store<U32>(arg5, 24, 0u);
        goto done8;
    }
    if ((frame + 8u) == value7) {
        value7 = arg5 + 8u;
        store<U32>(arg5, 24, value7);
        word0 = frame + 8u;
        word1 = value7;
        word2 = load<U32>(frame, 8);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done8;
    }
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg5, 24, reinterpret_cast<U32(*)(U32)>(word2)(value7));
done8:;
    value7 = load<U32>(frame, 48);
    word0 = value7;
    if (!word0) {
        store<U32>(arg5, 48, 0u);
        goto done11;
    }
    if (value7 == value9) {
        value7 = arg5 + 32u;
        store<U32>(arg5, 48, value7);
        word0 = value9;
        word1 = value7;
        word2 = load<U32>(frame, 32);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done11;
    }
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg5, 48, reinterpret_cast<U32(*)(U32)>(word2)(value7));
done11:;
    store<U32>(frame, 72, arg5);
    if (!load<U8>(4643869u, 0)) {
        store<U8>(4643869u, 0, 1u);
    }
    word0 = newblock(88u);
    value7 = fillmemory(word0, 0u, 88u);
    word2 = load<U32>(arg5, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(frame, 112, reinterpret_cast<U32(*)(U32)>(word2)(arg5));
    value8 = frame + 96u;
    indirect570(value8, value7);
    arg5 = load<U32>(frame, 112);
    word1 = arg5;
    if (value8 == word1) {
        arg5 = frame + 96u;
        word0 = load<U32>(frame, 96) + 16u;
        goto done16;
    }
    if (arg5) {
        word0 = load<U32>(arg5, 0) + 20u;
    done16:;
        value8 = word0;
        word0 = arg5;
        word1 = load<U32>(value8, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value8 = value7 + 24u;
    arg5 = load<U32>(arg6, 16);
    word0 = arg5;
    if (!word0) {
        store<U32>(frame, 112, 0u);
        goto done18;
    }
    if (arg5 == arg6) {
        arg5 = frame + 96u;
        store<U32>(frame, 112, arg5);
        word0 = arg6;
        word1 = arg5;
        word2 = load<U32>(arg6, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done18;
    }
    word2 = load<U32>(arg5, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(frame, 112, reinterpret_cast<U32(*)(U32)>(word2)(arg5));
done18:;
    arg6 = frame + 96u;
    indirect570(arg6, value8);
    arg5 = load<U32>(frame, 112);
    word1 = arg5;
    if (arg6 == word1) {
        arg5 = frame + 96u;
        word0 = load<U32>(frame, 96) + 16u;
        goto done22;
    }
    if (arg5) {
        word0 = load<U32>(arg5, 0) + 20u;
    done22:;
        arg6 = word0;
        word0 = arg5;
        word1 = load<U32>(arg6, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg5 = frame + 96u;
    word0 = fillmemory(arg5, 0u, 92u);
    store<U32>(frame, 148, 1u);
    store<U32>(frame, 128, value7);
    value8 = recordwriters1518(arg5, arg2);
    if (arg3) {
        arg5 = textlength(arg3);
        word0 = arg5;
        if (word0 >= 4294967280u) goto done24;
        if (arg5 >= 11u) {
            arg6 = (arg5 + 16u) & 4294967280u;
            arg2 = newblock(arg6);
            store<U32>(frame, 88, (arg6 | 2147483648u));
            store<U32>(frame, 80, arg2);
            store<U32>(frame, 84, arg5);
            goto done27;
        }
        store<U8>(frame, 91, arg5);
        arg2 = frame + 80u;
        if (arg5) {
        done27:;
            word0 = copymemory(arg2, arg3, arg5);
        }
        arg3 = value7 + 48u;
        store<U8>((arg2 + arg5), 0u, 0u);
        if (S32(load<S8>(value7, 59)) < 0) {
            freeblock(load<U32>(arg3, 0));
        }
        store<U64>(arg3, 0, load<U64>(frame, 80));
        store<U32>(arg3, 8, load<U32>(frame, 88));
        word1 = load<U32>(value7, 48);
        word2 = arg3;
        arg2 = load<U8>(value7, 59);
        arg3 = S32(S8(arg2)) < 0;
        store<U32>(value8, 84, (arg3 ? word1 : word2));
        word1 = load<U32>(value7, 52);
        store<U32>(value8, 88, (arg3 ? word1 : arg2));
    }
    arg2 = load<U32>(arg4, 0);
    if (!arg2) goto branch30;
    arg3 = load<U32>(arg4, 8);
    value13 = arg3 + (arg2 << 4);
    do {
        arg2 = load<U32>(arg3, 4);
        word0 = arg2;
        if (word0 >= 4294967280u) goto done24;
        arg4 = load<U32>(arg3, 0);
        if (arg2 >= 11u) {
            arg5 = (arg2 + 16u) & 4294967280u;
            arg6 = newblock(arg5);
            store<U32>(frame, 88, (arg5 | 2147483648u));
            store<U32>(frame, 80, arg6);
            store<U32>(frame, 84, arg2);
            goto done33;
        }
        store<U8>(frame, 91, arg2);
        arg6 = frame + 80u;
        if (arg2) {
        done33:;
            word0 = copymemory(arg6, arg4, arg2);
        }
        store<U8>((arg2 + arg6), 0u, 0u);
        arg2 = load<U32>(value7, 76);
        word0 = arg2;
        value10 = load<U32>(value7, 72);
        value11 = value10 + 1u;
        word1 = value11;
        if (word0 >= word1) {
            arg4 = load<U32>(value7, 80);
            goto done35;
        }
        arg6 = arg2 ? (arg2 << 1) : 5u;
        do {
            arg2 = arg6;
            arg6 = arg2 << 1;
        } while (arg2 < value11);
        value12 = load<U32>(value7, 80);
        arg6 = 0u;
        arg4 = allocblock((arg2 * 12u));
        if (value10) {
            do {
                arg5 = arg6 * 12u;
                value14 = arg4 + arg5;
                arg5 = arg5 + value12;
                store<U64>(value14, 0, load<U64>(arg5, 0));
                store<U32>(value14, 8, load<U32>(arg5, 8));
                store<U64>(arg5, 0, 0ull);
                store<U32>(arg5, 8, 0u);
                ++arg6;
                word0 = arg6;
            } while (word0 < load<U32>(value7, 72));
        }
        freeblock(value12);
        store<U32>(value7, 80, arg4);
        store<U32>(value7, 76, arg2);
    done35:;
        arg2 = arg4 + (value10 * 12u);
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U32>(arg2, 8, load<U32>(frame, 88));
        store<U32>(value7, 72, value11);
        arg2 = load<U32>(arg3, 12);
        word0 = arg2;
        if (word0 >= 4294967280u) goto done24;
        arg4 = load<U32>(arg3, 8);
        if (arg2 >= 11u) {
            arg5 = (arg2 + 16u) & 4294967280u;
            arg6 = newblock(arg5);
            store<U32>(frame, 88, (arg5 | 2147483648u));
            store<U32>(frame, 80, arg6);
            store<U32>(frame, 84, arg2);
            goto done41;
        }
        store<U8>(frame, 91, arg2);
        arg6 = frame + 80u;
        if (arg2) {
        done41:;
            word0 = copymemory(arg6, arg4, arg2);
        }
        store<U8>((arg2 + arg6), 0u, 0u);
        arg2 = load<U32>(value7, 76);
        word0 = arg2;
        value11 = load<U32>(value7, 72);
        arg5 = value11 + 1u;
        word1 = arg5;
        if (word0 >= word1) {
            arg4 = load<U32>(value7, 80);
            goto done43;
        }
        arg6 = arg2 ? (arg2 << 1) : 5u;
        do {
            arg2 = arg6;
            arg6 = arg2 << 1;
        } while (arg2 < arg5);
        value12 = load<U32>(value7, 80);
        arg6 = 0u;
        arg4 = allocblock((arg2 * 12u));
        if (value11) {
            do {
                value10 = arg6 * 12u;
                value14 = arg4 + value10;
                value10 = value10 + value12;
                store<U64>(value14, 0, load<U64>(value10, 0));
                store<U32>(value14, 8, load<U32>(value10, 8));
                store<U64>(value10, 0, 0ull);
                store<U32>(value10, 8, 0u);
                ++arg6;
                word0 = arg6;
            } while (word0 < load<U32>(value7, 72));
        }
        freeblock(value12);
        store<U32>(value7, 80, arg4);
        store<U32>(value7, 76, arg2);
    done43:;
        arg2 = arg4 + (value11 * 12u);
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U32>(arg2, 8, load<U32>(frame, 88));
        store<U32>(value7, 72, arg5);
        arg3 = arg3 + 16u;
        word0 = arg3;
    } while (word0 != value13);
    if (!arg5) {
        arg5 = load<U32>((value7 + 64u), 0u);
        arg3 = load<U32>(value7, 60);
        goto done48;
    }
    arg4 = load<U32>(value7, 80);
    value11 = arg4 + (arg5 * 12u);
    arg5 = load<U32>((value7 + 64u), 0u);
    arg2 = load<U32>(value7, 60);
    do {
        word0 = load<U32>(arg4, 0);
        word2 = S32(load<S8>(arg4, 11)) < 0;
        value12 = word2 ? word0 : arg4;
        arg3 = arg2 + 1u;
        word0 = arg3;
        if (word0 <= arg5) {
            arg6 = load<U32>(value7, 68);
            goto done51;
        }
        arg6 = arg5 ? (arg5 << 1) : 16u;
        do {
            arg5 = arg6;
            arg6 = arg5 << 1;
        } while (arg3 > arg5);
        value10 = load<U32>(value7, 68);
        arg6 = allocblock((arg5 << 2));
        copydest = copymemory(arg6, value10, (arg2 << 2));
        freeblock(value10);
        store<U32>(value7, 68, copydest);
        store<U32>(value7, 64, arg5);
    done51:;
        store<U32>((arg6 + (arg2 << 2)), 0u, value12);
        store<U32>(value7, 60, arg3);
        arg2 = arg3;
        arg4 = arg4 + 12u;
        word0 = arg4;
    } while (word0 != value11);
done48:;
    arg4 = arg3 + 1u;
    word0 = arg4;
    if (word0 <= arg5) {
        arg6 = load<U32>(value7, 68);
        goto done54;
    }
    arg6 = arg5 ? (arg5 << 1) : 16u;
    do {
        arg2 = arg6;
        arg6 = arg2 << 1;
    } while (arg2 < arg4);
    arg5 = load<U32>(value7, 68);
    arg6 = allocblock((arg2 << 2));
    copydest2 = copymemory(arg6, arg5, (arg3 << 2));
    freeblock(arg5);
    store<U32>(value7, 68, copydest2);
    store<U32>(value7, 64, arg2);
done54:;
    store<U32>((arg6 + (arg3 << 2)), 0u, 0u);
    store<U32>(value7, 60, arg4);
    store<U32>(value8, 76, load<U32>(value7, 68));
branch30:;
    store<U32>(value8, 40, 1063u);
    store<U32>(value8, 36, 1064u);
    value15 = arg1 >> (32ull & 63);
    arg2 = U32(value15);
    word0 = arg2;
    if (word0 >= 4294967280u) goto done24;
    if (arg2 >= 11u) {
        arg3 = (arg2 + 16u) & 4294967280u;
        arg6 = newblock(arg3);
        store<U32>(frame, 88, (arg3 | 2147483648u));
        store<U32>(frame, 80, arg6);
        store<U32>(frame, 84, arg2);
        goto done58;
    }
    store<U8>(frame, 91, value15);
    arg6 = frame + 80u;
    if (arg2) {
    done58:;
        word0 = copymemory(arg6, U32(arg1), arg2);
    }
    store<U8>((arg2 + arg6), 0u, 0u);
    word0 = load<U32>(frame, 80);
    arg2 = load<S8>(frame, 91);
    arg3 = U32(S32(arg2) < 0) ? word0 : (frame + 80u);
    if (!arg3) goto branch60;
    arg2 = load<U32>(frame, 148);
    word0 = browsercall71();
    if (((arg2 & 64u) ? word0 : 0u)) goto done61;
    arg4 = owners1517(1u, 208u);
    word0 = arg4;
    if (!word0) goto done61;
    arg2 = load<U32>(4612204u, 0);
    store<U32>(4612204u, 0, (arg2 + 1u));
    store<U32>(arg4, 0, arg2);
    store<U32>(arg4, 4, load<U32>(frame, 128));
    store<U32>(arg4, 168, load<U32>(value8, 56));
    store<U32>(arg4, 164, load<U32>(frame, 148));
    store<U32>(arg4, 172, load<U32>(value8, 60));
    store<U32>(arg4, 196, load<U32>(value8, 84));
    store<U32>(arg4, 200, load<U32>(value8, 88));
    word0 = recordwriters1518((arg4 + 112u), value8);
    store<U32>(arg4, 152, load<U32>(value8, 40));
    store<U32>(arg4, 148, load<U32>(value8, 36));
    store<U32>(arg4, 156, load<U32>(value8, 44));
    store<U32>(arg4, 160, load<U32>(value8, 48));
    arg2 = strings966(arg3);
    store<U32>(arg4, 8, arg2);
    if (!arg2) {
        browsercall4(load<U32>(arg4, 0));
        store<U32>(arg4, 0, 0u);
        freeblock(load<U32>(arg4, 12));
        freeblock(load<U32>(arg4, 8));
        freeblock(load<U32>(arg4, 176));
        freeblock(load<U32>(arg4, 180));
        freeblock(load<U32>(arg4, 184));
        arg3 = load<U32>(arg4, 188);
        if (arg3) {
            arg6 = load<U32>(arg3, 0);
            if (arg6) {
                arg2 = 0u;
                do {
                    freeblock(arg6);
                    arg3 = load<U32>(arg4, 188);
                    ++arg2;
                    arg6 = load<U32>((arg3 + (arg2 << 2)), 0u);
                } while (arg6);
            }
            freeblock(arg3);
        }
        freeblock(load<U32>(arg4, 192));
        freeblock(arg4);
        goto done61;
    }
    arg2 = load<U32>(value8, 64);
    word0 = arg2;
    if (!word0) goto done66;
    arg2 = strings966(arg2);
    store<U32>(arg4, 176, arg2);
    if (arg2) goto done66;
    browsercall4(load<U32>(arg4, 0));
    arg6 = 0u;
    store<U32>(arg4, 0, 0u);
    freeblock(load<U32>(arg4, 12));
    freeblock(load<U32>(arg4, 8));
    freeblock(load<U32>(arg4, 176));
    freeblock(load<U32>(arg4, 180));
    freeblock(load<U32>(arg4, 184));
    arg3 = load<U32>(arg4, 188);
    if (arg3) {
        arg2 = load<U32>(arg3, 0);
        if (arg2) {
            do {
                freeblock(arg2);
                arg3 = load<U32>(arg4, 188);
                ++arg6;
                arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
            } while (arg2);
        }
        freeblock(arg3);
    }
    freeblock(load<U32>(arg4, 192));
    freeblock(arg4);
    goto done61;
done66:;
    arg2 = load<U32>(value8, 68);
    word0 = arg2;
    if (!word0) goto done70;
    arg2 = strings966(arg2);
    store<U32>(arg4, 180, arg2);
    if (arg2) goto done70;
    browsercall4(load<U32>(arg4, 0));
    arg6 = 0u;
    store<U32>(arg4, 0, 0u);
    freeblock(load<U32>(arg4, 12));
    freeblock(load<U32>(arg4, 8));
    freeblock(load<U32>(arg4, 176));
    freeblock(load<U32>(arg4, 180));
    freeblock(load<U32>(arg4, 184));
    arg3 = load<U32>(arg4, 188);
    if (arg3) {
        arg2 = load<U32>(arg3, 0);
        if (arg2) {
            do {
                freeblock(arg2);
                arg3 = load<U32>(arg4, 188);
                ++arg6;
                arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
            } while (arg2);
        }
        freeblock(arg3);
    }
    freeblock(load<U32>(arg4, 192));
    freeblock(arg4);
    goto done61;
done70:;
    arg2 = load<U32>(value8, 72);
    word0 = arg2;
    if (!word0) goto done74;
    arg2 = strings966(arg2);
    store<U32>(arg4, 184, arg2);
    if (arg2) goto done74;
    browsercall4(load<U32>(arg4, 0));
    arg6 = 0u;
    store<U32>(arg4, 0, 0u);
    freeblock(load<U32>(arg4, 12));
    freeblock(load<U32>(arg4, 8));
    freeblock(load<U32>(arg4, 176));
    freeblock(load<U32>(arg4, 180));
    freeblock(load<U32>(arg4, 184));
    arg3 = load<U32>(arg4, 188);
    if (arg3) {
        arg2 = load<U32>(arg3, 0);
        if (arg2) {
            do {
                freeblock(arg2);
                arg3 = load<U32>(arg4, 188);
                ++arg6;
                arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
            } while (arg2);
        }
        freeblock(arg3);
    }
    freeblock(load<U32>(arg4, 192));
    freeblock(arg4);
    goto done61;
done74:;
    arg2 = load<U32>(value8, 80);
    word0 = arg2;
    if (!word0) goto done78;
    arg2 = strings966(arg2);
    store<U32>(arg4, 192, arg2);
    if (arg2) goto done78;
    browsercall4(load<U32>(arg4, 0));
    arg6 = 0u;
    store<U32>(arg4, 0, 0u);
    freeblock(load<U32>(arg4, 12));
    freeblock(load<U32>(arg4, 8));
    freeblock(load<U32>(arg4, 176));
    freeblock(load<U32>(arg4, 180));
    freeblock(load<U32>(arg4, 184));
    arg3 = load<U32>(arg4, 188);
    if (arg3) {
        arg2 = load<U32>(arg3, 0);
        if (arg2) {
            do {
                freeblock(arg2);
                arg3 = load<U32>(arg4, 188);
                ++arg6;
                arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
            } while (arg2);
        }
        freeblock(arg3);
    }
    freeblock(load<U32>(arg4, 192));
    freeblock(arg4);
    goto done61;
done78:;
    arg6 = load<U32>(value8, 76);
    if (arg6) {
        arg2 = 0u;
        do {
            arg3 = arg2;
            arg2 = arg3 + 1u;
        } while ((load<U32>((arg6 + (arg3 << 2)), 0u)));
        arg5 = owners1517(1u, ((arg3 << 2) + 4u));
        word0 = arg5;
        if (!word0) {
            browsercall4(load<U32>(arg4, 0));
            arg6 = 0u;
            store<U32>(arg4, 0, 0u);
            freeblock(load<U32>(arg4, 12));
            freeblock(load<U32>(arg4, 8));
            freeblock(load<U32>(arg4, 176));
            freeblock(load<U32>(arg4, 180));
            freeblock(load<U32>(arg4, 184));
            arg3 = load<U32>(arg4, 188);
            if (arg3) {
                arg2 = load<U32>(arg3, 0);
                if (arg2) {
                    do {
                        freeblock(arg2);
                        arg3 = load<U32>(arg4, 188);
                        ++arg6;
                        arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
                    } while (arg2);
                }
                freeblock(arg3);
            }
            freeblock(load<U32>(arg4, 192));
            freeblock(arg4);
            goto done61;
        }
        if (arg3) {
            arg2 = 0u;
            do {
                value7 = arg2 << 2;
                word0 = arg5 + value7;
                word1 = load<U32>((arg6 + value7), 0u);
                value7 = strings966(word1);
                store<U32>(word0, 0, value7);
                if (!value7) {
                    if (arg2) {
                        arg6 = 0u;
                        do {
                            freeblock((load<U32>((arg5 + (arg6 << 2)), 0u)));
                            ++arg6;
                            word0 = arg6;
                        } while (word0 != arg2);
                    }
                    freeblock(arg5);
                    browsercall4(load<U32>(arg4, 0));
                    arg6 = 0u;
                    store<U32>(arg4, 0, 0u);
                    freeblock(load<U32>(arg4, 12));
                    freeblock(load<U32>(arg4, 8));
                    freeblock(load<U32>(arg4, 176));
                    freeblock(load<U32>(arg4, 180));
                    freeblock(load<U32>(arg4, 184));
                    arg3 = load<U32>(arg4, 188);
                    if (arg3) {
                        arg2 = load<U32>(arg3, 0);
                        if (arg2) {
                        repeat95:;
                            freeblock(arg2);
                            arg3 = load<U32>(arg4, 188);
                            ++arg6;
                            arg2 = load<U32>((arg3 + (arg6 << 2)), 0u);
                            if (arg2) goto repeat95;
                        }
                        freeblock(arg3);
                    }
                    freeblock(load<U32>(arg4, 192));
                    freeblock(arg4);
                    goto done61;
                }
                ++arg2;
                word0 = arg2;
            } while (word0 != arg3);
        }
        store<U32>((arg5 + (arg3 << 2)), 0u, 0u);
        store<U32>(arg4, 188, arg5);
    }
    browsercall70(arg4);
done61:;
    word0 = load<U8>(frame, 91);
    goto done60;
branch60:;
    word0 = arg2;
done60:;
    if (S32(S8(word0)) < 0) {
        freeblock(load<U32>(frame, 80));
    }
    arg5 = load<U32>(frame, 72);
    word0 = arg5;
    if (word0 == (frame + 56u)) {
        arg5 = frame + 56u;
        word0 = load<U32>(frame, 56) + 16u;
        goto done98;
    }
    if (arg5) {
        word0 = load<U32>(arg5, 0) + 20u;
    done98:;
        arg2 = word0;
        word0 = arg5;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 48);
    word1 = arg2;
    if (value9 == word1) {
        word0 = load<U32>(frame, 32) + 16u;
        goto done101;
    }
    if (arg2) {
        value9 = arg2;
        word0 = load<U32>(value9, 0) + 20u;
    done101:;
        arg2 = word0;
        word0 = value9;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg5 = load<U32>(frame, 24);
    word0 = arg5;
    if (word0 == (frame + 8u)) {
        arg5 = frame + 8u;
        word0 = load<U32>(frame, 8) + 16u;
        goto done104;
    }
    if (arg5) {
        word0 = load<U32>(arg5, 0) + 20u;
    done104:;
        arg2 = word0;
        word0 = arg5;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 192);
    return;
done24:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1577
void strings1577(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    value2 = textlength(arg2);
    word0 = value2;
    if (word0 < 4u) {
        value3 = arg2;
        value4 = value2;
        value5 = value4;
        word0 = value5;
        goto done2;
    }
    value5 = value2 - 4u;
    word0 = value5;
    if (word0 & 4u) {
        value4 = value2;
        word0 = arg2;
        goto done4;
    }
    value3 = load<U32>(arg2, 0) * 1540483477u;
    value4 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u);
    value2 = value5;
    word0 = arg2 + 4u;
done4:;
    value3 = word0;
    if (value5 < 4u) goto done2;
    value5 = value2;
    do {
        value2 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value3, 0) * 1540483477u;
        value4 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value5 = value5 - 8u;
        word0 = value5;
    } while (word0 > 3u);
done2:;
    switch ((value5 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done9:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done8:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done7:;
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value11 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value11 = (value11 >> (32ull & 63)) ^ value11;
    value13 = (value11 & 127ull) * 72340172838076673ull;
    value3 = U32(value11) >> 7;
    value9 = load<U32>(6377640u, 0);
    value4 = load<U32>(6377636u, 0);
    value5 = load<U32>(6377648u, 0);
repeat12:;
    value8 = value3 & value5;
    value12 = load<U64>((value4 + value8), 0u);
    value11 = value12 ^ value13;
    value11 = ((value11 ^ 18446744073709551615ull) & (value11 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value11)) {
        value3 = textlength(arg2);
        do {
            value10 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + value8) & value5;
            value2 = value9 + (value10 * 24u);
            word1 = textview{value2}.size(value6);
            if (value3 == word1) {
                if (!value3) goto done13;
                word0 = load<U32>(value2, 0);
                if (!(comparebytes((value6 ? word0 : value2), arg2, value3))) goto done13;
            }
            value11 = (value11 - 1ull) & value11;
            wide0 = value11;
        } while (wide0 != 0ull);
    }
    word0 = ((value12 & ((value12 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value7 = value7 + 8u;
        value3 = value7 + value8;
        goto repeat12;
    done13:;
        store<U32>(arg1, 4, value2);
        store<U32>(arg1, 0, (value4 + value10));
        return;
    }
    store<U32>(arg1, 0, (value4 + value5));
}

// 原函式 1621
void strings1621(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0;
    U64 value20 = 0, value21 = 0, value22 = 0, value23 = 0, wide0;
    frame = clientmem::pushframe(32);
    if (S32(arg3) <= 0) goto done4;
    value13 = arg2 + arg3;
    value7 = arg3;
    value5 = arg2;
    do {
        value3 = recordreaders492(value5, 58u, value7);
        word0 = value3;
        if (!word0) goto done4;
        if (!(U32(load<U8>(value3, 0)) != 58u)) goto branch6;
        value5 = value3 + 1u;
        value7 = value13 - value5;
        word0 = value7;
    } while (S32(word0) > 0);
    goto done4;
branch6:;
    if (value3 == value13) goto done4;
    value12 = value3 - arg2;
    word0 = value12;
    if (!(word0 != 4294967295u)) {
    done4:;
        store<U16>(arg1, 0, 0u);
        goto done2;
    }
    value17 = U32(arg3 < value12) ? arg3 : value12;
    recordwriters596((frame + 16u), arg2, (arg2 + value17), (frame + 28u));
    value3 = load<U32>(frame, 20);
    word0 = value3;
    if (word0 == 28u) goto done8;
    if (value3 == 68u) goto done8;
    value15 = load<U32>(frame, 28);
    word0 = value15;
    if ((word0 - 119u) > 4294967177u) goto done7;
    store<U16>(arg1, 0, 0u);
    goto done2;
done8:;
    if (!(!load<U8>(5721212u, 0))) goto branch9;
    value5 = 0u;
    store<U64>(5721192u, 0, 0ull);
    store<U32>(5721188u, 0, 4545296u);
    store<U32>(5721208u, 0, 0u);
    store<U32>(5721200u, 0, 0u);
    value3 = claimsliceslot(5721188u, 2354088010u);
    value6 = value3 * 12u;
    value4 = value6 + load<U32>(5721192u, 0);
    store<U8>(value4, 8, 0u);
    store<U32>(value4, 4, 4u);
    store<U32>(value4, 0, 395079u);
    store<U8>((value3 + load<U32>(5721188u, 0)), 0u, 74u);
    word0 = load<U32>(5721188u, 0);
    value4 = load<U32>(5721200u, 0);
    store<U8>((word0 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, 74u);
    value7 = load<U32>(5721200u, 0);
    value9 = load<U32>(5721188u, 0);
    store<U8>((load<U32>(5721192u, 0) + value6), 8u, 0u);
    value3 = load<U32>(5721192u, 0);
    value4 = 22419290u;
repeat12:;
    value6 = value4 & value7;
    value22 = load<U64>((value9 + value6), 0u);
    value21 = value22 & 9259542123273814144ull;
    value20 = (value21 ^ 9259542123273814144ull) & ((value22 ^ 7595718147998050665ull) - 72340172838076673ull);
    if (!U32(!value20)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value6) & value7;
            value23 = load<U64>((value3 + (value4 * 12u)), 0u);
            if ((value23 & 18446744069414584320ull) == 12884901888ull) {
                if (!comparebytes(U32(value23), 363926u, 3u)) goto done13;
            }
            value20 = (value20 - 1ull) & value20;
            wide0 = value20;
        } while (wide0 != 0ull);
    }
    if (!((value21 & ((value22 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
        value5 = value5 + 8u;
        value4 = value5 + value6;
        goto repeat12;
    done13:;
        if (value4 != 4294967295u) goto done10;
    }
    value4 = claimsliceslot(5721188u, 2869669225u);
    value3 = load<U32>(5721192u, 0) + (value4 * 12u);
    store<U8>(value3, 8, 0u);
    store<U32>(value3, 4, 3u);
    store<U32>(value3, 0, 363926u);
    store<U8>((value4 + load<U32>(5721188u, 0)), 0u, 105u);
    word0 = load<U32>(5721188u, 0);
    value3 = load<U32>(5721200u, 0);
    store<U8>((word0 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, 105u);
    value3 = load<U32>(5721192u, 0);
done10:;
    store<U8>((value3 + (value4 * 12u)), 8u, 0u);
    value9 = 1u;
repeat17:;
    initpetals();
    initpetals();
    value18 = (value9 * 40u) + 5716256u;
    value7 = load<U32>(value18, 0);
    value3 = textlength(value7);
    word0 = value3;
    if (word0 < 4u) {
        value4 = value7;
        value5 = value3;
        value6 = value5;
        word0 = value6;
        goto done18;
    }
    value6 = value3 - 4u;
    word0 = value6;
    if (word0 & 4u) {
        value5 = value3;
        word0 = value7;
        goto done20;
    }
    value5 = load<U32>(value7, 0) * 1540483477u;
    value5 = (((value5 >> 24) ^ value5) * 1540483477u) ^ (value3 * 1540483477u);
    value3 = value6;
    word0 = value7 + 4u;
done20:;
    value4 = word0;
    if (value6 < 4u) goto done18;
    do {
        value6 = load<U32>(value4, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value4, 0) * 1540483477u;
        value5 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value4 = value4 + 8u;
        value3 = value3 - 8u;
        value6 = value3;
        word0 = value6;
    } while (value3 > 3u);
done18:;
    switch ((value6 - 1u)) {
        case 0: goto done24;
        case 1: goto done25;
        case 2: goto done26;
        default: goto done23;
    }
done26:;
    value5 = (U32(load<U8>(value4, 2)) << 16) ^ value5;
done25:;
    value5 = (U32(load<U8>(value4, 1)) << 8) ^ value5;
done24:;
    value5 = (value5 ^ U32(load<U8>(value4, 0))) * 1540483477u;
done23:;
    value3 = ((value5 >> 13) ^ value5) * 1540483477u;
    value20 = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    value20 = (value20 >> (32ull & 63)) ^ value20;
    value21 = (value20 & 127ull) * 72340172838076673ull;
    value6 = U32(value20);
    value4 = value6 >> 7;
    value10 = 0u;
    value11 = load<U32>(5721192u, 0);
    value19 = load<U32>(5721188u, 0);
    value3 = load<U32>(5721200u, 0);
repeat29:;
    value4 = value3 & value4;
    value22 = load<U64>((value19 + value4), 0u);
    value20 = value22 ^ value21;
    value20 = ((value20 ^ 18446744073709551615ull) & (value20 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!value20) goto done31;
    value16 = textlength(value7);
    word0 = value16;
    if (!word0) {
        do {
            value5 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value4) & value3;
            if ((load<U64>((value11 + (value5 * 12u)), 0u)) < 4294967296ull) goto done30;
            value20 = (value20 - 1ull) & value20;
            wide0 = value20;
        } while (!U32(!wide0));
        goto done31;
    }
    do {
        value5 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value4) & value3;
        value23 = load<U64>((value11 + (value5 * 12u)), 0u);
        if ((U32((value23 >> (32ull & 63)))) == value16) {
            if (!comparebytes(U32(value23), value7, value16)) goto done30;
        }
        value20 = (value20 - 1ull) & value20;
        wide0 = value20;
    } while (wide0 != 0ull);
done31:;
    word0 = ((value22 & ((value22 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value10 = value10 + 8u;
        value4 = value10 + value4;
        goto repeat29;
    done30:;
        if (value5 != 4294967295u) goto done27;
    }
    value3 = claimsliceslot(5721188u, value6);
    value5 = load<U32>(5721192u, 0) + (value3 * 12u);
    value4 = load<U32>(value18, 0);
    store<U32>(value5, 0, value4);
    value4 = textlength(value4);
    store<U8>(value5, 8, value9);
    store<U32>(value5, 4, value4);
    value5 = value6 & 127u;
    store<U8>((value3 + load<U32>(5721188u, 0)), 0u, value5);
    word0 = load<U32>(5721188u, 0);
    value4 = load<U32>(5721200u, 0);
    store<U8>((word0 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, value5);
done27:;
    ++value9;
    word0 = value9;
    if (word0 != 119u) goto repeat17;
    store<U8>(5721212u, 0, 1u);
branch9:;
    value20 = U64(arg2) | (U64(value17) << (32ull & 63));
    value9 = U32(value20);
    value6 = U32((value20 >> (32ull & 63)));
    word0 = value6;
    if (word0 < 4u) {
        value7 = value9;
        value5 = value6;
        value4 = value5;
        word0 = value4;
        goto done36;
    }
    value4 = value6 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value3 = value6;
        value5 = value3;
        word0 = value5;
        word0 = value9;
        goto done38;
    }
    value3 = load<U32>(value9, 0) * 1540483477u;
    value5 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value6 * 1540483477u);
    value3 = value4;
    word0 = value9 + 4u;
done38:;
    value7 = word0;
    if (value4 < 4u) goto done36;
    value4 = value3;
    do {
        value3 = load<U32>(value7, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(value7, 0) * 1540483477u;
        value5 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value7 = value7 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done36:;
    switch ((value4 - 1u)) {
        case 0: goto done42;
        case 1: goto done43;
        case 2: goto done44;
        default: goto done41;
    }
done44:;
    value5 = (U32(load<U8>(value7, 2)) << 16) ^ value5;
done43:;
    value5 = (U32(load<U8>(value7, 1)) << 8) ^ value5;
done42:;
    value5 = (value5 ^ U32(load<U8>(value7, 0))) * 1540483477u;
done41:;
    value3 = ((value5 >> 13) ^ value5) * 1540483477u;
    value20 = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    value20 = (value20 >> (32ull & 63)) ^ value20;
    value22 = (value20 & 127ull) * 72340172838076673ull;
    value4 = U32(value20) >> 7;
    value7 = load<U32>(5721192u, 0);
    value10 = load<U32>(5721188u, 0);
    value5 = load<U32>(5721200u, 0);
    if (!value6) {
    repeat47:;
        value6 = value4 & value5;
        value21 = load<U64>((value10 + value6), 0u);
        value20 = value21 ^ value22;
        value20 = ((value20 ^ 18446744073709551615ull) & (value20 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value20)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value6) & value5;
                value3 = value7 + (value4 * 12u);
                word0 = value3;
                if (load<U64>(word0, 0) < 4294967296ull) goto done45;
                value20 = (value20 - 1ull) & value20;
                wide0 = value20;
            } while (!U32(!wide0));
        }
        word0 = ((value21 & ((value21 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done7;
        value14 = value14 + 8u;
        value4 = value14 + value6;
        goto repeat47;
    }
repeat50:;
    value11 = value4 & value5;
    value21 = load<U64>((value10 + value11), 0u);
    value20 = value21 ^ value22;
    value20 = ((value20 ^ 18446744073709551615ull) & (value20 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value20)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value11) & value5;
            value3 = value7 + (value4 * 12u);
            value23 = load<U64>(value3, 0);
            if (value6 == (U32((value23 >> (32ull & 63))))) {
                if (!comparebytes(U32(value23), value9, value6)) goto done45;
            }
            value20 = (value20 - 1ull) & value20;
            wide0 = value20;
        } while (wide0 != 0ull);
    }
    word0 = ((value21 & ((value21 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done7;
    value14 = value14 + 8u;
    value4 = value14 + value11;
    goto repeat50;
done45:;
    if (value4 == value5) goto done7;
    value15 = U32(load<U8>(value3, 8));
done7:;
    if (arg3 > value12) {
        value3 = value12 + 1u;
        arg2 = arg2 + value3;
        recordwriters596((frame + 16u), arg2, value13, (frame + 28u));
        value5 = load<U32>(frame, 20);
        word0 = value5;
        if (word0 == 28u) goto done57;
        if (value5 == 68u) goto done57;
        value7 = load<U32>(frame, 28);
        word0 = value7;
        if (!(word0 < 10u)) {
            store<U16>(arg1, 0, 0u);
            goto done2;
        done57:;
            store<U32>(frame, 8, arg2);
            store<U32>(frame, 12, (arg3 - value3));
            store<U64>(frame, 0, load<U64>(frame, 8));
            buffers1615((frame + 16u), frame);
            if (!load<U8>(frame, 17)) goto done54;
            value7 = U32(load<U8>(frame, 16));
        }
        store<U16>(arg1, 0, ((value15 & 255u) | (value7 << 8)));
        goto done2;
    }
    abortapp();
    __builtin_trap();
done54:;
    store<U16>(arg1, 0, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1654
U32 strings1654(U32 arg1, U32 arg2) {
    return (comparetext(arg1, arg2) >> 31);
}

// 原函式 1718
U32 strings1718(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    value4 = load<U32>(arg2, 0);
    if (!arg4) goto done12;
    value7 = load<U32>(arg4, 0);
    if (!value7) goto done12;
    if (!arg1) {
        value5 = arg3;
        goto done11;
    }
    store<U32>(arg4, 0, 0u);
    value5 = arg3;
    goto done10;
done12:;
    word0 = load<U32>(6568924u, 0);
    if (!load<U32>(word0, 0)) {
        if (!arg1) goto done14;
        if (!arg3) goto done2;
        arg4 = arg3;
        do {
            value5 = load<S8>(value4, 0);
            if (!value5) goto branch17;
            store<U32>(arg1, 0, (value5 & 57343u));
            arg1 = arg1 + 4u;
            ++value4;
            --arg4;
        } while (arg4);
        goto done2;
    branch17:;
        store<U32>(arg1, 0, 0u);
        store<U32>(arg2, 0, 0u);
        return (arg3 - arg4);
    }
    if (!arg1) {
        value5 = arg3;
        arg4 = 0u;
        goto done8;
    }
    value5 = arg3;
    word0 = 0u;
    goto done9;
done14:;
    return textlength(value4);
done11:;
    arg4 = 1u;
    goto done8;
done10:;
    word0 = 1u;
done9:;
    arg4 = word0;
repeat19:;
    if (!arg4) {
        if (!value5) goto done2;
        do {
            value6 = load<U8>(value4, 0);
            value7 = value6 - 1u;
            if (value7 > 126u) {
                arg4 = value6;
                goto done24;
            }
            if ((value4 & 3u)) goto done23;
            if (value5 < 5u) goto done23;
            do {
                arg4 = load<U32>(value4, 0);
                word0 = arg4;
                if ((((word0 - 16843009u) | arg4) & 2155905152u)) goto done26;
                store<U32>(arg1, 0, (arg4 & 255u));
                store<U32>(arg1, 4, U32(load<U8>(value4, 1)));
                store<U32>(arg1, 8, U32(load<U8>(value4, 2)));
                store<U32>(arg1, 12, U32(load<U8>(value4, 3)));
                arg1 = arg1 + 16u;
                value4 = value4 + 4u;
                value5 = value5 - 4u;
                word0 = value5;
            } while (word0 > 4u);
            arg4 = U32(load<U8>(value4, 0));
        done26:;
            value6 = arg4 & 255u;
            value7 = value6 - 1u;
        done24:;
            if (value7 > 126u) goto done22;
        done23:;
            store<U32>(arg1, 0, value6);
            arg1 = arg1 + 4u;
            ++value4;
            --value5;
        } while (value5);
        goto done2;
    done22:;
        value6 = value6 - 194u;
        if (value6 > 50u) goto done6;
        ++value4;
        value7 = load<U32>(((value6 << 2) + 4601728u), 0u);
        arg4 = 1u;
        goto repeat19;
    }
    arg4 = load<U8>(value4, 0);
    value6 = arg4 >> 3;
    if (((value6 - 16u) | (value6 + U32(S32(value7) >> (26 & 31)))) > 7u) goto done7;
    value6 = value4 + 1u;
    word0 = value6;
    arg4 = (arg4 - 128u) | (value7 << 6);
    word1 = arg4;
    if (S32(word1) >= 0) goto done30;
    value6 = U32(load<U8>(value6, 0)) - 128u;
    if (value6 > 63u) goto done29;
    value8 = value4 + 2u;
    word0 = value8;
    arg4 = value6 | (arg4 << 6);
    word1 = arg4;
    if (S32(word1) >= 0) goto done30;
    value6 = U32(load<U8>(value8, 0)) - 128u;
    if (value6 > 63u) goto done29;
    arg4 = value6 | (arg4 << 6);
    word0 = value4 + 3u;
done30:;
    value4 = word0;
    store<U32>(arg1, 0, arg4);
    --value5;
    arg1 = arg1 + 4u;
    goto done28;
done29:;
    store<U32>(6568180u, 0, 25u);
    --value4;
    goto done4;
done28:;
    arg4 = 0u;
    goto repeat19;
done8:;
repeat31:;
    if (!arg4) {
        arg4 = U32(load<U8>(value4, 0));
        if ((value4 & 3u)) goto done36;
        if ((arg4 - 1u) > 126u) goto done36;
        arg4 = load<U32>(value4, 0);
        word0 = arg4;
        if (((word0 - 16843009u) | arg4) & 2155905152u) {
        done36:;
            value6 = value4;
            goto done34;
        }
        do {
            value5 = value5 - 4u;
            arg4 = load<U32>(value4, 4);
            value6 = value4 + 4u;
            value4 = value6;
            word0 = value4;
        } while (!((arg4 | (arg4 - 16843009u)) & 2155905152u));
    done34:;
        value4 = arg4 & 255u;
        word0 = value4;
        if ((word0 - 1u) <= 126u) {
            value4 = value6 + 1u;
            word0 = value5 - 1u;
            goto done32;
        }
        value7 = value4 - 194u;
        if (value7 > 50u) {
            value4 = value6;
            goto done6;
        }
        value4 = value6 + 1u;
        value7 = load<U32>(((value7 << 2) + 4601728u), 0u);
        arg4 = 1u;
        goto repeat31;
    }
    arg4 = U32(load<U8>(value4, 0)) >> 3;
    word0 = arg4;
    if (((word0 - 16u) | (U32(S32(value7) >> (26 & 31)) + arg4)) > 7u) goto done7;
    arg4 = value4 + 1u;
    word0 = arg4;
    if (!(value7 & 33554432u)) goto done40;
    if ((U32(load<U8>(arg4, 0)) & 192u) != 128u) {
        --value4;
        goto done5;
    }
    arg4 = value4 + 2u;
    word0 = arg4;
    if (!(value7 & 524288u)) goto done40;
    if ((U32(load<U8>(arg4, 0)) & 192u) != 128u) {
        --value4;
        goto done5;
    }
    word0 = value4 + 3u;
done40:;
    value4 = word0;
    word0 = value5 - 1u;
done32:;
    value5 = word0;
    arg4 = 0u;
    goto repeat31;
done7:;
    --value4;
    if (value7) goto done5;
    arg4 = U32(load<U8>(value4, 0));
done6:;
    if ((arg4 & 255u)) goto done5;
    if (arg1) {
        store<U32>(arg1, 0, 0u);
        store<U32>(arg2, 0, 0u);
    }
    return (arg3 - value5);
done5:;
    store<U32>(6568180u, 0, 25u);
    if (arg1) {
    done4:;
        store<U32>(arg2, 0, value4);
    }
    return 4294967295u;
done2:;
    store<U32>(arg2, 0, value4);
    return arg3;
}

// 原函式 1720
U32 strings1720(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    if (load<U8>(arg2, 0)) goto done2;
    arg2 = readenv(416176u);
    if (arg2) {
        if (load<U8>(arg2, 0)) goto done2;
    }
    arg2 = readenv(((arg1 * 12u) + 4598544u));
    if (arg2) {
        if (load<U8>(arg2, 0)) goto done2;
    }
    arg2 = readenv(416369u);
    if (arg2) {
        if (load<U8>(arg2, 0)) goto done2;
    }
    arg2 = 418879u;
done2:;
    do {
        value4 = load<U8>((arg2 + value2), 0u);
        if (!value4) goto done8;
        if (value4 == 47u) goto done8;
        value4 = 23u;
        ++value2;
        word0 = value2;
    } while (word0 != 23u);
    goto done6;
done8:;
    value4 = value2;
done6:;
    value3 = 418879u;
    value2 = load<U8>(arg2, 0);
    word0 = value2;
    if (word0 == 46u) goto done13;
    if (load<U8>((arg2 + value4), 0u)) goto done13;
    value3 = arg2;
    if (!(value2 != 67u)) {
    done13:;
        if (!load<U8>(value3, 1)) goto done11;
    }
    if (!comparetext(value3, 418879u)) goto done11;
    if (!(comparetext(value3, 414019u))) {
    done11:;
        if (!arg1) {
            value2 = 4598616u;
            if (U32(load<U8>(value3, 1)) == 46u) goto done9;
        }
        return 0u;
    }
    value2 = load<U32>(6579616u, 0);
    if (value2) {
        do {
            if (!(comparetext(value3, (value2 + 8u)))) goto done9;
            value2 = load<U32>(value2, 32);
        } while (value2);
    }
    value2 = allocblock(36u);
    if (value2) {
        store<U32>(value2, 4, 20u);
        store<U32>(value2, 0, 4598512u);
        arg2 = value2 + 8u;
        word0 = copymemory(arg2, value3, value4);
        store<U8>((arg2 + value4), 0u, 0u);
        store<U32>(value2, 32, load<U32>(6579616u, 0));
        store<U32>(6579616u, 0, value2);
    }
    value2 = (arg1 | value2) ? value2 : 4598616u;
done9:;
    return value2;
}

// 原函式 1753
U32 strings1753(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    value3 = arg2 & 255u;
    if (value3) {
        if (arg1 & 3u) {
            do {
                value2 = load<U8>(arg1, 0);
                if (!value2) goto done2;
                if (value2 == (arg2 & 255u)) goto done2;
                ++arg1;
                word0 = arg1;
            } while ((word0 & 3u));
        }
        value2 = load<U32>(arg1, 0);
        if ((((value2 ^ 4294967295u) & (value2 - 16843009u)) & 2155905152u)) goto done6;
        value3 = value3 * 16843009u;
        do {
            value2 = value2 ^ value3;
            if ((((value2 ^ 4294967295u) & (value2 - 16843009u)) & 2155905152u)) goto done6;
            value2 = load<U32>(arg1, 4);
            arg1 = arg1 + 4u;
        } while (!(((value2 - 16843009u) & (value2 ^ 4294967295u)) & 2155905152u));
    done6:;
        do {
            value2 = arg1;
            value3 = load<U8>(value2, 0);
            if (!value3) goto branch9;
            arg1 = value2 + 1u;
        } while (value3 != (arg2 & 255u));
    branch9:;
        return value2;
    }
    return (textlength(arg1) + arg1);
done2:;
    return arg1;
}

// 原函式 1764
U32 strings1764(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, frame = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(112);
    arg1 = load<U32>(arg2, 1300);
    if (S32(arg1) < 0) goto done3;
    value3 = load<U32>(6567940u, 0);
    word0 = value3;
    if (!word0) goto done3;
    do {
        if (load<U32>(value3, 0) == arg1) goto done2;
        value3 = load<U32>(value3, 1320);
    } while (value3);
done3:;
    word1 = clientstate::allocatehook::get();
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)(1328u);
    if (!arg1) goto done2;
    value3 = 0u;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value7 = fillmemory(arg1, 0u, 1328u);
    store<U32>(value7, 0, load<U32>(arg2, 1300));
    value4 = arg2 + 1304u;
repeat5:;
    arg1 = value3 * 12u;
    if (!(load<U32>((arg1 + 4576768u), 0u))) {
        arg3 = value3;
        goto done6;
    }
    arg3 = value3 + 1u;
    word0 = arg3;
    if (!(load<U32>(((word0 * 12u) + 4576768u), 0u))) goto done6;
    if (!(load<U32>((arg1 + 4576792u), 0u))) {
        arg3 = 367u;
        goto done6;
    }
    arg3 = value3 + 3u;
    word0 = arg3;
    if (!(load<U32>(((word0 * 12u) + 4576768u), 0u))) goto done6;
    arg3 = value3 + 4u;
    word0 = arg3;
    if (!(load<U32>(((word0 * 12u) + 4576768u), 0u))) goto done6;
    value3 = value3 + 5u;
    goto repeat5;
done6:;
    value3 = load<U32>(((arg3 * 12u) + 4576776u), 0u);
    word0 = value3;
    if (!word0) {
        do {
            arg1 = value4;
            value4 = arg1 + 1u;
            arg3 = load<U8>(arg1, 0);
            word0 = arg3;
        } while (word0 == 32u);
        if (!arg3) goto done14;
        word0 = 0u;
        value3 = textlength(arg1) + 1u;
        word2 = clientstate::allocatehook::get();
        arg3 = reinterpret_cast<U32(*)(U32)>(word2)((value3 ? value3 : 1u));
        word1 = arg3;
        if (!word1) goto done13;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word0 = copymemory(arg3, arg1, value3);
        goto done13;
    }
    arg3 = textlength(value3) + 1u;
    word1 = clientstate::allocatehook::get();
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)((arg3 ? arg3 : 1u));
    if (!arg1) {
        store<U32>(value7, 4, 0u);
        word0 = value7;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done2;
    done14:;
        word0 = 0u;
        word2 = clientstate::allocatehook::get();
        arg1 = reinterpret_cast<U32(*)(U32)>(word2)(11u);
        if (!arg1) goto done13;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U32>(arg1, 7, load<U32>(379842u, 0));
        store<U64>(arg1, 0, load<U64>(379835u, 0));
        word0 = arg1;
    done13:;
        arg1 = word0;
        arg3 = textlength(word0);
        do {
            value6 = arg3;
            if (!value6) {
                value6 = 0u;
                store<U8>(arg1, 0, 0u);
                arg3 = 4294967295u;
                value3 = 0u;
                goto done11;
            }
            arg3 = value6 - 1u;
            word1 = arg3;
        } while (U32(load<U8>((arg1 + word1), 0u)) == 32u);
        value3 = 0u;
        store<U8>((arg1 + value6), 0u, 0u);
        if (arg3) goto done11;
        value6 = 1u;
        goto done10;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    word0 = copymemory(arg1, value3, arg3);
    goto done9;
done11:;
    do {
        value4 = value3 + 1u;
        value9 = arg1 + value3;
        if (U32(load<U8>(value9, 0)) != 32u) {
            value3 = value4;
            goto done20;
        }
        value5 = arg1 + value4;
        word0 = value5;
        if (U32(load<U8>(word0, 0)) != 32u) {
            value3 = value4;
            goto done20;
        }
        word0 = buffers447(value9, value5, (value6 - value3));
        value6 = arg3;
    done20:;
        arg3 = value6 - 1u;
        word1 = arg3;
    } while (value3 < word1);
done10:;
    value3 = 19u;
    word0 = 0u;
    if (!recordreaders619(arg1, 427473u, 19u)) goto done24;
    value3 = 29u;
    word0 = 1u;
    if (!recordreaders619(arg1, 372926u, 29u)) goto done24;
    value3 = 13u;
    word0 = 2u;
    if (!recordreaders619(arg1, 423771u, 13u)) goto done24;
    value3 = 12u;
    word0 = 3u;
    if (!recordreaders619(arg1, 417047u, 12u)) goto done24;
    value3 = 8u;
    if (recordreaders619(arg1, 427464u, 8u)) goto done23;
    word0 = 4u;
done24:;
    arg3 = word0;
    arg3 = load<U32>(((arg3 << 3) + 4561524u), 0u);
    value4 = textlength(arg3);
    word0 = value4;
    if (word0 > value3) goto done23;
    arg3 = copymemory(arg1, arg3, value4);
    word0 = arg3;
    word1 = arg3 + value3;
    arg3 = value6 - value3;
    word0 = buffers447((word0 + value4), word1, (arg3 + 1u));
    value6 = arg3 + value4;
done23:;
    value8 = value6 - 1u;
    word0 = value8;
    if (word0 < 2u) goto done9;
    value10 = U32(load<U8>(arg1, 0));
    value11 = 1u;
    do {
        if (!value10) goto done26;
        value3 = arg1 + value11;
        value5 = 0u;
        arg3 = value10;
        value4 = arg1;
        do {
            value9 = load<U8>(value3, 0);
            if (!value9) goto done29;
            arg3 = arg3 & 255u;
            word0 = U32(U32((arg3 - 65u) < 26u) ? (arg3 | 32u) : arg3) != U32(U32((value9 - 65u) < 26u) ? (value9 | 32u) : value9);
            if (word0) goto done29;
            ++value5;
            ++value3;
            arg3 = U32(load<U8>(value4, 1));
            ++value4;
        } while (arg3);
        goto done27;
    done29:;
        if (!value5) goto done26;
    done27:;
        arg3 = arg1 + value5;
        word0 = arg3;
        if (U32(load<U8>((word0 - 1u), 0u)) == 32u) {
            word0 = buffers447(arg1, arg3, ((value6 - value5) + 1u));
            goto done9;
        }
        if (U32(load<U8>(arg3, 0)) != 32u) goto done26;
        word0 = buffers447(arg1, (arg3 + 1u), (value6 - value5));
        goto done9;
    done26:;
        ++value11;
        word0 = value11;
    } while (word0 != value8);
done9:;
    store<U32>(value7, 4, arg1);
    arg3 = arg2 + 1368u;
    value3 = textlength(arg3) + 1u;
    word1 = clientstate::allocatehook::get();
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)((value3 ? value3 : 1u));
    if (!arg1) {
        store<U32>(value7, 8, 0u);
        arg1 = load<U32>(value7, 4);
        if (arg1) {
            word0 = arg1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = value7;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(value7, 8, copymemory(arg1, arg3, value3));
    value11 = load<U32>(arg2, 8);
    store<U32>(value7, 24, value11);
    value8 = load<U32>(arg2, 12);
    store<U32>(value7, 20, value8);
    arg1 = load<U32>(6567932u, 0);
    store<U32>(6567932u, 0, (arg1 + 1u));
    store<U32>(value7, 12, arg1);
    store<F64>(value7, 32, load<F64>(arg2, 0));
    if (S32(value11) <= 0) goto done33;
    value5 = 0u;
    value3 = 0u;
    if ((value11 - 1u) >= 3u) {
        value4 = value11 & 4294967292u;
        value10 = value7 + 40u;
        do {
            value9 = value3 << 3;
            value6 = arg2 + 16u;
            store<F64>((value10 + value9), 0u, (load<F64>((value6 + value9), 0u)));
            arg3 = value9 | 8u;
            store<F64>((value10 + arg3), 0u, (load<F64>((arg3 + value6), 0u)));
            arg3 = value9 | 16u;
            store<F64>((value10 + arg3), 0u, (load<F64>((arg3 + value6), 0u)));
            arg3 = value9 | 24u;
            store<F64>((value10 + arg3), 0u, (load<F64>((arg3 + value6), 0u)));
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value4);
    }
    value4 = value11 & 3u;
    word0 = value4;
    if (!word0) goto done33;
    do {
        arg3 = value3 << 3;
        store<F64>((value7 + arg3), 40u, (load<F64>((arg2 + arg3), 16u)));
        ++value3;
        ++value5;
        word0 = value5;
    } while (word0 != value4);
done33:;
    if (S32(value8) <= 0) goto done37;
    value3 = 0u;
    if (value8 != 1u) {
        value5 = value8 & 1u;
        value6 = value8 & 4294967294u;
        value11 = value7 + 552u;
        value8 = arg2 + 528u;
        value10 = value7 + 1064u;
        value9 = arg2 + 1040u;
        do {
            arg3 = value3 << 3;
            store<F64>((value11 + arg3), 0u, (load<F64>((arg3 + value8), 0u)));
            arg3 = value3 << 2;
            store<U32>((value10 + arg3), 0u, (load<U32>((arg3 + value9), 0u)));
            value4 = value3 | 1u;
            arg3 = value4 << 3;
            store<F64>((value11 + arg3), 0u, (load<F64>((arg3 + value8), 0u)));
            arg3 = value4 << 2;
            store<U32>((value10 + arg3), 0u, (load<U32>((arg3 + value9), 0u)));
            value3 = value3 + 2u;
            word0 = value3;
        } while (word0 != value6);
        if (!value5) goto done37;
    }
    arg3 = value3 << 3;
    store<F64>((value7 + arg3), 552u, (load<F64>((arg2 + arg3), 528u)));
    arg3 = value3 << 2;
    store<U32>(((value7 + arg3) + 1064u), 0u, (load<U32>(((arg2 + arg3) + 1040u), 0u)));
done37:;
    arg2 = load<U32>(6567936u, 0);
    word0 = arg2;
    if (!word0) {
        store<U32>(6567936u, 0, value7);
        word0 = 6567940u;
        goto done40;
    }
    store<U32>(arg2, 1320, value7);
    word0 = 6567936u;
done40:;
    store<U32>(word0, 0, value7);
    value5 = 0u;
    value10 = load<U32>(6567928u, 0);
    value6 = value10 + 1u;
    store<U32>(6567928u, 0, value6);
    if (S32(value10) < 0) goto done2;
    value8 = 0u;
repeat42:;
    if (S32(value6) <= S32(value8)) {
        store<U32>(frame, 48, value6);
        sdlerror(396776u, (frame + 48u));
        value6 = load<U32>(6567928u, 0);
        word0 = 4294967295u;
        goto done43;
    }
    value3 = load<U32>(6567940u, 0);
    if (!value8) goto done45;
    value9 = value8 - 1u;
    arg2 = value8 & 7u;
    word0 = arg2;
    if (!word0) {
        arg3 = value8;
        goto done46;
    }
    arg3 = value8 - (value5 & 7u);
    value4 = 0u;
    do {
        value3 = load<U32>(value3, 1320);
        ++value4;
        word0 = value4;
    } while (word0 != arg2);
done46:;
    if (value9 < 7u) goto done45;
    do {
        arg2 = arg3 - 9u;
        word0 = load<U32>(value3, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        word0 = load<U32>(word0, 1320);
        value3 = load<U32>(word0, 1320);
        arg3 = arg3 - 8u;
    } while (arg2 < 4294967294u);
done45:;
    word0 = load<U32>(value3, 12);
done43:;
    if (word0 != arg1) {
        ++value5;
        arg2 = U32(value8 == value10);
        ++value8;
        if (arg2) goto done2;
        goto repeat42;
    }
    if (S32(value6) <= S32(value8)) {
        store<U32>(frame, 32, value6);
        sdlerror(396776u, (frame + 32u));
    }
    if (!strings1349(value8)) goto done52;
    value4 = load<U32>(6564632u, 0);
    word0 = value4;
    if (S32(word0) <= 0) {
        value3 = 0u;
        goto done53;
    }
    value3 = 0u;
    arg2 = load<U32>(6564628u, 0);
    do {
        if ((load<U32>((arg2 + (value3 << 2)), 0u)) == 4294967295u) goto done55;
        ++value3;
        word0 = value3;
    } while (word0 != value4);
    value3 = value4;
done55:;
    if (S32(value3) < 0) goto done52;
done53:;
repeat57:;
    arg2 = load<U32>(6564628u, 0);
    value10 = 4294967295u;
    if (S32(value3) < 0) goto done58;
    if (S32(value3) >= S32(value4)) goto done58;
    value10 = load<U32>((arg2 + (value3 << 2)), 0u);
done58:;
    if (S32(value3) >= S32(value4)) {
        value4 = value3 + 1u;
        arg3 = value4 << 2;
        word2 = clientstate::reallochook::get();
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, ((arg2 | arg3) ? arg3 : 1u));
        if (arg2) goto done62;
        if (!value5) goto done62;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done60;
    done62:;
        if (value5) goto done60;
        sdlerror(363739u, 0u);
        goto done52;
    }
    value5 = arg2;
    word0 = value5;
    if ((load<U32>((word0 + (value3 << 2)), 0u)) == arg1) goto done52;
    goto done59;
done60:;
    store<U32>(6564628u, 0, value5);
    arg2 = load<U32>(6564632u, 0);
    word0 = fillmemory((value5 + (arg2 << 2)), 255u, (((value3 - arg2) << 2) + 4u));
    store<U32>(6564632u, 0, value4);
done59:;
    arg3 = 0u;
    if (S32(value4) <= 0) goto done64;
    do {
        if ((load<U32>((value5 + (arg3 << 2)), 0u)) == arg1) goto done64;
        ++arg3;
        word0 = arg3;
    } while (word0 != value4);
    goto done63;
done64:;
    arg2 = U32(arg3 == value4) ? 4294967295u : arg3;
    word0 = arg2;
    if (S32(word0) < 0) goto done63;
    store<U32>((value5 + (arg2 << 2)), 0u, 4294967295u);
done63:;
    arg2 = 0u;
    if (S32(value3) >= 0) {
        store<U32>((value5 + (value3 << 2)), 0u, arg1);
    }
    value9 = load<U32>(6567928u, 0);
    if (S32(value9) <= 0) {
        value6 = 0u;
        goto done68;
    }
    value6 = value9;
    value5 = 0u;
    do {
        if (S32(value5) >= S32(value6)) {
            store<U32>(frame, 16, value6);
            sdlerror(396776u, (frame + 16u));
            value6 = load<U32>(6567928u, 0);
            word0 = 4294967295u;
            goto done72;
        }
        value3 = load<U32>(6567940u, 0);
        if (!value5) goto done74;
        value7 = value5 - 1u;
        value11 = value5 & 7u;
        word0 = value11;
        if (!word0) {
            arg3 = value5;
            goto done75;
        }
        arg3 = value5 - (arg2 & 7u);
        value4 = 0u;
        do {
            value3 = load<U32>(value3, 1320);
            ++value4;
            word0 = value4;
        } while (word0 != value11);
    done75:;
        if (value7 < 7u) goto done74;
        do {
            value4 = arg3 - 9u;
            word0 = load<U32>(value3, 1320);
            word0 = load<U32>(word0, 1320);
            word0 = load<U32>(word0, 1320);
            word0 = load<U32>(word0, 1320);
            word0 = load<U32>(word0, 1320);
            word0 = load<U32>(word0, 1320);
            word0 = load<U32>(word0, 1320);
            value3 = load<U32>(word0, 1320);
            arg3 = arg3 - 8u;
        } while (value4 < 4294967294u);
    done74:;
        word0 = load<U32>(value3, 12);
    done72:;
        if (word0 == arg1) goto done70;
        ++arg2;
        ++value5;
        word0 = value5;
    } while (word0 != value9);
    value6 = 0u;
    goto done68;
done70:;
    if (!(S32(value5) < S32(value6))) {
    done68:;
        store<U32>(frame, 0, value6);
        sdlerror(396776u, frame);
    }
    value3 = 0u;
    if (S32(value10) < 0) goto done52;
    arg1 = value10;
    value4 = load<U32>(6564632u, 0);
    word0 = value4;
    if (S32(word0) <= 0) goto repeat57;
    arg2 = load<U32>(6564628u, 0);
    do {
        if ((load<U32>((arg2 + (value3 << 2)), 0u)) == 4294967295u) goto repeat57;
        ++value3;
        word0 = value3;
    } while (word0 != value4);
    value3 = value4;
    goto repeat57;
done52:;
    store<U32>(frame, 56, 1541u);
    arg1 = load<U32>(6563528u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 32u)) goto done2;
    }
    store<U32>(frame, 64, value8);
    word0 = pushevent((frame + 56u));
done2:;
    clientmem::popframe(frame, 112);
    return 1u;
}

// 原函式 1788
U32 strings1788(U64 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    value2 = load<U32>(6568136u, 0);
    value4 = load<U32>(6568132u, 0);
    if (S32(value4) > 0) {
        do {
            word0 = load<U32>((value2 + (value3 << 2)), 0u);
            if (load<U64>(word0, 0) == arg1) goto done3;
            ++value3;
            word0 = value3;
        } while (word0 != value4);
    }
    value3 = (value4 << 2) + 4u;
    word2 = clientstate::reallochook::get();
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, ((value2 | value3) ? value3 : 1u));
    if (value2) goto done7;
    if (!value3) goto done7;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done6;
done7:;
    if (value3) goto done6;
    sdlerror(363739u, 0u);
    return 4294967295u;
done6:;
    store<U32>(6568136u, 0, value3);
    value3 = load<U32>(6568132u, 0);
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(32u);
    if (!value2) {
        store<U32>((load<U32>(6568136u, 0) + (value3 << 2)), 0u, 0u);
        sdlerror(363739u, 0u);
        return 4294967295u;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value4 = value3 << 2;
    store<U32>((value4 + load<U32>(6568136u, 0)), 0u, value2);
    store<U32>(6568132u, 0, (load<U32>(6568132u, 0) + 1u));
    store<U64>(value2, 8, 0ull);
    store<U64>(value2, 0, arg1);
    store<U64>(value2, 16, 0ull);
    value5 = arg2 ? arg2 : 4601969u;
    arg2 = textlength(value5) + 1u;
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)((arg2 ? arg2 : 1u));
    if (value2) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word0 = copymemory(value2, value5, arg2);
    }
    word0 = load<U32>(6568136u, 0) + value4;
    store<U32>(load<U32>(word0, 0), 24u, value2);
    value2 = load<U32>(6564612u, 0);
    arg2 = (load<U32>(6564608u, 0) * 8232u) + 8232u;
    word2 = clientstate::reallochook::get();
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, ((arg2 | value2) ? arg2 : 1u));
    if (value2) goto done10;
    if (!arg2) goto done10;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done2;
done10:;
    if (arg2) goto done2;
    sdlerror(363739u, 0u);
done3:;
    return value3;
done2:;
    store<U32>(6564612u, 0, arg2);
    value2 = load<U32>(6564608u, 0);
    arg2 = arg2 + (value2 * 8232u);
    word0 = fillmemory((arg2 + 8u), 0u, 8224u);
    store<U64>(arg2, 0, arg1);
    store<U32>(6564608u, 0, (value2 + 1u));
    return value3;
}

// 原函式 1796
void strings1796(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    value5 = load<U8>(arg2, 0);
    value3 = value5;
    word0 = value3;
    switch ((value5 - 43u)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done3;
        default: goto done2;
    }
done3:;
    value3 = U32(load<U8>(arg2, 1));
    value6 = value5;
    ++arg2;
done2:;
    value8 = value3;
    value4 = arg2;
    switch (((value3 & 255u) - 43u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done5;
        default: goto done4;
    }
done5:;
    value4 = arg2 + 1u;
    value8 = U32(load<U8>(arg2, 1));
done4:;
    value5 = 4294967295u;
    word0 = 4294967295u;
    if (!(value8 & 255u)) goto done6;
    word0 = 0u;
    if (!recordreaders522(value4, 364948u)) goto done6;
    word0 = 1u;
    if (!recordreaders522(value4, 363657u)) goto done6;
    word0 = 2u;
    if (!recordreaders522(value4, 364941u)) goto done6;
    word0 = 3u;
    if (!recordreaders522(value4, 363650u)) goto done6;
    word0 = 4u;
    if (!recordreaders522(value4, 380022u)) goto done6;
    word2 = recordreaders522(value4, 380009u);
    word0 = word2 ? 4294967295u : 5u;
done6:;
    value9 = word0;
    if (!(value3 & 255u)) goto done7;
    value3 = 0u;
    do {
        word1 = load<U32>(((value3 << 2) + 4561424u), 0u);
        if (!recordreaders522(arg2, word1)) {
            value5 = value3;
            goto done7;
        }
        ++value3;
        word0 = value3;
    } while (word0 != 21u);
done7:;
    if (!(value9 != 4294967295u)) goto branch13;
    value8 = 32767u;
    value5 = 0u;
    value11 = 2u;
    if ((value9 & 4294967294u) == 4u) goto done11;
    switch ((value6 - 43u)) {
        case 0: goto done11;
        case 1: goto done14;
        case 2: goto done12;
        default: goto done14;
    }
done14:;
    value5 = 4294934528u;
    goto done11;
branch13:;
    if (value5 != 4294967295u) {
        value11 = 1u;
        value9 = value5;
        goto done11;
    }
    store<U32>(frame, 0, arg2);
    sdlerror(377630u, frame);
    goto done10;
done12:;
    value8 = 4294934528u;
done11:;
    value4 = 0u;
    value3 = load<U8>(arg3, 0);
    arg2 = value3;
    word0 = arg2;
    switch ((value3 - 43u)) {
        case 0: goto done17;
        case 1: goto done16;
        case 2: goto done17;
        default: goto done16;
    }
done17:;
    arg2 = U32(load<U8>(arg3, 1));
    value4 = value3;
    ++arg3;
done16:;
    value3 = textlength(arg3);
    switch (((arg2 & 255u) - 97u)) {
        case 0: goto done23;
        case 1: goto done22;
        case 2: goto done19;
        case 3: goto done19;
        case 4: goto done19;
        case 5: goto done19;
        case 6: goto done19;
        case 7: goto done21;
        default: goto done19;
    }
done23:;
    if ((U32(load<U8>(arg3, 1)) - 58u) < 4294967286u) goto done19;
    value10 = U32(load<U8>(((arg3 + value3) - 1u), 0u));
    arg2 = 0u;
    value3 = 32767u;
    value6 = recordreaders695((arg3 + 1u));
    switch ((value4 - 43u)) {
        case 0: goto done24;
        case 1: goto done25;
        case 2: goto done26;
        default: goto done25;
    }
done26:;
    value3 = 4294934528u;
    goto done24;
done25:;
    arg2 = 4294934528u;
done24:;
    value4 = value10 == 126u;
    arg3 = value4 ? value3 : arg2;
    value4 = value4 ? arg2 : value3;
    word0 = 2u;
    goto done20;
done22:;
    if ((U32(load<U8>(arg3, 1)) - 58u) < 4294967286u) goto done19;
    value6 = recordreaders695((arg3 + 1u));
    word0 = 1u;
    goto done20;
done21:;
    if ((U32(load<U8>(arg3, 1)) - 58u) < 4294967286u) goto done19;
    if (U32(load<U8>(arg3, 2)) != 46u) goto done19;
    if ((U32(load<U8>(arg3, 3)) - 58u) < 4294967286u) goto done19;
    value6 = recordreaders695((arg3 + 1u));
    arg3 = recordreaders695((arg3 + 3u));
    word0 = 3u;
done20:;
    value10 = word0;
    arg2 = load<U32>(arg1, 12) + 1u;
    store<U32>(arg1, 12, arg2);
    value3 = load<U32>(arg1, 16);
    arg2 = arg2 << 5;
    word2 = clientstate::reallochook::get();
    arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, ((arg2 | value3) ? arg2 : 1u));
    if (value3) goto done27;
    if (!arg2) goto done27;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(arg1, 16, arg2);
    goto done18;
done27:;
    store<U32>(arg1, 16, arg2);
    if (arg2) goto done18;
    store<U32>(arg1, 12, 0u);
    sdlerror(363739u, 0u);
    goto done10;
done19:;
    store<U32>(frame, 16, arg3);
    sdlerror(377806u, (frame + 16u));
    goto done10;
done18:;
    arg1 = ((load<U32>(arg1, 12) << 5) + arg2) - 32u;
    store<U32>(arg1, 28, value8);
    store<U32>(arg1, 24, value5);
    store<U32>(arg1, 20, value9);
    store<U32>(arg1, 16, value11);
    store<U32>(arg1, 12, value4);
    store<U32>(arg1, 8, arg3);
    store<U32>(arg1, 4, value6);
    store<U32>(arg1, 0, value10);
done10:;
    clientmem::popframe(frame, 32);
}

// 原函式 1805
void strings1805() {
    U32 value0 = 0, value1 = 0, value2 = 0, frame = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(160);
    buffers773(2u, 0u, (frame + 16u));
    if (load<U32>(frame, 16) == 1374u) {
        store<U32>(frame, 16, 0u);
        buffers773(2u, (frame + 16u), 0u);
    }
    buffers773(15u, 0u, (frame + 16u));
    if (load<U32>(frame, 16) == 1374u) {
        store<U32>(frame, 16, 0u);
        buffers773(15u, (frame + 16u), 0u);
    }
    value1 = readenv(415278u);
    value0 = load<U32>(6564616u, 0);
    if (!value0) goto done6;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(415278u, word1)) {
            if (!value1) goto done9;
            if (load<U32>(value0, 8) == 2u) goto done9;
            store<U32>(4611612u, 0, 0u);
            goto done5;
        done9:;
            value1 = load<U32>(value0, 4);
            goto done6;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done6:;
    store<U32>(4611612u, 0, 0u);
    if (!value1) goto done4;
done5:;
    if (!recordreaders695(value1)) goto done4;
    store<U32>(frame, 0, load<U32>(4611620u, 0));
    recordwriters1345(427766u, frame);
done4:;
    value0 = load<U32>(4611624u, 0);
    if (value0) {
        do {
            value1 = load<U32>(value0, 72);
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value0 = value1;
        } while (value0);
    }
    value0 = load<U32>(4611632u, 0);
    if (value0) {
        do {
            value1 = load<U32>(value0, 72);
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value0 = value1;
        } while (value0);
    }
    value0 = load<U32>(4611636u, 0);
    if (value0) {
        do {
            value1 = load<U32>(value0, 12);
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value0 = value1;
        } while (value0);
    }
    value0 = load<U32>(4611640u, 0);
    if (value0) {
        do {
            value1 = load<U32>(value0, 12);
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value0 = value1;
        } while (value0);
    }
    store<U64>(4611620u, 0, 0ull);
    store<U64>(4611628u, 0, 0ull);
    store<U64>(4611636u, 0, 0ull);
    store<U32>(4611616u, 0, 0u);
    store<U32>(6563496u, 0, 0u);
    value0 = 0u;
    do {
        value1 = value0 << 2;
        value2 = value1 + 6563504u;
        value4 = load<U32>(value2, 0);
        if (value4) {
            word0 = value4;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value2, 0, 0u);
        value1 = (value1 | 4u) + 6563504u;
        value2 = load<U32>(value1, 0);
        if (value2) {
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value1, 0, 0u);
        value0 = value0 + 2u;
        word0 = value0;
    } while (word0 != 256u);
    value0 = load<U32>(6564528u, 0);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6564528u, 0, 0u);
        store<U32>(6564532u, 0, 0u);
    }
    store<U64>(6564536u, 0, 0ull);
    store<U32>(6564544u, 0, 0u);
    value0 = load<U32>(4611608u, 0);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(4611608u, 0, 0u);
    }
    value1 = load<U32>(6564616u, 0);
    if (!value1) goto done23;
    value0 = value1;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(416227u, word1)) {
            value2 = load<U32>(value0, 12);
            if (!value2) goto done25;
            value4 = value0 + 12u;
            value0 = 0u;
            do {
                if (load<U32>(value2, 0) != 1373u) goto done28;
                if (load<U32>(value2, 4)) goto done28;
                store<U32>((value0 ? (value0 + 8u) : value4), 0u, load<U32>(value2, 8));
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value1 = load<U32>(6564616u, 0);
                goto done25;
            done28:;
                value0 = value2;
                value2 = load<U32>(value0, 8);
            } while (value2);
            goto done25;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done25:;
    if (!value1) goto done23;
    value0 = value1;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(416351u, word1)) {
            value2 = load<U32>(value0, 12);
            if (!value2) goto done30;
            value4 = value0 + 12u;
            value0 = 0u;
            do {
                if (load<U32>(value2, 0) != 1372u) goto done33;
                if (load<U32>(value2, 4)) goto done33;
                store<U32>((value0 ? (value0 + 8u) : value4), 0u, load<U32>(value2, 8));
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value1 = load<U32>(6564616u, 0);
                goto done30;
            done33:;
                value0 = value2;
                value2 = load<U32>(value0, 8);
            } while (value2);
            goto done30;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done30:;
    if (!value1) goto done23;
    value0 = value1;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(415111u, word1)) {
            value2 = load<U32>(value0, 12);
            if (!value2) goto done35;
            value4 = value0 + 12u;
            value0 = 0u;
            do {
                if (load<U32>(value2, 0) != 1370u) goto done38;
                if (load<U32>(value2, 4)) goto done38;
                store<U32>((value0 ? (value0 + 8u) : value4), 0u, load<U32>(value2, 8));
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value1 = load<U32>(6564616u, 0);
                goto done35;
            done38:;
                value0 = value2;
                value2 = load<U32>(value0, 8);
            } while (value2);
            goto done35;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done35:;
    if (!value1) goto done23;
    do {
        word1 = load<U32>(value1, 0);
        if (!comparetext(415022u, word1)) {
            value0 = load<U32>(value1, 12);
            if (!value0) goto done23;
            value2 = value1 + 12u;
            value1 = 0u;
            do {
                if (load<U32>(value0, 0) != 1371u) goto done42;
                if (load<U32>(value0, 4)) goto done42;
                store<U32>((value1 ? (value1 + 8u) : value2), 0u, load<U32>(value0, 8));
                word0 = value0;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                goto done23;
            done42:;
                value1 = value0;
                value0 = load<U32>(value1, 8);
            } while (value0);
            goto done23;
        }
        value1 = load<U32>(value1, 16);
    } while (value1);
done23:;
    clientmem::popframe(frame, 160);
}

// 原函式 1806
void strings1806() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 word0, word1, word2;
    if (!load<U32>(6567756u, 0)) goto done2;
    store<U32>(6567856u, 0, 0u);
    indirect1015();
    value1 = load<U32>(6567756u, 0);
    if (!value1) goto done2;
    value0 = load<U32>(6567860u, 0);
    if (!value0) goto done2;
    store<U32>(value0, 48, (load<U32>(value0, 48) & 4294950911u));
    store<U32>(6567860u, 0, 0u);
    if (S32(reinterpret_cast<U32(*)(U32)>(value1)(0u)) >= 0) goto done2;
    store<U32>(value0, 48, (load<U32>(value0, 48) | 16384u));
    store<U32>(6567860u, 0, value0);
done2:;
    if (!load<U32>(6567808u, 0)) goto done3;
    value3 = load<U32>(6564640u, 0);
    if (!load<U32>(6567812u, 0)) {
        value1 = load<U32>(6567752u, 0);
        if (!value1) goto done4;
        word0 = reinterpret_cast<U32(*)(U32)>(value1)(0u);
        goto done4;
    }
    store<U32>(6567812u, 0, 0u);
done4:;
    store<U64>(6567824u, 0, 0ull);
    store<U32>(6567808u, 0, 0u);
    if (value3) {
        indirect1342(value3);
        if ((U32(load<U8>(value3, 48)) & 64u)) goto done7;
        value2 = load<U32>(6567776u, 0);
        value0 = load<U32>(6567772u, 0);
        store<U32>(6567804u, 0, 0u);
        value1 = load<U32>(6567744u, 0);
        if (!value1) goto done8;
        if (load<U32>(6567808u, 0)) {
            if (!load<U32>(6567812u, 0)) goto done8;
        }
        reinterpret_cast<void(*)(U32, U32, U32)>(value1)(value3, value0, value2);
        goto done7;
    done8:;
        indirect693(value3, load<U32>(6567764u, 0), 0u, value0, value2);
    done7:;
        indirect1015();
        word0 = !load<U32>(6567808u, 0);
        goto done6;
    }
    word0 = 1u;
done6:;
    value1 = word0;
    value2 = load<U32>(6567732u, 0);
    word2 = load<U32>(6567768u, 0);
    value0 = load<U32>((word2 ? 6567888u : 6567884u), 0u);
    if (!value0) goto done11;
    if (!load<U32>(6567892u, 0)) goto done11;
    if (!value1) goto done11;
    if (!value2) goto done10;
    word0 = reinterpret_cast<U32(*)(U32)>(value2)(value0);
    goto done10;
done11:;
    if (!value2) goto done10;
    word0 = reinterpret_cast<U32(*)(U32)>(value2)(0u);
done10:;
    if (!load<U32>(4611612u, 0)) goto done3;
    value0 = load<U32>(4611624u, 0);
    if (!value0) goto done3;
    do {
        value1 = load<U32>(value0, 72);
        if (load<U32>(value0, 0) == 1024u) {
            value2 = value1;
            value3 = load<U32>(value0, 68);
            if (value3) {
                store<U32>(value3, 72, value1);
                value2 = load<U32>(value0, 72);
            }
            if (value2) {
                store<U32>(value2, 68, value3);
            }
            if (value0 == load<U32>(4611624u, 0)) {
                store<U32>(4611624u, 0, value2);
            }
            if (value0 == load<U32>(4611628u, 0)) {
                store<U32>(4611628u, 0, load<U32>(value0, 68));
            }
            if (load<U32>(value0, 0) == 32512u) {
                store<U32>(6563496u, 0, (load<U32>(6563496u, 0) - 1u));
            }
            store<U32>(value0, 72, load<U32>(4611632u, 0));
            store<U32>(4611632u, 0, value0);
            store<U32>(4611616u, 0, (load<U32>(4611616u, 0) - 1u));
        }
        value0 = value1;
    } while (value0);
done3:;
    value1 = load<U32>(6567892u, 0);
    store<U32>(6567892u, 0, 1u);
    if (value1 == 1u) goto done19;
    value0 = load<U32>(6567732u, 0);
    word2 = load<U32>(6567768u, 0);
    value1 = load<U32>((word2 ? 6567888u : 6567884u), 0u);
    if (!value1) goto done20;
    if (load<U32>(6567808u, 0)) goto done20;
    if (!value0) goto done19;
    word0 = reinterpret_cast<U32(*)(U32)>(value0)(value1);
    goto done19;
done20:;
    if (!value0) goto done19;
    word0 = reinterpret_cast<U32(*)(U32)>(value0)(0u);
done19:;
    value5 = load<U32>(6567880u, 0);
    if (value5) {
        do {
            value4 = value5;
            value5 = load<U32>(value4, 0);
            value3 = load<U32>(6567884u, 0);
            if (value4 == value3) goto done23;
            value1 = 0u;
            value0 = 6567880u;
            if (load<U32>(6567888u, 0) != value4) goto done24;
            if (value3) {
                store<U32>(6567888u, 0, value3);
                goto done25;
            }
            word2 = load<U32>(6567768u, 0);
            value3 = word2 ? value4 : 0u;
        done25:;
            value2 = load<U32>(6567732u, 0);
            if (!value3) goto done27;
            if (!load<U32>(6567892u, 0)) goto done27;
            if (load<U32>(6567808u, 0)) goto done27;
            if (!value2) goto done24;
            word0 = reinterpret_cast<U32(*)(U32)>(value2)(value3);
            goto done24;
        done27:;
            if (!value2) goto done24;
            word0 = reinterpret_cast<U32(*)(U32)>(value2)(0u);
        done24:;
            do {
                value2 = value1;
                value0 = load<U32>(value0, 0);
                if (!value0) goto done23;
                value1 = value0;
            } while (value0 != value4);
            store<U32>((value2 ? value2 : 6567880u), 0u, load<U32>(value4, 0));
            value1 = load<U32>(6567740u, 0);
            if (!value1) goto done23;
            reinterpret_cast<void(*)(U32)>(value1)(value4);
        done23:;
        } while (value5);
    }
    store<U32>(6567888u, 0, 0u);
    store<U32>(6567880u, 0, 0u);
    value0 = load<U32>(6567884u, 0);
    if (!value0) goto done29;
    value1 = load<U32>(6567740u, 0);
    if (!value1) goto done29;
    reinterpret_cast<void(*)(U32)>(value1)(value0);
    store<U32>(6567884u, 0, 0u);
done29:;
    value1 = load<U32>(6567868u, 0);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6567868u, 0, 0u);
    }
    store<U32>(6567864u, 0, 0u);
    value1 = load<U32>(6567876u, 0);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(6567876u, 0, 0u);
    }
    store<U32>(6567872u, 0, 0u);
    value2 = load<U32>(6564616u, 0);
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(416775u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done34;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1375u) goto done37;
                if (load<U32>(value1, 4) != 6567724u) goto done37;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done34;
            done37:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done34;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done34:;
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(414822u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done39;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1376u) goto done42;
                if (load<U32>(value1, 4) != 6567724u) goto done42;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done39;
            done42:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done39;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done39:;
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(416947u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done44;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1377u) goto done47;
                if (load<U32>(value1, 4) != 6567724u) goto done47;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done44;
            done47:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done44;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done44:;
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(416976u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done49;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1378u) goto done52;
                if (load<U32>(value1, 4) != 6567724u) goto done52;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done49;
            done52:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done49;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done49:;
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(414902u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done54;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1379u) goto done57;
                if (load<U32>(value1, 4) != 6567724u) goto done57;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done54;
            done57:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done54;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done54:;
    if (!value2) goto done32;
    value0 = value2;
    do {
        word1 = load<U32>(value0, 0);
        if (!comparetext(414879u, word1)) {
            value1 = load<U32>(value0, 12);
            if (!value1) goto done59;
            value0 = value0 + 12u;
            value3 = 0u;
            do {
                if (load<U32>(value1, 0) != 1380u) goto done62;
                if (load<U32>(value1, 4) != 6567724u) goto done62;
                store<U32>((value3 ? (value3 + 8u) : value0), 0u, load<U32>(value1, 8));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value2 = load<U32>(6564616u, 0);
                goto done59;
            done62:;
                value3 = value1;
                value1 = load<U32>(value3, 8);
            } while (value1);
            goto done59;
        }
        value0 = load<U32>(value0, 16);
    } while (value0);
done59:;
    if (!value2) goto done32;
    do {
        word1 = load<U32>(value2, 0);
        if (!comparetext(416669u, word1)) {
            value0 = load<U32>(value2, 12);
            if (!value0) goto done32;
            value2 = value2 + 12u;
            value1 = 0u;
            do {
                if (load<U32>(value0, 0) != 1381u) goto done66;
                if (load<U32>(value0, 4) != 6567724u) goto done66;
                store<U32>((value1 ? (value1 + 8u) : value2), 0u, load<U32>(value0, 8));
                word0 = value0;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                return;
            done66:;
                value1 = value0;
                value0 = load<U32>(value1, 8);
            } while (value0);
            goto done32;
        }
        value2 = load<U32>(value2, 16);
    } while (value2);
done32:;
}

// 原函式 1923
void strings1923(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2, word3, word4;
    if (!input) goto done2;
    if (load<U8>(input, 0)) {
        if (readenv(input)) goto done2;
    }
    value1 = load<U32>(6564616u, 0);
    if (value1) {
        do {
            word1 = load<U32>(value1, 0);
            if (!comparetext(input, word1)) {
                if (load<U32>(value1, 8) > 1u) goto done2;
                value2 = load<U32>(value1, 4);
                if (value2) {
                    if (!comparetext(value2, 423500u)) goto done7;
                }
                value3 = load<U32>(value1, 12);
                if (value3) {
                    do {
                        value2 = load<U32>(value3, 8);
                        word0 = load<U32>(value3, 4);
                        word1 = input;
                        word2 = load<U32>(value1, 4);
                        word3 = 423500u;
                        word4 = load<U32>(value3, 0);
                        reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
                        value3 = value2;
                    } while (value3);
                    value2 = load<U32>(value1, 4);
                }
                if (value2) {
                    word0 = value2;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                word0 = value1;
                input = textlength(423500u) + 1u;
                word2 = clientstate::allocatehook::get();
                value3 = reinterpret_cast<U32(*)(U32)>(word2)((input ? input : 1u));
                if (value3) {
                    clientstate::allocations::set((clientstate::allocations::get() + 1u));
                    word1 = copymemory(value3, 423500u, input);
                    goto done12;
                }
                word1 = 0u;
            done12:;
                store<U32>(word0, 4, word1);
            done7:;
                store<U32>(value1, 8, 1u);
                return;
            }
            value1 = load<U32>(value1, 16);
        } while (value1);
    }
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(20u);
    if (!value2) goto done2;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value1 = textlength(input) + 1u;
    word1 = clientstate::allocatehook::get();
    value4 = reinterpret_cast<U32(*)(U32)>(word1)((value1 ? value1 : 1u));
    if (value4) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word0 = copymemory(value4, input, value1);
    }
    store<U32>(value2, 0, value4);
    input = textlength(423500u) + 1u;
    word1 = clientstate::allocatehook::get();
    value1 = reinterpret_cast<U32(*)(U32)>(word1)((input ? input : 1u));
    if (value1) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        value3 = copymemory(value1, 423500u, input);
    }
    store<U64>(value2, 8, 1ull);
    store<U32>(value2, 4, value3);
    store<U32>(value2, 16, load<U32>(6564616u, 0));
    store<U32>(6564616u, 0, value2);
done2:;
}

// 原函式 1984
void strings1984(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    value2 = 4608848u;
    value4 = 111u;
repeat2:;
    if (value4) {
        store<U32>(frame, 12, value2);
        value6 = value4 >> 1;
        store<U32>(frame, 12, (load<U32>(frame, 12) + (value6 << 3)));
        value5 = load<U32>(frame, 12);
        word0 = value5;
        word2 = load<U32>(value5, 0);
        value5 = strings1654(word2, arg2);
        value2 = value5 ? (word0 + 8u) : value2;
        value4 = value5 ? (value4 + (value6 ^ 4294967295u)) : value6;
        goto repeat2;
    }
    clientmem::popframe(frame, 16);
    arg1 = zerothreewords(arg1);
    if (value2 == 4609736u) goto done4;
    word1 = load<U32>(value2, 0);
    if (comparetext(arg2, word1)) goto done4;
    recordwriters565(arg1, U32(load<S8>(value2, 4)));
done4:;
}

// 原函式 2092
void strings2092(U32 input) {
    U64 value1 = 0, value2 = 0, wide0;
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F64 value8 = 0, decimal0;
    F64 magnitude;
    frame = clientmem::pushframe(32);
    indirect828(frame);
    if (!load<U8>(frame, 30)) {
        value4 = 418247u;
        word0 = 1u;
        goto done2;
    }
    value3 = frame + (load<U32>(input, 0) * 3u);
    value4 = U32(load<U8>(value3, 2));
    value3 = U32(load<U16>(value3, 0));
    initpetals();
    initpetals();
    decimal0 = load<F64>((((value3 >> 5) & 2040u) + 444272u), 0u);
    value8 = decimal0 * (F64((load<F32>((((value3 & 255u) * 40u) + 5716272u), 0u))));
    magnitude = __builtin_fabs(value8);
    if (magnitude < 9.223372036854776e+18) {
        wide0 = __builtin_wasm_trunc_s_i64_f64(value8);
        goto done4;
    }
    wide0 = 9223372036854775808ull;
done4:;
    value1 = wide0;
    value1 = U64(U32(S64(value1) > S64(0ull)) ? wide0 : 0ull);
    switch ((value4 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        case 2: goto done7;
        default: goto done6;
    }
done9:;
    value1 = udiv((value1 * 9ull), 10ull);
    goto done6;
done8:;
    value1 = udiv((value1 << (2ull & 63)), 5ull);
    goto done6;
done7:;
    value1 = value1 >> (1ull & 63);
done6:;
    value2 = U64(S64((value1 << (32ull & 63))) >> (S64(32ull) & 63));
    if (!U32(!(value1 & 2147483648ull))) {
        store<U8>(6277296u, 0, 45u);
        localization560(6277297u, 63u, (0ull - value2));
        goto done10;
    }
    localization560(6277296u, 64u, value2);
done10:;
    value4 = 6277296u;
    word0 = textlength(6277296u);
done2:;
    value3 = word0;
    value6 = input + 24u;
    word1 = textview{input, 24}.size(value7);
    if (value3 == word1) {
        if (!value3) goto done12;
        word0 = load<U32>(value6, 0);
        if (!(comparebytes((value7 ? word0 : value6), value4, value3))) goto done12;
    }
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (load<U8>(input, 20)) {
        store<U8>(input, 20, 0u);
    }
    assigntextbytes(value6, value4, value3);
done12:;
    if (load<F32>(input, 48) == 16.0f) goto done16;
    store<U32>(input, 48, 1098907648u);
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (!load<U8>(input, 20)) goto done16;
    store<U8>(input, 20, 0u);
done16:;
    clientmem::popframe(frame, 32);
}

// 原函式 2103
void strings2103(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2, word3;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(input, 0);
    store<U32>(frame, 20, value2);
    store<U32>(frame, 16, (frame + 20u));
    clientstate::ensurediscovery();
    word0 = value2 * 3u;
    value2 = clientstate::discoveryactive::get();
    value2 = value2 ? ((word0 + (value2 ? 5661144u : 10416u)) + 4u) : 6277389u;
    value3 = load<U8>(value2, 2);
    word0 = value3;
    if (word0 != 255u) {
        store<U32>(frame, 24, (frame + 16u));
        word0 = frame + 8u;
        word1 = frame + 24u;
        word2 = value2;
        word3 = load<U32>(((value3 << 2) + 4429764u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        word2 = (U32(load<U8>(frame, 9)) << 3) + 444656u;
        localization560(6277408u, 64u, load<U64>(word2, 0));
        value2 = input + 24u;
        word0 = textview{input, 24}.size(value4);
        value3 = textlength(6277408u);
        word1 = value3;
        if (word0 == word1) {
            if (!value3) goto done5;
            word0 = load<U32>(value2, 0);
            if (!(comparebytes((value4 ? word0 : value2), 6277408u, value3))) goto done5;
        }
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (load<U8>(input, 20)) {
            store<U8>(input, 20, 0u);
        }
        assigntextbytes(value2, 6277408u, value3);
    done5:;
        if (load<F32>(input, 48) == 16.0f) goto done9;
        store<U32>(input, 48, 1098907648u);
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (!load<U8>(input, 20)) goto done9;
        store<U8>(input, 20, 0u);
    done9:;
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2120
void strings2120(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U64 value5 = 0;
    value2 = 418247u;
    value1 = 1u;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value5 = load<U64>(5650800u, 0);
    if (S64(value5) < S64(0ull)) {
        store<U8>(6277184u, 0, 45u);
        localization560(6277185u, 63u, (0ull - value5));
        goto done5;
    }
    localization560(6277184u, 64u, value5);
done5:;
    value2 = 6277184u;
    value1 = textlength(6277184u);
done2:;
    value4 = input + 20u;
    word1 = textview{input, 20}.size(value3);
    if (value1 == word1) {
        if (!value1) goto done7;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value3 ? word0 : value4), value2, value1))) goto done7;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value4, value2, value1);
done7:;
    if (load<F32>(input, 44) == 20.0f) goto done11;
    store<U32>(input, 44, 1101004800u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done11;
    store<U8>(input, 16, 0u);
done11:;
}

// 原函式 2128
void strings2128(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value4 = load<U64>(5650816u, 0);
    if (S64(value4) < S64(0ull)) {
        store<U8>(6490656u, 0, 45u);
        localization560(6490657u, 63u, (0ull - value4));
        goto done2;
    }
    localization560(6490656u, 64u, value4);
done2:;
    value2 = input + 20u;
    word0 = textview{input, 20}.size(value3);
    value1 = textlength(6490656u);
    word1 = value1;
    if (word0 == word1) {
        if (!value1) goto done6;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value3 ? word0 : value2), 6490656u, value1))) goto done6;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value2, 6490656u, value1);
done6:;
    if (load<F32>(input, 44) == 16.0f) goto done10;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done10;
    store<U8>(input, 16, 0u);
done10:;
}

// 原函式 2154
void strings2154(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word3;
    U32 worldactive2;
    frame = clientmem::pushframe(16);
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word1 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 592u);
    value1 = load<U32>(word1, 0);
    word1 = load<U32>(value1, 104);
    word3 = S32(load<S8>(value1, 115)) < 0;
    store<U32>(frame, 0, (word3 ? word1 : (value1 + 104u)));
    word0 = recordwriters440(6485152u, 128u, 402446u, frame);
    value3 = input + 20u;
    word0 = textview{input, 20}.size(value4);
    value1 = textlength(6485152u);
    word1 = value1;
    if (word0 == word1) {
        if (!value1) goto done2;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value3), 6485152u, value1))) goto done2;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value3, 6485152u, value1);
done2:;
    if (load<F32>(input, 44) == 18.0f) goto done6;
    store<U32>(input, 44, 1099956224u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done6;
    store<U8>(input, 16, 0u);
done6:;
    clientmem::popframe(frame, 16);
}

// 原函式 2250
void strings2250(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word3;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value4 = arg2 + 88u;
    if (load<U8>(arg2, 104)) goto done3;
    store<U8>(value2, 60, 0u);
    store<U8>(value2, 48, 0u);
    strings610((value2 + 32u), 394333u);
    value3 = 1u;
    value6 = browserint(4625461u, 4601969u, 0u);
    value7 = browserint(4625543u, 4601969u, 0u);
    if (!load<U8>(value2, 44)) goto done4;
    if (!value6) goto done4;
    value5 = textlength(value6);
    word1 = load<U32>(value2, 36);
    value8 = load<U8>(value2, 43);
    word0 = value5 != U32(U32(S32(S8(value8)) < 0) ? word1 : value8);
    if (word0) goto done4;
    if ((comparetextbytes((value2 + 32u), value6, value5))) goto done4;
    word1 = load<U32>(arg2, 40);
    word3 = S32(load<S8>(arg2, 51)) < 0;
    store<U32>(value2, 0, (word3 ? word1 : (arg2 + 40u)));
    if (!browserint(4625624u, 442896u, value2)) goto done4;
    if (!value7) goto done4;
    value3 = textlength(value7);
    if (!(value3 >= 4294967280u)) {
        if (value3 >= 11u) {
            value8 = (value3 + 16u) & 4294967280u;
            value5 = newblock(value8);
            store<U32>(value2, 24, (value8 | 2147483648u));
            store<U32>(value2, 16, value5);
            store<U32>(value2, 20, value3);
            goto done6;
        }
        store<U8>(value2, 27, value3);
        value5 = value2 + 16u;
        if (value3) {
        done6:;
            word0 = copymemory(value5, value7, value3);
        }
        store<U8>((value3 + value5), 0u, 0u);
        if (load<U8>(value2, 60)) {
            textview{value2, 48}.release();
            store<U32>(value2, 56, load<U32>(value2, 24));
            store<U64>(value2, 48, load<U64>(value2, 16));
            goto done8;
        }
        store<U32>(value2, 56, load<U32>(value2, 24));
        store<U64>(value2, 48, load<U64>(value2, 16));
        store<U8>(value2, 60, 1u);
    done8:;
        value3 = 0u;
    done4:;
        freeblock(value7);
        freeblock(value6);
        if (load<U8>(arg2, 104)) {
            owners2286(value4, (value2 + 48u));
            goto done11;
        }
        store<U8>(arg2, 88, 0u);
        store<U8>(arg2, 100, 0u);
        if (!value3) {
            if (S32(load<S8>(value2, 59)) >= 0) {
                store<U64>(value4, 0, load<U64>(value2, 48));
                store<U32>(value4, 8, load<U32>(value2, 56));
                goto done14;
            }
            word1 = load<U32>(value2, 48);
            initterminatedtext(value4, word1, load<U32>(value2, 52));
        done14:;
            store<U8>(arg2, 100, 1u);
        }
        store<U8>(arg2, 104, 1u);
    done11:;
        if (!load<U8>(value2, 44)) goto done16;
        textview{value2, 32}.release();
    done16:;
        if (!load<U8>(value2, 60)) goto done3;
        textview{value2, 48}.release();
    done3:;
        store<U8>(arg1, 12, 0u);
        store<U8>(arg1, 0, 0u);
        if (load<U8>(arg2, 100)) {
            if (S32(load<S8>(arg2, 99)) >= 0) {
                store<U64>(arg1, 0, load<U64>(value4, 0));
                store<U32>(arg1, 8, load<U32>(value4, 8));
                goto done18;
            }
            word1 = load<U32>(arg2, 88);
            initterminatedtext(arg1, word1, load<U32>(arg2, 92));
        done18:;
            store<U8>(arg1, 12, 1u);
        }
        clientmem::popframe(value2, 64);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2299
void concatcstringtext(U32 dest, U32 prefix, U32 suffix) {
    const U32 text = zerothreewords(dest);
    const U32 first = textlength(prefix);
    const U32 second = textview{suffix}.size();
    const U32 total = first + second;
    if (total < 0xfffffff0u) {
        U32 data = text;
        if (total < 11u) store<U8>(text, 11, first);
        else {
            const U32 bytes = textallocationbytes(total);
            data = newblock(bytes);
            store<U32>(text, 0, data);
            store<U32>(text, 8, bytes | 0x80000000u);
            store<U32>(text, 4, first);
        }
        store<U8>(copyifnonempty(data, prefix, first) + first, 0, 0u);
    } else {
        actions630();
        __builtin_trap();
    }
    appendtextbytes(text, textview{suffix}.data(), second);
}

// 原函式 2351
U32 strings2351(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    U64 value13 = 0, value14 = 0, value15 = 0, value16 = 0, wide0;
    frame = clientmem::pushframe(48);
    if (!(!load<U8>(5442280u, 0))) goto branch2;
    store<U64>(5442260u, 0, 0ull);
    store<U32>(5442256u, 0, 4432064u);
    store<U32>(5442276u, 0, 0u);
    store<U32>(5442268u, 0, 0u);
    value3 = U32(load<U8>(5715636u, 0));
    value8 = 1u;
repeat3:;
    if (!(value3 & 1u)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    value11 = (value8 * 56u) + 5709364u;
    value5 = load<U32>(value11, 0);
    value1 = textlength(value5);
    word0 = value1;
    if (word0 < 4u) {
        value3 = value5;
        value2 = value1;
        value4 = value2;
        word0 = value4;
        goto done5;
    }
    value4 = value1 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value2 = value1;
        word0 = value5;
        goto done7;
    }
    value2 = load<U32>(value5, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value1 * 1540483477u);
    value1 = value4;
    word0 = value5 + 4u;
done7:;
    value3 = word0;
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
    value13 = (value13 >> (32ull & 63)) ^ value13;
    value14 = (value13 & 127ull) * 72340172838076673ull;
    value4 = U32(value13);
    value3 = value4 >> 7;
    value7 = 0u;
    value9 = load<U32>(5442260u, 0);
    value12 = load<U32>(5442256u, 0);
    value1 = load<U32>(5442268u, 0);
repeat16:;
    value3 = value1 & value3;
    value15 = load<U64>((value12 + value3), 0u);
    value13 = value15 ^ value14;
    value13 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!value13) goto done18;
    value10 = textlength(value5);
    word0 = value10;
    if (!word0) {
        do {
            value2 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & value1;
            word1 = value2;
            if ((load<U64>((value9 + (word1 * 12u)), 0u)) < 4294967296ull) goto done17;
            value13 = (value13 - 1ull) & value13;
            wide0 = value13;
        } while (!U32(!wide0));
        goto done18;
    }
    do {
        value2 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value3) & value1;
        value16 = load<U64>((value9 + (value2 * 12u)), 0u);
        if ((U32((value16 >> (32ull & 63)))) == value10) {
            if (!comparebytes(U32(value16), value5, value10)) goto done17;
        }
        value13 = (value13 - 1ull) & value13;
        wide0 = value13;
    } while (wide0 != 0ull);
done18:;
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value7 = value7 + 8u;
        value3 = value7 + value3;
        goto repeat16;
    done17:;
        word0 = 1u;
        if (value2 != 4294967295u) goto done14;
    }
    value1 = claimsliceslot(5442256u, value4);
    value2 = load<U32>(5442260u, 0) + (value1 * 12u);
    value3 = load<U32>(value11, 0);
    store<U32>(value2, 0, value3);
    value3 = textlength(value3);
    store<U8>(value2, 8, value8);
    store<U32>(value2, 4, value3);
    value2 = value4 & 127u;
    store<U8>((value1 + load<U32>(5442256u, 0)), 0u, value2);
    word0 = load<U32>(5442256u, 0);
    value3 = load<U32>(5442268u, 0);
    store<U8>((word0 + ((value3 & (value1 - 8u)) + (value3 & 7u))), 1u, value2);
    word0 = load<U8>(5715636u, 0);
done14:;
    value3 = word0;
    ++value8;
    word0 = value8;
    if (word0 != 112u) goto repeat3;
    store<U8>(5442280u, 0, 1u);
branch2:;
    value1 = load<U32>(input, 4);
    word0 = value1;
    if (!word0) goto done24;
    value3 = load<U32>(input, 0);
    value5 = value3 + value1;
    do {
        value1 = load<U8>(value3, 0);
        word0 = value1;
        if (!(word0 == 48u)) goto branch26;
        ++value3;
        word0 = value3;
    } while (word0 != value5);
    goto done24;
branch26:;
    if (value3 == value5) goto done24;
    if (((value1 - 48u) & 255u) > 9u) goto done24;
    value2 = 10u;
    do {
        value1 = U32(load<U8>(value3, 0)) - 48u;
        word0 = value1;
        if ((word0 & 255u) >= 10u) {
            value1 = load<U32>((frame + (value2 << 2)), 0u);
            goto done28;
        }
        --value2;
        store<U32>((frame + (value2 << 2)), 0u, value1);
        ++value3;
        word0 = value3;
        if (word0 == value5) goto done28;
    } while (value2);
done28:;
    if (S32(value2) > 7) goto done30;
    value4 = value2 + 1u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 2u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 100u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 3u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 1000u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 4u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10000u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 5u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 100000u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 6u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 1000000u) + value1;
    if (value4 == 8u) goto done30;
    value4 = value2 + 7u;
    value1 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10000000u) + value1;
    if (value4 == 8u) goto done30;
    value1 = ((load<U32>(((value2 << 2) + frame), 32u)) * 100000000u) + value1;
done30:;
    wide0 = load<U32>(frame, 36);
    value13 = wide0 * U64(load<U32>((((0u - value2) << 2) + 4610164u), 0u));
    value2 = U32(value13);
    value3 = value3 - U32((U32((value13 >> (32ull & 63)))) != 0u);
    word1 = value3;
    if (value5 != word1) {
        if (((U32(load<U8>(value3, 0)) - 48u) & 255u) < 10u) goto done24;
        if (value2 <= (value1 ^ 4294967295u)) goto done31;
        goto done24;
    }
    if (value2 > (value1 ^ 4294967295u)) goto done24;
done31:;
    value2 = value1 + value2;
    word0 = value2;
    if ((word0 - 1u) <= 110u) goto done23;
done24:;
    value13 = load<U64>(input, 0);
    value3 = U32(value13);
    value1 = U32((value13 >> (32ull & 63)));
    word0 = value1;
    if (word0 < 4u) {
        input = value1;
        value2 = input;
        word0 = value2;
        goto done33;
    }
    value2 = value1 - 4u;
    word0 = value2;
    if (word0 & 4u) {
        input = value1;
        goto done35;
    }
    input = load<U32>(value3, 0) * 1540483477u;
    input = (((input >> 24) ^ input) * 1540483477u) ^ (value1 * 1540483477u);
    value3 = value3 + 4u;
    value1 = value2;
done35:;
    if (value2 < 4u) goto done33;
    value2 = value1;
    do {
        value1 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value1 >> 24) ^ value1) * 1540483477u;
        value1 = load<U32>(value3, 0) * 1540483477u;
        input = word0 ^ (((((value1 >> 24) ^ value1) * 1540483477u) ^ (input * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        word0 = value2;
    } while (word0 > 3u);
done33:;
    switch ((value2 - 1u)) {
        case 0: goto done39;
        case 1: goto done40;
        case 2: goto done41;
        default: goto done38;
    }
done41:;
    input = (U32(load<U8>(value3, 2)) << 16) ^ input;
done40:;
    input = (U32(load<U8>(value3, 1)) << 8) ^ input;
done39:;
    input = (input ^ U32(load<U8>(value3, 0))) * 1540483477u;
done38:;
    input = ((input >> 13) ^ input) * 1540483477u;
    value15 = (U64(((input >> 15) ^ input))) * 3432918353ull;
    value14 = (value15 >> (32ull & 63)) ^ value15;
    value15 = (value14 & 127ull) * 72340172838076673ull;
    value1 = U32(value14) >> 7;
    value5 = 0u;
    value4 = load<U32>(5442260u, 0);
    value8 = load<U32>(5442256u, 0);
    value3 = load<U32>(5442268u, 0);
    value7 = U32((value13 >> (32ull & 63)));
    word0 = value7;
    if (!word0) {
    repeat44:;
        value7 = value1 & value3;
        value14 = load<U64>((value8 + value7), 0u);
        value13 = value14 ^ value15;
        value13 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value13)) {
            do {
                value1 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value7) & value3;
                input = value4 + (value1 * 12u);
                word0 = input;
                if (load<U64>(word0, 0) < 4294967296ull) goto done42;
                value13 = (value13 - 1ull) & value13;
                wide0 = value13;
            } while (!U32(!wide0));
        }
        value2 = 0u;
        word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done23;
        value5 = value5 + 8u;
        value1 = value5 + value7;
        goto repeat44;
    }
    value10 = U32(value13);
repeat47:;
    value9 = value1 & value3;
    value14 = load<U64>((value8 + value9), 0u);
    value13 = value14 ^ value15;
    value13 = ((value13 ^ 18446744073709551615ull) & (value13 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value13)) {
        do {
            value1 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value9) & value3;
            input = value4 + (value1 * 12u);
            value16 = load<U64>(input, 0);
            if (value7 == (U32((value16 >> (32ull & 63))))) {
                if (!comparebytes(U32(value16), value10, value7)) goto done42;
            }
            value13 = (value13 - 1ull) & value13;
            wide0 = value13;
        } while (wide0 != 0ull);
    }
    value2 = 0u;
    word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done23;
    value5 = value5 + 8u;
    value1 = value5 + value9;
    goto repeat47;
done42:;
    value2 = 0u;
    if (value1 == value3) goto done23;
    value2 = U32(load<U8>(input, 8));
done23:;
    clientmem::popframe(frame, 48);
    return (value2 & 255u);
}

// 原函式 2417
void strings2417(U32 input) {
    U32 value1 = 0, scratch2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, frame = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2, word3;
    F64 value18 = 0, value19 = 0, value20 = 0;
    F64 magnitude;
    U64 value21 = 0, value22 = 0, wide0;
    frame = clientmem::pushframe(32);
    if (!load<U8>(6236073u, 0)) {
        store<U8>(6236073u, 0, 1u);
        store<U32>(frame, 16, 0u);
        word0 = browserint(4626812u, 303300u, (frame + 16u));
    }
    if (!(load<U8>(6236072u, 0))) goto branch3;
    store<U8>(input, 0, 0u);
    if (!(!load<U8>(4643592u, 0))) goto branch4;
    scratch2 = clientmem::pushframe(592);
    value3 = allocblock(64u);
    freeblock(0u);
    store<U8>(value3, 31, 3u);
    store<U64>(value3, 16, 27696109493157890ull);
    store<U8>(value3, 15, 1u);
    store<U64>(value3, 0, 227633266689ull);
    store<U32>(scratch2, 272, 0u);
    value6 = browserint(4627841u, 303300u, (scratch2 + 272u));
    value4 = textlength(value6);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done8;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done8:;
        word0 = copymemory(value1, value6, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 36, load<U32>(scratch2, 480));
    store<U32>(value3, 32, 3u);
    store<U32>(value3, 40, load<U32>(scratch2, 484));
    store<U32>(value3, 43, load<U32>(scratch2, 487));
    store<U8>(value3, 47, value1);
    freeblock(value6);
    store<U32>(scratch2, 256, 0u);
    value6 = browserint(4627890u, 303300u, (scratch2 + 256u));
    value4 = textlength(value6);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done11;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done11:;
        word0 = copymemory(value1, value6, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 52, load<U32>(scratch2, 480));
    store<U32>(value3, 48, 4u);
    store<U32>(value3, 56, load<U32>(scratch2, 484));
    store<U32>(value3, 59, load<U32>(scratch2, 487));
    store<U8>(value3, 63, value1);
    freeblock(value6);
    store<U32>(scratch2, 240, 0u);
    value6 = browserint(4627938u, 303300u, (scratch2 + 240u));
    value4 = textlength(value6);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done14;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done14:;
        word0 = copymemory(value1, value6, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    value5 = load<U32>(scratch2, 480);
    value4 = allocblock(128u);
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value4, 12, load<U32>(value3, 12));
    store<U64>(value4, 4, load<U64>(value3, 4));
    store<U32>(value3, 12, 0u);
    store<U64>(value3, 4, 0ull);
    store<U32>(value4, 16, load<U32>(value3, 16));
    store<U64>(value4, 20, load<U64>(value3, 20));
    store<U32>(value4, 28, load<U32>(value3, 28));
    store<U32>(value3, 28, 0u);
    store<U64>(value3, 20, 0ull);
    store<U32>(value4, 32, load<U32>(value3, 32));
    store<U64>(value4, 36, load<U64>(value3, 36));
    store<U32>(value4, 44, load<U32>(value3, 44));
    store<U32>(value3, 44, 0u);
    store<U64>(value3, 36, 0ull);
    store<U32>(value4, 48, load<U32>(value3, 48));
    store<U32>(value4, 60, load<U32>(value3, 60));
    store<U64>(value4, 52, load<U64>(value3, 52));
    store<U64>(value3, 52, 0ull);
    store<U32>(value3, 60, 0u);
    freeblock(value3);
    store<U32>(value4, 68, value5);
    store<U32>(value4, 64, 5u);
    store<U32>(value4, 72, load<U32>(scratch2, 484));
    store<U32>(value4, 75, load<U32>(scratch2, 487));
    store<U8>(value4, 79, value1);
    freeblock(value6);
    store<U32>(scratch2, 224, 0u);
    value6 = browserint(4627990u, 303300u, (scratch2 + 224u));
    value3 = textlength(value6);
    word0 = value3;
    if (word0 >= 4294967280u) goto done6;
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value3);
        goto done17;
    }
    store<U8>(scratch2, 491, value3);
    value1 = scratch2 + 480u;
    if (value3) {
    done17:;
        word0 = copymemory(value1, value6, value3);
    }
    store<U8>((value1 + value3), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value4, 84, load<U32>(scratch2, 480));
    store<U32>(value4, 80, 6u);
    store<U32>(value4, 88, load<U32>(scratch2, 484));
    store<U32>(value4, 91, load<U32>(scratch2, 487));
    store<U8>(value4, 95, value1);
    freeblock(value6);
    store<U32>(scratch2, 208, 0u);
    value6 = browserint(4628057u, 303300u, (scratch2 + 208u));
    value3 = textlength(value6);
    word0 = value3;
    if (word0 >= 4294967280u) goto done6;
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value3);
        goto done20;
    }
    store<U8>(scratch2, 491, value3);
    value1 = scratch2 + 480u;
    if (value3) {
    done20:;
        word0 = copymemory(value1, value6, value3);
    }
    store<U8>((value1 + value3), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value4, 100, load<U32>(scratch2, 480));
    store<U32>(value4, 96, 7u);
    store<U32>(value4, 104, load<U32>(scratch2, 484));
    store<U32>(value4, 107, load<U32>(scratch2, 487));
    store<U8>(value4, 111, value1);
    freeblock(value6);
    store<U32>(scratch2, 192, 0u);
    value6 = browserint(4628206u, 303300u, (scratch2 + 192u));
    value3 = textlength(value6);
    word0 = value3;
    if (word0 >= 4294967280u) goto done6;
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value3);
        goto done23;
    }
    store<U8>(scratch2, 491, value3);
    value1 = scratch2 + 480u;
    if (value3) {
    done23:;
        word0 = copymemory(value1, value6, value3);
    }
    store<U8>((value1 + value3), 0u, 0u);
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value4, 116, load<U32>(scratch2, 480));
    store<U32>(value4, 112, 8u);
    store<U32>(value4, 120, load<U32>(scratch2, 484));
    store<U32>(value4, 123, load<U32>(scratch2, 487));
    store<U8>(value4, 127, value1);
    freeblock(value6);
    store<U32>(scratch2, 176, 0u);
    value1 = browserint(4628327u, 303300u, (scratch2 + 176u));
    store<U32>(scratch2, 160, 0u);
    value3 = browserint(4628390u, 303300u, (scratch2 + 160u));
    value6 = scratch2 + 568u;
    initsignedtext(value6, value1);
    value6 = appendcstring(value6, 365053u);
    value1 = value6;
    store<U32>(scratch2, 360, load<U32>(value1, 8));
    store<U64>(scratch2, 352, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value1, 8, 0u);
    value1 = scratch2 + 552u;
    initsignedtext(value1, value3);
    word2 = load<U32>(scratch2, 552);
    word3 = value1;
    value1 = load<U8>(scratch2, 563);
    value3 = S32(S8(value1)) < 0;
    word2 = value3 ? word2 : word3;
    word3 = load<U32>(scratch2, 556);
    value5 = appendtextbytes((scratch2 + 352u), word2, (value3 ? word3 : value1));
    value1 = value5;
    store<U32>(scratch2, 424, load<U32>(value1, 8));
    store<U64>(scratch2, 416, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value1, 8, 0u);
    word0 = load<U32>(scratch2, 420);
    value1 = load<U8>(scratch2, 427);
    value3 = S32(S8(value1)) < 0;
    value1 = value3 ? word0 : value1;
    word0 = value1;
    if (word0 >= 4294967280u) goto done6;
    value7 = load<U32>(scratch2, 416);
    if (value1 >= 11u) {
        value8 = (value1 + 16u) & 4294967280u;
        value10 = newblock(value8);
        store<U32>(scratch2, 488, (value8 | 2147483648u));
        store<U32>(scratch2, 480, value10);
        store<U32>(scratch2, 484, value1);
        goto done26;
    }
    store<U8>(scratch2, 491, value1);
    value10 = scratch2 + 480u;
    if (value1) {
    done26:;
        word0 = copymemory(value10, (value3 ? value7 : (scratch2 + 416u)), value1);
    }
    store<U8>((value1 + value10), 0u, 0u);
    store<U32>(scratch2, 336, load<U32>(scratch2, 484));
    store<U32>(scratch2, 339, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    value7 = load<U32>(scratch2, 480);
    value3 = allocblock(256u);
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value3, 12, load<U32>(value4, 12));
    store<U64>(value3, 4, load<U64>(value4, 4));
    store<U32>(value4, 12, 0u);
    store<U64>(value4, 4, 0ull);
    store<U32>(value3, 16, load<U32>(value4, 16));
    store<U64>(value3, 20, load<U64>(value4, 20));
    store<U32>(value3, 28, load<U32>(value4, 28));
    store<U32>(value4, 28, 0u);
    store<U64>(value4, 20, 0ull);
    store<U32>(value3, 32, load<U32>(value4, 32));
    store<U64>(value3, 36, load<U64>(value4, 36));
    store<U32>(value3, 44, load<U32>(value4, 44));
    store<U32>(value4, 44, 0u);
    store<U64>(value4, 36, 0ull);
    store<U32>(value3, 48, load<U32>(value4, 48));
    store<U64>(value3, 52, load<U64>(value4, 52));
    store<U32>(value3, 60, load<U32>(value4, 60));
    store<U32>(value4, 60, 0u);
    store<U64>(value4, 52, 0ull);
    store<U32>(value3, 64, load<U32>(value4, 64));
    store<U64>(value3, 68, load<U64>(value4, 68));
    store<U32>(value3, 76, load<U32>(value4, 76));
    store<U32>(value4, 76, 0u);
    store<U64>(value4, 68, 0ull);
    store<U32>(value3, 80, load<U32>(value4, 80));
    store<U64>(value3, 84, load<U64>(value4, 84));
    store<U32>(value3, 92, load<U32>(value4, 92));
    store<U32>(value4, 92, 0u);
    store<U64>(value4, 84, 0ull);
    store<U32>(value3, 96, load<U32>(value4, 96));
    store<U64>(value3, 100, load<U64>(value4, 100));
    store<U32>(value3, 108, load<U32>(value4, 108));
    store<U32>(value4, 108, 0u);
    store<U64>(value4, 100, 0ull);
    store<U32>(value3, 112, load<U32>(value4, 112));
    store<U32>(value3, 124, load<U32>(value4, 124));
    store<U64>(value3, 116, load<U64>(value4, 116));
    store<U64>(value4, 116, 0ull);
    store<U32>(value4, 124, 0u);
    freeblock(value4);
    store<U32>(value3, 132, value7);
    store<U32>(value3, 128, 9u);
    store<U32>(value3, 136, load<U32>(scratch2, 336));
    store<U32>(value3, 139, load<U32>(scratch2, 339));
    store<U8>(value3, 143, value1);
    textview{scratch2, 416}.release();
    textview{scratch2, 552}.release();
    textview{value5}.release();
    textview{value6}.release();
    store<U32>(scratch2, 144, 0u);
    value18 = browserdouble(4628454u, 303300u, (scratch2 + 144u));
    store<U32>(scratch2, 128, 0u);
    value19 = browserdouble(4628481u, 303300u, (scratch2 + 128u));
    store<U32>(scratch2, 112, 0u);
    value20 = browserdouble(4628508u, 303300u, (scratch2 + 112u));
    store<F64>(scratch2, 96, value18);
    value1 = scratch2 + 480u;
    word0 = recordwriters440(value1, 64u, 393163u, (scratch2 + 96u));
    store<F64>(scratch2, 80, value19);
    value4 = scratch2 + 416u;
    word0 = recordwriters440(value4, 64u, 393163u, (scratch2 + 80u));
    store<F64>(scratch2, 64, value20);
    value6 = scratch2 + 352u;
    word0 = recordwriters440(value6, 64u, 393163u, (scratch2 + 64u));
    value1 = textlength(value1);
    value4 = textlength(value4);
    value5 = textlength(value6);
    store<U8>(scratch2, 331, 3u);
    value1 = value1 + scratch2;
    store<U16>(scratch2, 320, U32(load<U16>(value1, 477)));
    store<U8>(scratch2, 322, U32(load<U8>(value1, 479)));
    store<U8>(scratch2, 323, 0u);
    store<U8>(scratch2, 315, 3u);
    value1 = scratch2 + value4;
    store<U16>(scratch2, 304, U32(load<U16>(value1, 413)));
    store<U8>(scratch2, 306, U32(load<U8>(value1, 415)));
    store<U8>(scratch2, 307, 0u);
    value6 = appendtextbytes((scratch2 + 320u), (scratch2 + 304u), 3u);
    value1 = value6;
    store<U32>(scratch2, 344, load<U32>(value1, 8));
    store<U64>(scratch2, 336, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value1, 8, 0u);
    store<U8>(scratch2, 299, 3u);
    value1 = scratch2 + value5;
    store<U16>(scratch2, 288, U32(load<U16>(value1, 349)));
    store<U8>(scratch2, 290, U32(load<U8>(value1, 351)));
    store<U8>(scratch2, 291, 0u);
    value4 = appendtextbytes((scratch2 + 336u), (scratch2 + 288u), 3u);
    value1 = value4;
    store<U32>(scratch2, 560, load<U32>(value1, 8));
    store<U64>(scratch2, 552, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value1, 8, 0u);
    word0 = load<U32>(scratch2, 556);
    value1 = load<U8>(scratch2, 563);
    value5 = S32(S8(value1)) < 0;
    value1 = value5 ? word0 : value1;
    word0 = value1;
    if (word0 >= 4294967280u) goto done6;
    value7 = load<U32>(scratch2, 552);
    if (value1 >= 11u) {
        value8 = (value1 + 16u) & 4294967280u;
        value10 = newblock(value8);
        store<U32>(scratch2, 576, (value8 | 2147483648u));
        store<U32>(scratch2, 568, value10);
        store<U32>(scratch2, 572, value1);
        goto done33;
    }
    store<U8>(scratch2, 579, value1);
    value10 = scratch2 + 568u;
    if (value1) {
    done33:;
        word0 = copymemory(value10, (value5 ? value7 : (scratch2 + 552u)), value1);
    }
    store<U8>((value1 + value10), 0u, 0u);
    store<U32>(scratch2, 584, load<U32>(scratch2, 572));
    store<U32>(scratch2, 587, load<U32>(scratch2, 575));
    value1 = U32(load<U8>(scratch2, 579));
    store<U32>(value3, 148, load<U32>(scratch2, 568));
    store<U32>(value3, 144, 10u);
    store<U32>(value3, 155, load<U32>(scratch2, 587));
    store<U32>(value3, 152, load<U32>(scratch2, 584));
    store<U8>(value3, 159, value1);
    textview{scratch2, 552}.release();
    textview{scratch2, 288}.release();
    textview{value4}.release();
    textview{scratch2, 304}.release();
    if (S32(load<S8>(scratch2, 331)) < 0) {
        freeblock(load<U32>(value6, 0));
    }
    store<U32>(scratch2, 48, 0u);
    value6 = browserint(4628535u, 303300u, (scratch2 + 48u));
    value4 = textlength(value6);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done41;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done41:;
        word0 = copymemory(value1, value6, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(scratch2, 416, load<U32>(scratch2, 484));
    store<U32>(scratch2, 419, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 164, load<U32>(scratch2, 480));
    store<U32>(value3, 160, 11u);
    store<U32>(value3, 171, load<U32>(scratch2, 419));
    store<U32>(value3, 168, load<U32>(scratch2, 416));
    store<U8>(value3, 175, value1);
    freeblock(value6);
    store<U32>(scratch2, 32, 0u);
    value6 = browserint(4628636u, 303300u, (scratch2 + 32u));
    value4 = textlength(value6);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done44;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done44:;
        word0 = copymemory(value1, value6, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(scratch2, 416, load<U32>(scratch2, 484));
    store<U32>(scratch2, 419, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 180, load<U32>(scratch2, 480));
    store<U32>(value3, 176, 12u);
    store<U32>(value3, 187, load<U32>(scratch2, 419));
    store<U32>(value3, 184, load<U32>(scratch2, 416));
    store<U8>(value3, 191, value1);
    freeblock(value6);
    store<U32>(scratch2, 16, 0u);
    value6 = browserint(4629010u, 303300u, (scratch2 + 16u));
    value4 = textlength(value6);
    if (value4) {
        value1 = recordreaders492(value6, 10u, value4);
        word0 = value1 ? (value1 - value6) : 4294967295u;
        goto done46;
    }
    word0 = 4294967295u;
done46:;
    value7 = word0;
    value1 = U32(value4 < value7) ? value4 : value7;
    word0 = value1;
    if (word0 >= 4294967280u) goto done6;
    if (value1 >= 11u) {
        value8 = (value1 + 16u) & 4294967280u;
        value5 = newblock(value8);
        store<U32>(scratch2, 488, (value8 | 2147483648u));
        store<U32>(scratch2, 480, value5);
        store<U32>(scratch2, 484, value1);
        goto done48;
    }
    store<U8>(scratch2, 491, value1);
    value5 = scratch2 + 480u;
    if (value1) {
    done48:;
        word0 = copymemory(value5, value6, value1);
    }
    store<U8>((value1 + value5), 0u, 0u);
    store<U32>(scratch2, 416, load<U32>(scratch2, 484));
    store<U32>(scratch2, 419, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 196, load<U32>(scratch2, 480));
    value8 = 13u;
    store<U32>(value3, 192, 13u);
    store<U32>(value3, 203, load<U32>(scratch2, 419));
    store<U32>(value3, 200, load<U32>(scratch2, 416));
    store<U8>(value3, 207, value1);
    word0 = 0u;
    if (value7 == 4294967295u) goto done50;
    value1 = value7 + 1u;
    value5 = value4 - value1;
    value11 = value1 + value6;
    word0 = value5;
    if (value1 == value4) {
        word1 = 4294967295u;
        goto done51;
    }
    value1 = recordreaders492(value11, 10u, value5);
    word1 = value1 ? (value1 - value11) : 4294967295u;
done51:;
    value4 = word1;
    value1 = U32(value4 > value5) ? word0 : word1;
    word0 = value1;
    if (word0 >= 4294967280u) goto done6;
    if (value1 >= 11u) {
        value8 = (value1 + 16u) & 4294967280u;
        value7 = newblock(value8);
        store<U32>(scratch2, 488, (value8 | 2147483648u));
        store<U32>(scratch2, 480, value7);
        store<U32>(scratch2, 484, value1);
        goto done53;
    }
    store<U8>(scratch2, 491, value1);
    value7 = scratch2 + 480u;
    if (value1) {
    done53:;
        word0 = copymemory(value7, value11, value1);
    }
    store<U8>((value1 + value7), 0u, 0u);
    store<U32>(scratch2, 416, load<U32>(scratch2, 484));
    store<U32>(scratch2, 419, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 212, load<U32>(scratch2, 480));
    value8 = 14u;
    store<U32>(value3, 208, 14u);
    store<U32>(value3, 219, load<U32>(scratch2, 419));
    store<U32>(value3, 216, load<U32>(scratch2, 416));
    store<U8>(value3, 223, value1);
    word0 = 0u;
    if (value4 == 4294967295u) goto done50;
    ++value4;
    value1 = value5 - value4;
    value7 = value4 + value11;
    word0 = value1;
    if (value4 == value5) {
        word1 = 4294967295u;
        goto done55;
    }
    value4 = recordreaders492(value7, 10u, value1);
    word1 = value4 ? (value4 - value7) : 4294967295u;
done55:;
    value4 = word1;
    value4 = U32(value1 < value4) ? word0 : word1;
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value5);
        store<U32>(scratch2, 488, (value5 | 2147483648u));
        store<U32>(scratch2, 480, value1);
        store<U32>(scratch2, 484, value4);
        goto done57;
    }
    store<U8>(scratch2, 491, value4);
    value1 = scratch2 + 480u;
    if (value4) {
    done57:;
        word0 = copymemory(value1, value7, value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(scratch2, 416, load<U32>(scratch2, 484));
    store<U32>(scratch2, 419, load<U32>(scratch2, 487));
    value1 = U32(load<U8>(scratch2, 491));
    store<U32>(value3, 228, load<U32>(scratch2, 480));
    value8 = 15u;
    store<U32>(value3, 224, 15u);
    store<U32>(value3, 235, load<U32>(scratch2, 419));
    store<U32>(value3, 232, load<U32>(scratch2, 416));
    store<U8>(value3, 239, value1);
    word0 = 1u;
done50:;
    value5 = word0;
    freeblock(value6);
    store<F64>(scratch2, 0, load<F64>(6236064u, 0));
    value1 = scratch2 + 480u;
    word0 = recordwriters440(value1, 64u, 393227u, scratch2);
    value4 = textlength(value1);
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    if (value4 >= 11u) {
        value6 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value6);
        store<U32>(scratch2, 424, (value6 | 2147483648u));
        store<U32>(scratch2, 416, value1);
        store<U32>(scratch2, 420, value4);
        goto done60;
    }
    store<U8>(scratch2, 427, value4);
    value1 = scratch2 + 416u;
    if (value4) {
    done60:;
        word0 = copymemory(value1, (scratch2 + 480u), value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(scratch2, 352, load<U32>(scratch2, 420));
    store<U32>(scratch2, 355, load<U32>(scratch2, 423));
    value6 = U32(load<U8>(scratch2, 427));
    value4 = value3 + (value8 << 4);
    store<U32>(value4, 4, load<U32>(scratch2, 416));
    value1 = 16u;
    store<U32>(value4, 0, 16u);
    store<U32>(value4, 11, load<U32>(scratch2, 355));
    store<U32>(value4, 8, load<U32>(scratch2, 352));
    store<U8>(value4, 15, value6);
    value6 = value8 + 1u;
    paths2360((scratch2 + 480u));
    paths2360((scratch2 + 416u));
    value21 = load<U64>(scratch2, 480);
    if (value21 != load<U64>(scratch2, 416)) goto done63;
    value22 = load<U64>(scratch2, 488);
    if (value22 != load<U64>(scratch2, 424)) goto done63;
    recordwriters2359((scratch2 + 568u), value21);
    word0 = load<U32>(scratch2, 572);
    value1 = load<U8>(scratch2, 579);
    value7 = S32(S8(value1)) < 0;
    value4 = value7 ? word0 : value1;
    word0 = value4;
    if (word0 >= 4294967280u) goto done6;
    value11 = load<U32>(scratch2, 568);
    if (value4 >= 11u) {
        value12 = (value4 + 16u) & 4294967280u;
        value1 = newblock(value12);
        store<U32>(scratch2, 360, (value12 | 2147483648u));
        store<U32>(scratch2, 352, value1);
        store<U32>(scratch2, 356, value4);
        goto done65;
    }
    store<U8>(scratch2, 363, value4);
    value1 = scratch2 + 352u;
    if (value4) {
    done65:;
        word0 = copymemory(value1, (value7 ? value11 : (scratch2 + 568u)), value4);
    }
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(scratch2, 552, load<U32>(scratch2, 356));
    store<U32>(scratch2, 555, load<U32>(scratch2, 359));
    value1 = 16u;
    value12 = U32(load<U8>(scratch2, 363));
    value10 = load<U32>(scratch2, 352);
    if (!value5) {
        value4 = value3;
        goto done67;
    }
    value14 = value6 & 30u;
    value17 = value6 & 1u;
    value4 = allocblock(512u);
    value11 = 0u;
    do {
        value5 = value13 << 4;
        value7 = value4 + value5;
        value1 = value3 + value5;
        store<U32>(value7, 0, load<U32>(value1, 0));
        store<U32>(value7, 12, load<U32>(value1, 12));
        store<U64>(value7, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
        value1 = value5 | 16u;
        value5 = value4 + value1;
        value1 = value1 + value3;
        store<U32>(value5, 0, load<U32>(value1, 0));
        store<U32>(value5, 12, load<U32>(value1, 12));
        store<U64>(value5, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
        value13 = value13 + 2u;
        value11 = value11 + 2u;
        word0 = value11;
    } while (word0 != value14);
    if (value17) {
        value1 = value13 << 4;
        value5 = value4 + value1;
        value1 = value1 + value3;
        store<U32>(value5, 0, load<U32>(value1, 0));
        store<U32>(value5, 12, load<U32>(value1, 12));
        store<U64>(value5, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
    }
    freeblock(value3);
    value1 = 32u;
done67:;
    value3 = value4 + (value6 << 4);
    store<U32>(value3, 4, value10);
    store<U32>(value3, 0, 17u);
    store<U32>(value3, 8, load<U32>(scratch2, 552));
    store<U32>(value3, 11, load<U32>(scratch2, 555));
    store<U8>(value3, 15, value12);
    textview{scratch2, 568}.release();
    recordwriters2359((scratch2 + 568u), value22);
    word0 = load<U32>(scratch2, 572);
    value3 = load<U8>(scratch2, 579);
    value6 = S32(S8(value3)) < 0;
    value3 = value6 ? word0 : value3;
    word0 = value3;
    if (word0 >= 4294967280u) goto done6;
    value5 = load<U32>(scratch2, 568);
    if (value3 >= 11u) {
        value7 = (value3 + 16u) & 4294967280u;
        value13 = newblock(value7);
        store<U32>(scratch2, 360, (value7 | 2147483648u));
        store<U32>(scratch2, 352, value13);
        store<U32>(scratch2, 356, value3);
        goto done73;
    }
    store<U8>(scratch2, 363, value3);
    value13 = scratch2 + 352u;
    if (value3) {
    done73:;
        word0 = copymemory(value13, (value6 ? value5 : (scratch2 + 568u)), value3);
    }
    value7 = value8 + 2u;
    store<U8>((value3 + value13), 0u, 0u);
    store<U32>(scratch2, 552, load<U32>(scratch2, 356));
    store<U32>(scratch2, 555, load<U32>(scratch2, 359));
    value12 = U32(load<U8>(scratch2, 363));
    value10 = load<U32>(scratch2, 352);
    value13 = value8 + 3u;
    word0 = value13;
    if (word0 <= value1) {
        value6 = value4;
        goto done75;
    }
    do {
        value3 = value1;
        value1 = value3 << 1;
        word0 = value1;
    } while (word0 < value13);
    value14 = value7 & 30u;
    value17 = value8 & 1u;
    value6 = allocblock((value3 << 5));
    value1 = 0u;
    value5 = 0u;
    do {
        value8 = value1 << 4;
        value11 = value6 + value8;
        value3 = value4 + value8;
        store<U32>(value11, 0, load<U32>(value3, 0));
        store<U32>(value11, 12, load<U32>(value3, 12));
        store<U64>(value11, 4, load<U64>(value3, 4));
        store<U32>(value3, 12, 0u);
        store<U64>(value3, 4, 0ull);
        value3 = value8 | 16u;
        value8 = value6 + value3;
        value3 = value3 + value4;
        store<U32>(value8, 0, load<U32>(value3, 0));
        store<U32>(value8, 12, load<U32>(value3, 12));
        store<U64>(value8, 4, load<U64>(value3, 4));
        store<U32>(value3, 12, 0u);
        store<U64>(value3, 4, 0ull);
        value1 = value1 + 2u;
        value5 = value5 + 2u;
        word0 = value5;
    } while (word0 != value14);
    if (value17) {
        value1 = value1 << 4;
        value3 = value6 + value1;
        value1 = value1 + value4;
        store<U32>(value3, 0, load<U32>(value1, 0));
        store<U32>(value3, 12, load<U32>(value1, 12));
        store<U64>(value3, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
    }
    freeblock(value4);
done75:;
    value1 = value6 + (value7 << 4);
    store<U32>(value1, 4, value10);
    store<U32>(value1, 0, 18u);
    store<U32>(value1, 8, load<U32>(scratch2, 552));
    store<U32>(value1, 11, load<U32>(scratch2, 555));
    store<U8>(value1, 15, value12);
    if (S32(load<S8>(scratch2, 579)) >= 0) goto done62;
    freeblock(load<U32>(scratch2, 568));
    goto done62;
done63:;
    if (!value5) {
        value4 = value3;
        goto done80;
    }
    value12 = value6 & 30u;
    value10 = value6 & 1u;
    value4 = allocblock(512u);
    value11 = 0u;
    do {
        value5 = value13 << 4;
        value7 = value4 + value5;
        value1 = value3 + value5;
        store<U32>(value7, 0, load<U32>(value1, 0));
        store<U32>(value7, 12, load<U32>(value1, 12));
        store<U64>(value7, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
        value1 = value5 | 16u;
        value5 = value4 + value1;
        value1 = value1 + value3;
        store<U32>(value5, 0, load<U32>(value1, 0));
        store<U32>(value5, 12, load<U32>(value1, 12));
        store<U64>(value5, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
        value13 = value13 + 2u;
        value11 = value11 + 2u;
        word0 = value11;
    } while (word0 != value12);
    if (value10) {
        value1 = value13 << 4;
        value5 = value4 + value1;
        value1 = value1 + value3;
        store<U32>(value5, 0, load<U32>(value1, 0));
        store<U32>(value5, 12, load<U32>(value1, 12));
        store<U64>(value5, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
    }
    freeblock(value3);
    value1 = 32u;
done80:;
    value7 = value8 + 2u;
    value3 = value4 + (value6 << 4);
    store<U64>(value3, 0, 206158430225ull);
    store<U32>(value3, 8, load<U32>(scratch2, 352));
    store<U32>(value3, 11, load<U32>(scratch2, 355));
    store<U8>(value3, 15, 1u);
    value13 = value8 + 3u;
    word0 = value13;
    if (word0 <= value1) {
        value6 = value4;
        goto done84;
    }
    do {
        value3 = value1;
        value1 = value3 << 1;
        word0 = value1;
    } while (word0 < value13);
    value12 = value7 & 30u;
    value10 = value8 & 1u;
    value6 = allocblock((value3 << 5));
    value1 = 0u;
    value5 = 0u;
    do {
        value8 = value1 << 4;
        value11 = value6 + value8;
        value3 = value4 + value8;
        store<U32>(value11, 0, load<U32>(value3, 0));
        store<U32>(value11, 12, load<U32>(value3, 12));
        store<U64>(value11, 4, load<U64>(value3, 4));
        store<U32>(value3, 12, 0u);
        store<U64>(value3, 4, 0ull);
        value3 = value8 | 16u;
        value8 = value6 + value3;
        value3 = value3 + value4;
        store<U32>(value8, 0, load<U32>(value3, 0));
        store<U32>(value8, 12, load<U32>(value3, 12));
        store<U64>(value8, 4, load<U64>(value3, 4));
        store<U32>(value3, 12, 0u);
        store<U64>(value3, 4, 0ull);
        value1 = value1 + 2u;
        value5 = value5 + 2u;
        word0 = value5;
    } while (word0 != value12);
    if (value10) {
        value1 = value1 << 4;
        value3 = value6 + value1;
        value1 = value1 + value4;
        store<U32>(value3, 0, load<U32>(value1, 0));
        store<U32>(value3, 12, load<U32>(value1, 12));
        store<U64>(value3, 4, load<U64>(value1, 4));
        store<U32>(value1, 12, 0u);
        store<U64>(value1, 4, 0ull);
    }
    freeblock(value4);
done84:;
    value1 = value6 + (value7 << 4);
    store<U64>(value1, 0, 206158430226ull);
    store<U32>(value1, 8, load<U32>(scratch2, 352));
    store<U32>(value1, 11, load<U32>(scratch2, 355));
    store<U8>(value1, 15, 1u);
done62:;
    value17 = value6 + (value13 << 4);
    value5 = 0u;
    value1 = 0u;
    value10 = 0u;
    value11 = value6;
    do {
        value3 = load<U32>(value11, 0);
        value4 = 0u;
        do {
            value7 = value3 > 127u;
            store<U8>(((scratch2 + 480u) + value4), 0u, ((value3 & 127u) | (value7 << 7)));
            ++value4;
            value3 = value3 >> 7;
        } while (value7);
        value8 = value11 + 4u;
        value14 = value4 + value10;
        word0 = value14;
        if (word0 <= value1) {
            value7 = value5;
            goto done91;
        }
        value3 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value14);
        value7 = allocblock(value1);
        word0 = copymemory(value7, value5, value10);
        freeblock(value5);
    done91:;
        word0 = copymemory((value7 + value10), (scratch2 + 480u), value4);
        value4 = 0u;
        word0 = load<U32>(value11, 4);
        value3 = load<U8>(value11, 15);
        value5 = S32(S8(value3)) < 0;
        value12 = value5 ? word0 : value8;
        word0 = load<U32>(value11, 8);
        value5 = value5 ? word0 : value3;
        if (value5) {
            value8 = value5 + value12;
            value3 = value12;
            do {
                ++value4;
                if (!load<U8>(value3, 0)) {
                    value10 = value4 + value14;
                    word0 = value10;
                    if (word0 <= value1) {
                        word0 = copymemory((value7 + value14), value12, value4);
                        value5 = value7;
                        goto done94;
                    }
                    value3 = value1 ? (value1 << 1) : 64u;
                    do {
                        value1 = value3;
                        value3 = value1 << 1;
                    } while (value1 < value10);
                    value5 = allocblock(value1);
                    value3 = copymemory(value5, value7, value14);
                    freeblock(value7);
                    word0 = copymemory((value3 + value14), value12, value4);
                    goto done94;
                }
                ++value3;
                word0 = value3;
            } while (word0 != value8);
        }
        value4 = value5 + value14;
        word0 = value4;
        if (word0 <= value1) {
            value8 = value7;
            goto done100;
        }
        value3 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value4);
        value8 = allocblock(value1);
        word0 = copymemory(value8, value7, value14);
        freeblock(value7);
    done100:;
        word0 = copymemory((value8 + value14), value12, value5);
        value10 = value4 + 1u;
        word0 = value10;
        if (word0 <= value1) {
            value5 = value8;
            goto done103;
        }
        value3 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value10);
        value5 = allocblock(value1);
        word0 = copymemory(value5, value8, value4);
        freeblock(value8);
    done103:;
        store<U8>((value4 + value5), 0u, 0u);
    done94:;
        value11 = value11 + 16u;
        word0 = value11;
    } while (word0 != value17);
    store<U32>(4643588u, 0, value5);
    store<U32>(4643584u, 0, value10);
    if (!value10) goto done106;
    value3 = 673720360u;
    if ((value10 - 1u) >= 3u) {
        value1 = value10 & 4294967292u;
        value4 = 0u;
        do {
            store<U8>(value5, 0, (U32(load<U8>(value5, 0)) ^ (value3 >> 8)));
            value3 = (value3 * 1103515245u) + 12345u;
            store<U8>(value5, 1, (U32(load<U8>(value5, 1)) ^ (value3 >> 8)));
            value3 = (value3 * 1103515245u) + 12345u;
            store<U8>(value5, 2, (U32(load<U8>(value5, 2)) ^ (value3 >> 8)));
            value3 = (value3 * 1103515245u) + 12345u;
            store<U8>(value5, 3, (U32(load<U8>(value5, 3)) ^ (value3 >> 8)));
            value5 = value5 + 4u;
            value3 = ((value3 * 1103515245u) + 12345u) & 2147483647u;
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 != value1);
    }
    value1 = value10 & 3u;
    word0 = value1;
    if (!word0) goto done106;
    value4 = 0u;
    do {
        store<U8>(value5, 0, (U32(load<U8>(value5, 0)) ^ (value3 >> 8)));
        ++value5;
        value3 = ((value3 * 1103515245u) + 12345u) & 2147483647u;
        ++value4;
        word0 = value4;
    } while (word0 != value1);
done106:;
    value1 = value6 + (value13 << 4);
    value3 = value6;
    do {
        textview{value3, 4}.release();
        value3 = value3 + 16u;
        word0 = value3;
    } while (word0 != value1);
    freeblock(value6);
    clientmem::popframe(scratch2, 592);
    goto done5;
done6:;
    abortapp();
    __builtin_trap();
done5:;
    store<U8>(4643592u, 0, 1u);
branch4:;
    value4 = load<U32>(4643584u, 0);
    word0 = value4;
    if (!word0) {
        value4 = 0u;
        goto done112;
    }
    value3 = 64u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value4);
    value16 = allocblock(value1);
    value1 = load<U32>(4643588u, 0);
    value3 = 0u;
    if ((value4 - 1u) >= 3u) {
        value6 = value4 & 4294967292u;
        do {
            store<U8>((value3 + value16), 0u, U32(load<U8>((value1 + value3), 0u)));
            value5 = value3 | 1u;
            store<U8>((value16 + value5), 0u, U32(load<U8>((value1 + value5), 0u)));
            value5 = value3 | 2u;
            store<U8>((value16 + value5), 0u, U32(load<U8>((value1 + value5), 0u)));
            value5 = value3 | 3u;
            store<U8>((value16 + value5), 0u, U32(load<U8>((value1 + value5), 0u)));
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value6);
    }
    value6 = value4 & 3u;
    word0 = value6;
    if (!word0) goto done112;
    do {
        store<U8>((value3 + value16), 0u, U32(load<U8>((value1 + value3), 0u)));
        ++value3;
        ++value9;
        word0 = value9;
    } while (word0 != value6);
done112:;
    value1 = 0u;
    value18 = browsercall39() / 1000.0;
    magnitude = __builtin_fabs(value18);
    if (magnitude < 9.223372036854776e+18) {
        wide0 = __builtin_wasm_trunc_s_i64_f64(value18);
        goto done118;
    }
    wide0 = 9223372036854775808ull;
done118:;
    value21 = wide0;
    store<U32>(frame, 0, 0u);
    value8 = browserint(4614082u, 303300u, frame);
    value7 = load<U32>((input - 26905u), 0u);
    value5 = newblock(28u);
    store<U32>(value5, 12, 0u);
    store<U32>(value5, 0, 4429636u);
    store<U64>(value5, 4, 0ull);
    value6 = allocblock(64u);
    store<U32>(value5, 24, value6);
    store<U32>(value5, 20, 64u);
    store<U8>(value6, 0, 9u);
    store<U32>(value5, 16, 1u);
    value3 = value4;
    do {
        value9 = value1;
        input = value3 > 127u;
        store<U8>((value9 + (frame + 24u)), 0u, ((value3 & 127u) | (input << 7)));
        ++value1;
        value3 = value3 >> 7;
    } while (input);
    input = value9 + 2u;
    if (value9 < 63u) {
        value9 = value6;
        goto done121;
    }
    value9 = 128u;
    do {
        value3 = value9;
        value9 = value3 << 1;
    } while (input > value3);
    value9 = allocblock(value3);
    store<U8>(value9, 0, U32(load<U8>(value6, 0)));
    freeblock(value6);
    store<U32>(value5, 24, value9);
    store<U32>(value5, 20, value3);
done121:;
    word0 = copymemory((value9 + 1u), (frame + 24u), value1);
    store<U32>(value5, 16, input);
    if (!value4) {
        value9 = input;
        goto done124;
    }
    value11 = value4 + value16;
    value4 = value16;
    do {
        value12 = U32(load<U8>(value4, 0));
        if (load<U32>(value5, 12)) {
            store<U32>(value5, 12, 0u);
        }
        value1 = load<U32>(value5, 20);
        word0 = value1;
        value9 = input + 1u;
        word1 = value9;
        if (word0 >= word1) {
            value1 = load<U32>(value5, 24);
            goto done128;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value3 < value9);
        value6 = load<U32>(value5, 24);
        value1 = allocblock(value3);
        copydest = copymemory(value1, value6, input);
        freeblock(value6);
        store<U32>(value5, 24, copydest);
        store<U32>(value5, 20, value3);
    done128:;
        store<U8>((input + value1), 0u, value12);
        store<U32>(value5, 16, value9);
        input = value9;
        ++value4;
        word0 = value4;
    } while (word0 != value11);
done124:;
    word0 = value5;
    input = load<U32>(value5, 12);
    word1 = input;
    if (!word1) {
        input = load<U32>(value5, 20);
        word1 = input;
        value3 = value9 + 1u;
        word2 = value3;
        if (word1 >= word2) {
            value1 = load<U32>(value5, 24);
            goto done133;
        }
        value1 = input ? (input << 1) : 64u;
        do {
            input = value1;
            value1 = input << 1;
        } while (input < value3);
        value4 = load<U32>(value5, 24);
        value1 = allocblock(input);
        copydest2 = copymemory(value1, value4, value9);
        freeblock(value4);
        store<U32>(value5, 24, copydest2);
        store<U32>(value5, 20, input);
    done133:;
        store<U8>((value1 + value9), 0u, 1u);
        store<U32>(value5, 16, value3);
        word1 = 1u;
        goto done131;
    }
    value1 = (load<U32>(value5, 24) + value9) - 1u;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (1u << (input & 31))));
    input = load<U32>(value5, 12) + 1u;
    word1 = U32(input == 8u) ? 0u : input;
done131:;
    input = word1;
    store<U32>(word0, 12, word1);
    value1 = value8 << 16;
    value3 = U32(S32(value1) >> (15 & 31)) ^ U32(S32(value1) >> (31 & 31));
    value1 = 0u;
    do {
        value4 = value3 > 127u;
        store<U8>(((frame + 24u) + value1), 0u, ((value3 & 127u) | (value4 << 7)));
        ++value1;
        value3 = value3 >> 7;
    } while (value4);
    if (input) {
        store<U32>(value5, 12, 0u);
    }
    input = load<U32>(value5, 20);
    word0 = input;
    value4 = load<U32>(value5, 16);
    value3 = value4 + value1;
    word1 = value3;
    if (word0 >= word1) {
        value9 = load<U32>(value5, 24);
        goto done138;
    }
    value9 = input ? (input << 1) : 64u;
    do {
        input = value9;
        value9 = input << 1;
    } while (input < value3);
    value6 = load<U32>(value5, 24);
    value9 = allocblock(input);
    value8 = copymemory(value9, value6, value4);
    freeblock(value6);
    store<U32>(value5, 24, value8);
    store<U32>(value5, 20, input);
done138:;
    word0 = copymemory((value4 + value9), (frame + 24u), value1);
    store<U32>(value5, 16, value3);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
    }
    value18 = F64(S64(value21));
    input = load<U32>(value5, 20);
    word0 = input;
    value4 = value3 + 8u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(value5, 24);
        goto done142;
    }
    value1 = input ? (input << 1) : 64u;
    do {
        input = value1;
        value1 = input << 1;
    } while (input < value4);
    value9 = load<U32>(value5, 24);
    value1 = allocblock(input);
    copydest3 = copymemory(value1, value9, value3);
    freeblock(value9);
    store<U32>(value5, 24, copydest3);
    store<U32>(value5, 20, input);
done142:;
    store<F64>((value1 + value3), 0u, value18);
    store<U32>(value5, 16, value4);
    value11 = load<U32>(value7, 1420);
    store<U32>(value7, 1420, (value11 + 1u));
    input = load<U32>((value7 + 1412u), 0u);
    word0 = input;
    value12 = load<U32>(value7, 1408);
    value9 = value12 + 1u;
    word1 = value9;
    if (word0 < word1) {
        value3 = input ? (input << 1) : 4u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value9);
        value6 = load<U32>((value7 + 1416u), 0u);
        value8 = allocblock((value1 << 4));
        if (load<U32>(value7, 1408)) {
            input = 0u;
            do {
                value3 = input << 4;
                value4 = value8 + value3;
                value3 = value3 + value6;
                store<U32>(value4, 0, load<U32>(value3, 0));
                store<U32>(value4, 4, load<U32>(value3, 4));
                store<U32>(value4, 8, load<U32>(value3, 8));
                store<U64>(value3, 4, 0ull);
                store<U8>(value4, 12, U32(load<U8>(value3, 12)));
                indirect534(value3);
                ++input;
                word0 = input;
            } while (word0 < load<U32>(value7, 1408));
        }
        freeblock(value6);
        store<U32>(value7, 1416, value8);
        store<U32>(value7, 1412, value1);
    }
    input = (load<U32>((value7 + 1416u), 0u)) + (value12 << 4);
    store<U32>(input, 4, (value5 + 12u));
    store<U32>(input, 0, value11);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value5);
    store<U32>(value7, 1408, value9);
    freeblock(value16);
branch3:;
    clientmem::popframe(frame, 32);
}

// 原函式 2429
U32 strings2429(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest6;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    U32 copydest7;
    U32 copydest8;
    U32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    U32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    U32 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 value45 = 0, value46 = 0, value47 = 0, value48 = 0, value49 = 0, value50 = 0;
    U32 value51 = 0, value52 = 0, value53 = 0, value54 = 0, value55 = 0, value56 = 0;
    U32 value57 = 0, value58 = 0, value59 = 0, value60 = 0, value61 = 0, value62 = 0;
    U32 value63 = 0, value64 = 0, value65 = 0, value66 = 0, value67 = 0, value68 = 0;
    U32 value69 = 0, value70 = 0, value71 = 0, value72 = 0, value73 = 0, value74 = 0;
    U32 value75 = 0, value76 = 0, value77 = 0, value78 = 0, value79 = 0, value80 = 0;
    U32 value81 = 0, value82 = 0, value83 = 0, value84 = 0, value85 = 0, value86 = 0;
    U32 value87 = 0, value88 = 0, value89 = 0, value90 = 0, value91 = 0, value92 = 0;
    U32 value93 = 0, value94 = 0, value95 = 0, value96 = 0, value97 = 0, value98 = 0;
    U32 value99 = 0, value100 = 0, value101 = 0, value102 = 0, value103 = 0, value104 = 0;
    U32 value105 = 0, value106 = 0, value107 = 0, value108 = 0, value109 = 0, value110 = 0;
    U32 value111 = 0, value112 = 0, value113 = 0, value114 = 0, value115 = 0, value116 = 0;
    U32 value117 = 0, value118 = 0, value119 = 0, value120 = 0, value121 = 0, value122 = 0;
    U32 value123 = 0, value124 = 0, value125 = 0, value126 = 0, value127 = 0, value128 = 0;
    U32 value129 = 0, value130 = 0, value131 = 0, value132 = 0, value133 = 0, value134 = 0;
    U32 value135 = 0, value136 = 0, value137 = 0, value138 = 0, value139 = 0, value140 = 0;
    U32 value141 = 0, value142 = 0, value143 = 0, value144 = 0, value145 = 0, value146 = 0;
    U32 value147 = 0, value148 = 0, value149 = 0, value150 = 0, value151 = 0, value152 = 0;
    U32 value153 = 0, value154 = 0, value155 = 0, value156 = 0, value157 = 0, value158 = 0;
    U32 value159 = 0, value160 = 0, value161 = 0, value162 = 0, value163 = 0, value164 = 0;
    U32 word0, word1, word2, word3;
    F64 value165 = 0, decimal0;
    F32 value166 = 0, value167 = 0;
    U64 value168 = 0;
    frame = clientmem::pushframe(243632);
    value4 = load<U8>(arg2, 1);
    value10 = arg1 + (value4 << 6);
    value7 = value10 + 504u;
    if (!load<U8>(value10, 560)) goto done4;
    if (U32(load<U8>(value7, 0)) != value4) goto done4;
    decimal0 = load<F64>(value7, 8);
    if (decimal0 != load<F64>(arg3, 0)) goto done4;
    word0 = load<U32>(value7, 16);
    if (word0 != load<U32>(arg3, 8)) goto done4;
    word0 = load<U8>(value7, 20);
    if (word0 != U32(load<U8>(arg3, 12))) goto done4;
    word0 = load<U8>(value7, 21);
    if (word0 != U32(load<U8>(arg3, 13))) goto done4;
    value4 = U32(load<U8>(arg3, 15));
    value10 = load<U8>(value7, 23);
    if (!value10) goto done6;
    if (!value4) goto done6;
    word0 = load<U8>(value7, 22);
    if (!(word0 == U32(load<U8>(arg3, 14)))) {
        goto done4;
    done6:;
        if (U32(value10 != 0u) ^ U32(value4 != 0u)) goto done4;
    }
    word0 = load<U8>(value7, 24);
    if (word0 != U32(load<U8>(arg3, 16))) goto done4;
    word0 = load<U8>(value7, 32);
    word1 = load<U8>(5774226u, 0);
    if (word0 == U32((word1 | U32(load<U8>(5774230u, 0))) != 0u)) goto done3;
done4:;
    value131 = U32(load<U16>(arg2, 0));
    store<U64>(frame, 95, load<U64>(arg3, 8));
    store<U8>(frame, 103, U32(load<U8>(arg3, 16)));
    store<U64>(frame, 87, load<U64>(arg3, 0));
    value148 = U32(load<U8>(5774226u, 0));
    value149 = U32(load<U8>(5774230u, 0));
    store<U16>(frame, 121336, value131);
    store<U8>(frame, 121338, U32(load<U8>(arg3, 16)));
    word0 = frame + 161792u;
    word2 = load<U32>(arg1, 144);
    value132 = reinterpret_cast<U32(*)(U32)>(word2)((frame + 121336u));
    word1 = value132;
    word2 = arg1;
    word3 = load<U32>(value132, 0);
    word3 = load<U32>(word3, 32);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg2 = frame + 161804u;
    value150 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    value151 = frame + 161800u;
    value152 = load<U32>(value151, 0);
    value153 = load<U32>(frame, 161796);
    store<U64>(frame, 161796, 0ull);
    value154 = U32(load<U8>(frame, 161792));
    freeblock(0u);
    store<U8>(frame, 121328, 0u);
    store<U8>(frame, 120984, 0u);
    store<U8>(frame, 81008, 0u);
    store<U32>(frame, 120980, 0u);
    value97 = value131 >> 8;
    arg2 = load<U8>(arg1, 8);
    if (!arg2) goto branch7;
    value41 = arg1 + 16u;
    value155 = value41 + (arg2 << 4);
    value139 = U32(U32(value97 > 6u) ? 9u : (value97 ? value97 : 1u));
    value156 = frame + 121688u;
    value100 = frame + 121664u;
    value42 = frame + 121652u;
    value43 = frame + 121632u;
    value44 = frame + 121604u;
    value24 = frame + 121560u;
    value101 = frame + 121536u;
    value45 = frame + 121524u;
    value46 = frame + 121504u;
    value102 = frame + 121484u;
    value47 = frame + 121472u;
    value48 = frame + 121452u;
    value103 = frame + 121440u;
    value104 = frame + 121424u;
    value49 = frame + 121412u;
    value50 = frame + 121392u;
    value51 = frame + 121380u;
    value25 = (frame + 121344u) | 4u;
    value157 = frame + 40896u;
    value105 = frame + 40872u;
    value52 = frame + 40860u;
    value53 = frame + 40840u;
    value54 = frame + 40812u;
    value26 = frame + 40768u;
    value106 = frame + 40744u;
    value55 = frame + 40732u;
    value56 = frame + 40712u;
    value107 = frame + 40692u;
    value57 = frame + 40680u;
    value58 = frame + 40660u;
    value108 = frame + 40648u;
    value109 = frame + 40632u;
    value59 = frame + 40620u;
    value60 = frame + 40600u;
    value61 = frame + 40588u;
    value27 = (frame + 40552u) | 4u;
    value158 = frame + 448u;
    value62 = frame + 140u;
    value28 = (frame + 104u) | 4u;
    value140 = frame + 242720u;
    value141 = frame + 242712u;
    value98 = frame + 242708u;
    value63 = frame + 243580u;
    value159 = frame + 243568u;
    value29 = frame + 243536u;
    value110 = frame + 243512u;
    value64 = frame + 243500u;
    value65 = frame + 243480u;
    value111 = frame + 243460u;
    value66 = frame + 243448u;
    value67 = frame + 243428u;
    value112 = frame + 243416u;
    value113 = frame + 243400u;
    value68 = frame + 243388u;
    value69 = frame + 243368u;
    value70 = frame + 243356u;
    value30 = (frame + 243320u) | 4u;
    value16 = frame + 121600u;
    value142 = frame + 121588u;
    value12 = frame + 121556u;
    value31 = frame + 121532u;
    value17 = frame + 121520u;
    value18 = frame + 121500u;
    value32 = frame + 121480u;
    value19 = frame + 121468u;
    value20 = frame + 121448u;
    value33 = frame + 121436u;
    value34 = frame + 121420u;
    value21 = frame + 121408u;
    value22 = frame + 121388u;
    value13 = frame + 121376u;
    value71 = frame + 40808u;
    value160 = frame + 40796u;
    value35 = frame + 40764u;
    value114 = frame + 40740u;
    value72 = frame + 40728u;
    value73 = frame + 40708u;
    value115 = frame + 40688u;
    value74 = frame + 40676u;
    value75 = frame + 40656u;
    value116 = frame + 40644u;
    value117 = frame + 40628u;
    value76 = frame + 40616u;
    value77 = frame + 40596u;
    value78 = frame + 40584u;
    value79 = frame + 243296u;
    value161 = frame + 243284u;
    value36 = frame + 243252u;
    value118 = frame + 243228u;
    value80 = frame + 243216u;
    value81 = frame + 243196u;
    value119 = frame + 243176u;
    value82 = frame + 243164u;
    value83 = frame + 243144u;
    value120 = frame + 243132u;
    value121 = frame + 243116u;
    value84 = frame + 243104u;
    value85 = frame + 243084u;
    value86 = frame + 243072u;
    value133 = frame + 243016u;
    value122 = frame + 242972u;
    value134 = frame + 242976u;
    value143 = frame + 242964u;
    value144 = frame + 242948u;
    value123 = frame + 242936u;
    value135 = frame + 242916u;
    value145 = frame + 242896u;
    value124 = frame + 242884u;
    value136 = frame + 242864u;
    value146 = frame + 242852u;
    value147 = frame + 242836u;
    value125 = frame + 242824u;
    value137 = frame + 242804u;
    value23 = frame + 242792u;
    value162 = (frame + 81008u) | 4u;
    value163 = frame + 202588u;
    value126 = frame + 202564u;
    value87 = frame + 202552u;
    value88 = frame + 202532u;
    value89 = frame + 202504u;
    value37 = frame + 202460u;
    value127 = frame + 202436u;
    value90 = frame + 202424u;
    value91 = frame + 202404u;
    value128 = frame + 202384u;
    value92 = frame + 202372u;
    value93 = frame + 202352u;
    value129 = frame + 202340u;
    value130 = frame + 202324u;
    value94 = frame + 202312u;
    value95 = frame + 202292u;
    value96 = frame + 202280u;
    value38 = frame + 202248u;
    value10 = (frame + 161792u) | 4u;
    value164 = frame + 166360u;
    value99 = frame + 243004u;
repeat8:;
    arg1 = 0u;
    store<U8>(frame, 166784, 0u);
    store<U8>(frame, 166360, 0u);
    store<U32>(frame, 166356, 1u);
    store<U8>(frame, 161792, 0u);
    arg2 = load<U8>(value41, 0);
    if (!arg2) goto done9;
repeat10:;
    value4 = arg2 & 255u;
    if (!value4) goto done11;
    initpetals();
    if (value4 > 118u) goto done11;
    value5 = value4 * 40u;
    value4 = value5 + 5716256u;
    initpetals();
    if (!load<U8>(arg3, 15)) goto done12;
    value5 = load<U8>((value5 + 5716285u), 0u);
    if (!value5) goto done12;
    initpetals();
    value4 = 0u;
    if (value5 <= 118u) {
        initpetals();
        value4 = (value5 * 40u) + 5716256u;
    }
    arg2 = value5;
done12:;
    value4 = value4 + 6u;
    if (!load<U8>(arg3, 16)) goto done14;
    if ((U32(load<U8>(value4, 0)) & 63u)) goto done14;
    value4 = 5721018u;
    if (load<U8>(5721020u, 0)) goto done14;
    store<U8>(5721020u, 0, 1u);
    store<U16>(5721018u, 0, 32u);
done14:;
    if (!((U32(load<U8>((value4 + (arg1 >> 3)), 0u)) >> ((arg1 & 7u) & 31)) & 1u)) goto done11;
    store<U8>(frame, 81001, arg1);
    store<U8>(frame, 81000, arg2);
    value165 = load<F64>(value41, 8);
    store<U16>(frame, 78, U32(load<U16>(frame, 81000)));
    value165 = dropchance(value131, value97, arg3, (frame + 78u), value165);
    if (value165 == 0.0) goto done11;
    if (load<U8>(arg3, 16)) goto done15;
    if (!U32(value165 < (load<F64>(value41, 8) * 0.01))) goto done15;
    value4 = load<U8>(arg3, 12);
    word1 = value4;
    if (arg1 < U32(U32(value4 < value139) ? word1 : value139)) goto done11;
done15:;
    value166 = F32(value165) * 100.0f;
    value165 = F64(value166);
    if (value165 < 0.0001) {
        store<F64>(frame, 0, value165);
        word0 = recordwriters440((frame + 243600u), 32u, 427186u, frame);
        goto done16;
    }
    if (value165 < 0.001) {
        store<F64>(frame, 16, value165);
        word0 = recordwriters440((frame + 243600u), 32u, 427193u, (frame + 16u));
        goto done16;
    }
    if (value165 < 0.01) {
        store<F64>(frame, 32, value165);
        word0 = recordwriters440((frame + 243600u), 32u, 427200u, (frame + 32u));
        goto done16;
    }
    if (value165 < 0.1) {
        store<F64>(frame, 48, value165);
        word0 = recordwriters440((frame + 243600u), 32u, 427207u, (frame + 48u));
        goto done16;
    }
    if (value166 >= 100.0f) {
        word0 = recordwriters440((frame + 243600u), 32u, 427234u, 0u);
        goto done16;
    }
    store<F64>(frame, 64, value165);
    word0 = recordwriters440((frame + 243600u), 32u, 427214u, (frame + 64u));
done16:;
    value5 = arg2 & 255u;
    store<U8>(frame, 242788, 1u);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    store<U32>(frame, 242784, 4294967295u);
    store<U8>(frame, 242780, 0u);
    store<U8>(frame, 242776, 0u);
    store<U8>(frame, 242772, 0u);
    store<U64>(frame, 242764, 3212836864ull);
    store<U16>(frame, 242760, 257u);
    store<U32>(frame, 242792, 5989544u);
    store<U32>(frame, 242800, 0u);
    arg2 = load<U32>(5989552u, 0);
    store<U32>(frame, 242796, arg2);
    value4 = load<U32>(5989548u, 0);
    if (!value4) {
        store<U32>(5989548u, 0, value23);
        value4 = value23;
    }
    if (arg2) {
        store<U32>(arg2, 8, value23);
    }
    store<U32>(5989552u, 0, value23);
    store<U8>(frame, 242835, 0u);
    store<U8>(frame, 242820, 0u);
    store<U8>(frame, 242812, 0u);
    store<U8>(frame, 242808, 0u);
    store<U8>(frame, 242804, 0u);
    store<U8>(frame, 242895, 2u);
    store<U8>(frame, 242880, 0u);
    store<U8>(frame, 242872, 0u);
    store<U8>(frame, 242868, 0u);
    store<U8>(frame, 242864, 0u);
    store<U32>(frame, 242860, 0u);
    store<U64>(frame, 242852, 4294967296ull);
    store<U64>(frame, 242844, 4719772410523796111ull);
    store<U16>(frame, 242840, 0u);
    store<U32>(frame, 242836, 16777215u);
    store<U8>(frame, 242824, 0u);
    store<U16>(frame, 242884, 30770u);
    store<U8>(frame, 242886, 0u);
    store<U8>(frame, 242916, 0u);
    store<U8>(frame, 242920, 0u);
    store<U8>(frame, 242924, 0u);
    store<U8>(frame, 242932, 0u);
    store<U8>(frame, 242947, 0u);
    store<U32>(frame, 242896, 16777215u);
    store<U16>(frame, 242900, 0u);
    store<U64>(frame, 242904, 4719772410523796111ull);
    store<U32>(frame, 242912, 0u);
    store<U8>(frame, 243000, 0u);
    store<U32>(frame, 242996, 0u);
    store<U64>(frame, 242956, 4719772410523796111ull);
    store<U16>(frame, 242952, 0u);
    store<U32>(frame, 242948, 16777215u);
    store<U8>(frame, 242936, 0u);
    store<U8>(value134, 16, 0u);
    store<U64>(value134, 8, 0ull);
    store<U64>(value134, 0, 0ull);
    store<U64>(value99, 21, 0ull);
    store<U64>(value99, 16, 0ull);
    store<U64>(value99, 8, 0ull);
    store<U64>(value99, 0, 0ull);
    store<U16>(value143, 8, 0u);
    store<U64>(value143, 0, 0ull);
    value6 = frame + 242768u;
    store<U16>(value6, 0, ((arg1 << 8) | value5));
    store<U8>(frame, 242788, 1u);
    store<U32>(frame, 242764, 1112014848u);
    store<U32>(frame, 242908, 1096111445u);
    value5 = frame + 121368u;
    store<U32>(value5, 0, (load<U32>((frame + 242784u), 0u)));
    value11 = frame + 121360u;
    store<U64>(value11, 0, (load<U64>((frame + 242776u), 0u)));
    value8 = frame + 121352u;
    store<U64>(value8, 0, load<U64>(value6, 0));
    store<U64>(frame, 121344, load<U64>(frame, 242760));
    store<U32>(frame, 121376, 5989544u);
    store<U8>(frame, 121372, 1u);
    value6 = load<U32>(frame, 242800);
    store<U32>(frame, 121384, value6);
    store<U32>(frame, 121380, arg2);
    if (value6) {
        store<U32>(value6, 4, value13);
        arg2 = load<U32>(frame, 121380);
    }
    if (arg2) {
        store<U32>(arg2, 8, value13);
    }
    if (value4 == value23) {
        store<U32>(5989548u, 0, value13);
        value4 = value13;
    }
    store<U32>(5989552u, 0, value13);
    store<U32>(frame, 242800, 0u);
    store<U64>(frame, 242792, 0ull);
    store<U8>(value22, 16, U32(load<U8>(value137, 16)));
    store<U64>(value22, 8, load<U64>(value137, 8));
    store<U64>(value22, 0, load<U64>(value137, 0));
    store<U32>(value21, 8, load<U32>(value125, 8));
    store<U64>(value21, 0, load<U64>(value125, 0));
    store<U64>(value125, 0, 0ull);
    store<U32>(value125, 8, 0u);
    store<U64>(value34, 8, load<U64>(value147, 8));
    store<U64>(value34, 0, load<U64>(value147, 0));
    store<U32>(value33, 8, load<U32>(value146, 8));
    store<U64>(value33, 0, load<U64>(value146, 0));
    store<U8>(value20, 16, U32(load<U8>(value136, 16)));
    store<U64>(value20, 8, load<U64>(value136, 8));
    store<U64>(value20, 0, load<U64>(value136, 0));
    store<U32>(value19, 8, load<U32>(value124, 8));
    store<U64>(value19, 0, load<U64>(value124, 0));
    store<U64>(value124, 0, 0ull);
    store<U32>(value124, 8, 0u);
    store<U64>(value32, 8, load<U64>(value145, 8));
    store<U64>(value32, 0, load<U64>(value145, 0));
    store<U32>(frame, 121496, 0u);
    store<U8>(value18, 16, U32(load<U8>(value135, 16)));
    store<U64>(value18, 8, load<U64>(value135, 8));
    store<U64>(value18, 0, load<U64>(value135, 0));
    store<U32>(value17, 8, load<U32>(value123, 8));
    store<U64>(value17, 0, load<U64>(value123, 0));
    store<U64>(value123, 0, 0ull);
    store<U32>(value123, 8, 0u);
    store<U64>(value31, 8, load<U64>(value144, 8));
    store<U64>(value31, 0, load<U64>(value144, 0));
    store<U32>(frame, 121548, 0u);
    value6 = load<U32>(frame, 242968);
    store<U32>(frame, 242968, 0u);
    store<U32>(frame, 121552, value6);
    store<U64>(value12, 21, load<U64>(value122, 21));
    store<U64>(value12, 16, load<U64>(value122, 16));
    store<U64>(value12, 8, load<U64>(value122, 8));
    store<U64>(value12, 0, load<U64>(value122, 0));
    store<U32>(frame, 121596, 0u);
    store<U64>(frame, 121588, 0ull);
    store<U32>(frame, 243012, 0u);
    store<U64>(frame, 243004, 0ull);
    store<U16>(value16, 16, U32(load<U16>(value133, 16)));
    store<U64>(value16, 8, load<U64>(value133, 8));
    store<U64>(value16, 0, load<U64>(value133, 0));
    value9 = frame + 243064u;
    store<U32>(value9, 0, load<U32>(value5, 0));
    value14 = frame + 243056u;
    store<U64>(value14, 0, load<U64>(value11, 0));
    value15 = frame + 243048u;
    store<U64>(value15, 0, load<U64>(value8, 0));
    store<U32>(frame, 243072, 5989544u);
    store<U8>(frame, 243068, 1u);
    store<U64>(frame, 243040, load<U64>(frame, 121344));
    store<U32>(frame, 243076, arg2);
    value6 = load<U32>(frame, 121384);
    store<U32>(frame, 243080, value6);
    if (value6) {
        store<U32>(value6, 4, value86);
    }
    if (arg2) {
        store<U32>(arg2, 8, value86);
    }
    if (value4 == value13) {
        store<U32>(5989548u, 0, value86);
    }
    store<U32>(5989552u, 0, value86);
    store<U32>(frame, 121384, 0u);
    store<U64>(frame, 121376, 0ull);
    store<U8>(value85, 16, U32(load<U8>(value22, 16)));
    store<U64>(value85, 8, load<U64>(value22, 8));
    store<U64>(value85, 0, load<U64>(value22, 0));
    store<U32>(value84, 8, load<U32>(value21, 8));
    store<U64>(value84, 0, load<U64>(value21, 0));
    store<U64>(value21, 0, 0ull);
    store<U32>(value21, 8, 0u);
    store<U64>(value121, 8, load<U64>(value34, 8));
    store<U64>(value121, 0, load<U64>(value34, 0));
    store<U32>(value120, 8, load<U32>(value33, 8));
    store<U64>(value120, 0, load<U64>(value33, 0));
    store<U8>(value83, 16, U32(load<U8>(value20, 16)));
    store<U64>(value83, 8, load<U64>(value20, 8));
    store<U64>(value83, 0, load<U64>(value20, 0));
    store<U32>(value82, 8, load<U32>(value19, 8));
    store<U64>(value82, 0, load<U64>(value19, 0));
    store<U64>(value19, 0, 0ull);
    store<U32>(value19, 8, 0u);
    store<U64>(value119, 8, load<U64>(value32, 8));
    store<U64>(value119, 0, load<U64>(value32, 0));
    store<U32>(frame, 243192, 0u);
    store<U8>(value81, 16, U32(load<U8>(value18, 16)));
    store<U64>(value81, 8, load<U64>(value18, 8));
    store<U64>(value81, 0, load<U64>(value18, 0));
    store<U32>(value80, 8, load<U32>(value17, 8));
    store<U64>(value80, 0, load<U64>(value17, 0));
    store<U64>(value17, 0, 0ull);
    store<U32>(value17, 8, 0u);
    store<U64>(value118, 8, load<U64>(value31, 8));
    store<U64>(value118, 0, load<U64>(value31, 0));
    store<U32>(frame, 243244, 0u);
    arg2 = load<U32>(frame, 121552);
    store<U32>(frame, 121552, 0u);
    store<U32>(frame, 243248, arg2);
    store<U64>(value36, 21, load<U64>(value12, 21));
    store<U64>(value36, 16, load<U64>(value12, 16));
    store<U64>(value36, 8, load<U64>(value12, 8));
    store<U64>(value36, 0, load<U64>(value12, 0));
    store<U32>(frame, 243292, 0u);
    store<U64>(frame, 243284, 0ull);
    store<U32>(frame, 121596, 0u);
    store<U64>(frame, 121588, 0ull);
    store<U16>(value79, 16, U32(load<U16>(value16, 16)));
    store<U64>(value79, 8, load<U64>(value16, 8));
    store<U64>(value79, 0, load<U64>(value16, 0));
    word0 = browserhooks398(value142);
    arg2 = load<U32>(frame, 121552);
    store<U32>(frame, 121552, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 121520}.release();
    textview{frame, 121468}.release();
    textview{frame, 121408}.release();
    arg2 = load<U32>(frame, 121376);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 121384);
        value6 = load<U32>(frame, 121380);
        if (value6) {
            store<U32>(value6, 8, value4);
            value4 = load<U32>(frame, 121384);
            goto done35;
        }
        store<U32>(arg2, 4, value4);
    done35:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value6);
    }
    value39 = frame + 40576u;
    store<U32>(value39, 0, load<U32>(value9, 0));
    value138 = frame + 40568u;
    store<U64>(value138, 0, load<U64>(value14, 0));
    value40 = frame + 40560u;
    store<U64>(value40, 0, load<U64>(value15, 0));
    store<U64>(frame, 40552, load<U64>(frame, 243040));
    value9 = load<U8>(frame, 243068);
    store<U8>(frame, 40580, value9);
    arg2 = load<U32>(frame, 243072);
    store<U32>(frame, 40584, arg2);
    value6 = load<U32>(frame, 243080);
    store<U32>(frame, 40592, value6);
    value4 = load<U32>(frame, 243076);
    store<U32>(frame, 40588, value4);
    if (value6) {
        store<U32>(value6, 4, value78);
        value4 = load<U32>(frame, 40588);
    }
    if (value4) {
        store<U32>(value4, 8, value78);
    }
    if (!arg2) goto done39;
    if (value86 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value78);
    }
    if (load<U32>(arg2, 8) != value86) goto done39;
    store<U32>(arg2, 8, value78);
done39:;
    store<U32>(frame, 243080, 0u);
    store<U64>(frame, 243072, 0ull);
    store<U8>(value77, 16, U32(load<U8>(value85, 16)));
    store<U64>(value77, 8, load<U64>(value85, 8));
    store<U64>(value77, 0, load<U64>(value85, 0));
    store<U32>(value76, 8, load<U32>(value84, 8));
    store<U64>(value76, 0, load<U64>(value84, 0));
    store<U64>(value84, 0, 0ull);
    store<U32>(value84, 8, 0u);
    store<U64>(value117, 8, load<U64>(value121, 8));
    store<U64>(value117, 0, load<U64>(value121, 0));
    store<U32>(value116, 8, load<U32>(value120, 8));
    store<U64>(value116, 0, load<U64>(value120, 0));
    store<U8>(value75, 16, U32(load<U8>(value83, 16)));
    store<U64>(value75, 8, load<U64>(value83, 8));
    store<U64>(value75, 0, load<U64>(value83, 0));
    store<U32>(value74, 8, load<U32>(value82, 8));
    store<U64>(value74, 0, load<U64>(value82, 0));
    store<U64>(value82, 0, 0ull);
    store<U32>(value82, 8, 0u);
    store<U64>(value115, 8, load<U64>(value119, 8));
    store<U64>(value115, 0, load<U64>(value119, 0));
    value166 = load<F32>(frame, 243192);
    store<F32>(frame, 40704, value166);
    store<U8>(value73, 16, U32(load<U8>(value81, 16)));
    store<U64>(value73, 8, load<U64>(value81, 8));
    store<U64>(value73, 0, load<U64>(value81, 0));
    store<U32>(value72, 8, load<U32>(value80, 8));
    store<U64>(value72, 0, load<U64>(value80, 0));
    store<U64>(value80, 0, 0ull);
    store<U32>(value80, 8, 0u);
    store<U64>(value114, 8, load<U64>(value118, 8));
    store<U64>(value114, 0, load<U64>(value118, 0));
    value167 = load<F32>(frame, 243244);
    store<F32>(frame, 40756, value167);
    value6 = load<U32>(frame, 243248);
    store<U32>(frame, 243248, 0u);
    store<U32>(frame, 40760, value6);
    store<U64>(value35, 21, load<U64>(value36, 21));
    store<U64>(value35, 16, load<U64>(value36, 16));
    store<U64>(value35, 8, load<U64>(value36, 8));
    store<U64>(value35, 0, load<U64>(value36, 0));
    value6 = load<U32>(frame, 243292);
    store<U32>(frame, 243292, 0u);
    value14 = load<U32>(frame, 243288);
    store<U32>(frame, 40800, value14);
    store<U32>(frame, 243288, 0u);
    value15 = load<U32>(frame, 243284);
    store<U32>(frame, 40796, value15);
    store<U32>(frame, 243284, 0u);
    store<U32>(frame, 40804, value6);
    store<U16>(value71, 16, U32(load<U16>(value79, 16)));
    store<U64>(value71, 8, load<U64>(value79, 8));
    store<U64>(value71, 0, load<U64>(value79, 0));
    store<U32>(value5, 0, load<U32>(value39, 0));
    store<U64>(value11, 0, load<U64>(value138, 0));
    store<U64>(value8, 0, load<U64>(value40, 0));
    store<U32>(frame, 121376, arg2);
    store<U8>(frame, 121372, value9);
    store<U64>(frame, 121344, load<U64>(frame, 40552));
    store<U32>(frame, 121380, value4);
    value39 = load<U32>(frame, 40592);
    store<U32>(frame, 121384, value39);
    if (value39) {
        store<U32>(value39, 4, value13);
        value4 = load<U32>(frame, 121380);
    }
    if (value4) {
        store<U32>(value4, 8, value13);
    }
    if (!arg2) goto done43;
    if (value78 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value13);
    }
    if (load<U32>(arg2, 8) != value78) goto done43;
    store<U32>(arg2, 8, value13);
done43:;
    store<U32>(frame, 40592, 0u);
    store<U64>(frame, 40584, 0ull);
    store<U8>(value22, 16, U32(load<U8>(value77, 16)));
    store<U64>(value22, 8, load<U64>(value77, 8));
    store<U64>(value22, 0, load<U64>(value77, 0));
    store<U32>(value21, 8, load<U32>(value76, 8));
    store<U64>(value21, 0, load<U64>(value76, 0));
    store<U64>(value76, 0, 0ull);
    store<U32>(value76, 8, 0u);
    store<U64>(value34, 8, load<U64>(value117, 8));
    store<U64>(value34, 0, load<U64>(value117, 0));
    store<U32>(value33, 8, load<U32>(value116, 8));
    store<U64>(value33, 0, load<U64>(value116, 0));
    store<U8>(value20, 16, U32(load<U8>(value75, 16)));
    store<U64>(value20, 8, load<U64>(value75, 8));
    store<U64>(value20, 0, load<U64>(value75, 0));
    store<U32>(value19, 8, load<U32>(value74, 8));
    store<U64>(value19, 0, load<U64>(value74, 0));
    store<U64>(value74, 0, 0ull);
    store<U32>(value74, 8, 0u);
    store<U64>(value32, 8, load<U64>(value115, 8));
    store<U64>(value32, 0, load<U64>(value115, 0));
    store<F32>(frame, 121496, value166);
    store<U8>(value18, 16, U32(load<U8>(value73, 16)));
    store<U64>(value18, 8, load<U64>(value73, 8));
    store<U64>(value18, 0, load<U64>(value73, 0));
    store<U32>(value17, 8, load<U32>(value72, 8));
    store<U64>(value17, 0, load<U64>(value72, 0));
    store<U64>(value72, 0, 0ull);
    store<U32>(value72, 8, 0u);
    store<U64>(value31, 8, load<U64>(value114, 8));
    store<U64>(value31, 0, load<U64>(value114, 0));
    store<F32>(frame, 121548, value167);
    value39 = load<U32>(frame, 40760);
    store<U32>(frame, 40760, 0u);
    store<U32>(frame, 121552, value39);
    store<U64>(value12, 21, load<U64>(value35, 21));
    store<U64>(value12, 16, load<U64>(value35, 16));
    store<U64>(value12, 8, load<U64>(value35, 8));
    store<U64>(value12, 0, load<U64>(value35, 0));
    store<U32>(frame, 121596, value6);
    store<U32>(frame, 121592, value14);
    store<U32>(frame, 121588, value15);
    store<U32>(frame, 40804, 0u);
    store<U64>(frame, 40796, 0ull);
    store<U16>(value16, 16, U32(load<U16>(value71, 16)));
    store<U64>(value16, 8, load<U64>(value71, 8));
    store<U64>(value16, 0, load<U64>(value71, 0));
    store<U32>(value30, 24, load<U32>(value5, 0));
    store<U64>(value30, 16, load<U64>(value11, 0));
    store<U64>(value30, 8, load<U64>(value8, 0));
    store<U64>(value30, 0, load<U64>(frame, 121344));
    store<U32>(frame, 243356, arg2);
    store<U8>(frame, 243352, value9);
    store<U32>(frame, 243360, value4);
    value5 = load<U32>(frame, 121384);
    store<U32>(frame, 243364, value5);
    if (value5) {
        store<U32>(value5, 4, value70);
        value4 = load<U32>(frame, 243360);
    }
    if (value4) {
        store<U32>(value4, 8, value70);
    }
    if (!arg2) goto done47;
    if (value13 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value70);
    }
    if (load<U32>(arg2, 8) != value13) goto done47;
    store<U32>(arg2, 8, value70);
done47:;
    store<U32>(frame, 121384, 0u);
    store<U64>(frame, 121376, 0ull);
    store<U8>(value69, 16, U32(load<U8>(value22, 16)));
    store<U64>(value69, 8, load<U64>(value22, 8));
    store<U64>(value69, 0, load<U64>(value22, 0));
    store<U32>(value68, 8, load<U32>(value21, 8));
    store<U64>(value68, 0, load<U64>(value21, 0));
    store<U64>(value21, 0, 0ull);
    store<U32>(value21, 8, 0u);
    store<U64>(value113, 8, load<U64>(value34, 8));
    store<U64>(value113, 0, load<U64>(value34, 0));
    store<U32>(value112, 8, load<U32>(value33, 8));
    store<U64>(value112, 0, load<U64>(value33, 0));
    store<U8>(value67, 16, U32(load<U8>(value20, 16)));
    store<U64>(value67, 8, load<U64>(value20, 8));
    store<U64>(value67, 0, load<U64>(value20, 0));
    store<U32>(value66, 8, load<U32>(value19, 8));
    store<U64>(value66, 0, load<U64>(value19, 0));
    store<U64>(value19, 0, 0ull);
    store<U32>(value19, 8, 0u);
    store<U64>(value111, 8, load<U64>(value32, 8));
    store<U64>(value111, 0, load<U64>(value32, 0));
    store<F32>(frame, 243476, value166);
    store<U8>(value65, 16, U32(load<U8>(value18, 16)));
    store<U64>(value65, 8, load<U64>(value18, 8));
    store<U64>(value65, 0, load<U64>(value18, 0));
    store<U32>(value64, 8, load<U32>(value17, 8));
    store<U64>(value64, 0, load<U64>(value17, 0));
    store<U64>(value17, 0, 0ull);
    store<U32>(value17, 8, 0u);
    store<U64>(value110, 8, load<U64>(value31, 8));
    store<U64>(value110, 0, load<U64>(value31, 0));
    store<F32>(frame, 243528, value167);
    arg2 = load<U32>(frame, 121552);
    store<U32>(frame, 121552, 0u);
    store<U32>(frame, 243532, arg2);
    store<U64>(value29, 21, load<U64>(value12, 21));
    store<U64>(value29, 16, load<U64>(value12, 16));
    store<U64>(value29, 8, load<U64>(value12, 8));
    store<U64>(value29, 0, load<U64>(value12, 0));
    store<U32>(frame, 243576, value6);
    store<U32>(frame, 243572, value14);
    store<U32>(frame, 243568, value15);
    store<U32>(frame, 121596, 0u);
    store<U64>(frame, 121588, 0ull);
    store<U16>(value63, 16, U32(load<U16>(value16, 16)));
    store<U64>(value63, 8, load<U64>(value16, 8));
    store<U64>(value63, 0, load<U64>(value16, 0));
    word0 = browserhooks398(value142);
    arg2 = load<U32>(frame, 121552);
    store<U32>(frame, 121552, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 121520}.release();
    textview{frame, 121468}.release();
    textview{frame, 121408}.release();
    arg2 = load<U32>(frame, 121376);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 121384);
        value5 = load<U32>(frame, 121380);
        if (value5) {
            store<U32>(value5, 8, value4);
            value4 = load<U32>(frame, 121384);
            goto done54;
        }
        store<U32>(arg2, 4, value4);
    done54:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value5);
    }
    word0 = browserhooks398(value160);
    arg2 = load<U32>(frame, 40760);
    store<U32>(frame, 40760, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 40728}.release();
    textview{frame, 40676}.release();
    textview{frame, 40616}.release();
    arg2 = load<U32>(frame, 40584);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 40592);
        value5 = load<U32>(frame, 40588);
        if (value5) {
            store<U32>(value5, 8, value4);
            value4 = load<U32>(frame, 40592);
            goto done61;
        }
        store<U32>(arg2, 4, value4);
    done61:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value5);
    }
    arg2 = textlength((frame + 243600u));
    store<U8>(frame, 242704, 0u);
    store<U8>(frame, 242696, 0u);
    store<U8>(frame, 242692, 0u);
    store<U8>(frame, 242688, 0u);
    if (arg2 >= 4294967280u) goto done2;
    if (arg2 >= 11u) {
        value5 = (arg2 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 242716, (value5 | 2147483648u));
        store<U32>(frame, 242708, value4);
        store<U32>(frame, 242712, arg2);
        goto done64;
    }
    store<U8>(frame, 242719, arg2);
    value4 = value98;
    if (arg2) {
    done64:;
        word0 = copymemory(value4, (frame + 243600u), arg2);
    }
    store<U8>((arg2 + value4), 0u, 0u);
    store<U64>(frame, 242728, 4710765211269055119ull);
    store<U16>(frame, 242724, 0u);
    store<U32>(frame, 242720, 16777215u);
    store<U32>(frame, 242736, load<U32>(value141, 0));
    store<U32>(frame, 242739, load<U32>(value141, 3));
    value9 = load<U32>(frame, 242708);
    value14 = U32(load<U8>(frame, 242719));
    store<U64>(value98, 0, 0ull);
    store<U32>(value98, 8, 0u);
    store<U32>(frame, 242747, load<U32>(frame, 242739));
    store<U32>(frame, 242744, load<U32>(frame, 242736));
    store<U32>(frame, 242736, 0u);
    store<U32>(frame, 242739, 0u);
    arg2 = load<U32>(frame, 242747);
    value4 = load<U32>(frame, 242744);
    store<U32>(frame, 242744, 0u);
    store<U32>(frame, 242747, 0u);
    store<U32>(frame, 242752, value4);
    store<U32>(frame, 242755, arg2);
    store<U32>(value28, 24, load<U32>(value30, 24));
    store<U64>(value28, 16, load<U64>(value30, 16));
    store<U64>(value28, 8, load<U64>(value30, 8));
    store<U64>(value28, 0, load<U64>(value30, 0));
    value11 = load<U8>(frame, 243352);
    store<U8>(frame, 136, value11);
    arg2 = load<U32>(frame, 243356);
    store<U32>(frame, 140, arg2);
    value5 = load<U32>(frame, 243364);
    store<U32>(frame, 148, value5);
    value4 = load<U32>(frame, 243360);
    store<U32>(frame, 144, value4);
    if (value5) {
        store<U32>(value5, 4, value62);
        value4 = load<U32>(frame, 144);
    }
    if (value4) {
        store<U32>(value4, 8, value62);
    }
    if (!arg2) goto done68;
    if (value70 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value62);
    }
    if (load<U32>(arg2, 8) != value70) goto done68;
    store<U32>(arg2, 8, value62);
done68:;
    store<U32>(frame, 243364, 0u);
    store<U64>(frame, 243356, 0ull);
    store<U8>(frame, 168, U32(load<U8>(value69, 16)));
    store<U64>(frame, 160, load<U64>(value69, 8));
    store<U64>(frame, 152, load<U64>(value69, 0));
    store<U32>(frame, 180, load<U32>(value68, 8));
    store<U64>(frame, 172, load<U64>(value68, 0));
    store<U64>(value68, 0, 0ull);
    store<U32>(value68, 8, 0u);
    store<U64>(frame, 192, load<U64>(value113, 8));
    store<U64>(frame, 184, load<U64>(value113, 0));
    store<U32>(frame, 208, load<U32>(value112, 8));
    store<U64>(frame, 200, load<U64>(value112, 0));
    store<U8>(frame, 228, U32(load<U8>(value67, 16)));
    store<U64>(frame, 220, load<U64>(value67, 8));
    store<U64>(frame, 212, load<U64>(value67, 0));
    store<U32>(frame, 240, load<U32>(value66, 8));
    store<U64>(frame, 232, load<U64>(value66, 0));
    store<U64>(value66, 0, 0ull);
    store<U32>(value66, 8, 0u);
    store<U64>(frame, 252, load<U64>(value111, 8));
    store<U64>(frame, 244, load<U64>(value111, 0));
    value166 = load<F32>(frame, 243476);
    store<F32>(frame, 260, value166);
    store<U8>(frame, 280, U32(load<U8>(value65, 16)));
    store<U64>(frame, 272, load<U64>(value65, 8));
    store<U64>(frame, 264, load<U64>(value65, 0));
    store<U32>(frame, 292, load<U32>(value64, 8));
    store<U64>(frame, 284, load<U64>(value64, 0));
    store<U64>(value64, 0, 0ull);
    store<U32>(value64, 8, 0u);
    store<U64>(frame, 304, load<U64>(value110, 8));
    store<U64>(frame, 296, load<U64>(value110, 0));
    value167 = load<F32>(frame, 243528);
    store<F32>(frame, 312, value167);
    value5 = load<U32>(frame, 243532);
    store<U32>(frame, 243532, 0u);
    store<U32>(frame, 316, value5);
    store<U64>(frame, 341, load<U64>(value29, 21));
    store<U64>(frame, 336, load<U64>(value29, 16));
    store<U64>(frame, 328, load<U64>(value29, 8));
    store<U64>(frame, 320, load<U64>(value29, 0));
    value5 = load<U32>(frame, 243576);
    store<U32>(frame, 243576, 0u);
    value8 = load<U32>(frame, 243572);
    store<U32>(frame, 356, value8);
    store<U32>(frame, 243572, 0u);
    value6 = load<U32>(frame, 243568);
    store<U32>(frame, 352, value6);
    store<U32>(frame, 243568, 0u);
    store<U32>(frame, 360, value5);
    store<U16>(frame, 380, U32(load<U16>(value63, 16)));
    store<U64>(frame, 372, load<U64>(value63, 8));
    store<U64>(frame, 364, load<U64>(value63, 0));
    store<U8>(frame, 408, U32(load<U8>((frame + 242704u), 0u)));
    store<U64>(frame, 400, (load<U64>((frame + 242696u), 0u)));
    store<U64>(frame, 392, load<U64>(frame, 242688));
    store<U32>(frame, 412, value9);
    store<U32>(frame, 419, load<U32>(frame, 242755));
    store<U32>(frame, 416, load<U32>(frame, 242752));
    store<U8>(frame, 423, value14);
    store<U32>(frame, 242752, 0u);
    store<U32>(frame, 242755, 0u);
    store<U64>(frame, 432, load<U64>(value140, 8));
    store<U64>(frame, 424, load<U64>(value140, 0));
    store<U8>(frame, 552, 0u);
    store<U8>(frame, 448, 0u);
    store<U32>(frame, 444, 1u);
    store<U32>(value27, 24, load<U32>(value28, 24));
    store<U64>(value27, 16, load<U64>(value28, 16));
    store<U64>(value27, 8, load<U64>(value28, 8));
    store<U64>(value27, 0, load<U64>(value28, 0));
    store<U32>(frame, 40588, arg2);
    store<U8>(frame, 40584, value11);
    store<U32>(frame, 40592, value4);
    value9 = load<U32>(frame, 148);
    store<U32>(frame, 40596, value9);
    if (value9) {
        store<U32>(value9, 4, value61);
        value4 = load<U32>(frame, 40592);
    }
    if (value4) {
        store<U32>(value4, 8, value61);
    }
    if (!arg2) goto done72;
    if (value62 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value61);
    }
    if (load<U32>(arg2, 8) != value62) goto done72;
    store<U32>(arg2, 8, value61);
done72:;
    store<U32>(frame, 148, 0u);
    store<U64>(frame, 140, 0ull);
    store<U8>(value60, 16, U32(load<U8>(frame, 168)));
    store<U64>(value60, 8, load<U64>(frame, 160));
    store<U64>(value60, 0, load<U64>(frame, 152));
    store<U32>(value59, 8, load<U32>(frame, 180));
    store<U64>(value59, 0, load<U64>(frame, 172));
    store<U64>(frame, 172, 0ull);
    store<U32>(frame, 180, 0u);
    store<U64>(value109, 8, load<U64>(frame, 192));
    store<U64>(value109, 0, load<U64>(frame, 184));
    store<U32>(value108, 8, load<U32>(frame, 208));
    store<U64>(value108, 0, load<U64>(frame, 200));
    store<U8>(value58, 16, U32(load<U8>(frame, 228)));
    store<U64>(value58, 8, load<U64>(frame, 220));
    store<U64>(value58, 0, load<U64>(frame, 212));
    store<U32>(value57, 8, load<U32>(frame, 240));
    store<U64>(value57, 0, load<U64>(frame, 232));
    store<U64>(frame, 232, 0ull);
    store<U32>(frame, 240, 0u);
    store<U64>(value107, 8, load<U64>(frame, 252));
    store<U64>(value107, 0, load<U64>(frame, 244));
    store<F32>(frame, 40708, value166);
    store<U8>(value56, 16, U32(load<U8>(frame, 280)));
    store<U64>(value56, 8, load<U64>(frame, 272));
    store<U64>(value56, 0, load<U64>(frame, 264));
    store<U32>(value55, 8, load<U32>(frame, 292));
    store<U64>(value55, 0, load<U64>(frame, 284));
    store<U64>(frame, 284, 0ull);
    store<U32>(frame, 292, 0u);
    store<U64>(value106, 8, load<U64>(frame, 304));
    store<U64>(value106, 0, load<U64>(frame, 296));
    store<F32>(frame, 40760, value167);
    value9 = load<U32>(frame, 316);
    store<U32>(frame, 316, 0u);
    store<U32>(frame, 40764, value9);
    store<U64>(value26, 21, load<U64>(frame, 341));
    store<U64>(value26, 16, load<U64>(frame, 336));
    store<U64>(value26, 8, load<U64>(frame, 328));
    store<U64>(value26, 0, load<U64>(frame, 320));
    store<U32>(frame, 40808, value5);
    store<U32>(frame, 40804, value8);
    store<U32>(frame, 40800, value6);
    store<U32>(frame, 360, 0u);
    store<U64>(frame, 352, 0ull);
    store<U16>(value54, 16, U32(load<U16>(frame, 380)));
    store<U64>(value54, 8, load<U64>(frame, 372));
    store<U64>(value54, 0, load<U64>(frame, 364));
    store<U8>(value53, 16, U32(load<U8>(frame, 408)));
    store<U64>(value53, 8, load<U64>(frame, 400));
    store<U64>(value53, 0, load<U64>(frame, 392));
    store<U32>(value52, 8, load<U32>(frame, 420));
    store<U64>(value52, 0, load<U64>(frame, 412));
    store<U64>(frame, 412, 0ull);
    store<U32>(frame, 420, 0u);
    store<U64>(value105, 8, load<U64>(frame, 432));
    store<U64>(value105, 0, load<U64>(frame, 424));
    store<U32>(frame, 40892, 1u);
    copydest = copymemory(value157, value158, 108u);
    store<U32>(value25, 24, load<U32>(value27, 24));
    store<U64>(value25, 16, load<U64>(value27, 16));
    store<U64>(value25, 8, load<U64>(value27, 8));
    store<U64>(value25, 0, load<U64>(value27, 0));
    store<U32>(frame, 121380, arg2);
    store<U8>(frame, 121376, value11);
    store<U32>(frame, 121384, value4);
    value9 = load<U32>(frame, 40596);
    store<U32>(frame, 121388, value9);
    if (value9) {
        store<U32>(value9, 4, value51);
        value4 = load<U32>(frame, 121384);
    }
    if (value4) {
        store<U32>(value4, 8, value51);
    }
    if (!arg2) goto done76;
    if (value61 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value51);
    }
    if (load<U32>(arg2, 8) != value61) goto done76;
    store<U32>(arg2, 8, value51);
done76:;
    store<U32>(frame, 40596, 0u);
    store<U64>(frame, 40588, 0ull);
    store<U8>(value50, 16, U32(load<U8>(value60, 16)));
    store<U64>(value50, 8, load<U64>(value60, 8));
    store<U64>(value50, 0, load<U64>(value60, 0));
    store<U32>(value49, 8, load<U32>(value59, 8));
    store<U64>(value49, 0, load<U64>(value59, 0));
    store<U64>(value59, 0, 0ull);
    store<U32>(value59, 8, 0u);
    store<U64>(value104, 8, load<U64>(value109, 8));
    store<U64>(value104, 0, load<U64>(value109, 0));
    store<U32>(value103, 8, load<U32>(value108, 8));
    store<U64>(value103, 0, load<U64>(value108, 0));
    store<U8>(value48, 16, U32(load<U8>(value58, 16)));
    store<U64>(value48, 8, load<U64>(value58, 8));
    store<U64>(value48, 0, load<U64>(value58, 0));
    store<U32>(value47, 8, load<U32>(value57, 8));
    store<U64>(value47, 0, load<U64>(value57, 0));
    store<U64>(value57, 0, 0ull);
    store<U32>(value57, 8, 0u);
    store<U64>(value102, 8, load<U64>(value107, 8));
    store<U64>(value102, 0, load<U64>(value107, 0));
    store<F32>(frame, 121500, value166);
    store<U8>(value46, 16, U32(load<U8>(value56, 16)));
    store<U64>(value46, 8, load<U64>(value56, 8));
    store<U64>(value46, 0, load<U64>(value56, 0));
    store<U32>(value45, 8, load<U32>(value55, 8));
    store<U64>(value45, 0, load<U64>(value55, 0));
    store<U64>(value55, 0, 0ull);
    store<U32>(value55, 8, 0u);
    store<U64>(value101, 8, load<U64>(value106, 8));
    store<U64>(value101, 0, load<U64>(value106, 0));
    store<F32>(frame, 121552, value167);
    value9 = load<U32>(frame, 40764);
    store<U32>(frame, 40764, 0u);
    store<U32>(frame, 121556, value9);
    store<U64>(value24, 21, load<U64>(value26, 21));
    store<U64>(value24, 16, load<U64>(value26, 16));
    store<U64>(value24, 8, load<U64>(value26, 8));
    store<U64>(value24, 0, load<U64>(value26, 0));
    store<U32>(frame, 121600, value5);
    store<U32>(frame, 121596, value8);
    store<U32>(frame, 121592, value6);
    store<U32>(frame, 40808, 0u);
    store<U64>(frame, 40800, 0ull);
    store<U16>(value44, 16, U32(load<U16>(value54, 16)));
    store<U64>(value44, 8, load<U64>(value54, 8));
    store<U64>(value44, 0, load<U64>(value54, 0));
    store<U8>(value43, 16, U32(load<U8>(value53, 16)));
    store<U64>(value43, 8, load<U64>(value53, 8));
    store<U64>(value43, 0, load<U64>(value53, 0));
    store<U32>(value42, 8, load<U32>(value52, 8));
    store<U64>(value42, 0, load<U64>(value52, 0));
    store<U64>(value52, 0, 0ull);
    store<U32>(value52, 8, 0u);
    store<U64>(value100, 8, load<U64>(value105, 8));
    store<U64>(value100, 0, load<U64>(value105, 0));
    store<U32>(frame, 121684, 1u);
    copydest2 = copymemory(value156, copydest, 108u);
    store<U32>(value38, 24, load<U32>(value25, 24));
    store<U64>(value38, 16, load<U64>(value25, 16));
    store<U64>(value38, 8, load<U64>(value25, 8));
    store<U64>(value38, 0, load<U64>(value25, 0));
    store<U32>(frame, 202280, arg2);
    store<U8>(frame, 202276, value11);
    store<U32>(frame, 202284, value4);
    value11 = load<U32>(frame, 121388);
    store<U32>(frame, 202288, value11);
    if (value11) {
        store<U32>(value11, 4, value96);
    }
    if (value4) {
        store<U32>(value4, 8, value96);
    }
    if (!arg2) goto done80;
    if (value51 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 4, value96);
    }
    if (load<U32>(arg2, 8) != value51) goto done80;
    store<U32>(arg2, 8, value96);
done80:;
    store<U32>(frame, 121388, 0u);
    store<U64>(frame, 121380, 0ull);
    store<U8>(value95, 16, U32(load<U8>(value50, 16)));
    store<U64>(value95, 8, load<U64>(value50, 8));
    store<U64>(value95, 0, load<U64>(value50, 0));
    store<U32>(value94, 8, load<U32>(value49, 8));
    store<U64>(value94, 0, load<U64>(value49, 0));
    store<U64>(value49, 0, 0ull);
    store<U32>(value49, 8, 0u);
    store<U64>(value130, 8, load<U64>(value104, 8));
    store<U64>(value130, 0, load<U64>(value104, 0));
    store<U32>(value129, 8, load<U32>(value103, 8));
    store<U64>(value129, 0, load<U64>(value103, 0));
    store<U8>(value93, 16, U32(load<U8>(value48, 16)));
    store<U64>(value93, 8, load<U64>(value48, 8));
    store<U64>(value93, 0, load<U64>(value48, 0));
    store<U32>(value92, 8, load<U32>(value47, 8));
    store<U64>(value92, 0, load<U64>(value47, 0));
    store<U64>(value47, 0, 0ull);
    store<U32>(value47, 8, 0u);
    store<U64>(value128, 8, load<U64>(value102, 8));
    store<U64>(value128, 0, load<U64>(value102, 0));
    store<F32>(frame, 202400, value166);
    store<U8>(value91, 16, U32(load<U8>(value46, 16)));
    store<U64>(value91, 8, load<U64>(value46, 8));
    store<U64>(value91, 0, load<U64>(value46, 0));
    store<U32>(value90, 8, load<U32>(value45, 8));
    store<U64>(value90, 0, load<U64>(value45, 0));
    store<U64>(value45, 0, 0ull);
    store<U32>(value45, 8, 0u);
    store<U64>(value127, 8, load<U64>(value101, 8));
    store<U64>(value127, 0, load<U64>(value101, 0));
    store<F32>(frame, 202452, value167);
    arg2 = load<U32>(frame, 121556);
    store<U32>(frame, 121556, 0u);
    store<U32>(frame, 202456, arg2);
    store<U64>(value37, 21, load<U64>(value24, 21));
    store<U64>(value37, 16, load<U64>(value24, 16));
    store<U64>(value37, 8, load<U64>(value24, 8));
    store<U64>(value37, 0, load<U64>(value24, 0));
    store<U32>(frame, 202500, value5);
    store<U32>(frame, 202496, value8);
    store<U32>(frame, 202492, value6);
    store<U32>(frame, 121600, 0u);
    store<U64>(frame, 121592, 0ull);
    store<U16>(value89, 16, U32(load<U16>(value44, 16)));
    store<U64>(value89, 8, load<U64>(value44, 8));
    store<U64>(value89, 0, load<U64>(value44, 0));
    store<U8>(value88, 16, U32(load<U8>(value43, 16)));
    store<U64>(value88, 8, load<U64>(value43, 8));
    store<U64>(value88, 0, load<U64>(value43, 0));
    store<U32>(value87, 8, load<U32>(value42, 8));
    store<U64>(value87, 0, load<U64>(value42, 0));
    store<U64>(value42, 0, 0ull);
    store<U32>(value42, 8, 0u);
    store<U64>(value126, 8, load<U64>(value100, 8));
    store<U64>(value126, 0, load<U64>(value100, 0));
    store<U32>(frame, 202584, 1u);
    value9 = copymemory(value163, copydest2, 108u);
    indirect1569((frame + 121344u));
    indirect1569((frame + 40552u));
    indirect1569((frame + 104u));
    textview{frame, 242708}.release();
    word0 = browserhooks398(value159);
    arg2 = load<U32>(frame, 243532);
    store<U32>(frame, 243532, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 243500}.release();
    textview{frame, 243448}.release();
    textview{frame, 243388}.release();
    arg2 = load<U32>(frame, 243356);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 243364);
        value5 = load<U32>(frame, 243360);
        if (value5) {
            store<U32>(value5, 8, value4);
            value4 = load<U32>(frame, 243364);
            goto done88;
        }
        store<U32>(arg2, 4, value4);
    done88:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value5);
        store<U32>(frame, 243364, 0u);
        store<U64>(frame, 243356, 0ull);
    }
    word0 = browserhooks398(value161);
    arg2 = load<U32>(frame, 243248);
    store<U32>(frame, 243248, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 243216}.release();
    textview{frame, 243164}.release();
    textview{frame, 243104}.release();
    arg2 = load<U32>(frame, 243072);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 243080);
        value5 = load<U32>(frame, 243076);
        if (value5) {
            store<U32>(value5, 8, value4);
            value4 = load<U32>(frame, 243080);
            goto done95;
        }
        store<U32>(arg2, 4, value4);
    done95:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value5);
        store<U32>(frame, 243080, 0u);
        store<U64>(frame, 243072, 0ull);
    }
    word0 = browserhooks398(value99);
    arg2 = load<U32>(frame, 242968);
    store<U32>(frame, 242968, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 242936}.release();
    textview{frame, 242884}.release();
    textview{frame, 242824}.release();
    arg2 = load<U32>(frame, 242792);
    if (arg2) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) - 1u));
        value4 = load<U32>(frame, 242800);
        value5 = load<U32>(frame, 242796);
        if (value5) {
            store<U32>(value5, 8, value4);
            value4 = load<U32>(frame, 242800);
            goto done102;
        }
        store<U32>(arg2, 4, value4);
    done102:;
        store<U32>((value4 ? (value4 + 4u) : (arg2 + 8u)), 0u, value5);
    }
    value14 = load<U8>(frame, 161792);
    value4 = value10 + (value14 * 456u);
    store<U32>(value4, 32, load<U32>(value38, 24));
    store<U64>(value4, 24, load<U64>(value38, 16));
    store<U64>(value4, 16, load<U64>(value38, 8));
    arg2 = value4 + 8u;
    store<U64>(arg2, 0, load<U64>(value38, 0));
    store<U8>(value4, 36, U32(load<U8>(frame, 202276)));
    value8 = value4 + 40u;
    value11 = load<U32>(frame, 202280);
    store<U32>(value8, 0, value11);
    value6 = load<U32>(frame, 202288);
    store<U32>(value4, 48, value6);
    value5 = load<U32>(frame, 202284);
    store<U32>(value4, 44, value5);
    if (value6) {
        store<U32>(value6, 4, value8);
        value5 = load<U32>(arg2, 36);
    }
    if (value5) {
        store<U32>(value5, 8, value8);
    }
    value5 = value14 + 1u;
    if (!value11) goto done106;
    if (value96 == load<U32>(value11, 4)) {
        store<U32>(value11, 4, value8);
    }
    if (load<U32>(value11, 8) != value96) goto done106;
    store<U32>(value11, 8, value8);
done106:;
    store<U32>(frame, 202288, 0u);
    store<U64>(frame, 202280, 0ull);
    store<U8>(arg2, 60, U32(load<U8>(value95, 16)));
    store<U64>(arg2, 52, load<U64>(value95, 8));
    store<U64>(arg2, 44, load<U64>(value95, 0));
    store<U32>(arg2, 72, load<U32>(value94, 8));
    store<U64>((arg2 + 64u), 0u, load<U64>(value94, 0));
    store<U64>(value94, 0, 0ull);
    store<U32>(value94, 8, 0u);
    store<U64>(arg2, 84, load<U64>(value130, 8));
    store<U64>(arg2, 76, load<U64>(value130, 0));
    store<U32>(arg2, 100, load<U32>(value129, 8));
    store<U64>(arg2, 92, load<U64>(value129, 0));
    store<U64>(arg2, 104, load<U64>(value93, 0));
    store<U64>(arg2, 112, load<U64>(value93, 8));
    store<U8>(arg2, 120, U32(load<U8>(value93, 16)));
    store<U64>(arg2, 124, load<U64>(value92, 0));
    store<U32>(arg2, 132, load<U32>(value92, 8));
    store<U32>(value92, 8, 0u);
    store<U64>(value92, 0, 0ull);
    store<U64>(arg2, 144, load<U64>(value128, 8));
    store<U64>(arg2, 136, load<U64>(value128, 0));
    store<F32>(value4, 160, load<F32>(frame, 202400));
    store<U8>(arg2, 172, U32(load<U8>(value91, 16)));
    store<U64>(arg2, 164, load<U64>(value91, 8));
    store<U64>(arg2, 156, load<U64>(value91, 0));
    store<U32>(arg2, 184, load<U32>(value90, 8));
    store<U64>(arg2, 176, load<U64>(value90, 0));
    store<U64>(value90, 0, 0ull);
    store<U32>(value90, 8, 0u);
    store<U64>(arg2, 196, load<U64>(value127, 8));
    store<U64>(arg2, 188, load<U64>(value127, 0));
    store<F32>(value4, 212, load<F32>(frame, 202452));
    store<U32>(value4, 216, load<U32>(frame, 202456));
    store<U64>(arg2, 233, load<U64>(value37, 21));
    store<U64>(arg2, 228, load<U64>(value37, 16));
    store<U64>(arg2, 220, load<U64>(value37, 8));
    store<U64>(arg2, 212, load<U64>(value37, 0));
    store<U32>(value4, 252, load<U32>(frame, 202492));
    store<U32>(value4, 256, load<U32>(frame, 202496));
    store<U32>(value4, 260, load<U32>(frame, 202500));
    store<U64>(frame, 202496, 0ull);
    store<U16>(arg2, 272, U32(load<U16>(value89, 16)));
    store<U64>(arg2, 264, load<U64>(value89, 8));
    store<U64>(arg2, 256, load<U64>(value89, 0));
    store<U8>(value4, 308, U32(load<U8>(value88, 16)));
    store<U64>(value4, 300, load<U64>(value88, 8));
    store<U64>(value4, 292, load<U64>(value88, 0));
    store<U32>(value4, 320, load<U32>(value87, 8));
    store<U64>(value4, 312, load<U64>(value87, 0));
    store<U64>(value87, 0, 0ull);
    store<U32>(value87, 8, 0u);
    store<U64>(value4, 332, load<U64>(value126, 8));
    store<U64>(value4, 324, load<U64>(value126, 0));
    store<U32>(value4, 344, load<U32>(frame, 202584));
    word0 = copymemory((value4 + 348u), value9, 108u);
    store<U8>(frame, 161792, value5);
done11:;
    ++arg1;
    word0 = arg1;
    if (word0 != 10u) {
        arg2 = U32(load<U8>(value41, 0));
        goto repeat10;
    }
    value6 = load<U8>(frame, 161792);
    if (!value6) goto done9;
    value39 = load<U8>(frame, 81008);
    value11 = value162 + (value39 * 4996u);
    store<U8>(value11, 0, 0u);
    value9 = value10 + (value6 * 456u);
    value4 = value11 + 4u;
    arg1 = value10;
    do {
        arg2 = value4;
        store<U32>(arg2, 32, load<U32>(arg1, 32));
        store<U64>(arg2, 24, load<U64>(arg1, 24));
        store<U64>(arg2, 16, load<U64>(arg1, 16));
        store<U64>(arg2, 8, load<U64>(arg1, 8));
        store<U8>(arg2, 36, U32(load<U8>(arg1, 36)));
        value8 = arg2 + 40u;
        value14 = arg1 + 40u;
        value5 = load<U32>(value14, 0);
        store<U32>(value8, 0, value5);
        value15 = load<U32>(arg1, 48);
        store<U32>(arg2, 48, value15);
        value4 = load<U32>(arg1, 44);
        store<U32>(arg2, 44, value4);
        if (value15) {
            store<U32>(value15, 4, value8);
            value4 = load<U32>(arg2, 44);
        }
        if (value4) {
            store<U32>(value4, 8, value8);
        }
        if (!value5) goto done112;
        if (value14 == load<U32>(value5, 4)) {
            store<U32>(value5, 4, value8);
        }
        if (load<U32>(value5, 8) != value14) goto done112;
        store<U32>(value5, 8, value8);
    done112:;
        value4 = arg2 + 456u;
        store<U32>(arg1, 48, 0u);
        store<U64>(arg1, 40, 0ull);
        store<U8>(arg2, 68, U32(load<U8>(arg1, 68)));
        store<U64>(arg2, 60, load<U64>(arg1, 60));
        store<U64>(arg2, 52, load<U64>(arg1, 52));
        store<U32>(arg2, 80, load<U32>(arg1, 80));
        store<U64>(arg2, 72, load<U64>(arg1, 72));
        store<U32>(arg1, 80, 0u);
        store<U64>(arg1, 72, 0ull);
        store<U64>(arg2, 92, load<U64>(arg1, 92));
        store<U64>(arg2, 84, load<U64>(arg1, 84));
        store<U64>(arg2, 100, load<U64>(arg1, 100));
        store<U32>(arg2, 108, load<U32>(arg1, 108));
        store<U64>(arg2, 112, load<U64>(arg1, 112));
        store<U64>(arg2, 120, load<U64>(arg1, 120));
        store<U8>(arg2, 128, U32(load<U8>(arg1, 128)));
        store<U64>(arg2, 132, load<U64>(arg1, 132));
        store<U32>(arg2, 140, load<U32>(arg1, 140));
        store<U32>(arg1, 140, 0u);
        store<U64>(arg1, 132, 0ull);
        store<U64>(arg2, 152, load<U64>(arg1, 152));
        store<U64>(arg2, 144, load<U64>(arg1, 144));
        store<F32>(arg2, 160, load<F32>(arg1, 160));
        store<U8>(arg2, 180, U32(load<U8>(arg1, 180)));
        store<U64>(arg2, 172, load<U64>(arg1, 172));
        store<U64>(arg2, 164, load<U64>(arg1, 164));
        store<U32>(arg2, 192, load<U32>(arg1, 192));
        store<U64>(arg2, 184, load<U64>(arg1, 184));
        store<U64>(arg1, 184, 0ull);
        store<U32>(arg1, 192, 0u);
        store<U64>(arg2, 204, load<U64>(arg1, 204));
        store<U64>(arg2, 196, load<U64>(arg1, 196));
        store<F32>(arg2, 212, load<F32>(arg1, 212));
        value5 = load<U32>(arg1, 216);
        store<U32>(arg1, 216, 0u);
        store<U32>(arg2, 216, value5);
        store<U64>(arg2, 220, load<U64>(arg1, 220));
        store<U64>(arg2, 228, load<U64>(arg1, 228));
        store<U64>(arg2, 236, load<U64>(arg1, 236));
        store<U64>(arg2, 241, load<U64>(arg1, 241));
        store<U32>(arg2, 252, load<U32>(arg1, 252));
        store<U32>(arg2, 256, load<U32>(arg1, 256));
        store<U32>(arg2, 260, load<U32>(arg1, 260));
        store<U32>(arg1, 260, 0u);
        store<U64>(arg1, 252, 0ull);
        store<U16>(arg2, 280, U32(load<U16>(arg1, 280)));
        store<U64>(arg2, 272, load<U64>(arg1, 272));
        store<U64>(arg2, 264, load<U64>(arg1, 264));
        store<U8>(arg2, 308, U32(load<U8>(arg1, 308)));
        store<U64>(arg2, 300, load<U64>(arg1, 300));
        store<U64>(arg2, 292, load<U64>(arg1, 292));
        store<U32>(arg2, 320, load<U32>(arg1, 320));
        store<U64>(arg2, 312, load<U64>(arg1, 312));
        store<U64>(arg1, 312, 0ull);
        store<U32>(arg1, 320, 0u);
        store<U64>(arg2, 332, load<U64>(arg1, 332));
        store<U64>(arg2, 324, load<U64>(arg1, 324));
        store<U32>(arg2, 344, load<U32>(arg1, 344));
        word0 = copymemory((arg2 + 348u), (arg1 + 348u), 108u);
        arg1 = arg1 + 456u;
        word0 = arg1;
    } while (word0 != value9);
    store<U8>(value11, 0, value6);
    arg1 = value10;
    do {
        textview{arg1, 312}.release();
        value5 = load<U32>(arg1, 260);
        arg2 = load<U32>(arg1, 252);
        if (arg2) {
            value138 = value5 + (arg2 * 240u);
            do {
                value14 = load<U32>(value5, 228);
                if (value14 != 4294967295u) {
                    arg2 = load<U32>(value5, 200);
                    if (arg2) {
                        store<U32>(arg2, 196, load<U32>(value5, 196));
                        goto done119;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done119;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done119:;
                    value4 = load<U32>(value5, 196);
                    if (value4) {
                        store<U32>(value4, 200, arg2);
                    }
                    store<U64>(value5, 196, 0ull);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    arg2 = clientstate::commandcapacity::get();
                    word0 = arg2;
                    value6 = clientstate::commandbytes::get();
                    value8 = value6 + 1u;
                    word1 = value8;
                    if (word0 >= word1) {
                        arg2 = clientstate::commanddata::get();
                        goto done123;
                    }
                    arg2 = arg2 ? (arg2 << 1) : 64u;
                    do {
                        value4 = arg2;
                        arg2 = value4 << 1;
                    } while (value4 < value8);
                    value15 = clientstate::commanddata::get();
                    arg2 = allocblock(value4);
                    copydest3 = copymemory(arg2, value15, value6);
                    freeblock(value15);
                    clientstate::commanddata::set(copydest3);
                    clientstate::commandcapacity::set(value4);
                done123:;
                    store<U8>((arg2 + value6), 0u, 1u);
                    clientstate::commandbytes::set(value8);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    arg2 = clientstate::commandcapacity::get();
                    word0 = arg2;
                    value6 = value6 + 5u;
                    word1 = value6;
                    if (word0 >= word1) {
                        arg2 = clientstate::commanddata::get();
                        goto done127;
                    }
                    arg2 = arg2 ? (arg2 << 1) : 64u;
                    do {
                        value4 = arg2;
                        arg2 = value4 << 1;
                    } while (value4 < value6);
                    value15 = clientstate::commanddata::get();
                    arg2 = allocblock(value4);
                    copydest4 = copymemory(arg2, value15, value8);
                    freeblock(value15);
                    clientstate::commanddata::set(copydest4);
                    clientstate::commandcapacity::set(value4);
                done127:;
                    store<U32>((arg2 + value8), 0u, value14);
                    clientstate::commandbytes::set(value6);
                    arg2 = clientstate::canvasfreecapacity::get();
                    word0 = arg2;
                    value8 = clientstate::canvasfreecount::get();
                    value6 = value8 + 1u;
                    word1 = value6;
                    if (word0 >= word1) {
                        arg2 = clientstate::canvasfreeids::get();
                        goto done130;
                    }
                    arg2 = arg2 ? (arg2 << 1) : 16u;
                    do {
                        value4 = arg2;
                        arg2 = value4 << 1;
                    } while (value4 < value6);
                    value15 = clientstate::canvasfreeids::get();
                    arg2 = allocblock((value4 << 2));
                    copydest5 = copymemory(arg2, value15, (value8 << 2));
                    freeblock(value15);
                    clientstate::canvasfreeids::set(copydest5);
                    clientstate::canvasfreecapacity::set(value4);
                done130:;
                    store<U32>((arg2 + (value8 << 2)), 0u, value14);
                    clientstate::canvasfreecount::set(value6);
                    store<U32>(value5, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value5, 196)) goto done2;
                if (load<U32>(value5, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == value5) goto done2;
                value5 = value5 + 240u;
                word0 = value5;
            } while (word0 != value138);
            value5 = load<U32>(arg1, 260);
        }
        store<U32>(arg1, 252, 0u);
        freeblock(value5);
        arg2 = load<U32>(arg1, 216);
        store<U32>(arg1, 216, 0u);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        textview{arg1, 184}.release();
        textview{arg1, 132}.release();
        textview{arg1, 72}.release();
        value4 = load<U32>(arg1, 40);
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) - 1u));
            arg2 = load<U32>(arg1, 48);
            value5 = load<U32>(arg1, 44);
            if (value5) {
                store<U32>(value5, 8, arg2);
                arg2 = load<U32>(arg1, 48);
                goto done138;
            }
            store<U32>(value4, 4, arg2);
        done138:;
            store<U32>((arg2 ? (arg2 + 4u) : (value4 + 8u)), 0u, value5);
            store<U32>(arg1, 48, 0u);
            store<U64>(arg1, 40, 0ull);
        }
        arg1 = arg1 + 456u;
        word0 = arg1;
    } while (word0 != value9);
    store<U32>(value11, 4564, load<U32>(frame, 166356));
    word0 = copymemory((value11 + 4568u), value164, 428u);
    store<U8>(frame, 81008, (value39 + 1u));
done9:;
    value41 = value41 + 16u;
    if (value41 != value155) goto repeat8;
branch7:;
    value13 = frame + 81008u;
    arg1 = browserhooks983(((frame + 104u) | 4u), value13);
    store<U8>(frame, 40544, 0u);
    store<U8>(frame, 40440, 0u);
    store<U32>(frame, 40436, 0u);
    store<U8>(frame, 40552, U32(load<U8>(frame, 104)));
    arg2 = browserhooks983(((frame + 40552u) | 4u), arg1);
    store<U32>(frame, 80884, load<U32>(frame, 40436));
    arg3 = copymemory((frame + 80888u), (frame + 40440u), 108u);
    store<U8>(frame, 121344, U32(load<U8>(frame, 40552)));
    value4 = browserhooks983(((frame + 121344u) | 4u), arg2);
    store<U32>(frame, 161676, load<U32>(frame, 80884));
    copydest6 = copymemory((frame + 161680u), arg3, 108u);
    store<U8>(frame, 202240, U32(load<U8>(frame, 121344)));
    arg3 = browserhooks983(((frame + 202240u) | 4u), value4);
    store<U32>(frame, 242572, load<U32>(frame, 161676));
    copydest7 = copymemory((frame + 242576u), copydest6, 108u);
    store<U32>(frame, 161792, 4557276u);
    store<U8>(frame, 161796, U32(load<U8>(frame, 202240)));
    value10 = browserhooks983(value151, arg3);
    value98 = frame + 202128u;
    store<U32>(value98, 0, load<U32>(frame, 242572));
    copydest8 = copymemory((frame + 202132u), copydest7, 108u);
    browserhooks785(arg3);
    arg3 = newblock(40448u);
    store<U32>(arg3, 0, 4557276u);
    store<U8>(arg3, 4, U32(load<U8>(frame, 161796)));
    word0 = browserhooks983((arg3 + 8u), value10);
    store<U32>((arg3 + 40336u), 0u, load<U32>(value98, 0));
    word0 = copymemory((arg3 + 40340u), copydest8, 108u);
    store<U32>(frame, 161792, 4557276u);
    browserhooks785(value10);
    browserhooks785(value4);
    browserhooks785(arg2);
    browserhooks785(arg1);
    browserhooks785(value13);
    word0 = value132;
    word1 = load<U32>(value132, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    if (load<U8>(value7, 56)) {
        arg1 = load<U32>(value7, 52);
        store<U32>(value7, 52, 0u);
        if (arg1) {
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value4 = load<U32>(value7, 48);
        arg1 = load<U32>(value7, 40);
        if (arg1) {
            value13 = value4 + (arg1 << 5);
            value168 = load<U64>(4429136u, 0);
            do {
                arg2 = load<U32>(value4, 8);
                value10 = load<U32>(value4, 0);
                if (value10) {
                    arg1 = arg2;
                    if (value10 & 1u) {
                        arg1 = load<U8>(arg2, 52);
                        word0 = arg1;
                        if (word0 != 255u) {
                            store<U64>(frame, 161792, value168);
                            word0 = frame + 202240u;
                            word1 = arg2 + 4u;
                            word2 = load<U32>(((frame + 161792u) + (arg1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(arg2, 52, 255u);
                        arg1 = arg2 + 56u;
                    }
                    if ((value10 - 1u) & 536870911u) {
                        arg2 = arg2 + (value10 * 56u);
                        do {
                            value10 = load<U8>(arg1, 52);
                            if (!(value10 != 255u)) goto branch149;
                            store<U64>(frame, 161792, value168);
                            word0 = frame + 202240u;
                            word1 = arg1 + 4u;
                            word2 = load<U32>(((frame + 161792u) + (value10 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch149:;
                            store<U8>(arg1, 52, 255u);
                            value10 = load<U8>(arg1, 108);
                            if (!(value10 != 255u)) goto branch150;
                            store<U64>(frame, 161792, value168);
                            word0 = frame + 202240u;
                            word1 = arg1 + 60u;
                            word2 = load<U32>(((frame + 161792u) + (value10 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch150:;
                            store<U8>(arg1, 108, 255u);
                            arg1 = arg1 + 112u;
                            word0 = arg1;
                        } while (word0 != arg2);
                    }
                    arg2 = load<U32>(value4, 8);
                }
                store<U32>(value4, 0, 0u);
                freeblock(arg2);
                value4 = value4 + 32u;
                word0 = value4;
            } while (word0 != value13);
            value4 = load<U32>(value7, 48);
        }
        store<U32>(value7, 40, 0u);
        freeblock(value4);
    }
    store<U8>(value7, 0, value97);
    store<U64>(value7, 1, load<U64>(frame, 80));
    store<U64>(value7, 9, load<U64>(frame, 88));
    store<U64>(value7, 17, load<U64>(frame, 96));
    store<U32>(value7, 25, load<U32>(frame, 161792));
    store<U32>(value7, 28, (load<U32>((frame + 161795u), 0u)));
    store<U8>(value7, 56, 1u);
    store<U32>(value7, 52, arg3);
    store<U32>(value7, 48, value150);
    store<U32>(value7, 44, value152);
    store<U32>(value7, 40, value153);
    store<U8>(value7, 36, value154);
    store<U8>(value7, 32, U32((value148 | value149) != 0u));
done3:;
    clientmem::popframe(frame, 243632);
    return (value7 + 36u);
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

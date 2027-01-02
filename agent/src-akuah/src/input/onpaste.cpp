#include "functions.hpp"

// 原函式 6980
void onpaste(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(48);
    value2 = textlength(input);
    if (!load<U32>(5438100u, 0)) goto done2;
    if (value2 >= 4294967280u) goto done5;
    if (value2 >= 11u) {
        value4 = (value2 + 16u) & 4294967280u;
        value1 = newblock(value4);
        store<U32>(frame, 24, (value4 | 2147483648u));
        store<U32>(frame, 16, value1);
        store<U32>(frame, 20, value2);
        goto done7;
    }
    store<U8>(frame, 27, value2);
    value1 = frame + 16u;
    if (value2) {
    done7:;
        word0 = copymemory(value1, input, value2);
    }
    store<U8>((value1 + value2), 0u, 0u);
    word0 = load<U32>(frame, 16);
    value2 = load<U8>(frame, 27);
    value1 = S32(S8(value2)) < 0;
    value5 = value1 ? word0 : (frame + 16u);
    input = 0u;
    word0 = load<U32>(frame, 20);
    value2 = value1 ? word0 : value2;
    if (!value2) goto branch9;
    input = value2;
    value4 = 0u;
repeat10:;
    value1 = value4 + value5;
    if (input <= value4) goto done13;
    value2 = value4 + 1u;
    value6 = 4294967295u;
    switch ((U32(load<U8>(value1, 0)) - 10u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done12;
        default: goto done13;
    }
done13:;
    value2 = value4 + 4u;
    word0 = value2;
    if (word0 <= input) {
        value6 = 4294967292u;
        if (!comparebytes(value1, 303349u, 4u)) goto done12;
        if (!comparebytes(value1, 303340u, 4u)) goto done12;
    }
    value2 = value4 + 3u;
    word1 = value2;
    if (input < word1) goto done11;
    value6 = 4294967293u;
    if (!comparebytes(value1, 303310u, 3u)) goto done12;
    if (!comparebytes(value1, 303314u, 3u)) goto done12;
    if (!comparebytes(value1, 303362u, 3u)) goto done12;
    if (!comparebytes(value1, 303354u, 3u)) goto done12;
    if (comparebytes(value1, 303345u, 3u)) goto done11;
done12:;
    word0 = buffers447(value1, (value2 + value5), (input - value2));
    input = input + value6;
    --value4;
done11:;
    ++value4;
    word0 = value4;
    if (word0 < input) goto repeat10;
branch9:;
    store<U8>((input + value5), 0u, 0u);
    resizetextzeroed((frame + 16u), input);
    input = load<U32>(6568176u, 0);
    word0 = input;
    if (!word0) {
        sdlerror(369433u, 0u);
        goto done15;
    }
    word0 = load<U32>(frame, 16);
    word2 = S32(load<S8>(frame, 27)) < 0;
    value2 = word2 ? word0 : (frame + 16u);
    value2 = value2 ? value2 : 4601969u;
    value1 = load<U32>(input, 324);
    if (value1) {
        word0 = reinterpret_cast<U32(*)(U32, U32)>(value1)(input, value2);
        goto done15;
    }
    value1 = load<U32>(input, 396);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = textlength(value2) + 1u;
    word1 = clientstate::allocatehook::get();
    value4 = reinterpret_cast<U32(*)(U32)>(word1)((value1 ? value1 : 1u));
    if (value4) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word0 = copymemory(value4, value2, value1);
    }
    store<U32>(input, 396, value4);
done15:;
    value2 = U32(load<S8>(frame, 27));
    value1 = load<U32>(frame, 16);
    value5 = load<U32>(5438100u, 0);
    input = load<U32>(value5, 628);
    word0 = input;
    if (word0 == 4294967295u) {
        input = load<U32>(value5, 644);
        value4 = load<U32>(value5, 640);
        goto done20;
    }
    store<U32>(frame, 0, input);
    store<U32>(frame, 4, (frame + 32u));
    store<U32>(frame, 8, (frame + 44u));
    word0 = browserint(4622086u, 443514u, frame);
    value4 = load<U32>(frame, 32);
    input = load<U32>(frame, 44);
    store<U32>(value5, 644, input);
    store<U32>(value5, 640, value4);
done20:;
    if (input != value4) {
        browserhooks2453(value5);
    }
    value7 = load<U32>(value5, 636);
    word0 = value7;
    word1 = load<U32>(value5, 660);
    input = load<U8>(value5, 667);
    value10 = S32((input << 24)) >> (24 & 31);
    value6 = U32(S32(value10) < 0) ? word1 : input;
    word1 = value6;
    if (word0 < word1) goto done3;
    value8 = value7 - value6;
    value9 = U32(S32(value2) < 0) ? value1 : (frame + 16u);
    value2 = textlength(value9);
repeat23:;
    value4 = 0u;
    input = 0u;
    value1 = value2;
    word0 = value1;
    if (S32(word0) < 0) {
        value1 = textlength(value9);
    }
    if (S32(value1) <= 0) {
        if ((value2 + value6) > value7) goto done26;
        goto done25;
    }
    do {
        word0 = U32(load<U8>((value4 + value9), 0u)) + 443904u;
        word0 = (U32(load<U8>(word0, 0)) + (input & 255u)) + 444160u;
        input = load<U8>(word0, 0);
        word0 = input;
        if (word0 == 12u) goto done26;
        ++value4;
        word0 = value4;
    } while (word0 != value1);
    if (input) goto done26;
    if ((value2 + value6) <= value7) goto done25;
done26:;
    value2 = U32(U32(value2 > value8) ? value8 : (value2 - 1u));
    goto repeat23;
done25:;
    if (!value2) goto done3;
    input = load<U32>(value5, 640);
    word1 = input;
    if (value6 < word1) goto done5;
    value7 = value5 + 656u;
    value1 = load<U32>(value7, 0);
    value4 = 0u;
    store<U32>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    value8 = frame + 32u;
    reservetext(value8, (value2 + value6));
    value1 = U32(S32(value10) < 0) ? value1 : value7;
    word0 = appendtextbytes(value8, value1, input);
    word0 = appendtextbytes(word0, value9, value2);
    value6 = appendtextbytes(word0, (input + value1), (value6 - input));
    value8 = load<U32>(value6, 0);
    input = load<U8>(value6, 11);
    value10 = S32((input << 24)) >> (24 & 31);
    value1 = S32(value10) < 0;
    value9 = value1 ? value8 : value6;
    word0 = load<U32>(value6, 4);
    value1 = value1 ? word0 : input;
    word0 = value1;
    if (S32(word0) < 0) {
        value1 = textlength(value9);
    }
    if (S32(value1) > 0) {
        input = 0u;
        do {
            word0 = U32(load<U8>((value4 + value9), 0u)) + 443904u;
            word0 = (U32(load<U8>(word0, 0)) + (input & 255u)) + 444160u;
            input = load<U8>(word0, 0);
            word0 = input;
            if (word0 == 12u) goto done4;
            ++value4;
            word0 = value4;
        } while (word0 != value1);
        if (input) goto done4;
    }
    if (S32(load<S8>(value5, 667)) < 0) {
        freeblock(load<U32>(value7, 0));
    }
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U32>(value7, 8, load<U32>(value6, 8));
    store<U8>(value5, 633, 0u);
    input = load<U32>(value5, 640) + value2;
    store<U32>(value5, 640, input);
    store<U32>(value5, 652, input);
    store<U32>(value5, 648, input);
    store<U32>(value5, 644, input);
    goto done3;
done5:;
    abortapp();
    __builtin_trap();
done4:;
    if (S32(value10) >= 0) goto done3;
    freeblock(value8);
done3:;
    textview{frame, 16}.release();
done2:;
    clientmem::popframe(frame, 48);
}

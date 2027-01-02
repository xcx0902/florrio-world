#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 399
U32 localization399(U64 input) {
    U32 frame = 0, value2 = 0, word0;
    frame = clientmem::pushframe(16);
    buffers386((frame + 8u), input);
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, input);
        store<U32>(frame, 0, (input >> (32ull & 63)));
        recordwriters381(376503u, frame);
        word0 = 0u;
        goto done2;
    }
    word0 = load<U32>(frame, 8);
done2:;
    value2 = word0;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 423
void localization423(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 60, arg2);
    value4 = load<U32>(5716248u, 0);
    if (value4) {
        owners1783(value4, (frame + 60u), arg3);
    }
    formatlabel((frame + 32u), arg2, load<U64>(arg3, 0), 1u);
    store<U32>(frame, 52, 0u);
    store<U16>(frame, 27, 2u);
    store<U32>(frame, 23, 0u);
    store<U8>(frame, 22, 255u);
    store<U16>(frame, 20, 65535u);
    store<U32>(frame, 16, 1096810496u);
    store<U64>(frame, 44, 0ull);
    store<U8>(frame, 40, 0u);
    value6 = load<U64>(frame, 32);
    store<U64>(frame, 8, value6);
    store<U64>(frame, 72, value6);
    indirect528((frame + 8u), (frame + 40u), (frame + 16u));
    value4 = load<U32>(frame, 52);
    word0 = value4;
    arg2 = load<U32>(frame, 44);
    if (!arg2) goto done3;
    arg2 = value4 + (arg2 << 5);
    arg1 = arg1 + 4u;
    do {
        indirect488(arg1, value4);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != arg2);
    value4 = load<U32>(frame, 52);
    word0 = value4;
    arg1 = load<U32>(frame, 44);
    if (!arg1) goto done3;
    value5 = value4 + (arg1 << 5);
    value6 = load<U64>(4429136u, 0);
    do {
        arg3 = load<U32>(value4, 8);
        arg1 = load<U32>(value4, 0);
        if (arg1) {
            arg2 = arg3;
            if (arg1 & 1u) {
                arg2 = load<U8>(arg3, 52);
                if (arg2 != 255u) {
                    store<U64>(frame, 72, value6);
                    word0 = frame + 64u;
                    word1 = arg3 + 4u;
                    word2 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(arg3, 52, 255u);
                arg2 = arg3 + 56u;
            }
            if ((arg1 - 1u) & 536870911u) {
                arg1 = arg3 + (arg1 * 56u);
                do {
                    arg3 = load<U8>(arg2, 52);
                    if (arg3 != 255u) {
                        store<U64>(frame, 72, value6);
                        word0 = frame + 64u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 72u) + (arg3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    arg3 = load<U8>(arg2, 108);
                    if (arg3 != 255u) {
                        store<U64>(frame, 72, value6);
                        word0 = frame + 64u;
                        word1 = arg2 + 60u;
                        word2 = load<U32>(((frame + 72u) + (arg3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 108, 255u);
                    arg2 = arg2 + 112u;
                    word0 = arg2;
                } while (word0 != arg1);
            }
            arg3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(arg3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value5);
    word0 = load<U32>(frame, 52);
done3:;
    value4 = word0;
    store<U32>(frame, 44, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 80);
}

// 原函式 457
void localization457(U32 arg1, U64 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(32);
    store<U8>(arg1, 43, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 8, arg3);
    store<U64>(arg1, 0, arg2);
    store<U64>(arg1, 60, 0ull);
    store<U8>(arg1, 46, U32(load<U8>(443313u, 0)));
    store<U16>(arg1, 44, U32(load<U16>(443311u, 0)));
    store<U8>(arg1, 28, 0u);
    store<U8>(arg1, 20, 0u);
    store<U8>(arg1, 16, 0u);
    value7 = arg1 + 32u;
    store<U8>(value7, 0, 0u);
    store<U64>(arg1, 52, 4710765211269055119ull);
    store<U8>(arg1, 49, 0u);
    store<U16>(arg1, 47, 0u);
    store<U32>(arg1, 68, 0u);
    value8 = U32((arg2 >> (32ull & 63)));
    arg3 = U32(arg2);
    if (load<U8>(arg4, 8)) {
        value4 = load<U32>(arg4, 4);
        store<U32>(frame, 16, 0u);
        store<U64>(frame, 8, 0ull);
        value6 = frame + 8u;
        reservetext(value6, ((value4 + value8) + 2u));
        word0 = appendcstring(value6, 423639u);
        word0 = appendtextbytes(word0, arg3, value8);
        word0 = appendcstring(word0, 427623u);
        word1 = load<U32>(arg4, 0);
        value6 = appendtextbytes(word0, word1, value4);
        word0 = load<U32>(arg1, 36);
        value9 = load<U8>(arg1, 43);
        value10 = S32((value9 << 24)) >> (24 & 31);
        value4 = U32(S32(value10) < 0) ? word0 : value9;
        word0 = value4;
        word1 = load<U32>(value6, 4);
        arg4 = load<U8>(value6, 11);
        word2 = arg4;
        value11 = S32((arg4 << 24)) >> (24 & 31);
        if (word0 != U32(U32(S32(value11) < 0) ? word1 : word2)) goto done4;
        value12 = load<U32>(value6, 0);
        arg4 = U32(U32(S32(value11) < 0) ? value12 : value6);
        value13 = S32(value10) < 0;
        word0 = value13;
        if (!word0) {
            if (!value10) goto done3;
            value4 = value7;
            do {
                word0 = load<U8>(value4, 0);
                if (word0 != U32(load<U8>(arg4, 0))) goto done4;
                ++arg4;
                ++value4;
                --value9;
            } while (value9);
            goto done3;
        }
        if (value4) goto done5;
        goto done3;
    }
    if (U32(load<U8>(6262864u, 0)) & 1u) {
        arg4 = load<U32>(6262860u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 81604759692ull);
    word0 = 6262860u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 381068u);
        store<U32>(frame, 0, 19u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262864u, 0, 1u);
done9:;
    store<U8>(frame, 16, 11u);
    store<U64>(frame, 8, arg2);
    formatlabel((frame + 24u), arg4, ((U64((frame + 8u))) | 4294967296ull), 1u);
    arg2 = load<U64>(frame, 24);
    arg4 = U32(arg2);
    value4 = textview{arg1, 32}.size(value6);
    word0 = value4;
    value9 = U32((arg2 >> (32ull & 63)));
    word1 = value9;
    if (word0 == word1) {
        if (!value4) goto done2;
        word0 = load<U32>(arg1, 32);
        if (!(comparebytes((value6 ? word0 : value7), arg4, value4))) goto done2;
    }
    if (load<U8>(arg1, 16)) {
        store<U8>(arg1, 16, 0u);
    }
    if (load<U8>(arg1, 28)) {
        store<U8>(arg1, 28, 0u);
    }
    assigntextbytes(value7, arg4, value9);
    goto done2;
done5:;
    word0 = load<U32>(value7, 0);
    if (!(comparebytes((value13 ? word0 : value7), arg4, value4))) goto done3;
done4:;
    if (load<U8>(arg1, 16)) {
        store<U8>(arg1, 16, 0u);
    }
    if (load<U8>(arg1, 28)) {
        store<U8>(arg1, 28, 0u);
    }
    if (S32(value10) < 0) {
        freeblock(load<U32>(value7, 0));
    }
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U32>(value7, 8, load<U32>(value6, 8));
    goto done2;
done3:;
    if (S32(value11) >= 0) goto done2;
    freeblock(value12);
done2:;
    if (value8) {
        arg1 = arg1 + 60u;
        value7 = arg3 + value8;
        arg4 = 1u;
        do {
            value4 = load<S8>(arg3, 0);
            value6 = U32((value4 - 48u) < 10u) | U32(((value4 | 32u) - 97u) < 26u);
            value8 = U32(!value6) | arg4;
            word0 = value8;
            if (!value6) goto done21;
            word0 = value8;
            if (!(arg4 & 1u)) goto done21;
            appendtextbyte(arg1, value4);
            word0 = 0u;
        done21:;
            arg4 = word0;
            ++arg3;
            word0 = arg3;
        } while (word0 != value7);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 458
U32 localization458(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    U64 value5 = 0, value6 = 0;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (!load<U8>(arg3, 8)) goto done3;
    word0 = load<U32>((arg1 - 25347u), 0u);
    if (load<U8>(word0, 6)) goto done3;
    arg1 = 0u;
    goto done2;
done3:;
    arg1 = 0u;
    value5 = load<U64>(arg3, 0);
    value4 = U32((value5 >> (32ull & 63)));
    word0 = value4;
    value6 = load<U64>(arg2, 8);
    if (word0 != (U32((value6 >> (32ull & 63))))) goto done2;
    if (value4) {
        if (comparebytes(U32(value5), U32(value6), value4)) goto done2;
    }
    if (load<U8>(6490644u, 0)) {
        arg2 = load<U32>(6490640u, 0);
        goto done5;
    }
    buffers386((value3 + 32u), 81604759692ull);
    word0 = 6490640u;
    if (!load<U8>(value3, 36)) {
        store<U32>(value3, 20, 381068u);
        store<U32>(value3, 16, 19u);
        recordwriters381(376503u, (value3 + 16u));
        word1 = 0u;
        goto done7;
    }
    word1 = load<U32>(value3, 32);
done7:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6490644u, 0, 1u);
    value5 = load<U64>(arg3, 0);
done5:;
    store<U8>(value3, 40, 11u);
    store<U64>(value3, 32, value5);
    arg1 = 1u;
    formatlabel((value3 + 48u), arg2, ((U64((value3 + 32u))) | 4294967296ull), 1u);
    store<U64>(value3, 8, load<U64>(value3, 48));
    recordwriters1512((value3 + 56u), (value3 + 8u));
    buffers521(load<U64>(value3, 56), 443311u);
done2:;
    clientmem::popframe(value3, 64);
    return arg1;
}

// 原函式 459
void localization459(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    U64 value3 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    if (load<U8>(arg2, 8)) {
        word0 = load<U32>((arg1 - 25347u), 0u);
        if (!load<U8>(word0, 6)) goto done2;
    }
    if (load<U8>(6490636u, 0)) {
        arg1 = load<U32>(6490632u, 0);
        goto done4;
    }
    buffers386((value2 + 32u), 81604759692ull);
    word0 = 6490632u;
    if (!load<U8>(value2, 36)) {
        store<U32>(value2, 20, 381068u);
        store<U32>(value2, 16, 19u);
        recordwriters381(376503u, (value2 + 16u));
        word1 = 0u;
        goto done6;
    }
    word1 = load<U32>(value2, 32);
done6:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6490636u, 0, 1u);
done4:;
    value3 = load<U64>(arg2, 0);
    store<U8>(value2, 40, 11u);
    store<U64>(value2, 32, value3);
    formatlabel((value2 + 48u), arg1, ((U64((value2 + 32u))) | 4294967296ull), 1u);
    store<U64>(value2, 8, load<U64>(value2, 48));
    recordwriters1512((value2 + 56u), (value2 + 8u));
    buffers521(load<U64>(value2, 56), 443311u);
done2:;
    clientmem::popframe(value2, 64);
}

// 原函式 490
void localization490(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 60, arg2);
    value4 = load<U32>(5582904u, 0);
    if (value4) {
        owners1783(value4, (frame + 60u), arg3);
    }
    formatlabel((frame + 32u), arg2, load<U64>(arg3, 0), 1u);
    store<U32>(frame, 52, 0u);
    store<U16>(frame, 27, 2u);
    store<U32>(frame, 23, 0u);
    store<U8>(frame, 22, 255u);
    store<U16>(frame, 20, 65535u);
    store<U32>(frame, 16, 1096810496u);
    store<U64>(frame, 44, 0ull);
    store<U8>(frame, 40, 0u);
    value6 = load<U64>(frame, 32);
    store<U64>(frame, 8, value6);
    store<U64>(frame, 72, value6);
    indirect528((frame + 8u), (frame + 40u), (frame + 16u));
    value4 = load<U32>(frame, 52);
    word0 = value4;
    arg2 = load<U32>(frame, 44);
    if (!arg2) goto done3;
    arg2 = value4 + (arg2 << 5);
    arg1 = arg1 + 4u;
    do {
        indirect488(arg1, value4);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != arg2);
    value4 = load<U32>(frame, 52);
    word0 = value4;
    arg1 = load<U32>(frame, 44);
    if (!arg1) goto done3;
    value5 = value4 + (arg1 << 5);
    value6 = load<U64>(4429136u, 0);
    do {
        arg3 = load<U32>(value4, 8);
        arg1 = load<U32>(value4, 0);
        if (arg1) {
            arg2 = arg3;
            if (arg1 & 1u) {
                arg2 = load<U8>(arg3, 52);
                if (arg2 != 255u) {
                    store<U64>(frame, 72, value6);
                    word0 = frame + 64u;
                    word1 = arg3 + 4u;
                    word2 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(arg3, 52, 255u);
                arg2 = arg3 + 56u;
            }
            if ((arg1 - 1u) & 536870911u) {
                arg1 = arg3 + (arg1 * 56u);
                do {
                    arg3 = load<U8>(arg2, 52);
                    if (arg3 != 255u) {
                        store<U64>(frame, 72, value6);
                        word0 = frame + 64u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 72u) + (arg3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    arg3 = load<U8>(arg2, 108);
                    if (arg3 != 255u) {
                        store<U64>(frame, 72, value6);
                        word0 = frame + 64u;
                        word1 = arg2 + 60u;
                        word2 = load<U32>(((frame + 72u) + (arg3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 108, 255u);
                    arg2 = arg2 + 112u;
                    word0 = arg2;
                } while (word0 != arg1);
            }
            arg3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(arg3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value5);
    word0 = load<U32>(frame, 52);
done3:;
    value4 = word0;
    store<U32>(frame, 44, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 80);
}

// 原函式 512
U32 localization512(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    U64 value9 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(6492024u, 0)) {
        value3 = load<U32>(6492020u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 64424904915ull);
    word0 = 6492020u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 395475u);
        store<U32>(frame, 16, 15u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6492024u, 0, 1u);
done2:;
    store<U8>(frame, 64, 12u);
    store<U16>(frame, 56, arg1);
    value9 = U64((frame + 56u));
    formatlabel((frame + 72u), value3, (value9 | 4294967296ull), 1u);
    word0 = load<U32>(frame, 72);
    word1 = load<U32>(frame, 76);
    value3 = owners760(word0, word1, (frame + 40u));
    if (S32(value3) < 0) {
        store<U32>(frame, 88, 0u);
        store<U64>(frame, 80, 0ull);
        goto done6;
    }
    value4 = load<U32>(frame, 40);
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        arg1 = newblock(value5);
        store<U32>(frame, 104, (value5 | 2147483648u));
        store<U32>(frame, 96, arg1);
        store<U32>(frame, 100, value3);
        goto done9;
    }
    store<U8>(frame, 107, value3);
    arg1 = frame + 96u;
    if (value3) {
    done9:;
        word0 = copymemory(arg1, value4, value3);
    }
    store<U8>((arg1 + value3), 0u, 0u);
    freeblock(load<U32>(frame, 40));
    store<U32>(frame, 88, load<U32>(frame, 104));
    store<U64>(frame, 80, load<U64>(frame, 96));
done6:;
    if (load<U8>(6492032u, 0)) {
        value3 = load<U32>(6492028u, 0);
        goto done11;
    }
    buffers386((frame + 56u), 64424904915ull);
    word0 = 6492028u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 4, 395475u);
        store<U32>(frame, 0, 15u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 56);
done13:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6492032u, 0, 1u);
done11:;
    store<U8>(frame, 64, 12u);
    store<U16>(frame, 56, arg2);
    formatlabel((frame + 32u), value3, (value9 | 4294967296ull), 1u);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(frame, 36);
    arg2 = owners760(word0, word1, (frame + 108u));
    if (S32(arg2) < 0) {
        store<U32>(frame, 48, 0u);
        store<U64>(frame, 40, 0ull);
        value3 = 0u;
        word0 = 0u;
        goto done16;
    }
    value3 = load<U32>(frame, 108);
    if (arg2 >= 11u) {
        value4 = (arg2 + 16u) & 4294967280u;
        arg1 = newblock(value4);
        store<U32>(frame, 104, (value4 | 2147483648u));
        store<U32>(frame, 96, arg1);
        store<U32>(frame, 100, arg2);
        goto done19;
    }
    store<U8>(frame, 107, arg2);
    arg1 = frame + 96u;
    if (arg2) {
    done19:;
        word0 = copymemory(arg1, value3, arg2);
    }
    store<U8>((arg1 + arg2), 0u, 0u);
    freeblock(load<U32>(frame, 108));
    store<U32>(frame, 48, load<U32>(frame, 104));
    store<U64>(frame, 40, load<U64>(frame, 96));
    value3 = U32(load<U8>(frame, 51));
    word0 = load<U32>(frame, 44);
done16:;
    value5 = S32(S8(value3)) < 0;
    arg1 = value5 ? word0 : (value3 & 255u);
    word1 = load<U32>(frame, 84);
    arg2 = load<S8>(frame, 91);
    value6 = S32(arg2) < 0;
    value4 = value6 ? word1 : (arg2 & 255u);
    value7 = arg1 < value4;
    value8 = value7 ? arg1 : value4;
    if (value8) {
        word0 = load<U32>(frame, 80);
        word1 = load<U32>(frame, 40);
        value5 = comparebytes((value6 ? word0 : (frame + 80u)), (value5 ? word1 : (frame + 40u)), value8);
        if (value5) goto done15;
    }
    value5 = U32(U32(arg1 > value4) ? 4294967295u : value7);
done15:;
    if (S32(S8(value3)) < 0) {
        freeblock(load<U32>(frame, 40));
    }
    if (S32(arg2) < 0) {
        freeblock(load<U32>(frame, 80));
    }
    clientmem::popframe(frame, 112);
    return (value5 >> 31);
}

// 原函式 558
void localization558(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(176);
    store<U64>(arg1, 4, 0ull);
    store<U8>(arg1, 0, 0u);
    store<U32>(arg1, 12, 0u);
    if (load<U8>(6377664u, 0)) {
        value3 = load<U32>(6377660u, 0);
        goto done2;
    }
    buffers386((frame + 112u), 73014839571ull);
    word0 = 6377660u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 52, 395539u);
        store<U32>(frame, 48, 17u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 112);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377664u, 0, 1u);
done2:;
    value4 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 96, 15u);
    store<U16>(frame, 88, value4);
    value8 = U64((frame + 88u));
    formatlabel((frame + 104u), value3, (value8 | 4294967296ull), 1u);
    store<U8>(frame, 128, 0u);
    store<U8>(frame, 120, 0u);
    store<U8>(frame, 116, 0u);
    store<U8>(frame, 112, 0u);
    value3 = load<U32>(frame, 108);
    if (value3 >= 4294967280u) goto done6;
    value6 = load<U32>(frame, 104);
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 140, (value5 | 2147483648u));
        store<U32>(frame, 136, value3);
        store<U32>(frame, 132, value4);
        goto done8;
    }
    value4 = frame + 132u;
    store<U8>(frame, 143, value3);
    if (value3) {
    done8:;
        word0 = copymemory(value4, value6, value3);
    }
    store<U8>((value3 + value4), 0u, 0u);
    store<U16>(frame, 148, 0u);
    store<U64>(frame, 152, 4737786809033278095ull);
    store<U32>(frame, 144, 16777215u);
    indirect865(arg1, (frame + 112u));
    textview{frame, 132}.release();
    if (load<U8>(6377672u, 0)) {
        value3 = load<U32>(6377668u, 0);
        goto done11;
    }
    buffers386((frame + 112u), 64424872964ull);
    word0 = 6377668u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 36, 363524u);
        store<U32>(frame, 32, 15u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 112);
done13:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377672u, 0, 1u);
done11:;
    value4 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 96, 15u);
    store<U16>(frame, 88, value4);
    formatlabel((frame + 80u), value3, (value8 | 4294967296ull), 1u);
    value3 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 128, 0u);
    store<U8>(frame, 120, 0u);
    store<U8>(frame, 116, 0u);
    store<U8>(frame, 112, 0u);
    value3 = value3 * 3u;
    store<U8>(frame, 58, U32(load<U8>((value3 + 4423010u), 0u)));
    store<U16>(frame, 56, U32(load<U16>((value3 + 4423008u), 0u)));
    value3 = load<U32>(frame, 84);
    if (value3 >= 4294967280u) goto done6;
    value6 = load<U32>(frame, 80);
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 140, (value5 | 2147483648u));
        store<U32>(frame, 136, value3);
        store<U32>(frame, 132, value4);
        goto done16;
    }
    value4 = frame + 132u;
    store<U8>(frame, 143, value3);
    if (value3) {
    done16:;
        word0 = copymemory(value4, value6, value3);
    }
    store<U8>((value3 + value4), 0u, 0u);
    store<U8>(frame, 149, 0u);
    store<U8>(frame, 146, U32(load<U8>(frame, 58)));
    store<U64>(frame, 152, 4710765211269055119ull);
    store<U16>(frame, 147, 0u);
    store<U16>(frame, 144, U32(load<U16>(frame, 56)));
    indirect865(arg1, (frame + 112u));
    textview{frame, 132}.release();
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 1098907648u);
    value6 = arg1 + 4u;
    indirect488(value6, (frame + 112u));
    value3 = load<U32>(frame, 120);
    value4 = load<U32>(frame, 112);
    if (!value4) goto done19;
    value7 = load<U64>(4429136u, 0);
    arg1 = value3;
    if (value4 & 1u) {
        arg1 = load<U8>(value3, 52);
        if (arg1 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 88u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg1 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done19;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg1, 52);
        if (value5 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = arg1 + 4u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 52, 255u);
        value5 = load<U8>(arg1, 108);
        if (value5 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = arg1 + 60u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 108, 255u);
        arg1 = arg1 + 112u;
        word0 = arg1;
    } while (word0 != value4);
done19:;
    freeblock(value3);
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 0u);
    indirect488(value6, (frame + 112u));
    value3 = load<U32>(frame, 120);
    value4 = load<U32>(frame, 112);
    if (!value4) goto done25;
    value7 = load<U64>(4429136u, 0);
    arg1 = value3;
    if (value4 & 1u) {
        arg1 = load<U8>(value3, 52);
        if (arg1 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 88u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg1 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done25;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg1, 52);
        if (value5 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = arg1 + 4u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 52, 255u);
        value5 = load<U8>(arg1, 108);
        if (value5 != 255u) {
            store<U64>(frame, 88, value7);
            word0 = frame + 56u;
            word1 = arg1 + 60u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 108, 255u);
        arg1 = arg1 + 112u;
        word0 = arg1;
    } while (word0 != value4);
done25:;
    freeblock(value3);
    if (load<U8>(6377680u, 0)) {
        arg1 = load<U32>(6377676u, 0);
        goto done31;
    }
    buffers386((frame + 112u), 85899728692ull);
    word0 = 6377676u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 20, 382772u);
        store<U32>(frame, 16, 20u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done33;
    }
    word1 = load<U32>(frame, 112);
done33:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377680u, 0, 1u);
done31:;
    arg2 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 96, 15u);
    store<U16>(frame, 88, arg2);
    formatlabel((frame + 72u), arg1, (value8 | 4294967296ull), 1u);
    store<U32>(frame, 124, 0u);
    store<U16>(frame, 67, 2u);
    store<U32>(frame, 63, 0u);
    store<U8>(frame, 62, 255u);
    store<U16>(frame, 60, 65535u);
    store<U32>(frame, 56, 1096810496u);
    store<U64>(frame, 116, 0ull);
    store<U8>(frame, 112, 0u);
    value7 = load<U64>(frame, 72);
    store<U64>(frame, 8, value7);
    store<U64>(frame, 168, value7);
    indirect528((frame + 8u), (frame + 112u), (frame + 56u));
    value4 = load<U32>(frame, 124);
    word0 = value4;
    arg1 = load<U32>(frame, 116);
    if (!arg1) goto done35;
    arg1 = value4 + (arg1 << 5);
    do {
        indirect488(value6, value4);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != arg1);
    value4 = load<U32>(frame, 124);
    word0 = value4;
    arg1 = load<U32>(frame, 116);
    if (!arg1) goto done35;
    value6 = value4 + (arg1 << 5);
    value7 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value4, 8);
        arg2 = load<U32>(value4, 0);
        if (arg2) {
            arg1 = value3;
            if (arg2 & 1u) {
                arg1 = load<U8>(value3, 52);
                if (arg1 != 255u) {
                    store<U64>(frame, 168, value7);
                    word0 = frame + 160u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 168u) + (arg1 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                arg1 = value3 + 56u;
            }
            if ((arg2 - 1u) & 536870911u) {
                arg2 = value3 + (arg2 * 56u);
                do {
                    value3 = load<U8>(arg1, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 168, value7);
                        word0 = frame + 160u;
                        word1 = arg1 + 4u;
                        word2 = load<U32>(((frame + 168u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg1, 52, 255u);
                    value3 = load<U8>(arg1, 108);
                    if (value3 != 255u) {
                        store<U64>(frame, 168, value7);
                        word0 = frame + 160u;
                        word1 = arg1 + 60u;
                        word2 = load<U32>(((frame + 168u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg1, 108, 255u);
                    arg1 = arg1 + 112u;
                    word0 = arg1;
                } while (word0 != arg2);
            }
            value3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(value3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value6);
    word0 = load<U32>(frame, 124);
done35:;
    arg1 = word0;
    store<U32>(frame, 116, 0u);
    freeblock(arg1);
    clientmem::popframe(frame, 176);
    return;
done6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 560
void localization560(U32 arg1, U32 arg2, U64 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, word0, word1, word3;
    U64 value6 = 0, value7 = 0, value8 = 0;
    frame = clientmem::pushframe(144);
    if (load<U8>(5436000u, 0)) {
        value5 = load<U32>(5435996u, 0);
        goto done2;
    }
    word0 = frame + 136u;
    if (load<U8>(6302972u, 0)) {
        word1 = load<U32>(6302968u, 0);
        goto done4;
    }
    value5 = localization399(81604770792ull);
    store<U8>(6302972u, 0, 1u);
    store<U32>(6302968u, 0, value5);
    word1 = value5;
done4:;
    formatlabel(word0, word1, 0ull, 1u);
    word1 = load<U32>(frame, 136);
    recordwriters2463((frame + 64u), word1, load<U32>(frame, 140));
    store<U8>(5436000u, 0, 1u);
    word1 = load<U32>(frame, 64);
    word3 = load<U8>(frame, 68);
    value5 = word3 ? word1 : 1000u;
    store<U32>(5435996u, 0, value5);
done2:;
    if (!load<U8>(5436008u, 0)) {
        store<U8>(5436008u, 0, 1u);
        store<U32>(5436004u, 0, udiv(value5, 10u));
    }
    value7 = U64(value5);
    if (arg3 >= value7) {
        value5 = 0u;
        value6 = udiv(arg3, value7);
        if ((value6 * value7) != arg3) goto done11;
        value3 = 1u;
        if (value6 < value7) goto done9;
        value5 = 1u;
        arg3 = value6;
        value6 = udiv(arg3, value7);
        if ((value6 * value7) != arg3) goto done11;
        value3 = 2u;
        if (value6 < value7) goto done9;
        value5 = 2u;
        arg3 = value6;
        value6 = udiv(arg3, value7);
        if ((value6 * value7) != arg3) goto done11;
        value3 = 3u;
        if (value6 < value7) goto done9;
        value5 = 3u;
        value3 = 4u;
        arg3 = value6;
        value6 = udiv(arg3, value7);
        if ((value6 * value7) == arg3) goto done9;
    done11:;
        value8 = load<U32>(5436004u, 0);
        value6 = udiv(arg3, value8);
        if (arg3 == (value6 * value8)) goto done8;
        value3 = value5;
    }
    value6 = arg3;
done9:;
    store<U64>(frame, 0, value6);
    word0 = recordwriters440((frame + 64u), 64u, 399209u, frame);
    goto done7;
done8:;
    store<U64>(frame, 16, udiv(arg3, value7));
    store<U32>(frame, 24, (U32(urem(value6, 10ull)) | 48u));
    word0 = recordwriters440((frame + 64u), 64u, 401639u, (frame + 16u));
    value3 = value5 + 1u;
done7:;
    switch ((value3 - 1u)) {
        case 0: goto done16;
        case 1: goto done15;
        case 2: goto done14;
        case 3: goto done13;
        default: goto done17;
    }
done17:;
    if (load<U8>(6302980u, 0)) {
        value3 = load<U32>(6302976u, 0);
        goto done18;
    }
    value3 = localization399(73014867065ull);
    store<U8>(6302980u, 0, 1u);
    store<U32>(6302976u, 0, value3);
done18:;
    goto done12;
done16:;
    if (load<U8>(6302988u, 0)) {
        value3 = load<U32>(6302984u, 0);
        goto done20;
    }
    value3 = localization399(73014866487ull);
    store<U8>(6302988u, 0, 1u);
    store<U32>(6302984u, 0, value3);
done20:;
    goto done12;
done15:;
    if (load<U8>(6302996u, 0)) {
        value3 = load<U32>(6302992u, 0);
        goto done22;
    }
    value3 = localization399(73014865552ull);
    store<U8>(6302996u, 0, 1u);
    store<U32>(6302992u, 0, value3);
done22:;
    goto done12;
done14:;
    if (load<U8>(6303004u, 0)) {
        value3 = load<U32>(6303000u, 0);
        goto done24;
    }
    value3 = localization399(73014865166ull);
    store<U8>(6303004u, 0, 1u);
    store<U32>(6303000u, 0, value3);
done24:;
    goto done12;
done13:;
    if (load<U8>(6303012u, 0)) {
        value3 = load<U32>(6303008u, 0);
        goto done26;
    }
    value3 = localization399(73014864663ull);
    store<U8>(6303012u, 0, 1u);
    store<U32>(6303008u, 0, value3);
done26:;
done12:;
    value5 = frame + 64u;
    store<U32>(frame, 40, value5);
    value5 = textlength(value5);
    store<U8>(frame, 48, 11u);
    store<U32>(frame, 44, value5);
    formatlabel((frame + 56u), value3, ((U64((frame + 40u))) | 4294967296ull), 1u);
    word0 = arg1;
    word1 = load<U32>(frame, 56);
    --arg2;
    arg1 = load<U32>(frame, 60);
    arg1 = U32(arg1 > arg2) ? arg2 : arg1;
    store<U8>((copymemory(word0, word1, arg1) + arg1), 0u, 0u);
    clientmem::popframe(frame, 144);
}

// 原函式 567
void localization567(U32 arg1, F64 arg2, U64 arg3) {
    U32 frame = 0, value4 = 0;
    U64 value5 = 0, wide0;
    frame = clientmem::pushframe(32);
    arg2 = __builtin_ceil(arg2);
    arg2 = U32(arg2 > 0.0) ? arg2 : 0.0;
    if (U32(arg2 < 1.8446744073709552e+19) & U32(arg2 >= 0.0)) {
        wide0 = __builtin_wasm_trunc_u_i64_f64(arg2);
        goto done3;
    }
    wide0 = 0ull;
done3:;
    value5 = wide0;
    if (wide0 >= 86400ull) {
        if (load<U8>(6303020u, 0)) {
            value4 = load<U32>(6303016u, 0);
            goto done6;
        }
        value4 = localization399(51539979759ull);
        store<U8>(6303020u, 0, 1u);
        store<U32>(6303016u, 0, value4);
    done6:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 8u);
        store<U64>(frame, 0, udiv(value5, 86400ull));
        goto done2;
    }
    if (value5 >= 3600ull) {
        if (load<U8>(6303028u, 0)) {
            value4 = load<U32>(6303024u, 0);
            goto done9;
        }
        value4 = localization399(55834947950ull);
        store<U8>(6303028u, 0, 1u);
        store<U32>(6303024u, 0, value4);
    done9:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 8u);
        store<U64>(frame, 0, U64(udiv(U32(value5), 3600u)));
        goto done2;
    }
    if (value5 >= 60ull) {
        if (load<U8>(6303036u, 0)) {
            value4 = load<U32>(6303032u, 0);
            goto done12;
        }
        value4 = localization399(64424884804ull);
        store<U8>(6303036u, 0, 1u);
        store<U32>(6303032u, 0, value4);
    done12:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 8u);
        store<U64>(frame, 0, (U64((udiv((U32(value5) & 65535u), 60u)))));
        goto done2;
    }
    if (!U32(!value5)) {
        if (load<U8>(6303044u, 0)) {
            value4 = load<U32>(6303040u, 0);
            goto done15;
        }
        value4 = localization399(64424885429ull);
        store<U8>(6303044u, 0, 1u);
        store<U32>(6303040u, 0, value4);
    done15:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 8u);
        store<U64>(frame, 0, value5);
        goto done2;
    }
    if (load<U8>(6303052u, 0)) {
        value4 = load<U32>(6303048u, 0);
        goto done17;
    }
    value4 = localization399(47245005670ull);
    store<U8>(6303052u, 0, 1u);
    store<U32>(6303048u, 0, value4);
done17:;
    store<U8>(frame, 24, 11u);
    store<U64>(frame, 16, arg3);
    store<U8>(frame, 8, 3u);
    store<U32>(frame, 0, 0u);
done2:;
    formatlabel(arg1, value4, (U64(frame) | 8589934592ull), 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 577
void localization577(U32 arg1, F64 arg2, U64 arg3) {
    U32 frame = 0, value4 = 0;
    F64 value5 = 0;
    frame = clientmem::pushframe(32);
    value5 = arg2 / 86400.0;
    if (value5 >= 1.0) {
        if (load<U8>(6303060u, 0)) {
            value4 = load<U32>(6303056u, 0);
            goto done4;
        }
        value4 = localization399(81604750811ull);
        store<U8>(6303060u, 0, 1u);
        store<U32>(6303056u, 0, value4);
    done4:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 10u);
        store<F64>(frame, 0, value5);
        goto done2;
    }
    value5 = arg2 / 3600.0;
    if (value5 >= 1.0) {
        if (load<U8>(6303068u, 0)) {
            value4 = load<U32>(6303064u, 0);
            goto done7;
        }
        value4 = localization399(85899719001ull);
        store<U8>(6303068u, 0, 1u);
        store<U32>(6303064u, 0, value4);
    done7:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 10u);
        store<F64>(frame, 0, value5);
        goto done2;
    }
    value5 = arg2 / 60.0;
    if (value5 >= 1.0) {
        if (load<U8>(6303076u, 0)) {
            value4 = load<U32>(6303072u, 0);
            goto done10;
        }
        value4 = localization399(94489655853ull);
        store<U8>(6303076u, 0, 1u);
        store<U32>(6303072u, 0, value4);
    done10:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 10u);
        store<F64>(frame, 0, value5);
        goto done2;
    }
    if (arg2 > 0.0) {
        if (load<U8>(6303084u, 0)) {
            value4 = load<U32>(6303080u, 0);
            goto done13;
        }
        value4 = localization399(94489656478ull);
        store<U8>(6303084u, 0, 1u);
        store<U32>(6303080u, 0, value4);
    done13:;
        store<U8>(frame, 24, 11u);
        store<U64>(frame, 16, arg3);
        store<U8>(frame, 8, 10u);
        store<F64>(frame, 0, arg2);
        goto done2;
    }
    if (load<U8>(6303092u, 0)) {
        value4 = load<U32>(6303088u, 0);
        goto done15;
    }
    value4 = localization399(77309776723ull);
    store<U8>(6303092u, 0, 1u);
    store<U32>(6303088u, 0, value4);
done15:;
    store<U8>(frame, 24, 11u);
    store<U64>(frame, 16, arg3);
    store<U8>(frame, 8, 3u);
    store<U32>(frame, 0, 0u);
done2:;
    formatlabel(arg1, value4, (U64(frame) | 8589934592ull), 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 598
void localization598(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    F32 value7 = 0;
    U64 value8 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(160);
    localization1092(arg1, arg2);
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 1096810496u);
    indirect488((arg1 + 4u), (frame + 112u));
    value4 = load<U32>(frame, 120);
    value5 = load<U32>(frame, 112);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    arg3 = value4;
    if (value5 & 1u) {
        arg3 = load<U8>(value4, 52);
        if (arg3 != 255u) {
            store<U64>(frame, 152, value8);
            word0 = frame + 144u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 152u) + (arg3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        arg3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(arg3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 152, value8);
            word0 = frame + 144u;
            word1 = arg3 + 4u;
            word2 = load<U32>(((frame + 152u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 52, 255u);
        value6 = load<U8>(arg3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 152, value8);
            word0 = frame + 144u;
            word1 = arg3 + 60u;
            word2 = load<U32>(((frame + 152u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 108, 255u);
        arg3 = arg3 + 112u;
        word0 = arg3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (load<U8>(6363912u, 0)) {
        arg3 = load<U32>(6363908u, 0);
        goto done8;
    }
    buffers386((frame + 112u), 85899734232ull);
    word0 = 6363908u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 68, 388312u);
        store<U32>(frame, 64, 20u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 112);
done10:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363912u, 0, 1u);
done8:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 120, 9u);
    store<F32>(frame, 112, value7);
    store<U32>(frame, 104, (frame + 112u));
    store<U32>(frame, 108, 1u);
    store<U64>(frame, 56, load<U64>(frame, 104));
    localization490(arg1, arg3, (frame + 56u));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    if (reinterpret_cast<U32(*)(U32)>(word1)(arg2) == 1u) {
        if (load<U8>(6363920u, 0)) {
            arg3 = load<U32>(6363916u, 0);
            goto done14;
        }
        buffers386((frame + 112u), 128849411161ull);
        word0 = 6363916u;
        if (!load<U8>(frame, 116)) {
            store<U32>(frame, 36, 392281u);
            store<U32>(frame, 32, 30u);
            recordwriters381(376503u, (frame + 32u));
            word1 = 0u;
            goto done16;
        }
        word1 = load<U32>(frame, 112);
    done16:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6363920u, 0, 1u);
    done14:;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 16);
        value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
        value4 = U32(load<U8>(arg2, 5));
        value5 = U32(load<U8>(arg2, 6));
        store<U32>(frame, 100, 1u);
        store<U8>(frame, 120, 9u);
        store<U32>(frame, 96, (frame + 112u));
        store<U64>(frame, 24, load<U64>(frame, 96));
        store<F32>(frame, 112, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * F64(value7)))));
        localization490(arg1, arg3, (frame + 24u));
        goto done12;
    }
    if (load<U8>(6363928u, 0)) {
        arg3 = load<U32>(6363924u, 0);
        goto done18;
    }
    buffers386((frame + 112u), 85899743550ull);
    word0 = 6363924u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 52, 397630u);
        store<U32>(frame, 48, 20u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done20;
    }
    word1 = load<U32>(frame, 112);
done20:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363928u, 0, 1u);
done18:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U32>(frame, 92, 1u);
    store<U8>(frame, 120, 9u);
    store<U32>(frame, 88, (frame + 112u));
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<F32>(frame, 112, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * F64(value7)))));
    localization490(arg1, arg3, (frame + 40u));
done12:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 24);
    decimal0 = F64(reinterpret_cast<F32(*)(U32)>(word1)(arg2));
    arg3 = load<U8>(arg2, 5);
    value4 = arg3 << 3;
    arg2 = load<U8>(arg2, 6);
    decimal0 = decimal0 * (load<F64>((arg2 ? (value4 + 4422848u) : (value4 + 4422688u)), 0u));
    arg3 = U32(U32(arg3 < 6u) ? arg3 : 6u) << 3;
    decimal0 = decimal0 + ((load<F64>((arg2 ? (arg3 + 4422848u) : (arg3 + 4422688u)), 0u)) * 0.8);
    value7 = F32(values379(decimal0));
    if (value7 > 0.0f) {
        if (load<U8>(6363936u, 0)) {
            arg3 = load<U32>(6363932u, 0);
            goto done23;
        }
        buffers386((frame + 112u), 81604757052ull);
        word0 = 6363932u;
        if (!load<U8>(frame, 116)) {
            store<U32>(frame, 20, 378428u);
            store<U32>(frame, 16, 19u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done25;
        }
        word1 = load<U32>(frame, 112);
    done25:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6363936u, 0, 1u);
    done23:;
        store<U32>(frame, 84, 1u);
        store<U8>(frame, 120, 9u);
        store<F32>(frame, 112, value7);
        store<U32>(frame, 80, (frame + 112u));
        store<U64>(frame, 8, load<U64>(frame, 80));
        localization490(arg1, arg3, (frame + 8u));
    }
    clientmem::popframe(frame, 160);
}

// 原函式 637
void localization637(U32 arg1, U32 arg2, F64 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, scratch7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2, word3;
    U64 value13 = 0, value14 = 0, wide1, wide2, wide3;
    F64 value15 = 0, value16 = 0;
    frame = clientmem::pushframe(208);
repeat3:;
    switch (arg2) {
        case 0: goto done2;
        case 1: goto done5;
        default: goto done4;
    }
done5:;
    store<U8>(arg1, 0, 0u);
    goto done2;
done4:;
    if (arg3 < 0.0) {
        store<U8>(arg1, 0, 45u);
        --arg2;
        ++arg1;
        arg3 = -arg3;
        goto repeat3;
    }
    if (!load<U8>(5435960u, 0)) {
        word0 = frame + 200u;
        if (load<U8>(6302908u, 0)) {
            word1 = load<U32>(6302904u, 0);
            goto done8;
        }
        value4 = localization399(81604770792ull);
        store<U8>(6302908u, 0, 1u);
        store<U32>(6302904u, 0, value4);
        word1 = value4;
    done8:;
        formatlabel(word0, word1, 0ull, 1u);
        value4 = load<U32>(frame, 200);
        value5 = load<U32>(frame, 204);
        scratch7 = clientmem::pushframe(176);
        value10 = value4 + value5;
        word0 = frame;
        if (!value5) goto done14;
        value5 = value4;
        do {
            value8 = load<U8>(value5, 0);
            word1 = value8;
            if (!(word1 == 48u)) goto branch16;
            ++value5;
            word1 = value5;
        } while (word1 != value10);
        goto done14;
    branch16:;
        if (value5 == value10) goto done14;
        if (!(((value8 - 48u) & 255u) < 10u)) {
            value10 = value5;
        done14:;
            if (value4 == value10) goto done11;
            goto done12;
        }
        value4 = 20u;
        do {
            value8 = load<U8>(value5, 0);
            word1 = value8;
            if (((word1 - 48u) & 255u) >= 10u) {
                value13 = load<U64>(((scratch7 + 16u) + (value4 << 3)), 0u);
                goto done18;
            }
            --value4;
            value13 = ((U64(value8) & 255ull) + 4294967248ull) & 4294967295ull;
            store<U64>(((scratch7 + 16u) + (value4 << 3)), 0u, value13);
            ++value5;
            word1 = value5;
            if (word1 == value10) goto done18;
        } while (value4);
    done18:;
        if (S32(value4) > 17) goto done20;
        value11 = (2u - value4) & 3u;
        if (!value11) {
            value9 = value4;
            word1 = 4610184u;
            goto done21;
        }
        value12 = (value11 << 3) + 8u;
        value6 = 4610184u;
        value8 = value4;
        do {
            wide1 = load<U64>(value6, 0);
            ++value8;
            value13 = (wide1 * (load<U64>(((scratch7 + 16u) + (value8 << 3)), 0u))) + value13;
            value6 = value6 + 8u;
            ++value9;
            word1 = value9;
        } while (word1 != value11);
        value9 = value4 + value11;
        word1 = value12 + 4610176u;
    done21:;
        value6 = word1;
        if ((value4 - 15u) < 3u) goto done20;
        do {
            wide1 = load<U64>(value6, 16);
            value11 = scratch7 + 16u;
            value8 = value11 + (value9 << 3);
            wide1 = wide1 * load<U64>(value8, 24);
            wide2 = load<U64>(value6, 0);
            wide2 = (wide2 * load<U64>(value8, 8)) + value13;
            wide3 = load<U64>(value6, 8);
            wide1 = wide1 + (wide2 + (wide3 * load<U64>(value8, 16)));
            wide2 = load<U64>(value6, 24);
            value9 = value9 + 4u;
            value13 = wide1 + (wide2 * (load<U64>(((value9 << 3) + value11), 0u)));
            value6 = value6 + 32u;
        } while (value9 != 18u);
    done20:;
        wide2 = load<U64>(scratch7, 168);
        recordwriters587(scratch7, wide2, 0ull, (load<U64>((((0u - value4) << 3) + 4610328u), 0u)), 0ull);
        value14 = load<U64>(scratch7, 0);
        value4 = value5 - U32(load<U64>(scratch7, 8) != 0ull);
        word2 = value4;
        if (value10 != word2) {
            if (((U32(load<U8>(value4, 0)) - 48u) & 255u) < 10u) goto done11;
            if (value14 <= (value13 ^ 18446744073709551615ull)) goto done25;
            goto done11;
        }
        if (value14 > (value13 ^ 18446744073709551615ull)) goto done11;
    done25:;
        value13 = value13 + value14;
    done12:;
        store<U64>(frame, 128, value13);
        word1 = 1u;
        goto done10;
    done11:;
        store<U8>(frame, 128, 0u);
        word1 = 0u;
    done10:;
        store<U8>(word0, 136, word1);
        clientmem::popframe(scratch7, 176);
        store<U8>(5435960u, 0, 1u);
        wide1 = load<U64>(frame, 128);
        word3 = load<U8>(frame, 136);
        store<U64>(5435952u, 0, (word3 ? wide1 : 1000ull));
    }
    value13 = load<U64>(5435952u, 0);
    if (!load<U8>(5435976u, 0)) {
        store<U8>(5435976u, 0, 1u);
        store<U64>(5435968u, 0, (value13 * value13));
    }
    if (!load<U8>(5435992u, 0)) {
        store<U8>(5435992u, 0, 1u);
        store<U64>(5435984u, 0, ((value13 * value13) * value13));
    }
    value15 = F64(value13);
    if (value15 > arg3) {
        store<F64>(frame, 0, arg3);
        word0 = recordwriters440((frame + 128u), 64u, 393302u, frame);
        if (load<U8>(6302916u, 0)) {
            value4 = load<U32>(6302912u, 0);
            goto done31;
        }
        value4 = localization399(73014867065ull);
        store<U8>(6302916u, 0, 1u);
        store<U32>(6302912u, 0, value4);
    done31:;
        value5 = frame + 128u;
        store<U32>(frame, 104, value5);
        goto done29;
    }
    value13 = load<U64>(5435968u, 0);
    value16 = values453(arg3, value15);
    if (!U32(arg3 < F64(U32(udiv(value13, 10ull))))) goto done33;
    if (value16 == 0.0) goto done33;
    store<F64>(frame, 16, (arg3 / value15));
    word0 = recordwriters440((frame + 128u), 64u, 393295u, (frame + 16u));
    if (load<U8>(6302924u, 0)) {
        value4 = load<U32>(6302920u, 0);
        goto done34;
    }
    value4 = localization399(73014866487ull);
    store<U8>(6302924u, 0, 1u);
    store<U32>(6302920u, 0, value4);
done34:;
    value5 = frame + 128u;
    store<U32>(frame, 104, value5);
    goto done29;
done33:;
    value16 = F64(value13);
    if (value16 > arg3) {
        store<F64>(frame, 32, (arg3 / value15));
        word0 = recordwriters440((frame + 128u), 64u, 393302u, (frame + 32u));
        if (load<U8>(6302932u, 0)) {
            value4 = load<U32>(6302928u, 0);
            goto done37;
        }
        value4 = localization399(73014866487ull);
        store<U8>(6302932u, 0, 1u);
        store<U32>(6302928u, 0, value4);
    done37:;
        value5 = frame + 128u;
        store<U32>(frame, 104, value5);
        goto done29;
    }
    value15 = values453(arg3, value16);
    if (!U32(arg3 < (F64((value13 * 10ull))))) goto done39;
    if (value15 == 0.0) goto done39;
    store<F64>(frame, 48, (arg3 / value16));
    word0 = recordwriters440((frame + 128u), 64u, 393295u, (frame + 48u));
    if (load<U8>(6302940u, 0)) {
        value4 = load<U32>(6302936u, 0);
        goto done40;
    }
    value4 = localization399(73014865552ull);
    store<U8>(6302940u, 0, 1u);
    store<U32>(6302936u, 0, value4);
done40:;
    value5 = frame + 128u;
    store<U32>(frame, 104, value5);
    goto done29;
done39:;
    value13 = load<U64>(5435984u, 0);
    value15 = F64(value13);
    if (value15 > arg3) {
        store<F64>(frame, 64, (arg3 / value16));
        value5 = frame + 128u;
        word0 = recordwriters440(value5, 64u, 393302u, (frame + 64u));
        if (load<U8>(6302948u, 0)) {
            word0 = load<U32>(6302944u, 0);
            goto done43;
        }
        value4 = localization399(73014865552ull);
        store<U8>(6302948u, 0, 1u);
        store<U32>(6302944u, 0, value4);
        word0 = value4;
    done43:;
        value4 = word0;
        store<U32>(frame, 104, value5);
        goto done29;
    }
    value16 = arg3 / value15;
    value15 = values453(arg3, value15);
    if (!U32(arg3 < (F64((value13 * 10ull))))) goto done45;
    if (value15 == 0.0) goto done45;
    store<F64>(frame, 80, value16);
    value5 = frame + 128u;
    word0 = recordwriters440(value5, 64u, 393295u, (frame + 80u));
    if (load<U8>(6302956u, 0)) {
        word0 = load<U32>(6302952u, 0);
        goto done46;
    }
    value4 = localization399(73014865166ull);
    store<U8>(6302956u, 0, 1u);
    store<U32>(6302952u, 0, value4);
    word0 = value4;
done46:;
    value4 = word0;
    store<U32>(frame, 104, value5);
    goto done29;
done45:;
    store<F64>(frame, 96, value16);
    value5 = frame + 128u;
    word0 = recordwriters440(value5, 64u, 393302u, (frame + 96u));
    if (load<U8>(6302964u, 0)) {
        word0 = load<U32>(6302960u, 0);
        goto done48;
    }
    value4 = localization399(73014865166ull);
    store<U8>(6302964u, 0, 1u);
    store<U32>(6302960u, 0, value4);
    word0 = value4;
done48:;
    value4 = word0;
    store<U32>(frame, 104, value5);
done29:;
    value5 = textlength(value5);
    store<U8>(frame, 112, 11u);
    store<U32>(frame, 108, value5);
    formatlabel((frame + 120u), value4, ((U64((frame + 104u))) | 4294967296ull), 1u);
    word0 = arg1;
    word1 = load<U32>(frame, 120);
    arg1 = arg2 - 1u;
    arg2 = load<U32>(frame, 124);
    arg1 = U32(arg1 < arg2) ? arg1 : arg2;
    store<U8>((copymemory(word0, word1, arg1) + arg1), 0u, 0u);
done2:;
    clientmem::popframe(frame, 208);
}

// 原函式 643
U32 localization643(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2;
    U64 value8 = 0, value9 = 0;
    frame = clientmem::pushframe(144);
    store<U32>(arg1, 8, 443412u);
    store<U32>(arg1, 0, 4558328u);
    owners424((arg1 + 12u));
    store<U32>(arg1, 447, 0u);
    store<U32>(arg1, 444, 0u);
    store<U32>(arg1, 632, 0u);
    store<U32>(arg1, 584, 0u);
    store<U64>(arg1, 576, 0ull);
    store<U32>(arg1, 528, 0u);
    store<U64>(arg1, 520, 0ull);
    store<U32>(arg1, 472, 0u);
    store<U64>(arg1, 464, 0ull);
    store<U32>(arg1, 456, 4294967295u);
    store<U8>(arg1, 453, 0u);
    store<U16>(arg1, 451, 257u);
    store<U32>(arg1, 640, 443412u);
    store<U16>(arg1, 636, 256u);
    store<U32>(arg1, 8, 4428252u);
    owners424((arg1 + 644u));
    store<U32>((arg1 + 1079u), 0u, 0u);
    store<U32>((arg1 + 1076u), 0u, 0u);
    store<U32>((arg1 + 1264u), 0u, 0u);
    store<U32>((arg1 + 1216u), 0u, 0u);
    store<U64>((arg1 + 1208u), 0u, 0ull);
    store<U32>((arg1 + 1160u), 0u, 0u);
    store<U64>((arg1 + 1152u), 0u, 0ull);
    store<U32>((arg1 + 1104u), 0u, 0u);
    store<U64>((arg1 + 1096u), 0u, 0ull);
    store<U32>((arg1 + 1088u), 0u, 4294967295u);
    store<U8>((arg1 + 1085u), 0u, 0u);
    store<U16>((arg1 + 1083u), 0u, 257u);
    store<U32>(arg1, 1272, 0u);
    store<U16>((arg1 + 1268u), 0u, 256u);
    store<U32>(arg1, 640, 4428252u);
    store<U32>(arg1, 0, 4558244u);
    store<U32>(arg1, 1276, arg2);
    store<U32>(arg1, 1280, 0u);
    store<U8>(arg1, 1284, 0u);
    store<U64>((arg1 + 1295u), 0u, 0ull);
    value5 = arg1 + 1288u;
    store<U64>(value5, 0, 0ull);
    if (U32(load<U8>(6561892u, 0)) & 1u) {
        value3 = load<U32>(6561888u, 0);
        goto done2;
    }
    buffers386((frame + 80u), 85899741520ull);
    word0 = 6561888u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 395600u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 80);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6561892u, 0, 1u);
done2:;
    value9 = load<U64>(((arg2 << 3) + 4551088u), 0u);
    formatlabel((frame + 72u), value3, value9, 1u);
    store<U8>(frame, 96, 0u);
    store<U8>(frame, 88, 0u);
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 80, 0u);
    arg2 = load<U32>(frame, 76);
    if (!(arg2 < 4294967280u)) goto branch6;
    value4 = arg1 + 1284u;
    value6 = load<U32>(frame, 72);
    if (arg2 >= 11u) {
        value7 = (arg2 + 16u) & 4294967280u;
        value3 = newblock(value7);
        store<U32>(frame, 108, (value7 | 2147483648u));
        store<U32>(frame, 104, arg2);
        store<U32>(frame, 100, value3);
        goto done8;
    }
    value3 = frame + 100u;
    store<U8>(frame, 111, arg2);
    if (arg2) {
    done8:;
        word0 = copymemory(value3, value6, arg2);
    }
    store<U8>((arg2 + value3), 0u, 0u);
    store<U16>(frame, 116, 0u);
    store<U64>(frame, 120, 4737786809033278095ull);
    store<U32>(frame, 112, 16777215u);
    indirect865(value4, (frame + 80u));
    textview{frame, 100}.release();
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1098907648u);
    indirect488(value5, (frame + 80u));
    value3 = load<U32>(frame, 88);
    value4 = load<U32>(frame, 80);
    if (!value4) goto done11;
    value8 = load<U64>(4429136u, 0);
    arg2 = value3;
    if (value4 & 1u) {
        arg2 = load<U8>(value3, 52);
        if (arg2 != 255u) {
            store<U64>(frame, 48, value8);
            word0 = frame + 136u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 48u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done11;
    value4 = value3 + (value4 * 56u);
    do {
        value6 = load<U8>(arg2, 52);
        if (value6 != 255u) {
            store<U64>(frame, 48, value8);
            word0 = frame + 136u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 48u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 52, 255u);
        value6 = load<U8>(arg2, 108);
        if (value6 != 255u) {
            store<U64>(frame, 48, value8);
            word0 = frame + 136u;
            word1 = arg2 + 60u;
            word2 = load<U32>(((frame + 48u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 108, 255u);
        arg2 = arg2 + 112u;
        word0 = arg2;
    } while (word0 != value4);
done11:;
    freeblock(value3);
    if (U32(load<U8>(6561900u, 0)) & 1u) {
        arg2 = load<U32>(6561896u, 0);
        goto done17;
    }
    buffers386((frame + 80u), 137439336161ull);
    word0 = 6561896u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 20, 382689u);
        store<U32>(frame, 16, 32u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done19;
    }
    word1 = load<U32>(frame, 80);
done19:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6561900u, 0, 1u);
done17:;
    formatlabel((frame + 64u), arg2, value9, 1u);
    store<U32>(frame, 92, 0u);
    store<U16>(frame, 59, 2u);
    store<U32>(frame, 55, 0u);
    store<U8>(frame, 54, 255u);
    store<U16>(frame, 52, 65535u);
    store<U32>(frame, 48, 1098907648u);
    store<U64>(frame, 84, 0ull);
    store<U8>(frame, 80, 0u);
    value8 = load<U64>(frame, 64);
    store<U64>(frame, 8, value8);
    store<U64>(frame, 136, value8);
    indirect528((frame + 8u), (frame + 80u), (frame + 48u));
    value4 = load<U32>(frame, 92);
    word0 = value4;
    arg2 = load<U32>(frame, 84);
    if (!arg2) goto done21;
    arg2 = value4 + (arg2 << 5);
    do {
        indirect488(value5, value4);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != arg2);
    value4 = load<U32>(frame, 92);
    word0 = value4;
    arg2 = load<U32>(frame, 84);
    if (!arg2) goto done21;
    value6 = value4 + (arg2 << 5);
    value8 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value4, 8);
        value5 = load<U32>(value4, 0);
        if (value5) {
            arg2 = value3;
            if (value5 & 1u) {
                arg2 = load<U8>(value3, 52);
                if (arg2 != 255u) {
                    store<U64>(frame, 136, value8);
                    word0 = frame + 128u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 136u) + (arg2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                arg2 = value3 + 56u;
            }
            if ((value5 - 1u) & 536870911u) {
                value3 = value3 + (value5 * 56u);
                do {
                    value5 = load<U8>(arg2, 52);
                    if (value5 != 255u) {
                        store<U64>(frame, 136, value8);
                        word0 = frame + 128u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 136u) + (value5 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    value5 = load<U8>(arg2, 108);
                    if (value5 != 255u) {
                        store<U64>(frame, 136, value8);
                        word0 = frame + 128u;
                        word1 = arg2 + 60u;
                        word2 = load<U32>(((frame + 136u) + (value5 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 108, 255u);
                    arg2 = arg2 + 112u;
                    word0 = arg2;
                } while (word0 != value3);
            }
            value3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(value3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value6);
    word0 = load<U32>(frame, 92);
done21:;
    arg2 = word0;
    store<U32>(frame, 84, 0u);
    freeblock(arg2);
    clientmem::popframe(frame, 144);
    return arg1;
branch6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 702
F32 localization702() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 real0, real1;
    U64 value24 = 0;
    frame = clientmem::pushframe(192);
    store<U8>(frame, 152, 0u);
    store<U16>(frame, 172, 0u);
    store<U8>(frame, 167, 0u);
    store<U8>(frame, 144, 0u);
    store<U8>(frame, 140, 0u);
    store<U8>(frame, 136, 0u);
    store<U64>(frame, 176, 4724276010151166607ull);
    store<U32>(frame, 168, 16777215u);
    store<U8>(frame, 156, 0u);
    if (load<U8>(6245152u, 0)) {
        value1 = load<U32>(6245148u, 0);
        goto done2;
    }
    buffers386((frame + 184u), 64424909815ull);
    word0 = 6245148u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 84, 400375u);
        store<U32>(frame, 80, 15u);
        recordwriters381(376503u, (frame + 80u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 184);
done4:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245152u, 0, 1u);
done2:;
    value3 = frame + 156u;
    formatlabel((frame + 128u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 128);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done6;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done6;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done6:;
    value7 = paths389((frame + 136u));
    value6 = load<F32>(frame, 176);
    value8 = load<F32>(frame, 180);
    if (load<U8>(6245160u, 0)) {
        value1 = load<U32>(6245156u, 0);
        goto done10;
    }
    buffers386((frame + 184u), 85899715829ull);
    word0 = 6245156u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 68, 369909u);
        store<U32>(frame, 64, 20u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 184);
done12:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245160u, 0, 1u);
done10:;
    formatlabel((frame + 120u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 120);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done14;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done14;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done14:;
    value9 = paths389((frame + 136u));
    value10 = load<F32>(frame, 176);
    value11 = load<F32>(frame, 180);
    if (load<U8>(6245168u, 0)) {
        value1 = load<U32>(6245164u, 0);
        goto done18;
    }
    buffers386((frame + 184u), 94489679155ull);
    word0 = 6245164u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 52, 398643u);
        store<U32>(frame, 48, 22u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done20;
    }
    word1 = load<U32>(frame, 184);
done20:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245168u, 0, 1u);
done18:;
    formatlabel((frame + 112u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 112);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done22;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done22;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done22:;
    value12 = paths389((frame + 136u));
    value13 = load<F32>(frame, 176);
    value14 = load<F32>(frame, 180);
    if (load<U8>(6245176u, 0)) {
        value1 = load<U32>(6245172u, 0);
        goto done26;
    }
    buffers386((frame + 184u), 85899742324ull);
    word0 = 6245172u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 36, 396404u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done28;
    }
    word1 = load<U32>(frame, 184);
done28:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245176u, 0, 1u);
done26:;
    formatlabel((frame + 104u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 104);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done30;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done30;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done30:;
    value15 = paths389((frame + 136u));
    value16 = load<F32>(frame, 176);
    value17 = load<F32>(frame, 180);
    if (load<U8>(6245184u, 0)) {
        value1 = load<U32>(6245180u, 0);
        goto done34;
    }
    buffers386((frame + 184u), 94489644764ull);
    word0 = 6245180u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 20, 364252u);
        store<U32>(frame, 16, 22u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done36;
    }
    word1 = load<U32>(frame, 184);
done36:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245184u, 0, 1u);
done34:;
    formatlabel((frame + 96u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 96);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done38;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done38;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done38:;
    value18 = paths389((frame + 136u));
    value19 = load<F32>(frame, 176);
    value20 = load<F32>(frame, 180);
    if (load<U8>(6245192u, 0)) {
        value1 = load<U32>(6245188u, 0);
        goto done42;
    }
    buffers386((frame + 184u), 85899710195ull);
    word0 = 6245188u;
    if (!load<U8>(frame, 188)) {
        store<U32>(frame, 4, 364275u);
        store<U32>(frame, 0, 20u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done44;
    }
    word1 = load<U32>(frame, 184);
done44:;
    value1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6245192u, 0, 1u);
done42:;
    formatlabel((frame + 88u), value1, 0ull, 1u);
    value24 = load<U64>(frame, 88);
    value1 = U32(value24);
    value2 = textview{frame, 156}.size(value4);
    word0 = value2;
    value5 = U32((value24 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done46;
        word0 = load<U32>(frame, 156);
        if (!(comparebytes((value4 ? word0 : value3), value1, value2))) goto done46;
    }
    if (load<U8>(frame, 140)) {
        store<U8>(frame, 140, 0u);
    }
    if (load<U8>(frame, 152)) {
        store<U8>(frame, 152, 0u);
    }
    assigntextbytes(value3, value1, value5);
done46:;
    value21 = paths389((frame + 136u));
    value22 = load<F32>(frame, 176);
    value23 = load<F32>(frame, 180);
    textview{frame, 156}.release();
    real0 = value7;
    value7 = value8 * value6;
    value7 = value7 + value7;
    real1 = value7;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done51;
    }
    word1 = 2147483648u;
done51:;
    value7 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value7 > 150.0f) ? value7 : 150.0f;
    real0 = value9;
    value6 = value11 * value10;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done53;
    }
    word1 = 2147483648u;
done53:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value6 > value7) ? value6 : value7;
    real0 = value12;
    value6 = value14 * value13;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done55;
    }
    word1 = 2147483648u;
done55:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value6 > value7) ? value6 : value7;
    real0 = value15;
    value6 = value17 * value16;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done57;
    }
    word1 = 2147483648u;
done57:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value6 > value7) ? value6 : value7;
    real0 = value18;
    value6 = value20 * value19;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done59;
    }
    word1 = 2147483648u;
done59:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value6 > value7) ? value6 : value7;
    value6 = value23 * value22;
    value6 = value6 + value6;
    real0 = value6;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done61;
    }
    word0 = 2147483648u;
done61:;
    value1 = word0;
    clientmem::popframe(frame, 192);
    value6 = value21 + (F32(S32((value1 << 1))));
    return ((U32(value6 > value7) ? value6 : value7) + 60.0f);
}

// 原函式 705
U32 localization705(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    frame = clientmem::pushframe(96);
    if (load<U8>(6474744u, 0)) {
        value3 = load<U32>(6474740u, 0);
        goto done2;
    }
    buffers386((frame + 80u), 103079610536ull);
    word0 = 6474740u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 20, 395432u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 80);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6474744u, 0, 1u);
done2:;
    formatlabel((frame + 56u), value3, (load<U64>(((arg1 << 3) + 4551088u), 0u)), 1u);
    word0 = load<U32>(frame, 56);
    word1 = load<U32>(frame, 60);
    value3 = owners760(word0, word1, (frame + 40u));
    if (S32(value3) < 0) {
        store<U32>(frame, 72, 0u);
        store<U64>(frame, 64, 0ull);
        goto done6;
    }
    value4 = load<U32>(frame, 40);
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        arg1 = newblock(value5);
        store<U32>(frame, 88, (value5 | 2147483648u));
        store<U32>(frame, 80, arg1);
        store<U32>(frame, 84, value3);
        goto done9;
    }
    store<U8>(frame, 91, value3);
    arg1 = frame + 80u;
    if (value3) {
    done9:;
        word0 = copymemory(arg1, value4, value3);
    }
    store<U8>((arg1 + value3), 0u, 0u);
    freeblock(load<U32>(frame, 40));
    store<U32>(frame, 72, load<U32>(frame, 88));
    store<U64>(frame, 64, load<U64>(frame, 80));
done6:;
    if (load<U8>(6474752u, 0)) {
        value3 = load<U32>(6474748u, 0);
        goto done11;
    }
    buffers386((frame + 80u), 103079610536ull);
    word0 = 6474748u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 4, 395432u);
        store<U32>(frame, 0, 24u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 80);
done13:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6474752u, 0, 1u);
done11:;
    formatlabel((frame + 32u), value3, (load<U64>(((arg2 << 3) + 4551088u), 0u)), 1u);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(frame, 36);
    arg2 = owners760(word0, word1, (frame + 92u));
    if (S32(arg2) < 0) {
        store<U32>(frame, 48, 0u);
        store<U64>(frame, 40, 0ull);
        value3 = 0u;
        word0 = 0u;
        goto done16;
    }
    value3 = load<U32>(frame, 92);
    if (arg2 >= 11u) {
        value4 = (arg2 + 16u) & 4294967280u;
        arg1 = newblock(value4);
        store<U32>(frame, 88, (value4 | 2147483648u));
        store<U32>(frame, 80, arg1);
        store<U32>(frame, 84, arg2);
        goto done19;
    }
    store<U8>(frame, 91, arg2);
    arg1 = frame + 80u;
    if (arg2) {
    done19:;
        word0 = copymemory(arg1, value3, arg2);
    }
    store<U8>((arg1 + arg2), 0u, 0u);
    freeblock(load<U32>(frame, 92));
    store<U32>(frame, 48, load<U32>(frame, 88));
    store<U64>(frame, 40, load<U64>(frame, 80));
    value3 = U32(load<U8>(frame, 51));
    word0 = load<U32>(frame, 44);
done16:;
    value5 = S32(S8(value3)) < 0;
    arg1 = value5 ? word0 : (value3 & 255u);
    word1 = load<U32>(frame, 68);
    arg2 = load<S8>(frame, 75);
    value6 = S32(arg2) < 0;
    value4 = value6 ? word1 : (arg2 & 255u);
    value7 = arg1 < value4;
    value8 = value7 ? arg1 : value4;
    if (value8) {
        word0 = load<U32>(frame, 64);
        word1 = load<U32>(frame, 40);
        value5 = comparebytes((value6 ? word0 : (frame + 64u)), (value5 ? word1 : (frame + 40u)), value8);
        if (value5) goto done15;
    }
    value5 = U32(U32(arg1 > value4) ? 4294967295u : value7);
done15:;
    if (S32(S8(value3)) < 0) {
        freeblock(load<U32>(frame, 40));
    }
    if (S32(arg2) < 0) {
        freeblock(load<U32>(frame, 64));
    }
    clientmem::popframe(frame, 96);
    return (value5 >> 31);
}

// 原函式 960
void localization960(U32 arg1, U32 arg2, U64 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0, word1;
    U32 word2;
    F32 value21 = 0, real0, real1, real2;
    U64 value22 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(4096);
    if (load<U8>(6277048u, 0)) {
        value8 = load<U32>(6277044u, 0);
        goto done2;
    }
    buffers386((frame + 3296u), 73014861092ull);
    word0 = 6277044u;
    if (!load<U8>(frame, 3300)) {
        store<U32>(frame, 4, 417060u);
        store<U32>(frame, 0, 17u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 3296);
done4:;
    value8 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277048u, 0, 1u);
done2:;
    store<U8>(frame, 3304, 11u);
    store<U64>(frame, 3296, arg3);
    formatlabel((frame + 2496u), value8, ((U64((frame + 3296u))) | 4294967296ull), 1u);
    arg3 = load<U64>(frame, 2496);
    store<U8>((frame + 2464u), 0u, 0u);
    store<U8>(frame, 2456, 0u);
    store<U8>(frame, 2452, 0u);
    store<U8>(frame, 2448, 0u);
    value22 = arg3 >> (32ull & 63);
    value8 = U32(value22);
    if (value8 >= 4294967280u) goto done6;
    value6 = U32(arg3);
    if (value8 >= 11u) {
        value9 = (value8 + 16u) & 4294967280u;
        value7 = newblock(value9);
        store<U32>((frame + 2476u), 0u, (value9 | 2147483648u));
        store<U32>((frame + 2472u), 0u, value8);
        store<U32>(frame, 2468, value7);
        goto done8;
    }
    value7 = frame + 2468u;
    store<U8>(frame, 2479, value22);
    if (value8) {
    done8:;
        word0 = copymemory(value7, value6, value8);
    }
    store<U8>((value7 + value8), 0u, 0u);
    store<U16>((frame + 2484u), 0u, 0u);
    store<U64>(frame, 2488, 4728779609778537103ull);
    store<U32>(frame, 2480, 16777215u);
    value21 = paths389((frame + 2448u));
    store<U8>(frame, 84, 0u);
    store<U8>(frame, 76, 0u);
    store<U8>(frame, 72, 0u);
    store<U8>(frame, 68, 0u);
    store<U32>(frame, 64, arg2);
    real0 = 105.0f;
    real1 = value21;
    real2 = load<F32>(frame, 2492);
    value21 = real2 * load<F32>(frame, 2488);
    value21 = value21 + value21;
    if (__builtin_fabsf(value21) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value21);
        goto done10;
    }
    word2 = 2147483648u;
done10:;
    value21 = real0 / (real1 + (F32(S32((word2 << 1)))));
    value21 = (U32(value21 < 1.0f) ? value21 : 1.0f) * 20.0f;
    value7 = frame + 88u;
    if (value8 >= 11u) {
        value9 = (value8 + 16u) & 4294967280u;
        arg2 = newblock(value9);
        store<U32>(frame, 96, (value9 | 2147483648u));
        store<U32>(frame, 92, value8);
        store<U32>(frame, 88, arg2);
        goto done13;
    }
    store<U8>(frame, 99, value22);
    arg2 = value7;
    if (value8) {
    done13:;
        word0 = copymemory(arg2, value6, value8);
    }
    store<U8>((arg2 + value8), 0u, 0u);
    store<F32>(frame, 112, value21);
    store<U32>(frame, 108, 1039516303u);
    store<U16>(frame, 104, 0u);
    store<U32>(frame, 100, 16777215u);
    arg2 = frame + 32u;
    localization560(arg2, 32u, U64(arg4));
    value8 = textlength(arg2);
    store<U8>(frame, 132, 0u);
    store<U8>(frame, 124, 0u);
    store<U8>(frame, 120, 0u);
    store<U8>(frame, 116, 0u);
    if (value8 >= 4294967280u) goto done6;
    value6 = (frame + 64u) | 4u;
    arg2 = frame + 136u;
    if (value8 >= 11u) {
        value9 = (value8 + 16u) & 4294967280u;
        arg4 = newblock(value9);
        store<U32>(frame, 144, (value9 | 2147483648u));
        store<U32>(frame, 140, value8);
        store<U32>(frame, 136, arg4);
        goto done16;
    }
    store<U8>(frame, 147, value8);
    arg4 = arg2;
    if (value8) {
    done16:;
        word0 = copymemory(arg4, (frame + 32u), value8);
    }
    store<U8>((arg4 + value8), 0u, 0u);
    store<U64>(frame, 156, 4760304807170130575ull);
    store<U16>(frame, 152, 0u);
    store<U32>(frame, 148, 16777215u);
    value8 = frame + 192u;
    store<U32>(frame, 208, value8);
    store<U32>(frame, 184, 0u);
    store<U64>(frame, 176, 0ull);
    store<U32>(frame, 196, 633u);
    store<U32>(value8, 0, 4429056u);
    store<U32>(frame, 164, arg5);
    store<U32>(frame, 12, 633u);
    store<U32>(frame, 8, 4429056u);
    store<U64>(frame, 168, 4417130516512768000ull);
    store<U32>(frame, 24, (frame + 8u));
    time_ms = clockms();
    store<U32>(frame, 224, 443412u);
    store<F64>(frame, 216, time_ms);
    owners424((frame + 228u));
    store<U32>(frame, 663, 0u);
    store<U32>(frame, 660, 0u);
    store<U32>(frame, 848, 0u);
    store<U32>(frame, 800, 0u);
    store<U64>(frame, 792, 0ull);
    store<U32>(frame, 744, 0u);
    store<U64>(frame, 736, 0ull);
    store<U32>(frame, 688, 0u);
    store<U64>(frame, 680, 0ull);
    store<U32>(frame, 672, 4294967295u);
    store<U8>(frame, 669, 0u);
    store<U16>(frame, 667, 257u);
    store<U16>(frame, 852, 0u);
    store<U32>(frame, 224, 4428252u);
    store<U32>(frame, 3296, load<U32>(frame, 64));
    store<U64>((frame + 3308u), 0u, load<U64>(value6, 8));
    store<U8>((frame + 3316u), 0u, U32(load<U8>(value6, 16)));
    store<U64>(frame, 3300, load<U64>(value6, 0));
    arg4 = frame + 3320u;
    store<U64>(arg4, 0, load<U64>(value7, 0));
    store<U32>((frame + 3328u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    store<U64>((frame + 3340u), 0u, load<U64>(frame, 108));
    value9 = frame + 3332u;
    store<U64>(value9, 0, load<U64>(frame, 100));
    store<U64>((frame + 3356u), 0u, load<U64>(frame, 124));
    store<U8>((frame + 3364u), 0u, U32(load<U8>(frame, 132)));
    store<U64>(frame, 3348, load<U64>(frame, 116));
    store<U32>((frame + 3376u), 0u, load<U32>(arg2, 8));
    arg5 = frame + 3368u;
    store<U64>(arg5, 0, load<U64>(arg2, 0));
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 8, 0u);
    store<U64>((frame + 3388u), 0u, load<U64>(frame, 156));
    value11 = frame + 3380u;
    store<U64>(value11, 0, load<U64>(frame, 148));
    arg2 = load<U32>(frame, 176);
    store<U32>(frame, 176, 0u);
    store<U32>((frame + 3408u), 0u, arg2);
    arg3 = load<U64>(frame, 180);
    store<U64>(frame, 180, 0ull);
    store<U64>((frame + 3412u), 0u, arg3);
    store<U32>(frame, 3396, load<U32>(frame, 164));
    store<U64>(frame, 3400, load<U64>(frame, 168));
    value7 = frame + 3424u;
    arg2 = frame + 3348u;
    value6 = (frame + 3296u) | 4u;
    value18 = frame + 224u;
    value10 = load<U32>(frame, 208);
    if (!value10) {
        store<U32>((frame + 3440u), 0u, 0u);
        goto done18;
    }
    if (value8 == value10) {
        store<U32>(frame, 3440, value7);
        word0 = value8;
        word1 = value7;
        word2 = load<U32>(frame, 192);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done18;
    }
    store<U32>(frame, 208, 0u);
    store<U32>(frame, 3440, value10);
done18:;
    store<U64>(frame, 3448, load<U64>(frame, 216));
    value10 = recordwriters367((frame + 3456u), value18);
    store<U32>(value10, 0, 4428252u);
    store<U16>((frame + 4084u), 0u, U32(load<U16>(frame, 852)));
    store<U32>(frame, 856, load<U32>(frame, 3296));
    store<U64>(frame, 868, load<U64>(value6, 8));
    store<U8>(frame, 876, U32(load<U8>(value6, 16)));
    store<U64>(frame, 860, load<U64>(value6, 0));
    store<U64>(frame, 880, load<U64>(arg4, 0));
    store<U32>(frame, 888, load<U32>(arg4, 8));
    store<U32>(arg4, 8, 0u);
    store<U64>(arg4, 0, 0ull);
    store<U64>(frame, 900, load<U64>(value9, 8));
    store<U64>(frame, 892, load<U64>(value9, 0));
    store<U64>(frame, 916, load<U64>(arg2, 8));
    store<U8>(frame, 924, U32(load<U8>(arg2, 16)));
    store<U64>(frame, 908, load<U64>(arg2, 0));
    store<U64>(frame, 928, load<U64>(arg5, 0));
    store<U32>(frame, 936, load<U32>(arg5, 8));
    store<U32>(arg5, 8, 0u);
    store<U64>(arg5, 0, 0ull);
    store<U64>(frame, 948, load<U64>(value11, 8));
    store<U64>(frame, 940, load<U64>(value11, 0));
    store<U32>(frame, 968, load<U32>(frame, 3408));
    store<U64>(frame, 972, load<U64>(frame, 3412));
    store<U32>(frame, 956, load<U32>(frame, 3396));
    store<U64>(frame, 960, load<U64>(frame, 3400));
    store<U32>(frame, 3408, 0u);
    store<U64>(frame, 3412, 0ull);
    arg2 = frame + 984u;
    arg4 = load<U32>((frame + 3440u), 0u);
    if (!arg4) {
        store<U32>(frame, 1000, 0u);
        goto done21;
    }
    if (arg4 == value7) {
        store<U32>(frame, 1000, arg2);
        word0 = value7;
        word1 = arg2;
        word2 = load<U32>(frame, 3424);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done21;
    }
    store<U32>(frame, 3440, 0u);
    store<U32>(frame, 1000, arg4);
done21:;
    store<U64>(frame, 1008, load<U64>(frame, 3448));
    value19 = recordwriters367((frame + 1016u), value10);
    store<U32>(value19, 0, 4428252u);
    store<U16>((frame + 1644u), 0u, U32(load<U16>(frame, 4084)));
    word0 = owners370(value10);
    arg4 = load<U32>(frame, 3440);
    if (value7 == arg4) {
        word0 = load<U32>(frame, 3424) + 16u;
        goto done25;
    }
    if (arg4) {
        value7 = arg4;
        word0 = load<U32>(value7, 0) + 20u;
    done25:;
        arg4 = word0;
        word0 = value7;
        word1 = load<U32>(arg4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 3408, 0u);
    freeblock(load<U32>(frame, 3416));
    textview{frame, 3368}.release();
    textview{frame, 3320}.release();
    store<U32>(frame, 2496, load<U32>(frame, 856));
    arg4 = (frame + 856u) | 4u;
    store<U64>((frame + 2508u), 0u, load<U64>(arg4, 8));
    store<U8>((frame + 2516u), 0u, U32(load<U8>(arg4, 16)));
    store<U64>(frame, 2500, load<U64>(arg4, 0));
    arg4 = frame + 2520u;
    store<U64>(arg4, 0, load<U64>(frame, 880));
    store<U32>((frame + 2528u), 0u, load<U32>(frame, 888));
    store<U32>(frame, 888, 0u);
    store<U64>(frame, 880, 0ull);
    store<U64>((frame + 2540u), 0u, load<U64>(frame, 900));
    value11 = frame + 2532u;
    store<U64>(value11, 0, load<U64>(frame, 892));
    store<U64>((frame + 2556u), 0u, load<U64>(frame, 916));
    store<U8>((frame + 2564u), 0u, U32(load<U8>(frame, 924)));
    store<U64>(frame, 2548, load<U64>(frame, 908));
    store<U32>((frame + 2576u), 0u, load<U32>(frame, 936));
    arg5 = frame + 2568u;
    store<U64>(arg5, 0, load<U64>(frame, 928));
    store<U64>(frame, 928, 0ull);
    store<U32>(frame, 936, 0u);
    store<U64>((frame + 2588u), 0u, load<U64>(frame, 948));
    value10 = frame + 2580u;
    store<U64>(value10, 0, load<U64>(frame, 940));
    store<U32>((frame + 2608u), 0u, load<U32>(frame, 968));
    store<U64>((frame + 2612u), 0u, load<U64>(frame, 972));
    store<U32>(frame, 2596, load<U32>(frame, 956));
    store<U64>(frame, 2600, load<U64>(frame, 960));
    store<U32>(frame, 968, 0u);
    store<U64>(frame, 972, 0ull);
    value7 = frame + 2624u;
    value9 = frame + 2548u;
    value6 = (frame + 2496u) | 4u;
    value12 = load<U32>(frame, 1000);
    if (!value12) {
        store<U32>((frame + 2640u), 0u, 0u);
        goto done29;
    }
    if (arg2 == value12) {
        store<U32>(frame, 2640, value7);
        word0 = arg2;
        word1 = value7;
        word2 = load<U32>(frame, 984);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done29;
    }
    store<U32>(frame, 1000, 0u);
    store<U32>(frame, 2640, value12);
done29:;
    store<U64>(frame, 2648, load<U64>(frame, 1008));
    value13 = recordwriters367((frame + 2656u), value19);
    store<U32>(value13, 0, 4428252u);
    store<U16>((frame + 3284u), 0u, U32(load<U16>(frame, 1644)));
    store<U32>(frame, 3296, load<U32>(frame, 2496));
    store<U64>((frame + 3308u), 0u, load<U64>(value6, 8));
    store<U8>((frame + 3316u), 0u, U32(load<U8>(value6, 16)));
    store<U64>(frame, 3300, load<U64>(value6, 0));
    value6 = frame + 3320u;
    store<U64>(value6, 0, load<U64>(arg4, 0));
    store<U32>((frame + 3328u), 0u, load<U32>(arg4, 8));
    store<U32>(arg4, 8, 0u);
    store<U64>(arg4, 0, 0ull);
    store<U64>((frame + 3340u), 0u, load<U64>(value11, 8));
    value12 = frame + 3332u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U64>((frame + 3356u), 0u, load<U64>(value9, 8));
    store<U8>((frame + 3364u), 0u, U32(load<U8>(value9, 16)));
    store<U64>(frame, 3348, load<U64>(value9, 0));
    store<U32>((frame + 3376u), 0u, load<U32>(arg5, 8));
    arg4 = frame + 3368u;
    store<U64>(arg4, 0, load<U64>(arg5, 0));
    store<U64>(arg5, 0, 0ull);
    store<U32>(arg5, 8, 0u);
    store<U64>((frame + 3388u), 0u, load<U64>(value10, 8));
    value14 = frame + 3380u;
    store<U64>(value14, 0, load<U64>(value10, 0));
    store<U32>((frame + 3408u), 0u, load<U32>(frame, 2608));
    store<U64>((frame + 3412u), 0u, load<U64>(frame, 2612));
    store<U32>(frame, 3396, load<U32>(frame, 2596));
    store<U64>(frame, 3400, load<U64>(frame, 2600));
    store<U32>(frame, 2608, 0u);
    store<U64>(frame, 2612, 0ull);
    arg5 = frame + 3424u;
    value11 = frame + 3348u;
    value9 = (frame + 3296u) | 4u;
    value10 = load<U32>((frame + 2640u), 0u);
    if (!value10) {
        store<U32>((frame + 3440u), 0u, 0u);
        goto done32;
    }
    if (value7 == value10) {
        store<U32>(frame, 3440, arg5);
        word0 = value7;
        word1 = arg5;
        word2 = load<U32>(frame, 2624);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done32;
    }
    store<U32>(frame, 2640, 0u);
    store<U32>(frame, 3440, value10);
done32:;
    store<U64>(frame, 3448, load<U64>(frame, 2648));
    value15 = recordwriters367((frame + 3456u), value13);
    store<U32>(value15, 0, 4428252u);
    store<U16>((frame + 4084u), 0u, U32(load<U16>(frame, 3284)));
    store<U32>(frame, 1656, load<U32>(frame, 3296));
    value10 = frame + 1660u;
    store<U64>(value10, 0, load<U64>(value9, 0));
    store<U64>((frame + 1668u), 0u, load<U64>(value9, 8));
    store<U8>((frame + 1676u), 0u, U32(load<U8>(value9, 16)));
    value9 = frame + 1680u;
    store<U64>(value9, 0, load<U64>(value6, 0));
    store<U32>((frame + 1688u), 0u, load<U32>(value6, 8));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((frame + 1700u), 0u, load<U64>(value12, 8));
    value16 = frame + 1692u;
    store<U64>(value16, 0, load<U64>(value12, 0));
    value12 = frame + 1708u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U64>((frame + 1716u), 0u, load<U64>(value11, 8));
    store<U8>((frame + 1724u), 0u, U32(load<U8>(value11, 16)));
    value11 = frame + 1728u;
    store<U64>(value11, 0, load<U64>(arg4, 0));
    store<U32>((frame + 1736u), 0u, load<U32>(arg4, 8));
    store<U32>(arg4, 8, 0u);
    store<U64>(arg4, 0, 0ull);
    store<U64>((frame + 1748u), 0u, load<U64>(value14, 8));
    value17 = frame + 1740u;
    store<U64>(value17, 0, load<U64>(value14, 0));
    store<U32>((frame + 1756u), 0u, load<U32>(frame, 3396));
    store<U64>((frame + 1760u), 0u, load<U64>(frame, 3400));
    store<U32>((frame + 1768u), 0u, load<U32>(frame, 3408));
    store<U64>((frame + 1772u), 0u, load<U64>(frame, 3412));
    store<U32>(frame, 3408, 0u);
    store<U64>(frame, 3412, 0ull);
    arg4 = frame + 1784u;
    value6 = load<U32>((frame + 3440u), 0u);
    if (!value6) {
        store<U32>((frame + 1800u), 0u, 0u);
        goto done35;
    }
    if (arg5 == value6) {
        store<U32>(frame, 1800, arg4);
        word0 = arg5;
        word1 = arg4;
        word2 = load<U32>(frame, 3424);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done35;
    }
    store<U32>(frame, 3440, 0u);
    store<U32>(frame, 1800, value6);
done35:;
    store<U64>((frame + 1808u), 0u, load<U64>(frame, 3448));
    value14 = recordwriters367((frame + 1816u), value15);
    store<U32>(value14, 0, 4428252u);
    store<U16>((frame + 2444u), 0u, U32(load<U16>(frame, 4084)));
    word0 = owners370(value15);
    value6 = load<U32>(frame, 3440);
    if (arg5 == value6) {
        word0 = load<U32>(frame, 3424) + 16u;
        goto done39;
    }
    if (value6) {
        arg5 = value6;
        word0 = load<U32>(arg5, 0) + 20u;
    done39:;
        value6 = word0;
        word0 = arg5;
        word1 = load<U32>(value6, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 3408, 0u);
    freeblock(load<U32>(frame, 3416));
    textview{frame, 3368}.release();
    textview{frame, 3320}.release();
    word0 = owners370(value13);
    arg5 = load<U32>(frame, 2640);
    if (value7 == arg5) {
        word0 = load<U32>(frame, 2624) + 16u;
        goto done44;
    }
    if (arg5) {
        value7 = arg5;
        word0 = load<U32>(value7, 0) + 20u;
    done44:;
        arg5 = word0;
        word0 = value7;
        word1 = load<U32>(arg5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 2608, 0u);
    freeblock(load<U32>(frame, 2616));
    textview{frame, 2568}.release();
    textview{frame, 2520}.release();
    store<U32>(frame, 2504, load<U32>(frame, 1656));
    value13 = frame + 2508u;
    store<U64>(value13, 0, load<U64>(value10, 0));
    store<U64>((frame + 2516u), 0u, load<U64>(value10, 8));
    store<U8>((frame + 2524u), 0u, U32(load<U8>(value10, 16)));
    arg5 = frame + 2528u;
    store<U64>(arg5, 0, load<U64>(value9, 0));
    store<U32>((frame + 2536u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    store<U64>((frame + 2548u), 0u, load<U64>(value16, 8));
    value15 = frame + 2540u;
    store<U64>(value15, 0, load<U64>(value16, 0));
    value10 = frame + 2556u;
    store<U64>(value10, 0, load<U64>(value12, 0));
    store<U64>((frame + 2564u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 2572u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 2584u), 0u, load<U32>(value11, 8));
    value6 = frame + 2576u;
    store<U64>(value6, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 2596u), 0u, load<U64>(value17, 8));
    value16 = frame + 2588u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U32>((frame + 2604u), 0u, load<U32>(frame, 1756));
    store<U64>((frame + 2608u), 0u, load<U64>(frame, 1760));
    store<U32>((frame + 2616u), 0u, load<U32>(frame, 1768));
    store<U64>((frame + 2620u), 0u, load<U64>(frame, 1772));
    store<U32>(frame, 1768, 0u);
    store<U64>(frame, 1772, 0ull);
    value7 = frame + 2632u;
    value9 = load<U32>((frame + 1800u), 0u);
    if (!value9) {
        store<U32>((frame + 2648u), 0u, 0u);
        goto done48;
    }
    if (arg4 == value9) {
        store<U32>(frame, 2648, value7);
        word0 = arg4;
        word1 = value7;
        word2 = load<U32>(frame, 1784);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done48;
    }
    store<U32>(frame, 1800, 0u);
    store<U32>(frame, 2648, value9);
done48:;
    store<U64>((frame + 2656u), 0u, load<U64>(frame, 1808));
    value17 = recordwriters367((frame + 2664u), value14);
    store<U32>(value17, 0, 4428252u);
    store<U16>((frame + 3292u), 0u, U32(load<U16>(frame, 2444)));
    store<U32>(frame, 3304, load<U32>(frame, 2504));
    value12 = frame + 3308u;
    store<U64>(value12, 0, load<U64>(value13, 0));
    store<U64>((frame + 3316u), 0u, load<U64>(value13, 8));
    store<U8>((frame + 3324u), 0u, U32(load<U8>(value13, 16)));
    value9 = frame + 3328u;
    store<U64>(value9, 0, load<U64>(arg5, 0));
    store<U32>((frame + 3336u), 0u, load<U32>(arg5, 8));
    store<U32>(arg5, 8, 0u);
    store<U64>(arg5, 0, 0ull);
    store<U64>((frame + 3348u), 0u, load<U64>(value15, 8));
    value20 = frame + 3340u;
    store<U64>(value20, 0, load<U64>(value15, 0));
    value13 = frame + 3356u;
    store<U64>(value13, 0, load<U64>(value10, 0));
    store<U64>((frame + 3364u), 0u, load<U64>(value10, 8));
    store<U8>((frame + 3372u), 0u, U32(load<U8>(value10, 16)));
    store<U32>((frame + 3384u), 0u, load<U32>(value6, 8));
    value11 = frame + 3376u;
    store<U64>(value11, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>((frame + 3396u), 0u, load<U64>(value16, 8));
    value6 = frame + 3388u;
    store<U64>(value6, 0, load<U64>(value16, 0));
    store<U32>((frame + 3404u), 0u, load<U32>(frame, 2604));
    store<U64>((frame + 3408u), 0u, load<U64>(frame, 2608));
    store<U32>((frame + 3416u), 0u, load<U32>(frame, 2616));
    store<U64>((frame + 3420u), 0u, load<U64>(frame, 2620));
    store<U32>(frame, 2616, 0u);
    store<U64>(frame, 2620, 0ull);
    arg5 = frame + 3432u;
    value10 = load<U32>((frame + 2648u), 0u);
    if (!value10) {
        store<U32>((frame + 3448u), 0u, 0u);
        goto done51;
    }
    if (value7 == value10) {
        store<U32>(frame, 3448, arg5);
        word0 = value7;
        word1 = arg5;
        word2 = load<U32>(frame, 2632);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done51;
    }
    store<U32>(frame, 2648, 0u);
    store<U32>(frame, 3448, value10);
done51:;
    store<U64>((frame + 3456u), 0u, load<U64>(frame, 2656));
    value10 = recordwriters367((frame + 3464u), value17);
    store<U32>(value10, 0, 4428252u);
    store<U16>((frame + 4092u), 0u, U32(load<U16>(frame, 3292)));
    store<U32>(arg1, 16, load<U32>(frame, 3304));
    store<U64>(arg1, 20, load<U64>(value12, 0));
    store<U64>(arg1, 28, load<U64>(value12, 8));
    store<U8>(arg1, 36, U32(load<U8>(value12, 16)));
    store<U32>(arg1, 48, load<U32>(value9, 8));
    store<U64>(arg1, 40, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>(arg1, 60, load<U64>(value20, 8));
    store<U64>(arg1, 52, load<U64>(value20, 0));
    store<U64>(arg1, 68, load<U64>(value13, 0));
    store<U64>(arg1, 76, load<U64>(value13, 8));
    store<U8>(arg1, 84, U32(load<U8>(value13, 16)));
    store<U32>(arg1, 96, load<U32>(value11, 8));
    store<U64>(arg1, 88, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>(arg1, 108, load<U64>(value6, 8));
    store<U64>(arg1, 100, load<U64>(value6, 0));
    store<U32>(arg1, 116, load<U32>(frame, 3404));
    store<U64>(arg1, 120, load<U64>(frame, 3408));
    store<U32>(arg1, 128, load<U32>(frame, 3416));
    store<U32>(arg1, 132, load<U32>(frame, 3420));
    store<U32>(arg1, 136, load<U32>(frame, 3424));
    store<U32>(frame, 3424, 0u);
    store<U64>(frame, 3416, 0ull);
    value6 = load<U32>((frame + 3448u), 0u);
    if (!value6) {
        store<U32>(arg1, 160, 0u);
        goto done54;
    }
    if (arg5 == value6) {
        value6 = arg1 + 144u;
        store<U32>(arg1, 160, value6);
        word0 = arg5;
        word1 = value6;
        word2 = load<U32>(frame, 3432);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done54;
    }
    store<U32>(arg1, 160, value6);
    store<U32>(frame, 3448, 0u);
done54:;
    store<U64>(arg1, 168, load<U64>(frame, 3456));
    store<U32>((recordwriters367((arg1 + 176u), value10)), 0u, 4428252u);
    store<U16>(arg1, 804, U32(load<U16>(frame, 4092)));
    word0 = owners370(value10);
    arg1 = load<U32>(frame, 3448);
    if (arg5 == arg1) {
        word0 = load<U32>(frame, 3432) + 16u;
        goto done58;
    }
    if (arg1) {
        arg5 = arg1;
        word0 = load<U32>(arg5, 0) + 20u;
    done58:;
        arg1 = word0;
        word0 = arg5;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 3416, 0u);
    freeblock(load<U32>(frame, 3424));
    textview{frame, 3376}.release();
    textview{frame, 3328}.release();
    word0 = owners370(value17);
    arg1 = load<U32>(frame, 2648);
    if (value7 == arg1) {
        word0 = load<U32>(frame, 2632) + 16u;
        goto done63;
    }
    if (arg1) {
        value7 = arg1;
        word0 = load<U32>(value7, 0) + 20u;
    done63:;
        arg1 = word0;
        word0 = value7;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 2616, 0u);
    freeblock(load<U32>(frame, 2624));
    textview{frame, 2576}.release();
    textview{frame, 2528}.release();
    word0 = owners370(value14);
    arg1 = load<U32>(frame, 1800);
    if (arg4 == arg1) {
        word0 = load<U32>(frame, 1784) + 16u;
        goto done68;
    }
    if (arg1) {
        arg4 = arg1;
        word0 = load<U32>(arg4, 0) + 20u;
    done68:;
        arg1 = word0;
        word0 = arg4;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 1768, 0u);
    freeblock(load<U32>(frame, 1776));
    textview{frame, 1728}.release();
    textview{frame, 1680}.release();
    word0 = owners370(value19);
    arg1 = load<U32>(frame, 1000);
    if (arg2 == arg1) {
        word0 = load<U32>(frame, 984) + 16u;
        goto done73;
    }
    if (arg1) {
        arg2 = arg1;
        word0 = load<U32>(arg2, 0) + 20u;
    done73:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 968, 0u);
    freeblock(load<U32>(frame, 976));
    textview{frame, 928}.release();
    textview{frame, 880}.release();
    word0 = owners370(value18);
    arg1 = load<U32>(frame, 208);
    if (value8 == arg1) {
        word0 = load<U32>(frame, 192) + 16u;
        goto done78;
    }
    if (arg1) {
        value8 = arg1;
        word0 = load<U32>(value8, 0) + 20u;
    done78:;
        arg1 = word0;
        word0 = value8;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 176, 0u);
    freeblock(load<U32>(frame, 184));
    textview{frame, 136}.release();
    textview{frame, 88}.release();
    arg1 = load<U32>(frame, 24);
    if (arg1 == (frame + 8u)) {
        arg1 = frame + 8u;
        word0 = load<U32>(frame, 8) + 16u;
        goto done83;
    }
    if (arg1) {
        word0 = load<U32>(arg1, 0) + 20u;
    done83:;
        arg2 = word0;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{frame, 2468}.release();
    clientmem::popframe(frame, 4096);
    return;
done6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1092
void localization1092(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0, value11 = 0;
    frame = clientmem::pushframe(176);
    store<U64>(arg1, 4, 0ull);
    store<U8>(arg1, 0, 0u);
    store<U32>(arg1, 12, 0u);
    if (load<U8>(6363888u, 0)) {
        value3 = load<U32>(6363884u, 0);
        goto done2;
    }
    buffers386((frame + 112u), 47245035920ull);
    word0 = 6363884u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 52, 395664u);
        store<U32>(frame, 48, 11u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 112);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363888u, 0, 1u);
done2:;
    value4 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 96, 12u);
    store<U16>(frame, 88, value4);
    value11 = U64((frame + 88u));
    formatlabel((frame + 104u), value3, (value11 | 4294967296ull), 1u);
    store<U8>(frame, 128, 0u);
    store<U8>(frame, 120, 0u);
    store<U8>(frame, 116, 0u);
    store<U8>(frame, 112, 0u);
    value3 = load<U32>(frame, 108);
    if (value3 >= 4294967280u) goto done6;
    value6 = load<U32>(frame, 104);
    if (value3 >= 11u) {
        value5 = (value3 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 140, (value5 | 2147483648u));
        store<U32>(frame, 136, value3);
        store<U32>(frame, 132, value4);
        goto done8;
    }
    value4 = frame + 132u;
    store<U8>(frame, 143, value3);
    if (value3) {
    done8:;
        word0 = copymemory(value4, value6, value3);
    }
    store<U8>((value3 + value4), 0u, 0u);
    store<U16>(frame, 148, 0u);
    store<U64>(frame, 152, 4724276010151166607ull);
    store<U32>(frame, 144, 16777215u);
    indirect865(arg1, (frame + 112u));
    textview{frame, 132}.release();
    if (load<U8>(6363896u, 0)) {
        value3 = load<U32>(6363892u, 0);
        goto done11;
    }
    buffers386((frame + 112u), 55834938388ull);
    word0 = 6363892u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 36, 363540u);
        store<U32>(frame, 32, 13u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 112);
done13:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363896u, 0, 1u);
done11:;
    value4 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 96, 12u);
    store<U16>(frame, 88, value4);
    formatlabel((frame + 80u), value3, (value11 | 4294967296ull), 1u);
    value6 = 255u;
    value5 = 255u;
    value7 = 255u;
    value3 = load<U8>(arg2, 5);
    if (value3 <= 9u) {
        value7 = U32(load<U8>((value3 + 4559552u), 0u));
        value5 = U32(load<U8>((value3 + 4559542u), 0u));
        value6 = U32(load<U8>((value3 + 4559532u), 0u));
    }
    store<U8>(frame, 128, 0u);
    store<U8>(frame, 120, 0u);
    store<U8>(frame, 116, 0u);
    store<U8>(frame, 112, 0u);
    value3 = load<U32>(frame, 84);
    if (value3 >= 4294967280u) goto done6;
    value8 = load<U32>(frame, 80);
    if (value3 >= 11u) {
        value9 = (value3 + 16u) & 4294967280u;
        value4 = newblock(value9);
        store<U32>(frame, 140, (value9 | 2147483648u));
        store<U32>(frame, 136, value3);
        store<U32>(frame, 132, value4);
        goto done17;
    }
    value4 = frame + 132u;
    store<U8>(frame, 143, value3);
    if (value3) {
    done17:;
        word0 = copymemory(value4, value8, value3);
    }
    store<U8>((value3 + value4), 0u, 0u);
    store<U8>(frame, 149, 0u);
    store<U8>(frame, 146, value7);
    store<U8>(frame, 145, value5);
    store<U64>(frame, 152, 4710765211269055119ull);
    store<U16>(frame, 147, 0u);
    store<U8>(frame, 144, value6);
    indirect865(arg1, (frame + 112u));
    textview{frame, 132}.release();
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 1098907648u);
    value6 = arg1 + 4u;
    indirect488(value6, (frame + 112u));
    value3 = load<U32>(frame, 120);
    value4 = load<U32>(frame, 112);
    if (!value4) goto done20;
    value10 = load<U64>(4429136u, 0);
    arg1 = value3;
    if (value4 & 1u) {
        arg1 = load<U8>(value3, 52);
        if (arg1 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 88u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg1 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done20;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg1, 52);
        if (value5 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = arg1 + 4u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 52, 255u);
        value5 = load<U8>(arg1, 108);
        if (value5 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = arg1 + 60u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 108, 255u);
        arg1 = arg1 + 112u;
        word0 = arg1;
    } while (word0 != value4);
done20:;
    freeblock(value3);
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 0u);
    indirect488(value6, (frame + 112u));
    value3 = load<U32>(frame, 120);
    value4 = load<U32>(frame, 112);
    if (!value4) goto done26;
    value10 = load<U64>(4429136u, 0);
    arg1 = value3;
    if (value4 & 1u) {
        arg1 = load<U8>(value3, 52);
        if (arg1 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 88u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg1 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done26;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg1, 52);
        if (value5 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = arg1 + 4u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 52, 255u);
        value5 = load<U8>(arg1, 108);
        if (value5 != 255u) {
            store<U64>(frame, 88, value10);
            word0 = frame + 56u;
            word1 = arg1 + 60u;
            word2 = load<U32>(((frame + 88u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 108, 255u);
        arg1 = arg1 + 112u;
        word0 = arg1;
    } while (word0 != value4);
done26:;
    freeblock(value3);
    if (load<U8>(6363904u, 0)) {
        arg1 = load<U32>(6363900u, 0);
        goto done32;
    }
    buffers386((frame + 112u), 77309794121ull);
    word0 = 6363900u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 20, 382793u);
        store<U32>(frame, 16, 18u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done34;
    }
    word1 = load<U32>(frame, 112);
done34:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363904u, 0, 1u);
done32:;
    store<U16>(frame, 88, U32(load<U16>(arg2, 4)));
    store<U8>(frame, 96, 12u);
    formatlabel((frame + 72u), arg1, (value11 | 4294967296ull), 1u);
    store<U32>(frame, 124, 0u);
    store<U16>(frame, 67, 2u);
    store<U32>(frame, 63, 0u);
    store<U8>(frame, 62, 255u);
    store<U16>(frame, 60, 65535u);
    store<U32>(frame, 56, 1096810496u);
    store<U64>(frame, 116, 0ull);
    store<U8>(frame, 112, 0u);
    value10 = load<U64>(frame, 72);
    store<U64>(frame, 8, value10);
    store<U64>(frame, 168, value10);
    indirect528((frame + 8u), (frame + 112u), (frame + 56u));
    value4 = load<U32>(frame, 124);
    word0 = value4;
    arg1 = load<U32>(frame, 116);
    if (!arg1) goto done36;
    arg1 = value4 + (arg1 << 5);
    do {
        indirect488(value6, value4);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != arg1);
    value4 = load<U32>(frame, 124);
    word0 = value4;
    arg1 = load<U32>(frame, 116);
    if (!arg1) goto done36;
    value6 = value4 + (arg1 << 5);
    value10 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value4, 8);
        arg2 = load<U32>(value4, 0);
        if (arg2) {
            arg1 = value3;
            if (arg2 & 1u) {
                arg1 = load<U8>(value3, 52);
                if (arg1 != 255u) {
                    store<U64>(frame, 168, value10);
                    word0 = frame + 160u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 168u) + (arg1 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                arg1 = value3 + 56u;
            }
            if ((arg2 - 1u) & 536870911u) {
                arg2 = value3 + (arg2 * 56u);
                do {
                    value3 = load<U8>(arg1, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 168, value10);
                        word0 = frame + 160u;
                        word1 = arg1 + 4u;
                        word2 = load<U32>(((frame + 168u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg1, 52, 255u);
                    value3 = load<U8>(arg1, 108);
                    if (value3 != 255u) {
                        store<U64>(frame, 168, value10);
                        word0 = frame + 160u;
                        word1 = arg1 + 60u;
                        word2 = load<U32>(((frame + 168u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg1, 108, 255u);
                    arg1 = arg1 + 112u;
                    word0 = arg1;
                } while (word0 != arg2);
            }
            value3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(value3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value6);
    word0 = load<U32>(frame, 124);
done36:;
    arg1 = word0;
    store<U32>(frame, 116, 0u);
    freeblock(arg1);
    clientmem::popframe(frame, 176);
    return;
done6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1202
void localization1202(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    clientstate::ensurediscovery();
    value2 = clientstate::discoveryactive::get();
    if (value2) {
        value5 = value2 ? 5650728u : 0u;
        value2 = 0u;
        do {
            if (!U32(load<U8>((value2 + 4429248u), 0u))) {
                value3 = U32(value3 + U32(U32(load<U8>(((value2 + value5) + 11672u), 0u)) > 99u));
                ++value4;
            }
            value6 = value2 | 1u;
            word0 = value6;
            if (!U32(load<U8>((word0 + 4429248u), 0u))) {
                value3 = U32(value3 + U32(U32(load<U8>(((value5 + value6) + 11672u), 0u)) > 99u));
                ++value4;
            }
            value2 = value2 + 2u;
            word0 = value2;
        } while (word0 != 142u);
    }
    if (load<U8>(6474572u, 0)) {
        value2 = load<U32>(6474568u, 0);
        goto done8;
    }
    buffers386((frame + 8u), 124554424607ull);
    word0 = 6474568u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 373023u);
        store<U32>(frame, 0, 29u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 8);
done10:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6474572u, 0, 1u);
done8:;
    store<U8>(frame, 32, 3u);
    store<U32>(frame, 24, value4);
    store<U8>(frame, 16, 3u);
    store<U32>(frame, 8, value3);
    formatlabel((frame + 40u), value2, ((U64((frame + 8u))) | 8589934592ull), 1u);
    value2 = input + 20u;
    value7 = load<U64>(frame, 40);
    value4 = U32(value7);
    value3 = textview{input, 20}.size(value5);
    word0 = value3;
    value6 = U32((value7 >> (32ull & 63)));
    if (word0 == value6) {
        if (!value3) goto done12;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value2), value4, value3))) goto done12;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value2, value4, value6);
done12:;
    if (load<F32>(input, 44) == 14.0f) goto done16;
    store<U32>(input, 44, 1096810496u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done16;
    store<U8>(input, 16, 0u);
done16:;
    clientmem::popframe(frame, 48);
}

// 原函式 1203
void localization1203(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest24;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 copydest4;
    U32 copydest6;
    U32 copydest25;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 copydest8;
    U32 copydest9;
    U32 copydest11;
    U32 copydest14;
    U32 copydest16;
    U32 copydest17;
    U32 copydest19;
    U32 copydest20;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    U32 copydest12;
    U32 copydest15;
    U32 copydest18;
    U32 copydest27;
    U32 copydest28;
    U32 copydest29;
    U32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    U32 copydest5;
    U32 copydest7;
    U32 copydest10;
    U32 copydest26;
    U32 copydest30;
    U32 value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0;
    U32 copydest13;
    U32 value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0, value49 = 0;
    U32 value50 = 0, value51 = 0, value52 = 0, value53 = 0, value54 = 0, value55 = 0;
    U32 copydest3;
    U32 value56 = 0, value57 = 0, value58 = 0, value59 = 0, value60 = 0, value61 = 0;
    U32 value62 = 0, value63 = 0, value64 = 0, value65 = 0, value66 = 0, value67 = 0;
    U32 copydest21;
    U32 value68 = 0, value69 = 0, value70 = 0, value71 = 0, value72 = 0, value73 = 0;
    U32 copydest22;
    U32 value74 = 0, value75 = 0, value76 = 0, value77 = 0, value78 = 0, value79 = 0;
    U32 copydest23;
    U32 value80 = 0, value81 = 0, value82 = 0, value83 = 0, value84 = 0, value85 = 0;
    U32 word0, word1, word2;
    U64 value86 = 0, value87 = 0, value88 = 0;
    frame = clientmem::pushframe(29824);
    value36 = newblock(32u);
    store<U8>(value36, 16, 0u);
    store<U32>(value36, 0, 4556820u);
    store<U64>(value36, 4, 0ull);
    store<U8>(value36, 24, 0u);
    store<U32>(frame, 23920, 443412u);
    value3 = frame + 23920u;
    owners424((value3 | 4u));
    store<U32>((frame + 24359u), 0u, 0u);
    store<U32>((frame + 24496u), 0u, 0u);
    store<U32>((frame + 24440u), 0u, 0u);
    store<U32>((frame + 24384u), 0u, 0u);
    value12 = frame + 24588u;
    store<U8>(value12, 0, 0u);
    value5 = frame + 24580u;
    store<U8>(value5, 0, 0u);
    store<U8>((frame + 24576u), 0u, 0u);
    value6 = frame + 24572u;
    store<U8>(value6, 0, 0u);
    store<U64>((frame + 24564u), 0u, 4294967296ull);
    value8 = frame + 24560u;
    store<U8>(value8, 0, 0u);
    store<U32>((frame + 24556u), 0u, 65536u);
    store<U32>(frame, 24356, 0u);
    store<U32>(frame, 24544, 0u);
    store<U64>(frame, 24488, 0ull);
    store<U64>(frame, 24432, 0ull);
    store<U64>(frame, 24376, 0ull);
    store<U8>(frame, 24365, 0u);
    store<U16>(frame, 24363, 257u);
    store<U8>(frame, 24603, 2u);
    store<U16>(frame, 24548, 0u);
    store<U32>(frame, 23920, 4428252u);
    store<U32>(frame, 24368, 4294967295u);
    value7 = frame + 24620u;
    store<U32>(value7, 0, 0u);
    value13 = frame + 24612u;
    store<U64>(value13, 0, 4710765211269055119ull);
    store<U16>((frame + 24608u), 0u, 0u);
    value9 = frame + 24604u;
    store<U32>(value9, 0, 16777215u);
    value4 = frame + 24592u;
    store<U16>(value4, 0, 30770u);
    store<U8>(frame, 24594, 0u);
    store<U32>(frame, 24624, arg2);
    store<U32>(frame, 24552, 1114636288u);
    value3 = recordwriters367((frame + 26872u), value3);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 24548)));
    store<U32>(value3, 648, (load<U32>((frame + 24568u), 0u)));
    store<U64>(value3, 640, load<U64>(value8, 0));
    store<U64>(value3, 632, load<U64>(frame, 24552));
    store<U8>(value3, 668, U32(load<U8>(value12, 0)));
    store<U64>(value3, 660, load<U64>(value5, 0));
    store<U64>(value3, 652, load<U64>(value6, 0));
    value12 = frame + 24600u;
    store<U32>(value3, 680, load<U32>(value12, 0));
    store<U64>(value3, 672, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value12, 0, 0u);
    store<U64>(value3, 684, load<U64>(value9, 0));
    store<U64>(value3, 692, load<U64>(value13, 0));
    store<F32>(value3, 700, load<F32>(value7, 0));
    store<U32>(value3, 704, load<U32>(frame, 24624));
    value12 = recordwriters367((frame + 6480u), value3);
    store<U32>(value12, 0, 4428252u);
    store<U16>(value12, 628, U32(load<U16>(value3, 628)));
    store<U32>(value12, 648, load<U32>(value3, 648));
    store<U64>(value12, 640, load<U64>(value3, 640));
    store<U64>(value12, 632, load<U64>(value3, 632));
    store<U8>(value12, 668, U32(load<U8>(value3, 668)));
    store<U64>(value12, 660, load<U64>(value3, 660));
    store<U64>(value12, 652, load<U64>(value3, 652));
    store<U32>(value12, 680, load<U32>(value3, 680));
    store<U64>(value12, 672, load<U64>(value3, 672));
    store<U32>(value3, 680, 0u);
    store<U64>(value3, 672, 0ull);
    store<U64>(value12, 684, load<U64>(value3, 684));
    store<U64>(value12, 692, load<U64>(value3, 692));
    store<F32>(value12, 700, load<F32>(value3, 700));
    store<U32>(value12, 704, load<U32>(value3, 704));
    word0 = owners370(value3);
    textview{frame, 24592}.release();
    value3 = frame + 23920u;
    word0 = owners370(value3);
    value3 = recordwriters367(value3, value12);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value12, 628)));
    store<U32>(value3, 648, load<U32>(value12, 648));
    store<U64>(value3, 640, load<U64>(value12, 640));
    store<U64>(value3, 632, load<U64>(value12, 632));
    store<U64>(value3, 652, load<U64>(value12, 652));
    store<U64>(value3, 660, load<U64>(value12, 660));
    store<U8>(value3, 668, U32(load<U8>(value12, 668)));
    store<U32>(value3, 680, load<U32>(value12, 680));
    store<U64>(value3, 672, load<U64>(value12, 672));
    store<U64>(value12, 672, 0ull);
    store<U32>(value12, 680, 0u);
    store<U64>(value3, 692, load<U64>(value12, 692));
    store<U64>(value3, 684, load<U64>(value12, 684));
    store<F32>(value3, 700, load<F32>(value12, 700));
    store<U32>(value3, 704, load<U32>(value12, 704));
    value4 = recordwriters367((frame + 26872u), value3);
    store<U32>(value4, 0, 4428252u);
    store<U16>(value4, 628, U32(load<U16>(value3, 628)));
    store<U32>(value4, 648, load<U32>(value3, 648));
    store<U64>(value4, 640, load<U64>(value3, 640));
    store<U64>(value4, 632, load<U64>(value3, 632));
    store<U8>(value4, 668, U32(load<U8>(value3, 668)));
    store<U64>(value4, 660, load<U64>(value3, 660));
    store<U64>(value4, 652, load<U64>(value3, 652));
    store<U32>(value4, 680, load<U32>(value3, 680));
    store<U64>(value4, 672, load<U64>(value3, 672));
    store<U32>(value3, 680, 0u);
    store<U64>(value3, 672, 0ull);
    store<U64>(value4, 684, load<U64>(value3, 684));
    store<U64>(value4, 692, load<U64>(value3, 692));
    store<F32>(value4, 700, load<F32>(value3, 700));
    store<U32>(value4, 704, load<U32>(value3, 704));
    value81 = recordwriters367((frame + 7200u), value4);
    store<U32>(value81, 0, 4428252u);
    store<U16>((frame + 7828u), 0u, U32(load<U16>(value4, 628)));
    store<U32>((frame + 7848u), 0u, load<U32>(value4, 648));
    store<U64>((frame + 7840u), 0u, load<U64>(value4, 640));
    value8 = frame + 7832u;
    store<U64>(value8, 0, load<U64>(value4, 632));
    store<U8>((frame + 7868u), 0u, U32(load<U8>(value4, 668)));
    store<U64>((frame + 7860u), 0u, load<U64>(value4, 660));
    value7 = frame + 7852u;
    store<U64>(value7, 0, load<U64>(value4, 652));
    store<U32>((frame + 7880u), 0u, load<U32>(value4, 680));
    value5 = frame + 7872u;
    store<U64>(value5, 0, load<U64>(value4, 672));
    store<U32>(value4, 680, 0u);
    store<U64>(value4, 672, 0ull);
    value13 = frame + 7884u;
    store<U64>(value13, 0, load<U64>(value4, 684));
    store<U64>((frame + 7892u), 0u, load<U64>(value4, 692));
    store<F32>((frame + 7900u), 0u, load<F32>(value4, 700));
    store<U32>((frame + 7904u), 0u, load<U32>(value4, 704));
    word0 = owners370(value4);
    textview{value3, 672}.release();
    word0 = owners370(value3);
    value14 = recordwriters367((frame + 23928u), value81);
    store<U32>(value14, 0, 4428252u);
    value3 = frame + 24556u;
    store<U16>(value3, 0, U32(load<U16>(frame, 7828)));
    value4 = frame + 24576u;
    store<U32>(value4, 0, load<U32>(value8, 16));
    value10 = frame + 24568u;
    store<U64>(value10, 0, load<U64>(value8, 8));
    value6 = frame + 24560u;
    store<U64>(value6, 0, load<U64>(value8, 0));
    value15 = frame + 24596u;
    store<U8>(value15, 0, U32(load<U8>(value7, 16)));
    value16 = frame + 24588u;
    store<U64>(value16, 0, load<U64>(value7, 8));
    value11 = frame + 24580u;
    store<U64>(value11, 0, load<U64>(value7, 0));
    value9 = frame + 24600u;
    store<U64>(value9, 0, load<U64>(value5, 0));
    value17 = frame + 24608u;
    store<U32>(value17, 0, load<U32>(value5, 8));
    store<U32>(value5, 8, 0u);
    store<U64>(value5, 0, 0ull);
    value5 = frame + 24620u;
    store<U64>(value5, 0, load<U64>(value13, 8));
    value86 = load<U64>(value13, 0);
    value75 = frame + 24628u;
    store<F32>(value75, 0, load<F32>(frame, 7900));
    value76 = frame + 24632u;
    store<U32>(value76, 0, load<U32>(frame, 7904));
    value49 = frame + 24612u;
    store<U64>(value49, 0, value86);
    value18 = recordwriters367((frame + 26880u), value14);
    store<U32>(value18, 0, 4428252u);
    value66 = frame + 27508u;
    store<U16>(value66, 0, U32(load<U16>(value3, 0)));
    value44 = frame + 27512u;
    store<U64>(value44, 0, load<U64>(value6, 0));
    value8 = frame + 27520u;
    store<U64>(value8, 0, load<U64>(value10, 0));
    value7 = frame + 27528u;
    store<U32>(value7, 0, load<U32>(value4, 0));
    value45 = frame + 27532u;
    store<U64>(value45, 0, load<U64>(value11, 0));
    value13 = frame + 27540u;
    store<U64>(value13, 0, load<U64>(value16, 0));
    value16 = frame + 27548u;
    store<U8>(value16, 0, U32(load<U8>(value15, 0)));
    value15 = frame + 27552u;
    store<U64>(value15, 0, load<U64>(value9, 0));
    value3 = frame + 27560u;
    store<U32>(value3, 0, load<U32>(value17, 0));
    store<U32>(value17, 0, 0u);
    store<U64>(value9, 0, 0ull);
    value9 = frame + 27572u;
    store<U64>(value9, 0, load<U64>(value5, 0));
    value11 = frame + 27564u;
    store<U64>(value11, 0, load<U64>(value49, 0));
    value49 = frame + 27580u;
    store<F32>(value49, 0, load<F32>(value75, 0));
    value32 = frame + 27584u;
    store<U32>(value32, 0, load<U32>(value76, 0));
    value75 = recordwriters367((frame + 7928u), value18);
    store<U32>(value75, 0, 4428252u);
    store<U16>((frame + 8556u), 0u, U32(load<U16>(value66, 0)));
    value17 = frame + 8560u;
    store<U64>(value17, 0, load<U64>(value44, 0));
    store<U64>((frame + 8568u), 0u, load<U64>(value8, 0));
    store<U32>((frame + 8576u), 0u, load<U32>(value7, 0));
    value10 = frame + 8580u;
    store<U64>(value10, 0, load<U64>(value45, 0));
    store<U64>((frame + 8588u), 0u, load<U64>(value13, 0));
    store<U8>((frame + 8596u), 0u, U32(load<U8>(value16, 0)));
    value5 = frame + 8600u;
    store<U64>(value5, 0, load<U64>(value15, 0));
    store<U32>((frame + 8608u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U64>(value15, 0, 0ull);
    store<U64>((frame + 8620u), 0u, load<U64>(value9, 0));
    value15 = frame + 8612u;
    store<U64>(value15, 0, load<U64>(value11, 0));
    store<F32>((frame + 8628u), 0u, load<F32>(value49, 0));
    store<U32>((frame + 8632u), 0u, load<U32>(value32, 0));
    word0 = owners370(value18);
    textview{frame, 24600}.release();
    word0 = owners370(value14);
    value14 = recordwriters367((frame + 26888u), value75);
    store<U32>(value14, 0, 4428252u);
    value18 = frame + 27516u;
    store<U16>(value18, 0, U32(load<U16>(frame, 8556)));
    value16 = frame + 27536u;
    store<U32>(value16, 0, load<U32>(value17, 16));
    store<U64>(value7, 0, load<U64>(value17, 8));
    store<U64>(value8, 0, load<U64>(value17, 0));
    value11 = frame + 27556u;
    store<U8>(value11, 0, U32(load<U8>(value10, 16)));
    value49 = frame + 27548u;
    store<U64>(value49, 0, load<U64>(value10, 8));
    store<U64>(value13, 0, load<U64>(value10, 0));
    store<U64>(value3, 0, load<U64>(value5, 0));
    value10 = frame + 27568u;
    store<U32>(value10, 0, load<U32>(value5, 8));
    store<U32>(value5, 8, 0u);
    store<U64>(value5, 0, 0ull);
    value5 = frame + 27580u;
    store<U64>(value5, 0, load<U64>(value15, 8));
    value86 = load<U64>(value15, 0);
    value15 = frame + 27588u;
    store<F32>(value15, 0, load<F32>(frame, 8628));
    value66 = frame + 27592u;
    store<U32>(value66, 0, load<U32>(frame, 8632));
    store<U64>(value9, 0, value86);
    value76 = recordwriters367((frame + 8664u), value14);
    store<U32>(value76, 0, 4428252u);
    store<U16>((frame + 9292u), 0u, U32(load<U16>(value18, 0)));
    value17 = frame + 9296u;
    store<U64>(value17, 0, load<U64>(value8, 0));
    store<U64>((frame + 9304u), 0u, load<U64>(value7, 0));
    store<U32>((frame + 9312u), 0u, load<U32>(value16, 0));
    value7 = frame + 9316u;
    store<U64>(value7, 0, load<U64>(value13, 0));
    store<U64>((frame + 9324u), 0u, load<U64>(value49, 0));
    store<U8>((frame + 9332u), 0u, U32(load<U8>(value11, 0)));
    value8 = frame + 9336u;
    store<U64>(value8, 0, load<U64>(value3, 0));
    store<U32>((frame + 9344u), 0u, load<U32>(value10, 0));
    store<U32>(value10, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U64>((frame + 9356u), 0u, load<U64>(value5, 0));
    value13 = frame + 9348u;
    store<U64>(value13, 0, load<U64>(value9, 0));
    store<F32>((frame + 9364u), 0u, load<F32>(value15, 0));
    store<U32>((frame + 9368u), 0u, load<U32>(value66, 0));
    store<U32>(frame, 9376, arg2);
    word0 = owners370(value14);
    store<U32>(frame, 3983, load<U32>(frame, 3975));
    store<U32>(frame, 3980, load<U32>(frame, 3972));
    store<U32>(frame, 3972, 0u);
    store<U32>(frame, 3975, 0u);
    value3 = load<U32>(frame, 3983);
    value5 = load<U32>(frame, 3980);
    store<U32>(frame, 3980, 0u);
    store<U32>(frame, 3983, 0u);
    store<U32>(frame, 3988, value5);
    store<U32>(frame, 3991, value3);
    store<U32>(frame, 3955, load<U32>(frame, 3947));
    store<U32>(frame, 3952, load<U32>(frame, 3944));
    store<U32>(frame, 3947, 0u);
    store<U32>(frame, 3944, 0u);
    store<U32>(value36, 4, (load<U32>(value36, 4) + 2u));
    store<U32>(frame, 23920, 443412u);
    value3 = frame + 23920u;
    owners424((value3 | 4u));
    store<U32>((frame + 24359u), 0u, 0u);
    store<U32>((frame + 24496u), 0u, 0u);
    store<U32>((frame + 24440u), 0u, 0u);
    store<U32>((frame + 24384u), 0u, 0u);
    store<U32>(value4, 0, value36);
    value5 = frame + 24572u;
    value9 = value36 + 16u;
    store<U32>(value5, 0, value9);
    value10 = frame + 24564u;
    store<U32>(value10, 0, value36);
    store<U32>(value6, 0, value9);
    store<U32>(frame, 24356, 0u);
    store<U32>(frame, 24544, 0u);
    store<U64>(frame, 24488, 0ull);
    store<U64>(frame, 24432, 0ull);
    store<U64>(frame, 24376, 0ull);
    store<U32>(frame, 24368, 4294967295u);
    store<U8>(frame, 24365, 0u);
    store<U16>(frame, 24363, 257u);
    store<U32>(frame, 24568, arg2);
    store<U32>(frame, 24556, arg2);
    store<U16>(frame, 24548, 256u);
    store<U32>(frame, 23920, 4428252u);
    value3 = recordwriters367((frame + 26872u), value3);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 24548)));
    store<U32>(value3, 636, load<U32>(frame, 24556));
    store<U32>(value3, 640, load<U32>(value6, 0));
    store<U32>(value3, 644, load<U32>(value10, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value3, 648, load<U32>(frame, 24568));
    store<U32>(value3, 652, load<U32>(value5, 0));
    store<U32>(value3, 656, load<U32>(value4, 0));
    store<U64>(value5, 0, 0ull);
    value49 = recordwriters367((frame + 2360u), value3);
    store<U32>(value49, 0, 4428252u);
    store<U16>(frame, 2988, U32(load<U16>(value3, 628)));
    store<U32>(frame, 2996, load<U32>(value3, 636));
    store<U32>(frame, 3000, load<U32>(value3, 640));
    store<U32>(frame, 3004, load<U32>(value3, 644));
    store<U64>(value3, 640, 0ull);
    store<U32>(frame, 3008, load<U32>(value3, 648));
    store<U32>(frame, 3012, load<U32>(value3, 652));
    store<U32>(frame, 3016, load<U32>(value3, 656));
    store<U64>(value3, 652, 0ull);
    word0 = owners370(value3);
    value3 = load<U32>(value4, 0);
    if (!value3) goto done5;
    value4 = load<U32>(value3, 4);
    store<U32>(value3, 4, (value4 - 1u));
    if (value4) goto done5;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value3);
done5:;
    value3 = load<U32>(frame, 24564);
    if (!value3) goto done6;
    value4 = load<U32>(value3, 4);
    store<U32>(value3, 4, (value4 - 1u));
    if (value4) goto done6;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value3);
done6:;
    word0 = owners370((frame + 23920u));
    store<U32>(frame, 2315, load<U32>(frame, 2307));
    store<U32>(frame, 2312, load<U32>(frame, 2304));
    store<U32>(frame, 2320, load<U32>(frame, 2312));
    store<U32>(frame, 2323, load<U32>(frame, 2315));
    store<U32>(frame, 2304, 0u);
    store<U32>(frame, 2307, 0u);
    store<U32>(frame, 2312, 0u);
    store<U32>(frame, 2315, 0u);
    value3 = load<U32>(frame, 2323);
    value4 = load<U32>(frame, 2320);
    store<U32>(frame, 2320, 0u);
    store<U32>(frame, 2323, 0u);
    store<U32>(frame, 2328, value4);
    store<U32>(frame, 2331, value3);
    if (load<U8>(6277056u, 0)) {
        value3 = load<U32>(6277052u, 0);
        goto done7;
    }
    buffers386((frame + 26872u), 107374582542ull);
    word0 = 6277052u;
    if (!load<U8>(frame, 26876)) {
        store<U32>(frame, 36, 400142u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done9;
    }
    word1 = load<U32>(frame, 26872);
done9:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277056u, 0, 1u);
done7:;
    formatlabel((frame + 2232u), value3, 0ull, 1u);
    store<U8>((frame + 2256u), 0u, 0u);
    store<U8>(frame, 2248, 0u);
    store<U8>(frame, 2244, 0u);
    store<U8>(frame, 2240, 0u);
    value5 = load<U32>(frame, 2236);
    if (!(value5 < 4294967280u)) goto branch11;
    value3 = frame + 2260u;
    value6 = load<U32>(frame, 2232);
    if (value5 >= 11u) {
        value9 = (value5 + 16u) & 4294967280u;
        value4 = newblock(value9);
        store<U32>((frame + 2268u), 0u, (value9 | 2147483648u));
        store<U32>((frame + 2264u), 0u, value5);
        store<U32>(frame, 2260, value4);
        goto done13;
    }
    store<U8>(frame, 2271, value5);
    value4 = value3;
    if (value5) {
    done13:;
        word0 = copymemory(value4, value6, value5);
    }
    store<U8>((value4 + value5), 0u, 0u);
    value9 = frame + 2280u;
    store<U64>(value9, 0, 4719772410523796111ull);
    store<U16>((frame + 2276u), 0u, 0u);
    store<U32>(frame, 2272, 16777215u);
    store<U32>(frame, 2288, (load<U32>((frame + 2264u), 0u)));
    store<U32>(frame, 2291, (load<U32>((frame + 2267u), 0u)));
    value10 = U32(load<U8>(frame, 2271));
    value14 = load<U32>(frame, 2260);
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    store<U32>(frame, 2299, load<U32>(frame, 2291));
    store<U32>(frame, 2296, load<U32>(frame, 2288));
    store<U32>(frame, 2288, 0u);
    store<U32>(frame, 2291, 0u);
    value3 = load<U32>(frame, 2331);
    value4 = load<U32>(frame, 2328);
    store<U32>(frame, 2328, 0u);
    store<U32>(frame, 2331, 0u);
    store<U32>(frame, 2344, value4);
    store<U32>(frame, 2347, value3);
    value3 = load<U32>(frame, 2299);
    value4 = load<U32>(frame, 2296);
    store<U32>(frame, 2296, 0u);
    store<U32>(frame, 2299, 0u);
    store<U32>(frame, 2336, value4);
    store<U32>(frame, 2339, value3);
    store<U8>(frame, 26872, U32(load<U8>(frame, 2352)));
    value3 = recordwriters367((frame + 26880u), value49);
    store<U32>(value3, 0, 4428252u);
    store<U16>(frame, 27508, U32(load<U16>(frame, 2988)));
    store<U64>(frame, 27516, load<U64>(frame, 2996));
    value86 = load<U64>(frame, 3004);
    store<U64>(frame, 3000, 0ull);
    store<U64>(frame, 27524, value86);
    value86 = load<U64>(frame, 3012);
    store<U64>(frame, 3012, 0ull);
    store<U64>(frame, 27532, value86);
    value4 = load<U32>(frame, 2347);
    value5 = load<U32>(frame, 2344);
    store<U32>(frame, 2344, 0u);
    store<U32>(frame, 2347, 0u);
    store<U32>(frame, 23920, value5);
    store<U32>(frame, 23923, value4);
    value4 = load<U32>(frame, 2339);
    value5 = load<U32>(frame, 2336);
    store<U32>(frame, 2339, 0u);
    store<U32>(frame, 2336, 0u);
    store<U32>(frame, 9384, value5);
    store<U32>(frame, 9387, value4);
    store<U8>(frame, 3032, U32(load<U8>(frame, 26872)));
    value66 = recordwriters367((frame + 3040u), value3);
    store<U32>(value66, 0, 4428252u);
    value4 = frame + 3744u;
    store<U32>(value4, 0, 0u);
    value18 = frame + 3740u;
    store<U8>(value18, 0, 0u);
    value15 = frame + 3732u;
    store<U8>(value15, 0, 0u);
    store<U8>((frame + 3728u), 0u, 0u);
    value16 = frame + 3724u;
    store<U8>(value16, 0, 0u);
    value11 = frame + 3720u;
    store<U32>(value11, 0, arg2);
    value44 = frame + 3668u;
    store<U16>(value44, 0, U32(load<U16>(frame, 27508)));
    value45 = frame + 3676u;
    store<U64>(value45, 0, load<U64>(frame, 27516));
    value32 = frame + 3684u;
    store<U64>(value32, 0, load<U64>(frame, 27524));
    value5 = frame + 3692u;
    store<U64>(value5, 0, load<U64>(frame, 27532));
    store<U32>((frame + 3748u), 0u, load<U32>(frame, 23920));
    store<U32>((frame + 3751u), 0u, load<U32>(frame, 23923));
    store<U32>(frame, 3704, arg2);
    store<U64>(frame, 27520, 0ull);
    store<U64>(frame, 27532, 0ull);
    store<U8>((frame + 3884u), 0u, 0u);
    value19 = frame + 3780u;
    store<U8>(value19, 0, 0u);
    value21 = frame + 3776u;
    store<U32>(value21, 0, 1u);
    value22 = frame + 3764u;
    store<U64>(value22, 0, 4719772410523796111ull);
    store<U8>((frame + 3761u), 0u, 0u);
    store<U16>((frame + 3759u), 0u, 0u);
    value6 = frame + 3912u;
    store<U32>(value6, 0, value14);
    value14 = frame + 3908u;
    store<U8>(value14, 0, U32(load<U8>((frame + 2256u), 0u)));
    value25 = frame + 3900u;
    store<U64>(value25, 0, (load<U64>((frame + 2248u), 0u)));
    value20 = frame + 3892u;
    store<U64>(value20, 0, load<U64>(frame, 2240));
    store<U32>((frame + 3919u), 0u, load<U32>(frame, 9387));
    store<U32>((frame + 3916u), 0u, load<U32>(frame, 9384));
    store<U32>(frame, 3755, 4294967040u);
    value26 = frame + 3924u;
    store<U64>(value26, 0, load<U64>(frame, 2272));
    value23 = frame + 3932u;
    store<U64>(value23, 0, load<U64>(value9, 0));
    store<U8>(frame, 3923, value10);
    word0 = owners370(value3);
    value9 = frame + 4016u;
    store<U8>(value9, 0, 0u);
    store<U8>((frame + 4020u), 0u, 0u);
    value10 = frame + 4024u;
    store<U8>(value10, 0, 0u);
    store<U8>((frame + 4019u), 0u, U32(load<U8>((frame + 4007u), 0u)));
    store<U16>((frame + 4021u), 0u, U32(load<U16>(frame, 4002)));
    store<U8>((frame + 4023u), 0u, U32(load<U8>((frame + 4004u), 0u)));
    store<U32>((frame + 4028u), 0u, (load<U32>((frame + 3998u), 0u)));
    store<U32>(frame, 4012, arg2);
    store<U16>(frame, 4017, U32(load<U16>(frame, 4005)));
    store<U32>(frame, 4025, load<U32>(frame, 3995));
    value3 = frame + 4036u;
    store<U32>(value3, 0, 0u);
    value24 = frame + 4032u;
    store<U8>(value24, 0, 0u);
    value27 = frame + 4048u;
    store<U32>(value27, 0, 16777215u);
    store<U16>((frame + 4052u), 0u, 0u);
    value33 = frame + 4056u;
    store<U64>(value33, 0, 4724276010151166607ull);
    store<U32>((frame + 4040u), 0u, load<U32>(frame, 3988));
    store<U32>((frame + 4043u), 0u, load<U32>(frame, 3991));
    store<U8>((frame + 4071u), 0u, U32(load<U8>((frame + 3971u), 0u)));
    store<U8>(frame, 4047, 0u);
    store<U32>(frame, 4064, arg2);
    store<U8>(frame, 4068, 0u);
    store<U32>(frame, 3988, 0u);
    store<U32>(frame, 3991, 0u);
    store<U16>(frame, 4069, U32(load<U16>(frame, 3969)));
    store<U8>(frame, 4072, 0u);
    store<U8>((frame + 4075u), 0u, U32(load<U8>((frame + 3968u), 0u)));
    store<U16>(frame, 4073, U32(load<U16>(frame, 3966)));
    value28 = frame + 4076u;
    store<U8>(value28, 0, 0u);
    store<U32>((frame + 4080u), 0u, (load<U32>((frame + 3962u), 0u)));
    store<U32>(frame, 4077, load<U32>(frame, 3959));
    value29 = frame + 4084u;
    store<U8>(value29, 0, 0u);
    store<U32>(frame, 4088, 0u);
    store<U32>((frame + 4095u), 0u, load<U32>(frame, 3955));
    store<U32>(frame, 4092, load<U32>(frame, 3952));
    store<U8>(frame, 4099, 0u);
    store<U32>(frame, 3955, 0u);
    store<U32>(frame, 3952, 0u);
    value30 = frame + 4108u;
    store<U64>(value30, 0, 4719772410523796111ull);
    store<U16>(frame, 4104, 0u);
    store<U32>(frame, 4100, 16777215u);
    store<U8>(frame, 4128, U32(load<U8>(frame, 3032)));
    value31 = recordwriters367((frame + 4136u), value66);
    store<U32>(value31, 0, 4428252u);
    value86 = load<U64>(value32, 0);
    value87 = load<U64>(value45, 0);
    store<U64>((frame + 3680u), 0u, 0ull);
    value88 = load<U64>(value5, 0);
    store<U64>(value5, 0, 0ull);
    value45 = frame + 4836u;
    store<U8>(value45, 0, U32(load<U8>(value18, 0)));
    value18 = frame + 4828u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U16>(frame, 4764, U32(load<U16>(value44, 0)));
    store<U64>(frame, 4772, value87);
    store<U64>(frame, 4780, value86);
    store<U64>(frame, 4788, value88);
    store<U32>(frame, 4800, load<U32>(frame, 3704));
    store<U16>(frame, 4812, U32(load<U16>((frame + 3716u), 0u)));
    store<U32>(frame, 4816, load<U32>(value11, 0));
    store<U64>(frame, 4820, load<U64>(value16, 0));
    value5 = frame + 4848u;
    value15 = frame + 3752u;
    store<U32>(value5, 0, load<U32>(value15, 0));
    store<U32>(value15, 0, 0u);
    value86 = load<U64>(value4, 0);
    store<U64>(value4, 0, 0ull);
    value16 = frame + 4860u;
    store<U64>(value16, 0, load<U64>(value22, 0));
    store<U64>(frame, 4840, value86);
    store<U64>(frame, 4852, (load<U64>((frame + 3756u), 0u)));
    store<U32>(frame, 4872, load<U32>(value21, 0));
    copydest = copymemory((frame + 4876u), value19, 108u);
    value44 = frame + 5004u;
    store<U8>(value44, 0, U32(load<U8>(value14, 0)));
    value32 = frame + 4996u;
    store<U64>(value32, 0, load<U64>(value25, 0));
    value86 = load<U64>(value6, 0);
    store<U64>(value6, 0, 0ull);
    value4 = frame + 3920u;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 5016u;
    store<U32>(value4, 0, value6);
    value19 = frame + 5028u;
    store<U64>(value19, 0, load<U64>(value23, 0));
    store<U8>(frame, 5232, 0u);
    store<U8>(frame, 5048, 0u);
    store<U32>(frame, 5044, 1u);
    store<U64>(frame, 4988, load<U64>(value20, 0));
    store<U64>(frame, 5008, value86);
    store<U64>(frame, 5020, load<U64>(value26, 0));
    value21 = frame + 5252u;
    store<U32>(value21, 0, load<U32>(frame, 4012));
    value22 = frame + 5272u;
    store<U8>(value22, 0, U32(load<U8>(value24, 0)));
    value25 = frame + 5264u;
    store<U64>(value25, 0, load<U64>(value10, 0));
    value20 = frame + 5256u;
    store<U64>(value20, 0, load<U64>(value9, 0));
    value6 = frame + 5284u;
    value10 = frame + 4044u;
    store<U32>(value6, 0, load<U32>(value10, 0));
    value9 = frame + 5276u;
    store<U64>(value9, 0, load<U64>(value3, 0));
    store<U32>(value10, 0, 0u);
    store<U64>(value3, 0, 0ull);
    value26 = frame + 5296u;
    store<U64>(value26, 0, load<U64>(value33, 0));
    value23 = frame + 5288u;
    store<U64>(value23, 0, load<U64>(value27, 0));
    value24 = frame + 5304u;
    store<U32>(value24, 0, load<U32>(frame, 4064));
    value27 = frame + 5308u;
    store<U64>(value27, 0, load<U64>(frame, 4068));
    value33 = frame + 5316u;
    store<U64>(value33, 0, load<U64>(value28, 0));
    value28 = frame + 5324u;
    store<U8>(value28, 0, U32(load<U8>(value29, 0)));
    value3 = frame + 5328u;
    store<U64>(value3, 0, load<U64>(frame, 4088));
    value10 = frame + 4096u;
    value14 = load<U32>(value10, 0);
    store<U32>(value10, 0, 0u);
    value10 = frame + 5336u;
    store<U32>(value10, 0, value14);
    value29 = frame + 5340u;
    store<U64>(value29, 0, load<U64>(frame, 4100));
    value34 = frame + 5348u;
    store<U64>(value34, 0, load<U64>(value30, 0));
    value30 = frame + 5356u;
    store<U8>(value30, 0, U32(load<U8>(frame, 4116)));
    store<U64>(frame, 4088, 0ull);
    value35 = frame + 5368u;
    store<U8>(value35, 0, U32(load<U8>(frame, 4128)));
    value31 = recordwriters367((frame + 5376u), value31);
    store<U32>(value31, 0, 4428252u);
    value37 = frame + 6004u;
    store<U16>(value37, 0, U32(load<U16>(frame, 4764)));
    value38 = frame + 6012u;
    store<U64>(value38, 0, load<U64>(frame, 4772));
    value39 = frame + 6020u;
    store<U64>(value39, 0, load<U64>(frame, 4780));
    value14 = frame + 6028u;
    store<U64>(value14, 0, load<U64>(frame, 4788));
    value40 = frame + 6040u;
    store<U32>(value40, 0, load<U32>(frame, 4800));
    value41 = frame + 6052u;
    store<U16>(value41, 0, U32(load<U16>(frame, 4812)));
    value42 = frame + 6056u;
    store<U32>(value42, 0, load<U32>(frame, 4816));
    value43 = frame + 6076u;
    store<U8>(value43, 0, U32(load<U8>(value45, 0)));
    value45 = frame + 6068u;
    store<U64>(value45, 0, load<U64>(value18, 0));
    value46 = frame + 6060u;
    store<U64>(value46, 0, load<U64>(frame, 4820));
    store<U64>(frame, 4776, 0ull);
    store<U64>(frame, 4788, 0ull);
    value18 = frame + 6088u;
    store<U32>(value18, 0, load<U32>(value5, 0));
    value15 = frame + 6080u;
    store<U64>(value15, 0, load<U64>(frame, 4840));
    store<U32>(value5, 0, 0u);
    value47 = frame + 6100u;
    store<U64>(value47, 0, load<U64>(value16, 0));
    value16 = frame + 6092u;
    store<U64>(value16, 0, load<U64>(frame, 4852));
    value48 = frame + 6112u;
    store<U32>(value48, 0, load<U32>(frame, 4872));
    store<U64>(frame, 4840, 0ull);
    copydest2 = copymemory((frame + 6116u), copydest, 108u);
    value50 = frame + 6244u;
    store<U8>(value50, 0, U32(load<U8>(value44, 0)));
    value51 = frame + 6236u;
    store<U64>(value51, 0, load<U64>(value32, 0));
    value32 = frame + 6228u;
    store<U64>(value32, 0, load<U64>(frame, 4988));
    value5 = frame + 6248u;
    store<U64>(value5, 0, load<U64>(frame, 5008));
    value44 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 6256u;
    store<U32>(value4, 0, value44);
    value52 = frame + 6260u;
    store<U64>(value52, 0, load<U64>(frame, 5020));
    value53 = frame + 6268u;
    store<U64>(value53, 0, load<U64>(value19, 0));
    value19 = frame + 6284u;
    store<U32>(value19, 0, load<U32>(frame, 5044));
    store<U64>(frame, 5008, 0ull);
    copydest3 = copymemory((frame + 6288u), (frame + 5048u), 188u);
    value44 = recordwriters367((frame + 9408u), value76);
    store<U32>(value44, 0, 4428252u);
    value55 = frame + 10036u;
    store<U16>(value55, 0, U32(load<U16>(frame, 9292)));
    value56 = frame + 10056u;
    store<U32>(value56, 0, load<U32>(value17, 16));
    value57 = frame + 10048u;
    store<U64>(value57, 0, load<U64>(value17, 8));
    value58 = frame + 10040u;
    store<U64>(value58, 0, load<U64>(value17, 0));
    value59 = frame + 10060u;
    store<U64>(value59, 0, load<U64>(value7, 0));
    value60 = frame + 10068u;
    store<U64>(value60, 0, load<U64>(value7, 8));
    value61 = frame + 10076u;
    store<U8>(value61, 0, U32(load<U8>(value7, 16)));
    value7 = frame + 10080u;
    store<U64>(value7, 0, load<U64>(value8, 0));
    value17 = frame + 10088u;
    store<U32>(value17, 0, load<U32>(value8, 8));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    value62 = frame + 10100u;
    store<U64>(value62, 0, load<U64>(value13, 8));
    value86 = load<U64>(value13, 0);
    value63 = frame + 10108u;
    store<F32>(value63, 0, load<F32>(frame, 9364));
    value64 = frame + 10112u;
    store<U32>(value64, 0, load<U32>(frame, 9368));
    value65 = frame + 10160u;
    store<U64>(value65, 0, load<U64>(value25, 0));
    value25 = frame + 10168u;
    store<U8>(value25, 0, U32(load<U8>(value22, 0)));
    value22 = frame + 10092u;
    store<U64>(value22, 0, value86);
    store<U32>(frame, 10120, load<U32>(frame, 9376));
    store<U32>(frame, 10148, load<U32>(value21, 0));
    store<U64>(frame, 10152, load<U64>(value20, 0));
    value8 = frame + 10180u;
    store<U32>(value8, 0, load<U32>(value6, 0));
    value86 = load<U64>(value9, 0);
    store<U64>(value9, 0, 0ull);
    store<U32>(value6, 0, 0u);
    value9 = frame + 10192u;
    store<U64>(value9, 0, load<U64>(value26, 0));
    value21 = frame + 10220u;
    store<U8>(value21, 0, U32(load<U8>(value28, 0)));
    value20 = frame + 10212u;
    store<U64>(value20, 0, load<U64>(value33, 0));
    store<U64>(frame, 10172, value86);
    store<U64>(frame, 10184, load<U64>(value23, 0));
    store<U32>(frame, 10200, load<U32>(value24, 0));
    store<U64>(frame, 10204, load<U64>(value27, 0));
    value6 = frame + 10232u;
    store<U32>(value6, 0, load<U32>(value10, 0));
    store<U64>(frame, 10224, load<U64>(value3, 0));
    store<U32>(value10, 0, 0u);
    store<U64>(value3, 0, 0ull);
    value10 = frame + 10244u;
    store<U64>(value10, 0, load<U64>(value34, 0));
    store<U64>(frame, 10236, load<U64>(value29, 0));
    store<U8>(frame, 10252, U32(load<U8>(value30, 0)));
    store<U8>(frame, 10264, U32(load<U8>(value35, 0)));
    value26 = recordwriters367((frame + 10272u), value31);
    store<U32>(value26, 0, 4428252u);
    value86 = load<U64>(value39, 0);
    value87 = load<U64>(value38, 0);
    store<U64>((frame + 6016u), 0u, 0ull);
    value88 = load<U64>(value14, 0);
    store<U64>(value14, 0, 0ull);
    value14 = frame + 10972u;
    store<U8>(value14, 0, U32(load<U8>(value43, 0)));
    value23 = frame + 10964u;
    store<U64>(value23, 0, load<U64>(value45, 0));
    store<U16>(frame, 10900, U32(load<U16>(value37, 0)));
    store<U64>(frame, 10908, value87);
    store<U64>(frame, 10916, value86);
    store<U64>(frame, 10924, value88);
    store<U32>(frame, 10936, load<U32>(value40, 0));
    store<U16>(frame, 10948, U32(load<U16>(value41, 0)));
    store<U32>(frame, 10952, load<U32>(value42, 0));
    store<U64>(frame, 10956, load<U64>(value46, 0));
    value3 = frame + 10984u;
    store<U32>(value3, 0, load<U32>(value18, 0));
    store<U32>(value18, 0, 0u);
    value86 = load<U64>(value15, 0);
    store<U64>(value15, 0, 0ull);
    value18 = frame + 10996u;
    store<U64>(value18, 0, load<U64>(value47, 0));
    store<U64>(frame, 10976, value86);
    store<U64>(frame, 10988, load<U64>(value16, 0));
    store<U32>(frame, 11008, load<U32>(value48, 0));
    copydest4 = copymemory((frame + 11012u), copydest2, 108u);
    value16 = frame + 11140u;
    store<U8>(value16, 0, U32(load<U8>(value50, 0)));
    value11 = frame + 11132u;
    store<U64>(value11, 0, load<U64>(value51, 0));
    value86 = load<U64>(value5, 0);
    store<U64>(value5, 0, 0ull);
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 11152u;
    store<U32>(value4, 0, value5);
    value24 = frame + 11164u;
    store<U64>(value24, 0, load<U64>(value53, 0));
    store<U64>(frame, 11124, load<U64>(value32, 0));
    store<U64>(frame, 11144, value86);
    store<U64>(frame, 11156, load<U64>(value52, 0));
    store<U32>(frame, 11180, load<U32>(value19, 0));
    copydest5 = copymemory((frame + 11184u), copydest3, 188u);
    store<U8>(frame, 11528, 0u);
    store<U8>(frame, 11384, 0u);
    store<U32>(frame, 11380, 1u);
    value45 = recordwriters367((frame + 11560u), value44);
    store<U32>(value45, 0, 4428252u);
    value19 = frame + 12188u;
    store<U16>(value19, 0, U32(load<U16>(value55, 0)));
    value27 = frame + 12192u;
    store<U64>(value27, 0, load<U64>(value58, 0));
    value33 = frame + 12200u;
    store<U64>(value33, 0, load<U64>(value57, 0));
    value28 = frame + 12208u;
    store<U32>(value28, 0, load<U32>(value56, 0));
    value29 = frame + 12212u;
    store<U64>(value29, 0, load<U64>(value59, 0));
    value30 = frame + 12220u;
    store<U64>(value30, 0, load<U64>(value60, 0));
    value31 = frame + 12228u;
    store<U8>(value31, 0, U32(load<U8>(value61, 0)));
    value5 = frame + 12232u;
    store<U64>(value5, 0, load<U64>(value7, 0));
    value13 = frame + 12240u;
    store<U32>(value13, 0, load<U32>(value17, 0));
    store<U32>(value17, 0, 0u);
    store<U64>(value7, 0, 0ull);
    value17 = frame + 12252u;
    store<U64>(value17, 0, load<U64>(value62, 0));
    value34 = frame + 12244u;
    store<U64>(value34, 0, load<U64>(value22, 0));
    value22 = frame + 12260u;
    store<F32>(value22, 0, load<F32>(value63, 0));
    value35 = frame + 12264u;
    store<U32>(value35, 0, load<U32>(value64, 0));
    value37 = frame + 12320u;
    store<U8>(value37, 0, U32(load<U8>(value25, 0)));
    value25 = frame + 12312u;
    store<U64>(value25, 0, load<U64>(value65, 0));
    store<U32>(frame, 12272, load<U32>(frame, 10120));
    store<U8>(frame, 12280, U32(load<U8>(frame, 10128)));
    store<U32>(frame, 12300, load<U32>(frame, 10148));
    store<U64>(frame, 12304, load<U64>(frame, 10152));
    value7 = frame + 12332u;
    store<U32>(value7, 0, load<U32>(value8, 0));
    store<U32>(value8, 0, 0u);
    value38 = frame + 12344u;
    store<U64>(value38, 0, load<U64>(value9, 0));
    value39 = frame + 12364u;
    store<U64>(value39, 0, load<U64>(value20, 0));
    value20 = frame + 12372u;
    store<U8>(value20, 0, U32(load<U8>(value21, 0)));
    value8 = frame + 12384u;
    store<U32>(value8, 0, load<U32>(value6, 0));
    store<U64>(frame, 12324, load<U64>(frame, 10172));
    store<U64>(frame, 10172, 0ull);
    store<U64>(frame, 12336, load<U64>(frame, 10184));
    store<U32>(frame, 12352, load<U32>(frame, 10200));
    store<U64>(frame, 12356, load<U64>(frame, 10204));
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 12376, load<U64>(frame, 10224));
    store<U64>(frame, 10224, 0ull);
    value21 = frame + 12396u;
    store<U64>(value21, 0, load<U64>(value10, 0));
    store<U64>(frame, 12388, load<U64>(frame, 10236));
    store<U8>(frame, 12404, U32(load<U8>(frame, 10252)));
    store<U8>(frame, 12416, U32(load<U8>(frame, 10264)));
    value10 = recordwriters367((frame + 12424u), value26);
    store<U32>(value10, 0, 4428252u);
    store<U16>(frame, 13052, U32(load<U16>(frame, 10900)));
    store<U32>(frame, 13060, load<U32>(frame, 10908));
    store<U32>(frame, 13064, load<U32>(frame, 10912));
    value6 = load<U32>(frame, 10916);
    store<U64>(frame, 10912, 0ull);
    store<U32>(frame, 13068, value6);
    store<U32>(frame, 13072, load<U32>(frame, 10920));
    store<U32>(frame, 13076, load<U32>(frame, 10924));
    value6 = load<U32>(frame, 10928);
    store<U64>(frame, 10924, 0ull);
    store<U32>(frame, 13080, value6);
    store<U32>(frame, 13088, load<U32>(frame, 10936));
    store<U16>(frame, 13100, U32(load<U16>(frame, 10948)));
    store<U32>(frame, 13104, load<U32>(frame, 10952));
    value26 = frame + 13124u;
    store<U8>(value26, 0, U32(load<U8>(value14, 0)));
    value14 = frame + 13116u;
    store<U64>(value14, 0, load<U64>(value23, 0));
    store<U64>(frame, 13108, load<U64>(frame, 10956));
    value6 = frame + 13136u;
    store<U32>(value6, 0, load<U32>(value3, 0));
    store<U64>(frame, 13128, load<U64>(frame, 10976));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 10976, 0ull);
    value23 = frame + 13148u;
    store<U64>(value23, 0, load<U64>(value18, 0));
    store<U64>(frame, 13140, load<U64>(frame, 10988));
    store<U32>(frame, 13160, load<U32>(frame, 11008));
    copydest6 = copymemory((frame + 13164u), copydest4, 108u);
    value40 = frame + 13292u;
    store<U8>(value40, 0, U32(load<U8>(value16, 0)));
    value16 = frame + 13284u;
    store<U64>(value16, 0, load<U64>(value11, 0));
    value9 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value3 = frame + 13304u;
    store<U32>(value3, 0, value9);
    value11 = frame + 13316u;
    store<U64>(value11, 0, load<U64>(value24, 0));
    store<U64>(frame, 13276, load<U64>(frame, 11124));
    value86 = load<U64>(frame, 11144);
    store<U64>(frame, 11144, 0ull);
    store<U64>(frame, 13296, value86);
    store<U64>(frame, 13308, load<U64>(frame, 11156));
    store<U32>(frame, 13332, load<U32>(frame, 11180));
    copydest7 = copymemory((frame + 13336u), copydest5, 188u);
    store<U32>(frame, 13532, load<U32>(frame, 11380));
    copydest8 = copymemory((frame + 13536u), (frame + 11384u), 148u);
    value18 = recordwriters367((frame + 23944u), value45);
    store<U32>(value18, 0, 4428252u);
    value41 = frame + 24572u;
    store<U16>(value41, 0, U32(load<U16>(value19, 0)));
    value19 = frame + 24576u;
    store<U64>(value19, 0, load<U64>(value27, 0));
    value27 = frame + 24584u;
    store<U64>(value27, 0, load<U64>(value33, 0));
    value33 = frame + 24592u;
    store<U32>(value33, 0, load<U32>(value28, 0));
    value28 = frame + 24596u;
    store<U64>(value28, 0, load<U64>(value29, 0));
    value29 = frame + 24604u;
    store<U64>(value29, 0, load<U64>(value30, 0));
    value30 = frame + 24612u;
    store<U8>(value30, 0, U32(load<U8>(value31, 0)));
    value4 = frame + 24616u;
    store<U64>(value4, 0, load<U64>(value5, 0));
    value9 = frame + 24624u;
    store<U32>(value9, 0, load<U32>(value13, 0));
    store<U32>(value13, 0, 0u);
    store<U64>(value5, 0, 0ull);
    value13 = frame + 24636u;
    store<U64>(value13, 0, load<U64>(value17, 0));
    value31 = frame + 24628u;
    store<U64>(value31, 0, load<U64>(value34, 0));
    value34 = frame + 24644u;
    store<F32>(value34, 0, load<F32>(value22, 0));
    value22 = frame + 24648u;
    store<U32>(value22, 0, load<U32>(value35, 0));
    value35 = frame + 24704u;
    store<U8>(value35, 0, U32(load<U8>(value37, 0)));
    value37 = frame + 24696u;
    store<U64>(value37, 0, load<U64>(value25, 0));
    store<U32>(frame, 24656, load<U32>(frame, 12272));
    store<U8>(frame, 24664, U32(load<U8>(frame, 12280)));
    store<U32>(frame, 24684, load<U32>(frame, 12300));
    store<U64>(frame, 24688, load<U64>(frame, 12304));
    value5 = frame + 24716u;
    store<U32>(value5, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, 0u);
    value25 = frame + 24728u;
    store<U64>(value25, 0, load<U64>(value38, 0));
    value38 = frame + 24748u;
    store<U64>(value38, 0, load<U64>(value39, 0));
    value39 = frame + 24756u;
    store<U8>(value39, 0, U32(load<U8>(value20, 0)));
    value7 = frame + 24768u;
    store<U32>(value7, 0, load<U32>(value8, 0));
    store<U64>(frame, 24708, load<U64>(frame, 12324));
    store<U64>(frame, 12324, 0ull);
    store<U64>(frame, 24720, load<U64>(frame, 12336));
    store<U32>(frame, 24736, load<U32>(frame, 12352));
    store<U64>(frame, 24740, load<U64>(frame, 12356));
    store<U32>(value8, 0, 0u);
    store<U64>(frame, 24760, load<U64>(frame, 12376));
    store<U64>(frame, 12376, 0ull);
    value20 = frame + 24780u;
    store<U64>(value20, 0, load<U64>(value21, 0));
    store<U64>(frame, 24772, load<U64>(frame, 12388));
    store<U8>(frame, 24788, U32(load<U8>(frame, 12404)));
    store<U8>(frame, 24800, U32(load<U8>(frame, 12416)));
    value21 = recordwriters367((frame + 24808u), value10);
    store<U32>(value21, 0, 4428252u);
    store<U16>(frame, 25436, U32(load<U16>(frame, 13052)));
    store<U32>(frame, 25444, load<U32>(frame, 13060));
    store<U32>(frame, 25448, load<U32>(frame, 13064));
    value8 = load<U32>(frame, 13068);
    store<U64>(frame, 13064, 0ull);
    store<U32>(frame, 25452, value8);
    store<U32>(frame, 25456, load<U32>(frame, 13072));
    store<U32>(frame, 25460, load<U32>(frame, 13076));
    value8 = load<U32>(frame, 13080);
    store<U64>(frame, 13076, 0ull);
    store<U32>(frame, 25464, value8);
    store<U32>(frame, 25472, load<U32>(frame, 13088));
    store<U16>(frame, 25484, U32(load<U16>(frame, 13100)));
    store<U32>(frame, 25488, load<U32>(frame, 13104));
    value42 = frame + 25508u;
    store<U8>(value42, 0, U32(load<U8>(value26, 0)));
    value26 = frame + 25500u;
    store<U64>(value26, 0, load<U64>(value14, 0));
    store<U64>(frame, 25492, load<U64>(frame, 13108));
    value8 = frame + 25520u;
    store<U32>(value8, 0, load<U32>(value6, 0));
    store<U64>(frame, 25512, load<U64>(frame, 13128));
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 13128, 0ull);
    value43 = frame + 25532u;
    store<U64>(value43, 0, load<U64>(value23, 0));
    store<U64>(frame, 25524, load<U64>(frame, 13140));
    store<U32>(frame, 25544, load<U32>(frame, 13160));
    copydest9 = copymemory((frame + 25548u), copydest6, 108u);
    value46 = frame + 25676u;
    store<U8>(value46, 0, U32(load<U8>(value40, 0)));
    value40 = frame + 25668u;
    store<U64>(value40, 0, load<U64>(value16, 0));
    value6 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    value3 = frame + 25688u;
    store<U32>(value3, 0, value6);
    value47 = frame + 25700u;
    store<U64>(value47, 0, load<U64>(value11, 0));
    store<U64>(frame, 25660, load<U64>(frame, 13276));
    value86 = load<U64>(frame, 13296);
    store<U64>(frame, 13296, 0ull);
    store<U64>(frame, 25680, value86);
    store<U64>(frame, 25692, load<U64>(frame, 13308));
    store<U32>(frame, 25716, load<U32>(frame, 13332));
    copydest10 = copymemory((frame + 25720u), copydest7, 188u);
    store<U32>(frame, 25916, load<U32>(frame, 13532));
    copydest11 = copymemory((frame + 25920u), copydest8, 148u);
    value15 = recordwriters367((frame + 26896u), value18);
    store<U32>(value15, 0, 4428252u);
    value48 = frame + 27524u;
    store<U16>(value48, 0, U32(load<U16>(value41, 0)));
    value41 = frame + 27528u;
    store<U64>(value41, 0, load<U64>(value19, 0));
    value19 = frame + 27536u;
    store<U64>(value19, 0, load<U64>(value27, 0));
    value27 = frame + 27544u;
    store<U32>(value27, 0, load<U32>(value33, 0));
    value33 = frame + 27548u;
    store<U64>(value33, 0, load<U64>(value28, 0));
    value28 = frame + 27556u;
    store<U64>(value28, 0, load<U64>(value29, 0));
    value29 = frame + 27564u;
    store<U8>(value29, 0, U32(load<U8>(value30, 0)));
    value6 = frame + 27568u;
    store<U64>(value6, 0, load<U64>(value4, 0));
    value17 = frame + 27576u;
    store<U32>(value17, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, 0u);
    store<U64>(value4, 0, 0ull);
    value4 = frame + 27588u;
    store<U64>(value4, 0, load<U64>(value13, 0));
    value9 = frame + 27580u;
    store<U64>(value9, 0, load<U64>(value31, 0));
    value30 = frame + 27596u;
    store<F32>(value30, 0, load<F32>(value34, 0));
    value31 = frame + 27600u;
    store<U32>(value31, 0, load<U32>(value22, 0));
    value22 = frame + 27656u;
    store<U8>(value22, 0, U32(load<U8>(value35, 0)));
    value34 = frame + 27648u;
    store<U64>(value34, 0, load<U64>(value37, 0));
    store<U32>(frame, 27608, load<U32>(frame, 24656));
    store<U8>(frame, 27616, U32(load<U8>(frame, 24664)));
    store<U32>(frame, 27636, load<U32>(frame, 24684));
    store<U64>(frame, 27640, load<U64>(frame, 24688));
    value10 = frame + 27668u;
    store<U32>(value10, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    value5 = frame + 27680u;
    store<U64>(value5, 0, load<U64>(value25, 0));
    value25 = frame + 27700u;
    store<U64>(value25, 0, load<U64>(value38, 0));
    value35 = frame + 27708u;
    store<U8>(value35, 0, U32(load<U8>(value39, 0)));
    value14 = frame + 27720u;
    store<U32>(value14, 0, load<U32>(value7, 0));
    store<U64>(frame, 27660, load<U64>(frame, 24708));
    store<U64>(frame, 24708, 0ull);
    store<U64>(frame, 27672, load<U64>(frame, 24720));
    store<U32>(frame, 27688, load<U32>(frame, 24736));
    store<U64>(frame, 27692, load<U64>(frame, 24740));
    store<U32>(value7, 0, 0u);
    store<U64>(frame, 27712, load<U64>(frame, 24760));
    store<U64>(frame, 24760, 0ull);
    value37 = frame + 27732u;
    store<U64>(value37, 0, load<U64>(value20, 0));
    store<U64>(frame, 27724, load<U64>(frame, 24772));
    store<U8>(frame, 27740, U32(load<U8>(frame, 24788)));
    store<U8>(frame, 27752, U32(load<U8>(frame, 24800)));
    value20 = recordwriters367((frame + 27760u), value21);
    store<U32>(value20, 0, 4428252u);
    store<U16>(frame, 28388, U32(load<U16>(frame, 25436)));
    store<U32>(frame, 28396, load<U32>(frame, 25444));
    store<U32>(frame, 28400, load<U32>(frame, 25448));
    value7 = load<U32>(frame, 25452);
    store<U64>(frame, 25448, 0ull);
    store<U32>(frame, 28404, value7);
    store<U32>(frame, 28408, load<U32>(frame, 25456));
    store<U32>(frame, 28412, load<U32>(frame, 25460));
    value7 = load<U32>(frame, 25464);
    store<U64>(frame, 25460, 0ull);
    store<U32>(frame, 28416, value7);
    store<U32>(frame, 28424, load<U32>(frame, 25472));
    store<U16>(frame, 28436, U32(load<U16>(frame, 25484)));
    store<U32>(frame, 28440, load<U32>(frame, 25488));
    value38 = frame + 28460u;
    store<U8>(value38, 0, U32(load<U8>(value42, 0)));
    value39 = frame + 28452u;
    store<U64>(value39, 0, load<U64>(value26, 0));
    store<U64>(frame, 28444, load<U64>(frame, 25492));
    value16 = frame + 28472u;
    store<U32>(value16, 0, load<U32>(value8, 0));
    store<U64>(frame, 28464, load<U64>(frame, 25512));
    store<U32>(value8, 0, 0u);
    store<U64>(frame, 25512, 0ull);
    value8 = frame + 28484u;
    store<U64>(value8, 0, load<U64>(value43, 0));
    store<U64>(frame, 28476, load<U64>(frame, 25524));
    store<U32>(frame, 28496, load<U32>(frame, 25544));
    copydest12 = copymemory((frame + 28500u), copydest9, 108u);
    value23 = frame + 28628u;
    store<U8>(value23, 0, U32(load<U8>(value46, 0)));
    value42 = frame + 28620u;
    store<U64>(value42, 0, load<U64>(value40, 0));
    value7 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    value11 = frame + 28640u;
    store<U32>(value11, 0, value7);
    value40 = frame + 28652u;
    store<U64>(value40, 0, load<U64>(value47, 0));
    store<U64>(frame, 28612, load<U64>(frame, 25660));
    value86 = load<U64>(frame, 25680);
    store<U64>(frame, 25680, 0ull);
    store<U64>(frame, 28632, value86);
    store<U64>(frame, 28644, load<U64>(frame, 25692));
    store<U32>(frame, 28668, load<U32>(frame, 25716));
    copydest13 = copymemory((frame + 28672u), copydest10, 188u);
    store<U32>(frame, 28868, load<U32>(frame, 25916));
    copydest14 = copymemory((frame + 28872u), copydest11, 148u);
    value32 = recordwriters367((frame + 13720u), value15);
    store<U32>(value32, 0, 4428252u);
    store<U16>((frame + 14348u), 0u, U32(load<U16>(value48, 0)));
    value7 = frame + 14352u;
    store<U64>(value7, 0, load<U64>(value41, 0));
    store<U64>((frame + 14360u), 0u, load<U64>(value19, 0));
    store<U32>((frame + 14368u), 0u, load<U32>(value27, 0));
    value13 = frame + 14372u;
    store<U64>(value13, 0, load<U64>(value33, 0));
    store<U64>((frame + 14380u), 0u, load<U64>(value28, 0));
    store<U8>((frame + 14388u), 0u, U32(load<U8>(value29, 0)));
    value3 = frame + 14392u;
    store<U64>(value3, 0, load<U64>(value6, 0));
    store<U32>((frame + 14400u), 0u, load<U32>(value17, 0));
    store<U32>(value17, 0, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((frame + 14412u), 0u, load<U64>(value4, 0));
    value19 = frame + 14404u;
    store<U64>(value19, 0, load<U64>(value9, 0));
    store<F32>((frame + 14420u), 0u, load<F32>(value30, 0));
    store<U32>((frame + 14424u), 0u, load<U32>(value31, 0));
    store<U32>((frame + 14432u), 0u, load<U32>(frame, 27608));
    store<U8>((frame + 14440u), 0u, U32(load<U8>(frame, 27616)));
    store<U32>((frame + 14460u), 0u, load<U32>(frame, 27636));
    store<U8>((frame + 14480u), 0u, U32(load<U8>(value22, 0)));
    store<U64>((frame + 14472u), 0u, load<U64>(value34, 0));
    value9 = frame + 14464u;
    store<U64>(value9, 0, load<U64>(frame, 27640));
    store<U32>((frame + 14492u), 0u, load<U32>(value10, 0));
    value4 = frame + 14484u;
    store<U64>(value4, 0, load<U64>(frame, 27660));
    store<U32>(value10, 0, 0u);
    value21 = frame + 14496u;
    store<U64>(value21, 0, load<U64>(frame, 27672));
    store<U64>((frame + 14504u), 0u, load<U64>(value5, 0));
    store<U32>((frame + 14512u), 0u, load<U32>(frame, 27688));
    value17 = frame + 14516u;
    store<U64>(value17, 0, load<U64>(frame, 27692));
    store<U64>((frame + 14524u), 0u, load<U64>(value25, 0));
    store<U8>((frame + 14532u), 0u, U32(load<U8>(value35, 0)));
    store<U32>((frame + 14544u), 0u, load<U32>(value14, 0));
    value5 = frame + 14536u;
    store<U64>(value5, 0, load<U64>(frame, 27712));
    store<U64>(frame, 27660, 0ull);
    store<U32>(value14, 0, 0u);
    store<U64>(frame, 27712, 0ull);
    store<U64>((frame + 14556u), 0u, load<U64>(value37, 0));
    value22 = frame + 14548u;
    store<U64>(value22, 0, load<U64>(frame, 27724));
    store<U8>((frame + 14564u), 0u, U32(load<U8>(frame, 27740)));
    store<U8>((frame + 14576u), 0u, U32(load<U8>(frame, 27752)));
    value20 = recordwriters367((frame + 14584u), value20);
    store<U32>(value20, 0, 4428252u);
    store<U16>((frame + 15212u), 0u, U32(load<U16>(frame, 28388)));
    store<U32>((frame + 15220u), 0u, load<U32>(frame, 28396));
    store<U32>((frame + 15224u), 0u, load<U32>(frame, 28400));
    store<U32>((frame + 15228u), 0u, load<U32>(frame, 28404));
    store<U32>((frame + 15232u), 0u, load<U32>(frame, 28408));
    store<U32>((frame + 15236u), 0u, load<U32>(frame, 28412));
    store<U32>((frame + 15240u), 0u, load<U32>(frame, 28416));
    store<U64>(frame, 28400, 0ull);
    store<U64>(frame, 28412, 0ull);
    store<U32>((frame + 15248u), 0u, load<U32>(frame, 28424));
    store<U16>((frame + 15260u), 0u, U32(load<U16>(frame, 28436)));
    store<U32>((frame + 15264u), 0u, load<U32>(frame, 28440));
    store<U8>((frame + 15284u), 0u, U32(load<U8>(value38, 0)));
    store<U64>((frame + 15276u), 0u, load<U64>(value39, 0));
    value10 = frame + 15268u;
    store<U64>(value10, 0, load<U64>(frame, 28444));
    store<U32>((frame + 15296u), 0u, load<U32>(value16, 0));
    value6 = frame + 15288u;
    store<U64>(value6, 0, load<U64>(frame, 28464));
    store<U32>(value16, 0, 0u);
    store<U64>(frame, 28464, 0ull);
    store<U64>((frame + 15308u), 0u, load<U64>(value8, 0));
    value16 = frame + 15300u;
    store<U64>(value16, 0, load<U64>(frame, 28476));
    store<U32>((frame + 15320u), 0u, load<U32>(frame, 28496));
    copydest15 = copymemory((frame + 15324u), copydest12, 108u);
    store<U8>((frame + 15452u), 0u, U32(load<U8>(value23, 0)));
    store<U64>((frame + 15444u), 0u, load<U64>(value42, 0));
    value14 = frame + 15436u;
    store<U64>(value14, 0, load<U64>(frame, 28612));
    value8 = frame + 15456u;
    store<U64>(value8, 0, load<U64>(frame, 28632));
    value25 = load<U32>(value11, 0);
    store<U32>(value11, 0, 0u);
    store<U32>((frame + 15464u), 0u, value25);
    value11 = frame + 15468u;
    store<U64>(value11, 0, load<U64>(frame, 28644));
    store<U64>((frame + 15476u), 0u, load<U64>(value40, 0));
    store<U32>((frame + 15492u), 0u, load<U32>(frame, 28668));
    store<U64>(frame, 28632, 0ull);
    copydest16 = copymemory((frame + 15496u), copydest13, 188u);
    store<U32>((frame + 15692u), 0u, load<U32>(frame, 28868));
    copydest17 = copymemory((frame + 15696u), copydest14, 148u);
    indirect704((frame + 27632u));
    textview{frame, 27568}.release();
    word0 = owners370(value15);
    indirect704((frame + 24680u));
    textview{frame, 24616}.release();
    word0 = owners370(value18);
    value25 = recordwriters367((frame + 23952u), value32);
    store<U32>(value25, 0, 4428252u);
    value15 = frame + 24580u;
    store<U16>(value15, 0, U32(load<U16>(frame, 14348)));
    value27 = frame + 24600u;
    store<U32>(value27, 0, load<U32>(value7, 16));
    value33 = frame + 24592u;
    store<U64>(value33, 0, load<U64>(value7, 8));
    value28 = frame + 24584u;
    store<U64>(value28, 0, load<U64>(value7, 0));
    value29 = frame + 24620u;
    store<U8>(value29, 0, U32(load<U8>(value13, 16)));
    value30 = frame + 24612u;
    store<U64>(value30, 0, load<U64>(value13, 8));
    value31 = frame + 24604u;
    store<U64>(value31, 0, load<U64>(value13, 0));
    value7 = frame + 24632u;
    store<U32>(value7, 0, load<U32>(value3, 8));
    value13 = frame + 24624u;
    store<U64>(value13, 0, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    value86 = load<U64>(value19, 8);
    value87 = load<U64>(value19, 0);
    value19 = frame + 24692u;
    store<U32>(value19, 0, load<U32>(frame, 14460));
    value34 = frame + 24672u;
    store<U8>(value34, 0, U32(load<U8>(frame, 14440)));
    value35 = frame + 24664u;
    store<U32>(value35, 0, load<U32>(frame, 14432));
    value37 = frame + 24656u;
    store<U32>(value37, 0, load<U32>(frame, 14424));
    value38 = frame + 24652u;
    store<F32>(value38, 0, load<F32>(frame, 14420));
    value39 = frame + 24644u;
    store<U64>(value39, 0, value86);
    value40 = frame + 24636u;
    store<U64>(value40, 0, value87);
    value41 = frame + 24696u;
    store<U64>(value41, 0, load<U64>(value9, 0));
    value42 = frame + 24704u;
    store<U64>(value42, 0, load<U64>(value9, 8));
    value43 = frame + 24712u;
    store<U8>(value43, 0, U32(load<U8>(value9, 16)));
    value3 = frame + 24724u;
    store<U32>(value3, 0, load<U32>(value4, 8));
    value9 = frame + 24716u;
    store<U64>(value9, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    value86 = load<U64>(value21, 8);
    value87 = load<U64>(value21, 0);
    value21 = frame + 24744u;
    store<U32>(value21, 0, load<U32>(frame, 14512));
    value46 = frame + 24736u;
    store<U64>(value46, 0, value86);
    value47 = frame + 24728u;
    store<U64>(value47, 0, value87);
    value48 = frame + 24748u;
    store<U64>(value48, 0, load<U64>(value17, 0));
    value50 = frame + 24756u;
    store<U64>(value50, 0, load<U64>(value17, 8));
    value51 = frame + 24764u;
    store<U8>(value51, 0, U32(load<U8>(value17, 16)));
    value4 = frame + 24768u;
    store<U64>(value4, 0, load<U64>(value5, 0));
    value17 = frame + 24776u;
    store<U32>(value17, 0, load<U32>(value5, 8));
    store<U32>(value5, 8, 0u);
    store<U64>(value5, 0, 0ull);
    value52 = frame + 24788u;
    store<U64>(value52, 0, load<U64>(value22, 8));
    value53 = frame + 24780u;
    store<U64>(value53, 0, load<U64>(value22, 0));
    value22 = frame + 24796u;
    store<U8>(value22, 0, U32(load<U8>(frame, 14564)));
    value54 = frame + 24808u;
    store<U8>(value54, 0, U32(load<U8>(frame, 14576)));
    value20 = recordwriters367((frame + 24816u), value20);
    store<U32>(value20, 0, 4428252u);
    value55 = frame + 25444u;
    store<U16>(value55, 0, U32(load<U16>(frame, 15212)));
    value56 = frame + 25452u;
    store<U64>(value56, 0, load<U64>(frame, 15220));
    value57 = frame + 25460u;
    store<U64>(value57, 0, load<U64>(frame, 15228));
    value5 = frame + 25468u;
    store<U64>(value5, 0, load<U64>(frame, 15236));
    value58 = frame + 25480u;
    store<U32>(value58, 0, load<U32>(frame, 15248));
    value59 = frame + 25492u;
    store<U16>(value59, 0, U32(load<U16>(frame, 15260)));
    value60 = frame + 25496u;
    store<U32>(value60, 0, load<U32>(frame, 15264));
    store<U64>(frame, 15224, 0ull);
    store<U64>(frame, 15236, 0ull);
    value61 = frame + 25516u;
    store<U8>(value61, 0, U32(load<U8>(value10, 16)));
    value62 = frame + 25508u;
    store<U64>(value62, 0, load<U64>(value10, 8));
    value63 = frame + 25500u;
    store<U64>(value63, 0, load<U64>(value10, 0));
    value10 = frame + 25528u;
    store<U32>(value10, 0, load<U32>(value6, 8));
    value18 = frame + 25520u;
    store<U64>(value18, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    value64 = frame + 25540u;
    store<U64>(value64, 0, load<U64>(value16, 8));
    value65 = frame + 25532u;
    store<U64>(value65, 0, load<U64>(value16, 0));
    value67 = frame + 25552u;
    store<U32>(value67, 0, load<U32>(frame, 15320));
    copydest18 = copymemory((frame + 25556u), copydest15, 108u);
    value68 = frame + 25684u;
    store<U8>(value68, 0, U32(load<U8>(value14, 16)));
    value69 = frame + 25676u;
    store<U64>(value69, 0, load<U64>(value14, 8));
    value70 = frame + 25668u;
    store<U64>(value70, 0, load<U64>(value14, 0));
    value6 = frame + 25696u;
    store<U32>(value6, 0, load<U32>(value8, 8));
    value14 = frame + 25688u;
    store<U64>(value14, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value71 = frame + 25708u;
    store<U64>(value71, 0, load<U64>(value11, 8));
    value72 = frame + 25700u;
    store<U64>(value72, 0, load<U64>(value11, 0));
    value73 = frame + 25724u;
    store<U32>(value73, 0, load<U32>(frame, 15492));
    copydest19 = copymemory((frame + 25728u), copydest16, 188u);
    value74 = frame + 25924u;
    store<U32>(value74, 0, load<U32>(frame, 15692));
    copydest20 = copymemory((frame + 25928u), copydest17, 148u);
    value16 = recordwriters367((frame + 26904u), value25);
    store<U32>(value16, 0, 4428252u);
    value77 = frame + 27532u;
    store<U16>(value77, 0, U32(load<U16>(value15, 0)));
    value78 = frame + 27536u;
    store<U64>(value78, 0, load<U64>(value28, 0));
    value28 = frame + 27544u;
    store<U64>(value28, 0, load<U64>(value33, 0));
    value33 = frame + 27552u;
    store<U32>(value33, 0, load<U32>(value27, 0));
    value27 = frame + 27556u;
    store<U64>(value27, 0, load<U64>(value31, 0));
    value31 = frame + 27564u;
    store<U64>(value31, 0, load<U64>(value30, 0));
    value30 = frame + 27572u;
    store<U8>(value30, 0, U32(load<U8>(value29, 0)));
    value8 = frame + 27576u;
    store<U64>(value8, 0, load<U64>(value13, 0));
    value15 = frame + 27584u;
    store<U32>(value15, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, 0u);
    store<U64>(value13, 0, 0ull);
    value29 = frame + 27596u;
    store<U64>(value29, 0, load<U64>(value39, 0));
    value39 = frame + 27588u;
    store<U64>(value39, 0, load<U64>(value40, 0));
    value40 = frame + 27604u;
    store<F32>(value40, 0, load<F32>(value38, 0));
    value38 = frame + 27608u;
    store<U32>(value38, 0, load<U32>(value37, 0));
    value37 = frame + 27616u;
    store<U32>(value37, 0, load<U32>(value35, 0));
    value35 = frame + 27624u;
    store<U8>(value35, 0, U32(load<U8>(value34, 0)));
    value34 = frame + 27644u;
    store<U32>(value34, 0, load<U32>(value19, 0));
    value79 = frame + 27664u;
    store<U8>(value79, 0, U32(load<U8>(value43, 0)));
    value43 = frame + 27656u;
    store<U64>(value43, 0, load<U64>(value42, 0));
    value42 = frame + 27648u;
    store<U64>(value42, 0, load<U64>(value41, 0));
    value7 = frame + 27676u;
    store<U32>(value7, 0, load<U32>(value3, 0));
    value13 = frame + 27668u;
    store<U64>(value13, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value3, 0, 0u);
    value41 = frame + 27680u;
    store<U64>(value41, 0, load<U64>(value47, 0));
    value47 = frame + 27688u;
    store<U64>(value47, 0, load<U64>(value46, 0));
    value46 = frame + 27696u;
    store<U32>(value46, 0, load<U32>(value21, 0));
    value80 = frame + 27700u;
    store<U64>(value80, 0, load<U64>(value48, 0));
    value48 = frame + 27708u;
    store<U64>(value48, 0, load<U64>(value50, 0));
    value50 = frame + 27716u;
    store<U8>(value50, 0, U32(load<U8>(value51, 0)));
    value3 = frame + 27728u;
    store<U32>(value3, 0, load<U32>(value17, 0));
    value11 = frame + 27720u;
    store<U64>(value11, 0, load<U64>(value4, 0));
    store<U32>(value17, 0, 0u);
    store<U64>(value4, 0, 0ull);
    value51 = frame + 27740u;
    store<U64>(value51, 0, load<U64>(value52, 0));
    value52 = frame + 27732u;
    store<U64>(value52, 0, load<U64>(value53, 0));
    value53 = frame + 27748u;
    store<U8>(value53, 0, U32(load<U8>(value22, 0)));
    value82 = frame + 27760u;
    store<U8>(value82, 0, U32(load<U8>(value54, 0)));
    value54 = recordwriters367((frame + 27768u), value20);
    store<U32>(value54, 0, 4428252u);
    value83 = frame + 28396u;
    store<U16>(value83, 0, U32(load<U16>(value55, 0)));
    value55 = frame + 28404u;
    store<U64>(value55, 0, load<U64>(value56, 0));
    value86 = load<U64>(value57, 0);
    store<U64>((frame + 25456u), 0u, 0ull);
    value56 = frame + 28412u;
    store<U64>(value56, 0, value86);
    value86 = load<U64>(value5, 0);
    store<U64>(value5, 0, 0ull);
    value4 = frame + 28420u;
    store<U64>(value4, 0, value86);
    value57 = frame + 28432u;
    store<U32>(value57, 0, load<U32>(value58, 0));
    value58 = frame + 28444u;
    store<U16>(value58, 0, U32(load<U16>(value59, 0)));
    value59 = frame + 28448u;
    store<U32>(value59, 0, load<U32>(value60, 0));
    value60 = frame + 28468u;
    store<U8>(value60, 0, U32(load<U8>(value61, 0)));
    value61 = frame + 28460u;
    store<U64>(value61, 0, load<U64>(value62, 0));
    value62 = frame + 28452u;
    store<U64>(value62, 0, load<U64>(value63, 0));
    value19 = frame + 28480u;
    store<U32>(value19, 0, load<U32>(value10, 0));
    value21 = frame + 28472u;
    store<U64>(value21, 0, load<U64>(value18, 0));
    store<U32>(value10, 0, 0u);
    store<U64>(value18, 0, 0ull);
    value63 = frame + 28492u;
    store<U64>(value63, 0, load<U64>(value64, 0));
    value64 = frame + 28484u;
    store<U64>(value64, 0, load<U64>(value65, 0));
    value65 = frame + 28504u;
    store<U32>(value65, 0, load<U32>(value67, 0));
    copydest21 = copymemory((frame + 28508u), copydest18, 108u);
    value84 = frame + 28636u;
    store<U8>(value84, 0, U32(load<U8>(value68, 0)));
    value68 = frame + 28628u;
    store<U64>(value68, 0, load<U64>(value69, 0));
    value69 = frame + 28620u;
    store<U64>(value69, 0, load<U64>(value70, 0));
    value86 = load<U64>(value14, 0);
    store<U64>(value14, 0, 0ull);
    value22 = frame + 28640u;
    store<U64>(value22, 0, value86);
    value5 = load<U32>(value6, 0);
    store<U32>(value6, 0, 0u);
    value20 = frame + 28648u;
    store<U32>(value20, 0, value5);
    value70 = frame + 28652u;
    store<U64>(value70, 0, load<U64>(value72, 0));
    value72 = frame + 28660u;
    store<U64>(value72, 0, load<U64>(value71, 0));
    value71 = frame + 28676u;
    store<U32>(value71, 0, load<U32>(value73, 0));
    copydest22 = copymemory((frame + 28680u), copydest19, 188u);
    value85 = frame + 28876u;
    store<U32>(value85, 0, load<U32>(value74, 0));
    copydest23 = copymemory((frame + 28880u), copydest20, 148u);
    value26 = recordwriters367((frame + 15888u), value16);
    store<U32>(value26, 0, 4428252u);
    store<U16>((frame + 16516u), 0u, U32(load<U16>(value77, 0)));
    value9 = frame + 16520u;
    store<U64>(value9, 0, load<U64>(value78, 0));
    store<U64>((frame + 16528u), 0u, load<U64>(value28, 0));
    store<U32>((frame + 16536u), 0u, load<U32>(value33, 0));
    value17 = frame + 16540u;
    store<U64>(value17, 0, load<U64>(value27, 0));
    store<U64>((frame + 16548u), 0u, load<U64>(value31, 0));
    store<U8>((frame + 16556u), 0u, U32(load<U8>(value30, 0)));
    value5 = frame + 16560u;
    store<U64>(value5, 0, load<U64>(value8, 0));
    store<U32>((frame + 16568u), 0u, load<U32>(value15, 0));
    store<U32>(value15, 0, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 16580u), 0u, load<U64>(value29, 0));
    value23 = frame + 16572u;
    store<U64>(value23, 0, load<U64>(value39, 0));
    store<F32>((frame + 16588u), 0u, load<F32>(value40, 0));
    store<U32>((frame + 16592u), 0u, load<U32>(value38, 0));
    store<U32>((frame + 16600u), 0u, load<U32>(value37, 0));
    store<U8>((frame + 16608u), 0u, U32(load<U8>(value35, 0)));
    store<U32>((frame + 16628u), 0u, load<U32>(value34, 0));
    store<U8>((frame + 16648u), 0u, U32(load<U8>(value79, 0)));
    store<U64>((frame + 16640u), 0u, load<U64>(value43, 0));
    value10 = frame + 16632u;
    store<U64>(value10, 0, load<U64>(value42, 0));
    store<U32>((frame + 16660u), 0u, load<U32>(value7, 0));
    value6 = frame + 16652u;
    store<U64>(value6, 0, load<U64>(value13, 0));
    store<U64>(value13, 0, 0ull);
    store<U32>(value7, 0, 0u);
    value24 = frame + 16664u;
    store<U64>(value24, 0, load<U64>(value41, 0));
    store<U64>((frame + 16672u), 0u, load<U64>(value47, 0));
    store<U32>((frame + 16680u), 0u, load<U32>(value46, 0));
    value14 = frame + 16684u;
    store<U64>(value14, 0, load<U64>(value80, 0));
    store<U64>((frame + 16692u), 0u, load<U64>(value48, 0));
    store<U8>((frame + 16700u), 0u, U32(load<U8>(value50, 0)));
    store<U32>((frame + 16712u), 0u, load<U32>(value3, 0));
    value8 = frame + 16704u;
    store<U64>(value8, 0, load<U64>(value11, 0));
    store<U32>(value3, 0, 0u);
    store<U64>(value11, 0, 0ull);
    store<U64>((frame + 16724u), 0u, load<U64>(value51, 0));
    value27 = frame + 16716u;
    store<U64>(value27, 0, load<U64>(value52, 0));
    store<U8>((frame + 16732u), 0u, U32(load<U8>(value53, 0)));
    store<U8>((frame + 16744u), 0u, U32(load<U8>(value82, 0)));
    value28 = recordwriters367((frame + 16752u), value54);
    store<U32>(value28, 0, 4428252u);
    store<U16>((frame + 17380u), 0u, U32(load<U16>(value83, 0)));
    store<U64>((frame + 17388u), 0u, load<U64>(value55, 0));
    value86 = load<U64>(value56, 0);
    store<U64>((frame + 28408u), 0u, 0ull);
    store<U64>((frame + 17396u), 0u, value86);
    value86 = load<U64>(value4, 0);
    store<U64>(value4, 0, 0ull);
    store<U64>((frame + 17404u), 0u, value86);
    store<U32>((frame + 17416u), 0u, load<U32>(value57, 0));
    store<U16>((frame + 17428u), 0u, U32(load<U16>(value58, 0)));
    store<U32>((frame + 17432u), 0u, load<U32>(value59, 0));
    store<U8>((frame + 17452u), 0u, U32(load<U8>(value60, 0)));
    store<U64>((frame + 17444u), 0u, load<U64>(value61, 0));
    value18 = frame + 17436u;
    store<U64>(value18, 0, load<U64>(value62, 0));
    store<U32>((frame + 17464u), 0u, load<U32>(value19, 0));
    value7 = frame + 17456u;
    store<U64>(value7, 0, load<U64>(value21, 0));
    store<U32>(value19, 0, 0u);
    store<U64>(value21, 0, 0ull);
    store<U64>((frame + 17476u), 0u, load<U64>(value63, 0));
    value19 = frame + 17468u;
    store<U64>(value19, 0, load<U64>(value64, 0));
    store<U32>((frame + 17488u), 0u, load<U32>(value65, 0));
    value29 = copymemory((frame + 17492u), copydest21, 108u);
    store<U8>((frame + 17620u), 0u, U32(load<U8>(value84, 0)));
    store<U64>((frame + 17612u), 0u, load<U64>(value68, 0));
    value15 = frame + 17604u;
    store<U64>(value15, 0, load<U64>(value69, 0));
    value86 = load<U64>(value22, 0);
    store<U64>(value22, 0, 0ull);
    value13 = frame + 17624u;
    store<U64>(value13, 0, value86);
    value3 = load<U32>(value20, 0);
    store<U32>(value20, 0, 0u);
    store<U32>((frame + 17632u), 0u, value3);
    value21 = frame + 17636u;
    store<U64>(value21, 0, load<U64>(value70, 0));
    store<U64>((frame + 17644u), 0u, load<U64>(value72, 0));
    store<U32>((frame + 17660u), 0u, load<U32>(value71, 0));
    value30 = copymemory((frame + 17664u), copydest22, 188u);
    store<U32>((frame + 17860u), 0u, load<U32>(value85, 0));
    value31 = copymemory((frame + 17864u), copydest23, 148u);
    indirect704((frame + 27640u));
    textview{frame, 27576}.release();
    word0 = owners370(value16);
    indirect704((frame + 24688u));
    textview{frame, 24624}.release();
    word0 = owners370(value25);
    store<U32>(frame, 23928, 443412u);
    store<U32>(frame, 23920, 2147483648u);
    owners424((frame + 23932u));
    store<U32>((frame + 24367u), 0u, 0u);
    store<U32>((frame + 24364u), 0u, 0u);
    store<U32>((frame + 24552u), 0u, 0u);
    store<U32>((frame + 24504u), 0u, 0u);
    store<U64>((frame + 24496u), 0u, 0ull);
    store<U32>((frame + 24448u), 0u, 0u);
    store<U64>((frame + 24440u), 0u, 0ull);
    store<U32>((frame + 24392u), 0u, 0u);
    store<U64>((frame + 24384u), 0u, 0ull);
    store<U32>((frame + 24376u), 0u, 4294967295u);
    store<U8>((frame + 24373u), 0u, 0u);
    store<U16>((frame + 24371u), 0u, 257u);
    value4 = frame + 24556u;
    store<U16>(value4, 0, 0u);
    store<U32>(frame, 23928, 4428360u);
    store<U8>(frame, 26876, U32(load<U8>(frame, 23924)));
    store<U32>(frame, 26872, load<U32>(frame, 23920));
    value16 = frame + 23928u;
    value3 = recordwriters367((frame + 26880u), value16);
    store<U32>(value3, 0, 4428360u);
    value11 = frame + 27508u;
    store<U16>(value11, 0, U32(load<U16>(value4, 0)));
    store<U32>(frame, 80, load<U32>(frame, 26872));
    store<U8>(frame, 84, U32(load<U8>(frame, 26876)));
    value22 = recordwriters367((frame + 88u), value3);
    store<U32>(value22, 0, 4428360u);
    store<U16>(frame, 716, U32(load<U16>(value11, 0)));
    word0 = owners370(value3);
    word0 = owners370(value16);
    if (load<U8>(6277064u, 0)) {
        value3 = load<U32>(6277060u, 0);
        goto done19;
    }
    buffers386((frame + 26872u), 137439317575ull);
    word0 = 6277060u;
    if (!load<U8>(frame, 26876)) {
        store<U32>(frame, 20, 364103u);
        store<U32>(frame, 16, 32u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done21;
    }
    word1 = load<U32>(frame, 26872);
done21:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277064u, 0, 1u);
done19:;
    formatlabel((frame + 56u), value3, 0ull, 1u);
    store<U32>(frame, 76, 0u);
    store<U16>(frame, 51, 258u);
    store<U32>(frame, 47, 0u);
    store<U8>(frame, 46, 255u);
    store<U16>(frame, 44, 65535u);
    store<U32>(frame, 40, 1098907648u);
    store<U64>(frame, 68, 0ull);
    store<U8>(frame, 64, 0u);
    value86 = load<U64>(frame, 56);
    store<U64>(frame, 8, value86);
    store<U64>(frame, 26872, value86);
    indirect528((frame + 8u), (frame + 64u), (frame + 40u));
    value3 = load<U32>(frame, 76);
    store<U32>(frame, 76, 0u);
    value86 = load<U64>(frame, 68);
    store<U64>(frame, 68, 0ull);
    store<U32>(frame, 720, load<U32>(frame, 80));
    store<U8>(frame, 724, U32(load<U8>(frame, 84)));
    value4 = U32(load<U8>(frame, 64));
    value25 = recordwriters367((frame + 728u), value22);
    store<U32>(value25, 0, 4428360u);
    value16 = frame + 1356u;
    store<U16>(value16, 0, U32(load<U16>(frame, 716)));
    store<U8>(frame, 1460, 0u);
    store<U8>(frame, 1388, 0u);
    store<U64>(frame, 1380, 4294967297ull);
    store<U32>(frame, 1372, value3);
    store<U64>(frame, 1364, value86);
    store<U8>(frame, 1360, value4);
    store<U8>(frame, 23924, U32(load<U8>(frame, 724)));
    store<U32>(frame, 23920, load<U32>(frame, 720));
    value20 = recordwriters367((frame + 23928u), value25);
    store<U32>(value20, 0, 4428360u);
    value3 = frame + 24556u;
    store<U16>(value3, 0, U32(load<U16>(value16, 0)));
    store<U8>(frame, 24560, U32(load<U8>(frame, 1360)));
    value4 = load<U32>(frame, 1364);
    store<U32>(frame, 1364, 0u);
    store<U32>(frame, 24564, value4);
    value86 = load<U64>(frame, 1368);
    store<U64>(frame, 1368, 0ull);
    store<U64>(frame, 24568, value86);
    store<U64>(frame, 24580, load<U64>(frame, 1380));
    copydest24 = copymemory((frame + 24588u), (frame + 1388u), 76u);
    store<U32>(frame, 1464, arg2);
    store<U32>(frame, 26872, load<U32>(frame, 23920));
    store<U8>(frame, 26876, U32(load<U8>(frame, 23924)));
    arg2 = recordwriters367((frame + 26880u), value20);
    store<U32>(arg2, 0, 4428360u);
    value11 = frame + 27508u;
    store<U16>(value11, 0, U32(load<U16>(value3, 0)));
    store<U8>(frame, 27512, U32(load<U8>(frame, 24560)));
    value3 = load<U32>(frame, 24564);
    store<U32>(frame, 24564, 0u);
    store<U32>(frame, 27516, value3);
    value86 = load<U64>(frame, 24568);
    store<U64>(frame, 24568, 0ull);
    store<U64>(frame, 27520, value86);
    store<U64>(frame, 27532, load<U64>(frame, 24580));
    copydest25 = copymemory((frame + 27540u), copydest24, 76u);
    store<U8>((frame + 1484u), 0u, U32(load<U8>(frame, 26876)));
    store<U32>(frame, 1480, load<U32>(frame, 26872));
    value33 = recordwriters367((frame + 1488u), arg2);
    store<U32>(value33, 0, 4428360u);
    store<U16>(frame, 2116, U32(load<U16>(value11, 0)));
    store<U8>(frame, 2120, U32(load<U8>(frame, 27512)));
    store<U32>(frame, 2124, load<U32>(frame, 27516));
    value86 = load<U64>(frame, 27520);
    store<U64>(frame, 27520, 0ull);
    store<U64>(frame, 2128, value86);
    store<U64>(frame, 2140, load<U64>(frame, 27532));
    copydest26 = copymemory((frame + 2148u), copydest25, 76u);
    store<U32>(frame, 27516, 0u);
    word0 = owners370(arg2);
    value4 = load<U32>(frame, 24572);
    arg2 = load<U32>(frame, 24564);
    if (arg2) {
        value35 = value4 + (arg2 << 5);
        value86 = load<U64>(4429136u, 0);
        do {
            arg2 = load<U32>(value4, 8);
            value11 = load<U32>(value4, 0);
            if (value11) {
                value3 = arg2;
                if (value11 & 1u) {
                    value3 = load<U8>(arg2, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 26872, value86);
                        word0 = frame + 23912u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 26872u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    value3 = arg2 + 56u;
                }
                if ((value11 - 1u) & 536870911u) {
                    arg2 = arg2 + (value11 * 56u);
                    do {
                        value11 = load<U8>(value3, 52);
                        if (value11 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23912u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 26872u) + (value11 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        value11 = load<U8>(value3, 108);
                        if (value11 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23912u;
                            word1 = value3 + 60u;
                            word2 = load<U32>(((frame + 26872u) + (value11 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 108, 255u);
                        value3 = value3 + 112u;
                        word0 = value3;
                    } while (word0 != arg2);
                }
                arg2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(arg2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value35);
        value4 = load<U32>(frame, 24572);
    }
    store<U32>(frame, 24564, 0u);
    freeblock(value4);
    word0 = owners370(value20);
    arg2 = recordwriters367((frame + 26912u), value26);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(copydest25, 0, U32(load<U16>(frame, 16516)));
    value11 = frame + 27560u;
    store<U32>(value11, 0, load<U32>(value9, 16));
    value20 = frame + 27552u;
    store<U64>(value20, 0, load<U64>(value9, 8));
    value35 = frame + 27544u;
    store<U64>(value35, 0, load<U64>(value9, 0));
    value37 = frame + 27580u;
    store<U8>(value37, 0, U32(load<U8>(value17, 16)));
    value38 = frame + 27572u;
    store<U64>(value38, 0, load<U64>(value17, 8));
    value39 = frame + 27564u;
    store<U64>(value39, 0, load<U64>(value17, 0));
    value3 = frame + 27592u;
    store<U32>(value3, 0, load<U32>(value5, 8));
    value4 = frame + 27584u;
    store<U64>(value4, 0, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    value86 = load<U64>(value23, 8);
    value87 = load<U64>(value23, 0);
    value23 = frame + 27652u;
    store<U32>(value23, 0, load<U32>(frame, 16628));
    value40 = frame + 27632u;
    store<U8>(value40, 0, U32(load<U8>(frame, 16608)));
    value41 = frame + 27624u;
    store<U32>(value41, 0, load<U32>(frame, 16600));
    value42 = frame + 27616u;
    store<U32>(value42, 0, load<U32>(frame, 16592));
    value43 = frame + 27612u;
    store<F32>(value43, 0, load<F32>(frame, 16588));
    value46 = frame + 27604u;
    store<U64>(value46, 0, value86);
    value47 = frame + 27596u;
    store<U64>(value47, 0, value87);
    value48 = frame + 27656u;
    store<U64>(value48, 0, load<U64>(value10, 0));
    value50 = frame + 27664u;
    store<U64>(value50, 0, load<U64>(value10, 8));
    value51 = frame + 27672u;
    store<U8>(value51, 0, U32(load<U8>(value10, 16)));
    value5 = frame + 27684u;
    store<U32>(value5, 0, load<U32>(value6, 8));
    value9 = frame + 27676u;
    store<U64>(value9, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    value86 = load<U64>(value24, 8);
    value87 = load<U64>(value24, 0);
    value24 = frame + 27704u;
    store<U32>(value24, 0, load<U32>(frame, 16680));
    value52 = frame + 27696u;
    store<U64>(value52, 0, value86);
    value53 = frame + 27688u;
    store<U64>(value53, 0, value87);
    value54 = frame + 27708u;
    store<U64>(value54, 0, load<U64>(value14, 0));
    value55 = frame + 27716u;
    store<U64>(value55, 0, load<U64>(value14, 8));
    value56 = frame + 27724u;
    store<U8>(value56, 0, U32(load<U8>(value14, 16)));
    value6 = frame + 27728u;
    store<U64>(value6, 0, load<U64>(value8, 0));
    value17 = frame + 27736u;
    store<U32>(value17, 0, load<U32>(value8, 8));
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    value57 = frame + 27748u;
    store<U64>(value57, 0, load<U64>(value27, 8));
    value58 = frame + 27740u;
    store<U64>(value58, 0, load<U64>(value27, 0));
    value27 = frame + 27756u;
    store<U8>(value27, 0, U32(load<U8>(frame, 16732)));
    value59 = frame + 27768u;
    store<U8>(value59, 0, U32(load<U8>(frame, 16744)));
    value28 = recordwriters367((frame + 27776u), value28);
    store<U32>(value28, 0, 4428252u);
    value60 = frame + 28404u;
    store<U16>(value60, 0, U32(load<U16>(frame, 17380)));
    value61 = frame + 28412u;
    store<U64>(value61, 0, load<U64>(frame, 17388));
    value62 = frame + 28420u;
    store<U64>(value62, 0, load<U64>(frame, 17396));
    value8 = frame + 28428u;
    store<U64>(value8, 0, load<U64>(frame, 17404));
    value63 = frame + 28440u;
    store<U32>(value63, 0, load<U32>(frame, 17416));
    value64 = frame + 28452u;
    store<U16>(value64, 0, U32(load<U16>(frame, 17428)));
    value65 = frame + 28456u;
    store<U32>(value65, 0, load<U32>(frame, 17432));
    store<U64>(frame, 17392, 0ull);
    store<U64>(frame, 17404, 0ull);
    value67 = frame + 28476u;
    store<U8>(value67, 0, U32(load<U8>(value18, 16)));
    value68 = frame + 28468u;
    store<U64>(value68, 0, load<U64>(value18, 8));
    value69 = frame + 28460u;
    store<U64>(value69, 0, load<U64>(value18, 0));
    value10 = frame + 28488u;
    store<U32>(value10, 0, load<U32>(value7, 8));
    value14 = frame + 28480u;
    store<U64>(value14, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value70 = frame + 28500u;
    store<U64>(value70, 0, load<U64>(value19, 8));
    value71 = frame + 28492u;
    store<U64>(value71, 0, load<U64>(value19, 0));
    value19 = frame + 28512u;
    store<U32>(value19, 0, load<U32>(frame, 17488));
    copydest27 = copymemory((frame + 28516u), value29, 108u);
    value72 = frame + 28644u;
    store<U8>(value72, 0, U32(load<U8>(value15, 16)));
    value73 = frame + 28636u;
    store<U64>(value73, 0, load<U64>(value15, 8));
    value74 = frame + 28628u;
    store<U64>(value74, 0, load<U64>(value15, 0));
    value7 = frame + 28656u;
    store<U32>(value7, 0, load<U32>(value13, 8));
    value18 = frame + 28648u;
    store<U64>(value18, 0, load<U64>(value13, 0));
    store<U64>(value13, 0, 0ull);
    store<U32>(value13, 8, 0u);
    value15 = frame + 28668u;
    store<U64>(value15, 0, load<U64>(value21, 8));
    value77 = frame + 28660u;
    store<U64>(value77, 0, load<U64>(value21, 0));
    value21 = frame + 28684u;
    store<U32>(value21, 0, load<U32>(frame, 17660));
    copydest28 = copymemory((frame + 28688u), value30, 188u);
    value78 = frame + 28884u;
    store<U32>(value78, 0, load<U32>(frame, 17860));
    copydest29 = copymemory((frame + 28888u), value31, 148u);
    store<U32>(frame, 23920, load<U32>(frame, 1464));
    value79 = frame + 23940u;
    value13 = frame + 1480u;
    store<U8>(value79, 0, U32(load<U8>(value13, 4)));
    store<U32>(frame, 23936, load<U32>(value13, 0));
    value13 = recordwriters367((frame + 23944u), value33);
    store<U32>(value13, 0, 4428360u);
    store<U16>(frame, 24572, U32(load<U16>(frame, 2116)));
    store<U8>(frame, 24576, U32(load<U8>(frame, 2120)));
    value80 = load<U32>(frame, 2124);
    store<U32>(frame, 2124, 0u);
    store<U32>(frame, 24580, value80);
    value86 = load<U64>(frame, 2128);
    store<U64>(frame, 2128, 0ull);
    store<U64>(frame, 24584, value86);
    store<U64>(frame, 24596, load<U64>(frame, 2140));
    copydest30 = copymemory((frame + 24604u), copydest26, 76u);
    store<U32>((recordwriters367((frame + 18064u), arg2)), 0u, 4428252u);
    store<U16>((frame + 18692u), 0u, U32(load<U16>(copydest25, 0)));
    store<U64>((frame + 18696u), 0u, load<U64>(value35, 0));
    store<U64>((frame + 18704u), 0u, load<U64>(value20, 0));
    store<U32>((frame + 18712u), 0u, load<U32>(value11, 0));
    store<U64>((frame + 18716u), 0u, load<U64>(value39, 0));
    store<U64>((frame + 18724u), 0u, load<U64>(value38, 0));
    store<U8>((frame + 18732u), 0u, U32(load<U8>(value37, 0)));
    store<U64>((frame + 18736u), 0u, load<U64>(value4, 0));
    store<U32>((frame + 18744u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U64>(value4, 0, 0ull);
    store<U64>((frame + 18756u), 0u, load<U64>(value46, 0));
    store<U64>((frame + 18748u), 0u, load<U64>(value47, 0));
    store<F32>((frame + 18764u), 0u, load<F32>(value43, 0));
    store<U32>((frame + 18768u), 0u, load<U32>(value42, 0));
    store<U32>((frame + 18776u), 0u, load<U32>(value41, 0));
    store<U8>((frame + 18784u), 0u, U32(load<U8>(value40, 0)));
    store<U32>((frame + 18804u), 0u, load<U32>(value23, 0));
    store<U8>((frame + 18824u), 0u, U32(load<U8>(value51, 0)));
    store<U64>((frame + 18816u), 0u, load<U64>(value50, 0));
    store<U64>((frame + 18808u), 0u, load<U64>(value48, 0));
    store<U32>((frame + 18836u), 0u, load<U32>(value5, 0));
    store<U64>((frame + 18828u), 0u, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value5, 0, 0u);
    store<U64>((frame + 18840u), 0u, load<U64>(value53, 0));
    store<U64>((frame + 18848u), 0u, load<U64>(value52, 0));
    store<U32>((frame + 18856u), 0u, load<U32>(value24, 0));
    store<U64>((frame + 18860u), 0u, load<U64>(value54, 0));
    store<U64>((frame + 18868u), 0u, load<U64>(value55, 0));
    store<U8>((frame + 18876u), 0u, U32(load<U8>(value56, 0)));
    store<U32>((frame + 18888u), 0u, load<U32>(value17, 0));
    store<U64>((frame + 18880u), 0u, load<U64>(value6, 0));
    store<U32>(value17, 0, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((frame + 18900u), 0u, load<U64>(value57, 0));
    store<U64>((frame + 18892u), 0u, load<U64>(value58, 0));
    store<U8>((frame + 18908u), 0u, U32(load<U8>(value27, 0)));
    store<U8>((frame + 18920u), 0u, U32(load<U8>(value59, 0)));
    store<U32>((recordwriters367((frame + 18928u), value28)), 0u, 4428252u);
    store<U16>((frame + 19556u), 0u, U32(load<U16>(value60, 0)));
    store<U64>((frame + 19564u), 0u, load<U64>(value61, 0));
    value86 = load<U64>(value62, 0);
    store<U64>((frame + 28416u), 0u, 0ull);
    store<U64>((frame + 19572u), 0u, value86);
    value86 = load<U64>(value8, 0);
    store<U64>(value8, 0, 0ull);
    store<U64>((frame + 19580u), 0u, value86);
    store<U32>((frame + 19592u), 0u, load<U32>(value63, 0));
    store<U16>((frame + 19604u), 0u, U32(load<U16>(value64, 0)));
    store<U32>((frame + 19608u), 0u, load<U32>(value65, 0));
    store<U8>((frame + 19628u), 0u, U32(load<U8>(value67, 0)));
    store<U64>((frame + 19620u), 0u, load<U64>(value68, 0));
    store<U64>((frame + 19612u), 0u, load<U64>(value69, 0));
    store<U32>((frame + 19640u), 0u, load<U32>(value10, 0));
    store<U64>((frame + 19632u), 0u, load<U64>(value14, 0));
    store<U32>(value10, 0, 0u);
    store<U64>(value14, 0, 0ull);
    store<U64>((frame + 19652u), 0u, load<U64>(value70, 0));
    store<U64>((frame + 19644u), 0u, load<U64>(value71, 0));
    store<U32>((frame + 19664u), 0u, load<U32>(value19, 0));
    word0 = copymemory((frame + 19668u), copydest27, 108u);
    store<U8>((frame + 19796u), 0u, U32(load<U8>(value72, 0)));
    store<U64>((frame + 19788u), 0u, load<U64>(value73, 0));
    store<U64>((frame + 19780u), 0u, load<U64>(value74, 0));
    value86 = load<U64>(value18, 0);
    store<U64>(value18, 0, 0ull);
    store<U64>((frame + 19800u), 0u, value86);
    value3 = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    store<U32>((frame + 19808u), 0u, value3);
    store<U64>((frame + 19812u), 0u, load<U64>(value77, 0));
    store<U64>((frame + 19820u), 0u, load<U64>(value15, 0));
    store<U32>((frame + 19836u), 0u, load<U32>(value21, 0));
    word0 = copymemory((frame + 19840u), copydest28, 188u);
    store<U32>((frame + 20036u), 0u, load<U32>(value78, 0));
    word0 = copymemory((frame + 20040u), copydest29, 148u);
    store<U32>((frame + 20208u), 0u, load<U32>(frame, 23936));
    store<U8>((frame + 20212u), 0u, U32(load<U8>(value79, 0)));
    store<U32>(frame, 20192, load<U32>(frame, 23920));
    store<U32>((recordwriters367((frame + 20216u), value13)), 0u, 4428360u);
    store<U16>((frame + 20844u), 0u, U32(load<U16>(frame, 24572)));
    store<U8>((frame + 20848u), 0u, U32(load<U8>(frame, 24576)));
    store<U32>((frame + 20852u), 0u, load<U32>(frame, 24580));
    store<U64>((frame + 20856u), 0u, load<U64>(frame, 24584));
    store<U64>((frame + 20868u), 0u, load<U64>(frame, 24596));
    store<U64>(frame, 24584, 0ull);
    word0 = copymemory((frame + 20876u), copydest30, 76u);
    store<U32>(frame, 24580, 0u);
    word0 = owners370(value13);
    indirect704((frame + 27648u));
    textview{frame, 27584}.release();
    word0 = owners370(arg2);
    value5 = frame + 18016u;
    arg2 = buffers478((frame + 26872u), value5);
    store<U32>(frame, 20961, 4284007014u);
    value3 = buffers478((frame + 20968u), arg2);
    indirect475(arg2);
    store<U32>(frame, 23921, load<U32>(frame, 20961));
    arg2 = buffers478((frame + 23928u), value3);
    store<U32>(frame, 26873, load<U32>(frame, 23921));
    value4 = buffers478((frame + 26880u), arg2);
    store<U32>(arg1, 9, load<U32>(frame, 26873));
    word0 = buffers478((arg1 + 16u), value4);
    indirect475(value4);
    indirect475(arg2);
    indirect475(value3);
    indirect475(value5);
    value4 = load<U32>(frame, 2132);
    arg1 = load<U32>(frame, 2124);
    if (arg1) {
        value5 = value4 + (arg1 << 5);
        value86 = load<U64>(4429136u, 0);
        do {
            arg2 = load<U32>(value4, 8);
            arg1 = load<U32>(value4, 0);
            if (arg1) {
                value3 = arg2;
                if (arg1 & 1u) {
                    value3 = load<U8>(arg2, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 26872, value86);
                        word0 = frame + 23920u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 26872u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    value3 = arg2 + 56u;
                }
                if ((arg1 - 1u) & 536870911u) {
                    arg1 = arg2 + (arg1 * 56u);
                    do {
                        arg2 = load<U8>(value3, 52);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        arg2 = load<U8>(value3, 108);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 60u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 108, 255u);
                        value3 = value3 + 112u;
                        word0 = value3;
                    } while (word0 != arg1);
                }
                arg2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(arg2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value5);
        value4 = load<U32>(frame, 2132);
    }
    store<U32>(frame, 2124, 0u);
    freeblock(value4);
    word0 = owners370(value33);
    value4 = load<U32>(frame, 1372);
    arg1 = load<U32>(frame, 1364);
    if (arg1) {
        value5 = value4 + (arg1 << 5);
        value86 = load<U64>(4429136u, 0);
        do {
            arg2 = load<U32>(value4, 8);
            arg1 = load<U32>(value4, 0);
            if (arg1) {
                value3 = arg2;
                if (arg1 & 1u) {
                    value3 = load<U8>(arg2, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 26872, value86);
                        word0 = frame + 23920u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 26872u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    value3 = arg2 + 56u;
                }
                if ((arg1 - 1u) & 536870911u) {
                    arg1 = arg2 + (arg1 * 56u);
                    do {
                        arg2 = load<U8>(value3, 52);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        arg2 = load<U8>(value3, 108);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 60u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 108, 255u);
                        value3 = value3 + 112u;
                        word0 = value3;
                    } while (word0 != arg1);
                }
                arg2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(arg2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value5);
        value4 = load<U32>(frame, 1372);
    }
    store<U32>(frame, 1364, 0u);
    freeblock(value4);
    word0 = owners370(value25);
    value4 = load<U32>(frame, 76);
    arg1 = load<U32>(frame, 68);
    if (arg1) {
        value5 = value4 + (arg1 << 5);
        value86 = load<U64>(4429136u, 0);
        do {
            arg2 = load<U32>(value4, 8);
            arg1 = load<U32>(value4, 0);
            if (arg1) {
                value3 = arg2;
                if (arg1 & 1u) {
                    value3 = load<U8>(arg2, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 26872, value86);
                        word0 = frame + 23920u;
                        word1 = arg2 + 4u;
                        word2 = load<U32>(((frame + 26872u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(arg2, 52, 255u);
                    value3 = arg2 + 56u;
                }
                if ((arg1 - 1u) & 536870911u) {
                    arg1 = arg2 + (arg1 * 56u);
                    do {
                        arg2 = load<U8>(value3, 52);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        arg2 = load<U8>(value3, 108);
                        if (arg2 != 255u) {
                            store<U64>(frame, 26872, value86);
                            word0 = frame + 23920u;
                            word1 = value3 + 60u;
                            word2 = load<U32>(((frame + 26872u) + (arg2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 108, 255u);
                        value3 = value3 + 112u;
                        word0 = value3;
                    } while (word0 != arg1);
                }
                arg2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(arg2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value5);
        value4 = load<U32>(frame, 76);
    }
    store<U32>(frame, 68, 0u);
    freeblock(value4);
    word0 = owners370(value22);
    indirect704((frame + 16624u));
    textview{frame, 16560}.release();
    word0 = owners370(value26);
    indirect704((frame + 14456u));
    textview{frame, 14392}.release();
    word0 = owners370(value32);
    indirect704((frame + 12296u));
    textview{frame, 12232}.release();
    word0 = owners370(value45);
    indirect704((frame + 10144u));
    textview{frame, 10080}.release();
    word0 = owners370(value44);
    indirect704((frame + 5248u));
    indirect704((frame + 4008u));
    textview{frame, 3912}.release();
    textview{frame, 3744}.release();
    arg1 = load<U32>(frame, 3696);
    if (!arg1) goto done66;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done66;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done66:;
    arg1 = load<U32>(frame, 3684);
    if (!arg1) goto done67;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done67;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done67:;
    word0 = owners370(value66);
    textview{frame, 2260}.release();
    arg1 = load<U32>(frame, 3016);
    if (!arg1) goto done69;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done69;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done69:;
    arg1 = load<U32>(frame, 3004);
    if (!arg1) goto done70;
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 - 1u));
    if (arg2) goto done70;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg1);
done70:;
    word0 = owners370(value49);
    textview{frame, 9336}.release();
    word0 = owners370(value76);
    textview{frame, 8600}.release();
    word0 = owners370(value75);
    textview{frame, 7872}.release();
    word0 = owners370(value81);
    textview{value12, 672}.release();
    word0 = owners370(value12);
    arg1 = load<U32>(value36, 4);
    store<U32>(value36, 4, (arg1 - 1u));
    if (!arg1) {
        word0 = value36;
        word1 = load<U32>(value36, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value36);
    }
    clientmem::popframe(frame, 29824);
    return;
branch11:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1205
void localization1205(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest6;
    U32 copydest7;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 copydest4;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, word0, word1;
    U32 copydest2;
    U32 copydest5;
    U64 value23 = 0;
    frame = clientmem::pushframe(6000);
    if (load<U8>(6277252u, 0)) {
        value2 = load<U32>(6277248u, 0);
        goto done2;
    }
    buffers386((frame + 4808u), 77309833801ull);
    word0 = 6277248u;
    if (!load<U8>(frame, 4812)) {
        store<U32>(frame, 20, 422473u);
        store<U32>(frame, 16, 18u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 4808);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277252u, 0, 1u);
done2:;
    formatlabel((frame + 2200u), value2, 0ull, 1u);
    store<U8>((frame + 2224u), 0u, 0u);
    store<U8>(frame, 2216, 0u);
    store<U8>(frame, 2212, 0u);
    store<U8>(frame, 2208, 0u);
    value3 = load<U32>(frame, 2204);
    if (value3 >= 4294967280u) goto done6;
    value5 = frame + 2228u;
    value4 = load<U32>(frame, 2200);
    if (value3 >= 11u) {
        value6 = (value3 + 16u) & 4294967280u;
        value2 = newblock(value6);
        store<U32>((frame + 2236u), 0u, (value6 | 2147483648u));
        store<U32>((frame + 2232u), 0u, value3);
        store<U32>(frame, 2228, value2);
        goto done8;
    }
    store<U8>(frame, 2239, value3);
    value2 = value5;
    if (value3) {
    done8:;
        word0 = copymemory(value2, value4, value3);
    }
    store<U8>((value2 + value3), 0u, 0u);
    value2 = frame + 2248u;
    store<U64>(value2, 0, 4710765211269055119ull);
    store<U16>((frame + 2244u), 0u, 0u);
    store<U64>((frame + 2288u), 0u, (load<U64>((frame + 2216u), 0u)));
    store<U8>((frame + 2296u), 0u, U32(load<U8>((frame + 2224u), 0u)));
    store<U32>(frame, 2240, 16777215u);
    store<U64>(frame, 2280, load<U64>(frame, 2208));
    store<U32>(frame, 2272, (load<U32>((frame + 2232u), 0u)));
    store<U32>(frame, 2275, (load<U32>((frame + 2235u), 0u)));
    value6 = U32(load<U8>(frame, 2239));
    value9 = load<U32>(frame, 2228);
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>((frame + 2264u), 0u, load<U64>(value2, 0));
    store<U64>(frame, 2256, load<U64>(frame, 2240));
    if (load<U8>(6277260u, 0)) {
        value2 = load<U32>(6277256u, 0);
        goto done10;
    }
    buffers386((frame + 4808u), 77309832866ull);
    word0 = 6277256u;
    if (!load<U8>(frame, 4812)) {
        store<U32>(frame, 4, 421538u);
        store<U32>(frame, 0, 18u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 4808);
done12:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277260u, 0, 1u);
done10:;
    formatlabel((frame + 2136u), value2, 0ull, 1u);
    store<U8>((frame + 2160u), 0u, 0u);
    store<U8>(frame, 2152, 0u);
    store<U8>(frame, 2148, 0u);
    store<U8>(frame, 2144, 0u);
    value3 = load<U32>(frame, 2140);
    if (value3 >= 4294967280u) goto done6;
    value5 = frame + 2164u;
    value4 = load<U32>(frame, 2136);
    if (value3 >= 11u) {
        value7 = (value3 + 16u) & 4294967280u;
        value2 = newblock(value7);
        store<U32>((frame + 2172u), 0u, (value7 | 2147483648u));
        store<U32>((frame + 2168u), 0u, value3);
        store<U32>(frame, 2164, value2);
        goto done15;
    }
    store<U8>(frame, 2175, value3);
    value2 = value5;
    if (value3) {
    done15:;
        word0 = copymemory(value2, value4, value3);
    }
    store<U8>((value2 + value3), 0u, 0u);
    value7 = frame + 2184u;
    store<U64>(value7, 0, 4710765211269055119ull);
    store<U16>((frame + 2180u), 0u, 0u);
    store<U32>(frame, 2176, 16777215u);
    store<U32>(frame, 2192, (load<U32>((frame + 2168u), 0u)));
    store<U32>(frame, 2195, (load<U32>((frame + 2171u), 0u)));
    value8 = U32(load<U8>(frame, 2175));
    value11 = load<U32>(frame, 2164);
    store<U32>(value5, 8, 0u);
    store<U64>(value5, 0, 0ull);
    store<U32>(frame, 2419, load<U32>(frame, 2275));
    store<U32>(frame, 2416, load<U32>(frame, 2272));
    store<U32>(frame, 2272, 0u);
    store<U32>(frame, 2275, 0u);
    value2 = load<U32>(frame, 2195);
    value5 = load<U32>(frame, 2192);
    store<U32>(frame, 2192, 0u);
    store<U32>(frame, 2195, 0u);
    store<U32>(frame, 2408, value5);
    store<U32>(frame, 2411, value2);
    store<U32>(frame, 56, 443412u);
    value2 = frame + 56u;
    owners424((value2 | 4u));
    store<U32>(frame, 495, 0u);
    store<U32>(frame, 632, 0u);
    store<U32>(frame, 576, 0u);
    store<U32>(frame, 520, 0u);
    store<U32>(frame, 492, 0u);
    store<U32>(frame, 680, 0u);
    store<U64>(frame, 624, 0ull);
    store<U64>(frame, 568, 0ull);
    store<U64>(frame, 512, 0ull);
    store<U8>(frame, 501, 0u);
    store<U16>(frame, 499, 257u);
    store<U16>(frame, 684, 0u);
    store<U32>(frame, 56, 4428252u);
    store<U32>(frame, 504, 4294967295u);
    value3 = frame + 4808u;
    value2 = recordwriters367(value3, value2);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(frame, 684)));
    value5 = recordwriters367((frame + 688u), value2);
    store<U32>(value5, 0, 4428252u);
    store<U16>(value5, 628, U32(load<U16>(value2, 628)));
    word0 = owners370(value2);
    store<U32>(frame, 35, load<U32>(frame, 27));
    store<U32>(frame, 32, load<U32>(frame, 24));
    store<U32>(frame, 40, load<U32>(frame, 32));
    store<U32>(frame, 43, load<U32>(frame, 35));
    store<U32>(frame, 24, 0u);
    store<U32>(frame, 27, 0u);
    store<U32>(frame, 32, 0u);
    store<U32>(frame, 35, 0u);
    value2 = load<U32>(frame, 43);
    value4 = load<U32>(frame, 40);
    store<U32>(frame, 40, 0u);
    store<U32>(frame, 43, 0u);
    store<U32>(frame, 48, value4);
    store<U32>(frame, 51, value2);
    value2 = recordwriters367(value3, value5);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(value5, 628)));
    store<U32>(frame, 3619, load<U32>(frame, 51));
    store<U32>(frame, 3616, load<U32>(frame, 48));
    store<U32>(frame, 48, 0u);
    store<U32>(frame, 51, 0u);
    value3 = recordwriters367((frame + 1328u), value2);
    store<U32>(value3, 0, 4428252u);
    value10 = U32(load<U16>(value2, 628));
    value4 = frame + 1988u;
    store<U32>(value4, 0, 0u);
    value13 = frame + 1984u;
    store<U8>(value13, 0, 0u);
    value14 = frame + 1976u;
    store<U8>(value14, 0, 0u);
    store<U8>((frame + 1972u), 0u, 0u);
    value15 = frame + 1968u;
    store<U8>(value15, 0, 0u);
    value16 = frame + 1956u;
    store<U16>(value16, 0, value10);
    store<U32>((frame + 1992u), 0u, load<U32>(frame, 3616));
    store<U32>((frame + 1995u), 0u, load<U32>(frame, 3619));
    store<U8>((frame + 2128u), 0u, 0u);
    value10 = frame + 2024u;
    store<U8>(value10, 0, 0u);
    value17 = frame + 2020u;
    store<U32>(value17, 0, 1u);
    value18 = frame + 2008u;
    store<U64>(value18, 0, 4719772410523796111ull);
    store<U8>((frame + 2005u), 0u, 0u);
    store<U16>((frame + 2003u), 0u, 0u);
    store<U32>(frame, 1999, 4294967040u);
    word0 = owners370(value2);
    value19 = frame + 2432u;
    store<U64>(value19, 0, (load<U64>((frame + 2288u), 0u)));
    value20 = frame + 2440u;
    store<U8>(value20, 0, U32(load<U8>((frame + 2296u), 0u)));
    store<U32>((frame + 2448u), 0u, load<U32>(frame, 2416));
    store<U32>((frame + 2451u), 0u, load<U32>(frame, 2419));
    value21 = frame + 2464u;
    store<U64>(value21, 0, (load<U64>((frame + 2264u), 0u)));
    store<U32>(frame, 2444, value9);
    store<U8>(frame, 2455, value6);
    store<U64>(frame, 2424, load<U64>(frame, 2280));
    store<U32>(frame, 2416, 0u);
    store<U32>(frame, 2419, 0u);
    store<U64>(frame, 2456, load<U64>(frame, 2256));
    value9 = frame + 2488u;
    store<U8>(value9, 0, U32(load<U8>((frame + 2160u), 0u)));
    value12 = frame + 2480u;
    store<U64>(value12, 0, (load<U64>((frame + 2152u), 0u)));
    store<U32>((frame + 2499u), 0u, load<U32>(frame, 2411));
    value22 = frame + 2512u;
    store<U64>(value22, 0, load<U64>(value7, 0));
    store<U32>(frame, 2492, value11);
    store<U8>(frame, 2503, value8);
    store<U64>(frame, 2472, load<U64>(frame, 2144));
    value2 = load<U32>(frame, 2408);
    store<U32>(frame, 2411, 0u);
    store<U32>(frame, 2408, 0u);
    store<U32>(frame, 2496, value2);
    store<U64>(frame, 2504, load<U64>(frame, 2176));
    store<U8>(frame, 2528, 0u);
    store<U32>(frame, 2524, 2u);
    word0 = copymemory((frame + 2529u), (frame + 2305u), 103u);
    store<U8>((frame + 2635u), 0u, U32(load<U8>((frame + 2304u), 0u)));
    store<U8>(frame, 2632, 0u);
    store<U16>(frame, 2633, U32(load<U16>(frame, 2302)));
    value2 = recordwriters367((frame + 2648u), value3);
    store<U32>(value2, 0, 4428252u);
    value8 = frame + 3296u;
    store<U64>(value8, 0, load<U64>(value14, 0));
    value11 = frame + 3304u;
    store<U8>(value11, 0, U32(load<U8>(value13, 0)));
    value23 = load<U64>(value4, 0);
    store<U64>(value4, 0, 0ull);
    value4 = frame + 1996u;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 3316u;
    store<U32>(value4, 0, value6);
    value13 = frame + 3328u;
    store<U64>(value13, 0, load<U64>(value18, 0));
    store<U16>(frame, 3276, U32(load<U16>(value16, 0)));
    store<U16>(frame, 3284, U32(load<U16>((frame + 1964u), 0u)));
    store<U64>(frame, 3288, load<U64>(value15, 0));
    store<U64>(frame, 3308, value23);
    store<U64>(frame, 3320, (load<U64>((frame + 2000u), 0u)));
    store<U32>(frame, 3340, load<U32>(value17, 0));
    copydest = copymemory((frame + 3344u), value10, 108u);
    value6 = frame + 2452u;
    value7 = load<U32>(value6, 0);
    store<U32>(value6, 0, 0u);
    store<U8>(frame, 3608, 0u);
    store<U8>(frame, 3464, 0u);
    store<U32>(frame, 3460, 1u);
    value14 = frame + 3632u;
    store<U8>(value14, 0, U32(load<U8>(value20, 0)));
    value15 = frame + 3624u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    value6 = frame + 3644u;
    store<U32>(value6, 0, value7);
    value16 = frame + 3656u;
    store<U64>(value16, 0, load<U64>(value21, 0));
    value23 = load<U64>(frame, 2444);
    store<U64>(frame, 2444, 0ull);
    store<U64>(frame, 3616, load<U64>(frame, 2424));
    store<U64>(frame, 3636, value23);
    store<U64>(frame, 3648, load<U64>(frame, 2456));
    value17 = frame + 3680u;
    store<U8>(value17, 0, U32(load<U8>(value9, 0)));
    value18 = frame + 3672u;
    store<U64>(value18, 0, load<U64>(value12, 0));
    store<U64>(frame, 3664, load<U64>(frame, 2472));
    value9 = frame + 3692u;
    value7 = frame + 2500u;
    store<U32>(value9, 0, load<U32>(value7, 0));
    store<U64>(frame, 3684, load<U64>(frame, 2492));
    store<U32>(value7, 0, 0u);
    store<U64>(frame, 2492, 0ull);
    value19 = frame + 3704u;
    store<U64>(value19, 0, load<U64>(value22, 0));
    store<U64>(frame, 3696, load<U64>(frame, 2504));
    store<U32>(frame, 3716, load<U32>(frame, 2524));
    copydest2 = copymemory((frame + 3720u), (frame + 2528u), 108u);
    store<U8>(frame, 3828, U32(load<U8>(frame, 2636)));
    value7 = recordwriters367((frame + 3840u), value2);
    store<U32>(value7, 0, 4428252u);
    value21 = frame + 4488u;
    store<U64>(value21, 0, load<U64>(value8, 0));
    value12 = frame + 4496u;
    store<U8>(value12, 0, U32(load<U8>(value11, 0)));
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 4508u;
    store<U32>(value4, 0, value8);
    value11 = frame + 4520u;
    store<U64>(value11, 0, load<U64>(value13, 0));
    store<U16>(frame, 4468, U32(load<U16>(frame, 3276)));
    store<U16>(frame, 4476, U32(load<U16>(frame, 3284)));
    store<U64>(frame, 4480, load<U64>(frame, 3288));
    value23 = load<U64>(frame, 3308);
    store<U64>(frame, 3308, 0ull);
    store<U64>(frame, 4500, value23);
    store<U64>(frame, 4512, load<U64>(frame, 3320));
    store<U32>(frame, 4532, load<U32>(frame, 3340));
    copydest3 = copymemory((frame + 4536u), copydest, 108u);
    store<U32>(frame, 4652, load<U32>(frame, 3460));
    copydest4 = copymemory((frame + 4656u), (frame + 3464u), 148u);
    value22 = frame + 4824u;
    store<U8>(value22, 0, U32(load<U8>(value14, 0)));
    value14 = frame + 4816u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    value8 = load<U32>(value6, 0);
    store<U32>(value6, 0, 0u);
    value6 = frame + 4836u;
    store<U32>(value6, 0, value8);
    value15 = frame + 4848u;
    store<U64>(value15, 0, load<U64>(value16, 0));
    value16 = frame + 4872u;
    store<U8>(value16, 0, U32(load<U8>(value17, 0)));
    value17 = frame + 4864u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U64>(frame, 4808, load<U64>(frame, 3616));
    value23 = load<U64>(frame, 3636);
    store<U64>(frame, 3636, 0ull);
    store<U64>(frame, 4828, value23);
    store<U64>(frame, 4840, load<U64>(frame, 3648));
    store<U64>(frame, 4856, load<U64>(frame, 3664));
    value8 = frame + 4884u;
    store<U32>(value8, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, 0u);
    value18 = frame + 4896u;
    store<U64>(value18, 0, load<U64>(value19, 0));
    store<U64>(frame, 4876, load<U64>(frame, 3684));
    store<U64>(frame, 3684, 0ull);
    store<U64>(frame, 4888, load<U64>(frame, 3696));
    store<U32>(frame, 4908, load<U32>(frame, 3716));
    copydest5 = copymemory((frame + 4912u), copydest2, 108u);
    store<U8>(frame, 5020, U32(load<U8>(frame, 3828)));
    value9 = recordwriters367((frame + 5032u), value7);
    store<U32>(value9, 0, 4428252u);
    value20 = frame + 5680u;
    store<U64>(value20, 0, load<U64>(value21, 0));
    value21 = frame + 5688u;
    store<U8>(value21, 0, U32(load<U8>(value12, 0)));
    value12 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value4 = frame + 5700u;
    store<U32>(value4, 0, value12);
    value12 = frame + 5712u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U16>(frame, 5660, U32(load<U16>(frame, 4468)));
    store<U16>(frame, 5668, U32(load<U16>(frame, 4476)));
    store<U64>(frame, 5672, load<U64>(frame, 4480));
    value23 = load<U64>(frame, 4500);
    store<U64>(frame, 4500, 0ull);
    store<U64>(frame, 5692, value23);
    store<U64>(frame, 5704, load<U64>(frame, 4512));
    store<U32>(frame, 5724, load<U32>(frame, 4532));
    copydest6 = copymemory((frame + 5728u), copydest3, 108u);
    store<U32>(frame, 5844, load<U32>(frame, 4652));
    copydest7 = copymemory((frame + 5848u), copydest4, 148u);
    store<U8>(input, 24, U32(load<U8>(value22, 0)));
    store<U64>(input, 16, load<U64>(value14, 0));
    store<U64>(input, 8, load<U64>(frame, 4808));
    store<U32>(input, 36, load<U32>(value6, 0));
    store<U64>(input, 28, load<U64>(frame, 4828));
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 4828, 0ull);
    store<U64>(input, 48, load<U64>(value15, 0));
    store<U64>(input, 40, load<U64>(frame, 4840));
    store<U8>(input, 72, U32(load<U8>(value16, 0)));
    store<U64>((input + 64u), 0u, load<U64>(value17, 0));
    store<U64>(input, 56, load<U64>(frame, 4856));
    store<U64>(input, 76, load<U64>(frame, 4876));
    store<U32>(input, 84, load<U32>(value8, 0));
    store<U32>(value8, 0, 0u);
    store<U64>(frame, 4876, 0ull);
    store<U64>(input, 96, load<U64>(value18, 0));
    store<U64>(input, 88, load<U64>(frame, 4888));
    store<U32>(input, 108, load<U32>(frame, 4908));
    word0 = copymemory((input + 112u), copydest5, 108u);
    store<U8>(input, 220, U32(load<U8>(frame, 5020)));
    store<U32>((recordwriters367((input + 232u), value9)), 0u, 4428252u);
    store<U16>(input, 860, U32(load<U16>(frame, 5660)));
    store<U16>(input, 868, U32(load<U16>(frame, 5668)));
    store<U8>(input, 888, U32(load<U8>(value21, 0)));
    store<U64>(input, 880, load<U64>(value20, 0));
    store<U64>(input, 872, load<U64>(frame, 5672));
    store<U32>(input, 900, load<U32>(value4, 0));
    store<U64>(input, 892, load<U64>(frame, 5692));
    store<U32>(value4, 0, 0u);
    store<U64>(frame, 5692, 0ull);
    store<U64>(input, 912, load<U64>(value12, 0));
    store<U64>(input, 904, load<U64>(frame, 5704));
    store<U32>(input, 924, load<U32>(frame, 5724));
    word0 = copymemory((input + 928u), copydest6, 108u);
    store<U32>((input + 1044u), 0u, load<U32>(frame, 5844));
    word0 = copymemory((input + 1048u), copydest7, 148u);
    word0 = owners370(value9);
    textview{frame, 4876}.release();
    textview{frame, 4828}.release();
    textview{frame, 4500}.release();
    word0 = owners370(value7);
    textview{frame, 3684}.release();
    textview{frame, 3636}.release();
    textview{frame, 3308}.release();
    word0 = owners370(value2);
    textview{frame, 2492}.release();
    textview{frame, 2444}.release();
    textview{frame, 1988}.release();
    word0 = owners370(value3);
    word0 = owners370(value5);
    word0 = owners370((frame + 56u));
    textview{frame, 2164}.release();
    textview{frame, 2228}.release();
    clientmem::popframe(frame, 6000);
    return;
done6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1233
void localization1233(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock2;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2, word3;
    F32 value18 = 0, value19 = 0, real2, real0;
    F32 roundedup;
    F32 roundedup2;
    F32 roundedup3;
    F32 roundedup4;
    frame = clientmem::pushframe(256);
    if (load<U8>(5650721u, 0)) goto done3;
    value1 = load<U8>(5650720u, 0);
    word0 = value1;
    if (!word0) goto done3;
    value14 = load<U32>(input, 8);
    if (!value14) {
        if (load<U8>(input, 20)) goto done3;
        store<U8>(input, 20, 1u);
        value3 = load<U32>((input - 24900u), 0u);
        allocatedblock = newblock(28u);
        store<U32>(allocatedblock, 12, 0u);
        store<U32>(allocatedblock, 0, 4429636u);
        store<U64>(allocatedblock, 4, 0ull);
        input = allocblock(64u);
        store<U32>(allocatedblock, 24, input);
        store<U32>(allocatedblock, 20, 64u);
        store<U8>(input, 0, 46u);
        store<U32>(allocatedblock, 16, 1u);
        value10 = load<U32>(value3, 1420);
        store<U32>(value3, 1420, (value10 + 1u));
        input = load<U32>((value3 + 1412u), 0u);
        word0 = input;
        value11 = load<U32>(value3, 1408);
        value5 = value11 + 1u;
        word1 = value5;
        if (word0 < word1) {
            input = input ? (input << 1) : 4u;
            do {
                value1 = input;
                input = value1 << 1;
            } while (value1 < value5);
            value7 = load<U32>((value3 + 1416u), 0u);
            allocatedblock2 = allocblock((value1 << 4));
            if (load<U32>(value3, 1408)) {
                do {
                    input = value6 << 4;
                    value8 = allocatedblock2 + input;
                    input = input + value7;
                    store<U32>(value8, 0, load<U32>(input, 0));
                    store<U32>(value8, 4, load<U32>(input, 4));
                    store<U32>(value8, 8, load<U32>(input, 8));
                    store<U64>(input, 4, 0ull);
                    store<U8>(value8, 12, U32(load<U8>(input, 12)));
                    indirect534(input);
                    ++value6;
                    word0 = value6;
                } while (word0 < load<U32>(value3, 1408));
            }
            freeblock(value7);
            store<U32>(value3, 1416, allocatedblock2);
            store<U32>(value3, 1412, value1);
        }
        input = (load<U32>((value3 + 1416u), 0u)) + (value11 << 4);
        store<U32>(input, 4, (allocatedblock + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, allocatedblock);
        store<U32>(value3, 1408, value5);
        goto done3;
    }
    value15 = load<U32>(input, 16);
    switch ((value1 - 1u)) {
        case 0: goto done13;
        case 1: goto done12;
        default: goto done3;
    }
done13:;
    store<U8>(5650721u, 0, 1u);
    if (load<U8>(6370596u, 0)) {
        value9 = load<U32>(6370592u, 0);
        goto done14;
    }
    store<U32>(frame, 32, 0u);
    value9 = browserint(4632611u, 303300u, (frame + 32u));
    store<U8>(6370596u, 0, 1u);
    store<U32>(6370592u, 0, value9);
done14:;
    value12 = textlength(value9);
    store<U32>(frame, 208, 4557500u);
    store<U32>(frame, 212, load<U32>(5650724u, 0));
    store<U32>(frame, 224, (frame + 208u));
    if (load<U8>(5402656u, 0)) {
        input = U32(load<U8>(5402655u, 0));
        goto done16;
    }
    input = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    input = input != 0u;
    store<U8>(5402655u, 0, input);
done16:;
    if (!(input & 255u)) {
        input = load<U32>(frame, 224);
        word0 = input;
        if (!word0) goto done3;
        store<U32>(frame, 232, 0u);
        word0 = input;
        word1 = frame + 232u;
        word2 = load<U32>(input, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done9;
    }
    if (!load<U8>(6302900u, 0)) {
        store<U64>(6302880u, 0, 0ull);
        store<U32>(6302876u, 0, 1u);
        store<U64>(6302888u, 0, 0ull);
        store<U32>(6302896u, 0, 1065353216u);
        store<U8>(6302900u, 0, 1u);
    }
    input = load<U32>(frame, 224);
    word0 = input;
    if (!word0) {
        store<U32>(frame, 184, 0u);
        goto done20;
    }
    if ((frame + 208u) == input) {
        input = frame + 168u;
        store<U32>(frame, 184, input);
        word0 = frame + 208u;
        word1 = input;
        word2 = load<U32>(frame, 208);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done20;
    }
    store<U32>(frame, 224, 0u);
    store<U32>(frame, 184, input);
done20:;
    value5 = load<U32>(6302876u, 0);
    store<U32>(6302876u, 0, (value5 + 1u));
    input = load<U32>(6302884u, 0);
    word0 = input;
    if (!word0) goto done11;
    value4 = input - 1u;
    word1 = value4;
    if (input & word1) {
        value3 = value5;
        if (value3 >= input) {
            value3 = urem(value5, input);
        }
        word0 = load<U32>(6302880u, 0) + (value3 << 2);
        value1 = load<U32>(word0, 0);
        word0 = value1;
        if (!word0) goto done11;
        do {
            value1 = load<U32>(value1, 0);
            word0 = value1;
            if (!word0) goto done11;
            value4 = load<U32>(value1, 4);
            word1 = value4;
            if (value5 != word1) {
                if (input <= value4) {
                    word0 = urem(value4, input);
                    goto done27;
                }
                word0 = value4;
            done27:;
                if (word0 != value3) goto done11;
            }
        } while (load<U32>(value1, 8) != value5);
        goto done10;
    }
    value3 = value4 & value5;
    word0 = load<U32>(6302880u, 0) + (value3 << 2);
    value1 = load<U32>(word0, 0);
    word0 = value1;
    if (!word0) goto done11;
    do {
        value1 = load<U32>(value1, 0);
        word0 = value1;
        if (!word0) goto done11;
        value8 = load<U32>(value1, 4);
        word1 = value8;
        if (U32(value5 != word1) & U32((value4 & value8) != value3)) goto done11;
    } while (load<U32>(value1, 8) != value5);
    goto done10;
done12:;
    if (load<U8>(5662554u, 0)) {
        clientstate::ensurediscovery();
        if (clientstate::discoveryactive::get()) goto done29;
    }
    store<U8>(5650720u, 0, 0u);
    goto done3;
done29:;
    store<U32>(frame, 200, 0u);
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, 0ull);
    store<U64>(frame, 176, 0ull);
    store<U64>(frame, 168, 0ull);
    if (S32(load<S8>(5650747u, 0)) >= 0) {
        store<U32>(frame, 176, load<U32>(5650744u, 0));
        store<U64>(frame, 168, load<U64>(5650736u, 0));
        goto done33;
    }
    word1 = load<U32>(5650736u, 0);
    word2 = load<U32>(5650740u, 0);
    word0 = assigninlinetext((frame + 168u), word1, word2);
done33:;
    input = load<U32>(5650764u, 0);
    word0 = input;
    value1 = load<S8>(5650771u, 0);
    word1 = value1;
    value1 = S32(value1) < 0;
    word2 = value1;
    if (word2 ? word0 : (word1 & 255u)) {
        if (!value1) {
            store<U32>(frame, 240, load<U32>(5650768u, 0));
            store<U64>(frame, 232, load<U64>(5650760u, 0));
            goto done40;
        }
        initterminatedtext((frame + 232u), load<U32>(5650760u, 0), input);
        goto done40;
    }
    if (load<U8>(6370604u, 0)) {
        input = load<U32>(6370600u, 0);
        goto done43;
    }
    input = localization399(77309806722ull);
    store<U8>(6370604u, 0, 1u);
    store<U32>(6370600u, 0, input);
done43:;
    formatlabel((frame + 160u), input, 0ull, 1u);
    input = load<U32>(frame, 164);
    word0 = input;
    if (word0 >= 4294967280u) goto done39;
    value4 = load<U32>(frame, 160);
    if (input >= 11u) {
        value8 = (input + 16u) & 4294967280u;
        value1 = newblock(value8);
        store<U32>(frame, 240, (value8 | 2147483648u));
        store<U32>(frame, 232, value1);
        store<U32>(frame, 236, input);
        goto done46;
    }
    store<U8>(frame, 243, input);
    value1 = frame + 232u;
    if (input) {
    done46:;
        word0 = copymemory(value1, value4, input);
    }
    store<U8>((input + value1), 0u, 0u);
done40:;
    value1 = load<U8>(frame, 243);
    input = U32(S32((value1 << 24)) >> (24 & 31));
    value10 = frame + 180u;
    if (S32(load<S8>(frame, 191)) >= 0) {
        if (S32(input) >= 0) {
            store<U64>(value10, 0, load<U64>(frame, 232));
            store<U32>(value10, 8, load<U32>(frame, 240));
            goto done48;
        }
        word1 = load<U32>(frame, 232);
        word2 = load<U32>(frame, 236);
        word0 = assigninlinetext(value10, word1, word2);
        goto done49;
    }
    word1 = load<U32>(frame, 232);
    input = S32(input) < 0;
    word2 = load<U32>(frame, 236);
    word0 = assignheaptext(value10, (input ? word1 : (frame + 232u)), (input ? word2 : value1));
done49:;
    textview{frame, 232}.release();
done48:;
    input = U32(load<S8>(frame, 191));
    value11 = frame + 192u;
    if (S32(load<S8>(frame, 203)) >= 0) {
        if (S32(input) >= 0) {
            store<U64>(value11, 0, load<U64>(value10, 0));
            store<U32>(value11, 8, load<U32>(value10, 8));
            goto done52;
        }
        word1 = load<U32>(frame, 180);
        word2 = load<U32>(frame, 184);
        word0 = assigninlinetext(value11, word1, word2);
        goto done52;
    }
    word1 = load<U32>(frame, 180);
    value1 = S32(input) < 0;
    word2 = load<U32>(frame, 184);
    word0 = assignheaptext(value11, (value1 ? word1 : value10), (value1 ? word2 : (input & 255u)));
done52:;
    if (load<U8>(6370596u, 0)) {
        value4 = load<U32>(6370592u, 0);
        goto done55;
    }
    store<U32>(frame, 128, 0u);
    value4 = browserint(4632611u, 303300u, (frame + 128u));
    store<U8>(6370596u, 0, 1u);
    store<U32>(6370592u, 0, value4);
done55:;
    input = textlength(value4);
    word0 = input;
    if (word0 >= 4294967280u) goto done39;
    if (input >= 11u) {
        value8 = (input + 16u) & 4294967280u;
        value1 = newblock(value8);
        store<U32>(frame, 240, (value8 | 2147483648u));
        store<U32>(frame, 232, value1);
        goto done58;
    }
    store<U8>(frame, 243, input);
    value1 = frame + 232u;
    if (input) {
    done58:;
        word0 = copymemory(value1, value4, input);
    }
    store<U8>((input + value1), 0u, 0u);
    textview{frame, 232}.release();
    store<U8>(5650721u, 0, 1u);
    if (load<U8>(6370596u, 0)) {
        value8 = load<U32>(6370592u, 0);
        goto done61;
    }
    store<U32>(frame, 112, 0u);
    value8 = browserint(4632611u, 303300u, (frame + 112u));
    store<U8>(6370596u, 0, 1u);
    store<U32>(6370592u, 0, value8);
done61:;
    value16 = textlength(value8);
    store<U32>(frame, 136, 4557536u);
    store<U32>(frame, 140, load<U32>(5650724u, 0));
    store<U32>(frame, 152, (frame + 136u));
    if (load<U8>(5402656u, 0)) {
        input = U32(load<U8>(5402655u, 0));
        goto done63;
    }
    input = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    input = input != 0u;
    store<U8>(5402655u, 0, input);
done63:;
    if (!(input & 255u)) {
        input = load<U32>(frame, 152);
        word0 = input;
        if (!word0) goto done35;
        store<U32>(frame, 160, 0u);
        word0 = input;
        word1 = frame + 160u;
        word2 = load<U32>(input, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done36;
    }
    if (!load<U8>(6302872u, 0)) {
        store<U64>(6302852u, 0, 0ull);
        store<U32>(6302848u, 0, 1u);
        store<U64>(6302860u, 0, 0ull);
        store<U32>(6302868u, 0, 1065353216u);
        store<U8>(6302872u, 0, 1u);
    }
    input = load<U32>(frame, 152);
    word0 = input;
    if (!word0) {
        store<U32>(frame, 248, 0u);
        goto done67;
    }
    if ((frame + 136u) == input) {
        input = frame + 232u;
        store<U32>(frame, 248, input);
        word0 = frame + 136u;
        word1 = input;
        word2 = load<U32>(frame, 136);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done67;
    }
    store<U32>(frame, 152, 0u);
    store<U32>(frame, 248, input);
done67:;
    value5 = load<U32>(6302848u, 0);
    store<U32>(6302848u, 0, (value5 + 1u));
    input = load<U32>(6302856u, 0);
    word0 = input;
    if (!word0) goto done38;
    value4 = input - 1u;
    word1 = value4;
    if (input & word1) {
        value3 = value5;
        if (value3 >= input) {
            value3 = urem(value5, input);
        }
        word0 = load<U32>(6302852u, 0) + (value3 << 2);
        value1 = load<U32>(word0, 0);
        word0 = value1;
        if (!word0) goto done38;
        do {
            value1 = load<U32>(value1, 0);
            word0 = value1;
            if (!word0) goto done38;
            value4 = load<U32>(value1, 4);
            word1 = value4;
            if (value5 != word1) {
                if (input <= value4) {
                    word0 = urem(value4, input);
                    goto done74;
                }
                word0 = value4;
            done74:;
                if (word0 != value3) goto done38;
            }
        } while (load<U32>(value1, 8) != value5);
        goto done37;
    }
    value3 = value4 & value5;
    word0 = load<U32>(6302852u, 0) + (value3 << 2);
    value1 = load<U32>(word0, 0);
    word0 = value1;
    if (!word0) goto done38;
    do {
        value1 = load<U32>(value1, 0);
        word0 = value1;
        if (!word0) goto done38;
        value6 = load<U32>(value1, 4);
        word1 = value6;
        if (U32(value5 != word1) & U32((value4 & value6) != value3)) goto done38;
    } while (load<U32>(value1, 8) != value5);
    goto done37;
done39:;
    abortapp();
    __builtin_trap();
done38:;
    value9 = newblock(40u);
    store<U32>(value9, 8, value5);
    value1 = load<U32>(frame, 248);
    word0 = value1;
    if (!word0) {
        store<U32>(value9, 32, 0u);
        goto done76;
    }
    if ((frame + 232u) == value1) {
        value1 = value9 + 16u;
        store<U32>(value9, 32, value1);
        word0 = frame + 232u;
        word1 = value1;
        word2 = load<U32>(frame, 232);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done76;
    }
    store<U32>(value9, 32, value1);
    store<U32>(frame, 248, 0u);
done76:;
    store<U32>(value9, 0, 0u);
    store<U32>(value9, 4, value5);
    value18 = F32((load<U32>(6302864u, 0) + 1u));
    real2 = value18;
    value19 = load<F32>(6302868u, 0);
    if (U32(real2 > (value19 * F32(input))) ? 0u : input) goto done79;
    word0 = 2u;
    input = U32(U32((input & (input - 1u)) != 0u) | U32(input < 3u)) | (input << 1);
    word1 = input;
    roundedup = __builtin_ceilf((value18 / value19));
    if (U32(roundedup < 4294967296.0f) & U32(roundedup >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(roundedup);
        goto done83;
    }
    word2 = 0u;
done83:;
    value1 = word2;
    input = U32(input > value1) ? word1 : word2;
    word1 = input;
    if (word1 == 1u) goto done82;
    word0 = input;
    if (!(input & (input - 1u))) goto done82;
    word0 = recordreaders843(input);
done82:;
    value4 = word0;
    input = load<U32>(6302856u, 0);
    word1 = input;
    if (word0 <= word1) {
        if (input <= value4) goto done80;
        value3 = U32(input < 3u);
        real0 = F32(load<U32>(6302864u, 0));
        real0 = real0 / load<F32>(6302868u, 0);
        roundedup2 = __builtin_ceilf(real0);
        if (U32(roundedup2 < 4294967296.0f) & U32(roundedup2 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(roundedup2);
            goto done86;
        }
        word0 = 0u;
    done86:;
        value1 = word0;
        word0 = input;
        word1 = value4;
        if (value3) goto done89;
        if (U32(__builtin_popcountg(input)) > 1u) goto done89;
        word3 = 1u << ((32u - U32(__builtin_clzg((value1 - 1u), 32))) & 31);
        word2 = U32(value1 < 2u) ? value1 : word3;
        goto done88;
    done89:;
        word2 = recordreaders843(value1);
    done88:;
        value1 = word2;
        value4 = U32(value1 < value4) ? word1 : word2;
        word1 = value4;
        if (word0 <= word1) {
            input = load<U32>(6302856u, 0);
            goto done80;
        }
        if (!value4) goto done81;
    }
    if (value4 >= 1073741824u) goto done2;
    input = 0u;
    allocatedblock3 = newblock((value4 << 2));
    value1 = load<U32>(6302852u, 0);
    store<U32>(6302852u, 0, allocatedblock3);
    if (value1) {
        freeblock(value1);
    }
    store<U32>(6302856u, 0, value4);
    value12 = value4 - 1u;
    if (value12 >= 3u) {
        value3 = value4 & 4294967292u;
        do {
            value1 = input << 2;
            store<U32>((value1 + load<U32>(6302852u, 0)), 0u, 0u);
            store<U32>((load<U32>(6302852u, 0) + (value1 | 4u)), 0u, 0u);
            store<U32>((load<U32>(6302852u, 0) + (value1 | 8u)), 0u, 0u);
            store<U32>((load<U32>(6302852u, 0) + (value1 | 12u)), 0u, 0u);
            input = input + 4u;
            word0 = input;
        } while (word0 != value3);
    }
    value3 = value4 & 3u;
    if (value3) {
        value1 = 0u;
        do {
            store<U32>((load<U32>(6302852u, 0) + (input << 2)), 0u, 0u);
            ++input;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
    }
    value3 = load<U32>(6302860u, 0);
    if (!value3) {
        input = value4;
        goto done80;
    }
    value7 = load<U32>(value3, 4);
    if (value4 & (value4 - 1u)) {
        if (value4 <= value7) {
            value7 = urem(value7, value4);
        }
        store<U32>((load<U32>(6302852u, 0) + (value7 << 2)), 0u, 6302860u);
        value1 = load<U32>(value3, 0);
        if (value1) goto done97;
        input = value4;
        goto done80;
    }
    value7 = value7 & value12;
    store<U32>((load<U32>(6302852u, 0) + (value7 << 2)), 0u, 6302860u);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    if (!word0) {
        input = value4;
        goto done80;
    }
    do {
        value6 = load<U32>(value1, 4) & value12;
        word1 = value6;
        if (value7 == word1) {
            value3 = value1;
            goto done102;
        }
        input = value1;
        value13 = value6 << 2;
        value17 = value13 + load<U32>(6302852u, 0);
        if (load<U32>(value17, 0)) {
            do {
                value6 = input;
                input = load<U32>(value6, 0);
                word0 = input;
                if (!word0) {
                    input = 0u;
                    goto done106;
                }
                word0 = load<U32>(value1, 8);
            } while (word0 == load<U32>(input, 8));
        done106:;
            store<U32>(value3, 0, input);
            word1 = load<U32>(6302852u, 0) + value13;
            word1 = load<U32>(word1, 0);
            store<U32>(value6, 0, load<U32>(word1, 0));
            word0 = load<U32>(6302852u, 0) + value13;
            store<U32>(load<U32>(word0, 0), 0u, value1);
            goto done102;
        }
        store<U32>(value17, 0, value3);
        value3 = value1;
        value7 = value6;
    done102:;
        value1 = load<U32>(value3, 0);
    } while (value1);
    input = value4;
    goto done80;
done97:;
    do {
        value6 = load<U32>(value1, 4);
        word1 = value6;
        if (value4 <= word1) {
            value6 = urem(value6, value4);
        }
        if (value6 == value7) {
            value3 = value1;
            goto done110;
        }
        input = value1;
        value12 = value6 << 2;
        value13 = value12 + load<U32>(6302852u, 0);
        if (!load<U32>(value13, 0)) {
            store<U32>(value13, 0, value3);
            value3 = value1;
            value7 = value6;
            goto done110;
        }
        do {
            value6 = input;
            input = load<U32>(value6, 0);
            word0 = input;
            if (!word0) {
                input = 0u;
                goto done114;
            }
            word0 = load<U32>(value1, 8);
        } while (word0 == load<U32>(input, 8));
    done114:;
        store<U32>(value3, 0, input);
        word1 = load<U32>(6302852u, 0) + value12;
        word1 = load<U32>(word1, 0);
        store<U32>(value6, 0, load<U32>(word1, 0));
        word0 = load<U32>(6302852u, 0) + value12;
        store<U32>(load<U32>(word0, 0), 0u, value1);
    done110:;
        value1 = load<U32>(value3, 0);
    } while (value1);
    input = value4;
    goto done80;
done81:;
    input = 0u;
    value1 = load<U32>(6302852u, 0);
    store<U32>(6302852u, 0, 0u);
    if (value1) {
        freeblock(value1);
    }
    store<U32>(6302856u, 0, 0u);
done80:;
    value1 = input - 1u;
    word1 = value1;
    if (!(input & word1)) {
        value3 = value1 & value5;
        goto done79;
    }
    if (input > value5) {
        value3 = value5;
        goto done79;
    }
    value3 = urem(value5, input);
done79:;
    value3 = load<U32>(6302852u, 0) + (value3 << 2);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    if (!word0) {
        store<U32>(value9, 0, load<U32>(6302860u, 0));
        store<U32>(6302860u, 0, value9);
        store<U32>(value3, 0, 6302860u);
        value1 = load<U32>(value9, 0);
        word0 = value1;
        if (!word0) goto done119;
        value1 = load<U32>(value1, 4);
        value3 = input - 1u;
        word1 = value3;
        if (!(input & word1)) {
            value1 = value1 & value3;
            goto done122;
        }
        if (input > value1) goto done122;
        value1 = urem(value1, input);
    done122:;
        value1 = load<U32>(6302852u, 0) + (value1 << 2);
        goto done120;
    }
    store<U32>(value9, 0, load<U32>(value1, 0));
done120:;
    store<U32>(value1, 0, value9);
done119:;
    store<U32>(6302864u, 0, (load<U32>(6302864u, 0) + 1u));
done37:;
    input = load<U32>(frame, 248);
    word0 = input;
    if (word0 == (frame + 232u)) {
        input = frame + 232u;
        word0 = load<U32>(frame, 232) + 16u;
        goto done125;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done125:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((frame + 64u), 0u, 8u);
    store<U32>(frame, 84, value15);
    store<U32>(frame, 88, value14);
    word1 = load<U32>(frame, 168);
    input = load<U8>(frame, 179);
    value1 = S32(S8(input)) < 0;
    store<U32>(frame, 68, (value1 ? word1 : (frame + 168u)));
    word1 = load<U32>(frame, 172);
    store<U32>(frame, 72, (value1 ? word1 : input));
    word1 = load<U32>(frame, 180);
    input = load<U8>(frame, 191);
    value1 = S32(S8(input)) < 0;
    store<U32>(frame, 76, (value1 ? word1 : value10));
    word1 = load<U32>(frame, 184);
    store<U32>(frame, 80, (value1 ? word1 : input));
    word1 = load<U32>(frame, 192);
    input = load<U8>(frame, 203);
    value1 = S32(S8(input)) < 0;
    store<U32>(frame, 92, (value1 ? word1 : value11));
    word1 = load<U32>(frame, 196);
    store<U32>(frame, 96, (value1 ? word1 : input));
    store<U32>(frame, 48, value5);
    store<U32>(frame, 52, value8);
    store<U32>(frame, 56, value16);
    store<U32>(frame, 60, 381629u);
    word0 = browserint(4616735u, 443368u, (frame + 48u));
done36:;
    input = load<U32>(frame, 152);
    word0 = input;
    if (word0 == (frame + 136u)) {
        input = frame + 136u;
        word0 = load<U32>(frame, 136) + 16u;
        goto done127;
    }
    if (!input) goto done35;
    word0 = load<U32>(input, 0) + 20u;
done127:;
    value1 = word0;
    word0 = input;
    word1 = load<U32>(value1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done35:;
    textview{frame, 192}.release();
    textview{frame, 180}.release();
    if (S32(load<S8>(frame, 179)) >= 0) goto done3;
    freeblock(load<U32>(frame, 168));
    goto done3;
done11:;
    value7 = newblock(40u);
    store<U32>(value7, 8, value5);
    value1 = load<U32>(frame, 184);
    word0 = value1;
    if (!word0) {
        store<U32>(value7, 32, 0u);
        goto done131;
    }
    if ((frame + 168u) == value1) {
        value1 = value7 + 16u;
        store<U32>(value7, 32, value1);
        word0 = frame + 168u;
        word1 = value1;
        word2 = load<U32>(frame, 168);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done131;
    }
    store<U32>(value7, 32, value1);
    store<U32>(frame, 184, 0u);
done131:;
    store<U32>(value7, 0, 0u);
    store<U32>(value7, 4, value5);
    value18 = F32((load<U32>(6302892u, 0) + 1u));
    real2 = value18;
    value19 = load<F32>(6302896u, 0);
    if (U32(real2 > (value19 * F32(input))) ? 0u : input) goto done134;
    word0 = 2u;
    input = U32(U32((input & (input - 1u)) != 0u) | U32(input < 3u)) | (input << 1);
    word1 = input;
    roundedup3 = __builtin_ceilf((value18 / value19));
    if (U32(roundedup3 < 4294967296.0f) & U32(roundedup3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(roundedup3);
        goto done138;
    }
    word2 = 0u;
done138:;
    value1 = word2;
    input = U32(input > value1) ? word1 : word2;
    word1 = input;
    if (word1 == 1u) goto done137;
    word0 = input;
    if (!(input & (input - 1u))) goto done137;
    word0 = recordreaders843(input);
done137:;
    value4 = word0;
    input = load<U32>(6302884u, 0);
    word1 = input;
    if (word0 <= word1) {
        if (input <= value4) goto done135;
        value3 = U32(input < 3u);
        real0 = F32(load<U32>(6302892u, 0));
        real0 = real0 / load<F32>(6302896u, 0);
        roundedup4 = __builtin_ceilf(real0);
        if (U32(roundedup4 < 4294967296.0f) & U32(roundedup4 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(roundedup4);
            goto done141;
        }
        word0 = 0u;
    done141:;
        value1 = word0;
        word0 = input;
        word1 = value4;
        if (value3) goto done144;
        if (U32(__builtin_popcountg(input)) > 1u) goto done144;
        word3 = 1u << ((32u - U32(__builtin_clzg((value1 - 1u), 32))) & 31);
        word2 = U32(value1 < 2u) ? value1 : word3;
        goto done143;
    done144:;
        word2 = recordreaders843(value1);
    done143:;
        value1 = word2;
        value4 = U32(value1 < value4) ? word1 : word2;
        word1 = value4;
        if (word0 <= word1) {
            input = load<U32>(6302884u, 0);
            goto done135;
        }
        if (!value4) goto done136;
    }
    if (value4 >= 1073741824u) goto done2;
    input = 0u;
    allocatedblock4 = newblock((value4 << 2));
    value1 = load<U32>(6302880u, 0);
    store<U32>(6302880u, 0, allocatedblock4);
    if (value1) {
        freeblock(value1);
    }
    store<U32>(6302884u, 0, value4);
    value10 = value4 - 1u;
    word0 = value10;
    if (word0 >= 3u) {
        value3 = value4 & 4294967292u;
        do {
            value1 = input << 2;
            store<U32>((value1 + load<U32>(6302880u, 0)), 0u, 0u);
            store<U32>((load<U32>(6302880u, 0) + (value1 | 4u)), 0u, 0u);
            store<U32>((load<U32>(6302880u, 0) + (value1 | 8u)), 0u, 0u);
            store<U32>((load<U32>(6302880u, 0) + (value1 | 12u)), 0u, 0u);
            input = input + 4u;
            word0 = input;
        } while (word0 != value3);
    }
    value3 = value4 & 3u;
    if (value3) {
        value1 = 0u;
        do {
            store<U32>((load<U32>(6302880u, 0) + (input << 2)), 0u, 0u);
            ++input;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
    }
    value3 = load<U32>(6302888u, 0);
    if (!value3) {
        input = value4;
        goto done135;
    }
    value8 = load<U32>(value3, 4);
    if (value4 & (value4 - 1u)) {
        if (value4 <= value8) {
            value8 = urem(value8, value4);
        }
        store<U32>((load<U32>(6302880u, 0) + (value8 << 2)), 0u, 6302888u);
        value1 = load<U32>(value3, 0);
        if (value1) goto done152;
        input = value4;
        goto done135;
    }
    value8 = value8 & value10;
    store<U32>((load<U32>(6302880u, 0) + (value8 << 2)), 0u, 6302888u);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    if (!word0) {
        input = value4;
        goto done135;
    }
    do {
        value6 = load<U32>(value1, 4) & value10;
        word1 = value6;
        if (value8 == word1) {
            value3 = value1;
            goto done157;
        }
        input = value1;
        value11 = value6 << 2;
        value13 = value11 + load<U32>(6302880u, 0);
        if (load<U32>(value13, 0)) {
            do {
                value6 = input;
                input = load<U32>(value6, 0);
                word0 = input;
                if (!word0) {
                    input = 0u;
                    goto done161;
                }
                word0 = load<U32>(value1, 8);
            } while (word0 == load<U32>(input, 8));
        done161:;
            store<U32>(value3, 0, input);
            word1 = load<U32>(6302880u, 0) + value11;
            word1 = load<U32>(word1, 0);
            store<U32>(value6, 0, load<U32>(word1, 0));
            word0 = load<U32>(6302880u, 0) + value11;
            store<U32>(load<U32>(word0, 0), 0u, value1);
            goto done157;
        }
        store<U32>(value13, 0, value3);
        value3 = value1;
        value8 = value6;
    done157:;
        value1 = load<U32>(value3, 0);
    } while (value1);
    input = value4;
    goto done135;
done152:;
    do {
        value6 = load<U32>(value1, 4);
        word1 = value6;
        if (value4 <= word1) {
            value6 = urem(value6, value4);
        }
        if (value6 == value8) {
            value3 = value1;
            goto done165;
        }
        input = value1;
        value10 = value6 << 2;
        value11 = value10 + load<U32>(6302880u, 0);
        word0 = value11;
        if (!load<U32>(word0, 0)) {
            store<U32>(value11, 0, value3);
            value3 = value1;
            value8 = value6;
            goto done165;
        }
        do {
            value6 = input;
            input = load<U32>(value6, 0);
            word0 = input;
            if (!word0) {
                input = 0u;
                goto done169;
            }
            word0 = load<U32>(value1, 8);
        } while (word0 == load<U32>(input, 8));
    done169:;
        store<U32>(value3, 0, input);
        word1 = load<U32>(6302880u, 0) + value10;
        word1 = load<U32>(word1, 0);
        store<U32>(value6, 0, load<U32>(word1, 0));
        word0 = load<U32>(6302880u, 0) + value10;
        store<U32>(load<U32>(word0, 0), 0u, value1);
    done165:;
        value1 = load<U32>(value3, 0);
    } while (value1);
    input = value4;
    goto done135;
done136:;
    input = 0u;
    value1 = load<U32>(6302880u, 0);
    store<U32>(6302880u, 0, 0u);
    if (value1) {
        freeblock(value1);
    }
    store<U32>(6302884u, 0, 0u);
done135:;
    value1 = input - 1u;
    word1 = value1;
    if (!(input & word1)) {
        value3 = value1 & value5;
        goto done134;
    }
    if (input > value5) {
        value3 = value5;
        goto done134;
    }
    value3 = urem(value5, input);
done134:;
    value3 = load<U32>(6302880u, 0) + (value3 << 2);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    if (!word0) {
        store<U32>(value7, 0, load<U32>(6302888u, 0));
        store<U32>(6302888u, 0, value7);
        store<U32>(value3, 0, 6302888u);
        value1 = load<U32>(value7, 0);
        word0 = value1;
        if (!word0) goto done174;
        value1 = load<U32>(value1, 4);
        value3 = input - 1u;
        word1 = value3;
        if (!(input & word1)) {
            value1 = value1 & value3;
            goto done177;
        }
        if (input > value1) goto done177;
        value1 = urem(value1, input);
    done177:;
        value1 = load<U32>(6302880u, 0) + (value1 << 2);
        goto done175;
    }
    store<U32>(value7, 0, load<U32>(value1, 0));
done175:;
    store<U32>(value1, 0, value7);
done174:;
    store<U32>(6302892u, 0, (load<U32>(6302892u, 0) + 1u));
done10:;
    input = load<U32>(frame, 184);
    word0 = input;
    if (word0 == (frame + 168u)) {
        input = frame + 168u;
        word0 = load<U32>(frame, 168) + 16u;
        goto done180;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done180:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 16, value14);
    store<U32>(frame, 12, value15);
    store<U32>(frame, 8, value12);
    store<U32>(frame, 4, value9);
    store<U32>(frame, 0, value5);
    word0 = browserint(4618435u, 443382u, frame);
done9:;
    input = load<U32>(frame, 224);
    word0 = input;
    if (word0 == (frame + 208u)) {
        input = frame + 208u;
        word0 = load<U32>(frame, 208) + 16u;
        goto done182;
    }
    if (!input) goto done3;
    word0 = load<U32>(input, 0) + 20u;
done182:;
    value1 = word0;
    word0 = input;
    word1 = load<U32>(value1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    clientmem::popframe(frame, 256);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1264
void localization1264(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word3;
    frame = clientmem::pushframe(144);
    if (load<U8>(5438072u, 0)) {
        value3 = load<U32>(5438068u, 0);
        goto done2;
    }
    word0 = frame + 104u;
    if (load<U8>(6303100u, 0)) {
        word1 = load<U32>(6303096u, 0);
        goto done4;
    }
    value3 = localization399(81604770792ull);
    store<U8>(6303100u, 0, 1u);
    store<U32>(6303096u, 0, value3);
    word1 = value3;
done4:;
    formatlabel(word0, word1, 0ull, 1u);
    word1 = load<U32>(frame, 104);
    recordwriters2463((frame + 112u), word1, load<U32>(frame, 108));
    store<U8>(5438072u, 0, 1u);
    word1 = load<U32>(frame, 112);
    word3 = load<U8>(frame, 116);
    value3 = word3 ? word1 : 1000u;
    store<U32>(5438068u, 0, value3);
done2:;
    if (!load<U8>(5438080u, 0)) {
        store<U8>(5438080u, 0, 1u);
        store<U32>(5438076u, 0, (value3 * value3));
    }
    if (S32(arg2) < S32(value3)) {
        store<U32>(frame, 0, arg2);
        word0 = recordwriters440((frame + 112u), 32u, 401274u, frame);
        if (load<U8>(6303108u, 0)) {
            arg2 = load<U32>(6303104u, 0);
            goto done9;
        }
        arg2 = localization399(73014867065ull);
        store<U8>(6303108u, 0, 1u);
        store<U32>(6303104u, 0, arg2);
    done9:;
        goto done7;
    }
    value4 = load<U32>(5438076u, 0);
    if (S32(arg2) < S32(value4)) {
        value4 = sdiv<S32>(arg2, value3);
        if (arg2 == (value4 * value3)) {
            store<U32>(frame, 16, value4);
            word0 = recordwriters440((frame + 112u), 32u, 401274u, (frame + 16u));
            if (load<U8>(6303116u, 0)) {
                arg2 = load<U32>(6303112u, 0);
                goto done13;
            }
            arg2 = localization399(73014866487ull);
            store<U8>(6303116u, 0, 1u);
            store<U32>(6303112u, 0, arg2);
        done13:;
            goto done7;
        }
        if (S32(arg2) < S32((value3 * 10u))) {
            store<F64>(frame, 32, (F64(S32(arg2)) / F64(S32(value3))));
            word0 = recordwriters440((frame + 112u), 32u, 393295u, (frame + 32u));
            if (load<U8>(6303124u, 0)) {
                arg2 = load<U32>(6303120u, 0);
                goto done16;
            }
            arg2 = localization399(73014866487ull);
            store<U8>(6303124u, 0, 1u);
            store<U32>(6303120u, 0, arg2);
        done16:;
            goto done7;
        }
        store<U32>(frame, 48, value4);
        word0 = recordwriters440((frame + 112u), 32u, 401274u, (frame + 48u));
        if (load<U8>(6303132u, 0)) {
            arg2 = load<U32>(6303128u, 0);
            goto done18;
        }
        arg2 = localization399(73014866487ull);
        store<U8>(6303132u, 0, 1u);
        store<U32>(6303128u, 0, arg2);
    done18:;
        goto done7;
    }
    store<U32>(frame, 64, sdiv<S32>(arg2, value4));
    word0 = recordwriters440((frame + 112u), 32u, 401274u, (frame + 64u));
    if (load<U8>(6303140u, 0)) {
        arg2 = load<U32>(6303136u, 0);
        goto done20;
    }
    arg2 = localization399(73014865552ull);
    store<U8>(6303140u, 0, 1u);
    store<U32>(6303136u, 0, arg2);
done20:;
done7:;
    value3 = frame + 112u;
    store<U32>(frame, 80, value3);
    value3 = textlength(value3);
    store<U8>(frame, 88, 11u);
    store<U32>(frame, 84, value3);
    formatlabel((frame + 96u), arg2, ((U64((frame + 80u))) | 4294967296ull), 1u);
    word0 = arg1;
    word1 = load<U32>(frame, 96);
    arg1 = load<U32>(frame, 100);
    arg1 = U32(arg1 < 31u) ? arg1 : 31u;
    store<U8>((copymemory(word0, word1, arg1) + arg1), 0u, 0u);
    clientmem::popframe(frame, 144);
}

// 原函式 1442
void localization1442(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    F64 value6 = 0, value7 = 0, decimal0;
    frame = clientmem::pushframe(32);
    clientstate::ensurediscovery();
    value4 = 4601969u;
    if (!clientstate::discoveryactive::get()) goto done4;
    value3 = load<U8>(clientmem::worldactive, 0);
    word2 = value3;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done4;
    if (!load<U8>(5661296u, 0)) goto done4;
    value6 = load<F64>(5661288u, 0);
    decimal0 = value6;
    word1 = load<U32>((value3 ? clientmem::worldbase : 0u), 1396u);
    value7 = load<F64>(word1, 536);
    if (!U32(decimal0 > value7)) goto done4;
    value6 = value6 - value7;
    if (load<U8>(6370524u, 0)) {
        value2 = load<U32>(6370520u, 0);
        goto done5;
    }
    buffers386((frame + 8u), 85899731501ull);
    word0 = 6370520u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 385581u);
        store<U32>(frame, 0, 20u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done7;
    }
    word1 = load<U32>(frame, 8);
done7:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6370524u, 0, 1u);
done5:;
    store<U8>(frame, 16, 10u);
    store<F64>(frame, 8, value6);
    formatlabel((frame + 24u), value2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    value2 = load<U32>(frame, 28);
    value4 = load<U32>(frame, 24);
done4:;
    value3 = input + 20u;
    word1 = textview{input, 20}.size(value5);
    if (value2 == word1) {
        if (!value2) goto done9;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value3), value4, value2))) goto done9;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value3, value4, value2);
done9:;
    clientmem::popframe(frame, 32);
}

// 原函式 1453
void localization1453(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(48);
    clientstate::ensurediscovery();
    value2 = 4601969u;
    word0 = 0u;
    if (!clientstate::discoveryactive::get()) goto done4;
    word0 = 0u;
    value5 = load<U32>(5650752u, 0);
    word1 = value5;
    value3 = load<U8>(5650759u, 0);
    word2 = value3;
    value4 = S32((value3 << 24)) >> (24 & 31);
    if (!U32(U32(S32(value4) < 0) ? word1 : word2)) goto done4;
    if (load<U8>(4656689u, 0)) {
        if (load<U8>(6485724u, 0)) {
            value2 = load<U32>(6485720u, 0);
            goto done6;
        }
        buffers386((frame + 24u), 81604794685ull);
        word0 = 6485720u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 20, 416061u);
            store<U32>(frame, 16, 19u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done8;
        }
        word1 = load<U32>(frame, 24);
    done8:;
        value2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6485724u, 0, 1u);
        value5 = load<U32>(5650752u, 0);
        value3 = load<U8>(5650759u, 0);
        value4 = value3;
        word0 = value4;
    done6:;
        store<U8>(frame, 32, 11u);
        word2 = value3;
        value3 = S32(S8(value4)) < 0;
        store<U32>(frame, 28, (value3 ? value5 : word2));
        word1 = load<U32>(5650748u, 0);
        store<U32>(frame, 24, (value3 ? word1 : 5650748u));
        formatlabel((frame + 40u), value2, ((U64((frame + 24u))) | 4294967296ull), 1u);
        value2 = load<U32>(frame, 40);
        word0 = load<U32>(frame, 44);
        goto done4;
    }
    if (load<U8>(6485732u, 0)) {
        value2 = load<U32>(6485728u, 0);
        goto done10;
    }
    buffers386((frame + 24u), 107374566678ull);
    word0 = 6485728u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 4, 384278u);
        store<U32>(frame, 0, 25u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 24);
done12:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485732u, 0, 1u);
done10:;
    formatlabel((frame + 24u), value2, 0ull, 1u);
    value2 = load<U32>(frame, 24);
    word0 = load<U32>(frame, 28);
done4:;
    value3 = word0;
    value5 = input + 20u;
    word1 = load<U32>(input, 24);
    value4 = load<U8>(input, 31);
    word2 = value4;
    value4 = S32(S8(value4)) < 0;
    if (value3 == (value4 ? word1 : word2)) {
        if (!value3) goto done14;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value2, value3))) goto done14;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value2, value3);
done14:;
    if (load<F32>(input, 44) == 16.0f) goto done18;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done18;
    store<U8>(input, 16, 0u);
done18:;
    clientmem::popframe(frame, 48);
}

// 原函式 1466
void localization1466(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2, word3;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(6277388u, 0)) {
        value3 = load<U32>(6277384u, 0);
        goto done2;
    }
    buffers386((frame + 16u), 47245035920ull);
    word0 = 6277384u;
    if (!load<U8>(frame, 20)) {
        store<U32>(frame, 4, 395664u);
        store<U32>(frame, 0, 11u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 16);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277388u, 0, 1u);
done2:;
    value2 = load<U32>(input, 0);
    store<U32>(frame, 44, value2);
    store<U32>(frame, 40, (frame + 44u));
    clientstate::ensurediscovery();
    word0 = value2 * 3u;
    value2 = clientstate::discoveryactive::get();
    value2 = value2 ? ((word0 + (value2 ? 5661144u : 10416u)) + 4u) : 6277389u;
    value4 = load<U8>(value2, 2);
    word0 = value4;
    if (word0 != 255u) {
        store<U32>(frame, 32, (frame + 40u));
        word0 = frame + 8u;
        value5 = frame + 32u;
        word1 = value5;
        word2 = value2;
        word3 = load<U32>(((value4 << 2) + 4429764u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(frame, 24, 12u);
        store<U16>(frame, 16, U32(load<U16>(frame, 8)));
        formatlabel(value5, value3, ((U64((frame + 16u))) | 4294967296ull), 1u);
        value3 = input + 24u;
        value7 = load<U64>(frame, 32);
        value2 = U32(value7);
        value4 = textview{input, 24}.size(value5);
        word0 = value4;
        value6 = U32((value7 >> (32ull & 63)));
        if (word0 == value6) {
            if (!value4) goto done9;
            word0 = load<U32>(value3, 0);
            if (!(comparebytes((value5 ? word0 : value3), value2, value4))) goto done9;
        }
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (load<U8>(input, 20)) {
            store<U8>(input, 20, 0u);
        }
        assigntextbytes(value3, value2, value6);
    done9:;
        clientmem::popframe(frame, 48);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1961
void localization1961(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, scratch4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 word0, word1, word2, word3;
    U64 value14 = 0, value15 = 0;
    frame = clientmem::pushframe(144);
    value3 = load<U32>(arg2, 4);
    word0 = value3;
    if (!word0) goto done3;
    value6 = load<U32>(arg2, 0);
    word0 = value6;
    if (!(U32(load<U8>(word0, 0)) == 47u)) goto branch4;
    word0 = load<U32>((arg1 - 25376u), 0u);
    arg1 = load<U32>(word0, 1388);
    if (value3 < 3u) goto done5;
    arg2 = U32(load<U8>(value6, 1)) - 9u;
    word0 = arg2;
    if (word0 > 23u) goto done5;
    if (!((1u << (arg2 & 31)) & 8388635u)) goto done5;
    if (load<U8>(6262872u, 0)) {
        arg2 = load<U32>(6262868u, 0);
        goto done6;
    }
    buffers386((frame + 24u), 120259462637ull);
    word0 = 6262868u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 378349u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 24);
done8:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262872u, 0, 1u);
done6:;
    formatlabel((frame + 112u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 112), 443314u);
    goto done3;
done5:;
    browserhooks846((frame + 24u), value6, value3, 4294967295u);
    if (load<U32>(frame, 24)) {
        value14 = U64(value6) | (U64(value3) << (32ull & 63));
        scratch4 = arg1 + 25347u;
        value5 = scratch4 - 25347u;
        word0 = load<U32>(frame, 32);
        value15 = load<U64>(word0, 0);
        arg1 = U32((value15 >> (32ull & 63)));
        value7 = U32(value15);
        arg2 = 5310128u;
        do {
            value15 = load<U64>(arg2, 0);
            if (arg1 != (U32((value15 >> (32ull & 63))))) goto done13;
            if (arg1) {
                if (comparebytes(value7, U32(value15), arg1)) goto done13;
            }
            if (load<U8>(arg2, 8)) {
                word0 = load<U32>(value5, 0);
                if (!load<U8>(word0, 6)) goto done13;
            }
            value3 = load<U32>(arg2, 76);
            arg1 = scratch4 + U32(S32(value3) >> (1 & 31));
            arg2 = load<U32>(arg2, 72);
            if (value3 & 1u) {
                word0 = load<U32>(arg1, 0) + arg2;
                arg2 = load<U32>(word0, 0);
            }
            store<U64>(frame, 8, value14);
            store<U64>(frame, 88, value14);
            word0 = arg1;
            word1 = frame + 8u;
            word2 = frame + 24u;
            reinterpret_cast<void(*)(U32, U32, U32)>(arg2)(word0, word1, word2);
            goto done10;
        done13:;
            arg2 = arg2 + 88u;
            word0 = arg2;
        } while (word0 != 5311976u);
        arg2 = 5311984u;
        do {
            value14 = load<U64>(arg2, 0);
            if (arg1 != (U32((value14 >> (32ull & 63))))) goto done18;
            if (arg1) {
                if (comparebytes(value7, U32(value14), arg1)) goto done18;
            }
            scratch4 = load<U32>(value5, 0);
            if (load<U8>(arg2, 8)) {
                if (!load<U8>(scratch4, 6)) goto done18;
            }
            if (value3 >= 4294967280u) goto done2;
            if (value3 >= 11u) {
                arg1 = (value3 + 16u) & 4294967280u;
                arg2 = newblock(arg1);
                store<U32>(frame, 136, (arg1 | 2147483648u));
                store<U32>(frame, 128, arg2);
                store<U32>(frame, 132, value3);
                goto done21;
            }
            store<U8>(frame, 139, value3);
            arg2 = frame + 128u;
        done21:;
            store<U8>((copymemory(arg2, value6, value3) + value3), 0u, 0u);
            value3 = newblock(28u);
            store<U32>(value3, 12, 0u);
            store<U32>(value3, 0, 4429636u);
            store<U64>(value3, 4, 0ull);
            arg1 = allocblock(64u);
            store<U32>(value3, 24, arg1);
            store<U32>(value3, 20, 64u);
            store<U8>(arg1, 0, 51u);
            store<U32>(value3, 16, 1u);
            value9 = value3 + 12u;
            word1 = load<U32>(frame, 128);
            arg1 = load<U8>(frame, 139);
            arg2 = S32(S8(arg1)) < 0;
            word2 = load<U32>(frame, 132);
            owners544(value9, (arg2 ? word1 : (frame + 128u)), (arg2 ? word2 : arg1));
            value11 = load<U32>(scratch4, 1420);
            store<U32>(scratch4, 1420, (value11 + 1u));
            arg1 = load<U32>((scratch4 + 1412u), 0u);
            word0 = arg1;
            value12 = load<U32>(scratch4, 1408);
            value7 = value12 + 1u;
            word1 = value7;
            if (word0 < word1) {
                arg2 = arg1 ? (arg1 << 1) : 4u;
                do {
                    arg1 = arg2;
                    arg2 = arg1 << 1;
                } while (arg1 < value7);
                value10 = load<U32>((scratch4 + 1416u), 0u);
                allocatedblock = allocblock((arg1 << 4));
                value13 = load<U32>(scratch4, 1408);
                if (value13) {
                    value6 = 0u;
                    do {
                        arg2 = value6 << 4;
                        value5 = allocatedblock + arg2;
                        arg2 = arg2 + value10;
                        store<U32>(value5, 0, load<U32>(arg2, 0));
                        store<U32>(value5, 4, load<U32>(arg2, 4));
                        store<U32>(value5, 8, load<U32>(arg2, 8));
                        store<U64>(arg2, 4, 0ull);
                        store<U8>(value5, 12, U32(load<U8>(arg2, 12)));
                        ++value6;
                        word0 = value6;
                    } while (word0 != value13);
                }
                freeblock(value10);
                store<U32>(scratch4, 1416, allocatedblock);
                store<U32>(scratch4, 1412, arg1);
            }
            arg1 = (load<U32>((scratch4 + 1416u), 0u)) + (value12 << 4);
            store<U32>(arg1, 4, value9);
            store<U32>(arg1, 0, value11);
            store<U8>(arg1, 12, 1u);
            store<U32>(arg1, 8, value3);
            store<U32>(scratch4, 1408, value7);
            if (S32(load<S8>(frame, 139)) >= 0) goto done10;
            freeblock(load<U32>(frame, 128));
            goto done10;
        done18:;
            arg2 = arg2 + 80u;
            word0 = arg2;
        } while (word0 != 5315584u);
    }
    if (load<U8>(6262880u, 0)) {
        arg2 = load<U32>(6262876u, 0);
        goto done27;
    }
    buffers386((frame + 128u), 107374581761ull);
    word0 = 6262876u;
    if (!load<U8>(frame, 132)) {
        store<U32>(frame, 4, 399361u);
        store<U32>(frame, 0, 25u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done29;
    }
    word1 = load<U32>(frame, 128);
done29:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262880u, 0, 1u);
done27:;
    formatlabel((frame + 72u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 72), 443314u);
done10:;
    store<U32>(frame, 24, 0u);
    freeblock(load<U32>(frame, 32));
    goto done3;
branch4:;
    value14 = load<U64>(arg2, 0);
    indirect2350((frame + 112u), value14);
    word0 = load<U32>(frame, 116);
    scratch4 = load<U8>(frame, 123);
    value6 = S32((scratch4 << 24)) >> (24 & 31);
    value7 = U32(S32(value6) < 0) ? word0 : scratch4;
    word0 = value7;
    if (word0 >= 81u) {
        if (load<U8>(6484964u, 0)) {
            arg2 = load<U32>(6484960u, 0);
            goto done33;
        }
        arg2 = localization399(137439345427ull);
        store<U8>(6484964u, 0, 1u);
        store<U32>(6484960u, 0, arg2);
    done33:;
        formatlabel((frame + 104u), arg2, 0ull, 1u);
        buffers521(load<U64>(frame, 104), 443314u);
        goto done31;
    }
    scratch4 = load<U32>(5983976u, 0);
    if (scratch4) {
        word0 = scratch4;
        goto done40;
    }
    scratch4 = U32((value14 >> (32ull & 63)));
    value5 = U32(value14);
    value10 = arg1 - 25376u;
    value3 = load<U32>(value10, 0);
    word0 = value3;
    if (!load<U32>(word0, 576)) goto done39;
    word0 = load<U32>(value3, 584);
    value3 = load<U32>(word0, 0);
    word0 = value3;
    if (!word0) goto done39;
    value3 = load<U32>(value3, 12);
    word0 = value3;
    if (!word0) goto done39;
    word0 = load<U32>(value3, 64);
    if (!load<U8>(word0, 12)) goto done39;
    word0 = load<U32>(value3, 96);
    if (S32(load<S8>(word0, 12)) >= 0) goto done39;
    word0 = load<U32>(frame, 112);
    value3 = U32(U32(S32(value6) < 0) ? word0 : (frame + 112u));
    scratch4 = clientmem::pushframe(16);
    value6 = owners760(value3, value7, (scratch4 + 12u));
    word0 = value6;
    if (S32(word0) < 0) {
        store<U64>(frame, 88, 0ull);
        store<U32>(frame, 96, 0u);
        goto done41;
    }
    value5 = load<U32>(scratch4, 12);
    if (value6 >= 11u) {
        value7 = (value6 + 16u) & 4294967280u;
        value3 = newblock(value7);
        store<U32>(scratch4, 8, (value7 | 2147483648u));
        store<U32>(scratch4, 0, value3);
        store<U32>(scratch4, 4, value6);
        goto done44;
    }
    store<U8>(scratch4, 11, value6);
    value3 = scratch4;
    if (value6) {
    done44:;
        word0 = copymemory(value3, value5, value6);
    }
    store<U8>((value3 + value6), 0u, 0u);
    freeblock(load<U32>(scratch4, 12));
    store<U32>(frame, 96, load<U32>(scratch4, 8));
    store<U64>(frame, 88, load<U64>(scratch4, 0));
done41:;
    clientmem::popframe(scratch4, 16);
    value14 = (U64((frame + 24u))) | 4294967296ull;
    scratch4 = 0u;
    value6 = 1u;
    do {
        value3 = value6 & 255u;
        word0 = value3;
        if (!word0) goto done48;
        initpetals();
        initpetals();
        value5 = value3 * 40u;
        word0 = !((U32(load<U8>(((value5 + ((scratch4 & 248u) >> 3)) + 5716264u), 0u)) >> ((scratch4 & 7u) & 31)) & 1u);
        if (word0) goto done48;
        if ((load<F32>((value5 + 5716272u), 0u)) <= 0.0f) goto done48;
        value8 = (scratch4 << 8) | value3;
        if (load<U8>(6484972u, 0)) {
            value3 = load<U32>(6484968u, 0);
            goto done49;
        }
        value3 = localization399(146029257938ull);
        store<U8>(6484972u, 0, 1u);
        store<U32>(6484968u, 0, value3);
    done49:;
        store<U8>(frame, 32, 15u);
        store<U16>(frame, 24, value8);
        formatlabel((frame + 64u), value3, value14, 1u);
        word0 = load<U32>(frame, 64);
        word1 = load<U32>(frame, 68);
        value3 = owners760(word0, word1, (frame + 124u));
        word0 = value3;
        if (S32(word0) < 0) {
            store<U32>(frame, 80, 0u);
            store<U64>(frame, 72, 0ull);
            value3 = 0u;
            word0 = 0u;
            goto done51;
        }
        value7 = load<U32>(frame, 124);
        if (value3 >= 11u) {
            value9 = (value3 + 16u) & 4294967280u;
            value5 = newblock(value9);
            store<U32>(frame, 136, (value9 | 2147483648u));
            store<U32>(frame, 128, value5);
            store<U32>(frame, 132, value3);
            goto done54;
        }
        store<U8>(frame, 139, value3);
        value5 = frame + 128u;
        if (value3) {
        done54:;
            word0 = copymemory(value5, value7, value3);
        }
        store<U8>((value3 + value5), 0u, 0u);
        freeblock(load<U32>(frame, 124));
        store<U32>(frame, 80, load<U32>(frame, 136));
        store<U64>(frame, 72, load<U64>(frame, 128));
        value3 = U32(load<U8>(frame, 83));
        word0 = load<U32>(frame, 76);
    done51:;
        value13 = word0;
        value9 = 1u;
        word0 = load<U32>(frame, 92);
        value7 = load<S8>(frame, 99);
        value11 = value7 & 255u;
        value5 = S32(value7) < 0;
        value12 = value5 ? word0 : value11;
        word0 = value12;
        word1 = value13;
        word2 = value3 & 255u;
        value13 = S32((value3 << 24)) >> (24 & 31);
        value3 = S32(value13) < 0;
        word3 = value3;
        if (word0 != (word3 ? word1 : word2)) goto done56;
        word0 = load<U32>(frame, 72);
        value3 = value3 ? word0 : (frame + 72u);
        if (!value5) {
            value5 = frame + 88u;
            if (!value7) goto done57;
            do {
                word0 = load<U8>(value5, 0);
                if (word0 != U32(load<U8>(value3, 0))) goto done56;
                ++value3;
                ++value5;
                --value11;
            } while (value11);
            goto done57;
        }
        if (!value12) goto done57;
        word0 = load<U32>(frame, 88);
        if ((comparebytes((value5 ? word0 : (frame + 88u)), value3, value12))) goto done56;
    done57:;
        value3 = load<U32>(value10, 0);
        store<U16>(frame, 24, value8);
        value5 = newblock(28u);
        store<U32>(value5, 12, 0u);
        store<U32>(value5, 0, 4429636u);
        store<U64>(value5, 4, 0ull);
        allocatedblock2 = allocblock(64u);
        store<U32>(value5, 24, allocatedblock2);
        store<U32>(value5, 20, 64u);
        store<U8>(allocatedblock2, 0, 36u);
        store<U32>(value5, 16, 1u);
        value11 = value5 + 12u;
        owners493((frame + 24u), value11);
        value12 = load<U32>(value3, 1420);
        store<U32>(value3, 1420, (value12 + 1u));
        value8 = load<U32>(value3, 1408);
        value9 = value8 + 1u;
        word0 = value9;
        if (word0 > (load<U32>((value3 + 1412u), 0u))) {
            owners545((value3 + 1408u), value9);
        }
        value8 = (load<U32>((value3 + 1416u), 0u)) + (value8 << 4);
        store<U32>(value8, 4, value11);
        store<U32>(value8, 0, value12);
        store<U8>(value8, 12, 1u);
        store<U32>(value8, 8, value5);
        store<U32>(value3, 1408, value9);
        value9 = 0u;
    done56:;
        if (S32(value13) < 0) {
            freeblock(load<U32>(frame, 72));
        }
        if (value9) goto done48;
        word0 = 1u;
        goto done46;
    done48:;
        ++scratch4;
        value3 = (scratch4 & 255u) == 10u;
        scratch4 = value3 ? 0u : scratch4;
        value6 = value3 + value6;
        word0 = value6;
    } while ((word0 & 255u) < 119u);
    value7 = U32(load<U8>(frame, 99));
    word0 = 0u;
done46:;
    scratch4 = word0;
    if (S32(S8(value7)) < 0) {
        freeblock(load<U32>(frame, 88));
    }
    if (scratch4) goto done31;
    word0 = load<U32>(5983976u, 0);
done40:;
    if (!(word0 == 3u)) {
        value10 = arg1 - 25376u;
        scratch4 = load<U32>(arg2, 4);
        value5 = load<U32>(arg2, 0);
    done39:;
        if (scratch4 >= 4294967280u) goto done2;
        value3 = load<U32>(value10, 0);
        if (scratch4 < 11u) goto done37;
        arg1 = (scratch4 + 16u) & 4294967280u;
        arg2 = newblock(arg1);
        store<U32>(frame, 32, (arg1 | 2147483648u));
        store<U32>(frame, 24, arg2);
        store<U32>(frame, 28, scratch4);
        goto done36;
    }
    word0 = load<U32>(5983984u, 0);
    scratch4 = load<U8>(5983991u, 0);
    word0 = !U32(U32(S32(S8(scratch4)) < 0) ? word0 : scratch4);
    if (!(!word0)) {
        if (load<U8>(6484980u, 0)) {
            arg2 = load<U32>(6484976u, 0);
            goto done64;
        }
        arg2 = localization399(158914162576ull);
        store<U8>(6484980u, 0, 1u);
        store<U32>(6484976u, 0, arg2);
    done64:;
        formatlabel((frame + 56u), arg2, 0ull, 1u);
        buffers521(load<U64>(frame, 56), 443314u);
        goto done31;
    }
    scratch4 = load<U32>(arg2, 4);
    word0 = scratch4;
    if (word0 >= 4294967280u) goto done2;
    arg1 = load<U32>((arg1 - 25376u), 0u);
    value3 = load<U32>(arg2, 0);
    if (scratch4 >= 11u) {
        value6 = (scratch4 + 16u) & 4294967280u;
        arg2 = newblock(value6);
        store<U32>(frame, 32, (value6 | 2147483648u));
        store<U32>(frame, 24, arg2);
        store<U32>(frame, 28, scratch4);
        goto done67;
    }
    store<U8>(frame, 35, scratch4);
    arg2 = frame + 24u;
    if (scratch4) {
    done67:;
        word0 = copymemory(arg2, value3, scratch4);
    }
    store<U8>((arg2 + scratch4), 0u, 0u);
    store<U32>(frame, 36, 3u);
    arg2 = frame + 40u;
    if (S32(load<S8>(5983991u, 0)) >= 0) {
        store<U32>(arg2, 8, load<U32>(5983988u, 0));
        store<U64>(arg2, 0, load<U64>(5983980u, 0));
        goto done69;
    }
    word1 = load<U32>(5983980u, 0);
    initterminatedtext(arg2, word1, load<U32>(5983984u, 0));
done69:;
    arg2 = newblock(28u);
    store<U32>(arg2, 12, 0u);
    store<U32>(arg2, 0, 4429636u);
    store<U64>(arg2, 4, 0ull);
    scratch4 = allocblock(64u);
    store<U32>(arg2, 24, scratch4);
    store<U32>(arg2, 20, 64u);
    store<U8>(scratch4, 0, 16u);
    store<U32>(arg2, 16, 1u);
    value6 = arg2 + 12u;
    owners790((frame + 24u), value6);
    value5 = load<U32>(arg1, 1420);
    store<U32>(arg1, 1420, (value5 + 1u));
    scratch4 = load<U32>(arg1, 1408);
    value3 = scratch4 + 1u;
    word0 = value3;
    if (word0 > (load<U32>((arg1 + 1412u), 0u))) {
        owners545((arg1 + 1408u), value3);
    }
    scratch4 = (load<U32>((arg1 + 1416u), 0u)) + (scratch4 << 4);
    store<U32>(scratch4, 4, value6);
    store<U32>(scratch4, 0, value5);
    store<U8>(scratch4, 12, 1u);
    store<U32>(scratch4, 8, arg2);
    store<U32>(arg1, 1408, value3);
    textview{frame, 40}.release();
    if (S32(load<S8>(frame, 35)) >= 0) goto done31;
    freeblock(load<U32>(frame, 24));
    goto done31;
done37:;
    store<U8>(frame, 35, scratch4);
    arg2 = frame + 24u;
    if (scratch4) {
    done36:;
        word0 = copymemory(arg2, value5, scratch4);
    }
    store<U8>((arg2 + scratch4), 0u, 0u);
    store<U8>(frame, 51, 0u);
    store<U8>(frame, 40, 0u);
    store<U32>(frame, 36, load<U32>(5983976u, 0));
    scratch4 = newblock(28u);
    store<U32>(scratch4, 12, 0u);
    store<U32>(scratch4, 0, 4429636u);
    store<U64>(scratch4, 4, 0ull);
    arg1 = allocblock(64u);
    store<U32>(scratch4, 24, arg1);
    store<U32>(scratch4, 20, 64u);
    store<U8>(arg1, 0, 16u);
    store<U32>(scratch4, 16, 1u);
    value9 = scratch4 + 12u;
    owners790((frame + 24u), value9);
    value11 = load<U32>(value3, 1420);
    store<U32>(value3, 1420, (value11 + 1u));
    arg1 = load<U32>((value3 + 1412u), 0u);
    word0 = arg1;
    value12 = load<U32>(value3, 1408);
    value7 = value12 + 1u;
    word1 = value7;
    if (word0 < word1) {
        arg2 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg2;
            arg2 = arg1 << 1;
        } while (arg1 < value7);
        value10 = load<U32>((value3 + 1416u), 0u);
        allocatedblock3 = allocblock((arg1 << 4));
        if (load<U32>(value3, 1408)) {
            value6 = 0u;
            do {
                arg2 = value6 << 4;
                value5 = allocatedblock3 + arg2;
                arg2 = arg2 + value10;
                store<U32>(value5, 0, load<U32>(arg2, 0));
                store<U32>(value5, 4, load<U32>(arg2, 4));
                store<U32>(value5, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(arg2, 12)));
                indirect534(arg2);
                ++value6;
                word0 = value6;
            } while (word0 < load<U32>(value3, 1408));
        }
        freeblock(value10);
        store<U32>(value3, 1416, allocatedblock3);
        store<U32>(value3, 1412, arg1);
    }
    arg1 = (load<U32>((value3 + 1416u), 0u)) + (value12 << 4);
    store<U32>(arg1, 4, value9);
    store<U32>(arg1, 0, value11);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, scratch4);
    store<U32>(value3, 1408, value7);
    textview{frame, 40}.release();
    textview{frame, 24}.release();
done31:;
    textview{frame, 112}.release();
done3:;
    clientmem::popframe(frame, 144);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2010
void localization2010(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(32);
    store<U32>(6370448u, 0, 4144959u);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        word0 = load<U32>(5650764u, 0);
        value2 = load<U8>(5650771u, 0);
        word1 = value2;
        value2 = S32((value2 << 24)) >> (24 & 31);
        word2 = value2;
        if (!U32(U32(S32(word2) < 0) ? word0 : word1)) goto done5;
        word1 = load<U32>(5650760u, 0);
        store<U32>(frame, 16, U32(U32(S32(value2) < 0) ? word1 : 5650760u));
        word0 = recordwriters440(6370448u, 64u, 378081u, (frame + 16u));
    }
    value3 = 6370448u;
    word0 = textlength(6370448u);
    goto done4;
done5:;
    if (load<U8>(6370516u, 0)) {
        value2 = load<U32>(6370512u, 0);
        goto done7;
    }
    buffers386((frame + 24u), 77309806741ull);
    word0 = 6370512u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 4, 395413u);
        store<U32>(frame, 0, 18u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done9;
    }
    word1 = load<U32>(frame, 24);
done9:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6370516u, 0, 1u);
done7:;
    formatlabel((frame + 24u), value2, 0ull, 1u);
    value3 = load<U32>(frame, 24);
    word0 = load<U32>(frame, 28);
done4:;
    value2 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done11;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done11;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done11:;
    if (load<F32>(input, 44) == 32.0f) goto done15;
    store<U32>(input, 44, 1107296256u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done15;
    store<U8>(input, 16, 0u);
done15:;
    clientmem::popframe(frame, 32);
}

// 原函式 2033
void localization2033(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1, word2;
    U32 word3, word4, word5, word6, word7, word8;
    U32 word9, word10, word11, word12, word13;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 real1;
    U64 value18 = 0;
    frame = clientmem::pushframe(1152);
    value9 = arg2 + 3272u;
    if (load<U8>(arg2, 3736)) goto done2;
    store<U64>(frame, 72, 0ull);
    value6 = frame + 64u;
    store<U64>(value6, 0, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    store<U32>(frame, 36, 4294967295u);
    arg3 = frame + 56u;
    store<U32>(frame, 28, arg3);
    store<U32>(frame, 24, (frame + 40u));
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 36u));
    value5 = frame + 16u;
    recordwriters1192(value5, arg2);
    arg3 = load<U32>(frame, 36) + 1u;
    store<U32>(frame, 36, arg3);
    value4 = frame + 80u;
    arg3 = value4 + (arg3 * 40u);
    store<U64>(arg3, 0, load<U64>(frame, 40));
    value18 = load<U64>(frame, 48);
    store<U64>(arg3, 16, 4728779608739020800ull);
    store<U64>(arg3, 8, value18);
    store<U64>(arg3, 32, 4728779608739020800ull);
    store<U64>(arg3, 24, 4728779608739020800ull);
    real1 = load<F32>(frame, 72);
    store<F32>(frame, 72, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value6, 0);
    store<F32>(value6, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 56);
    store<F32>(frame, 56, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 60, (load<F32>(frame, 60) + 20.0f));
    store<F32>(frame, 76, (load<F32>(frame, 76) + 20.0f));
    store<F32>(frame, 68, (load<F32>(frame, 68) + 20.0f));
    real1 = load<F32>(frame, 44) + -20.0f;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 52) + -20.0f;
    store<F32>(frame, 52, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1192(value5, (arg2 + 36u));
    arg3 = load<U32>(frame, 36) + 1u;
    store<U32>(frame, 36, arg3);
    arg3 = value4 + (arg3 * 40u);
    store<U64>(arg3, 0, load<U64>(frame, 40));
    value18 = load<U64>(frame, 48);
    store<U64>(arg3, 16, 4692750811720056832ull);
    store<U64>(arg3, 8, value18);
    store<U64>(arg3, 32, 4692750811720056832ull);
    store<U64>(arg3, 24, 4692750811720056832ull);
    real1 = load<F32>(frame, 72);
    store<F32>(frame, 72, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value6, 0);
    store<F32>(value6, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 56);
    store<F32>(frame, 56, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 60, (load<F32>(frame, 60) + 10.0f));
    store<F32>(frame, 76, (load<F32>(frame, 76) + 10.0f));
    store<F32>(frame, 68, (load<F32>(frame, 68) + 10.0f));
    real1 = load<F32>(frame, 44) + -10.0f;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 52) + -10.0f;
    store<F32>(frame, 52, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1192(value5, (arg2 + 72u));
    arg3 = load<U32>(frame, 36) + 1u;
    store<U32>(frame, 36, arg3);
    arg3 = value4 + (arg3 * 40u);
    store<U64>(arg3, 0, load<U64>(frame, 40));
    value18 = load<U64>(frame, 48);
    store<U64>(arg3, 16, 4692750811720056832ull);
    store<U64>(arg3, 8, value18);
    store<U64>(arg3, 32, 4692750811720056832ull);
    store<U64>(arg3, 24, 4692750811720056832ull);
    real1 = load<F32>(frame, 72);
    store<F32>(frame, 72, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value6, 0);
    store<F32>(value6, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 56);
    store<F32>(frame, 56, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 60, (load<F32>(frame, 60) + 10.0f));
    store<F32>(frame, 76, (load<F32>(frame, 76) + 10.0f));
    store<F32>(frame, 68, (load<F32>(frame, 68) + 10.0f));
    real1 = load<F32>(frame, 44) + -10.0f;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 52) + -10.0f;
    store<F32>(frame, 52, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1192(value5, (arg2 + 108u));
    word0 = value4;
    value4 = load<U32>(frame, 36);
    arg3 = word0 + (value4 * 40u);
    store<U64>(arg3, 48, load<U64>(frame, 48));
    store<U64>(arg3, 40, load<U64>(frame, 40));
    store<U64>(arg3, 72, 4692750811720056832ull);
    store<U64>((arg3 + 64u), 0u, 4692750811720056832ull);
    store<U64>(arg3, 56, 4692750811720056832ull);
    real1 = load<F32>(frame, 72);
    store<F32>(frame, 72, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value6, 0);
    store<F32>(value6, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(frame, 52) + -10.0f;
    store<F32>(frame, 52, __builtin_wasm_max_f32(real1, 0.0f));
    store<U32>(frame, 36, (value4 + 2u));
    real1 = load<F32>(frame, 56);
    store<F32>(frame, 56, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 60, (load<F32>(frame, 60) + 10.0f));
    store<F32>(frame, 76, (load<F32>(frame, 76) + 10.0f));
    store<F32>(frame, 68, (load<F32>(frame, 68) + 10.0f));
    real1 = load<F32>(frame, 44) + -10.0f;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(arg3, 88, load<U64>(frame, 48));
    store<U64>(arg3, 80, load<U64>(frame, 40));
    if (load<U8>(arg2, 1348)) goto done3;
    store<U64>(frame, 536, 0ull);
    store<U64>(frame, 528, 0ull);
    store<U64>(frame, 520, 0ull);
    store<U64>((frame + 1144u), 0u, load<U64>(frame, 48));
    store<U64>(frame, 1136, load<U64>(frame, 40));
    store<U32>(frame, 1124, 4294967295u);
    arg3 = frame + 520u;
    store<U32>(frame, 1116, arg3);
    store<U32>(frame, 1112, (frame + 1136u));
    store<U32>(frame, 1108, arg3);
    store<U32>(frame, 1104, (frame + 1124u));
    store<U32>(frame, 1128, (frame + 1104u));
    word0 = frame + 1128u;
    word1 = arg2 + 144u;
    word2 = arg2 + 180u;
    word3 = arg2 + 228u;
    word4 = arg2 + 276u;
    word5 = arg2 + 324u;
    word6 = arg2 + 372u;
    word7 = arg2 + 420u;
    word8 = arg2 + 468u;
    word9 = arg2 + 516u;
    word10 = arg2 + 564u;
    word11 = arg2 + 612u;
    word12 = arg2 + 660u;
    word13 = arg2 + 708u;
    recordwriters2032(word0, word1, word2, word3, word4, word5, word6, word7, word8, word9, word10, word11, word12, word13);
    word0 = copymemory((arg2 + 764u), arg3, 584u);
    if (load<U8>(arg2, 1348)) goto done3;
    store<U8>(arg2, 1348, 1u);
done3:;
    value12 = load<F32>(arg2, 768);
    value14 = load<F32>(arg2, 772);
    value15 = load<F32>(arg2, 776);
    value13 = load<F32>(arg2, 780);
    value16 = load<F32>(arg2, 784);
    value10 = load<U32>(frame, 20);
    value6 = value10 + 24u;
    value8 = load<U32>(frame, 16);
    arg3 = value6 + (load<U32>(value8, 0) * 40u);
    value17 = load<F32>(arg2, 764);
    store<F32>(arg3, 16, value17);
    store<F32>(arg3, 36, value16);
    store<F32>(arg3, 32, value13);
    store<F32>(arg3, 28, value15);
    store<F32>(arg3, 24, value14);
    store<F32>(arg3, 20, value12);
    value4 = load<U32>(frame, 28);
    store<F32>(value4, 4, (value12 + load<F32>(value4, 4)));
    store<F32>(value4, 20, (value16 + load<F32>(value4, 20)));
    store<F32>(value4, 12, (value15 + load<F32>(value4, 12)));
    value15 = load<F32>(value4, 0);
    store<F32>(value4, 0, (U32(value15 < value17) ? value17 : value15));
    value15 = load<F32>(value4, 16);
    store<F32>(value4, 16, (U32(value13 > value15) ? value13 : value15));
    value13 = load<F32>(value4, 8);
    store<F32>(value4, 8, (U32(value13 < value14) ? value14 : value13));
    value5 = load<U32>(frame, 24);
    real1 = load<F32>(value5, 4) - value12;
    store<F32>(value5, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value5, 12) - value16;
    store<F32>(value5, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(value8, 0) + 1u;
    store<U32>(value8, 0, arg3);
    arg3 = value6 + (arg3 * 40u);
    store<U64>(arg3, 0, load<U64>(value5, 0));
    store<U64>(arg3, 8, load<U64>(value5, 8));
    if (load<U8>(6475150u, 0)) {
        value7 = U32(load<U8>(6475149u, 0));
        goto done4;
    }
    if (load<U8>(6475156u, 0)) {
        value7 = load<U32>(6475152u, 0);
        goto done6;
    }
    buffers386((frame + 520u), 81604751427ull);
    word0 = 6475152u;
    if (!load<U8>(frame, 524)) {
        store<U32>(frame, 4, 372803u);
        store<U32>(frame, 0, 19u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 520);
done8:;
    value7 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6475156u, 0, 1u);
done6:;
    formatlabel((frame + 520u), value7, 0ull, 0u);
    arg3 = 0u;
    value6 = load<U32>(frame, 524);
    word0 = value6;
    if (!word0) goto done10;
    value7 = load<U32>(frame, 520);
    do {
        arg3 = U32(load<U8>(value7, 0)) - 9u;
        if (arg3 > 23u) goto done13;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done13;
        ++value7;
        --value6;
    } while (value6);
    goto done11;
done13:;
    arg3 = value6;
    do {
        value6 = arg3 - 1u;
        value11 = U32(load<U8>((value7 + value6), 0u)) - 9u;
        if (value11 > 23u) goto done10;
        if (!((1u << (value11 & 31)) & 8388635u)) goto done10;
        arg3 = value6;
    } while (arg3);
done11:;
    arg3 = 0u;
done10:;
    store<U8>(6475150u, 0, 1u);
    value7 = arg3 != 0u;
    store<U8>(6475149u, 0, value7);
done4:;
    value12 = 0.0f;
    value14 = 0.0f;
    value13 = 0.0f;
    value17 = 0.0f;
    value16 = 0.0f;
    value15 = 0.0f;
    if (value7 & 255u) {
        if (load<U8>(arg2, 1604)) goto done16;
        store<U64>(frame, 536, 0ull);
        store<U64>(frame, 528, 0ull);
        store<U64>(frame, 520, 0ull);
        store<U64>((frame + 1144u), 0u, load<U64>(value5, 8));
        store<U64>(frame, 1136, load<U64>(value5, 0));
        store<U32>(frame, 1124, 4294967295u);
        arg3 = frame + 520u;
        store<U32>(frame, 1116, arg3);
        store<U32>(frame, 1112, (frame + 1136u));
        store<U32>(frame, 1108, arg3);
        store<U32>(frame, 1104, (frame + 1124u));
        store<U32>(frame, 1128, (frame + 1104u));
        recordwriters2031((frame + 1128u), (arg2 + 1360u), (arg2 + 1396u));
        word0 = copymemory((arg2 + 1420u), arg3, 184u);
        if (load<U8>(arg2, 1604)) goto done16;
        store<U8>(arg2, 1604, 1u);
    done16:;
        value15 = load<F32>(arg2, 1440);
        value16 = load<F32>(arg2, 1436);
        value17 = load<F32>(arg2, 1432);
        value13 = load<F32>(arg2, 1428);
        value14 = load<F32>(arg2, 1424);
        value12 = load<F32>(arg2, 1420);
    }
    value6 = value10 + 24u;
    arg3 = value6 + (load<U32>(value8, 0) * 40u);
    store<F32>(arg3, 16, value12);
    store<F32>(arg3, 36, value15);
    store<F32>(arg3, 32, value16);
    store<F32>(arg3, 28, value17);
    store<F32>(arg3, 24, value13);
    store<F32>(arg3, 20, value14);
    store<F32>(value4, 4, (value14 + load<F32>(value4, 4)));
    store<F32>(value4, 20, (value15 + load<F32>(value4, 20)));
    store<F32>(value4, 12, (value17 + load<F32>(value4, 12)));
    value17 = load<F32>(value4, 0);
    store<F32>(value4, 0, (U32(value12 > value17) ? value12 : value17));
    value12 = load<F32>(value4, 16);
    store<F32>(value4, 16, (U32(value12 < value16) ? value16 : value12));
    value12 = load<F32>(value4, 8);
    store<F32>(value4, 8, (U32(value12 < value13) ? value13 : value12));
    real1 = load<F32>(value5, 4) - value14;
    store<F32>(value5, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value5, 12) - value15;
    store<F32>(value5, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg3 = load<U32>(value8, 0) + 1u;
    store<U32>(value8, 0, arg3);
    arg3 = value6 + (arg3 * 40u);
    store<U64>(arg3, 0, load<U64>(value5, 0));
    store<U64>(arg3, 8, load<U64>(value5, 8));
    value12 = load<F32>(value5, 4);
    real1 = load<F32>(value5, 12) + -10.0f;
    store<F32>(frame, 1148, __builtin_wasm_max_f32(real1, 0.0f));
    store<U32>(frame, 1144, 1133576192u);
    store<F32>(frame, 1140, (__builtin_wasm_max_f32((value12 + -10.0f), 0.0f)));
    store<U32>(frame, 1136, 1133576192u);
    recordwriters2029((frame + 520u), (arg2 + 1624u), (frame + 1136u));
    value14 = load<F32>(frame, 524);
    value13 = load<F32>(frame, 532);
    value12 = load<F32>(frame, 540);
    arg3 = value6 + (load<U32>(value8, 0) * 40u);
    store<U32>(arg3, 16, 1133903872u);
    value12 = value12 + 10.0f;
    store<F32>(arg3, 36, value12);
    store<U32>(arg3, 32, 1133903872u);
    value13 = value13 + 10.0f;
    store<F32>(arg3, 28, value13);
    store<U32>(arg3, 24, 1133903872u);
    value14 = value14 + 10.0f;
    store<F32>(arg3, 20, value14);
    real1 = load<F32>(value4, 0);
    store<F32>(value4, 0, __builtin_wasm_max_f32(real1, 300.0f));
    real1 = load<F32>(value4, 16);
    store<F32>(value4, 16, __builtin_wasm_max_f32(real1, 300.0f));
    real1 = load<F32>(value4, 8);
    store<F32>(value4, 8, __builtin_wasm_max_f32(real1, 300.0f));
    store<F32>(value4, 4, (value14 + load<F32>(value4, 4)));
    store<F32>(value4, 20, (value12 + load<F32>(value4, 20)));
    store<F32>(value4, 12, (value13 + load<F32>(value4, 12)));
    real1 = load<F32>(value5, 4) - value14;
    store<F32>(value5, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value5, 12) - value12;
    store<F32>(value5, 12, __builtin_wasm_max_f32(real1, 0.0f));
    word0 = copymemory(value9, (frame + 56u), 464u);
    if (load<U8>(arg2, 3736)) goto done2;
    store<U8>(arg2, 3736, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value9, 0));
    store<U64>(arg1, 16, load<U64>(value9, 16));
    store<U64>(arg1, 8, load<U64>(value9, 8));
    clientmem::popframe(frame, 1152);
}

// 原函式 2038
void localization2038(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) {
        value3 = 4601969u;
        word0 = 0u;
        goto done4;
    }
    if (load<U8>(6485748u, 0)) {
        value2 = load<U32>(6485744u, 0);
        goto done6;
    }
    buffers386((frame + 8u), 137439374888ull);
    word0 = 6485744u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 421416u);
        store<U32>(frame, 0, 32u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 8);
done8:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485748u, 0, 1u);
done6:;
    formatlabel((frame + 8u), value2, 0ull, 1u);
    value3 = load<U32>(frame, 8);
    word0 = load<U32>(frame, 12);
done4:;
    value2 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done10;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done10;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done10:;
    if (load<F32>(input, 44) == 16.0f) goto done14;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done14;
    store<U8>(input, 16, 0u);
done14:;
    clientmem::popframe(frame, 16);
}

// 原函式 2039
void localization2039(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) {
        value3 = 4601969u;
        word0 = 0u;
        goto done4;
    }
    if (load<U8>(6485740u, 0)) {
        value2 = load<U32>(6485736u, 0);
        goto done6;
    }
    buffers386((frame + 8u), 137439375858ull);
    word0 = 6485736u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 422386u);
        store<U32>(frame, 0, 32u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 8);
done8:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485740u, 0, 1u);
done6:;
    formatlabel((frame + 8u), value2, 0ull, 1u);
    value3 = load<U32>(frame, 8);
    word0 = load<U32>(frame, 12);
done4:;
    value2 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done10;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done10;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done10:;
    if (load<F32>(input, 44) == 16.0f) goto done14;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done14;
    store<U8>(input, 16, 0u);
done14:;
    clientmem::popframe(frame, 16);
}

// 原函式 2040
void localization2040(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        word0 = load<U32>(5650740u, 0);
        value2 = load<U8>(5650747u, 0);
        value3 = S32(S8(value2)) < 0;
        value2 = value3 ? word0 : value2;
        word0 = load<U32>(5650736u, 0);
        word0 = value3 ? word0 : 5650736u;
        goto done4;
    }
    if (load<U8>(6485716u, 0)) {
        value2 = load<U32>(6485712u, 0);
        goto done6;
    }
    buffers386((frame + 8u), 81604770720ull);
    word0 = 6485712u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 392096u);
        store<U32>(frame, 0, 19u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 8);
done8:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485716u, 0, 1u);
done6:;
    formatlabel((frame + 8u), value2, 0ull, 1u);
    value2 = load<U32>(frame, 12);
    word0 = load<U32>(frame, 8);
done4:;
    value3 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done10;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done10;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done10:;
    if (load<F32>(input, 44) == 16.0f) goto done14;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done14;
    store<U8>(input, 16, 0u);
done14:;
    clientmem::popframe(frame, 16);
}

// 原函式 2041
void localization2041(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) {
        value3 = 4601969u;
        word0 = 0u;
        goto done4;
    }
    if (load<U8>(6485708u, 0)) {
        value2 = load<U32>(6485704u, 0);
        goto done6;
    }
    buffers386((frame + 8u), 77309828546ull);
    word0 = 6485704u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 417218u);
        store<U32>(frame, 0, 18u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 8);
done8:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485708u, 0, 1u);
done6:;
    formatlabel((frame + 8u), value2, 0ull, 1u);
    value3 = load<U32>(frame, 8);
    word0 = load<U32>(frame, 12);
done4:;
    value2 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done10;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done10;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done10:;
    if (load<F32>(input, 44) == 16.0f) goto done14;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done14;
    store<U8>(input, 16, 0u);
done14:;
    clientmem::popframe(frame, 16);
}

// 原函式 2042
void localization2042(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    word0 = 4601969u;
    if (!clientstate::discoveryactive::get()) goto done4;
    word0 = load<U32>(5650764u, 0);
    value2 = load<U8>(5650771u, 0);
    value3 = S32(S8(value2)) < 0;
    value2 = value3 ? word0 : value2;
    word0 = value2;
    if (!word0) {
        if (load<U8>(6485700u, 0)) {
            value2 = load<U32>(6485696u, 0);
            goto done6;
        }
        buffers386((frame + 8u), 77309806722ull);
        word0 = 6485696u;
        if (!load<U8>(frame, 12)) {
            store<U32>(frame, 4, 395394u);
            store<U32>(frame, 0, 18u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done8;
        }
        word1 = load<U32>(frame, 8);
    done8:;
        value2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6485700u, 0, 1u);
    done6:;
        formatlabel((frame + 8u), value2, 0ull, 1u);
        value2 = load<U32>(frame, 12);
        word0 = load<U32>(frame, 8);
        goto done4;
    }
    word0 = load<U32>(5650760u, 0);
    word0 = value3 ? word0 : 5650760u;
done4:;
    value3 = word0;
    value5 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done10;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value5), value3, value2))) goto done10;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value5, value3, value2);
done10:;
    if (load<F32>(input, 44) == 16.0f) goto done14;
    store<U32>(input, 44, 1098907648u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done14;
    store<U8>(input, 16, 0u);
done14:;
    clientmem::popframe(frame, 16);
}

// 原函式 2090
U32 localization2090(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    U32 word2, word3, word4;
    U64 value11 = 0, value12 = 0;
    frame = clientmem::pushframe(256);
    value10 = input + 736u;
    if (load<U8>(input, 756)) {
        word0 = load<U8>(input, 752);
        word1 = load<U8>(5774226u, 0);
        if (word0 == U32((word1 | U32(load<U8>(5774230u, 0))) != 0u)) {
            value3 = U32(load<U8>(input, 753));
            if (!load<U8>(clientmem::worldactive, 0)) goto done6;
            if (!load<U8>(5440347u, 0)) goto done6;
            word0 = load<U32>(5441732u, 0);
            value2 = U32(load<U8>(word0, 492)) & 1u;
        done6:;
            if (value2 == value3) goto done3;
        }
        value5 = load<U32>(input, 748);
        value2 = load<U32>(input, 740);
        if (value2) {
            value6 = value5 + (value2 << 5);
            value11 = load<U64>(4429136u, 0);
            do {
                value3 = load<U32>(value5, 8);
                value4 = load<U32>(value5, 0);
                if (value4) {
                    value2 = value3;
                    if (value4 & 1u) {
                        value2 = load<U8>(value3, 52);
                        if (value2 != 255u) {
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 192u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        value2 = value3 + 56u;
                    }
                    if ((value4 - 1u) & 536870911u) {
                        value3 = value3 + (value4 * 56u);
                        do {
                            value4 = load<U8>(value2, 52);
                            word0 = value4;
                            if (!(word0 != 255u)) goto branch14;
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 192u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch14:;
                            store<U8>(value2, 52, 255u);
                            value4 = load<U8>(value2, 108);
                            word0 = value4;
                            if (!(word0 != 255u)) goto branch15;
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value2 + 60u;
                            word2 = load<U32>(((frame + 192u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch15:;
                            store<U8>(value2, 108, 255u);
                            value2 = value2 + 112u;
                            word0 = value2;
                        } while (word0 != value3);
                    }
                    value3 = load<U32>(value5, 8);
                }
                store<U32>(value5, 0, 0u);
                freeblock(value3);
                value5 = value5 + 32u;
                word0 = value5;
            } while (word0 != value6);
            value5 = load<U32>(input, 748);
        }
        store<U32>(input, 740, 0u);
        freeblock(value5);
    }
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 16, 0u);
    store<U64>(value10, 8, 0ull);
    store<U8>(input, 756, 1u);
    word1 = load<U8>(5774226u, 0);
    store<U8>(input, 752, U32((word1 | U32(load<U8>(5774230u, 0))) != 0u));
    value3 = U32(load<U8>(5440347u, 0));
    word0 = input;
    word1 = 0u;
    value4 = load<U8>(clientmem::worldactive, 0);
    word2 = value4;
    if (!word2) goto done16;
    word1 = 0u;
    if (!(value3 & 255u)) goto done16;
    word1 = load<U32>(5441732u, 0);
    word1 = U32(load<U8>(word1, 492)) & 1u;
done16:;
    store<U8>(word0, 753, word1);
    value2 = U32(load<U8>(input, 0));
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
        value4 = U32(load<U8>(clientmem::worldactive, 0));
        value3 = U32(load<U8>(5440347u, 0));
    }
    value6 = U32(U32(value2 > 111u) ? 0u : value2) & 255u;
    value2 = value6 * 56u;
    word0 = 0u;
    if (!(value4 & 1u)) goto done18;
    word0 = 0u;
    if (!(value3 & 255u)) goto done18;
    word0 = load<U32>(5441732u, 0);
    word0 = U32(load<U8>(word0, 492)) & 1u;
done18:;
    value5 = word0;
    value9 = value2 + 5709364u;
    store<U32>(frame, 84, 0u);
    store<U64>(frame, 76, 0ull);
    store<U8>(frame, 72, 0u);
    if (load<U8>(6377608u, 0)) {
        value2 = load<U32>(6377604u, 0);
        goto done19;
    }
    buffers386((frame + 192u), 60129937729ull);
    word0 = 6377604u;
    if (!load<U8>(frame, 196)) {
        store<U32>(frame, 68, 395585u);
        store<U32>(frame, 64, 14u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done21;
    }
    word1 = load<U32>(frame, 192);
done21:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377608u, 0, 1u);
done19:;
    value3 = load<U32>(value9, 0);
    store<U32>(frame, 144, value3);
    value3 = textlength(value3);
    store<U8>(frame, 152, 11u);
    store<U32>(frame, 148, value3);
    value12 = U64((frame + 144u));
    formatlabel((frame + 184u), value2, (value12 | 4294967296ull), 1u);
    store<U8>(frame, 208, 0u);
    store<U8>(frame, 200, 0u);
    store<U8>(frame, 196, 0u);
    store<U8>(frame, 192, 0u);
    value2 = load<U32>(frame, 188);
    if (value2 >= 4294967280u) goto done2;
    value4 = load<U32>(frame, 184);
    if (value2 >= 11u) {
        value8 = (value2 + 16u) & 4294967280u;
        value3 = newblock(value8);
        store<U32>(frame, 220, (value8 | 2147483648u));
        store<U32>(frame, 216, value2);
        store<U32>(frame, 212, value3);
        goto done24;
    }
    value3 = frame + 212u;
    store<U8>(frame, 223, value2);
    if (value2) {
    done24:;
        word0 = copymemory(value3, value4, value2);
    }
    store<U8>((value2 + value3), 0u, 0u);
    store<U16>(frame, 228, 0u);
    store<U64>(frame, 232, 4737786809033278095ull);
    store<U32>(frame, 224, 16777215u);
    indirect865((frame + 72u), (frame + 192u));
    textview{frame, 212}.release();
    if (load<U8>(6377616u, 0)) {
        value2 = load<U32>(6377612u, 0);
        goto done27;
    }
    buffers386((frame + 192u), 68719840220ull);
    word0 = 6377612u;
    if (!load<U8>(frame, 196)) {
        store<U32>(frame, 52, 363484u);
        store<U32>(frame, 48, 16u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done29;
    }
    word1 = load<U32>(frame, 192);
done29:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377616u, 0, 1u);
done27:;
    value3 = load<U32>(value9, 0);
    store<U32>(frame, 144, value3);
    value3 = textlength(value3);
    store<U8>(frame, 152, 11u);
    store<U32>(frame, 148, value3);
    value3 = (value6 * 56u) + 5709397u;
    value4 = U32(load<U8>(value3, 0));
    store<U8>(frame, 168, 17u);
    store<U8>(frame, 160, value4);
    formatlabel((frame + 176u), value2, (value12 | 8589934592ull), 1u);
    value2 = U32(load<U8>(value3, 0));
    store<U8>(frame, 208, 0u);
    store<U8>(frame, 200, 0u);
    store<U8>(frame, 196, 0u);
    store<U8>(frame, 192, 0u);
    value2 = value2 * 3u;
    store<U8>(frame, 90, U32(load<U8>((value2 + 4423010u), 0u)));
    store<U16>(frame, 88, U32(load<U16>((value2 + 4423008u), 0u)));
    value2 = load<U32>(frame, 180);
    if (value2 >= 4294967280u) goto done2;
    value4 = load<U32>(frame, 176);
    if (value2 >= 11u) {
        value8 = (value2 + 16u) & 4294967280u;
        value3 = newblock(value8);
        store<U32>(frame, 220, (value8 | 2147483648u));
        store<U32>(frame, 216, value2);
        store<U32>(frame, 212, value3);
        goto done32;
    }
    value3 = frame + 212u;
    store<U8>(frame, 223, value2);
    if (value2) {
    done32:;
        word0 = copymemory(value3, value4, value2);
    }
    store<U8>((value2 + value3), 0u, 0u);
    store<U8>(frame, 229, 0u);
    store<U8>(frame, 226, U32(load<U8>(frame, 90)));
    store<U64>(frame, 232, 4710765211269055119ull);
    store<U16>(frame, 227, 0u);
    store<U16>(frame, 224, U32(load<U16>(frame, 88)));
    indirect865((frame + 72u), (frame + 192u));
    textview{frame, 212}.release();
    store<U8>(frame, 212, 0u);
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 197, 0ull);
    store<U16>(frame, 220, 2u);
    store<U32>(frame, 216, 1098907648u);
    value8 = (frame + 72u) | 4u;
    indirect488(value8, (frame + 192u));
    value3 = load<U32>(frame, 200);
    value4 = load<U32>(frame, 192);
    word0 = value4;
    if (!word0) goto done35;
    value11 = load<U64>(4429136u, 0);
    value2 = value3;
    if (value4 & 1u) {
        value2 = load<U8>(value3, 52);
        if (value2 != 255u) {
            store<U64>(frame, 144, value11);
            word0 = frame + 88u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 144u) + (value2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done35;
    value4 = value3 + (value4 * 56u);
    do {
        value7 = load<U8>(value2, 52);
        if (value7 != 255u) {
            store<U64>(frame, 144, value11);
            word0 = frame + 88u;
            word1 = value2 + 4u;
            word2 = load<U32>(((frame + 144u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value2, 52, 255u);
        value7 = load<U8>(value2, 108);
        if (value7 != 255u) {
            store<U64>(frame, 144, value11);
            word0 = frame + 88u;
            word1 = value2 + 60u;
            word2 = load<U32>(((frame + 144u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value2, 108, 255u);
        value2 = value2 + 112u;
        word0 = value2;
    } while (word0 != value4);
done35:;
    freeblock(value3);
    value2 = (value6 * 56u) + 5709372u;
    if (!load<U32>(value2, 0)) goto branch42;
    store<U64>(frame, 94, 0ull);
    store<U64>(frame, 88, 0ull);
    value3 = frame + 88u;
    recordwriters1572(value9, value3);
    store<U64>(frame, 134, load<U64>(frame, 94));
    store<U64>(frame, 128, load<U64>(frame, 88));
    value4 = frame + 128u;
    value6 = load<U8>(((value6 * 56u) + 5709368u), 0u);
    value7 = value4 + (value6 >> 3);
    store<U8>(value7, 0, (U32(load<U8>(value7, 0)) | (1u << ((value6 & 7u) & 31))));
    word0 = frame + 112u;
    word1 = value3;
    word2 = value4;
    word3 = value5;
    word4 = load<U32>(value2, 0);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    value4 = load<U32>(frame, 120);
    word0 = frame;
    value5 = load<U32>(frame, 112);
    if (!value5) {
        value3 = load<U32>(value9, 0);
        value6 = textlength(value3);
        if (load<U32>(frame, 116)) {
            value2 = value4;
            goto done45;
        }
        value2 = allocblock(64u);
        freeblock(value4);
        store<U32>(frame, 120, value2);
        store<U32>(frame, 116, 4u);
    done45:;
        store<U8>(value2, 8, 11u);
        store<U32>(value2, 4, value6);
        store<U32>(value2, 0, value3);
        word1 = 1u;
        goto done43;
    }
    value2 = load<U32>(frame, 116);
    word1 = value2;
    value6 = value5 + 1u;
    if (word1 >= value6) {
        value6 = value4;
        goto done47;
    }
    value3 = value2 ? (value2 << 1) : 4u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value6);
    value6 = allocblock((value2 << 4));
    copydest = copymemory(value6, value4, (value5 << 4));
    freeblock(value4);
    store<U32>(frame, 120, copydest);
    store<U32>(frame, 116, value2);
    value5 = load<U32>(frame, 112);
done47:;
    value2 = value6 + (value5 << 4);
    value3 = value2 - 16u;
    store<U64>(value2, 0, load<U64>(value3, 0));
    store<U64>(value2, 8, load<U64>(value3, 8));
    if (value3 == value6) goto done50;
    value7 = (value5 + 268435454u) & 268435455u;
    value5 = (value5 - 1u) & 3u;
    if (!value5) {
        value2 = value3;
        goto done51;
    }
    value4 = 0u;
    do {
        value2 = value3 - 16u;
        store<U64>(value3, 0, load<U64>(value2, 0));
        store<U64>(value3, 8, load<U64>(value2, 8));
        value3 = value2;
        ++value4;
        word1 = value4;
    } while (word1 != value5);
done51:;
    if (value7 < 3u) goto done50;
    do {
        value4 = value2 - 16u;
        store<U64>(value2, 0, load<U64>(value4, 0));
        value5 = value2 - 32u;
        value11 = load<U64>(value5, 0);
        value7 = value2 - 48u;
        store<U64>(value5, 0, load<U64>(value7, 0));
        store<U64>(value4, 0, value11);
        value3 = value2 + 4294967232u;
        store<U64>(value7, 0, load<U64>(value3, 0));
        store<U64>(value2, 8, load<U64>(value4, 8));
        value11 = load<U64>(value5, 8);
        store<U64>(value5, 8, load<U64>(value7, 8));
        store<U64>(value4, 8, value11);
        store<U64>(value7, 8, load<U64>(value3, 8));
        value2 = value3;
        word1 = value2;
    } while (word1 != value6);
done50:;
    value2 = load<U32>(value9, 0);
    value3 = textlength(value2);
    store<U8>(value6, 8, 11u);
    store<U32>(value6, 4, value3);
    store<U32>(value6, 0, value2);
    word1 = load<U32>(frame, 112) + 1u;
done43:;
    value2 = word1;
    store<U32>(word0, 112, word1);
    if (load<U8>(6377624u, 0)) {
        value3 = load<U32>(6377620u, 0);
        goto done55;
    }
    buffers386((frame + 192u), 90194695938ull);
    word0 = 6377620u;
    if (!load<U8>(frame, 196)) {
        store<U32>(frame, 36, 382722u);
        store<U32>(frame, 32, 21u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done57;
    }
    word1 = load<U32>(frame, 192);
done57:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377624u, 0, 1u);
    value2 = load<U32>(frame, 112);
done55:;
    formatlabel((frame + 104u), value3, (U64(load<U32>(frame, 120)) | (U64(value2) << (32ull & 63))), 1u);
    store<U32>(frame, 204, 0u);
    store<U16>(frame, 155, 2u);
    store<U32>(frame, 151, 0u);
    store<U8>(frame, 150, 255u);
    store<U16>(frame, 148, 65535u);
    store<U32>(frame, 144, 1096810496u);
    store<U64>(frame, 196, 0ull);
    store<U8>(frame, 192, 0u);
    value11 = load<U64>(frame, 104);
    store<U64>(frame, 24, value11);
    store<U64>(frame, 248, value11);
    indirect528((frame + 24u), (frame + 192u), (frame + 144u));
    value5 = load<U32>(frame, 204);
    word0 = value5;
    value2 = load<U32>(frame, 196);
    if (!value2) goto done59;
    value2 = value5 + (value2 << 5);
    do {
        indirect488(value8, value5);
        value5 = value5 + 32u;
        word0 = value5;
    } while (word0 != value2);
    value5 = load<U32>(frame, 204);
    word0 = value5;
    value2 = load<U32>(frame, 196);
    if (!value2) goto done59;
    value6 = value5 + (value2 << 5);
    value11 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value5, 8);
        value4 = load<U32>(value5, 0);
        if (value4) {
            value2 = value3;
            if (value4 & 1u) {
                value2 = load<U8>(value3, 52);
                if (value2 != 255u) {
                    store<U64>(frame, 248, value11);
                    word0 = frame + 240u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 248u) + (value2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                value2 = value3 + 56u;
            }
            if ((value4 - 1u) & 536870911u) {
                value3 = value3 + (value4 * 56u);
                do {
                    value4 = load<U8>(value2, 52);
                    word0 = value4;
                    if (word0 != 255u) {
                        store<U64>(frame, 248, value11);
                        word0 = frame + 240u;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 248u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value4 = load<U8>(value2, 108);
                    word0 = value4;
                    if (word0 != 255u) {
                        store<U64>(frame, 248, value11);
                        word0 = frame + 240u;
                        word1 = value2 + 60u;
                        word2 = load<U32>(((frame + 248u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 108, 255u);
                    value2 = value2 + 112u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value3 = load<U32>(value5, 8);
        }
        store<U32>(value5, 0, 0u);
        freeblock(value3);
        value5 = value5 + 32u;
        word0 = value5;
    } while (word0 != value6);
    word0 = load<U32>(frame, 204);
done59:;
    value2 = word0;
    store<U32>(frame, 196, 0u);
    freeblock(value2);
    store<U32>(frame, 112, 0u);
    freeblock(load<U32>(frame, 120));
    goto done41;
branch42:;
    if (load<U8>(6377632u, 0)) {
        value2 = load<U32>(6377628u, 0);
        goto done69;
    }
    buffers386((frame + 192u), 90194695938ull);
    word0 = 6377628u;
    if (!load<U8>(frame, 196)) {
        store<U32>(frame, 20, 382722u);
        store<U32>(frame, 16, 21u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done71;
    }
    word1 = load<U32>(frame, 192);
done71:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377632u, 0, 1u);
done69:;
    value3 = load<U32>(value9, 0);
    store<U32>(frame, 144, value3);
    value3 = textlength(value3);
    store<U8>(frame, 152, 11u);
    store<U32>(frame, 148, value3);
    formatlabel((frame + 112u), value2, (value12 | 4294967296ull), 1u);
    store<U32>(frame, 204, 0u);
    store<U16>(frame, 99, 2u);
    store<U32>(frame, 95, 0u);
    store<U8>(frame, 94, 255u);
    store<U16>(frame, 92, 65535u);
    store<U32>(frame, 88, 1096810496u);
    store<U64>(frame, 196, 0ull);
    store<U8>(frame, 192, 0u);
    value11 = load<U64>(frame, 112);
    store<U64>(frame, 8, value11);
    store<U64>(frame, 128, value11);
    indirect528((frame + 8u), (frame + 192u), (frame + 88u));
    value5 = load<U32>(frame, 204);
    word0 = value5;
    value2 = load<U32>(frame, 196);
    if (!value2) goto done73;
    value2 = value5 + (value2 << 5);
    do {
        indirect488(value8, value5);
        value5 = value5 + 32u;
        word0 = value5;
    } while (word0 != value2);
    value5 = load<U32>(frame, 204);
    word0 = value5;
    value2 = load<U32>(frame, 196);
    if (!value2) goto done73;
    value6 = value5 + (value2 << 5);
    value11 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value5, 8);
        value4 = load<U32>(value5, 0);
        if (value4) {
            value2 = value3;
            if (value4 & 1u) {
                value2 = load<U8>(value3, 52);
                if (value2 != 255u) {
                    store<U64>(frame, 128, value11);
                    word0 = frame + 248u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 128u) + (value2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                value2 = value3 + 56u;
            }
            if ((value4 - 1u) & 536870911u) {
                value3 = value3 + (value4 * 56u);
                do {
                    value4 = load<U8>(value2, 52);
                    word0 = value4;
                    if (word0 != 255u) {
                        store<U64>(frame, 128, value11);
                        word0 = frame + 248u;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 128u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value4 = load<U8>(value2, 108);
                    word0 = value4;
                    if (word0 != 255u) {
                        store<U64>(frame, 128, value11);
                        word0 = frame + 248u;
                        word1 = value2 + 60u;
                        word2 = load<U32>(((frame + 128u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 108, 255u);
                    value2 = value2 + 112u;
                    word0 = value2;
                } while (word0 != value3);
            }
            value3 = load<U32>(value5, 8);
        }
        store<U32>(value5, 0, 0u);
        freeblock(value3);
        value5 = value5 + 32u;
        word0 = value5;
    } while (word0 != value6);
    word0 = load<U32>(frame, 204);
done73:;
    value2 = word0;
    store<U32>(frame, 196, 0u);
    freeblock(value2);
done41:;
    store<U8>(input, 736, U32(load<U8>(frame, 72)));
    if (value8 != (input + 740u)) {
        value5 = load<U32>(input, 748);
        value2 = load<U32>(input, 740);
        if (value2) {
            value6 = value5 + (value2 << 5);
            value11 = load<U64>(4429136u, 0);
            do {
                value3 = load<U32>(value5, 8);
                value4 = load<U32>(value5, 0);
                if (value4) {
                    value2 = value3;
                    if (value4 & 1u) {
                        value2 = load<U8>(value3, 52);
                        if (value2 != 255u) {
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value3 + 4u;
                            word2 = load<U32>(((frame + 192u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value3, 52, 255u);
                        value2 = value3 + 56u;
                    }
                    if ((value4 - 1u) & 536870911u) {
                        value3 = value3 + (value4 * 56u);
                        do {
                            value4 = load<U8>(value2, 52);
                            word0 = value4;
                            if (!(word0 != 255u)) goto branch92;
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 192u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch92:;
                            store<U8>(value2, 52, 255u);
                            value4 = load<U8>(value2, 108);
                            word0 = value4;
                            if (!(word0 != 255u)) goto branch93;
                            store<U64>(frame, 192, value11);
                            word0 = frame + 144u;
                            word1 = value2 + 60u;
                            word2 = load<U32>(((frame + 192u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch93:;
                            store<U8>(value2, 108, 255u);
                            value2 = value2 + 112u;
                            word0 = value2;
                        } while (word0 != value3);
                    }
                    value3 = load<U32>(value5, 8);
                }
                store<U32>(value5, 0, 0u);
                freeblock(value3);
                value5 = value5 + 32u;
                word0 = value5;
            } while (word0 != value6);
            value5 = load<U32>(input, 748);
        }
        store<U32>(input, 740, 0u);
        freeblock(value5);
        store<U32>(input, 740, load<U32>(frame, 76));
        store<U32>(input, 744, load<U32>(frame, 80));
        store<U32>(input, 748, load<U32>(frame, 84));
        store<U64>(frame, 80, 0ull);
        word0 = 0u;
        goto done83;
    }
    value4 = load<U32>(frame, 84);
    word0 = value4;
    input = load<U32>(input, 740);
    if (!input) goto done83;
    value6 = value4 + (input << 5);
    value11 = load<U64>(4429136u, 0);
    do {
        value3 = load<U32>(value4, 8);
        input = load<U32>(value4, 0);
        if (input) {
            value2 = value3;
            if (input & 1u) {
                value2 = load<U8>(value3, 52);
                if (value2 != 255u) {
                    store<U64>(frame, 192, value11);
                    word0 = frame + 144u;
                    word1 = value3 + 4u;
                    word2 = load<U32>(((frame + 192u) + (value2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value3, 52, 255u);
                value2 = value3 + 56u;
            }
            if ((input - 1u) & 536870911u) {
                input = value3 + (input * 56u);
                do {
                    value3 = load<U8>(value2, 52);
                    if (value3 != 255u) {
                        store<U64>(frame, 192, value11);
                        word0 = frame + 144u;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 192u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value3 = load<U8>(value2, 108);
                    if (value3 != 255u) {
                        store<U64>(frame, 192, value11);
                        word0 = frame + 144u;
                        word1 = value2 + 60u;
                        word2 = load<U32>(((frame + 192u) + (value3 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 108, 255u);
                    value2 = value2 + 112u;
                    word0 = value2;
                } while (word0 != input);
            }
            value3 = load<U32>(value4, 8);
        }
        store<U32>(value4, 0, 0u);
        freeblock(value3);
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value6);
    word0 = load<U32>(frame, 84);
done83:;
    input = word0;
    store<U32>(frame, 76, 0u);
    freeblock(input);
done3:;
    clientmem::popframe(frame, 256);
    return value10;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2096
void localization2096(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 worldbase2;
    U32 word1;
    U32 worldactive2;
    F64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(80);
    value3 = 4601969u;
    word0 = 0u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value4 = load<U8>(worldbase2, 12);
    word1 = value4;
    if (!word1) goto done2;
    word0 = 0u;
    value5 = load<U8>(worldbase2, 8);
    word1 = value5;
    if (!word1) goto done2;
    value3 = load<U32>(worldbase2, 1396);
    value2 = value5 ? (value3 + 8u) : 0u;
    if (!load<U8>(5662554u, 0)) goto done4;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done4;
    if (U32(load<U8>(5661254u, 0)) != 1u) goto done4;
    indirect828((frame + 40u));
    if (!load<U8>(frame, 70)) goto done7;
    value2 = value2 + 12u;
    value3 = 0u;
    do {
        value4 = (frame + 40u) + (value3 * 3u);
        word0 = load<U8>(value4, 0);
        word0 = word0 != U32(load<U8>(value2, 0));
        word1 = load<U8>(value4, 1);
        word0 = word0 | U32(word1 != U32(load<U8>(value2, 1)));
        word1 = load<U8>(value4, 2);
        value4 = word0 | U32(word1 != U32(load<U8>(value2, 2)));
        word0 = value4;
        if (!(!word0)) goto branch9;
        value2 = value2 + 3u;
        ++value3;
        word0 = value3;
    } while (word0 != 10u);
branch9:;
    if (!value4) goto done7;
    if (load<U8>(6277268u, 0)) {
        value2 = load<U32>(6277264u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 90194713732ull);
    word0 = 6277264u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 400516u);
        store<U32>(frame, 16, 21u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277268u, 0, 1u);
done10:;
    formatlabel((frame + 72u), value2, 0ull, 1u);
    goto done3;
done7:;
    if (load<U8>(6277276u, 0)) {
        value2 = load<U32>(6277272u, 0);
        goto done14;
    }
    buffers386((frame + 40u), 94489677462ull);
    word0 = 6277272u;
    if (!load<U8>(frame, 44)) {
        store<U32>(frame, 4, 396950u);
        store<U32>(frame, 0, 22u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done16;
    }
    word1 = load<U32>(frame, 40);
done16:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277276u, 0, 1u);
done14:;
    formatlabel((frame + 40u), value2, 0ull, 1u);
    value3 = load<U32>(frame, 40);
    word0 = load<U32>(frame, 44);
    goto done2;
done4:;
    value4 = value4 ? (value3 + 504u) : 0u;
    if (load<U8>(6277284u, 0)) {
        value3 = load<U32>(6277280u, 0);
        goto done18;
    }
    buffers386((frame + 40u), 68719847561ull);
    word0 = 6277280u;
    if (!load<U8>(frame, 44)) {
        store<U32>(frame, 36, 370825u);
        store<U32>(frame, 32, 16u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done20;
    }
    word1 = load<U32>(frame, 40);
done20:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277284u, 0, 1u);
done18:;
    value6 = load<F64>(value4, 32);
    value7 = load<F64>(value2, 48);
    store<U8>(frame, 48, 10u);
    store<F64>(frame, 40, (value7 - value6));
    formatlabel((frame + 72u), value3, ((U64((frame + 40u))) | 4294967296ull), 1u);
done3:;
    value3 = load<U32>(frame, 72);
    word0 = load<U32>(frame, 76);
done2:;
    value2 = word0;
    value4 = input + 20u;
    word1 = textview{input, 20}.size(value5);
    if (value2 == word1) {
        if (!value2) goto done22;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value4), value3, value2))) goto done22;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value4, value3, value2);
done22:;
    if (load<F32>(input, 44) == 14.0f) goto done26;
    store<U32>(input, 44, 1096810496u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done26;
    store<U8>(input, 16, 0u);
done26:;
    clientmem::popframe(frame, 80);
}

// 原函式 2105
void localization2105(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U32 word3;
    U64 value10 = 0;
    frame = clientmem::pushframe(48);
    value2 = load<U32>(input, 0);
    store<U32>(frame, 24, value2);
    store<U32>(frame, 40, (frame + 24u));
    clientstate::ensurediscovery();
    word0 = value2 * 3u;
    value2 = clientstate::discoveryactive::get();
    value2 = value2 ? ((word0 + (value2 ? 5661144u : 10416u)) + 4u) : 6277389u;
    value4 = load<U8>(value2, 2);
    word0 = value4;
    if (word0 != 255u) {
        store<U32>(frame, 8, (frame + 40u));
        word0 = frame + 32u;
        word1 = frame + 8u;
        word2 = value2;
        word3 = load<U32>(((value4 << 2) + 4429764u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        if (load<U8>(6277396u, 0)) {
            value2 = load<U32>(6277392u, 0);
            goto done5;
        }
        buffers386((frame + 8u), 55834938388ull);
        word0 = 6277392u;
        if (!load<U8>(frame, 12)) {
            store<U32>(frame, 4, 363540u);
            store<U32>(frame, 0, 13u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(frame, 8);
    done7:;
        value2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6277396u, 0, 1u);
    done5:;
        store<U8>(frame, 16, 12u);
        store<U16>(frame, 8, U32(load<U16>(frame, 32)));
        formatlabel((frame + 24u), value2, ((U64((frame + 8u))) | 4294967296ull), 1u);
        value2 = 255u;
        value4 = 255u;
        value6 = 255u;
        value3 = load<U8>(frame, 33);
        word0 = value3;
        if (word0 <= 9u) {
            value6 = U32(load<U8>((value3 + 4559552u), 0u));
            value4 = U32(load<U8>((value3 + 4559542u), 0u));
            value2 = U32(load<U8>((value3 + 4559532u), 0u));
        }
        value3 = input + 24u;
        value10 = load<U64>(frame, 24);
        value7 = U32(value10);
        value5 = textview{input, 24}.size(value8);
        word0 = value5;
        value9 = U32((value10 >> (32ull & 63)));
        if (word0 == value9) {
            if (!value5) goto done10;
            word0 = load<U32>(value3, 0);
            if (!(comparebytes((value8 ? word0 : value3), value7, value5))) goto done10;
        }
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (load<U8>(input, 20)) {
            store<U8>(input, 20, 0u);
        }
        assigntextbytes(value3, value7, value9);
    done10:;
        if (load<F32>(input, 48) == 16.0f) goto done14;
        store<U32>(input, 48, 1098907648u);
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (!load<U8>(input, 20)) goto done14;
        store<U8>(input, 20, 0u);
    done14:;
        if (U32(load<U8>(input, 36)) != (value2 & 255u)) goto done17;
        if (value4 != U32(load<U8>(input, 37))) goto done17;
        if (value6 == U32(load<U8>(input, 38))) goto done16;
    done17:;
        store<U8>(input, 38, value6);
        store<U8>(input, 37, value4);
        store<U8>(input, 36, value2);
        if (load<U8>(input, 8)) {
            store<U8>(input, 8, 0u);
        }
        if (!load<U8>(input, 20)) goto done16;
        store<U8>(input, 20, 0u);
    done16:;
        clientmem::popframe(frame, 48);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2109
void localization2109(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    U32 worldactive2;
    F64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    value4 = 4601969u;
    word0 = 0u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value3 = worldactive2 ? clientmem::worldbase : 0u;
    value5 = load<U8>(value3, 12);
    word1 = value5;
    if (!word1) goto done2;
    word0 = 0u;
    value6 = load<U8>(value3, 9);
    word1 = value6;
    if (!word1) goto done2;
    value2 = load<U32>(value3, 1396);
    value4 = value6 ? (value2 + 72u) : 0u;
    value3 = value5 ? (value2 + 504u) : 0u;
    if (load<U8>(6277380u, 0)) {
        value2 = load<U32>(6277376u, 0);
        goto done3;
    }
    buffers386((frame + 8u), 111669520538ull);
    word0 = 6277376u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 370842u);
        store<U32>(frame, 0, 26u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done5;
    }
    word1 = load<U32>(frame, 8);
done5:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277380u, 0, 1u);
done3:;
    value7 = load<F64>(value3, 32);
    value8 = load<F64>(value4, 16);
    store<U8>(frame, 16, 10u);
    store<F64>(frame, 8, (value8 - value7));
    formatlabel((frame + 24u), value2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    value4 = load<U32>(frame, 24);
    word0 = load<U32>(frame, 28);
done2:;
    value2 = word0;
    value3 = input + 20u;
    word1 = textview{input, 20}.size(value5);
    if (value2 == word1) {
        if (!value2) goto done7;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value3), value4, value2))) goto done7;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value3, value4, value2);
done7:;
    if (load<F32>(input, 44) == 14.0f) goto done11;
    store<U32>(input, 44, 1096810496u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done11;
    store<U8>(input, 16, 0u);
done11:;
    clientmem::popframe(frame, 32);
}

// 原函式 2113
void localization2113(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    U32 worldactive3;
    U32 word1, word2;
    F64 decimal0;
    frame = clientmem::pushframe(32);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done5;
    value3 = load<U8>(clientmem::worldactive, 0);
    word2 = value3;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done5;
    if (!load<U8>(5661264u, 0)) goto done5;
    value5 = 4601969u;
    decimal0 = load<F64>(5661256u, 0) + 3600.0;
    word1 = load<U32>((value3 ? clientmem::worldbase : 0u), 1396u);
    if (!U32((decimal0 - load<F64>(word1, 536)) <= 0.0)) goto done4;
done5:;
    value5 = 4601969u;
    if (!load<U8>(6245084u, 0)) goto done6;
    if (!load<U8>(6244116u, 0)) goto done6;
    goto done4;
done6:;
    if (clientstate::discoveryinit::get()) goto done7;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done7;
    strings394();
    clientstate::discoveryloaded::set(1u);
done7:;
    if (!clientstate::discoveryactive::get()) goto done9;
    value3 = 0u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word2 = worldactive2;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done9;
    if (!load<U8>(5661264u, 0)) goto done8;
    decimal0 = load<F64>(5661256u, 0) + 82800.0;
    word1 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal0 - load<F64>(word1, 536)) <= 0.0) goto done8;
done9:;
    value3 = 1u;
done8:;
    if (clientstate::discoveryinit::get()) goto done10;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done10;
    strings394();
    clientstate::discoveryloaded::set(1u);
done10:;
    if (!clientstate::discoveryactive::get()) goto done12;
    value2 = 0u;
    worldactive3 = load<U8>(clientmem::worldactive, 0);
    word2 = worldactive3;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done12;
    if (!load<U8>(5661264u, 0)) goto done4;
    decimal0 = (load<F64>(5661256u, 0) + 82800.0) + 82800.0;
    word1 = load<U32>((worldactive3 ? clientmem::worldbase : 0u), 1396u);
    if (!(!U32(U32((decimal0 - load<F64>(word1, 536)) <= 0.0) | value3))) {
        goto done4;
    done12:;
        value2 = 0u;
        if (value3) goto done4;
    }
    if (load<U8>(6277524u, 0)) {
        value2 = load<U32>(6277520u, 0);
        goto done13;
    }
    buffers386((frame + 8u), 77309808137ull);
    word0 = 6277520u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 396809u);
        store<U32>(frame, 0, 18u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done15;
    }
    word1 = load<U32>(frame, 8);
done15:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277524u, 0, 1u);
done13:;
    store<U8>(frame, 16, 4u);
    store<U64>(frame, 8, 3600ull);
    formatlabel((frame + 24u), value2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    value2 = load<U32>(frame, 28);
    value5 = load<U32>(frame, 24);
done4:;
    value3 = input + 20u;
    word1 = textview{input, 20}.size(value4);
    if (value2 == word1) {
        if (!value2) goto done17;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value4 ? word0 : value3), value5, value2))) goto done17;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value3, value5, value2);
done17:;
    clientmem::popframe(frame, 32);
}

// 原函式 2114
void localization2114(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    U32 worldactive3;
    U32 word1, word2;
    F64 value6 = 0, value7 = 0, value8 = 0, decimal0;
    frame = clientmem::pushframe(96);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done6;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word2 = worldactive2;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done6;
    if (!load<U8>(5661264u, 0)) goto done6;
    decimal0 = load<F64>(5661256u, 0) + 3600.0;
    word1 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    value6 = decimal0 - load<F64>(word1, 536);
    if (value6 <= 0.0) goto done6;
    if (load<U8>(6277484u, 0)) {
        value2 = load<U32>(6277480u, 0);
        goto done7;
    }
    buffers386((frame + 72u), 103079608645ull);
    word0 = 6277480u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 68, 393541u);
        store<U32>(frame, 64, 24u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done9;
    }
    word1 = load<U32>(frame, 72);
done9:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277484u, 0, 1u);
done7:;
    store<U8>(frame, 80, 10u);
    store<F64>(frame, 72, value6);
    goto done5;
done6:;
    if (clientstate::discoveryinit::get()) goto done11;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done11;
    strings394();
    clientstate::discoveryloaded::set(1u);
done11:;
    value6 = 0.0;
    if (!clientstate::discoveryactive::get()) {
        value2 = 0u;
        goto done12;
    }
    value2 = 0u;
    worldactive3 = load<U8>(clientmem::worldactive, 0);
    word2 = worldactive3;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done12;
    value2 = 1u;
    if (!load<U8>(5661264u, 0)) goto done12;
    decimal0 = load<F64>(5661256u, 0) + 82800.0;
    word1 = load<U32>((worldactive3 ? clientmem::worldbase : 0u), 1396u);
    value7 = decimal0 - load<F64>(word1, 536);
    if (value7 <= 0.0) goto done12;
    value2 = 0u;
    value6 = value7;
done12:;
    if (!load<U8>(6245084u, 0)) goto done14;
    if (!load<U8>(6244116u, 0)) goto done14;
    if (value2) {
        value3 = 4601969u;
        word0 = 0u;
        goto done4;
    }
    if (load<U8>(6277492u, 0)) {
        value2 = load<U32>(6277488u, 0);
        goto done16;
    }
    buffers386((frame + 72u), 77309776102ull);
    word0 = 6277488u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 364774u);
        store<U32>(frame, 48, 18u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done18;
    }
    word1 = load<U32>(frame, 72);
done18:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277492u, 0, 1u);
done16:;
    store<U8>(frame, 80, 10u);
    store<F64>(frame, 72, value6);
    goto done5;
done14:;
    value3 = 0u;
    if (clientstate::discoveryinit::get()) goto done20;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done20;
    strings394();
    clientstate::discoveryloaded::set(1u);
done20:;
    value7 = 0.0;
    if (!clientstate::discoveryactive::get()) goto done21;
    value4 = load<U8>(clientmem::worldactive, 0);
    word2 = value4;
    if (!U32(load<U8>((word2 ? clientmem::worldbase : 0u), 12u))) goto done21;
    value3 = 1u;
    if (!load<U8>(5661264u, 0)) goto done21;
    decimal0 = (load<F64>(5661256u, 0) + 82800.0) + 82800.0;
    word1 = load<U32>((value4 ? clientmem::worldbase : 0u), 1396u);
    value8 = decimal0 - load<F64>(word1, 536);
    if (value8 <= 0.0) goto done21;
    value3 = 0u;
    value7 = value8;
done21:;
    if (value2) {
        if (!value3) {
            if (load<U8>(6277500u, 0)) {
                value2 = load<U32>(6277496u, 0);
                goto done24;
            }
            buffers386((frame + 72u), 120259467449ull);
            word0 = 6277496u;
            if (!load<U8>(frame, 76)) {
                store<U32>(frame, 20, 383161u);
                store<U32>(frame, 16, 28u);
                recordwriters381(376503u, (frame + 16u));
                word1 = 0u;
                goto done26;
            }
            word1 = load<U32>(frame, 72);
        done26:;
            value2 = word1;
            store<U32>(word0, 0, word1);
            store<U8>(6277500u, 0, 1u);
        done24:;
            store<U8>(frame, 80, 10u);
            store<F64>(frame, 72, value7);
            goto done5;
        }
        if (load<U8>(6277508u, 0)) {
            value2 = load<U32>(6277504u, 0);
            goto done28;
        }
        buffers386((frame + 72u), 77309808137ull);
        word0 = 6277504u;
        if (!load<U8>(frame, 76)) {
            store<U32>(frame, 4, 396809u);
            store<U32>(frame, 0, 18u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done30;
        }
        word1 = load<U32>(frame, 72);
    done30:;
        value2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6277508u, 0, 1u);
    done28:;
        store<U8>(frame, 80, 4u);
        store<U64>(frame, 72, 3600ull);
        goto done5;
    }
    if (load<U8>(6277516u, 0)) {
        value2 = load<U32>(6277512u, 0);
        goto done32;
    }
    buffers386((frame + 72u), 60129906977ull);
    word0 = 6277512u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 364833u);
        store<U32>(frame, 32, 14u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done34;
    }
    word1 = load<U32>(frame, 72);
done34:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6277516u, 0, 1u);
done32:;
    store<U8>(frame, 80, 10u);
    store<F64>(frame, 72, value6);
done5:;
    formatlabel((frame + 88u), value2, ((U64((frame + 72u))) | 4294967296ull), 1u);
    value3 = load<U32>(frame, 88);
    word0 = load<U32>(frame, 92);
done4:;
    value2 = word0;
    value4 = input + 20u;
    word1 = textview{input, 20}.size(value5);
    if (value2 == word1) {
        if (!value2) goto done36;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value5 ? word0 : value4), value3, value2))) goto done36;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value4, value3, value2);
done36:;
    clientmem::popframe(frame, 96);
}

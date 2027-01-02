#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 3433
void browserhooks3433(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0, word1;
    U32 word2, word3;
    frame = clientmem::pushframe(112);
    value10 = load<U32>(arg2, 0);
    word0 = value10;
    if (!word0) {
        store<U32>(frame, 72, 0u);
        arg1 = load<U32>(arg1, 24);
        word0 = arg1;
        if (!word0) goto done2;
        word0 = arg1;
        word1 = frame + 72u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    value7 = newblock(40u);
    arg2 = load<U32>(arg1, 24);
    word0 = arg2;
    if (!word0) {
        store<U32>(frame, 24, 0u);
        arg2 = newblock(32u);
        store<U32>(arg2, 0, 4557872u);
        goto done7;
    }
    value3 = arg1 + 8u;
    word0 = value3;
    if (word0 == arg2) {
        arg2 = frame + 8u;
        store<U32>(frame, 24, arg2);
        word0 = value3;
        word1 = arg2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value4 = load<U32>(frame, 24);
        goto done9;
    }
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
    store<U32>(frame, 24, value4);
done9:;
    arg2 = newblock(32u);
    store<U32>(arg2, 0, 4557872u);
    if (!value4) {
    done7:;
        store<U32>(arg2, 24, 0u);
        goto done5;
    }
    if ((frame + 8u) == value4) {
        value3 = arg2 + 8u;
        store<U32>(arg2, 24, value3);
        word0 = frame + 8u;
        word1 = value3;
        word2 = load<U32>(frame, 8);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg2, 24, reinterpret_cast<U32(*)(U32)>(word2)(value4));
done5:;
    store<U32>(frame, 88, arg2);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(value7, 32, 0u);
    store<U64>(value7, 24, 0ull);
    store<U32>(value7, 16, arg2);
    arg2 = load<U32>(frame, 88);
    word0 = arg2;
    if (word0 == (frame + 72u)) {
        arg2 = frame + 72u;
        word0 = load<U32>(frame, 72) + 16u;
        goto done13;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done13:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 24);
    word0 = arg2;
    if (word0 == (frame + 8u)) {
        arg2 = frame + 8u;
        word0 = load<U32>(frame, 8) + 16u;
        goto done16;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done16:;
        value3 = word0;
        word0 = arg2;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value3 = load<U32>(arg1, 32);
    word0 = value3;
    if (!word0) goto done18;
    arg2 = load<U32>(value10, 0);
    word0 = arg2;
    if (!word0) goto done18;
    value9 = load<U32>(arg1, 40);
    value15 = value9 + (value3 * 12u);
repeat19:;
    if (!arg2) goto branch20;
    value5 = load<U32>(value10, 8);
    value16 = value5 + (arg2 * 48u);
repeat21:;
    word0 = load<U32>(value5, 40);
    value4 = load<U8>(value5, 47);
    value8 = S32((value4 << 24)) >> (24 & 31);
    arg1 = S32(value8) < 0;
    value6 = arg1 ? word0 : value4;
    word0 = value6;
    word1 = load<U32>(value9, 4);
    arg2 = load<U8>(value9, 11);
    word2 = arg2;
    arg2 = S32(S8(arg2)) < 0;
    word3 = arg2;
    if (word0 != (word3 ? word1 : word2)) goto done22;
    value3 = value5 + 36u;
    word0 = load<U32>(value9, 0);
    arg2 = arg2 ? word0 : value9;
    if (!arg1) {
        arg1 = value3;
        if (!value8) goto done23;
        do {
            word0 = load<U8>(arg1, 0);
            if (word0 != U32(load<U8>(arg2, 0))) goto done22;
            ++arg2;
            ++arg1;
            --value4;
        } while (value4);
        goto done23;
    }
    if (!value6) goto done23;
    word0 = load<U32>(value3, 0);
    if ((comparebytes((arg1 ? word0 : value3), arg2, value6))) goto done22;
done23:;
    value4 = newblock(64u);
    store<U8>(value4, 8, 1u);
    store<U32>(value4, 4, 0u);
    store<U32>(value4, 0, value7);
    arg1 = value4 + 12u;
    if (S32(load<S8>(value5, 11)) >= 0) {
        store<U64>(arg1, 0, load<U64>(value5, 0));
        store<U32>(arg1, 8, load<U32>(value5, 8));
        goto done26;
    }
    word1 = load<U32>(value5, 0);
    initterminatedtext(arg1, word1, load<U32>(value5, 4));
done26:;
    arg1 = value4 + 24u;
    if (S32(load<S8>(value5, 23)) >= 0) {
        store<U64>(arg1, 0, load<U64>(value5, 12));
        store<U32>(arg1, 8, load<U32>(value5, 20));
        goto done28;
    }
    word1 = load<U32>(value5, 12);
    initterminatedtext(arg1, word1, load<U32>(value5, 16));
done28:;
    arg1 = value4 + 36u;
    if (S32(load<S8>(value5, 35)) >= 0) {
        store<U64>(arg1, 0, load<U64>(value5, 24));
        store<U32>(arg1, 8, load<U32>(value5, 32));
        goto done30;
    }
    word1 = load<U32>(value5, 24);
    initterminatedtext(arg1, word1, load<U32>(value5, 28));
done30:;
    arg1 = value4 + 48u;
    if (S32(load<S8>(value5, 47)) >= 0) {
        store<U64>(arg1, 0, load<U64>(value3, 0));
        store<U32>(arg1, 8, load<U32>(value3, 8));
        goto done32;
    }
    word1 = load<U32>(value5, 36);
    initterminatedtext(arg1, word1, load<U32>(value5, 40));
done32:;
    store<U32>(value4, 60, 0u);
    if (load<U8>(6561885u, 0)) {
        arg2 = U32(load<U8>(6561884u, 0));
        goto done34;
    }
    store<U32>(frame, 0, 0u);
    arg1 = browserint(4633884u, 303300u, frame);
    store<U8>(6561885u, 0, 1u);
    arg2 = arg1 != 0u;
    store<U8>(6561884u, 0, arg2);
done34:;
    value3 = arg2 & 255u;
    arg1 = value3 ? 6u : 5u;
    store<U8>(frame, 67, arg1);
    arg2 = frame + 56u;
    word0 = copymemory(arg2, (value3 ? 423634u : 423628u), arg1);
    store<U8>((arg1 | arg2), 0u, 0u);
    word0 = arg2;
    word1 = load<U32>(value5, 0);
    arg1 = load<U8>(value5, 11);
    arg2 = S32(S8(arg1)) < 0;
    word2 = load<U32>(value5, 4);
    word0 = appendtextbytes(word0, (arg2 ? word1 : value5), (arg2 ? word2 : arg1));
    value6 = appendcstring(word0, 371156u);
    arg1 = load<U32>(value6, 0);
    arg2 = U32(load<S8>(frame, 67));
    word0 = newblock(104u);
    arg2 = U32(browserhooks2424(word0, U32(U32(S32(arg2) < 0) ? arg1 : value6)));
    arg1 = load<U32>(value4, 60);
    store<U32>(value4, 60, arg2);
    if (arg1) {
        freeblock(browserhooks903(arg1));
        arg2 = load<U32>(value4, 60);
    }
    store<U32>(frame, 36, value4);
    store<U32>(frame, 32, 4557908u);
    store<U32>(frame, 48, (frame + 32u));
    store<U32>(frame, 76, value4);
    store<U32>(frame, 72, 4557908u);
    arg1 = frame + 72u;
    store<U32>(frame, 88, arg1);
    value3 = arg2 + 8u;
    word1 = value3;
    if (arg1 != word1) {
        if (value3 == load<U32>(arg2, 24)) {
            store<U32>(frame, 100, value4);
            store<U32>(frame, 96, 4557908u);
            store<U32>(frame, 88, 0u);
            word0 = value3;
            arg1 = frame + 72u;
            word1 = arg1;
            word2 = load<U32>(arg2, 8);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value8 = load<U32>(arg2, 24);
            word0 = value8;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 24, 0u);
            store<U32>(frame, 88, arg1);
            arg1 = frame + 96u;
            word0 = arg1;
            word1 = value3;
            word2 = load<U32>(frame, 96);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            word0 = arg1;
            word1 = load<U32>(frame, 96);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 24, value3);
            arg1 = load<U32>(frame, 88);
            goto done41;
        }
        store<U32>(arg2, 8, 4557908u);
        store<U32>(arg2, 12, value4);
        arg1 = load<U32>(frame, 88);
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        arg1 = load<U32>(arg2, 24);
        store<U32>(frame, 88, arg1);
        store<U32>(arg2, 24, value3);
    done41:;
        if (arg1 != (frame + 72u)) goto done39;
        word0 = load<U32>(frame, 72);
        goto done40;
    }
    word0 = 4557908u;
done40:;
    arg2 = word0 + 16u;
    arg1 = frame + 72u;
    goto done38;
done39:;
    if (arg1) {
        arg2 = load<U32>(arg1, 0) + 20u;
    done38:;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 48);
    word0 = arg2;
    if (word0 == (frame + 32u)) {
        arg2 = frame + 32u;
        word0 = load<U32>(frame, 32) + 16u;
        goto done44;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done44:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value4, 60);
    store<U32>(frame, 36, value4);
    store<U32>(frame, 32, 4557944u);
    store<U32>(frame, 48, (frame + 32u));
    store<U32>(frame, 76, value4);
    store<U32>(frame, 72, 4557944u);
    arg1 = frame + 72u;
    store<U32>(frame, 88, arg1);
    value3 = arg2 + 32u;
    word1 = value3;
    if (arg1 != word1) {
        arg1 = load<U32>(arg2, 48);
        word1 = arg1;
        if (value3 == word1) {
            store<U32>(frame, 100, value4);
            store<U32>(frame, 96, 4557944u);
            store<U32>(frame, 88, 0u);
            word0 = value3;
            arg1 = frame + 72u;
            word1 = arg1;
            word2 = load<U32>(arg2, 32);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value8 = load<U32>(arg2, 48);
            word0 = value8;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 48, 0u);
            store<U32>(frame, 88, arg1);
            arg1 = frame + 96u;
            word0 = arg1;
            word1 = value3;
            word2 = load<U32>(frame, 96);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            word0 = arg1;
            word1 = load<U32>(frame, 96);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 48, value3);
            arg1 = load<U32>(frame, 88);
            goto done50;
        }
        store<U32>(arg2, 32, 4557944u);
        store<U32>(arg2, 36, value4);
        store<U32>(frame, 88, arg1);
        store<U32>(arg2, 48, value3);
    done50:;
        if (arg1 != (frame + 72u)) goto done48;
        word0 = load<U32>(frame, 72);
        goto done49;
    }
    word0 = 4557944u;
done49:;
    arg2 = word0 + 16u;
    arg1 = frame + 72u;
    goto done47;
done48:;
    if (arg1) {
        arg2 = load<U32>(arg1, 0) + 20u;
    done47:;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 48);
    word0 = arg2;
    if (word0 == (frame + 32u)) {
        arg2 = frame + 32u;
        word0 = load<U32>(frame, 32) + 16u;
        goto done53;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done53:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value4, 60);
    store<U32>(frame, 36, value4);
    store<U32>(frame, 32, 4557980u);
    store<U32>(frame, 48, (frame + 32u));
    store<U32>(frame, 76, value4);
    store<U32>(frame, 72, 4557980u);
    arg1 = frame + 72u;
    store<U32>(frame, 88, arg1);
    value3 = arg2 + 80u;
    word1 = value3;
    if (arg1 != word1) {
        arg1 = load<U32>(arg2, 96);
        word1 = arg1;
        if (value3 == word1) {
            store<U32>(frame, 100, value4);
            store<U32>(frame, 96, 4557980u);
            store<U32>(frame, 88, 0u);
            word0 = value3;
            arg1 = frame + 72u;
            word1 = arg1;
            word2 = load<U32>(arg2, 80);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value8 = load<U32>(arg2, 96);
            word0 = value8;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 96, 0u);
            store<U32>(frame, 88, arg1);
            arg1 = frame + 96u;
            word0 = arg1;
            word1 = value3;
            word2 = load<U32>(frame, 96);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            word0 = arg1;
            word1 = load<U32>(frame, 96);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 96, value3);
            arg1 = load<U32>(frame, 88);
            goto done59;
        }
        store<U32>(arg2, 80, 4557980u);
        store<U32>(arg2, 84, value4);
        store<U32>(frame, 88, arg1);
        store<U32>(arg2, 96, value3);
    done59:;
        if (arg1 != (frame + 72u)) goto done57;
        word0 = load<U32>(frame, 72);
        goto done58;
    }
    word0 = 4557980u;
done58:;
    arg2 = word0 + 16u;
    arg1 = frame + 72u;
    goto done56;
done57:;
    if (arg1) {
        arg2 = load<U32>(arg1, 0) + 20u;
    done56:;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 48);
    word0 = arg2;
    if (word0 == (frame + 32u)) {
        arg2 = frame + 32u;
        word0 = load<U32>(frame, 32) + 16u;
        goto done62;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done62:;
        arg1 = word0;
        word0 = arg2;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (S32(load<S8>(frame, 67)) < 0) {
        freeblock(load<U32>(value6, 0));
    }
    arg1 = load<U32>(value7, 28);
    word0 = arg1;
    value3 = load<U32>(value7, 24);
    value13 = value3 + 1u;
    word1 = value13;
    if (word0 >= word1) {
        value8 = load<U32>(value7, 32);
        goto done65;
    }
    arg2 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg1 = arg2;
        arg2 = arg1 << 1;
    } while (arg1 < value13);
    value14 = load<U32>(value7, 32);
    value11 = 0u;
    value8 = allocblock((arg1 << 2));
    arg2 = value3;
    if (arg2) {
        do {
            value6 = value11 << 2;
            value12 = value14 + value6;
            value17 = load<U32>(value12, 0);
            store<U32>(value12, 0, 0u);
            store<U32>((value6 + value8), 0u, value17);
            value6 = load<U32>(value12, 0);
            store<U32>(value12, 0, 0u);
            if (value6) {
                arg2 = load<U32>(value6, 60);
                store<U32>(value6, 60, 0u);
                if (arg2) {
                    freeblock(browserhooks903(arg2));
                }
                textview{value6, 48}.release();
                textview{value6, 36}.release();
                textview{value6, 24}.release();
                textview{value6, 12}.release();
                freeblock(value6);
                arg2 = load<U32>(value7, 24);
            }
            ++value11;
            word0 = value11;
        } while (word0 < arg2);
    }
    freeblock(value14);
    store<U32>(value7, 32, value8);
    store<U32>(value7, 28, arg1);
done65:;
    store<U32>((value8 + (value3 << 2)), 0u, value4);
    store<U32>(value7, 24, value13);
done22:;
    value5 = value5 + 48u;
    word0 = value5;
    if (word0 != value16) goto repeat21;
branch20:;
    value9 = value9 + 12u;
    word0 = value9;
    if (word0 == value15) goto done18;
    arg2 = load<U32>(value10, 0);
    goto repeat19;
done18:;
    if (load<U32>(value7, 24)) goto done3;
    recordwriters381(388333u, 0u);
    indirect1412(value7, 0u);
done3:;
    clientmem::popframe(frame, 112);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3453
void browserhooks3453(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2, word3;
    U64 value13 = 0, wide1;
    frame = clientmem::pushframe(128);
    if (load<U32>(arg3, 0) != 5u) {
        recordwriters381(371636u, 0u);
        store<U32>(frame, 24, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done3;
        word0 = arg1;
        word1 = frame + 24u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U8>(frame, 35, 7u);
    store<U8>(frame, 31, 0u);
    store<U32>(frame, 24, load<U32>(373206u, 0));
    store<U32>(frame, 27, load<U32>(373209u, 0));
    if (!(U32(load<U8>(6561880u, 0)) & 1u)) {
        store<U32>(6561864u, 0, 0u);
        store<U8>(6561880u, 0, 1u);
        if (load<U32>(arg3, 0) != 5u) goto done6;
    }
    buffers2432((frame + 72u), load<U32>(arg3, 8), (frame + 24u));
    word1 = load<U32>(frame, 76) + 16u;
    word2 = load<U32>(frame, 72);
    arg2 = load<U32>(arg3, 8);
    word3 = load<U32>(arg2, 0);
    word2 = word2 == (word3 + load<U32>(arg2, 12));
    arg2 = word2 ? 6561864u : word1;
    textview{frame, 24}.release();
    if (load<U32>(arg2, 0) != 5u) {
        recordwriters381(371679u, 0u);
        store<U32>(frame, 24, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done3;
        word0 = arg1;
        word1 = frame + 24u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U32>(frame, 104, 0u);
    store<U64>(frame, 96, 0ull);
    word1 = load<U32>(arg2, 8);
    value6 = browserhooks495((frame + 72u), word1);
    value4 = load<U32>(value6, 4);
    arg3 = load<U32>(value6, 0);
    word0 = arg3;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        arg2 = arg3;
        goto done10;
    }
    arg2 = arg3;
    do {
        value13 = load<U64>(arg2, 0);
        wide1 = (((value13 >> (7ull & 63)) & (value13 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value4 = value4 + (value7 << 5);
        arg2 = arg2 + value7;
        word0 = arg2;
    } while (S32(load<S8>(word0, 0)) < (-1));
done10:;
    value8 = arg3 + load<U32>(value6, 12);
    word1 = value8;
    if (arg2 == word1) goto done5;
    value9 = frame + 60u;
    value7 = frame + 48u;
    value10 = frame + 36u;
    value11 = frame + 64u;
    do {
        if (load<U32>(value4, 16) != 5u) {
            word1 = load<U32>(value4, 0);
            word3 = S32(load<S8>(value4, 11)) < 0;
            store<U32>(frame, 16, (word3 ? word1 : value4));
            recordwriters381(371580u, (frame + 16u));
            goto done14;
        }
        arg3 = load<U32>(value4, 24);
        buffers904((frame + 24u), arg3);
        word0 = load<U32>(frame, 28);
        if (load<U32>(word0, 16) == 3u) {
            strings579((frame + 24u), arg3, 420583u);
            word0 = load<U32>(frame, 28);
            if (load<U32>(word0, 16) == 3u) goto done16;
        }
        arg3 = load<U32>(value4, 0);
        value5 = U32(load<S8>(value4, 11));
        store<U32>(frame, 32, 0u);
        store<U64>(frame, 24, 0ull);
        value12 = frame + 24u;
        owners844((value4 + 16u), value12);
        store<U32>(frame, 0, U32(U32(S32(value5) < 0) ? arg3 : value4));
        word1 = load<U32>(frame, 24);
        word3 = S32(load<S8>(frame, 35)) < 0;
        store<U32>(frame, 4, (word3 ? word1 : value12));
        recordwriters381(377870u, frame);
        if (S32(load<S8>(frame, 35)) >= 0) goto done14;
        freeblock(load<U32>(frame, 24));
        goto done14;
    done16:;
        store<U64>(value11, 0, 0ull);
        store<U64>(frame, 56, 0ull);
        store<U64>(value7, 0, 0ull);
        store<U64>(frame, 40, 0ull);
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 0ull);
        buffers904((frame + 112u), arg3);
        value5 = load<U32>(frame, 116);
        word0 = value5;
        if (load<U32>(word0, 16) != 3u) goto done6;
        value5 = load<U32>(value5, 24);
        word1 = load<U32>(value5, 0);
        word3 = S32(load<S8>(value5, 11)) < 0;
        assignterminatedtext((frame + 24u), (word3 ? word1 : value5));
        strings579((frame + 112u), arg3, 420583u);
        value5 = load<U32>(frame, 116);
        word0 = value5;
        if (load<U32>(word0, 16) != 3u) goto done6;
        value5 = load<U32>(value5, 24);
        word1 = load<U32>(value5, 0);
        word3 = S32(load<S8>(value5, 11)) < 0;
        assignterminatedtext(value10, (word3 ? word1 : value5));
        strings579((frame + 112u), arg3, 419228u);
        word0 = load<U32>(frame, 116);
        if (load<U32>(word0, 16) == 3u) {
            strings579((frame + 112u), arg3, 419228u);
            arg3 = load<U32>(frame, 116);
            word0 = arg3;
            if (load<U32>(word0, 16) != 3u) goto done6;
            arg3 = load<U32>(arg3, 24);
            word1 = load<U32>(arg3, 0);
            word3 = S32(load<S8>(arg3, 11)) < 0;
            assignterminatedtext(value7, (word3 ? word1 : arg3));
        }
        word1 = load<U32>(value4, 0);
        word3 = S32(load<S8>(value4, 11)) < 0;
        assignterminatedtext(value9, (word3 ? word1 : value4));
        owners1413((frame + 96u), (frame + 24u));
        textview{frame, 60}.release();
        textview{frame, 48}.release();
        textview{frame, 36}.release();
        textview{frame, 24}.release();
    done14:;
        value4 = value4 + 32u;
        arg3 = arg2 + 1u;
        if (S32(load<S8>(arg2, 1)) <= (-2)) {
            do {
                value13 = load<U64>(arg3, 0);
                wide1 = (((value13 >> (7ull & 63)) & (value13 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                arg2 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                value4 = value4 + (arg2 << 5);
                arg3 = arg2 + arg3;
                word0 = arg3;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
        arg2 = arg3;
        word1 = arg2;
    } while (value8 != word1);
    goto done5;
done6:;
    abortapp();
    __builtin_trap();
done5:;
    store<U32>(frame, 24, (frame + 96u));
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done3;
    word0 = arg1;
    word1 = frame + 24u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U32>(value6, 12)) {
        arg3 = 0u;
        do {
            word0 = load<U32>(value6, 0) + arg3;
            if (S32(load<S8>(word0, 0)) < 0) goto done26;
            arg1 = load<U32>(value6, 4) + (arg3 << 5);
            word0 = owners420((arg1 + 16u));
            textview{arg1}.release();
        done26:;
            ++arg3;
            word0 = arg3;
        } while (word0 != load<U32>(value6, 12));
        freeblock(load<U32>(value6, 0));
    }
    arg3 = load<U32>(frame, 104);
    arg1 = load<U32>(frame, 96);
    if (arg1) {
        arg1 = arg3 + (arg1 * 48u);
        do {
            textview{arg3, 36}.release();
            textview{arg3, 24}.release();
            textview{arg3, 12}.release();
            textview{arg3}.release();
            arg3 = arg3 + 48u;
            word0 = arg3;
        } while (word0 != arg1);
        arg3 = load<U32>(frame, 104);
    }
    store<U32>(frame, 96, 0u);
    freeblock(arg3);
    goto done2;
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    clientmem::popframe(frame, 128);
}

// 原函式 3495
void browserhooks3495(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    input = load<U32>(4650432u, 0);
    value1 = load<U32>(4650424u, 0);
    if (value1) {
        value2 = input + (value1 * 240u);
    repeat4:;
        value3 = load<U32>(input, 228);
        if (value3 != 4294967295u) {
            value1 = load<U32>(input, 200);
            if (value1) {
                store<U32>(value1, 196, load<U32>(input, 196));
                goto done6;
            }
            if (load<U32>(clientmem::activehead, 0) != input) goto done6;
            store<U32>(clientmem::activehead, 0, load<U32>(input, 196));
        done6:;
            value4 = load<U32>(input, 196);
            if (value4) {
                store<U32>(value4, 200, value1);
            }
            store<U64>(input, 196, 0ull);
            releasecanvasid(value3);
            store<U32>(input, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(input, 196)) goto done9;
        if (load<U32>(input, 200)) goto done9;
        if (load<U32>(clientmem::activehead, 0) == input) goto done9;
        input = input + 240u;
        if (!(input == value2)) {
            goto repeat4;
        done9:;
            abortapp();
            __builtin_trap();
        }
        input = load<U32>(4650432u, 0);
    }
    store<U32>(4650424u, 0, 0u);
    freeblock(input);
}

// 原函式 3496
void browserhooks3496(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    input = load<U32>(4650388u, 0);
    value1 = load<U32>(4650380u, 0);
    if (value1) {
        value2 = input + (value1 * 240u);
    repeat4:;
        value3 = load<U32>(input, 228);
        if (value3 != 4294967295u) {
            value1 = load<U32>(input, 200);
            if (value1) {
                store<U32>(value1, 196, load<U32>(input, 196));
                goto done6;
            }
            if (load<U32>(clientmem::activehead, 0) != input) goto done6;
            store<U32>(clientmem::activehead, 0, load<U32>(input, 196));
        done6:;
            value4 = load<U32>(input, 196);
            if (value4) {
                store<U32>(value4, 200, value1);
            }
            store<U64>(input, 196, 0ull);
            releasecanvasid(value3);
            store<U32>(input, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(input, 196)) goto done9;
        if (load<U32>(input, 200)) goto done9;
        if (load<U32>(clientmem::activehead, 0) == input) goto done9;
        input = input + 240u;
        if (!(input == value2)) {
            goto repeat4;
        done9:;
            abortapp();
            __builtin_trap();
        }
        input = load<U32>(4650388u, 0);
    }
    store<U32>(4650380u, 0, 0u);
    freeblock(input);
}

// 原函式 3607
void browserhooks3607(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    store<U8>(5220452u, 0, 0u);
    input = load<U32>(5220428u, 0);
    value1 = load<U32>(5220420u, 0);
    if (value1) {
        value2 = input + (value1 * 240u);
    repeat4:;
        value3 = load<U32>(input, 228);
        if (value3 != 4294967295u) {
            value1 = load<U32>(input, 200);
            if (value1) {
                store<U32>(value1, 196, load<U32>(input, 196));
                goto done6;
            }
            if (load<U32>(clientmem::activehead, 0) != input) goto done6;
            store<U32>(clientmem::activehead, 0, load<U32>(input, 196));
        done6:;
            value4 = load<U32>(input, 196);
            if (value4) {
                store<U32>(value4, 200, value1);
            }
            store<U64>(input, 196, 0ull);
            releasecanvasid(value3);
            store<U32>(input, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(input, 196)) goto done9;
        if (load<U32>(input, 200)) goto done9;
        if (load<U32>(clientmem::activehead, 0) == input) goto done9;
        input = input + 240u;
        if (!(input == value2)) {
            goto repeat4;
        done9:;
            abortapp();
            __builtin_trap();
        }
        input = load<U32>(5220428u, 0);
    }
    store<U32>(5220420u, 0, 0u);
    freeblock(input);
}

// 原函式 3610
void browserhooks3610(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 time_ms;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F32 value4 = 0;
    U32 value5 = 0, value6 = 0;
    if (load<U8>((input + 3216u), 0u)) {
        store<U8>(input, 3216, 0u);
    }
    if (load<U8>(5402656u, 0)) {
        value5 = U32(load<U8>(5402655u, 0));
        goto done3;
    }
    value5 = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5402655u, 0, value5);
done3:;
    time_ms = clockms();
    value6 = input + 1480u;
    value2 = load<F64>(value6, 0);
    store<F64>(value6, 0, time_ms);
    if (load<U8>((input + 1464u), 0u)) {
        store<U8>(input, 1464, 0u);
        value4 = F32(value5);
        store<F32>((input + 1472u), 0u, value4);
        store<F32>((input + 1468u), 0u, value4);
        return;
    }
    value4 = F32((time_ms - value2));
    if (value5) {
        value2 = F64((load<F32>((input + 1468u), 0u)));
        if (value2 > 0.9999) {
            store<U32>(input, 1468, 1065353216u);
            value2 = F64((load<F32>((input + 1472u), 0u)));
            value1 = expmone((F64(value4) * -0.0549774474887281));
            minimum = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done8;
            if (value1 != value2) goto done8;
            value1 = nextfloat(value2, 1.0);
        done8:;
            store<F32>(input, 1472, F32(value1));
            return;
        }
        value1 = expmone((F64(value4) * -0.08939183985000877));
        minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done9;
        if (value1 != value2) goto done9;
        value1 = nextfloat(value2, 1.0);
    done9:;
        store<F32>(input, 1468, F32(value1));
        return;
    }
    value2 = F64((load<F32>((input + 1472u), 0u)));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value4) * -0.0549774474887281));
        minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done11;
        if (value1 != value2) goto done11;
        value1 = nextfloat(value2, 0.0);
    done11:;
        store<F32>(input, 1472, F32(value1));
        return;
    }
    store<U32>(input, 1472, 0u);
    value2 = F64((load<F32>((input + 1468u), 0u)));
    value1 = expmone((F64(value4) * -0.08939183985000877));
    minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done12;
    if (value1 != value2) goto done12;
    value1 = nextfloat(value2, 0.0);
done12:;
    store<F32>(input, 1468, F32(value1));
}

// 原函式 3611
void browserhooks3611(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 word1, word3, word5;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, real0;
    F32 real1, real2, real3, real4, real5;
    F64 value24 = 0, decimal3;
    frame = clientmem::pushframe(496);
    browserhooks1975((frame + 304u), (arg1 + 8u), arg2);
    value21 = load<F32>((arg1 + 2952u), 0u);
    value4 = load<U32>(arg2, 24);
    store<U64>((frame + 64u), 0u, load<U64>(value4, 16));
    store<U64>(frame, 56, load<U64>(value4, 8));
    store<U64>(frame, 48, load<U64>(value4, 0));
    value13 = load<F32>((arg1 + 2996u), 0u);
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    value2 = load<U32>((arg1 + 2948u), 0u);
    switch ((value2 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value8 = load<F32>(arg1, 2992);
    real1 = 0.0f;
    goto done3;
done5:;
    value8 = load<F32>(arg1, 2992);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done3;
done4:;
    value8 = load<F32>(arg1, 2992);
    real1 = value21 - value8;
done3:;
    value9 = real1;
    value11 = real1 + load<F32>(arg2, 44);
    real1 = value11;
    value7 = load<F32>(arg1, 2976);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value8) ? value8 : real3))) goto done2;
    if ((value12 + load<F32>(arg2, 36)) < value11) goto done2;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value12 = load<F32>(arg2, 48) + 0.0f;
    real1 = value12;
    value11 = load<F32>((arg1 + 2980u), 0u);
    real3 = value11;
    if (real0 > (real1 + (U32(value11 > value13) ? value13 : real3))) goto done2;
    if ((value8 + load<F32>(arg2, 40)) < value12) goto done2;
    value7 = load<F32>(value4, 20);
    value14 = value7 * 0.0f;
    value12 = load<F32>(value4, 4);
    value10 = load<F32>(value4, 12);
    value8 = value14 + ((value12 * 0.0f) + value10);
    store<F32>(value4, 12, value8);
    value15 = load<F32>(value4, 16);
    value16 = value15 * 0.0f;
    value11 = load<F32>(value4, 0);
    value17 = load<F32>(value4, 8);
    value13 = value16 + ((value11 * 0.0f) + value17);
    store<F32>(value4, 8, value13);
    value18 = value10 * 0.0f;
    value7 = value7 + ((value12 * value9) + value18);
    store<F32>(value4, 20, value7);
    real1 = value15;
    value15 = value17 * 0.0f;
    value10 = real1 + ((value11 * value9) + value15);
    store<F32>(value4, 16, value10);
    value12 = value14 + (value12 + value18);
    store<F32>(value4, 4, value12);
    value11 = value16 + (value11 + value15);
    store<F32>(value4, 0, value11);
    store<U64>(frame, 88, load<U64>(value4, 16));
    store<U64>(frame, 80, load<U64>(value4, 8));
    store<U64>(frame, 72, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    store<F32>(value4, 20, (value7 + ((value12 * 5.0f) + (value8 * 5.0f))));
    store<F32>(value4, 16, (value10 + ((value11 * 5.0f) + (value13 * 5.0f))));
    value7 = value7 * 0.0f;
    store<F32>(value4, 12, (value7 + ((value12 * 0.0f) + value8)));
    value10 = value10 * 0.0f;
    store<F32>(value4, 8, (value10 + ((value11 * 0.0f) + value13)));
    store<F32>(value4, 4, (value7 + (value12 + (value8 * 0.0f))));
    store<F32>(value4, 0, (value10 + (value11 + (value13 * 0.0f))));
    value8 = load<F32>(arg1, 724);
    value13 = load<F32>(arg1, 720);
    store<U8>(frame, 46, U32(load<U8>(arg1, 26)));
    store<U16>(frame, 44, U32(load<U16>(arg1, 24)));
    owners470(value4, (arg1 + 32u), (frame + 44u), 3.0f, 3.0f, 0.0f, 0.0f, value13, value8, 1u, 0u);
    savecanvas(load<U32>(value4, 228));
    copydest = copymemory(((frame + 104u) | 4u), value4, 184u);
    store<U8>(value4, 48, 1u);
    value10 = load<F32>(value4, 20);
    value11 = load<F32>(value4, 4);
    value12 = (value8 * 0.5f) + 0.0f;
    value14 = value12 + 3.0f;
    value7 = load<F32>(value4, 12);
    value15 = value10 + ((value11 * value14) + (value12 * value7));
    value10 = value10 * 0.0f;
    value16 = value10 + (value11 + (value7 * 0.0f));
    value17 = value16 * 0.0f;
    value10 = value10 + ((value11 * 0.0f) + value7);
    value18 = value10 * 0.0f;
    store<F32>(value4, 20, (value15 + (value17 + value18)));
    value19 = load<F32>(value4, 16);
    value11 = load<F32>(value4, 0);
    value7 = load<F32>(value4, 8);
    value14 = value19 + ((value11 * value14) + (value12 * value7));
    value19 = value19 * 0.0f;
    value20 = value19 + (value11 + (value7 * 0.0f));
    value22 = value20 * 0.0f;
    value11 = value19 + ((value11 * 0.0f) + value7);
    value7 = value11 * 0.0f;
    store<F32>(value4, 16, (value14 + (value22 + value7)));
    value15 = value15 * 0.0f;
    value8 = F32(((F64((U32(value8 < value13) ? value8 : value13))) * 0.6));
    store<F32>(value4, 12, (value15 + (value17 + (value10 * value8))));
    value10 = value14 * 0.0f;
    store<F32>(value4, 8, (value10 + (value22 + (value11 * value8))));
    store<F32>(value4, 4, (value15 + ((value16 * value8) + value18)));
    store<F32>(value4, 0, (value10 + ((value20 * value8) + value7)));
    store<U8>(frame, 42, 255u);
    store<U8>(frame, 98, 255u);
    store<U16>(frame, 96, 65535u);
    store<U16>(frame, 40, 65535u);
    setfillcolor(value4, (frame + 40u));
    savecanvas(load<U32>(value4, 228));
    value2 = copymemory(((frame + 304u) | 4u), value4, 184u);
    if (U32(load<U8>(value4, 56)) != 1u) {
        store<U8>(value4, 56, 1u);
        setlinejoin(load<U32>(value4, 228), 1u);
    }
    store<U8>(value4, 48, 1u);
    value8 = load<F32>(value4, 20);
    value11 = load<F32>(value4, 4);
    value7 = value11 * 0.0f;
    value10 = load<F32>(value4, 12);
    value14 = value10 * 0.0f;
    store<F32>(value4, 20, (value8 + (value7 + value14)));
    value15 = load<F32>(value4, 16);
    value16 = load<F32>(value4, 0);
    value17 = value16 * 0.0f;
    value18 = load<F32>(value4, 8);
    value19 = value18 * 0.0f;
    store<F32>(value4, 16, (value15 + (value17 + value19)));
    value8 = value8 * 0.0f;
    store<F32>(value4, 12, (value8 + (value7 + (value10 * 0.4000000059604645f))));
    value7 = value15 * 0.0f;
    store<F32>(value4, 8, (value7 + (value17 + (value18 * 0.4000000059604645f))));
    store<F32>(value4, 4, (value8 + ((value11 * 0.4000000059604645f) + value14)));
    store<F32>(value4, 0, (value7 + ((value16 * 0.4000000059604645f) + value19)));
    store<U8>(frame, 38, 33u);
    store<U8>(frame, 298, 33u);
    store<U16>(frame, 296, 43287u);
    store<U16>(frame, 36, 43287u);
    setfillcolor(value4, (frame + 36u));
    value6 = owners382(4662964u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value4);
        word0 = load<U32>(value4, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(4663352u, 0)));
    }
    value6 = owners382(4663396u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(value4);
        word0 = load<U32>(value4, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(4663784u, 0)));
    }
    value2 = copymemory(value4, value2, 178u);
    beginpath(load<U32>(value2, 228));
    restorecanvas(load<U32>(value2, 228));
    value2 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(value2, 228));
    restorecanvas(load<U32>(value2, 228));
    value5 = arg1 + 664u;
    value15 = paths389(value5);
    value16 = load<F32>(arg1, 704);
    value8 = load<F32>(arg1, 708);
    store<U64>(frame, 320, load<U64>(value2, 16));
    store<U64>(frame, 312, load<U64>(value2, 8));
    store<U64>(frame, 304, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value17 = load<F32>(value2, 16);
    value10 = value17 * 0.0f;
    value11 = load<F32>(value2, 0);
    value7 = load<F32>(value2, 8);
    store<F32>(value2, 0, (value10 + (value11 + (value7 * 0.0f))));
    store<F32>(value2, 8, (value10 + (value7 + (value11 * 0.0f))));
    value18 = load<F32>(value2, 20);
    value19 = value18 * 0.0f;
    value10 = load<F32>(value2, 4);
    value14 = load<F32>(value2, 12);
    store<F32>(value2, 4, (value19 + (value10 + (value14 * 0.0f))));
    store<F32>(value2, 12, (value19 + (value14 + (value10 * 0.0f))));
    value12 = F32((F64(value12) + ((F64((F32((F64(value8) * -1.4))))) * 0.5)));
    value7 = value7 * value12;
    word0 = value2;
    real1 = value17;
    real2 = value11;
    decimal3 = F64((((value13 + 35.0f) * 0.5f) + 0.0f));
    real4 = value15;
    value8 = value8 * value16;
    value8 = value8 + value8;
    real5 = value8;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value8);
        goto done10;
    }
    word5 = 2147483648u;
done10:;
    value8 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value8) + value7)));
    store<F32>(value2, 20, (value18 + ((value10 * value8) + (value14 * value12))));
    paths401(value5, value2);
    store<U64>(value2, 16, load<U64>(frame, 320));
    store<U64>(value2, 8, load<U64>(frame, 312));
    store<U64>(value2, 0, load<U64>(frame, 304));
    store<U8>(value2, 48, 1u);
    word0 = load<U32>(arg1, 480);
    if (word0 != load<U32>(5438104u, 0)) goto done12;
    if (!load<U8>(arg1, 472)) {
        if (!load<U32>(arg1, 544)) goto done12;
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done17;
    if (load<U8>(5662361u, 0)) goto done17;
    if (load<U8>(5662362u, 0)) goto done17;
    if (!(!load<U8>(5662363u, 0))) {
    done17:;
        browserhooks1539();
    }
    store<U8>(4655592u, 0, 1u);
    recordwriters839();
done12:;
    store<U64>(value2, 0, load<U64>(frame, 72));
    store<U64>(value2, 16, load<U64>(frame, 88));
    store<U64>(value2, 8, load<U64>(frame, 80));
    store<U8>(value2, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value8 = load<F32>(value2, 8);
    value13 = load<F32>(value2, 0);
    store<F32>(value2, 16, (value7 + ((value8 * -0.0f) - (value13 * value9))));
    value10 = load<F32>(value2, 20);
    value14 = value10 * 0.0f;
    value12 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value14 + ((value12 * 0.0f) + value11)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value8 + (value13 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value13 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value10 + ((value11 * -0.0f) - (value12 * value9))));
    store<F32>(value2, 4, (value14 + (value12 + (value11 * 0.0f))));
    value2 = load<U32>(arg1, 2948);
    value13 = load<F32>(arg1, 2996);
done2:;
    value13 = value13 + 0.0f;
    value9 = load<F32>((arg1 + 3036u), 0u);
    value11 = load<F32>(arg2, 28);
    real0 = value11;
    switch ((value2 - 1u)) {
        case 0: goto done21;
        case 1: goto done20;
        default: goto done22;
    }
done22:;
    value8 = load<F32>(arg1, 3032);
    real1 = 0.0f;
    goto done19;
done21:;
    value8 = load<F32>(arg1, 3032);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done19;
done20:;
    value8 = load<F32>(arg1, 3032);
    real1 = value21 - value8;
done19:;
    value12 = real1;
    value7 = real1 + load<F32>(arg2, 44);
    real1 = value7;
    value10 = load<F32>(arg1, 3016);
    real3 = value10;
    if (real0 > (real1 + (U32(value8 < value10) ? value8 : real3))) goto done18;
    if ((value11 + load<F32>(arg2, 36)) < value7) goto done18;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value11 = value13 + load<F32>(arg2, 48);
    real1 = value11;
    value7 = load<F32>((arg1 + 3020u), 0u);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value9) ? value9 : real3))) goto done18;
    if ((value8 + load<F32>(arg2, 40)) < value11) goto done18;
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value10 = load<F32>(value2, 16);
    value9 = load<F32>(value2, 0);
    value8 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value10 + ((value9 * value12) + (value13 * value8))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value11 = load<F32>(value2, 4);
    value7 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value11 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value2, 8, (value10 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value10 + (value9 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value11 * value12) + (value13 * value7))));
    store<F32>(value2, 4, (value15 + (value11 + (value7 * 0.0f))));
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value9 = load<F32>(value2, 0);
    value10 = -value12;
    value8 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value7 + ((value9 * value10) - (value8 * value13))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value12 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value12 * 0.0f) + value11)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value9 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value12 * value10) - (value11 * value13))));
    store<F32>(value2, 4, (value15 + (value12 + (value11 * 0.0f))));
    value2 = load<U32>(arg1, 2948);
    value9 = load<F32>(arg1, 3036);
done18:;
    value11 = value13 + value9;
    value9 = load<F32>((arg1 + 3076u), 0u);
    value13 = load<F32>(arg2, 28);
    real0 = value13;
    switch ((value2 - 1u)) {
        case 0: goto done26;
        case 1: goto done25;
        default: goto done27;
    }
done27:;
    value8 = load<F32>(arg1, 3072);
    real1 = 0.0f;
    goto done24;
done26:;
    value8 = load<F32>(arg1, 3072);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done24;
done25:;
    value8 = load<F32>(arg1, 3072);
    real1 = value21 - value8;
done24:;
    value14 = real1;
    value12 = real1 + load<F32>(arg2, 44);
    real1 = value12;
    value7 = load<F32>(arg1, 3056);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value8) ? value8 : real3))) goto done23;
    if ((value13 + load<F32>(arg2, 36)) < value12) goto done23;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value13 = value11 + load<F32>(arg2, 48);
    real1 = value13;
    value12 = load<F32>((arg1 + 3060u), 0u);
    real3 = value12;
    if (real0 > (real1 + (U32(value9 < value12) ? value9 : real3))) goto done23;
    if ((value8 + load<F32>(arg2, 40)) < value13) goto done23;
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value8 = load<F32>(value2, 16);
    value13 = load<F32>(value2, 0);
    value12 = load<F32>(value2, 8);
    value7 = value8 + ((value13 * value14) + (value11 * value12));
    store<F32>(value2, 16, value7);
    value10 = load<F32>(value2, 20);
    value17 = value10 * 0.0f;
    value15 = load<F32>(value2, 4);
    value16 = load<F32>(value2, 12);
    value9 = value17 + ((value15 * 0.0f) + value16);
    store<F32>(value2, 12, value9);
    value18 = value8 * 0.0f;
    value8 = value18 + (value12 + (value13 * 0.0f));
    store<F32>(value2, 8, value8);
    value13 = value18 + (value13 + (value12 * 0.0f));
    store<F32>(value2, 0, value13);
    value10 = value10 + ((value15 * value14) + (value11 * value16));
    store<F32>(value2, 20, value10);
    value12 = value17 + (value15 + (value16 * 0.0f));
    store<F32>(value2, 4, value12);
    value24 = F64((load<F32>((arg1 + 1472u), 0u)));
    if (!(value24 > 0.0001)) goto branch28;
    store<U64>(frame, 120, load<U64>(value2, 16));
    store<U64>(frame, 112, load<U64>(value2, 8));
    store<U64>(frame, 104, load<U64>(value2, 0));
    if (value24 <= 0.9999) {
        value19 = load<F32>((arg1 + 1456u), 0u);
        value20 = load<F32>((arg1 + 1460u), 0u);
        value17 = value10 * 0.0f;
        value15 = value17 + ((value12 * 0.0f) + value9);
        store<F32>(value2, 12, value15);
        value18 = value7 * 0.0f;
        value16 = value18 + ((value13 * 0.0f) + value8);
        store<F32>(value2, 8, value16);
        value17 = value17 + (value12 + (value9 * 0.0f));
        store<F32>(value2, 4, value17);
        value18 = value18 + (value13 + (value8 * 0.0f));
        store<F32>(value2, 0, value18);
        real1 = value10;
        value10 = value19 + 10.0f;
        value19 = value10 * 0.5f;
        real3 = value9;
        value20 = value20 + 10.0f;
        value9 = value20 * 0.5f;
        value12 = real1 + ((value12 * value19) + (real3 * value9));
        store<F32>(value2, 20, value12);
        value8 = value7 + ((value13 * value19) + (value8 * value9));
        store<F32>(value2, 16, value8);
        value9 = load<F32>(arg1, 1472);
        store<U8>(value2, 48, 1u);
        value7 = value17 * 0.0f;
        value13 = value15 * 0.0f;
        value19 = (value7 + value13) + value12;
        value12 = value12 * 0.0f;
        value13 = value12 + ((value17 * value9) + value13);
        value17 = value10 * -0.5f;
        value20 = value20 * -0.5f;
        value12 = value12 + (value7 + (value15 * value9));
        value10 = value19 + ((value13 * value17) + (value20 * value12));
        store<F32>(value2, 20, value10);
        value7 = value18 * 0.0f;
        value15 = value16 * 0.0f;
        value22 = (value7 + value15) + value8;
        value8 = value8 * 0.0f;
        value15 = value8 + ((value18 * value9) + value15);
        value16 = value8 + (value7 + (value16 * value9));
        value7 = value22 + ((value15 * value17) + (value20 * value16));
        store<F32>(value2, 16, value7);
        value17 = value19 * 0.0f;
        value9 = value17 + ((value13 * 0.0f) + value12);
        store<F32>(value2, 12, value9);
        value18 = value22 * 0.0f;
        value8 = value18 + ((value15 * 0.0f) + value16);
        store<F32>(value2, 8, value8);
        value12 = value17 + (value13 + (value12 * 0.0f));
        store<F32>(value2, 4, value12);
        value13 = value18 + (value15 + (value16 * 0.0f));
        store<F32>(value2, 0, value13);
    }
    store<U8>(value2, 48, 1u);
    store<F32>(value2, 20, (value10 + ((value12 * 5.0f) + (value9 * 5.0f))));
    store<F32>(value2, 16, (value7 + ((value13 * 5.0f) + (value8 * 5.0f))));
    value10 = value10 * 0.0f;
    store<F32>(value2, 12, (value10 + ((value12 * 0.0f) + value9)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + ((value13 * 0.0f) + value8)));
    store<F32>(value2, 4, (value10 + (value12 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value13 + (value8 * 0.0f))));
    value9 = load<F32>((arg1 + 1460u), 0u);
    value8 = load<F32>((arg1 + 1456u), 0u);
    store<U8>(frame, 34, U32(load<U8>(arg1, 762)));
    store<U16>(frame, 32, U32(load<U16>(arg1, 760)));
    owners470(value2, (arg1 + 768u), (frame + 32u), 3.0f, 3.0f, 0.0f, 0.0f, value8, value9, 1u, 0u);
    savecanvas(load<U32>(value2, 228));
    copydest2 = copymemory(((frame + 304u) | 4u), value2, 184u);
    store<U8>(value2, 48, 1u);
    value10 = load<F32>(value2, 20);
    value12 = load<F32>(value2, 4);
    value13 = (value9 * 0.5f) + 0.0f;
    value15 = value13 + 3.0f;
    value7 = load<F32>(value2, 12);
    value16 = value10 + ((value12 * value15) + (value13 * value7));
    value10 = value10 * 0.0f;
    value17 = value10 + (value12 + (value7 * 0.0f));
    value18 = value17 * 0.0f;
    value10 = value10 + ((value12 * 0.0f) + value7);
    value19 = value10 * 0.0f;
    store<F32>(value2, 20, (value16 + (value18 + value19)));
    value20 = load<F32>(value2, 16);
    value12 = load<F32>(value2, 0);
    value7 = load<F32>(value2, 8);
    value15 = value20 + ((value12 * value15) + (value13 * value7));
    value20 = value20 * 0.0f;
    value22 = value20 + (value12 + (value7 * 0.0f));
    value23 = value22 * 0.0f;
    value12 = value20 + ((value12 * 0.0f) + value7);
    value7 = value12 * 0.0f;
    store<F32>(value2, 16, (value15 + (value23 + value7)));
    value16 = value16 * 0.0f;
    value9 = F32(((F64((U32(value8 > value9) ? value9 : value8))) * 0.6));
    store<F32>(value2, 12, (value16 + (value18 + (value10 * value9))));
    value10 = value15 * 0.0f;
    store<F32>(value2, 8, (value10 + (value23 + (value12 * value9))));
    store<F32>(value2, 4, (value16 + ((value17 * value9) + value19)));
    store<F32>(value2, 0, (value10 + ((value22 * value9) + value7)));
    store<U8>(frame, 30, 255u);
    store<U8>(frame, 74, 255u);
    store<U16>(frame, 72, 65535u);
    store<U16>(frame, 28, 65535u);
    setfillcolor(value2, (frame + 28u));
    recordwriters1452(value2);
    value5 = copymemory(value2, copydest2, 178u);
    beginpath(load<U32>(value5, 228));
    restorecanvas(load<U32>(value5, 228));
    value6 = arg1 + 1400u;
    value16 = paths389(value6);
    value17 = load<F32>((arg1 + 1440u), 0u);
    value9 = load<F32>((arg1 + 1444u), 0u);
    store<U64>(frame, 320, load<U64>(value2, 16));
    store<U64>(frame, 312, load<U64>(value2, 8));
    store<U64>(frame, 304, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value18 = load<F32>(value2, 16);
    value10 = value18 * 0.0f;
    value12 = load<F32>(value5, 0);
    value7 = load<F32>(value2, 8);
    store<F32>(value5, 0, (value10 + (value12 + (value7 * 0.0f))));
    store<F32>(value2, 8, (value10 + (value7 + (value12 * 0.0f))));
    value19 = load<F32>(value5, 20);
    value20 = value19 * 0.0f;
    value10 = load<F32>(value5, 4);
    value15 = load<F32>(value5, 12);
    store<F32>(value5, 4, (value20 + (value10 + (value15 * 0.0f))));
    store<F32>(value5, 12, (value20 + (value15 + (value10 * 0.0f))));
    value13 = F32((F64(value13) + ((F64((F32((F64(value9) * -1.4))))) * 0.5)));
    value7 = value7 * value13;
    word0 = value2;
    real1 = value18;
    real2 = value12;
    decimal3 = F64((((value8 + 35.0f) * 0.5f) + 0.0f));
    real4 = value16;
    value9 = value9 * value17;
    value9 = value9 + value9;
    real5 = value9;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value9);
        goto done30;
    }
    word5 = 2147483648u;
done30:;
    value9 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value9) + value7)));
    store<F32>(value5, 20, (value19 + ((value10 * value9) + (value15 * value13))));
    paths401(value6, value5);
    store<U64>(value2, 16, load<U64>(frame, 320));
    store<U64>(value2, 8, load<U64>(frame, 312));
    store<U64>(value5, 0, load<U64>(frame, 304));
    store<U8>(value5, 48, 1u);
    word0 = load<U32>((arg1 + 1216u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done32;
    if (!U32(load<U8>((arg1 + 1208u), 0u))) {
        if (!(load<U32>((arg1 + 1280u), 0u))) goto done32;
    }
    if (!load<U8>(5650721u, 0)) {
        store<U8>(5650720u, 0, 1u);
    }
    recordwriters839();
done32:;
    store<U64>(value5, 0, load<U64>(frame, 104));
    store<U64>(value5, 16, load<U64>(frame, 120));
    store<U64>(value5, 8, load<U64>(frame, 112));
    store<U8>(value5, 48, 1u);
branch28:;
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value9 = load<F32>(value2, 0);
    value10 = -value14;
    value8 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value7 + ((value9 * value10) - (value8 * value11))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value13 = load<F32>(value2, 4);
    value12 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value13 * 0.0f) + value12)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value9 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value13 * value10) - (value12 * value11))));
    store<F32>(value2, 4, (value15 + (value13 + (value12 * 0.0f))));
    value2 = load<U32>(arg1, 2948);
    value9 = load<F32>(arg1, 3076);
done23:;
    value13 = value11 + value9;
    value9 = load<F32>((arg1 + 3116u), 0u);
    value11 = load<F32>(arg2, 28);
    real0 = value11;
    switch ((value2 - 1u)) {
        case 0: goto done38;
        case 1: goto done37;
        default: goto done39;
    }
done39:;
    value8 = load<F32>(arg1, 3112);
    real1 = 0.0f;
    goto done36;
done38:;
    value8 = load<F32>(arg1, 3112);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done36;
done37:;
    value8 = load<F32>(arg1, 3112);
    real1 = value21 - value8;
done36:;
    value12 = real1;
    value7 = real1 + load<F32>(arg2, 44);
    real1 = value7;
    value10 = load<F32>(arg1, 3096);
    real3 = value10;
    if (real0 > (real1 + (U32(value8 < value10) ? value8 : real3))) goto done35;
    if ((value11 + load<F32>(arg2, 36)) < value7) goto done35;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value11 = value13 + load<F32>(arg2, 48);
    real1 = value11;
    value7 = load<F32>((arg1 + 3100u), 0u);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value9) ? value9 : real3))) goto done35;
    if ((value8 + load<F32>(arg2, 40)) < value11) goto done35;
    value2 = load<U32>(arg2, 24);
    value15 = load<F32>(value2, 20);
    value17 = value15 * 0.0f;
    value11 = load<F32>(value2, 4);
    value7 = load<F32>(value2, 12);
    value9 = value17 + ((value11 * 0.0f) + value7);
    store<F32>(value2, 12, value9);
    value16 = load<F32>(value2, 16);
    value18 = value16 * 0.0f;
    value10 = load<F32>(value2, 0);
    value14 = load<F32>(value2, 8);
    value8 = value18 + ((value10 * 0.0f) + value14);
    store<F32>(value2, 8, value8);
    value15 = value15 + ((value11 * value12) + (value13 * value7));
    store<F32>(value2, 20, value15);
    value16 = value16 + ((value10 * value12) + (value13 * value14));
    store<F32>(value2, 16, value16);
    value11 = value17 + (value11 + (value7 * 0.0f));
    store<F32>(value2, 4, value11);
    value7 = value18 + (value10 + (value14 * 0.0f));
    store<F32>(value2, 0, value7);
    store<U64>(frame, 120, load<U64>(value2, 16));
    store<U64>(frame, 112, load<U64>(value2, 8));
    store<U64>(frame, 104, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    store<F32>(value2, 20, (value15 + ((value11 * 5.0f) + (value9 * 5.0f))));
    store<F32>(value2, 16, (value16 + ((value7 * 5.0f) + (value8 * 5.0f))));
    value10 = value15 * 0.0f;
    store<F32>(value2, 12, (value10 + ((value11 * 0.0f) + value9)));
    value14 = value16 * 0.0f;
    store<F32>(value2, 8, (value14 + ((value7 * 0.0f) + value8)));
    store<F32>(value2, 4, (value10 + (value11 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value14 + (value7 + (value8 * 0.0f))));
    value9 = load<F32>((arg1 + 2204u), 0u);
    value8 = load<F32>((arg1 + 2200u), 0u);
    store<U8>(frame, 26, U32(load<U8>((arg1 + 1506u), 0u)));
    store<U16>(frame, 24, U32(load<U16>((arg1 + 1504u), 0u)));
    owners470(value2, (arg1 + 1512u), (frame + 24u), 3.0f, 3.0f, 0.0f, 0.0f, value8, value9, 1u, 0u);
    savecanvas(load<U32>(value2, 228));
    copydest3 = copymemory(((frame + 304u) | 4u), value2, 184u);
    store<U8>(value2, 48, 1u);
    value14 = load<F32>(value2, 20);
    value7 = load<F32>(value2, 4);
    value11 = (value9 * 0.5f) + 0.0f;
    value15 = value11 + 3.0f;
    value10 = load<F32>(value2, 12);
    value16 = value14 + ((value7 * value15) + (value11 * value10));
    value14 = value14 * 0.0f;
    value17 = value14 + (value7 + (value10 * 0.0f));
    value18 = value17 * 0.0f;
    value14 = value14 + ((value7 * 0.0f) + value10);
    value19 = value14 * 0.0f;
    store<F32>(value2, 20, (value16 + (value18 + value19)));
    value20 = load<F32>(value2, 16);
    value7 = load<F32>(value2, 0);
    value10 = load<F32>(value2, 8);
    value15 = value20 + ((value7 * value15) + (value11 * value10));
    value20 = value20 * 0.0f;
    value22 = value20 + (value7 + (value10 * 0.0f));
    value23 = value22 * 0.0f;
    value7 = value20 + ((value7 * 0.0f) + value10);
    value10 = value7 * 0.0f;
    store<F32>(value2, 16, (value15 + (value23 + value10)));
    value16 = value16 * 0.0f;
    value9 = F32(((F64((U32(value8 > value9) ? value9 : value8))) * 0.6));
    store<F32>(value2, 12, (value16 + (value18 + (value14 * value9))));
    value14 = value15 * 0.0f;
    store<F32>(value2, 8, (value14 + (value23 + (value7 * value9))));
    store<F32>(value2, 4, (value16 + ((value17 * value9) + value19)));
    store<F32>(value2, 0, (value14 + ((value22 * value9) + value10)));
    store<U8>(frame, 22, 255u);
    store<U8>(frame, 74, 255u);
    store<U16>(frame, 72, 65535u);
    store<U16>(frame, 20, 65535u);
    setfillcolor(value2, (frame + 20u));
    owners1578(value2);
    value5 = copymemory(value2, copydest3, 178u);
    beginpath(load<U32>(value5, 228));
    restorecanvas(load<U32>(value5, 228));
    value6 = arg1 + 2144u;
    value16 = paths389(value6);
    value17 = load<F32>((arg1 + 2184u), 0u);
    value9 = load<F32>((arg1 + 2188u), 0u);
    store<U64>(frame, 320, load<U64>(value2, 16));
    store<U64>(frame, 312, load<U64>(value2, 8));
    store<U64>(frame, 304, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value18 = load<F32>(value2, 16);
    value14 = value18 * 0.0f;
    value7 = load<F32>(value5, 0);
    value10 = load<F32>(value2, 8);
    store<F32>(value5, 0, (value14 + (value7 + (value10 * 0.0f))));
    store<F32>(value2, 8, (value14 + (value10 + (value7 * 0.0f))));
    value19 = load<F32>(value2, 20);
    value20 = value19 * 0.0f;
    value14 = load<F32>(value5, 4);
    value15 = load<F32>(value2, 12);
    store<F32>(value5, 4, (value20 + (value14 + (value15 * 0.0f))));
    store<F32>(value2, 12, (value20 + (value15 + (value14 * 0.0f))));
    value11 = F32((F64(value11) + ((F64((F32((F64(value9) * -1.4))))) * 0.5)));
    value10 = value10 * value11;
    word0 = value2;
    real1 = value18;
    real2 = value7;
    decimal3 = F64((((value8 + 35.0f) * 0.5f) + 0.0f));
    real4 = value16;
    value9 = value9 * value17;
    value9 = value9 + value9;
    real5 = value9;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value9);
        goto done40;
    }
    word5 = 2147483648u;
done40:;
    value9 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value9) + value10)));
    store<F32>(value2, 20, (value19 + ((value14 * value9) + (value15 * value11))));
    paths401(value6, value5);
    store<U64>(value2, 16, load<U64>(frame, 320));
    store<U64>(value2, 8, load<U64>(frame, 312));
    store<U64>(value5, 0, load<U64>(frame, 304));
    store<U8>(value5, 48, 1u);
    word0 = load<U32>((arg1 + 1960u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done42;
    if (!U32(load<U8>((arg1 + 1952u), 0u))) {
        if (!(load<U32>((arg1 + 2024u), 0u))) goto done42;
    }
    value2 = frame + 304u;
    owners1082(value2, 4655656u, 0u);
    word1 = load<U32>(frame, 304);
    word3 = S32(load<S8>(frame, 315)) < 0;
    store<U32>(frame, 16, (word3 ? word1 : value2));
    word0 = browserint(4615462u, 4609864u, (frame + 16u));
    textview{frame, 304}.release();
done42:;
    store<U64>(value5, 0, load<U64>(frame, 104));
    store<U64>(value5, 16, load<U64>(frame, 120));
    store<U64>(value5, 8, load<U64>(frame, 112));
    store<U8>(value5, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value9 = load<F32>(value2, 0);
    value10 = -value12;
    value8 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value7 + ((value9 * value10) - (value8 * value13))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value12 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value12 * 0.0f) + value11)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value9 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value12 * value10) - (value11 * value13))));
    store<F32>(value2, 4, (value15 + (value12 + (value11 * 0.0f))));
    value2 = load<U32>(arg1, 2948);
    value9 = load<F32>(arg1, 3116);
done35:;
    value13 = value13 + value9;
    value9 = load<F32>((arg1 + 3156u), 0u);
    value11 = load<F32>(arg2, 28);
    real0 = value11;
    switch ((value2 - 1u)) {
        case 0: goto done47;
        case 1: goto done46;
        default: goto done48;
    }
done48:;
    value8 = load<F32>(arg1, 3152);
    real1 = 0.0f;
    goto done45;
done47:;
    value8 = load<F32>(arg1, 3152);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done45;
done46:;
    value8 = load<F32>(arg1, 3152);
    real1 = value21 - value8;
done45:;
    value12 = real1;
    value7 = real1 + load<F32>(arg2, 44);
    real1 = value7;
    value10 = load<F32>(arg1, 3136);
    real3 = value10;
    if (real0 > (real1 + (U32(value8 < value10) ? value8 : real3))) goto done44;
    if ((value11 + load<F32>(arg2, 36)) < value7) goto done44;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value11 = value13 + load<F32>(arg2, 48);
    real1 = value11;
    value7 = load<F32>((arg1 + 3140u), 0u);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value9) ? value9 : real3))) goto done44;
    if ((value8 + load<F32>(arg2, 40)) < value11) goto done44;
    value2 = load<U32>(arg2, 24);
    value15 = load<F32>(value2, 20);
    value17 = value15 * 0.0f;
    value11 = load<F32>(value2, 4);
    value7 = load<F32>(value2, 12);
    value9 = value17 + ((value11 * 0.0f) + value7);
    store<F32>(value2, 12, value9);
    value16 = load<F32>(value2, 16);
    value18 = value16 * 0.0f;
    value10 = load<F32>(value2, 0);
    value14 = load<F32>(value2, 8);
    value8 = value18 + ((value10 * 0.0f) + value14);
    store<F32>(value2, 8, value8);
    value15 = value15 + ((value11 * value12) + (value13 * value7));
    store<F32>(value2, 20, value15);
    value16 = value16 + ((value10 * value12) + (value13 * value14));
    store<F32>(value2, 16, value16);
    value11 = value17 + (value11 + (value7 * 0.0f));
    store<F32>(value2, 4, value11);
    value7 = value18 + (value10 + (value14 * 0.0f));
    store<F32>(value2, 0, value7);
    store<U64>(frame, 120, load<U64>(value2, 16));
    store<U64>(frame, 112, load<U64>(value2, 8));
    store<U64>(frame, 104, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    store<F32>(value2, 20, (value15 + ((value11 * 5.0f) + (value9 * 5.0f))));
    store<F32>(value2, 16, (value16 + ((value7 * 5.0f) + (value8 * 5.0f))));
    value10 = value15 * 0.0f;
    store<F32>(value2, 12, (value10 + ((value11 * 0.0f) + value9)));
    value14 = value16 * 0.0f;
    store<F32>(value2, 8, (value14 + ((value7 * 0.0f) + value8)));
    store<F32>(value2, 4, (value10 + (value11 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value14 + (value7 + (value8 * 0.0f))));
    value9 = load<F32>((arg1 + 2924u), 0u);
    value8 = load<F32>((arg1 + 2920u), 0u);
    store<U8>(frame, 14, U32(load<U8>((arg1 + 2226u), 0u)));
    store<U16>(frame, 12, U32(load<U16>((arg1 + 2224u), 0u)));
    owners470(value2, (arg1 + 2232u), (frame + 12u), 3.0f, 3.0f, 0.0f, 0.0f, value8, value9, 1u, 0u);
    savecanvas(load<U32>(value2, 228));
    copydest4 = copymemory(((frame + 304u) | 4u), value2, 184u);
    store<U8>(value2, 48, 1u);
    value14 = load<F32>(value2, 20);
    value7 = load<F32>(value2, 4);
    value11 = (value9 * 0.5f) + 0.0f;
    value15 = value11 + 3.0f;
    value10 = load<F32>(value2, 12);
    value16 = value14 + ((value7 * value15) + (value11 * value10));
    value14 = value14 * 0.0f;
    value17 = value14 + (value7 + (value10 * 0.0f));
    value18 = value17 * 0.0f;
    value14 = value14 + ((value7 * 0.0f) + value10);
    value19 = value14 * 0.0f;
    store<F32>(value2, 20, (value16 + (value18 + value19)));
    value20 = load<F32>(value2, 16);
    value7 = load<F32>(value2, 0);
    value10 = load<F32>(value2, 8);
    value15 = value20 + ((value7 * value15) + (value11 * value10));
    value20 = value20 * 0.0f;
    value22 = value20 + (value7 + (value10 * 0.0f));
    value23 = value22 * 0.0f;
    value7 = value20 + ((value7 * 0.0f) + value10);
    value10 = value7 * 0.0f;
    store<F32>(value2, 16, (value15 + (value23 + value10)));
    value16 = value16 * 0.0f;
    value9 = F32(((F64((U32(value8 > value9) ? value9 : value8))) * 0.6));
    store<F32>(value2, 12, (value16 + (value18 + (value14 * value9))));
    value14 = value15 * 0.0f;
    store<F32>(value2, 8, (value14 + (value23 + (value7 * value9))));
    store<F32>(value2, 4, (value16 + ((value17 * value9) + value19)));
    store<F32>(value2, 0, (value14 + ((value22 * value9) + value10)));
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 74, 255u);
    store<U16>(frame, 72, 65535u);
    store<U16>(frame, 8, 65535u);
    setfillcolor(value2, (frame + 8u));
    store<U8>(value2, 48, 1u);
    value9 = load<F32>(value2, 20);
    value7 = load<F32>(value2, 4);
    value10 = value7 * 0.0f;
    value14 = load<F32>(value2, 12);
    value15 = value14 * 0.0f;
    store<F32>(value2, 20, (value9 + (value10 + value15)));
    value16 = load<F32>(value2, 16);
    value17 = load<F32>(value2, 0);
    value18 = value17 * 0.0f;
    value19 = load<F32>(value2, 8);
    value20 = value19 * 0.0f;
    store<F32>(value2, 16, (value16 + (value18 + value20)));
    value9 = value9 * 0.0f;
    store<F32>(value2, 12, (value9 + (value10 + (value14 * 0.5f))));
    value10 = value16 * 0.0f;
    store<F32>(value2, 8, (value10 + (value18 + (value19 * 0.5f))));
    store<F32>(value2, 4, (value9 + ((value7 * 0.5f) + value15)));
    store<F32>(value2, 0, (value10 + ((value17 * 0.5f) + value20)));
    recordwriters2037(value2);
    value5 = copymemory(value2, copydest4, 178u);
    beginpath(load<U32>(value5, 228));
    restorecanvas(load<U32>(value5, 228));
    value6 = arg1 + 2864u;
    value16 = paths389(value6);
    value17 = load<F32>((arg1 + 2904u), 0u);
    value9 = load<F32>((arg1 + 2908u), 0u);
    store<U64>(frame, 320, load<U64>(value2, 16));
    store<U64>(frame, 312, load<U64>(value2, 8));
    store<U64>(frame, 304, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value18 = load<F32>(value2, 16);
    value14 = value18 * 0.0f;
    value7 = load<F32>(value5, 0);
    value10 = load<F32>(value2, 8);
    store<F32>(value5, 0, (value14 + (value7 + (value10 * 0.0f))));
    store<F32>(value2, 8, (value14 + (value10 + (value7 * 0.0f))));
    value19 = load<F32>(value2, 20);
    value20 = value19 * 0.0f;
    value14 = load<F32>(value5, 4);
    value15 = load<F32>(value2, 12);
    store<F32>(value5, 4, (value20 + (value14 + (value15 * 0.0f))));
    store<F32>(value2, 12, (value20 + (value15 + (value14 * 0.0f))));
    value11 = F32((F64(value11) + ((F64((F32((F64(value9) * -1.4))))) * 0.5)));
    value10 = value10 * value11;
    word0 = value2;
    real1 = value18;
    real2 = value7;
    decimal3 = F64((((value8 + 35.0f) * 0.5f) + 0.0f));
    real4 = value16;
    value9 = value9 * value17;
    value9 = value9 + value9;
    real5 = value9;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value9);
        goto done49;
    }
    word5 = 2147483648u;
done49:;
    value9 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value9) + value10)));
    store<F32>(value2, 20, (value19 + ((value14 * value9) + (value15 * value11))));
    paths401(value6, value5);
    store<U64>(value2, 16, load<U64>(frame, 320));
    store<U64>(value2, 8, load<U64>(frame, 312));
    store<U64>(value5, 0, load<U64>(frame, 304));
    store<U8>(value5, 48, 1u);
    word0 = load<U32>((arg1 + 2680u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done51;
    if (!U32(load<U8>((arg1 + 2672u), 0u))) {
        if (!(load<U32>((arg1 + 2744u), 0u))) goto done51;
    }
    value2 = frame + 304u;
    owners1576(value2, 4655764u, 0u);
    word1 = load<U32>(frame, 304);
    word3 = S32(load<S8>(frame, 315)) < 0;
    store<U32>(frame, 0, (word3 ? word1 : value2));
    word0 = browserint(4615462u, 4609864u, frame);
    textview{frame, 304}.release();
done51:;
    store<U64>(value5, 0, load<U64>(frame, 104));
    store<U64>(value5, 16, load<U64>(frame, 120));
    store<U64>(value5, 8, load<U64>(frame, 112));
    store<U8>(value5, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value9 = load<F32>(value2, 0);
    value10 = -value12;
    value8 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value7 + ((value9 * value10) - (value8 * value13))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value12 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value12 * 0.0f) + value11)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value9 + (value8 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value12 * value10) - (value11 * value13))));
    store<F32>(value2, 4, (value15 + (value12 + (value11 * 0.0f))));
    value2 = load<U32>(arg1, 2948);
    value9 = load<F32>(arg1, 3156);
done44:;
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    switch ((value2 - 1u)) {
        case 0: goto done56;
        case 1: goto done55;
        default: goto done57;
    }
done57:;
    value8 = load<F32>(arg1, 3192);
    real1 = 0.0f;
    goto done54;
done56:;
    value8 = load<F32>(arg1, 3192);
    real1 = (value21 * 0.5f) - (value8 * 0.5f);
    goto done54;
done55:;
    value8 = load<F32>(arg1, 3192);
    real1 = value21 - value8;
done54:;
    value21 = real1;
    value11 = real1 + load<F32>(arg2, 44);
    real1 = value11;
    value7 = load<F32>(arg1, 3176);
    real3 = value7;
    if (real0 > (real1 + (U32(value7 > value8) ? value8 : real3))) goto done53;
    if ((value12 + load<F32>(arg2, 36)) < value11) goto done53;
    value8 = load<F32>(arg2, 32);
    real0 = value8;
    value9 = value13 + value9;
    value13 = value9 + load<F32>(arg2, 48);
    real1 = value13;
    value12 = load<F32>((arg1 + 3196u), 0u);
    real2 = value12;
    value11 = load<F32>((arg1 + 3180u), 0u);
    real3 = value11;
    if (real0 > (real1 + (U32(value11 > value12) ? real2 : real3))) goto done53;
    if ((value8 + load<F32>(arg2, 40)) < value13) goto done53;
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value7 = load<F32>(value2, 16);
    value8 = load<F32>(value2, 0);
    value13 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value7 + ((value8 * value21) + (value9 * value13))));
    value10 = load<F32>(value2, 20);
    value14 = value10 * 0.0f;
    value12 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value14 + ((value12 * 0.0f) + value11)));
    value7 = value7 * 0.0f;
    store<F32>(value2, 8, (value7 + (value13 + (value8 * 0.0f))));
    store<F32>(value2, 0, (value7 + (value8 + (value13 * 0.0f))));
    store<F32>(value2, 20, (value10 + ((value12 * value21) + (value9 * value11))));
    store<F32>(value2, 4, (value14 + (value12 + (value11 * 0.0f))));
    indirect612((arg1 + 2928u), value2, 0.0f, 0.0f);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value11 = load<F32>(arg1, 16);
    value8 = load<F32>(arg1, 0);
    value7 = -value21;
    value21 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value11 + ((value8 * value7) - (value21 * value9))));
    value10 = load<F32>(arg1, 20);
    value14 = value10 * 0.0f;
    value13 = load<F32>(arg1, 4);
    value12 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value14 + ((value13 * 0.0f) + value12)));
    value11 = value11 * 0.0f;
    store<F32>(arg1, 8, (value11 + (value21 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value11 + (value8 + (value21 * 0.0f))));
    store<F32>(arg1, 20, (value10 + ((value13 * value7) - (value12 * value9))));
    store<F32>(arg1, 4, (value14 + (value13 + (value12 * 0.0f))));
done53:;
    store<U64>(value4, 0, load<U64>(frame, 48));
    store<U64>(value4, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(value4, 8, load<U64>(frame, 56));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 496);
}

// 原函式 3664
void browserhooks3664(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, scratch7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 allocatedblock;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 allocatedblock2;
    U32 value20 = 0, word0, word1, word2, word3;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F32 value39 = 0, value40 = 0, value41 = 0, real1, real0, real2;
    F32 real3;
    F64 value42 = 0;
    F64 time_ms;
    F64 time_ms2;
    U64 value43 = 0, value44 = 0, value45 = 0;
    frame = clientmem::pushframe(400);
    value8 = arg1 + 8u;
    recordwriters2005((frame + 192u), value8, arg2);
    value3 = arg1 + 1240u;
    store<F32>(frame, 68, load<F32>(value3, 0));
    value12 = load<U32>(arg2, 24);
    store<U64>(frame, 56, load<U64>(value12, 16));
    store<U64>(frame, 48, load<U64>(value12, 8));
    store<U64>(frame, 40, load<U64>(value12, 0));
    store<U32>(frame, 36, 4294967295u);
    store<U32>(frame, 32, 0u);
    store<U32>(frame, 24, arg2);
    store<U32>(frame, 16, value8);
    store<U32>(frame, 12, value3);
    store<U32>(frame, 28, (frame + 32u));
    store<U32>(frame, 20, (frame + 68u));
    store<U32>(frame, 8, (frame + 36u));
    recordwriters1031((frame + 8u), value8);
    value4 = load<U32>(frame, 36) + 1u;
    store<U32>(frame, 36, value4);
    value6 = value3 + (value4 * 40u);
    value22 = load<F32>(value6, 44);
    value23 = load<F32>(frame, 32);
    value25 = load<F32>(arg2, 28);
    real0 = value25;
    scratch7 = load<U32>((arg1 + 1236u), 0u);
    switch ((scratch7 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value21 = load<F32>(value6, 40);
    real1 = 0.0f;
    goto done3;
done5:;
    real1 = load<F32>(frame, 68) * 0.5f;
    value21 = load<F32>(value6, 40);
    real1 = real1 - (value21 * 0.5f);
    goto done3;
done4:;
    real1 = load<F32>(frame, 68);
    value21 = load<F32>(value6, 40);
    real1 = real1 - value21;
done3:;
    value24 = real1;
    value26 = real1 + load<F32>(arg2, 44);
    real1 = value26;
    value27 = load<F32>(value6, 24);
    real3 = value27;
    if (real0 > (real1 + (U32(value21 < value27) ? value21 : real3))) goto done2;
    if ((value25 + load<F32>(arg2, 36)) < value26) goto done2;
    value21 = load<F32>(arg2, 32);
    real0 = value21;
    value25 = load<F32>(value6, 28);
    real1 = U32(value22 < value25) ? value22 : value25;
    value25 = load<F32>(arg2, 48) + value23;
    real2 = value25;
    if (real0 > (real1 + real2)) goto done2;
    if ((value21 + load<F32>(arg2, 40)) < value25) goto done2;
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value27 = load<F32>(value4, 16);
    value22 = load<F32>(value4, 0);
    value21 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value27 + ((value22 * value24) + (value23 * value21))));
    value30 = load<F32>(value4, 20);
    value31 = value30 * 0.0f;
    value25 = load<F32>(value4, 4);
    value26 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value31 + ((value25 * 0.0f) + value26)));
    value27 = value27 * 0.0f;
    store<F32>(value4, 8, (value27 + (value21 + (value22 * 0.0f))));
    store<F32>(value4, 0, (value27 + (value22 + (value21 * 0.0f))));
    store<F32>(value4, 20, (value30 + ((value25 * value24) + (value23 * value26))));
    store<F32>(value4, 4, (value31 + (value25 + (value26 * 0.0f))));
    value23 = load<F32>(frame, 32);
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value26 = load<F32>(value4, 16);
    value22 = load<F32>(value4, 0);
    value27 = -value24;
    value24 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value26 + ((value22 * value27) - (value23 * value24))));
    value30 = load<F32>(value4, 20);
    value31 = value30 * 0.0f;
    value21 = load<F32>(value4, 4);
    value25 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value31 + ((value21 * 0.0f) + value25)));
    value26 = value26 * 0.0f;
    store<F32>(value4, 8, (value26 + (value24 + (value22 * 0.0f))));
    store<F32>(value4, 0, (value26 + (value22 + (value24 * 0.0f))));
    store<F32>(value4, 20, (value30 + ((value21 * value27) - (value25 * value23))));
    store<F32>(value4, 4, (value31 + (value21 + (value25 * 0.0f))));
    scratch7 = load<U32>(arg1, 1236);
    value22 = load<F32>(value6, 44);
    value4 = load<U32>(frame, 36);
    value23 = load<F32>(frame, 32);
done2:;
    value6 = value4 + 1u;
    store<U32>(frame, 36, value6);
    value22 = value23 + value22;
    store<F32>(frame, 32, value22);
    value4 = value3 + (value6 * 40u);
    switch ((scratch7 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value24 = load<F32>(value4, 40);
    real0 = 0.0f;
    goto done7;
done9:;
    real0 = load<F32>(frame, 68) * 0.5f;
    value24 = load<F32>(value4, 40);
    real0 = real0 - (value24 * 0.5f);
    goto done7;
done8:;
    real0 = load<F32>(frame, 68);
    value24 = load<F32>(value4, 40);
    real0 = real0 - value24;
done7:;
    value37 = real0;
    store<U32>(frame, 232, load<U32>(arg2, 40));
    store<U64>(frame, 224, load<U64>(arg2, 32));
    store<U64>(frame, 216, load<U64>(arg2, 24));
    store<U64>(frame, 208, load<U64>(arg2, 16));
    store<U64>(frame, 200, load<U64>(arg2, 8));
    store<U64>(frame, 192, load<U64>(arg2, 0));
    value27 = load<F32>(arg2, 44);
    value26 = load<F32>(arg2, 48);
    value9 = load<U32>(arg2, 60);
    store<U64>(frame, 200, load<U64>(value4, 32));
    store<U64>(frame, 192, load<U64>(value4, 24));
    value20 = value3 + (value6 * 40u);
    value23 = load<F32>(value20, 44);
    value21 = load<F32>(value4, 24);
    value25 = load<F32>(value4, 28);
    store<U32>(frame, 112, load<U32>(frame, 232));
    store<U64>(frame, 104, load<U64>(frame, 224));
    store<U64>(frame, 96, load<U64>(frame, 216));
    store<U64>(frame, 88, load<U64>(frame, 208));
    store<U64>(frame, 80, load<U64>(frame, 200));
    store<U32>(frame, 132, value9);
    value26 = value22 + value26;
    store<F32>(frame, 120, value26);
    value27 = value37 + value27;
    store<F32>(frame, 116, value27);
    store<U64>(frame, 72, load<U64>(frame, 192));
    value25 = U32(value23 < value25) ? value23 : value25;
    store<F32>(frame, 128, value25);
    value24 = U32(value21 > value24) ? value24 : value21;
    store<F32>(frame, 124, value24);
    value4 = frame + 32u;
    scratch7 = frame + 36u;
    value30 = load<F32>(frame, 100);
    if (value30 > (value27 + value24)) goto done11;
    value39 = load<F32>(frame, 108);
    value34 = value30 + value39;
    if (value34 < value27) goto done11;
    value31 = load<F32>(frame, 104);
    if (value31 > (value26 + value25)) goto done11;
    value40 = load<F32>(frame, 112);
    value33 = value31 + value40;
    if (value33 < value26) goto done11;
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value29 = load<F32>(value4, 16);
    value24 = load<F32>(value4, 0);
    value21 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value29 + ((value24 * value37) + (value22 * value21))));
    value23 = 0.0f;
    value32 = load<F32>(value4, 20);
    value35 = value32 * 0.0f;
    value25 = load<F32>(value4, 4);
    value28 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value35 + ((value25 * 0.0f) + value28)));
    value29 = value29 * 0.0f;
    store<F32>(value4, 8, (value29 + (value21 + (value24 * 0.0f))));
    store<F32>(value4, 0, (value29 + (value24 + (value21 * 0.0f))));
    store<F32>(value4, 20, (value32 + ((value25 * value37) + (value22 * value28))));
    store<F32>(value4, 4, (value35 + (value25 + (value28 * 0.0f))));
    recordwriters2004((frame + 192u), (arg1 + 64u), (frame + 72u));
    value5 = load<U32>(frame, 96);
    store<U64>(frame, 152, load<U64>(value5, 16));
    store<U64>(frame, 144, load<U64>(value5, 8));
    store<U64>(frame, 136, load<U64>(value5, 0));
    value25 = load<F32>(arg1, 796);
    value4 = load<U32>(arg1, 788);
    switch ((value4 - 1u)) {
        case 0: goto done14;
        case 1: goto done13;
        default: goto done15;
    }
done15:;
    value21 = load<F32>(arg1, 836);
    goto done12;
done14:;
    value21 = load<F32>(arg1, 836);
    value23 = (value25 * 0.5f) - (value21 * 0.5f);
    goto done12;
done13:;
    value21 = load<F32>(arg1, 836);
    value23 = value25 - value21;
done12:;
    value24 = value27 + 0.0f;
    real1 = value24;
    value22 = load<F32>(arg1, 832);
    real2 = value22;
    value28 = load<F32>(arg1, 816);
    real3 = value28;
    if (value30 > (real1 + (U32(value22 < value28) ? real2 : real3))) goto done16;
    if (value24 > value34) goto done16;
    value24 = value23 + value26;
    real1 = value24;
    value28 = load<F32>(arg1, 820);
    real3 = value28;
    if (value31 > (real1 + (U32(value21 < value28) ? value21 : real3))) goto done16;
    if (value24 > value33) goto done16;
    store<U8>(value5, 48, 1u);
    value22 = load<F32>(value5, 16);
    value21 = load<F32>(value5, 0);
    value28 = value21 * 0.0f;
    value24 = load<F32>(value5, 8);
    value29 = value22 + (value28 + (value23 * value24));
    value32 = value22 * 0.0f;
    value22 = value32 + (value21 + (value24 * 0.0f));
    value24 = value32 + (value28 + value24);
    store<F32>(value5, 16, (value29 + ((value22 * -0.0f) - (value24 * value23))));
    value29 = value29 * 0.0f;
    store<F32>(value5, 8, (value29 + ((value22 * 0.0f) + value24)));
    value28 = load<F32>(value5, 20);
    value32 = load<F32>(value5, 4);
    value35 = value32 * 0.0f;
    value21 = load<F32>(value5, 12);
    value36 = value28 + (value35 + (value23 * value21));
    value38 = value36 * 0.0f;
    value41 = value28 * 0.0f;
    value28 = value41 + (value32 + (value21 * 0.0f));
    value21 = value41 + (value35 + value21);
    store<F32>(value5, 4, (value38 + (value28 + (value21 * 0.0f))));
    store<F32>(value5, 0, (value29 + (value22 + (value24 * 0.0f))));
    store<F32>(value5, 20, (value36 + ((value28 * -0.0f) - (value21 * value23))));
    store<F32>(value5, 12, (value38 + ((value28 * 0.0f) + value21)));
    value4 = load<U32>(arg1, 788);
    value22 = load<F32>(arg1, 832);
done16:;
    value24 = value22 + 0.0f;
    switch ((value4 - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done20;
    }
done20:;
    value23 = load<F32>(arg1, 876);
    real0 = 0.0f;
    goto done17;
done19:;
    value23 = load<F32>(arg1, 876);
    real0 = (value25 * 0.5f) - (value23 * 0.5f);
    goto done17;
done18:;
    value23 = load<F32>(arg1, 876);
    real0 = value25 - value23;
done17:;
    value21 = real0;
    value6 = load<U32>(frame, 96);
    store<U32>(frame, 216, value6);
    value43 = load<U64>(frame, 88);
    store<U64>(frame, 208, value43);
    store<U64>(frame, 200, load<U64>(frame, 80));
    store<U64>(frame, 192, load<U64>(frame, 72));
    value44 = load<U64>(arg1, 864);
    store<U64>(frame, 200, value44);
    value45 = load<U64>(arg1, 856);
    store<U64>(frame, 192, value45);
    value28 = load<F32>(arg1, 860);
    value29 = load<F32>(arg1, 856);
    value22 = load<F32>(arg1, 872);
    store<U32>(frame, 184, value6);
    store<U64>(frame, 176, value43);
    store<U64>(frame, 168, value44);
    store<U64>(frame, 160, value45);
    value32 = value24 + value27;
    if (value30 > (value32 + (U32(value22 < value29) ? value22 : value29))) goto done21;
    if (value32 > value34) goto done21;
    value29 = value21 + value26;
    real1 = value29;
    if (value31 > (real1 + (U32(value23 < value28) ? value23 : value28))) goto done21;
    if (value29 > value33) goto done21;
    store<U8>(value5, 48, 1u);
    value36 = load<F32>(value5, 16);
    value23 = load<F32>(value5, 0);
    value22 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value36 + ((value23 * value24) + (value21 * value22))));
    value38 = load<F32>(value5, 20);
    value41 = value38 * 0.0f;
    value28 = load<F32>(value5, 4);
    value35 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value41 + ((value28 * 0.0f) + value35)));
    value36 = value36 * 0.0f;
    store<F32>(value5, 8, (value36 + (value22 + (value23 * 0.0f))));
    store<F32>(value5, 0, (value36 + (value23 + (value22 * 0.0f))));
    store<F32>(value5, 20, (value38 + ((value28 * value24) + (value21 * value35))));
    store<F32>(value5, 4, (value41 + (value28 + (value35 * 0.0f))));
    value4 = load<U32>(arg1, 68);
    store<U32>(frame, 216, load<U32>(frame, 184));
    store<U64>(frame, 208, load<U64>(frame, 176));
    store<U64>(frame, 200, 4776067405962117120ull);
    store<U32>(frame, 252, value9);
    store<F32>(frame, 240, value29);
    store<F32>(frame, 236, value32);
    store<F32>(frame, 232, value40);
    store<F32>(frame, 228, value39);
    store<F32>(frame, 224, value31);
    store<F32>(frame, 220, value30);
    store<U64>(frame, 244, 4776067405962117120ull);
    store<U64>(frame, 192, 4776067405962117120ull);
    browserhooks2053(value4, (frame + 192u));
    store<U8>(value5, 48, 1u);
    value32 = load<F32>(value5, 20);
    value23 = load<F32>(value5, 4);
    value29 = -value24;
    value22 = load<F32>(value5, 12);
    store<F32>(value5, 20, (value32 + ((value23 * value29) - (value22 * value21))));
    value35 = load<F32>(value5, 16);
    value28 = load<F32>(value5, 0);
    real2 = value28 * value29;
    value29 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value35 + (real2 - (value29 * value21))));
    value21 = value32 * 0.0f;
    store<F32>(value5, 12, (value21 + (value22 + (value23 * 0.0f))));
    value32 = value35 * 0.0f;
    store<F32>(value5, 8, (value32 + (value29 + (value28 * 0.0f))));
    store<F32>(value5, 4, (value21 + (value23 + (value22 * 0.0f))));
    store<F32>(value5, 0, (value32 + (value28 + (value29 * 0.0f))));
    value4 = load<U32>(arg1, 788);
    value22 = load<F32>(arg1, 872);
done21:;
    value23 = value24 + value22;
    switch ((value4 - 1u)) {
        case 0: goto done24;
        case 1: goto done23;
        default: goto done25;
    }
done25:;
    value21 = load<F32>(arg1, 916);
    real0 = 0.0f;
    goto done22;
done24:;
    value21 = load<F32>(arg1, 916);
    real0 = (value25 * 0.5f) - (value21 * 0.5f);
    goto done22;
done23:;
    value21 = load<F32>(arg1, 916);
    real0 = value25 - value21;
done22:;
    value22 = real0;
    value28 = value23 + value27;
    real1 = value28;
    value24 = load<F32>(arg1, 912);
    real2 = value24;
    value29 = load<F32>(arg1, 896);
    real3 = value29;
    if (value30 > (real1 + (U32(value24 < value29) ? real2 : real3))) goto done26;
    if (value28 > value34) goto done26;
    value28 = value22 + value26;
    real1 = value28;
    value29 = load<F32>(arg1, 900);
    real3 = value29;
    if (value31 > (real1 + (U32(value21 < value29) ? value21 : real3))) goto done26;
    if (value28 > value33) goto done26;
    store<U8>(value5, 48, 1u);
    value28 = load<F32>(value5, 16);
    value24 = load<F32>(value5, 0);
    value21 = load<F32>(value5, 8);
    value29 = value28 + ((value24 * value23) + (value22 * value21));
    value32 = value28 * 0.0f;
    value28 = value32 + (value24 + (value21 * 0.0f));
    value35 = -value23;
    value24 = value32 + ((value24 * 0.0f) + value21);
    store<F32>(value5, 16, (value29 + ((value28 * value35) - (value24 * value22))));
    value39 = value29 * 0.0f;
    store<F32>(value5, 8, (value39 + ((value28 * 0.0f) + value24)));
    value32 = load<F32>(value5, 20);
    value21 = load<F32>(value5, 4);
    value29 = load<F32>(value5, 12);
    value40 = value32 + ((value21 * value23) + (value22 * value29));
    value36 = value40 * 0.0f;
    value38 = value32 * 0.0f;
    value32 = value38 + (value21 + (value29 * 0.0f));
    value21 = value38 + ((value21 * 0.0f) + value29);
    store<F32>(value5, 4, (value36 + (value32 + (value21 * 0.0f))));
    store<F32>(value5, 0, (value39 + (value28 + (value24 * 0.0f))));
    store<F32>(value5, 20, (value40 + ((value32 * value35) - (value21 * value22))));
    store<F32>(value5, 12, (value36 + ((value32 * 0.0f) + value21)));
    value4 = load<U32>(arg1, 788);
    value24 = load<F32>(arg1, 912);
done26:;
    value28 = value23 + value24;
    switch ((value4 - 1u)) {
        case 0: goto done29;
        case 1: goto done28;
        default: goto done30;
    }
done30:;
    value24 = load<F32>(arg1, 956);
    real0 = 0.0f;
    goto done27;
done29:;
    value24 = load<F32>(arg1, 956);
    real0 = (value25 * 0.5f) - (value24 * 0.5f);
    goto done27;
done28:;
    value24 = load<F32>(arg1, 956);
    real0 = value25 - value24;
done27:;
    value25 = real0;
    value4 = frame + 32u;
    scratch7 = frame + 36u;
    value23 = value28 + value27;
    real1 = value23;
    value22 = load<F32>(arg1, 952);
    real2 = value22;
    value21 = load<F32>(arg1, 936);
    real3 = value21;
    if (value30 > (real1 + (U32(value21 > value22) ? real2 : real3))) goto done31;
    if (value23 > value34) goto done31;
    value23 = value25 + value26;
    real1 = value23;
    value22 = load<F32>(arg1, 940);
    real3 = value22;
    if (value31 > (real1 + (U32(value22 > value24) ? value24 : real3))) goto done31;
    if (value23 > value33) goto done31;
    store<U8>(value5, 48, 1u);
    value26 = load<F32>(value5, 16);
    value24 = load<F32>(value5, 0);
    value23 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value26 + ((value24 * value28) + (value25 * value23))));
    value27 = load<F32>(value5, 20);
    value30 = value27 * 0.0f;
    value22 = load<F32>(value5, 4);
    value21 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value30 + ((value22 * 0.0f) + value21)));
    value26 = value26 * 0.0f;
    store<F32>(value5, 8, (value26 + (value23 + (value24 * 0.0f))));
    store<F32>(value5, 0, (value26 + (value24 + (value23 * 0.0f))));
    store<F32>(value5, 20, (value27 + ((value22 * value28) + (value25 * value21))));
    store<F32>(value5, 4, (value30 + (value22 + (value21 * 0.0f))));
    value26 = load<F32>(arg1, 780);
    value22 = load<F32>(arg1, 776);
    if (!load<U8>(5325432u, 0)) {
        store<U32>(5324600u, 0, 443412u);
        store<U8>(5324592u, 0, 1u);
        owners424(5324604u);
        store<U64>(5325224u, 0, 18446744069414584320ull);
        store<U64>(5325168u, 0, 0ull);
        store<U64>(5325112u, 0, 0ull);
        store<U64>(5325056u, 0, 0ull);
        store<U32>(5325048u, 0, 4294967295u);
        store<U16>(5325043u, 0, 257u);
        store<U32>(5325039u, 0, 0u);
        store<U32>(5325036u, 0, 0u);
        store<U8>(5325288u, 0, 0u);
        store<U8>(5325284u, 0, 0u);
        store<U8>(5325276u, 0, 0u);
        store<U8>(5325272u, 0, 0u);
        store<U8>(5325234u, 0, 0u);
        store<U16>(5325232u, 0, 0u);
        store<U32>(5325176u, 0, 0u);
        store<U32>(5325120u, 0, 0u);
        store<U32>(5325064u, 0, 0u);
        store<U8>(5325045u, 0, 0u);
        store<U64>(5325261u, 0, 0ull);
        store<U64>(5325256u, 0, 0ull);
        store<U64>(5325248u, 0, 0ull);
        store<U64>(5325240u, 0, 0ull);
        store<U32>(5325312u, 0, 1098907648u);
        store<U32>(5325348u, 0, 16777215u);
        store<U32>(5325360u, 0, 1098907648u);
        store<U32>(5325299u, 0, 0u);
        store<U32>(5325302u, 0, 0u);
        store<U8>(5325347u, 0, 0u);
        store<U8>(5325332u, 0, 0u);
        store<U8>(5325324u, 0, 0u);
        store<U8>(5325320u, 0, 0u);
        store<U8>(5325316u, 0, 0u);
        store<U16>(5325352u, 0, 0u);
        store<U8>(5325384u, 0, 0u);
        store<U8>(5325380u, 0, 0u);
        store<U8>(5325372u, 0, 0u);
        store<U8>(5325368u, 0, 0u);
        store<U8>(5325364u, 0, 0u);
        store<U8>(5325336u, 0, 0u);
        store<U64>(5325412u, 0, 0ull);
        store<U32>(5325420u, 0, 1143087650u);
        store<U16>(5325424u, 0, 17476u);
        store<U64>(5325404u, 0, 4719772409484279808ull);
        store<U32>(5324600u, 0, 4429512u);
        store<U32>(5325236u, 0, 13u);
        store<U32>(5325398u, 0, 0u);
        store<U32>(5325395u, 0, 0u);
        store<U32>(5325356u, 0, 0u);
        store<U32>(5325308u, 0, 0u);
        store<U8>(5325432u, 0, 1u);
    }
    arg2 = strings463(5324600u);
    word0 = load<U32>(arg2, 4);
    value3 = load<U8>(arg2, 11);
    word1 = value3;
    value3 = S32(S8(value3)) < 0;
    value6 = value3 ? word0 : word1;
    word0 = value6;
    if (word0 <= 2u) {
        store<U32>(frame, 392, 0u);
        store<U64>(frame, 384, 0ull);
        goto done34;
    }
    if (value6 >= 14u) {
        store<U32>(frame, 392, 0u);
        store<U64>(frame, 384, 0ull);
        goto done34;
    }
    word0 = load<U32>(arg2, 0);
    value4 = value3 ? word0 : arg2;
    value3 = value4 + value6;
    arg2 = value4;
    do {
        value8 = load<U8>(arg2, 0);
        word0 = value8;
        if (!((U32(load<U8>(((word0 >> 3) + 5634097u), 0u)) >> ((value8 & 7u) & 31)) & 1u)) goto branch45;
        ++arg2;
        word0 = arg2;
    } while (word0 != value3);
    goto done43;
branch45:;
    if (arg2 != value3) goto done42;
done43:;
    value8 = value6 - 2u;
    arg2 = 0u;
    do {
        value3 = arg2 + 1u;
        scratch7 = load<U8>((arg2 + value4), 0u);
        word0 = load<U8>(((U32(S32((scratch7 << 24)) >> (24 & 31)) >> 3) + 5634129u), 0u);
        if ((word0 >> ((scratch7 & 7u) & 31)) & 1u) {
            scratch7 = load<U8>((value3 + value4), 0u);
            word0 = load<U8>(((U32(S32((scratch7 << 24)) >> (24 & 31)) >> 3) + 5634129u), 0u);
            if (((word0 >> ((scratch7 & 7u) & 31)) & 1u)) goto done41;
        }
        scratch7 = U32(arg2 == value8);
        arg2 = value3;
    } while (!scratch7);
    if (value6 >= 4294967280u) goto done40;
    if (value6 >= 11u) {
        arg2 = (value6 + 16u) & 4294967280u;
        value3 = newblock(arg2);
        store<U32>(frame, 168, (arg2 | 2147483648u));
        store<U32>(frame, 160, value3);
        store<U32>(frame, 164, value6);
        goto done48;
    }
    store<U8>(frame, 171, value6);
    value3 = frame + 160u;
done48:;
    arg2 = 0u;
    store<U8>((copymemory(value3, value4, value6) + value6), 0u, 0u);
    scratch7 = load<U32>(frame, 160);
    value9 = load<U32>(frame, 164);
    value8 = load<U8>(frame, 171);
    value10 = S32((value8 << 24)) >> (24 & 31);
    value4 = S32(value10) < 0;
    value3 = value4 ? value9 : value8;
    if (value3) {
        value4 = value4 ? scratch7 : (frame + 160u);
        if (value3 != 1u) {
            value6 = value3 & 1u;
            value8 = value3 & 4294967294u;
            do {
                value3 = arg2 + value4;
                word0 = value3;
                value3 = load<U8>(value3, 0);
                store<U8>(word0, 0, U32(U32(((value3 - 65u) & 255u) < 26u) ? (value3 + 32u) : value3));
                value3 = value4 + (arg2 | 1u);
                word0 = value3;
                value3 = load<U8>(value3, 0);
                store<U8>(word0, 0, U32(U32(((value3 - 65u) & 255u) < 26u) ? (value3 + 32u) : value3));
                arg2 = arg2 + 2u;
                word0 = arg2;
            } while (word0 != value8);
            if (!value6) goto done51;
        }
        arg2 = arg2 + value4;
        word0 = arg2;
        arg2 = load<U8>(arg2, 0);
        store<U8>(word0, 0, U32(U32(((arg2 - 65u) & 255u) < 26u) ? (arg2 + 32u) : arg2));
    done51:;
        value9 = load<U32>(frame, 164);
        value8 = load<U8>(frame, 171);
        value10 = value8;
        word0 = value10;
        scratch7 = load<U32>(frame, 160);
    }
    arg2 = S32(S8(value10)) < 0;
    value3 = arg2 ? scratch7 : (frame + 160u);
    value11 = arg2 ? value9 : value8;
    value6 = value3 + value11;
    arg2 = value3;
    if (!value11) goto done55;
    do {
        value4 = load<U8>(arg2, 0);
        word0 = value4;
        if (!((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((value4 & 7u) & 31)) & 1u)) goto done55;
        ++arg2;
        word0 = arg2;
    } while (word0 != value6);
    value3 = value6;
    goto done54;
done55:;
    if (arg2 == value6) {
        value3 = arg2;
        goto done54;
    }
    value4 = arg2 + 1u;
    word1 = value4;
    if (value6 == word1) {
        value3 = arg2;
        goto done54;
    }
    value3 = value3 + value11;
    scratch7 = value3 - 2u;
    if (!((value3 + (arg2 ^ 4294967295u)) & 1u)) {
        value3 = arg2;
        goto done59;
    }
    value3 = arg2;
    value8 = load<U8>(value4, 0);
    word0 = value8;
    if ((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((value8 & 7u) & 31)) & 1u) {
        store<U8>(arg2, 0, value8);
        value3 = value4;
    }
    value4 = arg2 + 2u;
done59:;
    if (arg2 != scratch7) {
        do {
            arg2 = load<U8>(value4, 0);
            word0 = arg2;
            if ((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((arg2 & 7u) & 31)) & 1u) {
                store<U8>(value3, 0, arg2);
                ++value3;
            }
            arg2 = load<U8>(value4, 1);
            word0 = arg2;
            if ((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((arg2 & 7u) & 31)) & 1u) {
                store<U8>(value3, 0, arg2);
                ++value3;
            }
            value4 = value4 + 2u;
            word0 = value4;
        } while (word0 != value6);
    }
    value9 = load<U32>(frame, 164);
    scratch7 = load<U32>(frame, 160);
    value8 = load<U8>(frame, 171);
    value10 = value8;
    word0 = value10;
done54:;
    arg2 = S32(S8(value10)) < 0;
    value4 = arg2 ? value9 : value8;
    word0 = value4;
    value6 = arg2 ? scratch7 : (frame + 160u);
    arg2 = value3 - value6;
    word1 = arg2;
    if (word0 < word1) goto done40;
    value3 = (value4 + value6) - value3;
    word0 = value3;
    if (word0 == 4294967295u) {
        if (S32(S8(value10)) < 0) {
            store<U32>(frame, 164, arg2);
            goto done68;
        }
        store<U8>(frame, 171, arg2);
        scratch7 = frame + 160u;
    done68:;
        store<U8>((arg2 + scratch7), 0u, 0u);
        goto done66;
    }
    erasetextrange((frame + 160u), arg2, value3);
done66:;
    word0 = load<U32>(frame, 164);
    arg2 = load<U8>(frame, 171);
    word1 = arg2;
    value16 = S32((arg2 << 24)) >> (24 & 31);
    arg2 = S32(value16) < 0;
    value15 = arg2 ? word0 : word1;
    value17 = load<U32>(frame, 160);
    value9 = arg2 ? value17 : (frame + 160u);
    if (!load<U8>(5989540u, 0)) {
        scratch7 = clientmem::pushframe(176);
        store<U32>(scratch7, 88, 4598368u);
        store<U32>(scratch7, 24, 4598348u);
        store<U32>(scratch7, 32, 4598308u);
        store<U32>(scratch7, 28, 0u);
        value18 = scratch7 + 88u;
        arg2 = scratch7 + 36u;
        buffers735(value18, arg2);
        store<U32>(scratch7, 88, 4598328u);
        store<U32>(scratch7, 24, 4598288u);
        store<U64>(scratch7, 160, 18446744069414584320ull);
        store<U32>(scratch7, 32, 4598308u);
        value11 = recordwriters734(arg2);
        store<U32>(value11, 0, 4597800u);
        store<U64>(scratch7, 76, 0ull);
        store<U64>(scratch7, 68, 0ull);
        store<U32>(scratch7, 84, 24u);
        value13 = 1u;
        value10 = indirect412((scratch7 + 32u), 427157u, 1u);
        strings788(368494u, (scratch7 + 8u), (scratch7 + 172u));
        arg2 = load<U32>(scratch7, 8);
        if (arg2) {
            value3 = load<U32>(scratch7, 172) - arg2;
            word0 = value3;
            if (!word0) goto done74;
            do {
                if (S32(value3) <= 0) goto done77;
                value8 = arg2 + value3;
                value4 = value3;
                value6 = arg2;
                do {
                    value4 = recordreaders492(value6, 10u, value4);
                    word0 = value4;
                    if (!word0) goto done77;
                    if (!(U32(load<U8>(value4, 0)) != 10u)) goto branch79;
                    value6 = value4 + 1u;
                    value4 = value8 - value6;
                    word0 = value4;
                } while (S32(word0) > 0);
                goto done77;
            branch79:;
                if (value4 == value8) goto done77;
                value14 = value4 - arg2;
                word0 = value14;
                if (!(word0 != 4294967295u)) {
                done77:;
                    do {
                        value4 = U32(load<U8>(arg2, 0)) - 9u;
                        word0 = value4;
                        if (word0 > 23u) goto done81;
                        if (!((1u << (value4 & 31)) & 8388635u)) goto done81;
                        ++arg2;
                        --value3;
                    } while (value3);
                    goto done74;
                done81:;
                    do {
                        value4 = value3 - 1u;
                        value6 = U32(load<U8>((arg2 + value4), 0u)) - 9u;
                        word0 = value6;
                        if (word0 > 23u) goto done83;
                        if (!((1u << (value6 & 31)) & 8388635u)) goto done83;
                        value3 = value4;
                    } while (value3);
                    goto done74;
                done83:;
                    if (!value13) {
                        word0 = indirect412(value10, 303366u, 1u);
                    }
                    word0 = indirect412(value10, 427157u, 1u);
                    word0 = indirect412(word0, arg2, value3);
                    word0 = indirect412(word0, 427155u, 1u);
                    goto done74;
                }
                value4 = arg2;
                value6 = U32(value3 < value14) ? value3 : value14;
                word0 = value6;
                if (!word0) goto done85;
                do {
                    value8 = U32(load<U8>(value4, 0)) - 9u;
                    word0 = value8;
                    if (word0 > 23u) goto done87;
                    if (!((1u << (value8 & 31)) & 8388635u)) goto done87;
                    ++value4;
                    --value6;
                } while (value6);
                goto done85;
            done87:;
                do {
                    value8 = value6 - 1u;
                    value19 = U32(load<U8>((value4 + value8), 0u)) - 9u;
                    word0 = value19;
                    if (word0 > 23u) goto done89;
                    if (!((1u << (value19 & 31)) & 8388635u)) goto done89;
                    value6 = value8;
                } while (value6);
                goto done85;
            done89:;
                if (!value13) {
                    word0 = indirect412(value10, 303366u, 1u);
                }
                word0 = indirect412(value10, 427157u, 1u);
                word0 = indirect412(word0, value4, value6);
                word0 = indirect412(word0, 427155u, 1u);
                value13 = 0u;
            done85:;
                value4 = value14 + 1u;
                arg2 = arg2 + value4;
                value3 = value3 - value4;
            } while (value3);
        done74:;
            arg2 = indirect412(value10, 427155u, 1u);
            value3 = scratch7 + 8u;
            textfromstreambuffer(value3, value11);
            word0 = recordwriters1190(5989500u);
            word1 = load<U32>(5989500u, 0);
            store<U32>(5989504u, 0, recordreaders638(word1, 6579936u));
            word0 = load<U32>(5989500u, 0);
            value4 = recordreaders638(word0, 6579732u);
            store<U64>(5989516u, 0, 0ull);
            store<U32>(5989508u, 0, value4);
            store<U64>(5989524u, 0, 0ull);
            store<U64>(5989532u, 0, 0ull);
            store<U32>(5989512u, 0, 517u);
            word1 = load<U32>(scratch7, 8);
            word2 = value3;
            value3 = load<S8>(scratch7, 19);
            value4 = S32(value3) < 0;
            value6 = value4 ? word1 : word2;
            word1 = value6;
            word3 = load<U32>(scratch7, 12);
            value3 = value6 + (value4 ? word3 : (value3 & 255u));
            word2 = value3;
            if (indirect1440(5989500u, word1, word2) != value3) goto done72;
            textview{scratch7, 8}.release();
            store<U32>(scratch7, 88, 4598328u);
            store<U32>(scratch7, 24, 4598288u);
            store<U32>(arg2, 0, 4598308u);
            store<U32>(value11, 0, 4597800u);
            textview{scratch7, 68}.release();
            word0 = indirect669(value11);
            actions685(value18);
            clientmem::popframe(scratch7, 176);
            goto done71;
        }
        store<U32>(scratch7, 0, 368494u);
        browserhooks436(377788u, scratch7);
        __builtin_trap();
    done72:;
        browserhooks413();
        __builtin_trap();
    done71:;
        store<U8>(5989540u, 0, 1u);
    }
    store<U8>(frame, 224, 0u);
    store<U8>(frame, 236, 0u);
    store<U32>(frame, 200, 0u);
    store<U8>(frame, 212, 0u);
    value3 = value9 + value15;
    store<U32>(frame, 208, value3);
    store<U64>(frame, 216, 0ull);
    store<U64>(frame, 228, 0ull);
    store<U32>(frame, 244, 0u);
    store<U8>(frame, 240, 0u);
    store<U64>(frame, 192, 0ull);
    store<U32>(frame, 204, value3);
    value4 = frame + 204u;
    assignrecordarray((frame + 192u), (load<U32>(5989516u, 0) + 1u), value4);
    store<U8>(frame, 224, 0u);
    store<U32>(frame, 220, value9);
    store<U8>(frame, 236, U32(load<U8>(frame, 212)));
    store<U32>(frame, 216, value9);
    store<U32>(frame, 244, value9);
    store<U8>(frame, 240, 1u);
    store<U64>(frame, 228, load<U64>(frame, 204));
    if ((load<U32>(5989512u, 0) & 1008u) == 512u) {
        if (!(browserhooks1441(5989500u, value9, value3, (frame + 192u), 0u, 1u))) goto done39;
        goto done93;
    }
    if (!load<U32>(5989516u, 0)) {
        if ((browserhooks2003(value9, value3, (frame + 192u), 0u, 1u))) goto done93;
        goto done39;
    }
    if (!(browserhooks2002(value9, value3, (frame + 192u), 0u, 1u))) goto done39;
done93:;
    goto done38;
done42:;
    store<U32>(frame, 392, 0u);
    store<U64>(frame, 384, 0ull);
    goto done34;
done41:;
    store<U32>(frame, 392, 0u);
    store<U64>(frame, 384, 0ull);
    goto done34;
done40:;
    abortapp();
    __builtin_trap();
done39:;
    if (value15 >= 2u) {
        arg2 = U32(U32(U32(S32(value16) < 0) ? value17 : (frame + 160u)) + 1u);
        do {
            word1 = load<U32>(frame, 196);
            word1 = word1 - load<U32>(frame, 192);
            assignrecordarray((frame + 192u), sdiv<S32>(word1, 12u), value4);
            if ((load<U32>(5989512u, 0) & 1008u) == 512u) {
                if (!(browserhooks1441(5989500u, arg2, value3, (frame + 192u), 128u, 0u))) goto done98;
                goto done38;
            }
            if (!load<U32>(5989516u, 0)) {
                if ((browserhooks2003(arg2, value3, (frame + 192u), 128u, 0u))) goto done38;
                goto done98;
            }
            if (!(browserhooks2002(arg2, value3, (frame + 192u), 128u, 0u))) goto done98;
            goto done38;
        done98:;
            word1 = load<U32>(frame, 196);
            word1 = word1 - load<U32>(frame, 192);
            assignrecordarray((frame + 192u), sdiv<S32>(word1, 12u), value4);
            ++arg2;
            word0 = arg2;
        } while (word0 != value3);
    }
    arg2 = load<U32>(frame, 192);
    word0 = 0u;
    goto done37;
done38:;
    arg2 = load<U32>(frame, 192);
    word3 = arg2 == load<U32>(frame, 196);
    store<U32>(frame, 220, (load<U32>((word3 ? value4 : arg2), 0u)));
    word0 = 1u;
done37:;
    value3 = word0;
    if (arg2) {
        freeblock(arg2);
    }
    arg2 = frame + 384u;
    if (value3) goto done102;
    value4 = load<U32>(frame, 164);
    word0 = value4;
    value3 = load<U8>(frame, 171);
    word1 = value3;
    value8 = S32((value3 << 24)) >> (24 & 31);
    word2 = value8;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 6u) {
        if (!(comparetextbytes((frame + 160u), 380416u, 6u))) goto done102;
        value3 = load<U8>(frame, 171);
        value8 = value3;
        word0 = value8;
        value4 = load<U32>(frame, 164);
    }
    word0 = U32(U32(S32(S8(value8)) < 0) ? value4 : value3) == 7u;
    if (!(!word0)) {
        if (!(comparetextbytes((frame + 160u), 379880u, 7u))) goto done102;
        value3 = load<U8>(frame, 171);
        value8 = value3;
        word0 = value8;
        value4 = load<U32>(frame, 164);
    }
    word0 = U32(U32(S32(S8(value8)) < 0) ? value4 : value3) == 6u;
    if (!(!word0)) {
        if (!(comparetextbytes((frame + 160u), 396604u, 6u))) goto done102;
        value3 = load<U8>(frame, 171);
        value8 = value3;
        word0 = value8;
        word0 = load<U32>(frame, 164);
        goto done105;
    }
    word0 = value4;
done105:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? word0 : value3) < 3u;
    if (word0) goto done102;
    store<U32>(frame, 392, load<U32>(frame, 168));
    store<U64>(frame, 384, load<U64>(frame, 160));
    arg2 = frame + 160u;
done102:;
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 8, 0u);
    textview{frame, 160}.release();
    word0 = load<U32>(frame, 388);
    arg2 = load<U8>(frame, 395);
    value3 = S32((arg2 << 24)) >> (24 & 31);
    arg2 = U32(U32(S32(value3) < 0) ? word0 : arg2);
    if (S32(value3) < 0) {
        freeblock(load<U32>(frame, 384));
        if (arg2) goto done107;
        goto done34;
    }
    if (!arg2) goto done34;
done107:;
    value4 = 219u;
    scratch7 = 159u;
    value8 = 90u;
    word0 = load<U32>(arg1, 544);
    if (word0 != load<U32>(5438104u, 0)) goto done33;
    if (!load<U8>(arg1, 536)) {
        if (!load<U32>(arg1, 608)) goto done33;
    }
    if (load<U8>(6263088u, 0)) {
        time_ms = clockms();
        if ((time_ms - load<F64>(6263080u, 0)) < 2000.0) goto done33;
    }
    store<F64>(6263080u, 0, clockms());
    if (!load<U8>(6263088u, 0)) {
        store<U8>(6263088u, 0, 1u);
    }
    arg2 = U32(load<U8>(clientmem::worldactive, 0));
    if (!load<U8>(5325432u, 0)) {
        store<U32>(5324600u, 0, 443412u);
        store<U8>(5324592u, 0, 1u);
        owners424(5324604u);
        store<U64>(5325224u, 0, 18446744069414584320ull);
        store<U64>(5325168u, 0, 0ull);
        store<U64>(5325112u, 0, 0ull);
        store<U64>(5325056u, 0, 0ull);
        store<U32>(5325048u, 0, 4294967295u);
        store<U16>(5325043u, 0, 257u);
        store<U32>(5325039u, 0, 0u);
        store<U32>(5325036u, 0, 0u);
        store<U8>(5325288u, 0, 0u);
        store<U8>(5325284u, 0, 0u);
        store<U8>(5325276u, 0, 0u);
        store<U8>(5325272u, 0, 0u);
        store<U8>(5325234u, 0, 0u);
        store<U16>(5325232u, 0, 0u);
        store<U32>(5325176u, 0, 0u);
        store<U32>(5325120u, 0, 0u);
        store<U32>(5325064u, 0, 0u);
        store<U8>(5325045u, 0, 0u);
        store<U64>(5325261u, 0, 0ull);
        store<U64>(5325256u, 0, 0ull);
        store<U64>(5325248u, 0, 0ull);
        store<U64>(5325240u, 0, 0ull);
        store<U32>(5325312u, 0, 1098907648u);
        store<U32>(5325348u, 0, 16777215u);
        store<U32>(5325360u, 0, 1098907648u);
        store<U32>(5325299u, 0, 0u);
        store<U32>(5325302u, 0, 0u);
        store<U8>(5325347u, 0, 0u);
        store<U8>(5325332u, 0, 0u);
        store<U8>(5325324u, 0, 0u);
        store<U8>(5325320u, 0, 0u);
        store<U8>(5325316u, 0, 0u);
        store<U16>(5325352u, 0, 0u);
        store<U8>(5325384u, 0, 0u);
        store<U8>(5325380u, 0, 0u);
        store<U8>(5325372u, 0, 0u);
        store<U8>(5325368u, 0, 0u);
        store<U8>(5325364u, 0, 0u);
        store<U8>(5325336u, 0, 0u);
        store<U64>(5325412u, 0, 0ull);
        store<U32>(5325420u, 0, 1143087650u);
        store<U16>(5325424u, 0, 17476u);
        store<U64>(5325404u, 0, 4719772409484279808ull);
        store<U32>(5324600u, 0, 4429512u);
        store<U32>(5325236u, 0, 13u);
        store<U32>(5325398u, 0, 0u);
        store<U32>(5325395u, 0, 0u);
        store<U32>(5325356u, 0, 0u);
        store<U32>(5325308u, 0, 0u);
        store<U8>(5325432u, 0, 1u);
    }
    value3 = arg2 ? 5440344u : 8u;
    arg2 = strings463(5324600u);
    word0 = arg2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U32>(frame, 200, load<U32>(arg2, 8));
        store<U64>(frame, 192, load<U64>(arg2, 0));
        goto done113;
    }
    word1 = load<U32>(arg2, 0);
    initterminatedtext((frame + 192u), word1, load<U32>(arg2, 4));
done113:;
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(allocatedblock, 24, arg2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(arg2, 0, 2u);
    store<U32>(allocatedblock, 16, 1u);
    value16 = allocatedblock + 12u;
    arg2 = frame + 192u;
    word1 = load<U32>(arg2, 0);
    value6 = load<U8>(arg2, 11);
    value9 = S32(S8(value6)) < 0;
    word2 = load<U32>(arg2, 4);
    owners544(value16, (value9 ? word1 : arg2), (value9 ? word2 : value6));
    value17 = load<U32>(value3, 1420);
    store<U32>(value3, 1420, (value17 + 1u));
    arg2 = load<U32>((value3 + 1412u), 0u);
    word0 = arg2;
    value18 = load<U32>(value3, 1408);
    value13 = value18 + 1u;
    word1 = value13;
    if (word0 < word1) {
        value6 = arg2 ? (arg2 << 1) : 4u;
        do {
            arg2 = value6;
            value6 = arg2 << 1;
        } while (arg2 < value13);
        value14 = load<U32>((value3 + 1416u), 0u);
        allocatedblock2 = allocblock((arg2 << 4));
        value19 = load<U32>(value3, 1408);
        if (value19) {
            value9 = 0u;
            do {
                value6 = value9 << 4;
                value11 = allocatedblock2 + value6;
                value6 = value6 + value14;
                store<U32>(value11, 0, load<U32>(value6, 0));
                store<U32>(value11, 4, load<U32>(value6, 4));
                store<U32>(value11, 8, load<U32>(value6, 8));
                store<U64>(value6, 4, 0ull);
                store<U8>(value11, 12, U32(load<U8>(value6, 12)));
                ++value9;
                word0 = value9;
            } while (word0 != value19);
        }
        freeblock(value14);
        store<U32>(value3, 1416, allocatedblock2);
        store<U32>(value3, 1412, arg2);
    }
    arg2 = (load<U32>((value3 + 1416u), 0u)) + (value18 << 4);
    store<U32>(arg2, 4, value16);
    store<U32>(arg2, 0, value17);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, allocatedblock);
    store<U32>(value3, 1408, value13);
    textview{frame, 192}.release();
    if (load<U8>(5402656u, 0)) {
        arg2 = U32(load<U8>(5402655u, 0));
        goto done120;
    }
    arg2 = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5402655u, 0, arg2);
done120:;
    if (!(arg2 & 255u)) goto done122;
    if (load<U8>(4663825u, 0)) goto done122;
    if (!load<U8>(5662554u, 0)) goto done122;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done122;
    if (load<U32>(5662388u, 0) < 50u) goto done122;
    if (!load<U8>(5662363u, 0)) goto done33;
done122:;
    owners1501(1u);
    goto done33;
done34:;
    value8 = 119u;
    scratch7 = 119u;
    value4 = 119u;
done33:;
    value3 = arg1 + 96u;
    arg2 = 0u;
    if (!load<U8>(6303256u, 0)) goto done127;
    time_ms2 = clockms();
    if (!(time_ms2 < load<F64>(6303248u, 0))) {
        if (!load<U8>(6303256u, 0)) goto done127;
        store<U8>(6303256u, 0, 0u);
    done127:;
        if (!load<U8>(clientmem::worldactive, 0)) goto done125;
        if (!load<U32>(5440920u, 0)) goto done125;
        word0 = load<U32>(5440928u, 0);
        value6 = load<U32>(word0, 0);
        word0 = value6;
        if (!word0) goto done125;
        arg2 = (U32(load<U8>(value6, 164)) & 2u) >> 1;
        goto done125;
    }
    arg2 = U32(U32(load<U8>(6303240u, 0)) != 0u);
done125:;
    store<U8>(frame, 6, value4);
    store<U8>(frame, 193, scratch7);
    store<U8>(frame, 192, value8);
    store<U8>(frame, 194, value4);
    store<U16>(frame, 4, U32(load<U16>(frame, 192)));
    owners470(value5, value3, (frame + 4u), 6.0f, 6.0f, 0.0f, 0.0f, value22, value26, 1u, arg2);
    value24 = load<F32>(arg1, 772);
    real0 = value24;
    value23 = value26 * 0.550000011920929f;
    real1 = value23;
    if (real0 != real1) {
        store<F32>(arg1, 772, value23);
        if (load<U8>(arg1, 732)) {
            store<U8>(arg1, 732, 0u);
        }
        if (load<U8>(arg1, 744)) {
            store<U8>(arg1, 744, 0u);
        }
        value24 = value23;
    }
    store<U64>(frame, 208, load<U64>(value5, 16));
    store<U64>(frame, 200, load<U64>(value5, 8));
    store<U64>(frame, 192, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value31 = load<F32>(value5, 16);
    value27 = value31 * 0.0f;
    value23 = load<F32>(value5, 0);
    value21 = load<F32>(value5, 8);
    store<F32>(value5, 0, (value27 + (value23 + (value21 * 0.0f))));
    store<F32>(value5, 8, (value27 + (value21 + (value23 * 0.0f))));
    value34 = load<F32>(value5, 20);
    value33 = value34 * 0.0f;
    value27 = load<F32>(value5, 4);
    value30 = load<F32>(value5, 12);
    store<F32>(value5, 4, (value33 + (value27 + (value30 * 0.0f))));
    store<F32>(value5, 12, (value33 + (value30 + (value27 * 0.0f))));
    real1 = value31;
    value31 = F32((F64(value26) * 0.22));
    real2 = value23 * value31;
    value23 = value26 * 0.5f;
    value24 = F32((F64(value23) + ((F64((F32((F64(value24) * -1.4))))) * 0.5)));
    store<F32>(value5, 16, (real1 + (real2 + (value21 * value24))));
    store<F32>(value5, 20, (value34 + ((value27 * value31) + (value30 * value24))));
    paths401((arg1 + 728u), value5);
    store<U64>(value5, 16, load<U64>(frame, 208));
    store<U64>(value5, 8, load<U64>(frame, 200));
    store<U64>(value5, 0, load<U64>(frame, 192));
    store<U8>(value5, 48, 1u);
    savecanvas(load<U32>(value5, 228));
    value3 = copymemory(((frame + 192u) | 4u), value5, 184u);
    store<U8>(value5, 48, 1u);
    value33 = load<F32>(value5, 20);
    value24 = load<F32>(value5, 4);
    value22 = value22 - value23;
    value30 = load<F32>(value5, 12);
    value27 = value33 + ((value24 * value22) + (value23 * value30));
    store<F32>(value5, 20, value27);
    value29 = load<F32>(value5, 16);
    value31 = load<F32>(value5, 0);
    value34 = load<F32>(value5, 8);
    value21 = value29 + ((value31 * value22) + (value23 * value34));
    store<F32>(value5, 16, value21);
    value33 = value33 * 0.0f;
    value22 = value33 + (value30 + (value24 * 0.0f));
    store<F32>(value5, 12, value22);
    value29 = value29 * 0.0f;
    value23 = value29 + (value34 + (value31 * 0.0f));
    store<F32>(value5, 8, value23);
    value30 = value33 + (value24 + (value30 * 0.0f));
    store<F32>(value5, 4, value30);
    value24 = value29 + (value31 + (value34 * 0.0f));
    store<F32>(value5, 0, value24);
    value6 = U32(load<U8>(value5, 56));
    value42 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value42 = values379(((value42 * value42) * 255.0));
    if (U32(value42 < 4294967296.0) & U32(value42 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value42);
        goto done131;
    }
    word0 = 0u;
done131:;
    arg2 = word0;
    value42 = (__builtin_sqrt((F64(scratch7) / 255.0))) * 0.8999999985098839;
    value42 = values379(((value42 * value42) * 255.0));
    if (U32(value42 < 4294967296.0) & U32(value42 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value42);
        goto done133;
    }
    word0 = 0u;
done133:;
    value4 = word0;
    value6 = U32(value6 == 1u);
    value42 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value42 = values379(((value42 * value42) * 255.0));
    if (U32(value42 < 4294967296.0) & U32(value42 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value42);
        goto done135;
    }
    word0 = 0u;
done135:;
    value8 = word0;
    if (!value6) {
        store<U8>(value5, 56, 1u);
        setlinejoin(load<U32>(value5, 228), 1u);
        value27 = load<F32>(value5, 20);
        value22 = load<F32>(value5, 12);
        value30 = load<F32>(value5, 4);
        value21 = load<F32>(value5, 16);
        value23 = load<F32>(value5, 8);
        value24 = load<F32>(value5, 0);
    }
    store<U8>(value5, 48, 1u);
    value31 = value30 * 0.0f;
    value34 = value22 * 0.0f;
    store<F32>(value5, 20, (value27 + (value31 + value34)));
    value33 = value24 * 0.0f;
    value29 = value23 * 0.0f;
    store<F32>(value5, 16, (value21 + (value33 + value29)));
    value27 = value27 * 0.0f;
    value26 = value26 * 0.25f;
    store<F32>(value5, 12, (value27 + (value31 + (value26 * value22))));
    value22 = value21 * 0.0f;
    store<F32>(value5, 8, (value22 + (value33 + (value26 * value23))));
    store<F32>(value5, 4, (value27 + ((value30 * value26) + value34)));
    store<F32>(value5, 0, (value22 + ((value24 * value26) + value29)));
    store<U8>(frame, 2, arg2);
    store<U8>(frame, 161, value4);
    store<U8>(frame, 160, value8);
    store<U8>(frame, 162, arg2);
    store<U16>(frame, 0, U32(load<U16>(frame, 160)));
    setfillcolor(value5, frame);
    arg2 = owners382(5325472u);
    word0 = arg2;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5325860u, 0)));
    }
    arg2 = owners382(5325904u);
    word0 = arg2;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5326292u, 0)));
    }
    arg2 = copymemory(value5, value3, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
    arg2 = load<U32>(frame, 96);
    store<U8>(arg2, 48, 1u);
    value26 = load<F32>(arg2, 16);
    value27 = value26 * 0.0f;
    value24 = load<F32>(arg2, 0);
    value23 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value27 + (value24 + (value23 * 0.0f))));
    value30 = load<F32>(arg2, 20);
    value22 = load<F32>(arg2, 4);
    value31 = -value28;
    value21 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value30 + ((value22 * value31) - (value21 * value25))));
    store<F32>(arg2, 16, (value26 + ((value24 * value31) - (value23 * value25))));
    value25 = value30 * 0.0f;
    store<F32>(arg2, 12, (value25 + (value21 + (value22 * 0.0f))));
    store<F32>(arg2, 8, (value27 + (value23 + (value24 * 0.0f))));
    store<F32>(arg2, 4, (value25 + (value22 + (value21 * 0.0f))));
    value3 = load<U32>(frame, 12);
    scratch7 = load<U32>(frame, 8);
    value8 = load<U32>(frame, 16);
    value4 = load<U32>(frame, 28);
    arg2 = load<U32>(frame, 24);
done31:;
    store<U64>(value5, 0, load<U64>(frame, 136));
    store<U64>(value5, 16, load<U64>(frame, 152));
    store<U64>(value5, 8, load<U64>(frame, 144));
    store<U8>(value5, 48, 1u);
    value24 = load<F32>(value4, 0);
    value6 = load<U32>(arg2, 24);
    store<U8>(value6, 48, 1u);
    value26 = load<F32>(value6, 16);
    value23 = load<F32>(value6, 0);
    value27 = -value37;
    value22 = load<F32>(value6, 8);
    store<F32>(value6, 16, (value26 + ((value23 * value27) - (value24 * value22))));
    value30 = load<F32>(value6, 20);
    value31 = value30 * 0.0f;
    value21 = load<F32>(value6, 4);
    value25 = load<F32>(value6, 12);
    store<F32>(value6, 12, (value31 + ((value21 * 0.0f) + value25)));
    value26 = value26 * 0.0f;
    store<F32>(value6, 8, (value26 + (value22 + (value23 * 0.0f))));
    store<F32>(value6, 0, (value26 + (value23 + (value22 * 0.0f))));
    store<F32>(value6, 20, (value30 + ((value21 * value27) - (value25 * value24))));
    store<F32>(value6, 4, (value31 + (value21 + (value25 * 0.0f))));
    value22 = load<F32>(value4, 0);
    value23 = load<F32>(value20, 44);
done11:;
    store<F32>(value4, 0, (value22 + value23));
    value6 = frame + 8u;
    recordwriters2001(value6);
    recordwriters1031(value6, (arg1 + 988u));
    recordwriters1031(value6, (arg1 + 1036u));
    recordwriters1031(value6, (arg1 + 1084u));
    recordwriters1031(value6, (arg1 + 1132u));
    recordwriters2001(value6);
    value6 = load<U32>(scratch7, 0) + 1u;
    store<U32>(scratch7, 0, value6);
    value6 = value3 + (value6 * 40u);
    value3 = value6;
    word0 = value3;
    value22 = load<F32>(value6, 44);
    value23 = load<F32>(value4, 0);
    value25 = load<F32>(arg2, 28);
    real0 = value25;
    switch ((load<U32>(value8, 1228) - 1u)) {
        case 0: goto done143;
        case 1: goto done142;
        default: goto done144;
    }
done144:;
    value21 = load<F32>(value3, 40);
    real1 = 0.0f;
    goto done141;
done143:;
    word1 = load<U32>(frame, 20);
    real1 = load<F32>(word1, 0) * 0.5f;
    value21 = load<F32>(value3, 40);
    real1 = real1 - (value21 * 0.5f);
    goto done141;
done142:;
    word1 = load<U32>(frame, 20);
    real1 = load<F32>(word1, 0);
    value21 = load<F32>(value3, 40);
    real1 = real1 - value21;
done141:;
    value24 = real1;
    value26 = real1 + load<F32>(arg2, 44);
    real1 = value26;
    value27 = load<F32>(value3, 24);
    real3 = value27;
    if (real0 > (real1 + (U32(value21 < value27) ? value21 : real3))) goto done140;
    if ((value25 + load<F32>(arg2, 36)) < value26) goto done140;
    value21 = load<F32>(arg2, 32);
    real0 = value21;
    value25 = load<F32>(value3, 28);
    real1 = U32(value22 < value25) ? value22 : value25;
    value25 = load<F32>(arg2, 48) + value23;
    real2 = value25;
    if (real0 > (real1 + real2)) goto done140;
    if ((value21 + load<F32>(arg2, 40)) < value25) goto done140;
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value27 = load<F32>(value3, 20);
    value30 = value27 * 0.0f;
    value22 = load<F32>(value3, 4);
    value21 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value30 + ((value22 * 0.0f) + value21)));
    value31 = load<F32>(value3, 16);
    value37 = value31 * 0.0f;
    value25 = load<F32>(value3, 0);
    value26 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value37 + ((value25 * 0.0f) + value26)));
    store<F32>(value3, 20, (value27 + ((value22 * value24) + (value23 * value21))));
    store<F32>(value3, 16, (value31 + ((value25 * value24) + (value23 * value26))));
    store<F32>(value3, 4, (value30 + (value22 + (value21 * 0.0f))));
    store<F32>(value3, 0, (value37 + (value25 + (value26 * 0.0f))));
    arg1 = arg1 + 1184u;
    buffers1999(arg1);
    store<U64>(frame, 208, load<U64>(value3, 16));
    store<U64>(frame, 200, load<U64>(value3, 8));
    store<U64>(frame, 192, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value3, 16);
    value22 = value23 * 0.0f;
    value21 = load<F32>(value3, 0);
    value25 = load<F32>(value3, 8);
    value26 = value25 * 0.0f;
    store<F32>(value3, 0, (value22 + (value21 + value26)));
    real1 = value22;
    value22 = value21 * 0.0f;
    store<F32>(value3, 8, (real1 + (value25 + value22)));
    store<F32>(value3, 16, (value23 + (value22 + value26)));
    value23 = load<F32>(value3, 20);
    value22 = value23 * 0.0f;
    value21 = load<F32>(value3, 4);
    value25 = load<F32>(value3, 12);
    value26 = value25 * 0.0f;
    store<F32>(value3, 4, (value22 + (value21 + value26)));
    real1 = value22;
    value22 = value21 * 0.0f;
    store<F32>(value3, 12, (real1 + (value25 + value22)));
    store<F32>(value3, 20, (value23 + (value22 + value26)));
    paths401(arg1, value3);
    store<U64>(value3, 16, load<U64>(frame, 208));
    store<U64>(value3, 8, load<U64>(frame, 200));
    store<U64>(value3, 0, load<U64>(frame, 192));
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value4, 0);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value26 = load<F32>(arg1, 16);
    value22 = load<F32>(arg1, 0);
    value27 = -value24;
    value24 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value26 + ((value22 * value27) - (value23 * value24))));
    value30 = load<F32>(arg1, 20);
    value31 = value30 * 0.0f;
    value21 = load<F32>(arg1, 4);
    value25 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value31 + ((value21 * 0.0f) + value25)));
    value26 = value26 * 0.0f;
    store<F32>(arg1, 8, (value26 + (value24 + (value22 * 0.0f))));
    store<F32>(arg1, 0, (value26 + (value22 + (value24 * 0.0f))));
    store<F32>(arg1, 20, (value30 + ((value21 * value27) - (value25 * value23))));
    store<F32>(arg1, 4, (value31 + (value21 + (value25 * 0.0f))));
    value23 = load<F32>(value4, 0);
    value22 = load<F32>(value6, 44);
done140:;
    store<F32>(value4, 0, (value23 + value22));
    store<U64>(value12, 16, load<U64>(frame, 56));
    store<U64>(value12, 8, load<U64>(frame, 48));
    store<U64>(value12, 0, load<U64>(frame, 40));
    store<U8>(value12, 48, 1u);
    clientmem::popframe(frame, 400);
}

// 原函式 3684
void browserhooks3684(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word3;
    U64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(480);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 0);
    word0 = load<U32>(value4, 8);
    arg3 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(arg3, 920))) goto branch4;
    word0 = load<U32>(arg2, 4);
    value6 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 8);
    value7 = load<U64>(word1, 0);
    store<U64>(frame, 16, value7);
    store<U64>(frame, 456, value7);
    if ((buffers875(value4, arg3, value6, (frame + 16u)))) goto done5;
    word0 = load<U32>(arg2, 4);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    switch ((value5 - 1u)) {
        case 0: goto done7;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done2;
        case 6: goto done8;
        case 7: goto done2;
        case 8: goto done2;
        case 9: goto done2;
        case 10: goto done6;
        default: goto done2;
    }
done8:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 8);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 56, F32(values460(word1)));
    goto done5;
done7:;
    if (comparebytes(value4, 401275u, 1u)) goto done2;
    word0 = load<U32>(arg2, 8);
    value6 = load<U64>(word0, 0);
    value7 = value6 >> (32ull & 63);
    arg2 = U32(value7);
    if (arg2 >= 4294967280u) goto done3;
    if (arg2 >= 11u) {
        value5 = (arg2 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 472, (value5 | 2147483648u));
        store<U32>(frame, 464, value4);
        store<U32>(frame, 468, arg2);
        goto done10;
    }
    store<U8>(frame, 475, value7);
    value4 = frame + 464u;
    if (arg2) {
    done10:;
        word0 = copymemory(value4, U32(value6), arg2);
    }
    store<U8>((arg2 + value4), 0u, 0u);
    word1 = load<U32>(frame, 464);
    word3 = S32(load<S8>(frame, 475)) < 0;
    indirect410((frame + 24u), (word3 ? word1 : (frame + 464u)));
    textview{frame, 464}.release();
    word0 = owners516((arg3 + 60u), (frame + 24u));
    if (!load<U8>(frame, 448)) goto done13;
    arg2 = load<U32>(frame, 444);
    if (arg2 == 4294967295u) goto done13;
    releasepathid(arg2);
    store<U32>(frame, 444, 4294967295u);
done13:;
    if (!load<U8>(frame, 440)) goto done14;
    arg2 = load<U32>(frame, 432);
    if (!arg2) goto done14;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done14;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done14:;
    if (!(U32(load<U8>(frame, 408)) & 1u)) goto done15;
    arg2 = load<U32>(frame, 400);
    if (!arg2) goto done15;
    freeblock(arg2);
done15:;
    if (!(U32(load<U8>(frame, 332)) & 1u)) goto done16;
    arg2 = load<U32>(frame, 324);
    if (!arg2) goto done16;
    freeblock(arg2);
done16:;
    if (!(U32(load<U8>(frame, 288)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 280);
    if (!arg2) goto done5;
    freeblock(arg2);
    goto done5;
done6:;
    if (comparebytes(value4, 380264u, 11u)) goto done2;
    word0 = load<U32>(arg2, 8);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    arg2 = 0u;
    switch (((U32((value6 >> (32ull & 63)))) - 11u)) {
        case 0: goto done18;
        case 1: goto done17;
        case 2: goto done17;
        case 3: goto done17;
        case 4: goto done17;
        case 5: goto done17;
        case 6: goto done17;
        case 7: goto done17;
        case 8: goto done19;
        default: goto done17;
    }
done19:;
    arg2 = U32(!comparebytes(value4, 373269u, 19u));
    goto done17;
done18:;
    arg2 = U32(!comparebytes(value4, 385087u, 11u));
done17:;
    store<U8>(arg3, 916, arg2);
done5:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 480);
    return;
branch4:;
    browserhooks413();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 8);
    value6 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value5);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3790
void browserhooks3790(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word3, word5;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 maximum;
    F32 maximum3;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 maximum2;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 value32 = 0, real0, real1, real2, real3, real4;
    F64 value33 = 0, value34 = 0, value35 = 0;
    F64 minimum;
    F64 minimum2;
    frame = clientmem::pushframe(256);
    if (load<U8>(arg1, 944)) goto done2;
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 240, load<U64>(arg2, 8));
    store<U64>(frame, 232, load<U64>(arg2, 0));
    store<U32>(frame, 60, 4294967295u);
    value2 = frame + 64u;
    store<U32>(frame, 220, value2);
    store<U32>(frame, 216, (frame + 232u));
    store<U32>(frame, 212, value2);
    store<U32>(frame, 208, (frame + 60u));
    store<U32>(frame, 32, (frame + 208u));
    indirect2141((frame + 32u), (arg1 + 8u), (arg1 + 768u));
    word0 = copymemory((arg1 + 800u), value2, 144u);
    if (load<U8>(arg1, 944)) goto done2;
    store<U8>(arg1, 944, 1u);
done2:;
    value22 = load<F32>(arg1, 800);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 48, load<U64>(value4, 16));
    store<U64>(frame, 40, load<U64>(value4, 8));
    store<U64>(frame, 32, load<U64>(value4, 0));
    value8 = load<F32>(arg1, 844);
    value14 = load<F32>(arg2, 28);
    real0 = value14;
    value2 = load<U32>(arg1, 796);
    switch ((value2 - 1u)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done7;
    }
done7:;
    value10 = load<F32>(arg1, 840);
    real1 = 0.0f;
    goto done4;
done6:;
    value10 = load<F32>(arg1, 840);
    real1 = (value22 * 0.5f) - (value10 * 0.5f);
    goto done4;
done5:;
    value10 = load<F32>(arg1, 840);
    real1 = value22 - value10;
done4:;
    value16 = real1;
    value13 = real1 + load<F32>(arg2, 44);
    real1 = value13;
    value17 = load<F32>(arg1, 824);
    real3 = value17;
    if (real0 > (real1 + (U32(value10 < value17) ? value10 : real3))) goto done3;
    value23 = load<F32>(arg2, 36);
    if ((value14 + value23) < value13) goto done3;
    value20 = load<F32>(arg2, 32);
    real0 = value20;
    value18 = load<F32>(arg2, 48) + 0.0f;
    real1 = value18;
    value21 = load<F32>(arg1, 828);
    real3 = value21;
    if (real0 > (real1 + (U32(value8 < value21) ? value8 : real3))) goto done3;
    value27 = load<F32>(arg2, 40);
    if ((value20 + value27) < value18) goto done3;
    value10 = 0.0f;
    value24 = load<F32>(arg1, 832);
    value25 = load<F32>(arg1, 836);
    value33 = load<F64>(arg2, 16);
    value2 = load<U32>(arg2, 60);
    value15 = load<F32>(value4, 20);
    value26 = value15 * 0.0f;
    value9 = load<F32>(value4, 4);
    value19 = load<F32>(value4, 12);
    value8 = value26 + ((value9 * 0.0f) + value19);
    store<F32>(value4, 12, value8);
    value28 = load<F32>(value4, 16);
    value29 = value28 * 0.0f;
    value12 = load<F32>(value4, 0);
    value30 = load<F32>(value4, 8);
    value11 = value29 + ((value12 * 0.0f) + value30);
    store<F32>(value4, 8, value11);
    value31 = value19 * 0.0f;
    value15 = value15 + ((value9 * value16) + value31);
    store<F32>(value4, 20, value15);
    real1 = value28;
    value28 = value30 * 0.0f;
    value19 = real1 + ((value12 * value16) + value28);
    store<F32>(value4, 16, value19);
    value9 = value26 + (value9 + value31);
    store<F32>(value4, 4, value9);
    value12 = value29 + (value12 + value28);
    store<F32>(value4, 0, value12);
    store<U64>(frame, 224, load<U64>(value4, 16));
    store<U64>(frame, 216, load<U64>(value4, 8));
    store<U64>(frame, 208, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    store<F32>(value4, 20, (value15 + ((value9 * 10.0f) + (value8 * 10.0f))));
    store<F32>(value4, 16, (value19 + ((value12 * 10.0f) + (value11 * 10.0f))));
    value15 = value15 * 0.0f;
    store<F32>(value4, 12, (value15 + ((value9 * 0.0f) + value8)));
    value19 = value19 * 0.0f;
    store<F32>(value4, 8, (value19 + ((value12 * 0.0f) + value11)));
    store<F32>(value4, 4, (value15 + (value9 + (value8 * 0.0f))));
    store<F32>(value4, 0, (value19 + (value12 + (value11 * 0.0f))));
    store<U32>(frame, 124, value2);
    store<F32>(frame, 104, value27);
    store<F32>(frame, 100, value23);
    store<F32>(frame, 96, value20);
    store<F32>(frame, 92, value14);
    store<U32>(frame, 88, value4);
    store<F64>(frame, 80, value33);
    value8 = __builtin_wasm_max_f32((value21 + -20.0f), 0.0f);
    store<F32>(frame, 120, value8);
    maximum = __builtin_wasm_max_f32((value17 + -20.0f), 0.0f);
    store<F32>(frame, 116, maximum);
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value25 + -20.0f), 0.0f)));
    store<F32>(frame, 72, (__builtin_wasm_max_f32((value24 + -20.0f), 0.0f)));
    store<F32>(frame, 68, value8);
    store<F32>(frame, 64, maximum);
    store<F32>(frame, 112, (value18 + 10.0f));
    store<F32>(frame, 108, (value13 + 10.0f));
    browserhooks2140((frame + 232u), (arg1 + 692u), (arg1 + 16u), (frame + 64u));
    value9 = load<F32>(arg1, 692);
    value8 = 0.0f;
    switch ((load<U32>(arg1, 688) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done8;
    }
done10:;
    value8 = (value9 * 0.5f) - (load<F32>(arg1, 716) * 0.5f);
    goto done8;
done9:;
    value8 = value9 - load<F32>(arg1, 716);
done8:;
    value12 = load<F32>(arg1, 696);
    switch ((load<U32>(arg1, 684) - 1u)) {
        case 0: goto done13;
        case 1: goto done12;
        default: goto done11;
    }
done13:;
    value10 = (value12 * 0.5f) - (load<F32>(arg1, 720) * 0.5f);
    goto done11;
done12:;
    value10 = value12 - load<F32>(arg1, 720);
done11:;
    store<U64>(frame, 248, load<U64>(value4, 16));
    store<U64>(frame, 240, load<U64>(value4, 8));
    store<U64>(frame, 232, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value11 = 0.0f;
    value20 = load<F32>(value4, 16);
    value18 = value20 * 0.0f;
    value13 = load<F32>(value4, 0);
    value17 = load<F32>(value4, 8);
    store<F32>(value4, 0, (value18 + (value13 + (value17 * 0.0f))));
    store<F32>(value4, 8, (value18 + (value17 + (value13 * 0.0f))));
    store<F32>(value4, 16, (value20 + ((value13 * value8) + (value10 * value17))));
    value20 = load<F32>(value4, 20);
    value18 = value20 * 0.0f;
    value13 = load<F32>(value4, 4);
    value17 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value18 + (value13 + (value17 * 0.0f))));
    store<F32>(value4, 12, (value18 + (value17 + (value13 * 0.0f))));
    store<F32>(value4, 20, (value20 + ((value13 * value8) + (value10 * value17))));
    value2 = load<U32>(arg1, 20);
    value21 = paths389(value2);
    value15 = load<F32>(value2, 40);
    value19 = load<F32>(value2, 44);
    value23 = load<F32>(value4, 20);
    value20 = value23 * 0.0f;
    value10 = load<F32>(value4, 4);
    value18 = load<F32>(value4, 12);
    value8 = value20 + ((value10 * 0.0f) + value18);
    store<F32>(value4, 12, value8);
    value27 = load<F32>(value4, 16);
    value24 = value27 * 0.0f;
    value13 = load<F32>(value4, 0);
    value25 = load<F32>(value4, 8);
    value17 = value24 + ((value13 * 0.0f) + value25);
    store<F32>(value4, 8, value17);
    value26 = value18 * 0.0f;
    value20 = value20 + (value10 + value26);
    store<F32>(value4, 4, value20);
    real1 = value24;
    value24 = value25 * 0.0f;
    value18 = real1 + (value13 + value24);
    store<F32>(value4, 0, value18);
    word0 = value4;
    real1 = value23;
    real2 = value10;
    real3 = maximum * 0.5f;
    real4 = value21;
    value15 = value19 * value15;
    value15 = value15 + value15;
    if (__builtin_fabsf(value15) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done14;
    }
    word5 = 2147483648u;
done14:;
    value14 = real3 - ((real4 + (F32(S32((word5 << 1))))) * 0.5f);
    value10 = real1 + ((real2 * value14) + value26);
    store<F32>(word0, 20, value10);
    value14 = value27 + ((value13 * value14) + value24);
    store<F32>(value4, 16, value14);
    value2 = load<U32>(arg1, 20);
    store<U8>(value4, 48, 1u);
    value13 = value20 * 0.0f;
    value21 = value8 * 0.0f;
    store<F32>(value4, 20, (value10 + (value13 + value21)));
    value15 = value18 * 0.0f;
    value19 = value17 * 0.0f;
    store<F32>(value4, 16, (value14 + (value15 + value19)));
    value10 = value10 * 0.0f;
    store<F32>(value4, 12, (value10 + (value13 + value8)));
    value8 = value14 * 0.0f;
    store<F32>(value4, 8, (value8 + (value15 + value17)));
    store<F32>(value4, 4, (value10 + (value20 + value21)));
    store<F32>(value4, 0, (value8 + (value18 + value19)));
    paths401(value2, value4);
    store<U64>(value4, 16, load<U64>(frame, 248));
    store<U64>(value4, 8, load<U64>(frame, 240));
    store<U64>(value4, 0, load<U64>(frame, 232));
    store<U8>(value4, 48, 1u);
    switch ((load<U32>(arg1, 688) - 1u)) {
        case 0: goto done18;
        case 1: goto done17;
        default: goto done16;
    }
done18:;
    value11 = (value9 * 0.5f) - (load<F32>(arg1, 740) * 0.5f);
    goto done16;
done17:;
    value11 = value9 - load<F32>(arg1, 740);
done16:;
    value9 = 0.0f;
    switch ((load<U32>(arg1, 684) - 1u)) {
        case 0: goto done21;
        case 1: goto done20;
        default: goto done19;
    }
done21:;
    value9 = (value12 * 0.5f) - (load<F32>(arg1, 744) * 0.5f);
    goto done19;
done20:;
    value9 = value12 - load<F32>(arg1, 744);
done19:;
    value2 = load<U32>(frame, 88);
    store<U64>(frame, 240, (load<U64>((value2 + 8u), 0u)));
    store<U64>(frame, 248, load<U64>(value2, 16));
    store<U64>(frame, 232, load<U64>(value2, 0));
    value18 = load<F32>(value2, 16);
    value21 = value18 * 0.0f;
    value12 = load<F32>(value2, 0);
    value14 = load<F32>(value2, 8);
    value10 = value21 + (value12 + (value14 * 0.0f));
    store<F32>(value2, 0, value10);
    value15 = load<F32>(value2, 20);
    value8 = value15 * 0.0f;
    value13 = load<F32>(value2, 4);
    value17 = load<F32>(value2, 12);
    value20 = value8 + ((value13 * 0.0f) + value17);
    store<F32>(value2, 12, value20);
    value8 = value8 + (value13 + (value17 * 0.0f));
    store<F32>(value2, 4, value8);
    value18 = value18 + ((value12 * value11) + (value9 * value14));
    store<F32>(value2, 16, value18);
    value12 = value21 + (value14 + (value12 * 0.0f));
    store<F32>(value2, 8, value12);
    value11 = value15 + ((value13 * value11) + (value9 * value17));
    store<F32>(value2, 20, value11);
    value9 = load<F32>(frame, 64);
    store<U8>(value2, 48, 1u);
    value14 = value20 * 0.0f;
    store<F32>(value2, 20, (value11 + ((value8 * 4.0f) + value14)));
    value13 = value12 * 0.0f;
    store<F32>(value2, 16, (value18 + ((value10 * 4.0f) + value13)));
    value11 = value11 * 0.0f;
    store<F32>(value2, 12, (value11 + ((value8 * 0.0f) + value20)));
    value17 = value18 * 0.0f;
    store<F32>(value2, 8, (value17 + ((value10 * 0.0f) + value12)));
    store<F32>(value2, 4, (value11 + (value8 + value14)));
    store<F32>(value2, 0, (value17 + (value10 + value13)));
    value10 = value9 + -8.0f;
    if (load<U8>(5775561u, 0)) {
        value5 = U32(load<U8>(5775560u, 0));
        goto done22;
    }
    store<U32>(frame, 16, 0u);
    value5 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5775560u, 0, value5);
done22:;
    value11 = __builtin_wasm_max_f32(value10, 0.0f);
    if (!value5) {
        value10 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done24;
        if (load<U8>(5775537u, 0)) goto done24;
    }
    value10 = 50.0f;
done24:;
    store<U8>(value2, 48, 1u);
    value9 = load<F32>(value2, 20);
    value8 = load<F32>(value2, 4);
    value11 = value11 - value10;
    value12 = load<F32>(value2, 12);
    value14 = value12 * 0.0f;
    store<F32>(value2, 20, (value9 + ((value8 * value11) + value14)));
    value13 = load<F32>(value2, 16);
    value10 = load<F32>(value2, 0);
    real2 = value10 * value11;
    value11 = load<F32>(value2, 8);
    value17 = value11 * 0.0f;
    store<F32>(value2, 16, (value13 + (real2 + value17)));
    value9 = value9 * 0.0f;
    store<F32>(value2, 12, (value9 + (value12 + (value8 * 0.0f))));
    value12 = value13 * 0.0f;
    store<F32>(value2, 8, (value12 + (value11 + (value10 * 0.0f))));
    store<F32>(value2, 4, (value9 + (value8 + value14)));
    store<F32>(value2, 0, (value12 + (value10 + value17)));
    value6 = arg1 + 40u;
    if (!value5) {
        value8 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done26;
        if (load<U8>(5775537u, 0)) goto done26;
    }
    value8 = 50.0f;
done26:;
    owners759(value2, value6, 0.0f, 0.0f, value8);
    word0 = load<U32>(arg1, 488);
    if (word0 != load<U32>(5438104u, 0)) goto done28;
    if (!load<U8>(arg1, 480)) {
        if (!load<U32>(arg1, 552)) goto done28;
    }
    word0 = load<U32>(4643876u, 0);
    word1 = load<U32>(arg1, 672);
    if (word0 != load<U32>(word1, 8)) goto done28;
    store<U32>(4643876u, 0, 0u);
done28:;
    store<U64>(value2, 0, load<U64>(frame, 232));
    store<U64>(value2, 16, load<U64>(frame, 248));
    store<U64>(value2, 8, load<U64>(frame, 240));
    store<U8>(value2, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 224));
    store<U64>(value4, 8, load<U64>(frame, 216));
    store<U64>(value4, 0, load<U64>(frame, 208));
    store<U8>(value4, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value12 = load<F32>(value2, 16);
    value10 = load<F32>(value2, 8);
    value8 = load<F32>(value2, 0);
    store<F32>(value2, 16, (value12 + ((value10 * -0.0f) - (value8 * value16))));
    value14 = load<F32>(value2, 20);
    value13 = value14 * 0.0f;
    value11 = load<F32>(value2, 4);
    value9 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value13 + ((value11 * 0.0f) + value9)));
    value12 = value12 * 0.0f;
    store<F32>(value2, 8, (value12 + (value10 + (value8 * 0.0f))));
    store<F32>(value2, 0, (value12 + (value8 + (value10 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value9 * -0.0f) - (value11 * value16))));
    store<F32>(value2, 4, (value13 + (value11 + (value9 * 0.0f))));
    value2 = load<U32>(arg1, 796);
    value8 = load<F32>(arg1, 844);
done3:;
    value8 = value8 + 0.0f;
    value16 = load<F32>(arg1, 884);
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    switch ((value2 - 1u)) {
        case 0: goto done33;
        case 1: goto done32;
        default: goto done34;
    }
done34:;
    value9 = load<F32>(arg1, 880);
    real1 = 0.0f;
    goto done31;
done33:;
    value9 = load<F32>(arg1, 880);
    real1 = (value22 * 0.5f) - (value9 * 0.5f);
    goto done31;
done32:;
    value9 = load<F32>(arg1, 880);
    real1 = value22 - value9;
done31:;
    value10 = real1;
    value14 = real1 + load<F32>(arg2, 44);
    real1 = value14;
    value11 = load<F32>(arg1, 864);
    real3 = value11;
    if (real0 > (real1 + (U32(value9 < value11) ? value9 : real3))) goto done30;
    value27 = load<F32>(arg2, 36);
    if ((value12 + value27) < value14) goto done30;
    value13 = load<F32>(arg2, 32);
    real0 = value13;
    value17 = load<F32>(arg2, 48) + value8;
    real1 = value17;
    value9 = load<F32>(arg1, 868);
    real3 = value9;
    if (real0 > (real1 + (U32(value9 > value16) ? value16 : real3))) goto done30;
    value24 = load<F32>(arg2, 40);
    if ((value13 + value24) < value17) goto done30;
    value6 = load<U32>(arg2, 60);
    value35 = load<F64>(arg2, 16);
    value15 = load<F32>(arg1, 872);
    value19 = load<F32>(arg1, 876);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value23 = load<F32>(value2, 16);
    value16 = load<F32>(value2, 0);
    value20 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value23 + ((value16 * value10) + (value8 * value20))));
    value25 = load<F32>(value2, 20);
    value26 = value25 * 0.0f;
    value18 = load<F32>(value2, 4);
    value21 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value26 + ((value18 * 0.0f) + value21)));
    value23 = value23 * 0.0f;
    store<F32>(value2, 8, (value23 + (value20 + (value16 * 0.0f))));
    store<F32>(value2, 0, (value23 + (value16 + (value20 * 0.0f))));
    store<F32>(value2, 20, (value25 + ((value18 * value10) + (value8 * value21))));
    store<F32>(value2, 4, (value26 + (value18 + (value21 * 0.0f))));
    value5 = load<U32>(arg1, 780);
    maximum2 = __builtin_wasm_max_f32((value19 + -20.0f), 0.0f);
    store<F32>(frame, 244, maximum2);
    maximum3 = __builtin_wasm_max_f32((value15 + -20.0f), 0.0f);
    store<F32>(frame, 240, maximum3);
    value16 = __builtin_wasm_max_f32((value9 + -20.0f), 0.0f);
    store<F32>(frame, 236, value16);
    value9 = __builtin_wasm_max_f32((value11 + -20.0f), 0.0f);
    store<F32>(frame, 232, value9);
    word0 = frame + 64u;
    word1 = value5;
    word2 = frame + 232u;
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value21 = load<F32>(frame, 68) + 20.0f;
    value33 = load<F64>(value2, 168);
    value34 = F64(U32(load<U8>(arg1, 772))) / 255.0;
    if (value34 != 1.0) {
        value34 = value33 * value34;
        minimum = __builtin_wasm_min_f64(value34, 1.0);
        value34 = U32(value34 < 0.0) ? 0.0 : minimum;
        store<F64>(value2, 168, value34);
        setopacity(load<U32>(value2, 228), F32(value34));
    }
    value5 = U32(load<U16>(arg1, 769));
    value7 = load<U8>(arg1, 771);
    store<U8>(frame, 14, value7);
    store<U8>(frame, 66, value7);
    store<U16>(frame, 64, value5);
    store<U16>(frame, 12, value5);
    setfillcolor(value2, (frame + 12u));
    applytransform(value2);
    fillrect(load<U32>(value2, 228), 0.0f, 0.0f, value11, value21);
    minimum2 = __builtin_wasm_min_f64(value33, 1.0);
    value33 = U32(value33 < 0.0) ? 0.0 : minimum2;
    store<F64>(value2, 168, value33);
    setopacity(load<U32>(value2, 228), F32(value33));
    store<U64>(frame, 248, load<U64>(value2, 16));
    store<U64>(frame, 240, load<U64>(value2, 8));
    store<U64>(frame, 232, load<U64>(value2, 0));
    value5 = load<U32>(arg1, 780);
    store<F32>(frame, 220, maximum2);
    store<F32>(frame, 216, maximum3);
    store<F32>(frame, 212, value16);
    store<F32>(frame, 208, value9);
    value7 = frame + 64u;
    word0 = value7;
    word1 = value5;
    word2 = frame + 208u;
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value15 = load<F32>(frame, 64);
    store<U8>(value2, 48, 1u);
    value19 = load<F32>(value2, 16);
    value21 = load<F32>(value2, 0);
    value11 = (value11 * 0.5f) - ((value15 + 20.0f) * 0.5f);
    value23 = load<F32>(value2, 8);
    value15 = value23 * 0.0f;
    value25 = value19 + ((value21 * value11) + value15);
    value26 = value25 * 0.0f;
    value19 = value19 * 0.0f;
    value15 = value19 + (value21 + value15);
    value21 = value19 + ((value21 * 0.0f) + value23);
    store<F32>(value2, 0, (value26 + (value15 + (value21 * 0.0f))));
    value23 = load<F32>(value2, 20);
    value19 = load<F32>(value2, 4);
    value28 = load<F32>(value2, 12);
    value29 = value28 * 0.0f;
    value30 = value23 + ((value19 * value11) + value29);
    value31 = value30 * 0.0f;
    value32 = value23 * 0.0f;
    value23 = value32 + (value19 + value29);
    value19 = value32 + ((value19 * 0.0f) + value28);
    store<F32>(value2, 4, (value31 + (value23 + (value19 * 0.0f))));
    store<F32>(value2, 8, (value26 + ((value15 * 0.0f) + value21)));
    store<F32>(value2, 12, (value31 + ((value23 * 0.0f) + value19)));
    store<F32>(value2, 16, (value25 + ((value15 * 10.0f) + (value21 * 10.0f))));
    store<F32>(value2, 20, (value30 + ((value23 * 10.0f) + (value19 * 10.0f))));
    value5 = load<U32>(arg1, 780);
    store<F32>(frame, 120, value16);
    store<U32>(frame, 124, value6);
    store<F32>(frame, 104, value24);
    store<F32>(frame, 100, value27);
    store<F32>(frame, 96, value13);
    store<F32>(frame, 92, value12);
    store<U32>(frame, 88, value2);
    store<F64>(frame, 80, value35);
    store<F32>(frame, 116, value9);
    store<F32>(frame, 76, maximum2);
    store<F32>(frame, 72, maximum3);
    store<F32>(frame, 68, value16);
    store<F32>(frame, 64, value9);
    store<F32>(frame, 112, ((value17 + 0.0f) + 10.0f));
    store<F32>(frame, 108, ((value11 + value14) + 10.0f));
    word0 = value5;
    word1 = value7;
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(value2, 16, load<U64>(frame, 248));
    store<U64>(value2, 8, load<U64>(frame, 240));
    store<U64>(value2, 0, load<U64>(frame, 232));
    store<U8>(value2, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value12 = load<F32>(value2, 16);
    value16 = load<F32>(value2, 0);
    value14 = -value10;
    value10 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value12 + ((value16 * value14) - (value10 * value8))));
    value13 = load<F32>(value2, 20);
    value17 = value13 * 0.0f;
    value11 = load<F32>(value2, 4);
    value9 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value17 + ((value11 * 0.0f) + value9)));
    value12 = value12 * 0.0f;
    store<F32>(value2, 8, (value12 + (value10 + (value16 * 0.0f))));
    store<F32>(value2, 0, (value12 + (value16 + (value10 * 0.0f))));
    store<F32>(value2, 20, (value13 + ((value11 * value14) - (value9 * value8))));
    store<F32>(value2, 4, (value17 + (value11 + (value9 * 0.0f))));
    value2 = load<U32>(arg1, 796);
    value16 = load<F32>(arg1, 884);
done30:;
    value9 = load<F32>(arg2, 28);
    real0 = value9;
    switch ((value2 - 1u)) {
        case 0: goto done39;
        case 1: goto done38;
        default: goto done40;
    }
done40:;
    value11 = load<F32>(arg1, 920);
    real1 = 0.0f;
    goto done37;
done39:;
    value11 = load<F32>(arg1, 920);
    real1 = (value22 * 0.5f) - (value11 * 0.5f);
    goto done37;
done38:;
    value11 = load<F32>(arg1, 920);
    real1 = value22 - value11;
done37:;
    value10 = real1;
    value22 = real1 + load<F32>(arg2, 44);
    real1 = value22;
    value12 = load<F32>(arg1, 904);
    real3 = value12;
    if (real0 > (real1 + (U32(value11 < value12) ? value11 : real3))) goto done36;
    if ((value9 + load<F32>(arg2, 36)) < value22) goto done36;
    value11 = load<F32>(arg2, 32);
    real0 = value11;
    value9 = load<F32>(arg1, 924);
    value22 = load<F32>(arg1, 908);
    real1 = U32(value9 < value22) ? value9 : value22;
    value16 = value16 + value8;
    value8 = load<F32>(arg2, 48) + value16;
    real2 = value8;
    if (real0 > (real1 + real2)) goto done36;
    if ((value11 + load<F32>(arg2, 40)) < value8) goto done36;
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value12 = load<F32>(arg1, 16);
    value8 = load<F32>(arg1, 0);
    value11 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value12 + ((value8 * value10) + (value16 * value11))));
    value14 = load<F32>(arg1, 20);
    value13 = value14 * 0.0f;
    value9 = load<F32>(arg1, 4);
    value22 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value13 + ((value9 * 0.0f) + value22)));
    value12 = value12 * 0.0f;
    store<F32>(arg1, 8, (value12 + (value11 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value12 + (value8 + (value11 * 0.0f))));
    store<F32>(arg1, 20, (value14 + ((value9 * value10) + (value16 * value22))));
    store<F32>(arg1, 4, (value13 + (value9 + (value22 * 0.0f))));
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value22 = load<F32>(arg1, 16);
    value8 = load<F32>(arg1, 0);
    value12 = -value10;
    value10 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value22 + ((value8 * value12) - (value10 * value16))));
    value14 = load<F32>(arg1, 20);
    value13 = value14 * 0.0f;
    value11 = load<F32>(arg1, 4);
    value9 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value13 + ((value11 * 0.0f) + value9)));
    value22 = value22 * 0.0f;
    store<F32>(arg1, 8, (value22 + (value10 + (value8 * 0.0f))));
    store<F32>(arg1, 0, (value22 + (value8 + (value10 * 0.0f))));
    store<F32>(arg1, 20, (value14 + ((value11 * value12) - (value9 * value16))));
    store<F32>(arg1, 4, (value13 + (value11 + (value9 * 0.0f))));
done36:;
    store<U64>(value4, 0, load<U64>(frame, 32));
    store<U64>(value4, 16, load<U64>(frame, 48));
    store<U64>(value4, 8, load<U64>(frame, 40));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 256);
}

// 原函式 3799
void browserhooks3799(U32 input) {
    U32 value1 = 0, frame = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (load<U8>(input, 896)) {
        store<U8>(input, 896, 0u);
    }
    if (load<U8>(input, 780)) {
        store<U8>(input, 780, 0u);
    }
    if (load<U8>(5775561u, 0)) {
        value1 = U32(load<U8>(5775560u, 0));
        goto done4;
    }
    store<U32>(frame, 0, 0u);
    value1 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value1 = value1 != 0u;
    store<U8>(5775560u, 0, value1);
done4:;
    if (!(value1 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done7;
        if (load<U8>(5775537u, 0)) goto done7;
    }
    word0 = load<U32>(input, 680) + 96u;
    goto done6;
done7:;
    word0 = load<U32>(input, 680) + 92u;
done6:;
    value1 = load<U32>(word0, 0);
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value1 = load<U32>(input, 900);
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    input = load<U32>(input, 904);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientmem::popframe(frame, 16);
}

// 原函式 3800
void browserhooks3800(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 maximum;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, real0;
    F32 real1, real2, real3;
    U64 value32 = 0, value33 = 0;
    F64 value34 = 0;
    frame = clientmem::pushframe(256);
    value7 = arg1 + 792u;
    if (load<U8>(arg1, 896)) goto done2;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U32>(frame, 16, 4294967295u);
    value3 = frame + 40u;
    store<U32>(frame, 244, value3);
    store<U32>(frame, 240, (frame + 144u));
    store<U32>(frame, 236, value3);
    store<U32>(frame, 232, (frame + 16u));
    store<U32>(frame, 208, (frame + 232u));
    recordwriters1040((frame + 208u), (arg1 + 668u), (arg1 + 676u));
    word0 = copymemory(value7, value3, 104u);
    if (load<U8>(arg1, 896)) goto done2;
    store<U8>(arg1, 896, 1u);
done2:;
    value32 = load<U64>(arg1, 808);
    value9 = load<F32>(arg1, 796);
    value12 = load<F32>(arg1, 792);
    store<U64>(frame, 96, load<U64>(arg2, 56));
    store<U64>(frame, 88, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 80, load<U64>(arg2, 40));
    store<U64>(frame, 72, load<U64>(arg2, 32));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 24));
    store<U64>(frame, 56, load<U64>(arg2, 16));
    value33 = load<U64>(arg2, 0);
    store<F32>(frame, 96, value9);
    store<F32>(frame, 92, value12);
    store<U64>(frame, 48, value32);
    store<U64>(frame, 40, value33);
    store<F32>(frame, 44, value9);
    store<F32>(frame, 40, value12);
    paths648((arg1 + 24u), (frame + 40u));
    value8 = arg1 + 668u;
    if (load<U8>(arg1, 896)) goto done3;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U32>(frame, 16, 4294967295u);
    value3 = frame + 40u;
    store<U32>(frame, 244, value3);
    store<U32>(frame, 240, (frame + 144u));
    store<U32>(frame, 236, value3);
    store<U32>(frame, 232, (frame + 16u));
    store<U32>(frame, 208, (frame + 232u));
    recordwriters1040((frame + 208u), value8, (arg1 + 676u));
    word0 = copymemory(value7, value3, 104u);
    if (load<U8>(arg1, 896)) goto done3;
    store<U8>(arg1, 896, 1u);
done3:;
    value14 = load<F32>(arg1, 792);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 32, load<U64>(value4, 16));
    store<U64>(frame, 24, load<U64>(value4, 8));
    store<U64>(frame, 16, load<U64>(value4, 0));
    value15 = load<F32>(arg1, 836);
    value10 = load<F32>(arg2, 28);
    real0 = value10;
    value3 = load<U32>(arg1, 788);
    switch ((value3 - 1u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done8;
    }
done8:;
    value9 = load<F32>(arg1, 832);
    real1 = 0.0f;
    goto done5;
done7:;
    value9 = load<F32>(arg1, 832);
    real1 = (value14 * 0.5f) - (value9 * 0.5f);
    goto done5;
done6:;
    value9 = load<F32>(arg1, 832);
    real1 = value14 - value9;
done5:;
    value12 = real1;
    value13 = real1 + load<F32>(arg2, 44);
    real1 = value13;
    value11 = load<F32>(arg1, 816);
    real3 = value11;
    if (real0 > (real1 + (U32(value9 < value11) ? value9 : real3))) goto done4;
    if ((value10 + load<F32>(arg2, 36)) < value13) goto done4;
    value9 = load<F32>(arg2, 32);
    real0 = value9;
    value10 = load<F32>(arg1, 820);
    real1 = U32(value10 > value15) ? value15 : value10;
    value10 = load<F32>(arg2, 48) + 0.0f;
    real2 = value10;
    if (real0 > (real1 + real2)) goto done4;
    if ((value9 + load<F32>(arg2, 40)) < value10) goto done4;
    store<U8>(value4, 48, 1u);
    value10 = load<F32>(value4, 16);
    value9 = load<F32>(value4, 0);
    value13 = load<F32>(value4, 8);
    value11 = value13 * 0.0f;
    store<F32>(value4, 16, (value10 + ((value9 * value12) + value11)));
    value16 = load<F32>(value4, 20);
    value17 = value16 * 0.0f;
    value15 = load<F32>(value4, 4);
    value18 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value17 + ((value15 * 0.0f) + value18)));
    value10 = value10 * 0.0f;
    store<F32>(value4, 8, (value10 + (value13 + (value9 * 0.0f))));
    store<F32>(value4, 0, (value10 + (value9 + value11)));
    value9 = value18 * 0.0f;
    store<F32>(value4, 20, (value16 + ((value15 * value12) + value9)));
    store<F32>(value4, 4, (value17 + (value15 + value9)));
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value11 = load<F32>(value3, 16);
    value9 = load<F32>(value3, 8);
    value15 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value11 + ((value9 * -0.0f) - (value15 * value12))));
    value16 = load<F32>(value3, 20);
    value17 = value16 * 0.0f;
    value10 = load<F32>(value3, 4);
    value13 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value17 + ((value10 * 0.0f) + value13)));
    value11 = value11 * 0.0f;
    store<F32>(value3, 8, (value11 + (value9 + (value15 * 0.0f))));
    store<F32>(value3, 0, (value11 + (value15 + (value9 * 0.0f))));
    store<F32>(value3, 20, (value16 + ((value13 * -0.0f) - (value10 * value12))));
    store<F32>(value3, 4, (value17 + (value10 + (value13 * 0.0f))));
    value3 = load<U32>(arg1, 788);
    value15 = load<F32>(arg1, 836);
done4:;
    value16 = load<F32>(arg2, 28);
    real0 = value16;
    switch ((value3 - 1u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done13;
    }
done13:;
    value9 = load<F32>(arg1, 872);
    real1 = 0.0f;
    goto done10;
done12:;
    value9 = load<F32>(arg1, 872);
    real1 = (value14 * 0.5f) - (value9 * 0.5f);
    goto done10;
done11:;
    value9 = load<F32>(arg1, 872);
    real1 = value14 - value9;
done10:;
    value12 = real1;
    value17 = real1 + load<F32>(arg2, 44);
    real1 = value17;
    value18 = load<F32>(arg1, 856);
    real3 = value18;
    if (real0 > (real1 + (U32(value9 < value18) ? value9 : real3))) goto done9;
    value26 = load<F32>(arg2, 36);
    if ((value16 + value26) < value17) goto done9;
    value19 = load<F32>(arg2, 32);
    real0 = value19;
    value15 = value15 + 0.0f;
    value24 = load<F32>(arg2, 48) + value15;
    real1 = value24;
    value9 = load<F32>(arg1, 876);
    real2 = value9;
    value25 = load<F32>(arg1, 860);
    real3 = value25;
    if (real0 > (real1 + (U32(value9 < value25) ? real2 : real3))) goto done9;
    value27 = load<F32>(arg2, 40);
    if ((value19 + value27) < value24) goto done9;
    value9 = 0.0f;
    value28 = load<F32>(arg1, 864);
    value29 = load<F32>(arg1, 868);
    value34 = load<F64>(arg2, 16);
    value5 = load<U32>(arg2, 60);
    value3 = load<U32>(arg2, 24);
    value20 = load<F32>(value3, 20);
    value30 = value20 * 0.0f;
    value13 = load<F32>(value3, 4);
    value11 = load<F32>(value3, 12);
    value14 = value30 + ((value13 * 0.0f) + value11);
    store<F32>((value3 + 12u), 0u, value14);
    value21 = load<F32>(value3, 16);
    value31 = value21 * 0.0f;
    value22 = load<F32>(value3, 0);
    value23 = load<F32>(value3, 8);
    value10 = value31 + ((value22 * 0.0f) + value23);
    store<F32>(value3, 8, value10);
    value20 = value20 + ((value13 * value12) + (value15 * value11));
    store<F32>(value3, 20, value20);
    value21 = value21 + ((value22 * value12) + (value15 * value23));
    store<F32>(value3, 16, value21);
    value13 = value30 + (value13 + (value11 * 0.0f));
    store<F32>(value3, 4, value13);
    value11 = value31 + (value22 + (value23 * 0.0f));
    store<F32>(value3, 0, value11);
    store<U64>(frame, 224, load<U64>(value3, 16));
    store<U64>(frame, 216, load<U64>(value3, 8));
    store<U64>(frame, 208, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    store<F32>(value3, 20, (value20 + ((value13 * 3.0f) + (value14 * 3.0f))));
    store<F32>(value3, 16, (value21 + ((value11 * 3.0f) + (value10 * 3.0f))));
    value22 = value20 * 0.0f;
    store<F32>(value3, 12, (value22 + ((value13 * 0.0f) + value14)));
    value23 = value21 * 0.0f;
    store<F32>(value3, 8, (value23 + ((value11 * 0.0f) + value10)));
    store<F32>(value3, 4, (value22 + (value13 + (value14 * 0.0f))));
    store<F32>(value3, 0, (value23 + (value11 + (value10 * 0.0f))));
    store<U32>(frame, 204, value5);
    store<F32>(frame, 184, value27);
    store<F32>(frame, 180, value26);
    store<F32>(frame, 176, value19);
    store<F32>(frame, 172, value16);
    store<U32>(frame, 168, value3);
    store<F64>(frame, 160, value34);
    maximum = __builtin_wasm_max_f32((value25 + -6.0f), 0.0f);
    store<F32>(frame, 200, maximum);
    value10 = __builtin_wasm_max_f32((value18 + -6.0f), 0.0f);
    store<F32>(frame, 196, value10);
    store<F32>(frame, 156, (__builtin_wasm_max_f32((value29 + -6.0f), 0.0f)));
    store<F32>(frame, 152, (__builtin_wasm_max_f32((value28 + -6.0f), 0.0f)));
    store<F32>(frame, 148, maximum);
    store<F32>(frame, 144, value10);
    store<F32>(frame, 192, (value24 + 3.0f));
    store<F32>(frame, 188, (value17 + 3.0f));
    browserhooks2142((frame + 40u), (arg1 + 708u), (arg1 + 680u), (frame + 144u));
    value10 = load<F32>(arg1, 708);
    value14 = 0.0f;
    switch ((load<U32>(arg1, 704) - 1u)) {
        case 0: goto done16;
        case 1: goto done15;
        default: goto done14;
    }
done16:;
    value14 = (value10 * 0.5f) - (load<F32>(arg1, 732) * 0.5f);
    goto done14;
done15:;
    value14 = value10 - load<F32>(arg1, 732);
done14:;
    value10 = load<F32>(arg1, 712);
    switch ((load<U32>(arg1, 700) - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done17;
    }
done19:;
    value9 = (value10 * 0.5f) - (load<F32>(arg1, 736) * 0.5f);
    goto done17;
done18:;
    value9 = value10 - load<F32>(arg1, 736);
done17:;
    value5 = load<U32>(frame, 168);
    store<U64>(frame, 240, (load<U64>((value5 + 8u), 0u)));
    store<U64>(frame, 248, load<U64>(value5, 16));
    store<U64>(frame, 232, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value11 = load<F32>(value5, 16);
    value17 = value11 * 0.0f;
    value10 = load<F32>(value5, 0);
    value13 = load<F32>(value5, 8);
    store<F32>(value5, 8, (value17 + ((value10 * 0.0f) + value13)));
    store<F32>(value5, 16, (value11 + ((value10 * value14) + (value9 * value13))));
    value18 = load<F32>(value5, 20);
    value19 = value18 * 0.0f;
    value11 = load<F32>(value5, 4);
    value16 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value19 + ((value11 * 0.0f) + value16)));
    store<F32>(value5, 20, (value18 + ((value11 * value14) + (value9 * value16))));
    store<F32>(value5, 0, (value17 + (value10 + (value13 * 0.0f))));
    store<F32>(value5, 4, (value19 + (value11 + (value16 * 0.0f))));
    store<U64>(frame, 88, load<U64>(frame, 192));
    store<U64>(frame, 80, load<U64>(frame, 184));
    store<U64>(frame, 96, load<U64>(frame, 200));
    store<U64>(frame, 72, load<U64>(frame, 176));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 168));
    store<U64>(frame, 56, load<U64>(frame, 160));
    store<U64>(frame, 48, load<U64>(frame, 152));
    store<F32>(frame, 88, (value9 + load<F32>(frame, 88)));
    store<U64>(frame, 40, load<U64>(frame, 144));
    store<F32>(frame, 84, (value14 + load<F32>(frame, 84)));
    if (load<U8>(5775561u, 0)) {
        value6 = U32(load<U8>(5775560u, 0));
        goto done20;
    }
    store<U32>(frame, 0, 0u);
    value6 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value6 = value6 != 0u;
    store<U8>(5775560u, 0, value6);
done20:;
    if (!(value6 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done23;
        if (load<U8>(5775537u, 0)) goto done23;
    }
    word0 = load<U32>(arg1, 680) + 96u;
    goto done22;
done23:;
    word0 = load<U32>(arg1, 680) + 92u;
done22:;
    value6 = load<U32>(word0, 0);
    word0 = value6;
    word1 = frame + 40u;
    word2 = load<U32>(value6, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U64>(value5, 16, load<U64>(frame, 248));
    store<U64>(value5, 8, load<U64>(frame, 240));
    store<U64>(value5, 0, load<U64>(frame, 232));
    store<U8>(value5, 48, 1u);
    store<U8>(load<U32>(frame, 168), 48u, 1u);
    store<U64>(value3, 16, load<U64>(frame, 224));
    store<U64>(value3, 8, load<U64>(frame, 216));
    store<U64>(value3, 0, load<U64>(frame, 208));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value13 = load<F32>(value3, 16);
    value9 = load<F32>(value3, 0);
    value11 = -value12;
    value12 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value13 + ((value9 * value11) - (value12 * value15))));
    value16 = load<F32>(value3, 20);
    value17 = value16 * 0.0f;
    value14 = load<F32>(value3, 4);
    value10 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value17 + ((value14 * 0.0f) + value10)));
    value13 = value13 * 0.0f;
    store<F32>(value3, 8, (value13 + (value12 + (value9 * 0.0f))));
    store<F32>(value3, 0, (value13 + (value9 + (value12 * 0.0f))));
    store<F32>(value3, 20, (value16 + ((value14 * value11) - (value10 * value15))));
    store<F32>(value3, 4, (value17 + (value14 + (value10 * 0.0f))));
done9:;
    store<U64>(value4, 0, load<U64>(frame, 16));
    store<U64>(value4, 16, load<U64>(frame, 32));
    store<U64>(value4, 8, load<U64>(frame, 24));
    store<U8>(value4, 48, 1u);
    if (load<U8>(arg1, 896)) goto done25;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U32>(frame, 16, 4294967295u);
    value3 = frame + 40u;
    store<U32>(frame, 244, value3);
    store<U32>(frame, 240, (frame + 144u));
    store<U32>(frame, 236, value3);
    store<U32>(frame, 232, (frame + 16u));
    store<U32>(frame, 208, (frame + 232u));
    recordwriters1040((frame + 208u), value8, (arg1 + 676u));
    word0 = copymemory(value7, value3, 104u);
    if (load<U8>(arg1, 896)) goto done25;
    store<U8>(arg1, 896, 1u);
done25:;
    value32 = load<U64>(arg1, 808);
    value9 = load<F32>(arg1, 792);
    value12 = load<F32>(arg1, 796);
    store<U64>(frame, 96, load<U64>(arg2, 56));
    store<U64>(frame, 88, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 80, load<U64>(arg2, 40));
    store<U64>(frame, 72, load<U64>(arg2, 32));
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 24));
    store<U64>(frame, 56, load<U64>(arg2, 16));
    value33 = load<U64>(arg2, 0);
    store<F32>(frame, 96, value12);
    store<F32>(frame, 92, value9);
    store<U64>(frame, 48, value32);
    store<U64>(frame, 40, value33);
    store<F32>(frame, 44, value12);
    store<F32>(frame, 40, value9);
    value4 = load<U32>(arg1, 900);
    word0 = value4;
    value5 = frame + 40u;
    word1 = value5;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value4 = load<U32>(arg1, 904);
    word0 = value4;
    word1 = value5;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(arg1, 896)) goto done26;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U32>(frame, 16, 4294967295u);
    value4 = frame + 40u;
    store<U32>(frame, 244, value4);
    store<U32>(frame, 240, (frame + 144u));
    store<U32>(frame, 236, value4);
    store<U32>(frame, 232, (frame + 16u));
    store<U32>(frame, 208, (frame + 232u));
    recordwriters1040((frame + 208u), value8, (arg1 + 676u));
    word0 = copymemory(value7, value4, 104u);
    if (load<U8>(arg1, 896)) goto done26;
    store<U8>(arg1, 896, 1u);
done26:;
    value32 = load<U64>(arg1, 808);
    value9 = load<F32>(arg1, 792);
    value12 = load<F32>(arg1, 796);
    store<U64>(frame, 96, load<U64>(arg2, 56));
    store<U64>(frame, 88, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 80, load<U64>(arg2, 40));
    store<U64>(frame, 72, load<U64>(arg2, 32));
    store<U64>(value3, 0, load<U64>(arg2, 24));
    store<U64>(frame, 56, load<U64>(arg2, 16));
    value33 = load<U64>(arg2, 0);
    store<F32>(frame, 96, value12);
    store<F32>(frame, 92, value9);
    store<U64>(frame, 48, value32);
    store<U64>(frame, 40, value33);
    store<F32>(frame, 44, value12);
    store<F32>(frame, 40, value9);
    paths1043((arg1 + 912u), (frame + 40u));
    clientmem::popframe(frame, 256);
}

// 原函式 3928
void browserhooks3928(U32 input) {
    U32 value1 = 0, value2 = 0;
    value2 = load<U32>(5777132u, 0);
    if (value2 != 4294967295u) {
        value1 = load<U32>(5777104u, 0);
        if (value1) {
            store<U32>(value1, 196, load<U32>(5777100u, 0));
            goto done4;
        }
        if (load<U32>(clientmem::activehead, 0) != 5776904u) goto done4;
        input = load<U32>(5777100u, 0);
        store<U32>(clientmem::activehead, 0, input);
        goto done3;
    done4:;
        input = load<U32>(5777100u, 0);
    done3:;
        if (input) {
            store<U32>(input, 200, value1);
        }
        store<U64>(5777100u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(5777132u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(5777100u, 0)) goto done8;
    if (load<U32>(5777104u, 0)) goto done8;
    if (!(load<U32>(clientmem::activehead, 0) != 5776904u)) {
    done8:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 3963
void browserhooks3963(U32 input) {
    U32 value1 = 0, value2 = 0;
    value2 = load<U32>(5775796u, 0);
    if (value2 != 4294967295u) {
        value1 = load<U32>(5775768u, 0);
        if (value1) {
            store<U32>(value1, 196, load<U32>(5775764u, 0));
            goto done4;
        }
        if (load<U32>(clientmem::activehead, 0) != 5775568u) goto done4;
        input = load<U32>(5775764u, 0);
        store<U32>(clientmem::activehead, 0, input);
        goto done3;
    done4:;
        input = load<U32>(5775764u, 0);
    done3:;
        if (input) {
            store<U32>(input, 200, value1);
        }
        store<U64>(5775764u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(5775796u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(5775764u, 0)) goto done8;
    if (load<U32>(5775768u, 0)) goto done8;
    if (!(load<U32>(clientmem::activehead, 0) != 5775568u)) {
    done8:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 4018
void browserhooks4018(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg1, 4);
    value5 = load<U32>(arg2, 0);
    value6 = load<U32>(arg3, 0);
    if (!value6) goto done3;
    if (U32(load<U8>(value5, 0)) != 3u) goto done3;
    if (value6 <= 1u) {
        store<U8>(frame, 11, 0u);
        word0 = frame;
        goto done4;
    }
    arg2 = value6 - 1u;
    arg3 = 0u;
    arg1 = 1u;
    do {
        if (!U32(load<U8>((arg1 + value5), 0u))) goto done6;
        ++arg1;
        ++arg3;
        word0 = arg3;
    } while (word0 != arg2);
    arg3 = arg2;
done6:;
    if (!(arg3 >= 4294967280u)) {
        arg2 = value5 + 1u;
        if (arg3 >= 11u) {
            value7 = (arg3 + 16u) & 4294967280u;
            arg1 = newblock(value7);
            store<U32>(frame, 8, (value7 | 2147483648u));
            store<U32>(frame, 0, arg1);
            store<U32>(frame, 4, arg3);
            goto done8;
        }
        store<U8>(frame, 11, arg3);
        arg1 = frame;
        word0 = arg1;
        if (!arg3) goto done4;
    done8:;
        word0 = copymemory(arg1, arg2, arg3) + arg3;
    done4:;
        store<U8>(word0, 0, 0u);
        textview{value4, 120}.release();
        store<U64>(value4, 120, load<U64>(frame, 0));
        store<U32>(value4, 128, load<U32>(frame, 8));
    done3:;
        indirect2277(value4, value5, value6);
        clientmem::popframe(frame, 16);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 4027
void browserhooks4027(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest9;
    U32 value7 = 0, value8 = 0, word0, word1, word2;
    U32 copydest2;
    U32 copydest3;
    U32 copydest7;
    U32 copydest8;
    U32 word3;
    frame = clientmem::pushframe(80);
    value7 = load<U32>(input, 4);
    word0 = !textview{value7, 108}.size();
    if (!word0) goto branch3;
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    word0 = value7;
    word1 = frame + 32u;
    word2 = 48u;
    word3 = load<U32>(value7, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    input = load<U32>(frame, 40);
    word0 = input;
    value4 = load<U32>(frame, 36);
    value3 = value4 + 41u;
    if (word0 >= value3) {
        value2 = load<U32>(frame, 44);
        goto done5;
    }
    value2 = input ? (input << 1) : 64u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value3);
    value5 = load<U32>(frame, 44);
    value2 = allocblock(input);
    copydest = copymemory(value2, value5, value4);
    freeblock(value5);
    store<U32>(frame, 44, copydest);
    store<U32>(frame, 40, input);
done5:;
    input = value2 + value4;
    store<U64>(input, 0, load<U64>(420808u, 0));
    store<U8>(input, 40, U32(load<U8>(420848u, 0)));
    store<U64>(input, 32, load<U64>(420840u, 0));
    store<U64>(input, 24, load<U64>(420832u, 0));
    store<U64>(input, 16, load<U64>(420824u, 0));
    store<U64>(input, 8, load<U64>(420816u, 0));
    store<U32>(frame, 36, value3);
    strings610((frame + 48u), 399519u);
    if (load<U8>(frame, 60)) {
        word0 = load<U32>(frame, 48);
        input = load<U8>(frame, 59);
        value2 = S32(S8(input)) < 0;
        value4 = value2 ? word0 : (frame + 48u);
        word0 = load<U32>(frame, 52);
        value5 = value2 ? word0 : input;
        if (value5) {
            value3 = value4 + value5;
            value2 = 0u;
            input = value4;
            do {
                ++value2;
                if (!load<U8>(input, 0)) {
                    if (load<U32>(frame, 32)) {
                        store<U32>(frame, 32, 0u);
                    }
                    value3 = load<U32>(frame, 40);
                    word0 = value3;
                    value6 = load<U32>(frame, 36);
                    input = value6 + value2;
                    word1 = input;
                    if (word0 >= word1) {
                        word0 = load<U32>(frame, 44) + value6;
                        word0 = copymemory(word0, value4, value2);
                        goto done8;
                    }
                    value3 = value3 ? (value3 << 1) : 64u;
                    do {
                        value5 = value3;
                        value3 = value5 << 1;
                    } while (input > value5);
                    value3 = load<U32>(frame, 44);
                    word0 = allocblock(value5);
                    copydest2 = copymemory(word0, value3, value6);
                    freeblock(value3);
                    store<U32>(frame, 44, copydest2);
                    store<U32>(frame, 40, value5);
                    word0 = copymemory((value6 + copydest2), value4, value2);
                    goto done8;
                }
                ++input;
                word0 = input;
            } while (word0 != value3);
        }
        if (load<U32>(frame, 32)) {
            store<U32>(frame, 32, 0u);
        }
        input = load<U32>(frame, 40);
        word0 = input;
        value6 = load<U32>(frame, 36);
        value3 = value6 + value5;
        if (word0 >= value3) {
            value2 = load<U32>(frame, 44);
            goto done17;
        }
        value2 = input ? (input << 1) : 64u;
        do {
            input = value2;
            value2 = input << 1;
        } while (input < value3);
        value8 = load<U32>(frame, 44);
        value2 = allocblock(input);
        copydest3 = copymemory(value2, value8, value6);
        freeblock(value8);
        store<U32>(frame, 44, copydest3);
        store<U32>(frame, 40, input);
    done17:;
        word0 = copymemory((value2 + value6), value4, value5);
        store<U32>(frame, 36, value3);
        if (load<U32>(frame, 32)) {
            store<U32>(frame, 32, 0u);
        }
        value2 = load<U32>(frame, 40);
        word0 = value2;
        input = value3 + 1u;
        word1 = input;
        if (word0 >= word1) {
            value4 = load<U32>(frame, 44);
            goto done21;
        }
        value4 = value2 ? (value2 << 1) : 64u;
        do {
            value2 = value4;
            value4 = value2 << 1;
        } while (input > value2);
        value5 = load<U32>(frame, 44);
        value4 = allocblock(value2);
        copydest4 = copymemory(value4, value5, value3);
        freeblock(value5);
        store<U32>(frame, 44, copydest4);
        store<U32>(frame, 40, value2);
    done21:;
        store<U8>((value3 + value4), 0u, 0u);
        goto done8;
    }
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value3 = load<U32>(frame, 36);
    input = value3 + 1u;
    word1 = input;
    if (word0 >= word1) {
        value4 = load<U32>(frame, 44);
        goto done25;
    }
    value4 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value4;
        value4 = value2 << 1;
    } while (input > value2);
    value5 = load<U32>(frame, 44);
    value4 = allocblock(value2);
    copydest5 = copymemory(value4, value5, value3);
    freeblock(value5);
    store<U32>(frame, 44, copydest5);
    store<U32>(frame, 40, value2);
done25:;
    store<U8>((value3 + value4), 0u, 0u);
done8:;
    store<U32>(frame, 36, input);
    if (!load<U8>(frame, 60)) goto done28;
    textview{frame, 48}.release();
done28:;
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    input = load<U32>(frame, 40);
    word0 = input;
    value3 = load<U32>(frame, 36);
    value4 = value3 + 41u;
    if (word0 >= value4) {
        value2 = load<U32>(frame, 44);
        goto done30;
    }
    value2 = input ? (input << 1) : 64u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value4);
    value5 = load<U32>(frame, 44);
    value2 = allocblock(input);
    copydest6 = copymemory(value2, value5, value3);
    freeblock(value5);
    store<U32>(frame, 44, copydest6);
    store<U32>(frame, 40, input);
done30:;
    input = value2 + value3;
    store<U64>(input, 0, load<U64>(420808u, 0));
    store<U8>(input, 40, U32(load<U8>(420848u, 0)));
    store<U64>(input, 32, load<U64>(420840u, 0));
    store<U64>(input, 24, load<U64>(420832u, 0));
    store<U64>(input, 16, load<U64>(420824u, 0));
    store<U64>(input, 8, load<U64>(420816u, 0));
    store<U32>(frame, 36, value4);
    store<U32>(frame, 68, value2);
    store<U32>(frame, 64, value4);
    if (!load<U8>(value7, 232)) goto done33;
    store<U32>(frame, 0, load<U32>(value7, 128));
    if (!browserint(4613491u, 303300u, frame)) goto done33;
    store<U8>(frame, 60, 0u);
    store<U32>(frame, 52, value4);
    store<U32>(frame, 48, value2);
    store<U32>(frame, 56, (value7 + 120u));
    store<U32>(frame, 72, 4518000u);
    input = frame + 72u;
    word0 = input;
    word1 = 1120u;
    value2 = frame + 48u;
    word2 = value2;
    word3 = load<U32>(input, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 48, value7);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 52, (frame + 68u));
    store<U32>(frame, 72, 4430384u);
    word0 = input;
    word1 = value2;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done33:;
    goto done2;
branch3:;
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    word0 = value7;
    word1 = frame + 32u;
    word2 = 49u;
    word3 = load<U32>(value7, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    word0 = load<U32>(value7, 108);
    input = load<U8>(value7, 119);
    value2 = S32(S8(input)) < 0;
    value5 = value2 ? word0 : (value7 + 108u);
    word0 = load<U32>(value7, 112);
    value4 = value2 ? word0 : input;
    if (value4) {
        value3 = value4 + value5;
        value2 = 0u;
        input = value5;
        do {
            ++value2;
            if (!load<U8>(input, 0)) {
                if (load<U32>(frame, 32)) {
                    store<U32>(frame, 32, 0u);
                }
                input = load<U32>(frame, 40);
                word0 = input;
                value6 = load<U32>(frame, 36);
                value4 = value6 + value2;
                if (word0 >= value4) {
                    word0 = load<U32>(frame, 44) + value6;
                    word0 = copymemory(word0, value5, value2);
                    goto done34;
                }
                value3 = input ? (input << 1) : 64u;
                do {
                    input = value3;
                    value3 = input << 1;
                } while (input < value4);
                value3 = load<U32>(frame, 44);
                word0 = allocblock(input);
                copydest7 = copymemory(word0, value3, value6);
                freeblock(value3);
                store<U32>(frame, 44, copydest7);
                store<U32>(frame, 40, input);
                word0 = copymemory((value6 + copydest7), value5, value2);
                goto done34;
            }
            ++input;
            word0 = input;
        } while (word0 != value3);
    }
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    input = load<U32>(frame, 40);
    word0 = input;
    value6 = load<U32>(frame, 36);
    value3 = value6 + value4;
    if (word0 >= value3) {
        value2 = load<U32>(frame, 44);
        goto done42;
    }
    value2 = input ? (input << 1) : 64u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value3);
    value8 = load<U32>(frame, 44);
    value2 = allocblock(input);
    copydest8 = copymemory(value2, value8, value6);
    freeblock(value8);
    store<U32>(frame, 44, copydest8);
    store<U32>(frame, 40, input);
done42:;
    word0 = copymemory((value2 + value6), value5, value4);
    store<U32>(frame, 36, value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    input = load<U32>(frame, 40);
    word0 = input;
    value4 = value3 + 1u;
    if (word0 >= value4) {
        value2 = load<U32>(frame, 44);
        goto done46;
    }
    value2 = input ? (input << 1) : 64u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value4);
    value5 = load<U32>(frame, 44);
    value2 = allocblock(input);
    copydest9 = copymemory(value2, value5, value3);
    freeblock(value5);
    store<U32>(frame, 44, copydest9);
    store<U32>(frame, 40, input);
done46:;
    store<U8>((value2 + value3), 0u, 0u);
done34:;
    store<U32>(frame, 36, value4);
    input = load<U32>(frame, 44);
    store<U32>(frame, 68, input);
    store<U32>(frame, 64, value4);
    if (!load<U8>(value7, 232)) goto done49;
    store<U32>(frame, 16, load<U32>(value7, 128));
    if (!(browserint(4613491u, 303300u, (frame + 16u)))) goto done49;
    store<U8>(frame, 60, 0u);
    store<U32>(frame, 52, value4);
    store<U32>(frame, 48, input);
    store<U32>(frame, 56, (value7 + 120u));
    store<U32>(frame, 72, 4518000u);
    input = frame + 72u;
    word0 = input;
    word1 = 1120u;
    value2 = frame + 48u;
    word2 = value2;
    word3 = load<U32>(input, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 48, value7);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 52, (frame + 68u));
    store<U32>(frame, 72, 4430384u);
    word0 = input;
    word1 = value2;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done49:;
done2:;
    store<U32>(frame, 36, 0u);
    freeblock(load<U32>(frame, 44));
    if (load<U32>(value7, 104) != 1u) goto done50;
    store<U32>(value7, 104, 2u);
    input = load<U32>(value7, 24);
    word0 = input;
    if (!word0) goto done50;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done50:;
    clientmem::popframe(frame, 80);
}

// 原函式 5084
void browserhooks5084(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    arg1 = clientmem::pushframe(16);
    word0 = load<U32>(arg2, 0);
    value2 = load<U32>(word0, 128);
    word0 = load<U32>(arg2, 4);
    value3 = load<U32>(word0, 0);
    word1 = load<U32>(arg2, 8);
    store<U32>(arg1, 8, load<U32>(word1, 0));
    store<U32>(arg1, 4, value3);
    store<U32>(arg1, 0, value2);
    word0 = browserint(4613535u, 303302u, arg1);
    clientmem::popframe(arg1, 16);
}

// 原函式 5110
void browserhooks5110(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 32, arg3);
    store<U32>(frame, 36, arg2);
    if (!load<U8>(arg1, 232)) goto done2;
    store<U32>(frame, 0, load<U32>(arg1, 128));
    if (!browserint(4613491u, 303300u, frame)) goto done2;
    store<U8>(frame, 28, 0u);
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, arg2);
    store<U32>(frame, 24, (arg1 + 120u));
    store<U32>(frame, 40, 4518000u);
    arg2 = frame + 40u;
    word0 = arg2;
    word1 = 1120u;
    arg3 = frame + 16u;
    word2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 16, arg1);
    store<U32>(frame, 24, (frame + 32u));
    store<U32>(frame, 20, (frame + 36u));
    store<U32>(frame, 40, 4430384u);
    word0 = arg2;
    word1 = arg3;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 5113
void browserhooks5113(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(96);
    if (!load<U8>(5402654u, 0)) {
        store<U32>(frame, 0, 0u);
        value3 = browserint(4616628u, 303300u, frame);
        store<U8>(5402654u, 0, 1u);
        value3 = value3 != 0u;
        store<U8>(5402653u, 0, value3);
        goto done2;
    }
    value3 = U32(load<U8>(5402653u, 0));
done2:;
    store<U32>(frame, 48, 0u);
    store<U64>(frame, 40, 0ull);
    word0 = appendcstring((frame + 40u), ((value3 & 255u) ? 423634u : 423628u));
    word0 = appendcstring(word0, arg2);
    value4 = appendcstring(word0, 421387u);
    word0 = load<U32>(value4, 0);
    word2 = S32(load<S8>(value4, 11)) < 0;
    value3 = word2 ? word0 : value4;
    arg2 = arg1 + 128u;
    if (load<U8>(arg1, 232)) {
        word0 = browserhooks903(arg2);
        store<U8>(arg1, 232, 0u);
    }
    word0 = browserhooks2424(arg2, value3);
    store<U8>(arg1, 232, 1u);
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, 4556876u);
    store<U32>(frame, 32, (frame + 16u));
    store<U32>(frame, 60, arg1);
    store<U32>(frame, 56, 4556876u);
    arg2 = frame + 56u;
    store<U32>(frame, 72, arg2);
    indirect570(arg2, (arg1 + 136u));
    value3 = load<U32>(frame, 72);
    if (arg2 == value3) {
        value3 = frame + 56u;
        word0 = load<U32>(frame, 56) + 16u;
        goto done6;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done6:;
        arg2 = word0;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value3 = load<U32>(frame, 32);
    word0 = value3;
    if (word0 == (frame + 16u)) {
        value3 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done9;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done9:;
        arg2 = word0;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, 4556912u);
    store<U32>(frame, 32, (frame + 16u));
    store<U32>(frame, 60, arg1);
    store<U32>(frame, 56, 4556912u);
    value3 = frame + 56u;
    store<U32>(frame, 72, value3);
    arg2 = arg1 + 160u;
    if (value3 != arg2) {
        if (arg2 == load<U32>(arg1, 176)) {
            value3 = frame + 80u;
            value5 = frame + 56u;
            store<U32>(value3, 4, load<U32>(value5, 4));
            store<U32>(value3, 0, 4556912u);
            store<U32>(frame, 72, 0u);
            word0 = arg2;
            word1 = value5;
            word2 = load<U32>(arg1, 160);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value6 = load<U32>(arg1, 176);
            word0 = value6;
            word1 = load<U32>(value6, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg1, 176, 0u);
            store<U32>(frame, 72, value5);
            word0 = value3;
            word1 = arg2;
            word2 = load<U32>(frame, 80);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            word0 = value3;
            word1 = load<U32>(frame, 80);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg1, 176, arg2);
            value3 = load<U32>(frame, 72);
            goto done15;
        }
        store<U32>(arg2, 4, load<U32>(frame, 60));
        store<U32>(arg2, 0, 4556912u);
        value3 = load<U32>(arg1, 176);
        store<U32>(frame, 72, value3);
        store<U32>(arg1, 176, arg2);
    done15:;
        if (value3 != (frame + 56u)) goto done13;
        word0 = load<U32>(frame, 56);
        goto done14;
    }
    word0 = 4556912u;
done14:;
    arg2 = word0 + 16u;
    value3 = frame + 56u;
    goto done12;
done13:;
    if (value3) {
        arg2 = load<U32>(value3, 0) + 20u;
    done12:;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value3 = load<U32>(frame, 32);
    word0 = value3;
    if (word0 == (frame + 16u)) {
        value3 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done18;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done18:;
        arg2 = word0;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, 4557028u);
    store<U32>(frame, 32, (frame + 16u));
    store<U32>(frame, 60, arg1);
    store<U32>(frame, 56, 4557028u);
    arg2 = frame + 56u;
    store<U32>(frame, 72, arg2);
    indirect570(arg2, (arg1 + 184u));
    value3 = load<U32>(frame, 72);
    if (arg2 == value3) {
        value3 = frame + 56u;
        word0 = load<U32>(frame, 56) + 16u;
        goto done21;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done21:;
        arg2 = word0;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value3 = load<U32>(frame, 32);
    word0 = value3;
    if (word0 == (frame + 16u)) {
        value3 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done24;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done24:;
        arg2 = word0;
        word0 = value3;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, 4557064u);
    store<U32>(frame, 32, (frame + 16u));
    store<U32>(frame, 60, arg1);
    store<U32>(frame, 56, 4557064u);
    arg2 = frame + 56u;
    store<U32>(frame, 72, arg2);
    indirect570(arg2, (arg1 + 208u));
    arg1 = load<U32>(frame, 72);
    if (arg2 == arg1) {
        arg1 = frame + 56u;
        word0 = load<U32>(frame, 56) + 16u;
        goto done27;
    }
    if (arg1) {
        word0 = load<U32>(arg1, 0) + 20u;
    done27:;
        arg2 = word0;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(frame, 32);
    word0 = arg1;
    if (word0 == (frame + 16u)) {
        arg1 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done30;
    }
    if (arg1) {
        word0 = load<U32>(arg1, 0) + 20u;
    done30:;
        arg2 = word0;
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{value4}.release();
    clientmem::popframe(frame, 96);
}

// 原函式 5130
void browserhooks5130(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value9 = 0, value10 = 0, word0, word1, word2, word3;
    value4 = load<U32>(arg1, 140);
    if (!value4) goto done2;
    value3 = load<U32>(arg1, 148);
    value4 = value3 + (value4 << 2);
    do {
        word0 = load<U32>(value3, 0);
        if (!(load<U32>(word0, 104) != 2u)) goto branch4;
        value3 = value3 + 4u;
        word1 = value3;
    } while (value4 != word1);
    goto done2;
branch4:;
    indirect1513(arg1);
    value8 = load<U32>(arg1, 148);
    value6 = load<U32>(arg1, 140);
    value4 = load<U32>(arg1, 136);
    value3 = value4;
    word0 = value3;
    do {
        value3 = urem((value3 + 1u), value6);
        word2 = value3;
        if ((value5 & 1u) & U32(value4 == word2)) goto done5;
        value5 = 1u;
        value7 = load<U32>((value8 + (value3 << 2)), 0u);
        word0 = value7;
    } while (load<U32>(word0, 104) != 2u);
    store<U32>(arg1, 136, value3);
    word0 = value7;
    word1 = arg2;
    word2 = arg3;
    word3 = load<U32>(value7, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done5:;
    indirect1224(arg1);
    return;
done2:;
    value4 = load<U32>(arg1, 168);
    word0 = value4;
    value10 = load<U32>(arg1, 164);
    value7 = value10 + 1u;
    if (word0 >= value7) {
        value9 = load<U32>(arg1, 172);
        goto done7;
    }
    value5 = value4 ? (value4 << 1) : 5u;
    do {
        value4 = value5;
        value5 = value4 << 1;
    } while (value4 < value7);
    value8 = load<U32>(arg1, 172);
    value9 = allocblock((value4 * 12u));
    if (value10) {
        value5 = 0u;
        do {
            value6 = value5 * 12u;
            value3 = value9 + value6;
            value6 = value6 + value8;
            store<U64>(value3, 0, load<U64>(value6, 0));
            store<U32>(value3, 8, load<U32>(value6, 8));
            store<U64>(value6, 0, 0ull);
            store<U32>(value6, 8, 0u);
            ++value5;
            word0 = value5;
        } while (word0 < load<U32>(arg1, 164));
    }
    freeblock(value8);
    store<U32>(arg1, 172, value9);
    store<U32>(arg1, 168, value4);
done7:;
    if (arg3 < 4294967280u) {
        value3 = value9 + (value10 * 12u);
        if (arg3 >= 11u) {
            value5 = (arg3 + 16u) & 4294967280u;
            allocatedblock = newblock(value5);
            store<U32>(value3, 8, (value5 | 2147483648u));
            store<U32>(value3, 0, allocatedblock);
            store<U32>(value3, 4, arg3);
            value3 = allocatedblock;
            goto done14;
        }
        store<U8>(value3, 11, arg3);
        if (!arg3) goto done13;
    done14:;
        value6 = arg2 + arg3;
        value4 = value6 + (arg2 ^ 4294967295u);
        arg3 = arg3 & 7u;
        if (arg3) {
            value5 = 0u;
            do {
                store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
                ++value3;
                ++arg2;
                ++value5;
                word0 = value5;
            } while (word0 != arg3);
        }
        if (value4 < 7u) goto done13;
        do {
            store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
            store<U8>(value3, 1, U32(load<U8>(arg2, 1)));
            store<U8>(value3, 2, U32(load<U8>(arg2, 2)));
            store<U8>(value3, 3, U32(load<U8>(arg2, 3)));
            store<U8>(value3, 4, U32(load<U8>(arg2, 4)));
            store<U8>(value3, 5, U32(load<U8>(arg2, 5)));
            store<U8>(value3, 6, U32(load<U8>(arg2, 6)));
            store<U8>(value3, 7, U32(load<U8>(arg2, 7)));
            value3 = value3 + 8u;
            arg2 = arg2 + 8u;
            word0 = arg2;
        } while (word0 != value6);
    done13:;
        store<U8>(value3, 0, 0u);
        store<U32>(arg1, 164, value7);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5172
void browserhooks5172(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word3;
    arg1 = clientmem::pushframe(80);
    if (!load<U8>(arg2, 24)) goto done2;
    store<U32>(arg1, 40, load<U32>(arg2, 8));
    store<U64>(arg1, 32, load<U64>(arg2, 0));
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 8, 0u);
    store<U32>(arg1, 52, load<U32>(arg2, 20));
    store<U64>(arg1, 44, load<U64>(arg2, 12));
    store<U64>(arg2, 12, 0ull);
    store<U32>(arg2, 20, 0u);
    store<U8>(arg1, 56, 1u);
    store<U32>(arg1, 16, 0u);
    value2 = U32(load<S8>(arg1, 43));
    arg2 = load<U32>(arg1, 36);
    value3 = load<U32>(arg1, 32);
    if (browserint(4642654u, 303300u, (arg1 + 16u))) {
        recordwriters381(383869u, 0u);
        goto done3;
    }
    store<U32>(arg1, 72, 0u);
    store<U64>(arg1, 64, 0ull);
    value4 = arg1 + 64u;
    word1 = arg2;
    arg2 = S32(value2) < 0;
    value5 = arg2 ? word1 : (value2 & 255u);
    reservetext(value4, (value5 + 52u));
    word1 = appendcstring(value4, 418310u);
    arg2 = appendtextbytes(word1, (arg2 ? value3 : (arg1 + 32u)), value5);
    word1 = load<U32>(arg2, 0);
    word3 = S32(load<S8>(arg2, 11)) < 0;
    store<U32>(arg1, 0, (word3 ? word1 : arg2));
    word0 = browserint(4642783u, 4609864u, arg1);
    textview{arg2}.release();
done3:;
    textview{arg1, 44}.release();
    if (S32(value2) >= 0) goto done2;
    freeblock(value3);
done2:;
    clientmem::popframe(arg1, 80);
}

// 原函式 5240
void browserhooks5240(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    input = load<U32>(input, 628);
    if (input != 4294967295u) {
        store<U32>(frame, 0, input);
        word0 = browserint(4620727u, 303300u, frame);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 5241
void browserhooks5241(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    input = load<U32>(input, 628);
    if (input != 4294967295u) {
        store<U32>(frame, 0, input);
        word0 = browserint(4620695u, 303300u, frame);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 5242
void browserhooks5242(U32 input) {
    U32 frame = 0, value2 = 0, word0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(input, 628);
    if (value2 != 4294967295u) {
        store<U32>(frame, 0, value2);
        word0 = browserint(4621882u, 303300u, frame);
        store<U32>(input, 628, 4294967295u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 5274
void browserhooks5274(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, decimal1;
    F64 decimal2, decimal0;
    F64 minimum;
    F64 minimum2;
    F64 minimum4;
    F64 minimum5;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 value29 = 0, value30 = 0, real0, real1, real2, real3;
    F32 minimum3;
    U64 value31 = 0, value32 = 0;
    frame = clientmem::pushframe(496);
    word0 = load<U32>(arg1, 4);
    if (word0 <= (load<U32>(arg1, 448) + 1u)) {
        indirect1525();
        goto done2;
    }
    value2 = load<U32>(arg2, 24);
    value4 = value2;
    store<U64>(frame, 488, load<U64>(value4, 16));
    store<U64>(frame, 480, load<U64>(value2, 8));
    store<U64>(frame, 472, load<U64>(value2, 0));
    value17 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 0);
    store<U8>(value2, 48, 1u);
    value20 = load<F32>(value4, 16);
    value19 = value20 * 0.0f;
    value21 = load<F32>(value2, 0);
    value22 = load<F32>(value2, 8);
    value26 = value22 * 0.0f;
    store<F32>(value2, 0, (value19 + ((value18 * value21) + value26)));
    value27 = load<F32>(value2, 20);
    value24 = value27 * 0.0f;
    real2 = value18;
    value18 = load<F32>(value2, 4);
    value25 = load<F32>(value2, 12);
    value23 = value25 * 0.0f;
    store<F32>(value2, 4, (value24 + ((real2 * value18) + value23)));
    real1 = value19;
    value19 = value21 * 0.0f;
    store<F32>(value2, 8, (real1 + (value19 + (value17 * value22))));
    value18 = value18 * 0.0f;
    store<F32>(value2, 12, (value24 + (value18 + (value17 * value25))));
    store<F32>(value4, 16, (value20 + (value19 + value26)));
    store<F32>(value2, 20, (value27 + (value18 + value23)));
    value12 = load<F64>(value2, 168);
    value14 = value12 * 0.3;
    minimum = __builtin_wasm_min_f64(value14, 1.0);
    value14 = U32(value14 < 0.0) ? 0.0 : minimum;
    store<F64>(value2, 168, value14);
    setopacity(load<U32>(value2, 228), F32(value14));
    store<U8>(frame, 22, 255u);
    store<U8>(frame, 466, 255u);
    store<U16>(frame, 464, 65535u);
    store<U16>(frame, 20, 65535u);
    setfillcolor(value2, (frame + 20u));
    value4 = owners382((arg1 + 16u));
    word0 = value4;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value2);
        word0 = load<U32>(value2, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 404)));
    }
    minimum2 = __builtin_wasm_min_f64(value12, 1.0);
    value12 = U32(value12 < 0.0) ? 0.0 : minimum2;
    store<F64>(value2, 168, value12);
    setopacity(load<U32>(value2, 228), F32(value12));
    value17 = load<F32>(arg1, 452);
    value7 = load<U32>(arg1, 12);
    value5 = load<U32>(arg1, 448);
    value8 = value5 + 1u;
    value31 = load<U64>((value7 + (value8 << 3)), 0u);
    real0 = value17 * __builtin_bit_cast(F32, U32(value31));
    value18 = 1.0f - value17;
    value32 = load<U64>((value7 + (value5 << 3)), 0u);
    value26 = real0 + (value18 * __builtin_bit_cast(F32, U32(value32)));
    real0 = value18 * (__builtin_bit_cast(F32, (U32((value32 >> (32ull & 63))))));
    value27 = real0 + (value17 * (__builtin_bit_cast(F32, (U32((value31 >> (32ull & 63)))))));
    if (!load<U8>(arg1, 464)) goto done5;
    value31 = load<U64>(arg1, 456);
    if (value31 == 18446744073709551615ull) {
        if (!load<U8>(5774001u, 0)) goto done8;
        value19 = F32(S32(load<U32>(5773976u, 0)));
        real0 = F32(S32(load<U32>(5773980u, 0)));
        goto done6;
    }
    value6 = load<U32>(5438160u, 0);
    word0 = value6;
    if (!word0) goto done8;
    value4 = load<U32>(5438168u, 0);
    value4 = value4 ? value4 : 5438176u;
    value6 = value4 + (value6 * 48u);
    do {
        if (load<U64>(value4, 0) == value31) goto done7;
        value4 = value4 + 48u;
        word0 = value4;
    } while (word0 != value6);
done8:;
    store<U8>(arg1, 464, 0u);
    goto done5;
done7:;
    value19 = load<F32>(value4, 8);
    real0 = load<F32>(value4, 12);
done6:;
    value22 = real0;
    value16 = 1.0;
    value4 = U32(S32(value5) > 1) ? value5 : 1u;
    value5 = value4 - 1u;
    if (value5 > value8) goto done5;
    value24 = load<F32>(value2, 0);
    value21 = load<F32>(value2, 16);
    value17 = value21 * -0.0f;
    value25 = load<F32>(value2, 4);
    value23 = load<F32>(value2, 12);
    value28 = load<F32>(value2, 20);
    value18 = value28 * -0.0f;
    value30 = value23 + value18;
    value18 = value25 + value18;
    value29 = load<F32>(value2, 8);
    value20 = 1.0f / ((value21 * ((value25 * 0.0f) + (value23 * -0.0f))) + ((value24 * value30) - (value18 * value29)));
    value24 = ((value22 * ((value24 + value17) * value20)) - ((value20 * value18) * value19)) - (((value24 * value28) - (value25 * value21)) * value20);
    value25 = (((value29 * value28) - (value23 * value21)) * value20) + (((value30 * value20) * value19) - (value22 * (value20 * (value29 + value17))));
    value12 = F64(load<F32>(arg1, 1108)) * 1.5;
    value6 = load<U32>(arg1, 4);
    value9 = U32(U32(U32(value4 < value6) ? value6 : value4) - 1u);
    value14 = F64(value27);
    value15 = F64(value26);
    value6 = 0u;
    value20 = 0.0f;
    do {
        value4 = value5;
        word1 = value4;
        if (!(value9 != word1)) goto branch12;
        value5 = value4 + 1u;
        value31 = load<U64>((value7 + (value5 << 3)), 0u);
        real0 = __builtin_bit_cast(F32, U32(value31));
        value32 = load<U64>((value7 + (value4 << 3)), 0u);
        value21 = __builtin_bit_cast(F32, U32(value32));
        value22 = real0 - value21;
        value13 = F64(value22);
        decimal0 = value13 * value13;
        real1 = __builtin_bit_cast(F32, (U32((value31 >> (32ull & 63)))));
        value23 = __builtin_bit_cast(F32, (U32((value32 >> (32ull & 63)))));
        value28 = real1 - value23;
        value13 = F64(value28);
        value19 = F32((__builtin_sqrt((decimal0 + (value13 * value13)))));
        if (value19 < 1.1920928955078125e-07f) {
            value29 = 1.0f;
            real0 = 0.0f;
            goto done13;
        }
        value29 = value22 / value19;
        real0 = value28 / value19;
    done13:;
        value19 = (((value25 - value21) * value29) + ((value24 - value23) * real0)) / value19;
        minimum3 = __builtin_wasm_min_f32(value19, 1.0f);
        value19 = U32(value19 < 0.0f) ? 0.0f : minimum3;
        value21 = (value22 * value19) + value21;
        value13 = F64((value21 - value25));
        decimal1 = value13 * value13;
        value22 = (value28 * value19) + value23;
        value13 = F64((value22 - value24));
        value23 = F32((__builtin_sqrt((decimal1 + (value13 * value13)))));
        if (value12 < F64(value23)) goto done15;
        value13 = value15 - F64(value21);
        decimal0 = value13 * value13;
        value13 = value14 - F64(value22);
        if ((__builtin_sqrt((decimal0 + (value13 * value13)))) > value12) goto done15;
        value10 = value6;
        value6 = 1u;
        if (value10) {
            value13 = F64((value20 - value25));
            decimal1 = value13 * value13;
            value13 = F64((value17 - value24));
            if (!U32(value23 < (F32((__builtin_sqrt((decimal1 + (value13 * value13)))))))) goto done15;
        }
        value18 = value19;
        value11 = value4;
        value20 = value21;
        value17 = value22;
    done15:;
    } while (value5 <= value8);
branch12:;
    if (!value6) goto done5;
    store<F32>(arg1, 452, value18);
    store<U32>(arg1, 448, value11);
done5:;
    value12 = F64(load<F32>(arg1, 1104));
    decimal2 = load<F64>(arg2, 16) * -0.013388613078852581;
    value14 = expmone(decimal2);
    minimum4 = __builtin_wasm_min_f64((-value14), 1.0);
    value15 = U32(value14 > 0.0) ? 0.0 : minimum4;
    value14 = ((value16 - value12) * value15) + value12;
    if (!U32(value15 > 0.0)) goto done17;
    if (value12 != value14) goto done17;
    value14 = nextfloat(value12, value16);
done17:;
    value17 = F32(value14);
    store<F32>(arg1, 1104, value17);
    value4 = U32(load<U8>(arg1, 445));
    decimal0 = F64(U32(load<U8>(arg1, 446))) / 255.0;
    value12 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done18;
    }
    word0 = 0u;
done18:;
    arg2 = word0;
    value18 = load<F32>(arg1, 1108);
    value5 = U32(load<U8>(arg1, 444));
    store<U8>(frame, 18, arg2);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U8>(word0, 456, word1);
    word0 = frame;
    value12 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value12 = values379(((value12 * value12) * 255.0));
    if (U32(value12 < 4294967296.0) & U32(value12 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value12);
        goto done22;
    }
    word1 = 0u;
done22:;
    store<U8>(word0, 457, word1);
    store<U8>(frame, 458, arg2);
    store<U16>(frame, 16, U32(load<U16>(frame, 456)));
    setfillcolor(value2, (frame + 16u));
    beginpath(load<U32>(value2, 228));
    applytransform(value2);
    word0 = load<U32>(value2, 228);
    minimum5 = __builtin_wasm_min_f64(F64(value17), 1.0);
    value12 = U32(value17 < 0.0f) ? 0.0 : minimum5;
    value17 = (value18 * (F32(((1.0 - value12) + (value12 * 1.2999999523162842))))) * 0.5f;
    arcpath(word0, value26, value27, value17, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(value2, 228));
    store<U8>(frame, 14, U32(load<U8>(arg1, 446)));
    store<U16>(frame, 12, U32(load<U16>(arg1, 444)));
    setfillcolor(value2, (frame + 12u));
    beginpath(load<U32>(value2, 228));
    applytransform(value2);
    arcpath(load<U32>(value2, 228), value26, value27, (value17 * 0.75f), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(value2, 228));
    if (load<U8>(5775561u, 0)) {
        value4 = U32(load<U8>(5775560u, 0));
        goto done24;
    }
    store<U32>(frame, 0, 0u);
    arg2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value4 = arg2 != 0u;
    store<U8>(5775560u, 0, value4);
done24:;
    if (!(value4 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done26;
        if (load<U8>(5775537u, 0)) goto done26;
    }
    value12 = F64(load<F32>(arg1, 1108));
    value17 = F32(((value12 + value12) * 0.5));
done26:;
    arg2 = frame + 24u;
    owners1058(arg2, value2, value26, value27, value17);
    store<U8>((arg1 + 1100u), 0u, 1u);
    value4 = arg1 + 472u;
    owners426(value4, arg2);
    if (!load<U8>(frame, 452)) goto done28;
    arg2 = load<U32>(frame, 448);
    if (arg2 == 4294967295u) goto done28;
    releasepathid(arg2);
    store<U32>(frame, 448, 4294967295u);
done28:;
    if (!load<U8>(frame, 444)) goto done29;
    arg2 = load<U32>(frame, 436);
    if (!arg2) goto done29;
    value5 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value5 - 1u));
    if (value5 != 1u) goto done29;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done29:;
    if (!(U32(load<U8>(frame, 412)) & 1u)) goto done30;
    arg2 = load<U32>(frame, 404);
    if (!arg2) goto done30;
    freeblock(arg2);
done30:;
    if (!(U32(load<U8>(frame, 336)) & 1u)) goto done31;
    arg2 = load<U32>(frame, 328);
    if (!arg2) goto done31;
    freeblock(arg2);
done31:;
    if (!(U32(load<U8>(frame, 292)) & 1u)) goto done32;
    arg2 = load<U32>(frame, 284);
    if (!arg2) goto done32;
    freeblock(arg2);
done32:;
    firstpointer((frame + 24u), value4);
    arg2 = load<U32>(frame, 32);
    if (!load<U32>(frame, 24)) goto done33;
    store<U64>(arg1, 456, (load<U64>((arg2 ? arg2 : (frame + 40u)), 0u)));
    if (load<U8>(arg1, 464)) goto done33;
    store<U8>(arg1, 464, 1u);
done33:;
    freeblock(arg2);
    arg2 = load<U32>(arg1, 4);
    if (arg2 > (load<U32>(arg1, 448) + 2u)) goto done34;
    if (!U32(F64(load<F32>(arg1, 452)) > 0.99)) goto done34;
    real0 = load<F32>(5736328u, 0);
    real1 = load<F32>(5736312u, 0);
    real2 = load<F32>(value2, 16);
    real3 = load<F32>(value2, 0);
    arg2 = (load<U32>(arg1, 12) + (arg2 << 3)) - 8u;
    value17 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 4);
    value20 = real2 + ((real3 * value17) + (value18 * load<F32>(value2, 8)));
    real2 = load<F32>(value2, 20);
    real3 = load<F32>(value2, 4) * value17;
    value17 = real2 + (real3 + (value18 * load<F32>(value2, 12)));
    value18 = real0 + ((real1 * value20) + (value17 * load<F32>(5736320u, 0)));
    real0 = load<F32>(5736324u, 0);
    real1 = load<F32>(5736308u, 0) * value20;
    value17 = real0 + (real1 + (load<F32>(5736316u, 0) * value17));
    value4 = 0u;
    do {
        word0 = load<U32>(5736332u, 0) + 48u;
        arg2 = owners628(word0);
        store<F32>(arg2, 0, (value17 + load<F32>(arg2, 0)));
        store<F32>(arg2, 4, (value18 + load<F32>(arg2, 4)));
        store<F32>(arg2, 12, (load<F32>(arg2, 12) + 0.0f));
        store<F32>(arg2, 16, (load<F32>(arg2, 16) + 0.0f));
        store<U16>(arg2, 8, U32(load<U16>(arg1, 444)));
        store<U8>(arg2, 10, U32(load<U8>(arg1, 446)));
        ++value4;
        word0 = value4;
    } while (word0 != 20u);
    indirect1525();
done34:;
    store<U64>(value2, 0, load<U64>(frame, 472));
    store<U64>(value2, 16, load<U64>(frame, 488));
    store<U64>(value2, 8, load<U64>(frame, 480));
    store<U8>(value2, 48, 1u);
done2:;
    clientmem::popframe(frame, 496);
}

// 原函式 5376
void browserhooks5376(U32 input) {
    U32 value1 = 0, value2 = 0;
    value2 = load<U32>(5329060u, 0);
    if (value2 != 4294967295u) {
        value1 = load<U32>(5329032u, 0);
        if (value1) {
            store<U32>(value1, 196, load<U32>(5329028u, 0));
            goto done4;
        }
        if (load<U32>(clientmem::activehead, 0) != 5328832u) goto done4;
        input = load<U32>(5329028u, 0);
        store<U32>(clientmem::activehead, 0, input);
        goto done3;
    done4:;
        input = load<U32>(5329028u, 0);
    done3:;
        if (input) {
            store<U32>(input, 200, value1);
        }
        store<U64>(5329028u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(5329060u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(5329028u, 0)) goto done8;
    if (load<U32>(5329032u, 0)) goto done8;
    if (!(load<U32>(clientmem::activehead, 0) != 5328832u)) {
    done8:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 5432
void browserhooks5432(U32 input) {
    U32 value1 = 0, value2 = 0;
    value2 = load<U32>(5315828u, 0);
    if (value2 != 4294967295u) {
        value1 = load<U32>(5315800u, 0);
        if (value1) {
            store<U32>(value1, 196, load<U32>(5315796u, 0));
            goto done4;
        }
        if (load<U32>(clientmem::activehead, 0) != 5315600u) goto done4;
        input = load<U32>(5315796u, 0);
        store<U32>(clientmem::activehead, 0, input);
        goto done3;
    done4:;
        input = load<U32>(5315796u, 0);
    done3:;
        if (input) {
            store<U32>(input, 200, value1);
        }
        store<U64>(5315796u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(5315828u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(5315796u, 0)) goto done8;
    if (load<U32>(5315800u, 0)) goto done8;
    if (!(load<U32>(clientmem::activehead, 0) != 5315600u)) {
    done8:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 5462
void browserhooks5462(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    U64 value5 = 0, value6 = 0;
    value5 = load<U64>(arg3, 0);
    store<U32>(arg1, 0, 3u);
    arg2 = newblock(12u);
    value6 = value5 >> (32ull & 63);
    value3 = U32(value6);
    if (value3 < 4294967280u) {
        if (value3 >= 11u) {
            value4 = (value3 + 16u) & 4294967280u;
            arg3 = newblock(value4);
            store<U32>(arg2, 8, (value4 | 2147483648u));
            store<U32>(arg2, 0, arg3);
            store<U32>(arg2, 4, value3);
            goto done4;
        }
        store<U8>(arg2, 11, value6);
        arg3 = arg2;
        if (value3) {
        done4:;
            word0 = copymemory(arg3, U32(value5), value3);
        }
        store<U8>((arg3 + value3), 0u, 0u);
        store<U32>(arg1, 8, arg2);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5463
void browserhooks5463(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    value3 = load<F64>(arg3, 0);
    store<U32>(arg1, 0, 2u);
    const F64 magnitude = __builtin_fabs(value3);
    if (!U32(U32(value3 == value3) & U32(magnitude != __builtin_inf()))) {
        abortapp();
        __builtin_trap();
    }
    store<F64>(arg1, 8, value3);
}

// 原函式 5464
void browserhooks5464(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0;
    F64 value4 = 0;
    F64 magnitude;
    value3 = load<F32>(arg3, 0);
    store<U32>(arg1, 0, 2u);
    if (value3 == value3) {
        value4 = F64(value3);
        magnitude = __builtin_fabs(value4);
        if (magnitude != __builtin_inf()) goto done2;
    }
    abortapp();
    __builtin_trap();
done2:;
    store<F64>(arg1, 8, value4);
}

// 原函式 5523
void browserhooks5523(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2, word3;
    U64 value12 = 0, wide1;
    arg1 = clientmem::pushframe(32);
repeat2:;
    if (!load<U8>(6236040u, 0)) {
        store<U32>(6236012u, 0, 4424144u);
        store<U32>(6236016u, 0, 0u);
        store<U32>(6236020u, 0, 0u);
        store<U32>(6236024u, 0, 0u);
        store<U32>(6236028u, 0, 0u);
        arg2 = newblock(16u);
        store<U8>(arg2, 12, 1u);
        store<U32>(arg2, 0, 4424168u);
        store<U64>(arg2, 4, 0ull);
        store<U32>(6236036u, 0, arg2);
        store<U32>(6236032u, 0, (arg2 + 12u));
        store<U8>(6236040u, 0, 1u);
    }
    value7 = load<U32>(6236032u, 0);
    value5 = load<U32>(6236036u, 0);
    if (value5) {
        store<U32>(value5, 4, (load<U32>(value5, 4) + 1u));
    }
    arg2 = load<U32>(6236016u, 0);
    value2 = load<U32>(6236012u, 0);
    value4 = value2;
    word0 = value4;
    if (S32(load<S8>(value2, 0)) <= (-2)) {
        do {
            value12 = load<U64>(value4, 0);
            wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value3 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            arg2 = arg2 + (value3 << 2);
            value4 = value3 + value4;
            word0 = value4;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value8 = value2 + load<U32>(6236024u, 0);
    if (value8 == value4) {
        word0 = 1u;
        goto done7;
    }
repeat8:;
    value9 = load<U32>(arg2, 0);
    if (!load<U8>(6236040u, 0)) {
        store<U32>(6236012u, 0, 4424144u);
        store<U32>(6236016u, 0, 0u);
        store<U32>(6236020u, 0, 0u);
        store<U32>(6236024u, 0, 0u);
        store<U32>(6236028u, 0, 0u);
        allocatedblock = newblock(16u);
        store<U8>(allocatedblock, 12, 1u);
        store<U32>(allocatedblock, 0, 4424168u);
        store<U64>(allocatedblock, 4, 0ull);
        store<U32>(6236036u, 0, allocatedblock);
        store<U32>(6236032u, 0, (allocatedblock + 12u));
        store<U8>(6236040u, 0, 1u);
    }
    value10 = load<U32>(6236032u, 0);
    value2 = load<U32>(6236036u, 0);
    if (value2) {
        store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    }
repeat12:;
    store<U32>(arg1, 0, load<U32>(value9, 0));
    store<U32>(arg1, 8, (arg1 + 16u));
    store<U32>(arg1, 4, (arg1 + 20u));
    value6 = browserint(4613672u, 303306u, arg1);
    if (!value6) goto done11;
    value3 = load<U32>(arg1, 20);
    switch ((value6 - 1u)) {
        case 0: goto done17;
        case 1: goto done16;
        case 2: goto done15;
        case 3: goto done13;
        default: goto done14;
    }
done17:;
    word0 = load<U32>(arg2, 0);
    value6 = load<U32>(word0, 48);
    if (!value6) goto done14;
    value11 = load<U32>(arg1, 16);
    store<U32>(arg1, 28, value3);
    store<U32>(arg1, 24, value11);
    word0 = value6;
    word1 = arg1 + 28u;
    word2 = arg1 + 24u;
    word3 = load<U32>(value6, 0);
    word3 = load<U32>(word3, 24);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    goto done14;
done16:;
    word0 = load<U32>(arg2, 0);
    value3 = load<U32>(word0, 24);
    if (!value3) goto done14;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done14;
done15:;
    word0 = load<U32>(arg2, 0);
    value3 = load<U32>(word0, 72);
    if (!value3) goto done14;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done14:;
    freeblock(load<U32>(arg1, 20));
    if (load<U8>(value10, 0)) goto repeat12;
    goto done11;
done13:;
    word0 = load<U32>(arg2, 0);
    value6 = load<U32>(word0, 96);
    if (value6) {
        word0 = value6;
        word1 = load<U32>(value6, 0);
        word1 = load<U32>(word1, 24);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        word0 = load<U32>(arg1, 20);
        goto done18;
    }
    word0 = value3;
done18:;
    freeblock(word0);
done11:;
    if (!value2) goto done19;
    value3 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value3 - 1u));
    if (value3) goto done19;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
done19:;
    value2 = load<U8>(value7, 0);
    if (value2) {
        arg2 = arg2 + 4u;
        value3 = U32(load<S8>(value4, 1));
        ++value4;
        if (S32(value3) <= (-2)) {
            do {
                value12 = load<U64>(value4, 0);
                wide1 = (((value12 >> (7ull & 63)) & (value12 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value3 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                arg2 = arg2 + (value3 << 2);
                value4 = value3 + value4;
                word0 = value4;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
        if (value4 != value8) goto repeat8;
    }
    word0 = value2 != 0u;
done7:;
    arg2 = word0;
    if (!value5) goto done23;
    value4 = load<U32>(value5, 4);
    store<U32>(value5, 4, (value4 - 1u));
    if (value4) goto done23;
    word0 = value5;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value5);
done23:;
    if (!arg2) goto repeat2;
    clientmem::popframe(arg1, 32);
}

// 原函式 6901
void browserhooks6901(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(6243836u, 0);
    input = load<U32>(6243828u, 0);
    if (input) {
        input = value1 + (input << 2);
        do {
            value1 = browserhooks2497(value1) + 4u;
            word0 = value1;
        } while (word0 != input);
        value1 = load<U32>(6243836u, 0);
    }
    store<U32>(6243828u, 0, 0u);
    freeblock(value1);
    store<U32>(6243816u, 0, 0u);
    freeblock(load<U32>(6243824u, 0));
    if (load<U8>(6243808u, 0)) {
        input = load<U8>(6241376u, 0);
        if (!input) goto done5;
        value1 = 6241384u;
        if (input & 1u) {
            value1 = load<U32>(6241440u, 0);
            if (value1 != 6241424u) {
                if (!value1) goto done7;
                word0 = load<U32>(value1, 0) + 20u;
                goto done8;
            }
            value1 = 6241424u;
            word0 = load<U32>(6241424u, 0) + 16u;
        done8:;
            value2 = word0;
            word0 = value1;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done7:;
            value1 = 6241456u;
        }
        if (!((input - 1u) & 536870911u)) goto done5;
        value3 = (input * 72u) + 6241384u;
        do {
            value2 = load<U32>(value1, 56);
            word0 = value2;
            input = value1 + 40u;
            if (word0 == input) {
                word0 = load<U32>(input, 0) + 16u;
                goto done12;
            }
            if (value2) {
                input = value2;
                word0 = load<U32>(input, 0) + 20u;
            done12:;
                value2 = word0;
                word0 = input;
                word1 = load<U32>(value2, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            input = load<U32>(value1, 128);
            word0 = input;
            value2 = value1 + 112u;
            if (word0 != value2) {
                if (!input) goto done14;
                word0 = load<U32>(input, 0) + 20u;
                goto done15;
            }
            input = value2;
            word0 = load<U32>(input, 0) + 16u;
        done15:;
            value2 = word0;
            word0 = input;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done14:;
            value1 = value1 + 144u;
            word0 = value1;
        } while (word0 != value3);
    done5:;
        store<U8>(6241376u, 0, 0u);
    }
    input = load<U32>(6241352u, 0);
    value2 = load<U32>(6241344u, 0);
    if (value2) {
        value1 = input;
        if (value2 & 1u) {
            value1 = load<U32>(input, 0);
            store<U32>(input, 0, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value1 = input + 8u;
        }
        if ((value2 - 1u) & 536870911u) {
            value2 = input + (value2 << 3);
            do {
                input = load<U32>(value1, 0);
                store<U32>(value1, 0, 0u);
                if (input) {
                    word0 = input;
                    word1 = load<U32>(input, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                input = load<U32>(value1, 8);
                store<U32>(value1, 8, 0u);
                if (input) {
                    word0 = input;
                    word1 = load<U32>(input, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value2);
        }
        input = load<U32>(6241352u, 0);
    }
    store<U32>(6241344u, 0, 0u);
    freeblock(input);
    input = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(6241324u, 0);
    if (value2 != 4294967295u) {
        input = load<U32>(6241296u, 0);
        if (input) {
            store<U32>(input, 196, load<U32>(6241292u, 0));
            goto done27;
        }
        if (load<U32>(clientmem::activehead, 0) != 6241096u) goto done27;
        value1 = load<U32>(6241292u, 0);
        store<U32>(clientmem::activehead, 0, value1);
        goto done26;
    done27:;
        value1 = load<U32>(6241292u, 0);
    done26:;
        if (value1) {
            store<U32>(value1, 200, input);
        }
        store<U64>(6241292u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(6241324u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(6241292u, 0)) goto done30;
    if (load<U32>(6241296u, 0)) goto done30;
    if (load<U32>(clientmem::activehead, 0) == 6241096u) goto done30;
    input = load<U8>(6238768u, 0);
    if (!input) goto done31;
    value1 = 6238776u;
    if (input & 1u) {
        value1 = load<U32>(6238832u, 0);
        if (value1 != 6238816u) {
            if (!value1) goto done33;
            word0 = load<U32>(value1, 0) + 20u;
            goto done34;
        }
        value1 = 6238816u;
        word0 = load<U32>(6238816u, 0) + 16u;
    done34:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done33:;
        value1 = 6238848u;
    }
    if (!((input - 1u) & 536870911u)) goto done31;
    value3 = (input * 72u) + 6238776u;
    do {
        value2 = load<U32>(value1, 56);
        word0 = value2;
        input = value1 + 40u;
        if (word0 == input) {
            word0 = load<U32>(input, 0) + 16u;
            goto done38;
        }
        if (value2) {
            input = value2;
            word0 = load<U32>(input, 0) + 20u;
        done38:;
            value2 = word0;
            word0 = input;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        input = load<U32>(value1, 128);
        word0 = input;
        value2 = value1 + 112u;
        if (word0 != value2) {
            if (!input) goto done40;
            word0 = load<U32>(input, 0) + 20u;
            goto done41;
        }
        input = value2;
        word0 = load<U32>(input, 0) + 16u;
    done41:;
        value2 = word0;
        word0 = input;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done40:;
        value1 = value1 + 144u;
        word0 = value1;
    } while (word0 != value3);
done31:;
    store<U8>(6238768u, 0, 0u);
    return;
done30:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7363
U32 browserhooks7363() {
    U32 value0 = 0, frame = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(6371102u, 0)) {
        value0 = U32(load<U8>(6371101u, 0));
        goto done2;
    }
    store<U32>(frame, 0, 0u);
    value0 = browserint(4632750u, 303300u, frame);
    store<U8>(6371102u, 0, 1u);
    value0 = value0 != 0u;
    store<U8>(6371101u, 0, value0);
done2:;
    clientmem::popframe(frame, 16);
    return U32(value0 != 0u);
}

// 原函式 7373
void browserhooks7373() {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 0, 392788u);
    word0 = browserint(4615539u, 4609864u, frame);
    clientmem::popframe(frame, 16);
}

// 原函式 7412
void browserhooks7412() {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 0, 416599u);
    word0 = browserint(4615539u, 4609864u, frame);
    clientmem::popframe(frame, 16);
}

// 原函式 7807
U32 browserhooks7807() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    U64 value8 = 0;
    frame = clientmem::pushframe(96);
    value5 = load<U32>(4643872u, 0);
    value1 = load<U32>(value5, 4);
    if (!load<U8>(value1, 0)) goto done3;
    store<U8>(value1, 0, 0u);
    word0 = frame;
    word1 = value5;
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 48);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(frame, 24, 0u);
    store<U8>(frame, 16, 0u);
    store<U8>(frame, 12, 0u);
    store<U8>(frame, 8, 0u);
    value2 = load<U32>(frame, 4);
    if (value2 >= 4294967280u) goto done2;
    value3 = load<U32>(frame, 0);
    if (value2 >= 11u) {
        value6 = (value2 + 16u) & 4294967280u;
        value1 = newblock(value6);
        store<U32>(frame, 36, (value6 | 2147483648u));
        store<U32>(frame, 32, value2);
        store<U32>(frame, 28, value1);
        goto done5;
    }
    value1 = frame + 28u;
    store<U8>(frame, 39, value2);
    if (value2) {
    done5:;
        word0 = copymemory(value1, value3, value2);
    }
    store<U8>((value1 + value2), 0u, 0u);
    store<U16>(frame, 44, 0u);
    store<U64>(frame, 48, 4719772410523796111ull);
    store<U32>(frame, 40, 16777215u);
    store<U32>(frame, 60, 1u);
    store<U32>(frame, 56, (frame + 8u));
    value6 = indirect625((frame + 64u), (frame + 56u));
    store<U8>(value5, 8, U32(load<U8>(value6, 0)));
    if ((value5 + 8u) != value6) {
        value3 = load<U32>(value5, 20);
        value1 = load<U32>(value5, 12);
        if (value1) {
            value7 = value3 + (value1 << 5);
            value8 = load<U64>(4429136u, 0);
            do {
                value1 = load<U32>(value3, 8);
                value4 = load<U32>(value3, 0);
                if (value4) {
                    value2 = value1;
                    if (value4 & 1u) {
                        value2 = load<U8>(value1, 52);
                        if (value2 != 255u) {
                            store<U64>(frame, 88, value8);
                            word0 = frame + 80u;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 88u) + (value2 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value2 = value1 + 56u;
                    }
                    if ((value4 - 1u) & 536870911u) {
                        value1 = value1 + (value4 * 56u);
                        do {
                            value4 = load<U8>(value2, 52);
                            if (!(value4 != 255u)) goto branch16;
                            store<U64>(frame, 88, value8);
                            word0 = frame + 80u;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 88u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch16:;
                            store<U8>(value2, 52, 255u);
                            value4 = load<U8>(value2, 108);
                            if (!(value4 != 255u)) goto branch17;
                            store<U64>(frame, 88, value8);
                            word0 = frame + 80u;
                            word1 = value2 + 60u;
                            word2 = load<U32>(((frame + 88u) + (value4 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch17:;
                            store<U8>(value2, 108, 255u);
                            value2 = value2 + 112u;
                            word0 = value2;
                        } while (word0 != value1);
                    }
                    value1 = load<U32>(value3, 8);
                }
                store<U32>(value3, 0, 0u);
                freeblock(value1);
                value3 = value3 + 32u;
                word0 = value3;
            } while (word0 != value7);
            value3 = load<U32>(value5, 20);
        }
        store<U32>(value5, 12, 0u);
        freeblock(value3);
        store<U32>(value5, 12, load<U32>(value6, 4));
        store<U32>(value5, 16, load<U32>(value6, 8));
        store<U32>(value5, 20, load<U32>(value6, 12));
        store<U64>(value6, 8, 0ull);
        word0 = 0u;
        goto done7;
    }
    value3 = load<U32>(value6, 12);
    word0 = value3;
    value1 = load<U32>(value5, 12);
    if (!value1) goto done7;
    value7 = value3 + (value1 << 5);
    value8 = load<U64>(4429136u, 0);
    do {
        value1 = load<U32>(value3, 8);
        value4 = load<U32>(value3, 0);
        if (value4) {
            value2 = value1;
            if (value4 & 1u) {
                value2 = load<U8>(value1, 52);
                if (value2 != 255u) {
                    store<U64>(frame, 88, value8);
                    word0 = frame + 80u;
                    word1 = value1 + 4u;
                    word2 = load<U32>(((frame + 88u) + (value2 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value1, 52, 255u);
                value2 = value1 + 56u;
            }
            if ((value4 - 1u) & 536870911u) {
                value1 = value1 + (value4 * 56u);
                do {
                    value4 = load<U8>(value2, 52);
                    if (value4 != 255u) {
                        store<U64>(frame, 88, value8);
                        word0 = frame + 80u;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 88u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value4 = load<U8>(value2, 108);
                    if (value4 != 255u) {
                        store<U64>(frame, 88, value8);
                        word0 = frame + 80u;
                        word1 = value2 + 60u;
                        word2 = load<U32>(((frame + 88u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 108, 255u);
                    value2 = value2 + 112u;
                    word0 = value2;
                } while (word0 != value1);
            }
            value1 = load<U32>(value3, 8);
        }
        store<U32>(value3, 0, 0u);
        freeblock(value1);
        value3 = value3 + 32u;
        word0 = value3;
    } while (word0 != value7);
    word0 = load<U32>(value6, 12);
done7:;
    value1 = word0;
    store<U32>(value6, 4, 0u);
    freeblock(value1);
    textview{frame, 28}.release();
done3:;
    clientmem::popframe(frame, 96);
    return (value5 + 8u);
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

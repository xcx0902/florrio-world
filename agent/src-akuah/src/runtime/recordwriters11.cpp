#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 3233
void recordwriters3233(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    value3 = load<U32>(input, 24);
    value1 = sdiv<S32>((value3 + 1u), 4294967294u);
    value4 = load<U32>(input, 28);
    if (value4) {
        value6 = load<U32>(input, 16) + (value1 + value3);
        value7 = load<U32>(input, 48);
        value8 = load<U32>(input, 56);
        value9 = load<U32>(input, 36);
        value1 = load<U32>(input, 0);
        value2 = load<U32>(input, 20);
        value10 = U32(S32(value3) <= 0);
        do {
            --value4;
            input = 0u;
            value5 = 0u;
            if (!value10) {
                do {
                    if (!(value5 & 1u)) {
                        input = U32(load<U8>(value1, 0));
                        ++value1;
                    }
                    value11 = (input >> 4) & 15u;
                    if (value11 != value8) {
                        store<U32>(value2, 0, (load<U32>((value7 + (value11 << 2)), 0u)));
                    }
                    value2 = value2 + 4u;
                    input = input << 4;
                    ++value5;
                    word0 = value5;
                } while (word0 != value3);
            }
            value2 = value2 + value9;
            value1 = value1 + value6;
        } while (value4);
    }
}

// 原函式 3234
void recordwriters3234(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    U32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    U32 word0, word1, word2, word3, word4;
    value3 = load<U32>(input, 40);
    value12 = 1u;
    value1 = load<U32>(input, 44);
    if (load<U32>(value1, 0) != 372711428u) {
        word2 = load<U32>(value1, 24);
        value12 = word2 ? 0u : 4294967295u;
    }
    value4 = load<U32>(value3, 24);
    value23 = load<U32>(input, 56);
    value24 = U32(load<U8>(input, 63));
    value25 = U32(load<U8>(input, 62));
    value26 = U32(load<U8>(input, 61));
    value27 = U32(load<U8>(input, 60));
    value2 = load<U32>(input, 52);
    value5 = load<U32>(value3, 0);
    value18 = U32(load<U8>(value1, 9));
    value14 = U32(load<U8>(value3, 9));
    value8 = load<U32>(input, 28);
    value6 = value8 - 1u;
    store<U32>(input, 28, value6);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value19 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value20 = sdiv<S32>(word0, value8);
    if (!value8) goto branch3;
    value28 = value4 ^ 4294967295u;
    value29 = value2 & 48u;
    value30 = value2 & 2u;
    value31 = value2 & 1u;
    value21 = value2 & 256u;
    value32 = sdiv<S32>(value19, 2u);
    value15 = sdiv<S32>(value20, 2u);
    value33 = (value2 >> 4) & 15u;
    value2 = !value4;
    value34 = U32(value2 & U32(value5 != 372711428u));
    value35 = U32(U32(value5 == 372711428u) | value2);
    value7 = load<U32>(input, 20);
    value22 = value14 - 1u;
    value13 = value18 - 1u;
repeat4:;
    word0 = input;
    value16 = load<U32>(input, 24);
    if (!value16) goto branch5;
    value36 = value15 >> 16;
    value17 = value32;
repeat6:;
    word1 = load<U32>(input, 0);
    value5 = (word1 + (load<U32>(input, 12) * value36)) + ((value17 >> 16) * value14);
    --value16;
    if (!(!value35)) goto branch13;
    value6 = 0u;
    value11 = 0u;
    value8 = 0u;
    value9 = 0u;
    value2 = 0u;
    switch (value22) {
        case 0: goto done16;
        case 1: goto done15;
        case 2: goto done11;
        case 3: goto done14;
        default: goto done12;
    }
done16:;
    word1 = (U32(load<U8>(value3, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U8>(value5, 0);
    word2 = value2 & load<U32>(value3, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 35)) & 31));
    value6 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 20) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    value11 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
    value8 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    value9 = U32(load<U8>(word1, 0));
    goto done12;
done15:;
    word1 = (U32(load<U8>(value3, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U16>(value5, 0);
    word2 = value2 & load<U32>(value3, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 35)) & 31));
    value6 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 20) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    value11 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
    value8 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    value9 = U32(load<U8>(word1, 0));
    goto done12;
done14:;
    word1 = (U32(load<U8>(value3, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U32>(value5, 0);
    word2 = value2 & load<U32>(value3, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 35)) & 31));
    value6 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 20) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    value11 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
    value8 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    value9 = U32(load<U8>(word1, 0));
    goto done12;
branch13:;
    if (!value34) goto branch17;
    value11 = 0u;
    value8 = 0u;
    value9 = 0u;
    value2 = 0u;
    switch (value22) {
        case 0: goto done23;
        case 1: goto done22;
        case 2: goto done21;
        case 3: goto done20;
        default: goto done18;
    }
done23:;
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U8>(value5, 0);
    word2 = value2 & load<U32>(value3, 20);
    value6 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    value9 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
    goto done19;
done22:;
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U16>(value5, 0);
    word2 = value2 & load<U32>(value3, 20);
    value6 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    value9 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
    goto done19;
done21:;
    value6 = value5 + (U32(load<U8>(value3, 34)) >> 3);
    value9 = value5 + (U32(load<U8>(value3, 32)) >> 3);
    word1 = value5 + (U32(load<U8>(value3, 33)) >> 3);
    goto done19;
done20:;
    word1 = (U32(load<U8>(value3, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value2 = load<U32>(value5, 0);
    word2 = value2 & load<U32>(value3, 20);
    value6 = word1 + (word2 >> (U32(load<U8>(value3, 34)) & 31));
    word1 = (U32(load<U8>(value3, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 12) & value2;
    value9 = word1 + (word2 >> (U32(load<U8>(value3, 32)) & 31));
    word1 = (U32(load<U8>(value3, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value3, 16) & value2;
    word1 = word1 + (word2 >> (U32(load<U8>(value3, 33)) & 31));
done19:;
    value8 = word1;
    value11 = U32(load<U8>(value6, 0));
    value8 = U32(load<U8>(value8, 0));
    value9 = U32(load<U8>(value9, 0));
done18:;
    value6 = 255u;
    value11 = value11 & 255u;
    value8 = value8 & 255u;
    value9 = value9 & 255u;
    goto done12;
branch17:;
    value2 = load<U32>(value5, 0);
    value11 = (value2 >> 2) & 255u;
    value8 = (value2 >> 12) & 255u;
    value9 = (value2 >> 22) & 255u;
    value6 = U32(load<U8>(((value2 >> 30) + 4612184u), 0u));
done12:;
    value6 = value6 & 255u;
    if (!value21) goto done8;
    if (!(value14 != 3u)) {
        value2 = U32(load<U8>(value3, 34));
        value4 = U32(load<U8>(value3, 33));
        value10 = U32(load<U8>(value3, 32));
        goto done10;
    done11:;
        value2 = load<U8>(value3, 34);
        value11 = U32(load<U8>((value5 + (value2 >> 3)), 0u));
        value4 = load<U8>(value3, 33);
        value8 = U32(load<U8>((value5 + (value4 >> 3)), 0u));
        value10 = load<U8>(value3, 32);
        value9 = U32(load<U8>((value5 + (value10 >> 3)), 0u));
        value6 = 255u;
        if (!value21) goto done8;
    done10:;
        value2 = ((value8 << (value4 & 31)) | (value9 << (value10 & 31))) | (value11 << (value2 & 31));
    }
    if (!((value2 ^ value23) & value28)) goto done7;
done8:;
    if (!(!value12)) goto branch25;
    value10 = 0u;
    value2 = 0u;
    value5 = 0u;
    value4 = 0u;
    switch (value13) {
        case 0: goto done29;
        case 1: goto done28;
        case 2: goto done27;
        case 3: goto done26;
        default: goto done24;
    }
done29:;
    word1 = (U32(load<U8>(value1, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U8>(value7, 0);
    word2 = value4 & load<U32>(value1, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 35)) & 31));
    value10 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 20) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    value2 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    value5 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
    value4 = U32(load<U8>(word1, 0));
    goto done24;
done28:;
    word1 = (U32(load<U8>(value1, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U16>(value7, 0);
    word2 = value4 & load<U32>(value1, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 35)) & 31));
    value10 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 20) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    value2 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    value5 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
    value4 = U32(load<U8>(word1, 0));
    goto done24;
done27:;
    word1 = value7 + (U32(load<U8>(value1, 34)) >> 3);
    value2 = U32(load<U8>(word1, 0));
    word1 = value7 + (U32(load<U8>(value1, 33)) >> 3);
    value5 = U32(load<U8>(word1, 0));
    word1 = value7 + (U32(load<U8>(value1, 32)) >> 3);
    value4 = U32(load<U8>(word1, 0));
    value10 = 255u;
    goto done24;
done26:;
    word1 = (U32(load<U8>(value1, 31)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U32>(value7, 0);
    word2 = value4 & load<U32>(value1, 24);
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 35)) & 31));
    value10 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 20) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    value2 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    value5 = U32(load<U8>(word1, 0));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
    value4 = U32(load<U8>(word1, 0));
    goto done24;
branch25:;
    if (!(S32(value12) < 0)) goto branch30;
    value2 = 0u;
    value5 = 0u;
    value4 = 0u;
    switch (value13) {
        case 0: goto done36;
        case 1: goto done35;
        case 2: goto done34;
        case 3: goto done33;
        default: goto done31;
    }
done36:;
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U8>(value7, 0);
    word2 = value4 & load<U32>(value1, 20);
    value2 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    value5 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
    goto done32;
done35:;
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U16>(value7, 0);
    word2 = value4 & load<U32>(value1, 20);
    value2 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    value5 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
    goto done32;
done34:;
    value2 = value7 + (U32(load<U8>(value1, 34)) >> 3);
    value5 = value7 + (U32(load<U8>(value1, 33)) >> 3);
    word1 = value7 + (U32(load<U8>(value1, 32)) >> 3);
    goto done32;
done33:;
    word1 = (U32(load<U8>(value1, 30)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    value4 = load<U32>(value7, 0);
    word2 = value4 & load<U32>(value1, 20);
    value2 = word1 + (word2 >> (U32(load<U8>(value1, 34)) & 31));
    word1 = (U32(load<U8>(value1, 29)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 16) & value4;
    value5 = word1 + (word2 >> (U32(load<U8>(value1, 33)) & 31));
    word1 = (U32(load<U8>(value1, 28)) << 2) + 4575584u;
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(value1, 12) & value4;
    word1 = word1 + (word2 >> (U32(load<U8>(value1, 32)) & 31));
done32:;
    value4 = word1;
    value2 = U32(load<U8>(value2, 0));
    value5 = U32(load<U8>(value5, 0));
    value4 = U32(load<U8>(value4, 0));
done31:;
    value10 = 255u;
    value2 = value2 & 255u;
    value5 = value5 & 255u;
    value4 = value4 & 255u;
    goto done24;
branch30:;
    value10 = load<U32>(value7, 0);
    value2 = (value10 >> 2) & 255u;
    value5 = (value10 >> 12) & 255u;
    value4 = (value10 >> 22) & 255u;
    value10 = U32(load<U8>(((value10 >> 30) + 4612184u), 0u));
done24:;
    if (value31) {
        value11 = udiv((value11 * value25), 255u);
        value9 = udiv((value9 * value27), 255u);
        value8 = udiv((value8 * value26), 255u);
    }
    word1 = udiv((value6 * value24), 255u);
    value6 = value30 ? word1 : value6;
    if (!value29) goto done38;
    if (value6 > 254u) goto done38;
    value11 = udiv((value6 * value11), 255u);
    value8 = udiv((value6 * value8), 255u);
    value9 = udiv((value6 * value9), 255u);
done38:;
    value10 = value10 & 255u;
    switch (value33) {
        case 0: goto done44;
        case 1: goto done43;
        case 2: goto done42;
        case 3: goto done39;
        case 4: goto done41;
        case 5: goto done39;
        case 6: goto done39;
        case 7: goto done39;
        case 8: goto done40;
        default: goto done39;
    }
done44:;
    value10 = value6;
    value2 = value11;
    value5 = value8;
    value4 = value9;
    goto done39;
done43:;
    word1 = value6;
    value6 = 255u - value6;
    value10 = word1 + (udiv((value6 * value10), 255u));
    value2 = value11 + (udiv((value2 * value6), 255u));
    value5 = value8 + (udiv((value5 * value6), 255u));
    value4 = value9 + (udiv((value4 * value6), 255u));
    goto done39;
done42:;
    value2 = value2 + value11;
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value6 = value5 + value8;
    value5 = U32(U32(value6 < 255u) ? value6 : 255u);
    value6 = value4 + value9;
    value4 = U32(U32(value6 < 255u) ? value6 : 255u);
    goto done39;
done41:;
    value2 = udiv((value2 * value11), 255u);
    value5 = udiv((value5 * value8), 255u);
    value4 = udiv((value4 * value9), 255u);
    goto done39;
done40:;
    value6 = 255u - value6;
    value2 = udiv(((value11 + value6) * value2), 255u);
    value2 = U32(U32(value2 < 255u) ? value2 : 255u);
    value5 = udiv(((value6 + value8) * value5), 255u);
    value5 = U32(U32(value5 < 255u) ? value5 : 255u);
    value6 = udiv(((value6 + value9) * value4), 255u);
    value4 = U32(U32(value6 < 255u) ? value6 : 255u);
done39:;
    if (!(!value12)) goto branch45;
    switch (value13) {
        case 0: goto done49;
        case 1: goto done48;
        case 2: goto done47;
        case 3: goto done46;
        default: goto done7;
    }
done49:;
    word2 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word2 = word2 << (U32(load<U8>(value1, 33)) & 31);
    word3 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 32)) & 31));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 34)) & 31));
    word3 = value10 >> (U32(load<U8>(value1, 31)) & 31);
    store<U8>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 35)) & 31))));
    goto done7;
done48:;
    word2 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word2 = word2 << (U32(load<U8>(value1, 33)) & 31);
    word3 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 32)) & 31));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 34)) & 31));
    word3 = value10 >> (U32(load<U8>(value1, 31)) & 31);
    store<U16>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 35)) & 31))));
    goto done7;
done47:;
    store<U8>((value7 + (U32(load<U8>(value1, 32)) >> 3)), 0u, value4);
    store<U8>((value7 + (U32(load<U8>(value1, 33)) >> 3)), 0u, value5);
    store<U8>((value7 + (U32(load<U8>(value1, 34)) >> 3)), 0u, value2);
    goto done7;
done46:;
    word2 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word2 = word2 << (U32(load<U8>(value1, 33)) & 31);
    word3 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 32)) & 31));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    word2 = word2 | (word3 << (U32(load<U8>(value1, 34)) & 31));
    word3 = value10 >> (U32(load<U8>(value1, 31)) & 31);
    store<U32>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 35)) & 31))));
    goto done7;
branch45:;
    if (!(S32(value12) < 0)) goto branch50;
    switch (value13) {
        case 0: goto done54;
        case 1: goto done53;
        case 2: goto done52;
        case 3: goto done51;
        default: goto done7;
    }
done54:;
    word2 = load<U32>(value1, 24);
    word3 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word3 = word3 << (U32(load<U8>(value1, 33)) & 31);
    word4 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 | (word4 << (U32(load<U8>(value1, 32)) & 31)));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    store<U8>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 34)) & 31))));
    goto done7;
done53:;
    word2 = load<U32>(value1, 24);
    word3 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word3 = word3 << (U32(load<U8>(value1, 33)) & 31);
    word4 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 | (word4 << (U32(load<U8>(value1, 32)) & 31)));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    store<U16>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 34)) & 31))));
    goto done7;
done52:;
    store<U8>((value7 + (U32(load<U8>(value1, 32)) >> 3)), 0u, value4);
    store<U8>((value7 + (U32(load<U8>(value1, 33)) >> 3)), 0u, value5);
    store<U8>((value7 + (U32(load<U8>(value1, 34)) >> 3)), 0u, value2);
    goto done7;
done51:;
    word2 = load<U32>(value1, 24);
    word3 = value5 >> (U32(load<U8>(value1, 29)) & 31);
    word3 = word3 << (U32(load<U8>(value1, 33)) & 31);
    word4 = value4 >> (U32(load<U8>(value1, 28)) & 31);
    word2 = word2 | (word3 | (word4 << (U32(load<U8>(value1, 32)) & 31)));
    word3 = value2 >> (U32(load<U8>(value1, 30)) & 31);
    store<U32>(value7, 0, (word2 | (word3 << (U32(load<U8>(value1, 34)) & 31))));
    goto done7;
branch50:;
    word2 = udiv(value10, 85u) << 30;
    word2 = (word2 | (value2 ? ((value2 << 2) | 3u) : 0u)) | (value5 ? ((value5 << 12) | 3072u) : 0u);
    store<U32>(value7, 0, (word2 | (value4 ? ((value4 << 22) | 3145728u) : 0u)));
done7:;
    value17 = value17 + value19;
    value7 = value7 + value18;
    if (value16) goto repeat6;
    value7 = load<U32>(input, 20);
    word1 = load<U32>(input, 28);
    goto done5;
branch5:;
    word1 = value6;
done5:;
    value2 = word1;
    value6 = word1 - 1u;
    store<U32>(word0, 28, value6);
    value7 = value7 + load<U32>(input, 32);
    store<U32>(input, 20, value7);
    value15 = value15 + value20;
    if (value2) goto repeat4;
branch3:;
}

// 原函式 3241
U32 recordwriters3241(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0;
    U32 word1;
    if (S32(arg3) > 0) {
        value6 = U32(load<U8>(arg5, 34));
        value7 = U32(load<U8>(arg5, 30));
        value8 = U32(load<U8>(arg5, 33));
        value9 = U32(load<U8>(arg5, 29));
        value10 = U32(load<U8>(arg5, 32));
        value11 = U32(load<U8>(arg5, 28));
        value12 = U32(load<U8>(arg4, 35));
        value13 = U32(load<U8>(arg4, 34));
        value14 = U32(load<U8>(arg4, 33));
        value15 = U32(load<U8>(arg4, 32));
        do {
            arg5 = load<U32>(arg2, 0);
            word1 = (((arg5 & load<U32>(arg4, 12)) >> (value15 & 31)) >> (value11 & 31)) << (value10 & 31);
            word1 = word1 | (((load<U32>(arg4, 24) & arg5) >> (value12 & 31)) << 24);
            word1 = word1 | ((((load<U32>(arg4, 16) & arg5) >> (value14 & 31)) >> (value9 & 31)) << (value8 & 31));
            store<U32>(arg1, 0, (word1 | ((((load<U32>(arg4, 20) & arg5) >> (value13 & 31)) >> (value7 & 31)) << (value6 & 31))));
            arg2 = arg2 + 4u;
            arg1 = arg1 + 4u;
            ++value5;
            word0 = value5;
        } while (word0 != arg3);
    }
    return (arg3 << 2);
}

// 原函式 3242
U32 recordwriters3242(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0, word1;
    if (S32(arg3) > 0) {
        word0 = (U32(load<U8>(arg4, 30)) << 2) + 4575584u;
        value5 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 29)) << 2) + 4575584u;
        value6 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 28)) << 2) + 4575584u;
        value7 = load<U32>(word0, 0);
        value8 = load<U32>(arg5, 24);
        value9 = U32(load<U8>(arg5, 34));
        value10 = U32(load<U8>(arg5, 30));
        value11 = U32(load<U8>(arg5, 33));
        value12 = U32(load<U8>(arg5, 29));
        value13 = U32(load<U8>(arg5, 32));
        value14 = U32(load<U8>(arg5, 28));
        value15 = U32(load<U8>(arg4, 34));
        value16 = load<U32>(arg4, 20);
        value17 = U32(load<U8>(arg4, 33));
        value18 = load<U32>(arg4, 16);
        value19 = U32(load<U8>(arg4, 32));
        value20 = load<U32>(arg4, 12);
        arg5 = 0u;
        do {
            arg4 = load<U32>(arg2, 0);
            word1 = (U32(load<U8>((value6 + ((value18 & arg4) >> (value17 & 31))), 0u)) >> (value12 & 31)) << (value11 & 31);
            word1 = (word1 | ((U32(load<U8>((value7 + ((arg4 & value20) >> (value19 & 31))), 0u)) >> (value14 & 31)) << (value13 & 31))) | value8;
            word1 = word1 | ((U32(load<U8>((value5 + ((arg4 & value16) >> (value15 & 31))), 0u)) >> (value10 & 31)) << (value9 & 31));
            store<U16>(arg1, 0, word1);
            arg1 = arg1 + 2u;
            arg2 = arg2 + 4u;
            ++arg5;
            word0 = arg5;
        } while (word0 != arg3);
    }
    return (arg3 << 1);
}

// 原函式 3243
U32 recordwriters3243(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, word0, word1, word2;
    if (S32(arg3) > 0) {
        value7 = U32(load<U8>(arg5, 34));
        value8 = U32(load<U8>(arg5, 30));
        value9 = U32(load<U8>(arg5, 33));
        value10 = U32(load<U8>(arg5, 29));
        value11 = U32(load<U8>(arg5, 32));
        value12 = U32(load<U8>(arg5, 28));
        value13 = U32(load<U8>(arg4, 35));
        value14 = U32(load<U8>(arg4, 34));
        value15 = U32(load<U8>(arg4, 33));
        value16 = U32(load<U8>(arg4, 32));
        do {
            word1 = load<U32>(arg5, 24);
            value5 = load<U32>(arg2, 0);
            word2 = (((value5 & load<U32>(arg4, 16)) >> (value15 & 31)) >> (value10 & 31)) << (value9 & 31);
            word1 = word1 | (word2 | ((((load<U32>(arg4, 12) & value5) >> (value16 & 31)) >> (value12 & 31)) << (value11 & 31)));
            value17 = word1 | ((((load<U32>(arg4, 20) & value5) >> (value14 & 31)) >> (value8 & 31)) << (value7 & 31));
            word1 = (value17 & 64543u) | ((((load<U32>(arg4, 24) & value5) >> (value13 & 31)) << 2) & 992u);
            store<U32>(arg1, 0, (word1 | ((value17 << 16) & 65011712u)));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 4u;
            ++value6;
            word0 = value6;
        } while (word0 != arg3);
    }
    return (arg3 << 2);
}

// 原函式 3244
U32 recordwriters3244(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, word0, word1, word2;
    if (S32(arg3) > 0) {
        value7 = U32(load<U8>(arg5, 34));
        value8 = U32(load<U8>(arg5, 30));
        value9 = U32(load<U8>(arg5, 33));
        value10 = U32(load<U8>(arg5, 29));
        value11 = U32(load<U8>(arg5, 32));
        value12 = U32(load<U8>(arg5, 28));
        value13 = U32(load<U8>(arg4, 35));
        value14 = U32(load<U8>(arg4, 34));
        value15 = U32(load<U8>(arg4, 33));
        value16 = U32(load<U8>(arg4, 32));
        do {
            word1 = load<U32>(arg5, 24);
            value5 = load<U32>(arg2, 0);
            word2 = (((value5 & load<U32>(arg4, 16)) >> (value15 & 31)) >> (value10 & 31)) << (value9 & 31);
            word1 = word1 | (word2 | ((((load<U32>(arg4, 12) & value5) >> (value16 & 31)) >> (value12 & 31)) << (value11 & 31)));
            value17 = word1 | ((((load<U32>(arg4, 20) & value5) >> (value14 & 31)) >> (value8 & 31)) << (value7 & 31));
            word1 = (value17 & 63519u) | ((((load<U32>(arg4, 24) & value5) >> (value13 & 31)) << 2) & 2016u);
            store<U32>(arg1, 0, (word1 | ((value17 << 16) & 132120576u)));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 4u;
            ++value6;
            word0 = value6;
        } while (word0 != arg3);
    }
    return (arg3 << 2);
}

// 原函式 3245
U32 recordwriters3245(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, word0, word1, word2;
    if (S32(arg3) > 0) {
        word2 = load<U32>(arg5, 24);
        word0 = (word2 ? 255u : 0u) >> (U32(load<U8>(arg5, 31)) & 31);
        value6 = word0 << (U32(load<U8>(arg5, 35)) & 31);
        word0 = (U32(load<U8>(arg4, 22)) << 2) + 4575584u;
        value7 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 21)) << 2) + 4575584u;
        value8 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 20)) << 2) + 4575584u;
        value9 = load<U32>(word0, 0);
        value10 = U32(load<U8>(arg5, 34));
        value11 = U32(load<U8>(arg5, 30));
        value12 = U32(load<U8>(arg5, 33));
        value13 = U32(load<U8>(arg5, 29));
        value14 = U32(load<U8>(arg5, 32));
        value15 = U32(load<U8>(arg5, 28));
        value16 = U32(load<U8>(arg4, 26));
        value17 = U32(load<U8>(arg4, 25));
        value18 = U32(load<U8>(arg4, 24));
        do {
            arg5 = load<U16>(arg2, 0);
            word1 = value8 + ((arg5 & load<U32>(arg4, 8)) >> (value17 & 31));
            word1 = (U32(load<U8>(word1, 0)) >> (value13 & 31)) << (value12 & 31);
            word2 = value9 + ((load<U32>(arg4, 4) & arg5) >> (value18 & 31));
            word1 = word1 | ((U32(load<U8>(word2, 0)) >> (value15 & 31)) << (value14 & 31));
            word2 = value7 + ((load<U32>(arg4, 12) & arg5) >> (value16 & 31));
            store<U32>(arg1, 0, ((word1 | ((U32(load<U8>(word2, 0)) >> (value11 & 31)) << (value10 & 31))) | value6));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 2u;
            ++value5;
            word0 = value5;
        } while (word0 != arg3);
    }
    return (arg3 << 1);
}

// 原函式 3246
U32 recordwriters3246(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, word0, word1, word2;
    if (S32(arg3) > 0) {
        word0 = (U32(load<U8>(arg4, 22)) << 2) + 4575584u;
        value6 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 21)) << 2) + 4575584u;
        value7 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 20)) << 2) + 4575584u;
        value8 = load<U32>(word0, 0);
        value9 = U32(load<U8>(arg5, 35));
        value10 = U32(load<U8>(arg5, 31));
        value11 = U32(load<U8>(arg5, 34));
        value12 = U32(load<U8>(arg5, 30));
        value13 = U32(load<U8>(arg5, 33));
        value14 = U32(load<U8>(arg5, 29));
        value15 = U32(load<U8>(arg5, 32));
        value16 = U32(load<U8>(arg5, 28));
        value17 = U32(load<U8>(arg4, 26));
        value18 = U32(load<U8>(arg4, 25));
        value19 = U32(load<U8>(arg4, 24));
        do {
            arg5 = load<U32>(arg2, 0);
            word1 = value7 + ((arg5 & load<U32>(arg4, 8)) >> (value18 & 31));
            word1 = (U32(load<U8>(word1, 0)) >> (value14 & 31)) << (value13 & 31);
            word2 = value8 + ((load<U32>(arg4, 4) & arg5) >> (value19 & 31));
            word1 = word1 | ((U32(load<U8>(word2, 0)) >> (value16 & 31)) << (value15 & 31));
            word2 = value6 + ((load<U32>(arg4, 12) & arg5) >> (value17 & 31));
            word1 = word1 | ((U32(load<U8>(word2, 0)) >> (value12 & 31)) << (value11 & 31));
            store<U32>(arg1, 0, (word1 | (((arg5 >> 24) >> (value10 & 31)) << (value9 & 31))));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 4u;
            ++value5;
            word0 = value5;
        } while (word0 != arg3);
    }
    return (arg3 << 2);
}

// 原函式 3247
U32 recordwriters3247(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0, word1;
    U32 word2;
    if (S32(arg3) > 0) {
        word0 = (U32(load<U8>(arg4, 22)) << 2) + 4575584u;
        value7 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 21)) << 2) + 4575584u;
        value8 = load<U32>(word0, 0);
        word0 = (U32(load<U8>(arg4, 20)) << 2) + 4575584u;
        value9 = load<U32>(word0, 0);
        value10 = U32(load<U8>(arg5, 35));
        value11 = U32(load<U8>(arg5, 31));
        value12 = U32(load<U8>(arg5, 34));
        value13 = U32(load<U8>(arg5, 30));
        value14 = U32(load<U8>(arg5, 33));
        value15 = U32(load<U8>(arg5, 29));
        value16 = U32(load<U8>(arg5, 32));
        value17 = U32(load<U8>(arg5, 28));
        value18 = U32(load<U8>(arg4, 26));
        value19 = U32(load<U8>(arg4, 25));
        value20 = U32(load<U8>(arg4, 24));
        arg5 = 0u;
        do {
            value5 = load<U32>(arg2, 0);
            value6 = (value5 & 4294966303u) | (value5 >> 16);
            word1 = value8 + ((value6 & load<U32>(arg4, 8)) >> (value19 & 31));
            word1 = (U32(load<U8>(word1, 0)) >> (value15 & 31)) << (value14 & 31);
            word2 = value9 + ((load<U32>(arg4, 4) & value6) >> (value20 & 31));
            word1 = word1 | ((U32(load<U8>(word2, 0)) >> (value17 & 31)) << (value16 & 31));
            word2 = value7 + ((load<U32>(arg4, 12) & value6) >> (value18 & 31));
            word1 = word1 | ((U32(load<U8>(word2, 0)) >> (value13 & 31)) << (value12 & 31));
            store<U32>(arg1, 0, (word1 | ((((value5 >> 2) & 248u) >> (value11 & 31)) << (value10 & 31))));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 4u;
            ++arg5;
            word0 = arg5;
        } while (word0 != arg3);
    }
    return (arg3 << 2);
}

// 原函式 3249
U32 recordwriters3249(U32 input) {
    store<U32>(input, 0, 4554088u);
    return input;
}

// 原函式 3250
void recordwriters3250(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0;
    if (!arg5) goto branch2;
    value13 = arg4 - 2u;
    value14 = arg4 - 1u;
    value15 = U32(S32(arg4) < 4);
repeat3:;
    value5 = arg4;
    value9 = arg1;
    if (value15) goto done4;
    value6 = value14;
    value5 = value6;
    word0 = value5;
    value7 = arg1;
    value8 = value7;
    value9 = value8;
    word0 = value9;
    value10 = arg4;
    switch (((arg1 & 3u) - 1u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done6;
        default: goto done5;
    }
done8:;
    store<U8>(arg1, 0, arg3);
    value7 = arg1 + 1u;
    value6 = value13;
done7:;
    store<U8>(value7, 0, arg3);
    value5 = value6 - 1u;
    value8 = value7 + 1u;
done6:;
    store<U8>(value8, 0, arg3);
    value9 = value8 + 1u;
    value10 = value5;
    if (value5 < 4u) goto done4;
done5:;
    value5 = value10 >> 2;
    value12 = (value5 + 3u) >> 2;
    value8 = value9;
    value7 = value8;
    value6 = value7;
    value11 = value6;
    word0 = value11;
    switch (((value5 & 3u) - 1u)) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done10;
        default: goto done13;
    }
done13:;
    word0 = 0u;
    goto done9;
done12:;
    word0 = 3u;
    goto done9;
done11:;
    word0 = 2u;
    goto done9;
done10:;
    word0 = 1u;
done9:;
    value5 = word0;
repeat14:;
    switch (value5) {
        case 0: goto done18;
        case 1: goto done17;
        case 2: goto done16;
        default: goto done15;
    }
done18:;
    store<U32>(value8, 0, arg3);
    value7 = value8 + 4u;
    value5 = 1u;
    goto repeat14;
done17:;
    store<U32>(value7, 0, arg3);
    value6 = value7 + 4u;
    value5 = 2u;
    goto repeat14;
done16:;
    store<U32>(value6, 0, arg3);
    value11 = value6 + 4u;
    value5 = 3u;
    goto repeat14;
done15:;
    store<U32>(value11, 0, arg3);
    value8 = value11 + 4u;
    --value12;
    if (value12) {
        value5 = 0u;
        goto repeat14;
    }
    value5 = value10;
done4:;
    --arg5;
    value6 = value5 & 3u;
    if (!value6) goto done20;
    value5 = value9 + (value5 & 4294967292u);
    switch ((value6 - 1u)) {
        case 0: goto done21;
        case 1: goto done22;
        case 2: goto done23;
        default: goto done20;
    }
done23:;
    store<U8>(value5, 0, arg3);
    ++value5;
done22:;
    store<U8>(value5, 0, arg3);
    ++value5;
done21:;
    store<U8>(value5, 0, arg3);
done20:;
    arg1 = arg1 + arg2;
    if (arg5) goto repeat3;
branch2:;
}

// 原函式 3251
void recordwriters3251(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, word0;
    if (!arg5) goto branch2;
    value11 = arg4 & 3u;
    value12 = (arg4 + 3u) >> 2;
repeat3:;
    --arg5;
    if (!arg4) goto done4;
    value10 = value12;
    value6 = arg1;
    value7 = value6;
    value8 = value7;
    value9 = value8;
    word0 = value9;
    switch ((value11 - 1u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done6;
        default: goto done9;
    }
done9:;
    word0 = 0u;
    goto done5;
done8:;
    word0 = 3u;
    goto done5;
done7:;
    word0 = 2u;
    goto done5;
done6:;
    word0 = 1u;
done5:;
    value5 = word0;
repeat10:;
    switch (value5) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done12;
        default: goto done11;
    }
done14:;
    store<U32>(value6, 0, arg3);
    value7 = value6 + 4u;
    value5 = 1u;
    goto repeat10;
done13:;
    store<U32>(value7, 0, arg3);
    value8 = value7 + 4u;
    value5 = 2u;
    goto repeat10;
done12:;
    store<U32>(value8, 0, arg3);
    value9 = value8 + 4u;
    value5 = 3u;
    goto repeat10;
done11:;
    store<U32>(value9, 0, arg3);
    value6 = value9 + 4u;
    --value10;
    word0 = value10;
    if (!word0) goto done4;
    value5 = 0u;
    goto repeat10;
done4:;
    arg1 = arg1 + arg2;
    if (arg5) goto repeat3;
branch2:;
}

// 原函式 3252
void recordwriters3252(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    if (!arg5) goto branch2;
    value13 = arg4 - 1u;
    value14 = U32(S32(arg4) < 2);
repeat3:;
    --arg5;
    value5 = arg4;
    value6 = arg1;
    if (!(!value14)) goto branch6;
    value7 = arg4;
    if (arg1 & 2u) {
        store<U16>(arg1, 0, arg3);
        value6 = arg1 + 2u;
        value5 = 1u;
        value7 = value13;
        if (value7 < 2u) goto done5;
    }
    value5 = value7 >> 1;
    value12 = (value5 + 3u) >> 2;
    value8 = value6;
    value9 = value8;
    value10 = value9;
    value11 = value10;
    word0 = value11;
    switch (((value5 & 3u) - 1u)) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done9;
        default: goto done12;
    }
done12:;
    word0 = 0u;
    goto done8;
done11:;
    word0 = 3u;
    goto done8;
done10:;
    word0 = 2u;
    goto done8;
done9:;
    word0 = 1u;
done8:;
    value5 = word0;
repeat13:;
    switch (value5) {
        case 0: goto done17;
        case 1: goto done16;
        case 2: goto done15;
        default: goto done14;
    }
done17:;
    store<U32>(value8, 0, arg3);
    value9 = value8 + 4u;
    value5 = 1u;
    goto repeat13;
done16:;
    store<U32>(value9, 0, arg3);
    value10 = value9 + 4u;
    value5 = 2u;
    goto repeat13;
done15:;
    store<U32>(value10, 0, arg3);
    value11 = value10 + 4u;
    value5 = 3u;
    goto repeat13;
done14:;
    store<U32>(value11, 0, arg3);
    value8 = value11 + 4u;
    --value12;
    if (value12) {
        value5 = 0u;
        goto repeat13;
    }
    value5 = value7;
branch6:;
    if (value5 & 1u) {
    done5:;
        store<U16>((((value5 << 1) + value6) - 2u), 0u, arg3);
    }
    arg1 = arg1 + arg2;
    if (arg5) goto repeat3;
branch2:;
}

// 原函式 3253
void recordwriters3253(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, word0;
    if (arg5) {
        value6 = arg3 >> 16;
        value7 = arg3 >> 8;
        value11 = arg4 & 4294967292u;
        value10 = arg4 & 3u;
        value12 = U32((arg4 - 1u) < 3u);
        do {
            --arg5;
            if (!arg4) goto done4;
            value9 = 0u;
            value5 = arg1;
            value8 = arg4;
            if (value10) {
                do {
                    store<U8>(value5, 2, value6);
                    store<U8>(value5, 1, value7);
                    store<U8>(value5, 0, arg3);
                    value5 = value5 + 3u;
                    ++value9;
                    word0 = value9;
                } while (word0 != value10);
                value8 = value11;
            }
            if (value12) goto done4;
            value9 = value8 - 4u;
            word0 = value9;
            if (!(word0 & 4u)) {
                store<U8>(value5, 11, value6);
                store<U8>(value5, 10, value7);
                store<U8>(value5, 9, arg3);
                store<U8>(value5, 8, value6);
                store<U8>(value5, 7, value7);
                store<U8>(value5, 6, arg3);
                store<U8>(value5, 5, value6);
                store<U8>(value5, 4, value7);
                store<U8>(value5, 3, arg3);
                store<U8>(value5, 2, value6);
                store<U8>(value5, 1, value7);
                store<U8>(value5, 0, arg3);
                value5 = value5 + 12u;
                value8 = value9;
            }
            if (value9 < 4u) goto done4;
            do {
                store<U8>(value5, 23, value6);
                store<U8>(value5, 22, value7);
                store<U8>(value5, 21, arg3);
                store<U8>(value5, 20, value6);
                store<U8>(value5, 19, value7);
                store<U8>(value5, 18, arg3);
                store<U8>(value5, 17, value6);
                store<U8>(value5, 16, value7);
                store<U8>(value5, 15, arg3);
                store<U8>(value5, 14, value6);
                store<U8>(value5, 13, value7);
                store<U8>(value5, 12, arg3);
                store<U8>(value5, 11, value6);
                store<U8>(value5, 10, value7);
                store<U8>(value5, 9, arg3);
                store<U8>(value5, 8, value6);
                store<U8>(value5, 7, value7);
                store<U8>(value5, 6, arg3);
                store<U8>(value5, 5, value6);
                store<U8>(value5, 4, value7);
                store<U8>(value5, 3, arg3);
                store<U8>(value5, 2, value6);
                store<U8>(value5, 1, value7);
                store<U8>(value5, 0, arg3);
                value5 = value5 + 24u;
                value8 = value8 - 8u;
            } while (value8);
        done4:;
            arg1 = arg1 + arg2;
        } while (arg5);
    }
}

// 原函式 3263
void recordwriters3263(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3268
U32 recordwriters3268(U32 arg1, U32 arg2) {
    store<U32>(arg1, 96, 1u);
    return 0u;
}

// 原函式 3270
U32 recordwriters3270(U32 input) {
    store<U32>(input, 68, 1u);
    store<U32>(input, 28, 1425u);
    store<U32>(input, 4, 1426u);
    store<U64>(input, 60, 4294967297ull);
    return 1u;
}

// 原函式 3271
void recordwriters3271() {
    U32 value0 = 0, value1 = 0, value2 = 0, word0;
    value0 = stackptr + 4294967232u;
    stackptr = value0;
    value1 = strings1135(398157u, 1u, 6563404u, 6563396u);
    if (value1 == 4294967295u) goto done2;
    value2 = load<U32>(6563572u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done2;
    }
    store<U64>(value0, 16, 0ull);
    store<U64>(value0, 56, 0ull);
    store<U64>(value0, 48, 0ull);
    store<U64>(value0, 40, 0ull);
    store<U64>(value0, 32, 0ull);
    store<U64>(value0, 24, 0ull);
    store<U32>(value0, 16, value1);
    store<U64>(value0, 8, 0ull);
    store<U32>(value0, 8, 4352u);
    word0 = pushevent((value0 + 8u));
done2:;
    value1 = strings1135(398210u, 2u, 6563408u, 6563400u);
    if (value1 == 4294967295u) goto done4;
    value2 = load<U32>(6563572u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done4;
    }
    store<U64>(value0, 16, 0ull);
    store<U64>(value0, 56, 0ull);
    store<U64>(value0, 48, 0ull);
    store<U64>(value0, 40, 0ull);
    store<U64>(value0, 32, 0ull);
    store<U64>(value0, 24, 0ull);
    store<U32>(value0, 16, value1);
    store<U64>(value0, 8, 0ull);
    store<U32>(value0, 8, 4352u);
    store<U8>(value0, 20, 1u);
    word0 = pushevent((value0 + 8u));
done4:;
    clientmem::popframe(value0, 64);
}

// 原函式 3278
U32 recordwriters3278(U32 input) {
    store<U32>(input, 36, 1412u);
    store<U32>(input, 32, 1413u);
    store<U32>(input, 28, 1414u);
    store<U32>(input, 24, 1415u);
    store<U32>(input, 20, 1416u);
    store<U32>(input, 16, 1417u);
    store<U32>(input, 4, 1418u);
    store<U32>(input, 72, 1u);
    store<U32>(input, 0, 1419u);
    store<U32>(input, 60, 1u);
    return 1u;
}

// 原函式 3284
void recordwriters3284(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word1;
    word0 = 6564636u;
    if (arg4) {
        word1 = 1u;
        if (U32(load<U8>(arg4, 0)) == 49u) goto done2;
    }
    word1 = 0u;
done2:;
    store<U8>(word0, 0, word1);
}

// 原函式 3286
void recordwriters3286() {
    U32 value0 = 0, value1 = 0, value2 = 0, word0;
    value0 = stackptr + 4294967232u;
    stackptr = value0;
    value1 = strings1135(398157u, 1u, 6563404u, 6563396u);
    if (value1 == 4294967295u) goto done2;
    value2 = load<U32>(6563572u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done2;
    }
    store<U64>(value0, 16, 0ull);
    store<U64>(value0, 56, 0ull);
    store<U64>(value0, 48, 0ull);
    store<U64>(value0, 40, 0ull);
    store<U64>(value0, 32, 0ull);
    store<U64>(value0, 24, 0ull);
    store<U32>(value0, 16, value1);
    store<U64>(value0, 8, 0ull);
    store<U32>(value0, 8, 4352u);
    word0 = pushevent((value0 + 8u));
done2:;
    if (!load<U32>(6563368u, 0)) goto done4;
    value1 = strings1135(398210u, 2u, 6563408u, 6563400u);
    if (value1 == 4294967295u) goto done4;
    value2 = load<U32>(6563572u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done4;
    }
    store<U64>(value0, 16, 0ull);
    store<U64>(value0, 56, 0ull);
    store<U64>(value0, 48, 0ull);
    store<U64>(value0, 40, 0ull);
    store<U64>(value0, 32, 0ull);
    store<U64>(value0, 24, 0ull);
    store<U32>(value0, 16, value1);
    store<U64>(value0, 8, 0ull);
    store<U32>(value0, 8, 4352u);
    store<U8>(value0, 20, 1u);
    word0 = pushevent((value0 + 8u));
done4:;
    clientmem::popframe(value0, 64);
}

// 原函式 3293
void recordwriters3293(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0;
    value4 = 1.0f;
    if (!arg4) goto done2;
    if (!load<U8>(arg4, 0)) goto done2;
    value4 = F32(values460(arg4));
done2:;
    store<F32>(arg1, 96, value4);
}

// 原函式 3294
void recordwriters3294(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0;
    value4 = 1.0f;
    if (!arg4) goto done2;
    if (!load<U8>(arg4, 0)) goto done2;
    value4 = F32(values460(arg4));
done2:;
    store<F32>(arg1, 92, value4);
}

// 原函式 3295
void recordwriters3295(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = 32u;
    if (!arg4) goto done2;
    if (!load<U8>(arg4, 0)) goto done2;
    arg2 = recordreaders695(arg4);
done2:;
    store<U32>(arg1, 112, arg2);
}

// 原函式 3296
void recordwriters3296(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    arg2 = 500u;
    if (!arg4) goto done2;
    if (!load<U8>(arg4, 0)) goto done2;
    arg2 = recordreaders695(arg4);
done2:;
    store<U32>(arg1, 108, arg2);
}

// 原函式 3300
void recordwriters3300(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word1;
    word0 = 6564556u;
    word1 = 0u;
    if (!arg4) goto done2;
    word1 = 0u;
    if (!load<U8>(arg4, 0)) goto done2;
    arg1 = recordreaders695(arg4);
    word1 = U32(S32(arg1) < 0) ? 0u : U32(U32(S32(arg1) < 3) ? arg1 : 3u);
done2:;
    store<U32>(word0, 0, word1);
}

// 原函式 3309
U32 recordwriters3309(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<F64>(value4, 0, F64(load<F32>(arg1, 0)));
    store<F64>(value4, 8, F64(load<F32>(arg1, 4)));
    store<F64>(value4, 16, F64(load<F32>(arg1, 8)));
    store<F64>(value4, 24, F64(load<F32>(arg1, 12)));
    store<F64>(value4, 32, F64(load<F32>(arg1, 16)));
    store<F64>(value4, 40, F64(load<F32>(arg1, 20)));
    store<F64>(value4, 48, F64(load<F32>(arg1, 24)));
    store<F64>(value4, 56, F64(load<F32>(arg1, 28)));
    arg1 = recordreaders1876(value4, F64(arg3), arg4);
    clientmem::popframe(value4, 64);
    return arg1;
}

// 原函式 3310
U32 recordwriters3310(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<F64>(value4, 0, F64(load<F32>(arg1, 0)));
    store<F64>(value4, 8, F64(load<F32>(arg1, 4)));
    store<F64>(value4, 16, F64(load<F32>(arg1, 8)));
    store<F64>(value4, 24, F64(load<F32>(arg1, 12)));
    store<F64>(value4, 32, F64(load<F32>(arg1, 16)));
    store<F64>(value4, 40, F64(load<F32>(arg1, 20)));
    store<F64>(value4, 48, F64(load<F32>(arg1, 24)));
    store<F64>(value4, 56, F64(load<F32>(arg1, 28)));
    arg1 = recordreaders1877(value4, F64(arg3), arg4);
    clientmem::popframe(value4, 64);
    return arg1;
}

// 原函式 3316
U32 recordwriters3316(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0;
    U32 word0, word3;
    F32 value6 = 0, real0;
    arg2 = load<F32>(arg1, 0);
    real0 = arg2;
    value6 = load<F32>(arg1, 8);
    if (real0 != value6) {
        value4 = F64(arg2);
        value4 = (F64(arg3) - value4) / (F64(value6) - value4);
        word3 = value4 < 8.881784197001252e-16;
        value4 = word3 ? 0.0 : (U32(value4 > 0.9999999999999991) ? 1.0 : value4);
        store<F64>(arg4, 0, value4);
        word0 = ((0.0 - value4) * (1.0 - value4)) <= 0.0;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 3317
U32 recordwriters3317(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0;
    U32 word0, word3;
    F32 value6 = 0, real0;
    arg2 = load<F32>(arg1, 4);
    real0 = arg2;
    value6 = load<F32>(arg1, 12);
    if (real0 != value6) {
        value4 = F64(arg2);
        value4 = (F64(arg3) - value4) / (F64(value6) - value4);
        word3 = value4 < 8.881784197001252e-16;
        value4 = word3 ? 0.0 : (U32(value4 > 0.9999999999999991) ? 1.0 : value4);
        store<F64>(arg4, 0, value4);
        word0 = ((0.0 - value4) * (1.0 - value4)) <= 0.0;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 3319
void recordwriters3319(U32 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 frame = 0;
    frame = clientmem::pushframe(48);
    recordwriters1845(frame, (arg1 + 8u), arg2, arg3);
    store<U64>(arg4, 48, load<U64>(frame, 40));
    store<U64>(arg4, 40, load<U64>(frame, 32));
    store<U64>(arg4, 32, load<U64>(frame, 24));
    store<U64>(arg4, 24, load<U64>(frame, 16));
    store<U64>(arg4, 16, load<U64>(frame, 8));
    store<U64>(arg4, 8, load<U64>(frame, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 3321
void recordwriters3321(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal1, decimal2;
    if (arg3 == 0.0) {
        arg2 = arg2 + 8u;
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 8, load<U64>(arg2, 48));
        store<U64>(arg1, 0, load<U64>(arg2, 40));
        return;
    }
    value4 = load<F64>(arg2, 40);
    value5 = load<F64>(arg2, 24);
    value6 = load<F64>(arg2, 8);
    value7 = arg3 * arg3;
    decimal1 = value7 * load<F64>(arg2, 48);
    value3 = 1.0 - arg3;
    value8 = value3 * value3;
    decimal2 = value8 * load<F64>(arg2, 16);
    arg3 = (value3 + value3) * arg3;
    store<F64>(arg1, 8, (decimal1 + (decimal2 + (arg3 * load<F64>(arg2, 32)))));
    store<F64>(arg1, 0, ((value7 * value4) + ((value8 * value6) + (arg3 * value5))));
}

// 原函式 3323
U32 recordwriters3323(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
repeat2:;
    arg1 = load<U32>(arg2, 4);
    value4 = load<U32>(arg2, 0);
    value5 = arg1 == value4;
    value2 = value5 ? 0u : 9u;
    value3 = value2 + 61u;
    if (!arg1) goto done3;
    value2 = ((arg1 + value2) + 7u) & 4294967288u;
    if (S32(value3) > S32((load<U32>(arg2, 8) - value2))) goto done3;
    if (!value5) {
        store<U32>(arg1, 0, (arg1 - value4));
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U32>(arg1, 4, 1402u);
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U8>(arg1, 4, 0u);
        arg1 = load<U32>(arg2, 4) + 1u;
    }
    store<U32>(arg2, 4, (value2 + 56u));
    store<U32>(value2, 56, 1405u);
    value3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value3 + 4u));
    store<U8>(value3, 4, (value2 - arg1));
    arg1 = load<U32>(arg2, 4) + 1u;
    store<U32>(arg2, 0, arg1);
    store<U32>(arg2, 4, arg1);
    store<U32>(value2, 0, 4560700u);
    return value2;
done3:;
    browserhooks491(arg2, value3, 8u);
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 3325
void recordwriters3325(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal2;
    value5 = load<F64>(arg2, 40);
    value3 = arg3 + -1.0;
    value6 = load<F64>(arg2, 8);
    value4 = 1.0 - (arg3 + arg3);
    value7 = (arg3 * value5) + ((value3 * value6) + (value4 * load<F64>(arg2, 24)));
    store<F64>(arg1, 0, value7);
    value8 = load<F64>(arg2, 48);
    decimal2 = value3;
    value3 = load<F64>(arg2, 16);
    value4 = (arg3 * value8) + ((decimal2 * value3) + (value4 * load<F64>(arg2, 32)));
    store<F64>(arg1, 8, value4);
    if (value7 != 0.0) goto done2;
    if (value4 != 0.0) goto done2;
    if (!U32(U32(arg3 != 0.0) & U32(arg3 != 1.0))) {
        store<F64>(arg1, 8, (value8 - value3));
        store<F64>(arg1, 0, (value5 - value6));
        return;
    }
    recordwriters868(380623u);
done2:;
}

// 原函式 3326
void recordwriters3326(U32 input) {
    store<U64>(input, 8, 0ull);
    store<U64>(input, 48, 0ull);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 32, 0ull);
    store<U64>(input, 24, 0ull);
    store<U64>(input, 16, 0ull);
}

// 原函式 3329
void recordwriters3329(U32 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    recordwriters1359(value4, (arg1 + 8u), arg2, arg3);
    store<U64>((arg4 + 64u), 0u, load<U64>(value4, 56));
    store<U64>(arg4, 56, load<U64>(value4, 48));
    store<U64>(arg4, 48, load<U64>(value4, 40));
    store<U64>(arg4, 40, load<U64>(value4, 32));
    store<U64>(arg4, 32, load<U64>(value4, 24));
    store<U64>(arg4, 24, load<U64>(value4, 16));
    store<U64>(arg4, 16, load<U64>(value4, 8));
    store<U64>(arg4, 8, load<U64>(value4, 0));
    clientmem::popframe(value4, 64);
}

// 原函式 3331
void recordwriters3331(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal1, decimal2, decimal3;
    if (arg3 == 0.0) {
        arg2 = arg2 + 8u;
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 8, (load<U64>((arg2 + 64u), 0u)));
        store<U64>(arg1, 0, load<U64>(arg2, 56));
        return;
    }
    value4 = load<F64>(arg2, 56);
    value5 = load<F64>(arg2, 40);
    value6 = load<F64>(arg2, 24);
    value7 = load<F64>(arg2, 8);
    value3 = arg3 * arg3;
    value8 = value3 * arg3;
    decimal1 = value8 * (load<F64>((arg2 + 64u), 0u));
    decimal2 = value3;
    value3 = 1.0 - arg3;
    value9 = decimal2 * (value3 * 3.0);
    decimal2 = value9 * load<F64>(arg2, 48);
    decimal3 = value3;
    value3 = value3 * value3;
    value10 = decimal3 * value3;
    decimal3 = value10 * load<F64>(arg2, 16);
    arg3 = (value3 * 3.0) * arg3;
    store<F64>(arg1, 8, (decimal1 + (decimal2 + (decimal3 + (arg3 * load<F64>(arg2, 32))))));
    store<F64>(arg1, 0, ((value8 * value4) + ((value9 * value5) + ((value10 * value7) + (arg3 * value6)))));
}

// 原函式 3332
void recordwriters3332(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0;
    arg1 = arg1 + 8u;
    value3 = arg1 + (arg2 ? 16u : 32u);
    store<U32>(arg3, 4, value3);
    store<U32>(arg3, 8, (value3 + 16u));
    store<U32>(arg3, 0, (arg1 + (U32(!arg2) << 4)));
}

// 原函式 3335
U32 recordwriters3335(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
repeat2:;
    arg1 = load<U32>(arg2, 4);
    value4 = load<U32>(arg2, 0);
    value5 = arg1 == value4;
    value2 = value5 ? 0u : 9u;
    value3 = value2 + 77u;
    if (!arg1) goto done3;
    value2 = ((arg1 + value2) + 7u) & 4294967288u;
    if (S32(value3) > S32((load<U32>(arg2, 8) - value2))) goto done3;
    if (!value5) {
        store<U32>(arg1, 0, (arg1 - value4));
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U32>(arg1, 4, 1402u);
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U8>(arg1, 4, 0u);
        arg1 = load<U32>(arg2, 4) + 1u;
    }
    store<U32>(arg2, 4, (value2 + 72u));
    store<U32>(value2, 72, 1404u);
    value3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value3 + 4u));
    store<U8>(value3, 4, (value2 - arg1));
    arg1 = load<U32>(arg2, 4) + 1u;
    store<U32>(arg2, 0, arg1);
    store<U32>(arg2, 4, arg1);
    store<U32>(value2, 0, 4560892u);
    return value2;
done3:;
    browserhooks491(arg2, value3, 8u);
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 3339
void recordwriters3339(U32 input) {
    store<U64>(input, 8, 0ull);
    store<U64>((input + 64u), 0u, 0ull);
    store<U64>(input, 56, 0ull);
    store<U64>(input, 48, 0ull);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 32, 0ull);
    store<U64>(input, 24, 0ull);
    store<U64>(input, 16, 0ull);
}

// 原函式 3345
void recordwriters3345(U32 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    recordwriters1844((value4 + 8u), (arg1 + 8u), arg2, arg3);
    store<U64>(arg4, 56, load<U64>(value4, 56));
    store<U64>(arg4, 48, load<U64>(value4, 48));
    store<U64>(arg4, 40, load<U64>(value4, 40));
    store<U64>(arg4, 32, load<U64>(value4, 32));
    store<U64>(arg4, 24, load<U64>(value4, 24));
    store<U64>(arg4, 16, load<U64>(value4, 16));
    store<U64>(arg4, 8, load<U64>(value4, 8));
    clientmem::popframe(value4, 64);
}

// 原函式 3346
void recordwriters3346(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal1, decimal2, decimal3;
    F32 value9 = 0;
    if (arg3 == 0.0) {
        arg2 = arg2 + 8u;
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 8, load<U64>(arg2, 48));
        store<U64>(arg1, 0, load<U64>(arg2, 40));
        return;
    }
    value6 = load<F64>(arg2, 40);
    value7 = load<F64>(arg2, 24);
    value5 = load<F64>(arg2, 8);
    value3 = load<F64>(arg2, 16);
    decimal2 = load<F64>(arg2, 48);
    decimal3 = load<F64>(arg2, 32);
    value9 = load<F32>(arg2, 56);
    value8 = F64(value9);
    value4 = decimal3 * value8;
    decimal1 = (value3 + (decimal2 - (value4 + value4))) * arg3;
    value4 = value4 - value3;
    decimal1 = ((decimal1 + (value4 + value4)) * arg3) + value3;
    value9 = value9 + -1.0f;
    value3 = F64((value9 + value9));
    value4 = ((value3 - (value3 * arg3)) * arg3) + 1.0;
    store<F64>(arg1, 8, (decimal1 / value4));
    decimal1 = value5;
    value3 = value7 * value8;
    decimal2 = (value5 + (value6 - (value3 + value3))) * arg3;
    value5 = value3 - value5;
    store<F64>(arg1, 0, ((decimal1 + ((decimal2 + (value5 + value5)) * arg3)) / value4));
}

// 原函式 3348
U32 recordwriters3348(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
repeat2:;
    arg1 = load<U32>(arg2, 4);
    value4 = load<U32>(arg2, 0);
    value5 = arg1 == value4;
    value2 = value5 ? 0u : 9u;
    value3 = value2 + 69u;
    if (!arg1) goto done3;
    value2 = ((arg1 + value2) + 7u) & 4294967288u;
    if (S32(value3) > S32((load<U32>(arg2, 8) - value2))) goto done3;
    if (!value5) {
        store<U32>(arg1, 0, (arg1 - value4));
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U32>(arg1, 4, 1402u);
        arg1 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, (arg1 + 4u));
        store<U8>(arg1, 4, 0u);
        arg1 = load<U32>(arg2, 4) + 1u;
    }
    store<U32>(arg2, 4, (value2 + 64u));
    store<U32>(value2, 64, 1403u);
    value3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value3 + 4u));
    store<U8>(value3, 4, (value2 - arg1));
    arg1 = load<U32>(arg2, 4) + 1u;
    store<U32>(arg2, 0, arg1);
    store<U32>(arg2, 4, arg1);
    store<U32>(value2, 0, 4560796u);
    return value2;
done3:;
    browserhooks491(arg2, value3, 8u);
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 3351
void recordwriters3351(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal2;
    F64 decimal4;
    value3 = F64(load<F32>(arg2, 56));
    decimal4 = load<F64>(arg2, 40);
    value4 = load<F64>(arg2, 8);
    value5 = decimal4 - value4;
    value4 = (load<F64>(arg2, 24) - value4) * value3;
    value6 = (arg3 * ((arg3 * ((value3 * value5) - value5)) + (value5 - (value4 + value4)))) + value4;
    store<F64>(arg1, 0, value6);
    decimal4 = load<F64>(arg2, 48);
    value7 = load<F64>(arg2, 16);
    value4 = decimal4 - value7;
    decimal2 = arg3 * ((value3 * value4) - value4);
    value3 = (load<F64>(arg2, 32) - value7) * value3;
    value3 = (arg3 * (decimal2 + (value4 - (value3 + value3)))) + value3;
    store<F64>(arg1, 8, value3);
    if (value6 != 0.0) goto done2;
    if (value3 != 0.0) goto done2;
    if (!U32(U32(arg3 != 0.0) & U32(arg3 != 1.0))) {
        store<F64>(arg1, 8, value4);
        store<F64>(arg1, 0, value5);
        return;
    }
    recordwriters868(387094u);
done2:;
}

// 原函式 3352
void recordwriters3352(U32 input) {
    store<U64>(input, 8, 0ull);
    store<U32>(input, 56, 0u);
    store<U64>(input, 48, 0ull);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 32, 0ull);
    store<U64>(input, 24, 0ull);
    store<U64>(input, 16, 0ull);
}

// 原函式 3359
void recordwriters3359(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal2;
    F64 decimal4;
    value3 = F64(load<F32>(arg2, 48));
    decimal4 = load<F64>(arg2, 32);
    value4 = load<F64>(arg2, 0);
    value5 = decimal4 - value4;
    value4 = (load<F64>(arg2, 16) - value4) * value3;
    value6 = (arg3 * ((arg3 * ((value3 * value5) - value5)) + (value5 - (value4 + value4)))) + value4;
    store<F64>(arg1, 0, value6);
    decimal4 = load<F64>(arg2, 40);
    value7 = load<F64>(arg2, 8);
    value4 = decimal4 - value7;
    decimal2 = arg3 * ((value3 * value4) - value4);
    value3 = (load<F64>(arg2, 24) - value7) * value3;
    value3 = (arg3 * (decimal2 + (value4 - (value3 + value3)))) + value3;
    store<F64>(arg1, 8, value3);
    if (value6 != 0.0) goto done2;
    if (value3 != 0.0) goto done2;
    if (!U32(U32(arg3 != 0.0) & U32(arg3 != 1.0))) {
        store<F64>(arg1, 8, value4);
        store<F64>(arg1, 0, value5);
        return;
    }
    recordwriters868(387094u);
done2:;
}

// 原函式 3360
void recordwriters3360(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal2;
    value5 = load<F64>(arg2, 32);
    value3 = arg3 + -1.0;
    value6 = load<F64>(arg2, 0);
    value4 = 1.0 - (arg3 + arg3);
    value7 = (arg3 * value5) + ((value3 * value6) + (value4 * load<F64>(arg2, 16)));
    store<F64>(arg1, 0, value7);
    value8 = load<F64>(arg2, 40);
    decimal2 = value3;
    value3 = load<F64>(arg2, 8);
    value4 = (arg3 * value8) + ((decimal2 * value3) + (value4 * load<F64>(arg2, 24)));
    store<F64>(arg1, 8, value4);
    if (value7 != 0.0) goto done2;
    if (value4 != 0.0) goto done2;
    if (!U32(U32(arg3 != 0.0) & U32(arg3 != 1.0))) {
        store<F64>(arg1, 8, (value8 - value3));
        store<F64>(arg1, 0, (value5 - value6));
        return;
    }
    recordwriters868(380623u);
done2:;
}

// 原函式 3361
void recordwriters3361(U32 arg1, U32 arg2, F64 arg3) {
    F64 decimal1;
    decimal1 = load<F64>(arg2, 16);
    store<F64>(arg1, 0, (decimal1 - load<F64>(arg2, 0)));
    decimal1 = load<F64>(arg2, 24);
    store<F64>(arg1, 8, (decimal1 - load<F64>(arg2, 8)));
}

// 原函式 3362
void recordwriters3362(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal1, decimal2, decimal3;
    if (arg3 == 0.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 48));
        store<U64>(arg1, 8, load<U64>(arg2, 56));
        return;
    }
    value4 = load<F64>(arg2, 48);
    value5 = load<F64>(arg2, 32);
    value6 = load<F64>(arg2, 16);
    value7 = load<F64>(arg2, 0);
    value3 = arg3 * arg3;
    value8 = value3 * arg3;
    decimal1 = value8 * load<F64>(arg2, 56);
    decimal2 = value3;
    value3 = 1.0 - arg3;
    value9 = decimal2 * (value3 * 3.0);
    decimal2 = value9 * load<F64>(arg2, 40);
    decimal3 = value3;
    value3 = value3 * value3;
    value10 = decimal3 * value3;
    decimal3 = value10 * load<F64>(arg2, 8);
    arg3 = (value3 * 3.0) * arg3;
    store<F64>(arg1, 8, (decimal1 + (decimal2 + (decimal3 + (arg3 * load<F64>(arg2, 24))))));
    store<F64>(arg1, 0, ((value8 * value4) + ((value9 * value5) + ((value10 * value7) + (arg3 * value6)))));
}

// 原函式 3363
void recordwriters3363(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal1, decimal2, decimal3;
    F32 value9 = 0;
    if (arg3 == 0.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 32));
        store<U64>(arg1, 8, load<U64>(arg2, 40));
        return;
    }
    value5 = load<F64>(arg2, 0);
    value6 = load<F64>(arg2, 32);
    value7 = load<F64>(arg2, 16);
    value3 = load<F64>(arg2, 8);
    decimal2 = load<F64>(arg2, 40);
    decimal3 = load<F64>(arg2, 24);
    value9 = load<F32>(arg2, 48);
    value8 = F64(value9);
    value4 = decimal3 * value8;
    decimal1 = (value3 + (decimal2 - (value4 + value4))) * arg3;
    value4 = value4 - value3;
    decimal1 = ((decimal1 + (value4 + value4)) * arg3) + value3;
    value9 = value9 + -1.0f;
    value3 = F64((value9 + value9));
    value4 = ((value3 - (value3 * arg3)) * arg3) + 1.0;
    store<F64>(arg1, 8, (decimal1 / value4));
    decimal1 = value5;
    value3 = value7 * value8;
    decimal2 = (value5 + (value6 - (value3 + value3))) * arg3;
    value5 = value3 - value5;
    store<F64>(arg1, 0, ((decimal1 + ((decimal2 + (value5 + value5)) * arg3)) / value4));
}

// 原函式 3364
void recordwriters3364(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal1, decimal2;
    if (arg3 == 0.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 32));
        store<U64>(arg1, 8, load<U64>(arg2, 40));
        return;
    }
    value4 = load<F64>(arg2, 32);
    value5 = load<F64>(arg2, 16);
    value6 = load<F64>(arg2, 0);
    value7 = arg3 * arg3;
    decimal1 = value7 * load<F64>(arg2, 40);
    value3 = 1.0 - arg3;
    value8 = value3 * value3;
    decimal2 = value8 * load<F64>(arg2, 8);
    arg3 = (value3 + value3) * arg3;
    store<F64>(arg1, 8, (decimal1 + (decimal2 + (arg3 * load<F64>(arg2, 24)))));
    store<F64>(arg1, 0, ((value7 * value4) + ((value8 * value6) + (arg3 * value5))));
}

// 原函式 3365
void recordwriters3365(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal1;
    if (arg3 == 0.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    if (arg3 == 1.0) {
        store<U64>(arg1, 0, load<U64>(arg2, 16));
        store<U64>(arg1, 8, load<U64>(arg2, 24));
        return;
    }
    value3 = load<F64>(arg2, 24);
    value4 = load<F64>(arg2, 8);
    value5 = 1.0 - arg3;
    decimal1 = value5 * load<F64>(arg2, 0);
    store<F64>(arg1, 0, (decimal1 + (load<F64>(arg2, 16) * arg3)));
    store<F64>(arg1, 8, ((value5 * value4) + (value3 * arg3)));
}

// 原函式 3376
void recordwriters3376(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, F32 arg6, F32 arg7, U32 arg8, U32 arg9) {
    F32 value9 = 0, value10 = 0, real0;
    arg8 = clientmem::pushframe(16);
    value9 = load<F32>(arg5, 0);
    arg7 = value9 * arg6;
    value10 = load<F32>(arg5, 4);
    arg6 = value10 * arg6;
    real0 = load<F32>(arg3, 0) * value10;
    if (real0 > (load<F32>(arg3, 4) * value9)) {
        arg3 = arg1;
        arg1 = arg2;
        goto done2;
    }
    arg6 = -arg6;
    arg7 = -arg7;
    arg3 = arg2;
done2:;
    value9 = load<F32>(arg4, 0);
    store<F32>(arg8, 4, (load<F32>(arg4, 4) + arg6));
    store<F32>(arg8, 0, (value9 + arg7));
    recordwriters387(arg3);
    browserhooks395((arg3 + 256u), arg8);
    store<U8>(arg8, 15, 1u);
    arg5 = arg8 + 15u;
    browserhooks380((arg3 + 300u), arg5);
    store<U32>(arg3, 396, (load<U32>(arg3, 396) | 1u));
    store<U64>(arg8, 0, load<U64>(arg4, 0));
    recordwriters387(arg1);
    arg2 = arg1 + 256u;
    browserhooks395(arg2, arg8);
    store<U8>(arg8, 15, 1u);
    arg3 = arg1 + 300u;
    browserhooks380(arg3, arg5);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    value9 = load<F32>(arg4, 0);
    store<F32>(arg8, 4, (load<F32>(arg4, 4) - arg6));
    store<F32>(arg8, 0, (value9 - arg7));
    recordwriters387(arg1);
    browserhooks395(arg2, arg8);
    store<U8>(arg8, 15, 1u);
    browserhooks380(arg3, arg5);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    clientmem::popframe(arg8, 16);
}

// 原函式 3377
void recordwriters3377(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, F32 arg6, F32 arg7, U32 arg8, U32 arg9) {
    U32 frame = 0, word0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, real0, real1;
    F64 value17 = 0, value18 = 0, value19 = 0, decimal0;
    U64 value20 = 0, wide1;
    frame = clientmem::pushframe(16);
    value12 = load<F32>(arg3, 0);
    value15 = load<F32>(arg5, 0);
    value14 = load<F32>(arg3, 4);
    value16 = load<F32>(arg5, 4);
    value10 = (value12 * value15) + (value14 * value16);
    if (value10 >= 0.0f) {
        if ((__builtin_fabsf((1.0f - value10))) <= 0.000244140625f) goto done2;
        goto done6;
    }
    value15 = load<F32>(arg5, 0);
    if (!U32((__builtin_fabsf((value10 + 1.0f))) <= 0.000244140625f)) goto done6;
    arg5 = arg2;
    arg2 = arg1;
    goto done5;
done6:;
    value20 = load<U64>(arg5, 0);
    value13 = __builtin_bit_cast(F32, (U32((value20 >> (32ull & 63)))));
    value11 = __builtin_bit_cast(F32, U32(value20));
    arg3 = (value12 * value13) > (value14 * value11);
    if (arg3) {
        arg5 = arg2;
        arg2 = arg1;
        goto done8;
    }
    value14 = -value14;
    value12 = -value12;
    value16 = -value13;
    value13 = value16;
    real0 = value13;
    value15 = -value11;
    value11 = value15;
    real0 = value11;
    arg5 = arg1;
done8:;
    if (!U32(arg7 <= 0.7071067690849304f)) goto done11;
    if (value10 != 0.0f) goto done11;
    value10 = (value14 + value13) * arg6;
    real0 = (value12 + value11) * arg6;
    goto done10;
done11:;
    real0 = arg7;
    arg7 = __builtin_sqrtf(((value10 + 1.0f) * 0.5f));
    real1 = arg7;
    if (real0 > real1) goto done5;
    decimal0 = F64((arg6 / arg7));
    if (!U32(value10 >= 0.0f)) {
        value10 = value12 - value11;
        value12 = value13 - value14;
        real1 = value12;
        if (arg3) goto done12;
        value10 = -value10;
        real1 = -value12;
        goto done12;
    }
    value10 = value14 + value13;
    real1 = value12 + value11;
done12:;
    value17 = F64(real1);
    value18 = F64(value10);
    value19 = decimal0 / (__builtin_sqrt(((value17 * value17) + (value18 * value18))));
    value13 = F32((value19 * value17));
    value11 = F32((value19 * value18));
    arg7 = (value13 - value13) * value11;
    real0 = arg7;
    if (real0 != arg7) {
        value10 = 0.0f;
        real0 = 0.0f;
        goto done10;
    }
    arg1 = U32(value13 == 0.0f) & U32(value11 == 0.0f);
    value10 = arg1 ? 0.0f : value11;
    real0 = arg1 ? 0.0f : value13;
done10:;
    value12 = real0;
    value11 = load<F32>(arg4, 4) + value10;
    arg7 = load<F32>(arg4, 0) + value12;
    if (arg8) {
        arg1 = load<U32>(arg2, 260);
        if (!arg1) goto done16;
        if (S32(arg1) <= 0) goto done15;
        word0 = load<U32>(arg2, 256) + ((arg1 - 1u) << 3);
        wide1 = U64(U32(__builtin_bit_cast(U32, arg7)));
        store<U64>(word0, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, value11))) << (32ull & 63))));
        store<U8>(arg2, 404, 0u);
        goto done16;
    }
    store<F32>(frame, 4, value11);
    store<F32>(frame, 0, arg7);
    recordwriters387(arg2);
    browserhooks395((arg2 + 256u), frame);
    store<U8>(frame, 15, 1u);
    browserhooks380((arg2 + 300u), (frame + 15u));
    store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
done16:;
    value10 = value16 * arg6;
    arg6 = value15 * arg6;
    if (!arg9) {
        goto done4;
    done15:;
        __builtin_trap();
    done5:;
        value10 = value16 * arg6;
        arg6 = value15 * arg6;
    done4:;
        arg7 = load<F32>(arg4, 0);
        store<F32>(frame, 4, (load<F32>(arg4, 4) + value10));
        store<F32>(frame, 0, (arg7 + arg6));
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), frame);
        store<U8>(frame, 15, 1u);
        browserhooks380((arg2 + 300u), (frame + 15u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
    }
    store<U64>(frame, 0, load<U64>(arg4, 0));
    recordwriters387(arg5);
    arg2 = arg5 + 256u;
    browserhooks395(arg2, frame);
    store<U8>(frame, 15, 1u);
    arg1 = arg5 + 300u;
    arg3 = frame + 15u;
    browserhooks380(arg1, arg3);
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 1u));
    arg7 = load<F32>(arg4, 0);
    store<F32>(frame, 4, (load<F32>(arg4, 4) - value10));
    store<F32>(frame, 0, (arg7 - arg6));
    recordwriters387(arg5);
    browserhooks395(arg2, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(arg1, arg3);
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 1u));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 3378
void recordwriters3378(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, real2;
    U64 wide1;
    frame = clientmem::pushframe(32);
    value10 = load<F32>(arg3, 0);
    value11 = load<F32>(arg3, 4);
    value13 = load<F32>(arg2, 4);
    value14 = value10 + (value11 + value13);
    value15 = load<F32>(arg2, 0);
    value16 = (value10 + value15) - value11;
    if (arg5) {
        value9 = value11;
        value12 = value10;
        arg4 = load<U32>(arg1, 260);
        if (arg4) {
            if (S32(arg4) <= 0) goto done2;
            word0 = load<U32>(arg1, 256) + ((arg4 - 1u) << 3);
            wide1 = U64(U32(__builtin_bit_cast(U32, value16)));
            store<U64>(word0, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, value14))) << (32ull & 63))));
            store<U8>(arg1, 404, 0u);
            value13 = load<F32>(arg2, 4);
            value12 = load<F32>(arg3, 0);
            value15 = load<F32>(arg2, 0);
            value9 = load<F32>(arg3, 4);
        }
        store<F32>(frame, 12, (value10 + (value13 - value9)));
        store<F32>(frame, 8, ((value15 - value12) - value11));
        arg4 = frame + 8u;
        goto done3;
    }
    store<F32>(frame, 20, value14);
    store<F32>(frame, 16, value16);
    recordwriters387(arg1);
    arg5 = arg1 + 256u;
    value6 = frame + 16u;
    browserhooks395(arg5, value6);
    store<U8>(frame, 31, 1u);
    value7 = arg1 + 300u;
    value8 = frame + 31u;
    browserhooks380(value7, value8);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    value9 = load<F32>(arg3, 0);
    value12 = load<F32>(arg2, 0);
    real2 = load<F32>(arg2, 4);
    store<F32>(frame, 20, (value10 + (real2 - load<F32>(arg3, 4))));
    store<F32>(frame, 16, ((value12 - value9) - value11));
    recordwriters387(arg1);
    browserhooks395(arg5, value6);
    store<U8>(frame, 31, 1u);
    browserhooks380(value7, value8);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
done3:;
    store<U64>(frame, 16, load<U64>(arg4, 0));
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), (frame + 16u));
    store<U8>(frame, 31, 1u);
    browserhooks380((arg1 + 300u), (frame + 31u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    clientmem::popframe(frame, 32);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3380
void recordwriters3380(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    arg2 = clientmem::pushframe(16);
    store<U64>(arg2, 0, load<U64>(arg4, 0));
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380((arg1 + 300u), (arg2 + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    clientmem::popframe(arg2, 16);
}

// 原函式 3381
void recordwriters3381(U32 arg1, U32 arg2) {
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3384
void recordwriters3384(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real1, real2, real3, real4;
    if (S32(arg4) > 0) {
        do {
            value7 = load<F32>(arg1, 20);
            value8 = load<F32>(arg1, 12);
            value9 = load<F32>(arg1, 16);
            real1 = load<F32>(arg1, 8);
            value5 = load<F32>(arg3, 0);
            real2 = value5 * load<F32>(arg1, 0);
            value6 = load<F32>(arg3, 4);
            real1 = real1 + (real2 + (value6 * load<F32>(arg1, 4)));
            real3 = load<F32>(arg1, 32);
            real4 = value5 * load<F32>(arg1, 24);
            value4 = real3 + (real4 + (value6 * load<F32>(arg1, 28)));
            value4 = U32(value4 != 0.0f) ? (1.0f / value4) : value4;
            store<F32>(arg2, 0, (real1 * value4));
            store<F32>(arg2, 4, ((value7 + ((value5 * value8) + (value6 * value9))) * value4));
            arg2 = arg2 + 8u;
            arg3 = arg3 + 8u;
            --arg4;
        } while (arg4);
    }
}

// 原函式 3385
void recordwriters3385(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, real2, real3;
    U32 value14 = 0, word0;
    U64 value15 = 0;
    if (S32(arg4) <= 0) goto done2;
    value4 = load<F32>(arg1, 12);
    value6 = load<F32>(arg1, 4);
    value5 = load<F32>(arg1, 16);
    value7 = load<F32>(arg1, 0);
    value8 = load<F32>(arg1, 20);
    value9 = load<F32>(arg1, 8);
    if (arg4 != 1u) {
        value14 = arg4 >> 1;
        arg1 = 0u;
        do {
            value10 = load<F32>(arg3, 0);
            value11 = load<F32>(arg3, 4);
            value12 = load<F32>(arg3, 8);
            value13 = load<F32>(arg3, 12);
            store<F32>(arg2, 12, (value8 + ((value4 * value12) + (value5 * value13))));
            store<F32>(arg2, 8, (value9 + ((value7 * value12) + (value6 * value13))));
            store<F32>(arg2, 4, (value8 + ((value4 * value10) + (value5 * value11))));
            store<F32>(arg2, 0, (value9 + ((value7 * value10) + (value6 * value11))));
            arg2 = arg2 + 16u;
            arg3 = arg3 + 16u;
            ++arg1;
            word0 = arg1;
        } while (word0 != value14);
    }
    if (!(arg4 & 1u)) goto done2;
    real2 = value4;
    value15 = load<U64>(arg3, 0);
    value4 = __builtin_bit_cast(F32, U32(value15));
    real3 = value5;
    value5 = __builtin_bit_cast(F32, (U32((value15 >> (32ull & 63)))));
    store<F32>(arg2, 4, (value8 + ((real2 * value4) + (real3 * value5))));
    store<F32>(arg2, 0, (value9 + ((value7 * value4) + (value6 * value5))));
done2:;
}

// 原函式 3386
void recordwriters3386(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0;
    U32 word0;
    if (S32(arg4) <= 0) goto done2;
    value4 = load<F32>(arg1, 16);
    value5 = load<F32>(arg1, 0);
    value6 = load<F32>(arg1, 20);
    value7 = load<F32>(arg1, 8);
    if (arg4 & 1u) {
        value8 = load<F32>(arg3, 0);
        store<F32>(arg2, 4, (value6 + (value4 * load<F32>(arg3, 4))));
        store<F32>(arg2, 0, (value7 + (value5 * value8)));
        arg3 = arg3 + 8u;
        arg2 = arg2 + 8u;
    }
    if (arg4 & 2u) {
        value8 = load<F32>(arg3, 0);
        value9 = load<F32>(arg3, 4);
        value10 = load<F32>(arg3, 8);
        store<F32>(arg2, 12, (value6 + (value4 * load<F32>(arg3, 12))));
        store<F32>(arg2, 8, (value7 + (value5 * value10)));
        store<F32>(arg2, 4, (value6 + (value4 * value9)));
        store<F32>(arg2, 0, (value7 + (value5 * value8)));
        arg3 = arg3 + 16u;
        arg2 = arg2 + 16u;
    }
    if (arg4 < 4u) goto done2;
    arg1 = arg4 >> 2;
    arg4 = 0u;
    do {
        value8 = load<F32>(arg3, 0);
        value9 = load<F32>(arg3, 4);
        value10 = load<F32>(arg3, 8);
        store<F32>(arg2, 12, (value6 + (value4 * load<F32>(arg3, 12))));
        store<F32>(arg2, 8, (value7 + (value5 * value10)));
        store<F32>(arg2, 4, (value6 + (value4 * value9)));
        store<F32>(arg2, 0, (value7 + (value5 * value8)));
        value8 = load<F32>(arg3, 20);
        value9 = load<F32>(arg3, 16);
        value10 = load<F32>(arg3, 24);
        store<F32>(arg2, 28, (value6 + (value4 * load<F32>(arg3, 28))));
        store<F32>(arg2, 24, (value7 + (value5 * value10)));
        store<F32>(arg2, 20, (value6 + (value4 * value8)));
        store<F32>(arg2, 16, (value7 + (value5 * value9)));
        arg2 = arg2 + 32u;
        arg3 = arg3 + 32u;
        ++arg4;
        word0 = arg4;
    } while (word0 != arg1);
done2:;
}

// 原函式 3387
void recordwriters3387(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    if (S32(arg4) <= 0) goto done2;
    value4 = load<F32>(arg1, 20);
    value5 = load<F32>(arg1, 8);
    if (arg4 & 1u) {
        store<F32>(arg2, 0, (value5 + load<F32>(arg3, 0)));
        store<F32>(arg2, 4, (value4 + load<F32>(arg3, 4)));
        arg3 = arg3 + 8u;
        arg2 = arg2 + 8u;
    }
    if (arg4 & 2u) {
        value6 = load<F32>(arg3, 0);
        value7 = load<F32>(arg3, 4);
        value8 = load<F32>(arg3, 8);
        store<F32>(arg2, 12, (value4 + load<F32>(arg3, 12)));
        store<F32>(arg2, 8, (value5 + value8));
        store<F32>(arg2, 4, (value4 + value7));
        store<F32>(arg2, 0, (value5 + value6));
        arg3 = arg3 + 16u;
        arg2 = arg2 + 16u;
    }
    if (arg4 < 4u) goto done2;
    arg1 = arg4 >> 2;
    arg4 = 0u;
    do {
        value6 = load<F32>(arg3, 0);
        value7 = load<F32>(arg3, 4);
        value8 = load<F32>(arg3, 8);
        store<F32>(arg2, 12, (value4 + load<F32>(arg3, 12)));
        store<F32>(arg2, 8, (value5 + value8));
        store<F32>(arg2, 4, (value4 + value7));
        store<F32>(arg2, 0, (value5 + value6));
        value6 = load<F32>(arg3, 20);
        value7 = load<F32>(arg3, 16);
        value8 = load<F32>(arg3, 24);
        store<F32>(arg2, 28, (value4 + load<F32>(arg3, 28)));
        store<F32>(arg2, 24, (value5 + value8));
        store<F32>(arg2, 20, (value4 + value6));
        store<F32>(arg2, 16, (value5 + value7));
        arg2 = arg2 + 32u;
        arg3 = arg3 + 32u;
        ++arg4;
        word0 = arg4;
    } while (word0 != arg1);
done2:;
}

// 原函式 3389
void recordwriters3389(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, F32 arg6, F32 arg7, U32 arg8, U32 arg9) {
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real0;
    F32 real1, real3, real5, real6;
    U64 value14 = 0, value15 = 0, wide1, wide2;
    U32 word0, word4;
    arg9 = clientmem::pushframe(208);
    real0 = load<F32>(arg3, 0);
    arg7 = load<F32>(arg5, 0);
    real1 = load<F32>(arg3, 4);
    value10 = load<F32>(arg5, 4);
    value9 = (real0 * arg7) + (real1 * value10);
    if (U32(value9 >= 0.0f) & U32((__builtin_fabsf((1.0f - value9))) <= 0.000244140625f)) goto done2;
    value14 = load<U64>(arg3, 0);
    store<U64>(arg9, 184, value14);
    arg3 = 0u;
    value9 = __builtin_bit_cast(F32, U32(value14));
    value15 = load<U64>(arg5, 0);
    value11 = __builtin_bit_cast(F32, (U32((value15 >> (32ull & 63)))));
    real0 = value9 * value11;
    value12 = __builtin_bit_cast(F32, (U32((value14 >> (32ull & 63)))));
    real1 = value12;
    value13 = __builtin_bit_cast(F32, U32(value15));
    if (real0 > (real1 * value13)) {
        arg8 = arg1;
        arg1 = arg2;
        word0 = 0u;
        goto done3;
    }
    store<F32>(arg9, 188, (-value12));
    store<F32>(arg9, 184, (-value9));
    value10 = -value11;
    arg7 = -value13;
    arg8 = arg2;
    word0 = 1u;
done3:;
    arg5 = word0;
    store<U64>(arg9, 172, 4575657221408423936ull);
    store<U64>(arg9, 164, 0ull);
    store<F32>(arg9, 160, arg6);
    store<U32>(arg9, 156, 0u);
    store<U64>(arg9, 148, 0ull);
    store<F32>(arg9, 144, arg6);
    arg2 = U32(arg6 != 0.0f) << 4;
    store<U32>(arg9, 180, U32(U32(arg6 == 1.0f) ? arg2 : (arg2 | 2u)));
    real5 = load<F32>(arg4, 0);
    real6 = load<F32>(arg4, 4);
    word4 = recordwriters1905((arg9 + 144u), real5, real6);
    arg5 = indirect1906((arg9 + 184u), arg7, value10, arg5, word4, arg9);
    if (S32(arg5) <= 0) goto done2;
    do {
        arg2 = arg9 + (arg3 * 28u);
        wide1 = load<U64>(arg2, 8);
        wide2 = load<U64>(arg2, 16);
        real3 = load<F32>(arg2, 24);
        word0 = browserhooks642(arg8, wide1, wide2, real3);
        ++arg3;
        word0 = arg3;
    } while (word0 != arg5);
    store<U64>(arg9, 192, load<U64>(arg4, 0));
    recordwriters387(arg1);
    arg2 = arg1 + 256u;
    arg5 = arg9 + 192u;
    browserhooks395(arg2, arg5);
    store<U8>(arg9, 207, 1u);
    arg3 = arg1 + 300u;
    arg8 = arg9 + 207u;
    browserhooks380(arg3, arg8);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    value9 = load<F32>(arg4, 0);
    store<F32>(arg9, 196, (load<F32>(arg4, 4) - (value10 * arg6)));
    store<F32>(arg9, 192, (value9 - (arg7 * arg6)));
    recordwriters387(arg1);
    browserhooks395(arg2, arg5);
    store<U8>(arg9, 207, 1u);
    browserhooks380(arg3, arg8);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
done2:;
    clientmem::popframe(arg9, 208);
}

// 原函式 3397
void recordwriters3397(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557160u);
}

// 原函式 3410
void recordwriters3410(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557196u);
}

// 原函式 3425
void recordwriters3425(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557908u);
}

// 原函式 3428
void recordwriters3428(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557944u);
}

// 原函式 3430
void recordwriters3430(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0;
    value6 = load<U32>(input, 4);
    value1 = load<U32>(value6, 0);
    value4 = load<U32>(value1, 24);
    if (!value4) goto done3;
    value2 = load<U32>(value1, 32);
    value5 = value2 + (value4 << 2);
    input = value2;
    do {
        value3 = input + 4u;
        if (value6 == load<U32>(input, 0)) {
            if (value3 != value5) {
                do {
                    value2 = load<U32>(input, 4);
                    store<U32>(input, 4, 0u);
                    owners700(input, value2);
                    input = value3;
                    value3 = input + 4u;
                    word0 = value3;
                } while (word0 != value5);
                value4 = load<U32>(value1, 24);
                value2 = load<U32>(value1, 32);
            }
            input = value4 - 1u;
            store<U32>(value1, 24, input);
            owners700((value2 + (input << 2)), 0u);
            if (load<U32>(value1, 24)) goto done2;
            goto done3;
        }
        input = value3;
        word0 = input;
    } while (word0 != value5);
    goto done2;
done3:;
    recordwriters381(370772u, 0u);
    indirect1412(value1, 0u);
done2:;
}

// 原函式 3431
void recordwriters3431(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557980u);
}

// 原函式 3436
void recordwriters3436(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4557836u);
    indirect1931((arg2 + 8u), (arg1 + 8u));
}

// 原函式 3463
void recordwriters3463(U32 arg1, U32 arg2) {
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3464
U32 recordwriters3464(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4423572u);
    word0 = components1225((input + 8u));
    return input;
}

// 原函式 3467
void recordwriters3467(U32 arg1, U32 arg2) {
    store<U64>(arg1, 0, load<U64>(arg2, 1804));
    store<U32>(arg1, 8, (load<U32>((arg2 + 1812u), 0u)));
}

// 原函式 3476
void recordwriters3476(U32 input) {
    if (load<U8>(input, 372)) {
        store<U8>(input, 372, 0u);
    }
}

// 原函式 3478
void recordwriters3478(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    real1 = load<F32>(arg3, 12) + -40.0f;
    real1 = __builtin_wasm_max_f32(real1, 0.0f) + -10.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value6 + -40.0f), 0.0f)) + -10.0f;
    store<F32>(frame, 12, __builtin_wasm_max_f32(real1, 0.0f));
    const F32 maximum = __builtin_wasm_max_f32((value5 + -20.0f), 0.0f);
    store<F32>(frame, 16, (__builtin_wasm_max_f32(((U32(maximum < 400.0f) ? maximum : 400.0f) + -10.0f), 0.0f)));
    const F32 maximum2 = __builtin_wasm_max_f32((value4 + -20.0f), 0.0f);
    store<F32>(frame, 8, (__builtin_wasm_max_f32(((U32(maximum2 < 400.0f) ? maximum2 : 400.0f) + -10.0f), 0.0f)));
    recordwriters1176((frame + 24u), (arg2 + 28u), (frame + 8u));
    value4 = load<F32>(frame, 32);
    value5 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 36);
    store<F32>(arg1, 20, ((load<F32>(frame, 44) + 10.0f) + 40.0f));
    store<F32>(arg1, 12, ((value6 + 10.0f) + 40.0f));
    store<F32>(arg1, 4, ((value5 + 10.0f) + 40.0f));
    value4 = value4 + 10.0f;
    store<F32>(arg1, 8, ((U32(value4 < 400.0f) ? value4 : 400.0f) + 20.0f));
    store<F32>(arg1, 0, load<F32>(arg3, 0));
    store<F32>(arg1, 16, load<F32>(arg3, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 3506
void recordwriters3506(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F64 time_ms;
    F64 time_ms2;
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 36);
    if (load<U32>(value4, 4) == 4294967295u) {
        arg2 = 0u;
        word0 = 0u;
        value5 = load<U32>(arg3, 8);
        if (value5 == 4294967295u) goto done7;
        word0 = 0u;
        if (!load<U8>(clientmem::worldactive, 0)) goto done7;
        word0 = 0u;
        if (!load<U32>(5440920u, 0)) goto done7;
        word0 = 0u;
        word1 = load<U32>(5440928u, 0);
        value3 = load<U32>(word1, 0);
        if (!value3) goto done7;
        word0 = 0u;
        value6 = load<U32>(value3, 12);
        if (!value6) goto done7;
        word0 = 0u;
        if (value5 > 19u) goto done7;
        word0 = load<U32>(value6, 68) + (value5 << 1);
        arg2 = load<U16>(word0, 52);
        word0 = arg2 >> 8;
    done7:;
        value3 = word0;
        if (U32(load<U8>(value4, 0)) != (arg2 & 255u)) goto done8;
        if (value3 != U32(load<U8>(value4, 1))) goto done8;
        store<U32>(value4, 4, value5);
        goto done4;
    done8:;
        time_ms = clockms();
        if (time_ms < load<F64>(arg3, 0)) goto done5;
        goto done3;
    }
    value5 = U32(load<U8>(value4, 1));
    value6 = load<U8>(value4, 0);
    word0 = value6;
    arg2 = load<U32>(arg2, 40);
    if (word0 == U32(load<U8>(arg2, 0))) {
        if (U32(load<U8>(arg2, 1)) == value5) goto done9;
    }
    arg2 = 0u;
    word0 = 0u;
    value3 = load<U32>(arg3, 8);
    if (value3 == 4294967295u) goto done11;
    word0 = 0u;
    if (!load<U8>(clientmem::worldactive, 0)) goto done11;
    word0 = 0u;
    if (!load<U32>(5440920u, 0)) goto done11;
    word0 = 0u;
    word1 = load<U32>(5440928u, 0);
    arg3 = load<U32>(word1, 0);
    if (!arg3) goto done11;
    word0 = 0u;
    arg3 = load<U32>(arg3, 12);
    if (!arg3) goto done11;
    word0 = 0u;
    if (value3 > 19u) goto done11;
    word0 = load<U32>(arg3, 68) + (value3 << 1);
    arg2 = load<U16>(word0, 52);
    word0 = arg2 >> 8;
done11:;
    arg3 = word0;
    if ((arg2 & 255u) != value6) goto done12;
    if (arg3 != value5) goto done12;
    store<U32>(value4, 4, value3);
    goto done4;
done12:;
    goto done3;
done9:;
    time_ms2 = clockms();
    if (time_ms2 < load<F64>(arg3, 0)) goto done5;
    store<U8>(arg1, 56, 5u);
    store<U32>(arg1, 0, 1045220557u);
    store<U8>(arg1, 64, 1u);
    return;
done5:;
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 64, 0u);
    return;
done4:;
    store<U8>(arg1, 56, 7u);
    goto done2;
done3:;
    store<U8>(arg1, 56, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
done2:;
    store<U32>(arg1, 0, 0u);
    store<U8>(arg1, 64, 1u);
}

// 原函式 3515
void recordwriters3515(U32 arg1, U32 arg2, U32 arg3) {
    U32 word4;
    word4 = load<U8>(arg3, 44);
    store<U64>(arg1, 0, (load<U64>((arg3 + (word4 ? 32u : 16u)), 0u)));
}

// 原函式 3516
void recordwriters3516(U32 arg1, U32 arg2, U32 arg3) {
    U32 word2, word3;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 4);
    word3 = load<U8>(arg3, 12);
    store<U64>(arg1, 0, (load<U64>((word3 ? (arg3 + 4u) : word2), 0u)));
}

// 原函式 3517
void recordwriters3517(U32 arg1, U32 arg2, U32 arg3) {
    U32 word2, word3;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 0);
    word3 = load<U8>(arg3, 12);
    store<U64>(arg1, 0, (load<U64>((word3 ? (arg3 + 4u) : word2), 0u)));
}

// 原函式 3521
void recordwriters3521(U32 arg1, U32 arg2, U32 arg3) {
    switch (load<U32>(arg3, 0)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done3;
        default: goto done2;
    }
done3:;
    store<U8>(arg1, 2, 219u);
    store<U16>(arg1, 0, 30414u);
    store<U8>(arg1, 3, 1u);
    return;
done2:;
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 3, 0u);
}

// 原函式 3523
void recordwriters3523(U32 arg1, U32 arg2, U32 arg3) {
    if (U32(load<U8>(arg3, 0)) == 39u) {
        store<U8>(arg1, 2, 219u);
        store<U16>(arg1, 0, 30414u);
        store<U8>(arg1, 3, 1u);
        return;
    }
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 3, 0u);
}

// 原函式 3535
U32 recordwriters3535(U32 input) {
    U32 word0;
    store<U32>(input, 3352, 4552876u);
    store<U32>(input, 0, 4552852u);
    word0 = owners370((input + 3392u));
    owners873((input + 16u));
    return input;
}

// 原函式 3536
void recordwriters3536(U32 input) {
    input = load<U32>(input, 672);
    if (load<U8>((input + 3328u), 0u)) {
        store<U8>(input, 3328, 0u);
    }
}

// 原函式 3539
void recordwriters3539(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real1;
    frame = clientmem::pushframe(48);
    value5 = load<F32>(arg3, 0);
    value6 = load<F32>(arg3, 8);
    value7 = load<F32>(arg3, 4);
    arg2 = load<U32>(arg2, 672);
    value4 = load<F32>(arg2, 3336);
    real1 = load<F32>(arg3, 12) + -8.0f;
    real1 = __builtin_wasm_max_f32(real1, 0.0f) + -10.0f;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value7 + -8.0f), 0.0f)) + -10.0f;
    store<F32>(frame, 36, __builtin_wasm_max_f32(real1, 0.0f));
    value6 = __builtin_wasm_max_f32((value6 + -8.0f), 0.0f);
    store<F32>(frame, 40, (U32(value4 > value6) ? value6 : value4));
    value5 = __builtin_wasm_max_f32((value5 + -8.0f), 0.0f);
    store<F32>(frame, 32, (U32(value4 > value5) ? value5 : value4));
    recordwriters1179((frame + 8u), (arg2 + 8u), (frame + 32u));
    value5 = load<F32>(frame, 8);
    value6 = load<F32>(frame, 16);
    value7 = load<F32>(frame, 24);
    value8 = load<F32>(frame, 12);
    value9 = load<F32>(frame, 20);
    store<F32>(arg1, 20, ((load<F32>(frame, 28) + 10.0f) + 8.0f));
    store<F32>(arg1, 12, ((value9 + 10.0f) + 8.0f));
    store<F32>(arg1, 4, ((value8 + 10.0f) + 8.0f));
    store<F32>(arg1, 16, (((U32(value4 > value7) ? value7 : value4) + 0.0f) + 8.0f));
    store<F32>(arg1, 8, (((U32(value4 > value6) ? value6 : value4) + 0.0f) + 8.0f));
    store<F32>(arg1, 0, (((U32(value4 > value5) ? value5 : value4) + 0.0f) + 8.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 3541
U32 recordwriters3541(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4552876u);
    word0 = owners370((input + 40u));
    return input;
}

// 原函式 3543
void recordwriters3543(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4552816u);
}

// 原函式 3588
void recordwriters3588(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0;
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U64>(arg2, 8, load<U64>(arg3, 8));
    value3 = load<F32>(arg3, 16);
    store<U32>(arg2, 28, 0u);
    store<U64>(arg2, 20, 0ull);
    store<F32>(arg2, 16, value3);
    store<U32>(arg2, 20, load<U32>(arg3, 20));
    store<U32>(arg2, 24, load<U32>(arg3, 24));
    store<U32>(arg2, 28, load<U32>(arg3, 28));
    store<U32>(arg3, 28, 0u);
    store<U64>(arg3, 20, 0ull);
}

// 原函式 3599
void recordwriters3599(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U64>(arg2, 8, load<U64>(arg3, 8));
    store<U32>(arg2, 24, load<U32>(arg3, 24));
    store<U64>(arg2, 16, load<U64>(arg3, 16));
    store<U32>(arg2, 52, load<U32>(arg3, 52));
    store<U64>(arg2, 44, load<U64>(arg3, 44));
    store<U64>(arg2, 36, load<U64>(arg3, 36));
    store<U64>(arg2, 28, load<U64>(arg3, 28));
    store<F32>(arg2, 56, load<F32>(arg3, 56));
    arg1 = arg2 + 316u;
    store<U32>(arg1, 0, (arg2 + 60u));
    store<U64>(arg2, 320, 274877906944ull);
    word0 = browserhooks502(arg1, (arg3 + 316u));
    store<U64>(arg2, 364, 274877906944ull);
    arg1 = arg2 + 360u;
    store<U32>(arg1, 0, (arg2 + 328u));
    word0 = browserhooks501(arg1, (arg3 + 360u));
    store<U64>(arg2, 440, 137438953472ull);
    arg1 = arg2 + 436u;
    store<U32>(arg1, 0, (arg2 + 372u));
    word0 = browserhooks500(arg1, (arg3 + 436u));
    store<U32>(arg2, 463, load<U32>(arg3, 463));
    store<U64>(arg2, 456, load<U64>(arg3, 456));
    store<U64>(arg2, 448, load<U64>(arg3, 448));
    store<U8>(arg2, 476, 0u);
    store<U8>(arg2, 468, 0u);
    if (load<U8>(arg3, 476)) {
        arg1 = load<U32>(arg3, 468);
        store<U32>(arg3, 468, 0u);
        store<U32>(arg2, 468, arg1);
        arg1 = U32(load<U16>(arg3, 472));
        store<U8>(arg2, 476, 1u);
        store<U16>(arg2, 472, arg1);
    }
    store<U8>(arg2, 484, 0u);
    store<U8>(arg2, 480, 0u);
    if (load<U8>(arg3, 484)) {
        store<U32>(arg2, 480, load<U32>(arg3, 480));
        store<U32>(arg3, 480, 4294967295u);
        store<U8>(arg2, 484, 1u);
    }
    store<U64>(arg2, 748, 274877906944ull);
    arg1 = arg2 + 744u;
    store<U32>(arg1, 0, (arg2 + 488u));
    word0 = browserhooks502(arg1, (arg3 + 744u));
    store<U64>(arg2, 792, 274877906944ull);
    arg1 = arg2 + 788u;
    store<U32>(arg1, 0, (arg2 + 756u));
    word0 = browserhooks501(arg1, (arg3 + 788u));
    store<U64>(arg2, 868, 137438953472ull);
    arg1 = arg2 + 864u;
    store<U32>(arg1, 0, (arg2 + 800u));
    word0 = browserhooks500(arg1, (arg3 + 864u));
    store<U32>(arg2, 891, load<U32>(arg3, 891));
    store<U64>(arg2, 884, load<U64>(arg3, 884));
    store<U64>(arg2, 876, load<U64>(arg3, 876));
    store<U8>(arg2, 904, 0u);
    store<U8>(arg2, 896, 0u);
    if (load<U8>(arg3, 904)) {
        arg1 = load<U32>(arg3, 896);
        store<U32>(arg3, 896, 0u);
        store<U32>(arg2, 896, arg1);
        arg1 = U32(load<U16>(arg3, 900));
        store<U8>(arg2, 904, 1u);
        store<U16>(arg2, 900, arg1);
    }
    store<U8>(arg2, 912, 0u);
    store<U8>(arg2, 908, 0u);
    if (load<U8>(arg3, 912)) {
        store<U32>(arg2, 908, load<U32>(arg3, 908));
        store<U32>(arg3, 908, 4294967295u);
        store<U8>(arg2, 912, 1u);
    }
    store<U8>(arg2, 916, U32(load<U8>(arg3, 916)));
}

// 原函式 3605
void recordwriters3605(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U64>(arg2, 5, load<U64>(arg3, 5));
    arg1 = load<U32>(arg3, 16);
    store<U32>(arg3, 16, 0u);
    store<U32>(arg2, 16, arg1);
}

// 原函式 3615
U32 recordwriters3615(U32 input) {
    store<U32>(input, 0, 4554032u);
    indirect947((input + 8u));
    return input;
}

// 原函式 3616
void recordwriters3616(U32 input) {
    if (load<U8>((input + 1928u), 0u)) {
        store<U8>(input, 1928, 0u);
    }
}

// 原函式 3621
U32 recordwriters3621(U32 input) {
    store<U32>(input, 0, 4554060u);
    indirect946((input + 8u));
    return input;
}

// 原函式 3623
void recordwriters3623(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4294966296u);
}

// 原函式 3625
void recordwriters3625(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    value5 = load<U32>(arg2, 4);
    word0 = value5;
    value4 = load<U32>(arg2, 12);
    if (word0 == value4) goto done2;
    value2 = load<U32>(arg2, 8);
    if (value4 == value2) {
        if ((U32(load<U8>(arg2, 44)) & 8u)) goto done2;
        value3 = 1u;
        value2 = load<U8>((value4 - 1u), 0u);
        if (value2 == 95u) goto done2;
        if (S32(S8(value2)) >= 0) {
            word0 = load<U32>(arg1, 12);
            word0 = load<U32>(word0, 8) + (value2 << 2);
            if ((U32(load<U8>(word0, 0)) & 96u)) goto done2;
        }
        value3 = 0u;
        goto done2;
    }
    if (value2 != value5) goto done5;
    value4 = load<U32>(arg2, 44);
    if ((value4 & 128u)) goto done5;
    if ((value4 & 4u)) goto done2;
    value3 = 1u;
    value2 = load<U8>(value5, 0);
    if (value2 == 95u) goto done2;
    if (S32(S8(value2)) >= 0) {
        word0 = load<U32>(arg1, 12);
        word0 = load<U32>(word0, 8) + (value2 << 2);
        if ((U32(load<U8>(word0, 0)) & 96u)) goto done2;
    }
    value3 = 0u;
    goto done2;
done5:;
    value6 = load<U8>(value2, 0);
    value5 = U32(S32((value6 << 24)) >> (24 & 31));
    value4 = 1u;
    word0 = 1u;
    value2 = load<U8>((value2 - 1u), 0u);
    if (value2 == 95u) goto done7;
    if (S32(S8(value2)) >= 0) {
        word0 = 1u;
        word1 = load<U32>(arg1, 12);
        word1 = load<U32>(word1, 8) + (value2 << 2);
        if ((U32(load<U8>(word1, 0)) & 96u)) goto done7;
    }
    word0 = 0u;
done7:;
    value3 = word0;
    if (value5 == 95u) goto done9;
    if (S32(value5) >= 0) {
        word0 = load<U32>(arg1, 12);
        word0 = load<U32>(word0, 8) + (value6 << 2);
        if ((U32(load<U8>(word0, 0)) & 96u)) goto done9;
    }
    value4 = 0u;
done9:;
    value3 = U32(value3 != value4);
done2:;
    if (value3 != U32(load<U8>(arg1, 20))) {
        store<U32>(arg2, 0, 4294966302u);
        store<U32>(arg2, 40, load<U32>(arg1, 4));
        return;
    }
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3634
void recordwriters3634(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    word0 = load<U32>(arg2, 16);
    value2 = word0 + ((load<U32>(arg1, 20) - 1u) * 12u);
    word0 = value2;
    if (!load<U8>(word0, 8)) goto done2;
    word0 = load<U32>(value2, 4);
    value5 = load<U32>(value2, 0);
    value3 = word0 - value5;
    word0 = value3;
    word1 = load<U32>(arg2, 12);
    value4 = load<U32>(arg2, 8);
    if (S32(word0) > S32((word1 - value4))) goto done2;
    value2 = 0u;
    if (S32(value3) <= 0) goto done3;
    do {
        word0 = load<U8>((value2 + value5), 0u);
        if (word0 != U32(load<U8>((value2 + value4), 0u))) goto done2;
        ++value2;
        word1 = value2;
    } while (value3 != word1);
    goto done3;
done3:;
    store<U32>(arg2, 0, 4294966302u);
    store<U32>(arg2, 8, (value3 + value4));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3637
void recordwriters3637(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    value3 = load<U32>(arg1, 8);
    word0 = value3;
    word1 = load<U32>(arg2, 20);
    value2 = load<U32>(arg2, 16);
    word2 = value2;
    if (word0 <= (sdiv<S32>((word1 - word2), 12u))) {
        --value3;
        word1 = value3;
        if (load<U8>((value2 + (word1 * 12u)), 8u)) {
            value2 = value2 + (value3 * 12u);
            value5 = load<U32>(value2, 4);
            value4 = load<U32>(value2, 0);
            value6 = value5 - value4;
            word0 = value6;
            word1 = load<U32>(arg2, 12);
            value3 = load<U32>(arg2, 8);
            word2 = value3;
            if (S32(word0) > S32((word1 - word2))) goto done4;
            if (value4 != value5) {
                value2 = value3;
                do {
                    word0 = load<U8>(value4, 0);
                    if (word0 != U32(load<U8>(value2, 0))) goto done4;
                    ++value2;
                    ++value4;
                    word0 = value4;
                } while (word0 != value5);
            }
            store<U32>(arg2, 0, 4294966302u);
            store<U32>(arg2, 8, (value3 + value6));
            store<U32>(arg2, 40, load<U32>(arg1, 4));
            return;
        done4:;
        }
        store<U32>(arg2, 0, 4294966303u);
        store<U32>(arg2, 40, 0u);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3638
void recordwriters3638(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = load<U32>(arg2, 8);
    if (value2 == load<U32>(arg2, 12)) goto done2;
    if (!load<U8>(value2, 0)) goto done2;
    store<U32>(arg2, 0, 4294966301u);
    store<U32>(arg2, 8, (value2 + 1u));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3644
void recordwriters3644(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    value2 = load<U32>(arg2, 8);
    if (value2 == load<U32>(arg2, 12)) goto done2;
    word0 = load<U8>(value2, 0);
    if (word0 != U32(load<U8>(arg1, 20))) goto done2;
    store<U32>(arg2, 0, 4294966301u);
    store<U32>(arg2, 8, (value2 + 1u));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3647
void recordwriters3647(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    value2 = load<U32>(arg2, 8);
    if (value2 == load<U32>(arg2, 12)) goto done2;
    word0 = load<U8>(value2, 0);
    if (word0 != U32(load<U8>(arg1, 8))) goto done2;
    store<U32>(arg2, 0, 4294966301u);
    store<U32>(arg2, 8, (value2 + 1u));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
    return;
done2:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
}

// 原函式 3648
void recordwriters3648(U32 arg1, U32 arg2) {
    U32 word0;
    if (load<U8>(arg2, 48)) {
        word0 = load<U32>(arg2, 8);
        if (word0 != load<U32>(arg2, 4)) goto done3;
        if ((U32(load<U8>(arg2, 44)) & 1u)) goto done3;
        goto done2;
    }
    if (!load<U8>(arg1, 8)) goto done3;
    word0 = load<U32>(arg2, 8) - 1u;
    switch ((U32(load<U8>(word0, 0)) - 10u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done5;
        default: goto done3;
    }
done5:;
    goto done2;
done3:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
    return;
done2:;
    store<U32>(arg2, 0, 4294966302u);
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 3649
void recordwriters3649(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = load<U32>(arg2, 8);
    if (value2 != load<U32>(arg2, 12)) goto done3;
    if ((U32(load<U8>(arg2, 44)) & 2u)) goto done3;
    goto done2;
done3:;
    if (!load<U8>(arg1, 8)) goto done4;
    switch ((U32(load<U8>(value2, 0)) - 10u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done5;
        default: goto done4;
    }
done5:;
    goto done2;
done4:;
    store<U32>(arg2, 0, 4294966303u);
    store<U32>(arg2, 40, 0u);
    return;
done2:;
    store<U32>(arg2, 0, 4294966302u);
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 3650
void recordwriters3650(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg2, 0, 4294966302u);
    word0 = load<U32>(arg2, 16);
    word0 = (word0 + (load<U32>(arg1, 8) * 12u)) - 12u;
    store<U32>(word0, 0, load<U32>(arg2, 8));
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 3651
void recordwriters3651(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    store<U32>(arg2, 0, 4294966302u);
    value2 = load<U32>(arg2, 8);
    word0 = load<U32>(arg2, 16);
    value3 = (word0 + (load<U32>(arg1, 8) * 12u)) - 12u;
    store<U8>(value3, 8, 1u);
    store<U32>(value3, 4, value2);
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 3652
void recordwriters3652(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    store<U32>(arg3, 0, 4294966302u);
    if (arg2 != U32(load<U8>(arg1, 32))) {
        store<U32>(arg3, 40, load<U32>(arg1, 4));
        word0 = load<U32>(arg3, 28);
        word0 = word0 + (load<U32>(arg1, 20) << 3);
        store<U32>(word0, 4, load<U32>(arg3, 8));
        value3 = load<U32>(arg1, 28);
        word0 = value3;
        arg1 = load<U32>(arg1, 24);
        if (word0 == arg1) goto done2;
        arg2 = arg1 - 1u;
        value4 = load<U32>(arg3, 16);
        arg3 = load<U32>(arg3, 12);
        value7 = (value3 - arg1) & 3u;
        if (value7) {
            do {
                value6 = value4 + (arg2 * 12u);
                store<U8>(value6, 8, 0u);
                store<U32>(value6, 4, arg3);
                store<U32>(value6, 0, arg3);
                ++arg2;
                ++value5;
                word0 = value5;
            } while (word0 != value7);
        }
        if ((value3 + (arg1 ^ 4294967295u)) < 3u) goto done2;
        value3 = value3 - 5u;
        do {
            arg1 = value4 + (arg2 * 12u);
            store<U8>(arg1, 8, 0u);
            store<U32>(arg1, 4, arg3);
            store<U32>(arg1, 0, arg3);
            store<U32>(arg1, 12, arg3);
            store<U8>(arg1, 20, 0u);
            store<U32>(arg1, 16, arg3);
            store<U8>(arg1, 32, 0u);
            store<U32>(arg1, 28, arg3);
            store<U32>(arg1, 24, arg3);
            store<U8>(arg1, 44, 0u);
            store<U32>(arg1, 40, arg3);
            store<U32>(arg1, 36, arg3);
            arg1 = U32(arg2 == value3);
            arg2 = arg2 + 4u;
        } while (!arg1);
        goto done2;
    }
    store<U32>(arg3, 40, load<U32>(arg1, 8));
done2:;
}

// 原函式 3653
void recordwriters3653(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value4 = load<U32>(arg2, 28);
    value5 = load<U32>(arg1, 20);
    value2 = value4 + (value5 << 3);
    if (load<U32>(arg2, 0) == 4294966305u) {
        value3 = load<U32>(value2, 0) + 1u;
        store<U32>(value2, 0, value3);
        value6 = load<U32>(arg1, 16);
        value2 = U32(value3 < value6);
        value7 = load<U32>(arg1, 12);
        if (value3 >= value6) goto done4;
        if (value3 < value7) goto done4;
        word0 = load<U32>((value4 + (value5 << 3)), 4u);
        value2 = U32(U32(word0 != load<U32>(arg2, 8)) & U32(value3 < value6));
    done4:;
        if (!value2) goto done5;
        if (value3 < value7) goto done5;
        store<U32>(arg2, 0, 4294966304u);
        return;
    done5:;
        store<U32>(arg2, 0, 4294966302u);
        if (value2) {
            store<U32>(arg2, 40, load<U32>(arg1, 4));
            store<U32>((value4 + (value5 << 3)), 4u, load<U32>(arg2, 8));
            value3 = load<U32>(arg1, 28);
            word0 = value3;
            value4 = load<U32>(arg1, 24);
            if (word0 == value4) goto done2;
            value2 = value4 - 1u;
            value5 = load<U32>(arg2, 16);
            arg2 = load<U32>(arg2, 12);
            value7 = (value3 - value4) & 3u;
            if (value7) {
                arg1 = 0u;
                do {
                    value6 = value5 + (value2 * 12u);
                    store<U8>(value6, 8, 0u);
                    store<U32>(value6, 4, arg2);
                    store<U32>(value6, 0, arg2);
                    ++value2;
                    ++arg1;
                    word0 = arg1;
                } while (word0 != value7);
            }
            if ((value3 + (value4 ^ 4294967295u)) < 3u) goto done2;
            value3 = value3 - 5u;
            do {
                arg1 = value5 + (value2 * 12u);
                store<U8>(arg1, 8, 0u);
                store<U32>(arg1, 4, arg2);
                store<U32>(arg1, 0, arg2);
                store<U32>(arg1, 12, arg2);
                store<U8>(arg1, 20, 0u);
                store<U32>(arg1, 16, arg2);
                store<U8>(arg1, 32, 0u);
                store<U32>(arg1, 28, arg2);
                store<U32>(arg1, 24, arg2);
                store<U8>(arg1, 44, 0u);
                store<U32>(arg1, 40, arg2);
                store<U32>(arg1, 36, arg2);
                arg1 = U32(value2 == value3);
                value2 = value2 + 4u;
            } while (!arg1);
            goto done2;
        }
        store<U32>(arg2, 40, load<U32>(arg1, 8));
        return;
    }
    store<U32>(value2, 0, 0u);
    value2 = load<U32>(arg1, 16);
    word0 = value2;
    if (!word0) goto done10;
    if (load<U32>(arg1, 12)) goto done10;
    store<U32>(arg2, 0, 4294966304u);
    return;
done10:;
    store<U32>(arg2, 0, 4294966302u);
    if (value2) {
        store<U32>(arg2, 40, load<U32>(arg1, 4));
        store<U32>((value4 + (value5 << 3)), 4u, load<U32>(arg2, 8));
        value3 = load<U32>(arg1, 28);
        word0 = value3;
        value4 = load<U32>(arg1, 24);
        if (word0 == value4) goto done2;
        value2 = value4 - 1u;
        value5 = load<U32>(arg2, 16);
        arg2 = load<U32>(arg2, 12);
        value7 = (value3 - value4) & 3u;
        if (value7) {
            arg1 = 0u;
            do {
                value6 = value5 + (value2 * 12u);
                store<U8>(value6, 8, 0u);
                store<U32>(value6, 4, arg2);
                store<U32>(value6, 0, arg2);
                ++value2;
                ++arg1;
                word0 = arg1;
            } while (word0 != value7);
        }
        if ((value3 + (value4 ^ 4294967295u)) < 3u) goto done2;
        value3 = value3 - 5u;
        do {
            arg1 = value5 + (value2 * 12u);
            store<U8>(arg1, 8, 0u);
            store<U32>(arg1, 4, arg2);
            store<U32>(arg1, 0, arg2);
            store<U32>(arg1, 12, arg2);
            store<U8>(arg1, 20, 0u);
            store<U32>(arg1, 16, arg2);
            store<U8>(arg1, 32, 0u);
            store<U32>(arg1, 28, arg2);
            store<U32>(arg1, 24, arg2);
            store<U8>(arg1, 44, 0u);
            store<U32>(arg1, 40, arg2);
            store<U32>(arg1, 36, arg2);
            arg1 = U32(value2 == value3);
            value2 = value2 + 4u;
        } while (!arg1);
        goto done2;
    }
    store<U32>(arg2, 40, load<U32>(arg1, 8));
done2:;
}

// 原函式 3654
void recordwriters3654(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4294966305u);
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 3657
void recordwriters3657(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg3, 0, 4294966302u);
    store<U32>(arg3, 40, (load<U32>((arg1 + (arg2 ? 8u : 4u)), 0u)));
}

// 原函式 3658
void recordwriters3658(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4294966304u);
}

// 原函式 3661
void recordwriters3661(U32 input) {
    if (load<U8>((input + 1664u), 0u)) {
        store<U8>(input, 1664, 0u);
    }
    if (load<U8>(input, 976)) {
        store<U8>(input, 976, 0u);
    }
}

// 原函式 3668
U32 recordwriters3668(U32 input) {
    store<U32>(input, 0, 4429608u);
    owners1032((input + 8u));
    return input;
}

// 原函式 3672
void recordwriters3672(U32 input) {
    U32 value1 = 0;
    if (load<U8>((input + 1688u), 0u)) {
        store<U8>(input, 1688, 0u);
    }
    if (load<U8>(input, 960)) {
        store<U8>(input, 960, 0u);
    }
    if (load<U8>((input + 1108u), 0u)) {
        store<U8>(input, 1108, 0u);
    }
    value1 = load<U32>(input, 988);
    if (load<U8>(value1, 12584)) {
        store<U8>(value1, 12584, 0u);
    }
    if (load<U8>((input + 1236u), 0u)) {
        store<U8>(input, 1236, 0u);
    }
    if (load<U8>((input + 1408u), 0u)) {
        store<U8>(input, 1408, 0u);
    }
}

// 原函式 3682
void recordwriters3682(U32 input) {
    store<U32>(5326336u, 0, 4429608u);
    owners1032(5326344u);
}

// 原函式 3690
void recordwriters3690(U32 input) {
    if (load<U8>((input + 4656u), 0u)) {
        store<U8>(input, 4656, 0u);
    }
    if (load<U8>((input + 4600u), 0u)) {
        store<U8>(input, 4600, 0u);
    }
    if (load<U8>(input, 240)) {
        store<U8>(input, 240, 0u);
    }
    if (load<U8>(input, 488)) {
        store<U8>(input, 488, 0u);
    }
    if (load<U8>((input + 1368u), 0u)) {
        store<U8>(input, 1368, 0u);
    }
    if (load<U8>((input + 2256u), 0u)) {
        store<U8>(input, 2256, 0u);
    }
    if (load<U8>((input + 3144u), 0u)) {
        store<U8>(input, 3144, 0u);
    }
    if (load<U8>((input + 4032u), 0u)) {
        store<U8>(input, 4032, 0u);
    }
}

// 原函式 3693
void recordwriters3693(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0;
    frame = clientmem::pushframe(80);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 12);
    store<U32>(frame, 16, 1137180672u);
    store<U32>(frame, 8, 1137180672u);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    store<U32>(frame, 24, (arg2 + 24u));
    store<U32>(frame, 28, (frame + 8u));
    if (load<U8>((arg2 + 4656u), 0u)) goto done2;
    buffers2017((frame + 32u), (frame + 24u));
    store<U64>((arg2 + 4608u), 0u, load<U64>(frame, 32));
    store<U64>((arg2 + 4616u), 0u, load<U64>(frame, 40));
    store<U64>((arg2 + 4624u), 0u, load<U64>(frame, 48));
    store<U64>((arg2 + 4632u), 0u, load<U64>(frame, 56));
    store<U64>((arg2 + 4640u), 0u, (load<U64>((frame + 64u), 0u)));
    store<U64>((arg2 + 4648u), 0u, load<U64>(frame, 72));
    if (load<U8>(arg2, 4656)) goto done2;
    store<U8>(arg2, 4656, 1u);
done2:;
    value4 = load<F32>((arg2 + 4612u), 0u);
    value5 = load<F32>((arg2 + 4620u), 0u);
    store<F32>(arg1, 20, ((load<F32>((arg2 + 4628u), 0u)) + 20.0f));
    store<U32>(arg1, 16, 1137836032u);
    store<F32>(arg1, 12, (value5 + 20.0f));
    store<U32>(arg1, 8, 1137836032u);
    store<F32>(arg1, 4, (value4 + 20.0f));
    store<U32>(arg1, 0, 1137836032u);
    clientmem::popframe(frame, 80);
}

// 原函式 3695
U32 recordwriters3695(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552672u);
    value1 = input + 4696u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 6136u));
    word0 = owners370((input + 5480u));
    word0 = owners370(value1);
    owners663((input + 32u));
    return input;
}

// 原函式 3697
void recordwriters3697(U32 input) {
    if (load<U8>((input + 3320u), 0u)) {
        store<U8>(input, 3320, 0u);
    }
    if (load<U8>((input + 3264u), 0u)) {
        store<U8>(input, 3264, 0u);
    }
    if (load<U8>(input, 240)) {
        store<U8>(input, 240, 0u);
    }
    if (load<U8>((input + 1120u), 0u)) {
        store<U8>(input, 1120, 0u);
    }
    if (load<U8>((input + 2008u), 0u)) {
        store<U8>(input, 2008, 0u);
    }
    if (load<U8>((input + 2896u), 0u)) {
        store<U8>(input, 2896, 0u);
    }
}

// 原函式 3699
void recordwriters3699(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0;
    frame = clientmem::pushframe(80);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 12);
    store<U32>(frame, 16, 1137180672u);
    store<U32>(frame, 8, 1137180672u);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    store<U32>(frame, 24, (arg2 + 24u));
    store<U32>(frame, 28, (frame + 8u));
    if (load<U8>((arg2 + 3320u), 0u)) goto done2;
    buffers2022((frame + 32u), (frame + 24u));
    store<U64>((arg2 + 3272u), 0u, load<U64>(frame, 32));
    store<U64>((arg2 + 3280u), 0u, load<U64>(frame, 40));
    store<U64>((arg2 + 3288u), 0u, load<U64>(frame, 48));
    store<U64>((arg2 + 3296u), 0u, load<U64>(frame, 56));
    store<U64>((arg2 + 3304u), 0u, (load<U64>((frame + 64u), 0u)));
    store<U64>((arg2 + 3312u), 0u, load<U64>(frame, 72));
    if (load<U8>(arg2, 3320)) goto done2;
    store<U8>(arg2, 3320, 1u);
done2:;
    value4 = load<F32>((arg2 + 3276u), 0u);
    value5 = load<F32>((arg2 + 3284u), 0u);
    store<F32>(arg1, 20, ((load<F32>((arg2 + 3292u), 0u)) + 20.0f));
    store<U32>(arg1, 16, 1137836032u);
    store<F32>(arg1, 12, (value5 + 20.0f));
    store<U32>(arg1, 8, 1137836032u);
    store<F32>(arg1, 4, (value4 + 20.0f));
    store<U32>(arg1, 0, 1137836032u);
    clientmem::popframe(frame, 80);
}

// 原函式 3701
U32 recordwriters3701(U32 input) {
    store<U32>(input, 0, 4552700u);
    owners718((input + 24u));
    return input;
}

// 原函式 3703
void recordwriters3703(U32 input) {
    if (load<U8>((input + 8328u), 0u)) {
        store<U8>(input, 8328, 0u);
    }
    if (load<U8>((input + 8272u), 0u)) {
        store<U8>(input, 8272, 0u);
    }
    if (load<U8>((input + 1040u), 0u)) {
        store<U8>(input, 1040, 0u);
    }
    if (load<U8>(input, 912)) {
        store<U8>(input, 912, 0u);
    }
    if (load<U8>((input + 2056u), 0u)) {
        store<U8>(input, 2056, 0u);
    }
    if (load<U8>((input + 1928u), 0u)) {
        store<U8>(input, 1928, 0u);
    }
    if (load<U8>((input + 4040u), 0u)) {
        store<U8>(input, 4040, 0u);
    }
    if (load<U8>((input + 2944u), 0u)) {
        store<U8>(input, 2944, 0u);
    }
    if (load<U8>((input + 3832u), 0u)) {
        store<U8>(input, 3832, 0u);
    }
    if (load<U8>((input + 5048u), 0u)) {
        store<U8>(input, 5048, 0u);
    }
    if (load<U8>((input + 4920u), 0u)) {
        store<U8>(input, 4920, 0u);
    }
    if (load<U8>((input + 5928u), 0u)) {
        store<U8>(input, 5928, 0u);
    }
    if (load<U8>((input + 6816u), 0u)) {
        store<U8>(input, 6816, 0u);
    }
    if (load<U8>((input + 7864u), 0u)) {
        store<U8>(input, 7864, 0u);
    }
    if (load<U8>((input + 7708u), 0u)) {
        store<U8>(input, 7708, 0u);
    }
}

// 原函式 3705
void recordwriters3705(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 12);
    store<U32>(frame, 40, 1137180672u);
    store<U32>(frame, 32, 1137180672u);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    recordwriters2028((frame + 8u), (arg2 + 24u), (frame + 32u));
    value4 = load<F32>(frame, 12);
    value5 = load<F32>(frame, 20);
    value6 = load<F32>(frame, 28);
    store<U32>(arg1, 16, 1137836032u);
    store<U32>(arg1, 8, 1137836032u);
    store<U32>(arg1, 0, 1137836032u);
    store<F32>(arg1, 20, (value6 + 20.0f));
    store<F32>(arg1, 12, (value5 + 20.0f));
    store<F32>(arg1, 4, (value4 + 20.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 3707
U32 recordwriters3707(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552728u);
    value1 = input + 8368u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 9808u));
    word0 = owners370((input + 9152u));
    word0 = owners370(value1);
    owners662((input + 32u));
    return input;
}

// 原函式 3708
void recordwriters3708(U32 input) {
    if (load<U8>((input + 3816u), 0u)) {
        store<U8>(input, 3816, 0u);
    }
    if (load<U8>((input + 3760u), 0u)) {
        store<U8>(input, 3760, 0u);
    }
    if (load<U8>((input + 1372u), 0u)) {
        store<U8>(input, 1372, 0u);
    }
    if (load<U8>((input + 1628u), 0u)) {
        store<U8>(input, 1628, 0u);
    }
    if (load<U8>((input + 3280u), 0u)) {
        store<U8>(input, 3280, 0u);
    }
}

// 原函式 3711
void recordwriters3711(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    real1 = load<F32>(arg3, 12) + -20.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    recordwriters2034((frame + 24u), (arg2 + 16u), (frame + 8u));
    value4 = load<F32>(frame, 24);
    value5 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value8 = load<F32>(frame, 40);
    store<F32>(arg1, 20, (load<F32>(frame, 44) + 20.0f));
    store<F32>(arg1, 16, (value8 + 20.0f));
    store<F32>(arg1, 12, (value7 + 20.0f));
    store<F32>(arg1, 8, (value6 + 20.0f));
    store<F32>(arg1, 4, (value5 + 20.0f));
    store<F32>(arg1, 0, (value4 + 20.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 3713
U32 recordwriters3713(U32 input) {
    U32 value1 = 0, word0;
    store<U32>(input, 0, 4552756u);
    value1 = input + 3856u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 5296u));
    word0 = owners370((input + 4640u));
    word0 = owners370(value1);
    owners724((input + 24u));
    return input;
}

// 原函式 3723
void recordwriters3723(U32 input) {
    store<U8>(5582817u, 0, 0u);
}

// 原函式 3724
void recordwriters3724(U32 input) {
    U32 value1 = 0, value2 = 0;
    value1 = load<U32>(5582804u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(5582812u, 0);
        value2 = load<U32>(5582808u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(5582812u, 0);
            goto done3;
        }
        store<U32>(value1, 4, input);
    done3:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(5582804u, 0, 0ull);
        store<U32>(5582812u, 0, 0u);
    }
}

// 原函式 3735
U32 recordwriters3735() {
    U32 value0 = 0;
    if (load<U8>(6490484u, 0)) {
        return load<U32>(6490480u, 0);
    }
    value0 = localization399(73014825166ull);
    store<U8>(6490484u, 0, 1u);
    store<U32>(6490480u, 0, value0);
    return value0;
}

// 原函式 3738
U32 recordwriters3738() {
    U32 value0 = 0;
    if (load<U8>(6490476u, 0)) {
        return load<U32>(6490472u, 0);
    }
    value0 = localization399(51540023200ull);
    store<U8>(6490476u, 0, 1u);
    store<U32>(6490472u, 0, value0);
    return value0;
}

// 原函式 3739
void recordwriters3739(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 22, load<U64>(arg3, 22));
    store<U64>(arg1, 16, load<U64>(arg3, 16));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U8>(arg1, 30, 1u);
}

// 原函式 3740
void recordwriters3740(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 0) - 25373u;
    arg2 = load<U32>(word0, 0);
    if (!load<U8>(arg2, 0)) {
        store<U8>(arg1, 0, 0u);
        store<U8>(arg1, 30, 0u);
        return;
    }
    arg2 = load<U32>(arg2, 1388);
    store<U64>(arg1, 22, load<U64>(arg2, 42));
    store<U64>(arg1, 16, load<U64>(arg2, 36));
    store<U64>(arg1, 8, load<U64>(arg2, 28));
    store<U64>(arg1, 0, load<U64>(arg2, 20));
    store<U8>(arg1, 30, 1u);
}

// 原函式 3741
void recordwriters3741(U32 input) {
    U32 value1 = 0;
    if (load<U8>((input + 2488u), 0u)) {
        store<U8>(input, 2488, 0u);
    }
    if (load<U8>((input + 1168u), 0u)) {
        store<U8>(input, 1168, 0u);
    }
    if (load<U8>((input + 1044u), 0u)) {
        store<U8>(input, 1044, 0u);
    }
    value1 = load<U32>((input + 1048u), 0u);
    if (load<U8>(input, 232)) {
        store<U8>(input, 232, 0u);
    }
    recordwriters2144(value1);
    if (load<U8>((input + 2368u), 0u)) {
        store<U8>(input, 2368, 0u);
    }
    if (load<U8>((input + 1392u), 0u)) {
        store<U8>(input, 1392, 0u);
    }
    if (load<U8>((input + 2208u), 0u)) {
        store<U8>(input, 2208, 0u);
    }
}

// 原函式 3745
U32 recordwriters3745(U32 input) {
    store<U32>(input, 0, 4429716u);
    owners958((input + 8u));
    return input;
}

// 原函式 3746
U32 recordwriters3746(U32 input) {
    store<U32>(input, 0, 4556820u);
    return input;
}

// 原函式 3747
void recordwriters3747(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1, word2;
    arg2 = load<U32>(arg2, 0);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        value3 = load<U8>(clientmem::worldactive, 0);
        word2 = value3;
        if (load<U8>((word2 ? clientmem::worldbase : 0u), 9u)) goto done4;
    }
    store<U16>(arg1, 0, 0u);
    return;
done4:;
    arg3 = 0u;
    word1 = load<U32>(arg2, 0);
    value7 = load<U32>(word1, 0);
    word1 = value7 + (load<U32>((value3 ? clientmem::worldbase : 0u), 1396u));
    store<U8>(arg1, 0, U32(load<U8>(word1, 84)));
    value8 = value7 - 1u;
    value4 = 1u;
    do {
        if (value4 == 1u) goto done7;
        value3 = arg3 & 255u;
        word0 = value3;
        if (word0 > 8u) goto done7;
        value5 = value4 * 10u;
        arg2 = value3 + 1u;
        if ((1u - arg3) & 1u) {
            arg2 = arg2 & 255u;
            word2 = load<U32>((((arg2 + value5) << 2) + 5650824u), 0u);
            arg3 = U32(word2 ? U32(U32(arg2 < value3) ? value3 : arg2) : arg3);
            arg2 = value3 + 2u;
        }
        if (value3 == 8u) goto done7;
        do {
            value6 = arg3 & 255u;
            value3 = arg2 & 255u;
            word2 = load<U32>((((value3 + value5) << 2) + 5650824u), 0u);
            value3 = word2 ? U32(U32(value3 < value6) ? value6 : value3) : arg3;
            value6 = value3 & 255u;
            arg3 = (arg2 + 1u) & 255u;
            word2 = load<U32>((((arg3 + value5) << 2) + 5650824u), 0u);
            arg3 = U32(word2 ? U32(U32(arg3 < value6) ? value6 : arg3) : value3);
            arg2 = arg2 + 2u;
            word0 = arg2;
        } while (word0 != 10u);
    done7:;
        ++value4;
        word0 = value4;
    } while (word0 != 119u);
    word0 = arg1;
    arg1 = U32(value7 < 3u) ? value8 : 0u;
    word1 = arg1;
    arg2 = arg3 & 255u;
    arg3 = arg1 + arg2;
    arg1 = arg1 + 6u;
    arg1 = U32(U32(arg2 < 4u) ? (word1 + 4u) : U32(U32(S32(arg1) > S32(arg3)) ? arg3 : arg1)) & 255u;
    arg1 = U32(arg1 < 7u) ? arg1 : 7u;
    store<U8>(word0, 1, U32(U32(arg1 > 4u) ? arg1 : 4u));
}

// 原函式 3749
void recordwriters3749(U32 input) {
    if (load<U8>((input + 13888u), 0u)) {
        store<U8>(input, 13888, 0u);
    }
    if (load<U8>((input + 12568u), 0u)) {
        store<U8>(input, 12568, 0u);
    }
    if (load<U8>((input + 12412u), 0u)) {
        store<U8>(input, 12412, 0u);
    }
    if (load<U8>((input + 12320u), 0u)) {
        store<U8>(input, 12320, 0u);
    }
    if (load<U8>((input + 6160u), 0u)) {
        store<U8>(input, 6160, 0u);
    }
    if (load<U8>((input + 2312u), 0u)) {
        store<U8>(input, 2312, 0u);
    }
    if (load<U8>((input + 2152u), 0u)) {
        store<U8>(input, 2152, 0u);
    }
    if (load<U8>((input + 1900u), 0u)) {
        store<U8>(input, 1900, 0u);
    }
    if (load<U8>((input + 3076u), 0u)) {
        store<U8>(input, 3076, 0u);
    }
    if (load<U8>((input + 5272u), 0u)) {
        store<U8>(input, 5272, 0u);
    }
    if (load<U8>((input + 5112u), 0u)) {
        store<U8>(input, 5112, 0u);
    }
    if (load<U8>((input + 4860u), 0u)) {
        store<U8>(input, 4860, 0u);
    }
    if (load<U8>((input + 6036u), 0u)) {
        store<U8>(input, 6036, 0u);
    }
    if (load<U8>((input + 12200u), 0u)) {
        store<U8>(input, 12200, 0u);
    }
    if (load<U8>((input + 8352u), 0u)) {
        store<U8>(input, 8352, 0u);
    }
    if (load<U8>((input + 8192u), 0u)) {
        store<U8>(input, 8192, 0u);
    }
    if (load<U8>((input + 7940u), 0u)) {
        store<U8>(input, 7940, 0u);
    }
    if (load<U8>((input + 9116u), 0u)) {
        store<U8>(input, 9116, 0u);
    }
    if (load<U8>((input + 11312u), 0u)) {
        store<U8>(input, 11312, 0u);
    }
    if (load<U8>((input + 11152u), 0u)) {
        store<U8>(input, 11152, 0u);
    }
    if (load<U8>((input + 10900u), 0u)) {
        store<U8>(input, 10900, 0u);
    }
    if (load<U8>((input + 12076u), 0u)) {
        store<U8>(input, 12076, 0u);
    }
    if (load<U8>((input + 13768u), 0u)) {
        store<U8>(input, 13768, 0u);
    }
    if (load<U8>((input + 12792u), 0u)) {
        store<U8>(input, 12792, 0u);
    }
    if (load<U8>((input + 13608u), 0u)) {
        store<U8>(input, 13608, 0u);
    }
}

// 原函式 3753
U32 recordwriters3753(U32 input) {
    store<U32>(input, 0, 4429744u);
    owners957((input + 8u));
    return input;
}

// 原函式 3755
void recordwriters3755(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4429868u);
}

// 原函式 3764
void recordwriters3764(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0;
    F64 minimum;
    F64 minimum2;
    U32 word0, word1, word2;
    arg1 = clientmem::pushframe(48);
    store<U64>(arg1, 40, load<U64>(arg2, 16));
    store<U64>(arg1, 32, load<U64>(arg2, 8));
    store<U64>(arg1, 24, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value7 = value6 * 0.0f;
    value4 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    value3 = value5 * 0.0f;
    value8 = value7 + ((value4 * 0.5f) + value3);
    store<F32>(arg2, 0, value8);
    value4 = value4 * 0.0f;
    value7 = value7 + (value4 + (value5 * 0.5f));
    store<F32>(arg2, 8, value7);
    value6 = value6 + (value4 + value3);
    store<F32>(arg2, 16, value6);
    value3 = load<F32>(arg2, 20);
    value5 = value3 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    value11 = value10 * 0.0f;
    value4 = value5 + ((value9 * 0.5f) + value11);
    store<F32>(arg2, 4, value4);
    value9 = value9 * 0.0f;
    value5 = value5 + (value9 + (value10 * 0.5f));
    store<F32>(arg2, 12, value5);
    value3 = value3 + (value9 + value11);
    store<F32>(arg2, 20, value3);
    if (load<U8>(arg3, 12)) {
        value12 = load<F64>(arg2, 168);
        value13 = value12 * 0.2;
        minimum = __builtin_wasm_min_f64(value13, 1.0);
        value13 = U32(value13 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value13);
        setopacity(load<U32>(arg2, 228), F32(value13));
        beginpath(load<U32>(arg2, 228));
        store<U8>(arg1, 6, 0u);
        store<U8>(arg1, 18, 0u);
        store<U16>(arg1, 16, 0u);
        store<U16>(arg1, 4, 0u);
        setfillcolor(arg2, (arg1 + 4u));
        applytransform(arg2);
        arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 30.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        minimum2 = __builtin_wasm_min_f64(value12, 1.0);
        value12 = U32(value12 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value12);
        setopacity(load<U32>(arg2, 228), F32(value12));
        value3 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 12);
        value4 = load<F32>(arg2, 4);
        value6 = load<F32>(arg2, 16);
        value7 = load<F32>(arg2, 8);
        value8 = load<F32>(arg2, 0);
    }
    store<U8>(arg2, 48, 1u);
    value9 = value4 * 0.0f;
    value10 = value5 * 0.0f;
    value11 = value3 + (value9 + value10);
    value3 = value3 * 0.0f;
    value4 = value3 + ((value4 * 1.100000023841858f) + value10);
    value5 = value3 + (value9 + (value5 * 1.100000023841858f));
    store<F32>(arg2, 20, (value11 + ((value4 * -55.0f) + (value5 * -55.0f))));
    value3 = value8 * 0.0f;
    value9 = value7 * 0.0f;
    value10 = value6 + (value3 + value9);
    value6 = value6 * 0.0f;
    value8 = value6 + ((value8 * 1.100000023841858f) + value9);
    value7 = value6 + (value3 + (value7 * 1.100000023841858f));
    store<F32>(arg2, 16, (value10 + ((value8 * -55.0f) + (value7 * -55.0f))));
    value6 = value11 * 0.0f;
    store<F32>(arg2, 12, (value6 + ((value4 * 0.0f) + value5)));
    value3 = value10 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value8 * 0.0f) + value7)));
    store<F32>(arg2, 4, (value6 + (value4 + (value5 * 0.0f))));
    store<F32>(arg2, 0, (value3 + (value8 + (value7 * 0.0f))));
    if (!(U32(load<U8>(6474376u, 0)) & 1u)) {
        recordwriters547((arg1 + 8u), 388880u);
        word1 = load<U32>(arg1, 8);
        word2 = load<U32>(arg1, 12);
        word0 = browserhooks507(6474368u, word1, word2);
        store<U8>(6474376u, 0, 1u);
    }
    indirect678(load<U32>(6474368u, 0), arg2);
    store<U64>(arg2, 16, load<U64>(arg1, 40));
    store<U64>(arg2, 8, load<U64>(arg1, 32));
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 48);
}

// 原函式 3765
void recordwriters3765(U32 input) {
    if (load<U8>((input + 1456u), 0u)) {
        store<U8>(input, 1456, 0u);
    }
    if (load<U8>((input + 1288u), 0u)) {
        store<U8>(input, 1288, 0u);
    }
    if (load<U8>((input + 2352u), 0u)) {
        store<U8>(input, 2352, 0u);
    }
}

// 原函式 3767
void recordwriters3767(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    real1 = load<F32>(arg3, 12);
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 12, __builtin_wasm_max_f32(value6, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value5 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -40.0f), 0.0f)));
    recordwriters1469((frame + 24u), (arg2 + 24u), (frame + 8u));
    value4 = load<F32>(frame, 24);
    value5 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value8 = load<F32>(frame, 40);
    store<F32>(arg1, 20, (load<F32>(frame, 44) + 0.0f));
    store<F32>(arg1, 16, (value8 + 40.0f));
    store<F32>(arg1, 12, (value7 + 0.0f));
    store<F32>(arg1, 8, (value6 + 40.0f));
    store<F32>(arg1, 4, (value5 + 0.0f));
    store<F32>(arg1, 0, (value4 + 40.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 3769
U32 recordwriters3769(U32 input) {
    store<U32>(input, 0, 4429784u);
    owners1044((input + 8u));
    return input;
}

// 原函式 3770
void recordwriters3770(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 0, 0ull);
}

// 原函式 3771
void recordwriters3771(U32 input) {
    if (load<U8>((input + 2048u), 0u)) {
        store<U8>(input, 2048, 0u);
    }
    if (load<U8>(input, 728)) {
        store<U8>(input, 728, 0u);
    }
    if (load<U8>(input, 572)) {
        store<U8>(input, 572, 0u);
    }
    if (load<U8>(input, 484)) {
        store<U8>(input, 484, 0u);
    }
    if (load<U8>(input, 240)) {
        store<U8>(input, 240, 0u);
    }
    if (load<U8>(input, 368)) {
        store<U8>(input, 368, 0u);
    }
    if (load<U8>((input + 1928u), 0u)) {
        store<U8>(input, 1928, 0u);
    }
    if (load<U8>(input, 952)) {
        store<U8>(input, 952, 0u);
    }
    if (load<U8>((input + 1768u), 0u)) {
        store<U8>(input, 1768, 0u);
    }
}

// 原函式 3776
void recordwriters3776(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3780
void recordwriters3780(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F32 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    F32 value45 = 0, value46 = 0, value47 = 0, real0;
    U32 frame = 0, value49 = 0, value50 = 0;
    frame = clientmem::pushframe(48);
    store<U64>(arg1, 0, 0ull);
    store<U32>(arg1, 16, 0u);
    store<U64>(arg1, 8, 0ull);
    value26 = load<F32>(arg3, 12);
    value18 = value26;
    real0 = value18;
    value27 = load<F32>(arg3, 8);
    value9 = value27;
    real0 = value9;
    value28 = load<F32>(arg3, 4);
    value14 = value28;
    real0 = value14;
    value29 = load<F32>(arg3, 0);
    value15 = value29;
    real0 = value15;
    value49 = load<U32>(arg2, 4);
    if (!U32(F64(load<F32>(value49, 10844)) < 0.0001)) {
        recordwriters1477((frame + 24u), (value49 + 680u), arg3);
        value9 = load<F32>(arg3, 8);
        value50 = load<U8>(5338785u, 0);
        value30 = value50 ? value9 : 0.0f;
        value14 = load<F32>(arg3, 4);
        value7 = load<F32>(value49, 10844);
        value31 = value14 * value7;
        value15 = load<F32>(arg3, 0);
        value32 = value15 * value7;
        value3 = load<F32>(frame, 36);
        value33 = value7 * (U32(value3 > value14) ? value3 : value14);
        value3 = load<F32>(frame, 32);
        value34 = (U32(value3 > value15) ? value3 : value15) * value7;
        value18 = load<F32>(arg3, 12);
        value22 = value50 ? value18 : 0.0f;
    }
    value7 = value18;
    value3 = value9;
    value11 = value14;
    value5 = value15;
    value49 = load<U32>(arg2, 8);
    if (!U32(F64(load<F32>(value49, 4332)) < 0.0001)) {
        store<F32>(frame, 20, (__builtin_wasm_max_f32((value18 + -40.0f), 0.0f)));
        store<F32>(frame, 16, (__builtin_wasm_max_f32((value9 + -40.0f), 0.0f)));
        store<F32>(frame, 12, (__builtin_wasm_max_f32((value14 + -40.0f), 0.0f)));
        store<F32>(frame, 8, (__builtin_wasm_max_f32((value15 + -40.0f), 0.0f)));
        recordwriters1039((frame + 24u), (value49 + 1336u), (frame + 8u));
        value7 = load<F32>(arg3, 12);
        value50 = load<U8>(5349687u, 0);
        value35 = value50 ? value7 : 0.0f;
        value3 = load<F32>(frame, 36) + 40.0f;
        value11 = load<F32>(arg3, 4);
        value4 = load<F32>(value49, 4332);
        value36 = (U32(value3 > value11) ? value3 : value11) * value4;
        value3 = load<F32>(frame, 32) + 40.0f;
        value5 = load<F32>(arg3, 0);
        value37 = (U32(value3 > value5) ? value3 : value5) * value4;
        value38 = value11 * value4;
        value39 = value5 * value4;
        value3 = load<F32>(arg3, 8);
        value23 = value50 ? value3 : 0.0f;
    }
    value12 = value7;
    value8 = value3;
    value16 = value11;
    value10 = value5;
    value49 = load<U32>(arg2, 12);
    if (!U32(F64(load<F32>(value49, 2364)) < 0.0001)) {
        store<F32>(frame, 20, (__builtin_wasm_max_f32((value7 + -40.0f), 0.0f)));
        store<F32>(frame, 16, (__builtin_wasm_max_f32((value3 + -40.0f), 0.0f)));
        store<F32>(frame, 12, (__builtin_wasm_max_f32((value11 + -40.0f), 0.0f)));
        store<F32>(frame, 8, (__builtin_wasm_max_f32((value5 + -40.0f), 0.0f)));
        recordwriters1038((frame + 24u), (value49 + 1336u), (frame + 8u));
        value12 = load<F32>(arg3, 12);
        value50 = load<U8>(5354105u, 0);
        value40 = value50 ? value12 : 0.0f;
        value4 = load<F32>(frame, 36) + 40.0f;
        value16 = load<F32>(arg3, 4);
        value6 = load<F32>(value49, 2364);
        value41 = (U32(value4 > value16) ? value4 : value16) * value6;
        value4 = load<F32>(frame, 32) + 40.0f;
        value10 = load<F32>(arg3, 0);
        value42 = (U32(value4 > value10) ? value4 : value10) * value6;
        value43 = value16 * value6;
        value44 = value10 * value6;
        value8 = load<F32>(arg3, 8);
        value24 = value50 ? value8 : 0.0f;
    }
    value6 = 0.0f;
    arg2 = load<U32>(arg2, 16);
    if (F64(load<F32>(arg2, 2484)) < 0.0001) goto done5;
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value12 + -40.0f), 0.0f)));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value8 + -40.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value16 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value10 + -40.0f), 0.0f)));
    recordwriters1037((frame + 24u), (arg2 + 1336u), (frame + 8u));
    value4 = load<F32>(frame, 36) + 40.0f;
    value19 = load<F32>(arg3, 4);
    value17 = load<F32>(arg2, 2484);
    value45 = (U32(value4 > value19) ? value4 : value19) * value17;
    value4 = load<F32>(frame, 32) + 40.0f;
    value13 = load<F32>(arg3, 0);
    value46 = (U32(value4 > value13) ? value4 : value13) * value17;
    value47 = value19 * value17;
    value17 = value13 * value17;
    if (!load<U8>(5662554u, 0)) goto done6;
    value25 = load<F32>(arg3, 12);
    value4 = load<F32>(arg3, 8);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done6;
    if (S64(load<U64>(5650816u, 0)) <= S64(0ull)) goto done6;
    value6 = value4;
    goto done5;
done6:;
    value25 = 0.0f;
done5:;
    value20 = load<F32>(arg3, 4);
    value19 = load<F32>(arg3, 12);
    value21 = load<F32>(arg3, 0);
    value13 = load<F32>(arg3, 8);
    value4 = U32(value8 > 0.0f) ? value8 : 0.0f;
    value8 = U32(value4 < value6) ? value6 : value4;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value6 = U32(value3 < value24) ? value24 : value3;
    value3 = U32(value9 > 0.0f) ? value9 : 0.0f;
    value4 = U32(value3 < value23) ? value23 : value3;
    value3 = U32(value27 > 0.0f) ? value27 : 0.0f;
    value3 = U32(value3 < value30) ? value30 : value3;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value4) ? value4 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    value3 = U32(value3 < value8) ? value8 : value3;
    store<F32>(arg1, 16, (U32(value3 < value13) ? value13 : value3));
    value13 = U32(value10 > 0.0f) ? value10 : 0.0f;
    value6 = U32(value13 < value17) ? value17 : value13;
    value10 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value4 = U32(value10 < value44) ? value44 : value10;
    value9 = U32(value15 > 0.0f) ? value15 : 0.0f;
    value5 = U32(value9 < value39) ? value39 : value9;
    value8 = U32(value29 > 0.0f) ? value29 : 0.0f;
    value3 = U32(value8 < value32) ? value32 : value8;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value4) ? value4 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg1, 0, (U32(value3 < value21) ? value21 : value3));
    value6 = U32(value13 < value46) ? value46 : value13;
    value4 = U32(value10 < value42) ? value42 : value10;
    value5 = U32(value9 < value37) ? value37 : value9;
    value3 = U32(value8 < value34) ? value34 : value8;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value4) ? value4 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg1, 8, (U32(value3 < value21) ? value21 : value3));
    value3 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value4 = U32(value3 < value25) ? value25 : value3;
    value3 = U32(value7 > 0.0f) ? value7 : 0.0f;
    value5 = U32(value3 < value40) ? value40 : value3;
    value3 = U32(value18 > 0.0f) ? value18 : 0.0f;
    value7 = U32(value3 < value35) ? value35 : value3;
    value3 = U32(value26 > 0.0f) ? value26 : 0.0f;
    value3 = U32(value3 < value22) ? value22 : value3;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value4) ? value4 : value3;
    store<F32>(arg1, 20, (U32(value3 < value19) ? value19 : value3));
    value9 = U32(value16 > 0.0f) ? value16 : 0.0f;
    value4 = U32(value9 < value47) ? value47 : value9;
    value12 = U32(value11 > 0.0f) ? value11 : 0.0f;
    value5 = U32(value12 < value43) ? value43 : value12;
    value8 = U32(value14 > 0.0f) ? value14 : 0.0f;
    value7 = U32(value8 < value38) ? value38 : value8;
    value6 = U32(value28 > 0.0f) ? value28 : 0.0f;
    value3 = U32(value6 < value31) ? value31 : value6;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value4) ? value4 : value3;
    store<F32>(arg1, 4, (U32(value3 < value20) ? value20 : value3));
    value11 = U32(value9 < value45) ? value45 : value9;
    value5 = U32(value12 < value41) ? value41 : value12;
    value7 = U32(value8 < value36) ? value36 : value8;
    value3 = U32(value6 < value33) ? value33 : value6;
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value11) ? value11 : value3;
    store<F32>(arg1, 12, (U32(value3 < value20) ? value20 : value3));
    clientmem::popframe(frame, 48);
}

// 原函式 3782
U32 recordwriters3782(U32 input) {
    store<U32>(input, 0, 4429960u);
    return input;
}

// 原函式 3805
void recordwriters3805(U32 input) {
    U32 value1 = 0, word0;
    if (load<U8>((input + 6608u), 0u)) {
        store<U8>(input, 6608, 0u);
    }
    if (load<U8>(input, 144)) {
        store<U8>(input, 144, 0u);
    }
    if (load<U8>((input + 1532u), 0u)) {
        store<U8>(input, 1532, 0u);
    }
    if (load<U8>((input + 1440u), 0u)) {
        store<U8>(input, 1440, 0u);
    }
    if (load<U8>((input + 6504u), 0u)) {
        store<U8>(input, 6504, 0u);
    }
    if (load<U8>((input + 3912u), 0u)) {
        store<U8>(input, 3912, 0u);
    }
    if (load<U8>((input + 1652u), 0u)) {
        store<U8>(input, 1652, 0u);
    }
    if (load<U8>((input + 4004u), 0u)) {
        store<U8>(input, 4004, 0u);
    }
    input = load<U32>(input, 3952);
    if (load<U8>(input, 232836)) {
        store<U8>(input, 232836, 0u);
    }
    value1 = load<U8>(input, 0);
    if (value1) {
        input = input + 8u;
        value1 = input + (value1 * 2288u);
        do {
            if (load<U8>(input, 2280)) {
                store<U8>(input, 2280, 0u);
            }
            if (load<U8>(input, 1064)) {
                store<U8>(input, 1064, 0u);
            }
            if (load<U8>(input, 1920)) {
                store<U8>(input, 1920, 0u);
            }
            input = input + 2288u;
            word0 = input;
        } while (word0 != value1);
    }
}

// 原函式 3806
void recordwriters3806(U32 arg1, U32 arg2) {
    store<U8>(arg1, 4, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3810
U32 recordwriters3810(U32 input) {
    store<U32>(input, 0, 4553572u);
    owners886((input + 8u));
    return input;
}

// 原函式 3811
void recordwriters3811(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    frame = clientmem::pushframe(96);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 24, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 16, load<U64>(value3, 8));
    store<U64>(frame, 8, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value6 = load<F32>(value3, 16);
    value7 = load<F32>(value3, 0);
    value5 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value6 + ((value7 * 10.0f) + (value5 * 10.0f))));
    value6 = value6 * 0.0f;
    store<F32>(value3, 8, (value6 + (value5 + (value7 * 0.0f))));
    store<F32>(value3, 0, (value6 + (value7 + (value5 * 0.0f))));
    value6 = load<F32>(value3, 20);
    value8 = value6 * 0.0f;
    value7 = load<F32>(value3, 4);
    value5 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value8 + (value7 + (value5 * 0.0f))));
    store<F32>(value3, 12, (value8 + (value5 + (value7 * 0.0f))));
    store<F32>(value3, 20, (value6 + ((value7 * 10.0f) + (value5 * 10.0f))));
    value7 = load<F32>(arg2, 8);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 44);
    value8 = load<F32>(arg2, 48);
    value4 = load<U32>(arg2, 60);
    store<U32>(frame, 72, load<U32>(arg2, 40));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 32));
    store<U64>(frame, 56, load<U64>(arg2, 24));
    store<U64>(frame, 48, load<U64>(arg2, 16));
    store<U32>(frame, 92, value4);
    store<F32>(frame, 80, (value8 + 10.0f));
    store<F32>(frame, 76, (value6 + 10.0f));
    store<U32>(frame, 88, 1084227584u);
    const F32 maximum = __builtin_wasm_max_f32((value5 + -20.0f), 0.0f);
    store<F32>(frame, 84, maximum);
    store<U32>(frame, 44, 1084227584u);
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<U32>(frame, 36, 1084227584u);
    store<F32>(frame, 32, maximum);
    paths2168((arg1 + 20u), (frame + 32u));
    store<U64>(value3, 16, load<U64>(frame, 24));
    store<U64>(value3, 8, load<U64>(frame, 16));
    store<U64>(value3, 0, load<U64>(frame, 8));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 96);
}

// 原函式 3812
void recordwriters3812(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    value4 = load<F32>(arg3, 8);
    value3 = load<F32>(arg3, 0);
    store<U32>(arg1, 20, 1103626240u);
    store<U32>(arg1, 12, 1103626240u);
    store<U32>(arg1, 4, 1103626240u);
    value3 = (__builtin_wasm_max_f32((value3 + -20.0f), 0.0f)) + 20.0f;
    store<F32>(arg1, 8, value3);
    store<F32>(arg1, 0, value3);
    store<F32>(arg1, 16, ((__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)) + 20.0f));
}

// 原函式 3818
void recordwriters3818(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0;
    U32 frame = 0;
    U64 value5 = 0;
    frame = clientmem::pushframe(16);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    value5 = load<U64>(arg3, 0);
    value3 = load<F32>(frame, 8);
    store<F32>(frame, 8, (U32(value3 < 520.0f) ? value3 : 520.0f));
    store<U64>(frame, 0, value5);
    value3 = load<F32>(frame, 0);
    store<F32>(frame, 0, (U32(value3 < 520.0f) ? value3 : 520.0f));
    buffers2172(arg1, (arg2 + 16u), frame);
    value3 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value3 < 520.0f) ? value3 : 520.0f));
    value3 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value3 < 520.0f) ? value3 : 520.0f));
    value3 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < 520.0f) ? value3 : 520.0f));
    clientmem::popframe(frame, 16);
}

// 原函式 3824
void recordwriters3824() {
    store<U8>(5338786u, 0, 0u);
    if (load<U8>(6277119u, 0)) {
        store<U8>(6277119u, 0, 0u);
    }
}

// 原函式 3826
void recordwriters3826(U32 input) {
    store<U32>(5396976u, 0, 4429784u);
    owners1044(5396984u);
}

// 原函式 3827
void recordwriters3827(U32 input) {
    store<U32>(5383072u, 0, 4429744u);
    owners957(5383080u);
}

// 原函式 3828
void recordwriters3828(U32 input) {
    store<U32>(5380568u, 0, 4429716u);
    owners958(5380576u);
}

// 原函式 3842
void recordwriters3842(U32 input) {
    U32 word0;
    store<U32>(5771840u, 0, 4428312u);
    store<U32>(5767984u, 0, 4552756u);
    word0 = owners370(5773280u);
    word0 = owners370(5772624u);
    word0 = owners370(5771840u);
    owners724(5768008u);
}

// 原函式 3843
void recordwriters3843(U32 input) {
    U32 word0;
    store<U32>(5765872u, 0, 4428312u);
    store<U32>(5757504u, 0, 4552728u);
    word0 = owners370(5767312u);
    word0 = owners370(5766656u);
    word0 = owners370(5765872u);
    owners662(5757536u);
}

// 原函式 3845
void recordwriters3845(U32 input) {
    store<U32>(5752032u, 0, 4552700u);
    owners718(5752056u);
}

// 原函式 3846
void recordwriters3846(U32 input) {
    U32 word0;
    store<U32>(5749920u, 0, 4428312u);
    store<U32>(5745224u, 0, 4552672u);
    word0 = owners370(5751360u);
    word0 = owners370(5750704u);
    word0 = owners370(5749920u);
    owners663(5745256u);
}

// 原函式 3852
void recordwriters3852(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 16, 0ull);
    store<U64>(arg1, 8, 0ull);
}

// 原函式 3874
void recordwriters3874(U32 input) {
    store<U32>(6224376u, 0, 4553572u);
    owners886(6224384u);
}

// 原函式 3894
void recordwriters3894(U32 input) {
    U32 word0;
    store<U32>(5689376u, 0, 4428312u);
    word0 = owners370(5690816u);
    word0 = owners370(5690160u);
    word0 = owners370(5689376u);
}

// 原函式 3921
void recordwriters3921(U32 input) {
    store<U16>(5460040u, 0, 0u);
}

// 原函式 3939
void recordwriters3939(U32 input) {
    store<U8>(5175004u, 0, 0u);
}

// 原函式 3973
void recordwriters3973(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4553960u);
}

// 原函式 3976
void recordwriters3976(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4553996u);
}

// 原函式 3983
void recordwriters3983(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    real1 = load<F32>(arg3, 12) + -20.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    recordwriters1505((frame + 24u), (arg2 + 24u), (frame + 8u));
    value5 = load<F32>(frame, 32);
    value4 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 36);
    store<F32>(arg1, 20, (load<F32>(frame, 44) + 20.0f));
    store<F32>(arg1, 12, (value6 + 20.0f));
    store<F32>(arg1, 4, (value4 + 20.0f));
    value4 = load<F32>(arg3, 0);
    store<F32>(arg1, 0, value4);
    value6 = load<F32>(arg3, 8);
    value5 = value5 + 20.0f;
    store<F32>(arg1, 8, (U32(value4 < value5) ? value5 : value4));
    store<F32>(arg1, 16, value6);
    clientmem::popframe(frame, 48);
}

// 原函式 3989
void recordwriters3989(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 56u);
    store<U16>(arg1, 0, 14479u);
}

// 原函式 3996
void recordwriters3996(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    indirect1506(arg1, (arg2 + 8u), arg3);
    value3 = load<F32>(arg3, 0);
    store<F32>(arg1, 0, value3);
    store<F32>(arg1, 16, load<F32>(arg3, 8));
    value4 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < value4) ? value4 : value3));
}

// 原函式 4010
void recordwriters4010(U32 input) {
    U32 word0;
    store<U32>(4645120u, 0, 4428312u);
    word0 = owners370(4646560u);
    word0 = owners370(4645904u);
    word0 = owners370(4645120u);
}

// 原函式 4016
void recordwriters4016(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428080u);
}

// 原函式 4019
void recordwriters4019(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428116u);
    store<U32>(arg2, 4, load<U32>(arg1, 4));
}

// 原函式 4021
void recordwriters4021(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428152u);
}

// 原函式 4024
void recordwriters4024(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428188u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
}

// 原函式 4028
void recordwriters4028(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4556876u);
}

// 原函式 4030
void recordwriters4030(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    arg1 = clientmem::pushframe(16);
    word0 = load<U32>(arg2, 8);
    value2 = load<U32>(word0, 0);
    word0 = load<U32>(arg2, 4);
    value3 = load<U32>(word0, 0);
    arg2 = load<U32>(arg2, 0);
    store<U8>(arg1, 15, 1u);
    store<U32>(arg1, 4, arg2);
    store<U32>(arg1, 0, (arg1 + 15u));
    indirect1583(value3, value2, arg1);
    clientmem::popframe(arg1, 16);
}

// 原函式 4038
void recordwriters4038(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557028u);
}

// 原函式 4041
void recordwriters4041(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557064u);
}

// 原函式 4401
U32 recordwriters4401(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3, word4, word5, word6;
    U64 wide1;
    arg1 = 0u;
    value2 = load<U32>(arg2, 0);
    word0 = load<U32>(value2, 0);
    value4 = load<U8>(word0, 0);
    value3 = value4 - 48u;
    if (((1u << (value3 & 31)) & 983041u) ? U32(value3 <= 19u) : 0u) goto done2;
    if (value4 == 3u) goto done2;
    arg1 = load<U32>(value2, 8);
    if (arg1) {
        word0 = arg1;
        wide1 = (U64(load<U32>(arg1, 0)) * 103225ull) + 910ull;
        arg1 = U32(urem(wide1, 2147483521ull));
        store<U32>(word0, 0, arg1);
        word0 = urem(arg1, 6u) + 1u;
        goto done3;
    }
    word0 = 1u;
done3:;
    value3 = word0;
    if (load<U8>(value2, 12)) {
        value2 = 0u;
        arg1 = 5583211u;
        if (load<U8>(5583311u, 0)) goto done4;
        if (!load<U8>(5583109u, 0)) {
            recordwriters2272();
            store<U8>(5583109u, 0, 1u);
        }
        do {
            store<U8>((U32(load<U8>((value2 + 5583009u), 0u)) + 5583211u), 0u, value2);
            store<U8>((U32(load<U8>((value2 + 5583010u), 0u)) + 5583211u), 0u, (value2 + 1u));
            store<U8>((U32(load<U8>((value2 + 5583011u), 0u)) + 5583211u), 0u, (value2 + 2u));
            store<U8>((U32(load<U8>((value2 + 5583012u), 0u)) + 5583211u), 0u, (value2 + 3u));
            store<U8>((U32(load<U8>((value2 + 5583013u), 0u)) + 5583211u), 0u, (value2 + 4u));
            value2 = value2 + 5u;
            word0 = value2;
        } while (word0 != 100u);
        word0 = 5583311u;
        goto done5;
    }
    arg1 = 5583009u;
    if (load<U8>(5583109u, 0)) goto done4;
    recordwriters2272();
    word0 = 5583109u;
done5:;
    store<U8>(word0, 0, 1u);
done4:;
    value5 = value3 & 3u;
    if ((value3 - 1u) < 3u) goto done9;
    value2 = value3 - 4u;
    value3 = (value2 >> 2) + 1u;
    value6 = value3 & 1u;
    if (value2 >= 4u) {
        value3 = value3 & 2147483646u;
        value2 = 0u;
        do {
            word6 = arg1 + U32(load<U8>((arg1 + value4), 0u));
            word5 = arg1 + U32(load<U8>(word6, 0));
            word4 = arg1 + U32(load<U8>(word5, 0));
            word3 = arg1 + U32(load<U8>(word4, 0));
            word2 = arg1 + U32(load<U8>(word3, 0));
            word1 = arg1 + U32(load<U8>(word2, 0));
            word0 = arg1 + U32(load<U8>(word1, 0));
            value4 = U32(load<U8>(word0, 0));
            value2 = value2 + 2u;
            word0 = value2;
        } while (word0 != value3);
    }
    if (!value6) goto done9;
    word2 = arg1 + U32(load<U8>((arg1 + value4), 0u));
    word1 = arg1 + U32(load<U8>(word2, 0));
    word0 = arg1 + U32(load<U8>(word1, 0));
    value4 = U32(load<U8>(word0, 0));
done9:;
    if (value5) {
        value2 = 0u;
        do {
            value4 = U32(load<U8>((arg1 + value4), 0u));
            ++value2;
            word0 = value2;
        } while (word0 != value5);
    }
    word0 = load<U32>(arg2, 0);
    store<U8>(load<U32>(word0, 0), 0u, value4);
    arg1 = 1u;
done2:;
    return arg1;
}

// 原函式 4839
void recordwriters4839(U32 arg1, U32 arg2) {
    U64 value2 = 0, wide1;
    U32 word0;
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 0)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 0, value2);
    store<U8>(load<U32>(arg2, 0), 0u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 0)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 0, value2);
    store<U8>(load<U32>(arg2, 0), 1u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 0)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 0, value2);
    store<U8>(load<U32>(arg2, 0), 2u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 0)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 0, value2);
    store<U8>(load<U32>(arg2, 0), 3u, value2);
}

// 原函式 5108
void recordwriters5108(U32 arg1, U32 arg2) {
    U32 word0;
    if (load<U8>(arg1, 232)) {
        word0 = browserhooks903((arg1 + 128u));
        store<U8>(arg1, 232, 0u);
    }
}

// 原函式 5111
void recordwriters5111(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4556912u);
}

// 原函式 5116
void recordwriters5116(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4427936u);
    store<U32>(arg2, 4, load<U32>(arg1, 4));
}

// 原函式 5119
void recordwriters5119(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4427972u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
}

// 原函式 5121
void recordwriters5121(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428008u);
}

// 原函式 5125
void recordwriters5125(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4428044u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
}

// 原函式 5135
void recordwriters5135(U32 input) {
    input = load<U32>(input, 4);
    printline(427413u);
    store<U8>(input, 1800, 1u);
}

// 原函式 5136
void recordwriters5136(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4553656u);
}

// 原函式 5140
void recordwriters5140(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4553692u);
}

// 原函式 5143
void recordwriters5143(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4553728u);
}

// 原函式 5147
void recordwriters5147(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4553764u);
}

// 原函式 5151
void recordwriters5151(U32 input) {
    if (load<U8>((input + 2352u), 0u)) {
        store<U8>(input, 2352, 0u);
    }
    if (load<U8>((input + 2128u), 0u)) {
        store<U8>(input, 2128, 0u);
    }
    if (load<U8>((input + 1960u), 0u)) {
        store<U8>(input, 1960, 0u);
    }
    if (load<U8>(input, 976)) {
        store<U8>(input, 976, 0u);
    }
}

// 原函式 5157
void recordwriters5157(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 219u);
    store<U16>(arg1, 0, 23177u);
}

// 原函式 5169
void recordwriters5169(U32 input) {
    store<U8>(input, 48, 0u);
}

// 原函式 5173
void recordwriters5173(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4557240u);
}

// 原函式 5207
void recordwriters5207(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 158u);
    store<U16>(arg1, 0, 34406u);
}

// 原函式 5212
U32 recordwriters5212(U32 arg1, U32 arg2) {
    F64 value2 = 0;
    U32 value3 = 0, value4 = 0;
    U32 worldactive2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (load<U8>(arg1, 80)) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    arg1 = worldactive2 ? clientmem::worldbase : 0u;
    value3 = load<U8>(arg1, 12);
    if (!value3) {
        return 0u;
    }
    if (!load<U8>(5662554u, 0)) goto done2;
    arg1 = load<U32>(arg1, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    if (clientstate::discoveryinit::get()) goto done6;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done6;
    strings394();
    clientstate::discoveryloaded::set(1u);
done6:;
    if (!clientstate::discoveryactive::get()) goto done2;
    if (!(arg2 & 255u)) goto done2;
    value2 = load<F64>((value3 ? (arg1 + 504u) : 0u), 32u);
    if (U32((arg2 & 255u) == 1u) & U32(arg2 <= 255u)) goto done2;
    if (load<U8>(5661208u, 0)) {
        value2 = (load<F64>(5661200u, 0) + 1680.0) - value2;
        if (!U32((U32(value2 > 0.0) ? value2 : 0.0) <= 0.0)) goto done2;
    }
    arg1 = arg2 >> 8;
    if (arg1 > 7u) goto done2;
    value4 = U32(U32((arg2 & 255u) != 1u) | U32(arg1 != 0u));
done2:;
    return value4;
}

// 原函式 5215
U32 recordwriters5215(U32 arg1, U32 arg2) {
    F64 value2 = 0, decimal0, decimal1;
    F64 roundedup;
    U32 value3 = 0;
    U32 worldactive2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    arg1 = worldactive2 ? clientmem::worldbase : 0u;
    value3 = load<U8>(arg1, 12);
    if (!value3) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    arg1 = load<U32>(arg1, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (!(arg2 & 255u)) goto done2;
    value2 = load<F64>((value3 ? (arg1 + 504u) : 0u), 32u);
    if (U32((arg2 & 255u) == 1u) & U32(arg2 <= 255u)) goto done2;
    if (load<U8>(5661208u, 0)) {
        value2 = (load<F64>(5661200u, 0) + 1680.0) - value2;
        if (!U32((U32(value2 > 0.0) ? value2 : 0.0) <= 0.0)) goto done2;
    }
    arg1 = arg2 >> 8;
    if (arg1 > 7u) goto done2;
    if (arg1 ? 0u : U32((arg2 & 255u) == 1u)) goto done2;
    decimal0 = 2.5;
    if ((arg2 & 255u) != 4u) {
        decimal1 = load<F64>(((arg1 << 3) + 444544u), 0u);
        goto done6;
    }
    decimal1 = 1.0;
done6:;
    roundedup = __builtin_ceil(((decimal0 / decimal1) + 2.5));
    value2 = U32(roundedup > 2.0) ? roundedup : 2.0;
    if (!U32(U32(value2 < 4294967296.0) & U32(value2 >= 0.0))) goto done2;
    return U32(__builtin_wasm_trunc_u_i32_f64(value2));
done2:;
    return 0u;
}

// 原函式 5229
void recordwriters5229(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 99u);
    store<U16>(arg1, 0, 59391u);
}

// 原函式 5239
void recordwriters5239(U32 input) {
    if (load<U8>(input, 72)) {
        store<U8>(input, 72, 0u);
    }
    if (load<U8>(input, 27)) {
        store<U8>(input, 27, 0u);
    }
}

// 原函式 5244
void recordwriters5244(U32 input) {
    store<U8>(5338296u, 0, 0u);
    store<U8>(5338340u, 0, 0u);
    store<U8>(5338252u, 0, 0u);
    store<U8>(5338208u, 0, 0u);
    store<U8>(5338164u, 0, 0u);
    store<U8>(5338120u, 0, 0u);
    store<U8>(5338076u, 0, 0u);
    store<U8>(5338032u, 0, 0u);
    store<U8>(5337988u, 0, 0u);
    store<U8>(5337944u, 0, 0u);
    store<U8>(5337900u, 0, 0u);
    store<U8>(5337856u, 0, 0u);
    store<U8>(5337812u, 0, 0u);
    store<U8>(5337768u, 0, 0u);
    store<U8>(5337724u, 0, 0u);
    store<U8>(5337680u, 0, 0u);
    store<U8>(5337636u, 0, 0u);
    store<U8>(5337592u, 0, 0u);
    store<U8>(5337548u, 0, 0u);
    store<U8>(5337460u, 0, 0u);
    store<U8>(5337504u, 0, 0u);
    store<U8>(5337416u, 0, 0u);
    store<U8>(5337372u, 0, 0u);
    store<U8>(5337328u, 0, 0u);
    store<U8>(5337284u, 0, 0u);
    store<U8>(5337240u, 0, 0u);
    store<U8>(5337196u, 0, 0u);
    store<U8>(5337152u, 0, 0u);
    store<U8>(5337108u, 0, 0u);
    store<U8>(5337064u, 0, 0u);
    store<U8>(5337020u, 0, 0u);
    store<U8>(5336976u, 0, 0u);
    store<U8>(5336932u, 0, 0u);
    store<U8>(5336888u, 0, 0u);
    store<U8>(5336844u, 0, 0u);
    store<U8>(5336800u, 0, 0u);
    store<U8>(5336756u, 0, 0u);
    store<U8>(5336712u, 0, 0u);
    store<U8>(5336668u, 0, 0u);
    store<U8>(5336624u, 0, 0u);
}

// 原函式 5259
void recordwriters5259(U32 input) {
    if (load<U8>(input, 212)) {
        store<U8>(input, 212, 0u);
    }
}

// 原函式 5261
void recordwriters5261(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    recordwriters1521(arg1, (arg2 + 8u), arg3);
    value3 = load<F32>(arg3, 0);
    store<F32>(arg1, 0, value3);
    store<F32>(arg1, 16, load<F32>(arg3, 8));
    value4 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < value4) ? value4 : value3));
}

// 原函式 5264
void recordwriters5264(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 153u);
    store<U16>(arg1, 0, 39321u);
}

// 原函式 5275
void recordwriters5275(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    value3 = load<F32>(arg3, 0);
    store<F32>(arg1, 0, value3);
    value4 = load<F32>(arg3, 4);
    store<F32>(arg1, 12, value4);
    store<F32>(arg1, 8, value3);
    store<F32>(arg1, 4, value4);
    store<F32>(arg1, 16, load<F32>(arg3, 8));
    store<F32>(arg1, 20, load<F32>(arg3, 12));
}

// 原函式 5293
U32 recordwriters5293(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4553848u);
    word0 = indirect384((input + 32u));
    return input;
}

// 原函式 5294
void recordwriters5294(U32 input) {
    store<U8>(5721065u, 0, 0u);
}

// 原函式 5295
void recordwriters5295(U32 input) {
    U32 value1 = 0, value2 = 0;
    value1 = load<U32>(5721052u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) - 1u));
        input = load<U32>(5721060u, 0);
        value2 = load<U32>(5721056u, 0);
        if (value2) {
            store<U32>(value2, 8, input);
            input = load<U32>(5721060u, 0);
            goto done3;
        }
        store<U32>(value1, 4, input);
    done3:;
        store<U32>((input ? (input + 4u) : (value1 + 8u)), 0u, value2);
        store<U64>(5721052u, 0, 0ull);
        store<U32>(5721060u, 0, 0u);
    }
}

// 原函式 5300
U32 recordwriters5300(U32 input) {
    store<U32>(input, 0, 4521488u);
    indirect1231((input + 4u));
    return input;
}

// 原函式 5301
void recordwriters5301(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 51u);
    store<U16>(arg1, 0, 13107u);
}

// 原函式 5303
void recordwriters5303(U32 input) {
    store<U32>(5706940u, 0, 4521488u);
    indirect1231(5706944u);
}

// 原函式 5304
void recordwriters5304(U32 input) {
    U32 word0;
    store<U32>(5704832u, 0, 4428312u);
    word0 = owners370(5706272u);
    word0 = owners370(5705616u);
    word0 = owners370(5704832u);
}

// 原函式 5311
U32 recordwriters5311(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0;
    value2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    value3 = value2 >> 8;
    arg2 = 0u;
    if (clientstate::discoveryactive::get()) {
        arg2 = load<U32>((((((value2 & 255u) * 10u) + value3) << 2) + 5650824u), 0u);
    }
    if (!load<U8>(arg1, 88)) goto done5;
    if (!load<U8>(arg1, 81)) goto done5;
    if (U32(load<U8>(arg1, 64)) != (value2 & 255u)) goto done5;
    if (U32(load<U8>(arg1, 65)) != value3) goto done5;
    arg1 = value2 & 255u;
    arg2 = U32(U32(U32(arg1 == 104u) ? 0u : U32(U32(arg1 == 118u) ? 0u : 5u)) + arg2);
done5:;
    return U32(U32(S32(arg2) > 0) ? arg2 : 0u);
}

// 原函式 5334
void recordwriters5334(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557500u);
}

// 原函式 5337
void recordwriters5337(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4557536u);
}

// 原函式 5345
void recordwriters5345(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg2, 4, load<U32>(arg3, 4));
    store<U64>(arg3, 0, 0ull);
    store<U32>(arg2, 11, load<U32>(arg3, 11));
    store<U32>(arg2, 8, load<U32>(arg3, 8));
}

// 原函式 5347
void recordwriters5347(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1, word2;
    F64 value4 = 0, value5 = 0, value6 = 0, decimal1, decimal2;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 0);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 24));
    store<U64>(frame, 16, load<U64>(arg3, 16));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    arg3 = load<U32>(arg2, 0);
    value4 = load<F64>(arg3, 0);
    decimal1 = load<F64>(frame, 8);
    value6 = F64((-F32(load<F64>(arg3, 8))));
    word2 = load<U32>(arg2, 4);
    value5 = F64(F32(load<F64>(word2, 0)));
    store<F64>(frame, 8, ((decimal1 + value6) * value5));
    value4 = F64((-F32(value4)));
    store<F64>(frame, 16, ((load<F64>(frame, 16) + value4) * value5));
    store<F64>(frame, 24, ((load<F64>(frame, 24) + value6) * value5));
    store<F64>(frame, 0, ((load<F64>(frame, 0) + value4) * value5));
    word0 = arg1;
    word1 = load<U32>(arg2, 8);
    arg1 = load<U32>(arg2, 12);
    decimal2 = F64(load<F32>(arg1, 0));
    buffers2373(word0, word1, decimal2, F64(load<F32>(arg1, 4)), frame, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 5348
void recordwriters5348(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U8>(arg2, 16, U32(load<U8>(arg3, 16)));
    store<U64>(arg2, 8, load<U64>(arg3, 8));
    store<U32>(arg2, 28, load<U32>(arg3, 28));
    store<U64>(arg2, 20, load<U64>(arg3, 20));
    store<U64>(arg3, 20, 0ull);
    store<U32>(arg3, 28, 0u);
    store<U64>(arg2, 40, load<U64>(arg3, 40));
    store<U64>(arg2, 32, load<U64>(arg3, 32));
}

// 原函式 5350
void recordwriters5350(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 2, U32(load<U8>(4423010u, 0)));
    store<U16>(arg1, 0, U32(load<U16>(4423008u, 0)));
}

// 原函式 5351
void recordwriters5351(U32 arg1, U32 arg2, U32 arg3) {
    arg2 = U32(load<U8>(arg3, 1)) * 3u;
    store<U8>(arg1, 2, U32(load<U8>((arg2 + 4423010u), 0u)));
    store<U16>(arg1, 0, U32(load<U16>((arg2 + 4423008u), 0u)));
}

// 原函式 5387
void recordwriters5387(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U32>(arg2, 8, load<U32>(arg3, 8));
    arg1 = load<U32>(arg3, 12);
    store<U32>(arg2, 12, arg1);
    if (arg1) {
        store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    }
    store<U32>(arg2, 16, load<U32>(arg3, 16));
}

// 原函式 5390
void recordwriters5390(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556332u);
}

// 原函式 5392
U32 recordwriters5392(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word3;
    frame = clientmem::pushframe(160);
    arg3 = load<U32>(arg3, 0) * 1540483477u;
    word0 = ((((arg3 >> 24) ^ arg3) * 1540483477u) ^ 3733933224u) * 1540483477u;
    arg2 = load<U32>(arg2, 0) * 1540483477u;
    arg2 = word0 ^ (((arg2 >> 24) ^ arg2) * 1540483477u);
    arg2 = ((arg2 >> 13) ^ arg2) * 1540483477u;
    arg2 = (arg2 >> 15) ^ arg2;
    word0 = urem(arg2, 2147483563u);
    arg2 = arg2 ? word0 : 19780503u;
    arg2 = arg2 ? arg2 : 1u;
    value9 = load<U32>(5324528u, 0);
    value10 = load<U32>(arg4, 0);
    arg3 = 0u;
    do {
        word3 = arg2;
        arg2 = udiv(arg2, 53668u);
        arg4 = (word3 + (arg2 * 4294913628u)) * 40014u;
        arg2 = arg2 * 12211u;
        arg2 = U32(U32(arg4 < arg2) ? 2147483563u : 0u) + (arg4 - arg2);
        store<U32>(((frame + 8u) + (arg3 << 2)), 0u, (arg2 & 16777215u));
        ++arg3;
        word0 = arg3;
    } while (word0 != 24u);
    store<U64>(frame, 108, 0ull);
    store<U32>(frame, 104, U32(!load<U32>(frame, 100)));
    arg2 = 0u;
    value6 = load<U32>(5324532u, 0);
    switch (value6) {
        case 0: goto done5;
        case 1: goto done3;
        default: goto done4;
    }
done5:;
    store<U32>(frame, 132, 2u);
    store<U64>(frame, 124, 68719476768ull);
    store<U32>(frame, 152, 131071u);
    store<U64>(frame, 144, 281470698520576ull);
    store<U64>(frame, 136, 72057594037927938ull);
    store<U32>(frame, 120, (frame + 8u));
    arg2 = recordwriters2394((frame + 120u));
    goto done3;
done4:;
    arg2 = __builtin_clzg(value6, 32);
    arg3 = (((value6 << (arg2 & 31)) & 2147483647u) ? 32u : 31u) - arg2;
    store<U32>(frame, 124, arg3);
    arg2 = udiv(arg3, 24u);
    arg4 = arg2 + U32((0u - arg3) != (arg2 * 4294967272u));
    store<U32>(frame, 132, arg4);
    arg2 = udiv(arg3, arg4);
    store<U32>(frame, 128, arg2);
    value8 = U32(arg2 < 32u) ? ((4294967295u << (arg2 & 31)) & 16777216u) : 0u;
    store<U32>(frame, 140, value8);
    store<U32>(frame, 120, (frame + 8u));
    if (udiv(value8, arg4) < (value8 ^ 16777216u)) {
        ++arg4;
        store<U32>(frame, 132, arg4);
        arg2 = udiv(arg3, arg4);
        store<U32>(frame, 128, arg2);
        if (arg2 > 31u) goto done7;
        store<U32>(frame, 140, ((4294967295u << (arg2 & 31)) & 16777216u));
    }
    store<U32>(frame, 136, (arg4 - urem(arg3, arg4)));
    word0 = 0u;
    if (arg2 > 30u) goto done6;
    value7 = (4294967294u << (arg2 & 31)) & 16777216u;
    word0 = 1u;
    goto done6;
done7:;
    store<U32>(frame, 140, 0u);
    store<U32>(frame, 136, (((arg2 * arg4) - arg3) + arg4));
    word0 = 0u;
done6:;
    arg4 = word0;
    store<U32>(frame, 144, value7);
    store<U32>(frame, 152, (arg4 ? (4294967295u >> ((31u - arg2) & 31)) : 4294967295u));
    store<U32>(frame, 148, (arg2 ? (4294967295u >> ((32u - arg2) & 31)) : 0u));
    do {
        arg2 = recordwriters2394((frame + 120u));
        word0 = arg2;
    } while (word0 >= value6);
done3:;
    recordwriters2395(load<U32>(arg1, 4), (value9 + (arg2 << 3)), value10, arg5);
    clientmem::popframe(frame, 160);
    return 1u;
}

// 原函式 5393
void recordwriters5393(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4556368u);
}

// 原函式 5398
void recordwriters5398(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4556404u);
}

// 原函式 5400
void recordwriters5400(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 12);
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 12);
    value5 = load<U32>(word0, 0);
    word0 = load<U32>(arg1, 20);
    value6 = load<U32>(word0, 0);
    value3 = load<U32>(arg1, 16);
    value4 = load<U32>(value3, 124);
    value3 = load<U32>(value3, 128);
    store<U32>(frame, 8, load<U32>(arg1, 24));
    store<F32>(frame, 28, F32(value3));
    store<F32>(frame, 24, F32(value4));
    store<F32>(frame, 20, (F32((value3 * value6))));
    store<F32>(frame, 16, (F32((value4 * value5))));
    recordwriters1243(load<U32>(arg2, 8), arg2, (frame + 16u), (frame + 8u));
    clientmem::popframe(frame, 32);
}

// 原函式 5401
void recordwriters5401(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    word0 = load<U32>(arg2, 12);
    arg1 = load<U32>(arg1, 0);
    word1 = load<U32>(arg1, 4);
    word1 = load<U32>(word1, 0);
    word1 = word1 * load<U32>(arg2, 0);
    word2 = load<U32>(arg1, 0);
    arg2 = word0 + ((word1 + load<U32>(word2, 0)) * 12u);
    if (!load<U8>(arg2, 8)) goto done2;
    word0 = load<U32>(arg2, 0);
    if (!load<U8>(word0, 904)) goto done2;
    word0 = load<U32>(arg1, 8);
    store<U8>(load<U32>(word0, 0), 0u, 1u);
done2:;
}

// 原函式 5404
void recordwriters5404(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 12);
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 12);
    value5 = load<U32>(word0, 0);
    word0 = load<U32>(arg1, 20);
    value6 = load<U32>(word0, 0);
    value3 = load<U32>(arg1, 16);
    value4 = load<U32>(value3, 124);
    value3 = load<U32>(value3, 128);
    store<U32>(frame, 8, load<U32>(arg1, 24));
    store<F32>(frame, 28, F32(value3));
    store<F32>(frame, 24, F32(value4));
    store<F32>(frame, 20, (F32((value3 * value6))));
    store<F32>(frame, 16, (F32((value4 * value5))));
    indirect1244(load<U32>(arg2, 8), arg2, (frame + 16u), (frame + 8u));
    clientmem::popframe(frame, 32);
}

// 原函式 5405
void recordwriters5405(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real2;
    U32 value13 = 0, frame = 0, value15 = 0, word0, word1, word2;
    U64 value16 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg2, 12);
    arg1 = load<U32>(arg1, 0);
    word1 = load<U32>(arg1, 4);
    word1 = load<U32>(word1, 0);
    word1 = word1 * load<U32>(arg2, 0);
    word2 = load<U32>(arg1, 0);
    value15 = word0 + ((word1 + load<U32>(word2, 0)) * 12u);
    if (!load<U8>(value15, 8)) goto done2;
    word0 = load<U32>(value15, 0);
    if (!load<U8>(word0, 904)) goto done2;
    value13 = load<U32>(arg1, 8);
    store<U8>(load<U32>(value13, 0), 0u, 1u);
    word1 = load<U32>(value13, 4);
    arg1 = load<U32>(word1, 0);
    store<U64>(frame, 24, load<U64>(arg1, 16));
    store<U64>(frame, 16, load<U64>(arg1, 8));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    if (load<U8>(value15, 5)) {
        word0 = load<U32>(value13, 8);
        value2 = load<F32>(word0, 12);
        store<U8>(arg1, 48, 1u);
        value3 = load<F32>(arg1, 20);
        value6 = value3 * 0.0f;
        value7 = load<F32>(arg1, 4);
        value8 = value7 * 0.0f;
        value4 = load<F32>(arg1, 12);
        store<F32>(arg1, 12, (value6 + (value8 + value4)));
        value9 = load<F32>(arg1, 16);
        value10 = value9 * 0.0f;
        value11 = load<F32>(arg1, 0);
        value12 = value11 * 0.0f;
        value5 = load<F32>(arg1, 8);
        store<F32>(arg1, 8, (value10 + (value12 + value5)));
        store<F32>(arg1, 0, (value10 + (value11 + (value5 * 0.0f))));
        store<F32>(arg1, 20, (value3 + (value8 + (value2 * value4))));
        store<F32>(arg1, 16, (value9 + (value12 + (value2 * value5))));
        store<F32>(arg1, 4, (value6 + (value7 + (value4 * 0.0f))));
        word0 = load<U32>(value13, 4);
        arg2 = load<U32>(word0, 0);
        store<U8>(arg2, 48, 1u);
        value2 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value5 = value4 * 0.0f;
        value3 = load<F32>(arg2, 8);
        value6 = value3 * 0.0f;
        store<F32>(arg2, 16, (value2 + (value5 + value6)));
        value7 = load<F32>(arg2, 20);
        value8 = value7 * 0.0f;
        value9 = load<F32>(arg2, 4);
        value10 = value9 * 0.0f;
        value11 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value8 + (value10 - value11)));
        value2 = value2 * 0.0f;
        store<F32>(arg2, 8, (value2 + (value5 - value3)));
        store<F32>(arg2, 0, (value2 + (value4 + value6)));
        value2 = value11 * 0.0f;
        store<F32>(arg2, 20, (value7 + (value10 + value2)));
        store<F32>(arg2, 4, (value8 + (value9 + value2)));
    }
    if (load<U8>(value15, 4)) {
        word0 = load<U32>(value13, 8);
        value2 = load<F32>(word0, 8);
        word0 = load<U32>(value13, 4);
        arg2 = load<U32>(word0, 0);
        store<U8>(arg2, 48, 1u);
        value3 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value6 = load<F32>(arg2, 8);
        value7 = value6 * 0.0f;
        store<F32>(arg2, 16, (value3 + ((value2 * value4) + value7)));
        value8 = load<F32>(arg2, 20);
        value9 = value8 * 0.0f;
        value5 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value9 + ((value5 * 0.0f) + value10)));
        value3 = value3 * 0.0f;
        store<F32>(arg2, 8, (value3 + (value6 + (value4 * 0.0f))));
        store<F32>(arg2, 0, (value3 + (value4 + value7)));
        real2 = value5 * value2;
        value2 = value10 * 0.0f;
        store<F32>(arg2, 20, (value8 + (real2 + value2)));
        store<F32>(arg2, 4, (value9 + (value5 + value2)));
        word0 = load<U32>(value13, 4);
        arg2 = load<U32>(word0, 0);
        store<U8>(arg2, 48, 1u);
        value2 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value5 = value4 * 0.0f;
        value3 = load<F32>(arg2, 8);
        value6 = value3 * 0.0f;
        store<F32>(arg2, 16, (value2 + (value5 + value6)));
        value7 = load<F32>(arg2, 20);
        value8 = value7 * 0.0f;
        value9 = load<F32>(arg2, 4);
        value10 = value9 * 0.0f;
        value11 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value8 + (value10 + value11)));
        value2 = value2 * 0.0f;
        store<F32>(arg2, 8, (value2 + (value5 + value3)));
        store<F32>(arg2, 0, (value2 + (value6 - value4)));
        value2 = value11 * 0.0f;
        store<F32>(arg2, 20, (value7 + (value10 + value2)));
        store<F32>(arg2, 4, (value8 + (value2 - value9)));
    }
    if (load<U8>(value15, 6)) {
        word0 = load<U32>(value13, 4);
        arg2 = load<U32>(word0, 0);
        store<U8>(arg2, 48, 1u);
        value16 = load<U64>(arg2, 0);
        store<U64>(arg2, 0, load<U64>(arg2, 8));
        store<U64>(arg2, 8, value16);
    }
    word0 = load<U32>(value13, 12);
    word1 = load<U32>(value15, 0) + 896u;
    word2 = load<U32>(value13, 4);
    word2 = load<U32>(word2, 0);
    recordwriters2395(word0, word1, word2, load<U32>(value13, 8));
    store<U64>(arg1, 16, load<U64>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U8>(arg1, 48, 1u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 5407
void recordwriters5407(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556488u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
    store<U32>(arg2, 12, load<U32>(arg1, 12));
}

// 原函式 5415
void recordwriters5415(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556440u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
}

// 原函式 5425
void recordwriters5425(U32 input) {
    input = load<U32>(5324520u, 0);
    if (input != 4294967295u) {
        releasegradientid(input);
        store<U32>(5324520u, 0, 4294967295u);
    }
}

// 原函式 5442
void recordwriters5442(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0;
    if (load<U8>((input + 40444u), 0u)) {
        store<U8>(input, 40444, 0u);
    }
    if (load<U8>((input + 40328u), 0u)) {
        store<U8>(input, 40328, 0u);
    }
    value1 = load<U8>(input, 8);
    if (value1) {
        value2 = input + 12u;
        value4 = value2 + (value1 * 4996u);
        do {
            if (load<U8>(value2, 4992)) {
                store<U8>(value2, 4992, 0u);
            }
            value3 = load<U8>(value2, 0);
            if (!value3) goto done7;
            value1 = 0u;
            value5 = value2 + 4u;
            input = value5;
            word0 = input;
            value3 = value3 * 456u;
            value6 = value3 - 456u;
            value7 = (udiv(value6, 456u) + 1u) & 3u;
            if (value7) {
                do {
                    if (load<U8>(input, 452)) {
                        store<U8>(input, 452, 0u);
                    }
                    input = input + 456u;
                    ++value1;
                    word0 = value1;
                } while (word0 != value7);
            }
            if (value6 < 1368u) goto done7;
            value1 = value3 + value5;
            do {
                if (load<U8>(input, 452)) {
                    store<U8>(input, 452, 0u);
                }
                if (load<U8>(input, 908)) {
                    store<U8>(input, 908, 0u);
                }
                if (load<U8>((input + 1364u), 0u)) {
                    store<U8>(input, 1364, 0u);
                }
                if (load<U8>((input + 1820u), 0u)) {
                    store<U8>(input, 1820, 0u);
                }
                input = input + 1824u;
                word0 = input;
            } while (word0 != value1);
        done7:;
            value2 = value2 + 4996u;
            word0 = value2;
        } while (word0 != value4);
    }
}

// 原函式 5446
U32 recordwriters5446(U32 input) {
    store<U32>(input, 0, 4557276u);
    browserhooks785((input + 8u));
    return input;
}

// 原函式 5447
void recordwriters5447(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    arg1 = load<U32>(arg3, 4);
    store<U32>(arg2, 4, arg1);
    if (arg1) {
        store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    }
    store<U32>(arg2, 8, load<U32>(arg3, 8));
    store<U32>(arg2, 11, load<U32>(arg3, 11));
}

// 原函式 5448
void recordwriters5448(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1, word2;
    store<U8>(arg2, 0, 0u);
    store<U64>(arg2, 20, 0ull);
    store<U8>(arg2, 8, 0u);
    store<U8>(arg2, 4, 0u);
    store<U8>(arg2, 16, 0u);
    store<U64>(arg2, 28, 0ull);
    store<U16>(arg2, 36, 0u);
    store<U8>(arg2, 4, U32(load<U8>(arg3, 4)));
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    if (arg2 == arg3) goto done2;
    arg1 = arg2 + 20u;
    if (S32(load<S8>(arg3, 31)) >= 0) {
        store<U64>(arg1, 0, load<U64>(arg3, 20));
        store<U32>(arg1, 8, load<U32>(arg3, 28));
        goto done2;
    }
    word1 = load<U32>(arg3, 20);
    word2 = load<U32>(arg3, 24);
    word0 = assigninlinetext(arg1, word1, word2);
done2:;
    store<U16>(arg2, 32, U32(load<U16>(arg3, 32)));
    store<U8>(arg2, 34, U32(load<U8>(arg3, 34)));
    store<U16>(arg2, 35, U32(load<U16>(arg3, 35)));
    store<U8>(arg2, 37, U32(load<U8>(arg3, 37)));
    store<F32>(arg2, 40, load<F32>(arg3, 40));
    store<F32>(arg2, 44, load<F32>(arg3, 44));
}

// 原函式 5451
void recordwriters5451(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4557304u);
    store<U64>(arg2, 8, load<U64>(arg1, 8));
    store<U64>(arg2, 16, load<U64>(arg1, 16));
    store<U64>(arg2, 24, load<U64>(arg1, 24));
    store<U64>(arg2, 32, load<U64>(arg1, 32));
}

// 原函式 5465
void recordwriters5465(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<U32>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5466
void recordwriters5466(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<U16>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5467
void recordwriters5467(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<U8>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5468
void recordwriters5468(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<S32>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5469
void recordwriters5469(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<S16>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5470
void recordwriters5470(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, U64(load<S8>(arg3, 0)));
    store<U32>(arg1, 0, 6u);
}

// 原函式 5471
void recordwriters5471(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 8, U32(load<U8>(arg3, 0)));
    store<U32>(arg1, 0, 1u);
}

// 原函式 5521
U32 recordwriters5521(U32 input) {
    store<U32>(input, 0, 4424168u);
    return input;
}

// 原函式 5590
U32 recordwriters5590(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4428312u);
    word0 = owners370((input + 1440u));
    word0 = owners370((input + 784u));
    return owners370(input);
}

// 原函式 5956
U32 recordwriters5956(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    U64 value7 = 0, wide1;
    arg1 = 0u;
    value2 = load<U32>(arg2, 0);
    word0 = load<U32>(value2, 0);
    value4 = load<U8>(word0, 0);
    switch (value4) {
        case 0: goto done2;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done2;
        default: goto done4;
    }
done4:;
    if (value4 == 64u) goto done2;
done3:;
    arg1 = load<U32>(value2, 8);
    if (arg1) {
        word0 = arg1;
        wide1 = (U64(load<U32>(arg1, 4)) * 103225ull) + 910ull;
        arg1 = U32(urem(wide1, 2147483521ull));
        store<U32>(word0, 4, arg1);
        word0 = (arg1 & 1u) + 1u;
        goto done5;
    }
    word0 = 1u;
done5:;
    value6 = word0;
    if (load<U8>(value2, 12)) {
        arg1 = 0u;
        value2 = 5583110u;
        if (load<U8>(5583210u, 0)) goto done6;
        if (load<U8>(5583008u, 0)) goto done8;
        do {
            store<U8>((arg1 + 5582908u), 0u, arg1);
            store<U8>((arg1 + 5582909u), 0u, (arg1 + 1u));
            store<U8>((arg1 + 5582910u), 0u, (arg1 + 2u));
            store<U8>((arg1 + 5582911u), 0u, (arg1 + 3u));
            store<U8>((arg1 + 5582912u), 0u, (arg1 + 4u));
            arg1 = arg1 + 5u;
            word0 = arg1;
        } while (word0 != 100u);
        value2 = 0u;
        arg1 = 99u;
        if (arg1) {
            value7 = 3069121151ull;
            do {
                value3 = arg1 + 5582908u;
                value5 = U32(load<U8>(value3, 0));
                word0 = value3;
                value7 = urem(((value7 * 103225ull) + 910ull), 2147483521ull);
                value3 = (urem(U32(value7), (arg1 + 1u))) + 5582908u;
                store<U8>(word0, 0, U32(load<U8>(value3, 0)));
                store<U8>(value3, 0, value5);
                --arg1;
            } while (arg1);
        }
        do {
            arg1 = value2 + 5582908u;
            word0 = load<U8>(arg1, 0);
            if (!(value2 ? word0 : 1u)) goto done16;
            arg1 = (value2 | 1u) + 5582908u;
            word0 = arg1;
            if (!load<U8>(word0, 0)) goto done16;
            arg1 = (value2 | 2u) + 5582908u;
            word0 = arg1;
            if (!load<U8>(word0, 0)) goto done16;
            arg1 = (value2 | 3u) + 5582908u;
            word0 = arg1;
            if (!load<U8>(word0, 0)) goto done16;
            value2 = value2 + 4u;
            word0 = value2;
        } while (word0 != 100u);
        word0 = 0u;
        goto done15;
    done16:;
        store<U8>(arg1, 0, U32(load<U8>(5582908u, 0)));
        store<U8>(5582908u, 0, 0u);
        word0 = 0u;
    done15:;
        arg1 = word0;
        do {
            value2 = arg1 + 5582908u;
            if (U32(U32(load<U8>(value2, 0)) == 64u) & U32(arg1 != 64u)) goto done10;
            value2 = (arg1 | 1u) + 5582908u;
            if (U32(load<U8>(value2, 0)) == 64u) goto done10;
            value2 = (arg1 | 2u) + 5582908u;
            if (U32(load<U8>(value2, 0)) == 64u) goto done10;
            value2 = (arg1 | 3u) + 5582908u;
            if (U32(load<U8>(value2, 0)) == 64u) goto done10;
            arg1 = arg1 + 4u;
            word0 = arg1;
        } while (word0 != 100u);
        word0 = 0u;
        goto done9;
    }
    arg1 = 0u;
    value2 = 5582908u;
    if (load<U8>(5583008u, 0)) goto done6;
    do {
        store<U8>((arg1 + 5582908u), 0u, arg1);
        store<U8>((arg1 + 5582909u), 0u, (arg1 + 1u));
        store<U8>((arg1 + 5582910u), 0u, (arg1 + 2u));
        store<U8>((arg1 + 5582911u), 0u, (arg1 + 3u));
        store<U8>((arg1 + 5582912u), 0u, (arg1 + 4u));
        arg1 = arg1 + 5u;
        word0 = arg1;
    } while (word0 != 100u);
    value2 = 0u;
    arg1 = 99u;
    if (arg1) {
        value7 = 3069121151ull;
        do {
            value3 = arg1 + 5582908u;
            value5 = U32(load<U8>(value3, 0));
            word0 = value3;
            value7 = urem(((value7 * 103225ull) + 910ull), 2147483521ull);
            value3 = (urem(U32(value7), (arg1 + 1u))) + 5582908u;
            store<U8>(word0, 0, U32(load<U8>(value3, 0)));
            store<U8>(value3, 0, value5);
            --arg1;
        } while (arg1);
    }
    do {
        arg1 = value2 + 5582908u;
        word0 = load<U8>(arg1, 0);
        if (!(value2 ? word0 : 1u)) goto done23;
        arg1 = (value2 | 1u) + 5582908u;
        word0 = arg1;
        if (!load<U8>(word0, 0)) goto done23;
        arg1 = (value2 | 2u) + 5582908u;
        word0 = arg1;
        if (!load<U8>(word0, 0)) goto done23;
        arg1 = (value2 | 3u) + 5582908u;
        word0 = arg1;
        if (!load<U8>(word0, 0)) goto done23;
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != 100u);
    word0 = 0u;
    goto done22;
done23:;
    store<U8>(arg1, 0, U32(load<U8>(5582908u, 0)));
    store<U8>(5582908u, 0, 0u);
    word0 = 0u;
done22:;
    arg1 = word0;
    do {
        value2 = arg1 + 5582908u;
        if (U32(U32(load<U8>(value2, 0)) == 64u) & U32(arg1 != 64u)) goto done26;
        value2 = (arg1 | 1u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 64u) goto done26;
        value2 = (arg1 | 2u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 64u) goto done26;
        value2 = (arg1 | 3u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 64u) goto done26;
        arg1 = arg1 + 4u;
        word0 = arg1;
    } while (word0 != 100u);
    word0 = 0u;
    goto done25;
done26:;
    store<U8>(value2, 0, U32(load<U8>(5582972u, 0)));
    store<U8>(5582972u, 0, 64u);
    word0 = 0u;
done25:;
    arg1 = word0;
    do {
        value2 = arg1 + 5582908u;
        if (U32(U32(load<U8>(value2, 0)) == 4u) & U32(arg1 != 4u)) goto done30;
        value2 = (arg1 | 1u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done30;
        value2 = (arg1 | 2u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done30;
        value2 = (arg1 | 3u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done30;
        arg1 = arg1 + 4u;
        word0 = arg1;
    } while (word0 != 100u);
    goto done28;
done30:;
    store<U8>(value2, 0, U32(load<U8>(5582912u, 0)));
    store<U8>(5582912u, 0, 4u);
done28:;
    value2 = 5582908u;
    word0 = 5583008u;
    goto done7;
done10:;
    store<U8>(value2, 0, U32(load<U8>(5582972u, 0)));
    store<U8>(5582972u, 0, 64u);
    word0 = 0u;
done9:;
    arg1 = word0;
    do {
        value2 = arg1 + 5582908u;
        if (U32(U32(load<U8>(value2, 0)) == 4u) & U32(arg1 != 4u)) goto done33;
        value2 = (arg1 | 1u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done33;
        value2 = (arg1 | 2u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done33;
        value2 = (arg1 | 3u) + 5582908u;
        if (U32(load<U8>(value2, 0)) == 4u) goto done33;
        arg1 = arg1 + 4u;
        word0 = arg1;
    } while (word0 != 100u);
    goto done31;
done33:;
    store<U8>(value2, 0, U32(load<U8>(5582912u, 0)));
    store<U8>(5582912u, 0, 4u);
done31:;
    arg1 = 0u;
    store<U8>(5583008u, 0, 1u);
done8:;
    do {
        value2 = 5583110u;
        store<U8>((U32(load<U8>((arg1 + 5582908u), 0u)) + 5583110u), 0u, arg1);
        store<U8>((U32(load<U8>((arg1 + 5582909u), 0u)) + 5583110u), 0u, (arg1 + 1u));
        store<U8>((U32(load<U8>((arg1 + 5582910u), 0u)) + 5583110u), 0u, (arg1 + 2u));
        store<U8>((U32(load<U8>((arg1 + 5582911u), 0u)) + 5583110u), 0u, (arg1 + 3u));
        store<U8>((U32(load<U8>((arg1 + 5582912u), 0u)) + 5583110u), 0u, (arg1 + 4u));
        arg1 = arg1 + 5u;
        word0 = arg1;
    } while (word0 != 100u);
    word0 = 5583210u;
done7:;
    store<U8>(word0, 0, 1u);
done6:;
    arg1 = 1u;
    value4 = U32(load<U8>((value2 + value4), 0u));
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 0);
    if (value6 != 1u) {
        word1 = load<U8>((value2 + value4), 0u);
        goto done35;
    }
    word1 = value4;
done35:;
    store<U8>(word0, 0, word1);
done2:;
    return arg1;
}

// 原函式 6451
void recordwriters6451(U32 arg1, U32 arg2) {
    U64 value2 = 0, wide1;
    U32 word0;
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 4)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 4, value2);
    store<U8>(load<U32>(arg2, 0), 0u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 4)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 4, value2);
    store<U8>(load<U32>(arg2, 0), 1u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 4)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 4, value2);
    store<U8>(load<U32>(arg2, 0), 2u, value2);
    word0 = load<U32>(arg2, 4);
    arg1 = load<U32>(word0, 8);
    wide1 = (U64(load<U32>(arg1, 4)) * 103225ull) + 910ull;
    value2 = urem(wide1, 2147483521ull);
    store<U32>(arg1, 4, value2);
    store<U8>(load<U32>(arg2, 0), 3u, value2);
}

// 原函式 7010
void recordwriters7010(U32 input) {
    if (load<U8>(input, 788)) {
        store<U8>(input, 788, 0u);
    }
    if (load<U8>(input, 712)) {
        store<U8>(input, 712, 0u);
    }
    if (load<U8>(input, 88)) {
        store<U8>(input, 88, 0u);
    }
    if (load<U8>(input, 260)) {
        store<U8>(input, 260, 0u);
    }
    if (load<U8>(input, 520)) {
        store<U8>(input, 520, 0u);
    }
}

// 原函式 7014
void recordwriters7014(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 maximum2;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 maximum;
    F32 real1, real2, real3, real4, real0;
    F64 value31 = 0, value32 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    U64 value33 = 0;
    frame = clientmem::pushframe(320);
    value5 = load<U32>(arg2, 24);
    value3 = value5;
    store<U64>(frame, 56, load<U64>(value3, 16));
    store<U64>(frame, 48, load<U64>(value5, 8));
    store<U64>(frame, 40, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value14 = load<F32>(value3, 16);
    value7 = load<F32>(value5, 0);
    value8 = load<F32>(value5, 8);
    value10 = value8 * 0.0f;
    store<F32>(value3, 16, (value14 + ((value7 * 50.0f) + value10)));
    value14 = value14 * 0.0f;
    store<F32>(value5, 8, (value14 + (value8 + (value7 * 0.0f))));
    store<F32>(value5, 0, (value14 + (value7 + value10)));
    value14 = load<F32>(value5, 20);
    value8 = value14 * 0.0f;
    value7 = load<F32>(value5, 4);
    value10 = load<F32>(value5, 12);
    value12 = value10 * 0.0f;
    store<F32>(value5, 4, (value8 + (value7 + value12)));
    store<F32>(value5, 12, (value8 + (value10 + (value7 * 0.0f))));
    store<F32>(value5, 20, (value14 + ((value7 * 50.0f) + value12)));
    value3 = load<U32>(arg2, 24);
    value31 = load<F64>(arg2, 16);
    store<U64>(frame, 32, load<U64>(arg2, 36));
    store<U64>(frame, 24, load<U64>(arg2, 28));
    value6 = arg1 + 8u;
    value10 = load<F32>(arg2, 48);
    value12 = load<F32>(arg2, 44);
    value4 = load<U32>(arg2, 60);
    if (load<U8>(arg1, 788)) {
        value14 = load<F32>(arg1, 724);
        goto done2;
    }
    value7 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 8);
    real1 = load<F32>(arg2, 12);
    value15 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 188, value15);
    maximum = __builtin_wasm_max_f32((value8 + -50.0f), 0.0f);
    store<F32>(frame, 184, maximum);
    value9 = __builtin_wasm_max_f32(value14, 0.0f);
    store<F32>(frame, 180, value9);
    maximum2 = __builtin_wasm_max_f32((value7 + -50.0f), 0.0f);
    store<F32>(frame, 176, maximum2);
    recordwriters1587((frame + 224u), value6, (frame + 176u));
    store<U64>(frame, 104, load<U64>(frame, 240));
    store<U64>(frame, 96, load<U64>(frame, 232));
    store<U64>(frame, 88, load<U64>(frame, 224));
    value7 = load<F32>(frame, 232);
    value14 = load<F32>(frame, 240);
    value8 = load<F32>(frame, 224);
    value13 = load<F32>(frame, 228);
    value16 = load<F32>(frame, 236);
    value17 = load<F32>(frame, 244);
    store<F32>(arg1, 760, value15);
    store<F32>(arg1, 756, maximum);
    store<F32>(arg1, 752, value9);
    store<F32>(arg1, 748, maximum2);
    store<F32>(arg1, 744, (value17 + 0.0f));
    store<F32>(arg1, 740, (U32(value14 > 0.0f) ? value14 : 0.0f));
    store<F32>(arg1, 736, (value16 + 0.0f));
    store<F32>(arg1, 732, (U32(value7 > 0.0f) ? value7 : 0.0f));
    store<F32>(arg1, 728, (value13 + 0.0f));
    value14 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg1, 724, value14);
    store<U64>(arg1, 764, load<U64>(frame, 88));
    store<U64>(arg1, 772, load<U64>(frame, 96));
    store<U64>(arg1, 780, load<U64>(frame, 104));
    if (load<U8>(arg1, 788)) goto done2;
    store<U8>(arg1, 788, 1u);
done2:;
    value8 = value10 + 0.0f;
    value15 = value12 + 50.0f;
    store<U64>(frame, 80, load<U64>(value3, 16));
    store<U64>(frame, 72, load<U64>(value3, 8));
    store<U64>(frame, 64, load<U64>(value3, 0));
    switch ((load<U32>(arg1, 720) - 1u)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done7;
    }
done7:;
    value7 = load<F32>(arg1, 764);
    real0 = 0.0f;
    goto done4;
done6:;
    value7 = load<F32>(arg1, 764);
    real0 = (value14 * 0.5f) - (value7 * 0.5f);
    goto done4;
done5:;
    value7 = load<F32>(arg1, 764);
    real0 = value14 - value7;
done4:;
    value28 = real0;
    value12 = load<F32>(arg1, 768);
    value33 = load<U64>(arg1, 756);
    value14 = load<F32>(arg1, 752);
    value10 = load<F32>(arg1, 748);
    store<U64>(frame, 124, load<U64>(frame, 32));
    store<F32>(frame, 92, value14);
    store<U32>(frame, 112, value3);
    store<F64>(frame, 104, value31);
    store<U64>(frame, 96, value33);
    store<U64>(frame, 116, load<U64>(frame, 24));
    store<U32>(frame, 148, value4);
    store<F32>(frame, 136, value8);
    value9 = value15 + value28;
    store<F32>(frame, 132, value9);
    store<F32>(frame, 88, value10);
    value14 = U32(value12 < value14) ? value12 : value14;
    store<F32>(frame, 144, value14);
    value7 = U32(value7 < value10) ? value7 : value10;
    store<F32>(frame, 140, value7);
    value11 = load<F32>(frame, 116);
    if (value11 > (value9 + value7)) goto done8;
    value16 = value11 + load<F32>(frame, 124);
    if (value16 < value9) goto done8;
    value13 = load<F32>(frame, 120);
    if (value13 > (value8 + value14)) goto done8;
    value17 = value13 + load<F32>(frame, 128);
    if (value17 < value8) goto done8;
    store<U8>(value3, 48, 1u);
    value14 = 0.0f;
    value12 = load<F32>(value3, 20);
    value15 = value12 * 0.0f;
    value7 = load<F32>(value3, 4);
    value19 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value15 + ((value7 * 0.0f) + value19)));
    value18 = load<F32>(value3, 16);
    value20 = value18 * 0.0f;
    value10 = load<F32>(value3, 0);
    value21 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value20 + ((value10 * 0.0f) + value21)));
    real1 = value12;
    value12 = value19 * 0.0f;
    store<F32>(value3, 20, (real1 + ((value7 * value28) + value12)));
    value19 = value21 * 0.0f;
    store<F32>(value3, 16, (value18 + ((value10 * value28) + value19)));
    store<F32>(value3, 4, (value15 + (value7 + value12)));
    store<F32>(value3, 0, (value20 + (value10 + value19)));
    recordwriters1587((frame + 224u), value6, (frame + 88u));
    store<U64>(frame, 168, load<U64>(value3, 16));
    store<U64>(frame, 160, load<U64>(value3, 8));
    store<U64>(frame, 152, load<U64>(value3, 0));
    value15 = load<F32>(arg1, 532);
    value4 = load<U32>(arg1, 524);
    switch ((value4 - 1u)) {
        case 0: goto done11;
        case 1: goto done10;
        default: goto done12;
    }
done12:;
    value12 = load<F32>(arg1, 572);
    goto done9;
done11:;
    value12 = load<F32>(arg1, 572);
    value14 = (value15 * 0.5f) - (value12 * 0.5f);
    goto done9;
done10:;
    value12 = load<F32>(arg1, 572);
    value14 = value15 - value12;
done9:;
    value19 = value9 + 0.0f;
    real0 = value19;
    value7 = load<F32>(arg1, 568);
    real1 = value7;
    value18 = load<F32>(arg1, 552);
    real2 = value18;
    if ((real0 + (U32(value7 < value18) ? real1 : real2)) < value11) {
        arg2 = value3;
        goto done13;
    }
    if (value16 < value19) {
        arg2 = value3;
        goto done13;
    }
    value20 = value14 + value8;
    real0 = value20;
    value21 = load<F32>(arg1, 556);
    real2 = value21;
    if ((real0 + (U32(value12 < value21) ? value12 : real2)) < value13) {
        arg2 = value3;
        goto done13;
    }
    arg2 = value3;
    if (value17 < value20) goto done13;
    value23 = load<F32>(arg1, 564);
    value26 = load<F32>(arg1, 560);
    store<U8>(value3, 48, 1u);
    value7 = load<F32>(value3, 20);
    value24 = load<F32>(value3, 4);
    value8 = value24 * 0.0f;
    value10 = load<F32>(value3, 12);
    value9 = value7 + (value8 + (value14 * value10));
    store<F32>(value3, 20, value9);
    value22 = load<F32>(value3, 16);
    value25 = load<F32>(value3, 0);
    value27 = value25 * 0.0f;
    value12 = load<F32>(value3, 8);
    value16 = value22 + (value27 + (value14 * value12));
    store<F32>(value3, 16, value16);
    value29 = value7 * 0.0f;
    value8 = value29 + (value8 + value10);
    store<F32>(value3, 12, value8);
    value22 = value22 * 0.0f;
    value7 = value22 + (value27 + value12);
    store<F32>(value3, 8, value7);
    value10 = value29 + (value24 + (value10 * 0.0f));
    store<F32>(value3, 4, value10);
    value12 = value22 + (value25 + (value12 * 0.0f));
    store<F32>(value3, 0, value12);
    word0 = load<U32>(value6, 0);
    if (!(!load<U8>(word0, 5))) goto branch17;
    if (load<U8>(arg1, 88)) {
        real0 = load<F32>(arg1, 28);
        goto done18;
    }
    store<U8>(arg1, 88, 1u);
    store<U64>(arg1, 80, 4715268810954768384ull);
    store<U64>(arg1, 72, 4715268810954768384ull);
    store<U64>((arg1 + 64u), 0u, 4715268810954768384ull);
    store<F32>(arg1, 60, value23);
    store<F32>(arg1, 56, value26);
    store<F32>(arg1, 52, value21);
    store<F32>(arg1, 48, value18);
    store<U64>(arg1, 40, 4715268810954768384ull);
    store<U64>(arg1, 32, 4715268810954768384ull);
    store<U64>(arg1, 24, 4715268810954768384ull);
    real0 = 15.0f;
done18:;
    value7 = real0;
    store<U64>(frame, 240, load<U64>(value3, 16));
    store<U64>(frame, 232, load<U64>(value3, 8));
    store<U64>(frame, 224, load<U64>(value3, 0));
    switch ((load<U32>(arg1, 20) - 1u)) {
        case 0: goto done22;
        case 1: goto done21;
        default: goto done23;
    }
done23:;
    value7 = load<F32>(arg1, 68);
    real0 = 0.0f;
    goto done20;
done22:;
    real0 = value7 * 0.5f;
    value7 = load<F32>(arg1, 68);
    real0 = real0 - (value7 * 0.5f);
    goto done20;
done21:;
    real0 = value7;
    value7 = load<F32>(arg1, 68);
    real0 = real0 - value7;
done20:;
    value8 = real0;
    word0 = value3;
    value10 = load<F32>(arg1, 64);
    real3 = value10;
    value12 = load<F32>(arg1, 48);
    real4 = value12;
    if (value11 > (value19 + (U32(value10 < value12) ? real3 : real4))) goto done24;
    word0 = value3;
    value10 = value20 + value8;
    real2 = value10;
    value12 = load<F32>(arg1, 52);
    real4 = value12;
    if (value13 > (real2 + (U32(value7 < value12) ? value7 : real4))) goto done24;
    word0 = value3;
    if (value10 > value17) goto done24;
    value7 = load<F32>(value3, 8);
    value12 = load<F32>(value3, 0);
    value9 = load<F32>(value3, 16);
    value10 = load<F32>(value3, 12);
    value11 = load<F32>(value3, 4);
    value13 = load<F32>(value3, 20);
    store<U8>(value3, 48, 1u);
    value16 = value11 * 0.0f;
    value17 = value13 + (value16 + (value8 * value10));
    value13 = value13 * 0.0f;
    value11 = value13 + (value11 + (value10 * 0.0f));
    value19 = value11 * 0.0f;
    value13 = value13 + (value16 + value10);
    value10 = value13 * 0.0f;
    value16 = value17 + (value19 + value10);
    value17 = value17 * 0.0f;
    value10 = value17 + ((value11 * 15.0f) + value10);
    value11 = value17 + (value19 + (value13 * 15.0f));
    store<F32>(value3, 20, (value16 + ((value10 * 0.5f) + (value11 * 0.5f))));
    value13 = value12 * 0.0f;
    value8 = value9 + (value13 + (value8 * value7));
    value9 = value9 * 0.0f;
    value12 = value9 + (value12 + (value7 * 0.0f));
    value17 = value12 * 0.0f;
    value9 = value9 + (value13 + value7);
    value7 = value9 * 0.0f;
    value13 = value8 + (value17 + value7);
    value8 = value8 * 0.0f;
    value7 = value8 + ((value12 * 15.0f) + value7);
    value8 = value8 + (value17 + (value9 * 15.0f));
    store<F32>(value3, 16, (value13 + ((value7 * 0.5f) + (value8 * 0.5f))));
    value12 = value16 * 0.0f;
    store<F32>(value3, 12, (value12 + ((value10 * 0.0f) + value11)));
    value9 = value13 * 0.0f;
    store<F32>(value3, 8, (value9 + ((value7 * 0.0f) + value8)));
    store<F32>(value3, 4, (value12 + (value10 + (value11 * 0.0f))));
    store<F32>(value3, 0, (value9 + (value7 + (value8 * 0.0f))));
    store<U8>(frame, 178, 255u);
    store<U16>(frame, 176, 65535u);
    store<U8>(frame, 290, 0u);
    store<U16>(frame, 288, 0u);
    arg2 = clientmem::pushframe(32);
    store<U64>(arg2, 24, load<U64>(value3, 16));
    store<U64>(arg2, 16, load<U64>(value3, 8));
    store<U64>(arg2, 8, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value7 = load<F32>(value3, 16);
    value8 = load<F32>(value3, 0);
    value10 = value8 * 0.0f;
    value12 = load<F32>(value3, 8);
    value9 = value12 * 0.0f;
    value11 = value7 + (value10 + value9);
    value13 = value11 * 0.0f;
    value16 = value7 * 0.0f;
    value7 = value16 + ((value8 * 0.001953125f) + value9);
    value8 = value16 + (value10 + (value12 * 0.001953125f));
    store<F32>(value3, 0, (value13 + (value7 + (value8 * 0.0f))));
    store<F32>(value3, 8, (value13 + ((value7 * 0.0f) + value8)));
    store<F32>(value3, 16, (value11 + ((value7 * -256.0f) + (value8 * -256.0f))));
    value7 = load<F32>(value3, 20);
    value8 = load<F32>(value3, 4);
    value10 = value8 * 0.0f;
    value12 = load<F32>(value3, 12);
    value9 = value12 * 0.0f;
    value11 = value7 + (value10 + value9);
    value13 = value11 * 0.0f;
    value16 = value7 * 0.0f;
    value7 = value16 + ((value8 * 0.001953125f) + value9);
    value8 = value16 + (value10 + (value12 * 0.001953125f));
    store<F32>(value3, 4, (value13 + (value7 + (value8 * 0.0f))));
    store<F32>(value3, 12, (value13 + ((value7 * 0.0f) + value8)));
    store<F32>(value3, 20, (value11 + ((value7 * -256.0f) + (value8 * -256.0f))));
    if (!load<U8>(5455220u, 0)) {
        indirect410(5454792u, 303953u);
        store<U8>(5455220u, 0, 1u);
    }
    if (!load<U8>(5455652u, 0)) {
        browserhooks403(5455224u, 5454792u, 50.0f, 1u, 1u, 1.0f);
        store<U8>(5455652u, 0, 1u);
    }
    if (U32(load<U8>(value3, 56)) != 1u) {
        store<U8>(value3, 56, 1u);
        setlinejoin(load<U32>(value3, 228), 1u);
    }
    if (load<U32>(value3, 52) != 1u) {
        store<U32>(value3, 52, 1u);
        setlinecap(load<U32>(value3, 228), 1u);
    }
    store<U8>(arg2, 6, U32(load<U8>(frame, 290)));
    store<U16>(arg2, 4, U32(load<U16>(frame, 288)));
    setfillcolor(value3, (arg2 + 4u));
    value4 = owners382(5454792u);
    word0 = value4;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value3);
        word0 = load<U32>(value3, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5455180u, 0)));
    }
    value4 = owners382(5455224u);
    word0 = value4;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value3);
        word0 = load<U32>(value3, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5455612u, 0)));
    }
    store<U8>(arg2, 2, U32(load<U8>(frame, 178)));
    store<U16>(arg2, 0, U32(load<U16>(frame, 176)));
    setfillcolor(value3, arg2);
    value4 = owners382(5454792u);
    word0 = value4;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value3);
        word0 = load<U32>(value3, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5455180u, 0)));
    }
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(value3, 16, load<U64>(arg2, 24));
    store<U64>(value3, 8, load<U64>(arg2, 16));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(arg2, 32);
    store<U8>(value3, 48, 1u);
    value7 = load<F32>(value3, 20);
    value8 = load<F32>(value3, 4);
    value10 = value8 * 0.0f;
    value12 = load<F32>(value3, 12);
    value9 = value12 * 0.0f;
    store<F32>(value3, 20, (value7 + (value10 + value9)));
    value11 = load<F32>(value3, 16);
    value13 = load<F32>(value3, 0);
    value16 = value13 * 0.0f;
    value17 = load<F32>(value3, 8);
    value19 = value17 * 0.0f;
    store<F32>(value3, 16, (value11 + (value16 + value19)));
    value7 = value7 * 0.0f;
    store<F32>(value3, 12, (value7 + (value10 + (value12 * 0.001953125f))));
    value10 = value11 * 0.0f;
    store<F32>(value3, 8, (value10 + (value16 + (value17 * 0.001953125f))));
    store<F32>(value3, 4, (value7 + ((value8 * 0.001953125f) + value9)));
    store<F32>(value3, 0, (value10 + ((value13 * 0.001953125f) + value19)));
    if (!load<U8>(6487544u, 0)) {
        indirect410(6487116u, 423302u);
        store<U8>(6487544u, 0, 1u);
    }
    if (!load<U8>(6487976u, 0)) {
        browserhooks403(6487548u, 6487116u, 100.0f, 1u, 1u, 1.0f);
        store<U8>(6487976u, 0, 1u);
    }
    if (!load<U8>(6488408u, 0)) {
        browserhooks403(6487980u, 6487116u, 150.0f, 1u, 1u, 1.0f);
        store<U8>(6488408u, 0, 1u);
    }
    value31 = load<F64>(value3, 168);
    value32 = value31 * 0.5;
    minimum = __builtin_wasm_min_f64(value32, 1.0);
    value32 = U32(value32 < 0.0) ? 0.0 : minimum;
    store<F64>(value3, 168, value32);
    setopacity(load<U32>(value3, 228), F32(value32));
    store<U8>(frame, 22, 0u);
    store<U8>(frame, 178, 0u);
    store<U16>(frame, 176, 0u);
    store<U16>(frame, 20, 0u);
    setfillcolor(value3, (frame + 20u));
    arg2 = owners382(6487980u);
    word0 = arg2;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value3);
        word0 = load<U32>(value3, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6488368u, 0)));
    }
    minimum2 = __builtin_wasm_min_f64(value31, 1.0);
    value31 = U32(value31 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value31);
    setopacity(load<U32>(value3, 228), F32(value31));
    value31 = load<F64>(value3, 168);
    value32 = value31 * 0.75;
    minimum3 = __builtin_wasm_min_f64(value32, 1.0);
    value32 = U32(value32 < 0.0) ? 0.0 : minimum3;
    store<F64>(value3, 168, value32);
    setopacity(load<U32>(value3, 228), F32(value32));
    store<U8>(frame, 18, 255u);
    store<U8>(frame, 290, 255u);
    store<U16>(frame, 288, 65535u);
    store<U16>(frame, 16, 65535u);
    setfillcolor(value3, (frame + 16u));
    arg2 = owners382(6487548u);
    word0 = arg2;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value3);
        word0 = load<U32>(value3, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6487936u, 0)));
    }
    minimum4 = __builtin_wasm_min_f64(value31, 1.0);
    value31 = U32(value31 < 0.0) ? 0.0 : minimum4;
    store<F64>(value3, 168, value31);
    setopacity(load<U32>(value3, 228), F32(value31));
    value7 = load<F32>(value3, 20) * 0.0f;
    value8 = load<F32>(value3, 4);
    value10 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value7 + ((value8 * 0.0f) + value10)));
    value12 = load<F32>(value3, 16) * 0.0f;
    value9 = load<F32>(value3, 0);
    value11 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value12 + ((value9 * 0.0f) + value11)));
    store<F32>(value3, 4, (value7 + (value8 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value12 + (value9 + (value11 * 0.0f))));
    word0 = load<U32>(frame, 112);
done24:;
    arg2 = word0;
    store<U64>(value3, 0, load<U64>(frame, 224));
    store<U64>(value3, 16, load<U64>(frame, 240));
    store<U64>(value3, 8, load<U64>(frame, 232));
    store<U8>(value3, 48, 1u);
    value9 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 16);
    value12 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 12);
    value7 = load<F32>(arg2, 8);
branch17:;
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value9 + ((value10 * -0.0f) - (value8 * value14))));
    store<F32>(arg2, 16, (value16 + ((value12 * -0.0f) - (value7 * value14))));
    value14 = value9 * 0.0f;
    store<F32>(arg2, 12, (value14 + ((value10 * 0.0f) + value8)));
    value9 = value16 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value12 * 0.0f) + value7)));
    store<F32>(arg2, 4, (value14 + (value10 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value12 + (value7 * 0.0f))));
    value4 = load<U32>(arg1, 524);
    value7 = load<F32>(arg1, 568);
done13:;
    value14 = value7 + 0.0f;
    switch ((value4 - 1u)) {
        case 0: goto done39;
        case 1: goto done38;
        default: goto done40;
    }
done40:;
    value7 = load<F32>(arg1, 612);
    real0 = 0.0f;
    goto done37;
done39:;
    value7 = load<F32>(arg1, 612);
    real0 = (value15 * 0.5f) - (value7 * 0.5f);
    goto done37;
done38:;
    value7 = load<F32>(arg1, 612);
    real0 = value15 - value7;
done37:;
    value12 = real0;
    store<U32>(frame, 216, load<U32>(frame, 128));
    store<U64>(frame, 208, load<U64>(frame, 120));
    store<U64>(frame, 200, load<U64>(frame, 112));
    store<U64>(frame, 192, load<U64>(frame, 104));
    store<U64>(frame, 184, load<U64>(frame, 96));
    store<U64>(frame, 176, load<U64>(frame, 88));
    store<U64>(frame, 184, load<U64>(arg1, 600));
    store<U64>(frame, 176, load<U64>(arg1, 592));
    value10 = load<F32>(arg1, 596);
    value9 = load<F32>(arg1, 592);
    value8 = load<F32>(arg1, 608);
    value13 = load<F32>(frame, 132);
    value11 = load<F32>(frame, 136);
    value6 = load<U32>(frame, 148);
    store<U32>(frame, 264, load<U32>(frame, 216));
    store<U64>(frame, 256, load<U64>(frame, 208));
    store<U64>(frame, 248, load<U64>(frame, 200));
    store<U64>(frame, 240, load<U64>(frame, 192));
    store<U64>(frame, 232, load<U64>(frame, 184));
    store<U32>(frame, 284, value6);
    value11 = value12 + value11;
    store<F32>(frame, 272, value11);
    value13 = value14 + value13;
    store<F32>(frame, 268, value13);
    store<U64>(frame, 224, load<U64>(frame, 176));
    value7 = U32(value7 < value10) ? value7 : value10;
    store<F32>(frame, 280, value7);
    value10 = U32(value8 < value9) ? value8 : value9;
    store<F32>(frame, 276, value10);
    value9 = load<F32>(frame, 252);
    real0 = value9;
    if (real0 > (value13 + value10)) goto done41;
    if ((value9 + load<F32>(frame, 260)) < value13) goto done41;
    value10 = load<F32>(frame, 256);
    real0 = value10;
    if (real0 > (value11 + value7)) goto done41;
    if ((value10 + load<F32>(frame, 264)) < value11) goto done41;
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value7 * value14) + (value12 * value8))));
    value13 = load<F32>(arg2, 20);
    value16 = value13 * 0.0f;
    value10 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value16 + ((value10 * 0.0f) + value9)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value8 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value7 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value13 + ((value10 * value14) + (value12 * value9))));
    store<F32>(arg2, 4, (value16 + (value10 + (value9 * 0.0f))));
    buffers845((frame + 176u), (arg1 + 96u));
    word0 = load<U32>(frame, 176);
    word1 = load<U32>(5189020u, 0);
    if (word0 == (word1 + load<U32>(5189032u, 0))) goto done42;
    word0 = load<U32>(frame, 180);
    arg2 = load<U32>(word0, 40);
    word0 = !textview{arg2, 92}.size();
    if (word0) goto done42;
    recordwriters1263((frame + 176u), (arg1 + 140u), (frame + 224u));
    arg2 = load<U32>(frame, 248);
    store<U64>(frame, 304, load<U64>(arg2, 16));
    store<U64>(frame, 296, load<U64>(arg2, 8));
    store<U64>(frame, 288, load<U64>(arg2, 0));
    value9 = load<F32>(arg1, 160);
    value4 = load<U32>(arg1, 152);
    switch ((value4 - 1u)) {
        case 0: goto done45;
        case 1: goto done44;
        default: goto done46;
    }
done46:;
    value10 = load<F32>(arg1, 200);
    real0 = 0.0f;
    goto done43;
done45:;
    value10 = load<F32>(arg1, 200);
    real0 = (value9 * 0.5f) - (value10 * 0.5f);
    goto done43;
done44:;
    value10 = load<F32>(arg1, 200);
    real0 = value9 - value10;
done43:;
    value8 = real0;
    value11 = load<F32>(frame, 272);
    value13 = load<F32>(frame, 256);
    value16 = value13 + load<F32>(frame, 264);
    value17 = load<F32>(frame, 252);
    value19 = value17 + load<F32>(frame, 260);
    value26 = load<F32>(frame, 268);
    value18 = value26 + 0.0f;
    real1 = value18;
    value7 = load<F32>(arg1, 196);
    real2 = value7;
    value20 = load<F32>(arg1, 180);
    real3 = value20;
    if (value17 > (real1 + (U32(value7 < value20) ? real2 : real3))) goto done47;
    if (value18 > value19) goto done47;
    value18 = value8 + value11;
    real1 = value18;
    value20 = load<F32>(arg1, 184);
    real3 = value20;
    if (value13 > (real1 + (U32(value10 < value20) ? value10 : real3))) goto done47;
    if (value16 < value18) goto done47;
    value21 = load<F32>(arg2, 20);
    value24 = value21 * 0.0f;
    value22 = load<F32>(arg2, 4);
    value23 = value22 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value10 = value24 + (value23 + value7);
    store<F32>(arg2, 12, value10);
    value25 = load<F32>(arg2, 16);
    value27 = value25 * 0.0f;
    value29 = load<F32>(arg2, 0);
    value30 = value29 * 0.0f;
    value18 = load<F32>(arg2, 8);
    value20 = value27 + (value30 + value18);
    store<F32>(arg2, 8, value20);
    value21 = value21 + (value23 + (value8 * value7));
    store<F32>(arg2, 20, value21);
    value23 = value25 + (value30 + (value8 * value18));
    store<F32>(arg2, 16, value23);
    value7 = value24 + (value22 + (value7 * 0.0f));
    store<F32>(arg2, 4, value7);
    value18 = value27 + (value29 + (value18 * 0.0f));
    store<F32>(arg2, 0, value18);
    value4 = load<U32>(arg1, 140);
    store<U64>(frame, 192, load<U64>(arg2, 16));
    store<U64>(frame, 184, load<U64>(arg2, 8));
    store<U64>(frame, 176, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value24 = value7 * 0.0f;
    value22 = value10 * 0.0f;
    store<F32>(arg2, 20, (value21 + (value24 + value22)));
    value25 = value18 * 0.0f;
    value27 = value20 * 0.0f;
    store<F32>(arg2, 16, (value23 + (value25 + value27)));
    value21 = value21 * 0.0f;
    store<F32>(arg2, 12, (value21 + (value24 + value10)));
    value10 = value23 * 0.0f;
    store<F32>(arg2, 8, (value10 + (value25 + value20)));
    store<F32>(arg2, 4, (value21 + (value7 + value22)));
    store<F32>(arg2, 0, (value10 + (value18 + value27)));
    paths401(value4, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 192));
    store<U64>(arg2, 8, load<U64>(frame, 184));
    store<U64>(arg2, 0, load<U64>(frame, 176));
    store<U8>(arg2, 48, 1u);
    value21 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value21 + ((value7 * -0.0f) - (value10 * value8))));
    value23 = load<F32>(arg2, 16);
    value18 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value23 + ((value18 * -0.0f) - (value20 * value8))));
    value8 = value21 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value10 + (value7 * 0.0f))));
    value21 = value23 * 0.0f;
    store<F32>(arg2, 8, (value21 + (value20 + (value18 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value7 + (value10 * 0.0f))));
    store<F32>(arg2, 0, (value21 + (value18 + (value20 * 0.0f))));
    value4 = load<U32>(arg1, 152);
    value7 = load<F32>(arg1, 196);
done47:;
    value8 = value7 + 0.0f;
    switch ((value4 - 1u)) {
        case 0: goto done50;
        case 1: goto done49;
        default: goto done51;
    }
done51:;
    value10 = load<F32>(arg1, 240);
    real0 = 0.0f;
    goto done48;
done50:;
    value10 = load<F32>(arg1, 240);
    real0 = (value9 * 0.5f) - (value10 * 0.5f);
    goto done48;
done49:;
    value10 = load<F32>(arg1, 240);
    real0 = value9 - value10;
done48:;
    value7 = real0;
    value9 = value8 + value26;
    real1 = value9;
    value18 = load<F32>(arg1, 236);
    real2 = value18;
    value20 = load<F32>(arg1, 220);
    real3 = value20;
    if (value17 > (real1 + (U32(value18 < value20) ? real2 : real3))) goto done52;
    if (value9 > value19) goto done52;
    value9 = value7 + value11;
    real1 = value9;
    value11 = load<F32>(arg1, 224);
    real3 = value11;
    if (value13 > (real1 + (U32(value10 < value11) ? value10 : real3))) goto done52;
    if (value9 > value16) goto done52;
    value16 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 12);
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 8);
    value13 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 16);
    store<U8>(arg2, 48, 1u);
    value19 = value17 + ((value13 * value8) + (value7 * value11));
    value17 = value17 * 0.0f;
    value18 = value17 + (value13 + (value11 * 0.0f));
    value20 = value18 * 0.0f;
    value13 = value17 + (value11 + (value13 * 0.0f));
    value11 = value13 * 0.0f;
    value17 = value19 + (value20 + value11);
    value19 = value19 * 0.0f;
    value11 = value19 + ((value18 * 15.0f) + value11);
    value13 = value19 + (value20 + (value13 * 15.0f));
    store<F32>(arg2, 16, (value17 + ((value11 * 0.5f) + (value13 * 0.5f))));
    value17 = value17 * 0.0f;
    store<F32>(arg2, 8, (value17 + ((value11 * 0.0f) + value13)));
    store<F32>(arg2, 0, (value17 + (value11 + (value13 * 0.0f))));
    value11 = value16 + ((value9 * value8) + (value7 * value10));
    value13 = value16 * 0.0f;
    value16 = value13 + (value9 + (value10 * 0.0f));
    value17 = value16 * 0.0f;
    value9 = value13 + (value10 + (value9 * 0.0f));
    value10 = value9 * 0.0f;
    value13 = value11 + (value17 + value10);
    value11 = value11 * 0.0f;
    value10 = value11 + ((value16 * 15.0f) + value10);
    value9 = value11 + (value17 + (value9 * 15.0f));
    store<F32>(arg2, 20, (value13 + ((value10 * 0.5f) + (value9 * 0.5f))));
    value11 = value13 * 0.0f;
    store<F32>(arg2, 12, (value11 + ((value10 * 0.0f) + value9)));
    store<F32>(arg2, 4, (value11 + (value10 + (value9 * 0.0f))));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 0.4000000059604645f, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 14, 198u);
    store<U8>(frame, 178, 198u);
    store<U16>(frame, 176, 47157u);
    store<U16>(frame, 12, 47157u);
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 0.30000001192092896f, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 10, 245u);
    store<U8>(frame, 314, 245u);
    store<U16>(frame, 312, 58178u);
    store<U16>(frame, 8, 58178u);
    setfillcolor(arg2, (frame + 8u));
    fillpath(load<U32>(arg2, 228));
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value11 = -value8;
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value13 + ((value10 * value11) - (value8 * value7))));
    value16 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    real2 = value9 * value11;
    value11 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + (real2 - (value11 * value7))));
    value7 = value13 * 0.0f;
    store<F32>(arg2, 12, (value7 + (value8 + (value10 * 0.0f))));
    value13 = value16 * 0.0f;
    store<F32>(arg2, 8, (value13 + (value11 + (value9 * 0.0f))));
    store<F32>(arg2, 4, (value7 + (value10 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value13 + (value9 + (value11 * 0.0f))));
done52:;
    store<U64>(arg2, 0, load<U64>(frame, 288));
    store<U64>(arg2, 16, load<U64>(frame, 304));
    store<U64>(arg2, 8, load<U64>(frame, 296));
    store<U8>(arg2, 48, 1u);
done42:;
    arg2 = load<U32>(frame, 112);
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value13 = -value14;
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value7 * value13) - (value8 * value12))));
    value16 = load<F32>(arg2, 20);
    value17 = value16 * 0.0f;
    value10 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value17 + ((value10 * 0.0f) + value9)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value8 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value7 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value10 * value13) - (value9 * value12))));
    store<F32>(arg2, 4, (value17 + (value10 + (value9 * 0.0f))));
    value4 = load<U32>(arg1, 524);
    value8 = load<F32>(arg1, 608);
done41:;
    value8 = value14 + value8;
    switch ((value4 - 1u)) {
        case 0: goto done55;
        case 1: goto done54;
        default: goto done56;
    }
done56:;
    value14 = load<F32>(arg1, 652);
    real0 = 0.0f;
    goto done53;
done55:;
    value14 = load<F32>(arg1, 652);
    real0 = (value15 * 0.5f) - (value14 * 0.5f);
    goto done53;
done54:;
    value14 = load<F32>(arg1, 652);
    real0 = value15 - value14;
done53:;
    value10 = real0;
    value12 = load<F32>(frame, 116);
    real0 = value12;
    value9 = value8 + load<F32>(frame, 132);
    real1 = value9;
    value7 = load<F32>(arg1, 648);
    real2 = value7;
    value11 = load<F32>(arg1, 632);
    real3 = value11;
    if (real0 > (real1 + (U32(value7 < value11) ? real2 : real3))) goto done57;
    if ((value12 + load<F32>(frame, 124)) < value9) goto done57;
    value12 = load<F32>(frame, 120);
    real0 = value12;
    value9 = value10 + load<F32>(frame, 136);
    real1 = value9;
    value11 = load<F32>(arg1, 636);
    real3 = value11;
    if (real0 > (real1 + (U32(value11 > value14) ? value14 : real3))) goto done57;
    if ((value12 + load<F32>(frame, 128)) < value9) goto done57;
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value7 * value8) + (value10 * value14))));
    value13 = load<F32>(arg2, 20);
    value16 = value13 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value16 + ((value12 * 0.0f) + value9)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value14 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value7 + (value14 * 0.0f))));
    store<F32>(arg2, 20, (value13 + ((value12 * value8) + (value10 * value9))));
    store<F32>(arg2, 4, (value16 + (value12 + (value9 * 0.0f))));
    buffers845((frame + 224u), (arg1 + 264u));
    word0 = load<U32>(frame, 224);
    word1 = load<U32>(5189020u, 0);
    if (word0 == (word1 + load<U32>(5189032u, 0))) goto done58;
    word0 = load<U32>(frame, 228);
    value4 = load<U32>(word0, 40);
    word0 = !textview{value4, 92}.size();
    if (word0) goto done58;
    word0 = !textview{value4, 44}.size();
    if (word0) goto done58;
    store<U64>(frame, 240, load<U64>(arg2, 16));
    store<U64>(frame, 232, load<U64>(arg2, 8));
    store<U64>(frame, 224, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value7 = load<F32>(arg2, 16);
    value14 = value7 * 0.0f;
    value12 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    value11 = value9 * 0.0f;
    store<F32>(arg2, 0, (value14 + (value12 + value11)));
    real1 = value14;
    value14 = value12 * 0.0f;
    store<F32>(arg2, 8, (real1 + (value9 + value14)));
    store<F32>(arg2, 16, (value7 + (value14 + value11)));
    value7 = load<F32>(arg2, 20);
    value14 = value7 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    value11 = value9 * 0.0f;
    store<F32>(arg2, 4, (value14 + (value12 + value11)));
    real1 = value14;
    value14 = value12 * 0.0f;
    store<F32>(arg2, 12, (real1 + (value9 + value14)));
    store<F32>(arg2, 20, (value7 + (value14 + value11)));
    paths401((arg1 + 308u), arg2);
    store<U64>(arg2, 16, load<U64>(frame, 240));
    store<U64>(arg2, 8, load<U64>(frame, 232));
    store<U64>(arg2, 0, load<U64>(frame, 224));
    store<U8>(arg2, 48, 1u);
done58:;
    arg2 = load<U32>(frame, 112);
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value13 = -value8;
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value7 * value13) - (value14 * value10))));
    value16 = load<F32>(arg2, 20);
    value17 = value16 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value17 + ((value12 * 0.0f) + value9)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value14 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value7 + (value14 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value12 * value13) - (value9 * value10))));
    store<F32>(arg2, 4, (value17 + (value12 + (value9 * 0.0f))));
    value4 = load<U32>(arg1, 524);
    value7 = load<F32>(arg1, 648);
done57:;
    value10 = value8 + value7;
    switch ((value4 - 1u)) {
        case 0: goto done61;
        case 1: goto done60;
        default: goto done62;
    }
done62:;
    value8 = load<F32>(arg1, 692);
    real0 = 0.0f;
    goto done59;
done61:;
    value8 = load<F32>(arg1, 692);
    real0 = (value15 * 0.5f) - (value8 * 0.5f);
    goto done59;
done60:;
    value8 = load<F32>(arg1, 692);
    real0 = value15 - value8;
done59:;
    value14 = real0;
    store<U32>(frame, 216, load<U32>(frame, 128));
    store<U64>(frame, 208, load<U64>(frame, 120));
    store<U64>(frame, 200, load<U64>(frame, 112));
    store<U64>(frame, 192, load<U64>(frame, 104));
    store<U64>(frame, 184, load<U64>(frame, 96));
    store<U64>(frame, 176, load<U64>(frame, 88));
    store<U64>(frame, 184, load<U64>(arg1, 680));
    store<U64>(frame, 176, load<U64>(arg1, 672));
    value7 = load<F32>(arg1, 676);
    value12 = load<F32>(arg1, 672);
    value15 = load<F32>(arg1, 688);
    value11 = load<F32>(frame, 132);
    value9 = load<F32>(frame, 136);
    value4 = load<U32>(frame, 148);
    store<U32>(frame, 264, load<U32>(frame, 216));
    store<U64>(frame, 256, load<U64>(frame, 208));
    store<U64>(frame, 248, load<U64>(frame, 200));
    store<U64>(frame, 240, load<U64>(frame, 192));
    store<U64>(frame, 232, load<U64>(frame, 184));
    store<U32>(frame, 284, value4);
    value9 = value14 + value9;
    store<F32>(frame, 272, value9);
    value11 = value10 + value11;
    store<F32>(frame, 268, value11);
    store<U64>(frame, 224, load<U64>(frame, 176));
    value7 = U32(value7 > value8) ? value8 : value7;
    store<F32>(frame, 280, value7);
    value8 = U32(value12 > value15) ? value15 : value12;
    store<F32>(frame, 276, value8);
    value12 = load<F32>(frame, 252);
    real0 = value12;
    if (real0 > (value11 + value8)) goto done63;
    if ((value12 + load<F32>(frame, 260)) < value11) goto done63;
    value8 = load<F32>(frame, 256);
    real0 = value8;
    if (real0 > (value9 + value7)) goto done63;
    if ((value8 + load<F32>(frame, 264)) < value9) goto done63;
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value7 * value10) + (value14 * value8))));
    value11 = load<F32>(arg2, 20);
    value13 = value11 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value13 + ((value12 * 0.0f) + value15)));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + (value8 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value7 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value11 + ((value12 * value10) + (value14 * value15))));
    store<F32>(arg2, 4, (value13 + (value12 + (value15 * 0.0f))));
    buffers845((frame + 176u), (arg1 + 356u));
    word0 = load<U32>(frame, 176);
    word1 = load<U32>(5189020u, 0);
    if (word0 == (word1 + load<U32>(5189032u, 0))) goto done64;
    word0 = load<U32>(frame, 180);
    arg2 = load<U32>(word0, 40);
    word0 = !textview{arg2, 44}.size();
    if (word0) goto done64;
    recordwriters1263((frame + 176u), (arg1 + 400u), (frame + 224u));
    arg2 = load<U32>(frame, 248);
    store<U64>(frame, 304, load<U64>(arg2, 16));
    store<U64>(frame, 296, load<U64>(arg2, 8));
    store<U64>(frame, 288, load<U64>(arg2, 0));
    value15 = load<F32>(arg1, 420);
    value4 = load<U32>(arg1, 412);
    switch ((value4 - 1u)) {
        case 0: goto done67;
        case 1: goto done66;
        default: goto done68;
    }
done68:;
    value7 = load<F32>(arg1, 460);
    real0 = 0.0f;
    goto done65;
done67:;
    value7 = load<F32>(arg1, 460);
    real0 = (value15 * 0.5f) - (value7 * 0.5f);
    goto done65;
done66:;
    value7 = load<F32>(arg1, 460);
    real0 = value15 - value7;
done65:;
    value8 = real0;
    value9 = load<F32>(frame, 272);
    value11 = load<F32>(frame, 256);
    value13 = value11 + load<F32>(frame, 264);
    value16 = load<F32>(frame, 252);
    value17 = value16 + load<F32>(frame, 260);
    value23 = load<F32>(frame, 268);
    value19 = value23 + 0.0f;
    real1 = value19;
    value12 = load<F32>(arg1, 456);
    real2 = value12;
    value18 = load<F32>(arg1, 440);
    real3 = value18;
    if (value16 > (real1 + (U32(value12 < value18) ? real2 : real3))) goto done69;
    if (value17 < value19) goto done69;
    value19 = value8 + value9;
    real1 = value19;
    value18 = load<F32>(arg1, 444);
    real3 = value18;
    if (value11 > (real1 + (U32(value7 < value18) ? value7 : real3))) goto done69;
    if (value13 < value19) goto done69;
    value20 = load<F32>(arg2, 20);
    value26 = value20 * 0.0f;
    value24 = load<F32>(arg2, 4);
    value21 = value24 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value12 = value26 + (value21 + value7);
    store<F32>(arg2, 12, value12);
    value22 = load<F32>(arg2, 16);
    value25 = value22 * 0.0f;
    value27 = load<F32>(arg2, 0);
    value29 = value27 * 0.0f;
    value19 = load<F32>(arg2, 8);
    value18 = value25 + (value29 + value19);
    store<F32>(arg2, 8, value18);
    value20 = value20 + (value21 + (value8 * value7));
    store<F32>(arg2, 20, value20);
    value21 = value22 + (value29 + (value8 * value19));
    store<F32>(arg2, 16, value21);
    value7 = value26 + (value24 + (value7 * 0.0f));
    store<F32>(arg2, 4, value7);
    value19 = value25 + (value27 + (value19 * 0.0f));
    store<F32>(arg2, 0, value19);
    value4 = load<U32>(arg1, 400);
    store<U64>(frame, 192, load<U64>(arg2, 16));
    store<U64>(frame, 184, load<U64>(arg2, 8));
    store<U64>(frame, 176, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value26 = value7 * 0.0f;
    value24 = value12 * 0.0f;
    store<F32>(arg2, 20, (value20 + (value26 + value24)));
    value22 = value19 * 0.0f;
    value25 = value18 * 0.0f;
    store<F32>(arg2, 16, (value21 + (value22 + value25)));
    value20 = value20 * 0.0f;
    store<F32>(arg2, 12, (value20 + (value26 + value12)));
    value12 = value21 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value22 + value18)));
    store<F32>(arg2, 4, (value20 + (value7 + value24)));
    store<F32>(arg2, 0, (value12 + (value19 + value25)));
    paths401(value4, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 192));
    store<U64>(arg2, 8, load<U64>(frame, 184));
    store<U64>(arg2, 0, load<U64>(frame, 176));
    store<U8>(arg2, 48, 1u);
    value20 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value20 + ((value7 * -0.0f) - (value12 * value8))));
    value21 = load<F32>(arg2, 16);
    value19 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value21 + ((value19 * -0.0f) - (value18 * value8))));
    value8 = value20 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value12 + (value7 * 0.0f))));
    value20 = value21 * 0.0f;
    store<F32>(arg2, 8, (value20 + (value18 + (value19 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value7 + (value12 * 0.0f))));
    store<F32>(arg2, 0, (value20 + (value19 + (value18 * 0.0f))));
    value4 = load<U32>(arg1, 412);
    value12 = load<F32>(arg1, 456);
done69:;
    value12 = value12 + 0.0f;
    switch ((value4 - 1u)) {
        case 0: goto done72;
        case 1: goto done71;
        default: goto done73;
    }
done73:;
    value7 = load<F32>(arg1, 500);
    real0 = 0.0f;
    goto done70;
done72:;
    value7 = load<F32>(arg1, 500);
    real0 = (value15 * 0.5f) - (value7 * 0.5f);
    goto done70;
done71:;
    value7 = load<F32>(arg1, 500);
    real0 = value15 - value7;
done70:;
    value8 = real0;
    value15 = value12 + value23;
    real1 = value15;
    value19 = load<F32>(arg1, 496);
    real2 = value19;
    value18 = load<F32>(arg1, 480);
    real3 = value18;
    if (value16 > (real1 + (U32(value18 > value19) ? real2 : real3))) goto done74;
    if (value15 > value17) goto done74;
    value15 = value8 + value9;
    real1 = value15;
    value9 = load<F32>(arg1, 484);
    real3 = value9;
    if (value11 > (real1 + (U32(value7 < value9) ? value7 : real3))) goto done74;
    if (value13 < value15) goto done74;
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    value11 = value9 + ((value7 * value12) + (value8 * value15));
    value9 = value9 * 0.0f;
    value13 = value9 + (value7 + (value15 * 0.0f));
    value16 = value13 * 0.0f;
    value15 = value9 + ((value7 * 0.0f) + value15);
    value7 = value15 * 0.0f;
    value9 = value11 + (value16 + value7);
    value11 = value11 * 0.0f;
    value7 = value11 + ((value13 * 15.0f) + value7);
    value15 = value11 + (value16 + (value15 * 15.0f));
    store<F32>(arg2, 16, (value9 + ((value7 * 0.5f) + (value15 * 0.5f))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value7 * 0.0f) + value15)));
    store<F32>(arg2, 0, (value9 + (value7 + (value15 * 0.0f))));
    value9 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    value11 = value9 + ((value7 * value12) + (value8 * value15));
    value9 = value9 * 0.0f;
    value13 = value9 + (value7 + (value15 * 0.0f));
    value16 = value13 * 0.0f;
    value15 = value9 + ((value7 * 0.0f) + value15);
    value7 = value15 * 0.0f;
    value9 = value11 + (value16 + value7);
    value11 = value11 * 0.0f;
    value7 = value11 + ((value13 * 15.0f) + value7);
    value15 = value11 + (value16 + (value15 * 15.0f));
    store<F32>(arg2, 20, (value9 + ((value7 * 0.5f) + (value15 * 0.5f))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 12, (value9 + ((value7 * 0.0f) + value15)));
    store<F32>(arg2, 4, (value9 + (value7 + (value15 * 0.0f))));
    store<U8>(frame, 178, 255u);
    store<U16>(frame, 176, 65535u);
    store<U8>(frame, 314, 0u);
    store<U16>(frame, 312, 0u);
    recordwriters2484(arg2, (frame + 176u), (frame + 312u));
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value9 = -value12;
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value11 + ((value7 * value9) - (value12 * value8))));
    value13 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    real2 = value15 * value9;
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value13 + (real2 - (value9 * value8))));
    value8 = value11 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value12 + (value7 * 0.0f))));
    value11 = value13 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value9 + (value15 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value7 + (value12 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value15 + (value9 * 0.0f))));
done74:;
    store<U64>(arg2, 0, load<U64>(frame, 288));
    store<U64>(arg2, 16, load<U64>(frame, 304));
    store<U64>(arg2, 8, load<U64>(frame, 296));
    store<U8>(arg2, 48, 1u);
done64:;
    arg1 = load<U32>(frame, 112);
    store<U8>(arg1, 48, 1u);
    value15 = load<F32>(arg1, 16);
    value7 = load<F32>(arg1, 0);
    value9 = -value10;
    value8 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value15 + ((value7 * value9) - (value8 * value14))));
    value11 = load<F32>(arg1, 20);
    value13 = value11 * 0.0f;
    value10 = load<F32>(arg1, 4);
    value12 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value13 + ((value10 * 0.0f) + value12)));
    value15 = value15 * 0.0f;
    store<F32>(arg1, 8, (value15 + (value8 + (value7 * 0.0f))));
    store<F32>(arg1, 0, (value15 + (value7 + (value8 * 0.0f))));
    store<F32>(arg1, 20, (value11 + ((value10 * value9) - (value12 * value14))));
    store<F32>(arg1, 4, (value13 + (value10 + (value12 * 0.0f))));
done63:;
    store<U64>(value3, 0, load<U64>(frame, 152));
    store<U64>(value3, 16, load<U64>(frame, 168));
    store<U64>(value3, 8, load<U64>(frame, 160));
    store<U8>(value3, 48, 1u);
    value8 = load<F32>(value3, 16);
    value7 = load<F32>(value3, 8);
    value14 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value8 + ((value7 * -0.0f) - (value14 * value28))));
    value10 = load<F32>(value3, 20) * 0.0f;
    value12 = load<F32>(value3, 4);
    value15 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value10 + ((value12 * 0.0f) + value15)));
    value8 = value8 * 0.0f;
    store<F32>(value3, 8, (value8 + (value7 + (value14 * 0.0f))));
    store<F32>(value3, 4, (value10 + (value12 + (value15 * 0.0f))));
    store<F32>(value3, 0, (value8 + (value14 + (value7 * 0.0f))));
done8:;
    store<U64>(value3, 0, load<U64>(frame, 64));
    store<U64>(value3, 16, load<U64>(frame, 80));
    store<U64>(value3, 8, load<U64>(frame, 72));
    store<U8>(value3, 48, 1u);
    store<U64>(value5, 16, load<U64>(frame, 56));
    store<U64>(value5, 8, load<U64>(frame, 48));
    store<U64>(value5, 0, load<U64>(frame, 40));
    store<U8>(value5, 48, 1u);
    clientmem::popframe(frame, 320);
}

// 原函式 7015
void recordwriters7015(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum4;
    F32 value11 = 0, value12 = 0, value13 = 0, real1;
    F32 maximum3;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (load<U8>(arg2, 788)) {
        value5 = load<F32>(arg2, 744);
        value4 = load<F32>(arg2, 740);
        value6 = load<F32>(arg2, 736);
        value7 = load<F32>(arg2, 732);
        value9 = load<F32>(arg2, 728);
        value8 = load<F32>(arg2, 724);
        goto done2;
    }
    value5 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    real1 = load<F32>(arg3, 12);
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(value3, 36, maximum);
    maximum2 = __builtin_wasm_max_f32((value6 + -50.0f), 0.0f);
    store<F32>(value3, 32, maximum2);
    maximum3 = __builtin_wasm_max_f32(value4, 0.0f);
    store<F32>(value3, 28, maximum3);
    maximum4 = __builtin_wasm_max_f32((value5 + -50.0f), 0.0f);
    store<F32>(value3, 24, maximum4);
    recordwriters1587((value3 + 40u), (arg2 + 8u), (value3 + 24u));
    store<U64>(value3, 16, load<U64>(value3, 56));
    store<U64>(value3, 8, load<U64>(value3, 48));
    store<U64>(value3, 0, load<U64>(value3, 40));
    value7 = load<F32>(value3, 48);
    value4 = load<F32>(value3, 56);
    value8 = load<F32>(value3, 40);
    value11 = load<F32>(value3, 44);
    value12 = load<F32>(value3, 52);
    value13 = load<F32>(value3, 60);
    store<F32>(arg2, 760, maximum);
    store<F32>(arg2, 756, maximum2);
    store<F32>(arg2, 752, maximum3);
    store<F32>(arg2, 748, maximum4);
    value5 = value13 + 0.0f;
    store<F32>(arg2, 744, value5);
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(arg2, 740, value4);
    value6 = value12 + 0.0f;
    store<F32>(arg2, 736, value6);
    value7 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 732, value7);
    value9 = value11 + 0.0f;
    store<F32>(arg2, 728, value9);
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 724, value8);
    store<U64>(arg2, 764, load<U64>(value3, 0));
    store<U64>(arg2, 772, load<U64>(value3, 8));
    store<U64>(arg2, 780, load<U64>(value3, 16));
    if (load<U8>(arg2, 788)) goto done2;
    store<U8>(arg2, 788, 1u);
done2:;
    store<F32>(arg1, 20, (value5 + 0.0f));
    store<F32>(arg1, 16, (value4 + 50.0f));
    store<F32>(arg1, 12, (value6 + 0.0f));
    store<F32>(arg1, 8, (value7 + 50.0f));
    store<F32>(arg1, 4, (value9 + 0.0f));
    store<F32>(arg1, 0, (value8 + 50.0f));
    clientmem::popframe(value3, 64);
}

// 原函式 7019
void recordwriters7019(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556296u);
    store<U64>(arg2, 4, load<U64>(arg1, 4));
    store<U64>(arg2, 12, load<U64>(arg1, 12));
    store<U64>(arg2, 20, load<U64>(arg1, 20));
    store<U64>(arg2, 28, load<U64>(arg1, 28));
    store<U64>(arg2, 36, load<U64>(arg1, 36));
}

// 原函式 7032
void recordwriters7032(U32 input) {
    if (load<U8>(input, 348)) {
        store<U8>(input, 348, 0u);
    }
}

// 原函式 7037
void recordwriters7037(U32 arg1, U32 arg2) {
    store<U8>(arg1, 2, 90u);
    store<U16>(arg1, 0, 40411u);
}

// 原函式 7045
U32 recordwriters7045(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    value2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    value3 = value2 >> 8;
    if (clientstate::discoveryactive::get()) {
        word0 = load<U32>((((((value2 & 255u) * 10u) + value3) << 2) + 5650824u), 0u);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg2 = word0 - equippedcount(value2, value3);
    if (!load<U8>(arg1, 128)) goto done5;
    if (!load<U8>(arg1, 124)) goto done5;
    word0 = load<U32>(arg1, 120);
    value4 = load<U8>(arg1, 73);
    value5 = load<U8>(arg1, 72);
    value2 = value2 & 255u;
    arg2 = U32(U32(U32(value5 == value2) ? U32(U32(value4 == value3) ? word0 : 0u) : 0u) + arg2);
    if (value2 != value5) goto done5;
    if (((value4 + 1u) & 255u) != value3) goto done5;
    arg2 = arg2 - load<U32>(arg1, 116);
done5:;
    return U32(U32(S32(arg2) > 0) ? arg2 : 0u);
}

// 原函式 7048
void recordwriters7048(U32 input) {
    if (load<U8>(input, 128)) {
        store<U8>(input, 128, 0u);
    }
    if (load<U8>(input, 44)) {
        store<U8>(input, 44, 0u);
    }
}

// 原函式 7050
U32 recordwriters7050(U32 input) {
    store<U32>(input, 0, 4429636u);
    return input;
}

// 原函式 7052
void recordwriters7052(U32 arg1, U32 arg2) {
    store<U32>(arg2, 4, load<U32>(arg1, 4));
    store<U32>(arg2, 0, 4559424u);
}

// 原函式 7056
void recordwriters7056(U32 input) {
    if (load<U8>((input + 1864u), 0u)) {
        store<U8>(input, 1864, 0u);
    }
    if (load<U8>(input, 440)) {
        store<U8>(input, 440, 0u);
    }
    if (load<U8>((input + 1744u), 0u)) {
        store<U8>(input, 1744, 0u);
    }
    if (load<U8>((input + 1628u), 0u)) {
        store<U8>(input, 1628, 0u);
    }
    if (load<U8>(input, 660)) {
        store<U8>(input, 660, 0u);
    }
    if (load<U8>((input + 1516u), 0u)) {
        store<U8>(input, 1516, 0u);
    }
    if (load<U8>((input + 2020u), 0u)) {
        store<U8>(input, 2020, 0u);
    }
}

// 原函式 7058
void recordwriters7058(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1;
    frame = clientmem::pushframe(48);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    real1 = load<F32>(arg3, 12) + -10.0f;
    real1 = __builtin_wasm_max_f32(real1, 0.0f) + -10.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value6 + -10.0f), 0.0f)) + -10.0f;
    store<F32>(frame, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value5 + -10.0f), 0.0f)) + -10.0f;
    store<F32>(frame, 12, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value4 + -10.0f), 0.0f)) + -10.0f;
    store<F32>(frame, 8, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1270((frame + 24u), (arg2 + 40u), (frame + 8u));
    value4 = load<F32>(frame, 24);
    value5 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value8 = load<F32>(frame, 40);
    store<F32>(arg1, 20, ((load<F32>(frame, 44) + 10.0f) + 10.0f));
    store<F32>(arg1, 16, ((value8 + 10.0f) + 10.0f));
    store<F32>(arg1, 12, ((value7 + 10.0f) + 10.0f));
    store<F32>(arg1, 8, ((value6 + 10.0f) + 10.0f));
    store<F32>(arg1, 4, ((value5 + 10.0f) + 10.0f));
    store<F32>(arg1, 0, ((value4 + 10.0f) + 10.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 7063
void recordwriters7063(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556784u);
}

// 原函式 7119
void recordwriters7119(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    store<U64>(frame, 24, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value3 = load<F32>(input, 16);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 0);
    value5 = load<F32>(input, 8);
    value6 = value5 * 0.0f;
    store<F32>(input, 0, (value2 + ((value4 * 35.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 8, (real1 + (value2 + (value5 * 35.0f))));
    store<F32>(input, 16, (value3 + (value2 + value6)));
    value3 = load<F32>(input, 20);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 4);
    value5 = load<F32>(input, 12);
    value6 = value5 * 0.0f;
    store<F32>(input, 4, (value2 + ((value4 * 35.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 12, (real1 + (value2 + (value5 * 35.0f))));
    store<F32>(input, 20, (value3 + (value2 + value6)));
    store<U8>(frame, 18, 255u);
    store<U16>(frame, 16, 65535u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    recordwriters2484(input, (frame + 16u), (frame + 8u));
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7121
void recordwriters7121(U32 input) {
    U32 frame = 0;
    U64 value2 = 0;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    value2 = load<U64>(input, 0);
    store<U8>(frame, 14, 255u);
    store<U64>(frame, 24, value2);
    store<U16>(frame, 16, 65535u);
    store<U8>(frame, 18, 255u);
    store<U16>(frame, 12, 65535u);
    setfillcolor(input, (frame + 12u));
    beginpath(load<U32>(input, 228));
    applytransform(input);
    ellipsepath(load<U32>(input, 228), 0.0f, 0.0f, 12.75f, 17.25f, 0.0f);
    fillpath(load<U32>(input, 228));
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7126
void recordwriters7126(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(input, 16));
    store<U64>(frame, 16, load<U64>(input, 8));
    store<U64>(frame, 8, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value3 = load<F32>(input, 16);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 0);
    value5 = load<F32>(input, 8);
    value6 = value5 * 0.0f;
    store<F32>(input, 0, (value2 + ((value4 * 40.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 8, (real1 + (value2 + (value5 * 40.0f))));
    store<F32>(input, 16, (value3 + (value2 + value6)));
    value3 = load<F32>(input, 20);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 4);
    value5 = load<F32>(input, 12);
    value6 = value5 * 0.0f;
    store<F32>(input, 4, (value2 + ((value4 * 40.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 12, (real1 + (value2 + (value5 * 40.0f))));
    store<F32>(input, 20, (value3 + (value2 + value6)));
    recordwriters2448(input);
    store<U64>(input, 16, load<U64>(frame, 24));
    store<U64>(input, 8, load<U64>(frame, 16));
    store<U64>(input, 0, load<U64>(frame, 8));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 7132
void recordwriters7132(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(input, 16));
    store<U64>(frame, 16, load<U64>(input, 8));
    store<U64>(frame, 8, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value3 = load<F32>(input, 16);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 0);
    value5 = load<F32>(input, 8);
    value6 = value5 * 0.0f;
    store<F32>(input, 0, (value2 + ((value4 * 40.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 8, (real1 + (value2 + (value5 * 40.0f))));
    store<F32>(input, 16, (value3 + (value2 + value6)));
    value3 = load<F32>(input, 20);
    value2 = value3 * 0.0f;
    value4 = load<F32>(input, 4);
    value5 = load<F32>(input, 12);
    value6 = value5 * 0.0f;
    store<F32>(input, 4, (value2 + ((value4 * 40.0f) + value6)));
    real1 = value2;
    value2 = value4 * 0.0f;
    store<F32>(input, 12, (real1 + (value2 + (value5 * 40.0f))));
    store<F32>(input, 20, (value3 + (value2 + value6)));
    recordwriters2449(input);
    store<U64>(input, 16, load<U64>(frame, 24));
    store<U64>(input, 8, load<U64>(frame, 16));
    store<U64>(input, 0, load<U64>(frame, 8));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 7158
void recordwriters7158(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0;
    U32 value4 = 0;
    arg1 = load<U32>(arg1, 0);
    value2 = paths389(arg2);
    value4 = load<U32>(arg1, 8);
    store<F32>(value4, 0, (value2 + load<F32>(value4, 0)));
    arg1 = load<U32>(arg1, 12);
    value2 = F32((F64(load<F32>(arg2, 44)) * 1.4));
    value3 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value2 > value3) ? value2 : value3));
}

// 原函式 7159
void recordwriters7159(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0, real1;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value3 = load<U32>(arg1, 0);
    browserhooks2487((frame + 8u), arg2);
    word0 = load<U32>(arg1, 0);
    real1 = load<F32>(frame, 12);
    value4 = ((real1 + load<F32>(frame, 8)) * -0.5f) + 0.0f;
    value5 = load<F32>(value3, 0);
    store<F32>(word0, 0, (U32(value4 > value5) ? value4 : value5));
    clientmem::popframe(frame, 16);
}

// 原函式 7161
void recordwriters7161(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word3, word4;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, real0, real1, real2, real3;
    frame = clientmem::pushframe(32);
    value3 = load<U32>(arg1, 0);
    word0 = load<U32>(value3, 20);
    value4 = load<F32>(word0, 0);
    arg1 = load<U32>(value3, 24);
    if (load<U32>(arg1, 0) < 2u) goto done2;
    switch ((U32(load<U8>(arg1, 28)) - 1u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done4;
        default: goto done2;
    }
done5:;
    real1 = load<F32>(arg1, 16);
    value4 = value4 + ((real1 + (F32((F64(load<F32>(arg2, 44)) * -1.4)))) * 0.5f);
    goto done2;
done4:;
    real1 = load<F32>(arg1, 16);
    value4 = value4 + (real1 + (F32((F64(load<F32>(arg2, 44)) * -1.4))));
    goto done2;
done3:;
    browserhooks2487((frame + 8u), arg2);
    word0 = load<U32>(value3, 24);
    real0 = load<F32>(word0, 16) * 0.5f;
    real3 = load<F32>(frame, 12);
    real2 = 0.0f - ((real3 + load<F32>(frame, 8)) * 0.5f);
    word3 = load<U32>(value3, 28);
    real1 = value4 - (real2 - load<F32>(word3, 0));
    value4 = real0 + (real1 + ((F32((F64(load<F32>(arg2, 44)) * -1.4))) * 0.5f));
done2:;
    word0 = load<U32>(value3, 36);
    value8 = load<F32>(word0, 0);
    value5 = load<F32>(arg2, 40);
    value9 = load<F32>(arg2, 44);
    word1 = load<U32>(value3, 32);
    arg1 = load<U32>(word1, 0);
    store<U64>(frame, 24, (load<U64>((arg1 + 16u), 0u)));
    store<U64>(frame, 16, load<U64>(arg1, 8));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value10 = load<F32>(arg1, 16);
    value11 = value10 * 0.0f;
    value7 = load<F32>(arg1, 0);
    value6 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value11 + (value7 + (value6 * 0.0f))));
    store<F32>(arg1, 8, (value11 + (value6 + (value7 * 0.0f))));
    value6 = value4 * value6;
    word0 = arg1;
    real1 = value10;
    real2 = value7;
    real3 = value8;
    value5 = value9 * value5;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word4 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done6;
    }
    word4 = 2147483648u;
done6:;
    value8 = real3 - F32(S32(word4));
    store<F32>(word0, 16, (real1 + ((real2 * value8) + value6)));
    value5 = load<F32>(arg1, 20);
    value9 = value5 * 0.0f;
    value7 = load<F32>(arg1, 4);
    value6 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value9 + (value7 + (value6 * 0.0f))));
    store<F32>(arg1, 12, (value9 + (value6 + (value7 * 0.0f))));
    store<F32>(arg1, 20, (value5 + ((value7 * value8) + (value4 * value6))));
    paths401(arg2, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U8>(arg1, 48, 1u);
    value4 = paths389(arg2);
    arg1 = load<U32>(value3, 36);
    store<F32>(arg1, 0, (value4 + load<F32>(arg1, 0)));
    clientmem::popframe(frame, 32);
}

// 原函式 7164
U32 recordwriters7164(U32 arg1, F32 arg2) {
    if (load<U8>(5716229u, 0)) {
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        store<U8>(6241332u, 0, 0u);
        strings706(385933u, 394306u);
    }
    return 0u;
}

// 原函式 7168
U32 recordwriters7168(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4558328u);
    word0 = owners370((input + 640u));
    word0 = owners370((input + 8u));
    return input;
}

// 原函式 7170
U32 recordwriters7170(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U32>(input, 1280);
    if (value1 == 1u) {
        clientstate::ensurediscovery();
        value1 = 1u;
        if (!clientstate::discoveryactive::get()) goto done2;
        word0 = load<U32>(input, 1276) + 5662400u;
        if (U32(load<U8>(word0, 0)) < 100u) goto done2;
        word0 = load<U32>(input, 1280);
        goto done4;
    }
    word0 = value1;
done4:;
    if (word0) goto done3;
    if (!load<U8>(clientmem::worldactive, 0)) goto done7;
    if (!load<U32>(5440920u, 0)) goto done7;
    word0 = load<U32>(5440928u, 0);
    input = load<U32>(word0, 0);
    if (!input) goto done7;
    input = load<U32>(input, 12);
    if (!input) goto done7;
    word0 = load<U32>(input, 64);
    if (load<U8>(word0, 12)) goto done3;
    value1 = 1u;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done3;
    goto done2;
done7:;
    value1 = 1u;
    if (!load<U8>(5455692u, 0)) goto done2;
done3:;
    value1 = 0u;
done2:;
    return value1;
}

// 原函式 7171
U32 recordwriters7171(U32 input) {
    U32 word0;
    if (load<U32>(input, 1280)) {
        word0 = 0u;
        goto done2;
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) {
        return 1u;
    }
    word0 = load<U32>(input, 1276) + 5662400u;
    word0 = U32(load<U8>(word0, 0)) < 100u;
done2:;
    return word0;
}

// 原函式 7179
void recordwriters7179(U32 input) {
    U32 value1 = 0;
    input = load<U32>(5634168u, 0);
    if (input) {
        do {
            store<U64>(input, 0, 0ull);
            value1 = load<U32>(input, 8);
            store<U32>(input, 8, 0u);
            input = value1;
        } while (input);
    }
    store<U64>(5634164u, 0, 0ull);
    store<U32>(5634172u, 0, 0u);
}

// 原函式 7190
U32 recordwriters7190(U32 input) {
    store<U32>(input, 0, 4522048u);
    owners805((input + 56u));
    return input;
}

// 原函式 7207
void recordwriters7207(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, real2;
    U32 frame = 0, value11 = 0, word0, word1;
    frame = clientmem::pushframe(448);
    if (!(load<U8>(arg3, 12))) goto branch2;
    value11 = load<U8>(arg3, 15);
    if (value11 >= 5u) {
        value6 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value5 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value6 + ((value4 * 0.0f) + (value5 * 0.0f))));
        value8 = load<F32>(arg2, 20);
        value9 = value8 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * (-1.2246469e-16f);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value9 + (real2 - value7)));
        value6 = value6 * 0.0f;
        store<F32>(arg2, 8, (value6 + ((value4 * (-1.2246469e-16f)) - value5)));
        store<F32>(arg2, 0, (value6 + ((value5 * 1.2246469e-16f) - value4)));
        store<F32>(arg2, 20, (value8 + ((value3 * 0.0f) + (value7 * 0.0f))));
        store<F32>(arg2, 4, (value9 + ((value7 * 1.2246469e-16f) - value3)));
        goto done3;
    }
    switch ((value11 - 3u)) {
        case 0: goto done6;
        case 1: goto done7;
        default: goto done5;
    }
done7:;
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value4 * -0.8660253882408142f) + (value5 * -0.5f))));
    store<F32>(arg2, 0, (value3 + ((value4 * -0.5f) + (value5 * 0.8660253882408142f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 12, (value3 + ((value4 * -0.8660253882408142f) + (value5 * -0.5f))));
    store<F32>(arg2, 4, (value3 + ((value4 * -0.5f) + (value5 * 0.8660253882408142f))));
    goto done3;
done6:;
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
    value6 = value3 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value5 * 6.123234e-17f) - value4)));
    value8 = load<F32>(arg2, 20);
    value9 = value8 * 0.0f;
    value3 = load<F32>(arg2, 4);
    real2 = value3 * 6.123234e-17f;
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value9 + (real2 + value7)));
    store<F32>(arg2, 0, (value6 + (value5 + (value4 * 6.123234e-17f))));
    store<F32>(arg2, 20, (value8 + ((value3 * 0.0f) + (value7 * 0.0f))));
    store<F32>(arg2, 12, (value9 + ((value7 * 6.123234e-17f) - value3)));
    goto done3;
done5:;
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value4 * -0.8414709568023682f) + (value5 * 0.5403022766113281f))));
    store<F32>(arg2, 0, (value3 + ((value4 * 0.5403022766113281f) + (value5 * 0.8414709568023682f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value4 * 0.0f) + (value5 * 0.0f))));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 12, (value3 + ((value4 * -0.8414709568023682f) + (value5 * 0.5403022766113281f))));
    store<F32>(arg2, 4, (value3 + ((value4 * 0.5403022766113281f) + (value5 * 0.8414709568023682f))));
done3:;
    store<U8>(arg2, 48, 1u);
branch2:;
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (!(U32(load<U8>(6379056u, 0)) & 1u)) {
        value11 = frame + 16u;
        indirect410(value11, 423430u);
        browserhooks403(6378628u, value11, 7.0f, 1u, 1u, 1.0f);
        owners443(value11);
        store<U8>(6379056u, 0, 1u);
    }
    store<U8>(frame, 6, 51u);
    store<U8>(frame, 10, 51u);
    store<U16>(frame, 8, 13107u);
    store<U16>(frame, 4, 13107u);
    setfillcolor(arg2, (frame + 4u));
    value11 = owners382(6378628u);
    if (load<U32>(value11, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value11, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6379016u, 0)));
    }
    recordwriters1299(arg1, arg2, arg3);
    clientmem::popframe(frame, 448);
}

// 原函式 7215
void recordwriters7215(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0;
    U32 frame = 0, value11 = 0, value12 = 0, word0, word1, word2;
    frame = clientmem::pushframe(928);
    store<U64>(frame, 920, load<U64>(arg2, 16));
    store<U64>(frame, 912, load<U64>(arg2, 8));
    store<U64>(frame, 904, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value4 = value5 * 0.0f;
    value7 = load<F32>(arg2, 8);
    value8 = value3 + (value4 + (value7 * 35.0f));
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value5 = value3 + (value5 + (value7 * 0.0f));
    value3 = value3 + (value4 + value7);
    store<F32>(arg2, 0, (value6 + ((value5 * 6.123234e-17f) - value3)));
    store<F32>(arg2, 8, (value6 + (value5 + (value3 * 6.123234e-17f))));
    store<F32>(arg2, 16, (value8 + ((value5 * 0.0f) + (value3 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value4 = value5 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value8 = value3 + (value4 + (value7 * 35.0f));
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value5 = value3 + (value5 + (value7 * 0.0f));
    value3 = value3 + (value4 + value7);
    store<F32>(arg2, 4, (value6 + ((value5 * 6.123234e-17f) - value3)));
    store<F32>(arg2, 12, (value6 + (value5 + (value3 * 6.123234e-17f))));
    store<F32>(arg2, 20, (value8 + ((value5 * 0.0f) + (value3 * 0.0f))));
    value11 = U32(load<U8>(arg3, 9));
    value12 = U32(load<U8>(arg3, 8));
    word0 = frame;
    word1 = 4294967295u;
    value6 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.06666667014360428f;
    value3 = (value6 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done2;
    }
    word2 = 0u;
done2:;
    arg3 = load<U8>(arg3, 40);
    arg1 = arg3 ? word1 : word2;
    store<U8>(word0, 6, arg1);
    word0 = frame;
    word1 = 4294967295u;
    value3 = (value6 + (F32((F64(value11) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word2 = 0u;
done4:;
    store<U8>(word0, 897, (arg3 ? word1 : word2));
    word0 = frame;
    word1 = 4294967295u;
    value3 = (value6 + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word2 = 0u;
done6:;
    store<U8>(word0, 896, (arg3 ? word1 : word2));
    store<U8>(frame, 898, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 896)));
    setfillcolor(arg2, (frame + 4u));
    store<U64>(frame, 888, load<U64>(arg2, 16));
    store<U64>(frame, 880, load<U64>(arg2, 8));
    store<U64>(frame, 872, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value7 = value9 * 0.0f;
    value5 = load<F32>(arg2, 8);
    value4 = value5 * 0.0f;
    value8 = value3 + (value7 + value4);
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value4 = value3 + (value9 + value4);
    value3 = value3 + (value7 - value5);
    store<F32>(arg2, 0, (value6 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 8, (value6 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 16, (value8 + ((value4 * 25.0f) + (value3 * 5.0f))));
    value3 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value7 = value9 * 0.0f;
    value5 = load<F32>(arg2, 12);
    value4 = value5 * 0.0f;
    value8 = value3 + (value7 + value4);
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value4 = value3 + (value9 + value4);
    value3 = value3 + (value7 - value5);
    store<F32>(arg2, 4, (value6 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 12, (value6 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 20, (value8 + ((value4 * 25.0f) + (value3 * 5.0f))));
    if (!(U32(load<U8>(6379520u, 0)) & 1u)) {
        indirect410(6379092u, 413862u);
        store<U8>(6379520u, 0, 1u);
    }
    if (!(U32(load<U8>(6379952u, 0)) & 1u)) {
        arg3 = frame + 8u;
        browserhooks403(arg3, 6379092u, 3.0f, 1u, 1u, 1.0f);
        arg1 = frame + 440u;
        owners563(arg1, 6379092u, arg3);
        owners629(6379524u, arg1);
        owners443(arg1);
        owners443(arg3);
        store<U8>(6379952u, 0, 1u);
    }
    arg1 = owners382(6379524u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6379912u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 872));
    store<U64>(arg2, 16, load<U64>(frame, 888));
    store<U64>(arg2, 8, load<U64>(frame, 880));
    store<U64>(frame, 888, load<U64>(arg2, 16));
    store<U64>(frame, 880, load<U64>(arg2, 8));
    store<U64>(frame, 872, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value7 = value9 * 0.0f;
    value5 = load<F32>(arg2, 8);
    value4 = value5 * 0.0f;
    value8 = value3 + (value7 + value4);
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value4 = value3 + (value9 + value4);
    value3 = value3 + (value7 + value5);
    store<F32>(arg2, 0, (value6 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 8, (value6 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 16, (value8 + ((value4 * 25.0f) + (value3 * 5.0f))));
    value3 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value7 = value9 * 0.0f;
    value5 = load<F32>(arg2, 12);
    value4 = value5 * 0.0f;
    value8 = value3 + (value7 + value4);
    value6 = value8 * 0.0f;
    value3 = value3 * 0.0f;
    value4 = value3 + (value9 + value4);
    value3 = value3 + (value7 + value5);
    store<F32>(arg2, 4, (value6 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 12, (value6 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 20, (value8 + ((value4 * 25.0f) + (value3 * 5.0f))));
    if (!(U32(load<U8>(6379520u, 0)) & 1u)) {
        indirect410(6379092u, 413862u);
        store<U8>(6379520u, 0, 1u);
    }
    if (!(U32(load<U8>(6379952u, 0)) & 1u)) {
        arg3 = frame + 8u;
        browserhooks403(arg3, 6379092u, 3.0f, 1u, 1u, 1.0f);
        arg1 = frame + 440u;
        owners563(arg1, 6379092u, arg3);
        owners629(6379524u, arg1);
        owners443(arg1);
        owners443(arg3);
        store<U8>(6379952u, 0, 1u);
    }
    arg1 = owners382(6379524u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6379912u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 904));
    store<U64>(arg2, 16, load<U64>(frame, 920));
    store<U64>(arg2, 8, load<U64>(frame, 912));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 928);
}

// 原函式 7224
void recordwriters7224(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 6, 74u);
    store<U8>(frame, 10, 74u);
    store<U16>(frame, 8, 46393u);
    store<U16>(frame, 4, 46393u);
    mathusers1104((arg1 + 56u), arg2, arg3, (frame + 4u), 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 7229
U32 recordwriters7229(U32 input) {
    store<U32>(input, 0, 4526236u);
    owners805((input + 56u));
    return input;
}

// 原函式 7241
void recordwriters7241(U32 input) {
    U32 value1 = 0;
    input = load<U32>(5989548u, 0);
    if (input) {
        do {
            store<U64>(input, 0, 0ull);
            value1 = load<U32>(input, 8);
            store<U32>(input, 8, 0u);
            input = value1;
        } while (input);
    }
    store<U64>(5989544u, 0, 0ull);
    store<U32>(5989552u, 0, 0u);
}

// 原函式 7256
void recordwriters7256(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    recordwriters1299(arg1, arg2, arg3);
    arg1 = U32(load<U8>(arg3, 9));
    value4 = U32(load<U8>(arg3, 10));
    value5 = U32(load<U8>(arg3, 11));
    value6 = U32(load<U8>(arg3, 8));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 5.0f, -5.0f, 4.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = frame;
    value7 = 1.0f - (F32((F64(value5) / 255.0)));
    value8 = (value7 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done2;
    }
    word1 = 0u;
done2:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value8 = (value7 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value7 = (value7 + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7270
U32 recordwriters7270(U32 input) {
    U32 value1 = 0;
    store<U32>(input, 0, 4522632u);
    value1 = load<U32>(input, 88);
    store<U32>(value1, 8, load<U32>(input, 92));
    store<U32>(load<U32>(input, 92), 4u, value1);
    return input;
}

// 原函式 7283
void recordwriters7283(U32 input) {
    U32 word0;
    store<U32>(5981240u, 0, 4428312u);
    word0 = owners370(5982680u);
    word0 = owners370(5982024u);
    word0 = owners370(5981240u);
}

// 原函式 7304
void recordwriters7304(U32 input) {
    U32 value1 = 0, word0;
    value1 = load<U8>(5818032u, 0);
    if (value1) {
        input = 5818040u;
        value1 = (value1 * 1632u) + 5818040u;
        do {
            input = indirect1255(input) + 1632u;
            word0 = input;
        } while (word0 != value1);
    }
    store<U8>(5818032u, 0, 0u);
}

// 原函式 7322
void recordwriters7322(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg1, 0, 1122369536u);
    store<U8>(arg1, 4, 0u);
    arg2 = load<U32>(arg3, 4);
    if (!arg2) goto done2;
    if (!(U32(load<U8>(arg2, 20)) & 1u)) goto done2;
    store<U32>(arg1, 0, 1127481344u);
done2:;
}

// 原函式 7323
void recordwriters7323(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 1u);
    store<U32>(arg1, 0, 1112014848u);
}

// 原函式 7325
void recordwriters7325(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    F32 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = ((value4 * 0.7215686440467834f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done3;
    }
    word0 = 0u;
done3:;
    value7 = word0;
    value3 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done2;
    }
    word0 = 0u;
done2:;
    value8 = word0;
    value6 = U32(load<U8>(arg3, 9));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(arg1, 14, value8);
    word0 = arg1;
    value5 = (value4 + (F32((F64(arg3) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg3 = word1;
    value3 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 24, word1);
    word0 = arg1;
    value4 = ((value4 * 0.9411764740943909f) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done11;
    }
    word1 = 0u;
done11:;
    value6 = word1;
    value3 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 25, word1);
    store<U8>(arg1, 26, value8);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 14.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U8>(arg1, 10, value7);
    store<U8>(arg1, 17, value6);
    store<U8>(arg1, 16, arg3);
    store<U8>(arg1, 18, value7);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 11.199999809265137f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

// 原函式 7334
void recordwriters7334(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0, word1;
    arg1 = clientmem::pushframe(96);
    store<U64>(arg1, 88, load<U64>(arg2, 16));
    store<U64>(arg1, 80, load<U64>(arg2, 8));
    store<U64>(arg1, 72, load<U64>(arg2, 0));
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = ((value4 * 0.007843137718737125f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done3;
    }
    word0 = 0u;
done3:;
    value10 = word0;
    value3 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done2;
    }
    word0 = 0u;
done2:;
    value11 = word0;
    value5 = ((value4 * 0.250980406999588f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done7;
    }
    word0 = 0u;
done7:;
    value12 = word0;
    value3 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value13 = word0;
    value4 = ((value4 * 0.38823530077934265f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done11;
    }
    word0 = 0u;
done11:;
    arg3 = word0;
    value3 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done10;
    }
    word0 = 0u;
done10:;
    value14 = word0;
    if (!(U32(load<U8>(6402832u, 0)) & 1u)) {
        indirect410(6402404u, 422727u);
        store<U8>(6402832u, 0, 1u);
    }
    if (!(U32(load<U8>(6403264u, 0)) & 1u)) {
        indirect410(6402836u, 340491u);
        store<U8>(6403264u, 0, 1u);
    }
    if (!(U32(load<U8>(6403696u, 0)) & 1u)) {
        indirect410(6403268u, 333051u);
        store<U8>(6403696u, 0, 1u);
    }
    if (!(U32(load<U8>(6404128u, 0)) & 1u)) {
        browserhooks403(6403700u, 6402404u, 1.0f, 1u, 1u, 1.0f);
        store<U8>(6404128u, 0, 1u);
    }
    if (!(U32(load<U8>(6404560u, 0)) & 1u)) {
        browserhooks403(6404132u, 6402836u, 1.0f, 1u, 1u, 1.0f);
        store<U8>(6404560u, 0, 1u);
    }
    if (!(U32(load<U8>(6404992u, 0)) & 1u)) {
        browserhooks403(6404564u, 6403268u, 1.0f, 1u, 1u, 1.0f);
        store<U8>(6404992u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value4 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg2, 8);
    value8 = value7 * 0.0f;
    store<F32>(arg2, 16, (value4 + (value6 + value8)));
    value4 = value4 * 0.0f;
    store<F32>(arg2, 8, (value4 + (value6 + (value7 * 3.0f))));
    store<F32>(arg2, 0, (value4 + ((value5 * 3.0f) + value8)));
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg2, 20, (value4 + (value6 + value8)));
    value4 = value4 * 0.0f;
    store<F32>(arg2, 12, (value4 + (value6 + (value7 * 3.0f))));
    store<F32>(arg2, 4, (value4 + ((value5 * 3.0f) + value8)));
    store<U8>(arg1, 22, value10);
    store<U8>(arg1, 65, value12);
    store<U8>(arg1, 64, arg3);
    store<U8>(arg1, 66, value10);
    store<U16>(arg1, 20, U32(load<U16>(arg1, 64)));
    setfillcolor(arg2, (arg1 + 20u));
    value9 = owners382(6402404u);
    if (load<U32>(value9, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value9, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6402792u, 0)));
    }
    store<U8>(arg1, 18, value11);
    store<U8>(arg1, 57, value13);
    store<U8>(arg1, 56, value14);
    store<U8>(arg1, 58, value11);
    store<U16>(arg1, 16, U32(load<U16>(arg1, 56)));
    setfillcolor(arg2, (arg1 + 16u));
    value9 = owners382(6403700u);
    if (load<U32>(value9, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value9, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6404088u, 0)));
    }
    store<U8>(arg1, 14, value10);
    store<U8>(arg1, 49, value12);
    store<U8>(arg1, 48, arg3);
    store<U8>(arg1, 50, value10);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 48)));
    setfillcolor(arg2, (arg1 + 12u));
    value9 = owners382(6402836u);
    if (load<U32>(value9, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value9, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6403224u, 0)));
    }
    store<U8>(arg1, 10, value11);
    store<U8>(arg1, 41, value13);
    store<U8>(arg1, 40, value14);
    store<U8>(arg1, 42, value11);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 40)));
    setfillcolor(arg2, (arg1 + 8u));
    value9 = owners382(6404132u);
    if (load<U32>(value9, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value9, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6404520u, 0)));
    }
    store<U8>(arg1, 6, value10);
    store<U8>(arg1, 33, value12);
    store<U8>(arg1, 32, arg3);
    store<U8>(arg1, 34, value10);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 32)));
    setfillcolor(arg2, (arg1 + 4u));
    arg3 = owners382(6403268u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6403656u, 0)));
    }
    store<U8>(arg1, 2, value11);
    store<U8>(arg1, 25, value13);
    store<U8>(arg1, 24, value14);
    store<U8>(arg1, 26, value11);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, arg1);
    arg3 = owners382(6404564u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6404952u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(arg1, 72));
    store<U64>(arg2, 16, load<U64>(arg1, 88));
    store<U64>(arg2, 8, load<U64>(arg1, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 96);
}

// 原函式 7345
U32 recordwriters7345(U32 input) {
    store<U32>(input, 0, 4556536u);
    return input;
}

// 原函式 7347
void recordwriters7347(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556584u);
}

// 原函式 7350
void recordwriters7350(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556620u);
}

// 原函式 7352
U32 recordwriters7352(U32 input) {
    store<U32>(input, 0, 4556656u);
    return input;
}

// 原函式 7353
void recordwriters7353(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4556712u);
}

// 原函式 7361
void recordwriters7361(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg2, 4, load<U32>(arg3, 4));
    store<U32>(arg2, 8, load<U32>(arg3, 8));
    store<U32>(arg3, 8, 0u);
    store<U64>(arg3, 0, 0ull);
}

// 原函式 7362
void recordwriters7362(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    store<U64>(arg2, 24, load<U64>(arg3, 24));
    store<U64>(arg2, 16, load<U64>(arg3, 16));
    store<U64>(arg2, 8, load<U64>(arg3, 8));
}

// 原函式 7379
void recordwriters7379(U32 arg1, U32 arg2) {
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 3207468155ull);
    store<U64>(arg1, 16, 13754353550679762534ull);
    store<U64>(arg1, 104, 4580825730285725287ull);
    store<U32>(arg1, 100, 3u);
    store<U64>(arg1, 8, 0ull);
    store<U32>(arg1, 56, 1058977874u);
    store<U64>(arg1, 48, 1059984507ull);
    store<U64>(arg1, 32, 4560813354871947264ull);
    store<U64>(arg1, 24, 4530981512761311232ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
}

// 原函式 7395
void recordwriters7395(U32 arg1, U32 arg2) {
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 13683737109297469850ull);
    store<U64>(arg1, 16, 4542330586946705818ull);
    store<U64>(arg1, 8, 3159149773ull);
    store<U64>(arg1, 0, 3198156800ull);
    store<U64>(arg1, 104, 4574339681128651001ull);
    store<U32>(arg1, 100, 3u);
    store<U32>(arg1, 56, 1049414861u);
    store<U64>(arg1, 48, 4460365072442694042ull);
    store<U64>(arg1, 32, 4543231304950349824ull);
    store<U64>(arg1, 24, 4542330585883869184ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
}

// 原函式 7403
void recordwriters7403(U32 input) {
    store<U8>(input, 2, 252u);
    store<U16>(input, 0, 51712u);
}

// 原函式 7407
void recordwriters7407(U32 arg1, U32 arg2) {
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 1045220557ull);
    store<U64>(arg1, 16, 13729853970588823279ull);
    store<U64>(arg1, 8, 13759397581733353575ull);
    store<U64>(arg1, 0, 3196730737ull);
    store<U64>(arg1, 104, 4555364094705870278ull);
    store<U32>(arg1, 100, 3u);
    store<U32>(arg1, 56, 1061718153u);
    store<U64>(arg1, 48, 1045220557ull);
    store<U64>(arg1, 32, 4534824586129388339ull);
    store<U64>(arg1, 24, 4509748538774650880ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
}

// 原函式 7420
void recordwriters7420(U32 arg1, U32 arg2) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    store<U8>(frame, 10, 51u);
    store<U16>(frame, 8, 13107u);
    arg1 = U32(load<U8>(arg1, 4));
    store<U8>(frame, 6, 51u);
    store<U16>(frame, 4, 13107u);
    paths2524(arg2, (frame + 4u), 10.0f, U32(arg1 == 34u), 0.0f, 0.0f);
    clientmem::popframe(frame, 16);
}

// 原函式 7422
void recordwriters7422(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value5 = value6 * 0.0f;
    value7 = load<F32>(arg1, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value5 + value8)));
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 0);
    value11 = value10 * 0.0f;
    value12 = load<F32>(arg1, 8);
    value13 = value12 * 0.0f;
    store<F32>(arg1, 16, (value9 + (value11 + value13)));
    value4 = value4 * 0.0f;
    value3 = F32((F64(value3) * 0.6));
    store<F32>(arg1, 12, (value4 + (value5 + (value7 * value3))));
    value5 = value9 * 0.0f;
    store<F32>(arg1, 8, (value5 + (value11 + (value12 * value3))));
    store<F32>(arg1, 4, (value4 + ((value6 * value3) + value8)));
    store<F32>(arg1, 0, (value5 + ((value10 * value3) + value13)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    owners1578(arg1);
    clientmem::popframe(frame, 16);
}

// 原函式 7440
void recordwriters7440(U32 input) {
    store<U8>(input, 2, 242u);
    store<U16>(input, 0, 25944u);
}

// 原函式 7443
void recordwriters7443(U32 arg1, U32 arg2) {
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 1059061760ull);
    store<U64>(arg1, 16, 13777411980255496765ull);
    store<U64>(arg1, 8, 1041865114ull);
    store<U64>(arg1, 0, 3192704205ull);
    store<U64>(arg1, 104, 4578773543372508364ull);
    store<U32>(arg1, 100, 3u);
    store<U32>(arg1, 56, 1059061760u);
    store<U64>(arg1, 48, 1059061760ull);
    store<U64>(arg1, 32, 4550437061777162240ull);
    store<U64>(arg1, 24, 13777411979192827904ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
}

// 原函式 7462
void recordwriters7462(U32 arg1, U32 arg2) {
    store<U64>(arg1, 104, 4578993454286600058ull);
    store<U64>(arg1, 80, 0ull);
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 16, 1054727646ull);
    store<U64>(arg1, 8, 4498343099561843291ull);
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 96, 22529564126ull);
    store<U64>(arg1, 88, 13770693530410399134ull);
    store<U64>(arg1, 72, 4530020748963304654ull);
    store<U64>((arg1 + 64u), 0u, 13754474427175665664ull);
    store<U64>(arg1, 56, 1054727646ull);
    store<U64>(arg1, 48, 4498343101709326939ull);
    store<U64>(arg1, 32, 4530020746818224128ull);
    store<U64>(arg1, 24, 0ull);
}

// 原函式 7481
void recordwriters7481(U32 input) {
    store<U8>(input, 2, U32(load<U8>(444626u, 0)));
    store<U16>(input, 0, U32(load<U16>(444624u, 0)));
}

// 原函式 7500
U32 recordwriters7500() {
    U32 value0 = 0, value1 = 0, value2 = 0;
    U32 worldactive2;
    U32 worldbase2;
    F64 decimal0;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value0 = 1u;
    if (U32(load<U8>(5661150u, 0)) == 1u) goto done2;
    if (U32(load<U8>(5661153u, 0)) == 1u) goto done2;
    if (U32(load<U8>(5661156u, 0)) == 1u) goto done2;
    if (U32(load<U8>(5661159u, 0)) == 1u) goto done2;
    if (S64(load<U64>(5650816u, 0)) > S64(0ull)) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value1 = load<U8>(worldbase2, 12);
    if (!value1) {
        return 0u;
    }
    value2 = load<U32>(worldbase2, 1396);
    value0 = 0u;
    if (load<U8>(6245084u, 0)) {
        if (load<U8>(6244116u, 0)) goto done2;
    }
    if (load<U8>(5661264u, 0)) {
        decimal0 = load<F64>(5661256u, 0) + 82800.0;
        if (!U32((decimal0 - (load<F64>((value1 ? (value2 + 504u) : 0u), 32u))) <= 0.0)) goto done2;
    }
    value0 = 1u;
done2:;
    return value0;
}

// 原函式 7506
U32 recordwriters7506(U32 input) {
    store<U8>(input, 40, 0u);
    store<U32>(input, 0, 4435432u);
    return input;
}

// 原函式 7509
void recordwriters7509(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value5 = value6 * 0.0f;
    value7 = load<F32>(arg1, 12);
    value8 = value7 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value5 + value8)));
    value9 = load<F32>(arg1, 16);
    value10 = load<F32>(arg1, 0);
    value11 = value10 * 0.0f;
    value12 = load<F32>(arg1, 8);
    value13 = value12 * 0.0f;
    store<F32>(arg1, 16, (value9 + (value11 + value13)));
    value4 = value4 * 0.0f;
    value3 = (value3 * 22.0f) / 60.0f;
    store<F32>(arg1, 12, (value4 + (value5 + (value7 * value3))));
    value5 = value9 * 0.0f;
    store<F32>(arg1, 8, (value5 + (value11 + (value3 * value12))));
    store<F32>(arg1, 4, (value4 + ((value6 * value3) + value8)));
    store<F32>(arg1, 0, (value5 + ((value10 * value3) + value13)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    recordwriters986(arg1, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 7528
void recordwriters7528(U32 input) {
    store<U8>(input, 2, U32(load<U8>(4423346u, 0)));
    store<U16>(input, 0, U32(load<U16>(4423344u, 0)));
}

// 原函式 7531
void recordwriters7531(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0;
    U32 word0;
    if (U32(load<U8>(arg2, 4)) == 61u) {
        store<U64>(arg1, 60, 13760886773590562352ull);
        store<U64>(arg1, 40, 4537514736735786544ull);
        store<U64>(arg1, 16, 13787704207952827471ull);
        store<U64>(arg1, 8, 4492118452846785986ull);
        store<U64>(arg1, 0, 13715490489701561794ull);
        store<U64>(arg1, 80, 0ull);
        store<U32>(arg1, 76, 1056327074u);
        store<U64>(arg1, 68, 4537826983004671574ull);
        store<U64>(arg1, 48, 13761199019859447382ull);
        store<U64>(arg1, 32, 4540445079102887559ull);
        store<U64>(arg1, 24, 13787704210082043527ull);
        store<U64>(arg1, 88, 0ull);
        value2 = 1.0203980207443237f;
        value3 = 1.3673230409622192f;
        value4 = 0.48100000619888306f;
        word0 = 4u;
        goto done2;
    }
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 3208418864ull);
    store<U64>(arg1, 16, 13759637773499341209ull);
    store<U64>(arg1, 8, 0ull);
    store<U64>(arg1, 48, 1060935216ull);
    store<U64>(arg1, 32, 4565581168002465792ull);
    store<U64>(arg1, 24, 4536265735579631616ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U32>(arg1, 92, 0u);
    value2 = 1.3419713973999023f;
    value3 = 1.408333420753479f;
    value4 = 0.67166668176651f;
    word0 = 3u;
done2:;
    arg2 = word0;
    store<F32>(arg1, 108, value2);
    store<F32>(arg1, 104, value3);
    store<U32>(arg1, 100, arg2);
    store<U32>(arg1, 96, 0u);
    store<F32>(arg1, 56, value4);
}

// 原函式 7538
U32 recordwriters7538() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    clientstate::ensurediscovery();
    value1 = clientstate::discoveryactive::get();
    if (!value1) goto done4;
    do {
        value2 = load<U8>((value0 + 5655600u), 0u);
        value3 = U32(value2 != 0u);
        if (value2) goto done4;
        ++value0;
        word0 = value0;
    } while (word0 != 85u);
done4:;
    return U32(U32(value1 != 0u) & value3);
}

// 原函式 7556
void recordwriters7556(U32 arg1, U32 arg2) {
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 40, 3205706547ull);
    store<U64>(arg1, 16, 4554039943399882097ull);
    store<U64>(arg1, 8, 1053609165ull);
    store<U64>(arg1, 0, 3175926989ull);
    store<U64>(arg1, 104, 4574032470708458618ull);
    store<U32>(arg1, 100, 3u);
    store<U32>(arg1, 56, 1057384038u);
    store<U64>(arg1, 48, 3205706547ull);
    store<U64>(arg1, 32, 4551157637030346752ull);
    store<U64>(arg1, 24, 4554039942338052096ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
}

// 原函式 7568
void recordwriters7568(U32 input) {
    store<U8>(input, 2, U32(load<U8>(4521322u, 0)));
    store<U16>(input, 0, U32(load<U16>(4521320u, 0)));
}

// 原函式 7588
void recordwriters7588(U32 input) {
    store<U8>(input, 2, U32(load<U8>(4423352u, 0)));
    store<U16>(input, 0, U32(load<U16>(4423350u, 0)));
}

// 原函式 7620
void recordwriters7620(U32 input) {
    store<U8>(input, 2, U32(load<U8>(4423043u, 0)));
    store<U16>(input, 0, U32(load<U16>(4423041u, 0)));
}

// 原函式 7652
void recordwriters7652(U32 input) {
    store<U8>(input, 2, U32(load<U8>(443146u, 0)));
    store<U16>(input, 0, U32(load<U16>(443144u, 0)));
}

// 原函式 7661
void recordwriters7661(U32 arg1, U32 arg2) {
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 16, 13771407182183824097ull);
    store<U64>(arg1, 8, 1052602532ull);
    store<U64>(arg1, 0, 3184315597ull);
    store<U64>(arg1, 104, 4576665543357742012ull);
    store<U64>(arg1, 32, 4546834185511239680ull);
    store<U64>(arg1, 24, 13771407181121323008ull);
    store<U64>(arg1, 48, 0ull);
    store<U64>(arg1, 56, 0ull);
    store<U64>((arg1 + 64u), 0u, 0ull);
    store<U64>(arg1, 72, 0ull);
    store<U64>(arg1, 80, 0ull);
    store<U64>(arg1, 88, 0ull);
    store<U64>(arg1, 96, 8589934592ull);
}

// 原函式 7677
void recordwriters7677(U32 input) {
    store<U16>(input, 0, 43690u);
    store<U8>(input, 2, 170u);
}

// 原函式 7680
void recordwriters7680(U32 arg1, U32 arg2, U32 arg3) {
    arg1 = load<U32>(arg1, 0);
    if (U32(load<U8>(arg1, 30)) == 1u) {
        store<U16>(arg2, 0, U32(load<U16>(arg3, 0)));
        store<U8>(arg2, 2, U32(load<U8>(arg3, 2)));
        store<U16>(arg2, 3, U32(load<U16>(arg3, 3)));
        store<U8>(arg2, 5, U32(load<U8>(arg3, 5)));
        store<U16>(arg2, 6, U32(load<U16>(arg3, 6)));
        store<U8>(arg2, 8, U32(load<U8>(arg3, 8)));
        store<U16>(arg2, 9, U32(load<U16>(arg3, 9)));
        store<U8>(arg2, 11, U32(load<U8>(arg3, 11)));
        store<U16>(arg2, 12, U32(load<U16>(arg3, 12)));
        store<U8>(arg2, 14, U32(load<U8>(arg3, 14)));
        store<U16>(arg2, 15, U32(load<U16>(arg3, 15)));
        store<U8>(arg2, 17, U32(load<U8>(arg3, 17)));
        store<U16>(arg2, 18, U32(load<U16>(arg3, 18)));
        store<U8>(arg2, 20, U32(load<U8>(arg3, 20)));
        store<U16>(arg2, 21, U32(load<U16>(arg3, 21)));
        store<U8>(arg2, 23, U32(load<U8>(arg3, 23)));
        store<U16>(arg2, 24, U32(load<U16>(arg3, 24)));
        store<U8>(arg2, 26, U32(load<U8>(arg3, 26)));
        store<U16>(arg2, 27, U32(load<U16>(arg3, 27)));
        store<U8>(arg2, 29, U32(load<U8>(arg3, 29)));
        return;
    }
    store<U8>(arg1, 30, 255u);
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    store<U64>(arg1, 16, load<U64>(arg3, 16));
    store<U64>(arg1, 22, load<U64>(arg3, 22));
    store<U8>(arg1, 30, 1u);
}

// 原函式 7681
void recordwriters7681(U32 arg1, U32 arg2, U32 arg3) {
    arg1 = load<U32>(arg1, 0);
    if (load<U8>(arg1, 30)) {
        store<U8>(arg1, 30, 0u);
    }
}

// 原函式 7711
void recordwriters7711(U32 input) {
    store<U8>(input, 2, U32(load<U8>(444631u, 0)));
    store<U16>(input, 0, U32(load<U16>(444629u, 0)));
}

// 原函式 7722
void recordwriters7722(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    value2 = load<F32>(arg1, 20);
    value3 = load<F32>(arg1, 12);
    value4 = load<F32>(arg1, 4);
    value5 = load<F32>(arg1, 16);
    value6 = load<F32>(arg1, 0);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg1, 8);
    value9 = value8 * 0.0f;
    value10 = value5 + (value7 + value9);
    store<F32>(5703592u, 0, value10);
    value11 = value4 * 0.0f;
    value12 = value3 * 0.0f;
    value13 = value2 + (value11 + value12);
    store<F32>(5703600u, 0, value13);
    store<U8>(arg1, 48, 1u);
    store<F32>(arg1, 20, value13);
    store<F32>(arg1, 16, value10);
    value2 = value2 * 0.0f;
    store<F32>(arg1, 12, (value2 + (value11 + (value3 * 40.0f))));
    value3 = value5 * 0.0f;
    store<F32>(arg1, 8, (value3 + (value7 + (value8 * 40.0f))));
    store<F32>(arg1, 4, (value2 + ((value4 * 40.0f) + value12)));
    store<F32>(arg1, 0, (value3 + ((value6 * 40.0f) + value9)));
    recordwriters2448(arg1);
}

// 原函式 7731
void recordwriters7731(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4429056u);
    store<U32>(arg2, 4, load<U32>(arg1, 4));
}

// 原函式 7738
void recordwriters7738(U32 input) {
    U32 frame = 0, value2 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    recordwriters906((frame + 8u));
    word0 = input;
    if (!load<U8>(frame, 12)) goto done3;
    value2 = load<U32>(frame, 8);
    if (!value2) goto done3;
    store<U32>(input, 0, value2);
    word1 = 1u;
    goto done2;
done3:;
    store<U8>(input, 0, 0u);
    word1 = 0u;
done2:;
    store<U8>(word0, 4, word1);
    clientmem::popframe(frame, 16);
}

// 原函式 7755
void recordwriters7755(U32 input) {
    store<U8>(input, 2, U32(load<U8>(443298u, 0)));
    store<U16>(input, 0, U32(load<U16>(443296u, 0)));
}

// 原函式 7801
void recordwriters7801(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4557432u);
    owners2562((arg2 + 4u), (arg1 + 4u));
}

// 原函式 7812
void recordwriters7812(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg2, 4, load<U32>(arg3, 4));
    store<U32>(arg2, 8, load<U32>(arg3, 8));
    store<U64>(arg3, 0, 0ull);
    arg1 = load<U32>(arg3, 12);
    store<U64>(arg3, 8, 0ull);
    store<U32>(arg2, 12, arg1);
}

// 原函式 7813
void recordwriters7813(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg2, 0, load<U64>(arg3, 0));
    arg1 = load<U32>(arg3, 8);
    store<U32>(arg3, 8, 0u);
    store<U32>(arg2, 8, arg1);
    arg1 = load<U32>(arg3, 12);
    store<U32>(arg3, 12, 0u);
    store<U32>(arg2, 12, arg1);
    store<U16>(arg2, 16, U32(load<U16>(arg3, 16)));
}

// 原函式 7817
void recordwriters7817(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    store<U8>(arg1, 48, 1u);
    value2 = load<F32>(arg1, 16);
    value3 = load<F32>(arg1, 0);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg1, 8);
    value6 = value5 * 0.0f;
    store<F32>(arg1, 16, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg1, 8, (value2 + (value4 + (value5 * 40.0f))));
    store<F32>(arg1, 0, (value2 + ((value3 * 40.0f) + value6)));
    value2 = load<F32>(arg1, 20);
    value3 = load<F32>(arg1, 4);
    value4 = value3 * 0.0f;
    value5 = load<F32>(arg1, 12);
    value6 = value5 * 0.0f;
    store<F32>(arg1, 20, (value2 + (value4 + value6)));
    value2 = value2 * 0.0f;
    store<F32>(arg1, 12, (value2 + (value4 + (value5 * 40.0f))));
    store<F32>(arg1, 4, (value2 + ((value3 * 40.0f) + value6)));
    recordwriters2449(arg1);
}

// 原函式 7841
void recordwriters7841(U32 input) {
    if (load<U32>(5471216u, 0)) {
        owners1581(load<U32>(5471208u, 0));
    }
    store<U32>(5471212u, 0, 4432160u);
    store<U32>(5471208u, 0, 4432160u);
    store<U32>(5471216u, 0, 0u);
}

// 原函式 7845
void recordwriters7845(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, real2;
    F64 value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    arg1 = clientmem::pushframe(80);
    store<U64>(arg1, 72, load<U64>(arg2, 16));
    store<U64>((arg1 + 64u), 0u, load<U64>(arg2, 8));
    store<U64>(arg1, 56, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * -0.7173560857772827f) + (value3 * 0.6967067122459412f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.6967067122459412f) + (value3 * 0.7173560857772827f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * -0.7173560857772827f) + (value4 * 0.6967067122459412f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.6967067122459412f) + (value4 * 0.7173560857772827f))));
            goto done3;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * 6.123234e-17f) - value4)));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) + value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 + value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + ((value4 * 6.123234e-17f) - value3)));
    done3:;
        store<U8>(arg2, 48, 1u);
    }
    if (!(U32(load<U8>(6410208u, 0)) & 1u)) {
        indirect410(6409780u, 330221u);
        store<U8>(6410208u, 0, 1u);
    }
    if (!(U32(load<U8>(6410640u, 0)) & 1u)) {
        indirect410(6410212u, 326831u);
        store<U8>(6410640u, 0, 1u);
    }
    if (!(U32(load<U8>(6411072u, 0)) & 1u)) {
        browserhooks403(6410644u, 6409780u, 35.0f, 1u, 1u, 1.0f);
        store<U8>(6411072u, 0, 1u);
    }
    if (!(U32(load<U8>(6411504u, 0)) & 1u)) {
        browserhooks403(6411076u, 6410212u, 35.0f, 1u, 1u, 1.0f);
        store<U8>(6411504u, 0, 1u);
    }
    value12 = U32(load<U8>(arg3, 9));
    value11 = U32(load<U8>(arg3, 10));
    value13 = U32(load<U8>(arg3, 11));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value9 = value3 * 0.0f;
    value3 = value9 + ((value4 * 0.078125f) + value7);
    value4 = value9 + (value5 + (value6 * 0.078125f));
    value6 = value8 + ((value3 * -50.0f) + (value4 * 15.0f));
    value7 = value8 * 0.0f;
    value5 = value7 + (value3 + (value4 * 0.0f));
    value3 = value7 + ((value3 * 0.0f) + value4);
    value7 = value6 + ((value5 * 0.0f) + (value3 * 0.0f));
    value6 = value6 * 0.0f;
    value4 = value6 + ((value5 * 0.6691306233406067f) + (value3 * -0.7431448101997375f));
    value3 = value6 + ((value5 * 0.7431448101997375f) + (value3 * 0.6691306233406067f));
    store<F32>(arg2, 16, (value7 + ((value4 * -256.0f) + (value3 * -256.0f))));
    value5 = value7 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 0, (value5 + (value4 + (value3 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value9 = value3 * 0.0f;
    value3 = value9 + ((value4 * 0.078125f) + value7);
    value4 = value9 + (value5 + (value6 * 0.078125f));
    value6 = value8 + ((value3 * -50.0f) + (value4 * 15.0f));
    value7 = value8 * 0.0f;
    value5 = value7 + (value3 + (value4 * 0.0f));
    value3 = value7 + ((value3 * 0.0f) + value4);
    value7 = value6 + ((value5 * 0.0f) + (value3 * 0.0f));
    value6 = value6 * 0.0f;
    value4 = value6 + ((value5 * 0.6691306233406067f) + (value3 * -0.7431448101997375f));
    value3 = value6 + ((value5 * 0.7431448101997375f) + (value3 * 0.6691306233406067f));
    store<F32>(arg2, 20, (value7 + ((value4 * -256.0f) + (value3 * -256.0f))));
    value5 = value7 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 4, (value5 + (value4 + (value3 * 0.0f))));
    word0 = arg1;
    value3 = 1.0f - (F32((F64(value13) / 255.0)));
    value5 = F32((F64(value11) / 255.0));
    value4 = ((value3 * 0.29019609093666077f) + value5) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word1 = 0u;
done9:;
    value11 = word1;
    store<U8>(word0, 22, word1);
    word0 = arg1;
    value6 = F32((F64(value12) / 255.0));
    value4 = ((value3 * 0.7098039388656616f) + value6) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done11;
    }
    word1 = 0u;
done11:;
    value14 = word1;
    store<U8>(word0, 49, word1);
    word0 = arg1;
    value7 = F32((F64(arg3) / 255.0));
    value4 = ((value3 * 0.2235294133424759f) + value7) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done13;
    }
    word1 = 0u;
done13:;
    value15 = word1;
    store<U8>(word0, 48, word1);
    store<U8>(arg1, 50, value11);
    store<U16>(arg1, 20, U32(load<U16>(arg1, 48)));
    setfillcolor(arg2, (arg1 + 20u));
    value4 = ((value3 * 0.2823529541492462f) + value5) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done15;
    }
    word0 = 0u;
done15:;
    arg3 = word0;
    value4 = ((value3 * 0.5686274766921997f) + value6) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done17;
    }
    word0 = 0u;
done17:;
    value12 = word0;
    value3 = ((value3 * 0.9411764740943909f) + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done19;
    }
    word0 = 0u;
done19:;
    value13 = word0;
    value16 = owners382(6409780u);
    if (load<U32>(value16, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value16, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6410168u, 0)));
    }
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done22;
    }
    word1 = 0u;
done22:;
    value11 = word1;
    store<U8>(word0, 18, word1);
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done24;
    }
    word1 = 0u;
done24:;
    store<U8>(word0, 41, word1);
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done26;
    }
    word1 = 0u;
done26:;
    store<U8>(word0, 40, word1);
    store<U8>(arg1, 42, value11);
    store<U16>(arg1, 16, U32(load<U16>(arg1, 40)));
    setfillcolor(arg2, (arg1 + 16u));
    value11 = owners382(6410644u);
    if (load<U32>(value11, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value11, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6411032u, 0)));
    }
    store<U8>(arg1, 14, arg3);
    store<U8>(arg1, 33, value12);
    store<U8>(arg1, 32, value13);
    store<U8>(arg1, 34, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 32)));
    setfillcolor(arg2, (arg1 + 12u));
    value11 = owners382(6410212u);
    if (load<U32>(value11, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value11, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6410600u, 0)));
    }
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done30;
    }
    word1 = 0u;
done30:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done32;
    }
    word1 = 0u;
done32:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value10 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value10 = values379(((value10 * value10) * 255.0));
    if (U32(value10 < 4294967296.0) & U32(value10 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value10);
        goto done34;
    }
    word1 = 0u;
done34:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 8u));
    arg3 = owners382(6411076u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6411464u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(arg1, 56));
    store<U64>(arg2, 16, load<U64>(arg1, 72));
    store<U64>(arg2, 8, (load<U64>((arg1 + 64u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 80);
}

// 原函式 7888
void recordwriters7888(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    arg1 = clientmem::pushframe(48);
    store<U64>(arg1, 40, load<U64>(arg2, 16));
    store<U64>(arg1, 32, load<U64>(arg2, 8));
    store<U64>(arg1, 24, load<U64>(arg2, 0));
    if (!(U32(load<U8>(6420224u, 0)) & 1u)) {
        indirect410(6419796u, 354554u);
        store<U8>(6420224u, 0, 1u);
    }
    if (!(U32(load<U8>(6420656u, 0)) & 1u)) {
        browserhooks403(6420228u, 6419796u, 119.46666717529297f, 1u, 1u, 1.0f);
        store<U8>(6420656u, 0, 1u);
    }
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value3 = ((value4 * 0.2078431397676468f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    value13 = word0;
    value6 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value3 = ((value4 * 0.4274509847164154f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value15 = word0;
    value7 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value3 = ((value4 * 0.5333333611488342f) + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value16 = word0;
    value3 = ((value4 * 0.25882354378700256f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done10;
    }
    word0 = 0u;
done10:;
    value14 = word0;
    value3 = ((value4 * 0.5254902243614197f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done12;
    }
    word0 = 0u;
done12:;
    value17 = word0;
    value4 = ((value4 * 0.658823549747467f) + value7) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word0 = 0u;
done14:;
    value18 = word0;
    value4 = load<F32>(arg2, 8);
    value3 = load<F32>(arg2, 0);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) < 2u) goto done17;
    }
    value5 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 12);
    value7 = load<F32>(arg2, 16);
    real0 = load<F32>(arg2, 4);
    goto done16;
done17:;
    value5 = load<F32>(arg2, 16);
    value7 = value5 + ((value3 * 0.0f) + (value4 * 0.0f));
    value10 = value5 * 0.0f;
    value11 = value3 * 0.7071067690849304f;
    value3 = value10 + (value11 + (value4 * -0.7071067690849304f));
    value6 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    value5 = value6 + ((value8 * 0.0f) + (value9 * 0.0f));
    value12 = value6 * 0.0f;
    value8 = value8 * 0.7071067690849304f;
    value6 = value12 + (value8 + (value9 * 0.7071067690849304f));
    value4 = value10 + (value11 + (value4 * 0.7071067690849304f));
    real0 = value12 + (value8 + (value9 * -0.7071067690849304f));
done16:;
    value9 = real0;
    store<U8>(arg2, 48, 1u);
    value10 = value9 * 0.0f;
    value11 = value6 * 0.0f;
    store<F32>(arg2, 20, (value5 + (value10 + value11)));
    value8 = value3 * 0.0f;
    value12 = value4 * 0.0f;
    store<F32>(arg2, 16, (value7 + (value8 + value12)));
    value5 = value5 * 0.0f;
    store<F32>(arg2, 12, (value5 + (value10 + (value6 * 0.05859375f))));
    value6 = value7 * 0.0f;
    store<F32>(arg2, 8, (value6 + (value8 + (value4 * 0.05859375f))));
    store<F32>(arg2, 4, (value5 + ((value9 * 0.05859375f) + value11)));
    store<F32>(arg2, 0, (value6 + ((value3 * 0.05859375f) + value12)));
    store<U8>(arg1, 6, value13);
    store<U8>(arg1, 17, value15);
    store<U8>(arg1, 16, value16);
    store<U8>(arg1, 18, value13);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 4u));
    arg3 = owners382(6420228u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6420616u, 0)));
    }
    store<U8>(arg1, 2, value14);
    store<U8>(arg1, 9, value17);
    store<U8>(arg1, 8, value18);
    store<U8>(arg1, 10, value14);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 8)));
    setfillcolor(arg2, arg1);
    arg3 = owners382(6419796u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6420184u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U64>(arg2, 16, load<U64>(arg1, 40));
    store<U64>(arg2, 8, load<U64>(arg1, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(arg1, 48);
}

// 原函式 7890
void recordwriters7890(U32 input) {
    store<U8>(6421744u, 0, 0u);
    store<U8>(6421796u, 0, 0u);
    store<U8>(6421692u, 0, 0u);
    store<U8>(6421640u, 0, 0u);
    store<U8>(6421588u, 0, 0u);
    store<U8>(6421536u, 0, 0u);
}

// 原函式 7916
void recordwriters7916(U32 arg1, U32 arg2, U32 arg3) {
    arg1 = clientmem::pushframe(16);
    store<U8>(arg1, 6, 17u);
    store<U8>(arg1, 10, 17u);
    store<U16>(arg1, 8, 4369u);
    store<U16>(arg1, 4, 4369u);
    setfillcolor(arg2, (arg1 + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 15.0f, 0.0f, 6.2831854820251465f, 0u);
    closepath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 6.2831854820251465f, 1u);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 16);
}

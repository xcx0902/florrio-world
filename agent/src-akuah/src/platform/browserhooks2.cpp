#include "functions.hpp"
#include "slotmaps.hpp"
#include "statearrays.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 949
U32 browserhooks949(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, word0, word1, word2;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, real0;
    F32 real1, real2, real3, real4, real6, real8;
    U64 value38 = 0, value39 = 0;
    frame = clientmem::pushframe(192);
    value18 = load<U8>(arg1, 4);
    value15 = value18 & 2u;
    value3 = value15 >> 1;
    value4 = load<U32>(arg1, 0);
    value6 = load<U32>(value4, 56);
    if (!value6) goto done2;
    value26 = load<F32>(arg2, 0);
    real0 = value26;
    if (!U32(real0 >= load<F32>(value4, 60))) goto done2;
    if (!U32(load<F32>(value4, 68) >= value26)) goto done2;
    value25 = load<F32>(arg2, 4);
    real0 = value25;
    if (!U32(real0 >= (load<F32>((value4 + 64u), 0u)))) goto done2;
    if (!U32(load<F32>(value4, 72) >= value25)) goto done2;
    arg2 = load<U32>(value4, 44);
    arg1 = load<U32>(value4, 52);
    value11 = load<U32>(value4, 36);
    store<U32>(frame, 60, 0u);
    store<U8>(frame, 52, 0u);
    value12 = arg1 + value6;
    store<U32>(frame, 20, value12);
    store<U32>(frame, 28, value11);
    value19 = frame + 112u;
    value20 = frame + 124u;
    value14 = frame + 36u;
    value16 = arg2 ? (arg2 - 4u) : 0u;
    value10 = value16;
    word0 = value10;
    value9 = value11;
    value4 = value9;
    word0 = value4;
    value5 = arg1;
repeat3:;
    if (!(value5 != value12)) goto branch16;
    if ((value8 & 255u)) goto done15;
    value3 = value4;
repeat17:;
    arg2 = U32(load<U8>(value5, 0));
    ++value5;
    switch (arg2) {
        case 0: goto done19;
        case 1: goto done14;
        case 2: goto done14;
        case 3: goto done14;
        case 4: goto done14;
        case 5: goto done18;
        default: goto done14;
    }
done19:;
    value7 = 1u;
    value9 = value3;
    value4 = value9 + 8u;
    value3 = value4;
    word0 = value3;
done18:;
    if (value5 != value12) goto repeat17;
    store<U8>(frame, 53, value7);
    store<U32>(frame, 28, value9);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 16, value12);
    goto done4;
branch16:;
    store<U8>(frame, 53, value7);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value12);
    if (!(value8 & 255u)) goto done4;
    value38 = load<U64>((value4 - 8u), 0u);
    store<U64>(frame, 36, value38);
    value39 = load<U64>(value9, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value39);
    value22 = __builtin_bit_cast(F32, U32(value38));
    value7 = 1u;
    value5 = value12;
    arg2 = value14;
    word0 = 0u;
    goto done12;
done15:;
    arg2 = U32(load<U8>(value5, 0));
    ++value5;
    value3 = value4;
    switch (arg2) {
        case 0: goto done21;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done13;
        case 4: goto done13;
        case 5: goto done20;
        default: goto done13;
    }
done21:;
    store<U8>(frame, 53, value7);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value5);
    value38 = load<U64>((value4 - 8u), 0u);
    store<U64>(frame, 36, value38);
    value39 = load<U64>(value9, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value39);
    store<U32>(frame, 28, value4);
    arg2 = value4 + 8u;
    store<U32>(frame, 24, arg2);
    value22 = __builtin_bit_cast(F32, U32(value38));
    value7 = 1u;
    value9 = value4;
    value4 = arg2;
    arg2 = value14;
    word0 = 0u;
    goto done12;
done20:;
    store<U8>(frame, 53, value7);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 16, value5);
    store<U32>(frame, 24, value4);
    value38 = load<U64>((value4 - 8u), 0u);
    store<U64>(frame, 36, value38);
    value39 = load<U64>(value9, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value39);
    value22 = __builtin_bit_cast(F32, U32(value38));
    value7 = 1u;
    arg2 = value14;
    word0 = 0u;
    goto done12;
done14:;
    store<U32>(frame, 28, value9);
done13:;
    value8 = 1u;
    store<U8>(frame, 52, 1u);
    value6 = arg2 - 1u;
    value10 = value10 + ((value6 & arg2) << 1);
    value4 = value3 + (((arg2 << 2) + 8u) & 2040u);
    value7 = 0u;
    switch (value6) {
        case 0: goto done22;
        case 1: goto done11;
        case 2: goto done10;
        case 3: goto done9;
        default: goto repeat3;
    }
done22:;
    store<U8>(frame, 53, 0u);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value5);
    arg2 = value3 - 8u;
    value22 = load<F32>(arg2, 0);
    word0 = 1u;
done12:;
    value8 = word0;
    value6 = 0u;
    value23 = load<F32>(arg2, 12);
    real0 = value23;
    value21 = load<F32>(arg2, 4);
    real1 = value21;
    value3 = value21 > value23;
    word2 = value3;
    if ((word2 ? real0 : real1) > value25) goto done5;
    value28 = value3 ? value21 : value23;
    real0 = value28;
    if (real0 < value25) goto done5;
    value24 = load<F32>(arg2, 8);
    if (value21 == value23) {
        if (!U32(((value22 - value26) * (value24 - value26)) <= 0.0f)) goto done6;
        if (value24 != value26) goto done23;
        goto done6;
    }
    if (value22 != value26) goto done6;
    if (value21 != value25) goto done6;
done23:;
    store<U32>(frame, 60, (load<U32>(frame, 60) + 1u));
    goto repeat3;
done11:;
    store<U8>(frame, 53, 0u);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value5);
    arg2 = value3 - 8u;
    value23 = load<F32>(arg2, 4);
    real0 = value23;
    value21 = load<F32>(value3, 4);
    real1 = value21;
    if (real0 == real1) goto done25;
    value22 = load<F32>(value3, 12);
    if (value21 > value23) {
        if (value21 <= value22) goto done25;
        goto done8;
    }
    if (!U32(value21 >= value22)) goto done8;
done25:;
    value6 = recordwriters1398(arg2, value26, value25, (frame + 60u));
    goto done7;
done10:;
    store<U8>(frame, 53, 0u);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value5);
    store<U32>(frame, 32, value10);
    value21 = load<F32>(value10, 0);
    store<U64>(frame, 80, load<U64>(value3, 8));
    store<U64>(frame, 72, load<U64>(value3, 0));
    arg2 = value3 - 8u;
    store<U64>(frame, 64, load<U64>(arg2, 0));
    value22 = value21 - value21;
    value22 = U32(value21 > 0.0f) ? (U32(value22 == value22) ? value21 : 1.0f) : 1.0f;
    store<F32>(frame, 88, value22);
    value24 = load<F32>(arg2, 4);
    real0 = value24;
    value21 = load<F32>(value3, 4);
    real1 = value21;
    if (real0 == real1) goto done28;
    value23 = load<F32>(value3, 12);
    if (value21 > value24) {
        if (!U32(value21 <= value23)) goto done29;
        goto done28;
    }
    if (value21 >= value23) goto done28;
done29:;
    value30 = load<F32>(frame, 84);
    value24 = load<F32>(frame, 68);
    value21 = value30 - value24;
    real0 = (value22 * value21) - value21;
    real1 = value21;
    value34 = load<F32>(frame, 76);
    value21 = value22 * (value34 - value24);
    real2 = value21;
    if ((recordwriters589(real0, (real1 - (real2 + value21)), value21, (frame + 184u))) != 1u) goto done28;
    value38 = load<U64>(frame, 64);
    store<U64>(frame, 96, value38);
    value39 = load<U64>(frame, 80);
    store<U64>(frame, 140, value39);
    real1 = load<F32>(frame, 80);
    value23 = value22 * load<F32>(frame, 72);
    value21 = load<F32>(frame, 184);
    value33 = ((real1 - value23) * value21) + value23;
    real2 = value23;
    value23 = load<F32>(frame, 64);
    value27 = ((real2 - value23) * value21) + value23;
    value28 = ((1.0f - value22) * value21) + value22;
    value23 = ((value22 + -1.0f) * value21) + 1.0f;
    value31 = ((value28 - value23) * value21) + value23;
    value29 = (((value33 - value27) * value21) + value27) / value31;
    store<F32>(frame, 124, value29);
    value22 = value22 * value34;
    value30 = (value21 * (value30 - value22)) + value22;
    value22 = (value21 * (value22 - value24)) + value24;
    value21 = ((value21 * (value30 - value22)) + value22) / value31;
    store<F32>(frame, 116, value21);
    store<F32>(frame, 112, value29);
    value24 = value27 / value23;
    store<F32>(frame, 104, value24);
    value27 = __builtin_sqrtf(value31);
    value31 = value23 / value27;
    store<F32>(frame, 120, value31);
    value34 = value33 / value28;
    store<F32>(frame, 132, value34);
    value27 = value28 / value27;
    store<F32>(frame, 148, value27);
    real8 = value22 / value23;
    value22 = __builtin_bit_cast(F32, U32(value38));
    real6 = value21 * (value29 * (real8 * (value24 * ((value22 - value22) * (__builtin_bit_cast(F32, (U32((value38 >> (32ull & 63))))))))));
    real1 = ((value30 / value28) * (value34 * (value21 * (value29 * (value31 * real6))))) * __builtin_bit_cast(F32, U32(value39));
    value22 = value27 * (real1 * (__builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))))));
    real0 = value22;
    if (!(real0 == value22)) {
    done28:;
        value6 = recordwriters1397((frame + 64u), value26, value25, (frame + 60u));
        goto done7;
    }
    store<F32>(frame, 136, value21);
    store<F32>(frame, 128, value21);
    store<F32>(frame, 108, value21);
    arg2 = frame + 60u;
    word0 = recordwriters1397((frame + 96u), value26, value25, arg2);
    value6 = word0 + recordwriters1397(value20, value26, value25, arg2);
    goto done7;
done9:;
    store<U8>(frame, 53, 0u);
    store<U32>(frame, 32, value10);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value5);
    arg2 = value3 - 8u;
    value6 = frame + 64u;
    value21 = load<F32>(value3, 4);
    value23 = load<F32>(value3, 12);
    real4 = load<F32>(value3, 20);
    value22 = load<F32>(arg2, 4);
    real3 = ((value21 - value23) * 3.0f) + (real4 - value22);
    value23 = value23 + ((value22 - value21) - value21);
    value8 = recordwriters589(real3, (value23 + value23), (value21 - value22), value6);
    recordwriters1169(arg2, (frame + 96u), value6, value8);
    if (S32(value8) > 0) {
        value21 = load<F32>(frame, 124);
        store<F32>(frame, 132, value21);
        store<F32>(frame, 116, value21);
        if (value8 != 2u) goto done31;
        value21 = load<F32>(frame, 148);
        store<F32>(frame, 156, value21);
        store<F32>(frame, 140, value21);
        goto done31;
    }
    value6 = 0u;
    if (S32(value8) < 0) goto done7;
done31:;
    arg2 = 0u;
    value17 = load<U32>(frame, 60);
    value6 = 0u;
    do {
        word0 = 0u;
        value3 = arg2;
        arg2 = (frame + 96u) + (value3 * 24u);
        value29 = load<F32>(arg2, 28);
        real2 = value29;
        value21 = load<F32>(arg2, 4);
        real3 = value21;
        value7 = value21 > value29;
        if (value25 < (value7 ? real2 : real3)) goto done34;
        word0 = 0u;
        value22 = value7 ? value21 : value29;
        real2 = value22;
        if (value25 > real2) goto done34;
        value24 = load<F32>(arg2, 24);
        value23 = load<F32>(arg2, 0);
        if (value21 == value29) {
            if (!U32(((value23 - value26) * (value24 - value26)) <= 0.0f)) goto done36;
            if (value24 != value26) goto done35;
            goto done36;
        }
        if (value23 != value26) goto done36;
        if (value21 == value25) goto done35;
    done36:;
        word0 = 0u;
        if (value22 == value25) goto done34;
        word0 = 0u;
        value27 = load<F32>(arg2, 16);
        value28 = load<F32>(arg2, 8);
        value22 = U32(value23 > value28) ? value28 : value23;
        value22 = U32(value22 > value27) ? value27 : value22;
        real3 = value22;
        if (value26 < (U32(value22 > value24) ? value24 : real3)) goto done34;
        value7 = value7 ? 4294967295u : 1u;
        word0 = value7;
        value22 = U32(value23 < value28) ? value28 : value23;
        value22 = U32(value22 < value27) ? value27 : value22;
        real2 = value22;
        if ((U32(value22 < value24) ? value24 : real2) < value26) goto done34;
        value30 = value29 - value25;
        value33 = load<F32>(arg2, 20);
        value32 = load<F32>(arg2, 12);
        value34 = value21 - value25;
        real0 = value34;
        if (real0 < 0.0f) {
            value31 = 0.0f;
            value22 = 1.0f;
            if (!U32(value30 < 0.0f)) goto done39;
            word0 = 0u;
            goto done34;
        }
        value21 = 0.0f;
        if (!U32(value34 > 0.0f)) goto done38;
        value22 = 0.0f;
        value31 = 1.0f;
        if (!U32(value30 > 0.0f)) goto done39;
        word0 = 0u;
        goto done34;
    done39:;
        real0 = value30;
        value30 = value33 - value25;
        value35 = real0 - value30;
        value33 = value32 - value25;
        value36 = value30 - value33;
        value37 = value33 - value34;
        do {
            value21 = (value22 + value31) * 0.5f;
            value32 = (value36 * value21) + value33;
            real0 = ((((value35 * value21) + value30) - value32) * value21) + value32;
            real1 = value32;
            value32 = (value37 * value21) + value34;
            value32 = ((real1 - value32) * value21) + value32;
            value32 = ((real0 - value32) * value21) + value32;
            real0 = value32;
            if (real0 == 0.0f) goto done38;
            arg2 = value32 < 0.0f;
            value22 = arg2 ? value22 : value21;
            real0 = value22;
            value31 = arg2 ? value21 : value31;
            real1 = value31;
        } while (!U32((__builtin_fabsf((real0 - real1))) <= 1.52587890625e-05f));
        value21 = (value31 + value22) * 0.5f;
    done38:;
        real0 = ((((((value28 - value27) * 3.0f) + value24) - value23) * value21) + ((value23 + ((value27 - value28) - value28)) * 3.0f)) * value21;
        value21 = ((real0 + ((value28 - value23) * 3.0f)) * value21) + value23;
        real0 = value21;
        if ((__builtin_fabsf((real0 - value26))) <= 0.000244140625f) {
            if (value24 != value26) goto done35;
            if (value25 != value29) goto done35;
        }
        word0 = U32(value21 < value26) ? value7 : 0u;
        goto done34;
    done35:;
        ++value17;
        word0 = 0u;
    done34:;
        value7 = word0;
        arg2 = value3 + 1u;
        value6 = value6 + value7;
    } while (value3 != value8);
    store<U32>(frame, 60, value17);
    goto done7;
done8:;
    value3 = frame + 96u;
    arg2 = recordwriters1915(arg2, value3);
    value6 = recordwriters1398(value3, value26, value25, (frame + 60u));
    if (!arg2) goto done7;
    value6 = (recordwriters1398(value19, value26, value25, (frame + 60u))) + value6;
done7:;
    value7 = 0u;
    value8 = 1u;
    goto done5;
done6:;
    if (value25 == value28) goto done5;
    value21 = ((value24 - value22) * (value25 - value21)) - ((value26 - value22) * (value23 - value21));
    real0 = value21;
    if (real0 == 0.0f) {
        if (U32(value24 == value26) & U32(value23 == value25)) goto done5;
        store<U32>(frame, 60, (load<U32>(frame, 60) + 1u));
        goto repeat3;
    }
    word0 = U32(U32(value21 < 0.0f) ? value3 : U32((value3 ^ 4294967295u) & U32(value21 > 0.0f))) ? 0u : (value3 ? 4294967295u : 1u);
    value13 = word0 + value13;
    goto repeat3;
done5:;
    value13 = value6 + value13;
    goto repeat3;
done4:;
    value4 = value18 & 253u;
    if (U32(value4 == 1u) ? (value13 & 1u) : value13) {
        value3 = U32(!value15);
        goto done2;
    }
    arg2 = load<U32>(frame, 60);
    if (S32(arg2) <= 1) {
        value3 = U32(U32(value15 != 0u) ^ U32(arg2 != 0u));
        goto done2;
    }
    arg2 = arg2 & 1u;
    if (!U32(arg2 ? 0u : U32(value4 != 1u))) {
        value3 = U32(U32(value15 != 0u) ^ arg2);
        goto done2;
    }
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 8ull);
    store<U32>(frame, 28, value11);
    store<U32>(frame, 24, value11);
    store<U16>(frame, 52, 0u);
    store<U32>(frame, 32, value16);
    store<U32>(frame, 20, value12);
    store<U32>(frame, 16, arg1);
    value34 = -value25;
    value14 = frame + 36u;
    value9 = 0u;
    value10 = value11;
    value4 = value10;
    word0 = value4;
    value8 = 0u;
repeat49:;
    if (arg1 == value12) {
        value4 = value10;
        goto done65;
    }
    if ((value8 & 255u)) goto done64;
    arg2 = value4;
repeat67:;
    value5 = U32(load<U8>(arg1, 0));
    ++arg1;
    switch (value5) {
        case 0: goto done69;
        case 1: goto done62;
        case 2: goto done62;
        case 3: goto done62;
        case 4: goto done62;
        case 5: goto done68;
        default: goto done62;
    }
done69:;
    value9 = 1u;
    value11 = arg2;
    value4 = value11 + 8u;
    arg2 = value4;
    word0 = arg2;
done68:;
    if (arg1 != value12) goto repeat67;
    store<U8>(frame, 53, value9);
    store<U32>(frame, 28, value11);
    store<U32>(frame, 24, value4);
    store<U32>(frame, 16, value12);
done65:;
    if (!(value8 & 255u)) goto done60;
    store<U64>(frame, 36, (load<U64>((value4 - 8u), 0u)));
    value38 = load<U64>(value11, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value38);
    value10 = value4;
    arg1 = value12;
    goto done63;
done64:;
    value5 = U32(load<U8>(arg1, 0));
    ++arg1;
    arg2 = value4;
    switch (value5) {
        case 0: goto done71;
        case 1: goto done61;
        case 2: goto done61;
        case 3: goto done61;
        case 4: goto done61;
        case 5: goto done70;
        default: goto done61;
    }
done71:;
    store<U32>(frame, 16, arg1);
    store<U64>(frame, 36, (load<U64>((value4 - 8u), 0u)));
    value38 = load<U64>(value11, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value38);
    store<U32>(frame, 28, value4);
    value10 = value4 + 8u;
    store<U32>(frame, 24, value10);
    value11 = value4;
    value4 = value10;
    goto done63;
done70:;
    store<U32>(frame, 16, arg1);
    store<U64>(frame, 36, (load<U64>((value4 - 8u), 0u)));
    value38 = load<U64>(value11, 0);
    store<U16>(frame, 52, 256u);
    store<U64>(frame, 44, value38);
done63:;
    value5 = 0u;
    value9 = 1u;
    value6 = load<U32>(frame, 76);
    value7 = value14;
    goto done54;
done62:;
    store<U32>(frame, 28, value11);
done61:;
    store<U32>(frame, 16, arg1);
    value8 = 1u;
    store<U16>(frame, 52, 1u);
    value3 = value5 - 1u;
    value16 = value16 + ((value3 & value5) << 1);
    store<U32>(frame, 32, value16);
    value10 = arg2 + (((value5 << 2) + 8u) & 2040u);
    store<U32>(frame, 24, value10);
    value7 = arg2 - 8u;
    value9 = 0u;
    value6 = load<U32>(frame, 76);
    value4 = value10;
    switch (value3) {
        case 0: goto done54;
        case 1: goto done72;
        case 2: goto done58;
        case 3: goto done59;
        default: goto repeat49;
    }
done72:;
    value4 = arg2 - 4u;
    value22 = load<F32>(value4, 0);
    value23 = value22 - value25;
    real0 = value23;
    value21 = load<F32>(arg2, 4);
    value24 = value21 - value25;
    real1 = value24;
    if (!U32((real0 * real1) <= 0.0f)) {
        if (!U32((value24 * (load<F32>(arg2, 12) - value25)) <= 0.0f)) goto done56;
    }
    real0 = load<F32>(value7, 0) - value26;
    value24 = load<F32>(arg2, 0) - value26;
    real1 = value24;
    if (!U32((real0 * real1) <= 0.0f)) {
        if (!U32((value24 * (load<F32>(arg2, 8) - value26)) <= 0.0f)) goto done56;
    }
    value5 = 0u;
    value3 = value6;
    real0 = (value22 - (value21 + value21)) + load<F32>(arg2, 12);
    value21 = value21 - value22;
    value9 = recordwriters589(real0, (value21 + value21), value23, (frame + 96u));
    if (S32(value9) <= 0) goto done57;
    do {
        value28 = load<F32>(value7, 0);
        value29 = load<F32>(arg2, 8);
        value23 = load<F32>(arg2, 0);
        value24 = load<F32>(((frame + 96u) + (value5 << 2)), 0u);
        real1 = (value28 + (value29 - (value23 + value23))) * value24;
        value27 = value23 - value28;
        if ((__builtin_fabsf((value26 - (((real1 + (value27 + value27)) * value24) + value28)))) <= 0.000244140625f) {
            if (value24 != 0.0f) goto done80;
            if (value23 != value28) goto done80;
            value21 = load<F32>(value4, 0);
            real0 = value21;
            if (real0 != load<F32>(arg2, 4)) goto done80;
            value22 = load<F32>(arg2, 12);
            goto done79;
        done80:;
            if (value24 != 1.0f) {
                value22 = load<F32>(arg2, 12);
                value21 = load<F32>(arg2, 4);
                goto done78;
            }
            value22 = load<F32>(arg2, 12);
            value21 = load<F32>(arg2, 4);
            if (value23 != value29) goto done78;
            if (value21 != value22) goto done78;
            value21 = load<F32>(value4, 0);
        done79:;
            value22 = value22 - value21;
            real0 = value29 - value28;
            goto done77;
        done78:;
            value28 = value21 - load<F32>(value4, 0);
            value21 = value28 + (((value22 - value21) - value28) * value24);
            value22 = value21 + value21;
            value21 = value27 + (((value29 - value23) - value27) * value24);
            real0 = value21 + value21;
        done77:;
            value21 = real0;
            if (S32(load<U32>(frame, 72)) > S32(value3)) {
                ++value3;
                store<U32>(frame, 76, value3);
                goto done82;
            }
            browserhooks506((frame + 64u), value3, 1u, 0u);
            value3 = load<U32>(frame, 76);
        done82:;
            if (!value3) goto done52;
            value8 = (load<U32>(frame, 68) + (value3 << 3)) - 8u;
            store<F32>(value8, 4, value22);
            store<F32>(value8, 0, value21);
        }
        ++value5;
        word1 = value5;
    } while (value9 != word1);
    goto done57;
done60:;
    arg1 = U32(load<U32>(frame, 76) != 0u);
    arg2 = load<U32>(frame, 68);
    if (arg2) {
        freeblock(arg2);
    }
    value3 = U32(U32(value15 != 0u) ^ arg1);
    goto done2;
done59:;
    value22 = load<F32>((arg2 - 4u), 0u);
    real0 = value22;
    value21 = load<F32>(arg2, 4);
    value23 = value21 - value25;
    real1 = value23;
    if (((real0 - value25) * real1) <= 0.0f) goto done85;
    real0 = value23;
    value23 = load<F32>(arg2, 12) - value25;
    real1 = value23;
    if ((real0 * real1) <= 0.0f) goto done85;
    if (!U32((value23 * (load<F32>(arg2, 20) - value25)) <= 0.0f)) goto done56;
done85:;
    real0 = load<F32>(value7, 0) - value26;
    value23 = load<F32>(arg2, 0) - value26;
    real1 = value23;
    if ((real0 * real1) <= 0.0f) goto done86;
    real0 = value23;
    value23 = load<F32>(arg2, 8) - value26;
    real1 = value23;
    if ((real0 * real1) <= 0.0f) goto done86;
    if (!U32((value23 * (load<F32>(arg2, 16) - value26)) <= 0.0f)) goto done56;
done86:;
    value4 = frame + 184u;
    value23 = load<F32>(arg2, 12);
    real3 = ((value21 - value23) * 3.0f) + (load<F32>(arg2, 20) - value22);
    value23 = value23 + ((value22 - value21) - value21);
    value9 = recordwriters589(real3, (value23 + value23), (value21 - value22), value4);
    recordwriters1169(value7, (frame + 96u), value4, value9);
    if (S32(value9) <= 0) goto done87;
    value21 = load<F32>(frame, 124);
    store<F32>(frame, 132, value21);
    store<F32>(frame, 116, value21);
    if (value9 != 2u) goto done87;
    value21 = load<F32>(frame, 148);
    store<F32>(frame, 156, value21);
    store<F32>(frame, 140, value21);
done87:;
    value5 = 0u;
    value3 = value6;
    if (S32(value9) < 0) goto done57;
    do {
        arg2 = value5;
        value4 = (frame + 96u) + (arg2 * 24u);
        value24 = load<F32>(value4, 28) - value25;
        value29 = load<F32>(value4, 20);
        value27 = load<F32>(value4, 12);
        value28 = load<F32>(value4, 4) - value25;
        real0 = value28;
        if (real0 < 0.0f) {
            value23 = 0.0f;
            value22 = 1.0f;
            if (!U32(value24 < 0.0f)) goto done91;
            goto done89;
        }
        value21 = 0.0f;
        if (!U32(value28 > 0.0f)) goto done90;
        value22 = 0.0f;
        value23 = 1.0f;
        if (value24 > 0.0f) goto done89;
    done91:;
        real0 = value24;
        value24 = value29 - value25;
        value31 = real0 - value24;
        value29 = value27 - value25;
        value30 = value24 - value29;
        value33 = value29 - value28;
        do {
            value21 = (value22 + value23) * 0.5f;
            value27 = (value30 * value21) + value29;
            real0 = ((((value31 * value21) + value24) - value27) * value21) + value27;
            real1 = value27;
            value27 = (value33 * value21) + value28;
            value27 = ((real1 - value27) * value21) + value27;
            value27 = ((real0 - value27) * value21) + value27;
            real0 = value27;
            if (real0 == 0.0f) goto done90;
            value5 = value27 < 0.0f;
            value22 = value5 ? value22 : value21;
            real0 = value22;
            value23 = value5 ? value21 : value23;
            real1 = value23;
        } while (!U32((__builtin_fabsf((real0 - real1))) <= 1.52587890625e-05f));
        value21 = (value23 + value22) * 0.5f;
    done90:;
        value22 = load<F32>(value4, 8);
        value24 = load<F32>(value4, 16);
        real1 = ((value22 - value24) * 3.0f) + load<F32>(value4, 24);
        value23 = load<F32>(value4, 0);
        real1 = (((((real1 - value23) * value21) + ((value23 + ((value24 - value22) - value22)) * 3.0f)) * value21) + ((value22 - value23) * 3.0f)) * value21;
        if (!U32((__builtin_fabsf((value26 - (real1 + value23)))) <= 0.000244140625f)) goto done89;
        recordwriters1401(value4, value21, 0u, (frame + 184u));
        if (S32(load<U32>(frame, 72)) > S32(value3)) {
            ++value3;
            store<U32>(frame, 76, value3);
            goto done94;
        }
        browserhooks506((frame + 64u), value3, 1u, 0u);
        value3 = load<U32>(frame, 76);
    done94:;
        if (!value3) goto done52;
        word0 = (load<U32>(frame, 68) + (value3 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(frame, 184));
    done89:;
        value5 = arg2 + 1u;
    } while (arg2 != value9);
    goto done57;
done58:;
    value23 = load<F32>(value16, 0);
    value4 = arg2 - 4u;
    value21 = load<F32>(value4, 0);
    value24 = value21 - value25;
    real0 = value24;
    value22 = load<F32>(arg2, 4);
    value28 = value22 - value25;
    real1 = value28;
    if (!U32((real0 * real1) <= 0.0f)) {
        if (!U32((value28 * (load<F32>(arg2, 12) - value25)) <= 0.0f)) goto done56;
    }
    real0 = load<F32>(value7, 0) - value26;
    value28 = load<F32>(arg2, 0) - value26;
    real1 = value28;
    if (!U32((real0 * real1) <= 0.0f)) {
        if (!U32((value28 * (load<F32>(arg2, 8) - value26)) <= 0.0f)) goto done56;
    }
    value3 = value6;
    value22 = value25 + ((value22 * value23) + (value23 * value34));
    real0 = (value21 - (value22 + value22)) + load<F32>(arg2, 12);
    value21 = value22 - value21;
    value9 = recordwriters589(real0, (value21 + value21), value24, (frame + 96u));
    if (S32(value9) <= 0) goto done57;
    value21 = value23 - value23;
    value28 = U32(value23 > 0.0f) ? (U32(value21 == value21) ? value23 : 1.0f) : 1.0f;
    value21 = value23 + -1.0f;
    value33 = value21 + value21;
    value32 = -value33;
    value5 = 0u;
    do {
        value24 = load<F32>(value7, 0);
        value29 = load<F32>(arg2, 8);
        value27 = load<F32>(arg2, 0);
        value22 = value23 * value27;
        value21 = load<F32>(((frame + 96u) + (value5 << 2)), 0u);
        real1 = (value24 + (value29 - (value22 + value22))) * value21;
        value22 = value22 - value24;
        real0 = __builtin_fabsf((value26 - ((((real1 + (value22 + value22)) * value21) + value24) / ((((value32 * value21) + value33) * value21) + 1.0f))));
        if (real0 <= 0.000244140625f) {
            value31 = load<F32>(arg2, 12);
            value30 = load<F32>(arg2, 4);
            value22 = load<F32>(value4, 0);
            if (value21 != 0.0f) goto done103;
            if (value24 != value27) goto done103;
            if (!(value22 == value30)) {
            done103:;
                if (value21 != 1.0f) goto done101;
                if (value27 != value29) goto done101;
                if (value30 != value31) goto done101;
            }
            value22 = value31 - value22;
            real0 = value29 - value24;
            goto done100;
        done101:;
            value30 = (value30 - value22) * value28;
            value22 = value31 - value22;
            value22 = value30 + (((((value28 * value22) - value22) * value21) + ((value22 - value30) - value30)) * value21);
            value27 = (value27 - value24) * value28;
            value24 = value29 - value24;
            real0 = value27 + (((((value24 * value28) - value24) * value21) + ((value24 - value27) - value27)) * value21);
        done100:;
            value21 = real0;
            if (S32(load<U32>(frame, 72)) > S32(value3)) {
                ++value3;
                store<U32>(frame, 76, value3);
                goto done104;
            }
            browserhooks506((frame + 64u), value3, 1u, 0u);
            value3 = load<U32>(frame, 76);
        done104:;
            if (!value3) goto done52;
            value8 = (load<U32>(frame, 68) + (value3 << 3)) - 8u;
            store<F32>(value8, 4, value22);
            store<F32>(value8, 0, value21);
        }
        ++value5;
        word0 = value5;
    } while (word0 != value9);
done57:;
    value8 = 1u;
    word0 = 0u;
    goto done55;
done56:;
    value3 = value6;
    word0 = 0u;
done55:;
    value9 = word0;
    value4 = value10;
    goto done53;
done54:;
    value21 = load<F32>(value7, 4);
    real0 = value21;
    value23 = load<F32>(value7, 12);
    real1 = value23;
    if (!U32(((real0 - value25) * (real1 - value25)) <= 0.0f)) goto done106;
    value22 = load<F32>(value7, 0);
    real0 = value22;
    value24 = load<F32>(value7, 8);
    real1 = value24;
    if (!U32(((real0 - value26) * (real1 - value26)) <= 0.0f)) goto done106;
    value23 = value23 - value21;
    real1 = value25 - value21;
    value21 = value24 - value22;
    if (!U32((__builtin_fabsf(((value23 * (value26 - value22)) - (real1 * value21)))) <= 0.000244140625f)) goto done106;
    if (S32(load<U32>(frame, 72)) > S32(value6)) {
        value3 = value6 + 1u;
        store<U32>(frame, 76, value3);
        goto done107;
    }
    browserhooks506((frame + 64u), value6, 1u, 0u);
    value3 = load<U32>(frame, 76);
done107:;
    if (!value3) goto done52;
    arg2 = (load<U32>(frame, 68) + (value3 << 3)) - 8u;
    store<F32>(arg2, 4, value23);
    store<F32>(arg2, 0, value21);
    value8 = value5;
    goto done53;
done106:;
    value3 = value6;
    value8 = value5;
done53:;
    if (S32(value3) <= S32(value6)) goto repeat49;
    if (S32(value3) <= 0) goto done52;
    value6 = load<U32>(frame, 68);
    arg2 = value3 - 1u;
    value5 = value6 + (arg2 << 3);
    value21 = load<F32>(value5, 0);
    real0 = value21;
    value22 = load<F32>(value5, 4);
    real1 = value22;
    if (!((__builtin_fabsf(((real0 * value21) + (real1 * value22)))) <= 0.000244140625f)) {
        value5 = 0u;
        if (value3 <= 1u) goto repeat49;
        do {
            if (value3 == value5) goto done52;
            value7 = value6 + (value5 << 3);
            value23 = load<F32>(value7, 0);
            real0 = value23;
            value24 = load<F32>(value7, 4);
            real2 = value24;
            if (!U32((__builtin_fabsf(((real0 * value22) - (value21 * real2)))) <= 0.000244140625f)) goto done110;
            if ((value21 * value23) > 0.0f) goto done110;
            if ((value22 * value24) > 0.0f) goto done110;
            browserhooks1902((frame + 64u), arg2);
            value3 = load<U32>(frame, 76);
            word0 = value3;
            if (S32(word0) <= 0) goto done50;
            arg2 = value3 - 1u;
            if (value5 != arg2) {
                value7 = load<U32>(frame, 68);
                value6 = load<U32>(frame, 64);
                word0 = buffers447((value7 + (value6 * value5)), (value7 + (arg2 * value6)), value6);
            }
            if (S32(arg2) > S32(load<U32>(frame, 72))) {
                value5 = 2147483647u;
                if (arg2 <= 2147483642u) {
                    value6 = ((value3 + 3u) >> 2) + 4u;
                    value5 = U32(U32((2147483648u - value3) > value6) ? (value6 + arg2) : 2147483647u);
                }
                value6 = load<U32>(frame, 64);
                value5 = U32(value6 == 1u) ? ((value5 + 15u) & 4294967280u) : value5;
                store<U32>(frame, 72, value5);
                if ((U32(((U64(value6) * U64(value5)) >> (32ull & 63))))) goto done48;
                value3 = load<U32>(frame, 68);
                value6 = value5 * value6;
                if (!value6) {
                    value5 = 0u;
                    if (!value3) goto done114;
                    freeblock(value3);
                    goto done114;
                }
                value5 = owners778(value3, value6);
                word0 = value5;
                if (!word0) goto done47;
            done114:;
                store<U32>(frame, 68, value5);
            }
            store<U32>(frame, 76, arg2);
            goto repeat49;
        done110:;
            ++value5;
            word1 = value5;
        } while (arg2 != word1);
        goto repeat49;
    done52:;
        __builtin_trap();
    }
    browserhooks1902((frame + 64u), arg2);
    goto repeat49;
done50:;
    recordwriters1396();
    __builtin_trap();
done48:;
    store<U32>(frame, 8, 414133u);
    store<U32>(frame, 4, 88u);
    store<U32>(frame, 0, 388791u);
    recordwriters634(428047u, frame);
    __builtin_trap();
done47:;
    abortapp();
    __builtin_trap();
done2:;
    clientmem::popframe(frame, 192);
    return value3;
}

// 原函式 964
U32 browserhooks964(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    value2 = load<U32>(4612508u, 0);
    value3 = (input + 3u) & 4294967292u;
    value1 = value2 + value3;
    input = 4294967295u;
    if (U32(value1 <= value2) ? value3 : 0u) goto done2;
    if (value1 > (U32(__builtin_wasm_memory_size(0)) << 16)) {
        if (!browsercall11(value1)) goto done2;
    }
    store<U32>(4612508u, 0, value1);
    input = value2;
done2:;
    return input;
}

// 原函式 967
U32 browserhooks967(U32 input) {
    U32 frame = 0, value2 = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 443460u);
    value2 = load<U32>(input, 628);
    if (value2 != 4294967295u) {
        store<U32>(frame, 0, value2);
        word0 = browserint(4621882u, 303300u, frame);
        store<U32>(input, 628, 4294967295u);
    }
    textview{input, 784}.release();
    textview{input, 736}.release();
    textview{input, 688}.release();
    textview{input, 656}.release();
    input = owners370(input);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 971
void browserhooks971(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(arg1, 8);
    value4 = value3 + 1u;
    word0 = value4;
    if (word0 > load<U32>(arg1, 4)) goto done3;
    word0 = load<U32>(arg1, 0) + value3;
    value3 = U32(load<U8>(word0, 0));
    value2 = load<U32>(arg1, 12);
    value6 = value2 + 1u;
    store<U32>(arg1, 12, value6);
    value3 = value3 & (1u << (value2 & 31));
    if (value6 == 8u) {
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 12, 0u);
        if ((value3 & 255u)) goto done4;
        goto done3;
    }
    if (!(value3 & 255u)) goto done3;
done4:;
    if (!load<U8>(arg2, 12)) goto done6;
    textview{arg2}.release();
done6:;
    store<U64>(arg2, 0, 0ull);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, 0u);
    if (!load<U32>(arg1, 12)) {
        value6 = load<U32>(arg1, 8);
        goto done7;
    }
    store<U32>(arg1, 12, 0u);
    value6 = load<U32>(arg1, 8) + 1u;
    store<U32>(arg1, 8, value6);
done7:;
    value8 = load<U32>(arg1, 0);
    value2 = value8 + value6;
    value3 = value2;
    word0 = value3;
    value9 = load<U32>(arg1, 4);
    if (value6 >= value9) goto done9;
    value7 = value8 + value9;
    value4 = value6;
    value3 = value2;
    do {
        value10 = value4 + 1u;
        store<U32>(arg1, 8, value10);
        if (!U32(load<U8>((value4 + value8), 0u))) goto done9;
        ++value3;
        value4 = value10;
        word0 = value4;
    } while (word0 != value9);
    value3 = value7;
done9:;
    value4 = value3 - value2;
    word0 = value4;
    if (word0 < 4294967280u) {
        if (value4 <= 10u) {
            store<U8>(frame, 11, value4);
            arg1 = frame;
            goto done12;
        }
        value7 = (value4 + 16u) & 4294967280u;
        arg1 = newblock(value7);
        store<U32>(frame, 8, (value7 | 2147483648u));
        store<U32>(frame, 0, arg1);
        store<U32>(frame, 4, value4);
    done12:;
        if (value2 == value3) goto done14;
        value7 = (value3 - (value6 + value8)) & 7u;
        if (value7) {
            value4 = 0u;
            do {
                store<U8>(arg1, 0, U32(load<U8>(value2, 0)));
                ++arg1;
                ++value2;
                ++value4;
                word0 = value4;
            } while (word0 != value7);
        }
        if ((((value6 ^ 4294967295u) + value3) - value8) < 7u) goto done14;
        do {
            store<U8>(arg1, 0, U32(load<U8>(value2, 0)));
            store<U8>(arg1, 1, U32(load<U8>(value2, 1)));
            store<U8>(arg1, 2, U32(load<U8>(value2, 2)));
            store<U8>(arg1, 3, U32(load<U8>(value2, 3)));
            store<U8>(arg1, 4, U32(load<U8>(value2, 4)));
            store<U8>(arg1, 5, U32(load<U8>(value2, 5)));
            store<U8>(arg1, 6, U32(load<U8>(value2, 6)));
            store<U8>(arg1, 7, U32(load<U8>(value2, 7)));
            arg1 = arg1 + 8u;
            value2 = value2 + 8u;
            word0 = value2;
        } while (word0 != value3);
    done14:;
        store<U8>(arg1, 0, 0u);
        textview{arg2}.release();
        store<U64>(arg2, 0, load<U64>(frame, 0));
        store<U32>(arg2, 8, load<U32>(frame, 8));
        goto done2;
    }
    abortapp();
    __builtin_trap();
done3:;
    if (!load<U8>(arg2, 12)) goto done2;
    textview{arg2}.release();
    store<U8>(arg2, 12, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 973
void browserhooks973(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(16);
    if (load<U8>((input + 1608u), 0u)) {
        store<U32>((input + 1592u), 0u, 0u);
        freeblock((load<U32>((input + 1600u), 0u)));
    }
    value1 = load<U8>((input + 1568u), 0u);
    if (value1 != 255u) {
        word0 = frame + 8u;
        word1 = input + 1548u;
        word2 = load<U32>(((value1 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(input, 1568, 255u);
    browserhooks1242((input + 1216u));
    browserhooks1242((input + 888u));
    browserhooks1242((input + 560u));
    browserhooks1242((input + 232u));
    value3 = load<U32>(input, 228);
    if (value3 != 4294967295u) {
        value1 = load<U32>(input, 200);
        if (value1) {
            store<U32>(value1, 196, load<U32>(input, 196));
            goto done5;
        }
        if (load<U32>(clientmem::activehead, 0) != input) goto done5;
        store<U32>(clientmem::activehead, 0, load<U32>(input, 196));
    done5:;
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
    if (!(load<U32>(clientmem::activehead, 0) != input)) {
    done9:;
        abortapp();
        __builtin_trap();
    }
    clientmem::popframe(frame, 16);
}

// 原函式 983
U32 browserhooks983(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value13 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 value14 = 0, value15 = 0, word0, word1, word2;
    store<U8>(arg1, 0, 0u);
    word0 = arg1;
    value2 = load<U8>(arg2, 0);
    if (!value2) goto branch2;
    value9 = arg2 + 4u;
    value14 = value9 + (value2 * 4996u);
    value10 = arg1 + 4u;
repeat3:;
    store<U8>(value10, 0, 0u);
    value5 = value9 + 4u;
    word1 = value10;
    value2 = load<U8>(value9, 0);
    if (value2) {
        value13 = value5 + (value2 * 456u);
        value4 = value10 + 4u;
        value2 = value5;
        do {
            value3 = value4;
            store<U32>(value3, 32, load<U32>(value2, 32));
            store<U64>(value3, 24, load<U64>(value2, 24));
            store<U64>(value3, 16, load<U64>(value2, 16));
            store<U64>(value3, 8, load<U64>(value2, 8));
            value4 = U32(load<U8>(value2, 36));
            store<U32>(value3, 48, 0u);
            value7 = value3 + 40u;
            store<U64>(value7, 0, 0ull);
            store<U8>(value3, 36, value4);
            value11 = value2 + 40u;
            value6 = load<U32>(value11, 0);
            store<U32>(value3, 40, value6);
            value8 = load<U32>(value2, 48);
            store<U32>(value3, 48, value8);
            value4 = load<U32>(value2, 44);
            store<U32>(value3, 44, value4);
            if (value8) {
                store<U32>(value8, 4, value7);
                value4 = load<U32>(value3, 44);
            }
            if (value4) {
                store<U32>(value4, 8, value7);
            }
            if (!value6) goto done8;
            if (value11 == load<U32>(value6, 4)) {
                store<U32>(value6, 4, value7);
            }
            if (load<U32>(value6, 8) != value11) goto done8;
            store<U32>(value6, 8, value7);
        done8:;
            value4 = value3 + 456u;
            store<U32>(value2, 48, 0u);
            store<U64>(value2, 40, 0ull);
            store<U8>(value3, 68, U32(load<U8>(value2, 68)));
            store<U64>(value3, 60, load<U64>(value2, 60));
            store<U64>(value3, 52, load<U64>(value2, 52));
            store<U32>(value3, 80, load<U32>(value2, 80));
            store<U64>(value3, 72, load<U64>(value2, 72));
            store<U32>(value2, 80, 0u);
            store<U64>(value2, 72, 0ull);
            store<U64>(value3, 92, load<U64>(value2, 92));
            store<U64>(value3, 84, load<U64>(value2, 84));
            store<U64>(value3, 100, load<U64>(value2, 100));
            store<U32>(value3, 108, load<U32>(value2, 108));
            store<U64>(value3, 112, load<U64>(value2, 112));
            store<U64>(value3, 120, load<U64>(value2, 120));
            store<U8>(value3, 128, U32(load<U8>(value2, 128)));
            store<U64>(value3, 132, load<U64>(value2, 132));
            store<U32>(value3, 140, load<U32>(value2, 140));
            store<U32>(value2, 140, 0u);
            store<U64>(value2, 132, 0ull);
            store<U64>(value3, 152, load<U64>(value2, 152));
            store<U64>(value3, 144, load<U64>(value2, 144));
            store<F32>(value3, 160, load<F32>(value2, 160));
            store<U8>(value3, 180, U32(load<U8>(value2, 180)));
            store<U64>(value3, 172, load<U64>(value2, 172));
            store<U64>(value3, 164, load<U64>(value2, 164));
            store<U32>(value3, 192, load<U32>(value2, 192));
            store<U64>(value3, 184, load<U64>(value2, 184));
            store<U64>(value2, 184, 0ull);
            store<U32>(value2, 192, 0u);
            store<U64>(value3, 204, load<U64>(value2, 204));
            store<U64>(value3, 196, load<U64>(value2, 196));
            store<F32>(value3, 212, load<F32>(value2, 212));
            value6 = load<U32>(value2, 216);
            store<U32>(value2, 216, 0u);
            store<U32>(value3, 216, value6);
            store<U64>(value3, 220, load<U64>(value2, 220));
            store<U64>(value3, 228, load<U64>(value2, 228));
            store<U64>(value3, 236, load<U64>(value2, 236));
            store<U64>(value3, 241, load<U64>(value2, 241));
            store<U32>(value3, 260, 0u);
            store<U64>(value3, 252, 0ull);
            store<U32>(value3, 252, load<U32>(value2, 252));
            store<U32>(value3, 256, load<U32>(value2, 256));
            store<U32>(value3, 260, load<U32>(value2, 260));
            store<U32>(value2, 260, 0u);
            store<U64>(value2, 252, 0ull);
            store<U16>(value3, 280, U32(load<U16>(value2, 280)));
            store<U64>(value3, 272, load<U64>(value2, 272));
            store<U64>(value3, 264, load<U64>(value2, 264));
            store<U8>(value3, 308, U32(load<U8>(value2, 308)));
            store<U64>(value3, 300, load<U64>(value2, 300));
            store<U64>(value3, 292, load<U64>(value2, 292));
            store<U32>(value3, 320, load<U32>(value2, 320));
            store<U64>(value3, 312, load<U64>(value2, 312));
            store<U64>(value2, 312, 0ull);
            store<U32>(value2, 320, 0u);
            store<U64>(value3, 332, load<U64>(value2, 332));
            store<U64>(value3, 324, load<U64>(value2, 324));
            store<U32>(value3, 344, load<U32>(value2, 344));
            word2 = copymemory((value3 + 348u), (value2 + 348u), 108u);
            value2 = value2 + 456u;
            word2 = value2;
        } while (word2 != value13);
        word2 = load<U8>(value9, 0);
        goto done4;
    }
    word2 = 0u;
done4:;
    store<U8>(word1, 0, word2);
    value2 = load<U8>(value9, 0);
    if (value2) {
        value13 = value5 + (value2 * 456u);
        do {
            textview{value5, 312}.release();
            value4 = load<U32>(value5, 260);
            value2 = load<U32>(value5, 252);
            if (value2) {
                value15 = value4 + (value2 * 240u);
            repeat15:;
                value11 = load<U32>(value4, 228);
                if (value11 != 4294967295u) {
                    value2 = load<U32>(value4, 200);
                    if (value2) {
                        store<U32>(value2, 196, load<U32>(value4, 196));
                        goto done17;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value4) goto done17;
                    store<U32>(clientmem::activehead, 0, load<U32>(value4, 196));
                done17:;
                    value3 = load<U32>(value4, 196);
                    if (value3) {
                        store<U32>(value3, 200, value2);
                    }
                    store<U64>(value4, 196, 0ull);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    value2 = clientstate::commandcapacity::get();
                    word1 = value2;
                    value7 = clientstate::commandbytes::get();
                    value6 = value7 + 1u;
                    if (word1 >= value6) {
                        value2 = clientstate::commanddata::get();
                        goto done21;
                    }
                    value2 = value2 ? (value2 << 1) : 64u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value6);
                    value8 = clientstate::commanddata::get();
                    value2 = allocblock(value3);
                    copydest = copymemory(value2, value8, value7);
                    freeblock(value8);
                    clientstate::commanddata::set(copydest);
                    clientstate::commandcapacity::set(value3);
                done21:;
                    store<U8>((value2 + value7), 0u, 1u);
                    clientstate::commandbytes::set(value6);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    value2 = clientstate::commandcapacity::get();
                    word1 = value2;
                    value7 = value7 + 5u;
                    if (word1 >= value7) {
                        value2 = clientstate::commanddata::get();
                        goto done25;
                    }
                    value2 = value2 ? (value2 << 1) : 64u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value7);
                    value8 = clientstate::commanddata::get();
                    value2 = allocblock(value3);
                    copydest2 = copymemory(value2, value8, value6);
                    freeblock(value8);
                    clientstate::commanddata::set(copydest2);
                    clientstate::commandcapacity::set(value3);
                done25:;
                    store<U32>((value2 + value6), 0u, value11);
                    clientstate::commandbytes::set(value7);
                    value2 = clientstate::canvasfreecapacity::get();
                    word1 = value2;
                    value6 = clientstate::canvasfreecount::get();
                    value7 = value6 + 1u;
                    if (word1 >= value7) {
                        value2 = clientstate::canvasfreeids::get();
                        goto done28;
                    }
                    value2 = value2 ? (value2 << 1) : 16u;
                    do {
                        value3 = value2;
                        value2 = value3 << 1;
                    } while (value3 < value7);
                    value8 = clientstate::canvasfreeids::get();
                    value2 = allocblock((value3 << 2));
                    copydest3 = copymemory(value2, value8, (value6 << 2));
                    freeblock(value8);
                    clientstate::canvasfreeids::set(copydest3);
                    clientstate::canvasfreecapacity::set(value3);
                done28:;
                    store<U32>((value2 + (value6 << 2)), 0u, value11);
                    clientstate::canvasfreecount::set(value7);
                    store<U32>(value4, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value4, 196)) goto done31;
                if (load<U32>(value4, 200)) goto done31;
                if (load<U32>(clientmem::activehead, 0) == value4) goto done31;
                value4 = value4 + 240u;
                if (!(value4 == value15)) {
                    goto repeat15;
                done31:;
                    abortapp();
                    __builtin_trap();
                }
                value4 = load<U32>(value5, 260);
            }
            store<U32>(value5, 252, 0u);
            freeblock(value4);
            value2 = load<U32>(value5, 216);
            store<U32>(value5, 216, 0u);
            if (value2) {
                word1 = value2;
                word2 = load<U32>(value2, 0);
                word2 = load<U32>(word2, 4);
                reinterpret_cast<void(*)(U32)>(word2)(word1);
            }
            textview{value5, 184}.release();
            textview{value5, 132}.release();
            textview{value5, 72}.release();
            value3 = load<U32>(value5, 40);
            if (value3) {
                store<U32>(value3, 0, (load<U32>(value3, 0) - 1u));
                value2 = load<U32>(value5, 48);
                value4 = load<U32>(value5, 44);
                if (value4) {
                    store<U32>(value4, 8, value2);
                    value2 = load<U32>(value5, 48);
                    goto done37;
                }
                store<U32>(value3, 4, value2);
            done37:;
                store<U32>((value2 ? (value2 + 4u) : (value3 + 8u)), 0u, value4);
                store<U32>(value5, 48, 0u);
                store<U64>(value5, 40, 0ull);
            }
            value5 = value5 + 456u;
            word1 = value5;
        } while (word1 != value13);
    }
    store<U8>(value9, 0, 0u);
    store<U32>(value10, 4564, load<U32>(value9, 4564));
    word1 = copymemory((value10 + 4568u), (value9 + 4568u), 428u);
    value10 = value10 + 4996u;
    value9 = value9 + 4996u;
    if (value9 != value14) goto repeat3;
    word1 = load<U8>(arg2, 0);
    goto done2;
branch2:;
    word1 = 0u;
done2:;
    store<U8>(word0, 0, word1);
    browserhooks785(arg2);
    store<U32>(arg1, 39972, load<U32>(arg2, 39972));
    word0 = copymemory((arg1 + 39976u), (arg2 + 39976u), 348u);
    return arg1;
}

// 原函式 984
void browserhooks984(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    value2 = U32((arg2 >> (32ull & 63)));
    if (value2) {
        if (value2 >= 268435456u) goto done5;
        value3 = U32(arg2);
        value4 = value2 << 4;
        value2 = value3 + value4;
        value4 = newblock(value4);
        value5 = value4;
        word0 = value5;
        do {
            value5 = browserhooks450(value5, value3) + 16u;
            value3 = value3 + 16u;
            word0 = value3;
        } while (word0 != value2);
    }
    store<U32>(arg1, 0, 4u);
    value2 = newblock(12u);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    if (!(value4 == value5)) {
        value3 = value5 - value4;
        if (S32(value3) < 0) goto done5;
        value6 = newblock(value3);
        store<U32>(value2, 0, value6);
        store<U32>(value2, 8, (value6 + (U32(S32(value3) >> (4 & 31)) << 4)));
        value3 = value4;
        do {
            value6 = browserhooks450(value6, value3) + 16u;
            value3 = value3 + 16u;
            word0 = value3;
        } while (word0 != value5);
        store<U32>(value2, 4, value6);
        store<U32>(arg1, 8, value2);
        if (!value4) goto done2;
        do {
            value5 = owners420((value5 - 16u));
            word0 = value5;
        } while (word0 != value4);
        goto done3;
    done5:;
        abortapp();
        __builtin_trap();
    }
    store<U32>(arg1, 8, value2);
    if (!value5) goto done2;
done3:;
    freeblock(value4);
done2:;
}

// 原函式 1029
void browserhooks1029(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1;
    U64 value6 = 0, wide0;
    F64 value7 = 0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    value4 = load<U32>(arg1, 260);
    word0 = value4;
    value6 = U64(S32(value4)) + U64(S32(arg2));
    value6 = U32(S64(value6) < S64(2147483647ull)) ? value6 : 2147483647ull;
    value6 = U32(S64(value6) > S64(18446744071562067969ull)) ? value6 : 18446744071562067969ull;
    arg2 = U32(value6);
    if (S32(word0) >= S32(arg2)) goto done6;
    if (S32((load<U32>(arg1, 264) >> 1)) >= S32(arg2)) goto done6;
    if (S32(arg2) >= 536870912) goto done5;
    if (S64(value6) >= S64(536870912ull)) goto done4;
    if (S32(arg2) > 0) {
        value7 = F64(S32(arg2)) * 1.5;
        magnitude = __builtin_fabs(value7);
        if (magnitude < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value7);
            goto done9;
        }
        wide0 = 9223372036854775808ull;
    done9:;
        word0 = U32(S64(wide0) < S64(536870903ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 536870911u;
        goto done8;
    }
    word0 = arg2;
done8:;
    arg2 = word0 << 3;
    if (!arg2) {
        arg2 = 0u;
        goto done7;
    }
    value4 = U32(arg2 > 32768u) ? 4095u : 7u;
    word1 = value4;
    value4 = value4 ^ 4294967295u;
    value5 = U32(arg2 > value4) ? arg2 : ((word1 + arg2) & value4);
    arg2 = allocblock(value5);
    if ((arg2 ? 0u : value5)) goto done3;
    if (!arg2) goto done2;
    value4 = load<U32>(arg1, 260);
done7:;
    value4 = value4 << 3;
    if (value4) {
        word1 = load<U32>(arg1, 256);
        word0 = copymemory(arg2, word1, value4);
    }
    if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done13;
    value4 = load<U32>(arg1, 256);
    if (!value4) goto done13;
    freeblock(value4);
done13:;
    store<U32>(arg1, 256, arg2);
    store<U32>(arg1, 264, ((value5 >> 2) | 1u));
done6:;
    value4 = load<U32>(arg1, 304);
    word0 = value4;
    value6 = U64(S32(value4)) + U64(S32(arg3));
    value6 = U32(S64(value6) < S64(2147483647ull)) ? value6 : 2147483647ull;
    arg2 = U32(U64(U32(S64(value6) > S64(18446744071562067969ull)) ? value6 : 18446744071562067969ull));
    if (S32(word0) >= S32(arg2)) goto done14;
    if (S32((load<U32>(arg1, 308) >> 1)) >= S32(arg2)) goto done14;
    if (S32(arg2) > 0) {
        value7 = F64(S32(arg2)) * 1.5;
        magnitude2 = __builtin_fabs(value7);
        if (magnitude2 < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value7);
            goto done19;
        }
        wide0 = 9223372036854775808ull;
    done19:;
        value6 = wide0;
        arg2 = 2147483647u;
        if (S64(value6) > S64(2147483638ull)) goto done17;
        arg2 = (U32(value6) + 7u) & 4294967288u;
    }
    if (!arg2) {
        arg3 = 0u;
        arg2 = 0u;
        goto done15;
    }
    word0 = 7u;
    if (!(arg2 < 32769u)) {
    done17:;
        word0 = 4095u;
    }
    value4 = word0;
    arg3 = value4 ^ 4294967295u;
    arg2 = U32(arg2 > arg3) ? arg2 : (arg3 & (arg2 + value4));
    arg3 = allocblock(arg2);
    if ((arg3 ? 0u : arg2)) goto done3;
    if (!arg3) goto done2;
    value4 = load<U32>(arg1, 304);
done15:;
    if (value4) {
        word1 = load<U32>(arg1, 300);
        word0 = copymemory(arg3, word1, value4);
    }
    if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done23;
    value4 = load<U32>(arg1, 300);
    if (!value4) goto done23;
    freeblock(value4);
done23:;
    store<U32>(arg1, 300, arg3);
    store<U32>(arg1, 308, U32(U32(U32(U32(arg2 < 2147483647u) ? arg2 : 2147483647u) << 1) | 1u));
done14:;
    value4 = load<U32>(arg1, 380);
    word0 = value4;
    value6 = U64(S32(value4)) + U64(S32(arg4));
    value6 = U32(S64(value6) < S64(2147483647ull)) ? value6 : 2147483647ull;
    value6 = U32(S64(value6) > S64(18446744071562067969ull)) ? value6 : 18446744071562067969ull;
    arg2 = U32(value6);
    if (S32(word0) >= S32(arg2)) goto done24;
    if (S32((load<U32>(arg1, 384) >> 1)) >= S32(arg2)) goto done24;
    if (S32(arg2) >= 1073741824) goto done5;
    if (S64(value6) >= S64(1073741824ull)) goto done4;
    arg3 = 1u;
    if (S32(arg2) > 0) {
        value7 = F64(S32(arg2)) * 1.5;
        magnitude3 = __builtin_fabs(value7);
        if (magnitude3 < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value7);
            goto done27;
        }
        wide0 = 9223372036854775808ull;
    done27:;
        word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
        goto done26;
    }
    word0 = arg2;
done26:;
    arg2 = word0 << 2;
    if (!arg2) {
        arg2 = 0u;
        goto done25;
    }
    arg3 = U32(arg2 > 32768u) ? 4095u : 7u;
    word1 = arg3;
    arg3 = arg3 ^ 4294967295u;
    arg3 = U32(arg2 > arg3) ? arg2 : ((word1 + arg2) & arg3);
    arg2 = allocblock(arg3);
    if ((arg2 ? 0u : arg3)) goto done3;
    if (!arg2) goto done2;
    arg3 = (arg3 >> 1) | 1u;
    value4 = load<U32>(arg1, 380);
done25:;
    arg4 = value4 << 2;
    if (arg4) {
        word1 = load<U32>(arg1, 376);
        word0 = copymemory(arg2, word1, arg4);
    }
    if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done31;
    arg4 = load<U32>(arg1, 376);
    if (!arg4) goto done31;
    freeblock(arg4);
done31:;
    store<U32>(arg1, 384, arg3);
    store<U32>(arg1, 376, arg2);
done24:;
    return;
done5:;
    recordwriters593();
    __builtin_trap();
done4:;
    recordwriters1172();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1050
void browserhooks1050(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2, word3;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(5733048u, 0)) goto done2;
    value5 = load<F32>(5732924u, 0);
    value6 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    value3 = load<F32>(5732928u, 0);
    value4 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value8 + -6.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -6.0f), 0.0f)));
    value9 = __builtin_wasm_max_f32((value7 - value3), 0.0f);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value9 + -6.0f), 0.0f)));
    value10 = __builtin_wasm_max_f32((value6 - value3), 0.0f);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value10 + -6.0f), 0.0f)));
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775560u, 0, arg2);
done3:;
    if (!(arg2 & 255u)) {
        arg2 = 5728000u;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    arg2 = 5732252u;
done5:;
    word0 = frame + 24u;
    word1 = arg2;
    word2 = frame + 8u;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<F32>(5733020u, 0, value9);
    store<F32>(5733016u, 0, value8);
    store<F32>(5733012u, 0, value10);
    store<F32>(5733008u, 0, value4);
    store<F32>(5733004u, 0, value3);
    store<F32>(5733000u, 0, value5);
    store<F32>(5732996u, 0, value3);
    store<F32>(5732992u, 0, value5);
    store<F32>(5732988u, 0, value3);
    store<F32>(5732984u, 0, value5);
    store<F32>(5732980u, 0, value7);
    store<F32>(5732976u, 0, value8);
    store<F32>(5732972u, 0, value6);
    store<F32>(5732968u, 0, value4);
    value8 = load<F32>(frame, 44) + 6.0f;
    store<F32>(5733044u, 0, value8);
    value4 = load<F32>(frame, 40) + 6.0f;
    store<F32>(5733040u, 0, value4);
    value9 = load<F32>(frame, 36) + 6.0f;
    store<F32>(5733036u, 0, value9);
    value6 = load<F32>(frame, 32) + 6.0f;
    store<F32>(5733032u, 0, value6);
    value10 = load<F32>(frame, 28) + 6.0f;
    store<F32>(5733028u, 0, value10);
    value7 = load<F32>(frame, 24) + 6.0f;
    store<F32>(5733024u, 0, value7);
    value3 = value3 + 0.0f;
    store<F32>(5732964u, 0, (value3 + value8));
    store<F32>(5732956u, 0, (value3 + value9));
    store<F32>(5732948u, 0, (value3 + value10));
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(5732960u, 0, (U32(value3 < value4) ? value4 : value3));
    store<F32>(5732952u, 0, (U32(value3 < value6) ? value6 : value3));
    store<F32>(5732944u, 0, (U32(value3 < value7) ? value7 : value3));
    if (load<U8>(5733048u, 0)) goto done2;
    store<U8>(5733048u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5732960u, 0));
    store<U64>(arg1, 8, load<U64>(5732952u, 0));
    store<U64>(arg1, 0, load<U64>(5732944u, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 1051
void browserhooks1051(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2, word3;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(6235944u, 0)) goto done2;
    value5 = load<F32>(6235820u, 0);
    value6 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    value3 = load<F32>(6235824u, 0);
    value4 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value8 + -6.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -6.0f), 0.0f)));
    value9 = __builtin_wasm_max_f32((value7 - value3), 0.0f);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value9 + -6.0f), 0.0f)));
    value10 = __builtin_wasm_max_f32((value6 - value3), 0.0f);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value10 + -6.0f), 0.0f)));
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775560u, 0, arg2);
done3:;
    if (!(arg2 & 255u)) {
        arg2 = 6224376u;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    arg2 = 6235148u;
done5:;
    word0 = frame + 24u;
    word1 = arg2;
    word2 = frame + 8u;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<F32>(6235916u, 0, value9);
    store<F32>(6235912u, 0, value8);
    store<F32>(6235908u, 0, value10);
    store<F32>(6235904u, 0, value4);
    store<F32>(6235900u, 0, value3);
    store<F32>(6235896u, 0, value5);
    store<F32>(6235892u, 0, value3);
    store<F32>(6235888u, 0, value5);
    store<F32>(6235884u, 0, value3);
    store<F32>(6235880u, 0, value5);
    store<F32>(6235876u, 0, value7);
    store<F32>(6235872u, 0, value8);
    store<F32>(6235868u, 0, value6);
    store<F32>(6235864u, 0, value4);
    value8 = load<F32>(frame, 44) + 6.0f;
    store<F32>(6235940u, 0, value8);
    value4 = load<F32>(frame, 40) + 6.0f;
    store<F32>(6235936u, 0, value4);
    value9 = load<F32>(frame, 36) + 6.0f;
    store<F32>(6235932u, 0, value9);
    value6 = load<F32>(frame, 32) + 6.0f;
    store<F32>(6235928u, 0, value6);
    value10 = load<F32>(frame, 28) + 6.0f;
    store<F32>(6235924u, 0, value10);
    value7 = load<F32>(frame, 24) + 6.0f;
    store<F32>(6235920u, 0, value7);
    value3 = value3 + 0.0f;
    store<F32>(6235860u, 0, (value3 + value8));
    store<F32>(6235852u, 0, (value3 + value9));
    store<F32>(6235844u, 0, (value3 + value10));
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(6235856u, 0, (U32(value3 < value4) ? value4 : value3));
    store<F32>(6235848u, 0, (U32(value3 < value6) ? value6 : value3));
    store<F32>(6235840u, 0, (U32(value3 < value7) ? value7 : value3));
    if (load<U8>(6235944u, 0)) goto done2;
    store<U8>(6235944u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(6235856u, 0));
    store<U64>(arg1, 8, load<U64>(6235848u, 0));
    store<U64>(arg1, 0, load<U64>(6235840u, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 1061
void browserhooks1061(U32 arg1, U64 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2, word3;
    F32 value7 = 0, value8 = 0;
    U64 value9 = 0;
    frame = clientmem::pushframe(176);
    value5 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 8);
    value7 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 4);
    value8 = load<F32>(word0, 0);
    arg1 = U32(load<U8>(arg3, 2));
    arg3 = U32(load<U16>(arg3, 0));
    store<U8>(frame, 16, 0u);
    store<U8>(frame, 106, arg1);
    store<U16>(frame, 104, arg3);
    store<U8>(frame, 8, 0u);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 0, 0u);
    value9 = arg2 >> (32ull & 63);
    value4 = U32(value9);
    if (value4 < 4294967280u) {
        arg3 = frame + 20u;
        if (value4 >= 11u) {
            value6 = (value4 + 16u) & 4294967280u;
            arg1 = newblock(value6);
            store<U32>(frame, 28, (value6 | 2147483648u));
            store<U32>(frame, 24, value4);
            store<U32>(frame, 20, arg1);
            goto done4;
        }
        store<U8>(frame, 31, value9);
        arg1 = arg3;
        if (value4) {
        done4:;
            word0 = copymemory(arg1, U32(arg2), value4);
        }
        store<U8>((arg1 + value4), 0u, 0u);
        store<F32>(frame, 40, value7);
        store<U8>(frame, 37, 0u);
        store<U8>(frame, 34, U32(load<U8>(frame, 106)));
        store<U64>(frame, 60, load<U64>(frame, 8));
        store<U8>(frame, 68, U32(load<U8>(frame, 16)));
        store<F32>(frame, 44, value8);
        store<U16>(frame, 35, 0u);
        store<U16>(frame, 32, U32(load<U16>(frame, 104)));
        store<U64>(frame, 52, load<U64>(frame, 0));
        store<U32>(frame, 80, load<U32>(arg3, 8));
        store<U64>(frame, 72, load<U64>(arg3, 0));
        store<U64>(arg3, 0, 0ull);
        store<U32>(arg3, 8, 0u);
        store<U8>(frame, 100, 0u);
        store<U64>(frame, 92, load<U64>(frame, 40));
        store<U64>(frame, 84, load<U64>(frame, 32));
        arg1 = load<U32>(value5, 4);
        if (!arg1) {
            indirect750((value5 + 4u));
            arg1 = load<U32>(value5, 4);
        }
        store<U8>(frame, 156, 255u);
        store<U8>(frame, 108, 0u);
        word0 = frame + 168u;
        value6 = frame + 104u;
        arg3 = value6 | 4u;
        word1 = arg3;
        value4 = (frame + 48u) | 4u;
        word2 = value4;
        word3 = load<U32>(4429144u, 0);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(frame, 156, U32(load<U8>(frame, 100)));
        indirect683(load<U32>(value5, 12), (arg1 - 1u), value6);
        arg1 = load<U8>(frame, 156);
        if (arg1 != 255u) {
            store<U64>(frame, 168, load<U64>(4429136u, 0));
            word0 = frame + 160u;
            word1 = arg3;
            word2 = load<U32>(((frame + 168u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        arg1 = load<U8>(frame, 100);
        if (arg1 != 255u) {
            store<U64>(frame, 104, load<U64>(4429136u, 0));
            word0 = frame + 168u;
            word1 = value4;
            word2 = load<U32>(((frame + 104u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        clientmem::popframe(frame, 176);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1062
void browserhooks1062(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3;
    F32 value7 = 0, value8 = 0;
    U64 value9 = 0;
    frame = clientmem::pushframe(176);
    value5 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 12);
    value7 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 4);
    value8 = load<F32>(word0, 0);
    arg1 = load<U32>(arg1, 8);
    value3 = U32(load<U8>(arg1, 2));
    arg1 = U32(load<U16>(arg1, 0));
    store<U8>(frame, 16, 0u);
    store<U8>(frame, 106, value3);
    store<U16>(frame, 104, arg1);
    store<U8>(frame, 8, 0u);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 0, 0u);
    value9 = arg2 >> (32ull & 63);
    value4 = U32(value9);
    if (value4 < 4294967280u) {
        value3 = frame + 20u;
        if (value4 >= 11u) {
            value6 = (value4 + 16u) & 4294967280u;
            arg1 = newblock(value6);
            store<U32>(frame, 28, (value6 | 2147483648u));
            store<U32>(frame, 24, value4);
            store<U32>(frame, 20, arg1);
            goto done4;
        }
        store<U8>(frame, 31, value9);
        arg1 = value3;
        if (value4) {
        done4:;
            word0 = copymemory(arg1, U32(arg2), value4);
        }
        store<U8>((arg1 + value4), 0u, 0u);
        store<F32>(frame, 40, value7);
        store<U8>(frame, 37, 0u);
        store<U8>(frame, 34, U32(load<U8>(frame, 106)));
        store<U64>(frame, 60, load<U64>(frame, 8));
        store<U8>(frame, 68, U32(load<U8>(frame, 16)));
        store<F32>(frame, 44, value8);
        store<U16>(frame, 35, 0u);
        store<U16>(frame, 32, U32(load<U16>(frame, 104)));
        store<U64>(frame, 52, load<U64>(frame, 0));
        store<U32>(frame, 80, load<U32>(value3, 8));
        store<U64>(frame, 72, load<U64>(value3, 0));
        store<U64>(value3, 0, 0ull);
        store<U32>(value3, 8, 0u);
        store<U8>(frame, 100, 0u);
        store<U64>(frame, 92, load<U64>(frame, 40));
        store<U64>(frame, 84, load<U64>(frame, 32));
        arg1 = load<U32>(value5, 4);
        if (!arg1) {
            indirect750((value5 + 4u));
            arg1 = load<U32>(value5, 4);
        }
        store<U8>(frame, 156, 255u);
        store<U8>(frame, 108, 0u);
        word0 = frame + 168u;
        value6 = frame + 104u;
        value3 = value6 | 4u;
        word1 = value3;
        value4 = (frame + 48u) | 4u;
        word2 = value4;
        word3 = load<U32>(4429144u, 0);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(frame, 156, U32(load<U8>(frame, 100)));
        indirect683(load<U32>(value5, 12), (arg1 - 1u), value6);
        arg1 = load<U8>(frame, 156);
        if (arg1 != 255u) {
            store<U64>(frame, 168, load<U64>(4429136u, 0));
            word0 = frame + 160u;
            word1 = value3;
            word2 = load<U32>(((frame + 168u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        arg1 = load<U8>(frame, 100);
        if (arg1 != 255u) {
            store<U64>(frame, 104, load<U64>(4429136u, 0));
            word0 = frame + 168u;
            word1 = value4;
            word2 = load<U32>(((frame + 104u) + (arg1 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        clientmem::popframe(frame, 176);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1068
void browserhooks1068(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value23 = 0, word0, word1, word2, word3;
    U32 allocatedblock;
    U32 allocatedblock2;
    U64 value24 = 0, wide1, wide0;
    F64 value25 = 0, value26 = 0;
    frame = clientmem::pushframe(464);
    value7 = load<U32>(arg2, 4);
    word0 = value7;
    if (!word0) goto done2;
    value12 = arg3 + 8u;
    value21 = frame + 300u;
    value22 = frame + 352u;
repeat3:;
    value10 = load<U32>(arg2, 0);
    value6 = load<U8>((value10 + value8), 0u);
    word0 = value6;
    if (word0 != 123u) {
        if (value6 != 92u) goto done13;
        value17 = value8 + 1u;
        word1 = value17;
        if (value7 <= word1) {
            store<U32>(frame, 20, value10);
            store<U32>(frame, 16, value7);
            recordwriters381(376416u, (frame + 16u));
            goto done12;
        }
        value6 = load<S8>((value10 + value17), 0u);
        word0 = value6;
        if (word0 == 123u) {
            if (arg5) {
                store<U8>(frame, 288, 123u);
                word0 = indirect412(value12, (frame + 288u), 1u);
                goto done5;
            }
            word0 = indirect412(value12, 303368u, 2u);
            goto done5;
        }
        store<U32>(frame, 8, value6);
        store<U32>(frame, 4, value10);
        store<U32>(frame, 0, value7);
        recordwriters381(401603u, frame);
        goto done5;
    }
    value6 = 1u;
    value9 = 0u;
    value13 = value8 + 1u;
    value17 = value13;
    word0 = value17;
    if (value7 <= value13) goto done4;
repeat18:;
    switch ((U32(load<U8>((value10 + value17), 0u)) - 123u)) {
        case 0: goto done22;
        case 1: goto done20;
        case 2: goto done21;
        default: goto done20;
    }
done22:;
    value9 = 1u;
    ++value6;
    goto done20;
done21:;
    --value6;
    word0 = value6;
    if (!(!word0)) {
    done20:;
        ++value17;
        word1 = value17;
        if (value7 != word1) goto repeat18;
        goto done4;
    }
    if (value7 <= value8) goto done11;
    value11 = value7 - value13;
    value6 = value17 - value13;
    value8 = U32(value6 > value11) ? value11 : value6;
    word0 = value8;
    if (!word0) goto done5;
    value14 = value10 + value13;
    store<U32>(frame, 448, 0u);
    store<U64>(frame, 440, 0ull);
    if (value9 & 1u) {
        store<U32>(frame, 352, 4598368u);
        store<U32>(frame, 288, 4598348u);
        store<U32>(frame, 296, 4598308u);
        store<U32>(frame, 292, 0u);
        buffers735(value22, value21);
        store<U32>(frame, 352, 4598328u);
        store<U32>(frame, 288, 4598288u);
        store<U64>(frame, 424, 18446744069414584320ull);
        store<U32>(frame, 296, 4598308u);
        value9 = recordwriters734(value21);
        store<U32>(value9, 0, 4597800u);
        store<U64>(frame, 340, 0ull);
        store<U64>(frame, 332, 0ull);
        store<U32>(frame, 284, value8);
        store<U32>(frame, 280, value14);
        store<U32>(frame, 348, 24u);
        value24 = load<U64>(arg4, 0);
        store<U64>(frame, 272, value24);
        store<U64>(frame, 240, load<U64>(frame, 280));
        store<U64>(frame, 232, value24);
        browserhooks1068(arg1, (frame + 240u), (frame + 288u), (frame + 232u), 0u);
        textfromstreambuffer((frame + 256u), value9);
        textview{frame, 440}.release();
        store<U32>(frame, 448, load<U32>(frame, 264));
        value24 = load<U64>(frame, 256);
        store<U64>(frame, 440, value24);
        store<U32>(frame, 352, 4598328u);
        store<U32>(frame, 288, 4598288u);
        store<U32>(frame, 296, 4598308u);
        value6 = load<U32>(frame, 444);
        value11 = U32(load<S8>(frame, 451));
        store<U32>(value9, 0, 4597800u);
        textview{frame, 332}.release();
        word0 = value6;
        value6 = S32(value11) < 0;
        value8 = value6 ? word0 : (value11 & 255u);
        word0 = indirect669(value9);
        actions685(value22);
        value14 = value6 ? U32(value24) : (frame + 440u);
    }
    value6 = load<U8>(value14, 0);
    switch ((value6 - 33u)) {
        case 0: goto done27;
        case 1: goto done26;
        case 2: goto done28;
        default: goto done29;
    }
done29:;
    if (value6 != 64u) goto done26;
done28:;
    store<U8>(frame, 255, U32(value6 == 64u));
    store<U8>(frame, 254, 0u);
    store<U32>(frame, 304, arg3);
    store<U32>(frame, 300, arg1);
    store<U32>(frame, 292, arg4);
    store<U32>(frame, 296, (frame + 255u));
    store<U32>(frame, 288, (frame + 254u));
    --value8;
    word0 = value8;
    if (!word0) goto done6;
    value9 = value14 + 1u;
    do {
        value11 = value8 + value9;
        value6 = value9;
        do {
            value7 = load<U8>(value6, 0);
            word0 = value7;
            if (word0 == 35u) goto done34;
            if (value7 == 64u) goto done34;
            ++value6;
            word0 = value6;
        } while (word0 != value11);
        goto done32;
    done34:;
        if (value6 == value11) goto done32;
        value6 = value6 - value9;
        word0 = value6;
        if (!(word0 != 4294967295u)) {
        done32:;
            store<U32>(frame, 260, value8);
            store<U32>(frame, 256, value9);
            store<U64>(frame, 64, load<U64>(frame, 256));
            localization2364((frame + 288u), (frame + 64u));
            goto done6;
        }
        store<U32>(frame, 460, U32(U32(value6 > value8) ? value8 : value6));
        store<U32>(frame, 456, value9);
        store<U64>(frame, 72, load<U64>(frame, 456));
        localization2364((frame + 288u), (frame + 72u));
        store<U8>(frame, 255, U32(U32(load<U8>((value6 + value9), 0u)) == 64u));
        ++value6;
        value9 = value9 + value6;
        value8 = value8 - value6;
    } while (value8);
    goto done6;
done27:;
    value11 = value8 - 1u;
    word0 = value11;
    if (!word0) {
        value8 = 0u;
        goto done36;
    }
    ++value14;
    value8 = 0u;
    value9 = 0u;
    value15 = 0u;
    do {
        if (S32(value11) <= 0) goto done41;
        value13 = value11 + value14;
        value6 = value11;
        value7 = value14;
        do {
            value6 = recordreaders492(value7, 58u, value6);
            word0 = value6;
            if (!word0) goto done41;
            if (!(U32(load<U8>(value6, 0)) != 58u)) goto branch43;
            value7 = value6 + 1u;
            value6 = value13 - value7;
            word0 = value6;
        } while (S32(word0) > 0);
        goto done41;
    branch43:;
        if (value6 == value13) goto done41;
        value7 = value6 - value14;
        word0 = value7;
        if (!(word0 != 4294967295u)) {
        done41:;
            value10 = value15 + 1u;
            word0 = value10;
            if (word0 > value9) {
                value7 = value9 ? (value9 << 1) : 8u;
                do {
                    value6 = value7;
                    value7 = value6 << 1;
                } while (value6 < value10);
                allocatedblock = allocblock((value6 << 3));
                value6 = copymemory(allocatedblock, value8, (value15 << 3));
                freeblock(value8);
                value8 = value6;
            }
            value6 = value8 + (value15 << 3);
            store<U32>(value6, 4, value11);
            store<U32>(value6, 0, value14);
            goto done39;
        }
        value10 = value15 + 1u;
        word0 = value10;
        if (word0 > value9) {
            value6 = value9 ? (value9 << 1) : 8u;
            do {
                value9 = value6;
                value6 = value9 << 1;
            } while (value9 < value10);
            allocatedblock2 = allocblock((value9 << 3));
            value6 = copymemory(allocatedblock2, value8, (value15 << 3));
            freeblock(value8);
            value8 = value6;
        }
        value6 = value8 + (value15 << 3);
        store<U32>(value6, 4, U32(U32(value7 > value11) ? value11 : value7));
        store<U32>(value6, 0, value14);
        value6 = value7 + 1u;
        value14 = value14 + value6;
        value15 = value10;
        value11 = value11 - value6;
    } while (value11);
done39:;
    if (!value10) {
        value10 = load<U32>(arg2, 0);
        value7 = load<U32>(arg2, 4);
    done36:;
        store<U32>(frame, 84, value10);
        store<U32>(frame, 80, value7);
        recordwriters381(376282u, (frame + 80u));
        freeblock(value8);
        goto done6;
    }
    value6 = load<U32>(value8, 4);
    value7 = load<U32>(value8, 0);
    value24 = load<U64>(value8, 0);
    if ((value24 & 18446744069414584320ull) != 17179869184ull) goto done48;
    if (comparebytes(U32(value24), 399186u, 4u)) goto done48;
    if (value10 != 3u) {
        wide1 = load<U64>(arg2, 0);
        store<U64>(frame, 112, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(375150u, (frame + 112u));
        freeblock(value8);
        goto done6;
    }
    word1 = load<U32>(value8, 8);
    recordwriters2361((frame + 288u), word1, load<U32>(value8, 12));
    word1 = load<U32>(value8, 16);
    recordwriters2361((frame + 256u), word1, load<U32>(value8, 20));
    if (!load<U8>(frame, 292)) goto done50;
    if (!load<U8>(frame, 260)) goto done50;
    word1 = load<U32>(frame, 288);
    word2 = load<U32>(frame, 256);
    indirect1063(value12, owners511(word1, word2));
    freeblock(value8);
    goto done6;
done50:;
    wide1 = load<U64>(arg2, 0);
    store<U64>(frame, 96, U64(__builtin_rotateleft64(wide1, 32ull)));
    recordwriters381(373509u, (frame + 96u));
    freeblock(value8);
    goto done6;
done48:;
    switch ((value6 - 3u)) {
        case 0: goto done55;
        case 1: goto done54;
        case 2: goto done52;
        case 3: goto done56;
        default: goto done51;
    }
done56:;
    if (comparebytes(value7, 394546u, 6u)) goto done51;
    if (value10 <= 3u) {
        wide1 = load<U64>(arg2, 0);
        store<U64>(frame, 144, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(375094u, (frame + 144u));
    }
    value7 = frame + 288u;
    word1 = load<U32>(value8, 8);
    value6 = load<U32>(value8, 12);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value25 = values460(value7);
    word1 = load<U32>(value8, 16);
    value6 = load<U32>(value8, 20);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value26 = values460(value7);
    value6 = 3u;
    value7 = value10 - 1u;
    word0 = value7;
    if (word0 >= 4u) {
        do {
            if (value25 < value26) goto done10;
            value25 = value25 / value26;
            ++value6;
            word0 = value6;
        } while (word0 != value7);
    }
    value24 = load<U64>(((value8 + (value10 << 3)) - 8u), 0u);
    word0 = indirect412(value12, U32(value24), (U32((value24 >> (32ull & 63)))));
    freeblock(value8);
    goto done6;
done55:;
    if (comparebytes(value7, 381059u, 3u)) goto done53;
    if (value10 != 4u) {
        wide1 = load<U64>(arg2, 0);
        store<U64>(frame, 176, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(375005u, (frame + 176u));
        freeblock(value8);
        goto done6;
    }
    value7 = frame + 288u;
    word1 = load<U32>(value8, 8);
    value6 = load<U32>(value8, 12);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value25 = values460(value7);
    word1 = load<U32>(value8, 24);
    value6 = load<U32>(value8, 28);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value26 = values460(value7);
    value24 = load<U64>(value8, 16);
    value7 = U32(value24);
    value6 = U32((value24 >> (32ull & 63)));
    switch ((value6 - 1u)) {
        case 0: goto done65;
        case 1: goto done64;
        default: goto done61;
    }
done65:;
    if (!(U32(load<U8>(value7, 0)) != 60u)) {
        word0 = indirect412(value12, U32(U32(value25 < value26) ? 423031u : 423500u), 1u);
        freeblock(value8);
        goto done6;
    done64:;
        if (comparebytes(value7, 418427u, 2u)) goto done62;
        word0 = indirect412(value12, U32(U32(value25 <= value26) ? 423031u : 423500u), 1u);
        freeblock(value8);
        goto done6;
    }
    if (comparebytes(value7, 418293u, 1u)) goto done61;
    word0 = indirect412(value12, U32(U32(value25 > value26) ? 423031u : 423500u), 1u);
    freeblock(value8);
    goto done6;
done62:;
    if (!comparebytes(value7, 418421u, 2u)) {
        word0 = indirect412(value12, U32(U32(value25 >= value26) ? 423031u : 423500u), 1u);
        freeblock(value8);
        goto done6;
    }
    if (!comparebytes(value7, 418424u, 2u)) {
        word0 = indirect412(value12, U32(U32(value25 == value26) ? 423031u : 423500u), 1u);
        freeblock(value8);
        goto done6;
    }
    if (!comparebytes(value7, 418430u, 2u)) {
        word0 = indirect412(value12, U32(U32(value25 != value26) ? 423031u : 423500u), 1u);
        freeblock(value8);
        goto done6;
    }
    if (comparebytes(value7, 427237u, 2u)) goto done61;
    word3 = values453(value25, value26) == 0.0;
    word0 = indirect412(value12, (word3 ? 423031u : 423500u), 1u);
    freeblock(value8);
    goto done6;
done61:;
    value24 = load<U64>(arg2, 0);
    store<U32>(frame, 172, value7);
    store<U32>(frame, 168, value6);
    store<U64>(frame, 160, U64(__builtin_rotateleft64(value24, 32ull)));
    recordwriters381(376180u, (frame + 160u));
    freeblock(value8);
    goto done6;
done54:;
    if (comparebytes(value7, 388478u, 4u)) goto done51;
    if (value10 != 4u) {
        wide1 = load<U64>(arg2, 0);
        store<U64>(frame, 224, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(375049u, (frame + 224u));
        freeblock(value8);
        goto done6;
    }
    value7 = frame + 288u;
    word1 = load<U32>(value8, 8);
    value6 = load<U32>(value8, 12);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value25 = values460(value7);
    word1 = load<U32>(value8, 24);
    value6 = load<U32>(value8, 28);
    value6 = U32(value6 < 63u) ? value6 : 63u;
    word0 = copymemory(value7, word1, value6);
    store<U8>((value6 + value7), 0u, 0u);
    value26 = values460(value7);
    value24 = load<U64>(value8, 16);
    value7 = U32(value24);
    value6 = U32((value24 >> (32ull & 63)));
    word0 = value6;
    if (word0 != 1u) {
        value24 = load<U64>(arg2, 0);
        store<U32>(frame, 220, value7);
        store<U32>(frame, 216, value6);
        store<U64>(frame, 208, U64(__builtin_rotateleft64(value24, 32ull)));
        recordwriters381(376180u, (frame + 208u));
        freeblock(value8);
        goto done6;
    }
    switch ((U32(load<U8>(value7, 0)) - 37u)) {
        case 0: goto done71;
        case 1: goto done72;
        case 2: goto done72;
        case 3: goto done72;
        case 4: goto done72;
        case 5: goto done74;
        case 6: goto done76;
        case 7: goto done72;
        case 8: goto done75;
        case 9: goto done72;
        case 10: goto done73;
        default: goto done72;
    }
done76:;
    indirect968(value12, (value25 + value26));
    freeblock(value8);
    goto done6;
done75:;
    indirect968(value12, (value25 - value26));
    freeblock(value8);
    goto done6;
done74:;
    indirect968(value12, (value25 * value26));
    freeblock(value8);
    goto done6;
done73:;
    indirect968(value12, (value25 / value26));
    freeblock(value8);
    goto done6;
done72:;
    value24 = load<U64>(arg2, 0);
    store<U32>(frame, 204, value7);
    store<U32>(frame, 200, 1u);
    store<U64>(frame, 192, U64(__builtin_rotateleft64(value24, 32ull)));
    recordwriters381(376180u, (frame + 192u));
    freeblock(value8);
    goto done6;
done71:;
    indirect968(value12, values453(value25, value26));
    freeblock(value8);
    goto done6;
done53:;
    if (comparebytes(value7, 372220u, 3u)) goto done51;
    word0 = indirect412(value12, 303358u, 3u);
    freeblock(value8);
    goto done6;
done52:;
    if (comparebytes(value7, 369571u, 5u)) goto done51;
    word3 = browserhooks2348();
    word0 = indirect412(value12, (word3 ? 388714u : 394491u), 5u);
    freeblock(value8);
    goto done6;
done51:;
    value24 = load<U64>(arg2, 0);
    store<U32>(frame, 140, value7);
    store<U32>(frame, 136, value6);
    store<U64>(frame, 128, U64(__builtin_rotateleft64(value24, 32ull)));
    recordwriters381(376233u, (frame + 128u));
    freeblock(value8);
    goto done6;
done26:;
    value10 = 0u;
    store<U32>(frame, 264, 0u);
    store<U64>(frame, 256, 0ull);
    value15 = 4601969u;
    value16 = 0u;
    value13 = 0u;
    value11 = value14;
    value9 = value8;
    if (!value8) goto done7;
    do {
        if (S32(value9) <= 0) goto done80;
        value18 = value9 + value11;
        value6 = value9;
        value7 = value11;
        do {
            value6 = recordreaders492(value7, 58u, value6);
            word0 = value6;
            if (!word0) goto done80;
            if (!(U32(load<U8>(value6, 0)) != 58u)) goto branch82;
            value7 = value6 + 1u;
            value6 = value18 - value7;
            word0 = value6;
        } while (S32(word0) > 0);
        goto done80;
    branch82:;
        if (value6 == value18) goto done80;
        value20 = value6 - value11;
        word0 = value20;
        if (!(word0 != 4294967295u)) {
        done80:;
            if (!value16) {
                value13 = value9;
                value15 = value11;
                goto done78;
            }
            value6 = load<U32>(frame, 260);
            word0 = value6;
            value19 = value10 + 1u;
            if (word0 >= value19) {
                value7 = load<U32>(frame, 264);
                goto done84;
            }
            value7 = value6 ? (value6 << 1) : 8u;
            do {
                value6 = value7;
                value7 = value6 << 1;
            } while (value6 < value19);
            value16 = load<U32>(frame, 264);
            value7 = allocblock((value6 << 3));
            copydest = copymemory(value7, value16, (value10 << 3));
            freeblock(value16);
            store<U32>(frame, 264, copydest);
            store<U32>(frame, 260, value6);
        done84:;
            value6 = value7 + (value10 << 3);
            store<U32>(value6, 4, value9);
            store<U32>(value6, 0, value11);
            store<U32>(frame, 256, value19);
            goto done78;
        }
        value6 = U32(U32(value9 < value20) ? value9 : value20);
        if (!value16) {
            value13 = value6;
            value15 = value11;
            goto done87;
        }
        value7 = load<U32>(frame, 260);
        word0 = value7;
        value16 = value10 + 1u;
        if (word0 >= value16) {
            value7 = load<U32>(frame, 264);
            goto done89;
        }
        value7 = value7 ? (value7 << 1) : 8u;
        do {
            value18 = value7;
            value7 = value18 << 1;
        } while (value16 > value18);
        value23 = load<U32>(frame, 264);
        value7 = allocblock((value18 << 3));
        copydest2 = copymemory(value7, value23, (value10 << 3));
        freeblock(value23);
        store<U32>(frame, 264, copydest2);
        store<U32>(frame, 260, value18);
    done89:;
        value7 = value7 + (value10 << 3);
        store<U32>(value7, 4, value6);
        store<U32>(value7, 0, value11);
        store<U32>(frame, 256, value16);
        value10 = value16;
    done87:;
        value16 = 1u;
        value6 = value20 + 1u;
        value11 = value11 + value6;
        value9 = value9 - value6;
    } while (value9);
done78:;
    value7 = value13 + value15;
    value9 = 0u;
    value6 = value15;
    word0 = 0u;
    if (!value13) goto done94;
    do {
        value11 = load<U8>(value6, 0);
        word0 = value11;
        if (word0 != 48u) goto done95;
        ++value6;
        word0 = value6;
    } while (word0 != value7);
    word0 = value13;
    goto done94;
done95:;
    word0 = value13;
    if (value6 == value7) goto done94;
    if (!(((value11 - 48u) & 255u) < 10u)) {
        value7 = value6;
        word0 = value13;
    done94:;
        value10 = word0;
        if (value7 == value15) goto done7;
        goto done92;
    }
    value10 = 10u;
    do {
        value9 = U32(load<U8>(value6, 0)) - 48u;
        word0 = value9;
        if ((word0 & 255u) >= 10u) {
            value9 = load<U32>(((frame + 288u) + (value10 << 2)), 0u);
            goto done98;
        }
        --value10;
        store<U32>(((frame + 288u) + (value10 << 2)), 0u, value9);
        ++value6;
        word0 = value6;
        if (word0 == value7) goto done98;
    } while (value10);
done98:;
    if (S32(value10) > 7) goto done100;
    value11 = value10 + 1u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 10u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 2u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 100u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 3u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 1000u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 4u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 10000u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 5u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 100000u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 6u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 1000000u) + value9;
    if (value11 == 8u) goto done100;
    value11 = value10 + 7u;
    value9 = ((load<U32>(((frame + 288u) + (value11 << 2)), 0u)) * 10000000u) + value9;
    if (value11 == 8u) goto done100;
    value9 = ((load<U32>(((value10 << 2) + frame), 320u)) * 100000000u) + value9;
done100:;
    wide0 = load<U32>(frame, 324);
    value24 = wide0 * U64(load<U32>((((0u - value10) << 2) + 4610164u), 0u));
    value11 = U32(value24);
    value6 = value6 - U32((U32((value24 >> (32ull & 63)))) != 0u);
    word1 = value6;
    if (value7 != word1) {
        if (((U32(load<U8>(value6, 0)) - 48u) & 255u) < 10u) goto done8;
    }
    if (value11 > (value9 ^ 4294967295u)) goto done8;
    value9 = value9 + value11;
    value10 = value13;
done92:;
    if (value9 >= load<U32>(arg4, 4)) goto done7;
    store<U32>(frame, 288, arg3);
    store<U32>(frame, 292, (frame + 256u));
    value7 = load<U32>(arg4, 0) + (value9 << 4);
    value6 = load<U8>(value7, 8);
    word0 = value6;
    if (!(word0 == 255u)) {
        store<U32>(frame, 456, (frame + 288u));
        word0 = frame + 456u;
        word1 = value7;
        word2 = load<U32>(((value6 << 2) + 4553492u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U32>(frame, 256, 0u);
        freeblock(load<U32>(frame, 264));
        goto done6;
    done13:;
        store<U8>(frame, 288, value6);
        word0 = indirect412(value12, (frame + 288u), 1u);
    done12:;
        value17 = value8;
        goto done5;
    done11:;
        abortapp();
        __builtin_trap();
    done10:;
        value24 = load<U64>((value8 + (value6 << 3)), 0u);
        word0 = indirect412(value12, U32(value24), (U32((value24 >> (32ull & 63)))));
        freeblock(value8);
        goto done6;
    }
    browserhooks413();
    __builtin_trap();
done8:;
    value10 = value13;
done7:;
    store<U32>(frame, 60, value14);
    store<U32>(frame, 56, value8);
    store<U32>(frame, 52, value15);
    store<U32>(frame, 48, value10);
    recordwriters381(376310u, (frame + 48u));
    store<U32>(frame, 256, 0u);
    freeblock(load<U32>(frame, 264));
done6:;
    textview{frame, 440}.release();
    value7 = load<U32>(arg2, 4);
done5:;
    value8 = value17 + 1u;
    word0 = value8;
    if (word0 < value7) goto repeat3;
    goto done2;
done4:;
    store<U32>(frame, 36, value10);
    store<U32>(frame, 32, value7);
    recordwriters381(376376u, (frame + 32u));
done2:;
    clientmem::popframe(frame, 464);
}

// 原函式 1070
F32 viewscale(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0, word2;
    F32 value4 = 0, value5 = 0;
    F64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(48);
    word0 = load<U32>(6245128u, 0);
    value5 = load<F32>(word0, 16);
    if (load<U8>(5775561u, 0)) {
        value2 = U32(load<U8>(5775560u, 0));
        goto done2;
    }
    store<U32>(frame, 32, 0u);
    value2 = browserint(4626125u, 303300u, (frame + 32u));
    store<U8>(5775561u, 0, 1u);
    value2 = value2 != 0u;
    store<U8>(5775560u, 0, value2);
done2:;
    if (!value2) {
        value2 = 0u;
        value4 = 1.0f;
        goto done4;
    }
    if (load<U8>(5775563u, 0)) {
        word2 = load<U8>(5775562u, 0);
        value4 = word2 ? 1.0f : 1.5f;
        value2 = 1u;
        goto done4;
    }
    store<U32>(frame, 16, 0u);
    value2 = browserint(4626367u, 303300u, (frame + 16u));
    store<U8>(5775563u, 0, 1u);
    store<U8>(5775562u, 0, U32(value2 != 0u));
    value4 = value2 ? 1.0f : 1.5f;
    if (load<U8>(5775561u, 0)) {
        value2 = U32(load<U8>(5775560u, 0));
        goto done4;
    }
    store<U32>(frame, 0, 0u);
    value2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value2 = value2 != 0u;
    store<U8>(5775560u, 0, value2);
done4:;
    clientmem::popframe(frame, 48);
    value6 = F64(S32(arg2)) / 1080.0;
    value7 = F64(S32(arg1)) / 1920.0;
    value4 = value4 * (F32((U32(value6 > value7) ? value6 : value7)));
    value5 = value5 * 0.699999988079071f;
    return (value2 ? value4 : (U32(value4 < value5) ? value5 : value4));
}

// 原函式 1084
void browserhooks1084(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, scratch6 = 0;
    U32 value7 = 0, scratch8 = 0, value9 = 0, value10 = 0, frame = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0, value16 = 0, value17 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 0, 0u);
    value12 = browserint(4624324u, 303300u, frame);
    if (!(U32(load<U8>(6303280u, 0)) & 1u)) {
        store<U32>(6303260u, 0, 4432144u);
        store<U32>(6303264u, 0, 0u);
        store<U32>(6303268u, 0, 0u);
        store<U32>(6303272u, 0, 0u);
        store<U32>(6303276u, 0, 0u);
        store<U8>(6303280u, 0, 1u);
    }
    value15 = U64(value12) * 3432918353ull;
    value15 = (value15 >> (32ull & 63)) ^ value15;
    value17 = (value15 & 127ull) * 72340172838076673ull;
    value13 = U32(value15);
    value2 = value13 >> 7;
    value4 = load<U32>(6303264u, 0);
    value5 = load<U32>(6303260u, 0);
    value1 = load<U32>(6303272u, 0);
repeat5:;
    value3 = value1 & value2;
    value16 = load<U64>((value5 + value3), 0u);
    value15 = value16 ^ value17;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            scratch6 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value3) & value1;
            value2 = value4 + (scratch6 << 5);
            word0 = value2;
            if (load<U32>(word0, 0) == value12) goto done6;
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (wide0 != 0ull);
    }
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        scratch8 = scratch8 + 8u;
        value2 = scratch8 + value3;
        goto repeat5;
    done6:;
        if (scratch6 != 4294967295u) goto done3;
    }
    value2 = 0u;
    scratch6 = clientmem::pushframe(16);
    value3 = load<U32>(6303260u, 0);
    value4 = load<U32>(6303272u, 0);
    value1 = value4 & (value13 >> 7);
    value15 = load<U64>((value3 + value1), 0u);
    value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value15) {
        do {
            value2 = value2 + 8u;
            value1 = (value2 + value1) & value4;
            value15 = load<U64>((value3 + value1), 0u);
            value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value15;
        } while (!wide0);
    }
    value1 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value1) & value4;
    value2 = load<U32>(6303276u, 0);
    if (value2) goto done11;
    value2 = 0u;
    if (U32(load<U8>((value1 + value3), 0u)) == 254u) goto done11;
    value5 = 0u;
    value4 = 0u;
    value1 = load<U32>(6303272u, 0);
    word0 = value1;
    if (!word0) {
        indirect2475(1u);
        goto done12;
    }
    word0 = load<U32>(6303268u, 0);
    if (word0 <= U32(U32(value1 == 7u) ? 3u : ((value1 - (value1 >> 3)) >> 1))) {
        scratch8 = clientmem::pushframe(32);
        value3 = load<U32>(6303260u, 0);
        value2 = load<U32>(6303272u, 0);
        value7 = value3 + value2;
        value9 = value7 + 1u;
        word0 = value9;
        if (word0 == value3) goto done15;
        value1 = value3;
        value10 = value2 - 7u;
        value14 = ((value10 >> 3) + 1u) & 3u;
        if (value14) {
            do {
                value15 = load<U64>(value1, 0) & 9259542123273814144ull;
                store<U64>(value1, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value1 = value1 + 8u;
                ++value5;
                word0 = value5;
            } while (word0 != value14);
        }
        if (value10 < 24u) goto done15;
        do {
            value15 = load<U64>(value1, 0) & 9259542123273814144ull;
            store<U64>(value1, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(value1, 8) & 9259542123273814144ull;
            store<U64>(value1, 8, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(value1, 16) & 9259542123273814144ull;
            store<U64>(value1, 16, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value15 = load<U64>(value1, 24) & 9259542123273814144ull;
            store<U64>(value1, 24, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value1 = value1 + 32u;
            word0 = value1;
        } while (word0 != value9);
    done15:;
        value15 = load<U64>(value3, 0);
        store<U8>(value7, 0, 255u);
        store<U64>(value7, 1, value15);
        word0 = 6303276u;
        if (value2) {
            do {
                value14 = value3 + value4;
                if (U32(load<U8>(value14, 0)) != 254u) goto done21;
                value5 = 0u;
                value7 = value4 << 5;
                word1 = value7 + load<U32>(6303264u, 0);
                value15 = U64(load<U32>(word1, 0)) * 3432918353ull;
                value10 = U32(((value15 >> (32ull & 63)) ^ value15));
                value9 = (value10 >> 7) & value2;
                value1 = value9;
                word1 = value1;
                value15 = load<U64>((value3 + value9), 0u);
                value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value15) {
                    do {
                        value5 = value5 + 8u;
                        value1 = (value5 + value1) & value2;
                        value15 = load<U64>((value3 + value1), 0u);
                        value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value15;
                    } while (!wide1);
                }
                value1 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value1) & value2;
                if ((((value1 - value9) ^ (value4 - value9)) & value2) <= 7u) {
                    value1 = value10 & 127u;
                    store<U8>(value14, 0, value1);
                    value3 = load<U32>(6303260u, 0);
                    value2 = load<U32>(6303272u, 0);
                    store<U8>((value3 + ((value2 & (value4 - 8u)) + (value2 & 7u))), 1u, value1);
                    goto done21;
                }
                value3 = value1 + value3;
                value2 = U32(load<U8>(value3, 0));
                word1 = value3;
                value3 = value10 & 127u;
                store<U8>(word1, 0, value3);
                word1 = load<U32>(6303260u, 0);
                value5 = load<U32>(6303272u, 0);
                store<U8>((word1 + ((value5 & (value1 - 8u)) + (value5 & 7u))), 1u, value3);
                value3 = load<U32>(6303264u, 0);
                if (value2 == 128u) {
                    indirect1268((value3 + (value1 << 5)), (value3 + value7));
                    value3 = load<U32>(6303260u, 0);
                    store<U8>((value3 + value4), 0u, 128u);
                    value2 = load<U32>(6303272u, 0);
                    store<U8>((value3 + ((value2 & (value4 - 8u)) + (value2 & 7u))), 1u, 128u);
                    goto done21;
                }
                indirect1268(scratch8, (value3 + value7));
                value3 = load<U32>(6303264u, 0);
                value1 = value1 << 5;
                indirect1268((value3 + value7), (value3 + value1));
                indirect1268((load<U32>(6303264u, 0) + value1), scratch8);
                --value4;
                value2 = load<U32>(6303272u, 0);
                value3 = load<U32>(6303260u, 0);
            done21:;
                ++value4;
                word1 = value4;
            } while (word1 != value2);
            word1 = U32(value2 == 7u) ? 6u : (value2 - (value2 >> 3));
            goto done19;
        }
        word1 = 0u;
    done19:;
        store<U32>(word0, 0, (word1 - load<U32>(6303268u, 0)));
        clientmem::popframe(scratch8, 32);
        goto done12;
    }
    indirect2475(((value1 << 1) | 1u));
done12:;
    value1 = 0u;
    value4 = load<U32>(6303260u, 0);
    value2 = load<U32>(6303272u, 0);
    value3 = value2 & (value13 >> 7);
    value15 = load<U64>((value4 + value3), 0u);
    value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value15) {
        do {
            value1 = value1 + 8u;
            value3 = (value1 + value3) & value2;
            value15 = load<U64>((value4 + value3), 0u);
            value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value15;
        } while (!wide0);
    }
    store<U32>(scratch6, 12, value1);
    store<U32>(scratch6, 8, (((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value3) & value2));
    value1 = load<U32>(scratch6, 8);
    value2 = load<U32>(6303276u, 0);
    value3 = load<U32>(6303260u, 0);
done11:;
    store<U32>(6303268u, 0, (load<U32>(6303268u, 0) + 1u));
    store<U32>(6303276u, 0, U32(value2 - U32(U32(load<U8>((value1 + value3), 0u)) == 128u)));
    clientmem::popframe(scratch6, 16);
    value2 = load<U32>(6303264u, 0) + (value1 << 5);
    store<U64>(value2, 8, 0ull);
    store<U32>(value2, 0, value12);
    store<U64>(value2, 16, 0ull);
    store<U64>(value2, 24, 0ull);
    value3 = load<U32>(6303260u, 0);
    value4 = value13 & 127u;
    store<U8>((value1 + value3), 0u, value4);
    value5 = load<U32>(6303272u, 0);
    store<U8>((value3 + ((value5 & (value1 - 8u)) + (value5 & 7u))), 1u, value4);
done3:;
    value1 = load<U32>(value2, 24);
    store<U32>(value2, 24, 0u);
    value3 = value2 + 8u;
    word0 = value3;
    if (word0 == value1) {
        value1 = value3;
        word0 = load<U32>(value1, 0) + 16u;
        goto done29;
    }
    if (value1) {
        word0 = load<U32>(value1, 0) + 20u;
    done29:;
        value4 = word0;
        word0 = value1;
        word1 = load<U32>(value4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 16);
    word0 = value1;
    if (!word0) {
        store<U32>(value2, 24, 0u);
        goto done31;
    }
    if (input == value1) {
        store<U32>(value2, 24, value3);
        input = load<U32>(input, 16);
        word0 = input;
        word1 = value3;
        word2 = load<U32>(input, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done31;
    }
    store<U32>(value2, 24, value1);
    store<U32>(input, 16, 0u);
done31:;
    clientmem::popframe(frame, 16);
}

// 原函式 1138
void browserhooks1138(U32 input) {
    F64 value1 = 0, value2 = 0;
    F64 magnitude;
    U64 value3 = 0, wide1;
    U32 word0, word1;
    word0 = input;
    value1 = browsercall39();
    value2 = value1 / 1000.0;
    magnitude = __builtin_fabs(value2);
    if (magnitude < 9.223372036854776e+18) {
        wide1 = __builtin_wasm_trunc_s_i64_f64(value2);
        goto done2;
    }
    wide1 = 9223372036854775808ull;
done2:;
    value3 = wide1;
    store<U64>(word0, 0, wide1);
    word0 = input;
    value1 = (value1 - (F64(S64((value3 * 1000ull))))) * 1000.0;
    if (__builtin_fabs(value1) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(value1);
        goto done4;
    }
    word1 = 2147483648u;
done4:;
    store<U32>(word0, 8, word1);
}

// 原函式 1139
U32 browserhooks1139(U32 input) {
    F64 value1 = 0, value2 = 0, decimal1;
    F64 magnitude;
    U32 value3 = 0, word0, word1;
    U64 value4 = 0, wide1;
    if (!load<U8>(6568184u, 0)) {
        value3 = browsercall96();
        store<U8>(6568184u, 0, 1u);
        store<U8>(6568185u, 0, value3);
    }
    word0 = input;
    if (load<U8>(6568185u, 0)) {
        decimal1 = browsercall12();
        goto done4;
    }
    store<U32>(6568180u, 0, 28u);
    return 4294967295u;
done4:;
    value1 = decimal1;
    value2 = decimal1 / 1000.0;
    magnitude = __builtin_fabs(value2);
    if (magnitude < 9.223372036854776e+18) {
        wide1 = __builtin_wasm_trunc_s_i64_f64(value2);
        goto done3;
    }
    wide1 = 9223372036854775808ull;
done3:;
    value4 = wide1;
    store<U64>(word0, 0, wide1);
    word0 = input;
    value1 = ((value1 - (F64(S64((value4 * 1000ull))))) * 1000.0) * 1000.0;
    if (__builtin_fabs(value1) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(value1);
        goto done7;
    }
    word1 = 2147483648u;
done7:;
    store<U32>(word0, 8, word1);
    return 0u;
}

// 原函式 1183
void browserhooks1183(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, value7 = 0, word0, word2;
    F32 value8 = 0, real0;
    F64 decimal0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    if (!load<U32>(5440920u, 0)) goto done2;
    word0 = load<U32>(5440928u, 0);
    value5 = load<U32>(word0, 0);
    if (!value5) goto done2;
    value5 = load<U32>(value5, 12);
    if (!value5) goto done2;
    value4 = 10u;
    value7 = load<U32>(value5, 68);
    value5 = load<U8>(value7, 34);
    if ((value5 & 8u)) goto done2;
    value4 = 9u;
    if ((value5 & 4u)) goto done2;
    value4 = 8u;
    if ((value5 & 2u)) goto done2;
    value4 = 7u;
    if ((value5 & 1u)) goto done2;
    word2 = S32(load<S8>(value7, 33)) >= 0;
    value4 = word2 ? 5u : 6u;
done2:;
    if (load<U8>(5775561u, 0)) {
        value5 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    value5 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5775560u, 0, value5);
done3:;
    if (!value5) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done6;
        if (load<U8>(5775537u, 0)) goto done6;
    }
    value8 = load<F32>(5212196u, 0);
    word2 = indirect1963();
    arg3 = word2 ? 90.0f : 20.0f;
    value8 = value8 * 60.0f;
    if (arg2 < value4) {
        arg4 = ((((arg4 + -24.0f) + -50.0f) + -10.0f) + -35.0f) + value8;
        real0 = ((F32(arg2) * 80.0f) + arg3) + 35.0f;
        goto done5;
    }
    arg4 = ((arg4 + -24.0f) + -25.0f) + ((load<F32>(5212196u, 0) * 24.0f) + value8);
    real0 = (((F32(U32(U32(arg2 == 4294967294u) ? value4 : (arg2 - value4)))) * 57.0f) + arg3) + 25.0f;
    goto done5;
done6:;
    if (arg2 < value4) {
        arg4 = (((arg4 + -24.0f) + -50.0f) + -10.0f) + -35.0f;
        real0 = F32((((F64(arg2) + ((F64((value4 - 1u))) * -0.5)) * 80.0) + (F64((arg3 * 0.5f)))));
        goto done5;
    }
    arg4 = (arg4 + -24.0f) + -25.0f;
    decimal0 = ((U32(arg2 == 4294967294u) ? -1.0 : (F64(S32((arg2 - value4))))) + ((F64((value4 - 1u))) * -0.5)) * 57.0;
    real0 = F32((decimal0 + (F64((arg3 * 0.5f)))));
done5:;
    arg3 = real0;
    store<F32>(arg1, 4, arg4);
    store<F32>(arg1, 0, arg3);
    clientmem::popframe(frame, 16);
}

// 原函式 1189
void growandmovestate(U32 base, U32 src) {
    U32 dest, capacity, oldcapacity, needed, data = 0, size, doubled, end, cursor, limit, next, first, item, child;
    end = load<U32>(base, 4);
    first = load<U32>(base, 0);
    size = sdiv<S32>(end - first, statearrays::statesize);
    needed = size + 1u;
    end = needed;
    if (end < 82595525u) {
        oldcapacity = sdiv<S32>(load<U32>(base, 8) - first, statearrays::statesize);
        doubled = oldcapacity << 1;
        capacity = oldcapacity < 41297762u ? (needed < doubled ? doubled : needed) : 82595524u;
        if (capacity) {
            if (capacity >= 82595525u) goto overflow;
            data = newblock((capacity * statearrays::statesize));
        }
        dest = (size * statearrays::statesize) + data;
        statearrays::takestate<true>(dest, src);
        limit = data + (capacity * statearrays::statesize);
        next = dest + statearrays::statesize;
        cursor = load<U32>(base, 4);
        end = cursor;
        first = load<U32>(base, 0);
        if (end == first) goto empty;
        do {
            dest = dest - statearrays::statesize;
            cursor = cursor - statearrays::statesize;
            statearrays::takestate<false>(dest, cursor);
        } while (cursor != first);
        store<U32>(base, 8, limit);
        cursor = load<U32>(base, 4);
        store<U32>(base, 4, next);
        first = load<U32>(base, 0);
        store<U32>(base, 0, dest);
        if (cursor == first) goto release;
        do {
            item = cursor - statearrays::statesize;
            child = load<U32>(item, 28);
            if (child) {
                store<U32>((cursor - 20u), 0u, child);
                freeblock(child);
            }
            child = load<U32>((cursor - 36u), 0u);
            if (child) {
                store<U32>((cursor - 32u), 0u, child);
                freeblock(child);
            }
            cursor = item;
            end = cursor;
        } while (end != first);
        goto release;
    }
    abortapp();
    __builtin_trap();
overflow:;
    browserhooks413();
    __builtin_trap();
empty:;
    store<U32>(base, 8, limit);
    store<U32>(base, 4, next);
    store<U32>(base, 0, dest);
release:;
    if (first) {
        freeblock(first);
    }
}

// 原函式 1191
void assignrecordarray(U32 base, U32 count, U32 src) {
    using namespace statearrays;
    const range array{base};
    U32 limit = array.limit();
    const U32 first = array.begin();
    if (count <= sdiv<S32>(limit - first, recordsize)) {
        U32 end = array.end();
        const U32 size = sdiv<S32>(end - first, recordsize);
        assignprefix(first, count > size ? size : count, src);
        if (count > size) {
            const U32 next = end + (count - size) * recordsize;
            do {
                initrecord(end, src);
                end += recordsize;
            } while (end != next);
            array.setend(next);
            return;
        }
        array.setend(first + count * recordsize);
        return;
    }
    if (first) {
        array.setend(first);
        freeblock(first);
        store<U32>(base, 8, 0u);
        store<U64>(base, 0, 0ull);
        limit = 0u;
    }
    if (count <= maxrecords) {
        const U32 capacity = recordcapacity(sdiv<S32>(limit, recordsize), count);
        if (capacity > maxrecords) goto overflow;
        const U32 bytes = capacity * recordsize;
        const U32 data = newblock(bytes);
        store<U32>(base, 0, data);
        array.setend(data);
        store<U32>(base, 8, bytes + data);
        array.setend(fillrecords(data, count * recordsize, src));
        return;
    }
overflow:
    abortapp();
    __builtin_trap();
}

// 原函式 1230
void browserhooks1230(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1;
    U64 value14 = 0, value15 = 0, value16 = 0, value17 = 0, wide0;
    value5 = stackptr + 4294967232u;
    stackptr = value5;
    value3 = U32((arg2 >> (32ull & 63)));
    word0 = value3;
    if (!word0) goto done3;
    value9 = U32(arg2);
    do {
        value4 = load<U8>(value9, 0);
        value2 = value4 - 9u;
        word0 = value2;
        if (word0 > 23u) goto done5;
        if (!((1u << (value2 & 31)) & 8388635u)) goto done5;
        ++value9;
        --value3;
    } while (value3);
    goto done3;
done5:;
    do {
        value2 = value3 - 1u;
        value11 = U32(load<U8>((value9 + value2), 0u)) - 9u;
        if (value11 > 23u) goto done7;
        if (!((1u << (value11 & 31)) & 8388635u)) goto done7;
        value3 = value2;
    } while (value3);
    goto done3;
done7:;
    if (value4 == 35u) goto done3;
    value2 = recordreaders492(value9, 61u, value3);
    value2 = value2 ? (value2 - value9) : 4294967295u;
    switch ((value2 + 1u)) {
        case 0: goto done3;
        case 1: goto done9;
        default: goto done8;
    }
done9:;
    store<U32>(value5, 4, value9);
    store<U32>(value5, 0, value3);
    recordwriters381(377162u, value5);
    goto done3;
done8:;
    value11 = U32(value2 > value3) ? value3 : value2;
    if (value11 != 16u) goto done10;
    if (comparebytes(value9, 395647u, 16u)) goto done10;
    if (value2 >= value3) goto done2;
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    if (!value4) goto done10;
    ++value2;
    store<U32>(value4, 4, (value3 - value2));
    store<U32>(value4, 0, (value2 + value9));
done10:;
    value10 = load<U32>(arg1, 4);
    value16 = U64(value9) | (U64(value11) << (32ull & 63));
    arg2 = value16;
    value6 = U32(arg2);
    value4 = U32((arg2 >> (32ull & 63)));
    if (value4 < 4u) {
        value7 = value6;
        value8 = value4;
        value3 = value8;
        word0 = value3;
        goto done11;
    }
    value3 = value4 - 4u;
    word0 = value3;
    if (word0 & 4u) {
        value2 = value4;
        value8 = value2;
        word0 = value8;
        word0 = value6;
        goto done13;
    }
    value2 = load<U32>(value6, 0) * 1540483477u;
    value8 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value4 * 1540483477u);
    value2 = value3;
    word0 = value6 + 4u;
done13:;
    value7 = word0;
    if (value3 < 4u) goto done11;
    value3 = value2;
    do {
        value2 = load<U32>(value7, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value7, 0) * 1540483477u;
        value8 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value8 * 1540483477u)) * 1540483477u);
        value7 = value7 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done11:;
    switch ((value3 - 1u)) {
        case 0: goto done17;
        case 1: goto done18;
        case 2: goto done19;
        default: goto done16;
    }
done19:;
    value8 = (U32(load<U8>(value7, 2)) << 16) ^ value8;
done18:;
    value8 = (U32(load<U8>(value7, 1)) << 8) ^ value8;
done17:;
    value8 = (value8 ^ U32(load<U8>(value7, 0))) * 1540483477u;
done16:;
    value2 = ((value8 >> 13) ^ value8) * 1540483477u;
    arg2 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    arg2 = (arg2 >> (32ull & 63)) ^ arg2;
    value17 = (arg2 & 127ull) * 72340172838076673ull;
    value3 = U32(arg2) >> 7;
    value12 = load<U32>(value10, 4);
    value13 = load<U32>(value10, 0);
    value10 = load<U32>(value10, 12);
    value7 = 0u;
    if (!value4) {
    repeat24:;
        value4 = value3 & value10;
        value15 = load<U64>((value13 + value4), 0u);
        arg2 = value15 ^ value17;
        value14 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value14)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value4) & value10;
                value2 = value12 + (value3 * 12u);
                word0 = value2;
                if (load<U64>(word0, 0) < 4294967296ull) goto done22;
                value14 = (value14 - 1ull) & value14;
                wide0 = value14;
            } while (!U32(!wide0));
        }
        word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done21;
        value7 = value7 + 8u;
        value3 = value7 + value4;
        goto repeat24;
    }
repeat27:;
    value8 = value3 & value10;
    value15 = load<U64>((value13 + value8), 0u);
    arg2 = value15 ^ value17;
    value14 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value8) & value10;
            value2 = value12 + (value3 * 12u);
            arg2 = load<U64>(value2, 0);
            if (value4 == (U32((arg2 >> (32ull & 63))))) {
                if (!comparebytes(U32(arg2), value6, value4)) goto done22;
            }
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done21;
    value7 = value7 + 8u;
    value3 = value7 + value8;
    goto repeat27;
done22:;
    store<U32>(value5, 52, value2);
    store<U32>(value5, 48, (value3 + value13));
    goto done20;
done21:;
    store<U32>(value5, 48, (value10 + value13));
done20:;
    word0 = load<U32>(value5, 48);
    value12 = load<U32>(arg1, 4);
    word1 = load<U32>(value12, 0);
    if (word0 != (word1 + load<U32>(value12, 12))) goto done3;
    value7 = load<U32>(value12, 8);
    store<U32>(value5, 40, value7);
    store<U64>(value5, 32, value16);
    store<U32>(value5, 60, (value5 + 40u));
    store<U32>(value5, 56, (value5 + 32u));
    value3 = value9;
    value6 = value11;
    value4 = value6;
    if (value4 < 4u) goto done31;
    value4 = value11 - 4u;
    if (value4 & 4u) {
        value2 = value11;
        value6 = value2;
        word0 = value6;
        word0 = value9;
        goto done32;
    }
    value2 = load<U32>(value9, 0) * 1540483477u;
    value6 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value11 * 1540483477u);
    value2 = value4;
    word0 = value9 + 4u;
done32:;
    value3 = word0;
    if (value4 < 4u) goto done31;
    value4 = value2;
    do {
        value2 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value3, 0) * 1540483477u;
        value6 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value6 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done31:;
    value8 = (value5 + 56u) | 4u;
    switch ((value4 - 1u)) {
        case 0: goto done36;
        case 1: goto done37;
        case 2: goto done38;
        default: goto done35;
    }
done38:;
    value6 = (U32(load<U8>(value3, 2)) << 16) ^ value6;
done37:;
    value6 = (U32(load<U8>(value3, 1)) << 8) ^ value6;
done36:;
    value6 = (value6 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done35:;
    value4 = value5 + 16u;
    value2 = ((value6 >> 13) ^ value6) * 1540483477u;
    arg2 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value3 = value5 + 56u;
    buffers2346(value4, value12, value16, (U32(((arg2 >> (32ull & 63)) ^ arg2))), value3, value8);
    value2 = load<U32>(arg1, 8);
    store<U32>(value5, 40, value11);
    store<U32>(value5, 36, value9);
    store<U32>(value5, 32, value7);
    arg1 = value5 + 32u;
    store<U32>(value5, 60, (arg1 | 4u));
    store<U32>(value5, 56, arg1);
    arg2 = U64(value7) * 3432918353ull;
    recordwriters2344(value4, value2, value7, (U32(((arg2 >> (32ull & 63)) ^ arg2))), value3, (value3 | 4u));
done3:;
    clientmem::popframe(value5, 64);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1242
void browserhooks1242(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    if (load<U32>(input, 316)) {
        freeblock(load<U32>(input, 304));
        store<U32>(input, 324, 0u);
        store<U32>(input, 316, 0u);
        store<U64>(input, 308, 0ull);
        store<U32>(input, 304, 4429392u);
    }
    store<U32>(input, 292, 0u);
    freeblock(load<U32>(input, 300));
    if (load<U32>(input, 280)) {
        freeblock(load<U32>(input, 268));
        store<U32>(input, 288, 0u);
        store<U32>(input, 280, 0u);
        store<U64>(input, 272, 0ull);
        store<U32>(input, 268, 4429392u);
    }
    value2 = load<U32>(input, 228);
    if (value2 != 4294967295u) {
        value1 = load<U32>(input, 200);
        if (value1) {
            store<U32>(value1, 196, load<U32>(input, 196));
            goto done5;
        }
        if (load<U32>(clientmem::activehead, 0) != input) goto done5;
        store<U32>(clientmem::activehead, 0, load<U32>(input, 196));
    done5:;
        value3 = load<U32>(input, 196);
        if (value3) {
            store<U32>(value3, 200, value1);
        }
        store<U64>(input, 196, 0ull);
        releasecanvasid(value2);
        store<U32>(input, 228, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(input, 196)) goto done9;
    if (load<U32>(input, 200)) goto done9;
    if (!(load<U32>(clientmem::activehead, 0) != input)) {
    done9:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 1248
void browserhooks1248(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U64 value6 = 0, value7 = 0;
    value5 = arg1 == arg2;
    if (!value5) {
        value4 = load<U32>(arg1, 228);
        if (value4 != 4294967295u) {
            value2 = load<U32>(arg1, 200);
            if (value2) {
                store<U32>(value2, 196, load<U32>(arg1, 196));
                goto done5;
            }
            if (load<U32>(clientmem::activehead, 0) != arg1) goto done5;
            store<U32>(clientmem::activehead, 0, load<U32>(arg1, 196));
        done5:;
            value3 = load<U32>(arg1, 196);
            if (value3) {
                store<U32>(value3, 200, value2);
            }
            store<U64>(arg1, 196, 0ull);
            releasecanvasid(value4);
            store<U32>(arg1, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(arg1, 196)) goto done2;
        if (load<U32>(arg1, 200)) goto done2;
        if (load<U32>(clientmem::activehead, 0) == arg1) goto done2;
        movecanvas(arg1, arg2);
    }
    store<U32>(arg1, 232, load<U32>(arg2, 232));
    store<U32>(arg1, 236, load<U32>(arg2, 236));
    store<U64>(arg1, 240, load<U64>(arg2, 240));
    store<U64>(arg1, 248, load<U64>(arg2, 248));
    store<U64>(arg1, 256, load<U64>(arg2, 256));
    store<U32>(arg1, 264, load<U32>(arg2, 264));
    value2 = load<U32>(arg2, 268);
    store<U32>(arg2, 268, 4429392u);
    value6 = load<U64>(arg2, 272);
    store<U32>(arg2, 272, 0u);
    value4 = load<U32>(arg2, 280);
    store<U64>(arg2, 276, 0ull);
    value3 = load<U32>(arg2, 288);
    store<U32>(arg2, 288, 0u);
    store<U64>(arg1, 272, value6);
    store<U32>(arg1, 288, value3);
    value3 = load<U32>(arg1, 268);
    store<U32>(arg1, 268, value2);
    value2 = load<U32>(arg1, 280);
    store<U32>(arg1, 280, value4);
    if (value2) {
        freeblock(value3);
    }
    if (!value5) {
        store<U32>(arg1, 292, 0u);
        freeblock(load<U32>(arg1, 300));
        store<U32>(arg1, 300, 0u);
        store<U64>(arg1, 292, 0ull);
        store<U32>(arg1, 292, load<U32>(arg2, 292));
        store<U32>(arg1, 296, load<U32>(arg2, 296));
        store<U32>(arg1, 300, load<U32>(arg2, 300));
        store<U32>(arg2, 300, 0u);
        store<U64>(arg2, 292, 0ull);
    }
    value6 = load<U64>(arg2, 304);
    store<U32>(arg2, 304, 4429392u);
    store<U32>(arg2, 308, 0u);
    value7 = load<U64>(arg2, 312);
    store<U64>(arg2, 312, 0ull);
    value2 = load<U32>(arg2, 324);
    store<U32>(arg2, 324, 0u);
    store<U32>(arg1, 324, value2);
    arg2 = load<U32>(arg1, 316);
    store<U64>(arg1, 312, value7);
    value2 = load<U32>(arg1, 304);
    store<U64>(arg1, 304, value6);
    if (arg2) {
        freeblock(value2);
    }
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1252
U32 browserhooks1252(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word2, word3;
    U64 value14 = 0, value15 = 0, value16 = 0, wide1, wide0;
    F64 value17 = 0, value18 = 0;
    value3 = load<U32>(arg1, 0);
    switch (value3) {
        case 0: goto done3;
        case 1: goto done5;
        default: goto done4;
    }
done5:;
    if (load<U32>(arg2, 0) != 1u) goto done2;
    word0 = load<U8>(arg1, 8);
    return U32(word0 == U32(load<U8>(arg2, 8)));
done4:;
    if ((value3 & 4294967291u) == 2u) {
        value4 = load<U32>(arg2, 0);
        word0 = value4;
        if ((word0 & 4294967291u) != 2u) goto done2;
        if (value3 != 6u) {
            value17 = load<F64>(arg1, 8);
            goto done8;
        }
        store<U32>(arg1, 0, 2u);
        value17 = F64(S64(load<U64>(arg1, 8)));
        store<F64>(arg1, 8, value17);
        value4 = load<U32>(arg2, 0);
    done8:;
        if ((value4 & 4294967291u) != 2u) goto done6;
        if (value4 != 6u) {
            return U32(value17 == load<F64>(arg2, 8));
        }
        store<U32>(arg2, 0, 2u);
        value18 = F64(S64(load<U64>(arg2, 8)));
        store<F64>(arg2, 8, value18);
        return U32(value17 == value18);
    }
    switch ((value3 - 3u)) {
        case 0: goto done13;
        case 1: goto done12;
        case 2: goto done11;
        default: goto done6;
    }
done13:;
    if (load<U32>(arg2, 0) != 3u) goto done2;
    arg1 = load<U32>(arg1, 8);
    word0 = load<U32>(arg1, 4);
    value5 = load<U8>(arg1, 11);
    value4 = S32((value5 << 24)) >> (24 & 31);
    value3 = U32(S32(value4) < 0) ? word0 : value5;
    word0 = value3;
    arg2 = load<U32>(arg2, 8);
    word1 = load<U32>(arg2, 4);
    value6 = load<U8>(arg2, 11);
    word2 = value6;
    value6 = S32((value6 << 24)) >> (24 & 31);
    if (word0 != U32(U32(S32(value6) < 0) ? word1 : word2)) goto done2;
    word0 = load<U32>(arg2, 0);
    arg2 = U32(U32(S32(value6) < 0) ? word0 : arg2);
    value2 = S32(value4) < 0;
    word0 = value2;
    if (!word0) {
        if (value4) goto done14;
        return 1u;
    }
    if (!value3) {
        return 1u;
    }
    word0 = load<U32>(arg1, 0);
    return U32(!(comparebytes((value2 ? word0 : arg1), arg2, value3)));
done14:;
    do {
        value4 = load<U8>(arg1, 0);
        value3 = load<U8>(arg2, 0);
        value2 = U32(value4 == value3);
        if (value3 != value4) goto done2;
        ++arg2;
        ++arg1;
        --value5;
    } while (value5);
    goto done2;
done12:;
    if (load<U32>(arg2, 0) != 4u) goto done2;
    arg1 = load<U32>(arg1, 8);
    value4 = load<U32>(arg1, 4);
    arg1 = load<U32>(arg1, 0);
    word0 = value4 - arg1;
    arg2 = load<U32>(arg2, 8);
    word1 = load<U32>(arg2, 4);
    arg2 = load<U32>(arg2, 0);
    word2 = arg2;
    if (word0 != (word1 - word2)) goto done2;
    if (arg1 == value4) {
        return 1u;
    }
    do {
        value2 = browserhooks1252(arg1, arg2);
        word0 = value2;
        if (!word0) goto done2;
        arg2 = arg2 + 16u;
        arg1 = arg1 + 16u;
        word0 = arg1;
    } while (word0 != value4);
    goto done2;
done11:;
    if (load<U32>(arg2, 0) != 5u) goto done2;
    value3 = load<U32>(arg1, 8);
    word0 = load<U32>(value3, 8);
    arg2 = load<U32>(arg2, 8);
    word1 = arg2;
    if (word0 != load<U32>(word1, 8)) goto done2;
    word2 = load<U32>(value3, 12);
    value6 = word2 > load<U32>(arg2, 12);
    value2 = value6 ? arg2 : value3;
    value5 = load<U32>(value2, 4);
    arg1 = load<U32>(value2, 0);
    word0 = arg1;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value4 = arg1;
        goto done20;
    }
    value4 = arg1;
    do {
        value14 = load<U64>(value4, 0);
        wide1 = (((value14 >> (7ull & 63)) & (value14 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value5 = value5 + (value7 << 5);
        value4 = value4 + value7;
        word0 = value4;
    } while (S32(load<S8>(word0, 0)) < (-1));
done20:;
    value12 = arg1 + load<U32>(value2, 12);
    word0 = value12;
    if (word0 == value4) {
        return 1u;
    }
    value6 = value6 ? value3 : arg2;
repeat24:;
    word0 = load<U32>(value5, 0);
    arg1 = load<U8>(value5, 11);
    value2 = S32(S8(arg1)) < 0;
    arg2 = value2 ? word0 : value5;
    word0 = load<U32>(value5, 4);
    arg1 = value2 ? word0 : arg1;
    word0 = arg1;
    if (word0 < 4u) {
        value2 = arg1;
        value3 = value2;
        word0 = value3;
        goto done25;
    }
    value3 = arg1 - 4u;
    word0 = value3;
    if (word0 & 4u) {
        value2 = arg1;
        goto done27;
    }
    value2 = load<U32>(arg2, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (arg1 * 1540483477u);
    arg2 = arg2 + 4u;
    arg1 = value3;
done27:;
    if (value3 < 4u) goto done25;
    do {
        value3 = load<U32>(arg2, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(arg2, 0) * 1540483477u;
        value2 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        arg2 = arg2 + 8u;
        arg1 = arg1 - 8u;
        value3 = arg1;
        word0 = value3;
    } while (arg1 > 3u);
done25:;
    switch ((value3 - 1u)) {
        case 0: goto done31;
        case 1: goto done32;
        case 2: goto done33;
        default: goto done30;
    }
done33:;
    value2 = (U32(load<U8>(arg2, 2)) << 16) ^ value2;
done32:;
    value2 = (U32(load<U8>(arg2, 1)) << 8) ^ value2;
done31:;
    value2 = (value2 ^ U32(load<U8>(arg2, 0))) * 1540483477u;
done30:;
    arg1 = ((value2 >> 13) ^ value2) * 1540483477u;
    value14 = (U64(((arg1 >> 15) ^ arg1))) * 3432918353ull;
    value14 = (value14 >> (32ull & 63)) ^ value14;
    value16 = (value14 & 127ull) * 72340172838076673ull;
    arg2 = U32(value14) >> 7;
    value7 = value5 + 16u;
    value8 = load<U32>(value6, 12);
    value9 = 0u;
repeat34:;
    value10 = arg2 & value8;
    word0 = value10 + load<U32>(value6, 0);
    value15 = load<U64>(word0, 0);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            word0 = load<U32>(value6, 4);
            value3 = word0 + ((((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value10) & value8) << 5);
            word0 = load<U32>(value3, 4);
            value2 = load<U8>(value3, 11);
            value13 = S32((value2 << 24)) >> (24 & 31);
            arg1 = S32(value13) < 0;
            value11 = arg1 ? word0 : value2;
            word0 = value11;
            word1 = load<U32>(value5, 4);
            arg2 = load<U8>(value5, 11);
            word2 = arg2;
            arg2 = S32(S8(arg2)) < 0;
            word3 = arg2;
            if (word0 != (word3 ? word1 : word2)) goto done38;
            word0 = load<U32>(value5, 0);
            arg2 = arg2 ? word0 : value5;
            if (!arg1) {
                arg1 = value3;
                if (!value13) goto done40;
                do {
                    word0 = load<U8>(arg1, 0);
                    if (word0 != U32(load<U8>(arg2, 0))) goto done38;
                    ++arg2;
                    ++arg1;
                    --value2;
                } while (value2);
                goto done40;
            }
            if (!value11) {
            done40:;
                if (!(browserhooks1252((value3 + 16u), value7))) goto done38;
                goto done35;
            }
            word0 = load<U32>(value3, 0);
            if ((comparebytes((arg1 ? word0 : value3), arg2, value11))) goto done38;
            if ((browserhooks1252((value3 + 16u), value7))) goto done35;
        done38:;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    value2 = 0u;
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done2;
    value9 = value9 + 8u;
    arg2 = value9 + value10;
    goto repeat34;
done35:;
    value5 = value5 + 32u;
    arg2 = value4 + 1u;
    if (S32(load<S8>(value4, 1)) <= (-2)) {
        do {
            value14 = load<U64>(arg2, 0);
            wide1 = (((value14 >> (7ull & 63)) & (value14 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            arg1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value5 = value5 + (arg1 << 5);
            arg2 = arg1 + arg2;
            word0 = arg2;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value2 = 1u;
    value4 = arg2;
    word1 = value4;
    if (value12 != word1) goto repeat24;
    goto done2;
done6:;
    abortapp();
    __builtin_trap();
done3:;
    value2 = U32(!load<U32>(arg2, 0));
done2:;
    return value2;
}

// 原函式 1257
void browserhooks1257(U32 arg1, U64 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word3;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value7 = arg2 >> (32ull & 63);
    value4 = U32(value7);
    if (value4 < 4294967280u) {
        if (value4 >= 11u) {
            value6 = (value4 + 16u) & 4294967280u;
            value5 = newblock(value6);
            store<U32>(frame, 8, (value6 | 2147483648u));
            store<U32>(frame, 0, value5);
            store<U32>(frame, 4, value4);
            goto done4;
        }
        store<U8>(frame, 11, value7);
        value5 = frame;
        if (value4) {
        done4:;
            word0 = copymemory(value5, U32(arg2), value4);
        }
        store<U8>((value4 + value5), 0u, 0u);
        word1 = load<U32>(frame, 0);
        word3 = S32(load<S8>(frame, 11)) < 0;
        indirect410(arg1, (word3 ? word1 : frame));
        textview{frame}.release();
        store<U16>(arg1, 428, U32(load<U16>(arg3, 0)));
        store<U8>(arg1, 430, U32(load<U8>(arg3, 2)));
        store<U64>(arg1, 432, 0ull);
        store<U64>(arg1, 440, 0ull);
        store<U64>(arg1, 448, 0ull);
        store<U64>(arg1, 456, 0ull);
        clientmem::popframe(frame, 16);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1273
void browserhooks1273(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 value11 = 0, value12 = 0, word0;
    store<U32>(arg1, 0, 4423752u);
    if (arg3 >= 4294967280u) goto done2;
    if (arg3 >= 11u) {
        value12 = (arg3 + 16u) & 4294967280u;
        value11 = newblock(value12);
        store<U32>(arg1, 12, (value12 | 2147483648u));
        store<U32>(arg1, 4, value11);
        store<U32>(arg1, 8, arg3);
        goto done4;
    }
    value11 = arg1 + 4u;
    store<U8>(arg1, 15, arg3);
    if (arg3) {
    done4:;
        word0 = copymemory(value11, arg2, arg3);
    }
    store<U8>((arg3 + value11), 0u, 0u);
    if (arg5 >= 4294967280u) goto done2;
    if (arg5 >= 11u) {
        arg2 = (arg5 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 24, (arg2 | 2147483648u));
        store<U32>(arg1, 16, arg3);
        store<U32>(arg1, 20, arg5);
        goto done7;
    }
    arg3 = arg1 + 16u;
    store<U8>(arg1, 27, arg5);
    if (arg5) {
    done7:;
        word0 = copymemory(arg3, arg4, arg5);
    }
    store<U8>((arg3 + arg5), 0u, 0u);
    if (arg7 >= 4294967280u) goto done2;
    if (arg7 >= 11u) {
        arg2 = (arg7 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 36, (arg2 | 2147483648u));
        store<U32>(arg1, 28, arg3);
        store<U32>(arg1, 32, arg7);
        goto done10;
    }
    arg3 = arg1 + 28u;
    store<U8>(arg1, 39, arg7);
    if (arg7) {
    done10:;
        word0 = copymemory(arg3, arg6, arg7);
    }
    store<U8>((arg3 + arg7), 0u, 0u);
    if (arg9 >= 4294967280u) goto done2;
    if (arg9 >= 11u) {
        arg2 = (arg9 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 48, (arg2 | 2147483648u));
        store<U32>(arg1, 40, arg3);
        store<U32>(arg1, 44, arg9);
        goto done13;
    }
    arg3 = arg1 + 40u;
    store<U8>(arg1, 51, arg9);
    if (arg9) {
    done13:;
        word0 = copymemory(arg3, arg8, arg9);
    }
    store<U8>((arg3 + arg9), 0u, 0u);
    store<U32>(arg1, 60, 0u);
    store<U64>(arg1, 52, 0ull);
    if (arg11 >= 4294967280u) goto done2;
    if (arg11 >= 11u) {
        arg2 = (arg11 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 72, (arg2 | 2147483648u));
        store<U32>(arg1, 64, arg3);
        store<U32>(arg1, 68, arg11);
        goto done16;
    }
    arg3 = arg1 + 64u;
    store<U8>(arg1, 75, arg11);
    if (arg11) {
    done16:;
        word0 = copymemory(arg3, arg10, arg11);
    }
    store<U8>((arg3 + arg11), 0u, 0u);
    store<U64>(arg1, 76, 0ull);
    store<U8>(arg1, 104, 0u);
    store<U64>(arg1, 81, 0ull);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1276
void rehashtextvalues(U32 base, U32 mask) {
    U32 buffer = 0, dest = 0, control = 0, src = 0, value = 0, array = 0;
    U32 copy;
    U32 i = 0, oldmask = 0, previous = 0, data = 0, check, ptr;
    U32 nested;
    U32 object;
    U64 bits = 0, found;
    oldmask = load<U32>(base, 12);
    data = load<U32>(base, 4);
    previous = load<U32>(base, 0);
    // 控制區後對齊至八位元組，記錄寬度為 32。
    dest = (mask + 16u) & ~7u;
    buffer = newblock((dest + (mask << 5)));
    store<U32>(base, 0, buffer);
    store<U32>(base, 4, (buffer + dest));
    store<U8>(((fillmemory(buffer, flatset::empty, (mask + 8u))) + mask), 0u, flatset::sentinel);
    store<U32>(base, 12, mask);
    store<U32>(base, 20, U32(U32(U32(mask == 7u) ? 6u : (mask - (mask >> 3))) - load<U32>(base, 8)));
    if (!oldmask) goto finish;
scan:;
    if (S32(U32(load<S8>((i + previous), 0u))) < 0) goto next;
    src = data + (i << 5);
    // 字串鍵：mask 改指向資料，buffer 為剩餘長度，dest 累積混合值。
    check = load<U32>(src, 0);
    buffer = load<U8>(src, 11);
    dest = S32(S8(buffer)) < 0;
    mask = dest ? check : src;
    check = load<U32>(src, 4);
    buffer = dest ? check : buffer;
    check = buffer;
    if (check < 4u) {
        dest = buffer;
        control = dest;
        check = control;
        goto remaining;
    }
    control = buffer - 4u;
    check = control;
    if (check & 4u) {
        dest = buffer;
        goto pairs;
    }
    dest = load<U32>(mask, 0) * flatset::mixer;
    dest = (((dest >> 24) ^ dest) * flatset::mixer) ^ (buffer * flatset::mixer);
    mask = mask + 4u;
    buffer = control;
pairs:;
    if (control < 4u) goto remaining;
    do {
        control = load<U32>(mask, 4) * flatset::mixer;
        check = ((control >> 24) ^ control) * flatset::mixer;
        control = load<U32>(mask, 0) * flatset::mixer;
        dest = check ^ (((((control >> 24) ^ control) * flatset::mixer) ^ (dest * flatset::mixer)) * flatset::mixer);
        mask = mask + 8u;
        buffer = buffer - 8u;
        control = buffer;
        check = control;
    } while (buffer > 3u);
remaining:;
    switch ((control - 1u)) {
        case 0: goto one;
        case 1: goto two;
        case 2: goto three;
        default: goto mixed;
    }
three:;
    dest = (U32(load<U8>(mask, 2)) << 16) ^ dest;
two:;
    dest = (U32(load<U8>(mask, 1)) << 8) ^ dest;
one:;
    dest = (dest ^ U32(load<U8>(mask, 0))) * flatset::mixer;
mixed:;
    control = load<U32>(base, 0);
    value = load<U32>(base, 12);
    dest = flatset::finishhash(dest);
    // dest 為鍵雜湊，mask 改存探測位置，value 是新表遮罩。
    mask = value & (dest >> 7);
    bits = load<U64>((control + mask), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        buffer = 0u;
        do {
            buffer = buffer + 8u;
            mask = (buffer + mask) & value;
            bits = load<U64>((control + mask), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            found = bits;
        } while (!found);
    }
    mask = ((flatset::firstlane(bits)) + mask) & value;
    flatset::mark(base, control, mask, dest & 127u);
    dest = load<U32>(base, 4) + (mask << 5);
    flatset::movetext(dest, src);
    // 鍵已移交。mask 先讀取值的類別，依類別複製 +24 的內容。
    mask = load<U32>(src, 16);
    store<U32>(dest, 16, mask);
    value = src + 16u;
    switch ((mask - 3u)) {
        case 0: goto textcase;
        case 1: goto arraycase;
        case 2: goto objectcase;
        default: goto plain;
    }
textcase:;
    // 字串物件各自配置；只有長字串才另建緩衝區。
    mask = newblock(12u);
    buffer = load<U32>(value, 8);
    check = buffer;
    if (S32(load<S8>(check, 11)) >= 0) {
        store<U64>(mask, 0, load<U64>(buffer, 0));
        store<U32>(mask, 8, load<U32>(buffer, 8));
        store<U32>(dest, 24, mask);
        goto release;
    }
    ptr = load<U32>(buffer, 0);
    initterminatedtext(mask, ptr, load<U32>(buffer, 4));
    store<U32>(dest, 24, mask);
    goto release;
arraycase:;
    // 複製陣列的三指標表頭與每一個 16 位元組的值。
    copy = newblock(12u);
    array = load<U32>(value, 8);
    store<U32>(copy, 8, 0u);
    store<U64>(copy, 0, 0ull);
    mask = load<U32>(array, 4);
    check = mask;
    buffer = load<U32>(array, 0);
    ptr = buffer;
    if (check != ptr) {
        mask = mask - buffer;
        check = mask;
        if (S32(check) < 0) goto overflow;
        buffer = newblock(mask);
        store<U32>(copy, 0, buffer);
        store<U32>(copy, 4, buffer);
        store<U32>(copy, 8, (buffer + (U32(S32(mask) >> (4 & 31)) << 4)));
        mask = load<U32>(array, 0);
        check = mask;
        array = load<U32>(array, 4);
        if (check != array) {
            do {
                buffer = browserhooks450(buffer, mask) + 16u;
                mask = mask + 16u;
                check = mask;
            } while (check != array);
        }
        store<U32>(copy, 4, buffer);
    }
    store<U32>(dest, 24, copy);
    goto release;
objectcase:;
    // 巢狀表有獨立的表頭與元素區。
    nested = newblock(24u);
    object = load<U32>(value, 8);
    store<U32>(dest, 24, browserhooks495(nested, object));
    goto release;
plain:;
    store<U64>(dest, 24, load<U64>(value, 8));
release:;
    // 複製完成才解構原值。
    check = owners420(value);
    textview{src}.release();
next:;
    ++i;
    check = i;
    if (check != oldmask) goto scan;
    freeblock(previous);
finish:;
    return;
overflow:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1295
void browserhooks1295(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word2;
    F64 value16 = 0, value17 = 0, decimal0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    F64 magnitude5;
    U64 wide0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    frame = clientmem::pushframe(1424);
    browserhooks859(input);
    value9 = load<U32>(input, 832);
    word0 = value9;
    if (!word0) goto done3;
    if (S32(value9) > 20000) goto done3;
    value8 = load<U32>(input, 828);
    if (!(S32(value9) > 0)) goto branch4;
    value12 = frame + 472u;
    value5 = frame + 428u;
    value10 = frame + 1288u;
    value11 = frame + 1244u;
    value13 = frame + 880u;
    value14 = frame + 836u;
    value6 = frame + 976u;
repeat5:;
    value7 = value8 + (value3 << 2);
    value2 = load<U32>(value7, 0);
    store<U8>(frame, 974, 0u);
    store<U32>(frame, 944, value13);
    store<U32>(frame, 868, value14);
    store<U16>(frame, 972, 0u);
    store<U32>(frame, 968, 4294967295u);
    store<U64>(frame, 948, 137438953472ull);
    store<U64>(frame, 872, 274877906944ull);
    store<U64>(frame, 828, 274877906944ull);
    store<U64>(frame, 960, 4ull);
    store<U64>(frame, 1400, 4294967296ull);
    store<U64>(frame, 1392, 1ull);
    store<U64>(frame, 1384, 0ull);
    store<U16>(frame, 1381, 0u);
    store<U32>(frame, 1360, 32u);
    store<U32>(frame, 1352, value10);
    store<U32>(frame, 1284, 64u);
    store<U32>(frame, 1276, value11);
    store<U32>(frame, 1240, 64u);
    store<U32>(frame, 1232, value6);
    store<U16>(frame, 956, 0u);
    store<U32>(frame, 824, (frame + 568u));
    store<U8>(frame, 1380, 0u);
    store<U64>(frame, 1372, 18446744069414584320ull);
    store<U16>(frame, 1364, 0u);
    store<U32>(frame, 1356, 0u);
    store<U32>(frame, 1280, 0u);
    store<U32>(frame, 1236, 0u);
    store<U32>(frame, 1368, 4u);
    store<U64>(frame, 1412, 0ull);
    store<U32>(frame, 1408, 0u);
    value16 = load<F64>(value2, 0);
    if (U32(value16 != 0.0) & U32(value16 != 1.0)) goto done6;
repeat7:;
    word1 = load<U32>(value2, 16);
    value2 = value16 != 0.0;
    store<U32>(frame, 160, (load<U32>((word1 + (value2 ? 44u : 64u)), 0u)));
    store<U32>(frame, 112, (value2 ? 1u : 4294967295u));
    value15 = recordwriters751((frame + 160u), (frame + 112u), 0u, 0u);
    word0 = value15;
    if (!word0) goto done6;
    value4 = load<U32>(frame, 160);
    word0 = value4;
    value16 = load<F64>(value4, 0);
    value2 = load<U32>(U32(value4 + U32(U32(value16 != 0.0) ? 44u : 64u)), 0u);
    word1 = value2;
    word2 = value16 < load<F64>(value2, 0);
    if (load<U8>((word2 ? word0 : word1), 89u)) goto done6;
    word0 = recordwriters741(value15, value4, value2, (frame + 568u));
    store<U32>(value7, 0, value2);
    value16 = load<F64>(value2, 0);
    if (value16 == 0.0) goto repeat7;
    if (value16 == 1.0) goto repeat7;
done6:;
    browserhooks859((frame + 568u));
    value2 = load<U32>(frame, 1388);
    word0 = value2;
    if (!word0) goto done8;
    value4 = value3 >> 1;
    word0 = value4;
    if (S32(word0) >= S32(load<U32>(input, 820))) goto done2;
    if (S32(value2) <= 0) goto done2;
    value2 = load<U32>(input, 816) + (value4 * 408u);
    owners471((frame + 112u), load<U32>(frame, 1384), 0u);
    if (value3 & 1u) {
        word0 = browserhooks937(value2, (frame + 112u), 1u);
        goto done9;
    }
    store<U8>(frame, 566, 0u);
    store<U32>(frame, 536, value12);
    store<U32>(frame, 460, value5);
    store<U16>(frame, 564, 0u);
    store<U32>(frame, 560, 4294967295u);
    store<U16>(frame, 548, 0u);
    store<U64>(frame, 540, 137438953472ull);
    store<U64>(frame, 464, 274877906944ull);
    store<U64>(frame, 420, 274877906944ull);
    store<U64>(frame, 552, 4ull);
    value4 = frame + 160u;
    store<U32>(frame, 416, value4);
    word1 = load<U32>(frame, 112);
    value4 = recordwriters1880(value4, word1);
    value7 = frame + 64u;
    owners471(value7, value2, 0u);
    store<U32>(value2, 260, 0u);
    store<U8>(value2, 404, 0u);
    store<U32>(value2, 400, 4294967295u);
    store<U16>(value2, 388, 0u);
    store<U32>(value2, 380, 0u);
    store<U32>(value2, 304, 0u);
    store<U64>(value2, 392, 4ull);
    value7 = browserhooks937(value4, value7, 1u);
    value4 = load<U32>(frame, 64);
    word0 = value4;
    if (!word0) goto done11;
    value15 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value15 - 1u));
    if (value15 != 1u) goto done11;
    indirect371((value4 + 4u));
    freeblock(value4);
done11:;
    word0 = browserhooks546(value2, value7);
    if (!(U32(load<U8>(frame, 544)) & 1u)) goto done12;
    value2 = load<U32>(frame, 536);
    word0 = value2;
    if (!word0) goto done12;
    freeblock(value2);
done12:;
    if (!(U32(load<U8>(frame, 468)) & 1u)) goto done13;
    value2 = load<U32>(frame, 460);
    word0 = value2;
    if (!word0) goto done13;
    freeblock(value2);
done13:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done9;
    value2 = load<U32>(frame, 416);
    word0 = value2;
    if (!word0) goto done9;
    freeblock(value2);
done9:;
    value2 = load<U32>(frame, 112);
    word0 = value2;
    if (!word0) goto done8;
    value4 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value4 - 1u));
    if (value4 != 1u) goto done8;
    indirect371((value2 + 4u));
    freeblock(value2);
done8:;
    if (!(U32(load<U8>(frame, 1404)) & 1u)) goto done14;
    value2 = load<U32>(frame, 1396);
    word0 = value2;
    if (!word0) goto done14;
    freeblock(value2);
done14:;
    value4 = load<U32>(frame, 1388);
    if (value4) {
        value2 = load<U32>(frame, 1384);
        value4 = value2 + (value4 * 408u);
        do {
            if (!(U32(load<U8>(value2, 384)) & 1u)) goto done17;
            value7 = load<U32>(value2, 376);
            word0 = value7;
            if (!word0) goto done17;
            freeblock(value7);
        done17:;
            if (!(U32(load<U8>(value2, 308)) & 1u)) goto done18;
            value7 = load<U32>(value2, 300);
            word0 = value7;
            if (!word0) goto done18;
            freeblock(value7);
        done18:;
            if (!(U32(load<U8>(value2, 264)) & 1u)) goto done19;
            value7 = load<U32>(value2, 256);
            word0 = value7;
            if (!word0) goto done19;
            freeblock(value7);
        done19:;
            value2 = value2 + 408u;
            word0 = value2;
        } while (word0 < value4);
    }
    if (!(U32(load<U8>(frame, 1392)) & 1u)) goto done20;
    value2 = load<U32>(frame, 1384);
    word0 = value2;
    if (!word0) goto done20;
    freeblock(value2);
done20:;
    if (!(U32(load<U8>(frame, 1360)) & 1u)) goto done21;
    value2 = load<U32>(frame, 1352);
    word0 = value2;
    if (!word0) goto done21;
    freeblock(value2);
done21:;
    if (!(U32(load<U8>(frame, 1284)) & 1u)) goto done22;
    value2 = load<U32>(frame, 1276);
    word0 = value2;
    if (!word0) goto done22;
    freeblock(value2);
done22:;
    if (!(U32(load<U8>(frame, 1240)) & 1u)) goto done23;
    value2 = load<U32>(frame, 1232);
    word0 = value2;
    if (!word0) goto done23;
    freeblock(value2);
done23:;
    if (!(U32(load<U8>(frame, 952)) & 1u)) goto done24;
    value2 = load<U32>(frame, 944);
    word0 = value2;
    if (!word0) goto done24;
    freeblock(value2);
done24:;
    if (!(U32(load<U8>(frame, 876)) & 1u)) goto done25;
    value2 = load<U32>(frame, 868);
    word0 = value2;
    if (!word0) goto done25;
    freeblock(value2);
done25:;
    if (!(U32(load<U8>(frame, 832)) & 1u)) goto done26;
    value2 = load<U32>(frame, 824);
    word0 = value2;
    if (!word0) goto done26;
    freeblock(value2);
done26:;
    ++value3;
    word0 = value3;
    if (word0 != value9) goto repeat5;
branch4:;
    store<U64>(frame, 196, 68719476736ull);
    store<U32>(frame, 192, (frame + 160u));
    store<U64>(frame, 148, 68719476736ull);
    value12 = sdiv<S32>(value9, 2u);
    store<U32>(frame, 144, (frame + 112u));
    value2 = 0u;
    if (S32(value9) >= 18) {
        value3 = value12 << 2;
        word0 = value3;
        if (!word0) {
            value4 = 0u;
            goto done30;
        }
        value2 = U32(value3 > 32768u) ? 4095u : 7u;
        word1 = value2;
        value2 = value2 ^ 4294967295u;
        value4 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
        value2 = allocblock(value4);
        if ((value2 ? 0u : value4)) goto done27;
        if (!value2) goto done28;
        value3 = load<U32>(frame, 196) << 2;
        word0 = value3;
        if (!word0) goto done30;
        word1 = load<U32>(frame, 192);
        word0 = copymemory(value2, word1, value3);
    done30:;
        if (!(U32(load<U8>(frame, 200)) & 1u)) goto done32;
        value3 = load<U32>(frame, 192);
        word0 = value3;
        if (!word0) goto done32;
        freeblock(value3);
    done32:;
        store<U32>(frame, 192, value2);
        store<U32>(frame, 200, ((value4 >> 1) | 1u));
        value2 = load<U32>(frame, 148);
    }
    if (S32(value2) >= S32(value12)) goto done33;
    if (S32((load<U32>(frame, 152) >> 1)) >= S32(value12)) goto done33;
    value3 = value12 << 2;
    word0 = value3;
    if (!word0) {
        value4 = 0u;
        value5 = 0u;
        goto done34;
    }
    value2 = U32(value3 > 32768u) ? 4095u : 7u;
    word1 = value2;
    value2 = value2 ^ 4294967295u;
    value5 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
    value4 = allocblock(value5);
    if ((value4 ? 0u : value5)) goto done27;
    if (!value4) goto done28;
    value2 = load<U32>(frame, 148);
done34:;
    value3 = value2 << 2;
    if (value3) {
        word1 = load<U32>(frame, 144);
        word0 = copymemory(value4, word1, value3);
    }
    if (!(U32(load<U8>(frame, 152)) & 1u)) goto done37;
    value3 = load<U32>(frame, 144);
    word0 = value3;
    if (!word0) goto done37;
    freeblock(value3);
done37:;
    store<U32>(frame, 144, value4);
    store<U32>(frame, 152, ((value5 >> 1) | 1u));
done33:;
    if (S32(value9) > 1) {
        value4 = 0u;
        do {
            value3 = load<U32>(frame, 196);
            word0 = value3;
            if (S32(word0) < S32((load<U32>(frame, 200) >> 1))) {
                store<U32>((load<U32>(frame, 192) + (value3 << 2)), 0u, 2147483647u);
                goto done41;
            }
            if (S32(value3) >= 1073741823) goto done38;
            value2 = value3 + 1u;
            if (S32(value3) >= 0) {
                value16 = F64(S32(value2)) * 1.5;
                magnitude = __builtin_fabs(value16);
                if (magnitude < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value16);
                    goto done44;
                }
                wide0 = 9223372036854775808ull;
            done44:;
                word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
                goto done43;
            }
            word0 = value2;
        done43:;
            value3 = word0 << 2;
            value2 = U32(value3 > 32768u) ? 4095u : 7u;
            word1 = value3 + value2;
            value2 = value2 ^ 4294967295u;
            value2 = U32(value2 < value3) ? value3 : (word1 & value2);
            value3 = allocblock(value2);
            if ((value3 ? 0u : value2)) goto done27;
            if (!value3) goto done28;
            store<U32>((value3 + (load<U32>(frame, 196) << 2)), 0u, 2147483647u);
            value5 = load<U32>(frame, 196) << 2;
            if (value5) {
                word1 = load<U32>(frame, 192);
                word0 = copymemory(value3, word1, value5);
            }
            if (!(U32(load<U8>(frame, 200)) & 1u)) goto done47;
            value5 = load<U32>(frame, 192);
            word0 = value5;
            if (!word0) goto done47;
            freeblock(value5);
        done47:;
            store<U32>(frame, 192, value3);
            store<U32>(frame, 200, ((value2 >> 1) | 1u));
        done41:;
            store<U32>(frame, 196, (load<U32>(frame, 196) + 1u));
            value3 = load<U32>(frame, 148);
            word0 = value3;
            if (S32(word0) < S32((load<U32>(frame, 152) >> 1))) {
                store<U32>((load<U32>(frame, 144) + (value3 << 2)), 0u, 2147483647u);
                goto done48;
            }
            if (S32(value3) >= 1073741823) goto done38;
            value2 = value3 + 1u;
            if (S32(value3) >= 0) {
                value16 = F64(S32(value2)) * 1.5;
                magnitude2 = __builtin_fabs(value16);
                if (magnitude2 < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value16);
                    goto done51;
                }
                wide0 = 9223372036854775808ull;
            done51:;
                word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
                goto done50;
            }
            word0 = value2;
        done50:;
            value3 = word0 << 2;
            value2 = U32(value3 > 32768u) ? 4095u : 7u;
            word1 = value3 + value2;
            value2 = value2 ^ 4294967295u;
            value2 = U32(value2 < value3) ? value3 : (word1 & value2);
            value3 = allocblock(value2);
            if ((value3 ? 0u : value2)) goto done27;
            if (!value3) goto done28;
            store<U32>((value3 + (load<U32>(frame, 148) << 2)), 0u, 2147483647u);
            value5 = load<U32>(frame, 148) << 2;
            if (value5) {
                word1 = load<U32>(frame, 144);
                word0 = copymemory(value3, word1, value5);
            }
            if (!(U32(load<U8>(frame, 152)) & 1u)) goto done54;
            value5 = load<U32>(frame, 144);
            word0 = value5;
            if (!word0) goto done54;
            freeblock(value5);
        done54:;
            store<U32>(frame, 144, value3);
            store<U32>(frame, 152, ((value2 >> 1) | 1u));
        done48:;
            store<U32>(frame, 148, (load<U32>(frame, 148) + 1u));
            ++value4;
            word0 = value4;
        } while (word0 != value12);
    }
    store<U64>(frame, 636, 68719476736ull);
    value15 = value9 - 1u;
    value13 = value15 * value9;
    value10 = sdiv<S32>(value13, 2u);
    store<U32>(frame, 632, (frame + 568u));
    if (S32(value13) >= 2) {
        if (value10 < 9u) goto done58;
        if (value10 >= 536870912u) goto done38;
        value3 = value10 << 3;
        word0 = value3;
        if (!word0) {
            value4 = 0u;
            value2 = 0u;
            goto done60;
        }
        value2 = U32(value3 > 32768u) ? 4095u : 7u;
        word1 = value2;
        value2 = value2 ^ 4294967295u;
        value4 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
        value2 = allocblock(value4);
        if ((value2 ? 0u : value4)) goto done27;
        if (!value2) goto done28;
        value3 = load<U32>(frame, 636) << 3;
        word0 = value3;
        if (!word0) goto done60;
        word1 = load<U32>(frame, 632);
        word0 = copymemory(value2, word1, value3);
    done60:;
        if (!(U32(load<U8>(frame, 640)) & 1u)) goto done62;
        value3 = load<U32>(frame, 632);
        word0 = value3;
        if (!word0) goto done62;
        freeblock(value3);
    done62:;
        store<U32>(frame, 632, value2);
        store<U32>(frame, 640, ((value4 >> 2) | 1u));
        store<U64>(frame, 100, 68719476736ull);
        store<U32>(frame, 96, (frame + 64u));
        value3 = value10 << 2;
        word0 = value3;
        if (!word0) {
            value5 = 0u;
            value4 = 0u;
            goto done63;
        }
        value2 = U32(value3 > 32768u) ? 4095u : 7u;
        word1 = value2;
        value2 = value2 ^ 4294967295u;
        value5 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
        value4 = allocblock(value5);
        if ((value4 ? 0u : value5)) goto done27;
        if (!value4) goto done28;
        value2 = load<U32>(frame, 100) << 2;
        word0 = value2;
        if (!word0) goto done63;
        word1 = load<U32>(frame, 96);
        word0 = copymemory(value4, word1, value2);
    done63:;
        if (!(U32(load<U8>(frame, 104)) & 1u)) goto done65;
        value2 = load<U32>(frame, 96);
        word0 = value2;
        if (!word0) goto done65;
        freeblock(value2);
    done65:;
        store<U32>(frame, 96, value4);
        store<U32>(frame, 104, ((value5 >> 1) | 1u));
        store<U64>(frame, 52, 68719476736ull);
        store<U32>(frame, 48, (frame + 16u));
        if (value3) goto done57;
        value4 = 0u;
        value2 = 0u;
        goto done56;
    }
    store<U64>(frame, 100, 68719476736ull);
    store<U32>(frame, 96, (frame + 64u));
    store<U64>(frame, 52, 68719476736ull);
    store<U32>(frame, 48, (frame + 16u));
    goto done55;
done58:;
    store<U64>(frame, 100, 68719476736ull);
    store<U32>(frame, 96, (frame + 64u));
    store<U64>(frame, 52, 68719476736ull);
    store<U32>(frame, 48, (frame + 16u));
    goto done55;
done57:;
    value2 = U32(value3 > 32768u) ? 4095u : 7u;
    word1 = value2;
    value2 = value2 ^ 4294967295u;
    value4 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
    value2 = allocblock(value4);
    if ((value2 ? 0u : value4)) goto done27;
    if (!value2) goto done28;
    value3 = load<U32>(frame, 52) << 2;
    word0 = value3;
    if (!word0) goto done56;
    word1 = load<U32>(frame, 48);
    word0 = copymemory(value2, word1, value3);
done56:;
    if (!(U32(load<U8>(frame, 56)) & 1u)) goto done66;
    value3 = load<U32>(frame, 48);
    word0 = value3;
    if (!word0) goto done66;
    freeblock(value3);
done66:;
    store<U32>(frame, 48, value2);
    store<U32>(frame, 56, ((value4 >> 1) | 1u));
done55:;
    if (!(S32(value9) >= 2)) goto branch67;
    value2 = 0u;
    value11 = 0u;
    value5 = 0u;
repeat68:;
    value3 = value2 + 1u;
    word1 = value3;
    if (S32(value9) > S32(word1)) {
        value14 = load<U32>((value8 + (value2 << 2)), 0u);
        value4 = value3;
        do {
            value2 = load<U32>((value8 + (value4 << 2)), 0u);
            value19 = load<F32>(value2, 8);
            value20 = load<F32>(value14, 8);
            value21 = load<F32>(value2, 12);
            value22 = load<F32>(value14, 12);
            value6 = value4 + value11;
            value2 = load<U32>(frame, 52);
            word0 = value2;
            if (S32(word0) < S32((load<U32>(frame, 56) >> 1))) {
                store<U32>((load<U32>(frame, 48) + (value2 << 2)), 0u, value6);
                goto done71;
            }
            if (S32(value2) >= 1073741823) goto done38;
            value7 = value2 + 1u;
            if (S32(value2) >= 0) {
                value16 = F64(S32(value7)) * 1.5;
                magnitude3 = __builtin_fabs(value16);
                if (magnitude3 < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value16);
                    goto done74;
                }
                wide0 = 9223372036854775808ull;
            done74:;
                word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
                goto done73;
            }
            word0 = value7;
        done73:;
            value2 = word0 << 2;
            value7 = U32(value2 > 32768u) ? 4095u : 7u;
            word1 = value2 + value7;
            value7 = value7 ^ 4294967295u;
            value7 = U32(value2 > value7) ? value2 : (word1 & value7);
            value2 = allocblock(value7);
            if ((value2 ? 0u : value7)) goto done27;
            if (!value2) goto done28;
            store<U32>((value2 + (load<U32>(frame, 52) << 2)), 0u, value6);
            value6 = load<U32>(frame, 52) << 2;
            if (value6) {
                word1 = load<U32>(frame, 48);
                word0 = copymemory(value2, word1, value6);
            }
            if (!(U32(load<U8>(frame, 56)) & 1u)) goto done77;
            value6 = load<U32>(frame, 48);
            word0 = value6;
            if (!word0) goto done77;
            freeblock(value6);
        done77:;
            store<U32>(frame, 48, value2);
            store<U32>(frame, 56, ((value7 >> 1) | 1u));
        done71:;
            value16 = F64((value19 - value20));
            decimal0 = value16 * value16;
            value16 = F64((value21 - value22));
            value16 = decimal0 + (value16 * value16);
            store<U32>(frame, 52, (load<U32>(frame, 52) + 1u));
            value2 = load<U32>(frame, 636);
            word0 = value2;
            if (S32(word0) < S32((load<U32>(frame, 640) >> 1))) {
                store<F64>((load<U32>(frame, 632) + (value2 << 3)), 0u, value16);
                goto done78;
            }
            if (S32(value2) >= 536870911) goto done38;
            value6 = value2 + 1u;
            if (S32(value2) >= 0) {
                value17 = F64(S32(value6)) * 1.5;
                magnitude4 = __builtin_fabs(value17);
                if (magnitude4 < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value17);
                    goto done81;
                }
                wide0 = 9223372036854775808ull;
            done81:;
                word0 = U32(S64(wide0) < S64(536870903ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 536870911u;
                goto done80;
            }
            word0 = value6;
        done80:;
            value2 = word0 << 3;
            value6 = U32(value2 > 32768u) ? 4095u : 7u;
            word1 = value2 + value6;
            value6 = value6 ^ 4294967295u;
            value6 = U32(value2 > value6) ? value2 : (word1 & value6);
            value2 = allocblock(value6);
            if ((value2 ? 0u : value6)) goto done27;
            if (!value2) goto done28;
            value7 = load<U32>(frame, 636) << 3;
            store<F64>((value2 + value7), 0u, value16);
            if (value7) {
                word1 = load<U32>(frame, 632);
                word0 = copymemory(value2, word1, value7);
            }
            if (!(U32(load<U8>(frame, 640)) & 1u)) goto done84;
            value7 = load<U32>(frame, 632);
            word0 = value7;
            if (!word0) goto done84;
            freeblock(value7);
        done84:;
            store<U32>(frame, 632, value2);
            store<U32>(frame, 640, ((value6 >> 2) | 1u));
            value2 = load<U32>(frame, 636);
        done78:;
            store<U32>(frame, 636, (value2 + 1u));
            value2 = load<U32>(frame, 100);
            word0 = value2;
            if (S32(word0) < S32((load<U32>(frame, 104) >> 1))) {
                store<U32>((load<U32>(frame, 96) + (value2 << 2)), 0u, value5);
                goto done85;
            }
            if (S32(value2) >= 1073741823) goto done38;
            value6 = value2 + 1u;
            if (S32(value2) >= 0) {
                value16 = F64(S32(value6)) * 1.5;
                magnitude5 = __builtin_fabs(value16);
                if (magnitude5 < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value16);
                    goto done88;
                }
                wide0 = 9223372036854775808ull;
            done88:;
                word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
                goto done87;
            }
            word0 = value6;
        done87:;
            value2 = word0 << 2;
            value6 = U32(value2 > 32768u) ? 4095u : 7u;
            word1 = value2 + value6;
            value6 = value6 ^ 4294967295u;
            value6 = U32(value2 > value6) ? value2 : (word1 & value6);
            value2 = allocblock(value6);
            if ((value2 ? 0u : value6)) goto done27;
            if (!value2) goto done28;
            store<U32>((value2 + (load<U32>(frame, 100) << 2)), 0u, value5);
            value7 = load<U32>(frame, 100) << 2;
            if (value7) {
                word1 = load<U32>(frame, 96);
                word0 = copymemory(value2, word1, value7);
            }
            if (!(U32(load<U8>(frame, 104)) & 1u)) goto done91;
            value7 = load<U32>(frame, 96);
            word0 = value7;
            if (!word0) goto done91;
            freeblock(value7);
        done91:;
            store<U32>(frame, 96, value2);
            store<U32>(frame, 104, ((value6 >> 1) | 1u));
        done85:;
            ++value5;
            store<U32>(frame, 100, (load<U32>(frame, 100) + 1u));
            ++value4;
            word0 = value4;
        } while (word0 != value9);
    }
    value11 = value9 + value11;
    value2 = value3;
    word0 = value2;
    if (word0 != value15) goto repeat68;
branch67:;
    value2 = load<U32>(frame, 96);
    value3 = load<U32>(frame, 100);
    store<U32>(frame, 8, load<U32>(frame, 632));
    if (S32(value3) >= 2) {
        value3 = value3 & 1073741823u;
        recordwriters1809((64u - (U32(__builtin_clzg((value3 - 2u), 32)) << 1)), value2, value3, (frame + 8u));
    }
    if (S32(value13) < 2) goto done93;
    value2 = 0u;
    value3 = value12;
    do {
        if (S32(load<U32>(frame, 100)) <= S32(value2)) goto done2;
        word0 = load<U32>(frame, 96) + (value2 << 2);
        value4 = load<U32>(word0, 0);
        word0 = value4;
        if (S32(word0) < 0) goto done2;
        if (S32(load<U32>(frame, 52)) <= S32(value4)) goto done2;
        value5 = load<U32>(frame, 144);
        value8 = load<U32>(frame, 192);
        word2 = load<U32>(frame, 48) + (value4 << 2);
        value11 = load<U32>(word2, 0);
        value4 = sdiv<S32>(value11, value9);
        value13 = value4 & 1u;
        value14 = S32(value4) >> (1 & 31);
        value6 = (value13 ? value5 : value8) + (value14 << 2);
        word0 = value6;
        if (load<U32>(word0, 0) != 2147483647u) goto done95;
        word0 = value5;
        value4 = value11 - (value4 * value9);
        value5 = value4 & 1u;
        value4 = S32(value4) >> (1 & 31);
        value8 = (value5 ? word0 : value8) + (value4 << 2);
        word0 = value8;
        if (load<U32>(word0, 0) != 2147483647u) goto done95;
        value5 = U32(value5 == value13) ? 4294967295u : 0u;
        store<U32>(value6, 0, (value4 ^ value5));
        store<U32>(value8, 0, (value5 ^ value14));
        --value3;
        word0 = value3;
        if (!word0) goto done93;
    done95:;
        ++value2;
        word0 = value2;
    } while (word0 != value10);
done93:;
    value13 = input + 300u;
    value4 = 0u;
    do {
        if (S32(load<U32>(frame, 196)) <= S32(value4)) goto done2;
        value3 = load<U32>(frame, 192);
        value2 = value3 + (value4 << 2);
        value10 = load<U32>(value2, 0);
        store<U32>(value2, 0, 2147483647u);
        if (S32(value10) < 0) {
            value2 = value10 ^ 4294967295u;
            word0 = value2;
            if (S32(word0) >= S32(load<U32>(frame, 196))) goto done2;
            word0 = value3 + (value2 << 2);
            goto done97;
        }
        if (S32(load<U32>(frame, 148)) <= S32(value10)) goto done2;
        word0 = load<U32>(frame, 144) + (value10 << 2);
    done97:;
        value3 = word0;
        value2 = load<U32>(word0, 0);
        store<U32>(value3, 0, 2147483647u);
        value3 = 1u;
        value5 = 1u;
        if (S32(load<U32>(input, 820)) <= S32(value4)) goto done2;
    repeat99:;
        owners471((frame + 8u), (load<U32>(input, 816) + (value4 * 408u)), 0u);
        value11 = value3 & 1u;
        if (value11) goto done107;
        value8 = load<U32>(input, 260);
        word0 = value8;
        if (!(!word0)) {
            if (S32(value8) <= 0) goto done2;
            if ((value5 & 1u)) goto done107;
            value8 = load<U32>(frame, 8);
            word0 = value8;
            if (!load<U32>(word0, 40)) goto done105;
        done107:;
            if (!(value5 & 1u)) goto done104;
            word0 = browserhooks937(input, (frame + 8u), U32(!value11));
            if (value10 == U32(value2 ^ U32(U32(value2 != value4) ? 4294967295u : 0u))) goto done103;
            if (S32(load<U32>(frame, 148)) <= S32(value4)) goto done2;
            value3 = value11 ? 0u : value3;
            value8 = load<U32>(frame, 144);
            value4 = value8 + (value4 << 2);
            value2 = load<U32>(value4, 0);
            store<U32>(value4, 0, 2147483647u);
            if (S32(value2) >= 0) {
                if (S32(load<U32>(frame, 196)) <= S32(value2)) goto done2;
                word0 = load<U32>(frame, 192) + (value2 << 2);
                goto done100;
            }
            value4 = value2 ^ 4294967295u;
            word0 = value4;
            if (S32(word0) >= S32(load<U32>(frame, 148))) goto done2;
            word0 = value8 + (value4 << 2);
            goto done100;
        }
        value8 = load<U32>(frame, 8);
        word0 = value8;
        if (!word0) goto done102;
    done105:;
        input = load<U32>(value8, 0);
        store<U32>(value8, 0, (input - 1u));
        if (input != 1u) goto done102;
        indirect371((value8 + 4u));
        freeblock(value8);
        goto done102;
    done104:;
        word1 = load<U32>(frame, 8);
        word0 = recordwriters1000(input, word1);
        if (value10 != U32(value2 ^ U32(U32(value2 == value4) ? 4294967295u : 0u))) goto done101;
    done103:;
        value3 = load<U32>(input, 304);
        word0 = value3;
        if (!word0) goto done109;
        word0 = (value3 + load<U32>(value13, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done109;
        recordwriters387(input);
        store<U8>(frame, 1423, 5u);
        browserhooks380(value13, (frame + 1423u));
    done109:;
        value3 = load<U32>(frame, 8);
        word0 = value3;
        if (!word0) goto done110;
        value2 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value2 - 1u));
        if (value2 != 1u) goto done110;
        indirect371((value3 + 4u));
        freeblock(value3);
    done110:;
        value4 = 0u;
        if (S32(value9) < 2) goto done111;
        value3 = load<U32>(frame, 196);
        value3 = U32(U32(S32(value3) > 0) ? value3 : 0u);
        value2 = load<U32>(frame, 192);
        do {
            if (value3 == value4) goto done2;
            if ((load<U32>((value2 + (value4 << 2)), 0u)) != 2147483647u) goto done111;
            ++value4;
            word0 = value4;
        } while (word0 != value12);
        goto done102;
    done111:;
    } while (S32(value4) < S32(value12));
done102:;
    if (!(U32(load<U8>(frame, 56)) & 1u)) goto done113;
    input = load<U32>(frame, 48);
    word0 = input;
    if (!word0) goto done113;
    freeblock(input);
done113:;
    if (!(U32(load<U8>(frame, 104)) & 1u)) goto done114;
    input = load<U32>(frame, 96);
    word0 = input;
    if (!word0) goto done114;
    freeblock(input);
done114:;
    if (!(U32(load<U8>(frame, 640)) & 1u)) goto done115;
    input = load<U32>(frame, 632);
    word0 = input;
    if (!word0) goto done115;
    freeblock(input);
done115:;
    if (!(U32(load<U8>(frame, 152)) & 1u)) goto done116;
    input = load<U32>(frame, 144);
    word0 = input;
    if (!word0) goto done116;
    freeblock(input);
done116:;
    if (!(U32(load<U8>(frame, 200)) & 1u)) goto done3;
    input = load<U32>(frame, 192);
    word0 = input;
    if (!word0) goto done3;
    freeblock(input);
    goto done3;
done101:;
    if (S32(load<U32>(frame, 196)) <= S32(value4)) goto done2;
    value3 = value11 ? 0u : value3;
    value8 = load<U32>(frame, 192);
    value4 = value8 + (value4 << 2);
    value2 = load<U32>(value4, 0);
    store<U32>(value4, 0, 2147483647u);
    if (S32(value2) >= 0) {
        if (S32(load<U32>(frame, 148)) <= S32(value2)) goto done2;
        word0 = load<U32>(frame, 144) + (value2 << 2);
        goto done100;
    }
    value4 = value2 ^ 4294967295u;
    word0 = value4;
    if (S32(word0) >= S32(load<U32>(frame, 196))) goto done2;
    word0 = value8 + (value4 << 2);
done100:;
    store<U32>(word0, 0, 2147483647u);
    value4 = U32(S32(value2) >> (31 & 31)) ^ value2;
    value8 = load<U32>(frame, 8);
    word0 = value8;
    if (!word0) goto done118;
    value11 = load<U32>(value8, 0);
    store<U32>(value8, 0, (value11 - 1u));
    if (value11 != 1u) goto done118;
    indirect371((value8 + 4u));
    freeblock(value8);
done118:;
    if (S32(value4) < 0) goto done2;
    value5 = U32(value5 ^ U32(S32(value2) < 0));
    if (S32(value4) < S32(load<U32>(input, 820))) goto repeat99;
    goto done2;
done38:;
    recordwriters593();
    __builtin_trap();
done28:;
    recordwriters572();
    __builtin_trap();
done27:;
    abortapp();
    __builtin_trap();
done3:;
    clientmem::popframe(frame, 1424);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1346
U32 browserhooks1346(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, scratch4 = 0, frame = 0, scratch6 = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(16);
    if (!arg1) goto done4;
    if (!arg2) goto done4;
    if (!load<U8>(arg1, 0)) goto done4;
    if (!(load<U8>(arg2, 0))) {
    done4:;
        arg1 = 0u;
        sdlerror(400448u, 0u);
        goto done2;
    }
    scratch6 = clientmem::pushframe(16);
    word1 = load<S8>(arg2, 0);
    if (!recordreaders592(401947u, word1)) {
        store<U32>(6568180u, 0, 28u);
        goto done6;
    }
    value3 = 2u;
    if (!recordreaders592(arg2, 43u)) {
        value3 = U32(U32(load<U8>(arg2, 0)) != 114u);
    }
    word2 = recordreaders592(arg2, 120u);
    value3 = word2 ? (value3 | 128u) : value3;
    word2 = recordreaders592(arg2, 101u);
    value3 = word2 ? (value3 | 524288u) : value3;
    word0 = value3;
    word1 = value3 | 64u;
    value3 = load<U8>(arg2, 0);
    scratch4 = U32(value3 == 114u) ? word0 : word1;
    scratch4 = U32(value3 == 119u) ? (scratch4 | 512u) : scratch4;
    value3 = U32(U32(value3 == 97u) ? (scratch4 | 1024u) : scratch4);
    store<U64>(scratch6, 0, 438ull);
    value3 = browsercall95(4294967196u, arg1, (value3 | 32768u), scratch6);
    word0 = value3;
    if (word0 >= 4294963201u) {
        store<U32>(6568180u, 0, (0u - value3));
        value3 = 4294967295u;
    }
    if (S32(value3) < 0) goto done5;
    scratch4 = clientmem::pushframe(32);
    word1 = load<S8>(arg2, 0);
    if (!recordreaders592(401947u, word1)) {
        store<U32>(6568180u, 0, 28u);
        goto done12;
    }
    value2 = allocblock(1176u);
    if (!value2) {
    done12:;
        word0 = 0u;
        goto done10;
    }
    word0 = fillmemory(value2, 0u, 144u);
    if (!recordreaders592(arg2, 43u)) {
        word3 = U32(load<U8>(arg2, 0)) == 114u;
        store<U32>(value2, 0, (word3 ? 8u : 4u));
    }
    if (U32(load<U8>(arg2, 0)) != 97u) {
        arg2 = load<U32>(value2, 0);
        goto done15;
    }
    arg2 = browsercall38(value3, 3u, 0u);
    word0 = arg2;
    if (!(word0 & 1024u)) {
        store<U64>(scratch4, 16, (U64(S32((arg2 | 1024u)))));
        word0 = browsercall38(value3, 4u, (scratch4 + 16u));
    }
    arg2 = load<U32>(value2, 0) | 128u;
    store<U32>(value2, 0, arg2);
done15:;
    store<U32>(value2, 80, 4294967295u);
    store<U32>(value2, 48, 1024u);
    store<U32>(value2, 60, value3);
    store<U32>(value2, 44, (value2 + 152u));
    if ((arg2 & 8u)) goto done18;
    store<U64>(scratch4, 0, (U64((scratch4 + 24u))));
    if (browsercall93(value3, 21523u, scratch4)) goto done18;
    store<U32>(value2, 80, 10u);
done18:;
    store<U32>(value2, 40, 1811u);
    store<U32>(value2, 36, 1812u);
    store<U32>(value2, 32, 1813u);
    store<U32>(value2, 12, 1814u);
    if (!load<U8>(6579673u, 0)) {
        store<U32>(value2, 76, 4294967295u);
    }
    arg2 = load<U32>(6568832u, 0);
    store<U32>(value2, 56, arg2);
    if (arg2) {
        store<U32>(arg2, 52, value2);
    }
    store<U32>(6568832u, 0, value2);
    word0 = value2;
done10:;
    arg2 = word0;
    clientmem::popframe(scratch4, 32);
    value2 = arg2;
    if (value2) goto done5;
    word0 = browsercall37(value3);
done6:;
    value2 = 0u;
done5:;
    clientmem::popframe(scratch6, 16);
    if (!value2) {
        store<U32>(frame, 0, arg1);
        sdlerror(377663u, frame);
        arg1 = 0u;
        goto done2;
    }
    arg1 = 0u;
    word1 = clientstate::allocatehook::get();
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(36u);
    word0 = arg2;
    if (!word0) {
        sdlerror(363739u, 0u);
        goto done2;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(arg2, 28, value2);
    store<U32>(arg2, 16, 1420u);
    store<U32>(arg2, 12, 1421u);
    store<U32>(arg2, 8, 1422u);
    store<U32>(arg2, 4, 1423u);
    store<U32>(arg2, 0, 1424u);
    store<U64>(arg2, 20, 4294967298ull);
    arg1 = arg2;
done2:;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1432
void browserhooks1432(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
    if (load<U8>(arg1, 89)) {
        value4 = load<U32>(arg1, 12);
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 20);
        value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, arg2);
        arg2 = load<U32>(arg1, 12);
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 20);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, arg3);
        arg2 = load<U32>(arg1, 60);
        word0 = arg2;
        arg3 = load<U32>((arg1 + 64u), 0u);
        word1 = arg3;
        if (word0 < word1) {
            store<U16>(arg2, 0, ((value7 & 255u) | (value5 << 8)));
            store<U32>(arg1, 60, (arg2 + 2u));
            return;
        }
        word0 = arg2;
        arg2 = load<U32>(arg1, 56);
        value4 = word0 - arg2;
        if (S32(value4) <= (-3)) goto done4;
        arg3 = arg3 - arg2;
        value6 = S32(value4) >> (1 & 31);
        value3 = value6 + 1u;
        value3 = U32(arg3 < 2147483646u) ? U32(U32(arg3 > value3) ? arg3 : value3) : 2147483647u;
        if (value3) {
            if (S32(value3) < 0) goto done3;
            word0 = newblock((value3 << 1));
            goto done8;
        }
        word0 = 0u;
    done8:;
        arg3 = word0;
        value6 = arg3 + (value6 << 1);
        store<U16>(value6, 0, ((value7 & 255u) | (value5 << 8)));
        if (S32(value4) > 0) {
            word0 = copymemory(arg3, arg2, value4);
        }
        store<U32>(arg1, 64, (arg3 + (value3 << 1)));
        store<U32>(arg1, 60, (value6 + 2u));
        store<U32>(arg1, 56, arg3);
        if (!arg2) goto done5;
        freeblock(arg2);
        return;
    }
    value3 = load<U32>((arg1 + 64u), 0u);
    value4 = load<U32>(arg1, 60);
    if (load<U8>(arg1, 90)) {
        if (value3 > value4) goto done2;
        word0 = value4;
        value4 = load<U32>(arg1, 56);
        value7 = word0 - value4;
        if (S32(value7) <= (-3)) goto done4;
        value3 = value3 - value4;
        value6 = S32(value7) >> (1 & 31);
        value5 = value6 + 1u;
        value5 = U32(value3 < 2147483646u) ? U32(U32(value3 > value5) ? value3 : value5) : 2147483647u;
        if (value5) {
            if (S32(value5) < 0) goto done3;
            word0 = newblock((value5 << 1));
            goto done11;
        }
        word0 = 0u;
    done11:;
        value3 = word0;
        value6 = value3 + (value6 << 1);
        store<U16>(value6, 0, ((arg2 & 255u) | (arg3 << 8)));
        if (S32(value7) > 0) {
            word0 = copymemory(value3, value4, value7);
        }
        store<U32>(arg1, 64, (value3 + (value5 << 1)));
        store<U32>(arg1, 60, (value6 + 2u));
        store<U32>(arg1, 56, value3);
        if (!value4) goto done5;
        freeblock(value4);
        return;
    }
    if (value3 > value4) goto done2;
    word0 = value4;
    value4 = load<U32>(arg1, 56);
    value7 = word0 - value4;
    if (S32(value7) <= (-3)) goto done4;
    value3 = value3 - value4;
    value6 = S32(value7) >> (1 & 31);
    value5 = value6 + 1u;
    value5 = U32(value3 < 2147483646u) ? U32(U32(value3 > value5) ? value3 : value5) : 2147483647u;
    if (value5) {
        if (S32(value5) < 0) goto done3;
        word0 = newblock((value5 << 1));
        goto done13;
    }
    word0 = 0u;
done13:;
    value3 = word0;
    value6 = value3 + (value6 << 1);
    store<U16>(value6, 0, ((arg2 & 255u) | (arg3 << 8)));
    if (S32(value7) > 0) {
        word0 = copymemory(value3, value4, value7);
    }
    store<U32>(arg1, 64, (value3 + (value5 << 1)));
    store<U32>(arg1, 60, (value6 + 2u));
    store<U32>(arg1, 56, value3);
    if (!value4) goto done5;
    freeblock(value4);
done5:;
    return;
done4:;
    abortapp();
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    store<U16>(value4, 0, ((arg2 & 255u) | (arg3 << 8)));
    store<U32>(arg1, 60, (value4 + 2u));
}

// 原函式 1439
void appendzeropairs(U32 base, U32 count) {
    const statearrays::range array{base};
    const U32 limit = array.limit();
    const U32 end = array.end();
    if (count <= U32(S32(limit - end) >> 3)) {
        const U32 bytes = count << 3;
        array.setend(count ? fillmemory(end, 0u, bytes) + bytes : end);
        return;
    }
    const U32 first = array.begin();
    const U32 used = end - first;
    const U32 size = S32(used) >> 3;
    const U32 needed = size + count;
    if (needed < 536870912u) {
        const U32 space = limit - first;
        const U32 doubled = S32(space) >> 2;
        const U32 capacity = space < 2147483640u ? (needed < doubled ? doubled : needed) : 536870911u;
        U32 data = 0;
        if (capacity) {
            if (capacity >= 536870912u) goto overflow;
            data = newblock(capacity << 3);
        }
        const U32 bytes = count << 3;
        const U32 next = fillmemory((size << 3) + data, 0u, bytes) + bytes;
        if (S32(used) > 0) copymemory(data, first, used);
        array.replace(data, next, data + (capacity << 3));
        if (first) freeblock(first);
        return;
    }
    abortapp();
    __builtin_trap();
overflow:
    browserhooks413();
    __builtin_trap();
}

// 原函式 1441
U32 browserhooks1441(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1, word2, word3;
    U32 copydest;
    frame = clientmem::pushframe(96);
    store<U32>(frame, 88, 0u);
    store<U64>(frame, 80, 0ull);
    value12 = load<U32>(arg1, 28);
    if (!value12) goto done3;
    store<U8>(frame, 72, 0u);
    store<U32>(frame, 68, arg3);
    store<U32>(frame, 64, arg3);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    growandmovestate((frame + 80u), (frame + 8u));
    value7 = load<U32>(frame, 36);
    if (value7) {
        freeblock(value7);
    }
    value7 = load<U32>(frame, 24);
    if (value7) {
        freeblock(value7);
    }
    value7 = load<U32>(frame, 84);
    value8 = value7 - 52u;
    store<U32>(value8, 0, 0u);
    store<U32>(value8, 12, arg3);
    store<U32>(value8, 8, arg2);
    store<U32>(value8, 4, arg2);
    value9 = load<U32>(arg1, 16);
    word0 = value9;
    word1 = load<U32>(value8, 20);
    value11 = value8 + 16u;
    value13 = load<U32>(value11, 0);
    value10 = sdiv<S32>((word1 - value13), 12u);
    if (word0 > value10) {
        appendrecordcopies(value11, (value9 - value10), (frame + 64u));
        goto done6;
    }
    if (value9 >= value10) goto done6;
    store<U32>(value8, 20, (value13 + (value9 * 12u)));
done6:;
    arg1 = load<U32>(arg1, 20);
    word0 = arg1;
    value8 = value7 - 52u;
    value9 = value8;
    word1 = load<U32>(value9, 32);
    value10 = value8 + 28u;
    value11 = load<U32>(value10, 0);
    value8 = S32((word1 - value11)) >> (3 & 31);
    if (word0 > value8) {
        appendzeropairs(value10, (arg1 - value8));
        goto done8;
    }
    if (arg1 >= value8) goto done8;
    store<U32>(value9, 32, (value11 + (arg1 << 3)));
done8:;
    arg1 = value7 - 52u;
    store<U8>(arg1, 48, arg6);
    store<U32>(arg1, 44, arg5);
    store<U32>(arg1, 40, value12);
    value9 = arg5 & 32u;
    value10 = arg3 - arg2;
    arg3 = 0u;
repeat10:;
    ++arg3;
    word0 = arg3;
    if (!(!U32(U32(!(word0 & 4095u)) & U32(S32((arg3 >> 12)) >= S32(value10))))) goto branch14;
    arg1 = value7 - 52u;
    arg5 = load<U32>(arg1, 40);
    if (arg5) {
        word0 = arg5;
        word1 = arg1;
        word2 = load<U32>(arg5, 0);
        word2 = load<U32>(word2, 8);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    switch ((load<U32>(arg1, statearrays::state_record_layout::selector) + 1000u)) {
        case 0: goto done19;
        case 1: goto done16;
        case 2: goto done16;
        case 3: goto done16;
        case 4: goto done16;
        case 5: goto done11;
        case 6: goto done11;
        case 7: goto done17;
        case 8: goto done18;
        case 9: goto done11;
        default: goto done16;
    }
done19:;
    arg5 = load<U32>((value7 - 44u), 0u);
    if (!value9) goto done20;
    if (arg2 != arg5) goto done20;
    arg5 = load<U32>((value7 - 24u), 0u);
    if (arg5) {
        store<U32>((value7 - 20u), 0u, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>((value7 - 36u), 0u);
    if (!arg5) goto done12;
    store<U32>((value7 - 32u), 0u, arg5);
    freeblock(arg5);
    goto done12;
done20:;
    arg3 = load<U32>(arg4, 0);
    store<U8>(arg3, 8, 1u);
    store<U32>(arg3, 4, arg5);
    store<U32>(arg3, 0, arg2);
    arg1 = value7 - 52u;
    arg4 = load<U32>(arg1, 20);
    word0 = arg4;
    arg2 = load<U32>(arg1, 16);
    if (word0 == arg2) goto done22;
    arg4 = sdiv<S32>((arg4 - arg2), 12u);
    arg5 = U32(arg4 > 1u) ? arg4 : 1u;
    arg6 = arg5 & 1u;
    arg1 = 0u;
    if (arg4 >= 2u) {
        value8 = arg5 & 4294967294u;
        do {
            value9 = (arg1 | 1u) * 12u;
            arg4 = arg3 + value9;
            value10 = arg1 * 12u;
            arg5 = arg2 + value10;
            store<U32>(arg4, 0, load<U32>(arg5, 0));
            store<U32>(arg4, 4, load<U32>(arg5, 4));
            store<U8>(arg4, 8, U32(load<U8>(arg5, 8)));
            arg4 = arg3 + value10;
            arg5 = arg2 + value9;
            store<U32>(arg4, 24, load<U32>(arg5, 0));
            store<U32>(arg4, 28, load<U32>(arg5, 4));
            store<U8>(arg4, 32, U32(load<U8>(arg5, 8)));
            arg1 = arg1 + 2u;
            word0 = arg1;
        } while (word0 != value8);
    }
    if (!arg6) goto done22;
    arg4 = arg1 * 12u;
    arg1 = arg3 + arg4;
    arg2 = arg2 + arg4;
    store<U32>(arg1, 12, load<U32>(arg2, 0));
    store<U32>(arg1, 16, load<U32>(arg2, 4));
    store<U8>(arg1, 20, U32(load<U8>(arg2, 8)));
done22:;
    value8 = load<U32>(frame, 80);
    goto done3;
done18:;
    store<U64>(frame, 16, load<U64>(arg1, 8));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    arg5 = load<U32>(arg1, 20);
    value8 = load<U32>(arg1, 16);
    value11 = arg5 - value8;
    arg6 = sdiv<S32>(value11, 12u);
    if (arg5 != value8) {
        if (arg6 >= 357913942u) goto done13;
        arg5 = newblock(value11);
        store<U32>(frame, 24, arg5);
        store<U32>(frame, 28, arg5);
        store<U32>(frame, 32, (arg5 + (arg6 * 12u)));
        word0 = frame;
        word1 = load<U32>(arg1, 20);
        value8 = load<U32>(arg1, 16);
        arg6 = word1 - value8;
        if (S32(arg6) > 0) {
            copydest = copymemory(arg5, value8, arg6);
            word1 = copydest + (udiv(arg6, 12u) * 12u);
            goto done26;
        }
        word1 = arg5;
    done26:;
        store<U32>(word0, 28, word1);
    }
    store<U32>(frame, 44, 0u);
    store<U64>(frame, 36, 0ull);
    arg6 = value7 - 52u;
    arg5 = load<U32>(arg6, 32);
    word0 = arg5;
    value8 = load<U32>(arg6, 28);
    if (word0 != value8) {
        value8 = arg5 - value8;
        if (S32(value8) < 0) goto done13;
        arg5 = newblock(value8);
        store<U32>(frame, 36, arg5);
        store<U32>(frame, 40, arg5);
        store<U32>(frame, 44, (arg5 + (U32(S32(value8) >> (3 & 31)) << 3)));
        word0 = frame;
        word1 = load<U32>(arg6, 32);
        value8 = load<U32>(arg6, 28);
        arg6 = word1 - value8;
        if (S32(arg6) > 0) {
            word1 = copymemory(arg5, value8, arg6) + arg6;
            goto done28;
        }
        word1 = arg5;
    done28:;
        store<U32>(word0, 40, word1);
    }
    store<U64>(frame, 48, load<U64>(arg1, 40));
    store<U8>(frame, 56, U32(load<U8>(arg1, 48)));
    arg5 = load<U32>(arg1, 40);
    word0 = arg5;
    word1 = 1u;
    word2 = arg1;
    word3 = load<U32>(arg5, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg1 = load<U32>(frame, 48);
    word0 = arg1;
    word1 = 0u;
    word2 = frame + 8u;
    word3 = load<U32>(arg1, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (load<U32>(frame, 88) > value7) {
        store<U64>(value7, 0, load<U64>(frame, 8));
        store<U64>(value7, 8, load<U64>(frame, 16));
        store<U32>(value7, 24, 0u);
        store<U64>(value7, 16, 0ull);
        store<U32>(value7, 16, load<U32>(frame, 24));
        store<U32>(value7, 20, load<U32>(frame, 28));
        store<U32>(value7, 24, load<U32>(frame, 32));
        store<U32>(frame, 24, 0u);
        store<U32>(frame, 32, 0u);
        store<U32>(value7, 36, 0u);
        store<U64>(value7, 28, 0ull);
        store<U32>(value7, 28, load<U32>(frame, 36));
        store<U32>(value7, 32, load<U32>(frame, 40));
        store<U32>(value7, 36, load<U32>(frame, 44));
        store<U32>(frame, 44, 0u);
        store<U64>(frame, 36, 0ull);
        store<U64>(value7, 40, load<U64>(frame, 48));
        store<U8>(value7, 48, U32(load<U8>(frame, 56)));
        store<U32>(frame, 84, (value7 + 52u));
        goto done29;
    }
    growandmovestate((frame + 80u), (frame + 8u));
    arg1 = load<U32>(frame, 36);
    if (!arg1) goto done29;
    store<U32>(frame, 40, arg1);
    freeblock(arg1);
done29:;
    arg1 = load<U32>(frame, 24);
    if (arg1) {
        store<U32>(frame, 28, arg1);
        freeblock(arg1);
    }
    value7 = load<U32>(frame, 84);
    goto done11;
done17:;
    arg5 = load<U32>((value7 - 24u), 0u);
    if (arg5) {
        store<U32>((value7 - 20u), 0u, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>((value7 - 36u), 0u);
    if (!arg5) goto done12;
    store<U32>((value7 - 32u), 0u, arg5);
    freeblock(arg5);
    goto done12;
done16:;
    browserhooks413();
    __builtin_trap();
branch14:;
    browserhooks413();
    __builtin_trap();
done13:;
    abortapp();
    __builtin_trap();
done12:;
    store<U32>(frame, 84, arg1);
    value7 = arg1;
done11:;
    if (load<U32>(frame, 80) != value7) goto repeat10;
    value8 = value7;
    word0 = 0u;
    goto done2;
done3:;
    word0 = value12 != 0u;
done2:;
    arg3 = word0;
    if (value8) {
        if (value7 != value8) {
            do {
                arg1 = value7 - 52u;
                arg2 = load<U32>(arg1, 28);
                if (arg2) {
                    store<U32>((value7 - 20u), 0u, arg2);
                    freeblock(arg2);
                }
                arg2 = load<U32>((value7 - 36u), 0u);
                if (arg2) {
                    store<U32>((value7 - 32u), 0u, arg2);
                    freeblock(arg2);
                }
                value7 = arg1;
                word0 = value7;
            } while (word0 != value8);
        }
        freeblock(value8);
    }
    clientmem::popframe(frame, 96);
    return arg3;
}

// 原函式 1444
void browserhooks1444(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value10 = 0, value11 = 0, word0;
    U32 allocatedblock2;
    U32 word1;
    frame = clientmem::pushframe(16);
    if (load<U8>(input, 2432)) {
        word0 = load<U32>(input, 0);
        value2 = load<U32>(word0, 1388);
        value3 = value2 + 26032u;
        word0 = load<U32>((value2 + 26036u), 0u);
        value1 = load<U8>(value2, 26043);
        word1 = value1;
        value1 = S32((value1 << 24)) >> (24 & 31);
        if (U32(S32(value1) < 0) ? word0 : word1) {
            if (S32(value1) < 0) {
                value1 = load<U32>(value3, 0);
                store<U32>(value2, 26036, 0u);
                goto done4;
            }
            store<U8>(value2, 26043, 0u);
            value1 = value3;
        done4:;
            store<U8>(value1, 0, 0u);
        }
        value1 = load<U32>((value2 + 26004u), 0u);
        word0 = value1;
        if (word0 != 4294967295u) {
            value4 = load<U32>(value2, 26032);
            value5 = U32(load<S8>(value2, 26043));
            store<U32>(frame, 0, value1);
            store<U32>(frame, 4, U32(U32(S32(value5) < 0) ? value4 : value3));
            word0 = browserint(4622025u, 443153u, frame);
        }
        value3 = value2 + 25376u;
        word0 = value3;
        if (word0 == load<U32>(5438096u, 0)) {
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 12);
            if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value3))) {
                browserhooks569(load<U32>(5438096u, 0));
            }
            store<U8>(load<U32>(5438096u, 0), 438u, 0u);
            store<U32>(5438096u, 0, 0u);
            word0 = value3;
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 32);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(5984005u, 0, 0u);
        browserhooks2358(input);
        store<U8>(input, 2432, 0u);
        value1 = load<U32>(input, 0);
        allocatedblock = newblock(28u);
        store<U32>(allocatedblock, 12, 0u);
        store<U32>(allocatedblock, 0, 4429636u);
        store<U64>(allocatedblock, 4, 0ull);
        input = allocblock(64u);
        store<U32>(allocatedblock, 24, input);
        store<U32>(allocatedblock, 20, 64u);
        store<U8>(input, 0, 98u);
        store<U32>(allocatedblock, 16, 1u);
        value10 = load<U32>(value1, 1420);
        store<U32>(value1, 1420, (value10 + 1u));
        input = load<U32>((value1 + 1412u), 0u);
        word0 = input;
        value11 = load<U32>(value1, 1408);
        value7 = value11 + 1u;
        word1 = value7;
        if (word0 < word1) {
            input = input ? (input << 1) : 4u;
            do {
                value3 = input;
                input = value3 << 1;
            } while (value3 < value7);
            value8 = load<U32>((value1 + 1416u), 0u);
            allocatedblock2 = allocblock((value3 << 4));
            if (load<U32>(value1, 1408)) {
                value4 = 0u;
                do {
                    input = value4 << 4;
                    value5 = allocatedblock2 + input;
                    input = input + value8;
                    store<U32>(value5, 0, load<U32>(input, 0));
                    store<U32>(value5, 4, load<U32>(input, 4));
                    store<U32>(value5, 8, load<U32>(input, 8));
                    store<U64>(input, 4, 0ull);
                    store<U8>(value5, 12, U32(load<U8>(input, 12)));
                    indirect534(input);
                    ++value4;
                    word0 = value4;
                } while (word0 < load<U32>(value1, 1408));
            }
            freeblock(value8);
            store<U32>(value1, 1416, allocatedblock2);
            store<U32>(value1, 1412, value3);
        }
        input = (load<U32>((value1 + 1416u), 0u)) + (value11 << 4);
        store<U32>(input, 4, (allocatedblock + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, allocatedblock);
        store<U32>(value1, 1408, value7);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1493
void browserhooks1493(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, real0;
    U64 value10 = 0;
    frame = clientmem::pushframe(1984);
    store<U8>((frame + 1352u), 0u, 0u);
    store<U8>(frame, 1344, 0u);
    store<U8>(frame, 1340, 0u);
    store<U8>(frame, 1336, 0u);
    value10 = arg2 >> (32ull & 63);
    value4 = U32(value10);
    if (value4 < 4294967280u) {
        value6 = U32(arg2);
        if (value4 >= 11u) {
            value5 = (value4 + 16u) & 4294967280u;
            value3 = newblock(value5);
            store<U32>((frame + 1364u), 0u, (value5 | 2147483648u));
            store<U32>((frame + 1360u), 0u, value4);
            store<U32>(frame, 1356, value3);
            goto done4;
        }
        value3 = frame + 1356u;
        store<U8>(frame, 1367, value10);
        if (value4) {
        done4:;
            word0 = copymemory(value3, value6, value4);
        }
        store<U8>((value3 + value4), 0u, 0u);
        store<U16>((frame + 1372u), 0u, 0u);
        store<U64>(frame, 1376, 4719772410523796111ull);
        store<U32>(frame, 1368, 16777215u);
        value8 = paths389((frame + 1336u));
        real0 = load<F32>(frame, 1380);
        value9 = real0 * load<F32>(frame, 1376);
        value9 = value9 + value9;
        if (__builtin_fabsf(value9) < 2147483648.0f) {
            word0 = __builtin_wasm_trunc_s_i32_f32(value9);
            goto done6;
        }
        word0 = 2147483648u;
    done6:;
        value3 = word0;
        textview{frame, 1356}.release();
        store<U32>(frame, 696, 443412u);
        value5 = frame + 696u;
        owners424((value5 | 4u));
        store<U32>((frame + 1135u), 0u, 0u);
        store<U32>((frame + 1272u), 0u, 0u);
        store<U32>((frame + 1216u), 0u, 0u);
        store<U32>((frame + 1160u), 0u, 0u);
        store<U32>(frame, 1132, 0u);
        store<U32>(frame, 1320, 0u);
        store<U64>(frame, 1264, 0ull);
        store<U64>(frame, 1208, 0ull);
        store<U64>(frame, 1152, 0ull);
        store<U32>(frame, 1144, 4294967295u);
        store<U8>(frame, 1141, 0u);
        store<U16>(frame, 1139, 257u);
        value8 = (value8 + (F32(S32((value3 << 1))))) + 30.0f;
        store<F32>(frame, 1328, value8);
        store<U16>(frame, 1324, 256u);
        store<U32>(frame, 696, 4428252u);
        value3 = recordwriters367((frame + 1336u), value5);
        store<U32>(value3, 0, 4428252u);
        store<U16>(value3, 628, U32(load<U16>(frame, 1324)));
        store<U32>(value3, 632, load<U32>(frame, 1328));
        store<U32>(value3, 635, (load<U32>((frame + 1331u), 0u)));
        store<F32>(frame, 48, value8);
        value7 = recordwriters367((frame + 56u), value3);
        store<U32>(value7, 0, 4428252u);
        store<U16>(frame, 684, U32(load<U16>(value3, 628)));
        store<U32>(frame, 691, load<U32>(value3, 635));
        store<U32>(frame, 688, load<U32>(value3, 632));
        word0 = owners370(value3);
        word0 = owners370(value5);
        store<U8>(frame, 16, 0u);
        store<U8>(frame, 8, 0u);
        store<U8>(frame, 4, 0u);
        store<U8>(frame, 0, 0u);
        if (value4 >= 11u) {
            value5 = (value4 + 16u) & 4294967280u;
            value3 = newblock(value5);
            store<U32>(frame, 28, (value5 | 2147483648u));
            store<U32>(frame, 24, value4);
            store<U32>(frame, 20, value3);
            goto done10;
        }
        value3 = frame + 20u;
        store<U8>(frame, 31, value10);
        if (value4) {
        done10:;
            word0 = copymemory(value3, value6, value4);
        }
        store<U8>((value3 + value4), 0u, 0u);
        store<U64>(frame, 40, 4719772410523796111ull);
        store<U16>(frame, 36, 0u);
        store<U32>(frame, 32, 16777215u);
        value3 = U32(load<U8>(frame, 31));
        value6 = load<U32>(frame, 20);
        store<U32>(frame, 1336, load<U32>(frame, 48));
        value4 = recordwriters367((frame + 1344u), value7);
        store<U32>(value4, 0, 4428252u);
        store<U16>(frame, 1972, U32(load<U16>(frame, 684)));
        value5 = frame + 1979u;
        store<U32>(value5, 0, load<U32>(frame, 691));
        store<U32>(frame, 1976, load<U32>(frame, 688));
        store<U32>(arg1, 8, load<U32>(frame, 1336));
        store<U32>((recordwriters367((arg1 + 16u), value4)), 0u, 4428252u);
        store<U16>(arg1, 644, U32(load<U16>(frame, 1972)));
        store<U32>(arg1, 648, load<U32>(frame, 1976));
        store<U32>(arg1, 651, load<U32>(value5, 0));
        store<U64>(arg1, 660, load<U64>(frame, 0));
        store<U64>(arg1, 668, load<U64>(frame, 8));
        store<U8>(arg1, 676, U32(load<U8>(frame, 16)));
        store<U32>(arg1, 680, value6);
        store<U32>(arg1, 684, load<U32>(frame, 24));
        store<U32>(arg1, 687, load<U32>(frame, 27));
        store<U8>(arg1, 691, value3);
        store<U64>(arg1, 692, load<U64>(frame, 32));
        store<U64>(arg1, 700, load<U64>(frame, 40));
        word0 = owners370(value4);
        word0 = owners370(value7);
        clientmem::popframe(frame, 1984);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1509
void browserhooks1509(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value9 = 0, word0;
    frame = clientmem::pushframe(16);
    value9 = arg2 + 656u;
    if (load<U8>(arg2, 760)) goto done2;
    value4 = load<F32>(arg3, 12);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    value7 = load<F32>(arg3, 0);
    if (load<U8>(5775561u, 0)) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done3:;
    if (!(arg3 & 255u)) {
        value3 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    value3 = 50.0f;
done5:;
    store<U64>(arg2, 752, 1082130432ull);
    store<U64>(arg2, 744, 1082130432ull);
    store<U64>(arg2, 736, 1082130432ull);
    store<F32>(arg2, 732, value4);
    store<F32>(arg2, 724, value6);
    store<F32>(arg2, 716, value3);
    store<F32>(arg2, 712, value3);
    store<F32>(arg2, 708, value3);
    store<F32>(arg2, 704, value3);
    store<F32>(arg2, 700, value3);
    store<F32>(arg2, 696, value3);
    store<F32>(arg2, 692, value4);
    store<F32>(arg2, 688, value5);
    store<F32>(arg2, 684, value6);
    store<F32>(arg2, 680, value7);
    store<F32>(arg2, 676, value3);
    store<F32>(arg2, 668, value3);
    store<F32>(arg2, 660, value3);
    store<F32>(arg2, 728, (__builtin_wasm_max_f32((value5 - value3), 0.0f)));
    store<F32>(arg2, 720, (__builtin_wasm_max_f32((value7 - value3), 0.0f)));
    value3 = (value3 + 0.0f) + 4.0f;
    store<F32>(arg2, 672, value3);
    store<F32>(arg2, 664, value3);
    store<F32>(arg2, 656, value3);
    if (load<U8>(arg2, 760)) goto done2;
    store<U8>(arg2, 760, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value9, 0));
    store<U64>(arg1, 16, load<U64>(value9, 16));
    store<U64>(arg1, 8, load<U64>(value9, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 1515
void browserhooks1515(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    if (!arg3) {
        store<U32>(frame, 12, 0u);
        if (!load<U32>(arg1, 12)) {
            value6 = load<U32>(arg1, 8);
            goto done4;
        }
        store<U32>(arg1, 12, 0u);
        value6 = load<U32>(arg1, 8) + 1u;
        store<U32>(arg1, 8, value6);
    done4:;
        value8 = load<U32>(arg1, 0);
        arg3 = value8 + value6;
        value5 = arg3;
        word0 = value5;
        value9 = load<U32>(arg1, 4);
        if (value6 >= value9) goto done6;
        value7 = value8 + value9;
        value3 = value6;
        value5 = arg3;
        do {
            value10 = value3 + 1u;
            store<U32>(arg1, 8, value10);
            if (!U32(load<U8>((value3 + value8), 0u))) goto done6;
            ++value5;
            value3 = value10;
            word0 = value3;
        } while (word0 != value9);
        value5 = value7;
    done6:;
        arg1 = value5 - arg3;
        word0 = arg1;
        if (word0 >= 4294967280u) goto done2;
        if (arg1 <= 10u) {
            store<U8>(frame, 27, arg1);
            value3 = frame + 16u;
            goto done8;
        }
        value7 = (arg1 + 16u) & 4294967280u;
        value3 = newblock(value7);
        store<U32>(frame, 24, (value7 | 2147483648u));
        store<U32>(frame, 16, value3);
        store<U32>(frame, 20, arg1);
    done8:;
        if (arg3 == value5) goto done10;
        value7 = (value5 - (value6 + value8)) & 7u;
        if (value7) {
            arg1 = 0u;
            do {
                store<U8>(value3, 0, U32(load<U8>(arg3, 0)));
                ++value3;
                ++arg3;
                ++arg1;
                word0 = arg1;
            } while (word0 != value7);
        }
        if ((((value6 ^ 4294967295u) + value5) - value8) < 7u) goto done10;
        do {
            store<U8>(value3, 0, U32(load<U8>(arg3, 0)));
            store<U8>(value3, 1, U32(load<U8>(arg3, 1)));
            store<U8>(value3, 2, U32(load<U8>(arg3, 2)));
            store<U8>(value3, 3, U32(load<U8>(arg3, 3)));
            store<U8>(value3, 4, U32(load<U8>(arg3, 4)));
            store<U8>(value3, 5, U32(load<U8>(arg3, 5)));
            store<U8>(value3, 6, U32(load<U8>(arg3, 6)));
            store<U8>(value3, 7, U32(load<U8>(arg3, 7)));
            value3 = value3 + 8u;
            arg3 = arg3 + 8u;
            word0 = arg3;
        } while (word0 != value5);
    done10:;
        store<U8>(value3, 0, 0u);
        store<U32>(frame, 4, load<U32>(frame, 20));
        store<U32>(frame, 7, load<U32>(frame, 23));
        arg1 = load<U32>(frame, 16);
        value3 = U32(load<U8>(frame, 27));
        arg3 = load<U8>(arg2, 12);
        word0 = arg3;
        if (word0 != 255u) {
            if (!arg3) {
                textview{arg2}.release();
                value5 = arg2 + 11u;
                store<U32>(arg2, 0, arg1);
                store<U32>(arg2, 4, load<U32>(frame, 4));
                store<U32>(arg2, 7, load<U32>(frame, 7));
                word0 = frame + 12u;
                goto done14;
            }
            word0 = frame + 16u;
            word1 = arg2;
            word2 = load<U32>(((arg3 << 2) + 4428400u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U32>(arg2, 0, arg1);
        store<U8>(arg2, 12, 255u);
        store<U32>(arg2, 4, load<U32>(frame, 4));
        store<U32>(arg2, 7, load<U32>(frame, 7));
        value5 = arg2 + 11u;
        word0 = arg2 + 12u;
    done14:;
        arg1 = word0;
        store<U8>(value5, 0, value3);
        store<U8>(arg1, 0, 0u);
    }
    clientmem::popframe(frame, 32);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1536
void browserhooks1536(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    frame = clientmem::pushframe(48);
    if (!arg3) {
        store<U32>(frame, 20, 0u);
        if (!load<U32>(arg1, 12)) {
            value6 = load<U32>(arg1, 8);
            goto done4;
        }
        store<U32>(arg1, 12, 0u);
        value6 = load<U32>(arg1, 8) + 1u;
        store<U32>(arg1, 8, value6);
    done4:;
        value8 = load<U32>(arg1, 0);
        arg3 = value8 + value6;
        value5 = arg3;
        word0 = value5;
        value9 = load<U32>(arg1, 4);
        if (value6 >= value9) goto done6;
        value7 = value8 + value9;
        value3 = value6;
        value5 = arg3;
        do {
            value10 = value3 + 1u;
            store<U32>(arg1, 8, value10);
            if (!U32(load<U8>((value3 + value8), 0u))) goto done6;
            ++value5;
            value3 = value10;
            word0 = value3;
        } while (word0 != value9);
        value5 = value7;
    done6:;
        arg1 = value5 - arg3;
        word0 = arg1;
        if (word0 >= 4294967280u) goto done2;
        if (arg1 <= 10u) {
            store<U8>(frame, 35, arg1);
            value3 = frame + 24u;
            goto done8;
        }
        value7 = (arg1 + 16u) & 4294967280u;
        value3 = newblock(value7);
        store<U32>(frame, 32, (value7 | 2147483648u));
        store<U32>(frame, 24, value3);
        store<U32>(frame, 28, arg1);
    done8:;
        if (arg3 == value5) goto done10;
        value7 = (value5 - (value6 + value8)) & 7u;
        if (value7) {
            arg1 = 0u;
            do {
                store<U8>(value3, 0, U32(load<U8>(arg3, 0)));
                ++value3;
                ++arg3;
                ++arg1;
                word0 = arg1;
            } while (word0 != value7);
        }
        if ((((value6 ^ 4294967295u) + value5) - value8) < 7u) goto done10;
        do {
            store<U8>(value3, 0, U32(load<U8>(arg3, 0)));
            store<U8>(value3, 1, U32(load<U8>(arg3, 1)));
            store<U8>(value3, 2, U32(load<U8>(arg3, 2)));
            store<U8>(value3, 3, U32(load<U8>(arg3, 3)));
            store<U8>(value3, 4, U32(load<U8>(arg3, 4)));
            store<U8>(value3, 5, U32(load<U8>(arg3, 5)));
            store<U8>(value3, 6, U32(load<U8>(arg3, 6)));
            store<U8>(value3, 7, U32(load<U8>(arg3, 7)));
            value3 = value3 + 8u;
            arg3 = arg3 + 8u;
            word0 = arg3;
        } while (word0 != value5);
    done10:;
        store<U8>(value3, 0, 0u);
        store<U32>(frame, 12, load<U32>(frame, 28));
        store<U32>(frame, 15, load<U32>(frame, 31));
        arg1 = load<U32>(frame, 24);
        value3 = U32(load<U8>(frame, 35));
        arg3 = load<U8>(arg2, 12);
        word0 = arg3;
        if (word0 != 255u) {
            if (!arg3) {
                textview{arg2}.release();
                value5 = arg2 + 11u;
                store<U32>(arg2, 0, arg1);
                store<U32>(arg2, 4, load<U32>(frame, 12));
                store<U32>(arg2, 7, load<U32>(frame, 15));
                word0 = frame + 20u;
                goto done14;
            }
            store<U64>(frame, 24, load<U64>(4521512u, 0));
            word0 = frame + 40u;
            word1 = arg2;
            word2 = load<U32>(((frame + 24u) + (arg3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U32>(arg2, 0, arg1);
        store<U8>(arg2, 12, 255u);
        store<U32>(arg2, 4, load<U32>(frame, 12));
        store<U32>(arg2, 7, load<U32>(frame, 15));
        value5 = arg2 + 11u;
        word0 = arg2 + 12u;
    done14:;
        arg1 = word0;
        store<U8>(value5, 0, value3);
        store<U8>(arg1, 0, 0u);
    }
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1539
void browserhooks1539() {
    U32 value0 = 0, word0;
    store<U8>(5650720u, 0, 0u);
    if (load<U8>(5650716u, 0)) {
        store<U32>(5650704u, 0, 0u);
        freeblock(load<U32>(5650712u, 0));
        textview{5650688u}.release();
        store<U32>(5650676u, 0, 0u);
        freeblock(load<U32>(5650684u, 0));
        store<U32>(5650660u, 0, 0u);
        freeblock(load<U32>(5650668u, 0));
        textview{5650644u}.release();
        store<U8>(5650716u, 0, 0u);
    }
    word0 = browserint(4619823u, 4601969u, 0u);
    if (load<U8>(clientmem::worldactive, 0)) {
        word0 = load<U32>(5441732u, 0);
        value0 = U32(load<U8>(word0, 24900));
        recordwriters2349();
        owners1535();
        if (value0) goto done6;
        goto done5;
    }
    recordwriters2349();
    owners1535();
done6:;
    store<U8>(5442248u, 0, 1u);
done5:;
}

// 原函式 1560
U32 browserhooks1560() {
    U32 value0 = 0, frame = 0, value2 = 0, value3 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (load<U8>(5775561u, 0)) {
        value0 = U32(load<U8>(5775560u, 0));
        goto done2;
    }
    store<U32>(frame, 0, 0u);
    value0 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value0 = value0 != 0u;
    store<U8>(5775560u, 0, value0);
done2:;
    word0 = 0u;
    if (value0) goto done4;
    word0 = 0u;
    value2 = load<U8>(5775536u, 0);
    value3 = load<U32>(6568132u, 0);
    word2 = U32(!value2) & U32(S32(value3) <= 0);
    value0 = load<U8>(5775537u, 0);
    if (!(value0 ? 1u : word2)) goto done4;
    word0 = 0u;
    if (value0 ? 0u : U32(U32(S32(value3) > 0) | value2)) goto done4;
    word0 = U32(load<U8>(6245074u, 0)) != 0u;
done4:;
    value0 = word0;
    clientmem::popframe(frame, 16);
    return value0;
}

// 原函式 1588
void browserhooks1588(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0;
    value11 = arg2 >> (32ull & 63);
    value5 = U32(value11);
    if (value5 >= 4294967280u) goto done2;
    if (value5 >= 11u) {
        value2 = (value5 + 16u) & 4294967280u;
        value4 = newblock(value2);
        store<U32>(arg1, 8, (value2 | 2147483648u));
        store<U32>(arg1, 0, value4);
        store<U32>(arg1, 4, value5);
        goto done4;
    }
    store<U8>(arg1, 11, value11);
    value4 = arg1;
    if (value5) {
    done4:;
        word0 = copymemory(value4, U32(arg2), value5);
    }
    store<U8>((value4 + value5), 0u, 0u);
    value6 = load<U32>(arg1, 0);
    value10 = load<U32>(arg1, 4);
    value7 = load<U8>(arg1, 11);
    value8 = S32((value7 << 24)) >> (24 & 31);
    value2 = S32(value8) < 0;
    value4 = value2 ? value10 : value7;
    if (value4) {
        value6 = value2 ? value6 : arg1;
        if (value4 != 1u) {
            value5 = value4 & 1u;
            value4 = value4 & 4294967294u;
            do {
                value2 = value3 + value6;
                word0 = value2;
                value2 = load<U8>(value2, 0);
                store<U8>(word0, 0, U32(U32(((value2 - 65u) & 255u) < 26u) ? (value2 + 32u) : value2));
                value2 = value6 + (value3 | 1u);
                word0 = value2;
                value2 = load<U8>(value2, 0);
                store<U8>(word0, 0, U32(U32(((value2 - 65u) & 255u) < 26u) ? (value2 + 32u) : value2));
                value3 = value3 + 2u;
                word0 = value3;
            } while (word0 != value4);
            if (!value5) goto done7;
        }
        value2 = value3 + value6;
        word0 = value2;
        value2 = load<U8>(value2, 0);
        store<U8>(word0, 0, U32(U32(((value2 - 65u) & 255u) < 26u) ? (value2 + 32u) : value2));
    done7:;
        value10 = load<U32>(arg1, 4);
        value7 = load<U8>(arg1, 11);
        value8 = value7;
        word0 = value8;
        value6 = load<U32>(arg1, 0);
    }
    value3 = S32(S8(value8)) < 0;
    value2 = value3 ? value6 : arg1;
    value9 = value3 ? value10 : value7;
    value5 = value2 + value9;
    value3 = value2;
    if (!value9) goto done11;
    do {
        value4 = load<U8>(value3, 0);
        if (!((U32(load<U8>(((value4 >> 3) + 5634065u), 0u)) >> ((value4 & 7u) & 31)) & 1u)) goto done11;
        ++value3;
        word0 = value3;
    } while (word0 != value5);
    value2 = value5;
    goto done10;
done11:;
    if (value3 == value5) {
        value2 = value3;
        goto done10;
    }
    value4 = value3 + 1u;
    if (value5 == value4) {
        value2 = value3;
        goto done10;
    }
    value2 = value2 + value9;
    value6 = value2 - 2u;
    if (!((value2 + (value3 ^ 4294967295u)) & 1u)) {
        value2 = value3;
        goto done15;
    }
    value2 = value3;
    value9 = load<U8>(value4, 0);
    if ((U32(load<U8>(((value9 >> 3) + 5634065u), 0u)) >> ((value9 & 7u) & 31)) & 1u) {
        store<U8>(value3, 0, value9);
        value2 = value4;
    }
    value4 = value3 + 2u;
done15:;
    if (value3 != value6) {
        do {
            value3 = load<U8>(value4, 0);
            word0 = value3;
            if ((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((value3 & 7u) & 31)) & 1u) {
                store<U8>(value2, 0, value3);
                ++value2;
            }
            value3 = load<U8>(value4, 1);
            word0 = value3;
            if ((U32(load<U8>(((word0 >> 3) + 5634065u), 0u)) >> ((value3 & 7u) & 31)) & 1u) {
                store<U8>(value2, 0, value3);
                ++value2;
            }
            value4 = value4 + 2u;
            word0 = value4;
        } while (word0 != value5);
    }
    value10 = load<U32>(arg1, 4);
    value6 = load<U32>(arg1, 0);
    value7 = load<U8>(arg1, 11);
    value8 = value7;
    word0 = value8;
done10:;
    value3 = S32(S8(value8)) < 0;
    value4 = value3 ? value10 : value7;
    word0 = value4;
    value3 = value3 ? value6 : arg1;
    value5 = value2 - value3;
    if (word0 < value5) goto done2;
    value2 = (value3 + value4) - value2;
    word0 = value2;
    if (word0 == 4294967295u) {
        if (S32(S8(value8)) < 0) {
            store<U32>(arg1, 4, value5);
            goto done23;
        }
        store<U8>(arg1, 11, value5);
        value6 = arg1;
    done23:;
        store<U8>((value5 + value6), 0u, 0u);
        return;
    }
    erasetextrange(arg1, value5, value2);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1597
U32 browserhooks1597(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word3;
    word0 = load<U32>(arg2, 4);
    value3 = load<U8>(arg2, 11);
    word1 = value3;
    value3 = S32(S8(value3)) < 0;
    word2 = value3;
    if (!(word2 ? word0 : word1)) {
        return 1u;
    }
    word0 = load<U32>(arg2, 0);
    value4 = value3 ? word0 : arg2;
    value5 = load<U32>(arg1, 4);
    if (load<U8>(arg1, 12)) {
        value3 = 1u;
        goto done6;
    }
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    if (word0 == value5) {
        store<U32>(arg1, 8, 4294967295u);
        if (U32(load<U8>(value4, 0)) != 255u) goto done3;
        do {
            ++value4;
            word1 = load<U32>(arg2, 0);
            value3 = load<U8>(arg2, 11);
            value5 = S32(S8(value3)) < 0;
            word2 = load<U32>(arg2, 4);
            value2 = value4 == ((value5 ? word1 : arg2) + (value5 ? word2 : value3));
            if (value2) goto done3;
            store<U32>(arg1, 8, 4294967295u);
        } while (U32(load<U8>(value4, 0)) == 255u);
        goto done3;
    }
    do {
        if (value3 == value5) {
            store<U32>(arg1, 8, 4294967295u);
            value3 = value5;
            if (U32(load<U8>(value4, 0)) != 255u) goto done4;
            goto done11;
        }
        if (load<U32>(arg1, 8) == 10u) {
            store<U32>(arg1, 16, (load<U32>(arg1, 16) + 1u));
        }
        value2 = U32(load<U8>(value3, 0));
        ++value3;
        store<U32>(arg1, 0, value3);
        store<U32>(arg1, 8, value2);
        if (value2 != U32(load<S8>(value4, 0))) goto done5;
    done11:;
        value2 = 1u;
        ++value4;
        word0 = value4;
        word1 = load<U32>(arg2, 0);
        value6 = load<U8>(arg2, 11);
        value7 = S32(S8(value6)) < 0;
        word3 = value7;
        word2 = load<U32>(arg2, 4);
    } while (word0 != ((word3 ? word1 : arg2) + (value7 ? word2 : value6)));
    goto done3;
done6:;
    do {
        if (!(value2 & 1u)) {
            value3 = 0u;
            store<U8>(arg1, 12, 0u);
            value2 = load<U32>(arg1, 8);
            goto done17;
        }
        value6 = load<U32>(arg1, 0);
        word0 = value6;
        if (!(word0 == value5)) {
            if (load<U32>(arg1, 8) == 10u) {
                store<U32>(arg1, 16, (load<U32>(arg1, 16) + 1u));
            }
            value2 = U32(load<U8>(value6, 0));
            store<U32>(arg1, 0, (value6 + 1u));
            store<U32>(arg1, 8, value2);
        done17:;
            if (value2 == U32(load<S8>(value4, 0))) goto done15;
            if (value2 == 4294967295u) goto done4;
            if (!value3) goto done5;
            abortapp();
            __builtin_trap();
        }
        store<U32>(arg1, 8, 4294967295u);
        if (U32(load<U8>(value4, 0)) != 255u) goto done4;
    done15:;
        value2 = 1u;
        ++value4;
        word0 = value4;
        word1 = load<U32>(arg2, 0);
        value6 = load<U8>(arg2, 11);
        value7 = S32(S8(value6)) < 0;
        word3 = value7;
        word2 = load<U32>(arg2, 4);
    } while (word0 != ((word3 ? word1 : arg2) + (value7 ? word2 : value6)));
    goto done3;
done5:;
    store<U8>(arg1, 12, 1u);
done4:;
    value2 = 0u;
done3:;
    return value2;
}

// 原函式 1617
U32 browserhooks1617(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1, word2, word3;
    F64 value16 = 0, decimal0;
    F64 magnitude;
    U64 value17 = 0, value18 = 0, value19 = 0, wide0;
    frame = clientmem::pushframe(48);
    value5 = load<U32>(arg2, 4);
    if (!(load<U8>(arg2, 12))) goto branch14;
    value6 = 1u;
repeat15:;
    if (!(value2 & 1u)) {
        value6 = 0u;
        store<U8>(arg2, 12, 0u);
        value4 = load<U32>(arg2, 8);
        goto done16;
    }
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (word0 == value5) goto done13;
    if (load<U32>(arg2, 8) == 10u) {
        store<U32>(arg2, 16, (load<U32>(arg2, 16) + 1u));
    }
    value4 = U32(load<U8>(value2, 0));
    store<U32>(arg2, 0, (value2 + 1u));
    store<U32>(arg2, 8, value4);
done16:;
    value2 = 1u;
    switch ((value4 + 1u)) {
        case 0: goto done12;
        case 1: goto done19;
        case 2: goto done19;
        case 3: goto done19;
        case 4: goto done19;
        case 5: goto done19;
        case 6: goto done19;
        case 7: goto done19;
        case 8: goto done19;
        case 9: goto done19;
        case 10: goto repeat15;
        case 11: goto repeat15;
        case 12: goto done19;
        case 13: goto done19;
        case 14: goto repeat15;
        case 15: goto done19;
        case 16: goto done19;
        case 17: goto done19;
        case 18: goto done19;
        case 19: goto done19;
        case 20: goto done19;
        case 21: goto done19;
        case 22: goto done19;
        case 23: goto done19;
        case 24: goto done19;
        case 25: goto done19;
        case 26: goto done19;
        case 27: goto done19;
        case 28: goto done19;
        case 29: goto done19;
        case 30: goto done19;
        case 31: goto done19;
        case 32: goto done19;
        case 33: goto repeat15;
        default: goto done19;
    }
done19:;
    if (!value6) goto done11;
    goto done2;
branch14:;
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (word0 == value5) goto done13;
    value4 = load<U32>(arg2, 8);
    do {
        if (value4 == 10u) {
            store<U32>(arg2, 16, (load<U32>(arg2, 16) + 1u));
        }
        value4 = U32(load<U8>(value2, 0));
        ++value2;
        store<U32>(arg2, 0, value2);
        store<U32>(arg2, 8, value4);
        value7 = value4 - 9u;
        word0 = value7;
        if (word0 > 23u) goto done11;
        if (!((1u << (value7 & 31)) & 8388627u)) goto done11;
    } while (value2 != value5);
done13:;
    store<U32>(arg2, 8, 4294967295u);
done12:;
    value4 = 4294967295u;
    if (value6) {
    done11:;
        store<U8>(arg2, 12, 0u);
        goto done9;
    }
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (word0 == value5) goto done8;
    value4 = U32(load<U8>(value2, 0));
    store<U32>(arg2, 0, (value2 + 1u));
    store<U32>(arg2, 8, value4);
done9:;
    switch ((value4 - 91u)) {
        case 0: goto done26;
        case 1: goto done23;
        case 2: goto done23;
        case 3: goto done23;
        case 4: goto done23;
        case 5: goto done23;
        case 6: goto done23;
        case 7: goto done23;
        case 8: goto done23;
        case 9: goto done23;
        case 10: goto done23;
        case 11: goto done28;
        case 12: goto done23;
        case 13: goto done23;
        case 14: goto done23;
        case 15: goto done23;
        case 16: goto done23;
        case 17: goto done23;
        case 18: goto done23;
        case 19: goto done29;
        case 20: goto done23;
        case 21: goto done23;
        case 22: goto done23;
        case 23: goto done23;
        case 24: goto done23;
        case 25: goto done27;
        case 26: goto done23;
        case 27: goto done23;
        case 28: goto done23;
        case 29: goto done23;
        case 30: goto done23;
        case 31: goto done23;
        case 32: goto done25;
        default: goto done24;
    }
done29:;
    store<U8>(frame, 11, 3u);
    store<U8>(frame, 3, 0u);
    store<U16>(frame, 0, U32(load<U16>(385078u, 0)));
    store<U8>(frame, 2, U32(load<U8>(385080u, 0)));
    if (!(!browserhooks1597(arg2, frame))) {
        store<U32>(frame, 16, 0u);
        arg2 = load<U32>(arg1, 0);
        word0 = arg2;
        if (word0 != (frame + 16u)) {
            arg1 = browserhooks450((frame + 32u), (frame + 16u));
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, load<U32>(arg1, 0));
            store<U32>(arg1, 0, value2);
            value16 = load<F64>(arg2, 8);
            store<U64>(arg2, 8, load<U64>(arg1, 8));
            store<F64>(arg1, 8, value16);
            word0 = owners420(arg1);
        }
        word0 = owners420((frame + 16u));
        textview{frame}.release();
        value2 = 1u;
        goto done3;
    }
    textview{frame}.release();
    value2 = 0u;
    goto done3;
done28:;
    store<U8>(frame, 4, 0u);
    store<U32>(frame, 0, 1702063201u);
    store<U8>(frame, 11, 4u);
    if (!(!browserhooks1597(arg2, frame))) {
        store<U8>(frame, 24, 0u);
        store<U32>(frame, 16, 1u);
        arg2 = load<U32>(arg1, 0);
        word0 = arg2;
        if (word0 != (frame + 16u)) {
            arg1 = browserhooks450((frame + 32u), (frame + 16u));
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, load<U32>(arg1, 0));
            store<U32>(arg1, 0, value2);
            value16 = load<F64>(arg2, 8);
            store<U64>(arg2, 8, load<U64>(arg1, 8));
            store<F64>(arg1, 8, value16);
            word0 = owners420(arg1);
        }
        word0 = owners420((frame + 16u));
        textview{frame}.release();
        value2 = 1u;
        goto done3;
    }
    textview{frame}.release();
    value2 = 0u;
    goto done3;
done27:;
    store<U8>(frame, 11, 3u);
    store<U8>(frame, 3, 0u);
    store<U16>(frame, 0, U32(load<U16>(393706u, 0)));
    store<U8>(frame, 2, U32(load<U8>(393708u, 0)));
    if (!(!browserhooks1597(arg2, frame))) {
        store<U8>(frame, 24, 1u);
        store<U32>(frame, 16, 1u);
        arg2 = load<U32>(arg1, 0);
        word0 = arg2;
        if (word0 != (frame + 16u)) {
            arg1 = browserhooks450((frame + 32u), (frame + 16u));
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, load<U32>(arg1, 0));
            store<U32>(arg1, 0, value2);
            value16 = load<F64>(arg2, 8);
            store<U64>(arg2, 8, load<U64>(arg1, 8));
            store<F64>(arg1, 8, value16);
            word0 = owners420(arg1);
        }
        word0 = owners420((frame + 16u));
        textview{frame}.release();
        value2 = 1u;
        goto done3;
    }
    textview{frame}.release();
    value2 = 0u;
    goto done3;
done26:;
    store<U32>(frame, 16, 4u);
    value2 = newblock(12u);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    store<U32>(frame, 24, value2);
    value4 = load<U32>(arg1, 0);
    word0 = value4;
    if (word0 != (frame + 16u)) {
        value2 = browserhooks450((frame + 32u), (frame + 16u));
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value5);
        value16 = load<F64>(value4, 8);
        store<U64>(value4, 8, load<U64>(value2, 8));
        store<F64>(value2, 8, value16);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 16u));
    value2 = 1u;
    if (browserhooks851(arg2, 93u)) goto done3;
    do {
        value2 = load<U32>(arg1, 0);
        word0 = value2;
        if (load<U32>(word0, 0) != 4u) goto done2;
        value6 = load<U32>(value2, 8);
        store<U32>(frame, 32, 0u);
        value2 = load<U32>(value6, 4);
        word0 = value2;
        value4 = load<U32>(value6, 8);
        word1 = value4;
        if (word0 < word1) {
            store<U32>(value6, 4, ((browserhooks450(value2, (frame + 32u))) + 16u));
            goto done44;
        }
        value5 = load<U32>(value6, 0);
        value8 = S32((value2 - value5)) >> (4 & 31);
        value2 = value8 + 1u;
        word0 = value2;
        if (word0 >= 268435456u) goto done2;
        value4 = value4 - value5;
        value5 = S32(value4) >> (3 & 31);
        value2 = U32(value4 < 2147483632u) ? U32(U32(value2 < value5) ? value5 : value2) : 268435455u;
        if (value2) {
            if (value2 >= 268435456u) goto done22;
            word0 = newblock((value2 << 4));
            goto done46;
        }
        word0 = 0u;
    done46:;
        value4 = word0;
        value7 = value4 + (value2 << 4);
        value2 = browserhooks450((value4 + (value8 << 4)), (frame + 32u));
        value8 = value2 + 16u;
        value4 = load<U32>(value6, 4);
        word0 = value4;
        value5 = load<U32>(value6, 0);
        word1 = value5;
        if (word0 == word1) {
            store<U32>(value6, 8, value7);
            store<U32>(value6, 4, value8);
            store<U32>(value6, 0, value2);
            goto done47;
        }
        do {
            value4 = value4 - 16u;
            value2 = browserhooks450((value2 - 16u), value4);
        } while (value4 != value5);
        store<U32>(value6, 8, value7);
        value4 = load<U32>(value6, 4);
        store<U32>(value6, 4, value8);
        value5 = load<U32>(value6, 0);
        store<U32>(value6, 0, value2);
        if (value4 == value5) goto done47;
        do {
            value4 = owners420((value4 - 16u));
            word0 = value4;
        } while (word0 != value5);
    done47:;
        if (!value5) goto done44;
        freeblock(value5);
    done44:;
        value2 = frame + 32u;
        word0 = owners420(value2);
        store<U32>(frame, 32, (load<U32>(value6, 4) - 16u));
        if (!browserhooks1617(value2, arg2)) {
            value2 = 0u;
            goto done3;
        }
    } while (browserhooks851(arg2, 44u));
    value2 = browserhooks851(arg2, 93u);
    goto done3;
done25:;
    store<U32>(frame, 16, 5u);
    value2 = newblock(24u);
    store<U32>(value2, 20, 0u);
    store<U32>(value2, 12, 0u);
    store<U64>(value2, 4, 0ull);
    store<U32>(value2, 0, 4428592u);
    store<U32>(frame, 24, value2);
    value4 = load<U32>(arg1, 0);
    word0 = value4;
    if (word0 != (frame + 16u)) {
        value2 = browserhooks450((frame + 32u), (frame + 16u));
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value5);
        value16 = load<F64>(value4, 8);
        store<U64>(value4, 8, load<U64>(value2, 8));
        store<F64>(value2, 8, value16);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 16u));
    value2 = 1u;
    if (browserhooks851(arg2, 125u)) goto done3;
    value12 = (frame + 32u) | 4u;
repeat53:;
    store<U32>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    word0 = 1u;
    if (!browserhooks851(arg2, 34u)) goto done54;
    word0 = 1u;
    if (!(recordwriters2510((frame + 32u), arg2))) goto done54;
    word0 = 1u;
    if (!browserhooks851(arg2, 58u)) goto done54;
    value7 = load<U32>(arg1, 0);
    word0 = value7;
    if (load<U32>(word0, 0) != 5u) goto done2;
    value8 = load<U32>(frame, 32);
    value2 = load<S8>(frame, 43);
    value4 = S32(value2) < 0;
    value5 = value4 ? value8 : (frame + 32u);
    word0 = load<U32>(frame, 36);
    value2 = value4 ? word0 : (value2 & 255u);
    word0 = value2;
    if (word0 < 4u) {
        value4 = value5;
        value5 = value2;
        value6 = value5;
        word0 = value6;
        goto done55;
    }
    value6 = value2 - 4u;
    word0 = value6;
    if (word0 & 4u) {
        value4 = value5;
        value5 = value2;
        goto done57;
    }
    value4 = value4 ? (value8 + 4u) : value12;
    value5 = load<U32>(value5, 0) * 1540483477u;
    value5 = (((value5 >> 24) ^ value5) * 1540483477u) ^ (value2 * 1540483477u);
    value2 = value6;
done57:;
    if (value6 < 4u) goto done55;
    do {
        value6 = load<U32>(value4, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value4, 0) * 1540483477u;
        value5 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value4 = value4 + 8u;
        value2 = value2 - 8u;
        value6 = value2;
        word0 = value6;
    } while (value2 > 3u);
done55:;
    value2 = load<U32>(value7, 8);
    switch ((value6 - 1u)) {
        case 0: goto done61;
        case 1: goto done62;
        case 2: goto done63;
        default: goto done60;
    }
done63:;
    value5 = (U32(load<U8>(value4, 2)) << 16) ^ value5;
done62:;
    value5 = (U32(load<U8>(value4, 1)) << 8) ^ value5;
done61:;
    value5 = (value5 ^ U32(load<U8>(value4, 0))) * 1540483477u;
done60:;
    value4 = frame + 32u;
    value6 = textview{value4}.size(value7);
    word0 = load<U32>(value4, 0);
    value13 = value7 ? word0 : value4;
    value4 = ((value5 >> 13) ^ value5) * 1540483477u;
    value17 = (U64(((value4 >> 15) ^ value4))) * 3432918353ull;
    value7 = U32(((value17 >> (32ull & 63)) ^ value17));
    value5 = value7;
    value4 = value5 >> 7;
    value19 = (U64((value5 & 127u))) * 72340172838076673ull;
    value14 = load<U32>(value2, 4);
    value15 = load<U32>(value2, 0);
    value5 = load<U32>(value2, 12);
    value8 = 0u;
repeat64:;
    value10 = value4 & value5;
    value18 = load<U64>((value15 + value10), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value11 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value10) & value5;
            value4 = value14 + (value11 << 5);
            word1 = load<U32>(value4, 4);
            value9 = load<U8>(value4, 11);
            word2 = value9;
            value9 = S32(S8(value9)) < 0;
            word3 = value9;
            if (value6 == (word3 ? word1 : word2)) {
                if (!value6) goto done65;
                word0 = load<U32>(value4, 0);
                if (!(comparebytes((value9 ? word0 : value4), value13, value6))) goto done65;
            }
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (wide0 != 0ull);
    }
    value11 = 4294967295u;
    word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done65;
    value8 = value8 + 8u;
    value4 = value8 + value10;
    goto repeat64;
done65:;
    value4 = value11;
    word0 = value4;
    if (word0 == 4294967295u) {
        value4 = claimtextvalueslot(value2, value7);
        value6 = load<U32>(value2, 4) + (value4 << 5);
        if (S32(load<S8>(frame, 43)) >= 0) {
            store<U64>(value6, 0, load<U64>(frame, 32));
            store<U32>(value6, 8, load<U32>(frame, 40));
            goto done71;
        }
        word1 = load<U32>(frame, 32);
        initterminatedtext(value6, word1, load<U32>(frame, 36));
    done71:;
        value5 = value2 + 4u;
        store<U32>(value6, 16, 0u);
        value6 = value7 & 127u;
        store<U8>((load<U32>(value2, 0) + value4), 0u, value6);
        word0 = load<U32>(value2, 0);
        value2 = load<U32>(value2, 12);
        store<U8>((word0 + ((value2 & (value4 - 8u)) + (value2 & 7u))), 1u, value6);
        goto done69;
    }
    value5 = value2 + 4u;
done69:;
    store<U32>(frame, 16, ((load<U32>(value5, 0) + (value4 << 5)) + 16u));
    word0 = (browserhooks1617((frame + 16u), arg2)) ^ 1u;
done54:;
    value2 = word0;
    if (S32(load<S8>(frame, 43)) < 0) {
        freeblock(load<U32>(frame, 32));
    }
    if (value2) {
        value2 = 0u;
        goto done3;
    }
    if (browserhooks851(arg2, 44u)) goto repeat53;
    value2 = browserhooks851(arg2, 125u);
    goto done3;
done24:;
    if (value4 == 34u) goto done4;
done23:;
    if (!(!U32(U32(value4 != 45u) & U32((value4 - 48u) >= 10u)))) goto branch75;
    store<U8>(arg2, 12, 1u);
    store<U32>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    value4 = 1u;
repeat76:;
    if (value4 & 255u) {
        store<U8>(arg2, 12, 0u);
        value4 = load<U32>(arg2, 8);
        goto done81;
    }
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (word0 == load<U32>(arg2, 4)) {
        store<U32>(arg2, 8, 4294967295u);
        goto done80;
    }
    if (load<U32>(arg2, 8) == 10u) {
        store<U32>(arg2, 16, (load<U32>(arg2, 16) + 1u));
    }
    value4 = U32(load<U8>(value2, 0));
    store<U32>(arg2, 0, (value2 + 1u));
    store<U32>(arg2, 8, value4);
done81:;
    if ((value4 - 48u) < 10u) goto done79;
    value2 = 46u;
    switch ((value4 - 43u)) {
        case 0: goto done79;
        case 1: goto done85;
        case 2: goto done79;
        case 3: goto done78;
        case 4: goto done85;
        case 5: goto done85;
        case 6: goto done85;
        case 7: goto done85;
        case 8: goto done85;
        case 9: goto done85;
        case 10: goto done85;
        case 11: goto done85;
        case 12: goto done85;
        case 13: goto done85;
        case 14: goto done85;
        case 15: goto done85;
        case 16: goto done85;
        case 17: goto done85;
        case 18: goto done85;
        case 19: goto done85;
        case 20: goto done85;
        case 21: goto done85;
        case 22: goto done85;
        case 23: goto done85;
        case 24: goto done85;
        case 25: goto done85;
        case 26: goto done79;
        default: goto done86;
    }
done86:;
    if (value4 == 101u) goto done79;
    if (value4 == 4294967295u) goto done80;
done85:;
    store<U8>(arg2, 12, 1u);
done80:;
    word0 = 0u;
    word1 = load<U32>(frame, 36);
    arg2 = load<U8>(frame, 43);
    word2 = arg2;
    arg2 = S32((arg2 << 24)) >> (24 & 31);
    word3 = arg2;
    if (!U32(U32(S32(word3) < 0) ? word1 : word2)) goto done5;
    store<U32>(6568180u, 0, 0u);
    word0 = load<U32>(frame, 32);
    value17 = U64(values1745(U32(U32(S32(arg2) < 0) ? word0 : (frame + 32u)), (frame + 16u), 10u));
    if (load<U32>(6568180u, 0)) {
        arg2 = load<U32>(frame, 32);
        value4 = U32(load<U8>(frame, 43));
        goto done7;
    done79:;
        value2 = value4;
    done78:;
        appendtextbyte((frame + 32u), U32(S32((value2 << 24)) >> (24 & 31)));
        value4 = U32(load<U8>(arg2, 12));
        goto repeat76;
    }
    word0 = load<U32>(frame, 16);
    arg2 = load<U32>(frame, 32);
    word1 = arg2;
    value2 = load<U8>(frame, 43);
    value4 = S32((value2 << 24)) >> (24 & 31);
    value5 = S32(value4) < 0;
    word3 = value5;
    word2 = load<U32>(frame, 36);
    if (word0 != ((word3 ? word1 : (frame + 32u)) + (value5 ? word2 : value2))) goto done7;
    arg2 = load<U32>(arg1, 0);
    arg1 = clientmem::pushframe(32);
    store<U64>(arg1, 8, value17);
    store<U32>(arg1, 0, 6u);
    if (arg1 != arg2) {
        value2 = browserhooks450((arg1 + 16u), arg1);
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value16 = load<F64>(arg2, 8);
        store<U64>(arg2, 8, load<U64>(value2, 8));
        store<F64>(value2, 8, value16);
        word0 = owners420(value2);
    }
    word0 = owners420(arg1);
    clientmem::popframe(arg1, 32);
    goto done6;
branch75:;
    value2 = 0u;
    if (value4 == 4294967295u) goto done3;
    store<U8>(arg2, 12, 1u);
    goto done3;
done22:;
    browserhooks413();
    __builtin_trap();
done8:;
    store<U32>(arg2, 8, 4294967295u);
    value2 = 0u;
    goto done3;
done7:;
    word0 = arg2;
    arg2 = frame + 32u;
    value16 = recordreaders667(U32(U32(S32(S8(value4)) < 0) ? word0 : arg2), (frame + 16u));
    decimal0 = value16;
    word0 = 0u;
    word1 = load<U32>(frame, 16);
    word2 = load<U32>(frame, 32);
    word3 = arg2;
    arg2 = load<U8>(frame, 43);
    value2 = S32(S8(arg2)) < 0;
    word2 = value2 ? word2 : word3;
    word3 = load<U32>(frame, 36);
    if (word1 != (word2 + (value2 ? word3 : arg2))) goto done5;
    arg2 = load<U32>(arg1, 0);
    arg1 = clientmem::pushframe(32);
    store<U32>(arg1, 0, 2u);
    if (value16 != value16) goto done89;
    magnitude = __builtin_fabs(value16);
    if (magnitude == __builtin_inf()) goto done89;
    store<F64>(arg1, 8, value16);
    if (arg1 != arg2) {
        value2 = browserhooks450((arg1 + 16u), arg1);
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value16 = load<F64>(arg2, 8);
        store<U64>(arg2, 8, load<U64>(value2, 8));
        store<F64>(value2, 8, value16);
        word0 = owners420(value2);
    }
    word0 = owners420(arg1);
    clientmem::popframe(arg1, 32);
    goto done88;
done89:;
    abortapp();
    __builtin_trap();
done88:;
done6:;
    word0 = 1u;
done5:;
    value2 = word0;
    if (S32(load<S8>(frame, 43)) >= 0) goto done3;
    freeblock(load<U32>(frame, 32));
    goto done3;
done4:;
    store<U32>(frame, 16, 3u);
    value2 = newblock(12u);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 8, 0u);
    store<U32>(frame, 24, value2);
    value4 = load<U32>(arg1, 0);
    word0 = value4;
    if (word0 != (frame + 16u)) {
        value2 = browserhooks450((frame + 32u), (frame + 16u));
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, load<U32>(value2, 0));
        store<U32>(value2, 0, value5);
        value16 = load<F64>(value4, 8);
        store<U64>(value4, 8, load<U64>(value2, 8));
        store<F64>(value2, 8, value16);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 16u));
    arg1 = load<U32>(arg1, 0);
    word0 = arg1;
    if (load<U32>(word0, 0) != 3u) goto done2;
    word0 = load<U32>(arg1, 8);
    value2 = recordwriters2510(word0, arg2);
done3:;
    clientmem::popframe(frame, 48);
    return value2;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1630
U32 browserhooks1630(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U64 value5 = 0;
    value5 = arg2 >> (32ull & 63);
    value3 = U32(value5);
    if (value3 < 4294967280u) {
        if (value3 >= 11u) {
            value4 = (value3 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(arg1, 8, (value4 | 2147483648u));
            store<U32>(arg1, 0, value2);
            store<U32>(arg1, 4, value3);
            goto done4;
        }
        store<U8>(arg1, 11, value5);
        value2 = arg1;
        if (value3) {
        done4:;
            word0 = copymemory(value2, U32(arg2), value3);
        }
        store<U8>((value2 + value3), 0u, 0u);
        store<U32>(arg1, 44, 0u);
        store<U64>(arg1, 36, 0ull);
        store<U64>(arg1, 28, 0ull);
        store<U64>(arg1, 20, 0ull);
        store<U64>(arg1, 12, 0ull);
        store<U64>(arg1, 68, 0ull);
        store<U32>(arg1, 60, 0u);
        store<U64>(arg1, 52, 0ull);
        store<U32>(arg1, 48, 4519584u);
        store<U64>(arg1, 76, 0ull);
        store<U64>(arg1, 84, 0ull);
        store<U64>(arg1, 92, 0ull);
        store<U16>(arg1, 132, 256u);
        store<U64>(arg1, 108, 0ull);
        store<U64>(arg1, 100, 4294967295ull);
        store<U64>(arg1, 134, 0ull);
        store<U32>(arg1, 142, 0u);
        value2 = arg1 + 216u;
        store<U64>(value2, 0, 0ull);
        store<U8>(arg1, 184, 0u);
        store<U32>(arg1, 148, 1u);
        store<U64>(arg1, 152, 0ull);
        store<U64>(arg1, 160, 0ull);
        store<U64>(arg1, 168, 0ull);
        store<U8>(arg1, 176, 0u);
        store<U64>(arg1, 188, 0ull);
        store<U64>(arg1, 196, 0ull);
        store<U64>(arg1, 204, 0ull);
        store<U32>(arg1, 212, value2);
        value2 = arg1 + 228u;
        store<U64>(value2, 0, 0ull);
        store<U32>(arg1, 224, value2);
        word0 = fillmemory((arg1 + 236u), 0u, 68u);
        store<U64>(arg1, 320, 0ull);
        store<U64>(arg1, 312, 1065353216ull);
        store<U64>(arg1, 304, 4575657222473777152ull);
        allocatedblock = allocblock(56u);
        store<U32>(arg1, 372, 0u);
        store<U64>(arg1, 364, 0ull);
        store<U64>(arg1, 356, 0ull);
        store<U64>(arg1, 348, 0ull);
        store<U64>(arg1, 340, 0ull);
        store<U32>(arg1, 336, allocatedblock);
        store<U64>(arg1, 328, 8589934593ull);
        store<U64>(allocatedblock, 8, 9205357640488583168ull);
        store<U64>(allocatedblock, 0, 9205357640488583168ull);
        store<U32>(allocatedblock, 24, 4294967295u);
        store<U64>(allocatedblock, 16, 18446744073709551615ull);
        allocatedblock2 = allocblock(56u);
        store<U32>(arg1, 444, 0u);
        store<U64>(arg1, 436, 0ull);
        store<U64>(arg1, 428, 0ull);
        store<U64>(arg1, 420, 0ull);
        store<U64>(arg1, 412, 0ull);
        store<U64>(arg1, 376, 0ull);
        store<U64>(arg1, 384, 0ull);
        store<U64>(arg1, 392, 0ull);
        store<U32>(arg1, 408, allocatedblock2);
        store<U64>(arg1, 400, 8589934593ull);
        store<U64>(allocatedblock2, 8, 9205357640488583168ull);
        store<U64>(allocatedblock2, 0, 9205357640488583168ull);
        store<U32>(allocatedblock2, 24, 4294967295u);
        store<U64>(allocatedblock2, 16, 18446744073709551615ull);
        return arg1;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1694
void browserhooks1694(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, word2;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 15, 0u);
    store<U8>(frame, 14, arg6);
    store<U8>(frame, 13, arg5);
    store<U8>(frame, 12, 37u);
    if (arg6) {
        arg5 = U32(load<U8>(frame, 13));
        store<U8>(frame, 13, U32(load<U8>(frame, 14)));
        store<U8>(frame, 14, arg5);
    }
    word2 = load<U32>(arg3, 0) - arg2;
    store<U32>(arg3, 0, ((browsercall87(arg2, word2, (frame + 12u), arg4, arg1)) + arg2));
    clientmem::popframe(frame, 16);
}

// 原函式 1782
void browserhooks1782(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2, word3;
    F32 value14 = 0;
    frame = clientmem::pushframe(176);
    word0 = load<U32>(input, 0);
    value5 = load<U32>(word0, 0);
    word0 = value5;
    word1 = load<U32>(input, 4);
    value6 = load<U32>(word1, 0);
    word1 = value6;
    if (word0 == word1) goto done3;
    value4 = load<U32>(input, 8);
    word0 = load<U32>(value4, 16);
    value2 = (word0 + (load<U32>(value4, 8) * 28u)) - 28u;
    input = load<U8>(value2, 24);
    word0 = input;
    if (!(word0 != 255u)) goto branch6;
    store<U32>(frame, 104, (frame + 48u));
    word2 = load<U32>(((input << 2) + 4557092u), 0u);
    value8 = reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 104u), value2);
    value10 = load<U32>(value4, 0);
    value3 = value6 - value5;
    word0 = value3;
    if (word0 < 4u) goto done4;
    value13 = value3 - 3u;
    input = 0u;
    value7 = value3;
repeat7:;
    value2 = input + value5;
    word0 = value2;
    if (U32(load<U8>(word0, 0)) != 38u) goto done8;
    switch ((U32(load<U8>(value2, 1)) - 103u)) {
        case 0: goto done9;
        case 1: goto done8;
        case 2: goto done8;
        case 3: goto done8;
        case 4: goto done8;
        case 5: goto done9;
        default: goto done8;
    }
done9:;
    if (U32(load<U8>(value2, 2)) != 116u) goto done8;
    value6 = input + 3u;
    value2 = U32(load<U8>((value5 + value6), 0u)) == 59u;
    value7 = value2 ? (value7 - 3u) : value7;
    input = value2 ? value6 : input;
done8:;
    ++input;
    word1 = input;
    if (value13 > word1) goto repeat7;
    goto done5;
branch6:;
    browserhooks413();
    __builtin_trap();
done5:;
    if (value3 == value7) goto done4;
    value6 = 5419120u;
    value2 = 0u;
    if (value7 >= 16384u) {
        if (!load<U8>(5435516u, 0)) {
            store<U64>(5435504u, 0, 0ull);
            store<U32>(5435512u, 0, 0u);
            store<U8>(5435516u, 0, 1u);
        }
        resizetextzeroed(5435504u, value7);
        word0 = load<U32>(5435504u, 0);
        word2 = S32(load<S8>(5435515u, 0)) < 0;
        value6 = word2 ? word0 : 5435504u;
    }
    input = value6;
repeat12:;
    value9 = value2 + value5;
    value11 = load<U8>(value9, 0);
    word0 = value11;
    if (word0 != 38u) {
        value4 = value2;
        goto done13;
    }
    value11 = 38u;
    value4 = value2;
    value12 = load<U8>(value9, 1);
    switch ((value12 - 103u)) {
        case 0: goto done15;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done13;
        case 4: goto done13;
        case 5: goto done15;
        default: goto done13;
    }
done15:;
    if (U32(load<U8>(value9, 2)) != 116u) goto done13;
    value2 = value4 + 3u;
    word0 = value2;
    value2 = U32(load<U8>((value2 + value5), 0u)) == 59u;
    value4 = value2 ? word0 : value4;
    value11 = U32(value2 ? U32(U32(value12 == 108u) ? 60u : 62u) : 38u);
done13:;
    store<U8>(input, 0, value11);
    ++input;
    value2 = value4 + 1u;
    word0 = value2;
    if (word0 < value13) goto repeat12;
    if (value2 >= value3) goto done16;
    value12 = (value3 + (value4 ^ 4294967295u)) & 3u;
    if (value12) {
        value9 = 0u;
        do {
            store<U8>(input, 0, U32(load<U8>((value2 + value5), 0u)));
            ++value2;
            ++input;
            ++value9;
            word0 = value9;
        } while (word0 != value12);
    }
    if (((value3 - value4) - 2u) < 3u) goto done16;
    do {
        value4 = value2 + value5;
        store<U8>(input, 0, U32(load<U8>(value4, 0)));
        store<U8>(input, 1, U32(load<U8>(value4, 1)));
        store<U8>(input, 2, U32(load<U8>(value4, 2)));
        store<U8>(input, 3, U32(load<U8>(value4, 3)));
        input = input + 4u;
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done16:;
    value3 = value7;
    value5 = value6;
done4:;
    value14 = load<F32>(value8, 0);
    store<U8>(frame, 106, U32(load<U8>(value8, 9)));
    store<U16>(frame, 104, U32(load<U16>(value8, 7)));
    value2 = U32(load<U8>(value8, 6));
    input = U32(load<U16>(value8, 4));
    store<U8>(frame, 16, 0u);
    store<U16>(frame, 168, input);
    store<U8>(frame, 170, value2);
    store<U8>(frame, 8, 0u);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 0, 0u);
    if (!(value3 >= 4294967280u)) {
        input = frame + 20u;
        if (value3 >= 11u) {
            value6 = (value3 + 16u) & 4294967280u;
            value2 = newblock(value6);
            store<U32>(frame, 28, (value6 | 2147483648u));
            store<U32>(frame, 24, value3);
            store<U32>(frame, 20, value2);
            goto done21;
        }
        store<U8>(frame, 31, value3);
        value2 = input;
        if (value3) {
        done21:;
            word0 = copymemory(value2, value5, value3);
        }
        store<U8>((value2 + value3), 0u, 0u);
        store<U32>(frame, 40, 1039516303u);
        store<U8>(frame, 34, U32(load<U8>(frame, 170)));
        store<U8>(frame, 37, U32(load<U8>(frame, 106)));
        store<U8>(frame, 68, U32(load<U8>(frame, 16)));
        store<U64>(frame, 60, load<U64>(frame, 8));
        store<F32>(frame, 44, value14);
        store<U16>(frame, 32, U32(load<U16>(frame, 168)));
        store<U16>(frame, 35, U32(load<U16>(frame, 104)));
        store<U64>(frame, 52, load<U64>(frame, 0));
        store<U32>(frame, 80, load<U32>(input, 8));
        store<U64>(frame, 72, load<U64>(input, 0));
        store<U64>(input, 0, 0ull);
        store<U32>(input, 8, 0u);
        store<U8>(frame, 100, 0u);
        store<U64>(frame, 92, load<U64>(frame, 40));
        store<U64>(frame, 84, load<U64>(frame, 32));
        value5 = load<U32>(value10, 4);
        word0 = value5;
        if (!word0) {
            indirect750((value10 + 4u));
            value5 = load<U32>(value10, 4);
        }
        store<U8>(frame, 156, 255u);
        store<U8>(frame, 108, 0u);
        word0 = frame + 168u;
        input = frame + 104u;
        value6 = input | 4u;
        word1 = value6;
        value2 = (frame + 48u) | 4u;
        word2 = value2;
        word3 = load<U32>(4429144u, 0);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(frame, 156, U32(load<U8>(frame, 100)));
        indirect683(load<U32>(value10, 12), (value5 - 1u), input);
        input = load<U8>(frame, 156);
        word0 = input;
        if (word0 != 255u) {
            store<U64>(frame, 168, load<U64>(4429136u, 0));
            word0 = frame + 160u;
            word1 = value6;
            word2 = load<U32>(((frame + 168u) + (input << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        input = load<U8>(frame, 100);
        word0 = input;
        if (word0 == 255u) goto done3;
        store<U64>(frame, 104, load<U64>(4429136u, 0));
        word0 = frame + 168u;
        word1 = value2;
        word2 = load<U32>(((frame + 104u) + (input << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    done3:;
        clientmem::popframe(frame, 176);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1810
void browserhooks1810(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 allocatedblock;
    F64 value5 = 0;
    F64 magnitude;
    U64 wide0;
    value2 = load<U32>(arg1, 4);
    if (S32(value2) < S32((load<U32>(arg1, 8) >> 1))) {
        word0 = load<U32>(arg1, 0) + (value2 << 2);
        store<U32>(word0, 0, load<U32>(arg2, 0));
        goto done5;
    }
    if (!(S32(value2) >= 1073741823)) {
        value3 = value2 + 1u;
        if (S32(value2) >= 0) {
            value5 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value5);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value5);
                goto done8;
            }
            wide0 = 9223372036854775808ull;
        done8:;
            word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
            goto done7;
        }
        word0 = value3;
    done7:;
        value2 = word0 << 2;
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value2 + value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value2 > value3) ? value2 : (word1 & value3);
        allocatedblock = allocblock(value3);
        if ((allocatedblock ? 0u : value3)) goto done3;
        if (!allocatedblock) goto done2;
        value4 = load<U32>(arg1, 4) << 2;
        store<U32>((allocatedblock + value4), 0u, load<U32>(arg2, 0));
        if (value4) {
            word1 = load<U32>(arg1, 0);
            word0 = copymemory(allocatedblock, word1, value4);
        }
        arg2 = (value3 >> 1) | 1u;
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done11;
        value3 = load<U32>(arg1, 0);
        if (!value3) goto done11;
        freeblock(value3);
    done11:;
        store<U32>(arg1, 8, arg2);
        store<U32>(arg1, 0, allocatedblock);
        value2 = load<U32>(arg1, 4);
    done5:;
        store<U32>(arg1, 4, (value2 + 1u));
        return;
    }
    recordwriters593();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1813
U32 browserhooks1813(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0;
    F64 magnitude;
    U64 wide0;
    value1 = load<U32>(input, 4);
    if (S32(value1) < S32((load<U32>(input, 8) >> 1))) {
        value2 = load<U32>(input, 0);
        goto done5;
    }
    if (!(S32(value1) >= 76695844)) {
        value4 = 1u;
        value3 = value1 + 1u;
        if (S32(value1) >= 0) {
            value5 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value5);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value5);
                goto done8;
            }
            wide0 = 9223372036854775808ull;
        done8:;
            word0 = U32(S64(wide0) < S64(76695836ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 76695844u;
            goto done7;
        }
        word0 = value3;
    done7:;
        value3 = word0 * 56u;
        if (value3) {
            value1 = U32(value3 > 32768u) ? 4095u : 7u;
            word1 = value1;
            value1 = value1 ^ 4294967295u;
            value1 = U32(value1 < value3) ? value3 : ((word1 + value3) & value1);
            value2 = allocblock(value1);
            if ((value2 ? 0u : value1)) goto done3;
            if (!value2) goto done2;
            value4 = (udiv(value1, 56u) << 1) | 1u;
            word0 = load<U32>(input, 4);
            goto done10;
        }
        word0 = value1;
    done10:;
        value1 = word0 * 56u;
        if (value1) {
            word1 = load<U32>(input, 0);
            word0 = copymemory(value2, word1, value1);
        }
        if (!(U32(load<U8>(input, 8)) & 1u)) goto done12;
        value1 = load<U32>(input, 0);
        if (!value1) goto done12;
        freeblock(value1);
    done12:;
        store<U32>(input, 8, value4);
        store<U32>(input, 0, value2);
        value1 = load<U32>(input, 4);
    done5:;
        store<U32>(input, 4, (value1 + 1u));
        return (value2 + (value1 * 56u));
    }
    recordwriters593();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1861
U32 browserhooks1861(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0;
    F64 magnitude;
    U64 wide0;
    value1 = load<U32>(input, 4);
    if (S32(value1) < S32((load<U32>(input, 8) >> 1))) {
        value2 = load<U32>(input, 0);
        goto done5;
    }
    if (!(S32(value1) >= 536870911)) {
        value4 = 1u;
        value3 = value1 + 1u;
        if (S32(value1) >= 0) {
            value5 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value5);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value5);
                goto done8;
            }
            wide0 = 9223372036854775808ull;
        done8:;
            word0 = U32(S64(wide0) < S64(536870903ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 536870911u;
            goto done7;
        }
        word0 = value3;
    done7:;
        value3 = word0 << 3;
        if (value3) {
            value1 = U32(value3 > 32768u) ? 4095u : 7u;
            word1 = value1;
            value1 = value1 ^ 4294967295u;
            value1 = U32(value1 < value3) ? value3 : ((word1 + value3) & value1);
            value2 = allocblock(value1);
            if ((value2 ? 0u : value1)) goto done3;
            if (!value2) goto done2;
            value4 = (value1 >> 2) | 1u;
            word0 = load<U32>(input, 4);
            goto done10;
        }
        word0 = value1;
    done10:;
        value1 = word0 << 3;
        if (value1) {
            word1 = load<U32>(input, 0);
            word0 = copymemory(value2, word1, value1);
        }
        if (!(U32(load<U8>(input, 8)) & 1u)) goto done12;
        value1 = load<U32>(input, 0);
        if (!value1) goto done12;
        freeblock(value1);
    done12:;
        store<U32>(input, 8, value4);
        store<U32>(input, 0, value2);
        value1 = load<U32>(input, 4);
    done5:;
        store<U32>(input, 4, (value1 + 1u));
        return (value2 + (value1 << 3));
    }
    recordwriters593();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1899
void browserhooks1899(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    if (arg1 == arg2) goto done5;
    store<U32>(arg1, 4, 0u);
    value2 = load<U32>(arg2, 4);
    if (S32(value2) > S32((load<U32>(arg1, 8) >> 1))) {
        if (S32(value2) >= 1073741824) goto done4;
        value2 = value2 << 2;
        if (!value2) {
            value2 = 0u;
            value3 = 1u;
            goto done7;
        }
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value2 > value3) ? value2 : ((word1 + value2) & value3);
        value2 = allocblock(value3);
        if ((value2 ? 0u : value3)) goto done3;
        if (!value2) goto done2;
        value3 = (value3 >> 1) | 1u;
        value4 = load<U32>(arg1, 4) << 2;
        if (!value4) goto done7;
        word1 = load<U32>(arg1, 0);
        word0 = copymemory(value2, word1, value4);
    done7:;
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done9;
        value4 = load<U32>(arg1, 0);
        if (!value4) goto done9;
        freeblock(value4);
    done9:;
        store<U32>(arg1, 8, value3);
        store<U32>(arg1, 0, value2);
        value2 = load<U32>(arg2, 4);
    }
    store<U32>(arg1, 4, value2);
    if (!value2) goto done5;
    arg2 = load<U32>(arg2, 0);
    if (!arg2) goto done5;
    value2 = value2 << 2;
    if (!value2) goto done5;
    word0 = load<U32>(arg1, 0);
    word0 = copymemory(word0, arg2, value2);
done5:;
    return;
done4:;
    recordwriters593();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1900
void browserhooks1900(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    if (arg1 == arg2) goto done5;
    store<U32>(arg1, 4, 0u);
    value2 = load<U32>(arg2, 4);
    if (S32(value2) > S32((load<U32>(arg1, 8) >> 1))) {
        if (S32(value2) >= 536870912) goto done4;
        value2 = value2 << 3;
        if (!value2) {
            value2 = 0u;
            value3 = 1u;
            goto done7;
        }
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value2 > value3) ? value2 : ((word1 + value2) & value3);
        value2 = allocblock(value3);
        if ((value2 ? 0u : value3)) goto done3;
        if (!value2) goto done2;
        value3 = (value3 >> 2) | 1u;
        value4 = load<U32>(arg1, 4) << 3;
        if (!value4) goto done7;
        word1 = load<U32>(arg1, 0);
        word0 = copymemory(value2, word1, value4);
    done7:;
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done9;
        value4 = load<U32>(arg1, 0);
        if (!value4) goto done9;
        freeblock(value4);
    done9:;
        store<U32>(arg1, 8, value3);
        store<U32>(arg1, 0, value2);
        value2 = load<U32>(arg2, 4);
    }
    store<U32>(arg1, 4, value2);
    if (!value2) goto done5;
    arg2 = load<U32>(arg2, 0);
    if (!arg2) goto done5;
    value2 = value2 << 3;
    if (!value2) goto done5;
    word0 = load<U32>(arg1, 0);
    word0 = copymemory(word0, arg2, value2);
done5:;
    return;
done4:;
    recordwriters593();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1901
void browserhooks1901(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    store<U64>(arg1, 260, 274877906944ull);
    store<U32>(arg1, 256, arg1);
    browserhooks1900((arg1 + 256u), (arg2 + 256u));
    store<U64>(arg1, 304, 274877906944ull);
    value3 = arg1 + 268u;
    store<U32>(arg1, 300, value3);
    if (arg1 == arg2) goto done4;
    value2 = load<U32>(arg2, 304);
    if (S32(value2) >= 33) {
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value3;
        value3 = value3 ^ 4294967295u;
        value2 = U32(value2 > value3) ? value2 : ((word1 + value2) & value3);
        value3 = allocblock(value2);
        if ((value3 ? 0u : value2)) goto done3;
        if (!value3) goto done2;
        value4 = load<U32>(arg1, 304);
        if (value4) {
            word1 = load<U32>(arg1, 300);
            word0 = copymemory(value3, word1, value4);
        }
        if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done7;
        value4 = load<U32>(arg1, 300);
        if (!value4) goto done7;
        freeblock(value4);
    done7:;
        store<U32>(arg1, 300, value3);
        store<U32>(arg1, 308, U32(U32(U32(U32(value2 < 2147483647u) ? value2 : 2147483647u) << 1) | 1u));
        value2 = load<U32>(arg2, 304);
    }
    store<U32>(arg1, 304, value2);
    if (!value2) goto done4;
    value4 = load<U32>(arg2, 300);
    if (!value4) goto done4;
    word0 = copymemory(value3, value4, value2);
done4:;
    store<U64>(arg1, 380, 137438953472ull);
    value2 = arg1 + 376u;
    store<U32>(value2, 0, (arg1 + 312u));
    browserhooks1899(value2, (arg2 + 376u));
    store<U32>(arg1, 403, load<U32>(arg2, 403));
    store<U64>(arg1, 396, load<U64>(arg2, 396));
    store<U64>(arg1, 388, load<U64>(arg2, 388));
    return;
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1902
void browserhooks1902(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 12);
    if (S32(value2) > 0) {
        value3 = arg2 + 1u;
        if (value3 != value2) {
            value5 = load<U32>(arg1, 4);
            word1 = arg2;
            arg2 = load<U32>(arg1, 0);
            word0 = buffers447((value5 + (word1 * arg2)), (value5 + (arg2 * value3)), (arg2 * (value2 - value3)));
        }
        value3 = value2 - 1u;
        if (S32(value3) > S32(load<U32>(arg1, 8))) {
            arg2 = 2147483647u;
            if (value3 <= 2147483642u) {
                arg2 = ((value2 + 3u) >> 2) + 4u;
                arg2 = U32(U32((2147483648u - value2) > arg2) ? (arg2 + value3) : 2147483647u);
            }
            value2 = load<U32>(arg1, 0);
            value5 = U32(value2 == 1u) ? ((arg2 + 15u) & 4294967280u) : arg2;
            store<U32>(arg1, 8, value5);
            if ((U32(((U64(value2) * U64(value5)) >> (32ull & 63))))) goto done3;
            arg2 = load<U32>(arg1, 4);
            value2 = value2 * value5;
            if (!value2) {
                value2 = 0u;
                if (!arg2) goto done8;
                freeblock(arg2);
                goto done8;
            }
            value2 = owners778(arg2, value2);
            if (!value2) goto done2;
        done8:;
            store<U32>(arg1, 4, value2);
        }
        store<U32>(arg1, 12, value3);
        clientmem::popframe(frame, 16);
        return;
    }
    recordwriters1396();
    __builtin_trap();
done3:;
    store<U32>(frame, 8, 414133u);
    store<U32>(frame, 4, 88u);
    store<U32>(frame, 0, 388791u);
    recordwriters634(428047u, frame);
    __builtin_trap();
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1927
void browserhooks1927(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U32 word3;
    F64 decimal1;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(input, 0);
    switch ((value1 - 1024u)) {
        case 0: goto done4;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done7;
    }
done7:;
    if ((value1 - 1792u) < 3u) goto done3;
    switch ((value1 - 768u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done2;
    }
done9:;
    input = load<U32>(input, 16);
    input = U32(input == 229u) ? 225u : input;
    if (input > 511u) goto done2;
    value1 = input + 5774000u;
    if (load<U8>(value1, 0)) goto done2;
    store<U8>(value1, 0, 1u);
    store<U8>((input + 5774512u), 0u, 1u);
    store<U8>(5775538u, 0, 1u);
    goto done2;
done8:;
    input = load<U32>(input, 16);
    input = U32(input == 229u) ? 225u : input;
    if (input > 511u) goto done2;
    value1 = input + 5774000u;
    if (!load<U8>(value1, 0)) goto done2;
    store<U8>(value1, 0, 0u);
    store<U8>((input + 5775024u), 0u, 1u);
    goto done2;
done6:;
    value1 = load<U8>(input, 16);
    value1 = U32(value1 == 2u) ? 3u : U32(U32(value1 == 3u) ? 2u : U32(value1 == 1u));
    if (!value1) goto done2;
    if (load<U8>((value1 + 5774000u), 0u)) goto done2;
    value8 = load<U32>(input, 24);
    value9 = load<U32>(input, 20);
    value5 = load<U32>(6568176u, 0);
    if (!value5) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done10;
    }
    word0 = load<U32>(6245128u, 0);
    value2 = load<U32>(word0, 4);
    if (value2) {
        if (load<U32>(value2, 0) == (value5 + 388u)) goto done12;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done10;
done12:;
    value3 = load<U32>(value2, 28);
    word0 = load<U32>(value2, 24);
done10:;
    value2 = word0;
    value5 = 0u;
    value6 = load<U32>(6245128u, 0);
    value7 = load<U32>(value6, 8);
    if (!value7) {
        indirect1926(load<U32>(value6, 4), (frame + 16u), (frame + 28u));
        value5 = load<U32>(frame, 28);
        word0 = load<U32>(frame, 16);
        goto done14;
    }
    word0 = 0u;
    if (load<U32>(value7, 228) == 4294967295u) goto done14;
    value5 = load<U32>(value7, 224);
    word0 = load<U32>(value7, 220);
done14:;
    value6 = word0;
    store<U32>(5773980u, 0, (sdiv<S32>((value5 * value8), value3)));
    store<U32>(5773976u, 0, (sdiv<S32>((value6 * value9), value2)));
    store<U8>((value1 + 5774000u), 0u, 1u);
    store<U8>((value1 + 5774512u), 0u, 1u);
    store<U32>(((value1 << 2) + 5775540u), 0u, U32(load<U8>(input, 18)));
    goto done2;
done5:;
    value1 = load<U8>(input, 16);
    value1 = U32(value1 == 2u) ? 3u : U32(U32(value1 == 3u) ? 2u : U32(value1 == 1u));
    if (!value1) goto done2;
    if (!U32(load<U8>((value1 + 5774000u), 0u))) goto done2;
    value8 = load<U32>(input, 24);
    value9 = load<U32>(input, 20);
    value5 = load<U32>(6568176u, 0);
    if (!value5) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done16;
    }
    word0 = load<U32>(6245128u, 0);
    value2 = load<U32>(word0, 4);
    if (value2) {
        if (load<U32>(value2, 0) == (value5 + 388u)) goto done18;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done16;
done18:;
    value3 = load<U32>(value2, 28);
    word0 = load<U32>(value2, 24);
done16:;
    value2 = word0;
    value5 = 0u;
    value6 = load<U32>(6245128u, 0);
    value7 = load<U32>(value6, 8);
    if (!value7) {
        indirect1926(load<U32>(value6, 4), (frame + 16u), (frame + 28u));
        value5 = load<U32>(frame, 28);
        word0 = load<U32>(frame, 16);
        goto done20;
    }
    word0 = 0u;
    if (load<U32>(value7, 228) == 4294967295u) goto done20;
    value5 = load<U32>(value7, 224);
    word0 = load<U32>(value7, 220);
done20:;
    value6 = word0;
    store<U32>(5773980u, 0, (sdiv<S32>((value5 * value8), value3)));
    store<U32>(5773976u, 0, (sdiv<S32>((value6 * value9), value2)));
    store<U8>((value1 + 5774000u), 0u, 0u);
    store<U8>((value1 + 5775024u), 0u, 1u);
    store<U32>(((value1 << 2) + 5775540u), 0u, U32(load<U8>(input, 18)));
    goto done2;
done4:;
    if (load<U8>(5775561u, 0)) {
        value1 = U32(load<U8>(5775560u, 0));
        goto done22;
    }
    store<U32>(frame, 0, 0u);
    value1 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value1 = value1 != 0u;
    store<U8>(5775560u, 0, value1);
done22:;
    if (value1 & 255u) {
        if (!load<U8>(5774001u, 0)) goto done2;
    }
    value8 = load<U32>(input, 24);
    value9 = load<U32>(input, 20);
    value3 = load<U32>(6568176u, 0);
    if (!value3) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done25;
    }
    word0 = load<U32>(6245128u, 0);
    value1 = load<U32>(word0, 4);
    if (value1) {
        if (load<U32>(value1, 0) == (value3 + 388u)) goto done27;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done25;
done27:;
    value7 = load<U32>(value1, 24);
    word0 = load<U32>(value1, 28);
done25:;
    value6 = word0;
    value1 = 0u;
    value3 = load<U32>(6245128u, 0);
    value5 = load<U32>(value3, 8);
    if (!value5) {
        value1 = load<U32>(6568176u, 0);
        if (!value1) {
            sdlerror(399562u, 0u);
            goto done31;
        }
        value3 = load<U32>(value3, 4);
        if (value3) {
            if (load<U32>(value3, 0) == (value1 + 388u)) goto done33;
        }
        sdlerror(365336u, 0u);
        goto done31;
    done33:;
        value2 = load<U32>(value1, 212);
        if (value2) {
            word0 = value1;
            word1 = value3;
            word2 = frame + 16u;
            word3 = frame + 28u;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(value2)(word0, word1, word2, word3);
            value2 = load<U32>(frame, 16);
            value1 = load<U32>(frame, 28);
            goto done31;
        }
        value1 = load<U32>(value3, 28);
        value2 = load<U32>(value3, 24);
    done31:;
        value3 = load<U32>(6245128u, 0);
        goto done29;
    }
    if (load<U32>(value5, 228) == 4294967295u) {
        goto done29;
    }
    value1 = load<U32>(value5, 224);
    value2 = load<U32>(value5, 220);
done29:;
    value5 = 0u;
    store<U32>(5773980u, 0, (sdiv<S32>((value1 * value8), value6)));
    store<U32>(5773976u, 0, (sdiv<S32>((value2 * value9), value7)));
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done37;
    }
    value1 = load<U32>(value3, 4);
    if (value1) {
        if (load<U32>(value1, 0) == (value2 + 388u)) goto done39;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done37;
done39:;
    value5 = load<U32>(value1, 28);
    word0 = load<U32>(value1, 24);
done37:;
    value6 = word0;
    value1 = 0u;
    value2 = load<U32>(6245128u, 0);
    value3 = load<U32>(value2, 8);
    if (!value3) {
        value1 = load<U32>(6568176u, 0);
        if (!value1) {
            sdlerror(399562u, 0u);
            goto done41;
        }
        value3 = load<U32>(value2, 4);
        if (value3) {
            if (load<U32>(value3, 0) == (value1 + 388u)) goto done44;
        }
        sdlerror(365336u, 0u);
        goto done41;
    done44:;
        value2 = load<U32>(value1, 212);
        if (value2) {
            word0 = value1;
            word1 = value3;
            word2 = frame + 16u;
            word3 = frame + 28u;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(value2)(word0, word1, word2, word3);
            value2 = load<U32>(frame, 16);
            value1 = load<U32>(frame, 28);
            goto done41;
        }
        value1 = load<U32>(value3, 28);
        value2 = load<U32>(value3, 24);
        goto done41;
    }
    value2 = 0u;
    if (load<U32>(value3, 228) == 4294967295u) goto done41;
    value1 = load<U32>(value3, 224);
    value2 = load<U32>(value3, 220);
done41:;
    word1 = value2 * load<U32>(input, 28);
    decimal1 = F64(S32(sdiv<S32>(word1, value6)));
    store<F32>(5773984u, 0, (F32((decimal1 + F64(load<F32>(5773984u, 0))))));
    word1 = value1 * load<U32>(input, 32);
    decimal1 = F64(S32(sdiv<S32>(word1, value5)));
    store<F32>(5773988u, 0, (F32((decimal1 + F64(load<F32>(5773988u, 0))))));
    goto done2;
done3:;
    store<U8>(5775536u, 0, 1u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1932
void browserhooks1932(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0;
    U32 copydest;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(input, 0);
    if ((value1 - 1792u) >= 3u) {
        if (value1 != 768u) goto done2;
        if (!load<U32>(5438100u, 0)) goto done2;
        if (load<U8>(5775565u, 0)) goto done2;
        store<U32>(frame, 0, 0u);
        input = browserint(4626467u, 303300u, frame);
        store<U8>(5775565u, 0, 1u);
        store<U8>(5775564u, 0, U32(input != 0u));
        goto done2;
    }
    value1 = load<U32>(5438152u, 0);
    word0 = value1;
    value4 = load<U32>(5438148u, 0);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        value1 = load<U32>(5438156u, 0);
        goto done4;
    }
    value1 = value1 ? (value1 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(5438156u, 0);
    value1 = allocblock((value3 * 56u));
    copydest = copymemory(value1, value6, (value4 * 56u));
    freeblock(value6);
    store<U32>(5438156u, 0, copydest);
    store<U32>(5438152u, 0, value3);
done4:;
    value1 = value1 + (value4 * 56u);
    store<U64>(value1, 0, load<U64>(input, 0));
    store<U64>(value1, 48, load<U64>(input, 48));
    store<U64>(value1, 40, load<U64>(input, 40));
    store<U64>(value1, 32, load<U64>(input, 32));
    store<U64>(value1, 24, load<U64>(input, 24));
    store<U64>(value1, 16, load<U64>(input, 16));
    store<U64>(value1, 8, load<U64>(input, 8));
    store<U32>(5438148u, 0, value5);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1934
void browserhooks1934(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, real0;
    F32 real1;
    frame = clientmem::pushframe(3440);
    value5 = arg2 + 37412u;
    if (load<U8>(arg2, 40836)) goto done2;
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    value6 = load<U8>(arg2, 0);
    word0 = value6;
    if (!word0) {
        store<U64>(value5, 0, 0ull);
        store<U64>(value5, 16, 0ull);
        store<U64>(value5, 8, 0ull);
        goto done3;
    }
    value3 = arg2 + 8u;
    value9 = value3 + (value6 * 440u);
    value18 = load<F32>(arg3, 8);
    value19 = load<F32>(arg3, 0);
    value16 = load<F32>(arg3, 4);
    value17 = load<F32>(arg3, 12);
    value6 = 4294967295u;
    do {
        ++value6;
        arg3 = (frame + 16u) + (value6 * 40u);
        store<F32>(arg3, 36, value17);
        store<F32>(arg3, 32, value18);
        store<F32>(arg3, 28, value16);
        store<F32>(arg3, 24, value19);
        value10 = 0.0f;
        value11 = 0.0f;
        value12 = 0.0f;
        value20 = 0.0f;
        value13 = 0.0f;
        value14 = 0.0f;
        value15 = load<F32>(value3, 420);
        real0 = value15;
        if (F64(real0) < 0.0001) goto done6;
        real0 = value15;
        if (load<U8>(value3, 408)) {
            value14 = load<F32>(value3, 324);
            value13 = load<F32>(value3, 320);
            value12 = load<F32>(value3, 312);
            value11 = load<F32>(value3, 308);
            value10 = load<F32>(value3, 304);
            real1 = load<F32>(value3, 316);
            goto done7;
        }
        store<U8>(value3, 408, 1u);
        store<U64>(value3, 304, 4812096202982555648ull);
        store<U64>(value3, 400, 4776067404826411008ull);
        store<U64>(value3, 392, 4776067404826411008ull);
        store<U64>(value3, 384, 4776067404826411008ull);
        store<F32>(value3, 376, value18);
        store<F32>(value3, 368, value19);
        store<U64>(value3, 360, 4776067405963591680ull);
        store<U64>(value3, 352, 4776067405963591680ull);
        store<U64>(value3, 344, 4776067405963591680ull);
        store<F32>(value3, 340, value17);
        store<F32>(value3, 336, value18);
        store<F32>(value3, 332, value16);
        store<F32>(value3, 328, value19);
        store<U64>(value3, 320, 4812096202982555648ull);
        store<U64>(value3, 312, 4812096202982555648ull);
        store<F32>(value3, 380, (__builtin_wasm_max_f32((value17 + -50.0f), 0.0f)));
        store<F32>(value3, 372, (__builtin_wasm_max_f32((value16 + -50.0f), 0.0f)));
        value13 = 400.0f;
        value14 = 100.0f;
        value12 = 400.0f;
        value11 = 100.0f;
        value10 = 400.0f;
        real1 = 1e+02f;
    done7:;
        value20 = real0 * real1;
        value11 = value15 * value11;
        value12 = value15 * value12;
        value10 = value15 * value10;
        value8 = load<U8>(value3, 416);
        if (load<U8>(((value8 * 100u) + 6476368u), 0u)) {
            if (load<U8>(5775561u, 0)) {
                value7 = U32(load<U8>(5775560u, 0));
                goto done10;
            }
            store<U32>(frame, 0, 0u);
            value7 = browserint(4626125u, 303300u, frame);
            store<U8>(5775561u, 0, 1u);
            value7 = value7 != 0u;
            store<U8>(5775560u, 0, value7);
        done10:;
            if (!value7) goto done6;
            if (!load<U8>(6484773u, 0)) {
                store<U16>(6484772u, 0, (value8 | 256u));
                goto done6;
            }
            if (U32(load<U8>(6484772u, 0)) == value8) goto done6;
        }
        value13 = 0.0f;
        value14 = 0.0f;
    done6:;
        store<F32>(arg3, 60, value14);
        store<F32>(arg3, 56, value13);
        store<F32>(arg3, 52, value20);
        store<F32>(arg3, 48, value12);
        store<F32>(arg3, 44, value11);
        store<F32>(arg3, 40, value10);
        store<F32>(frame, 20, (value11 + load<F32>(frame, 20)));
        store<F32>(frame, 36, (value14 + load<F32>(frame, 36)));
        store<F32>(frame, 28, (value20 + load<F32>(frame, 28)));
        value15 = load<F32>(frame, 16);
        store<F32>(frame, 16, (U32(value10 > value15) ? value10 : value15));
        value10 = load<F32>(frame, 32);
        store<F32>(frame, 32, (U32(value10 < value13) ? value13 : value10));
        value10 = load<F32>(frame, 24);
        store<F32>(frame, 24, (U32(value10 < value12) ? value12 : value10));
        value17 = __builtin_wasm_max_f32((value17 - value14), 0.0f);
        value16 = __builtin_wasm_max_f32((value16 - value11), 0.0f);
        value3 = value3 + 440u;
        word0 = value3;
    } while (word0 != value9);
    arg3 = U32(load<U8>(arg2, 40836));
    word0 = copymemory(value5, (frame + 16u), 3424u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 40836, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value5, 0));
    store<U64>(arg1, 16, load<U64>(value5, 16));
    store<U64>(arg1, 8, load<U64>(value5, 8));
    clientmem::popframe(frame, 3440);
}

// 原函式 1936
void browserhooks1936(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U64 value8 = 0;
    frame = clientmem::pushframe(1984);
    store<U32>(frame, 696, 443412u);
    value4 = frame + 696u;
    owners424((value4 | 4u));
    store<U32>((frame + 1135u), 0u, 0u);
    store<U32>((frame + 1272u), 0u, 0u);
    store<U32>((frame + 1216u), 0u, 0u);
    store<U32>((frame + 1160u), 0u, 0u);
    store<U32>(frame, 1132, 0u);
    store<U32>(frame, 1320, 0u);
    store<U64>(frame, 1264, 0ull);
    store<U64>(frame, 1208, 0ull);
    store<U64>(frame, 1152, 0ull);
    store<U32>(frame, 1144, 4294967295u);
    store<U8>(frame, 1141, 0u);
    store<U16>(frame, 1139, 257u);
    store<U32>(frame, 1328, 1116471296u);
    store<U16>(frame, 1324, 256u);
    store<U32>(frame, 696, 4428252u);
    value3 = recordwriters367((frame + 1336u), value4);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 1324)));
    store<U32>(value3, 632, load<U32>(frame, 1328));
    store<U32>(value3, 635, (load<U32>((frame + 1331u), 0u)));
    store<U32>(frame, 48, 1116471296u);
    value6 = recordwriters367((frame + 56u), value3);
    store<U32>(value6, 0, 4428252u);
    store<U16>(frame, 684, U32(load<U16>(value3, 628)));
    store<U32>(frame, 691, load<U32>(value3, 635));
    store<U32>(frame, 688, load<U32>(value3, 632));
    word0 = owners370(value3);
    word0 = owners370(value4);
    store<U8>(frame, 16, 0u);
    store<U8>(frame, 8, 0u);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 0, 0u);
    value8 = arg2 >> (32ull & 63);
    value3 = U32(value8);
    if (value3 < 4294967280u) {
        if (value3 >= 11u) {
            value5 = (value3 + 16u) & 4294967280u;
            value4 = newblock(value5);
            store<U32>(frame, 28, (value5 | 2147483648u));
            store<U32>(frame, 24, value3);
            store<U32>(frame, 20, value4);
            goto done4;
        }
        value4 = frame + 20u;
        store<U8>(frame, 31, value8);
        if (value3) {
        done4:;
            word0 = copymemory(value4, U32(arg2), value3);
        }
        store<U8>((value3 + value4), 0u, 0u);
        store<U64>(frame, 40, 4710765211269055119ull);
        store<U16>(frame, 36, 0u);
        store<U32>(frame, 32, 16777215u);
        value4 = U32(load<U8>(frame, 31));
        value5 = load<U32>(frame, 20);
        store<U32>(frame, 1336, load<U32>(frame, 48));
        value3 = recordwriters367((frame + 1344u), value6);
        store<U32>(value3, 0, 4428252u);
        store<U16>(frame, 1972, U32(load<U16>(frame, 684)));
        value7 = frame + 1979u;
        store<U32>(value7, 0, load<U32>(frame, 691));
        store<U32>(frame, 1976, load<U32>(frame, 688));
        store<U32>(arg1, 8, load<U32>(frame, 1336));
        store<U32>((recordwriters367((arg1 + 16u), value3)), 0u, 4428252u);
        store<U16>(arg1, 644, U32(load<U16>(frame, 1972)));
        store<U32>(arg1, 648, load<U32>(frame, 1976));
        store<U32>(arg1, 651, load<U32>(value7, 0));
        store<U64>(arg1, 660, load<U64>(frame, 0));
        store<U64>(arg1, 668, load<U64>(frame, 8));
        store<U8>(arg1, 676, U32(load<U8>(frame, 16)));
        store<U32>(arg1, 680, value5);
        store<U32>(arg1, 684, load<U32>(frame, 24));
        store<U32>(arg1, 687, load<U32>(frame, 27));
        store<U8>(arg1, 691, value4);
        store<U64>(arg1, 692, load<U64>(frame, 32));
        store<U64>(arg1, 700, load<U64>(frame, 40));
        word0 = owners370(value3);
        word0 = owners370(value6);
        clientmem::popframe(frame, 1984);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1955
void browserhooks1955(U32 arg1, U64 arg2, F32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word3;
    U64 value7 = 0;
    frame = clientmem::pushframe(864);
    value7 = arg2 >> (32ull & 63);
    value5 = U32(value7);
    if (value5 < 4294967280u) {
        if (value5 >= 11u) {
            value6 = (value5 + 16u) & 4294967280u;
            value4 = newblock(value6);
            store<U32>(frame, 8, (value6 | 2147483648u));
            store<U32>(frame, 0, value4);
            store<U32>(frame, 4, value5);
            goto done4;
        }
        store<U8>(frame, 11, value7);
        value4 = frame;
        if (value5) {
        done4:;
            word0 = copymemory(value4, U32(arg2), value5);
        }
        store<U8>((value4 + value5), 0u, 0u);
        word1 = load<U32>(frame, 0);
        word3 = S32(load<S8>(frame, 11)) < 0;
        indirect410((frame + 432u), (word3 ? word1 : frame));
        textview{frame}.release();
        store<U8>(frame, 406, 0u);
        store<U32>(frame, 376, (frame + 312u));
        store<U32>(frame, 300, (frame + 268u));
        store<U64>(frame, 380, 137438953472ull);
        store<U64>(frame, 304, 274877906944ull);
        store<U8>(frame, 424, 0u);
        store<U8>(frame, 416, 0u);
        store<U16>(frame, 404, 0u);
        store<U32>(frame, 400, 4294967295u);
        store<U16>(frame, 388, 0u);
        store<U64>(frame, 260, 274877906944ull);
        store<U8>(frame, 420, 0u);
        store<U8>(frame, 408, 0u);
        store<U64>(frame, 392, 4ull);
        store<U32>(frame, 256, frame);
        owners677(frame, 256.0, 256.0, (F64((F32((212.11428571428573 / F64(arg3)))))), 0.0, 6.283185307179586);
        owners585(arg1, (frame + 432u), frame);
        store<U64>(arg1, 432, 0ull);
        store<F32>(arg1, 428, arg3);
        store<U64>(arg1, 440, 0ull);
        store<U64>(arg1, 448, 0ull);
        store<U64>(arg1, 456, 0ull);
        if (!load<U8>(frame, 424)) goto done7;
        arg1 = load<U32>(frame, 420);
        if (arg1 == 4294967295u) goto done7;
        releasepathid(arg1);
        store<U32>(frame, 420, 4294967295u);
    done7:;
        if (!load<U8>(frame, 416)) goto done8;
        value4 = load<U32>(frame, 408);
        if (!value4) goto done8;
        arg1 = load<U32>(value4, 0);
        store<U32>(value4, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done8;
        indirect371((value4 + 4u));
        freeblock(value4);
    done8:;
        if (!(U32(load<U8>(frame, 384)) & 1u)) goto done9;
        arg1 = load<U32>(frame, 376);
        if (!arg1) goto done9;
        freeblock(arg1);
    done9:;
        if (!(U32(load<U8>(frame, 308)) & 1u)) goto done10;
        arg1 = load<U32>(frame, 300);
        if (!arg1) goto done10;
        freeblock(arg1);
    done10:;
        if (!(U32(load<U8>(frame, 264)) & 1u)) goto done11;
        arg1 = load<U32>(frame, 256);
        if (!arg1) goto done11;
        freeblock(arg1);
    done11:;
        if (!load<U8>(frame, 856)) goto done12;
        arg1 = load<U32>(frame, 852);
        if (arg1 == 4294967295u) goto done12;
        releasepathid(arg1);
        store<U32>(frame, 852, 4294967295u);
    done12:;
        if (!load<U8>(frame, 848)) goto done13;
        value4 = load<U32>(frame, 840);
        if (!value4) goto done13;
        arg1 = load<U32>(value4, 0);
        store<U32>(value4, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done13;
        indirect371((value4 + 4u));
        freeblock(value4);
    done13:;
        if (!(U32(load<U8>(frame, 816)) & 1u)) goto done14;
        arg1 = load<U32>(frame, 808);
        if (!arg1) goto done14;
        freeblock(arg1);
    done14:;
        if (!(U32(load<U8>(frame, 740)) & 1u)) goto done15;
        arg1 = load<U32>(frame, 732);
        if (!arg1) goto done15;
        freeblock(arg1);
    done15:;
        if (!(U32(load<U8>(frame, 696)) & 1u)) goto done16;
        arg1 = load<U32>(frame, 688);
        if (!arg1) goto done16;
        freeblock(arg1);
    done16:;
        clientmem::popframe(frame, 864);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1959
void browserhooks1959(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, word0, word1, word2, word3;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, real0;
    F32 real1, real2;
    F32 minimum;
    F64 value21 = 0, value22 = 0;
    F64 time_ms;
    F64 minimum2;
    F64 minimum3;
    U64 value23 = 0, value24 = 0, wide0;
    frame = clientmem::pushframe(560);
    value11 = U32(load<U8>(5818032u, 0));
    word0 = load<U32>((arg1 - 25376u), 0u);
    word0 = load<U32>(word0, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    value7 = load<U32>(word0, 0);
    word0 = value7;
    if (load<U8>(word0, 3)) {
        word0 = load<U32>(value7, 1388);
        value13 = U32(load<U8>(word0, 492)) & 1u;
    }
    if (!value11) goto branch4;
    value6 = 5818040u;
    value14 = (value11 * 1632u) + 5818040u;
    value15 = arg1 + 832u;
    value24 = load<U64>(4432016u, 0);
repeat5:;
    --value11;
    if (load<U8>(value6, 17)) goto done7;
    if (load<U8>(value6, 700)) {
        word0 = load<U32>(value6, 684);
        value7 = load<U8>(value6, 691);
        word1 = value7;
        value7 = S32(S8(value7)) < 0;
        wide0 = (U64((value7 ? word0 : word1))) << (32ull & 63);
        word1 = load<U32>(value6, 680);
        if (((owners1085((wide0 | (U64((value7 ? word1 : (value6 + 680u))))))) | value13)) goto done6;
    }
    switch (load<U32>(value6, 44)) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done10;
        case 3: goto done9;
        default: goto done7;
    }
done12:;
    if (!load<U8>(6245084u, 0)) goto done7;
    if (load<U8>(6245058u, 0)) goto done7;
    goto done6;
done11:;
    if (!load<U8>(6245084u, 0)) goto done7;
    if (load<U8>(6245078u, 0)) goto done7;
    goto done6;
done10:;
    if (!load<U8>(6245084u, 0)) goto done7;
    if (load<U8>(6245080u, 0)) goto done7;
    goto done6;
done9:;
    if (!load<U8>(6245084u, 0)) goto done7;
    if (!load<U8>(6245060u, 0)) goto done6;
done7:;
    time_ms = clockms();
    value16 = F32((((time_ms - load<F64>(value6, 24)) / -15000.0) + 1.0));
    real2 = __builtin_wasm_min_f32(value16, 1.0f) * 10.0f;
    value16 = U32(value16 < 0.0f) ? 0.0f : real2;
    minimum = __builtin_wasm_min_f32(value16, 1.0f);
    value16 = U32(value16 < 0.0f) ? 0.0f : minimum;
    value9 = 1u;
    value7 = load<U32>(5438096u, 0);
    word0 = value7;
    if (word0 == 5981240u) goto done13;
    if (arg1 == value7) goto done13;
    if (value7 == value15) goto done13;
    value9 = U32(U32(load<U8>(5984005u, 0)) | U32(U32(value7 == 5982024u) | U32(value7 == 5982680u)));
done13:;
    value20 = (value9 & 1u) ? (U32(value11 < 100u) ? 1.0f : value16) : value16;
    value21 = F64(value20);
    if (value21 < 0.001) goto done6;
    value12 = load<U32>(value6, 4);
    word0 = value12;
    if (!word0) {
        value18 = 0.0f;
        value17 = 0.0f;
        goto done14;
    }
    value17 = 0.0f;
    value10 = 0u;
    value18 = 0.0f;
    do {
        word0 = load<U8>(value6, 0);
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done18;
        store<U32>(frame, 64, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 64u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done18;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done18:;
        value7 = word1;
        if (word0 == (word1 & 1u)) {
            value5 = load<U32>(value6, 12);
            goto done17;
        }
        word0 = value6;
        word1 = 1u;
        if ((value7 & 1u)) goto done21;
        store<U32>(frame, 48, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 48u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done21;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done21:;
        store<U8>(word0, 0, (word1 & 1u));
        value5 = load<U32>(value6, 12);
        value8 = load<U32>(value6, 4);
        word0 = value8;
        if (!word0) goto done17;
        value9 = 0u;
        value3 = value5;
        value7 = value8 & 3u;
        if (value7) {
            do {
                if (load<U8>(value3, 20)) {
                    store<U8>(value3, 20, 0u);
                }
                value3 = value3 + 32u;
                ++value9;
                word0 = value9;
            } while (word0 != value7);
        }
        if (((value8 - 1u) & 134217727u) < 3u) goto done17;
        value7 = value5 + (value8 << 5);
        do {
            if (load<U8>(value3, 20)) {
                store<U8>(value3, 20, 0u);
            }
            if (load<U8>(value3, 52)) {
                store<U8>(value3, 52, 0u);
            }
            if (load<U8>(value3, 84)) {
                store<U8>(value3, 84, 0u);
            }
            if (load<U8>(value3, 116)) {
                store<U8>(value3, 116, 0u);
            }
            value3 = value3 + 128u;
            word0 = value3;
        } while (word0 != value7);
    done17:;
        value5 = value5 + (value10 << 5);
        value9 = value5;
        word0 = value9;
        if (!load<U8>(value5, 20)) {
            store<U32>(frame, 532, 0u);
            store<F32>(frame, 528, load<F32>(value5, 24));
            word0 = value9;
            value7 = load<U32>(value5, 0);
            if (value7) {
                value3 = load<U32>(value5, 8);
                value8 = value3 + (value7 * 56u);
                do {
                    value5 = frame + 528u;
                    store<U32>(frame, 108, value5);
                    value7 = frame + 532u;
                    store<U32>(frame, 104, value7);
                    store<U32>(frame, 100, value5);
                    store<U32>(frame, 96, value7);
                    value7 = load<U8>(value3, 52);
                    word1 = value7;
                    if (word1 == 255u) goto done34;
                    store<U32>(frame, 72, (frame + 96u));
                    store<U64>(frame, 536, value24);
                    word1 = frame + 72u;
                    word2 = value3 + 4u;
                    word3 = load<U32>(((frame + 536u) + (value7 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
                    value3 = value3 + 56u;
                    word1 = value3;
                } while (word1 != value8);
                real1 = load<F32>(frame, 532);
                goto done32;
            done34:;
                browserhooks413();
                __builtin_trap();
            }
            real1 = 0.0f;
        done32:;
            store<F32>(word0, 12, real1);
            value16 = load<F32>(frame, 528);
            store<U8>(value9, 20, 1u);
            store<F32>(value9, 16, value16);
        }
        value16 = load<F32>(value9, 12);
        value18 = U32(value16 > value18) ? value16 : value18;
        value17 = value17 + load<F32>(value9, 16);
        ++value10;
        word0 = value10;
    } while (word0 != value12);
done14:;
    if (load<U8>(arg3, 16)) {
        value16 = load<F32>(arg3, 0);
        real0 = value16;
        if (real0 > (value18 + 0.0f)) goto done36;
        if ((value16 + load<F32>(arg3, 8)) < 0.0f) goto done36;
        value16 = load<F32>(arg3, 4);
        real0 = value16;
        if (real0 > (value19 + value17)) goto done36;
        if ((value16 + load<F32>(arg3, 12)) < value19) goto done36;
    }
    value7 = load<U32>(arg2, 0);
    value22 = load<F64>(value7, 168);
    word0 = value6;
    if (value20 != 1.0f) {
        value21 = value22 * value21;
        minimum2 = __builtin_wasm_min_f64(value21, 1.0);
        value21 = U32(value21 < 0.0) ? 0.0 : minimum2;
        store<F64>(value7, 168, value21);
        setopacity(load<U32>(value7, 228), F32(value21));
        word1 = load<U32>(arg2, 0);
        goto done38;
    }
    word1 = value7;
done38:;
    indirect612(word0, word1, 0.0f, value19);
    word0 = !textview{value6, 32}.size();
    if (word0) goto done39;
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done40;
    }
    store<U32>(frame, 32, 0u);
    value5 = browserint(4626125u, 303300u, (frame + 32u));
    store<U8>(5775561u, 0, 1u);
    value3 = value5 != 0u;
    store<U8>(5775560u, 0, value3);
done40:;
    if ((value3 & 255u)) goto done39;
    if (S32(load<U32>(6568132u, 0)) > 0) goto done39;
    if (load<U8>(5775536u, 0)) goto done39;
    if (!load<U8>(value6, 700)) goto done39;
    if (load<U8>(value6, 16)) goto done39;
    word1 = load<U32>(arg2, 0);
    real2 = load<F32>(value6, 692) + 0.0f;
    owners418((frame + 96u), word1, real2, value19, load<F32>(value6, 696), value17);
    store<U32>(frame, 76, value6);
    store<U32>(frame, 72, 4552816u);
    store<U32>(frame, 88, (frame + 72u));
    if (load<U8>(5775561u, 0)) {
        value5 = U32(load<U8>(5775560u, 0));
        goto done42;
    }
    store<U32>(frame, 16, 0u);
    value5 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5775560u, 0, value5);
done42:;
    value8 = value6 + 48u;
    value3 = 1u;
    if ((value5 & 255u)) goto done44;
    if (S32(load<U32>(6568132u, 0)) > 0) goto done44;
    value3 = U32(U32(load<U8>(5775536u, 0)) != 0u);
done44:;
    store<U8>(value6, 676, value3);
    owners426(value8, (frame + 96u));
    value5 = load<U32>(frame, 88);
    word0 = value5;
    if (!word0) {
        store<U32>(frame, 552, 0u);
        goto done45;
    }
    if ((frame + 72u) == value5) {
        value5 = frame + 536u;
        store<U32>(frame, 552, value5);
        word0 = frame + 72u;
        word1 = value5;
        word2 = load<U32>(frame, 72);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done45;
    }
    store<U32>(frame, 88, 0u);
    store<U32>(frame, 552, value5);
done45:;
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done48;
    }
    store<U32>(frame, 0, 0u);
    value5 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value3 = value5 != 0u;
    store<U8>(5775560u, 0, value3);
done48:;
    if ((value3 & 255u)) goto done51;
    if (S32(load<U32>(6568132u, 0)) > 0) goto done51;
    if (load<U8>(5775536u, 0)) goto done51;
    word0 = load<U32>(value6, 496);
    if (word0 != load<U32>(5438104u, 0)) goto done50;
    if (!load<U8>(value6, 489)) goto done50;
    value5 = load<U32>(frame, 552);
    word0 = value5;
    if (!word0) goto done3;
    word1 = load<U32>(value5, 0);
    word1 = load<U32>(word1, 24);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    if (load<U8>(5402696u, 0)) {
        if (!load<U8>(5402688u, 0)) goto done53;
        value5 = load<U32>(5402680u, 0);
        store<U32>(5402680u, 0, 0u);
        if (!value5) goto done53;
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done53:;
        store<U8>(5402688u, 0, 1u);
        store<U32>(5402680u, 0, 0u);
        store<U8>(5402672u, 0, 0u);
        if (!value3) goto done50;
        word0 = value3;
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done50;
    }
    value5 = load<U32>(5402660u, 0);
    store<U32>(5402660u, 0, value3);
    if (value5) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<F32>(5402704u, 0, F32(S32(load<U32>(5773976u, 0))));
    store<F32>(5402712u, 0, F32(S32(load<U32>(5773980u, 0))));
    goto done50;
done51:;
    value3 = load<U32>(value6, 504);
    word0 = value3;
    if (!word0) goto done50;
    if (load<U32>(5402660u, 0)) goto done50;
    value5 = load<U32>(value6, 512);
    value5 = value5 ? value5 : (value6 + 520u);
    value12 = value5 + (value3 << 3);
    do {
        value23 = load<U64>(value5, 0);
        if (value23 == 18446744073709551615ull) {
            word0 = 5440160u;
            if (load<U8>(5774001u, 0)) goto done57;
            goto done56;
        }
        value8 = load<U32>(5438160u, 0);
        word0 = value8;
        if (!word0) goto done56;
        value3 = load<U32>(5438168u, 0);
        value3 = value3 ? value3 : 5438176u;
        value8 = value3 + (value8 * 48u);
        do {
            if (!(value23 != load<U64>(value3, 0))) goto branch60;
            value3 = value3 + 48u;
            word0 = value3;
        } while (word0 != value8);
        goto done56;
    branch60:;
        word0 = value3 + 40u;
    done57:;
        value21 = load<F64>(word0, 0);
        if ((clockms() - value21) < 1000.0) goto done56;
        value3 = load<U32>(frame, 552);
        word0 = value3;
        if (!word0) goto done3;
        value23 = load<U64>(value5, 0);
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 24);
        value10 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
        if (value23 == 18446744073709551615ull) {
            if (!load<U8>(5774001u, 0)) goto done63;
            value20 = F32(S32(load<U32>(5773976u, 0)));
            real0 = F32(S32(load<U32>(5773980u, 0)));
            goto done61;
        }
        value8 = load<U32>(5438160u, 0);
        word0 = value8;
        if (!word0) goto done63;
        value3 = load<U32>(5438168u, 0);
        value3 = value3 ? value3 : 5438176u;
        value8 = value3 + (value8 * 48u);
        do {
            if (load<U64>(value3, 0) == value23) goto done62;
            value3 = value3 + 48u;
            word0 = value3;
        } while (word0 != value8);
    done63:;
        if (!value10) goto done56;
        word0 = value10;
        word1 = load<U32>(value10, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done56;
    done62:;
        value20 = load<F32>(value3, 8);
        real0 = load<F32>(value3, 12);
    done61:;
        value16 = real0;
        if (load<U8>(5402696u, 0)) {
            if (!load<U8>(5402688u, 0)) goto done67;
            value3 = load<U32>(5402680u, 0);
            store<U32>(5402680u, 0, 0u);
            if (!value3) goto done67;
            word0 = value3;
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        done67:;
            store<U8>(5402688u, 0, 1u);
            store<U32>(5402680u, 0, value10);
            store<U8>(5402672u, 0, 1u);
            store<U64>(5402664u, 0, value23);
            goto done56;
        }
        value3 = load<U32>(5402660u, 0);
        store<U32>(5402660u, 0, value10);
        if (value3) {
            word0 = value3;
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<F32>(5402712u, 0, value16);
        store<F32>(5402704u, 0, value20);
    done56:;
        value5 = value5 + 8u;
        word0 = value5;
        if (word0 == value12) goto done50;
    } while (!load<U32>(5402660u, 0));
done50:;
    value3 = load<U32>(frame, 552);
    word0 = value3;
    if (word0 == (frame + 536u)) {
        value3 = frame + 536u;
        word0 = load<U32>(frame, 536) + 16u;
        goto done70;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done70:;
        value5 = word0;
        word0 = value3;
        word1 = load<U32>(value5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value3 = load<U32>(frame, 88);
    word0 = value3;
    if (word0 == (frame + 72u)) {
        value3 = frame + 72u;
        word0 = load<U32>(frame, 72) + 16u;
        goto done73;
    }
    if (value3) {
        word0 = load<U32>(value3, 0) + 20u;
    done73:;
        value5 = word0;
        word0 = value3;
        word1 = load<U32>(value5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (!load<U8>(frame, 524)) goto done75;
    value5 = load<U32>(frame, 520);
    word0 = value5;
    if (word0 == 4294967295u) goto done75;
    releasepathid(value5);
    store<U32>(frame, 520, 4294967295u);
done75:;
    if (!load<U8>(frame, 516)) goto done76;
    value3 = load<U32>(frame, 508);
    word0 = value3;
    if (!word0) goto done76;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done76;
    indirect371((value3 + 4u));
    freeblock(value3);
done76:;
    if (!(U32(load<U8>(frame, 484)) & 1u)) goto done77;
    value5 = load<U32>(frame, 476);
    word0 = value5;
    if (!word0) goto done77;
    freeblock(value5);
done77:;
    if (!(U32(load<U8>(frame, 408)) & 1u)) goto done78;
    value5 = load<U32>(frame, 400);
    word0 = value5;
    if (!word0) goto done78;
    freeblock(value5);
done78:;
    if (!(U32(load<U8>(frame, 364)) & 1u)) goto done39;
    value5 = load<U32>(frame, 356);
    word0 = value5;
    if (!word0) goto done39;
    freeblock(value5);
done39:;
    minimum3 = __builtin_wasm_min_f64(value22, 1.0);
    value21 = U32(value22 < 0.0) ? 0.0 : minimum3;
    store<F64>(value7, 168, value21);
    setopacity(load<U32>(value7, 228), F32(value21));
done36:;
    value19 = value19 + value17;
done6:;
    value6 = value6 + 1632u;
    word0 = value6;
    if (word0 != value14) goto repeat5;
branch4:;
    clientmem::popframe(frame, 560);
    return;
done3:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1960
void browserhooks1960(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    value3 = input + 656u;
    word0 = load<U32>(input, 660);
    value1 = load<U8>(input, 667);
    word1 = value1;
    value1 = S32((value1 << 24)) >> (24 & 31);
    if (U32(S32(value1) < 0) ? word0 : word1) {
        if (S32(value1) < 0) {
            value1 = load<U32>(input, 656);
            store<U32>(input, 660, 0u);
            goto done3;
        }
        store<U8>(input, 667, 0u);
        value1 = value3;
    done3:;
        store<U8>(value1, 0, 0u);
    }
    value1 = load<U32>(input, 628);
    word0 = value1;
    if (word0 != 4294967295u) {
        value4 = load<U32>(input, 656);
        value5 = U32(load<S8>(input, 667));
        store<U32>(frame, 0, value1);
        store<U32>(frame, 4, U32(U32(S32(value5) < 0) ? value4 : value3));
        word0 = browserint(4622025u, 443153u, frame);
    }
    if (input == load<U32>(5438096u, 0)) {
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(input))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        store<U32>(5438096u, 0, 0u);
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(5984005u, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 1972
void browserhooks1972(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    F32 value9 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(input, 40836)) {
        store<U8>(input, 40836, 0u);
    }
    value4 = load<U8>(input, 0);
    if (value4) {
        input = input + 8u;
        value8 = input + (value4 * 440u);
        do {
            if (load<U8>(input, 408)) {
                store<U8>(input, 408, 0u);
            }
            value6 = load<U8>(input, 416);
            if (!U32(load<U8>(((value6 * 100u) + 6476368u), 0u))) {
                value4 = 0u;
                goto done6;
            }
            if (load<U8>(5775561u, 0)) {
                value7 = U32(load<U8>(5775560u, 0));
                goto done8;
            }
            store<U32>(frame, 0, 0u);
            value4 = browserint(4626125u, 303300u, frame);
            store<U8>(5775561u, 0, 1u);
            value7 = value4 != 0u;
            store<U8>(5775560u, 0, value7);
        done8:;
            value4 = 1u;
            if (!value7) goto done6;
            if (load<U8>(6484773u, 0)) {
                value4 = U32(U32(load<U8>(6484772u, 0)) == value6);
                goto done6;
            }
            store<U16>(6484772u, 0, (value6 | 256u));
        done6:;
            value1 = clockms();
            value2 = load<F64>(input, 432);
            store<F64>(input, 432, value1);
            if (load<U8>(input, 417)) {
                store<U8>(input, 417, 0u);
                value9 = F32(value4);
                store<F32>(input, 424, value9);
                store<F32>(input, 420, value9);
                goto done11;
            }
            value9 = F32((value1 - value2));
            if (value4) {
                value2 = F64(load<F32>(input, 420));
                if (value2 > 0.9999) {
                    store<U32>(input, 420, 1065353216u);
                    value2 = F64(load<F32>(input, 424));
                    value1 = expmone((F64(value9) * -0.013388613302370003));
                    minimum = __builtin_wasm_min_f64((-value1), 1.0);
                    value3 = U32(value1 > 0.0) ? 0.0 : minimum;
                    value1 = ((1.0 - value2) * value3) + value2;
                    if (!U32(value3 > 0.0)) goto done15;
                    if (value1 != value2) goto done15;
                    value1 = nextfloat(value2, 1.0);
                done15:;
                    store<F32>(input, 424, F32(value1));
                    goto done11;
                }
                value1 = expmone((F64(value9) * -0.03556701546178197));
                minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
                value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
                value1 = ((1.0 - value2) * value3) + value2;
                if (!U32(value3 > 0.0)) goto done16;
                if (value1 != value2) goto done16;
                value1 = nextfloat(value2, 1.0);
            done16:;
                store<F32>(input, 420, F32(value1));
                goto done11;
            }
            value2 = F64(load<F32>(input, 424));
            if (value2 > 0.0001) {
                value1 = expmone((F64(value9) * -0.013388613302370003));
                minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
                value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
                value1 = ((0.0 - value2) * value3) + value2;
                if (!U32(value3 > 0.0)) goto done18;
                if (value1 != value2) goto done18;
                value1 = nextfloat(value2, 0.0);
            done18:;
                store<F32>(input, 424, F32(value1));
                goto done11;
            }
            store<U32>(input, 424, 0u);
            value2 = F64(load<F32>(input, 420));
            value1 = expmone((F64(value9) * -0.03556701546178197));
            minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
            value1 = ((0.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done19;
            if (value1 != value2) goto done19;
            value1 = nextfloat(value2, 0.0);
        done19:;
            store<F32>(input, 420, F32(value1));
        done11:;
            input = input + 440u;
            word0 = input;
        } while (word0 != value8);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1975
void browserhooks1975(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum7;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 maximum5;
    F32 maximum6;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, real0;
    U32 frame = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    frame = clientmem::pushframe(16);
    value21 = arg2 + 2944u;
    if (load<U8>(arg2, 3208)) goto done2;
    value9 = load<F32>(arg2, 716);
    value12 = load<F32>(arg2, 712);
    value10 = load<F32>(arg3, 12);
    value4 = load<F32>(arg3, 8);
    value11 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 0);
    value3 = load<F32>(arg2, 1460);
    real0 = value3;
    if (!U32(F64(real0) < 0.0001)) {
        value7 = (load<F32>((arg2 + 1452u), 0u)) + 10.0f;
        value8 = (load<F32>((arg2 + 1448u), 0u)) + 10.0f;
        if (load<U8>(5402656u, 0)) {
            arg3 = U32(load<U8>(5402655u, 0));
            goto done4;
        }
        arg3 = browserint(4616670u, 4601969u, 0u);
        store<U8>(5402656u, 0, 1u);
        arg3 = arg3 != 0u;
        store<U8>(5402655u, 0, arg3);
    done4:;
        value14 = value3 * value7;
        arg3 = arg3 & 255u;
        value16 = arg3 ? value7 : 0.0f;
        value15 = arg3 ? value8 : 0.0f;
        value13 = value3 * value8;
    }
    value7 = load<F32>((arg2 + 2916u), 0u);
    value8 = load<F32>((arg2 + 2912u), 0u);
    value17 = load<F32>((arg2 + 2196u), 0u);
    value18 = load<F32>((arg2 + 2192u), 0u);
    value3 = 0.0f;
    value22 = load<U32>(arg2, 2924);
    if (value22) {
        value23 = arg2 + 2920u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 8u), value23, arg3);
            value19 = load<F32>(frame, 8);
            value6 = U32(value6 < value19) ? value19 : value6;
            value3 = value3 + load<F32>(frame, 12);
            ++arg3;
            word0 = arg3;
        } while (word0 != value22);
    }
    store<F32>(arg2, 3204, value3);
    store<F32>(arg2, 3200, value6);
    store<F32>(arg2, 3196, value3);
    store<F32>(arg2, 3192, value6);
    store<F32>(arg2, 3188, value3);
    store<F32>(arg2, 3184, value6);
    store<F32>(arg2, 3176, value4);
    store<F32>(arg2, 3168, value5);
    store<F32>(arg2, 3136, value4);
    store<F32>(arg2, 3128, value5);
    store<F32>(arg2, 3096, value4);
    store<F32>(arg2, 3088, value5);
    store<F32>(arg2, 3084, value16);
    store<F32>(arg2, 3080, value15);
    store<F32>(arg2, 3076, value14);
    store<F32>(arg2, 3072, value13);
    store<F32>(arg2, 3068, value14);
    store<F32>(arg2, 3064, value13);
    store<F32>(arg2, 3056, value4);
    store<F32>(arg2, 3048, value5);
    store<U64>(arg2, 3040, 4728779608739020800ull);
    store<U64>(arg2, 3032, 4728779608739020800ull);
    store<U64>(arg2, 3024, 4728779608739020800ull);
    store<F32>(arg2, 3016, value4);
    store<F32>(arg2, 3008, value5);
    store<F32>(arg2, 2980, value10);
    store<F32>(arg2, 2976, value4);
    store<F32>(arg2, 2972, value11);
    store<F32>(arg2, 2968, value5);
    value4 = value7 + 10.0f;
    store<F32>(arg2, 3164, value4);
    value5 = value8 + 10.0f;
    store<F32>(arg2, 3160, value5);
    store<F32>(arg2, 3156, value4);
    store<F32>(arg2, 3152, value5);
    store<F32>(arg2, 3148, value4);
    store<F32>(arg2, 3144, value5);
    value7 = value17 + 10.0f;
    store<F32>(arg2, 3124, value7);
    value8 = value18 + 10.0f;
    store<F32>(arg2, 3120, value8);
    store<F32>(arg2, 3116, value7);
    store<F32>(arg2, 3112, value8);
    store<F32>(arg2, 3108, value7);
    store<F32>(arg2, 3104, value8);
    value9 = value9 + 10.0f;
    store<F32>(arg2, 3004, value9);
    value12 = value12 + 10.0f;
    store<F32>(arg2, 3000, value12);
    store<F32>(arg2, 2996, value9);
    store<F32>(arg2, 2992, value12);
    store<F32>(arg2, 2988, value9);
    store<F32>(arg2, 2984, value12);
    maximum = __builtin_wasm_max_f32((value10 - value9), 0.0f);
    store<F32>(arg2, 3020, maximum);
    maximum2 = __builtin_wasm_max_f32((value11 - value9), 0.0f);
    store<F32>(arg2, 3012, maximum2);
    maximum3 = __builtin_wasm_max_f32((maximum + -20.0f), 0.0f);
    store<F32>(arg2, 3060, maximum3);
    maximum4 = __builtin_wasm_max_f32((maximum2 + -20.0f), 0.0f);
    store<F32>(arg2, 3052, maximum4);
    maximum5 = __builtin_wasm_max_f32((maximum3 - value16), 0.0f);
    store<F32>(arg2, 3100, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 - value14), 0.0f);
    store<F32>(arg2, 3092, maximum6);
    value9 = (value9 + 0.0f) + 20.0f;
    store<F32>(arg2, 2964, ((((value9 + value16) + value7) + value4) + value3));
    value3 = (((value9 + value14) + value7) + value4) + value3;
    store<F32>(arg2, 2956, value3);
    store<F32>(arg2, 2948, value3);
    value3 = __builtin_wasm_max_f32((maximum5 - value7), 0.0f);
    store<F32>(arg2, 3140, value3);
    maximum7 = __builtin_wasm_max_f32((maximum6 - value7), 0.0f);
    store<F32>(arg2, 3132, maximum7);
    store<F32>(arg2, 3180, (__builtin_wasm_max_f32((value3 - value4), 0.0f)));
    store<F32>(arg2, 3172, (__builtin_wasm_max_f32((maximum7 - value4), 0.0f)));
    value3 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value4 = U32(value3 < value15) ? value15 : value3;
    value4 = U32(value4 < value8) ? value8 : value4;
    value4 = U32(value4 < value5) ? value5 : value4;
    store<F32>(arg2, 2960, (U32(value4 < value6) ? value6 : value4));
    value3 = U32(value3 < value13) ? value13 : value3;
    value3 = U32(value3 < value8) ? value8 : value3;
    value3 = U32(value3 < value5) ? value5 : value3;
    value6 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg2, 2952, value6);
    store<F32>(arg2, 2944, value6);
    if (load<U8>(arg2, 3208)) goto done2;
    store<U8>(arg2, 3208, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value21, 0));
    store<U64>(arg1, 16, load<U64>(value21, 16));
    store<U64>(arg1, 8, load<U64>(value21, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 1982
void browserhooks1982(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2, word3, word4;
    frame = clientmem::pushframe(16);
    value5 = arg4 - arg3;
    word0 = value5;
    if (!(word0 < 4294967280u)) goto branch2;
    if (value5 <= 10u) {
        store<U8>(frame, 11, value5);
        value6 = frame;
        goto done3;
    }
    value7 = (value5 + 16u) & 4294967280u;
    value6 = newblock(value7);
    store<U32>(frame, 8, (value7 | 2147483648u));
    store<U32>(frame, 0, value6);
    store<U32>(frame, 4, value5);
done3:;
    if (arg3 != arg4) {
        word0 = copymemory(value6, arg3, value5) + value5;
        goto done5;
    }
    word0 = value6;
done5:;
    store<U8>(word0, 0, 0u);
    word0 = arg1;
    value6 = load<U32>(arg2, 8);
    word1 = value6;
    word2 = load<U32>(frame, 0);
    arg4 = load<U8>(frame, 11);
    arg3 = S32(S8(arg4)) < 0;
    arg2 = arg3 ? word2 : frame;
    word2 = arg2;
    word4 = load<U32>(frame, 4);
    word3 = arg2 + (arg3 ? word4 : arg4);
    word4 = load<U32>(value6, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    word0 = load<U32>(arg1, 4);
    arg2 = load<U8>(arg1, 11);
    word1 = arg2;
    arg3 = S32((arg2 << 24)) >> (24 & 31);
    arg2 = S32(arg3) < 0;
    switch (((arg2 ? word0 : word1) - 1u)) {
        case 0: goto done6;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done8;
        default: goto done7;
    }
done8:;
    word0 = load<U32>(arg1, 0);
    arg1 = arg2 ? word0 : arg1;
    store<U8>(arg1, 11, U32(load<U8>(arg1, 3)));
    goto done6;
done7:;
    if (S32(arg3) < 0) {
        store<U8>(load<U32>(arg1, 0), 0u, 0u);
        store<U32>(arg1, 4, 0u);
        goto done6;
    }
    store<U8>(arg1, 11, 0u);
    store<U8>(arg1, 0, 0u);
done6:;
    textview{frame}.release();
    clientmem::popframe(frame, 16);
    return;
branch2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1987
void browserhooks1987(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    value2 = load<U32>(arg1, 4);
    value5 = load<U32>(arg1, 0);
    value7 = sdiv<S32>((value2 - value5), 24u);
    value3 = value7 + 1u;
    word0 = value3;
    if (word0 < 178956971u) {
        word0 = load<U32>(arg1, 8) - value5;
        value4 = sdiv<S32>(word0, 24u);
        value8 = value4 << 1;
        value4 = U32(value4 < 89478485u) ? U32(U32(value3 < value8) ? value8 : value3) : 178956970u;
        if (value4) {
            if (value4 >= 178956971u) goto done4;
            value6 = newblock((value4 * 24u));
        }
        value3 = (value7 * 24u) + value6;
        store<U64>(value3, 0, load<U64>(arg2, 0));
        store<U32>(value3, 8, load<U32>(arg2, 8));
        store<U64>(arg2, 0, 0ull);
        store<U32>(arg2, 8, 0u);
        store<U32>(value3, 20, load<U32>(arg2, 20));
        store<U64>(value3, 12, load<U64>(arg2, 12));
        store<U64>(arg2, 12, 0ull);
        store<U32>(arg2, 20, 0u);
        arg2 = value6 + (value4 * 24u);
        value4 = value3 + 24u;
        if (value2 == value5) goto done3;
        do {
            value3 = value3 - 24u;
            value2 = value2 - 24u;
            store<U64>(value3, 0, load<U64>(value2, 0));
            store<U32>(value3, 8, load<U32>(value2, 8));
            store<U64>(value2, 0, 0ull);
            store<U32>(value2, 8, 0u);
            store<U32>(value3, 20, load<U32>(value2, 20));
            store<U64>(value3, 12, load<U64>(value2, 12));
            store<U64>(value2, 12, 0ull);
            store<U32>(value2, 20, 0u);
        } while (value2 != value5);
        store<U32>(arg1, 8, arg2);
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, value4);
        value2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, value3);
        if (arg2 == value2) goto done2;
        do {
            if (S32(U32(load<S8>((arg2 - 1u), 0u))) < 0) {
                freeblock((load<U32>((arg2 - 12u), 0u)));
            }
            arg1 = arg2 - 24u;
            if (S32(U32(load<S8>((arg2 - 13u), 0u))) < 0) {
                freeblock(load<U32>(arg1, 0));
            }
            arg2 = arg1;
            word0 = arg2;
        } while (word0 != value2);
        goto done2;
    }
    abortapp();
    __builtin_trap();
done4:;
    browserhooks413();
    __builtin_trap();
done3:;
    store<U32>(arg1, 8, arg2);
    store<U32>(arg1, 4, value4);
    store<U32>(arg1, 0, value3);
done2:;
    if (value2) {
        freeblock(value2);
    }
}

// 原函式 1988
U32 browserhooks1988(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0, word1, word2;
    if (!(arg2 != arg3)) goto branch4;
    value5 = load<S8>(arg2, 0);
    switch ((value5 - 68u)) {
        case 0: goto done10;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done5;
        case 6: goto done5;
        case 7: goto done5;
        case 8: goto done5;
        case 9: goto done5;
        case 10: goto done5;
        case 11: goto done5;
        case 12: goto done5;
        case 13: goto done5;
        case 14: goto done5;
        case 15: goto done8;
        case 16: goto done5;
        case 17: goto done5;
        case 18: goto done5;
        case 19: goto done6;
        case 20: goto done5;
        case 21: goto done5;
        case 22: goto done5;
        case 23: goto done5;
        case 24: goto done5;
        case 25: goto done5;
        case 26: goto done5;
        case 27: goto done5;
        case 28: goto done5;
        case 29: goto done5;
        case 30: goto done12;
        case 31: goto done5;
        case 32: goto done11;
        case 33: goto done5;
        case 34: goto done5;
        case 35: goto done5;
        case 36: goto done5;
        case 37: goto done5;
        case 38: goto done5;
        case 39: goto done5;
        case 40: goto done5;
        case 41: goto done5;
        case 42: goto done5;
        case 43: goto done5;
        case 44: goto done5;
        case 45: goto done5;
        case 46: goto done5;
        case 47: goto done9;
        case 48: goto done5;
        case 49: goto done5;
        case 50: goto done5;
        case 51: goto done7;
        default: goto done13;
    }
done13:;
    if (value5) goto done5;
    recordwriters565(arg4, value5);
    goto done2;
done12:;
    recordwriters565(arg4, 8u);
    goto done2;
done11:;
    store<U32>(arg5, 80, (load<U32>(arg5, 80) | 64u));
    goto done2;
done10:;
    store<U32>(arg5, 84, (load<U32>(arg5, 84) | 64u));
    goto done2;
done9:;
    store<U32>(arg5, 80, (load<U32>(arg5, 80) | 1u));
    goto done2;
done8:;
    store<U32>(arg5, 84, (load<U32>(arg5, 84) | 1u));
    goto done2;
done7:;
    store<U32>(arg5, 80, (load<U32>(arg5, 80) | 96u));
    browserhooks824(arg5, 95u);
    goto done2;
done6:;
    store<U32>(arg5, 84, (load<U32>(arg5, 84) | 96u));
    if (load<U8>(arg5, 89)) {
        arg1 = load<U32>(arg5, 12);
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 20);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, 95u);
        arg1 = load<U32>(arg5, 36);
        word0 = arg1;
        value6 = load<U32>(arg5, 40);
        word1 = value6;
        if (word0 < word1) {
            store<U8>(arg1, 0, value5);
            store<U32>(arg5, 36, (arg1 + 1u));
            goto done14;
        }
        word0 = arg1;
        arg1 = load<U32>(arg5, 32);
        arg3 = word0 - arg1;
        arg4 = arg3 + 1u;
        word0 = arg4;
        if (S32(word0) < 0) goto done3;
        word0 = arg3;
        value6 = value6 - arg1;
        value7 = value6 << 1;
        value6 = U32(value6 < 1073741823u) ? U32(U32(arg4 < value7) ? value7 : arg4) : 2147483647u;
        if (value6) {
            word1 = newblock(value6);
            goto done17;
        }
        word1 = 0u;
    done17:;
        arg4 = word1;
        value7 = word0 + word1;
        store<U8>(value7, 0, value5);
        if (S32(arg3) > 0) {
            word0 = copymemory(arg4, arg1, arg3);
        }
        store<U32>(arg5, 40, (arg4 + value6));
        store<U32>(arg5, 36, (value7 + 1u));
        store<U32>(arg5, 32, arg4);
        if (!arg1) goto done14;
        freeblock(arg1);
        goto done14;
    }
    arg3 = load<U32>(arg5, 40);
    arg1 = load<U32>(arg5, 36);
    if (load<U8>(arg5, 90)) {
        if (arg1 < arg3) {
            store<U8>(arg1, 0, 95u);
            store<U32>(arg5, 36, (arg1 + 1u));
            goto done14;
        }
        word0 = arg1;
        arg1 = load<U32>(arg5, 32);
        arg4 = word0 - arg1;
        value5 = arg4 + 1u;
        word0 = value5;
        if (S32(word0) < 0) goto done3;
        word0 = arg4;
        arg3 = arg3 - arg1;
        value6 = arg3 << 1;
        value5 = U32(arg3 < 1073741823u) ? U32(U32(value5 < value6) ? value6 : value5) : 2147483647u;
        if (value5) {
            word1 = newblock(value5);
            goto done21;
        }
        word1 = 0u;
    done21:;
        arg3 = word1;
        value6 = word0 + word1;
        store<U8>(value6, 0, 95u);
        if (S32(arg4) > 0) {
            word0 = copymemory(arg3, arg1, arg4);
        }
        store<U32>(arg5, 40, (arg3 + value5));
        store<U32>(arg5, 36, (value6 + 1u));
        store<U32>(arg5, 32, arg3);
        if (!arg1) goto done14;
        freeblock(arg1);
        goto done14;
    }
    if (arg1 != arg3) {
        store<U8>(arg1, 0, 95u);
        store<U32>(arg5, 36, (arg1 + 1u));
        goto done14;
    }
    arg3 = load<U32>(arg5, 32);
    arg1 = arg1 - arg3;
    arg4 = arg1 + 1u;
    word0 = arg4;
    if (S32(word0) < 0) goto done3;
    word0 = arg1;
    value5 = arg1 << 1;
    value5 = U32(arg1 < 1073741823u) ? U32(U32(arg4 < value5) ? value5 : arg4) : 2147483647u;
    if (value5) {
        word1 = newblock(value5);
        goto done24;
    }
    word1 = 0u;
done24:;
    arg4 = word1;
    value6 = word0 + word1;
    store<U8>(value6, 0, 95u);
    if (S32(arg1) > 0) {
        word0 = copymemory(arg4, arg3, arg1);
    }
    store<U32>(arg5, 40, (arg4 + value5));
    store<U32>(arg5, 36, (value6 + 1u));
    store<U32>(arg5, 32, arg4);
    if (!arg3) goto done14;
    freeblock(arg3);
done14:;
    goto done2;
done5:;
    return recordreaders1985(arg1, arg2, arg3, arg4);
branch4:;
    browserhooks413();
    __builtin_trap();
done3:;
    abortapp();
    __builtin_trap();
done2:;
    return (arg2 + 1u);
}

// 原函式 1990
void browserhooks1990(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2, word3, word4;
    frame = clientmem::pushframe(32);
    value5 = arg4 - arg3;
    word0 = value5;
    if (!(word0 < 4294967280u)) goto branch2;
    if (value5 <= 10u) {
        store<U8>(frame, 27, value5);
        value6 = frame + 16u;
        goto done3;
    }
    value7 = (value5 + 16u) & 4294967280u;
    value6 = newblock(value7);
    store<U32>(frame, 24, (value7 | 2147483648u));
    store<U32>(frame, 16, value6);
    store<U32>(frame, 20, value5);
done3:;
    if (arg3 != arg4) {
        word0 = copymemory(value6, arg3, value5) + value5;
        goto done5;
    }
    word0 = value6;
done5:;
    store<U8>(word0, 0, 0u);
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    arg3 = textview{frame, 16}.size(arg4);
    word0 = arg3;
    if (!word0) goto done7;
    word1 = load<U32>(frame, 16);
    arg4 = arg4 ? word1 : (frame + 16u);
    strings1984(frame, arg4);
    store<U32>(arg1, 8, load<U32>(frame, 8));
    store<U64>(arg1, 0, load<U64>(frame, 0));
    word0 = load<U32>(arg1, 4);
    value5 = load<U8>(arg1, 11);
    word1 = value5;
    value5 = S32((value5 << 24)) >> (24 & 31);
    word2 = value5;
    if (U32(S32(word2) < 0) ? word0 : word1) goto done7;
    if (arg3 > 2u) goto done7;
    word0 = frame;
    arg2 = load<U32>(arg2, 8);
    word1 = arg2;
    word2 = arg4;
    word3 = arg3 + arg4;
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 16);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    if (S32(value5) < 0) {
        freeblock(load<U32>(arg1, 0));
    }
    store<U64>(arg1, 0, load<U64>(frame, 0));
    store<U32>(arg1, 8, load<U32>(frame, 8));
    word0 = load<U32>(arg1, 4);
    arg2 = load<U8>(arg1, 11);
    word1 = arg2;
    arg2 = S32((arg2 << 24)) >> (24 & 31);
    switch (U32(U32(U32(S32(arg2) < 0) ? word0 : word1) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        case 2: goto done9;
        case 3: goto done9;
        case 4: goto done9;
        case 5: goto done9;
        case 6: goto done9;
        case 7: goto done9;
        case 8: goto done9;
        case 9: goto done9;
        case 10: goto done9;
        case 11: goto done10;
        default: goto done9;
    }
done10:;
    if ((frame + 16u) == arg1) goto done7;
    arg4 = load<U8>(frame, 27);
    arg3 = U32(S32((arg4 << 24)) >> (24 & 31));
    if (S32(arg2) >= 0) {
        if (S32(arg3) >= 0) {
            store<U64>(arg1, 0, load<U64>(frame, 16));
            store<U32>(arg1, 8, load<U32>(frame, 24));
            goto done6;
        }
        word1 = load<U32>(frame, 16);
        word2 = load<U32>(frame, 20);
        word0 = assigninlinetext(arg1, word1, word2);
        goto done7;
    }
    word0 = arg1;
    word1 = load<U32>(frame, 16);
    arg1 = S32(arg3) < 0;
    word2 = load<U32>(frame, 20);
    word0 = assignheaptext(word0, (arg1 ? word1 : (frame + 16u)), (arg1 ? word2 : arg4));
    goto done7;
done9:;
    if (S32(arg2) < 0) {
        store<U8>(load<U32>(arg1, 0), 0u, 0u);
        store<U32>(arg1, 4, 0u);
        goto done7;
    }
    store<U8>(arg1, 11, 0u);
    store<U8>(arg1, 0, 0u);
done7:;
    textview{frame, 16}.release();
done6:;
    clientmem::popframe(frame, 32);
    return;
branch2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1998
void appendrecordcopies(U32 base, U32 count, U32 src) {
    using namespace statearrays;
    const range array{base};
    const U32 limit = array.limit();
    const U32 end = array.end();
    if (count <= sdiv<S32>(limit - end, recordsize)) {
        array.setend(count ? fillrecords(end, count * recordsize, src) : end);
        return;
    }
    const U32 first = array.begin();
    const U32 size = sdiv<S32>(end - first, recordsize);
    const U32 needed = size + count;
    if (needed <= maxrecords) {
        const U32 capacity = recordcapacity(sdiv<S32>(limit - first, recordsize), needed);
        U32 data = 0;
        if (capacity) {
            if (capacity > maxrecords) goto overflow;
            data = newblock(capacity * recordsize);
        }
        // src 可能在舊陣列內；先建立追加的元素，再搬移舊內容。
        const U32 tail = data + size * recordsize;
        const U32 next = fillrecords(tail, count * recordsize, src);
        const U32 old = array.begin();
        const U32 used = end - old;
        const U32 start = tail + sdiv<S32>(used, 0u - recordsize) * recordsize;
        if (S32(used) > 0) copymemory(start, old, used);
        array.replace(start, next, data + capacity * recordsize);
        if (old) freeblock(old);
        return;
    }
    abortapp();
    __builtin_trap();
overflow:
    browserhooks413();
    __builtin_trap();
}

// 原函式 2002
U32 browserhooks2002(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1, word2, word3;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    frame = clientmem::pushframe(144);
    store<U32>(frame, 136, 0u);
    store<U64>(frame, 128, 0ull);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 104, 0ull);
    store<U64>(frame, 96, 0ull);
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    value8 = load<U32>(5989528u, 0);
    word0 = value8;
    if (!word0) goto done3;
    store<U8>(frame, 64, 0u);
    store<U32>(frame, 60, arg2);
    store<U32>(frame, 56, arg2);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    growandmovestate((frame + 128u), frame);
    value6 = load<U32>(frame, 28);
    if (value6) {
        freeblock(value6);
    }
    value6 = load<U32>(frame, 16);
    if (value6) {
        freeblock(value6);
    }
    value6 = load<U32>(frame, 132);
    value7 = value6 - 52u;
    store<U32>(value7, 0, 0u);
    store<U32>(value7, 12, arg2);
    store<U32>(value7, 8, arg1);
    store<U32>(value7, 4, arg1);
    value13 = load<U32>(5989516u, 0);
    word0 = value13;
    word1 = load<U32>(value7, 20);
    value11 = value7 + 16u;
    value12 = load<U32>(value11, 0);
    value10 = sdiv<S32>((word1 - value12), 12u);
    if (word0 > value10) {
        appendrecordcopies(value11, (value13 - value10), (frame + 56u));
        goto done6;
    }
    if (value10 <= value13) goto done6;
    store<U32>(value7, 20, (value12 + (value13 * 12u)));
done6:;
    value7 = load<U32>(5989520u, 0);
    word0 = value7;
    value13 = value6 - 52u;
    value10 = value13;
    word1 = load<U32>(value10, 32);
    value11 = value13 + 28u;
    value12 = load<U32>(value11, 0);
    value13 = S32((word1 - value12)) >> (3 & 31);
    if (word0 > value13) {
        appendzeropairs(value11, (value7 - value13));
        goto done8;
    }
    if (value7 >= value13) goto done8;
    store<U32>(value10, 32, (value12 + (value7 << 3)));
done8:;
    value13 = arg2 - arg1;
    arg2 = value6 - 52u;
    store<U8>(arg2, 48, arg5);
    store<U32>(arg2, 44, arg4);
    store<U32>(arg2, 40, value8);
    value16 = arg4 & 32u;
    arg2 = 0u;
    arg5 = 0u;
repeat10:;
    ++arg2;
    word0 = arg2;
    if (!(!U32(U32(!(word0 & 4095u)) & U32(S32((arg2 >> 12)) >= S32(value13))))) goto branch14;
    value7 = value6 - 52u;
    arg4 = load<U32>(value7, 40);
    if (arg4) {
        word0 = arg4;
        word1 = value7;
        word2 = load<U32>(arg4, 0);
        word2 = load<U32>(word2, 8);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    switch ((load<U32>(value7, statearrays::state_record_layout::selector) + 1000u)) {
        case 0: goto done19;
        case 1: goto done16;
        case 2: goto done16;
        case 3: goto done16;
        case 4: goto done16;
        case 5: goto done11;
        case 6: goto done11;
        case 7: goto done17;
        case 8: goto done18;
        case 9: goto done11;
        default: goto done16;
    }
done19:;
    arg4 = load<U32>((value6 - 44u), 0u);
    if (!value16) goto done20;
    if (arg1 != arg4) goto done20;
    arg4 = load<U32>((value6 - 24u), 0u);
    if (arg4) {
        store<U32>((value6 - 20u), 0u, arg4);
        freeblock(arg4);
    }
    arg4 = load<U32>((value6 - 36u), 0u);
    word0 = arg4;
    if (!word0) goto done12;
    store<U32>((value6 - 32u), 0u, arg4);
    freeblock(arg4);
    goto done12;
done20:;
    value10 = arg4 - (load<U32>((value6 - 48u), 0u));
    if (!U32(value9 & U32(S32(value10) <= S32(arg5)))) {
        store<U64>(frame, 80, load<U64>(value7, 8));
        store<U64>(frame, 72, load<U64>(value7, 0));
        if (value7 != (frame + 72u)) {
            value11 = value6 - 52u;
            value14 = load<U32>(value11, 20);
            value9 = load<U32>(value11, 16);
            value12 = value14 - value9;
            value8 = sdiv<S32>(value12, 12u);
            word0 = value8;
            arg5 = load<U32>(frame, 96);
            word1 = arg5;
            arg4 = load<U32>(frame, 88);
            word2 = arg4;
            if (word0 <= (sdiv<S32>((word1 - word2), 12u))) {
                arg5 = load<U32>(frame, 92);
                value15 = sdiv<S32>((arg5 - arg4), 12u);
                value12 = U32(value8 > value15) ? (value9 + (value15 * 12u)) : value14;
                if (value9 != value12) {
                    do {
                        store<U32>(arg4, 0, load<U32>(value9, 0));
                        store<U32>(arg4, 4, load<U32>(value9, 4));
                        store<U8>(arg4, 8, U32(load<U8>(value9, 8)));
                        arg4 = arg4 + 12u;
                        value9 = value9 + 12u;
                        word0 = value9;
                    } while (word0 != value12);
                }
                if (value8 <= value15) goto done24;
                arg4 = value14 - value12;
                word0 = arg4;
                if (S32(word0) <= 0) {
                    arg4 = arg5;
                    goto done24;
                }
                copydest = copymemory(arg5, value12, arg4);
                arg4 = copydest + (udiv(arg4, 12u) * 12u);
                goto done24;
            }
            if (arg4) {
                store<U32>(frame, 92, arg4);
                freeblock(arg4);
                store<U32>(frame, 96, 0u);
                store<U64>(frame, 88, 0ull);
                arg5 = 0u;
            }
            if (value8 >= 357913942u) goto done13;
            arg4 = sdiv<S32>(arg5, 12u);
            arg5 = arg4 << 1;
            arg4 = U32(arg4 < 178956970u) ? U32(U32(arg5 > value8) ? arg5 : value8) : 357913941u;
            word0 = arg4;
            if (word0 >= 357913942u) goto done13;
            arg5 = arg4 * 12u;
            arg4 = newblock(arg5);
            store<U32>(frame, 88, arg4);
            store<U32>(frame, 92, arg4);
            store<U32>(frame, 96, (arg4 + arg5));
            if (S32(value12) <= 0) goto done24;
            copydest2 = copymemory(arg4, value9, value12);
            arg4 = copydest2 + (udiv(value12, 12u) * 12u);
        done24:;
            store<U32>(frame, 92, arg4);
            value12 = load<U32>(value11, 32);
            value9 = load<U32>(value11, 28);
            value11 = value12 - value9;
            value8 = S32(value11) >> (3 & 31);
            word0 = value8;
            arg5 = load<U32>(frame, 108);
            word1 = arg5;
            arg4 = load<U32>(frame, 100);
            word2 = arg4;
            if (word0 <= U32(S32((word1 - word2)) >> (3 & 31))) {
                arg5 = load<U32>(frame, 104);
                value11 = arg5 - arg4;
                value14 = S32(value11) >> (3 & 31);
                value11 = U32(value8 > value14) ? (value9 + value11) : value12;
                if (value9 != value11) {
                    do {
                        store<U32>(arg4, 0, load<U32>(value9, 0));
                        store<U32>(arg4, 4, load<U32>(value9, 4));
                        arg4 = arg4 + 8u;
                        value9 = value9 + 8u;
                        word0 = value9;
                    } while (word0 != value11);
                }
                if (value8 <= value14) goto done30;
                arg4 = value12 - value11;
                word0 = arg4;
                if (S32(word0) <= 0) {
                    arg4 = arg5;
                    goto done30;
                }
                arg4 = copymemory(arg5, value11, arg4) + arg4;
                goto done30;
            }
            if (arg4) {
                store<U32>(frame, 104, arg4);
                freeblock(arg4);
                store<U32>(frame, 108, 0u);
                store<U64>(frame, 100, 0ull);
                arg5 = 0u;
            }
            if (S32(value11) < 0) goto done13;
            arg4 = S32(arg5) >> (2 & 31);
            arg4 = U32(arg5 < 2147483640u) ? U32(U32(arg4 > value8) ? arg4 : value8) : 536870911u;
            word0 = arg4;
            if (word0 >= 536870912u) goto done13;
            arg5 = arg4 << 3;
            arg4 = newblock(arg5);
            store<U32>(frame, 100, arg4);
            store<U32>(frame, 104, arg4);
            store<U32>(frame, 108, (arg4 + arg5));
            if (value9 == value12) goto done30;
            arg4 = copymemory(arg4, value9, value11) + value11;
        done30:;
            store<U32>(frame, 104, arg4);
        }
        store<U64>(frame, 112, load<U64>(value7, 40));
        store<U8>(frame, 120, U32(load<U8>(value7, 48)));
        arg5 = value10;
    }
    if (arg5 == value13) {
        arg4 = load<U32>(frame, 128);
        word0 = arg4;
        if (word0 != value6) {
            do {
                arg5 = value6 - 52u;
                value7 = load<U32>(arg5, 28);
                if (value7) {
                    store<U32>((value6 - 20u), 0u, value7);
                    freeblock(value7);
                }
                value7 = load<U32>((value6 - 36u), 0u);
                if (value7) {
                    store<U32>((value6 - 32u), 0u, value7);
                    freeblock(value7);
                }
                value6 = arg5;
                word0 = value6;
            } while (word0 != arg4);
        }
        store<U32>(frame, 132, arg4);
        value9 = 1u;
        value6 = arg4;
        arg5 = value13;
        goto done11;
    }
    arg4 = load<U32>((value6 - 24u), 0u);
    if (arg4) {
        store<U32>((value6 - 20u), 0u, arg4);
        freeblock(arg4);
    }
    arg4 = load<U32>((value6 - 36u), 0u);
    if (arg4) {
        store<U32>((value6 - 32u), 0u, arg4);
        freeblock(arg4);
    }
    store<U32>(frame, 132, value7);
    value9 = 1u;
    value6 = value7;
    goto done11;
done18:;
    store<U64>(frame, 8, load<U64>(value7, 8));
    store<U64>(frame, 0, load<U64>(value7, 0));
    store<U32>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    arg4 = load<U32>(value7, 20);
    value8 = load<U32>(value7, 16);
    value11 = arg4 - value8;
    value10 = sdiv<S32>(value11, 12u);
    if (arg4 != value8) {
        if (value10 >= 357913942u) goto done13;
        arg4 = newblock(value11);
        store<U32>(frame, 16, arg4);
        store<U32>(frame, 20, arg4);
        store<U32>(frame, 24, (arg4 + (value10 * 12u)));
        word0 = frame;
        word1 = load<U32>(value7, 20);
        value8 = load<U32>(value7, 16);
        value10 = word1 - value8;
        if (S32(value10) > 0) {
            copydest3 = copymemory(arg4, value8, value10);
            word1 = copydest3 + (udiv(value10, 12u) * 12u);
            goto done44;
        }
        word1 = arg4;
    done44:;
        store<U32>(word0, 20, word1);
    }
    store<U32>(frame, 36, 0u);
    store<U64>(frame, 28, 0ull);
    value10 = value6 - 52u;
    arg4 = load<U32>(value10, 32);
    word0 = arg4;
    value8 = load<U32>(value10, 28);
    word1 = value8;
    if (word0 != word1) {
        value8 = arg4 - value8;
        word0 = value8;
        if (S32(word0) < 0) goto done13;
        arg4 = newblock(value8);
        store<U32>(frame, 28, arg4);
        store<U32>(frame, 32, arg4);
        store<U32>(frame, 36, (arg4 + (U32(S32(value8) >> (3 & 31)) << 3)));
        word0 = frame;
        word1 = load<U32>(value10, 32);
        value8 = load<U32>(value10, 28);
        value10 = word1 - value8;
        if (S32(value10) > 0) {
            word1 = copymemory(arg4, value8, value10) + value10;
            goto done46;
        }
        word1 = arg4;
    done46:;
        store<U32>(word0, 32, word1);
    }
    store<U64>(frame, 40, load<U64>(value7, 40));
    store<U8>(frame, 48, U32(load<U8>(value7, 48)));
    arg4 = load<U32>(value7, 40);
    word0 = arg4;
    word1 = 1u;
    word2 = value7;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg4 = load<U32>(frame, 40);
    word0 = arg4;
    word1 = 0u;
    word2 = frame;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    if (load<U32>(frame, 136) > value6) {
        store<U64>(value6, 0, load<U64>(frame, 0));
        store<U64>(value6, 8, load<U64>(frame, 8));
        store<U32>(value6, 24, 0u);
        store<U64>(value6, 16, 0ull);
        store<U32>(value6, 16, load<U32>(frame, 16));
        store<U32>(value6, 20, load<U32>(frame, 20));
        store<U32>(value6, 24, load<U32>(frame, 24));
        store<U32>(frame, 16, 0u);
        store<U32>(frame, 24, 0u);
        store<U32>(value6, 36, 0u);
        store<U64>(value6, 28, 0ull);
        store<U32>(value6, 28, load<U32>(frame, 28));
        store<U32>(value6, 32, load<U32>(frame, 32));
        store<U32>(value6, 36, load<U32>(frame, 36));
        store<U32>(frame, 36, 0u);
        store<U64>(frame, 28, 0ull);
        store<U64>(value6, 40, load<U64>(frame, 40));
        store<U8>(value6, 48, U32(load<U8>(frame, 48)));
        store<U32>(frame, 132, (value6 + 52u));
        goto done47;
    }
    growandmovestate((frame + 128u), frame);
    arg4 = load<U32>(frame, 28);
    word0 = arg4;
    if (!word0) goto done47;
    store<U32>(frame, 32, arg4);
    freeblock(arg4);
done47:;
    arg4 = load<U32>(frame, 16);
    if (arg4) {
        store<U32>(frame, 20, arg4);
        freeblock(arg4);
    }
    value6 = load<U32>(frame, 132);
    goto done11;
done17:;
    arg4 = load<U32>((value6 - 24u), 0u);
    if (arg4) {
        store<U32>((value6 - 20u), 0u, arg4);
        freeblock(arg4);
    }
    arg4 = load<U32>((value6 - 36u), 0u);
    word0 = arg4;
    if (!word0) goto done12;
    store<U32>((value6 - 32u), 0u, arg4);
    freeblock(arg4);
    goto done12;
done16:;
    browserhooks413();
    __builtin_trap();
branch14:;
    browserhooks413();
    __builtin_trap();
done13:;
    abortapp();
    __builtin_trap();
done12:;
    store<U32>(frame, 132, value7);
    value6 = value7;
done11:;
    if (load<U32>(frame, 128) != value6) goto repeat10;
    if (!value9) goto done3;
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg2, 8, 1u);
    store<U32>(arg2, 4, (arg1 + arg5));
    store<U32>(arg2, 0, arg1);
    arg1 = load<U32>(frame, 92);
    word0 = arg1;
    arg3 = load<U32>(frame, 88);
    if (word0 == arg3) goto done51;
    arg4 = sdiv<S32>((arg1 - arg3), 12u);
    arg5 = U32(arg4 > 1u) ? arg4 : 1u;
    value7 = arg5 & 1u;
    arg1 = 0u;
    if (arg4 >= 2u) {
        value13 = arg5 & 4294967294u;
        do {
            value10 = (arg1 | 1u) * 12u;
            arg4 = arg2 + value10;
            value9 = arg1 * 12u;
            arg5 = arg3 + value9;
            store<U32>(arg4, 0, load<U32>(arg5, 0));
            store<U32>(arg4, 4, load<U32>(arg5, 4));
            store<U8>(arg4, 8, U32(load<U8>(arg5, 8)));
            arg4 = arg2 + value9;
            arg5 = arg3 + value10;
            store<U32>(arg4, 24, load<U32>(arg5, 0));
            store<U32>(arg4, 28, load<U32>(arg5, 4));
            store<U8>(arg4, 32, U32(load<U8>(arg5, 8)));
            arg1 = arg1 + 2u;
            word0 = arg1;
        } while (word0 != value13);
    }
    if (!value7) goto done51;
    word0 = arg2;
    arg2 = arg1 * 12u;
    arg1 = word0 + arg2;
    arg2 = arg2 + arg3;
    store<U32>(arg1, 12, load<U32>(arg2, 0));
    store<U32>(arg1, 16, load<U32>(arg2, 4));
    store<U8>(arg1, 20, U32(load<U8>(arg2, 8)));
done51:;
    word0 = 1u;
    goto done2;
done3:;
    word0 = 0u;
done2:;
    arg2 = word0;
    arg1 = load<U32>(frame, 100);
    if (arg1) {
        store<U32>(frame, 104, arg1);
        freeblock(arg1);
    }
    arg1 = load<U32>(frame, 88);
    if (arg1) {
        store<U32>(frame, 92, arg1);
        freeblock(arg1);
    }
    if (value6) {
        freeblock(value6);
    }
    clientmem::popframe(frame, 144);
    return arg2;
}

// 原函式 2003
U32 browserhooks2003(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value16 = 0;
    U32 allocatedblock;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0, word1;
    U32 copydest;
    U32 word2, word3;
    frame = clientmem::pushframe(96);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 0ull);
    word0 = 0u;
    value12 = load<U32>(5989528u, 0);
    if (!value12) goto done2;
    extendstateblocks((frame + 64u));
    value7 = load<U32>(frame, 68);
    value8 = load<U32>(frame, 84);
    value10 = load<U32>(frame, 80);
    value6 = value8 + value10;
    value11 = udiv(value6, 78u);
    value9 = value7 + (value11 << 2);
    value11 = ((value11 * 4294967218u) + value6) * 52u;
    value6 = load<U32>(value9, 0) + value11;
    store<U64>(value6, 0, 0ull);
    store<U64>(value6, 40, 0ull);
    store<U64>(value6, 32, 0ull);
    store<U64>(value6, 24, 0ull);
    store<U64>(value6, 16, 0ull);
    store<U64>(value6, 8, 0ull);
    value6 = value8 + 1u;
    store<U32>(frame, 84, value6);
    value8 = load<U32>(value9, 0) + value11;
    store<U32>(value8, 4, arg1);
    store<U32>(value8, 0, 0u);
    store<U32>((load<U32>(value9, 0) + value11), 8u, arg1);
    store<U32>((load<U32>(value9, 0) + value11), 12u, arg2);
    value8 = load<U32>(5989520u, 0);
    word0 = value8;
    value9 = load<U32>(value9, 0) + value11;
    word1 = load<U32>(value9, 32);
    value13 = load<U32>(value9, 28);
    value11 = S32((word1 - value13)) >> (3 & 31);
    if (word0 > value11) {
        appendzeropairs((value9 + 28u), (value8 - value11));
        value7 = load<U32>(frame, 68);
        value10 = load<U32>(frame, 80);
        value6 = load<U32>(frame, 84);
        goto done3;
    }
    if (value8 >= value11) goto done3;
    store<U32>(value9, 32, (value13 + (value8 << 3)));
done3:;
    value11 = arg2 - arg1;
    arg2 = (value6 + value10) - 1u;
    value9 = udiv(arg2, 78u);
    value8 = value7 + (value9 << 2);
    arg2 = ((value9 * 4294967218u) + arg2) * 52u;
    store<U32>((load<U32>(value8, 0) + arg2), 40u, value12);
    arg2 = load<U32>(value8, 0) + arg2;
    store<U8>(arg2, 48, arg5);
    store<U32>(arg2, 44, arg4);
    value16 = arg4 & 32u;
    value17 = frame + 76u;
    value12 = 0u;
    arg2 = 0u;
    value9 = 0u;
repeat5:;
    ++arg2;
    word0 = arg2;
    if (!(!U32(U32(!(word0 & 4095u)) & U32(S32((arg2 >> 12)) >= S32(value11))))) goto branch14;
    word0 = load<U32>(frame, 68);
    arg4 = (value6 + load<U32>(frame, 80)) - 1u;
    arg5 = udiv(arg4, 78u);
    value7 = (load<U32>((word0 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
    arg4 = load<U32>(value7, 40);
    if (arg4) {
        word0 = arg4;
        word1 = value7;
        word2 = load<U32>(arg4, 0);
        word2 = load<U32>(word2, 8);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    switch ((load<U32>(value7, statearrays::state_record_layout::selector) + 1000u)) {
        case 0: goto done19;
        case 1: goto done7;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done11;
        case 5: goto done18;
        case 6: goto done7;
        case 7: goto done16;
        case 8: goto done17;
        case 9: goto done7;
        default: goto done11;
    }
done19:;
    arg4 = load<U32>(value7, 8);
    if (!value16) goto done20;
    if (arg1 != arg4) goto done20;
    word0 = load<U32>(frame, 68);
    word1 = load<U32>(frame, 84);
    arg4 = (word1 + load<U32>(frame, 80)) - 1u;
    arg5 = udiv(arg4, 78u);
    arg4 = (load<U32>((word0 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
    arg5 = load<U32>(arg4, 28);
    if (arg5) {
        store<U32>(arg4, 32, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(arg4, 16);
    if (arg5) {
        store<U32>(arg4, 20, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(frame, 84);
    store<U32>(frame, 84, (arg5 - 1u));
    arg4 = load<U32>(frame, 72);
    value6 = load<U32>(frame, 68);
    word1 = (U32(S32((arg4 - value6)) >> (2 & 31)) * 78u) - 1u;
    if (U32(U32(U32(U32(arg4 == value6) ? 0u : word1) - (arg5 + load<U32>(frame, 80))) + 1u) < 156u) goto done7;
    freeblock((load<U32>((arg4 - 4u), 0u)));
    store<U32>(frame, 72, (load<U32>(frame, 72) - 4u));
    goto done7;
done20:;
    arg4 = arg4 - load<U32>(value7, 4);
    value9 = value12 ? U32(U32(S32(arg4) > S32(value9)) ? arg4 : value9) : arg4;
    word1 = value9;
    if (value11 == word1) {
        clearstateblocks((frame + 64u));
        value12 = 1u;
        value9 = value11;
        goto done7;
    }
    word0 = load<U32>(frame, 68);
    word1 = load<U32>(frame, 84);
    arg4 = (word1 + load<U32>(frame, 80)) - 1u;
    arg5 = udiv(arg4, 78u);
    arg4 = (load<U32>((word0 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
    arg5 = load<U32>(arg4, 28);
    if (arg5) {
        store<U32>(arg4, 32, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(arg4, 16);
    if (arg5) {
        store<U32>(arg4, 20, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(frame, 84);
    store<U32>(frame, 84, (arg5 - 1u));
    value12 = 1u;
    arg4 = load<U32>(frame, 72);
    value6 = load<U32>(frame, 68);
    word1 = (U32(S32((arg4 - value6)) >> (2 & 31)) * 78u) - 1u;
    if (U32(U32(U32(U32(arg4 == value6) ? 0u : word1) - (arg5 + load<U32>(frame, 80))) + 1u) < 156u) goto done7;
    freeblock((load<U32>((arg4 - 4u), 0u)));
    store<U32>(frame, 72, (load<U32>(frame, 72) - 4u));
    goto done7;
done18:;
    value6 = load<U32>(frame, 80);
    if (value6) goto done8;
    arg4 = load<U32>(frame, 72);
    arg5 = load<U32>(frame, 68);
    value6 = S32((arg4 - arg5)) >> (2 & 31);
    if (U32(U32(U32(arg4 == arg5) ? 0u : ((value6 * 78u) - 1u)) - load<U32>(frame, 84)) >= 78u) {
        store<U32>(frame, 80, 78u);
        arg4 = arg4 - 4u;
        arg5 = load<U32>(arg4, 0);
        store<U32>(frame, 72, arg4);
        store<U32>(frame, 8, arg5);
        pushblockfront((frame + 64u), (frame + 8u));
        goto done9;
    }
    value8 = load<U32>(frame, 76);
    arg4 = load<U32>(frame, 64);
    value10 = value8 - arg4;
    if (value6 < U32(S32(value10) >> (2 & 31))) {
        if (arg4 != arg5) {
            store<U32>(frame, 8, newblock(4056u));
            pushblockfront((frame + 64u), (frame + 8u));
            goto done28;
        }
        store<U32>(frame, 8, newblock(4056u));
        arg4 = frame + 64u;
        arg5 = frame + 8u;
        pushblockback(arg4, arg5);
        value6 = load<U32>(frame, 72) - 4u;
        store<U32>(frame, 8, load<U32>(value6, 0));
        store<U32>(frame, 72, value6);
        pushblockfront(arg4, arg5);
    done28:;
        word2 = load<U32>(frame, 80) + 78u;
        word3 = load<U32>(frame, 72);
        word3 = (word3 - load<U32>(frame, 68)) == 4u;
        store<U32>(frame, 80, (word3 ? 39u : word2));
        goto done9;
    }
    store<U32>(frame, 24, value17);
    arg4 = U32(arg4 == value8) ? 1u : U32(S32(value10) >> (1 & 31));
    word0 = arg4;
    if (word0 >= 1073741824u) goto done13;
    arg5 = arg4 << 2;
    arg4 = newblock(arg5);
    store<U32>(frame, 16, arg4);
    store<U32>(frame, 8, arg4);
    store<U32>(frame, 12, arg4);
    store<U32>(frame, 20, (arg4 + arg5));
    store<U32>(frame, 92, newblock(4056u));
    pushblockback((frame + 8u), (frame + 92u));
    arg4 = load<U32>(frame, 16);
    value13 = load<U32>(frame, 68);
    if (value13 == load<U32>(frame, 72)) goto done10;
    do {
        if (load<U32>(frame, 20) != arg4) {
            arg5 = arg4;
            goto done31;
        }
        value6 = load<U32>(frame, 12);
        word0 = value6;
        value10 = load<U32>(frame, 8);
        if (word0 > value10) {
            arg5 = arg4 - value6;
            value10 = (sdiv<S32>((U32(S32((value6 - value10)) >> (2 & 31)) + 1u), 4294967294u)) << 2;
            value8 = value6 + value10;
            if (arg4 != value6) {
                word0 = buffers447(value8, value6, arg5);
                arg4 = value6;
            }
            arg5 = arg5 + value8;
            store<U32>(frame, 16, arg5);
            store<U32>(frame, 12, (arg4 + value10));
            goto done31;
        }
        arg5 = U32(arg4 == value10) ? 1u : U32(S32((arg4 - value10)) >> (1 & 31));
        word0 = arg5;
        if (word0 >= 1073741824u) goto done13;
        value8 = arg5 << 2;
        allocatedblock = newblock(value8);
        value18 = allocatedblock + value8;
        value8 = allocatedblock + (arg5 & 4294967292u);
        arg5 = value8;
        word0 = arg5;
        if (arg4 == value6) goto done35;
        value14 = arg4 - value6;
        value19 = value14 & 4294967292u;
        arg5 = 0u;
        arg4 = value8;
        value14 = value14 - 4u;
        value20 = ((value14 >> 2) + 1u) & 7u;
        if (value20) {
            do {
                store<U32>(arg4, 0, load<U32>(value6, 0));
                value6 = value6 + 4u;
                arg4 = arg4 + 4u;
                ++arg5;
                word0 = arg5;
            } while (word0 != value20);
        }
        arg5 = value8 + value19;
        if (value14 < 28u) goto done35;
        do {
            store<U32>(arg4, 0, load<U32>(value6, 0));
            store<U32>(arg4, 4, load<U32>(value6, 4));
            store<U32>(arg4, 8, load<U32>(value6, 8));
            store<U32>(arg4, 12, load<U32>(value6, 12));
            store<U32>(arg4, 16, load<U32>(value6, 16));
            store<U32>(arg4, 20, load<U32>(value6, 20));
            store<U32>(arg4, 24, load<U32>(value6, 24));
            store<U32>(arg4, 28, load<U32>(value6, 28));
            value6 = value6 + 32u;
            arg4 = arg4 + 32u;
            word0 = arg4;
        } while (word0 != arg5);
    done35:;
        store<U32>(frame, 20, value18);
        store<U32>(frame, 16, arg5);
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, allocatedblock);
        if (!value10) goto done31;
        freeblock(value10);
    done31:;
        store<U32>(arg5, 0, load<U32>(value13, 0));
        arg4 = load<U32>(frame, 16) + 4u;
        store<U32>(frame, 16, arg4);
        value13 = value13 + 4u;
        word0 = value13;
    } while (word0 != load<U32>(frame, 72));
    goto done10;
done17:;
    store<U64>(frame, 16, load<U64>(value7, 8));
    store<U64>(frame, 8, load<U64>(value7, 0));
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    arg4 = load<U32>(value7, 20);
    value6 = load<U32>(value7, 16);
    value8 = arg4 - value6;
    arg5 = sdiv<S32>(value8, 12u);
    if (arg4 != value6) {
        if (arg5 >= 357913942u) goto done12;
        arg4 = newblock(value8);
        store<U32>(frame, 24, arg4);
        store<U32>(frame, 28, arg4);
        store<U32>(frame, 32, (arg4 + (arg5 * 12u)));
        word0 = frame;
        word1 = load<U32>(value7, 20);
        value6 = load<U32>(value7, 16);
        arg5 = word1 - value6;
        word1 = arg5;
        if (S32(word1) > 0) {
            copydest = copymemory(arg4, value6, arg5);
            word1 = copydest + (udiv(arg5, 12u) * 12u);
            goto done40;
        }
        word1 = arg4;
    done40:;
        store<U32>(word0, 28, word1);
    }
    store<U32>(frame, 44, 0u);
    store<U64>(frame, 36, 0ull);
    arg4 = load<U32>(value7, 32);
    word0 = arg4;
    arg5 = load<U32>(value7, 28);
    word1 = arg5;
    if (word0 != word1) {
        arg5 = arg4 - arg5;
        word0 = arg5;
        if (S32(word0) < 0) goto done12;
        arg4 = newblock(arg5);
        store<U32>(frame, 36, arg4);
        store<U32>(frame, 40, arg4);
        store<U32>(frame, 44, (arg4 + (U32(S32(arg5) >> (3 & 31)) << 3)));
        word0 = frame;
        word1 = load<U32>(value7, 32);
        value6 = load<U32>(value7, 28);
        arg5 = word1 - value6;
        word1 = arg5;
        if (S32(word1) > 0) {
            word1 = copymemory(arg4, value6, arg5) + arg5;
            goto done42;
        }
        word1 = arg4;
    done42:;
        store<U32>(word0, 40, word1);
    }
    store<U64>(frame, 48, load<U64>(value7, 40));
    store<U8>(frame, 56, U32(load<U8>(value7, 48)));
    arg4 = load<U32>(value7, 40);
    word0 = arg4;
    word1 = 1u;
    word2 = value7;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg4 = load<U32>(frame, 48);
    word0 = arg4;
    word1 = 0u;
    word2 = frame + 8u;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    word0 = load<U32>(frame, 84);
    word0 = word0 + load<U32>(frame, 80);
    arg4 = load<U32>(frame, 72);
    value6 = load<U32>(frame, 68);
    word2 = (U32(S32((arg4 - value6)) >> (2 & 31)) * 78u) - 1u;
    if (word0 == U32(U32(arg4 == value6) ? 0u : word2)) {
        extendstateblocks((frame + 64u));
        value6 = load<U32>(frame, 68);
        word0 = load<U32>(frame, 72);
        goto done43;
    }
    word0 = arg4;
done43:;
    if (word0 == value6) {
        word0 = 0u;
        goto done44;
    }
    word1 = load<U32>(frame, 84);
    arg4 = word1 + load<U32>(frame, 80);
    arg5 = udiv(arg4, 78u);
    word0 = (load<U32>((value6 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
done44:;
    arg4 = word0;
    store<U64>(word0, 0, load<U64>(frame, 8));
    store<U64>(arg4, 8, load<U64>(frame, 16));
    store<U32>(arg4, 24, 0u);
    store<U64>(arg4, 16, 0ull);
    store<U32>(arg4, 16, load<U32>(frame, 24));
    store<U32>(arg4, 20, load<U32>(frame, 28));
    store<U32>(arg4, 24, load<U32>(frame, 32));
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(arg4, 36, 0u);
    store<U64>(arg4, 28, 0ull);
    store<U32>(arg4, 28, load<U32>(frame, 36));
    store<U32>(arg4, 32, load<U32>(frame, 40));
    store<U32>(arg4, 36, load<U32>(frame, 44));
    store<U32>(frame, 44, 0u);
    store<U64>(frame, 36, 0ull);
    store<U64>(arg4, 40, load<U64>(frame, 48));
    store<U8>(arg4, 48, U32(load<U8>(frame, 56)));
    value6 = load<U32>(frame, 84) + 1u;
    store<U32>(frame, 84, value6);
    goto done6;
done16:;
    word0 = load<U32>(frame, 68);
    word1 = load<U32>(frame, 84);
    arg4 = (word1 + load<U32>(frame, 80)) - 1u;
    arg5 = udiv(arg4, 78u);
    arg4 = (load<U32>((word0 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
    arg5 = load<U32>(arg4, 28);
    if (arg5) {
        store<U32>(arg4, 32, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(arg4, 16);
    if (arg5) {
        store<U32>(arg4, 20, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(frame, 84);
    store<U32>(frame, 84, (arg5 - 1u));
    arg4 = load<U32>(frame, 72);
    value6 = load<U32>(frame, 68);
    word1 = (U32(S32((arg4 - value6)) >> (2 & 31)) * 78u) - 1u;
    if (U32(U32(U32(U32(arg4 == value6) ? 0u : word1) - (arg5 + load<U32>(frame, 80))) + 1u) < 156u) goto done7;
    freeblock((load<U32>((arg4 - 4u), 0u)));
    store<U32>(frame, 72, (load<U32>(frame, 72) - 4u));
    goto done7;
branch14:;
    browserhooks413();
    __builtin_trap();
done13:;
    browserhooks413();
    __builtin_trap();
done12:;
    abortapp();
    __builtin_trap();
done11:;
    browserhooks413();
    __builtin_trap();
done10:;
    arg5 = load<U32>(frame, 64);
    store<U32>(frame, 64, load<U32>(frame, 8));
    value6 = load<U32>(frame, 12);
    store<U32>(frame, 68, value6);
    store<U32>(frame, 76, load<U32>(frame, 20));
    value8 = load<U32>(frame, 80);
    store<U32>(frame, 72, arg4);
    store<U32>(frame, 80, U32(U32((arg4 - value6) == 4u) ? 39u : (value8 + 78u)));
    if (!arg5) goto done9;
    freeblock(arg5);
done9:;
    value6 = load<U32>(frame, 80);
done8:;
    arg4 = load<U32>(frame, 68);
    arg5 = udiv(value6, 78u);
    value8 = arg4 + (arg5 << 2);
    value10 = load<U32>(value8, 0);
    word2 = load<U32>(frame, 72) == arg4;
    arg4 = word2 ? 0u : (value10 + (((arg5 * 4294967218u) + value6) * 52u));
    word0 = arg4;
    if (word0 == value10) {
        word0 = (load<U32>((value8 - 4u), 0u)) + 4056u;
        goto done47;
    }
    word0 = arg4;
done47:;
    arg4 = word0 - 52u;
    store<U64>(arg4, 0, load<U64>(value7, 0));
    store<U64>(arg4, 8, load<U64>(value7, 8));
    store<U32>(arg4, 24, 0u);
    store<U64>(arg4, 16, 0ull);
    store<U32>(arg4, 16, load<U32>(value7, 16));
    store<U32>(arg4, 20, load<U32>(value7, 20));
    store<U32>(arg4, 24, load<U32>(value7, 24));
    store<U32>(value7, 24, 0u);
    store<U64>(value7, 16, 0ull);
    store<U32>(arg4, 36, 0u);
    store<U64>(arg4, 28, 0ull);
    store<U32>(arg4, 28, load<U32>(value7, 28));
    store<U32>(arg4, 32, load<U32>(value7, 32));
    store<U32>(arg4, 36, load<U32>(value7, 36));
    store<U32>(value7, 36, 0u);
    store<U64>(value7, 28, 0ull);
    store<U8>(arg4, 48, U32(load<U8>(value7, 48)));
    store<U64>(arg4, 40, load<U64>(value7, 40));
    arg4 = load<U32>(frame, 84);
    store<U32>(frame, 84, (arg4 + 1u));
    arg5 = load<U32>(frame, 80) - 1u;
    store<U32>(frame, 80, arg5);
    word0 = load<U32>(frame, 68);
    arg4 = arg4 + arg5;
    arg5 = udiv(arg4, 78u);
    arg4 = (load<U32>((word0 + (arg5 << 2)), 0u)) + (((arg5 * 4294967218u) + arg4) * 52u);
    arg5 = load<U32>(arg4, 28);
    if (arg5) {
        store<U32>(arg4, 32, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(arg4, 16);
    if (arg5) {
        store<U32>(arg4, 20, arg5);
        freeblock(arg5);
    }
    arg5 = load<U32>(frame, 84);
    store<U32>(frame, 84, (arg5 - 1u));
    arg4 = load<U32>(frame, 72);
    value6 = load<U32>(frame, 68);
    word1 = (U32(S32((arg4 - value6)) >> (2 & 31)) * 78u) - 1u;
    if (U32(U32(U32(U32(arg4 == value6) ? 0u : word1) - (arg5 + load<U32>(frame, 80))) + 1u) < 156u) goto done7;
    freeblock((load<U32>((arg4 - 4u), 0u)));
    store<U32>(frame, 72, (load<U32>(frame, 72) - 4u));
done7:;
    value6 = load<U32>(frame, 84);
done6:;
    if (value6) goto repeat5;
    word0 = 0u;
    if (!value12) goto done2;
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg2, 8, 1u);
    store<U32>(arg2, 4, (arg1 + value9));
    store<U32>(arg2, 0, arg1);
    word0 = 1u;
done2:;
    arg2 = word0;
    clearstateblocks((frame + 64u));
    value6 = load<U32>(frame, 68);
    word0 = value6;
    arg1 = load<U32>(frame, 72);
    if (word0 == arg1) goto done50;
    do {
        freeblock(load<U32>(value6, 0));
        value6 = value6 + 4u;
        word0 = value6;
    } while (word0 != arg1);
    arg1 = load<U32>(frame, 72);
    word0 = arg1;
    arg3 = load<U32>(frame, 68);
    if (word0 == arg3) goto done50;
    store<U32>(frame, 72, (arg1 + ((((arg1 - arg3) - 4u) ^ 4294967295u) & 4294967292u)));
done50:;
    arg1 = load<U32>(frame, 64);
    if (arg1) {
        freeblock(arg1);
    }
    clientmem::popframe(frame, 96);
    return arg2;
}

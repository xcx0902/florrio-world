#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 371
void indirect371(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value3 = load<U32>(input, 24);
    if (!value3) goto done2;
    value2 = load<U32>(input, 20);
    value1 = value2;
    word0 = value1;
    if (value3 & 1u) {
        word0 = load<U32>(value2, 0);
        if (!(U32(load<U8>(word0, 8)) & 1u)) {
            value1 = load<U32>(value2, 0);
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value1 = value2 + 4u;
    }
    if ((value3 - 1u) & 1073741823u) {
        value2 = value2 + (value3 << 2);
        do {
            word0 = load<U32>(value1, 0);
            if (!(U32(load<U8>(word0, 8)) & 1u)) {
                value3 = load<U32>(value1, 0);
                word0 = value3;
                word1 = load<U32>(value3, 0);
                word1 = load<U32>(word1, 12);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            word0 = load<U32>(value1, 4);
            if (!(U32(load<U8>(word0, 8)) & 1u)) {
                value3 = load<U32>(value1, 4);
                word0 = value3;
                word1 = load<U32>(value3, 0);
                word1 = load<U32>(word1, 12);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value1 = value1 + 8u;
            word0 = value1;
        } while (word0 != value2);
    }
    value2 = load<U32>(input, 24);
    if (!value2) goto done2;
    value1 = load<U32>(input, 20);
    value3 = value1 + (value2 << 2);
    do {
        value2 = load<U32>(value1, 0);
        if (!value2) goto done10;
        value4 = load<U32>(value2, 4);
        store<U32>(value2, 4, (value4 - 1u));
        if (value4 != 1u) goto done10;
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done10:;
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 < value3);
done2:;
    if (!(U32(load<U8>(input, 28)) & 1u)) goto done11;
    value1 = load<U32>(input, 20);
    if (!value1) goto done11;
    freeblock(value1);
done11:;
    input = load<U32>(input, 8);
    if (input) {
        freeblock(input);
    }
}

// 原函式 384
U32 indirect384(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    word0 = browserhooks398((input + 884u));
    value1 = load<U32>(input, 848);
    store<U32>(input, 848, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 816}.release();
    textview{input, 764}.release();
    textview{input, 704}.release();
    value2 = load<U32>(input, 672);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 680);
        value3 = load<U32>(input, 676);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 680);
            goto done7;
        }
        store<U32>(value2, 4, value1);
    done7:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 680, 0u);
        store<U64>(input, 672, 0ull);
    }
    word0 = owners370((input + 8u));
    return input;
}

// 原函式 410
void indirect410(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, scratch5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0, word1;
    U32 word2, word3, word6, word7, word4;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, real1, real2;
    F32 magnitude;
    F32 magnitude2;
    F32 real0, real3;
    F32 rootvalue;
    F32 maximum;
    F64 value34 = 0, value35 = 0, decimal0, decimal1;
    U64 value36 = 0, value37 = 0, value38 = 0, value39 = 0, wide1, wide0;
    U64 wide2;
    frame = clientmem::pushframe(592);
    store<U8>(frame, 446, 0u);
    store<U32>(frame, 416, (frame + 352u));
    value10 = frame + 340u;
    store<U32>(value10, 0, (frame + 308u));
    store<U64>(frame, 420, 137438953472ull);
    store<U64>(frame, 344, 274877906944ull);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 440, 4294967295u);
    store<U16>(frame, 428, 0u);
    store<U64>(frame, 300, 274877906944ull);
    store<U64>(frame, 432, 4ull);
    store<U32>(frame, 296, (frame + 40u));
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    if (!arg2) goto branch4;
    value11 = frame + 296u;
    value17 = (frame + 16u) | 8u;
    value4 = arg2;
repeat5:;
    value3 = value4;
    value4 = value3 + 1u;
    value7 = load<S8>(value3, 0);
    word0 = value7;
    if ((word0 - 1u) < 32u) goto repeat5;
    if (!value7) goto branch21;
    if ((value7 - 48u) < 10u) goto done25;
    switch (((value7 & 255u) - 43u)) {
        case 0: goto done25;
        case 1: goto done24;
        case 2: goto done25;
        case 3: goto done25;
        default: goto done23;
    }
done25:;
    value4 = value13 & 255u;
    word0 = value4;
    if (word0 != 90u) {
        word0 = value13;
        if (value4) goto done22;
    }
    store<U8>(frame, 552, 0u);
    store<U8>(frame, 544, 0u);
    word0 = 1u;
    goto done3;
done24:;
repeat27:;
    value4 = value3;
    value3 = value4 + 1u;
    value6 = load<S8>(value4, 0);
    scratch5 = value6 - 1u;
    if (value6 == 44u) goto repeat27;
    if (scratch5 < 32u) goto repeat27;
    value3 = value4;
    word0 = value13;
    goto done22;
done23:;
    value15 = value7 - 97u;
repeat28:;
    value3 = value4;
    value4 = value3 + 1u;
    value6 = load<S8>(value3, 0);
    scratch5 = value6 - 1u;
    if (value6 == 44u) goto repeat28;
    if (scratch5 < 32u) goto repeat28;
    value12 = value15 < 26u;
    word0 = value12 ? (value7 - 32u) : value7;
done22:;
    value15 = word0;
    scratch5 = frame + 16u;
    value9 = 4u;
    value7 = 6u;
    value8 = 2u;
    value6 = value17;
    switch ((U32(S32((value15 << 24)) >> (24 & 31)) - 65u)) {
        case 0: goto done19;
        case 1: goto done29;
        case 2: goto done14;
        case 3: goto done29;
        case 4: goto done29;
        case 5: goto done29;
        case 6: goto done29;
        case 7: goto done10;
        case 8: goto done29;
        case 9: goto done29;
        case 10: goto done29;
        case 11: goto done9;
        case 12: goto done30;
        case 13: goto done29;
        case 14: goto done29;
        case 15: goto done29;
        case 16: goto done17;
        case 17: goto done29;
        case 18: goto done15;
        case 19: goto done18;
        case 20: goto done29;
        case 21: goto done12;
        case 22: goto done29;
        case 23: goto done29;
        case 24: goto done29;
        case 25: goto done20;
        default: goto done29;
    }
done30:;
repeat31:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat31;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done33;
    }
    if (scratch5) {
        store<F32>(scratch5, 0, F32(value34));
    }
    --value8;
    word0 = value8;
    if (!word0) goto done33;
    if (!value3) goto done33;
repeat36:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done37;
    switch ((value4 - 44u)) {
        case 0: goto done37;
        case 1: goto done32;
        case 2: goto done32;
        case 3: goto done32;
        case 4: goto done32;
        case 5: goto done32;
        case 6: goto done32;
        case 7: goto done32;
        case 8: goto done32;
        case 9: goto done32;
        case 10: goto done32;
        case 11: goto done32;
        case 12: goto done32;
        case 13: goto done32;
        case 14: goto done32;
        case 15: goto done37;
        default: goto done32;
    }
done37:;
    ++value3;
    goto repeat36;
done33:;
    if (value12) {
        store<F32>(frame, 16, (value19 + load<F32>(frame, 16)));
        store<F32>(frame, 20, (value21 + load<F32>(frame, 20)));
    }
    value36 = load<U64>(frame, 16);
    store<U64>(frame, 544, value36);
    value4 = load<U32>(frame, 344);
    word0 = value4;
    if (!word0) goto done40;
    word0 = (value4 + load<U32>(frame, 340)) - 1u;
    if (load<U8>(word0, 0)) goto done40;
    value4 = load<U32>(frame, 300);
    word0 = value4;
    if (!word0) goto done2;
    store<U64>(((load<U32>(frame, 296) + (value4 << 3)) - 8u), 0u, value36);
    goto done39;
done40:;
    store<U32>(frame, 440, load<U32>(frame, 300));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 0u);
    browserhooks380(value10, (frame + 472u));
    if (((U32(load<U8>(frame, 444)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 444, 0u);
    }
    store<U32>(frame, 432, 4u);
done39:;
    value39 = load<U64>(frame, 16);
    value20 = load<F32>(frame, 20);
    value19 = load<F32>(frame, 16);
    word0 = 76u;
    goto done7;
done32:;
    scratch5 = scratch5 ? (scratch5 + 4u) : 0u;
    goto repeat31;
done29:;
    store<U8>(frame, 552, 0u);
    store<U8>(frame, 544, 0u);
    word0 = 1u;
    goto done3;
branch21:;
    owners471((frame + 472u), (frame + 40u), 0u);
    store<U8>(frame, 444, 0u);
    store<U32>(frame, 440, 4294967295u);
    store<U16>(frame, 428, 0u);
    store<U32>(frame, 420, 0u);
    store<U32>(frame, 344, 0u);
    store<U32>(frame, 300, 0u);
    store<U64>(frame, 432, 4ull);
    store<U8>(frame, 552, 1u);
    store<U32>(frame, 544, load<U32>(frame, 472));
    store<U16>(frame, 548, U32(load<U16>(frame, 476)));
    word0 = 0u;
    goto done3;
done20:;
    value4 = load<U32>(frame, 344);
    word0 = value4;
    if (!word0) goto done42;
    word0 = (value4 + load<U32>(frame, 340)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done42;
    recordwriters387((frame + 40u));
    store<U8>(frame, 544, 5u);
    browserhooks380(value10, (frame + 544u));
done42:;
    value19 = __builtin_bit_cast(F32, U32(value39));
    value20 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
    real0 = value20;
    goto done11;
done19:;
    scratch5 = frame + 8u;
    value4 = value3;
repeat43:;
    value3 = value4;
    value4 = value3 + 1u;
    if ((U32(load<S8>(value3, 0)) - 1u) < 32u) goto repeat43;
    value34 = recordreaders667(value3, (frame + 544u));
    value4 = load<U32>(frame, 544);
    word0 = value4;
    if (word0 == value3) {
        value3 = 0u;
        goto done8;
    }
    if (scratch5) {
        store<F32>(scratch5, 0, F32(value34));
    }
    --value8;
    word0 = value8;
    if (!word0) goto done46;
    if (!value4) goto done46;
repeat47:;
    value3 = load<S8>(value4, 0);
    word0 = value3;
    if ((word0 - 1u) < 32u) goto done49;
    switch ((value3 - 44u)) {
        case 0: goto done49;
        case 1: goto done48;
        case 2: goto done48;
        case 3: goto done48;
        case 4: goto done48;
        case 5: goto done48;
        case 6: goto done48;
        case 7: goto done48;
        case 8: goto done48;
        case 9: goto done48;
        case 10: goto done48;
        case 11: goto done48;
        case 12: goto done48;
        case 13: goto done48;
        case 14: goto done48;
        case 15: goto done49;
        default: goto done48;
    }
done49:;
    ++value4;
    goto repeat47;
done48:;
    scratch5 = scratch5 ? (scratch5 + 4u) : 0u;
    goto repeat43;
done46:;
    value3 = 0u;
    if (!value4) goto done8;
repeat50:;
    scratch5 = value4;
    value4 = scratch5 + 1u;
    value7 = load<S8>(scratch5, 0);
    value6 = value7 - 1u;
    if (value7 == 44u) goto repeat50;
    if (value6 < 32u) goto repeat50;
    do {
        value4 = scratch5;
        scratch5 = value4 + 1u;
    } while ((U32(load<S8>(value4, 0)) - 1u) < 32u);
    value35 = recordreaders667(value4, (frame + 544u));
    scratch5 = load<U32>(frame, 544);
    word1 = scratch5;
    if (value4 == word1) goto done8;
    if (!scratch5) goto done8;
repeat52:;
    value4 = scratch5;
    scratch5 = value4 + 1u;
    value7 = load<S8>(value4, 0);
    value6 = value7 - 1u;
    if (value7 == 44u) goto repeat52;
    if (value6 < 32u) goto repeat52;
repeat53:;
    scratch5 = value4;
    value4 = scratch5 + 1u;
    value14 = load<U8>(scratch5, 0);
    value6 = U32(S32((value14 << 24)) >> (24 & 31)) - 1u;
    if (value14 == 44u) goto repeat53;
    if (value6 < 32u) goto repeat53;
    if ((value14 & 254u) != 48u) goto done8;
repeat54:;
    value7 = load<S8>(scratch5, 1);
    value4 = value7 - 1u;
    value6 = scratch5 + 1u;
    scratch5 = value6;
    word0 = scratch5;
    if (value7 == 44u) goto repeat54;
    scratch5 = value6;
    if (value4 < 32u) goto repeat54;
repeat55:;
    value4 = value6;
    value6 = value4 + 1u;
    value8 = load<U8>(value4, 0);
    scratch5 = U32(S32((value8 << 24)) >> (24 & 31)) - 1u;
    if (value8 == 44u) goto repeat55;
    if (scratch5 < 32u) goto repeat55;
    if ((value8 & 254u) != 48u) goto done8;
repeat56:;
    value7 = load<S8>(value4, 1);
    value6 = value7 - 1u;
    scratch5 = value4 + 1u;
    value4 = scratch5;
    word0 = value4;
    if (value7 == 44u) goto repeat56;
    value4 = scratch5;
    if (value6 < 32u) goto repeat56;
repeat57:;
    value4 = scratch5;
    scratch5 = value4 + 1u;
    value7 = load<S8>(value4, 0);
    value6 = value7 - 1u;
    if (value7 == 44u) goto repeat57;
    if (value6 < 32u) goto repeat57;
    value9 = 2u;
    value6 = frame + 16u;
repeat58:;
    scratch5 = value4;
    value4 = scratch5 + 1u;
    if ((U32(load<S8>(scratch5, 0)) - 1u) < 32u) goto repeat58;
    value34 = recordreaders667(scratch5, (frame + 544u));
    value4 = load<U32>(frame, 544);
    word0 = value4;
    if (word0 == scratch5) {
        value4 = 0u;
        goto done59;
    }
    if (value6) {
        store<F32>(value6, 0, F32(value34));
    }
    --value9;
    word0 = value9;
    if (!word0) goto done59;
    if (!value4) goto done59;
repeat62:;
    scratch5 = load<S8>(value4, 0);
    word0 = scratch5;
    if ((word0 - 1u) < 32u) goto done64;
    switch ((scratch5 - 44u)) {
        case 0: goto done64;
        case 1: goto done63;
        case 2: goto done63;
        case 3: goto done63;
        case 4: goto done63;
        case 5: goto done63;
        case 6: goto done63;
        case 7: goto done63;
        case 8: goto done63;
        case 9: goto done63;
        case 10: goto done63;
        case 11: goto done63;
        case 12: goto done63;
        case 13: goto done63;
        case 14: goto done63;
        case 15: goto done64;
        default: goto done63;
    }
done64:;
    ++value4;
    goto repeat62;
done63:;
    value6 = value6 ? (value6 + 4u) : 0u;
    goto repeat58;
done59:;
    if (value12) {
        store<F32>(frame, 16, (value19 + load<F32>(frame, 16)));
        store<F32>(frame, 20, (value20 + load<F32>(frame, 20)));
    }
    if (!value4) goto done8;
    value38 = load<U64>(frame, 8);
    value37 = load<U64>(frame, 16);
    recordwriters387((frame + 40u));
    value3 = load<U32>(frame, 300);
    word0 = value3;
    if (!word0) goto done2;
    value33 = F32(value35);
    word1 = (load<U32>(frame, 296) + (value3 << 3)) - 8u;
    value36 = load<U64>(word1, 0);
    store<U64>(frame, 512, value36);
    store<U64>(frame, 520, value37);
    value24 = __builtin_bit_cast(F32, U32(value38));
    if (value24 != 0.0f) {
        value25 = __builtin_bit_cast(F32, (U32((value38 >> (32ull & 63)))));
        if (value25 != 0.0f) goto done67;
    }
    store<U64>(frame, 544, value37);
    recordwriters387((frame + 40u));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 1u);
    browserhooks380(value10, (frame + 472u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    goto done66;
done67:;
    value18 = __builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))));
    value29 = __builtin_bit_cast(F32, (U32((value37 >> (32ull & 63)))));
    value19 = __builtin_bit_cast(F32, U32(value36));
    real0 = value19;
    value30 = __builtin_bit_cast(F32, U32(value37));
    if (real0 != value30) goto done69;
    if (value18 != value29) goto done69;
    store<U64>(frame, 544, value37);
    recordwriters387((frame + 40u));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 1u);
    browserhooks380(value10, (frame + 472u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    goto done66;
done69:;
    store<U64>(frame, 476, 0ull);
    store<U32>(frame, 484, 0u);
    store<U64>(frame, 500, 4575657221408423936ull);
    store<U64>(frame, 492, 0ull);
    magnitude = __builtin_fabsf(value24);
    value21 = (value19 - value30) * 0.5f;
    value20 = value33 * -0.01745329238474369f;
    value19 = cosinef(value20);
    word6 = __builtin_fabsf(value19) <= 1.52587890625e-05f;
    value22 = word6 ? 0.0f : value19;
    value18 = (value18 - value29) * 0.5f;
    value19 = sinef(value20);
    word7 = __builtin_fabsf(value19) <= 1.52587890625e-05f;
    value20 = word7 ? 0.0f : value19;
    value19 = ((value21 * value22) - (value18 * value20)) + 0.0f;
    real3 = (value19 * value19) / (value24 * value24);
    value19 = ((value21 * value20) + (value18 * value22)) + 0.0f;
    value19 = real3 + ((value19 * value19) / (value25 * value25));
    rootvalue = __builtin_sqrtf(value19);
    value19 = U32(value19 > 1.0f) ? rootvalue : 1.0f;
    value26 = magnitude * value19;
    value18 = 1.0f / value26;
    store<F32>(frame, 472, value18);
    value27 = __builtin_fabsf(value25) * value19;
    value19 = 1.0f / value27;
    store<F32>(frame, 488, value19);
    value3 = U32(value18 == 0.0f) ? 0u : U32(U32(value19 != 0.0f) << 4);
    word1 = value3;
    value3 = value3 | 2u;
    value3 = U32(value18 == 1.0f) ? U32(U32(value19 == 1.0f) ? word1 : value3) : value3;
    store<U32>(frame, 508, value3);
    store<F32>(frame, 560, value22);
    store<F32>(frame, 556, value20);
    store<U32>(frame, 552, 0u);
    store<F32>(frame, 544, value22);
    store<U64>(frame, 572, 4575657221408423936ull);
    store<U64>(frame, 564, 0ull);
    value19 = -value20;
    store<F32>(frame, 548, value19);
    scratch5 = __builtin_bit_cast(U32, value22);
    value7 = U32(U32(S32(scratch5) < 0) ? (0u - (scratch5 & 2147483647u)) : scratch5);
    word0 = frame;
    scratch5 = __builtin_bit_cast(U32, value20);
    value6 = U32(S32(scratch5) < 0) ? (0u - (scratch5 & 2147483647u)) : scratch5;
    word1 = value6;
    scratch5 = __builtin_bit_cast(U32, value19);
    scratch5 = U32(S32(scratch5) < 0) ? (0u - (scratch5 & 2147483647u)) : scratch5;
    word2 = scratch5;
    if (word1 | word2) {
        word1 = scratch5 ? (value6 ? (value7 ? 6u : 22u) : 6u) : 6u;
        goto done70;
    }
    word1 = U32(U32(value7 != 1065353216u) << 1) | U32(U32(value7 != 0u) << 4);
done70:;
    scratch5 = word1;
    store<U32>(word0, 580, word1);
    if (scratch5 & 15u) {
        value3 = frame + 472u;
        recordwriters1570(value3, value3, (frame + 544u));
        value3 = load<U32>(frame, 508);
    }
    if (value3 & 128u) {
        value3 = 15u;
        if (load<F32>(frame, 496) != 0.0f) goto done74;
        if (load<F32>(frame, 500) != 0.0f) goto done74;
        if (load<F32>(frame, 504) != 1.0f) goto done74;
        value3 = load<U32>(frame, 488);
        value9 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3);
        value3 = load<U32>(frame, 472);
        value7 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3);
        word0 = load<F32>(frame, 480) != 0.0f;
        value6 = U32(word0 | U32(load<F32>(frame, 492) != 0.0f));
        value3 = load<U32>(frame, 484);
        scratch5 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
        word0 = scratch5;
        value3 = load<U32>(frame, 476);
        value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
        word1 = value3;
        if (word0 | word1) {
            value3 = ((value3 ? (scratch5 ? (U32(!(value7 | value9)) << 4) : 0u) : 0u) | value6) | 6u;
            goto done74;
        }
        value3 = value6 | 2u;
        word0 = U32(value7 == 1065353216u) ? U32(U32(value9 == 1065353216u) ? value6 : value3) : value3;
        value3 = U32(word0 | U32(value7 ? U32(U32(value9 != 0u) << 4) : 0u));
    done74:;
        store<U32>(frame, 508, value3);
    }
    word0 = frame + 472u;
    word1 = frame + 544u;
    word2 = frame + 512u;
    word3 = 2u;
    word4 = load<U32>((((value3 & 15u) << 2) + 4559888u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    value18 = load<F32>(frame, 556);
    real1 = value18;
    value28 = load<F32>(frame, 548);
    real2 = (value18 + value28) * 0.5f;
    value20 = load<F32>(frame, 552);
    value22 = load<F32>(frame, 544);
    value19 = value20 - value22;
    real3 = value19;
    value18 = value18 - value28;
    maximum = __builtin_wasm_max_f32(((1.0f / ((value19 * value19) + (value18 * value18))) + -0.25f), 0.0f);
    value19 = __builtin_sqrtf(maximum);
    value3 = value8 == 48u;
    value19 = U32(value3 ^ U32(value14 == 48u)) ? value19 : (-value19);
    value24 = real2 + (real3 * value19);
    value21 = real1 - value24;
    store<F32>(frame, 556, value21);
    value25 = ((value22 + value20) * 0.5f) - (value18 * value19);
    value20 = value20 - value25;
    store<F32>(frame, 552, value20);
    value18 = value28 - value24;
    store<F32>(frame, 548, value18);
    value19 = value22 - value25;
    store<F32>(frame, 544, value19);
    value19 = recordreaders651(value18, value19);
    value18 = recordreaders651(value21, value20) - value19;
    if (value3) goto done77;
    if (!U32(value18 < 0.0f)) goto done77;
    real0 = value18 + 6.2831854820251465f;
    goto done76;
done77:;
    real0 = value3 ? (U32(value18 > 0.0f) ? (value18 + -6.2831854820251465f) : value18) : value18;
done76:;
    value21 = real0;
    if (__builtin_fabsf(real0) < 3.141592742395005e-06f) {
        store<U64>(frame, 448, value37);
        recordwriters387((frame + 40u));
        browserhooks395(value11, (frame + 448u));
        store<U8>(frame, 543, 1u);
        browserhooks380(value10, (frame + 543u));
        store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
        goto done66;
    }
    store<U32>(frame, 500, 0u);
    store<U32>(frame, 480, 0u);
    store<U64>(frame, 504, 825699074048ull);
    store<U64>(frame, 492, 0ull);
    value20 = value33 * 0.01745329238474369f;
    value18 = cosinef(value20);
    word3 = __builtin_fabsf(value18) <= 1.52587890625e-05f;
    value22 = word3 ? 0.0f : value18;
    store<F32>(frame, 488, value22);
    value18 = sinef(value20);
    word3 = __builtin_fabsf(value18) <= 1.52587890625e-05f;
    value20 = word3 ? 0.0f : value18;
    store<F32>(frame, 484, value20);
    store<F32>(frame, 472, value22);
    value18 = -value20;
    store<F32>(frame, 476, value18);
    if (U32(value26 == 1.0f) & U32(value27 == 1.0f)) goto done79;
    store<F32>(frame, 496, (value26 * 0.0f));
    store<F32>(frame, 484, (value20 * value26));
    store<F32>(frame, 500, (value27 * 0.0f));
    value20 = value22 * value27;
    store<F32>(frame, 488, value20);
    store<F32>(frame, 476, (value27 * value18));
    value18 = value22 * value26;
    store<F32>(frame, 472, value18);
    if (U32(value18 == 1.0f) & U32(value20 == 1.0f)) goto done79;
    store<U32>(frame, 508, 194u);
done79:;
    real0 = value21;
    magnitude2 = __builtin_fabsf((value21 / 2.094395160675049f));
    value18 = __builtin_ceilf(magnitude2);
    value18 = U32(value18 < 2147483520.0f) ? value18 : 2147483520.0f;
    value18 = U32(value18 > -2147483520.0f) ? value18 : -2147483520.0f;
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done80;
    }
    word1 = 2147483648u;
done80:;
    value9 = word1;
    value28 = real0 / F32(S32(word1));
    value18 = value28 * 0.5f;
    scratch5 = clientmem::pushframe(16);
    value3 = __builtin_bit_cast(U32, value18);
    value6 = value3 & 2147483647u;
    word0 = value6;
    if (word0 <= 1061752794u) {
        if (value6 < 964689920u) goto done82;
        value18 = values924(F64(value18), 0u);
        goto done82;
    }
    if (value6 <= 1081824209u) {
        value34 = F64(value18);
        if (value6 <= 1075235811u) {
            value18 = values924(((U32(S32(value3) < 0) ? 1.5707963267948966 : -1.5707963267948966) + value34), 1u);
            goto done82;
        }
        value18 = values924(((U32(S32(value3) < 0) ? 3.141592653589793 : -3.141592653589793) + value34), 0u);
        goto done82;
    }
    if (value6 <= 1088565717u) {
        value34 = F64(value18);
        if (value6 <= 1085271519u) {
            value18 = values924(((U32(S32(value3) < 0) ? 4.71238898038469 : -4.71238898038469) + value34), 1u);
            goto done82;
        }
        value18 = values924(((U32(S32(value3) < 0) ? 6.283185307179586 : -6.283185307179586) + value34), 0u);
        goto done82;
    }
    if (value6 >= 2139095040u) {
        value18 = value18 - value18;
        goto done82;
    }
    value3 = recordwriters1331(value18, (scratch5 + 8u));
    decimal0 = load<F64>(scratch5, 8);
    value18 = values924(decimal0, (value3 & 1u));
done82:;
    clientmem::popframe(scratch5, 16);
    value22 = value18;
    value18 = value22 - value22;
    real0 = value18;
    if (real0 != value18) goto done66;
    value18 = cosinef(value28);
    scratch5 = 0u;
    word0 = 0u;
    real1 = 1.5707963705062866f - __builtin_fabsf(value28);
    if (!U32(__builtin_fabsf(real1) <= 0.000244140625f)) goto done89;
    word0 = 0u;
    if (__builtin_floorf(value26) != value26) goto done89;
    word0 = 0u;
    if (__builtin_floorf(value27) != value27) goto done89;
    word0 = 0u;
    if (__builtin_floorf(value30) != value30) goto done89;
    word0 = __builtin_floorf(value29) == value29;
done89:;
    value7 = word0;
    if (S32(value9) > 0) {
        value21 = __builtin_sqrtf(((value18 * 0.5f) + 0.5f));
        do {
            value19 = value28 + value19;
            value18 = sinef(value19);
            word4 = __builtin_fabsf(value18) <= 1.52587890625e-05f;
            value20 = word4 ? 0.0f : value18;
            store<F32>(frame, 556, (value24 + value20));
            value18 = cosinef(value19);
            word4 = __builtin_fabsf(value18) <= 1.52587890625e-05f;
            value18 = word4 ? 0.0f : value18;
            store<F32>(frame, 552, (value25 + value18));
            value36 = load<U64>(frame, 552);
            store<F32>(frame, 544, ((value22 * value20) + __builtin_bit_cast(F32, U32(value36))));
            store<F32>(frame, 548, ((__builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))))) - (value22 * value18)));
            value3 = load<U32>(frame, 508);
            word0 = value3;
            if (word0 & 128u) {
                value3 = 15u;
                if (load<F32>(frame, 496) != 0.0f) goto done93;
                if (load<F32>(frame, 500) != 0.0f) goto done93;
                if (load<F32>(frame, 504) != 1.0f) goto done93;
                value3 = load<U32>(frame, 488);
                value16 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3);
                value3 = load<U32>(frame, 472);
                value14 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3);
                word0 = load<F32>(frame, 480) != 0.0f;
                value8 = U32(word0 | U32(load<F32>(frame, 492) != 0.0f));
                value3 = load<U32>(frame, 484);
                value6 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
                word0 = value6;
                value3 = load<U32>(frame, 476);
                value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
                word1 = value3;
                if (word0 | word1) {
                    value3 = ((value3 ? (value6 ? (U32(!(value14 | value16)) << 4) : 0u) : 0u) | value8) | 6u;
                    goto done93;
                }
                value3 = value8 | 2u;
                word0 = U32(value14 == 1065353216u) ? U32(U32(value16 == 1065353216u) ? value8 : value3) : value3;
                value3 = U32(word0 | U32(value14 ? U32(U32(value16 != 0u) << 4) : 0u));
            done93:;
                store<U32>(frame, 508, value3);
            }
            word0 = frame + 472u;
            word1 = frame + 448u;
            word2 = frame + 544u;
            word3 = 2u;
            word4 = load<U32>((((value3 & 15u) << 2) + 4559888u), 0u);
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
            if (value7) {
                decimal1 = F64(load<F32>(frame, 448)) + 0.5;
                store<F32>(frame, 448, F32(__builtin_floor(decimal1)));
                decimal1 = F64(load<F32>(frame, 452)) + 0.5;
                store<F32>(frame, 452, F32(__builtin_floor(decimal1)));
                decimal1 = F64(load<F32>(frame, 456)) + 0.5;
                store<F32>(frame, 456, F32(__builtin_floor(decimal1)));
                decimal1 = F64(load<F32>(frame, 460)) + 0.5;
                store<F32>(frame, 460, F32(__builtin_floor(decimal1)));
            }
            wide1 = load<U64>(frame, 448);
            wide2 = load<U64>(frame, 456);
            word0 = browserhooks642((frame + 40u), wide1, wide2, value21);
            ++scratch5;
            word0 = scratch5;
        } while (word0 != value9);
    }
    value3 = load<U32>(frame, 300);
    word0 = value3;
    if (!word0) goto done2;
    store<U64>(((load<U32>(frame, 296) + (value3 << 3)) - 8u), 0u, value37);
done66:;
    value3 = load<U32>(frame, 300);
    word0 = value3;
    if (!word0) goto done2;
    value3 = (load<U32>(frame, 296) + (value3 << 3)) - 8u;
    value20 = load<F32>(value3, 4);
    value19 = load<F32>(value3, 0);
    value36 = load<U64>(value3, 0);
    value18 = __builtin_bit_cast(F32, U32(value36));
    value21 = __builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))));
    value3 = value4;
    goto done8;
done18:;
repeat96:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat96;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done98;
    }
    if (value6) {
        store<F32>(value6, 0, F32(value34));
    }
    --value8;
    word0 = value8;
    if (!word0) goto done98;
    if (!value3) goto done98;
repeat101:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done102;
    switch ((value4 - 44u)) {
        case 0: goto done102;
        case 1: goto done97;
        case 2: goto done97;
        case 3: goto done97;
        case 4: goto done97;
        case 5: goto done97;
        case 6: goto done97;
        case 7: goto done97;
        case 8: goto done97;
        case 9: goto done97;
        case 10: goto done97;
        case 11: goto done97;
        case 12: goto done97;
        case 13: goto done97;
        case 14: goto done97;
        case 15: goto done102;
        default: goto done97;
    }
done102:;
    ++value3;
    goto repeat101;
done98:;
    if (value12) {
        store<F32>(frame, 24, (value18 + load<F32>(frame, 24)));
        store<F32>(frame, 28, (value21 + load<F32>(frame, 28)));
    }
    wide1 = U64(U32(__builtin_bit_cast(U32, value19)));
    store<U64>(frame, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value20))) << (32ull & 63))));
    switch (((value13 & 255u) - 81u)) {
        case 0: goto done104;
        case 1: goto done16;
        case 2: goto done16;
        case 3: goto done104;
        default: goto done16;
    }
done104:;
    store<F32>(frame, 20, (value20 - (value31 - value20)));
    store<F32>(frame, 16, (value19 - (value32 - value19)));
    goto done16;
done97:;
    value6 = value6 ? (value6 + 4u) : 0u;
    goto repeat96;
done17:;
repeat105:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat105;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done107;
    }
    if (scratch5) {
        store<F32>(scratch5, 0, F32(value34));
    }
    --value9;
    word0 = value9;
    if (!word0) goto done107;
    if (!value3) goto done107;
repeat110:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done111;
    switch ((value4 - 44u)) {
        case 0: goto done111;
        case 1: goto done106;
        case 2: goto done106;
        case 3: goto done106;
        case 4: goto done106;
        case 5: goto done106;
        case 6: goto done106;
        case 7: goto done106;
        case 8: goto done106;
        case 9: goto done106;
        case 10: goto done106;
        case 11: goto done106;
        case 12: goto done106;
        case 13: goto done106;
        case 14: goto done106;
        case 15: goto done111;
        default: goto done106;
    }
done111:;
    ++value3;
    goto repeat110;
done107:;
    if (!value12) goto done16;
    store<F32>(frame, 16, (value19 + load<F32>(frame, 16)));
    store<F32>(frame, 20, (value21 + load<F32>(frame, 20)));
    store<F32>(frame, 24, (value19 + load<F32>(frame, 24)));
    store<F32>(frame, 28, (value21 + load<F32>(frame, 28)));
    goto done16;
done106:;
    scratch5 = scratch5 ? (scratch5 + 4u) : 0u;
    goto repeat105;
done16:;
    value38 = load<U64>(frame, 16);
    value36 = load<U64>(frame, 24);
    recordwriters387((frame + 40u));
    value4 = browserhooks421(value11, 2u);
    store<U64>(value4, 8, value36);
    store<U64>(value4, 0, value38);
    store<U8>(frame, 544, 2u);
    browserhooks380(value10, (frame + 544u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 2u));
    value36 = load<U64>(frame, 24);
    value21 = __builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))));
    value18 = __builtin_bit_cast(F32, U32(value36));
    value20 = load<F32>(frame, 28);
    value19 = load<F32>(frame, 24);
    value31 = load<F32>(frame, 20);
    value32 = load<F32>(frame, 16);
    goto done8;
done15:;
repeat112:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat112;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done114;
    }
    if (value6) {
        store<F32>(value6, 0, F32(value34));
    }
    --value9;
    word0 = value9;
    if (!word0) goto done114;
    if (!value3) goto done114;
repeat117:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done118;
    switch ((value4 - 44u)) {
        case 0: goto done118;
        case 1: goto done113;
        case 2: goto done113;
        case 3: goto done113;
        case 4: goto done113;
        case 5: goto done113;
        case 6: goto done113;
        case 7: goto done113;
        case 8: goto done113;
        case 9: goto done113;
        case 10: goto done113;
        case 11: goto done113;
        case 12: goto done113;
        case 13: goto done113;
        case 14: goto done113;
        case 15: goto done118;
        default: goto done113;
    }
done118:;
    ++value3;
    goto repeat117;
done114:;
    if (value12) {
        store<F32>(frame, 24, (value19 + load<F32>(frame, 24)));
        store<F32>(frame, 28, (value21 + load<F32>(frame, 28)));
        store<F32>(frame, 32, (value19 + load<F32>(frame, 32)));
        store<F32>(frame, 36, (value21 + load<F32>(frame, 36)));
    }
    wide1 = U64(U32(__builtin_bit_cast(U32, value19)));
    store<U64>(frame, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value20))) << (32ull & 63))));
    if ((value13 & 239u) != 67u) goto done13;
    store<F32>(frame, 20, (value20 - (value31 - value20)));
    store<F32>(frame, 16, (value19 - (value32 - value19)));
    goto done13;
done113:;
    value6 = value6 ? (value6 + 4u) : 0u;
    goto repeat112;
done14:;
repeat120:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat120;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done122;
    }
    if (scratch5) {
        store<F32>(scratch5, 0, F32(value34));
    }
    --value7;
    word0 = value7;
    if (!word0) goto done122;
    if (!value3) goto done122;
repeat125:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done126;
    switch ((value4 - 44u)) {
        case 0: goto done126;
        case 1: goto done121;
        case 2: goto done121;
        case 3: goto done121;
        case 4: goto done121;
        case 5: goto done121;
        case 6: goto done121;
        case 7: goto done121;
        case 8: goto done121;
        case 9: goto done121;
        case 10: goto done121;
        case 11: goto done121;
        case 12: goto done121;
        case 13: goto done121;
        case 14: goto done121;
        case 15: goto done126;
        default: goto done121;
    }
done126:;
    ++value3;
    goto repeat125;
done122:;
    if (!value12) goto done13;
    store<F32>(frame, 16, (value19 + load<F32>(frame, 16)));
    store<F32>(frame, 20, (value21 + load<F32>(frame, 20)));
    store<F32>(frame, 24, (value19 + load<F32>(frame, 24)));
    store<F32>(frame, 28, (value21 + load<F32>(frame, 28)));
    store<F32>(frame, 32, (value19 + load<F32>(frame, 32)));
    store<F32>(frame, 36, (value21 + load<F32>(frame, 36)));
    goto done13;
done121:;
    scratch5 = scratch5 ? (scratch5 + 4u) : 0u;
    goto repeat120;
done13:;
    value37 = load<U64>(frame, 16);
    value38 = load<U64>(frame, 24);
    value36 = load<U64>(frame, 32);
    recordwriters387((frame + 40u));
    value4 = browserhooks421(value11, 3u);
    store<U64>(value4, 16, value36);
    store<U64>(value4, 8, value38);
    store<U64>(value4, 0, value37);
    store<U8>(frame, 544, 4u);
    browserhooks380(value10, (frame + 544u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 8u));
    value36 = load<U64>(frame, 32);
    value21 = __builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))));
    value18 = __builtin_bit_cast(F32, U32(value36));
    value20 = load<F32>(frame, 36);
    value19 = load<F32>(frame, 32);
    value31 = load<F32>(frame, 28);
    value32 = load<F32>(frame, 24);
    goto done8;
done12:;
    do {
        value4 = value3;
        value3 = value4 + 1u;
    } while ((U32(load<S8>(value4, 0)) - 1u) < 32u);
    value34 = recordreaders667(value4, (frame + 544u));
    scratch5 = load<U32>(frame, 544);
    word0 = scratch5;
    if (word0 == value4) {
        value3 = 0u;
        goto done128;
    }
    value23 = F32(value34);
    if (!scratch5) {
        value3 = 0u;
        goto done128;
    }
    value23 = (value12 ? value21 : -0.0f) + value23;
repeat131:;
    value3 = scratch5;
    scratch5 = value3 + 1u;
    value6 = load<S8>(value3, 0);
    value4 = value6 - 1u;
    if (value6 == 44u) goto repeat131;
    if (value4 < 32u) goto repeat131;
done128:;
    store<F32>(frame, 548, value23);
    store<F32>(frame, 544, value19);
    recordwriters387((frame + 40u));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 1u);
    browserhooks380(value10, (frame + 472u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    value20 = value23;
    real0 = value20;
done11:;
    value21 = real0;
    value18 = value19;
    goto done8;
done10:;
    do {
        value4 = value3;
        value3 = value4 + 1u;
    } while ((U32(load<S8>(value4, 0)) - 1u) < 32u);
    value34 = recordreaders667(value4, (frame + 544u));
    scratch5 = load<U32>(frame, 544);
    word0 = scratch5;
    if (word0 == value4) {
        value3 = 0u;
        goto done133;
    }
    value23 = F32(value34);
    if (!scratch5) {
        value3 = 0u;
        goto done133;
    }
    value23 = (value12 ? value19 : -0.0f) + value23;
repeat136:;
    value3 = scratch5;
    scratch5 = value3 + 1u;
    value6 = load<S8>(value3, 0);
    value4 = value6 - 1u;
    if (value6 == 44u) goto repeat136;
    if (value4 < 32u) goto repeat136;
done133:;
    store<F32>(frame, 548, value21);
    store<F32>(frame, 544, value23);
    recordwriters387((frame + 40u));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 1u);
    browserhooks380(value10, (frame + 472u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    value19 = value23;
    value18 = value19;
    real0 = value18;
    goto done8;
done9:;
repeat137:;
    value4 = value3;
    value3 = value4 + 1u;
    if ((U32(load<S8>(value4, 0)) - 1u) < 32u) goto repeat137;
    value34 = recordreaders667(value4, (frame + 544u));
    value3 = load<U32>(frame, 544);
    word0 = value3;
    if (word0 == value4) {
        value3 = 0u;
        goto done139;
    }
    if (scratch5) {
        store<F32>(scratch5, 0, F32(value34));
    }
    --value8;
    word0 = value8;
    if (!word0) goto done139;
    if (!value3) goto done139;
repeat142:;
    value4 = load<S8>(value3, 0);
    word0 = value4;
    if ((word0 - 1u) < 32u) goto done143;
    switch ((value4 - 44u)) {
        case 0: goto done143;
        case 1: goto done138;
        case 2: goto done138;
        case 3: goto done138;
        case 4: goto done138;
        case 5: goto done138;
        case 6: goto done138;
        case 7: goto done138;
        case 8: goto done138;
        case 9: goto done138;
        case 10: goto done138;
        case 11: goto done138;
        case 12: goto done138;
        case 13: goto done138;
        case 14: goto done138;
        case 15: goto done143;
        default: goto done138;
    }
done143:;
    ++value3;
    goto repeat142;
done139:;
    if (value12) {
        store<F32>(frame, 16, (value19 + load<F32>(frame, 16)));
        store<F32>(frame, 20, (value21 + load<F32>(frame, 20)));
    }
    store<U64>(frame, 544, load<U64>(frame, 16));
    recordwriters387((frame + 40u));
    browserhooks395(value11, (frame + 544u));
    store<U8>(frame, 472, 1u);
    browserhooks380(value10, (frame + 472u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    value36 = load<U64>(frame, 16);
    value21 = __builtin_bit_cast(F32, (U32((value36 >> (32ull & 63)))));
    value18 = __builtin_bit_cast(F32, U32(value36));
    value20 = load<F32>(frame, 20);
    value19 = load<F32>(frame, 16);
    goto done8;
done138:;
    scratch5 = scratch5 ? (scratch5 + 4u) : 0u;
    goto repeat137;
done8:;
    if (value13 & 255u) {
        value13 = value15;
        goto done6;
    }
    wide0 = U64(U32(__builtin_bit_cast(U32, value19)));
    value39 = wide0 | (U64(U32(__builtin_bit_cast(U32, value20))) << (32ull & 63));
    word0 = value15;
done7:;
    value13 = word0;
    value21 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
    value18 = __builtin_bit_cast(F32, U32(value39));
done6:;
    value4 = value3;
    if (value4) goto repeat5;
branch4:;
    store<U8>(frame, 552, 0u);
    store<U8>(frame, 544, 0u);
    word0 = 1u;
done3:;
    value4 = word0;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done146;
    value3 = load<U32>(frame, 416);
    word0 = value3;
    if (!word0) goto done146;
    freeblock(value3);
done146:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done147;
    value3 = load<U32>(frame, 340);
    word0 = value3;
    if (!word0) goto done147;
    freeblock(value3);
done147:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done148;
    value3 = load<U32>(frame, 296);
    word0 = value3;
    if (!word0) goto done148;
    freeblock(value3);
done148:;
    if (!value4) {
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        arg2 = recordwriters731(arg1, (frame + 544u));
        if (load<U8>(arg1, 416)) {
            if ((frame + 136u) == arg1) goto done152;
            value3 = load<U32>(frame, 544);
            if (value3) {
                store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
            }
            value4 = load<U32>(arg1, 408);
            store<U32>(arg1, 408, value3);
            if (!value4) goto done152;
            arg1 = load<U32>(value4, 0);
            store<U32>(value4, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done152;
            indirect371((value4 + 4u));
            freeblock(value4);
        done152:;
            store<U16>(arg2, 412, U32(load<U16>(frame, 548)));
            goto done150;
        }
        value3 = load<U32>(frame, 544);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        }
        store<U32>(arg1, 408, value3);
        store<U16>(arg2, 412, U32(load<U16>(frame, 548)));
        store<U8>(arg1, 416, 1u);
    done150:;
        if (!load<U8>(frame, 552)) goto done155;
        arg2 = load<U32>(frame, 544);
        if (!arg2) goto done155;
        arg1 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done155;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done155:;
        clientmem::popframe(frame, 592);
        return;
    }
    store<U32>(frame, 0, arg2);
    browserhooks436(377990u, frame);
    __builtin_trap();
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 412
U32 indirect412(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(16);
    value6 = recordwriters728(frame, arg1);
    if (!load<U8>(value6, 0)) goto done2;
    value7 = arg2 + arg3;
    word3 = load<U32>(arg1, 0) - 12u;
    arg3 = arg1 + load<U32>(word3, 0);
    word2 = (load<U32>(arg3, 4) & 176u) == 32u;
    value8 = word2 ? value7 : arg2;
    value9 = load<U32>(arg3, 24);
    value3 = load<U32>(arg3, 76);
    if (value3 == 4294967295u) {
        value3 = load<U32>(arg3, 28);
        store<U32>(frame, 8, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        word0 = load<U32>(frame, 8);
        value3 = recordreaders638(word0, 6579936u);
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 28);
        value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 32u);
        value5 = load<U32>(frame, 8);
        value10 = load<U32>(value5, 4) - 1u;
        store<U32>(value5, 4, value10);
        if (value10 == 4294967295u) {
            word0 = value5;
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U32>(arg3, 76, value3);
    }
    if ((indirect727(value9, arg2, value8, value7, arg3, U32(S32((value3 << 24)) >> (24 & 31))))) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    arg2 = arg1 + load<U32>(word1, 0);
    recordwriters897(arg2, (load<U32>(arg2, 16) | 5u));
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 419
void indirect419(U32 input) {
    U32 value1 = 0, word0, word1;
    value1 = input + 8u;
    if (load<U32>(value1, 0)) {
        word0 = value1;
        value1 = load<U32>(value1, 0) - 1u;
        store<U32>(word0, 0, value1);
        if (value1 != 4294967295u) goto done2;
    }
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
}

// 原函式 469
void indirect469(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word3;
    F64 value7 = 0;
    F32 value8 = 0, value9 = 0;
    U64 value10 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value10 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value10);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value10);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value10);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 176);
    if (reinterpret_cast<U32(*)(U32)>(word1)(arg2)) goto done8;
    if (U32(load<U8>(6377688u, 0)) & 1u) {
        value5 = load<U32>(6377684u, 0);
        goto done9;
    }
    value5 = localization399(94489668801ull);
    store<U8>(6377688u, 0, 1u);
    store<U32>(6377684u, 0, value5);
done9:;
    value8 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value9 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value4 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    value7 = (value4 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value4 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value4 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value4) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value8 = (value8 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value9))));
    store<F32>(frame, 64, (U32(value8 > 1.0f) ? value8 : 1.0f));
    localization423(arg1, value5, (frame + 24u));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 180);
    value8 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    word0 = U32(load<U8>(arg2, 5)) << 3;
    word3 = load<U8>(arg2, 28);
    value8 = F32(((load<F64>((word0 + (word3 ? 4422848u : 4422688u)), 0u)) * F64(value8)));
    if (value8 != 0.0f) {
        if (U32(load<U8>(6377696u, 0)) & 1u) {
            value3 = load<U32>(6377692u, 0);
            goto done12;
        }
        value3 = localization399(90194691622ull);
        store<U8>(6377696u, 0, 1u);
        store<U32>(6377692u, 0, value3);
    done12:;
        store<U32>(frame, 52, 1u);
        store<U8>(frame, 72, 9u);
        store<F32>(frame, 64, value8);
        store<U32>(frame, 48, (frame + 64u));
        store<U64>(frame, 16, load<U64>(frame, 48));
        localization423(arg1, value3, (frame + 16u));
    }
    if (!U32(load<F32>(arg2, 36) > 0.0f)) goto done8;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 184);
    if (reinterpret_cast<U32(*)(U32)>(word1)(arg2) == 1u) {
        if (U32(load<U8>(6377704u, 0)) & 1u) {
            value3 = load<U32>(6377700u, 0);
            goto done15;
        }
        value3 = localization399(137439345720ull);
        store<U8>(6377704u, 0, 1u);
        store<U32>(6377700u, 0, value3);
    done15:;
        value8 = load<F32>(arg2, 36);
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 64);
        arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
        store<U32>(frame, 44, 1u);
        store<U8>(frame, 72, 9u);
        store<F32>(frame, 64, (value8 / F32(arg2)));
        store<U32>(frame, 40, (frame + 64u));
        store<U64>(frame, 0, load<U64>(frame, 40));
        localization423(arg1, value3, frame);
        goto done8;
    }
    if (U32(load<U8>(6377712u, 0)) & 1u) {
        value3 = load<U32>(6377708u, 0);
        goto done17;
    }
    value3 = localization399(94489678119ull);
    store<U8>(6377712u, 0, 1u);
    store<U32>(6377708u, 0, value3);
done17:;
    value8 = load<F32>(arg2, 36);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 36, 1u);
    store<U8>(frame, 72, 9u);
    store<F32>(frame, 64, (value8 / F32(arg2)));
    store<U32>(frame, 32, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 32));
    localization423(arg1, value3, (frame + 8u));
done8:;
    clientmem::popframe(frame, 112);
}

// 原函式 475
void indirect475(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>((input + 2844u), 0u);
    value1 = load<U32>((input + 2836u), 0u);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 2844);
    }
    store<U32>(input, 2836, 0u);
    freeblock(value4);
    word0 = owners370((input + 2200u));
    indirect704((input + 784u));
    textview{input, 720}.release();
    word0 = owners370((input + 48u));
    clientmem::popframe(frame, 16);
}

// 原函式 488
void indirect488(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 word1, word2;
    U64 value13 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value10 = load<U32>(arg1, 0);
    value11 = value10 + 1u;
    if (word0 >= value11) {
        value7 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value2 ? (value2 << 1) : 2u;
    do {
        value8 = value2;
        value2 = value8 << 1;
    } while (value8 < value11);
    value12 = load<U32>(arg1, 8);
    value7 = allocblock((value8 << 5));
    if (value10) {
        value13 = load<U64>(4429136u, 0);
        do {
            value3 = value9 << 5;
            value2 = value7 + value3;
            value4 = value3 + value12;
            store<U32>(value2, 0, load<U32>(value4, 0));
            store<U32>(value2, 4, load<U32>(value4, 4));
            store<U32>(value2, 8, load<U32>(value4, 8));
            store<U32>(value4, 8, 0u);
            store<U64>(value4, 0, 0ull);
            store<U16>(value2, 28, U32(load<U16>(value4, 28)));
            store<U64>(value2, 20, load<U64>(value4, 20));
            store<U64>(value2, 12, load<U64>(value4, 12));
            value3 = load<U32>(value4, 8);
            value6 = load<U32>(value4, 0);
            if (value6) {
                value2 = value3;
                if (value6 & 1u) {
                    value2 = load<U8>(value3, 52);
                    if (value2 != 255u) {
                        store<U64>(frame, 8, value13);
                        word0 = frame;
                        word1 = value3 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value3, 52, 255u);
                    value2 = value3 + 56u;
                }
                if ((value6 - 1u) & 536870911u) {
                    value3 = value3 + (value6 * 56u);
                    do {
                        value6 = load<U8>(value2, 52);
                        if (value6 != 255u) {
                            store<U64>(frame, 8, value13);
                            word0 = frame;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value2, 52, 255u);
                        value6 = load<U8>(value2, 108);
                        if (value6 != 255u) {
                            store<U64>(frame, 8, value13);
                            word0 = frame;
                            word1 = value2 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value2, 108, 255u);
                        value2 = value2 + 112u;
                        word0 = value2;
                    } while (word0 != value3);
                }
                value3 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value3);
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value12);
    store<U32>(arg1, 8, value7);
    store<U32>(arg1, 4, value8);
done2:;
    value2 = value7 + (value10 << 5);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 0, load<U32>(arg2, 0));
    store<U32>(value2, 4, load<U32>(arg2, 4));
    store<U32>(value2, 8, load<U32>(arg2, 8));
    store<U32>(arg2, 8, 0u);
    store<U64>(arg2, 0, 0ull);
    store<U16>(value2, 28, U32(load<U16>(arg2, 28)));
    store<U64>(value2, 20, load<U64>(arg2, 20));
    store<U64>(value2, 12, load<U64>(arg2, 12));
    store<U32>(arg1, 0, value11);
    clientmem::popframe(frame, 16);
}

// 原函式 498
U32 indirect498(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, word0, word3;
    U64 value4 = 0, value5 = 0, wide0, wide2;
    value4 = load<U64>(input, 112);
    wide0 = value4;
    wide2 = load<U64>(input, 120);
    value1 = load<U32>(input, 4);
    frame = load<U32>(input, 44);
    value5 = wide2 + (U64(S32((value1 - frame))));
    if (!U32(U32(!U32(!wide0)) & U32(S64(value4) <= S64(value5)))) {
        frame = clientmem::pushframe(16);
        value1 = 4294967295u;
        if (indirect1334(input)) goto done4;
        word3 = load<U32>(input, 32);
        if ((reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(input, (frame + 15u), 1u)) != 1u) goto done4;
        value1 = U32(load<U8>(frame, 15));
    done4:;
        clientmem::popframe(frame, 16);
        value3 = value1;
        if (S32(value3) >= 0) goto done2;
        value1 = load<U32>(input, 4);
        frame = load<U32>(input, 44);
    }
    store<U64>(input, 112, 18446744073709551615ull);
    store<U32>(input, 104, value1);
    store<U64>(input, 120, (value5 + (U64(S32((frame - value1))))));
    return 4294967295u;
done2:;
    value5 = value5 + 1ull;
    value1 = load<U32>(input, 4);
    frame = load<U32>(input, 8);
    value4 = load<U64>(input, 112);
    if (!value4) goto done5;
    value4 = value4 - value5;
    if (S64(value4) >= S64((U64(S32((frame - value1)))))) goto done5;
    frame = value1 + U32(value4);
done5:;
    store<U32>(input, 104, frame);
    word0 = input;
    input = load<U32>(input, 44);
    store<U64>(word0, 120, (value5 + (U64(S32((input - value1))))));
    if (input >= value1) {
        store<U8>((value1 - 1u), 0u, value3);
    }
    return value3;
}

// 原函式 503
void indirect503(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0;
    frame = clientmem::pushframe(16);
    value1 = input + 1144u;
    value7 = input + 504u;
    value10 = load<U64>(4429136u, 0);
    do {
        value8 = value1 + 4294967232u;
        if (load<U8>(value8, 56)) {
            value3 = value1 - 12u;
            value2 = load<U32>(value3, 0);
            store<U32>(value3, 0, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value6 = value1 + 4294967232u;
            value3 = load<U32>(value6, 48);
            value1 = load<U32>(value6, 40);
            if (value1) {
                value9 = value3 + (value1 << 5);
                do {
                    value2 = load<U32>(value3, 8);
                    value5 = load<U32>(value3, 0);
                    if (value5) {
                        value1 = value2;
                        if (value5 & 1u) {
                            value1 = load<U8>(value2, 52);
                            if (!(value1 != 255u)) goto branch9;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch9:;
                            store<U8>(value2, 52, 255u);
                            value1 = value2 + 56u;
                        }
                        if ((value5 - 1u) & 536870911u) {
                            value2 = value2 + (value5 * 56u);
                        repeat11:;
                            value5 = load<U8>(value1, 52);
                            if (!(value5 != 255u)) goto branch12;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch12:;
                            store<U8>(value1, 52, 255u);
                            value5 = load<U8>(value1, 108);
                            if (!(value5 != 255u)) goto branch13;
                            store<U64>(frame, 8, value10);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch13:;
                            store<U8>(value1, 108, 255u);
                            value1 = value1 + 112u;
                            if (value1 != value2) goto repeat11;
                        }
                        value2 = load<U32>(value3, 8);
                    }
                    store<U32>(value3, 0, 0u);
                    freeblock(value2);
                    value3 = value3 + 32u;
                    word0 = value3;
                } while (word0 != value9);
                value3 = load<U32>(value6, 48);
            }
            store<U32>(value6, 40, 0u);
            freeblock(value3);
        }
        value1 = value8;
        word0 = value1;
    } while (word0 != value7);
    store<U32>(input, 172, 0u);
    freeblock(load<U32>(input, 180));
    store<U8>(input, 8, 0u);
    store<U8>(input, 170, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 510
U32 indirect510(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    word0 = browserhooks398((input + 876u));
    value1 = load<U32>(input, 840);
    store<U32>(input, 840, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 808}.release();
    textview{input, 756}.release();
    textview{input, 696}.release();
    value2 = load<U32>(input, 664);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 672);
        value3 = load<U32>(input, 668);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 672);
            goto done7;
        }
        store<U32>(value2, 4, value1);
    done7:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 672, 0u);
        store<U64>(input, 664, 0ull);
    }
    return owners370(input);
}

// 原函式 518
U32 indirect518(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U32>(arg1, 24, load<U32>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U8>(arg1, 28, U32(load<U8>(arg2, 28)));
    value6 = arg1 == arg2;
    if (!value6) {
        value5 = arg1 + 32u;
        value3 = load<U32>(value5, 0);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) - 1u));
            value2 = load<U32>(arg1, 40);
            value4 = load<U32>(arg1, 36);
            if (value4) {
                store<U32>(value4, 8, value2);
                value2 = load<U32>(arg1, 40);
                goto done4;
            }
            store<U32>(value3, 4, value2);
        done4:;
            store<U32>((value2 ? (value2 + 4u) : (value3 + 8u)), 0u, value4);
        }
        store<U64>(arg1, 32, 0ull);
        store<U32>(arg1, 40, 0u);
        value3 = load<U32>(arg2, 32);
        store<U32>(arg1, 32, value3);
        value4 = load<U32>(arg2, 40);
        store<U32>(arg1, 40, value4);
        value2 = load<U32>(arg2, 36);
        store<U32>(arg1, 36, value2);
        if (value4) {
            store<U32>(value4, 4, value5);
            value2 = load<U32>(arg1, 36);
        }
        if (value2) {
            store<U32>(value2, 8, value5);
        }
        if (!value3) goto done8;
        value2 = arg2 + 32u;
        if (value2 == load<U32>(value3, 4)) {
            store<U32>(value3, 4, value5);
        }
        if (load<U32>(value3, 8) != value2) goto done8;
        store<U32>(value3, 8, value5);
    done8:;
        store<U32>(arg2, 40, 0u);
        store<U64>(arg2, 32, 0ull);
    }
    store<U64>(arg1, 44, load<U64>(arg2, 44));
    store<U8>(arg1, 60, U32(load<U8>(arg2, 60)));
    store<U64>(arg1, 52, load<U64>(arg2, 52));
    value2 = arg1 + 64u;
    if (S32(load<S8>(arg1, 75)) < 0) {
        freeblock(load<U32>(value2, 0));
    }
    store<U32>(value2, 8, load<U32>(arg2, 72));
    word0 = value2;
    value2 = arg2 + 64u;
    store<U64>(word0, 0, load<U64>(value2, 0));
    store<U8>(arg2, 75, 0u);
    store<U8>(value2, 0, 0u);
    store<U64>(arg1, 84, load<U64>(arg2, 84));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U32>(arg1, 100, load<U32>(arg2, 100));
    store<U64>(arg1, 92, load<U64>(arg2, 92));
    store<U64>(arg1, 104, load<U64>(arg2, 104));
    store<U64>(arg1, 112, load<U64>(arg2, 112));
    store<U8>(arg1, 120, U32(load<U8>(arg2, 120)));
    textview{arg1, 124}.release();
    store<U32>(arg1, 132, load<U32>(arg2, 132));
    store<U64>(arg1, 124, load<U64>(arg2, 124));
    store<U8>(arg2, 135, 0u);
    store<U8>(arg2, 124, 0u);
    store<U64>(arg1, 144, load<U64>(arg2, 144));
    store<U64>(arg1, 136, load<U64>(arg2, 136));
    store<F32>(arg1, 152, load<F32>(arg2, 152));
    store<U64>(arg1, 156, load<U64>(arg2, 156));
    store<U64>(arg1, 164, load<U64>(arg2, 164));
    store<U8>(arg1, 172, U32(load<U8>(arg2, 172)));
    textview{arg1, 176}.release();
    store<U32>(arg1, 184, load<U32>(arg2, 184));
    store<U64>(arg1, 176, load<U64>(arg2, 176));
    store<U8>(arg2, 187, 0u);
    store<U8>(arg2, 176, 0u);
    store<U64>(arg1, 196, load<U64>(arg2, 196));
    store<U64>(arg1, 188, load<U64>(arg2, 188));
    store<F32>(arg1, 204, load<F32>(arg2, 204));
    value3 = load<U32>(arg2, 208);
    store<U32>(arg2, 208, 0u);
    value2 = load<U32>(arg1, 208);
    store<U32>(arg1, 208, value3);
    if (value2) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(arg1, 212, load<U64>(arg2, 212));
    store<U64>(arg1, 233, load<U64>(arg2, 233));
    store<U64>(arg1, 228, load<U64>(arg2, 228));
    store<U64>(arg1, 220, load<U64>(arg2, 220));
    if (!value6) {
        value2 = browserhooks398((arg1 + 244u));
        store<U32>(value2, 0, 0u);
        store<U64>(arg1, 248, 0ull);
        store<U32>(value2, 0, load<U32>(arg2, 244));
        store<U32>(arg1, 248, load<U32>(arg2, 248));
        store<U32>(arg1, 252, load<U32>(arg2, 252));
        store<U32>(arg2, 252, 0u);
        store<U64>(arg2, 244, 0ull);
    }
    store<U16>(arg1, 272, U32(load<U16>(arg2, 272)));
    store<U64>(arg1, 264, load<U64>(arg2, 264));
    store<U64>(arg1, 256, load<U64>(arg2, 256));
    return arg1;
}

// 原函式 527
void indirect527(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0;
    U32 scratch9 = 0, value10 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    value3 = frame + 8u;
    store<U32>(value3, 0, arg2);
    value7 = value3;
    word1 = load<U32>(arg1, 12);
    value3 = arg1 + 8u;
    arg1 = load<U32>(value3, 0);
    if (arg3 >= U32(S32((word1 - arg1)) >> (2 & 31))) {
        word0 = load<U32>(value3, 4);
        value4 = load<U32>(value3, 0);
        arg2 = S32((word0 - value4)) >> (2 & 31);
        word0 = arg2;
        arg1 = arg3 + 1u;
        if (word0 < arg1) {
            scratch9 = clientmem::pushframe(32);
            value4 = arg1 - arg2;
            word0 = value4;
            word1 = load<U32>(value3, 8);
            arg2 = load<U32>(value3, 4);
            if (word0 <= U32(S32((word1 - arg2)) >> (2 & 31))) {
                recordwriters1675(value3, value4);
                goto done5;
            }
            value10 = value3 + 16u;
            arg1 = scratch9 + 8u;
            value6 = value4 + U32(S32((arg2 - load<U32>(value3, 0))) >> (2 & 31));
            arg2 = clientmem::pushframe(16);
            store<U32>(arg2, 12, value6);
            value5 = recordwriters1674();
            word0 = value6 <= value5;
            if (!(!word0)) {
                word0 = load<U32>(value3, 8);
                value6 = S32((word0 - load<U32>(value3, 0))) >> (2 & 31);
                word0 = value6;
                if (word0 < (value5 >> 1)) {
                    store<U32>(arg2, 8, (value6 << 1));
                    value5 = arg2 + 12u;
                    value6 = arg2 + 8u;
                    word2 = load<U32>(value6, 0);
                    word2 = word2 < load<U32>(value5, 0);
                    value5 = load<U32>((word2 ? value5 : value6), 0u);
                }
                clientmem::popframe(arg2, 16);
                word0 = value5;
                goto done7;
            }
            actions630();
            __builtin_trap();
        done7:;
            arg2 = word0;
            word0 = load<U32>(value3, 4);
            value6 = U32(S32((word0 - load<U32>(value3, 0))) >> (2 & 31));
            store<U32>(arg1, 12, 0u);
            store<U32>(arg1, 16, value10);
            word0 = arg1;
            if (arg2) {
                word1 = load<U32>(arg1, 16);
                word1 = recordwriters1673(word1, arg2);
                goto done10;
            }
            word1 = 0u;
        done10:;
            value5 = word1;
            store<U32>(word0, 0, word1);
            value6 = value5 + (value6 << 2);
            store<U32>(arg1, 8, value6);
            store<U32>(arg1, 4, value6);
            store<U32>((arg1 + 12u), 0u, (value5 + (arg2 << 2)));
            arg2 = clientmem::pushframe(16);
            store<U32>(arg2, 0, load<U32>(arg1, 8));
            value5 = load<U32>(arg1, 8);
            store<U32>(arg2, 8, (arg1 + 8u));
            store<U32>(arg2, 4, (value5 + (value4 << 2)));
            value4 = arg2;
            value5 = load<U32>(value4, 0);
        repeat11:;
            if (load<U32>(value4, 4) != value5) {
                store<U32>(value5, 0, 0u);
                value5 = load<U32>(value4, 0) + 4u;
                store<U32>(value4, 0, value5);
                goto repeat11;
            }
            word0 = load<U32>(value4, 8);
            store<U32>(word0, 0, load<U32>(value4, 0));
            clientmem::popframe(arg2, 16);
            arg2 = arg1 + 4u;
            word1 = load<U32>(arg2, 0);
            word2 = load<U32>(value3, 4);
            value5 = load<U32>(value3, 0);
            value4 = word2 - value5;
            value6 = word1 - value4;
            store<U32>(arg2, 0, value6);
            if (S32(value4) > 0) {
                word0 = copymemory(value6, value5, value4);
            }
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, value4);
            arg2 = load<U32>(value3, 4);
            store<U32>(value3, 4, load<U32>(arg1, 8));
            store<U32>(arg1, 8, arg2);
            arg2 = value3 + 8u;
            value4 = load<U32>(arg2, 0);
            word0 = arg2;
            arg2 = arg1 + 12u;
            store<U32>(word0, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, value4);
            store<U32>(arg1, 0, load<U32>(arg1, 4));
            value4 = load<U32>(arg1, 4);
            arg2 = load<U32>(arg1, 8);
        repeat14:;
            if (arg2 != value4) {
                arg2 = arg2 - 4u;
                store<U32>(arg1, 8, arg2);
                goto repeat14;
            }
            arg2 = load<U32>(arg1, 0);
            if (arg2) {
                word0 = load<U32>(arg1, 16);
                word2 = load<U32>(arg1, 12);
                owners1672(word0, arg2, U32(S32((word2 - load<U32>(arg1, 0))) >> (2 & 31)));
            }
        done5:;
            clientmem::popframe(scratch9, 32);
            goto done3;
        }
        if (arg1 < arg2) {
            store<U32>(value3, 4, (value4 + (arg1 << 2)));
        }
    done3:;
        word0 = load<U32>(value3, 0);
        goto done2;
    }
    word0 = arg1;
done2:;
    arg2 = word0 + (arg3 << 2);
    arg1 = load<U32>(arg2, 0);
    if (arg1) {
        arg2 = load<U32>(arg1, 4) - 1u;
        store<U32>(arg1, 4, arg2);
        if (arg2 == 4294967295u) {
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        word0 = load<U32>(value3, 0) + (arg3 << 2);
        goto done18;
    }
    word0 = arg2;
done18:;
    arg1 = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    if (arg1) {
        arg2 = load<U32>(arg1, 4) - 1u;
        store<U32>(arg1, 4, arg2);
        if (arg2 == 4294967295u) {
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    clientmem::popframe(frame, 16);
}

// 原函式 528
void indirect528(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest;
    U32 value15 = 0, value16 = 0, value18 = 0, word0, word1;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 word2;
    F32 value19 = 0;
    U64 value20 = 0, value21 = 0, wide1;
    frame = clientmem::pushframe(128);
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, arg2);
    value19 = load<F32>(arg3, 0);
    value5 = U32(load<U16>(arg3, 4));
    value7 = U32(load<U8>(arg3, 6));
    value8 = load<U32>(arg3, 7);
    value6 = U32(load<U16>(arg3, 11));
    value3 = allocblock(56u);
    store<U32>(frame, 32, value3);
    store<U32>(frame, 28, 2u);
    store<U8>(value3, 24, 0u);
    store<U16>(value3, 11, value6);
    store<U32>(value3, 7, value8);
    store<U8>(value3, 6, value7);
    store<U16>(value3, 4, value5);
    store<F32>(value3, 0, value19);
    store<U32>(frame, 24, 1u);
    value5 = load<U32>(arg1, 4);
    value3 = load<U32>(arg1, 0);
    store<U32>(frame, 60, value3);
    store<U32>(frame, 56, value3);
    store<U32>(frame, 48, (frame + 16u));
    store<U32>(frame, 44, (frame + 60u));
    store<U32>(frame, 40, (frame + 56u));
    if (!value5) goto done4;
    value7 = value3 + value5;
repeat5:;
    value5 = load<U8>(value3, 0);
    value8 = value5 - 9u;
    word0 = value8;
    if (word0 > 23u) goto done6;
    if (!((1u << (value8 & 31)) & 8388627u)) goto done6;
    ++value3;
    store<U32>(frame, 60, value3);
    if (value3 != value7) goto repeat5;
    goto done4;
done6:;
    if (value3 == value7) goto done4;
    if (value5 == 60u) {
        browserhooks1782((frame + 40u));
        value3 = load<U32>(frame, 60);
        value8 = value3 + 1u;
        store<U32>(frame, 60, value8);
        if (value7 == value8) goto done3;
        value5 = value3 + 2u;
        value6 = load<U8>(value3, 1);
        word0 = value6;
        if (word0 != 63u) goto done9;
        store<U32>(frame, 60, value5);
        if (value5 == value7) goto done3;
        value3 = value3 + 3u;
        word0 = value3;
        if (word0 == value7) goto done3;
        do {
            if (U32(load<U8>(value5, 0)) != 63u) goto done12;
            if (U32(load<U8>(value3, 0)) != 62u) goto done12;
            value3 = value5 + 2u;
            goto done8;
        done12:;
            store<U32>(frame, 60, value3);
            value5 = value3;
            value3 = value5 + 1u;
            word0 = value3;
        } while (word0 != value7);
        goto done3;
    }
    ++value3;
    goto done7;
done9:;
    if (value5 != value7) {
        if ((value3 + 3u) == value7) goto done15;
        if (value6 != 33u) goto done15;
        if (U32(load<U8>(value5, 0)) != 45u) goto done15;
        if (U32(load<U8>(value3, 3)) != 45u) goto done15;
        value5 = value3 + 4u;
        store<U32>(frame, 60, value5);
        if (value5 == value7) goto done3;
        if ((value3 + 5u) == value7) goto done3;
        value8 = value3 + 6u;
        word0 = value8;
        if (word0 == value7) goto done3;
        do {
            value3 = value5;
            word0 = value3;
            if (U32(load<U8>(word0, 0)) != 45u) goto done17;
            if (U32(load<U8>(value3, 1)) != 45u) goto done17;
            if (U32(load<U8>(value8, 0)) != 62u) goto done17;
            value3 = value3 + 3u;
            goto done8;
        done17:;
            value5 = value3 + 1u;
            store<U32>(frame, 60, value5);
            value8 = value3 + 3u;
            word0 = value8;
        } while (word0 != value7);
        goto done3;
    done15:;
        word0 = 0u;
        goto done13;
    }
    word0 = 1u;
done13:;
    value3 = word0;
repeat18:;
    if (!value3) {
        value6 = U32(load<U8>(value8, 0));
        value3 = 1u;
        goto repeat18;
    }
    value5 = value6 & 255u;
    value3 = value5 - 9u;
    word0 = value3;
    if (word0 > 23u) goto done22;
    if (!((1u << (value3 & 31)) & 8388627u)) goto done22;
    ++value8;
    store<U32>(frame, 60, value8);
    if (value7 != value8) goto done21;
    goto done3;
done22:;
    if (value7 == value8) goto done3;
    value3 = value8;
    if (value5 == 47u) {
        value6 = value8 + 1u;
        store<U32>(frame, 60, value6);
        if (value6 == value7) goto done3;
        value9 = value7 - value8;
        value5 = 1u;
        value3 = value6;
        do {
            value10 = load<U8>((value5 + value8), 0u);
            if ((((value10 & 223u) - 65u) & 255u) < 26u) goto done26;
            if (value10 == 58u) goto done26;
            if (value10 == 95u) goto done26;
            if (((value10 - 48u) & 255u) < 10u) goto done26;
            if (((value10 - 45u) & 255u) > 1u) goto done24;
        done26:;
            ++value5;
            value3 = value8 + value5;
            store<U32>(frame, 60, value3);
        } while (value5 != value9);
        value5 = value9;
    done24:;
        if (value5 == 1u) goto done3;
        if (value3 == value7) goto done3;
        value20 = U64(value6) | ((U64((value5 - 1u))) << (32ull & 63));
        do {
            value5 = load<U8>(value3, 0);
            value8 = value5 - 9u;
            word0 = value8;
            if (word0 > 23u) goto done28;
            if (!((1u << (value8 & 31)) & 8388627u)) goto done28;
            ++value3;
            store<U32>(frame, 60, value3);
        } while (value3 != value7);
        goto done3;
    done28:;
        if (value3 == value7) goto done3;
        if (value5 != 62u) goto done3;
        store<U32>(frame, 60, (value3 + 1u));
        indirect1779((frame + 16u), value20);
        value3 = load<U32>(frame, 60);
        store<U32>(frame, 56, value3);
        if (value3 != value7) goto repeat5;
        goto done4;
    }
repeat30:;
    if ((((value6 & 223u) - 65u) & 255u) < 26u) goto done31;
    value5 = value6 & 255u;
    word0 = value5;
    if (word0 == 58u) goto done31;
    if (value5 == 95u) goto done31;
    if (((value6 - 48u) & 255u) < 10u) goto done31;
    if (!(((value6 - 45u) & 255u) > 1u)) {
    done31:;
        ++value3;
        store<U32>(frame, 60, value3);
        if (value3 != value7) {
            value6 = U32(load<U8>(value3, 0));
            goto repeat30;
        }
        value3 = value7;
    }
    if (value3 == value8) goto done3;
    word0 = load<U32>(frame, 32);
    value5 = (word0 + (load<U32>(frame, 24) * 28u)) - 28u;
    value6 = load<U8>(value5, 24);
    word0 = value6;
    if (word0 == 255u) goto done20;
    store<U32>(frame, 80, (frame + 72u));
    word2 = load<U32>(((value6 << 2) + 4557112u), 0u);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 80u), value5);
    value18 = value3 - value8;
    switch ((value18 - 1u)) {
        case 0: goto done35;
        case 1: goto done33;
        case 2: goto done34;
        default: goto done33;
    }
done35:;
    switch ((U32(load<U8>(value8, 0)) - 99u)) {
        case 0: goto done36;
        case 1: goto done33;
        case 2: goto done33;
        case 3: goto done33;
        case 4: goto done33;
        case 5: goto done33;
        case 6: goto done33;
        case 7: goto done33;
        case 8: goto done33;
        case 9: goto done33;
        case 10: goto done33;
        case 11: goto done38;
        case 12: goto done33;
        case 13: goto done33;
        case 14: goto done33;
        case 15: goto done33;
        case 16: goto done37;
        default: goto done33;
    }
done38:;
    value3 = load<U32>(frame, 28);
    word0 = value3;
    value6 = load<U32>(frame, 24);
    value10 = value6 + 1u;
    if (word0 >= value10) {
        value5 = load<U32>(frame, 32);
        goto done39;
    }
    value5 = value3 ? (value3 << 1) : 2u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value3 < value10);
    value9 = load<U32>(frame, 32);
    value5 = allocblock((value3 * 28u));
    copydest = copymemory(value5, value9, (value6 * 28u));
    freeblock(value9);
    store<U32>(frame, 32, copydest);
    store<U32>(frame, 28, value3);
done39:;
    value3 = value5 + (value6 * 28u);
    store<U8>(value3, 24, 1u);
    store<U16>(value3, 11, 2u);
    store<U32>(value3, 7, 0u);
    store<U16>(value3, 4, 65535u);
    store<U32>(value3, 0, 1094713344u);
    store<U8>(value3, 6, 255u);
    store<U32>(frame, 24, value10);
    goto done33;
done37:;
    value11 = U32(load<U8>(value5, 12));
    value12 = U32(load<U8>(value5, 11));
    value13 = load<U32>(value5, 7);
    value14 = U32(load<U8>(value5, 6));
    value15 = U32(load<U8>(value5, 5));
    value16 = U32(load<U8>(value5, 4));
    value19 = load<F32>(value5, 0);
    store<U8>(frame, 82, U32(load<U8>(value5, 15)));
    store<U16>(frame, 80, U32(load<U16>(value5, 13)));
    value3 = load<U32>(frame, 28);
    word0 = value3;
    value6 = load<U32>(frame, 24);
    value10 = value6 + 1u;
    if (word0 >= value10) {
        value5 = load<U32>(frame, 32);
        goto done42;
    }
    value5 = value3 ? (value3 << 1) : 2u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value3 < value10);
    value9 = load<U32>(frame, 32);
    value5 = allocblock((value3 * 28u));
    copydest2 = copymemory(value5, value9, (value6 * 28u));
    freeblock(value9);
    store<U32>(frame, 32, copydest2);
    store<U32>(frame, 28, value3);
done42:;
    value3 = value5 + (value6 * 28u);
    store<U8>(value3, 12, value11);
    store<U8>(value3, 11, value12);
    store<U32>(value3, 7, value13);
    store<U8>(value3, 6, value14);
    store<U8>(value3, 5, value15);
    store<U8>(value3, 4, value16);
    store<F32>(value3, 0, value19);
    store<U16>(value3, 13, U32(load<U16>(frame, 80)));
    store<U8>(value3, 15, U32(load<U8>(frame, 82)));
    store<U8>(value3, 24, 2u);
    store<U32>(frame, 24, value10);
    goto done33;
done36:;
    value11 = U32(load<U8>(value5, 12));
    value12 = U32(load<U8>(value5, 11));
    value13 = load<U32>(value5, 7);
    value14 = U32(load<U8>(value5, 6));
    value15 = U32(load<U8>(value5, 5));
    value16 = U32(load<U8>(value5, 4));
    value19 = load<F32>(value5, 0);
    store<U8>(frame, 82, U32(load<U8>(value5, 15)));
    store<U16>(frame, 80, U32(load<U16>(value5, 13)));
    value3 = load<U32>(frame, 28);
    word0 = value3;
    value6 = load<U32>(frame, 24);
    value10 = value6 + 1u;
    if (word0 >= value10) {
        value5 = load<U32>(frame, 32);
        goto done45;
    }
    value5 = value3 ? (value3 << 1) : 2u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value3 < value10);
    value9 = load<U32>(frame, 32);
    value5 = allocblock((value3 * 28u));
    copydest3 = copymemory(value5, value9, (value6 * 28u));
    freeblock(value9);
    store<U32>(frame, 32, copydest3);
    store<U32>(frame, 28, value3);
done45:;
    value3 = value5 + (value6 * 28u);
    store<U8>(value3, 12, value11);
    store<U8>(value3, 11, value12);
    store<U32>(value3, 7, value13);
    store<U8>(value3, 6, value14);
    store<U8>(value3, 5, value15);
    store<U8>(value3, 4, value16);
    store<F32>(value3, 0, value19);
    store<U16>(value3, 13, U32(load<U16>(frame, 80)));
    store<U8>(value3, 15, U32(load<U8>(frame, 82)));
    store<U8>(value3, 24, 3u);
    store<U32>(frame, 24, value10);
    goto done33;
done34:;
    if (comparebytes(value8, 384402u, 3u)) goto done33;
    value11 = U32(load<U8>(value5, 12));
    value12 = U32(load<U8>(value5, 11));
    value13 = load<U32>(value5, 7);
    value14 = U32(load<U8>(value5, 6));
    value15 = U32(load<U8>(value5, 5));
    value16 = U32(load<U8>(value5, 4));
    value19 = load<F32>(value5, 0);
    store<U8>(frame, 82, U32(load<U8>(value5, 15)));
    store<U16>(frame, 80, U32(load<U16>(value5, 13)));
    value3 = load<U32>(frame, 28);
    word0 = value3;
    value6 = load<U32>(frame, 24);
    value10 = value6 + 1u;
    if (word0 >= value10) {
        value5 = load<U32>(frame, 32);
        goto done48;
    }
    value5 = value3 ? (value3 << 1) : 2u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value3 < value10);
    value9 = load<U32>(frame, 32);
    value5 = allocblock((value3 * 28u));
    copydest4 = copymemory(value5, value9, (value6 * 28u));
    freeblock(value9);
    store<U32>(frame, 32, copydest4);
    store<U32>(frame, 28, value3);
done48:;
    value3 = value5 + (value6 * 28u);
    store<U8>(value3, 12, value11);
    store<U8>(value3, 11, value12);
    store<U32>(value3, 7, value13);
    store<U8>(value3, 6, value14);
    store<U8>(value3, 5, value15);
    store<U8>(value3, 4, value16);
    store<F32>(value3, 0, value19);
    store<U16>(value3, 13, U32(load<U16>(frame, 80)));
    store<U8>(value3, 15, U32(load<U8>(frame, 82)));
    store<U8>(value3, 24, 4u);
    store<U32>(value3, 20, 0u);
    store<U32>(value3, 16, 4601969u);
    store<U32>(frame, 24, value10);
done33:;
    value6 = load<U32>(frame, 60);
    word0 = value6;
    if (word0 == value7) goto done3;
    value21 = U64(value8) | (U64(value18) << (32ull & 63));
repeat51:;
    value5 = load<U8>(value6, 0);
    value3 = value5 - 9u;
    word0 = value3;
    if (word0 > 23u) goto done52;
    if (!((1u << (value3 & 31)) & 8388627u)) goto done52;
    ++value6;
    store<U32>(frame, 60, value6);
    if (value6 != value7) goto repeat51;
    goto done3;
done52:;
    if (value6 == value7) goto done3;
    value3 = value6;
    switch ((value5 - 47u)) {
        case 0: goto done57;
        case 1: goto done56;
        case 2: goto done56;
        case 3: goto done56;
        case 4: goto done56;
        case 5: goto done56;
        case 6: goto done56;
        case 7: goto done56;
        case 8: goto done56;
        case 9: goto done56;
        case 10: goto done56;
        case 11: goto done56;
        case 12: goto done56;
        case 13: goto done56;
        case 14: goto done56;
        case 15: goto done55;
        default: goto done56;
    }
done57:;
    value3 = value6 + 1u;
    store<U32>(frame, 60, value3);
    if (value3 == value7) goto done3;
    if (U32(load<U8>(value3, 0)) != 62u) goto done3;
    store<U32>(frame, 60, (value6 + 2u));
    indirect1779((frame + 16u), value21);
    value3 = load<U32>(frame, 60);
    goto done54;
done56:;
repeat59:;
    if ((((value5 & 223u) - 65u) & 255u) < 26u) goto done60;
    value8 = value5 & 255u;
    word0 = value8;
    if (word0 == 58u) goto done60;
    if (value8 == 95u) goto done60;
    if (((value5 - 48u) & 255u) < 10u) goto done60;
    if (!(((value5 - 45u) & 255u) > 1u)) {
    done60:;
        ++value3;
        store<U32>(frame, 60, value3);
        if (value3 != value7) {
            value5 = U32(load<U8>(value3, 0));
            goto repeat59;
        }
        value3 = value7;
    }
    if (value3 == value6) goto done3;
    value20 = U64(value6) | ((U64((value3 - value6))) << (32ull & 63));
    if (value3 == value7) goto done63;
    do {
        value5 = load<U8>(value3, 0);
        value8 = value5 - 9u;
        word0 = value8;
        if (word0 > 23u) goto done65;
        if (!((1u << (value8 & 31)) & 8388627u)) goto done65;
        ++value3;
        store<U32>(frame, 60, value3);
    } while (value3 != value7);
    goto done63;
done65:;
    if (value3 == value7) goto done63;
    if (!(value5 == 61u)) {
    done63:;
        store<U64>(frame, 64, value20);
        store<U32>(frame, 76, 0u);
        store<U32>(frame, 72, 4601969u);
        goto done53;
    }
    ++value3;
    store<U32>(frame, 60, value3);
    if (value3 == value7) goto done3;
    do {
        value8 = load<U8>(value3, 0);
        value5 = value8 - 9u;
        word0 = value5;
        if (word0 > 23u) goto done67;
        if (!((1u << (value5 & 31)) & 8388627u)) goto done67;
        ++value3;
        store<U32>(frame, 60, value3);
    } while (value3 != value7);
    goto done3;
done67:;
    if (value3 == value7) goto done3;
    switch ((value8 - 34u)) {
        case 0: goto done68;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done69;
        default: goto done3;
    }
done69:;
    value8 = 39u;
done68:;
    value5 = value3 + 1u;
    store<U32>(frame, 60, value5);
    value3 = value5;
    word0 = value3;
    if (word0 == value7) goto done3;
    do {
        value10 = U32(load<S8>(value3, 0));
        value6 = value3 + 1u;
        store<U32>(frame, 60, value6);
        if (value8 == value10) {
            store<U64>(frame, 64, value20);
            store<U32>(frame, 72, value5);
            store<U32>(frame, 76, (value3 - value5));
            goto done53;
        }
        value3 = value6;
        word0 = value3;
    } while (word0 != value7);
    goto done3;
done55:;
    value3 = value6 + 1u;
    store<U32>(frame, 60, value3);
done54:;
    store<U32>(frame, 56, value3);
    if (value3 != value7) goto repeat5;
    goto done4;
done53:;
    value3 = load<U32>(frame, 24);
    value5 = load<U32>(frame, 32);
    value8 = frame + 16u;
    store<U32>(frame, 112, value8);
    value9 = frame + 72u;
    store<U32>(frame, 108, value9);
    value6 = frame + 64u;
    store<U32>(frame, 104, value6);
    store<U32>(frame, 100, value9);
    store<U32>(frame, 96, value8);
    store<U32>(frame, 92, value6);
    store<U32>(frame, 88, value8);
    store<U32>(frame, 84, value9);
    store<U32>(frame, 80, value6);
    value3 = (value5 + (value3 * 28u)) - 28u;
    value5 = load<U8>(value3, 24);
    word0 = value5;
    if (word0 == 255u) goto done20;
    store<U32>(frame, 120, (frame + 80u));
    word0 = frame + 120u;
    word1 = value3;
    word2 = load<U32>(((value5 << 2) + 4557132u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value6 = load<U32>(frame, 60);
    word0 = value6;
    if (word0 != value7) goto repeat51;
    goto done3;
done21:;
    value3 = 0u;
    goto repeat18;
done20:;
    browserhooks413();
    __builtin_trap();
done8:;
    store<U32>(frame, 56, value3);
done7:;
    store<U32>(frame, 60, value3);
    if (value3 != value7) goto repeat5;
done4:;
    browserhooks1782((frame + 40u));
    if (!(load<U32>(frame, 24) == 1u)) {
    done3:;
        wide1 = load<U64>(arg1, 0);
        store<U64>(frame, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(376730u, frame);
    }
    value7 = load<U32>(arg2, 4);
    if (!value7) goto done72;
    value5 = U32(load<U8>(arg3, 12));
    arg3 = U32(load<U8>(arg3, 11));
    arg1 = load<U32>(arg2, 12);
    value3 = arg1;
    word0 = value3;
    arg2 = value7 & 7u;
    if (arg2) {
        value8 = 0u;
        value3 = arg1;
        do {
            store<U8>(value3, 29, value5);
            store<U8>(value3, 28, arg3);
            value3 = value3 + 32u;
            ++value8;
            word0 = value8;
        } while (word0 != arg2);
    }
    if (((value7 - 1u) & 134217727u) <= 6u) goto done72;
    arg1 = arg1 + (value7 << 5);
    do {
        store<U8>(value3, 29, value5);
        store<U8>(value3, 28, arg3);
        store<U8>(value3, 253, value5);
        store<U8>(value3, 252, arg3);
        store<U8>(value3, 221, value5);
        store<U8>(value3, 220, arg3);
        store<U8>(value3, 189, value5);
        store<U8>(value3, 188, arg3);
        store<U8>(value3, 157, value5);
        store<U8>(value3, 156, arg3);
        store<U8>(value3, 125, value5);
        store<U8>(value3, 124, arg3);
        store<U8>(value3, 93, value5);
        store<U8>(value3, 92, arg3);
        store<U8>(value3, 61, value5);
        store<U8>(value3, 60, arg3);
        value3 = value3 + 256u;
        word0 = value3;
    } while (word0 != arg1);
done72:;
    store<U32>(frame, 24, 0u);
    freeblock(load<U32>(frame, 32));
    clientmem::popframe(frame, 128);
}

// 原函式 534
void indirect534(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(input, 8);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 538
void indirect538(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    word0 = owners370((input + 280u));
    word0 = browserhooks398((input + 244u));
    value1 = load<U32>(input, 208);
    store<U32>(input, 208, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 176}.release();
    textview{input, 124}.release();
    if (S32(load<S8>(input, 75)) < 0) {
        freeblock((load<U32>((input + 64u), 0u)));
    }
    value2 = load<U32>(input, 32);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 40);
        value3 = load<U32>(input, 36);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 40);
            goto done7;
        }
        store<U32>(value2, 4, value1);
    done7:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 40, 0u);
        store<U64>(input, 32, 0ull);
    }
}

// 原函式 556
void indirect556(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word3;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U64 value5 = 0;
    value2 = load<U32>(arg1, 12);
    if (value2 & 1u) {
        allocatedblock = newblock(24u);
        word0 = load<U32>(arg1, 36);
        value3 = load<U32>(word0, 4);
        store<U32>(allocatedblock, 0, 4553140u);
        store<U32>(allocatedblock, 4, value3);
        value3 = load<U32>(arg1, 0);
        store<U32>((allocatedblock + 8u), 0u, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        value5 = load<U64>(arg1, 4);
        store<U64>(allocatedblock, 12, value5);
        value3 = U32(value5);
        word3 = load<U32>(value3, 0);
        word3 = load<U32>(word3, 20);
        store<U8>(allocatedblock, 20, reinterpret_cast<U32(*)(U32, U32)>(word3)(value3, arg2));
        store<U32>(load<U32>(arg1, 36), 4u, allocatedblock);
        goto done2;
    }
    if (value2 & 8u) {
        allocatedblock2 = newblock(24u);
        word0 = load<U32>(arg1, 36);
        value3 = load<U32>(word0, 4);
        store<U32>(allocatedblock2, 0, 4553164u);
        store<U32>(allocatedblock2, 4, value3);
        value3 = load<U32>(arg1, 0);
        store<U32>((allocatedblock2 + 8u), 0u, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        value5 = load<U64>(arg1, 4);
        store<U8>(allocatedblock2, 20, arg2);
        store<U64>(allocatedblock2, 12, value5);
        store<U32>(load<U32>(arg1, 36), 4u, allocatedblock2);
        goto done2;
    }
    allocatedblock3 = newblock(12u);
    value3 = load<U32>(arg1, 36);
    value4 = load<U32>(value3, 4);
    store<U8>(allocatedblock3, 8, arg2);
    store<U32>(allocatedblock3, 0, 4553188u);
    store<U32>(allocatedblock3, 4, value4);
    store<U32>(value3, 4, allocatedblock3);
done2:;
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
}

// 原函式 559
void indirect559(U32 arg1, U64 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 20);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U64)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 570
void indirect570(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    if (arg1 == arg2) goto done2;
    value2 = load<U32>(arg2, 16);
    value4 = load<U32>(arg1, 16);
    if (arg1 == value4) {
        if (arg2 == value2) {
            word0 = arg1;
            word1 = frame;
            word2 = load<U32>(arg1, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value2 = load<U32>(arg1, 16);
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg1, 16, 0u);
            value2 = load<U32>(arg2, 16);
            word0 = value2;
            word1 = arg1;
            word2 = load<U32>(value2, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value2 = load<U32>(arg2, 16);
            word0 = value2;
            word1 = load<U32>(value2, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 16, 0u);
            store<U32>(arg1, 16, arg1);
            word0 = frame;
            word1 = arg2;
            word2 = load<U32>(frame, 0);
            word2 = load<U32>(word2, 12);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            word0 = frame;
            word1 = load<U32>(frame, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            store<U32>(arg2, 16, arg2);
            goto done2;
        }
        word0 = arg1;
        word1 = arg2;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value2 = load<U32>(arg1, 16);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(arg1, 16, load<U32>(arg2, 16));
        store<U32>(arg2, 16, arg2);
        goto done2;
    }
    if (arg2 == value2) {
        word0 = arg2;
        word1 = arg1;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(arg2, 16, load<U32>(arg1, 16));
        store<U32>(arg1, 16, arg1);
        goto done2;
    }
    store<U32>(arg1, 16, value2);
    store<U32>(arg2, 16, value4);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 574
U32 indirect574(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    U64 value4 = 0;
    store<U32>(arg1, 16, load<U32>(arg2, 16));
    store<U8>(arg1, 36, U32(load<U8>(arg2, 36)));
    store<U64>(arg1, 28, load<U64>(arg2, 28));
    store<U64>(arg1, 20, load<U64>(arg2, 20));
    store<U32>(arg1, 48, load<U32>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U32>(arg2, 48, 0u);
    store<U64>(arg2, 40, 0ull);
    store<U64>(arg1, 60, load<U64>(arg2, 60));
    store<U64>(arg1, 52, load<U64>(arg2, 52));
    store<U8>(arg1, 84, U32(load<U8>(arg2, 84)));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U64>(arg1, 68, load<U64>(arg2, 68));
    store<U64>(arg1, 88, load<U64>(arg2, 88));
    store<U32>(arg1, 96, load<U32>(arg2, 96));
    store<U64>(arg2, 88, 0ull);
    store<U32>(arg2, 96, 0u);
    store<U64>(arg1, 108, load<U64>(arg2, 108));
    store<U64>(arg1, 100, load<U64>(arg2, 100));
    store<U32>(arg1, 116, load<U32>(arg2, 116));
    value4 = load<U64>(arg2, 120);
    store<U32>(arg1, 136, 0u);
    store<U64>(arg1, 128, 0ull);
    store<U64>(arg1, 120, value4);
    store<U32>(arg1, 128, load<U32>(arg2, 128));
    store<U32>(arg1, 132, load<U32>(arg2, 132));
    store<U32>(arg1, 136, load<U32>(arg2, 136));
    store<U32>(arg2, 136, 0u);
    store<U64>(arg2, 128, 0ull);
    value2 = load<U32>(arg2, 160);
    if (!value2) {
        store<U32>(arg1, 160, 0u);
        goto done2;
    }
    if ((arg2 + 144u) == value2) {
        value2 = arg1 + 144u;
        store<U32>(arg1, 160, value2);
        value3 = load<U32>(arg2, 160);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U32>(arg1, 160, value2);
    store<U32>(arg2, 160, 0u);
done2:;
    store<U64>(arg1, 168, load<U64>(arg2, 168));
    store<U32>((recordwriters367((arg1 + 176u), (arg2 + 176u))), 0u, 4428252u);
    store<U16>(arg1, 804, U32(load<U16>(arg2, 804)));
    store<U32>(arg1, 824, load<U32>(arg2, 824));
    store<U8>(arg1, 844, U32(load<U8>(arg2, 844)));
    store<U64>(arg1, 836, load<U64>(arg2, 836));
    store<U64>(arg1, 828, load<U64>(arg2, 828));
    store<U32>(arg1, 856, load<U32>(arg2, 856));
    store<U64>(arg1, 848, load<U64>(arg2, 848));
    store<U32>(arg2, 856, 0u);
    store<U64>(arg2, 848, 0ull);
    store<U64>(arg1, 868, load<U64>(arg2, 868));
    store<U64>(arg1, 860, load<U64>(arg2, 860));
    store<U8>(arg1, 892, U32(load<U8>(arg2, 892)));
    store<U64>(arg1, 884, load<U64>(arg2, 884));
    store<U64>(arg1, 876, load<U64>(arg2, 876));
    store<U64>(arg1, 896, load<U64>(arg2, 896));
    store<U32>(arg1, 904, load<U32>(arg2, 904));
    store<U64>(arg2, 896, 0ull);
    store<U32>(arg2, 904, 0u);
    store<U64>(arg1, 916, load<U64>(arg2, 916));
    store<U64>(arg1, 908, load<U64>(arg2, 908));
    store<U32>(arg1, 924, load<U32>(arg2, 924));
    value4 = load<U64>(arg2, 928);
    store<U32>(arg1, 944, 0u);
    store<U64>(arg1, 936, 0ull);
    store<U64>(arg1, 928, value4);
    store<U32>(arg1, 936, load<U32>(arg2, 936));
    store<U32>(arg1, 940, load<U32>(arg2, 940));
    store<U32>(arg1, 944, load<U32>(arg2, 944));
    store<U32>(arg2, 944, 0u);
    store<U64>(arg2, 936, 0ull);
    value2 = load<U32>(arg2, 968);
    if (!value2) {
        store<U32>(arg1, 968, 0u);
        goto done5;
    }
    if ((arg2 + 952u) == value2) {
        value2 = arg1 + 952u;
        store<U32>(arg1, 968, value2);
        value3 = load<U32>(arg2, 968);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    store<U32>(arg1, 968, value2);
    store<U32>(arg2, 968, 0u);
done5:;
    store<U64>(arg1, 976, load<U64>(arg2, 976));
    store<U32>((recordwriters367((arg1 + 984u), (arg2 + 984u))), 0u, 4428252u);
    store<U16>(arg1, 1612, U32(load<U16>(arg2, 1612)));
    store<U32>(arg1, 1632, load<U32>(arg2, 1632));
    store<U8>((arg1 + 1652u), 0u, U32(load<U8>((arg2 + 1652u), 0u)));
    store<U64>((arg1 + 1644u), 0u, (load<U64>((arg2 + 1644u), 0u)));
    store<U64>(arg1, 1636, load<U64>(arg2, 1636));
    value2 = arg2 + 1664u;
    store<U32>((arg1 + 1664u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 1656, load<U64>(arg2, 1656));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 1656, 0ull);
    store<U64>((arg1 + 1676u), 0u, (load<U64>((arg2 + 1676u), 0u)));
    store<U64>(arg1, 1668, load<U64>(arg2, 1668));
    store<U8>((arg1 + 1700u), 0u, U32(load<U8>((arg2 + 1700u), 0u)));
    store<U64>((arg1 + 1692u), 0u, (load<U64>((arg2 + 1692u), 0u)));
    store<U64>(arg1, 1684, load<U64>(arg2, 1684));
    store<U64>(arg1, 1704, load<U64>(arg2, 1704));
    value2 = arg2 + 1712u;
    store<U32>((arg1 + 1712u), 0u, load<U32>(value2, 0));
    store<U64>(arg2, 1704, 0ull);
    store<U32>(value2, 0, 0u);
    store<U64>((arg1 + 1724u), 0u, (load<U64>((arg2 + 1724u), 0u)));
    store<U64>(arg1, 1716, load<U64>(arg2, 1716));
    store<U32>(arg1, 1732, load<U32>(arg2, 1732));
    value4 = load<U64>(arg2, 1736);
    store<U32>(arg1, 1752, 0u);
    store<U64>(arg1, 1744, 0ull);
    store<U64>(arg1, 1736, value4);
    store<U32>(arg1, 1744, load<U32>(arg2, 1744));
    store<U32>(arg1, 1748, load<U32>(arg2, 1748));
    store<U32>(arg1, 1752, load<U32>(arg2, 1752));
    store<U32>(arg2, 1752, 0u);
    store<U64>(arg2, 1744, 0ull);
    value2 = load<U32>(arg2, 1776);
    if (!value2) {
        store<U32>(arg1, 1776, 0u);
        goto done8;
    }
    if ((arg2 + 1760u) == value2) {
        value2 = arg1 + 1760u;
        store<U32>(arg1, 1776, value2);
        value3 = load<U32>(arg2, 1776);
        word0 = value3;
        word1 = value2;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done8;
    }
    store<U32>(arg1, 1776, value2);
    store<U32>(arg2, 1776, 0u);
done8:;
    store<U64>(arg1, 1784, load<U64>(arg2, 1784));
    store<U32>((recordwriters367((arg1 + 1792u), (arg2 + 1792u))), 0u, 4428252u);
    store<U16>(arg1, 2420, U32(load<U16>(arg2, 2420)));
    store<U32>(arg1, 2428, load<U32>(arg2, 2428));
    word0 = copymemory((arg1 + 2432u), (arg2 + 2432u), 148u);
    return arg1;
}

// 原函式 575
void indirect575(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    word0 = owners370((input + 1792u));
    value1 = load<U32>(input, 1776);
    word0 = value1;
    value2 = input + 1760u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 1744, 0u);
    freeblock(load<U32>(input, 1752));
    textview{input, 1704}.release();
    textview{input, 1656}.release();
    word0 = owners370((input + 984u));
    value1 = load<U32>(input, 968);
    word0 = value1;
    value2 = input + 952u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done8;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done8:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 936, 0u);
    freeblock(load<U32>(input, 944));
    textview{input, 896}.release();
    textview{input, 848}.release();
    word0 = owners370((input + 176u));
    value1 = load<U32>(input, 160);
    word0 = value1;
    value2 = input + 144u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done13;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done13:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 128, 0u);
    freeblock(load<U32>(input, 136));
    textview{input, 88}.release();
    textview{input, 40}.release();
}

// 原函式 578
void indirect578(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(input, 4);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 583
void indirect583(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2, word3;
    U64 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value8 = load<U32>(arg1, 0);
    value9 = value8 + 1u;
    if (word0 >= value9) {
        value6 = load<U32>(arg1, 8);
        goto done2;
    }
    value3 = value2 ? (value2 << 1) : 1u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value9);
    value10 = load<U32>(arg1, 8);
    value6 = allocblock((value2 * 924u));
    if (value8) {
        value12 = load<U64>(4554600u, 0);
        value13 = load<U64>(4554192u, 0);
        do {
            value3 = value7 * 924u;
            value5 = value6 + value3;
            store<U8>(value5, 920, 255u);
            store<U8>(value5, 0, 0u);
            value3 = value3 + value10;
            value11 = load<U8>(value3, 920);
            if (value11 == 255u) goto done7;
            store<U64>(frame, 8, value12);
            word0 = frame;
            word1 = value5;
            word2 = value3;
            word3 = load<U32>(((frame + 8u) + (value11 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            store<U8>(value5, 920, U32(load<U8>(value3, 920)));
            value5 = load<U8>(value3, 920);
            if (value5 == 255u) goto done7;
            store<U64>(frame, 8, value13);
            word0 = frame;
            word1 = value3;
            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        done7:;
            store<U8>(value3, 920, 255u);
            ++value7;
            word0 = value7;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value10);
    store<U32>(arg1, 8, value6);
    store<U32>(arg1, 4, value2);
done2:;
    value2 = value6 + (value8 * 924u);
    store<U64>(value2, 0, load<U64>(arg2, 0));
    store<U64>(value2, 8, load<U64>(arg2, 8));
    store<U32>(value2, 24, load<U32>(arg2, 24));
    store<U64>(value2, 16, load<U64>(arg2, 16));
    store<U32>(value2, 52, load<U32>(arg2, 52));
    store<U64>(value2, 44, load<U64>(arg2, 44));
    store<U64>(value2, 36, load<U64>(arg2, 36));
    store<U64>(value2, 28, load<U64>(arg2, 28));
    store<F32>(value2, 56, load<F32>(arg2, 56));
    value3 = value2 + 316u;
    store<U32>(value3, 0, (value2 + 60u));
    store<U64>(value2, 320, 274877906944ull);
    word0 = browserhooks502(value3, (arg2 + 316u));
    store<U64>(value2, 364, 274877906944ull);
    value3 = value2 + 360u;
    store<U32>(value3, 0, (value2 + 328u));
    word0 = browserhooks501(value3, (arg2 + 360u));
    store<U64>(value2, 440, 137438953472ull);
    value3 = value2 + 436u;
    store<U32>(value3, 0, (value2 + 372u));
    word0 = browserhooks500(value3, (arg2 + 436u));
    store<U32>(value2, 463, load<U32>(arg2, 463));
    store<U64>(value2, 456, load<U64>(arg2, 456));
    store<U64>(value2, 448, load<U64>(arg2, 448));
    store<U8>(value2, 476, 0u);
    store<U8>(value2, 468, 0u);
    if (load<U8>(arg2, 476)) {
        value3 = load<U32>(arg2, 468);
        store<U32>(arg2, 468, 0u);
        store<U32>(value2, 468, value3);
        value3 = U32(load<U16>(arg2, 472));
        store<U8>(value2, 476, 1u);
        store<U16>(value2, 472, value3);
    }
    store<U8>(value2, 484, 0u);
    store<U8>(value2, 480, 0u);
    if (load<U8>(arg2, 484)) {
        store<U32>(value2, 480, load<U32>(arg2, 480));
        store<U32>(arg2, 480, 4294967295u);
        store<U8>(value2, 484, 1u);
    }
    store<U64>(value2, 748, 274877906944ull);
    value3 = value2 + 744u;
    store<U32>(value3, 0, (value2 + 488u));
    word0 = browserhooks502(value3, (arg2 + 744u));
    store<U64>(value2, 792, 274877906944ull);
    value3 = value2 + 788u;
    store<U32>(value3, 0, (value2 + 756u));
    word0 = browserhooks501(value3, (arg2 + 788u));
    store<U64>(value2, 868, 137438953472ull);
    value3 = value2 + 864u;
    store<U32>(value3, 0, (value2 + 800u));
    word0 = browserhooks500(value3, (arg2 + 864u));
    store<U32>(value2, 891, load<U32>(arg2, 891));
    store<U64>(value2, 884, load<U64>(arg2, 884));
    store<U64>(value2, 876, load<U64>(arg2, 876));
    store<U8>(value2, 904, 0u);
    store<U8>(value2, 896, 0u);
    if (load<U8>(arg2, 904)) {
        value3 = load<U32>(arg2, 896);
        store<U32>(arg2, 896, 0u);
        store<U32>(value2, 896, value3);
        value3 = U32(load<U16>(arg2, 900));
        store<U8>(value2, 904, 1u);
        store<U16>(value2, 900, value3);
    }
    store<U8>(value2, 912, 0u);
    store<U8>(value2, 908, 0u);
    if (load<U8>(arg2, 912)) {
        store<U32>(value2, 908, load<U32>(arg2, 908));
        store<U32>(arg2, 908, 4294967295u);
        store<U8>(value2, 912, 1u);
    }
    arg2 = U32(load<U8>(arg2, 916));
    store<U8>(value2, 920, 0u);
    store<U8>(value2, 916, arg2);
    store<U32>(arg1, 0, value9);
    clientmem::popframe(frame, 16);
}

// 原函式 595
void indirect595(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(input, 12);
    value1 = load<U32>(input, 4);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 12);
    }
    store<U32>(input, 4, 0u);
    freeblock(value4);
    clientmem::popframe(frame, 16);
}

// 原函式 604
void indirect604(U32 arg1, U32 arg2, F64 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word3;
    F64 value6 = 0, value7 = 0, decimal2, decimal1, decimal0, decimal3;
    F64 decimal4;
    frame = clientmem::pushframe(512);
    word0 = frame + 496u;
    word1 = arg2;
    decimal2 = arg3;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    store<U64>(frame, 472, load<U64>(arg4, 8));
    store<U64>(frame, 464, load<U64>(arg4, 0));
    decimal1 = load<F64>(arg4, 0);
    store<F64>(frame, 480, (decimal1 + load<F64>(frame, 504)));
    decimal1 = load<F64>(arg4, 8);
    store<F64>(frame, 488, (decimal1 - load<F64>(frame, 496)));
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    arg2 = fillmemory(frame, 0u, 448u);
    store<U8>(arg2, 454, 0u);
    store<U16>(arg2, 455, 256u);
    store<U32>(arg2, 448, 0u);
    word3 = load<U32>(arg5, 0);
    word3 = load<U32>(word3, 48);
    arg5 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg5, arg2, (arg2 + 464u));
    switch (arg5) {
        case 0: goto done4;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done4;
        default: goto done3;
    }
done4:;
    store<U8>(arg1, 24, 0u);
    store<U64>(arg1, 16, 13830554455654793216ull);
    store<U64>(arg1, 8, 9221120237041090560ull);
    store<U64>(arg1, 0, 9221120237041090560ull);
    goto done2;
done3:;
    store<F64>(arg1, 16, load<F64>(arg2, 240));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    if (arg5 != 2u) goto done5;
    decimal0 = load<F64>(arg2, 16);
    arg3 = load<F64>(arg4, 0);
    value6 = decimal0 - arg3;
    decimal0 = value6 * value6;
    decimal1 = load<F64>(arg2, 24);
    value6 = load<F64>(arg4, 8);
    value7 = decimal1 - value6;
    decimal0 = decimal0 + (value7 * value7);
    arg3 = load<F64>(arg1, 0) - arg3;
    decimal1 = arg3 * arg3;
    arg3 = load<F64>(arg1, 8) - value6;
    if (!U32(decimal0 < (decimal1 + (arg3 * arg3)))) goto done5;
    store<F64>(arg1, 16, load<F64>(arg2, 248));
    store<U64>(arg1, 0, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 24));
done5:;
    decimal1 = load<F64>(arg4, 0);
    decimal2 = load<F64>(arg4, 8);
    decimal3 = load<F64>(arg1, 0);
    decimal4 = load<F64>(arg1, 8);
    store<U8>(arg1, 24, values529(decimal1, decimal2, decimal3, decimal4));
done2:;
    clientmem::popframe(arg2, 512);
}

// 原函式 612
void indirect612(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
    F32 value11 = 0, real1;
    U64 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(80);
    store<F32>(frame, 56, arg4);
    store<U32>(frame, 60, arg2);
    value7 = load<U32>(arg1, 4);
    if (!value7) goto done3;
    arg4 = 0.0f;
    arg2 = 0u;
    do {
        browserhooks562((frame + 8u), arg1, arg2);
        value11 = load<F32>(frame, 8);
        arg4 = U32(arg4 < value11) ? value11 : arg4;
        ++arg2;
        word0 = arg2;
    } while (word0 != value7);
    arg2 = load<U32>(arg1, 4);
    word0 = arg2;
    if (!word0) goto done3;
    arg1 = load<U32>(arg1, 12);
    value7 = arg1 + (arg2 << 5);
    value12 = load<U64>(4432032u, 0);
    value13 = load<U64>(4432024u, 0);
repeat5:;
    store<F32>(frame, 52, arg3);
    switch ((U32(load<U8>(arg1, 29)) - 1u)) {
        case 0: goto done8;
        case 1: goto done7;
        default: goto done6;
    }
done8:;
    store<F32>(frame, 52, (((arg4 - load<F32>(arg1, 12)) * 0.5f) + arg3));
    goto done6;
done7:;
    store<F32>(frame, 52, ((arg4 - load<F32>(arg1, 12)) + arg3));
done6:;
    store<U32>(frame, 48, 0u);
    if (U32(load<U8>(arg1, 28)) == 2u) {
        value5 = load<U32>(arg1, 0);
        if (!value5) goto done9;
        arg2 = load<U32>(arg1, 8);
        value5 = arg2 + (value5 * 56u);
        do {
            store<U32>(frame, 64, (frame + 48u));
            value6 = load<U8>(arg2, 52);
            if (value6 == 255u) goto done2;
            store<U32>(frame, 72, (frame + 64u));
            store<U64>(frame, 8, value13);
            word0 = frame + 72u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 8u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            arg2 = arg2 + 56u;
            word0 = arg2;
        } while (word0 != value5);
    }
    value5 = load<U32>(arg1, 0);
    if (!value5) goto done9;
    arg2 = load<U32>(arg1, 8);
    value5 = arg2 + (value5 * 56u);
    do {
        store<U32>(frame, 32, arg1);
        store<U32>(frame, 12, arg1);
        value6 = frame + 52u;
        store<U32>(frame, 44, value6);
        value8 = frame + 60u;
        store<U32>(frame, 40, value8);
        value9 = frame + 48u;
        store<U32>(frame, 36, value9);
        value10 = frame + 56u;
        store<U32>(frame, 28, value10);
        store<U32>(frame, 24, value6);
        store<U32>(frame, 20, value8);
        store<U32>(frame, 16, value9);
        store<U32>(frame, 8, value10);
        value6 = load<U8>(arg2, 52);
        if (value6 == 255u) goto done2;
        store<U32>(frame, 64, (frame + 8u));
        store<U64>(frame, 72, value12);
        word0 = frame + 64u;
        word1 = arg2 + 4u;
        word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg2 = arg2 + 56u;
        word0 = arg2;
    } while (word0 != value5);
done9:;
    real1 = load<F32>(arg1, 16);
    store<F32>(frame, 56, (real1 + load<F32>(frame, 56)));
    arg1 = arg1 + 32u;
    if (arg1 != value7) goto repeat5;
done3:;
    clientmem::popframe(frame, 80);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 625
U32 indirect625(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2, word3;
    U64 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(176);
    store<U8>(arg1, 0, 0u);
    store<U32>(arg1, 12, 0u);
    value9 = arg1 + 4u;
    store<U64>(value9, 0, 0ull);
    value11 = arg2 + 8u;
    value13 = load<U64>(4429144u, 0);
    value10 = (frame + 104u) | 4u;
    value7 = (frame + 48u) | 4u;
    value6 = frame + 20u;
    value12 = load<U64>(4429136u, 0);
repeat2:;
    store<U64>(frame, 104, 0ull);
    store<U8>(frame, 124, 0u);
    store<U64>(frame, 109, 0ull);
    store<U16>(frame, 132, 2u);
    store<U32>(frame, 128, 0u);
    indirect488(value9, (frame + 104u));
    value4 = load<U32>(frame, 112);
    value5 = load<U32>(frame, 104);
    if (!value5) goto done3;
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 0, value12);
            word0 = frame + 168u;
            word1 = value4 + 4u;
            word2 = load<U32>((frame + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done3;
    value5 = value4 + (value5 * 56u);
    do {
        value8 = load<U8>(value3, 52);
        if (value8 != 255u) {
            store<U64>(frame, 0, value12);
            word0 = frame + 168u;
            word1 = value3 + 4u;
            word2 = load<U32>((frame + (value8 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value8 = load<U8>(value3, 108);
        if (value8 != 255u) {
            store<U64>(frame, 0, value12);
            word0 = frame + 168u;
            word1 = value3 + 60u;
            word2 = load<U32>((frame + (value8 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done3:;
    freeblock(value4);
    value4 = load<U32>(arg2, 4);
    if (value4) {
        value3 = load<U32>(arg2, 0);
        value8 = value3 + (value4 * 48u);
        do {
            store<U64>(frame, 40, 4719772410523796111ull);
            store<U8>(frame, 37, 0u);
            store<U16>(frame, 35, 0u);
            store<U8>(frame, 20, 0u);
            store<U32>(frame, 31, 4294967040u);
            store<U8>(frame, 4, U32(load<U8>(value3, 4)));
            store<U32>(frame, 0, load<U32>(value3, 0));
            store<U8>(frame, 16, U32(load<U8>(value3, 16)));
            store<U64>(frame, 8, load<U64>(value3, 8));
            if (frame == value3) goto done11;
            if (S32(load<S8>(value3, 31)) >= 0) {
                store<U64>(value6, 0, load<U64>(value3, 20));
                store<U32>(value6, 8, load<U32>(value3, 28));
                goto done11;
            }
            word1 = load<U32>(value3, 20);
            word2 = load<U32>(value3, 24);
            word0 = assigninlinetext(value6, word1, word2);
        done11:;
            store<U16>(frame, 32, U32(load<U16>(value3, 32)));
            store<U8>(frame, 34, U32(load<U8>(value3, 34)));
            store<U8>(frame, 37, U32(load<U8>(value3, 37)));
            store<U16>(frame, 35, U32(load<U16>(value3, 35)));
            store<F32>(frame, 40, load<F32>(value3, 40));
            store<F32>(frame, 44, load<F32>(value3, 44));
            store<U8>(value7, 16, U32(load<U8>(frame, 16)));
            store<U64>(value7, 8, load<U64>(frame, 8));
            store<U64>(value7, 0, load<U64>(frame, 0));
            store<U32>(frame, 80, load<U32>(value6, 8));
            store<U64>(frame, 72, load<U64>(value6, 0));
            store<U64>(value6, 0, 0ull);
            store<U32>(value6, 8, 0u);
            store<U64>(frame, 92, load<U64>(frame, 40));
            store<U64>(frame, 84, load<U64>(frame, 32));
            store<U8>(frame, 100, 0u);
            value4 = load<U32>(value9, 0);
            if (value4) {
                store<U8>(frame, 156, 255u);
                value5 = 0u;
                store<U8>(frame, 108, 0u);
                --value4;
                goto done14;
            }
            value5 = load<U32>(arg1, 12);
            if (load<U32>(arg1, 8)) {
                value4 = value5;
                goto done16;
            }
            value4 = allocblock(64u);
            freeblock(value5);
            store<U32>(arg1, 12, value4);
            store<U32>(arg1, 8, 2u);
        done16:;
            store<U64>(value4, 24, 0ull);
            store<U64>(value4, 0, 0ull);
            store<U64>(value4, 16, 0ull);
            store<U64>(value4, 8, 0ull);
            store<U8>(value4, 28, 2u);
            store<U32>(value9, 0, 1u);
            value4 = 0u;
            store<U8>(frame, 108, 0u);
            store<U8>(frame, 156, 255u);
            value5 = load<U8>(frame, 100);
            if (!(value5 == 255u)) {
            done14:;
                store<U64>(frame, 168, value13);
                word0 = frame + 160u;
                word1 = value10;
                word2 = value7;
                word3 = load<U32>(((frame + 168u) + (value5 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                store<U8>(frame, 156, U32(load<U8>(frame, 100)));
            }
            indirect683(load<U32>(arg1, 12), value4, (frame + 104u));
            value4 = load<U8>(frame, 156);
            word0 = value4;
            if (word0 != 255u) {
                store<U64>(frame, 168, value12);
                word0 = frame + 160u;
                word1 = value10;
                word2 = load<U32>(((frame + 168u) + (value4 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            value4 = load<U8>(frame, 100);
            word0 = value4;
            if (word0 != 255u) {
                store<U64>(frame, 104, value12);
                word0 = frame + 168u;
                word1 = value7;
                word2 = load<U32>(((frame + 104u) + (value4 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(frame, 100, 255u);
            textview{frame, 20}.release();
            value3 = value3 + 48u;
            word0 = value3;
        } while (word0 != value8);
    }
    arg2 = arg2 + 8u;
    if (arg2 != value11) goto repeat2;
    clientmem::popframe(frame, 176);
    return arg1;
}

// 原函式 632
void indirect632(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    if (input) {
        word0 = input;
        word1 = load<U32>(6563348u, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(input, 64, 1u);
        store<U64>(input, 56, 1ull);
        word0 = input;
        word1 = load<U32>(6563352u, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(input, 84);
        if (value1) {
            value3 = load<U32>(value1, 148);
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
        }
        value1 = load<U32>(input, 80);
        if (value1) {
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        value1 = load<U32>(input, 72);
        if (value1) {
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        value2 = load<U32>(input, 52);
        if (value2) {
            value1 = load<U32>(value2, 260);
            if (value1) {
                reinterpret_cast<void(*)(U32)>(value1)(value2);
            }
            value4 = load<U32>(value2, 168);
            if (value4) {
                value1 = load<U32>(value4, 0);
                if (value1) {
                    do {
                        value3 = load<U32>(value1, 8);
                        word0 = value1;
                        word1 = clientstate::freehook::get();
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                        clientstate::allocations::set((clientstate::allocations::get() - 1u));
                        value1 = value3;
                    } while (value1);
                }
                value1 = load<U32>(value4, 8);
                if (value1) {
                    do {
                        value3 = load<U32>(value1, 8);
                        word0 = value1;
                        word1 = clientstate::freehook::get();
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                        clientstate::allocations::set((clientstate::allocations::get() - 1u));
                        value1 = value3;
                    } while (value1);
                }
                word0 = value4;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value1 = load<U32>(value2, 176);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value1 = load<U32>(value2, 188);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value1 = load<U32>(value2, 244);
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
        }
        value1 = load<U32>(input, 0);
        if (!value1) goto done17;
        value1 = (value1 << 2) + 6563420u;
        if (load<U32>(value1, 0) != input) goto done17;
        store<U32>(value1, 0, 0u);
    done17:;
        if (load<U32>(input, 96)) {
            word0 = input;
            word1 = load<U32>(6563344u, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value2 = load<U32>(input, 92);
        if (value2) {
            value1 = load<U32>(value2, 0);
            if (value1) {
                do {
                    value3 = load<U32>(value1, 8);
                    word0 = value1;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    value1 = value3;
                } while (value1);
            }
            value1 = load<U32>(value2, 8);
            if (value1) {
                do {
                    value3 = load<U32>(value1, 8);
                    word0 = value1;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                    value1 = value3;
                } while (value1);
            }
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = input;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
}

// 原函式 669
U32 indirect669(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    store<U32>(input, 0, 4597736u);
    value1 = load<U32>(input, 4);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 678
void indirect678(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U64 value19 = 0;
    frame = clientmem::pushframe(256);
    store<U32>(frame, 236, arg2);
    if (arg1) {
        store<U64>(frame, 224, load<U64>(arg2, 16));
        store<U64>(frame, 216, load<U64>(arg2, 8));
        store<U64>(frame, 208, load<U64>(arg2, 0));
        if (!U32(load<U8>((arg1 + 64u), 0u))) goto done4;
        value9 = load<F32>(arg1, 52);
        value13 = load<F32>(arg1, 48);
        store<U8>(arg2, 48, 1u);
        value15 = load<F32>(arg2, 20);
        value16 = value15 * 0.0f;
        value10 = load<F32>(arg2, 4);
        value11 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value16 + ((value10 * 0.0f) + value11)));
        value17 = load<F32>(arg2, 16);
        value18 = value17 * 0.0f;
        value12 = load<F32>(arg2, 0);
        value14 = load<F32>(arg2, 8);
        store<F32>(arg2, 8, (value18 + ((value12 * 0.0f) + value14)));
        store<F32>(arg2, 0, (value18 + (value12 + (value14 * 0.0f))));
        value13 = -value13;
        store<F32>(arg2, 20, (value15 + ((value10 * value13) - (value11 * value9))));
        store<F32>(arg2, 16, (value17 + ((value12 * value13) - (value14 * value9))));
        store<F32>(arg2, 4, (value16 + (value10 + (value11 * 0.0f))));
        store<U8>(frame, 240, 0u);
        word0 = 0u;
        value3 = load<U32>(arg1, 36);
        if (!value3) goto done3;
        value4 = load<U32>(arg1, 44);
        value5 = value4 + (value3 << 2);
        value19 = load<U64>(4428624u, 0);
    repeat6:;
        value3 = load<U32>(value4, 0);
        store<U32>(frame, 252, (frame + 240u));
        store<U32>(frame, 248, arg1);
        value3 = load<U32>(arg1, 8) + (value3 * 924u);
        value6 = load<U8>(value3, 920);
        if (value6 == 255u) goto done2;
        store<U32>(frame, 8, (frame + 248u));
        store<U64>(frame, 16, value19);
        word0 = frame + 8u;
        word1 = value3;
        word2 = load<U32>(((frame + 16u) + (value6 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (!load<U8>(frame, 240)) {
            value4 = value4 + 4u;
            if (value4 == value5) goto done4;
            goto repeat6;
        }
        savecanvas(load<U32>(arg2, 228));
        word0 = copymemory(((frame + 16u) | 4u), arg2, 184u);
        beginpath(load<U32>(arg2, 228));
        value9 = load<F32>(arg1, 60);
        value10 = load<F32>(arg1, 56);
        value11 = load<F32>(arg1, 52);
        value12 = load<F32>(arg1, 48);
        applytransform(arg2);
        rectpath(load<U32>(arg2, 228), value12, value11, value10, value9);
        clippath(load<U32>(arg2, 228));
        value5 = arg2;
        word0 = 1u;
        goto done3;
    }
    browserhooks436(380314u, 0u);
    __builtin_trap();
done4:;
    value5 = 0u;
    word0 = 0u;
done3:;
    value3 = word0;
    value6 = load<U32>(arg1, 36);
    if (value6) {
        value4 = load<U32>(arg1, 44);
        value6 = value4 + (value6 << 2);
        value19 = load<U64>(4428632u, 0);
        do {
            value7 = load<U32>(value4, 0);
            store<U32>(frame, 12, (frame + 236u));
            store<U32>(frame, 8, arg1);
            value7 = load<U32>(arg1, 8) + (value7 * 924u);
            value8 = load<U8>(value7, 920);
            if (value8 == 255u) goto done2;
            store<U32>(frame, 240, (frame + 8u));
            store<U64>(frame, 248, value19);
            word0 = frame + 240u;
            word1 = value7;
            word2 = load<U32>(((frame + 248u) + (value8 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 != value6);
    }
    if (value3) {
        arg1 = copymemory(value5, ((frame + 16u) | 4u), 178u);
        beginpath(load<U32>(arg1, 228));
        restorecanvas(load<U32>(arg1, 228));
    }
    store<U64>(arg2, 0, load<U64>(frame, 208));
    store<U64>(arg2, 16, load<U64>(frame, 224));
    store<U64>(arg2, 8, load<U64>(frame, 216));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 256);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 681
U32 indirect681(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1, word2;
    if (!load<U32>(input, 104)) goto done2;
    word0 = input;
    word1 = 0u;
    word2 = load<U32>(input, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (!load<U32>(input, 104)) goto done2;
    store<U32>(input, 104, 0u);
    value2 = load<U32>(input, 96);
    if (!value2) goto done2;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    if (load<U8>(input, 232)) {
        word0 = browserhooks903((input + 128u));
    }
    textview{input, 108}.release();
    store<U32>(input, 0, 4427896u);
    value1 = load<U32>(input, 96);
    word0 = value1;
    value2 = input + 80u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done6;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done6:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 72);
    word0 = value1;
    value2 = input + 56u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done9;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done9:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 48);
    word0 = value1;
    value2 = input + 32u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done12;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done12:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done15;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done15:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 683
void indirect683(U32 arg1, U32 arg2, U32 arg3) {
    U32 scratch3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0;
    U32 framebase;
    U32 value9 = 0, value10 = 0, value12 = 0, word0, word1;
    U32 allocatedblock;
    U32 word2, word3;
    F32 value13 = 0, real0;
    U64 value14 = 0;
    frame = clientmem::pushframe(32);
    value4 = arg1 + (arg2 << 5);
    arg1 = value4;
    word0 = arg1;
    if (load<U8>(word0, 20)) {
        store<U8>(arg1, 20, 0u);
    }
    value5 = load<U32>(value4, 0);
    if (load<U8>(arg3, 52)) goto done4;
    if (!value5) {
        value5 = 0u;
        goto done4;
    }
    arg1 = (load<U32>(value4, 8) + (value5 * 56u)) - 56u;
    word0 = arg1;
    if (load<U8>(word0, 52)) goto done4;
    real0 = load<F32>(arg3, 48);
    if (real0 != load<F32>(arg1, 48)) goto done4;
    word0 = load<U8>(arg3, 36);
    scratch3 = arg1 + 4u;
    word1 = scratch3;
    if (word0 != U32(load<U8>(word1, 32))) goto done4;
    word0 = load<U8>(arg3, 37);
    if (word0 != U32(load<U8>(scratch3, 33))) goto done4;
    word0 = load<U8>(arg3, 38);
    if (word0 != U32(load<U8>(scratch3, 34))) goto done4;
    value13 = load<F32>(arg3, 44);
    if (value13 != load<F32>(scratch3, 40)) goto done4;
    if (value13 > 0.0f) {
        word0 = load<U8>(arg3, 39);
        if (word0 != U32(load<U8>(scratch3, 35))) goto done4;
        word0 = load<U8>(arg3, 40);
        if (word0 != U32(load<U8>(scratch3, 36))) goto done4;
        word0 = load<U8>(arg3, 41);
        if (word0 != U32(load<U8>(scratch3, 37))) goto done4;
    }
    value4 = load<U32>(arg3, 28);
    arg1 = U32(load<U8>(arg3, 35));
    value5 = load<U32>(scratch3, 24);
    arg2 = U32(load<U8>(scratch3, 31));
    store<U32>(frame, 16, 0u);
    store<U64>(frame, 8, 0ull);
    value8 = frame + 8u;
    word1 = U32(S32(S8(arg1)) < 0) ? value4 : arg1;
    word1 = word1 + U32(U32(S32(S8(arg2)) < 0) ? value5 : arg2);
    reservetext(value8, word1);
    arg2 = scratch3 + 20u;
    word1 = load<U32>(arg2, 0);
    arg1 = load<U8>(scratch3, 31);
    value4 = S32(S8(arg1)) < 0;
    word2 = load<U32>(scratch3, 24);
    word0 = appendtextbytes(value8, (value4 ? word1 : arg2), (value4 ? word2 : arg1));
    arg1 = arg3 + 24u;
    word1 = load<U32>(arg1, 0);
    word2 = arg1;
    arg1 = load<U8>(arg3, 35);
    value4 = S32(S8(arg1)) < 0;
    word1 = value4 ? word1 : word2;
    word2 = load<U32>(arg3, 28);
    value4 = appendtextbytes(word0, word1, (value4 ? word2 : arg1));
    word0 = load<U32>(scratch3, 24);
    value5 = load<U8>(scratch3, 31);
    value8 = S32((value5 << 24)) >> (24 & 31);
    arg3 = S32(value8) < 0;
    value7 = arg3 ? word0 : value5;
    word0 = value7;
    word1 = load<U32>(value4, 4);
    arg1 = load<U8>(value4, 11);
    word2 = arg1;
    value9 = S32((arg1 << 24)) >> (24 & 31);
    arg1 = S32(value9) < 0;
    word3 = arg1;
    if (word0 != (word3 ? word1 : word2)) goto done8;
    value10 = load<U32>(value4, 0);
    arg1 = arg1 ? value10 : value4;
    if (!arg3) {
        if (!value8) goto done7;
        arg3 = arg2;
        do {
            word0 = load<U8>(arg3, 0);
            if (word0 != U32(load<U8>(arg1, 0))) goto done8;
            ++arg1;
            ++arg3;
            --value5;
        } while (value5);
        goto done7;
    }
    if (!value7) goto done7;
    word0 = load<U32>(arg2, 0);
    if (!(comparebytes((arg3 ? word0 : arg2), arg1, value7))) goto done7;
done8:;
    if (load<U8>(scratch3, 4)) {
        store<U8>(scratch3, 4, 0u);
    }
    if (load<U8>(scratch3, 16)) {
        store<U8>(scratch3, 16, 0u);
    }
    if (S32(value8) < 0) {
        freeblock(load<U32>(arg2, 0));
    }
    store<U64>(arg2, 0, load<U64>(value4, 0));
    store<U32>(arg2, 8, load<U32>(value4, 8));
    goto done3;
done7:;
    if (S32(value9) >= 0) goto done3;
    freeblock(value10);
    goto done3;
done4:;
    arg1 = load<U32>(value4, 4);
    word0 = arg1;
    value9 = value5 + 1u;
    word1 = value9;
    if (word0 < word1) {
        arg1 = arg1 ? (arg1 << 1) : 1u;
        do {
            arg2 = arg1;
            arg1 = arg2 << 1;
        } while (arg2 < value9);
        value10 = load<U32>(value4, 8);
        allocatedblock = allocblock((arg2 * 56u));
        if (load<U32>(value4, 0)) {
            arg1 = 0u;
            value14 = load<U64>(4429136u, 0);
            do {
                framebase = clientmem::pushframe(16);
                value7 = arg1 * 56u;
                value8 = allocatedblock + value7;
                store<U8>(value8, 4, 0u);
                store<U8>(value8, 52, 255u);
                value7 = value7 + value10;
                value12 = load<U8>(value7, 52);
                word0 = value12;
                if (word0 != 255u) {
                    store<U64>(framebase, 8, load<U64>(4429144u, 0));
                    word0 = framebase;
                    word1 = value8 + 4u;
                    word2 = value7 + 4u;
                    word3 = load<U32>(((framebase + 8u) + (value12 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                    store<U8>(value8, 52, U32(load<U8>(value7, 52)));
                }
                clientmem::popframe(framebase, 16);
                scratch3 = load<U8>(value7, 52);
                word0 = scratch3;
                if (word0 != 255u) {
                    store<U64>(frame, 8, value14);
                    word0 = frame + 24u;
                    word1 = value7 + 4u;
                    word2 = load<U32>(((frame + 8u) + (scratch3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value7, 52, 255u);
                ++arg1;
                word0 = arg1;
            } while (word0 < load<U32>(value4, 0));
        }
        freeblock(value10);
        store<U32>(value4, 8, allocatedblock);
        store<U32>(value4, 4, arg2);
    }
    arg1 = load<U32>(value4, 8) + (value5 * 56u);
    store<U8>(arg1, 4, 0u);
    store<U8>(arg1, 52, 255u);
    arg2 = load<U8>(arg3, 52);
    word0 = arg2;
    if (word0 != 255u) {
        store<U64>(frame, 8, load<U64>(4429144u, 0));
        word0 = frame + 24u;
        word1 = arg1 + 4u;
        word2 = arg3 + 4u;
        word3 = load<U32>(((frame + 8u) + (arg2 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(arg1, 52, U32(load<U8>(arg3, 52)));
    }
    store<U32>(value4, 0, value9);
done3:;
    clientmem::popframe(frame, 32);
}

// 原函式 693
void indirect693(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1, word2, word3;
    F64 value17 = 0, decimal0, decimal1;
    F32 value18 = 0, value19 = 0, real3;
    value14 = stackptr + 4294967232u;
    stackptr = value14;
    if (!load<U32>(6567844u, 0)) goto done4;
    if (!arg1) goto done4;
    if (arg2 == 4294967295u) goto done4;
    if (arg3) goto done4;
    if (!(U32(load<U8>(6567900u, 0)) & 1u)) goto done4;
    real3 = F32(S32(arg4)) / F32(S32(load<U32>(arg1, 24)));
    indirect1787(18446744073709551615ull, 0ull, arg1, real3, (F32(S32(arg5)) / F32(S32(load<U32>(arg1, 28)))));
    goto done3;
done4:;
    value16 = U32(arg2 == 4294967295u);
    if (arg2 != 4294967295u) goto done3;
    if (!load<U32>(6567840u, 0)) goto done2;
done3:;
    if (value16) goto done6;
    if (!load<U32>(6567812u, 0)) goto done6;
    value5 = load<U32>(6568176u, 0);
    word0 = value5;
    if (!word0) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done7;
    }
    if (arg1) {
        if (load<U32>(arg1, 0) == (value5 + 388u)) goto done9;
    }
    sdlerror(365336u, 0u);
    word0 = 0u;
    goto done7;
done9:;
    value8 = load<U32>(arg1, 28);
    word0 = load<U32>(arg1, 24);
done7:;
    value5 = word0;
    value9 = sdiv<S32>(value8, 2u);
    value7 = sdiv<S32>(value5, 2u);
    word0 = value7;
    if (word0 != arg4) goto done11;
    if (arg5 != value9) goto done11;
    store<U32>(6567788u, 0, arg4);
    goto done5;
done11:;
    if (!arg1) goto done6;
    if (!(U32(load<U8>(arg1, 49)) & 2u)) goto done6;
    value5 = load<U32>(6567744u, 0);
    if (value5) {
        word0 = arg1;
        word1 = value7;
        word2 = value9;
        word3 = value5;
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        goto done6;
    }
    indirect693(arg1, arg2, 0u, value7, value9);
done6:;
    if (arg3) {
        if (load<U32>(6567808u, 0)) {
            value19 = load<F32>(6567820u, 0);
            if (value19 == 1.0f) goto done15;
            value18 = (value19 * F32(S32(arg4))) + load<F32>(6567824u, 0);
            value17 = F64(value18);
            decimal0 = __builtin_floor(value17);
            decimal1 = __builtin_ceil(value17);
            value17 = U32(value18 >= 0.0f) ? decimal0 : decimal1;
            decimal0 = value17;
            if (__builtin_fabs(decimal0) < 2147483648.0) {
                word0 = __builtin_wasm_trunc_s_i32_f64(value17);
                goto done20;
            }
            word0 = 2147483648u;
        done20:;
            value12 = word0;
            store<F32>(6567824u, 0, (value18 - F32(S32(value12))));
            value18 = (value19 * F32(S32(arg5))) + load<F32>(6567828u, 0);
            value17 = F64(value18);
            decimal0 = __builtin_floor(value17);
            if (value18 >= 0.0f) goto done18;
            decimal0 = __builtin_ceil(value17);
            goto done18;
        }
        value19 = load<F32>(6567816u, 0);
        if (value19 == 1.0f) goto done15;
        value18 = (value19 * F32(S32(arg4))) + load<F32>(6567824u, 0);
        value17 = F64(value18);
        decimal0 = __builtin_floor(value17);
        decimal1 = __builtin_ceil(value17);
        value17 = U32(value18 >= 0.0f) ? decimal0 : decimal1;
        decimal0 = value17;
        if (__builtin_fabs(decimal0) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value17);
            goto done22;
        }
        word0 = 2147483648u;
    done22:;
        value12 = word0;
        store<F32>(6567824u, 0, (value18 - F32(S32(value12))));
        value18 = (value19 * F32(S32(arg5))) + load<F32>(6567828u, 0);
        value17 = F64(value18);
        decimal0 = __builtin_floor(value17);
        if (value18 >= 0.0f) goto done18;
        decimal0 = __builtin_ceil(value17);
    done18:;
        value17 = decimal0;
        if (__builtin_fabs(decimal0) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value17);
            goto done17;
        }
        word0 = 2147483648u;
    done17:;
        value13 = word0;
        store<F32>(6567828u, 0, (value18 - F32(S32(value13))));
        goto done14;
    }
    value13 = arg5 - load<U32>(6567792u, 0);
    value12 = arg4 - load<U32>(6567788u, 0);
    goto done13;
done15:;
    value13 = arg5;
    value12 = arg4;
done14:;
    arg5 = load<U32>(6567792u, 0) + value13;
    arg4 = load<U32>(6567788u, 0) + value12;
done13:;
    if (!load<U32>(6567804u, 0)) {
        store<U32>(6567804u, 0, 1u);
        store<U32>(6567776u, 0, arg5);
        store<U32>(6567772u, 0, arg4);
        goto done25;
    }
    if (!(value12 | value13)) goto done2;
done25:;
    if (value16) {
        value7 = load<U32>(6567864u, 0);
        word0 = value7;
        if (S32(word0) <= 0) goto done28;
        value9 = load<U32>(6567868u, 0);
        if ((value7 - 1u) >= 3u) {
            value10 = value7 & 4294967292u;
            do {
                value5 = value11 << 3;
                word0 = load<U32>((value9 + (value5 | 24u)), 4u);
                word1 = load<U32>((value9 + (value5 | 16u)), 4u);
                word2 = load<U32>((value9 + (value5 | 8u)), 4u);
                value6 = word0 | (word1 | (word2 | ((load<U32>((value5 + value9), 4u)) | value6)));
                value11 = value11 + 4u;
                word0 = value11;
            } while (word0 != value10);
        }
        value5 = value7 & 3u;
        word0 = value5;
        if (!word0) goto done28;
        do {
            value6 = (load<U32>((value9 + (value10 << 3)), 4u)) | value6;
            ++value10;
            ++value15;
            word0 = value15;
        } while (word0 != value5);
    done28:;
        value12 = value6 ? value12 : 0u;
        value13 = value6 ? value13 : 0u;
    }
    word0 = 6567776u;
    value8 = load<U32>(6567808u, 0);
    if (!value8) {
        store<U32>(6567772u, 0, arg4);
        word1 = arg5;
        goto done32;
    }
    store<U32>(6567772u, 0, (load<U32>(6567772u, 0) + value12));
    word1 = load<U32>(6567776u, 0) + value13;
done32:;
    store<U32>(word0, 0, word1);
    if (!arg1) goto done34;
    if ((U32(load<U8>(arg1, 49)) & 64u)) goto done34;
    value8 = 0u;
    value5 = load<U32>(6568176u, 0);
    word0 = value5;
    if (!word0) {
        sdlerror(399562u, 0u);
        goto done35;
    }
    if (load<U32>(arg1, 0) != (value5 + 388u)) {
        sdlerror(365336u, 0u);
        goto done35;
    }
    if (S32(load<U32>(arg1, 140)) <= 0) goto done35;
    word2 = S32(load<U32>(arg1, 144)) > 0;
    value8 = word2 ? (arg1 + 132u) : 0u;
done35:;
    value6 = 0u;
    value5 = load<U32>(6568176u, 0);
    word0 = value5;
    if (!word0) {
        sdlerror(399562u, 0u);
        word0 = 0u;
        goto done38;
    }
    if (load<U32>(arg1, 0) != (value5 + 388u)) {
        sdlerror(365336u, 0u);
        word0 = 0u;
        goto done38;
    }
    value6 = load<U32>(arg1, 28);
    word0 = load<U32>(arg1, 24);
done38:;
    arg1 = word0;
    if (!value8) goto done42;
    value5 = load<U32>(value8, 8);
    word0 = value5;
    if (S32(word0) <= 0) goto done42;
    value15 = load<U32>(value8, 12);
    word0 = value15;
    if (S32(word0) <= 0) goto done42;
    if (S32(arg1) <= 0) goto done42;
    if (S32(value6) <= 0) goto done42;
    value11 = 0u;
    word0 = 0u;
    value7 = load<U32>(value8, 0);
    value5 = value5 + value7;
    value9 = U32(S32(arg1) < S32(value5)) ? arg1 : value5;
    word1 = value9;
    value7 = U32(S32(value7) > 0) ? value7 : 0u;
    word2 = value7;
    if (S32(word1) <= S32(word2)) goto done41;
    word0 = 0u;
    value10 = load<U32>(value8, 4);
    value5 = value15 + value10;
    value5 = U32(S32(value5) > S32(value6)) ? value6 : value5;
    word1 = value5;
    value15 = U32(S32(value10) > 0) ? value10 : 0u;
    word2 = value15;
    if (S32(word1) <= S32(word2)) goto done41;
    value6 = value5;
    arg1 = value9;
    value11 = value7;
    word0 = value15;
    goto done41;
done42:;
    value11 = 0u;
    word0 = 0u;
done41:;
    value9 = word0;
    value5 = load<U32>(6567772u, 0);
    --arg1;
    value7 = U32(U32(S32(arg1) > S32(value5)) ? value5 : arg1);
    if (!U32(U32(S32(arg1) >= S32(value5)) & U32(S32(value7) >= S32(value11)))) {
        store<U32>(6567772u, 0, U32(U32(S32(value7) > S32(value11)) ? value7 : value11));
    }
    value7 = load<U32>(6567776u, 0);
    value5 = value6 - 1u;
    arg1 = U32(S32(value5) > S32(value7)) ? value7 : value5;
    word0 = arg1;
    if (!U32(U32(S32(word0) >= S32(value9)) & U32(S32(value5) >= S32(value7)))) {
        store<U32>(6567776u, 0, U32(U32(S32(arg1) > S32(value9)) ? arg1 : value9));
    }
    value8 = load<U32>(6567808u, 0);
done34:;
    store<U32>(6567780u, 0, (load<U32>(6567780u, 0) + value12));
    store<U32>(6567784u, 0, (load<U32>(6567784u, 0) + value13));
    if (!load<U32>(6567892u, 0)) goto done45;
    if (value8) goto done45;
    value5 = load<U32>(6567736u, 0);
    word0 = value5;
    if (!word0) goto done45;
    arg1 = load<U32>(6567888u, 0);
    word0 = arg1;
    if (!word0) goto done45;
    word0 = arg1;
    word1 = value5;
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done45:;
    value8 = 0u;
    arg1 = load<U32>(6563520u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 1u)) goto done46;
    }
    store<U32>(value14, 8, 1024u);
    value10 = 0u;
    arg1 = load<U32>(6567768u, 0);
    if (arg1) {
        value8 = load<U32>(arg1, 4);
    }
    store<U32>(6567848u, 0, value16);
    store<U32>(value14, 20, arg2);
    store<U32>(value14, 16, value8);
    arg2 = load<U32>(6567864u, 0);
    if (S32(arg2) <= 0) goto done49;
    value15 = 0u;
    value5 = load<U32>(6567868u, 0);
    value6 = 0u;
    if ((arg2 - 1u) >= 3u) {
        value6 = arg2 & 4294967292u;
        value11 = 0u;
        do {
            arg1 = value11 << 3;
            word0 = load<U32>((value5 + (arg1 | 24u)), 4u);
            word1 = load<U32>((value5 + (arg1 | 16u)), 4u);
            word2 = load<U32>((value5 + (arg1 | 8u)), 4u);
            value10 = word0 | (word1 | (word2 | ((load<U32>((arg1 + value5), 4u)) | value10)));
            value11 = value11 + 4u;
            word0 = value11;
        } while (word0 != value6);
    }
    arg1 = arg2 & 3u;
    word0 = arg1;
    if (!word0) goto done49;
    do {
        value10 = (load<U32>((value5 + (value6 << 3)), 4u)) | value10;
        ++value6;
        ++value15;
        word0 = value15;
    } while (word0 != arg1);
done49:;
    store<U32>(value14, 24, value10);
    store<U32>(value14, 40, value13);
    store<U32>(value14, 36, value12);
    store<U64>(value14, 28, load<U64>(6567772u, 0));
    word0 = pushevent((value14 + 8u));
done46:;
    if (arg3) {
        store<U32>(6567788u, 0, load<U32>(6567772u, 0));
        arg5 = load<U32>(6567776u, 0);
        goto done5;
    }
    store<U32>(6567788u, 0, arg4);
done5:;
    store<U32>(6567792u, 0, arg5);
done2:;
    clientmem::popframe(value14, 64);
}

// 原函式 696
U32 indirect696(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3, word4;
    F64 value5 = 0, value6 = 0, decimal1, decimal2;
    store<U32>(arg1, 0, arg2);
    store<U64>(arg1, 1048, 0ull);
    store<U32>(arg1, 4, 437u);
    store<U32>((arg1 + 1040u), 0u, 38912u);
    value3 = arg1 + 1028u;
    store<U32>((arg1 + 1036u), 0u, value3);
    value2 = arg1 + 9u;
    store<U32>(value3, 0, value2);
    store<U64>((arg1 + 1055u), 0u, 0ull);
    store<U8>(arg1, 8, 0u);
    value2 = value2 + ((4294967287u - arg1) & 7u);
    store<U32>((arg1 + 1032u), 0u, (value2 + 152u));
    store<U8>(value2, 32, 0u);
    store<U64>(value2, 16, 9221120237041090560ull);
    store<U64>(value2, 8, 9221120237041090560ull);
    store<U64>(value2, 56, 13830554455654793216ull);
    value4 = value2 + 64u;
    store<U8>(value4, 0, 0u);
    store<U64>(value2, 48, 9221120237041090560ull);
    store<U64>(value2, 40, 9221120237041090560ull);
    store<U64>(value2, 24, 13830554455654793216ull);
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 56);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, value3);
    store<U8>(value2, 148, 0u);
    store<U8>(value2, 145, 0u);
    store<U32>(value2, 0, value3);
    store<U32>(arg1, 1044, value2);
    store<U32>(arg1, 1056, (load<U32>(arg1, 1056) + 1u));
    store<U64>(value2, 128, 4607182418800017408ull);
    store<U64>(value2, 120, 0ull);
    store<U32>(value2, 80, 0u);
    store<U64>(value2, 72, 0ull);
    store<U16>(value2, 146, 0u);
    word0 = arg2;
    decimal1 = 0.0;
    decimal2 = 1.0;
    word3 = value3;
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    arg2 = load<U32>(value2, 0);
    word0 = arg2;
    word1 = value2 + 88u;
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value2, 32, 0u);
    store<U64>(value2, 24, 13830554455654793216ull);
    store<U64>(value2, 16, 9221120237041090560ull);
    store<U8>(value4, 0, 0u);
    store<U64>(value2, 56, 13830554455654793216ull);
    store<U64>(value2, 8, 9221120237041090560ull);
    store<U64>(value2, 48, 9221120237041090560ull);
    store<U64>(value2, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value2, 112);
    value5 = decimal1 - load<F64>(value2, 96);
    decimal2 = load<F64>(value2, 104);
    value6 = decimal2 - load<F64>(value2, 88);
    store<F64>(value2, 136, (U32(value5 > value6) ? value5 : value6));
    arg2 = load<U32>(value2, 0);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(value2, 148, 0u);
    store<U8>(value2, 145, 0u);
    store<U8>(value2, 144, arg2);
    return arg1;
}

// 原函式 699
void indirect699(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word3;
    U64 value8 = 0;
    frame = clientmem::pushframe(112);
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    if (load<U32>(arg1, 0) != (value2 + 388u)) {
        sdlerror(365336u, 0u);
        goto done2;
    }
    if (arg2) {
        if (load<U32>(arg1, 120)) goto done2;
    }
    value2 = displayindex(arg1);
    if (S32(value2) >= 0) {
        word0 = load<U32>(6568176u, 0);
        value4 = load<U32>(word0, 376) + (value2 * 72u);
    }
    if (!arg2) goto done7;
    value2 = load<U32>(value4, 60);
    if (!value2) goto done7;
    if (arg1 == value2) goto done7;
    value5 = load<U32>(6568176u, 0);
    if (!value5) {
        sdlerror(399562u, 0u);
        goto done7;
    }
    if (load<U32>(value2, 0) != (value5 + 388u)) {
        sdlerror(365336u, 0u);
        goto done7;
    }
    if ((U32(load<U8>(value2, 48)) & 64u)) goto done7;
    if (!load<U32>(value5, 100)) goto done7;
    indirect699(value2, 0u);
    value5 = load<U32>(6568176u, 0);
    value6 = load<U32>(value5, 100);
    if (!value6) goto done7;
    reinterpret_cast<void(*)(U32, U32)>(value6)(value5, value2);
done7:;
    if (U32(load<U32>(value4, 60) == arg1) != arg2) goto done10;
    word0 = load<U32>(arg1, 48);
    if (((word0 ^ load<U32>(arg1, 52)) & 4097u)) goto done10;
    goto done2;
done10:;
    word0 = load<U32>(6568176u, 0);
    value2 = load<U32>(word0, 380);
    if (!value2) goto branch11;
    value7 = frame + 64u;
repeat12:;
    if (arg1 != value2) {
        if ((load<U32>(value2, 48) & 69u) != 5u) goto done13;
        value5 = displayindex(value2);
        if (S32(value5) >= 0) {
            word0 = load<U32>(6568176u, 0);
            word0 = load<U32>(word0, 376) + (value5 * 72u);
            goto done16;
        }
        word0 = 0u;
    done16:;
        if (word0 == value4) goto done14;
        goto done13;
    }
    if (!arg2) goto done13;
done14:;
    value6 = load<U32>(6568176u, 0);
    if (!value6) {
        value5 = 399562u;
        goto done17;
    }
    value5 = 365336u;
    if (load<U32>(value2, 0) != (value6 + 388u)) goto done17;
    store<U32>(frame, 72, load<U32>(value2, 92));
    store<U64>(value7, 0, load<U64>(value2, 84));
    store<U64>(frame, 56, load<U64>(value2, 76));
    if (!load<U32>(frame, 60)) {
        store<U32>(frame, 60, load<U32>(value2, 68));
    }
    if (!load<U32>(frame, 64)) {
        store<U32>(frame, 64, load<U32>(value2, 72));
    }
    value5 = 0u;
    value6 = displayindex(value2);
    if (S32(value6) >= 0) {
        word0 = load<U32>(6568176u, 0);
        value5 = load<U32>(word0, 376) + (value6 * 72u);
    }
    if ((load<U32>(value2, 48) & 4097u) == 4097u) {
        store<U32>(frame, 72, load<U32>(value5, 32));
        store<U64>((frame + 64u), 0u, load<U64>(value5, 24));
        store<U64>(frame, 56, load<U64>(value5, 16));
        goto done22;
    }
    value6 = 0u;
    value5 = displayindex(value2);
    if (S32(value5) >= 0) {
        word0 = load<U32>(6568176u, 0);
        value6 = load<U32>(word0, 376) + (value5 * 72u);
    }
    value5 = 388740u;
    word0 = value6;
    value6 = frame + 56u;
    if (!indirect1760(word0, value6, value6)) goto done17;
done22:;
    store<U32>(frame, 24, load<U32>(frame, 72));
    store<U64>(frame, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 8, load<U64>(frame, 56));
    value6 = 0u;
    word0 = load<U32>(value2, 24);
    if (word0 == load<U32>(frame, 12)) {
        word0 = load<U32>(value2, 28);
        value6 = U32(word0 == load<U32>(frame, 16));
    }
    arg2 = load<U32>(6568176u, 0);
    if (load<U32>(arg2, 404)) goto done27;
    if ((load<U32>(arg1, 48) & 4097u) != 4097u) {
        arg2 = stackptr + 4294967232u;
        stackptr = arg2;
        value5 = frame + 8u;
        if (value5) {
            store<U32>(arg2, 56, load<U32>(value5, 16));
            store<U64>(arg2, 48, load<U64>(value5, 8));
            value8 = load<U64>(value5, 0);
            store<U64>(arg2, 40, value8);
            if (!U32(value8)) {
                store<U32>(arg2, 40, load<U32>(value4, 36));
            }
            if (!load<U32>(arg2, 44)) {
                store<U32>(arg2, 44, load<U32>(value4, 40));
            }
            if (!load<U32>(arg2, 48)) {
                store<U32>(arg2, 48, load<U32>(value4, 44));
            }
            if (!load<U32>(arg2, 52)) {
                store<U32>(arg2, 52, load<U32>(value4, 48));
            }
            value5 = arg2 + 40u;
            if (indirect1760(value4, value5, value5)) goto done31;
            store<U64>(arg2, 0, load<U64>(arg2, 44));
            sdlerror(400941u, arg2);
            word0 = 4294967295u;
            goto done30;
        }
        store<U32>(arg2, 56, load<U32>(value4, 32));
        store<U64>(arg2, 48, load<U64>(value4, 24));
        store<U64>(arg2, 40, load<U64>(value4, 16));
    done31:;
        store<U32>(arg2, 32, load<U32>(value4, 52));
        store<U64>(arg2, 24, load<U64>(value4, 44));
        store<U64>(arg2, 16, load<U64>(value4, 36));
        if (comparebytes((arg2 + 40u), (arg2 + 16u), 20u)) {
            value5 = load<U32>(6568176u, 0);
            value7 = load<U32>(value5, 32);
            if (!value7) {
                sdlerror(397705u, 0u);
                word0 = 4294967295u;
                goto done30;
            }
            store<U32>(value5, 400, 1u);
            value5 = reinterpret_cast<U32(*)(U32, U32, U32)>(value7)(value5, value4, (arg2 + 40u));
            store<U32>(load<U32>(6568176u, 0), 400u, 0u);
            word0 = 4294967295u;
            if (S32(value5) < 0) goto done30;
            store<U64>(value4, 36, load<U64>(arg2, 40));
            store<U32>(value4, 52, load<U32>(arg2, 56));
            store<U64>(value4, 44, load<U64>(arg2, 48));
        }
        word0 = 0u;
    done30:;
        value5 = word0;
        clientmem::popframe(arg2, 64);
        if (S32(value5) >= 0) goto done28;
        goto done2;
    }
    store<U64>((frame + 64u), 0u, load<U64>(value4, 24));
    store<U32>(frame, 72, load<U32>(value4, 32));
    store<U64>(frame, 56, load<U64>(value4, 16));
    store<U64>(frame, 40, load<U64>(value4, 44));
    store<U32>(frame, 48, load<U32>(value4, 52));
    store<U64>(frame, 32, load<U64>(value4, 36));
    if (!(comparebytes((frame + 56u), (frame + 32u), 20u))) goto done27;
    value5 = load<U32>(arg2, 32);
    if (!(!value5)) {
        store<U32>(arg2, 400, 1u);
        value5 = reinterpret_cast<U32(*)(U32, U32, U32)>(value5)(arg2, value4, (frame + 56u));
        arg2 = load<U32>(6568176u, 0);
        store<U32>(arg2, 400, 0u);
        if (S32(value5) < 0) goto done2;
        store<U64>(value4, 36, load<U64>(frame, 56));
        store<U32>(value4, 52, load<U32>(frame, 72));
        store<U64>(value4, 44, (load<U64>((frame + 64u), 0u)));
        goto done27;
    done28:;
        arg2 = load<U32>(6568176u, 0);
    done27:;
        value5 = load<U32>(arg2, 120);
        if (value5) {
            word0 = arg2;
            word1 = value2;
            word2 = value4;
            word3 = 1u;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(value5)(word0, word1, word2, word3);
        }
        store<U32>(value4, 60, value2);
        if (!value6) {
            word2 = load<U32>(frame, 12);
            strings646(value2, 5u, word2, load<U32>(frame, 16));
            goto done40;
        }
        arg2 = displayindex(value2);
        store<U32>(value2, 116, 0u);
        if (load<U32>(value2, 124)) goto done40;
        word2 = load<U32>(value2, 24);
        strings646(value2, 6u, word2, load<U32>(value2, 28));
        if (arg2 == 4294967295u) goto done40;
        if (arg2 == load<U32>(value2, 56)) goto done40;
        store<U32>(value2, 56, arg2);
        strings646(value2, 18u, arg2, 0u);
    done40:;
        if (value2 == load<U32>(6567768u, 0)) {
            arg2 = frame + 32u;
            value4 = frame + 56u;
            if (value4) {
                store<U32>(value4, 0, load<U32>(6567772u, 0));
            }
            if (arg2) {
                store<U32>(arg2, 0, load<U32>(6567776u, 0));
            }
            arg2 = load<U32>(frame, 56);
            value4 = load<U32>(frame, 32);
            if (!(U32(load<U8>(value2, 48)) & 64u)) {
                if (load<U32>(6567808u, 0)) {
                    store<U32>(6567804u, 0, 1u);
                    store<U32>(6567776u, 0, value4);
                    store<U32>(6567772u, 0, arg2);
                    goto done46;
                }
                store<U32>(6567804u, 0, 0u);
                value5 = load<U32>(6567744u, 0);
                if (value5) {
                    reinterpret_cast<void(*)(U32, U32, U32)>(value5)(value2, arg2, value4);
                    goto done46;
                }
                indirect693(value2, load<U32>(6567764u, 0), 0u, arg2, value4);
            done46:;
            }
        }
        store<U32>(arg1, 52, load<U32>(arg1, 48));
        goto done2;
    }
    sdlerror(397705u, 0u);
    goto done2;
done17:;
    sdlerror(value5, 0u);
done13:;
    value2 = load<U32>(value2, 172);
    if (value2) goto repeat12;
branch11:;
    store<U64>((frame + 64u), 0u, load<U64>(value4, 24));
    store<U32>(frame, 72, load<U32>(value4, 32));
    store<U64>(frame, 56, load<U64>(value4, 16));
    store<U64>(frame, 40, load<U64>(value4, 44));
    store<U32>(frame, 48, load<U32>(value4, 52));
    store<U64>(frame, 32, load<U64>(value4, 36));
    if (!(comparebytes((frame + 56u), (frame + 32u), 20u))) goto done49;
    arg2 = load<U32>(6568176u, 0);
    value2 = load<U32>(arg2, 32);
    if (!value2) {
        sdlerror(397705u, 0u);
        goto done49;
    }
    store<U32>(arg2, 400, 1u);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(value2)(arg2, value4, (frame + 56u));
    store<U32>(load<U32>(6568176u, 0), 400u, 0u);
    if (S32(arg2) < 0) goto done49;
    store<U64>(value4, 36, load<U64>(frame, 56));
    store<U32>(value4, 52, load<U32>(frame, 72));
    store<U64>(value4, 44, (load<U64>((frame + 64u), 0u)));
done49:;
    arg2 = load<U32>(6568176u, 0);
    value2 = load<U32>(arg2, 120);
    if (value2) {
        word0 = arg2;
        word1 = arg1;
        word2 = value4;
        word3 = 0u;
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(value2)(word0, word1, word2, word3);
    }
    store<U32>(value4, 60, 0u);
    value4 = displayindex(arg1);
    store<U32>(arg1, 116, 0u);
    if (load<U32>(arg1, 124)) goto done52;
    arg2 = load<U32>(arg1, 28);
    value2 = load<U32>(arg1, 24);
    value5 = load<U32>(6563512u, 0);
    if (value5) {
        if ((U32(load<U8>(value5, 0)) & 1u)) goto done53;
    }
    store<U32>(frame, 76, arg2);
    store<U32>(frame, 72, value2);
    store<U8>(frame, 68, 6u);
    store<U32>(frame, 56, 512u);
    store<U32>(frame, 64, load<U32>(arg1, 4));
    arg2 = load<U32>(4611624u, 0);
    if (arg2) {
        do {
            value2 = arg2;
            arg2 = load<U32>(value2, 72);
            if (load<U32>(value2, 0) != 512u) goto done57;
            if (((U32(load<U8>(value2, 12)) - 5u) & 255u) > 1u) goto done57;
            word0 = load<U32>(value2, 8);
            if (word0 != load<U32>(frame, 64)) goto done57;
            value5 = arg2;
            value6 = load<U32>(value2, 68);
            if (value6) {
                store<U32>(value6, 72, arg2);
                value5 = load<U32>(value2, 72);
            }
            if (value5) {
                store<U32>(value5, 68, value6);
            }
            if (value2 == load<U32>(4611624u, 0)) {
                store<U32>(4611624u, 0, value5);
            }
            if (value2 == load<U32>(4611628u, 0)) {
                store<U32>(4611628u, 0, load<U32>(value2, 68));
            }
            if (load<U32>(value2, 0) == 32512u) {
                store<U32>(6563496u, 0, (load<U32>(6563496u, 0) - 1u));
            }
            store<U32>(value2, 72, load<U32>(4611632u, 0));
            store<U32>(4611632u, 0, value2);
            store<U32>(4611616u, 0, (load<U32>(4611616u, 0) - 1u));
        done57:;
        } while (arg2);
    }
    word0 = pushevent((frame + 56u));
done53:;
    if (value4 == 4294967295u) goto done52;
    if (value4 == load<U32>(arg1, 56)) goto done52;
    store<U32>(arg1, 56, value4);
    strings646(arg1, 18u, value4, 0u);
done52:;
    if (load<U32>(6567768u, 0) != arg1) goto done63;
    if ((U32(load<U8>(arg1, 48)) & 64u)) goto done63;
    if (load<U32>(6567808u, 0)) {
        store<U32>(6567804u, 0, 1u);
        goto done63;
    }
    arg2 = load<U32>(6567776u, 0);
    value2 = load<U32>(6567772u, 0);
    store<U32>(6567804u, 0, 0u);
    value4 = load<U32>(6567744u, 0);
    if (value4) {
        reinterpret_cast<void(*)(U32, U32, U32)>(value4)(arg1, value2, arg2);
        goto done63;
    }
    indirect693(arg1, load<U32>(6567764u, 0), 0u, value2, arg2);
done63:;
    store<U32>(arg1, 52, load<U32>(arg1, 48));
done2:;
    clientmem::popframe(frame, 112);
}

// 原函式 704
void indirect704(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    textview{input, 1000}.release();
    textview{input, 832}.release();
    value1 = load<U32>(input, 784);
    if (!value1) goto done4;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done4;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done4:;
    value1 = load<U32>(input, 772);
    if (!value1) goto done5;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done5;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done5:;
    word0 = owners370((input + 128u));
    textview{input, 80}.release();
    textview{input, 28}.release();
}

// 原函式 707
void indirect707(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5, U32 arg6, U32 arg7) {
    U32 frame = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    frame = clientmem::pushframe(80);
    if (F64(arg3) < 0.0001) goto done2;
    if (U32(load<U8>(arg1, 0)) > 31u) goto done2;
    value10 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 12);
    value12 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<U32>(frame, 20, arg6);
    store<F32>(frame, 8, arg3);
    store<F32>(frame, 12, (value13 + ((value14 * arg4) + (value15 * arg5))));
    store<F32>(frame, 16, (value10 + ((value12 * arg4) + (value11 * arg5))));
    store<U64>(frame, 40, load<U64>(arg7, 16));
    store<U64>(frame, 32, load<U64>(arg7, 8));
    store<U64>(frame, 24, load<U64>(arg7, 0));
    value8 = frame + 48u;
    arg2 = load<U32>(arg7, 40);
    if (!arg2) {
        arg6 = 0u;
        store<U32>((frame + 64u), 0u, 0u);
        goto done3;
    }
    if ((arg7 + 24u) == arg2) {
        arg6 = frame + 64u;
        store<U32>(arg6, 0, value8);
        word0 = arg2;
        word1 = value8;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg6 = load<U32>(arg6, 0);
        goto done3;
    }
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 8);
    arg6 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
    store<U32>((frame + 64u), 0u, arg6);
done3:;
    store<U32>(frame, 72, load<U32>(arg7, 48));
    store<U32>(frame, 75, load<U32>(arg7, 51));
    value9 = arg1 + 8u;
    arg7 = load<U8>(arg1, 0);
    arg2 = value9 + (arg7 * 72u);
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 32, load<U64>(frame, 40));
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U64>(arg2, 24, load<U64>(frame, 32));
    if (!arg6) {
        store<U32>(arg2, 56, 0u);
        store<U32>((arg2 + 64u), 0u, load<U32>(frame, 72));
        store<U32>(arg2, 67, load<U32>(frame, 75));
        store<U8>(arg1, 0, (arg7 + 1u));
        goto done2;
    }
    if (arg6 != value8) {
        store<U32>(arg2, 56, arg6);
        store<U32>(frame, 64, 0u);
        arg2 = value9 + (arg7 * 72u);
        store<U32>(arg2, 67, load<U32>(frame, 75));
        store<U32>((arg2 + 64u), 0u, load<U32>(frame, 72));
        store<U8>(arg1, 0, (arg7 + 1u));
        goto done2;
    }
    word0 = arg2;
    arg2 = arg2 + 40u;
    store<U32>(word0, 56, arg2);
    word0 = value8;
    word1 = arg2;
    word2 = load<U32>(frame, 48);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg6 = load<U32>(frame, 64);
    arg2 = value9 + (arg7 * 72u);
    store<U32>(arg2, 67, load<U32>(frame, 75));
    store<U32>((arg2 + 64u), 0u, load<U32>(frame, 72));
    store<U8>(arg1, 0, (arg7 + 1u));
    if (arg6 == value8) {
        word0 = load<U32>(frame, 48) + 16u;
        goto done8;
    }
    if (!arg6) goto done2;
    value8 = arg6;
    word0 = load<U32>(arg6, 0) + 20u;
done8:;
    arg2 = word0;
    word0 = value8;
    word1 = load<U32>(arg2, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 80);
}

// 原函式 715
void indirect715(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    if (!input) goto done2;
    if ((U32(load<U8>(input, 0)) & 4u)) goto done2;
    value2 = load<U32>(input, 52);
    if (value2) {
        value3 = load<U32>(value2, 0);
        if (!value3) goto done4;
        value1 = load<U32>(value3, 32);
        if (!value1) goto done4;
        if (value2 == load<U32>(value1, 0)) {
            word0 = value3 + 32u;
            goto done5;
        }
        do {
            value3 = value1;
            value1 = load<U32>(value3, 4);
            if (!value1) goto done4;
        } while (load<U32>(value1, 0) != value2);
        word0 = value3 + 4u;
    done5:;
        store<U32>(word0, 0, load<U32>(value1, 4));
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done4:;
        store<U32>(value2, 0, 0u);
        store<U64>(value2, 80, 0ull);
        value1 = load<U32>((value2 + 64u), 0u);
        if (value1) {
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value2, 64, 0u);
    }
    value3 = load<U32>(input, 32);
    store<U32>(input, 32, 0u);
    if (value3) {
        do {
            value4 = load<U32>(value3, 0);
            if (value4) {
                value2 = load<U32>(value4, 0);
                if (!value2) goto done11;
                value1 = load<U32>(value2, 32);
                if (!value1) goto done11;
                if (value4 == load<U32>(value1, 0)) {
                    word0 = value2 + 32u;
                    goto done12;
                }
                do {
                    value2 = value1;
                    value1 = load<U32>(value2, 4);
                    if (!value1) goto done11;
                } while (load<U32>(value1, 0) != value4);
                word0 = value2 + 4u;
            done12:;
                store<U32>(word0, 0, load<U32>(value1, 4));
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            done11:;
                store<U32>(value4, 0, 0u);
                store<U64>(value4, 80, 0ull);
                value1 = load<U32>((value4 + 64u), 0u);
                if (value1) {
                    word0 = value1;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                store<U32>(value4, 64, 0u);
            }
            value1 = load<U32>(value3, 4);
            word0 = value3;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value3 = value1;
        } while (value3);
    }
    value1 = load<U32>(input, 56);
    store<U32>(input, 56, (value1 - 1u));
    if (S32(value1) > 1) goto done2;
    value3 = load<U32>(input, 28);
    if (S32(value3) <= 0) goto done15;
    do {
        value1 = value3 - 1u;
        store<U32>(input, 28, value1);
        if (value3 == 1u) {
            value1 = load<U32>(input, 0);
            if (!(value1 & 2u)) goto done15;
            store<U32>(input, 0, (value1 & 4294967293u));
            word0 = indirect866(input);
            word0 = load<U32>(input, 28);
            goto done17;
        }
        word0 = value1;
    done17:;
        value3 = word0;
    } while (S32(word0) > 0);
done15:;
    value1 = load<U32>(input, 0);
    if (value1 & 2u) {
        store<U32>(input, 0, (value1 & 4294967293u));
        value1 = load<U32>(input, 52);
        store<U32>((value1 + 68u), 0u, (load<U32>(value1, 68) & 4294942719u));
        value3 = load<U32>(value1, 12);
        if (value3) {
            word0 = value3;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            word0 = load<U32>(input, 52);
            goto done19;
        }
        word0 = value1;
    done19:;
        store<U32>(word0, 12, 0u);
    }
    value3 = load<U32>(input, 4);
    if (value3) {
        value1 = load<U32>(value3, 4);
        if (value1) {
            value2 = load<U32>(value1, 12);
            store<U32>(value1, 12, (value2 - 1u));
            if (S32(value2) <= 1) {
                value2 = load<U32>(value1, 4);
                if (value2) {
                    word0 = value2;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            store<U32>(value3, 4, 0u);
        }
        value2 = load<U32>(input, 52);
        if (value2) {
            value3 = load<U32>(value2, 0);
            if (!value3) goto done25;
            value1 = load<U32>(value3, 32);
            if (!value1) goto done25;
            if (value2 == load<U32>(value1, 0)) {
                word0 = value3 + 32u;
                goto done26;
            }
            do {
                value3 = value1;
                value1 = load<U32>(value3, 4);
                if (!value1) goto done25;
            } while (load<U32>(value1, 0) != value2);
            word0 = value3 + 4u;
        done26:;
            store<U32>(word0, 0, load<U32>(value1, 4));
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        done25:;
            store<U32>(value2, 0, 0u);
            store<U64>(value2, 80, 0ull);
            value1 = load<U32>((value2 + 64u), 0u);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            store<U32>(value2, 64, 0u);
        }
        indirect1768(load<U32>(input, 4));
        store<U32>(input, 4, 0u);
    }
    value3 = load<U32>(input, 0);
    if ((value3 & 1u)) goto done29;
    value1 = load<U32>(input, 20);
    if (value3 & 8u) {
        if (!value1) goto done29;
        value1 = load<U32>((value1 - 4u), 0u);
    }
    if (!value1) goto done29;
    word0 = value1;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done29:;
    value2 = load<U32>(input, 52);
    if (value2) {
        value3 = load<U32>(value2, 0);
        if (!value3) goto done32;
        value1 = load<U32>(value3, 32);
        if (!value1) goto done32;
        if (value2 == load<U32>(value1, 0)) {
            word0 = value3 + 32u;
            goto done33;
        }
        do {
            value3 = value1;
            value1 = load<U32>(value3, 4);
            if (!value1) goto done32;
        } while (load<U32>(value1, 0) != value2);
        word0 = value3 + 4u;
    done33:;
        store<U32>(word0, 0, load<U32>(value1, 4));
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done32:;
        store<U32>(value2, 0, 0u);
        store<U64>(value2, 80, 0ull);
        value1 = load<U32>((value2 + 64u), 0u);
        if (value1) {
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        store<U32>(value2, 64, 0u);
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    word0 = input;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
}

// 原函式 726
void indirect726(U32 input) {
    U32 value1 = 0, value2 = 0, word1;
    value1 = load<U32>(input, 4);
    word1 = load<U32>(value1, 0) - 12u;
    value1 = value1 + load<U32>(word1, 0);
    value2 = load<U32>(value1, 24);
    if (!value2) goto done2;
    if (load<U32>(value1, 16)) goto done2;
    if (!(U32(load<U8>(value1, 5)) & 32u)) goto done2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 24);
    if (reinterpret_cast<U32(*)(U32)>(word1)(value2) != 4294967295u) goto done2;
    input = load<U32>(input, 4);
    word1 = load<U32>(input, 0) - 12u;
    recordreaders672((input + load<U32>(word1, 0)), 1u);
done2:;
}

// 原函式 727
U32 indirect727(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, word1;
    U32 word3;
    frame = clientmem::pushframe(16);
    if (!arg1) goto done2;
    value7 = load<U32>(arg5, 12);
    value9 = arg3 - arg2;
    if (S32(value9) > 0) {
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, arg2, value9) != value9) goto done2;
    }
    arg2 = arg4 - arg2;
    value7 = U32(S32(arg2) < S32(value7)) ? (value7 - arg2) : 0u;
    if (S32(value7) > 0) {
        if (value7 >= 11u) {
            value8 = (value7 + 16u) & 4294967280u;
            arg2 = newblock(value8);
            store<U32>(frame, 8, (value8 | 2147483648u));
            store<U32>(frame, 0, arg2);
            store<U32>(frame, 4, value7);
            goto done5;
        }
        store<U8>(frame, 11, value7);
        arg2 = frame;
    done5:;
        value8 = 0u;
        store<U8>((fillmemory(arg2, arg6, value7) + value7), 0u, 0u);
        word1 = load<U32>(frame, 0);
        word3 = S32(load<S8>(frame, 11)) < 0;
        word1 = word3 ? word1 : frame;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, word1, value7);
        textview{frame}.release();
        if (arg2 != value7) goto done2;
    }
    arg2 = arg4 - arg3;
    if (S32(arg2) > 0) {
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, arg3, arg2) != arg2) goto done2;
    }
    store<U32>(arg5, 12, 0u);
    value8 = arg1;
done2:;
    clientmem::popframe(frame, 16);
    return value8;
}

// 原函式 737
U32 indirect737(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 442908u);
    value4 = load<U32>(input, 20);
    value2 = load<U32>(input, 12);
    if (value2) {
        value6 = value4 + (value2 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value1 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value2 = value1;
                if (value5 & 1u) {
                    value2 = load<U8>(value1, 52);
                    if (value2 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value1 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value2 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 52, 255u);
                    value2 = value1 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value5 = value1 + (value5 * 56u);
                    do {
                        value1 = load<U8>(value2, 52);
                        if (value1 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value2 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value2, 52, 255u);
                        value1 = load<U8>(value2, 108);
                        if (value1 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value2 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value2, 108, 255u);
                        value2 = value2 + 112u;
                        word0 = value2;
                    } while (word0 != value5);
                }
                value1 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value1);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 20);
    }
    store<U32>(input, 12, 0u);
    freeblock(value4);
    value6 = load<U32>(input, 4);
    store<U32>(input, 4, 0u);
    if (value6) {
        value5 = load<U32>(value6, 4);
        if (value5) {
            store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
            value1 = load<U32>(value6, 12);
            value2 = load<U32>(value6, 8);
            if (value2) {
                store<U32>(value2, 8, value1);
                value1 = load<U32>(value6, 12);
                goto done13;
            }
            store<U32>(value5, 4, value1);
        done13:;
            store<U32>((value1 ? (value1 + 4u) : (value5 + 8u)), 0u, value2);
        }
        freeblock(value6);
    }
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 745
U32 indirect745(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, frame = 0, value8 = 0, word0, word1;
    U32 word2, word3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = 0u;
    value6 = 6u;
    if ((values564(arg1, (frame + 8u)))) goto done3;
    value6 = 4u;
    word0 = arg4;
    word1 = 64u;
    value5 = load<U32>(arg1, 0);
    value8 = load<U32>(value5, 12);
    if (value8 == load<U32>(value5, 16)) {
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(value5);
        goto done4;
    }
    word2 = load<U32>(value8, 0);
done4:;
    value5 = word2;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done3;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 52);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg4, value5, 0u);
repeat6:;
    arg2 = arg2 - 48u;
    value5 = recordreaders582(arg1);
    if (!(values617(value5, (frame + 8u)))) goto done7;
    if (S32(arg5) < 2) goto done7;
    word0 = arg4;
    word1 = 64u;
    value6 = load<U32>(value5, 0);
    value5 = load<U32>(value6, 12);
    if (value5 == load<U32>(value6, 16)) {
        word3 = load<U32>(value6, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(value6);
        goto done8;
    }
    word2 = load<U32>(value5, 0);
done8:;
    value6 = word2;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done2;
    --arg5;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 52);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg4, value6, 0u) + (arg2 * 10u);
    goto repeat6;
done7:;
    value6 = 2u;
    if (!(values564(value5, (frame + 8u)))) goto done2;
done3:;
    store<U32>(arg3, 0, (load<U32>(arg3, 0) | value6));
done2:;
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 746
U32 indirect746(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, frame = 0, value8 = 0, word0, word1;
    U32 word3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = 0u;
    value5 = 6u;
    if ((values553(arg1, (frame + 8u)))) goto done3;
    value5 = load<U32>(arg1, 0);
    value6 = load<U32>(value5, 12);
    if (value6 == load<U32>(value5, 16)) {
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
        goto done4;
    }
    word0 = load<U8>(value6, 0);
done4:;
    value6 = U32(S32((word0 << 24)) >> (24 & 31));
    value5 = 4u;
    value8 = load<U32>(arg4, 8);
    if (S32(value6) >= 0) {
        word0 = ((load<U32>((value8 + ((value6 & 255u) << 2)), 0u)) & 64u) != 0u;
        goto done6;
    }
    word0 = 0u;
done6:;
    if (!word0) goto done3;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 36);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg4, value6, 0u);
repeat7:;
    arg2 = arg2 - 48u;
    value6 = recordreaders571(arg1);
    if (!(values602(value6, (frame + 8u)))) goto done8;
    if (S32(arg5) < 2) goto done8;
    value5 = load<U32>(value6, 0);
    value6 = load<U32>(value5, 12);
    if (value6 == load<U32>(value5, 16)) {
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
        goto done9;
    }
    word0 = load<U8>(value6, 0);
done9:;
    value5 = U32(S32((word0 << 24)) >> (24 & 31));
    value6 = load<U32>(arg4, 8);
    if (S32(value5) >= 0) {
        word0 = ((load<U32>((value6 + ((value5 & 255u) << 2)), 0u)) & 64u) != 0u;
        goto done11;
    }
    word0 = 0u;
done11:;
    if (!word0) goto done2;
    --arg5;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 36);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg4, value5, 0u) + (arg2 * 10u);
    goto repeat7;
done8:;
    value5 = 2u;
    if (!(values553(value6, (frame + 8u)))) goto done2;
done3:;
    store<U32>(arg3, 0, (load<U32>(arg3, 0) | value5));
done2:;
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 750
void indirect750(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2;
    U64 value12 = 0;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(input, 4);
    word0 = value1;
    value9 = load<U32>(input, 0);
    value10 = value9 + 1u;
    if (word0 >= value10) {
        value6 = load<U32>(input, 8);
        goto done2;
    }
    value1 = value1 ? (value1 << 1) : 2u;
    do {
        value7 = value1;
        value1 = value7 << 1;
    } while (value7 < value10);
    value11 = load<U32>(input, 8);
    value6 = allocblock((value7 << 5));
    if (value9) {
        value12 = load<U64>(4429136u, 0);
        do {
            value2 = value8 << 5;
            value1 = value6 + value2;
            value3 = value2 + value11;
            store<U32>(value1, 0, load<U32>(value3, 0));
            store<U32>(value1, 4, load<U32>(value3, 4));
            store<U32>(value1, 8, load<U32>(value3, 8));
            store<U32>(value3, 8, 0u);
            store<U64>(value3, 0, 0ull);
            store<U16>(value1, 28, U32(load<U16>(value3, 28)));
            store<U64>(value1, 20, load<U64>(value3, 20));
            store<U64>(value1, 12, load<U64>(value3, 12));
            value2 = load<U32>(value3, 8);
            value5 = load<U32>(value3, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value12);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value12);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value12);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(value2);
            ++value8;
            word0 = value8;
        } while (word0 < load<U32>(input, 0));
    }
    freeblock(value11);
    store<U32>(input, 8, value6);
    store<U32>(input, 4, value7);
done2:;
    value1 = value6 + (value9 << 5);
    store<U64>(value1, 24, 0ull);
    store<U64>(value1, 0, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    store<U16>(value1, 28, 2u);
    store<U32>(input, 0, value10);
    clientmem::popframe(frame, 16);
}

// 原函式 753
void indirect753(U32 input) {
    U32 value1 = 0, word0, word1;
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 756
void indirect756(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 756}.release();
    word0 = owners370((input + 88u));
    value4 = load<U32>(input, 64);
    value1 = load<U32>(input, 56);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 64);
    }
    store<U32>(input, 56, 0u);
    freeblock(value4);
    textview{input, 20}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 757
void indirect757(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 752}.release();
    word0 = owners370((input + 88u));
    value4 = load<U32>(input, 64);
    value1 = load<U32>(input, 56);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 64);
    }
    store<U32>(input, 56, 0u);
    freeblock(value4);
    textview{input, 20}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 758
void indirect758(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    textview{input, 2480}.release();
    word0 = owners370((input + 1816u));
    word0 = owners370((input + 1024u));
    word0 = indirect384((input + 80u));
    value4 = load<U32>(input, 64);
    value1 = load<U32>(input, 56);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 64);
    }
    store<U32>(input, 56, 0u);
    freeblock(value4);
    textview{input, 20}.release();
    clientmem::popframe(frame, 16);
}

// 原函式 764
U32 indirect764(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 24);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 766
void indirect766(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, arg2);
    if (value2) {
        arg1 = load<U32>(value2, 120);
        store<U32>(value2, 120, 0u);
        if (arg1) {
            word0 = arg1;
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        textview{value2, 92}.release();
        textview{value2, 44}.release();
        value4 = load<U32>(value2, 20);
        arg1 = load<U32>(value2, 12);
        if (arg1) {
            value6 = value4 + (arg1 << 5);
            value7 = load<U64>(4429136u, 0);
            do {
                arg2 = load<U32>(value4, 8);
                value5 = load<U32>(value4, 0);
                if (value5) {
                    arg1 = arg2;
                    if (value5 & 1u) {
                        arg1 = load<U8>(arg2, 52);
                        if (arg1 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = arg2 + 4u;
                            word2 = load<U32>(((frame + 8u) + (arg1 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(arg2, 52, 255u);
                        arg1 = arg2 + 56u;
                    }
                    if ((value5 - 1u) & 536870911u) {
                        arg2 = arg2 + (value5 * 56u);
                        do {
                            value5 = load<U8>(arg1, 52);
                            if (!(value5 != 255u)) goto branch13;
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = arg1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch13:;
                            store<U8>(arg1, 52, 255u);
                            value5 = load<U8>(arg1, 108);
                            if (!(value5 != 255u)) goto branch14;
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = arg1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch14:;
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
            } while (word0 != value6);
            value4 = load<U32>(value2, 20);
        }
        store<U32>(value2, 12, 0u);
        freeblock(value4);
        freeblock(value2);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 769
U32 indirect769(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 frame = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word4, word5, word6, word7, word8;
    U32 word9;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 16, arg3);
    store<U32>(frame, 24, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 8);
    value9 = values631(word0);
    arg2 = load<U32>(frame, 8);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = 0u;
    store<U32>(arg5, 0, 0u);
repeat4:;
    if (arg7 == arg8) goto done3;
    if (arg2) goto done3;
    if ((values564((frame + 24u), (frame + 16u)))) goto done5;
    word1 = load<U32>(arg7, 0);
    word3 = load<U32>(value9, 0);
    word3 = load<U32>(word3, 52);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u) == 37u) {
        arg2 = arg7 + 4u;
        if (arg2 == arg8) goto done5;
        word1 = load<U32>(arg2, 0);
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 52);
        arg3 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u);
        if (arg3 == 69u) goto done9;
        value10 = 0u;
        if ((arg3 & 255u) == 48u) goto done9;
        arg2 = arg7;
        word0 = arg3;
        goto done8;
    done9:;
        if ((arg7 + 8u) == arg8) goto done5;
        value10 = arg3;
        word1 = load<U32>(arg7, 8);
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 52);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u);
    done8:;
        arg3 = word0;
        word1 = arg1;
        word2 = load<U32>(frame, 24);
        word3 = load<U32>(frame, 16);
        word4 = arg4;
        word5 = arg5;
        word6 = arg6;
        word7 = arg3;
        word8 = value10;
        word9 = load<U32>(arg1, 0);
        word9 = load<U32>(word9, 36);
        word1 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32, U32, U32)>(word9)(word1, word2, word3, word4, word5, word6, word7, word8);
        store<U32>(frame, 24, word1);
        arg7 = arg2 + 8u;
        goto done6;
    }
    word2 = load<U32>(arg7, 0);
    word3 = load<U32>(value9, 0);
    word3 = load<U32>(word3, 12);
    if (!(!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, 1u, word2))) {
        do {
            arg7 = arg7 + 4u;
            if (arg8 == arg7) {
                arg7 = arg8;
                goto done12;
            }
            word2 = load<U32>(arg7, 0);
            word3 = load<U32>(value9, 0);
            word3 = load<U32>(word3, 12);
        } while (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, 1u, word2));
    done12:;
    repeat14:;
        if (!(values617((frame + 24u), (frame + 16u)))) goto done6;
        word0 = value9;
        word1 = 1u;
        arg2 = load<U32>(frame, 24);
        arg3 = load<U32>(arg2, 12);
        if (arg3 == load<U32>(arg2, 16)) {
            word3 = load<U32>(arg2, 0);
            word3 = load<U32>(word3, 36);
            word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg2);
            goto done15;
        }
        word2 = load<U32>(arg3, 0);
    done15:;
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 12);
        if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done6;
        word0 = recordreaders582((frame + 24u));
        goto repeat14;
    }
    word0 = value9;
    arg2 = load<U32>(frame, 24);
    arg3 = load<U32>(arg2, 12);
    if (arg3 == load<U32>(arg2, 16)) {
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
        goto done17;
    }
    word1 = load<U32>(arg3, 0);
done17:;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 28);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, word1);
    word2 = load<U32>(arg7, 0);
    word3 = load<U32>(value9, 0);
    word3 = load<U32>(word3, 28);
    if (word0 == reinterpret_cast<U32(*)(U32, U32)>(word3)(value9, word2)) {
        arg7 = arg7 + 4u;
        word0 = recordreaders582((frame + 24u));
        goto done6;
    }
    store<U32>(arg5, 0, 4u);
done6:;
    arg2 = load<U32>(arg5, 0);
    goto repeat4;
done5:;
    store<U32>(arg5, 0, 4u);
done3:;
    if (values564((frame + 24u), (frame + 16u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg1 = load<U32>(frame, 24);
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 770
U32 indirect770(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 frame = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word4, word5, word6, word7, word8;
    U32 word9;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 16, arg3);
    store<U32>(frame, 24, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 8, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 8);
    value9 = values618(word0);
    arg2 = load<U32>(frame, 8);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = 0u;
    store<U32>(arg5, 0, 0u);
repeat4:;
    if (arg7 == arg8) goto done3;
    if (arg3) goto done3;
    if ((values553((frame + 24u), (frame + 16u)))) goto done5;
    word1 = load<S8>(arg7, 0);
    word3 = load<U32>(value9, 0);
    word3 = load<U32>(word3, 36);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u) == 37u) {
        arg3 = arg7 + 1u;
        if (arg3 == arg8) goto done5;
        word1 = load<S8>(arg3, 0);
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 36);
        arg2 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u);
        if (arg2 == 69u) goto done9;
        value10 = 0u;
        if ((arg2 & 255u) == 48u) goto done9;
        arg3 = arg7;
        word0 = arg2;
        goto done8;
    done9:;
        if ((arg7 + 2u) == arg8) goto done5;
        value10 = arg2;
        word1 = load<S8>(arg7, 2);
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 36);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value9, word1, 0u);
    done8:;
        arg2 = word0;
        word1 = arg1;
        word2 = load<U32>(frame, 24);
        word3 = load<U32>(frame, 16);
        word4 = arg4;
        word5 = arg5;
        word6 = arg6;
        word7 = arg2;
        word8 = value10;
        word9 = load<U32>(arg1, 0);
        word9 = load<U32>(word9, 36);
        word1 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32, U32, U32)>(word9)(word1, word2, word3, word4, word5, word6, word7, word8);
        store<U32>(frame, 24, word1);
        arg7 = arg3 + 2u;
        goto done6;
    }
    arg2 = load<U32>(value9, 8);
    arg3 = load<S8>(arg7, 0);
    if (S32(arg3) >= 0) {
        word0 = (load<U32>((arg2 + ((arg3 & 255u) << 2)), 0u)) & 1u;
        goto done10;
    }
    word0 = 0u;
done10:;
    if (!(!word0)) {
        do {
            ++arg7;
            word1 = arg7;
            if (arg8 == word1) {
                arg7 = arg8;
                goto done13;
            }
            arg3 = load<S8>(arg7, 0);
            if (S32(arg3) >= 0) {
                word0 = (load<U32>((arg2 + ((arg3 & 255u) << 2)), 0u)) & 1u;
                goto done15;
            }
            word0 = 0u;
        done15:;
        } while (word0);
    done13:;
    repeat16:;
        if (!(values602((frame + 24u), (frame + 16u)))) goto done6;
        arg2 = load<U32>(frame, 24);
        arg3 = load<U32>(arg2, 12);
        if (arg3 == load<U32>(arg2, 16)) {
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 36);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            goto done17;
        }
        word0 = load<U8>(arg3, 0);
    done17:;
        arg2 = U32(S32((word0 << 24)) >> (24 & 31));
        arg3 = load<U32>(value9, 8);
        if (S32(arg2) >= 0) {
            word0 = (load<U32>((arg3 + ((arg2 & 255u) << 2)), 0u)) & 1u;
            goto done19;
        }
        word0 = 0u;
    done19:;
        if (!word0) goto done6;
        word0 = recordreaders571((frame + 24u));
        goto repeat16;
    }
    word0 = value9;
    arg2 = load<U32>(frame, 24);
    arg3 = load<U32>(arg2, 12);
    if (arg3 == load<U32>(arg2, 16)) {
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg2);
        goto done20;
    }
    word1 = load<U8>(arg3, 0);
done20:;
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, U32(S32((word1 << 24)) >> (24 & 31)));
    word2 = load<S8>(arg7, 0);
    word3 = load<U32>(value9, 0);
    word3 = load<U32>(word3, 12);
    if (word0 == reinterpret_cast<U32(*)(U32, U32)>(word3)(value9, word2)) {
        ++arg7;
        word0 = recordreaders571((frame + 24u));
        goto done6;
    }
    store<U32>(arg5, 0, 4u);
done6:;
    arg3 = load<U32>(arg5, 0);
    goto repeat4;
done5:;
    store<U32>(arg5, 0, 4u);
done3:;
    if (values553((frame + 24u), (frame + 16u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg1 = load<U32>(frame, 24);
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 771
U32 indirect771(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, frame = 0, value9 = 0, word0, word1;
    U32 word2, word3;
    frame = clientmem::pushframe(16);
    if (!arg1) goto done2;
    value6 = load<U32>(arg5, 12);
    value7 = arg3 - arg2;
    if (S32(value7) > 0) {
        value7 = value7 >> 2;
        word2 = value7;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, arg2, word2) != value7) goto done2;
    }
    arg2 = S32((arg4 - arg2)) >> (2 & 31);
    arg2 = U32(S32(arg2) < S32(value6)) ? (value6 - arg2) : 0u;
    if (S32(arg2) > 0) {
        arg6 = recordwriters1702(frame, arg2, arg6);
        word1 = textview{arg6}.data();
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        value6 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, word1, arg2);
        word0 = owners536(arg6);
        if (arg2 != value6) goto done2;
    }
    arg2 = arg4 - arg3;
    if (S32(arg2) > 0) {
        arg2 = arg2 >> 2;
        word2 = arg2;
        word3 = load<U32>(arg1, 0);
        word3 = load<U32>(word3, 48);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg1, arg3, word2) != arg2) goto done2;
    }
    store<U32>(arg5, 12, 0u);
    value9 = arg1;
done2:;
    clientmem::popframe(frame, 16);
    return value9;
}

// 原函式 780
void indirect780(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    F32 value9 = 0;
    frame = clientmem::pushframe(32);
    value5 = load<U16>(input, 968);
    store<U16>(frame, 24, value5);
    value6 = load<U32>(4643872u, 0);
    word0 = load<U32>(value6, 0);
    value7 = load<U32>(word0, 20);
    store<U16>(frame, 14, value5);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(value7)(value6, (frame + 14u));
    if (S32(value5) > 0) {
        value6 = load<U16>(input, 968);
        store<U16>(frame, 16, value6);
        value7 = load<U32>(4643872u, 0);
        word0 = load<U32>(value7, 0);
        value8 = load<U32>(word0, 16);
        store<U16>(frame, 12, value6);
        value5 = value5 - (reinterpret_cast<U32(*)(U32, U32)>(value8)(value7, (frame + 12u)));
    }
    value1 = clockms();
    value2 = load<F64>(input, 984);
    store<F64>(input, 984, value1);
    if (load<U8>(input, 970)) {
        store<U8>(input, 970, 0u);
        value9 = U32(S32(value5) > 0) ? 1.0f : 0.0f;
        store<F32>(input, 976, value9);
        store<F32>(input, 972, value9);
        goto done3;
    }
    value9 = F32((value1 - value2));
    if (S32(value5) > 0) {
        value2 = F64(load<F32>(input, 972));
        if (value2 > 0.9999) {
            store<U32>(input, 972, 1065353216u);
            value2 = F64(load<F32>(input, 976));
            value1 = expmone((F64(value9) * -0.013388613302370003));
            minimum = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done7;
            if (value1 != value2) goto done7;
            value1 = nextfloat(value2, 1.0);
        done7:;
            store<F32>(input, 976, F32(value1));
            goto done3;
        }
        value1 = expmone((F64(value9) * -0.03556701546178197));
        minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done8;
        if (value1 != value2) goto done8;
        value1 = nextfloat(value2, 1.0);
    done8:;
        store<F32>(input, 972, F32(value1));
        goto done3;
    }
    value2 = F64(load<F32>(input, 976));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value9) * -0.013388613302370003));
        minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done10;
        if (value1 != value2) goto done10;
        value1 = nextfloat(value2, 0.0);
    done10:;
        store<F32>(input, 976, F32(value1));
        goto done3;
    }
    store<U32>(input, 976, 0u);
    value2 = F64(load<F32>(input, 972));
    value1 = expmone((F64(value9) * -0.03556701546178197));
    minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done11;
    if (value1 != value2) goto done11;
    value1 = nextfloat(value2, 0.0);
done11:;
    store<F32>(input, 972, F32(value1));
done3:;
    clientmem::popframe(frame, 32);
}

// 原函式 801
void indirect801(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    U64 value6 = 0;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    arg2 = arg3 + 12u;
    value6 = load<U64>(4557336u, 0);
    do {
        if (!load<U32>(frame, 28)) {
            store<U64>(arg1, 0, 0ull);
            store<U64>(arg1, 8, 0ull);
            goto done3;
        }
        store<U8>(frame, 27, 0u);
        value4 = frame + 27u;
        store<U32>(frame, 20, value4);
        value5 = frame + 28u;
        store<U32>(frame, 16, value5);
        store<U32>(frame, 12, value4);
        store<U32>(frame, 8, value5);
        value4 = load<U8>(arg3, 8);
        if (value4 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 8u));
        store<U64>(frame, 40, value6);
        word0 = frame + 32u;
        word1 = arg3;
        word2 = load<U32>(((frame + 40u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(frame, 27)) {
            store<U64>(arg1, 0, 0ull);
            store<U64>(arg1, 8, 0ull);
            goto done3;
        }
        arg3 = arg3 + 12u;
        word0 = arg3;
    } while (word0 != arg2);
    arg2 = load<U32>(frame, 28);
    word0 = arg2;
    if (!word0) {
        store<U64>(arg1, 0, 0ull);
        store<U64>(arg1, 8, 0ull);
        goto done3;
    }
    switch ((load<U32>(arg2, 0) - 3u)) {
        case 0: goto done9;
        case 1: goto done8;
        case 2: goto done8;
        case 3: goto done10;
        default: goto done8;
    }
done10:;
    value6 = load<U64>(arg2, 8);
    store<U8>(arg1, 8, 1u);
    store<U64>(arg1, 0, value6);
    goto done3;
done9:;
    arg2 = load<U32>(arg2, 8);
    word1 = load<U32>(arg2, 0);
    arg3 = load<U8>(arg2, 11);
    value4 = S32(S8(arg3)) < 0;
    value5 = value4 ? word1 : arg2;
    word3 = load<U32>(arg2, 4);
    recordwriters2583((frame + 40u), value5, (value5 + (value4 ? word3 : arg3)), (frame + 8u));
    arg2 = load<U32>(frame, 44);
    word0 = arg2;
    if (!U32(U32(word0 != 68u) & U32(arg2 != 28u))) {
        store<U64>(arg1, 8, 0ull);
        store<U64>(arg1, 0, 0ull);
        goto done3;
    }
    value6 = load<U64>(frame, 8);
    store<U8>(arg1, 8, 1u);
    store<U64>(arg1, 0, value6);
    goto done3;
done8:;
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 8, 0ull);
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 811
U32 indirect811(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0, word1, word2;
    U32 word3;
    value2 = load<U32>(input, 76);
    if (value2 == 4294967295u) {
        word0 = input;
        input = load<U32>(input, 28);
        frame = clientmem::pushframe(16);
        store<U32>(frame, 8, input);
        store<U32>(input, 4, (load<U32>(input, 4) + 1u));
        word1 = load<U32>(frame, 8);
        input = values618(word1);
        word3 = load<U32>(input, 0);
        word3 = load<U32>(word3, 28);
        value2 = reinterpret_cast<U32(*)(U32, U32)>(word3)(input, 32u);
        input = load<U32>(frame, 8);
        value3 = load<U32>(input, 4) - 1u;
        store<U32>(input, 4, value3);
        if (value3 == 4294967295u) {
            word1 = input;
            word2 = load<U32>(input, 0);
            word2 = load<U32>(word2, 8);
            reinterpret_cast<void(*)(U32)>(word2)(word1);
        }
        clientmem::popframe(frame, 16);
        store<U32>(word0, 76, value2);
    }
    return U32(S32((value2 << 24)) >> (24 & 31));
}

// 原函式 814
void indirect814(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(input, 0);
    if (!(value2 & 2u)) goto done2;
    value3 = value2 & 4294967293u;
    store<U32>(input, 0, value3);
    if ((value2 & 1u)) goto done3;
    value2 = load<U32>(input, 52);
    if (U32(load<U8>(value2, 69)) & 32u) {
        word0 = load<U32>(input, 16);
        value2 = word0 * load<U32>(input, 12);
        value1 = load<U32>(4611664u, 0);
        if (value1 != 4294967295u) goto done6;
        if (load<U32>(4611668u, 0) != 4294967295u) goto done6;
        if (!load<U8>(6567916u, 0)) {
            store<U8>(6567916u, 0, 1u);
        }
        value1 = 4u;
        store<U32>(4611664u, 0, 4u);
        store<U32>(4611668u, 0, 0u);
        store<U32>(frame, 28, 0u);
        if (!load<U32>(frame, 28)) goto done6;
        value1 = 16u;
        store<U32>(4611664u, 0, 16u);
        store<U32>(4611668u, 0, 2u);
    done6:;
        word2 = value1 - urem(value2, value1);
        value4 = ((value1 + urem(word2, value1)) + value2) + 4u;
        if (value2 <= value4) {
            word1 = clientstate::allocatehook::get();
            value3 = reinterpret_cast<U32(*)(U32)>(word1)((value4 ? value4 : 1u));
            if (value3) goto done4;
            value3 = load<U32>(input, 0);
        }
        store<U32>(input, 20, 0u);
        store<U32>(input, 0, (value3 | 2u));
        goto done2;
    }
    value7 = load<U32>(value2, 12);
    value8 = U32(load<U8>(value7, 0));
    word0 = load<U32>(input, 16);
    value2 = word0 * load<U32>(input, 12);
    value9 = load<U32>(input, 8);
    value10 = load<U32>(input, 4);
    value1 = load<U32>(4611664u, 0);
    if (value1 != 4294967295u) goto done9;
    if (load<U32>(4611668u, 0) != 4294967295u) goto done9;
    if (!load<U8>(6567916u, 0)) {
        store<U8>(6567916u, 0, 1u);
    }
    value1 = 4u;
    store<U32>(4611664u, 0, 4u);
    store<U32>(4611668u, 0, 0u);
    store<U32>(frame, 8, 0u);
    if (!load<U32>(frame, 8)) goto done9;
    value1 = 16u;
    store<U32>(4611664u, 0, 16u);
    store<U32>(4611668u, 0, 2u);
done9:;
    word2 = value1 - urem(value2, value1);
    value4 = ((value1 + urem(word2, value1)) + value2) + 4u;
    if (value2 <= value4) {
        word1 = clientstate::allocatehook::get();
        value3 = reinterpret_cast<U32(*)(U32)>(word1)((value4 ? value4 : 1u));
        if (value3) goto done11;
        value3 = load<U32>(input, 0);
    }
    store<U32>(input, 20, 0u);
    store<U32>(input, 0, (value3 | 2u));
    goto done2;
done11:;
    value2 = value8 == 2u;
    value12 = value2 ? 1434u : 1435u;
    value13 = value2 ? 1436u : 1435u;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value2 = value3 + 4u;
    value2 = value2 + (value1 - urem(value2, value1));
    store<U32>((value2 - 4u), 0u, value3);
    store<U32>(input, 20, value2);
    store<U32>(input, 0, (load<U32>(input, 0) | 8u));
    word2 = load<U32>(input, 16);
    word2 = word2 * load<U32>(input, 12);
    word0 = fillmemory(value2, 0u, word2);
    value1 = value7 + 28u;
    value4 = load<U32>(input, 20);
    value14 = U32(value8 != 2u);
repeat13:;
    value3 = 0u;
    do {
        if (!value14) {
            value6 = U32(load<U8>(value1, 0));
            value11 = 2u;
            word0 = load<U8>(value1, 1);
            goto done15;
        }
        value6 = U32(load<U16>(value1, 0));
        value11 = 4u;
        word0 = load<U16>(value1, 2);
    done15:;
        value2 = word0;
        value3 = value3 + value6;
        value1 = value1 + value11;
        if (value2) {
            value1 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value13)((value4 + (value3 << 2)), value1, value2, value7, value10)) + value1;
            value3 = value2 + value3;
            goto done17;
        }
        if (!value3) goto done3;
    done17:;
    } while (S32(value3) < S32(value9));
    value3 = 0u;
    value1 = U32(value1 + U32(U32(value8 == 2u) ? (value1 & 2u) : 0u));
    do {
        value6 = value1 + 4u;
        value2 = value3 + U32(load<U16>(value1, 0));
        value1 = load<U16>(value1, 2);
        if (!value1) {
            value3 = value2;
            word0 = value6;
            goto done20;
        }
        value3 = value1 + value2;
        word0 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value12)((value4 + (value2 << 2)), value6, value1, value7, value10)) + value6;
    done20:;
        value1 = word0;
    } while (S32(value3) < S32(value9));
    value4 = value4 + (load<U32>(input, 16) & 4294967292u);
    goto repeat13;
done4:;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value2 = value3 + 4u;
    value2 = value2 + (value1 - urem(value2, value1));
    store<U32>((value2 - 4u), 0u, value3);
    store<U32>(input, 20, value2);
    store<U32>(input, 0, (load<U32>(input, 0) | 8u));
    word1 = load<U32>(input, 52);
    indirect1786(input, load<U32>(word1, 72));
    store<U64>(frame, 8, 0ull);
    store<U32>(frame, 16, load<U32>(input, 8));
    store<U32>(frame, 20, load<U32>(input, 12));
    value3 = frame + 8u;
    word0 = buffers1785(input, value3, input, value3);
done3:;
    value3 = load<U32>(input, 52);
    store<U32>(value3, 68, (load<U32>(value3, 68) & 4294942719u));
    value2 = load<U32>(value3, 12);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        word0 = load<U32>(input, 52);
        goto done22;
    }
    word0 = value3;
done22:;
    store<U32>(word0, 12, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 815
U32 indirect815(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0;
    U32 word1, word2, word3;
    U64 value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    frame = clientmem::pushframe(1616);
    if (!load<U32>(4611612u, 0)) {
        value9 = 4294967295u;
        if (arg3 != 2u) goto done2;
        sdlerror(381866u, 0u);
        goto done2;
    }
    if (!(!arg3)) goto branch5;
    arg6 = 0u;
    if (S32(arg2) <= 0) {
        goto done2;
    }
    value10 = frame + 1364u;
repeat7:;
    word0 = value9;
    arg4 = load<U32>(4611616u, 0);
    if (S32(arg4) >= 65535) {
        store<U32>(frame, 0, arg4);
        sdlerror(425627u, frame);
        word1 = 0u;
        goto done8;
    }
    value8 = load<U32>(4611632u, 0);
    if (!value8) {
        word1 = 0u;
        word3 = clientstate::allocatehook::get();
        value8 = reinterpret_cast<U32(*)(U32)>(word3)(80u);
        if (!value8) goto done8;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done10;
    }
    store<U32>(4611632u, 0, load<U32>(value8, 72));
done10:;
    arg4 = arg1 + (arg6 * 56u);
    value7 = load<U32>(6564556u, 0);
    if (S32(value7) <= 0) goto done12;
    if (!(value7 == 1u)) goto branch15;
    arg5 = load<U32>(arg4, 0);
    if (!(S32(arg5) <= 1793)) goto branch16;
    switch ((arg5 - 1623u)) {
        case 0: goto done12;
        case 1: goto done14;
        case 2: goto done12;
        default: goto done17;
    }
done17:;
    if (arg5 != 1024u) goto done14;
    goto done12;
branch16:;
    if (arg5 == 1794u) goto done12;
    if (arg5 != 4608u) goto done14;
    goto done12;
branch15:;
    arg5 = load<U32>(arg4, 0);
    if (!(value7 != 2u)) {
    done14:;
        if (arg5 == 513u) goto done12;
    }
    store<U8>(frame, 1456, 0u);
    store<U8>(frame, 1584, 0u);
    if ((arg5 & 4294934528u) == 32768u) {
        word1 = strings456((frame + 1584u), 414693u, 32u);
        arg5 = load<U32>(arg4, 0);
        if (arg5 >= 32769u) {
            store<U32>(frame, 1376, (arg5 - 32768u));
            recordwriters473((frame + 1392u), 16u, 367040u, (frame + 1376u));
            goto done19;
        }
        store<U8>(frame, 1392, 0u);
    done19:;
        value17 = load<U64>(arg4, 4);
        value18 = load<U64>(arg4, 12);
        store<U32>(value10, 0, load<U32>(arg4, 20));
        store<U64>(frame, 1356, value18);
        store<U64>(frame, 1348, value17);
        store<U32>(frame, 1344, (frame + 1392u));
        recordwriters473((frame + 1456u), 128u, 425948u, (frame + 1344u));
        arg5 = load<U32>(arg4, 0);
    }
    if (!(S32(arg5) <= 1535)) goto branch79;
    if (!(S32(arg5) <= 511)) goto branch80;
    switch ((arg5 - 256u)) {
        case 0: goto done78;
        case 1: goto done77;
        case 2: goto done76;
        case 3: goto done75;
        case 4: goto done74;
        case 5: goto done73;
        case 6: goto done72;
        case 7: goto done71;
        case 8: goto done24;
        case 9: goto done24;
        case 10: goto done24;
        case 11: goto done24;
        case 12: goto done24;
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
        case 26: goto done24;
        case 27: goto done24;
        case 28: goto done24;
        case 29: goto done24;
        case 30: goto done24;
        case 31: goto done24;
        case 32: goto done24;
        case 33: goto done24;
        case 34: goto done24;
        case 35: goto done24;
        case 36: goto done24;
        case 37: goto done24;
        case 38: goto done24;
        case 39: goto done24;
        case 40: goto done24;
        case 41: goto done24;
        case 42: goto done24;
        case 43: goto done24;
        case 44: goto done24;
        case 45: goto done24;
        case 46: goto done24;
        case 47: goto done24;
        case 48: goto done24;
        case 49: goto done24;
        case 50: goto done24;
        case 51: goto done24;
        case 52: goto done24;
        case 53: goto done24;
        case 54: goto done24;
        case 55: goto done24;
        case 56: goto done24;
        case 57: goto done24;
        case 58: goto done24;
        case 59: goto done24;
        case 60: goto done24;
        case 61: goto done24;
        case 62: goto done24;
        case 63: goto done24;
        case 64: goto done24;
        case 65: goto done24;
        case 66: goto done24;
        case 67: goto done24;
        case 68: goto done24;
        case 69: goto done24;
        case 70: goto done24;
        case 71: goto done24;
        case 72: goto done24;
        case 73: goto done24;
        case 74: goto done24;
        case 75: goto done24;
        case 76: goto done24;
        case 77: goto done24;
        case 78: goto done24;
        case 79: goto done24;
        case 80: goto done66;
        default: goto done25;
    }
branch80:;
    switch ((arg5 - 768u)) {
        case 0: goto done63;
        case 1: goto done62;
        case 2: goto done61;
        case 3: goto done60;
        case 4: goto done70;
        default: goto done81;
    }
done81:;
    switch ((arg5 - 1024u)) {
        case 0: goto done59;
        case 1: goto done58;
        case 2: goto done57;
        case 3: goto done56;
        default: goto done82;
    }
done82:;
    switch ((arg5 - 512u)) {
        case 0: goto done65;
        case 1: goto done64;
        default: goto done24;
    }
branch79:;
    if (!(S32(arg5) <= 2047)) goto branch83;
    switch ((arg5 - 1536u)) {
        case 0: goto done55;
        case 1: goto done54;
        case 2: goto done53;
        case 3: goto done52;
        case 4: goto done51;
        case 5: goto done50;
        case 6: goto done49;
        case 7: goto done24;
        case 8: goto done24;
        case 9: goto done24;
        case 10: goto done24;
        case 11: goto done24;
        case 12: goto done24;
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
        case 26: goto done24;
        case 27: goto done24;
        case 28: goto done24;
        case 29: goto done24;
        case 30: goto done24;
        case 31: goto done24;
        case 32: goto done24;
        case 33: goto done24;
        case 34: goto done24;
        case 35: goto done24;
        case 36: goto done24;
        case 37: goto done24;
        case 38: goto done24;
        case 39: goto done24;
        case 40: goto done24;
        case 41: goto done24;
        case 42: goto done24;
        case 43: goto done24;
        case 44: goto done24;
        case 45: goto done24;
        case 46: goto done24;
        case 47: goto done24;
        case 48: goto done24;
        case 49: goto done24;
        case 50: goto done24;
        case 51: goto done24;
        case 52: goto done24;
        case 53: goto done24;
        case 54: goto done24;
        case 55: goto done24;
        case 56: goto done24;
        case 57: goto done24;
        case 58: goto done24;
        case 59: goto done24;
        case 60: goto done24;
        case 61: goto done24;
        case 62: goto done24;
        case 63: goto done24;
        case 64: goto done24;
        case 65: goto done24;
        case 66: goto done24;
        case 67: goto done24;
        case 68: goto done24;
        case 69: goto done24;
        case 70: goto done24;
        case 71: goto done24;
        case 72: goto done24;
        case 73: goto done24;
        case 74: goto done24;
        case 75: goto done24;
        case 76: goto done24;
        case 77: goto done24;
        case 78: goto done24;
        case 79: goto done24;
        case 80: goto done48;
        case 81: goto done47;
        case 82: goto done46;
        case 83: goto done45;
        case 84: goto done44;
        case 85: goto done43;
        case 86: goto done42;
        case 87: goto done40;
        case 88: goto done41;
        case 89: goto done39;
        default: goto done84;
    }
done84:;
    switch ((arg5 - 1792u)) {
        case 0: goto done38;
        case 1: goto done37;
        case 2: goto done36;
        default: goto done24;
    }
branch83:;
    if (!(S32(arg5) <= 4351)) goto branch85;
    switch ((arg5 - 4096u)) {
        case 0: goto done32;
        case 1: goto done31;
        case 2: goto done30;
        case 3: goto done29;
        default: goto done86;
    }
done86:;
    switch ((arg5 - 2048u)) {
        case 0: goto done35;
        case 1: goto done34;
        case 2: goto done33;
        default: goto done69;
    }
branch85:;
    if (!(S32(arg5) <= 8191)) goto branch87;
    switch ((arg5 - 4352u)) {
        case 0: goto done28;
        case 1: goto done27;
        default: goto done26;
    }
branch87:;
    switch ((arg5 + 4294959104u)) {
        case 0: goto done68;
        case 1: goto done67;
        default: goto done88;
    }
done88:;
    if (arg5 != 32512u) goto done24;
    goto done22;
done78:;
    word1 = strings456((frame + 1584u), 414754u, 32u);
    store<U32>(frame, 48, load<U32>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 425429u, (frame + 48u));
    goto done22;
done77:;
    word1 = strings456((frame + 1584u), 416331u, 32u);
    goto done22;
done76:;
    word1 = strings456((frame + 1584u), 413888u, 32u);
    goto done22;
done75:;
    word1 = strings456((frame + 1584u), 417095u, 32u);
    goto done22;
done74:;
    word1 = strings456((frame + 1584u), 417123u, 32u);
    goto done22;
done73:;
    word1 = strings456((frame + 1584u), 417150u, 32u);
    goto done22;
done72:;
    word1 = strings456((frame + 1584u), 417178u, 32u);
    goto done22;
done71:;
    word1 = strings456((frame + 1584u), 417729u, 32u);
    goto done22;
done70:;
    word1 = strings456((frame + 1584u), 417711u, 32u);
    goto done22;
done69:;
    if (arg5 != 2304u) goto done24;
    word1 = strings456((frame + 1584u), 416519u, 32u);
    goto done22;
done68:;
    word1 = strings456((frame + 1584u), 414763u, 32u);
    goto done22;
done67:;
    word1 = strings456((frame + 1584u), 414788u, 32u);
    goto done22;
done66:;
    word1 = strings456((frame + 1584u), 414645u, 32u);
    arg5 = 426916u;
    value9 = frame + 1392u;
    word1 = value9;
    value7 = load<U8>(arg4, 12);
    if (value7 <= 3u) {
        word2 = load<U32>(((value7 << 2) + 4561320u), 0u);
        goto done89;
    }
    word2 = 426916u;
done89:;
    word1 = strings456(word1, word2, 64u);
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 76, load<U32>(arg4, 16));
    store<U64>(frame, 64, value17);
    store<U32>(frame, 72, value9);
    recordwriters473((frame + 1456u), 128u, 426863u, (frame + 64u));
    goto done22;
done65:;
    word1 = strings456((frame + 1584u), 414662u, 32u);
    arg5 = 426916u;
    value9 = frame + 1392u;
    word1 = value9;
    value7 = load<U8>(arg4, 12);
    if (value7 <= 18u) {
        word2 = load<U32>(((value7 << 2) + 4561336u), 0u);
        goto done90;
    }
    word2 = 426916u;
done90:;
    word1 = strings456(word1, word2, 64u);
    value17 = load<U64>(arg4, 4);
    store<U64>(frame, 92, load<U64>(arg4, 16));
    store<U64>(frame, 80, value17);
    store<U32>(frame, 88, value9);
    recordwriters473((frame + 1456u), 128u, 426808u, (frame + 80u));
    goto done22;
done64:;
    word1 = strings456((frame + 1584u), 414707u, 32u);
    store<U32>(frame, 112, load<U32>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 425429u, (frame + 112u));
    goto done22;
done63:;
    word1 = strings456((frame + 1584u), 415764u, 32u);
    arg5 = U32(load<U8>(arg4, 12));
    value7 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 16);
    store<U32>(frame, 152, U32(load<U16>(arg4, 24)));
    store<U64>(frame, 144, value18);
    store<U64>(frame, 128, value17);
    store<U32>(frame, 140, (value7 ? 393705u : 394568u));
    store<U32>(frame, 136, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425486u, (frame + 128u));
    goto done22;
done62:;
    word1 = strings456((frame + 1584u), 415494u, 32u);
    arg5 = U32(load<U8>(arg4, 12));
    value7 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 16);
    store<U32>(frame, 184, U32(load<U16>(arg4, 24)));
    store<U64>(frame, 176, value18);
    store<U64>(frame, 160, value17);
    store<U32>(frame, 172, (value7 ? 393705u : 394568u));
    store<U32>(frame, 168, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425486u, (frame + 160u));
    goto done22;
done61:;
    word1 = strings456((frame + 1584u), 416315u, 32u);
    value17 = load<U64>(arg4, 4);
    store<U64>(frame, 204, load<U64>(arg4, 44));
    store<U64>(frame, 192, value17);
    store<U32>(frame, 200, (arg4 + 12u));
    recordwriters473((frame + 1456u), 128u, 426684u, (frame + 192u));
    goto done22;
done60:;
    word1 = strings456((frame + 1584u), 414516u, 32u);
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 232, (arg4 + 12u));
    store<U64>(frame, 224, value17);
    recordwriters473((frame + 1456u), 128u, 427003u, (frame + 224u));
    goto done22;
done59:;
    word1 = strings456((frame + 1584u), 415987u, 32u);
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 12);
    value19 = load<U64>(arg4, 20);
    store<U64>(frame, 264, load<U64>(arg4, 28));
    store<U64>(frame, 256, value19);
    store<U64>(frame, 248, value18);
    store<U64>(frame, 240, value17);
    recordwriters473((frame + 1456u), 128u, 426612u, (frame + 240u));
    goto done22;
done58:;
    word1 = strings456((frame + 1584u), 415834u, 32u);
    arg5 = load<U32>(arg4, 12);
    value17 = load<U64>(arg4, 4);
    value7 = U32(load<U8>(arg4, 16));
    value11 = U32(load<U8>(arg4, 17));
    value18 = load<U64>(arg4, 20);
    store<U32>(frame, 292, U32(load<U8>(arg4, 18)));
    store<U64>(frame, 296, value18);
    store<U32>(frame, 288, U32(U32(value11 == 1u) ? 399877u : 399885u));
    store<U32>(frame, 284, value7);
    store<U64>(frame, 272, value17);
    store<U32>(frame, 280, arg5);
    recordwriters473((frame + 1456u), 128u, 426487u, (frame + 272u));
    goto done22;
done57:;
    word1 = strings456((frame + 1584u), 415556u, 32u);
    arg5 = load<U32>(arg4, 12);
    value17 = load<U64>(arg4, 4);
    value7 = U32(load<U8>(arg4, 16));
    value11 = U32(load<U8>(arg4, 17));
    value18 = load<U64>(arg4, 20);
    store<U32>(frame, 324, U32(load<U8>(arg4, 18)));
    store<U64>(frame, 328, value18);
    store<U32>(frame, 320, U32(U32(value11 == 1u) ? 399877u : 399885u));
    store<U32>(frame, 316, value7);
    store<U64>(frame, 304, value17);
    store<U32>(frame, 312, arg5);
    recordwriters473((frame + 1456u), 128u, 426487u, (frame + 304u));
    goto done22;
done56:;
    word1 = strings456((frame + 1584u), 416245u, 32u);
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 12);
    value20 = load<F32>(arg4, 28);
    value21 = load<F32>(arg4, 32);
    arg5 = load<U32>(arg4, 24);
    store<U32>(frame, 352, load<U32>(arg4, 20));
    store<U32>(frame, 376, (arg5 ? 400096u : 385926u));
    store<F64>(frame, 368, F64(value21));
    store<F64>(frame, 360, F64(value20));
    store<U64>(frame, 344, value18);
    store<U64>(frame, 336, value17);
    recordwriters473((frame + 1456u), 128u, 425678u, (frame + 336u));
    goto done22;
done55:;
    word1 = strings456((frame + 1584u), 415909u, 32u);
    value17 = load<U64>(arg4, 4);
    arg5 = U32(load<U8>(arg4, 12));
    store<U32>(frame, 396, U32(load<S16>(arg4, 16)));
    store<U32>(frame, 392, arg5);
    store<U64>(frame, 384, value17);
    recordwriters473((frame + 1456u), 128u, 426766u, (frame + 384u));
    goto done22;
done54:;
    word1 = strings456((frame + 1584u), 415969u, 32u);
    value17 = load<U64>(arg4, 4);
    arg5 = U32(load<U8>(arg4, 12));
    value7 = U32(load<S16>(arg4, 16));
    store<U32>(frame, 416, U32(load<S16>(arg4, 18)));
    store<U32>(frame, 412, value7);
    store<U32>(frame, 408, arg5);
    store<U64>(frame, 400, value17);
    recordwriters473((frame + 1456u), 128u, 426563u, (frame + 400u));
    goto done22;
done53:;
    word1 = strings456((frame + 1584u), 415892u, 32u);
    value17 = load<U64>(arg4, 4);
    arg5 = U32(load<U8>(arg4, 12));
    store<U32>(frame, 444, U32(load<U8>(arg4, 13)));
    store<U32>(frame, 440, arg5);
    store<U64>(frame, 432, value17);
    recordwriters473((frame + 1456u), 128u, 425445u, (frame + 432u));
    goto done22;
done52:;
    word1 = strings456((frame + 1584u), 415791u, 32u);
    arg5 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 456, U32(load<U8>(arg4, 12)));
    store<U64>(frame, 448, value17);
    store<U32>(frame, 460, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425762u, (frame + 448u));
    goto done22;
done51:;
    word1 = strings456((frame + 1584u), 415517u, 32u);
    arg5 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 472, U32(load<U8>(arg4, 12)));
    store<U64>(frame, 464, value17);
    store<U32>(frame, 476, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425762u, (frame + 464u));
    goto done22;
done50:;
    word1 = strings456((frame + 1584u), 417747u, 32u);
    store<U64>(frame, 480, load<U64>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 426741u, (frame + 480u));
    goto done22;
done49:;
    word1 = strings456((frame + 1584u), 417355u, 32u);
    store<U64>(frame, 496, load<U64>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 426741u, (frame + 496u));
    goto done22;
done48:;
    word1 = strings456((frame + 1584u), 415927u, 32u);
    value17 = load<U64>(arg4, 4);
    arg5 = U32(load<U8>(arg4, 12));
    store<U32>(frame, 524, U32(load<S16>(arg4, 16)));
    store<U32>(frame, 520, arg5);
    store<U64>(frame, 512, value17);
    recordwriters473((frame + 1456u), 128u, 426766u, (frame + 512u));
    goto done22;
done47:;
    word1 = strings456((frame + 1584u), 415809u, 32u);
    arg5 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 536, U32(load<U8>(arg4, 12)));
    store<U64>(frame, 528, value17);
    store<U32>(frame, 540, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425762u, (frame + 528u));
    goto done22;
done46:;
    word1 = strings456((frame + 1584u), 415533u, 32u);
    arg5 = U32(load<U8>(arg4, 13));
    value17 = load<U64>(arg4, 4);
    store<U32>(frame, 552, U32(load<U8>(arg4, 12)));
    store<U64>(frame, 544, value17);
    store<U32>(frame, 556, U32(U32(arg5 == 1u) ? 399877u : 399885u));
    recordwriters473((frame + 1456u), 128u, 425762u, (frame + 544u));
    goto done22;
done45:;
    word1 = strings456((frame + 1584u), 417766u, 32u);
    store<U64>(frame, 560, load<U64>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 426741u, (frame + 560u));
    goto done22;
done44:;
    word1 = strings456((frame + 1584u), 417376u, 32u);
    store<U64>(frame, 576, load<U64>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 426741u, (frame + 576u));
    goto done22;
done43:;
    word1 = strings456((frame + 1584u), 417533u, 32u);
    store<U64>(frame, 592, load<U64>(arg4, 4));
    recordwriters473((frame + 1456u), 128u, 426741u, (frame + 592u));
    goto done22;
done42:;
    word1 = strings456((frame + 1584u), 415854u, 32u);
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 12);
    value20 = load<F32>(arg4, 20);
    value21 = load<F32>(arg4, 24);
    store<F64>(frame, 640, F64(load<F32>(arg4, 28)));
    store<F64>(frame, 632, F64(value21));
    store<F64>(frame, 624, F64(value20));
    store<U64>(frame, 616, value18);
    store<U64>(frame, 608, value17);
    recordwriters473((frame + 1456u), 128u, 426165u, (frame + 608u));
    goto done22;
done41:;
    word1 = strings456((frame + 1584u), 415574u, 32u);
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 12);
    value20 = load<F32>(arg4, 20);
    value21 = load<F32>(arg4, 24);
    store<F64>(frame, 688, F64(load<F32>(arg4, 28)));
    store<F64>(frame, 680, F64(value21));
    store<F64>(frame, 672, F64(value20));
    store<U64>(frame, 664, value18);
    store<U64>(frame, 656, value17);
    recordwriters473((frame + 1456u), 128u, 426165u, (frame + 656u));
    goto done22;
done40:;
    word1 = strings456((frame + 1584u), 416003u, 32u);
    value17 = load<U64>(arg4, 4);
    value18 = load<U64>(arg4, 12);
    value20 = load<F32>(arg4, 20);
    value21 = load<F32>(arg4, 24);
    store<F64>(frame, 736, F64(load<F32>(arg4, 28)));
    store<F64>(frame, 728, F64(value21));
    store<F64>(frame, 720, F64(value20));
    store<U64>(frame, 712, value18);
    store<U64>(frame, 704, value17);
    recordwriters473((frame + 1456u), 128u, 426165u, (frame + 704u));
    goto done22;
done39:;
    word1 = strings456((frame + 1584u), 416492u, 32u);
    value20 = load<F32>(arg4, 20);
    value17 = load<U64>(arg4, 4);
    arg5 = load<U32>(arg4, 12);
    value21 = load<F32>(arg4, 16);
    store<F64>(frame, 784, F64(load<F32>(arg4, 24)));
    store<F64>(frame, 776, F64(value20));
    store<F64>(frame, 768, F64(value21));
    store<U32>(frame, 760, arg5);
    store<U64>(frame, 752, value17);
    recordwriters473((frame + 1456u), 128u, 426325u, (frame + 752u));
    goto done22;
done38:;
    word1 = strings456((frame + 1584u), 415776u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 24);
    value21 = load<F32>(arg4, 28);
    value22 = load<F32>(arg4, 32);
    value23 = load<F32>(arg4, 36);
    value24 = load<F32>(arg4, 40);
    store<U64>(frame, 816, load<U64>(arg4, 16));
    store<F64>(frame, 856, F64(value24));
    store<F64>(frame, 848, F64(value23));
    store<F64>(frame, 840, F64(value22));
    store<F64>(frame, 832, F64(value21));
    store<F64>(frame, 824, F64(value20));
    store<U64>(frame, 808, value17);
    store<U32>(frame, 800, arg5);
    recordwriters473((frame + 1456u), 128u, 426088u, (frame + 800u));
    goto done22;
done37:;
    word1 = strings456((frame + 1584u), 415504u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 24);
    value21 = load<F32>(arg4, 28);
    value22 = load<F32>(arg4, 32);
    value23 = load<F32>(arg4, 36);
    value24 = load<F32>(arg4, 40);
    store<U64>(frame, 880, load<U64>(arg4, 16));
    store<F64>(frame, 920, F64(value24));
    store<F64>(frame, 912, F64(value23));
    store<F64>(frame, 904, F64(value22));
    store<F64>(frame, 896, F64(value21));
    store<F64>(frame, 888, F64(value20));
    store<U64>(frame, 872, value17);
    store<U32>(frame, 864, arg5);
    recordwriters473((frame + 1456u), 128u, 426088u, (frame + 864u));
    goto done22;
done36:;
    word1 = strings456((frame + 1584u), 415952u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 24);
    value21 = load<F32>(arg4, 28);
    value22 = load<F32>(arg4, 32);
    value23 = load<F32>(arg4, 36);
    value24 = load<F32>(arg4, 40);
    store<U64>(frame, 944, load<U64>(arg4, 16));
    store<F64>(frame, 984, F64(value24));
    store<F64>(frame, 976, F64(value23));
    store<F64>(frame, 968, F64(value22));
    store<F64>(frame, 960, F64(value21));
    store<F64>(frame, 952, F64(value20));
    store<U64>(frame, 936, value17);
    store<U32>(frame, 928, arg5);
    recordwriters473((frame + 1456u), 128u, 426088u, (frame + 928u));
    goto done22;
done35:;
    word1 = strings456((frame + 1584u), 416634u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 28);
    value21 = load<F32>(arg4, 32);
    value22 = load<F32>(arg4, 36);
    value18 = load<U64>(arg4, 16);
    store<U32>(frame, 1016, load<U32>(arg4, 24));
    store<U64>(frame, 1008, value18);
    store<F64>((frame + 1040u), 0u, F64(value22));
    store<F64>((frame + 1032u), 0u, F64(value21));
    store<F64>((frame + 1024u), 0u, F64(value20));
    store<U64>(frame, 1000, value17);
    store<U32>(frame, 992, arg5);
    recordwriters473((frame + 1456u), 128u, 426011u, (frame + 992u));
    goto done22;
done34:;
    word1 = strings456((frame + 1584u), 417078u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 28);
    value21 = load<F32>(arg4, 32);
    value22 = load<F32>(arg4, 36);
    value18 = load<U64>(arg4, 16);
    store<U32>((frame + 1080u), 0u, load<U32>(arg4, 24));
    store<U64>((frame + 1072u), 0u, value18);
    store<F64>((frame + 1104u), 0u, F64(value22));
    store<F64>((frame + 1096u), 0u, F64(value21));
    store<F64>((frame + 1088u), 0u, F64(value20));
    store<U64>(frame, 1064, value17);
    store<U32>(frame, 1056, arg5);
    recordwriters473((frame + 1456u), 128u, 426011u, (frame + 1056u));
    goto done22;
done33:;
    word1 = strings456((frame + 1584u), 416652u, 32u);
    arg5 = load<U32>(arg4, 4);
    value17 = load<U64>(arg4, 8);
    value20 = load<F32>(arg4, 16);
    value21 = load<F32>(arg4, 20);
    value22 = load<F32>(arg4, 24);
    value23 = load<F32>(arg4, 28);
    store<U32>((frame + 1168u), 0u, U32(load<U16>(arg4, 32)));
    store<F64>((frame + 1160u), 0u, F64(value23));
    store<F64>((frame + 1152u), 0u, F64(value22));
    store<F64>((frame + 1144u), 0u, F64(value21));
    store<F64>((frame + 1136u), 0u, F64(value20));
    store<U64>(frame, 1128, value17);
    store<U32>(frame, 1120, arg5);
    recordwriters473((frame + 1456u), 128u, 425357u, (frame + 1120u));
    goto done22;
done32:;
    word1 = strings456((frame + 1584u), 416833u, 32u);
    arg5 = load<U32>(arg4, 8);
    value7 = load<U32>(arg4, 4);
    store<U32>(frame, 1192, load<U32>(arg4, 12));
    store<U32>(frame, 1188, value7);
    store<U32>(frame, 1184, arg5);
    recordwriters473((frame + 1456u), 128u, 425563u, (frame + 1184u));
    goto done22;
done31:;
    word1 = strings456((frame + 1584u), 414460u, 32u);
    arg5 = load<U32>(arg4, 8);
    value7 = load<U32>(arg4, 4);
    store<U32>(frame, 1208, load<U32>(arg4, 12));
    store<U32>(frame, 1204, value7);
    store<U32>(frame, 1200, arg5);
    recordwriters473((frame + 1456u), 128u, 425563u, (frame + 1200u));
    goto done22;
done30:;
    word1 = strings456((frame + 1584u), 416081u, 32u);
    arg5 = load<U32>(arg4, 8);
    value7 = load<U32>(arg4, 4);
    store<U32>(frame, 1224, load<U32>(arg4, 12));
    store<U32>(frame, 1220, value7);
    store<U32>(frame, 1216, arg5);
    recordwriters473((frame + 1456u), 128u, 425563u, (frame + 1216u));
    goto done22;
done29:;
    word1 = strings456((frame + 1584u), 416458u, 32u);
    arg5 = load<U32>(arg4, 8);
    value7 = load<U32>(arg4, 4);
    store<U32>(frame, 1240, load<U32>(arg4, 12));
    store<U32>(frame, 1236, value7);
    store<U32>(frame, 1232, arg5);
    recordwriters473((frame + 1456u), 128u, 425563u, (frame + 1232u));
    goto done22;
done28:;
    word1 = strings456((frame + 1584u), 417792u, 32u);
    arg5 = U32(load<U8>(arg4, 12));
    store<U64>(frame, 1248, load<U64>(arg4, 4));
    store<U32>(frame, 1256, (arg5 ? 393705u : 394568u));
    recordwriters473((frame + 1456u), 128u, 425806u, (frame + 1248u));
    goto done22;
done27:;
    word1 = strings456((frame + 1584u), 417404u, 32u);
    arg5 = U32(load<U8>(arg4, 12));
    store<U64>(frame, 1264, load<U64>(arg4, 4));
    store<U32>(frame, 1272, (arg5 ? 393705u : 394568u));
    recordwriters473((frame + 1456u), 128u, 425806u, (frame + 1264u));
    goto done22;
done26:;
    if (arg5 != 4608u) goto done24;
    word1 = strings456((frame + 1584u), 416475u, 32u);
    value20 = load<F32>(arg4, 16);
    value21 = load<F32>(arg4, 20);
    value22 = load<F32>(arg4, 24);
    value23 = load<F32>(arg4, 28);
    value24 = load<F32>(arg4, 12);
    value17 = load<U64>(arg4, 4);
    store<F64>((frame + 1328u), 0u, F64(load<F32>(arg4, 32)));
    store<F64>((frame + 1320u), 0u, F64(value23));
    store<F64>((frame + 1312u), 0u, F64(value22));
    store<F64>((frame + 1304u), 0u, F64(value21));
    store<F64>((frame + 1296u), 0u, F64(value20));
    store<U64>(frame, 1280, value17);
    store<F64>(frame, 1288, F64(value24));
    recordwriters473((frame + 1456u), 128u, 426234u, (frame + 1280u));
    goto done22;
done25:;
    if (arg5) {
    done24:;
        if (load<U8>(frame, 1584)) goto done21;
        word1 = strings456((frame + 1584u), 415734u, 32u);
        store<U32>(frame, 32, load<U32>(arg4, 0));
        recordwriters473((frame + 1456u), 128u, 426938u, (frame + 32u));
        goto done22;
    }
    word1 = strings456((frame + 1584u), 414678u, 32u);
    word1 = strings456((frame + 1456u), 427130u, 128u);
done22:;
    if (!load<U8>(frame, 1584)) goto done12;
done21:;
    store<U32>(frame, 20, (frame + 1456u));
    store<U32>(frame, 16, (frame + 1584u));
    recordwriters1345(377608u, (frame + 16u));
done12:;
    store<U64>(value8, 0, load<U64>(arg4, 0));
    store<U64>(value8, 48, load<U64>(arg4, 48));
    store<U64>(value8, 40, load<U64>(arg4, 40));
    store<U64>(value8, 32, load<U64>(arg4, 32));
    store<U64>(value8, 24, load<U64>(arg4, 24));
    store<U64>(value8, 16, load<U64>(arg4, 16));
    store<U64>(value8, 8, load<U64>(arg4, 8));
    arg5 = load<U32>(arg4, 0);
    if (arg5 != 513u) {
        if (arg5 != 32512u) goto done91;
        store<U32>(6563496u, 0, (load<U32>(6563496u, 0) + 1u));
        goto done91;
    }
    arg4 = load<U32>(arg4, 8);
    store<U64>(value8, 56, load<U64>(arg4, 0));
    store<U32>((value8 + 64u), 0u, load<U32>(arg4, 8));
    store<U32>(value8, 8, (value8 + 56u));
done91:;
    arg4 = load<U32>(4611628u, 0);
    if (arg4) {
        store<U32>(arg4, 72, value8);
        goto done93;
    }
    store<U32>(4611624u, 0, value8);
done93:;
    store<U32>(4611628u, 0, value8);
    store<U32>(value8, 72, 0u);
    store<U32>(value8, 68, arg4);
    arg4 = load<U32>(4611616u, 0);
    store<U32>(4611616u, 0, (arg4 + 1u));
    word1 = 1u;
    if (S32(arg4) < S32(load<U32>(4611620u, 0))) goto done8;
    store<U32>(4611620u, 0, (arg4 + 1u));
    word1 = 1u;
done8:;
    value9 = word0 + word1;
    ++arg6;
    word0 = arg6;
    if (word0 != arg2) goto repeat7;
    goto done4;
branch5:;
    if (arg3 == 2u) {
        value8 = load<U32>(4611636u, 0);
        if (value8) {
            value9 = load<U32>(4611640u, 0);
            do {
                value7 = value8;
                value8 = load<U32>(value7, 12);
                store<U32>(value7, 12, value9);
                value9 = value7;
            } while (value8);
            store<U32>(4611640u, 0, value9);
        }
        store<U32>(4611636u, 0, 0u);
    }
    value9 = 0u;
    value11 = load<U32>(4611624u, 0);
    if (!value11) goto done2;
    value15 = arg3 != 2u;
    value16 = value15 | U32(!arg1);
    do {
        if (U32(S32(arg2) <= S32(value9)) ? arg1 : 0u) goto done4;
        value7 = value11;
        value11 = load<U32>(value7, 72);
        value14 = load<U32>(value7, 0);
        if (value14 < arg4) goto done99;
        if (arg5 < value14) goto done99;
        if (!arg1) goto done100;
        value12 = arg1 + (value9 * 56u);
        store<U64>(value12, 0, load<U64>(value7, 0));
        store<U64>(value12, 48, load<U64>(value7, 48));
        store<U64>(value12, 40, load<U64>(value7, 40));
        store<U64>(value12, 32, load<U64>(value7, 32));
        store<U64>(value12, 24, load<U64>(value7, 24));
        store<U64>(value12, 16, load<U64>(value7, 16));
        store<U64>(value12, 8, load<U64>(value7, 8));
        if (load<U32>(value7, 0) == 513u) {
            value8 = load<U32>(4611640u, 0);
            if (value8) {
                store<U32>(4611640u, 0, load<U32>(value8, 12));
                goto done102;
            }
            value8 = 0u;
            word1 = clientstate::allocatehook::get();
            value10 = reinterpret_cast<U32(*)(U32)>(word1)(16u);
            if (!value10) goto done102;
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            value8 = value10;
        done102:;
            value10 = load<U32>(value7, 8);
            store<U64>(value8, 0, load<U64>(value10, 0));
            store<U32>(value8, 8, load<U32>(value10, 8));
            store<U32>(value8, 12, load<U32>(4611636u, 0));
            store<U32>(4611636u, 0, value8);
            store<U32>(value12, 8, value8);
        }
        if (value15) goto done100;
        value8 = load<U32>(value7, 68);
        if (value8) {
            store<U32>(value8, 72, load<U32>(value7, 72));
        }
        value10 = load<U32>(value7, 72);
        if (value10) {
            store<U32>(value10, 68, value8);
        }
        if (value7 == load<U32>(4611624u, 0)) {
            store<U32>(4611624u, 0, value10);
        }
        if (value7 == load<U32>(4611628u, 0)) {
            store<U32>(4611628u, 0, load<U32>(value7, 68));
        }
        if (load<U32>(value7, 0) == 32512u) {
            store<U32>(6563496u, 0, (load<U32>(6563496u, 0) - 1u));
        }
        store<U32>(value7, 72, load<U32>(4611632u, 0));
        store<U32>(4611632u, 0, value7);
        store<U32>(4611616u, 0, (load<U32>(4611616u, 0) - 1u));
    done100:;
        if (value14 == 32512u) {
            if (!arg6) goto done99;
            value13 = value13 + value16;
            if (S32(value13) < S32(load<U32>(6563496u, 0))) goto done99;
        }
        ++value9;
    done99:;
    } while (value11);
done4:;
    if (arg3) goto done2;
    if (S32(value9) <= 0) goto done2;
    arg1 = load<U32>(6568176u, 0);
    if (!arg1) goto done2;
    arg2 = load<U32>(arg1, 276);
    if (!arg2) goto done2;
    arg3 = load<U32>(arg1, 364);
    if (!arg3) goto done2;
    reinterpret_cast<void(*)(U32, U32)>(arg2)(arg1, arg3);
    store<U32>(arg1, 364, 0u);
done2:;
    clientmem::popframe(frame, 1616);
    return value9;
}

// 原函式 816
U32 indirect816(U32 arg1, F64 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, word0, word1;
    U32 word4;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, real2;
    F32 maximum;
    F32 real0, real1, real3;
    F64 value12 = 0, decimal3;
    F64 magnitude;
    frame = clientmem::pushframe(16);
    word0 = frame;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560520u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value4 = arg1;
    do {
        value3 = value4;
        value12 = load<F64>(value3, 0);
        if (arg2 == value12) {
            word0 = value3;
            goto done3;
        }
        magnitude = __builtin_fabs((value12 - arg2));
        if (magnitude < 8.881784197001252e-16) goto done7;
        real0 = load<F32>(frame, 0);
        real1 = load<F32>(frame, 4);
        real2 = load<F32>(value3, 8);
        real3 = load<F32>((value3 + 12u), 0u);
        if (!values554(real0, real1, real2, real3)) goto done8;
        value4 = load<U32>(arg1, 196);
        if (value4 == 1u) goto done7;
        word0 = frame + 8u;
        word1 = load<U32>(arg1, 164);
        real2 = load<F32>(arg1, 184);
        decimal3 = (value12 + arg2) * 0.5;
        word4 = load<U32>(((value4 << 2) + 4560520u), 0u);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        value10 = load<F32>(frame, 8);
        value9 = load<F32>(value3, 8);
        value7 = value10 - value9;
        real0 = value7 * value7;
        value11 = load<F32>(frame, 12);
        value8 = load<F32>(value3, 12);
        value7 = value11 - value8;
        real0 = real0 + (value7 * value7);
        real1 = value9;
        value9 = load<F32>(frame, 0);
        value7 = real1 - value9;
        real1 = value7 * value7;
        real2 = value8;
        value8 = load<F32>(frame, 4);
        value7 = real2 - value8;
        value7 = real1 + (value7 * value7);
        maximum = __builtin_wasm_max_f32((value7 + value7), 2.384185791015625e-07f);
        if (real0 > maximum) goto done8;
        real0 = maximum;
        value7 = value10 - value9;
        real1 = value7 * value7;
        value7 = value11 - value8;
        if (!U32(real0 < (real1 + (value7 * value7)))) goto done7;
    done8:;
        if (!(!U32(load<F64>(value3, 0) > arg2))) {
            value3 = 0u;
            goto done2;
        done7:;
            if (!arg3) goto done2;
            value4 = load<U32>(value3, 20);
            if (value3 == value4) {
                value3 = 0u;
                goto done2;
            }
            value8 = load<F32>(frame, 4);
            value7 = load<F32>(frame, 0);
            do {
                word0 = load<U32>(value4, 16);
                if (load<U32>(word0, 32) != arg1) goto done11;
                if (load<F64>(value4, 0) != arg2) goto done11;
                if (load<F32>(value4, 8) != value7) goto done11;
                if (load<F32>(value4, 12) != value8) goto done11;
                word0 = value3;
                goto done3;
            done11:;
                value4 = load<U32>(value4, 20);
                word0 = value4;
            } while (word0 != value3);
            value3 = 0u;
            goto done2;
        }
        value4 = load<U32>(value3, 64);
    } while (value4);
    word0 = 0u;
done3:;
    value4 = word0;
    if (!arg3) goto done2;
    arg1 = load<U32>(value4, 20);
    if (value4 == arg1) {
        value3 = 0u;
        goto done2;
    }
    do {
        if (load<U8>(arg1, 24)) goto done14;
        value6 = load<U32>(arg1, 16);
        if (load<U32>(value6, 32) != arg3) goto done14;
        if (arg1 == value6) goto done2;
    done14:;
        arg1 = load<U32>(arg1, 20);
        word0 = arg1;
    } while (word0 != value4);
    value3 = 0u;
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 817
U32 indirect817(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1, word2, word3, word4;
    F64 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, decimal0;
    F64 decimal1, decimal2, decimal3;
    F32 value26 = 0, value27 = 0, real2, real1, real0;
    frame = clientmem::pushframe(528);
    word0 = 1u;
    value10 = load<U32>(arg3, 20);
    if (arg3 == value10) goto done2;
    value11 = load<U32>(arg2, 32);
    value17 = frame + 248u;
    value4 = 100000u;
repeat4:;
    value14 = value4;
    if (!(value14 >= 2u)) goto branch5;
    value3 = load<U32>(value10, 16);
    value7 = load<U32>(value3, 32);
    if (value7 == value11) goto done6;
    if (load<U8>(value10, 24)) goto done6;
    if (value3 != value10) goto done6;
    value21 = load<F64>(value10, 0);
    value4 = load<U32>(arg1, 0);
    if (value4) {
        do {
            value6 = load<U32>(value4, 12);
            word0 = load<U32>(value6, 16);
            value3 = load<U32>(word0, 32);
            value8 = load<U32>(value4, 4);
            word0 = load<U32>(value8, 16);
            value9 = load<U32>(word0, 32);
            if (value9 != value11) goto done9;
            if (value3 != value7) goto done9;
            value3 = value7;
            decimal0 = load<F64>(value6, 0) - value21;
            word1 = load<U32>(value4, 16);
            if ((decimal0 * (load<F64>(word1, 0) - value21)) <= 0.0) goto done6;
        done9:;
            if (value3 != value11) goto done10;
            if (value7 != value9) goto done10;
            decimal0 = load<F64>(value8, 0) - value21;
            word1 = load<U32>(value4, 8);
            if ((decimal0 * (load<F64>(word1, 0) - value21)) <= 0.0) goto done6;
        done10:;
            value4 = load<U32>(value4, 0);
        } while (value4);
    }
    value4 = load<U32>(arg1, 4);
    if (value4) {
        do {
            value6 = load<U32>(value4, 12);
            word0 = load<U32>(value6, 16);
            value3 = load<U32>(word0, 32);
            value8 = load<U32>(value4, 4);
            word0 = load<U32>(value8, 16);
            value9 = load<U32>(word0, 32);
            if (value9 != value11) goto done13;
            if (value3 != value7) goto done13;
            value3 = value7;
            decimal0 = load<F64>(value6, 0) - value21;
            word1 = load<U32>(value4, 16);
            if ((decimal0 * (load<F64>(word1, 0) - value21)) <= 0.0) goto done6;
        done13:;
            if (value3 != value11) goto done14;
            if (value7 != value9) goto done14;
            decimal0 = load<F64>(value8, 0) - value21;
            word1 = load<U32>(value4, 8);
            if ((decimal0 * (load<F64>(word1, 0) - value21)) <= 0.0) goto done6;
        done14:;
            value4 = load<U32>(value4, 0);
        } while (value4);
    }
    word0 = frame + 504u;
    word1 = load<U32>(value11, 164);
    real2 = load<F32>(value11, 184);
    decimal3 = load<F64>(arg2, 0);
    word4 = (load<U32>(value11, 196) << 2) + 4560324u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value21 = F64(load<F32>(arg2, 8));
    store<F64>(frame, 472, value21);
    value26 = load<F32>(arg2, 12);
    store<F64>(frame, 488, (load<F64>(frame, 512) + value21));
    value21 = F64(value26);
    store<F64>(frame, 480, value21);
    store<F64>(frame, 496, (value21 - load<F64>(frame, 504)));
    value4 = 0u;
    store<U16>(frame, 460, 0u);
    store<U8>(frame, 465, 0u);
    value3 = frame + 8u;
    word0 = fillmemory(value3, 0u, 448u);
    store<U8>(frame, 462, 0u);
    store<U16>(frame, 463, 256u);
    store<U32>(frame, 456, 0u);
    word0 = load<U32>(value7, 164);
    real1 = load<F32>(value7, 184);
    word2 = frame + 472u;
    word3 = value3;
    word4 = (load<U32>(value7, 196) << 2) + 4560304u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    value3 = load<U8>(frame, 462);
    if (!value3) goto done6;
    do {
        value21 = load<F64>((value17 + (value4 << 3)), 0u);
        if (((0.0 - value21) * (1.0 - value21)) <= 0.0) {
            value3 = (frame + 8u) + (value4 << 4);
            decimal0 = load<F64>(value3, 0);
            decimal1 = load<F64>(value3, 8);
            decimal2 = F64(load<F32>(arg2, 8));
            decimal3 = F64(load<F32>(arg2, 12));
            if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done17;
            value3 = frame + 520u;
            word0 = value3;
            word1 = load<U32>(value7, 164);
            real2 = load<F32>(value7, 184);
            decimal3 = value21;
            word4 = (load<U32>(value7, 196) << 2) + 4560520u;
            word4 = load<U32>(word4, 0);
            reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
            value3 = indirect867(value7, value21, value3);
            if (value3 == value10) goto done17;
            word0 = load<U32>(value3, 16);
            word0 = recordwriters1150(word0, arg2);
            if (load<U8>(value3, 24)) goto done17;
            value13 = load<U32>(arg2, 32);
            value6 = load<U32>(value13, 196);
            word0 = value6;
            word1 = load<U32>(value3, 16);
            value12 = load<U32>(word1, 32);
            value8 = load<U32>(value12, 196);
            if (S32(word0) < S32(value8)) goto done19;
            if (S32(value6) > S32(value8)) goto done20;
            value18 = (value6 - U32(S32((value6 + 1u)) >> (2 & 31))) << 1;
            value15 = value18 + 2u;
            if (S32(value15) <= 0) goto done19;
            value8 = load<U32>(value13, 164);
            value9 = load<U32>(value12, 164);
            value6 = 0u;
            value16 = 1u;
        repeat22:;
            value26 = load<F32>(value8, 0);
            real0 = value26;
            value27 = load<F32>(value9, 0);
            if (real0 < value27) goto done19;
            if (!(value26 > value27)) {
                value26 = load<F32>(value8, 4);
                real0 = value26;
                value27 = load<F32>(value9, 4);
                if (real0 < value27) goto done19;
                if (!U32(value26 > value27)) {
                    value9 = value9 + 8u;
                    value8 = value8 + 8u;
                    value19 = value6 + 2u;
                    value16 = U32(S32(value19) < S32(value15));
                    value20 = U32(value6 == value18);
                    value6 = value19;
                    if (value20) goto done19;
                    goto repeat22;
                }
                if (S32((value6 | 1u)) >= S32(value15)) goto done19;
                goto done20;
            }
            if (!value16) goto done19;
        done20:;
            value8 = value12;
            value9 = value3;
            value3 = arg2;
            value12 = arg3;
            word0 = value10;
            goto done18;
        done19:;
            value8 = value13;
            value13 = value12;
            value9 = arg2;
            value12 = value10;
            word0 = arg3;
        done18:;
            value6 = word0;
            value21 = load<F64>(value3, 0);
            value24 = load<F64>(value12, 0);
            value23 = load<F64>(value9, 0);
            decimal0 = value23;
            value22 = load<F64>(value6, 0);
            if (!U32(decimal0 > value22)) {
                value25 = value23;
                value23 = value22;
                value22 = value21;
                value21 = value24;
                goto done24;
            }
            value25 = value22;
            value22 = value24;
        done24:;
            if (!(owners1859(arg1, value8, value13, value25, value23, value22, value21, (frame + 520u)))) goto done3;
        done17:;
            value3 = U32(load<U8>(frame, 462));
        }
        ++value4;
        word0 = value4;
    } while (word0 < (value3 & 255u));
done6:;
    value4 = value14 - 1u;
    value10 = load<U32>(value10, 20);
    if (value10 != arg3) goto repeat4;
branch5:;
    word0 = value14 > 1u;
    goto done2;
done3:;
    word0 = 0u;
done2:;
    value4 = word0;
    clientmem::popframe(frame, 528);
    return value4;
}

// 原函式 820
void indirect820(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    if (load<U8>(arg1, 48)) {
        value2 = load<U8>(arg1, 44);
        if (value2 != 255u) {
            if (value2 == 4u) {
                store<U64>(arg1, 0, load<U64>(arg2, 0));
                store<U64>(arg1, 5, load<U64>(arg2, 5));
                value2 = load<U32>(arg2, 16);
                store<U32>(arg2, 16, 0u);
                arg2 = load<U32>(arg1, 16);
                store<U32>(arg1, 16, value2);
                if (!arg2) goto done2;
                arg1 = load<U8>(arg2, 20);
                if (arg1 != 255u) {
                    word0 = frame;
                    word1 = arg2;
                    word2 = load<U32>(((arg1 << 2) + 4554180u), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                freeblock(arg2);
                goto done2;
            }
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((value2 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 255u);
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 5, load<U64>(arg2, 5));
        value2 = load<U32>(arg2, 16);
        store<U32>(arg2, 16, 0u);
        store<U8>(arg1, 44, 4u);
        store<U32>(arg1, 16, value2);
        goto done2;
    }
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 5, load<U64>(arg2, 5));
    value2 = load<U32>(arg2, 16);
    store<U32>(arg2, 16, 0u);
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 4u);
    store<U32>(arg1, 16, value2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 821
void indirect821(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    arg2 = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    if (load<U8>(arg1, 48)) {
        value2 = load<U8>(arg1, 44);
        if (value2 == 3u) goto done2;
        if (value2 != 255u) {
            word0 = arg2 + 8u;
            word1 = arg1;
            word2 = load<U32>(((value2 << 2) + 4554128u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg1, 44, 3u);
        goto done2;
    }
    store<U8>(arg1, 48, 1u);
    store<U8>(arg1, 44, 3u);
done2:;
    clientmem::popframe(arg2, 16);
}

// 原函式 822
void indirect822(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    arg2 = load<U32>(word0, 0);
    arg1 = arg2 + 44u;
    if (load<U8>(arg2, 48)) {
        value3 = load<U8>(arg2, 44);
        if (value3 == 1u) goto done2;
        if (value3 == 255u) goto done3;
        word0 = frame + 8u;
        word1 = arg2;
        word2 = load<U32>(((value3 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done3;
    }
    store<U8>(arg2, 44, 1u);
    arg1 = arg2 + 48u;
done3:;
    store<U8>(arg1, 0, 1u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 828
void indirect828(U32 input) {
    U32 value1 = 0, frame = 0, word0, word1, word2, word3;
    U32 worldactive2;
    frame = clientmem::pushframe(32);
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value1 = (load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u)) + 25373u;
    if (load<U8>(5662554u, 0)) {
        clientstate::ensurediscovery();
        if (clientstate::discoveryactive::get()) goto done4;
    }
    value1 = load<U32>((value1 - 25373u), 0u);
    if (!load<U8>(value1, 0)) {
        store<U8>(input, 0, 0u);
        store<U8>(input, 30, 0u);
        goto done3;
    }
    value1 = load<U32>(value1, 1388);
    store<U64>(input, 22, load<U64>(value1, 42));
    store<U64>(input, 16, load<U64>(value1, 36));
    store<U64>(input, 8, load<U64>(value1, 28));
    store<U64>(input, 0, load<U64>(value1, 20));
    store<U8>(input, 30, 1u);
    goto done3;
done4:;
    store<U32>(frame, 8, value1);
    value1 = load<U8>(5661254u, 0);
    if (!(value1 == 255u)) {
        store<U32>(frame, 16, (frame + 8u));
        store<U64>(frame, 24, load<U64>(4432192u, 0));
        word0 = input;
        word1 = frame + 16u;
        word2 = 5661224u;
        word3 = load<U32>(((frame + 24u) + (value1 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    done3:;
        clientmem::popframe(frame, 32);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 829
void indirect829(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value1 = load<U32>(input, 0);
    if (value1) {
        value2 = load<U32>(input, 8);
        value4 = value2 + (value1 * 744u);
        do {
            textview{value2, 712}.release();
            value1 = load<U32>(value2, 680);
            if (!value1) goto done5;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done5;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done5:;
            value1 = load<U32>(value2, 664);
            if (!value1) goto done6;
            value3 = load<U32>(value1, 4);
            store<U32>(value1, 4, (value3 - 1u));
            if (value3) goto done6;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value1);
        done6:;
            word0 = owners370((value2 + 24u));
            value2 = value2 + 744u;
            word0 = value2;
        } while (word0 != value4);
    }
    store<U32>(input, 0, 0u);
}

// 原函式 830
void indirect830(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(input, 8272);
    value1 = load<U32>(input, 8264);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 8272);
    }
    store<U32>(input, 8264, 0u);
    freeblock(value4);
    word0 = owners370((input + 7624u));
    textview{input, 7368}.release();
    word0 = owners370((input + 6704u));
    textview{input, 6532}.release();
    word0 = owners370((input + 5856u));
    indirect575((input + 3256u));
    indirect575((input + 672u));
    word0 = owners370((input + 24u));
    clientmem::popframe(frame, 16);
}

// 原函式 835
void indirect835(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 24);
    word0 = value1;
    value2 = input + 8u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(input);
}

// 原函式 836
void indirect836(U32 input) {
    U32 value1 = 0, word0, word1;
    value1 = load<U32>(input, 24);
    word0 = value1;
    input = input + 8u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done3;
    }
    if (value1) {
        input = value1;
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 850
void indirect850(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 0, 4558244u);
    value4 = load<U32>((input + 1296u), 0u);
    value1 = load<U32>((input + 1288u), 0u);
    if (value1) {
        value6 = value4 + (value1 << 5);
        value7 = load<U64>(4429136u, 0);
        do {
            value2 = load<U32>(value4, 8);
            value5 = load<U32>(value4, 0);
            if (value5) {
                value1 = value2;
                if (value5 & 1u) {
                    value1 = load<U8>(value2, 52);
                    if (value1 != 255u) {
                        store<U64>(frame, 8, value7);
                        word0 = frame;
                        word1 = value2 + 4u;
                        word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value2, 52, 255u);
                    value1 = value2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    value2 = value2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(value1, 52);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value5 = load<U8>(value1, 108);
                        if (value5 != 255u) {
                            store<U64>(frame, 8, value7);
                            word0 = frame;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value2);
                }
                value2 = load<U32>(value4, 8);
            }
            store<U32>(value4, 0, 0u);
            freeblock(value2);
            value4 = value4 + 32u;
            word0 = value4;
        } while (word0 != value6);
        value4 = load<U32>(input, 1296);
    }
    store<U32>(input, 1288, 0u);
    freeblock(value4);
    store<U32>(input, 0, 4558328u);
    word0 = owners370((input + 640u));
    word0 = owners370((input + 8u));
    freeblock(input);
    clientmem::popframe(frame, 16);
}

// 原函式 865
void indirect865(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 allocatedblock;
    U32 word1, word2, word3;
    U64 value13 = 0, value14 = 0;
    frame = clientmem::pushframe(48);
    store<U8>(frame, 20, 0u);
    store<U64>(frame, 0, 0ull);
    store<U64>(frame, 5, 0ull);
    store<U16>(frame, 28, 2u);
    store<U32>(frame, 24, 0u);
    indirect488((arg1 + 4u), frame);
    value4 = load<U32>(frame, 8);
    value5 = load<U32>(frame, 0);
    if (!value5) goto done2;
    value13 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        word0 = value3;
        if (word0 != 255u) {
            store<U64>(frame, 40, value13);
            word0 = frame + 32u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 40u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 40, value13);
            word0 = frame + 32u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 40u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 40, value13);
            word0 = frame + 32u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 40u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    word0 = load<U32>(arg1, 12);
    value4 = (word0 + (load<U32>(arg1, 4) << 5)) - 32u;
    arg1 = load<U32>(value4, 4);
    word0 = arg1;
    value10 = load<U32>(value4, 0);
    value7 = value10 + 1u;
    if (word0 < value7) {
        value3 = arg1 ? (arg1 << 1) : 1u;
        do {
            arg1 = value3;
            value3 = arg1 << 1;
        } while (arg1 < value7);
        value8 = load<U32>(value4, 8);
        allocatedblock = allocblock((arg1 * 56u));
        if (load<U32>(value4, 0)) {
            value13 = load<U64>(4429144u, 0);
            value14 = load<U64>(4429136u, 0);
            value3 = 0u;
            do {
                value6 = value3 * 56u;
                value5 = allocatedblock + value6;
                store<U8>(value5, 4, 0u);
                store<U8>(value5, 52, 255u);
                value6 = value6 + value8;
                value11 = load<U8>((value6 + 52u), 0u);
                if (value11 == 255u) goto done12;
                store<U64>(frame, 0, value13);
                word0 = frame + 40u;
                word1 = value5 + 4u;
                value12 = value6 + 4u;
                word2 = value12;
                word3 = load<U32>((frame + (value11 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                store<U8>(value5, 52, U32(load<U8>(value6, 52)));
                value5 = load<U8>(value6, 52);
                if (value5 == 255u) goto done12;
                store<U64>(frame, 0, value14);
                word0 = frame + 40u;
                word1 = value12;
                word2 = load<U32>((frame + (value5 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            done12:;
                store<U8>(value6, 52, 255u);
                ++value3;
                word0 = value3;
            } while (word0 < load<U32>(value4, 0));
        }
        freeblock(value8);
        store<U32>(value4, 8, allocatedblock);
        store<U32>(value4, 4, arg1);
    }
    arg1 = load<U32>(value4, 8) + (value10 * 56u);
    store<U64>(arg1, 4, load<U64>(arg2, 0));
    store<U8>(arg1, 20, U32(load<U8>(arg2, 16)));
    store<U64>(arg1, 12, load<U64>(arg2, 8));
    store<U32>(arg1, 32, load<U32>(arg2, 28));
    store<U64>(arg1, 24, load<U64>(arg2, 20));
    store<U32>(arg2, 28, 0u);
    store<U64>(arg2, 20, 0ull);
    store<U64>(arg1, 36, load<U64>(arg2, 32));
    store<U64>(arg1, 44, load<U64>(arg2, 40));
    store<U8>(arg1, 52, 0u);
    store<U32>(value4, 0, value7);
    clientmem::popframe(frame, 48);
}

// 原函式 866
U32 indirect866(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, word0, word1;
    U32 word2;
    if (U32(load<U8>(input, 0)) & 2u) {
        indirect814(input);
    }
    value19 = 4294967295u;
    value3 = load<U32>(input, 4);
    word0 = value3;
    if (U32(load<U8>(word0, 8)) < 8u) goto done3;
    if (!load<U32>(input, 20)) goto done3;
    value5 = load<U32>(input, 52);
    value1 = load<U32>(value5, 68);
    word0 = value1;
    if (!(word0 & 256u)) {
        if (!(value1 & 16u)) goto done3;
        if (!load<U32>(value3, 24)) goto done3;
        if (!(value1 & 1u)) goto done4;
        goto done3;
    }
    if ((value1 & 1u)) goto done3;
done4:;
    if (value1 & 2u) {
        if (!(load<U32>(value3, 24) | (value1 & 224u))) goto done6;
        goto done3;
    }
    if ((value1 & 224u)) goto done3;
done6:;
    if ((value1 & 512u)) goto done3;
    word0 = load<U32>(value3, 24);
    if (!(!((value1 & 16u) ? word0 : 0u))) goto branch9;
    if (!load<U32>(value5, 4)) goto done3;
    value7 = 4294967295u;
    word0 = load<U32>(input, 4);
    value4 = load<U8>(word0, 9);
    switch ((value4 - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        case 2: goto done14;
        case 3: goto done13;
        default: goto done11;
    }
done15:;
    word0 = load<U32>(input, 12);
    word1 = load<U32>(input, 8);
    word0 = ((word0 * (sdiv<S32>(word1, 2u) + 1u)) * 3u) + 2u;
    goto done12;
done14:;
    word0 = load<U32>(input, 12);
    value1 = load<U32>(input, 8);
    word0 = (word0 * (((value1 * value4) + (sdiv<S32>(value1, 255u) << 1)) + 2u)) + 2u;
    goto done12;
done13:;
    word0 = load<U32>(input, 12);
    value1 = load<U32>(input, 8);
    word0 = (word0 * (((sdiv<S32>(value1, 65535u) + value1) << 2) + 4u)) + 4u;
done12:;
    value1 = word0;
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)((value1 ? word0 : 1u));
    word0 = value2;
    if (!word0) {
        sdlerror(363739u, 0u);
        word0 = 4294967295u;
        goto done10;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value8 = value2;
    value22 = load<U32>(input, 12);
    if (S32(value22) > 0) {
        word0 = load<U32>(input, 4);
        value15 = load<U32>(word0, 24) ^ 4294967295u;
        word1 = load<U32>(input, 52);
        value14 = value15 & load<U32>(word1, 72);
        value9 = U32(U32(value4 == 4u) ? 65535u : 255u);
        value16 = load<U32>(((value4 << 2) + 4563692u), 0u);
        value5 = load<U32>(input, 8);
        value10 = load<U32>(input, 20);
        value17 = U32(value4 != 4u);
        value7 = value2;
        value8 = value7;
        word0 = value8;
        do {
            value6 = 0u;
            value18 = 0u;
            do {
                value1 = value6;
                word0 = value1;
                if (S32(word0) >= S32(value5)) goto done21;
                do {
                    if (((reinterpret_cast<U32(*)(U32)>(value16)((value10 + (value1 * value4)))) & value15) != value14) goto done21;
                    ++value1;
                    word0 = value1;
                } while (word0 != value5);
                value11 = 0u;
                value1 = value5;
                value3 = value1;
                word0 = value3;
                goto done20;
            done21:;
                value11 = 0u;
                if (S32(value1) >= S32(value5)) {
                    value3 = value1;
                    goto done20;
                }
                value11 = 1u;
                value3 = value1;
                if (value14 == ((reinterpret_cast<U32(*)(U32)>(value16)((value10 + (value1 * value4)))) & value15)) goto done20;
                do {
                    ++value3;
                    word1 = value3;
                    if (!(value5 != word1)) goto branch26;
                } while (value14 != ((reinterpret_cast<U32(*)(U32)>(value16)((value10 + (value3 * value4)))) & value15));
                goto done24;
            branch26:;
                value3 = value5;
            done24:;
                value11 = U32(S32(value3) < S32(value5));
            done20:;
                value13 = value1 - value6;
                value6 = value13;
                word0 = value6;
                if (S32(value9) < S32(value13)) {
                    do {
                        if (!value17) {
                            store<U16>(value7, 2, 0u);
                            store<U16>(value7, 0, value9);
                            word0 = 4u;
                            goto done29;
                        }
                        store<U16>(value7, 0, 255u);
                        word0 = 2u;
                    done29:;
                        value7 = word0 + value7;
                        value6 = value6 - value9;
                        word0 = value6;
                    } while (S32(word0) > S32(value9));
                }
                value21 = value3 - value1;
                value12 = U32(U32(S32(value9) > S32(value21)) ? value21 : value9);
                value18 = U32(U32(value5 == value13) ? 1u : value18);
                if (!value17) {
                    store<U16>(value7, 2, value12);
                    store<U16>(value7, 0, value6);
                    word0 = 4u;
                    goto done31;
                }
                store<U8>(value7, 1, value12);
                store<U8>(value7, 0, value6);
                word0 = 2u;
            done31:;
                value6 = value4 * value12;
                value7 = (copymemory((word0 + value7), (value10 + (value1 * value4)), value6)) + value6;
                value13 = value21 - value12;
                if (value13) {
                    value1 = value1 + value12;
                    do {
                        value6 = U32(U32(S32(value9) > S32(value13)) ? value13 : value9);
                        if (!value17) {
                            store<U16>(value7, 2, value6);
                            store<U16>(value7, 0, 0u);
                            word0 = 4u;
                            goto done35;
                        }
                        store<U8>(value7, 1, value6);
                        store<U8>(value7, 0, 0u);
                        word0 = 2u;
                    done35:;
                        word0 = word0 + value7;
                        value7 = value4 * value6;
                        value7 = (copymemory(word0, (value10 + (value1 * value4)), value7)) + value7;
                        value1 = value1 + value6;
                        value13 = value13 - value6;
                    } while (value13);
                }
                value8 = value18 ? value8 : value7;
                value6 = value3;
            } while (value11);
            value10 = value10 + load<U32>(input, 16);
            ++value20;
            word0 = value20;
        } while (word0 != value22);
    }
    if (value4 == 4u) {
        store<U32>(value8, 0, 0u);
        word0 = 4u;
        goto done37;
    }
    store<U16>(value8, 0, 0u);
    word0 = 2u;
done37:;
    value3 = word0 + value8;
    value7 = load<U32>(input, 0);
    word0 = value7;
    if (!(word0 & 1u)) {
        value1 = load<U32>(input, 20);
        if (value7 & 8u) {
            if (!value1) goto done42;
            value1 = load<U32>((value1 - 4u), 0u);
            word0 = value1;
            if (!word0) goto done42;
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value7 = load<U32>(input, 0);
        done42:;
            store<U32>(input, 0, (value7 & 4294967287u));
            goto done40;
        }
        if (!value1) goto done40;
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done40:;
        store<U32>(input, 20, 0u);
    }
    value7 = 0u;
    word2 = clientstate::reallochook::get();
    value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, (value3 - value2));
    word0 = load<U32>(input, 52);
    store<U32>(word0, 12, (value1 ? value1 : value2));
done11:;
    word0 = value7;
done10:;
    if (S32(word0) < 0) goto done3;
    value19 = 8192u;
    word0 = 1432u;
    goto done8;
branch9:;
    value2 = 4294967295u;
    word0 = load<U32>(input, 52);
    value1 = load<U32>(word0, 0);
    word0 = value1;
    if (!word0) goto done44;
    word0 = load<U32>(input, 4);
    if (U32(load<U8>(word0, 8)) != 32u) goto done44;
    value8 = load<U32>(value1, 4);
    value3 = load<U32>(value8, 16);
    value5 = load<U32>(value8, 12);
    value6 = load<U32>(value8, 20);
    value1 = (value3 | value5) | value6;
    switch ((U32(load<U8>(value8, 9)) - 2u)) {
        case 0: goto done47;
        case 1: goto done44;
        case 2: goto done46;
        default: goto done44;
    }
done47:;
    if (value1 != 32767u) {
        if (value1 != 65535u) goto done44;
        value15 = 1437u;
        if (value3 == 2016u) goto done48;
        if (value5 == 2016u) goto done48;
        if (value6 == 2016u) goto done48;
        goto done44;
    }
    value15 = 1438u;
    if (value3 == 992u) goto done48;
    if (value5 == 992u) goto done48;
    if (value6 != 992u) goto done44;
done48:;
    value16 = 1439u;
    word0 = load<U32>(input, 12);
    word0 = (word0 * ((load<U32>(input, 8) * 6u) + 8u)) + 2u;
    goto done45;
done46:;
    if (value1 != 16777215u) goto done44;
    value16 = 1440u;
    value15 = 1440u;
    word0 = load<U32>(input, 12);
    word0 = ((word0 * (load<U32>(input, 8) + 1u)) << 3) | 4u;
done45:;
    value1 = word0 + 28u;
    word1 = clientstate::allocatehook::get();
    value9 = reinterpret_cast<U32(*)(U32)>(word1)((value1 ? value1 : 1u));
    word0 = value9;
    if (!word0) {
        sdlerror(363739u, 0u);
        word0 = 4294967295u;
        goto done43;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value2 = load<U8>(value8, 9);
    store<U8>(value9, 0, value2);
    store<U32>(value9, 4, load<U32>(value8, 12));
    store<U32>(value9, 8, load<U32>(value8, 16));
    store<U32>(value9, 12, load<U32>(value8, 20));
    store<U32>(value9, 16, load<U32>(value8, 24));
    store<U8>(value9, 20, U32(load<U8>(value8, 28)));
    store<U8>(value9, 21, U32(load<U8>(value8, 29)));
    store<U8>(value9, 22, U32(load<U8>(value8, 30)));
    store<U8>(value9, 23, U32(load<U8>(value8, 31)));
    store<U8>(value9, 24, U32(load<U8>(value8, 32)));
    store<U8>(value9, 25, U32(load<U8>(value8, 33)));
    store<U8>(value9, 26, U32(load<U8>(value8, 34)));
    store<U8>(value9, 27, U32(load<U8>(value8, 35)));
    value7 = value9 + 28u;
    value20 = load<U32>(input, 12);
    word0 = value20;
    if (!(S32(word0) > 0)) goto branch51;
    value10 = load<U32>(input, 4);
    value6 = load<U32>(input, 8);
    value12 = load<U32>(input, 20);
    value2 = value7;
repeat52:;
    value3 = 0u;
    value13 = 0u;
    do {
        value1 = value3;
        word0 = value1;
        if (S32(word0) >= S32(value6)) goto done55;
        value5 = U32(load<U8>(value10, 35));
        value4 = load<U32>(value10, 24);
        do {
            if (((value4 & (load<U32>((value12 + (value1 << 2)), 0u))) >> (value5 & 31)) == 255u) goto done55;
            ++value1;
            word0 = value1;
        } while (word0 != value6);
        value14 = 0u;
        value1 = value6;
        value5 = value1;
        word0 = value5;
        goto done54;
    done55:;
        value14 = 0u;
        if (S32(value1) >= S32(value6)) {
            value5 = value1;
            goto done54;
        }
        value14 = 1u;
        value5 = value1;
        value4 = load<U32>(value10, 24);
        word0 = value4 & (load<U32>((value12 + (value1 << 2)), 0u));
        value11 = load<U8>(value10, 35);
        if ((word0 >> (value11 & 31)) != 255u) goto done54;
        do {
            ++value5;
            word1 = value5;
            if (!(value6 != word1)) goto branch60;
        } while (((value4 & (load<U32>((value12 + (value5 << 2)), 0u))) >> (value11 & 31)) == 255u);
        goto done58;
    branch60:;
        value5 = value6;
    done58:;
        value14 = U32(S32(value5) < S32(value6));
    done54:;
        value18 = value1 - value3;
        value4 = value18;
        word0 = value4;
        if (S32(value18) >= 256) {
            do {
                if (U32(load<U8>(value8, 9)) == 4u) {
                    store<U32>(value2, 0, 255u);
                    word0 = 4u;
                    goto done63;
                }
                store<U16>(value2, 0, 255u);
                word0 = 2u;
            done63:;
                value2 = word0 + value2;
                value3 = U32(S32(value4) > 510);
                value4 = value4 - 255u;
            } while (value3);
        }
        value11 = value5 - value1;
        value3 = U32(U32(S32(value11) < 255) ? value11 : 255u);
        if (U32(load<U8>(value8, 9)) == 4u) {
            store<U16>(value2, 2, value3);
            store<U16>(value2, 0, value4);
            word0 = 4u;
            goto done65;
        }
        store<U8>(value2, 1, value3);
        store<U8>(value2, 0, value4);
        word0 = 2u;
    done65:;
        value2 = word0 + value2;
        value2 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value16)(value2, (value12 + (value1 << 2)), value3, value10, value8)) + value2;
        word0 = value2;
        value11 = value11 - value3;
        if (value11) {
            value1 = value1 + value3;
            do {
                value3 = U32(U32(S32(value11) < 255) ? value11 : 255u);
                if (U32(load<U8>(value8, 9)) == 4u) {
                    store<U16>(value2, 2, value3);
                    store<U16>(value2, 0, 0u);
                    word0 = 4u;
                    goto done69;
                }
                store<U8>(value2, 1, value3);
                store<U8>(value2, 0, 0u);
                word0 = 2u;
            done69:;
                value2 = word0 + value2;
                value2 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value16)(value2, (value12 + (value1 << 2)), value3, value10, value8)) + value2;
                word0 = value2;
                value1 = value1 + value3;
                value11 = value11 - value3;
            } while (value11);
        }
        value13 = U32(U32(value6 == value18) ? 1u : value13);
        value3 = value5;
    } while (value14);
    value2 = value2 + (value2 & 2u);
    value5 = 0u;
    do {
        value1 = value5;
        word0 = value1;
        if (S32(word0) >= S32(value6)) goto done73;
        value3 = U32(load<U8>(value10, 35));
        value4 = load<U32>(value10, 24);
        do {
            word0 = (((value4 & (load<U32>((value12 + (value1 << 2)), 0u))) >> (value3 & 31)) - 255u) > 4294967041u;
            if (word0) goto done73;
            ++value1;
            word0 = value1;
        } while (word0 != value6);
        value11 = 0u;
        value1 = value6;
        value3 = value1;
        word0 = value3;
        goto done72;
    done73:;
        value11 = 0u;
        if (S32(value1) >= S32(value6)) {
            value3 = value1;
            goto done72;
        }
        value11 = 1u;
        value3 = value1;
        value4 = load<U32>(value10, 24);
        word0 = value4 & (load<U32>((value12 + (value1 << 2)), 0u));
        value14 = load<U8>(value10, 35);
        if (((word0 >> (value14 & 31)) - 1u) >= 254u) goto done72;
        do {
            ++value3;
            word1 = value3;
            if (!(value6 != word1)) goto branch78;
        } while ((((value4 & (load<U32>((value12 + (value3 << 2)), 0u))) >> (value14 & 31)) - 1u) <= 253u);
        goto done76;
    branch78:;
        value3 = value6;
    done76:;
        value11 = U32(S32(value3) < S32(value6));
    done72:;
        value4 = value1 - value5;
        value5 = U32(value4 == value6);
        if (S32(value4) >= 65536) {
            do {
                store<U32>(value2, 0, 65535u);
                value2 = value2 + 4u;
                value14 = U32(value4 > 131070u);
                value4 = value4 - 65535u;
            } while (value14);
        }
        value13 = value5 & value13;
        store<U16>(value2, 0, value4);
        value4 = value3 - value1;
        value5 = U32(S32(value4) < 65535) ? value4 : 65535u;
        store<U16>(value2, 2, value5);
        value2 = value2 + 4u;
        value2 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value15)(value2, (value12 + (value1 << 2)), value5, value10, value8)) + value2;
        word0 = value2;
        value4 = value4 - value5;
        if (value4) {
            value1 = value1 + value5;
            do {
                store<U16>(value2, 0, 0u);
                value5 = U32(S32(value4) < 65535) ? value4 : 65535u;
                store<U16>(value2, 2, value5);
                value2 = value2 + 4u;
                value2 = (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(value15)(value2, (value12 + (value1 << 2)), value5, value10, value8)) + value2;
                word0 = value2;
                value1 = value1 + value5;
                value4 = value4 - value5;
            } while (value4);
        }
        value7 = value13 ? value7 : value2;
        value5 = value3;
    } while (value11);
    value12 = value12 + (load<U32>(input, 16) & 4294967292u);
    ++value17;
    word0 = value17;
    if (word0 != value20) goto repeat52;
    value2 = U32(load<U8>(value8, 9));
branch51:;
    value4 = 4u;
    if ((value2 & 255u) == 4u) {
        store<U32>(value7, 0, 0u);
        goto done83;
    }
    store<U16>(value7, 0, 0u);
    value4 = 2u;
done83:;
    value2 = load<U32>(input, 0);
    word0 = value2;
    if (!(word0 & 1u)) {
        value1 = load<U32>(input, 20);
        if (value2 & 8u) {
            if (!value1) goto done88;
            value1 = load<U32>((value1 - 4u), 0u);
            word0 = value1;
            if (!word0) goto done88;
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value2 = load<U32>(input, 0);
        done88:;
            store<U32>(input, 0, (value2 & 4294967287u));
            goto done86;
        }
        if (!value1) goto done86;
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done86:;
        store<U32>(input, 20, 0u);
    }
    value2 = 0u;
    word2 = clientstate::reallochook::get();
    value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value9, ((value4 + value7) - value9));
    word0 = load<U32>(input, 52);
    store<U32>(word0, 12, (value1 ? value1 : value9));
done44:;
    word0 = value2;
done43:;
    if (S32(word0) < 0) goto done3;
    value19 = 16384u;
    word0 = 1433u;
done8:;
    value3 = word0;
    value1 = load<U32>(input, 52);
    store<U32>(value1, 8, value3);
    store<U32>(value1, 68, (load<U32>(value1, 68) | value19));
    store<U32>(input, 0, (load<U32>(input, 0) | 2u));
    value19 = 0u;
done3:;
    return value19;
}

// 原函式 867
U32 indirect867(U32 arg1, F64 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, word0;
    U32 word1, word4;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0;
    F32 maximum;
    F32 real1, real2, real3;
    F64 value13 = 0, decimal3;
    F64 magnitude;
    frame = clientmem::pushframe(16);
    value5 = arg1 + 96u;
    value3 = arg1;
    if (arg2 == 0.0) goto done5;
    if (arg2 == 1.0) goto done5;
    do {
        value13 = load<F64>(value3, 0);
        if (arg2 == value13) {
            value4 = value3;
            goto done3;
        }
        magnitude = __builtin_fabs((value13 - arg2));
        if (magnitude < 8.881784197001252e-16) {
            value4 = value3;
            goto done3;
        }
        real0 = load<F32>(arg3, 0);
        real1 = load<F32>(arg3, 4);
        real2 = load<F32>(value3, 8);
        real3 = load<F32>((value3 + 12u), 0u);
        if (!values554(real0, real1, real2, real3)) goto done9;
        value4 = load<U32>(arg1, 196);
        if (value4 == 1u) {
            value4 = value3;
            goto done3;
        }
        word0 = frame + 8u;
        word1 = load<U32>(arg1, 164);
        real2 = load<F32>(arg1, 184);
        decimal3 = (value13 + arg2) * 0.5;
        word4 = load<U32>(((value4 << 2) + 4560520u), 0u);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        value9 = load<F32>(frame, 8);
        value10 = load<F32>(value3, 8);
        value11 = value9 - value10;
        real0 = value11 * value11;
        value11 = load<F32>(frame, 12);
        value12 = load<F32>(value3, 12);
        value8 = value11 - value12;
        real0 = real0 + (value8 * value8);
        real1 = value10;
        value10 = load<F32>(arg3, 0);
        value8 = real1 - value10;
        real1 = value8 * value8;
        real2 = value12;
        value12 = load<F32>(arg3, 4);
        value8 = real2 - value12;
        value8 = real1 + (value8 * value8);
        maximum = __builtin_wasm_max_f32((value8 + value8), 2.384185791015625e-07f);
        if (real0 > maximum) goto done9;
        value9 = value9 - value10;
        real0 = value9 * value9;
        value9 = value11 - value12;
        if ((real0 + (value9 * value9)) > maximum) goto done9;
        value4 = value3;
        goto done3;
    done9:;
        if (load<F64>(value3, 0) > arg2) goto done4;
        value4 = 0u;
        if (value3 == value5) goto done2;
        value3 = load<U32>(value3, 64);
    } while (value3);
    goto done2;
done5:;
    do {
        value13 = load<F64>(value3, 0);
        if (arg2 == value13) {
            value4 = value3;
            goto done3;
        }
        if (arg2 < value13) goto done4;
        if (value3 == value5) goto done2;
        value3 = load<U32>(value3, 64);
    } while (value3);
    goto done2;
done4:;
    word0 = load<U32>(value3, 16);
    value5 = load<U32>(word0, 44);
    if (!value5) {
        value4 = 0u;
        goto done2;
    }
    word0 = load<U32>(arg1, 152);
    value3 = load<U32>(word0, 0);
    store<U8>(value3, 16, 1u);
    value3 = load<U32>(value3, 0);
    value4 = load<U32>(value3, 4);
    value6 = (0u - value4) & 7u;
    if ((value6 | 96u) > (load<U32>(value3, 8) - value4)) {
        browserhooks491(value3, 96u, 8u);
        value4 = load<U32>(value3, 4);
        value6 = (0u - value4) & 7u;
    }
    value4 = value4 + value6;
    store<U32>(value3, 4, (value4 + 96u));
    value3 = fillmemory(value4, 0u, 96u);
    value6 = load<U32>(value5, 64);
    store<U32>(value3, 44, value5);
    store<U32>(value5, 64, value3);
    store<U32>(value3, 64, value6);
    if (value6) {
        store<U32>(value6, 44, value3);
    }
    store<F64>(value3, 0, arg2);
    store<U32>(value3, 32, arg1);
    store<U64>(value3, 8, load<U64>(arg3, 0));
    store<U32>(value3, 60, 0u);
    store<U32>(value3, 48, 0u);
    store<U32>(value3, 44, value5);
    store<U32>(value3, 40, 0u);
    store<U8>(value3, 26, 0u);
    store<U16>(value3, 24, 0u);
    store<U32>(value3, 76, 1u);
    store<U64>(value3, 68, 9223372043297226753ull);
    store<U64>(value3, 80, 0ull);
    store<U16>(value3, 52, 1u);
    store<U8>(value3, 88, 0u);
    store<U32>(value3, 20, value3);
    store<U32>(value3, 16, value3);
    store<U32>(value3, 56, value3);
    store<U32>(value3, 36, value3);
    store<U32>(arg1, 188, (load<U32>(arg1, 188) + 1u));
    store<U8>(value3, 89, 0u);
done3:;
    store<U32>(value4, 48, (load<U32>(value4, 48) + 1u));
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 874
U32 indirect874(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    store<U32>(arg1, 0, 4553284u);
    store<U32>(arg1, 4, arg3);
    value7 = arg1 + 8u;
    arg3 = load<U32>(arg2, 0);
    store<U32>(value7, 0, arg3);
    store<U32>(arg3, 4, (load<U32>(arg3, 4) + 1u));
    arg3 = value7;
    store<U64>(arg1, 12, load<U64>(arg2, 4));
    word0 = fillmemory((arg1 + 20u), 0u, 68u);
    store<U8>(arg1, 90, arg6);
    store<U8>(arg1, 89, arg5);
    store<U8>(arg1, 88, arg4);
    arg4 = frame + 8u;
    arg2 = load<U32>(arg3, 0);
    store<U32>(arg4, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    arg3 = arg4;
    copyinittext((frame + 16u), (load<U32>(arg3, 0) + 152u));
    arg2 = 1u;
    word0 = load<U32>(frame, 20);
    arg4 = load<U8>(frame, 27);
    word1 = arg4;
    arg4 = S32((arg4 << 24)) >> (24 & 31);
    if (U32(U32(S32(arg4) < 0) ? word0 : word1) == 1u) {
        arg2 = U32((comparetextbytes((frame + 16u), 418148u, 1u)) != 0u);
        word0 = load<U8>(frame, 27);
        goto done2;
    }
    word0 = arg4;
done2:;
    if (S32(S8(word0)) < 0) {
        freeblock(load<U32>(frame, 16));
    }
    arg3 = load<U32>(arg3, 0);
    arg4 = load<U32>(arg3, 4) - 1u;
    store<U32>(arg3, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(arg1, 91, arg2);
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 894
void indirect894(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 1824);
    word0 = value1;
    value2 = input + 1808u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done3;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 1792, 0u);
    freeblock(load<U32>(input, 1800));
    word0 = owners370((input + 1120u));
    textview{input, 1092}.release();
    textview{input, 1044}.release();
    textview{input, 996}.release();
    textview{input, 776}.release();
    word0 = owners370((input + 112u));
    value1 = load<U32>(input, 80);
    word0 = value1;
    value2 = input + 64u;
    if (word0 == value2) {
        word0 = load<U32>(value2, 0) + 16u;
        goto done10;
    }
    if (value1) {
        value2 = value1;
        word0 = load<U32>(value2, 0) + 20u;
    done10:;
        value1 = word0;
        word0 = value2;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 48, 0u);
    freeblock(load<U32>(input, 56));
}

// 原函式 901
void indirect901(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6;
    F32 value8 = 0;
    frame = clientmem::pushframe(432);
    value8 = (arg3 - arg3) * arg4;
    if (value8 == value8) {
        if (!U32(arg3 <= 0.0f)) goto done3;
        if (!U32(arg4 >= 1.0f)) goto done3;
    }
    recordwriters381(427813u, 0u);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U32>(arg1, 256, arg1);
    goto done2;
done3:;
    value6 = newblock(20u);
    store<U32>(value6, 16, 0u);
    store<U32>(value6, 0, 4560072u);
    store<U32>(value6, 4, 1u);
    arg4 = __builtin_wasm_min_f32(arg4, 1.0f);
    store<F32>(value6, 12, (U32(arg4 > 0.0f) ? arg4 : 0.0f));
    arg3 = __builtin_wasm_min_f32(arg3, 1.0f);
    store<F32>(value6, 8, (U32(arg3 > 0.0f) ? arg3 : 0.0f));
    store<U8>(frame, 422, 0u);
    store<U32>(frame, 392, (frame + 328u));
    store<U32>(frame, 316, (frame + 284u));
    store<U64>(frame, 396, 137438953472ull);
    store<U64>(frame, 320, 274877906944ull);
    store<U16>(frame, 420, 0u);
    store<U32>(frame, 416, 4294967295u);
    store<U16>(frame, 404, 0u);
    store<U64>(frame, 276, 274877906944ull);
    store<U64>(frame, 408, 4ull);
    value5 = frame + 16u;
    store<U32>(frame, 272, value5);
    store<U64>(frame, 8, 1082130432ull);
    store<U64>(frame, 0, 1065353216ull);
    word0 = value6;
    word1 = value5;
    word2 = arg2 + 408u;
    word3 = frame;
    word4 = 0u;
    word5 = 4611560u;
    if (load<U8>(arg2, 416)) {
        word6 = 4560072u;
        goto done6;
    }
    owners471((frame + 424u), arg2, 0u);
    if (!load<U8>(arg2, 416)) goto done7;
    value5 = load<U32>(arg2, 408);
    if (!value5) goto done7;
    value7 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value7 - 1u));
    if (value7 != 1u) goto done7;
    indirect371((value5 + 4u));
    freeblock(value5);
done7:;
    value5 = load<U32>(frame, 424);
    store<U32>(frame, 424, 0u);
    store<U32>(arg2, 408, value5);
    value5 = U32(load<U16>(frame, 428));
    store<U8>(arg2, 416, 1u);
    store<U16>(arg2, 412, value5);
    word6 = load<U32>(value6, 0);
done6:;
    word6 = load<U32>(word6, 28);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
    if (!(!word0)) {
        arg2 = frame + 424u;
        owners471(arg2, (frame + 16u), 0u);
        store<U8>(frame, 420, 0u);
        store<U32>(frame, 416, 4294967295u);
        store<U16>(frame, 404, 0u);
        store<U32>(frame, 396, 0u);
        store<U32>(frame, 320, 0u);
        store<U32>(frame, 276, 0u);
        store<U64>(frame, 408, 4ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U64>(arg1, 260, 274877906944ull);
        store<U16>(arg1, 404, 0u);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        store<U32>(arg1, 300, (arg1 + 268u));
        store<U64>(arg1, 392, 4ull);
        store<U16>(arg1, 388, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 416, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 380, 137438953472ull);
        store<U32>(arg1, 256, arg1);
        value7 = recordwriters731(arg1, arg2);
        if (load<U8>(arg1, 416)) {
            if ((frame + 16u) == arg1) goto done11;
            value5 = load<U32>(frame, 424);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
            }
            arg2 = load<U32>(arg1, 408);
            store<U32>(arg1, 408, value5);
            if (!arg2) goto done11;
            arg1 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (arg1 - 1u));
            if (arg1 != 1u) goto done11;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done11:;
            store<U16>(value7, 412, U32(load<U16>(frame, 428)));
            goto done9;
        }
        arg2 = load<U32>(frame, 424);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(arg1, 408, arg2);
        store<U16>(value7, 412, U32(load<U16>(frame, 428)));
        store<U8>(arg1, 416, 1u);
    done9:;
        arg1 = load<U32>(frame, 424);
        if (!arg1) goto done5;
        arg2 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, (arg2 - 1u));
        if (arg2 != 1u) goto done5;
        indirect371((arg1 + 4u));
        freeblock(arg1);
        goto done5;
    }
    recordwriters381(388458u, 0u);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U32>(arg1, 256, arg1);
done5:;
    if (!(U32(load<U8>(frame, 400)) & 1u)) goto done14;
    arg1 = load<U32>(frame, 392);
    if (!arg1) goto done14;
    freeblock(arg1);
done14:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done15;
    arg1 = load<U32>(frame, 316);
    if (!arg1) goto done15;
    freeblock(arg1);
done15:;
    if (!(U32(load<U8>(frame, 280)) & 1u)) goto done16;
    arg1 = load<U32>(frame, 272);
    if (!arg1) goto done16;
    freeblock(arg1);
done16:;
    arg1 = load<U32>(value6, 4);
    store<U32>(value6, 4, (arg1 - 1u));
    if (arg1 != 1u) goto done2;
    word0 = value6;
    word1 = load<U32>(value6, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 432);
}

// 原函式 908
U32 indirect908(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(input, 312);
    store<U32>(input, 312, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = browserhooks398((input + 252u));
    value1 = load<U32>(input, 216);
    store<U32>(input, 216, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 184}.release();
    textview{input, 132}.release();
    textview{input, 72}.release();
    value2 = load<U32>(input, 40);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) - 1u));
        value1 = load<U32>(input, 48);
        value3 = load<U32>(input, 44);
        if (value3) {
            store<U32>(value3, 8, value1);
            value1 = load<U32>(input, 48);
            goto done8;
        }
        store<U32>(value2, 4, value1);
    done8:;
        store<U32>((value1 ? (value1 + 4u) : (value2 + 8u)), 0u, value3);
        store<U32>(input, 48, 0u);
        store<U64>(input, 40, 0ull);
    }
    return input;
}

// 原函式 914
void indirect914(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    F64 value6 = 0;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 28, arg2);
    arg2 = arg3 + 12u;
    value7 = load<U64>(4557392u, 0);
    do {
        if (!load<U32>(frame, 28)) {
            store<U64>(arg1, 0, 0ull);
            goto done3;
        }
        store<U8>(frame, 27, 0u);
        value4 = frame + 27u;
        store<U32>(frame, 20, value4);
        value5 = frame + 28u;
        store<U32>(frame, 16, value5);
        store<U32>(frame, 12, value4);
        store<U32>(frame, 8, value5);
        value4 = load<U8>(arg3, 8);
        word0 = value4;
        if (word0 == 255u) goto done2;
        store<U32>(frame, 32, (frame + 8u));
        store<U64>(frame, 40, value7);
        word0 = frame + 32u;
        word1 = arg3;
        word2 = load<U32>(((frame + 40u) + (value4 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(frame, 27)) {
            store<U64>(arg1, 0, 0ull);
            goto done3;
        }
        arg3 = arg3 + 12u;
        word0 = arg3;
    } while (word0 != arg2);
    arg2 = load<U32>(frame, 28);
    word0 = arg2;
    if (!word0) {
        store<U64>(arg1, 0, 0ull);
        goto done3;
    }
    arg3 = load<U32>(arg2, 0);
    word0 = arg3;
    if ((word0 & 4294967291u) == 2u) {
        if (arg3 != 6u) {
            value6 = load<F64>(arg2, 8);
            goto done9;
        }
        store<U32>(arg2, 0, 2u);
        value6 = F64(S64(load<U64>(arg2, 8)));
        store<F64>(arg2, 8, value6);
    done9:;
        store<U8>(arg1, 4, 1u);
        store<F32>(arg1, 0, F32(value6));
        goto done3;
    }
    if (arg3 == 3u) {
        arg2 = load<U32>(arg2, 8);
        word0 = load<U32>(arg2, 0);
        word2 = S32(load<S8>(arg2, 11)) < 0;
        value6 = values460((word2 ? word0 : arg2));
        store<U8>(arg1, 4, 1u);
        store<F32>(arg1, 0, F32(value6));
        goto done3;
    }
    store<U64>(arg1, 0, 0ull);
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 918
void indirect918(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(16);
    value8 = load<U32>(arg2, 0);
    value7 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4) == 1818u;
    value3 = load<U32>(arg3, 0) - value7;
    value6 = value3 << 1;
    value6 = U32(value3 < 2147483647u) ? (value6 ? value6 : 4u) : 4294967295u;
    value3 = owners778((value5 ? 0u : value7), value6);
    if (value3) {
        if (!value5) {
            word0 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, 0u);
        }
        store<U32>(frame, 4, 1815u);
        word0 = arg1;
        arg1 = frame + 8u;
        store<U32>(arg1, 0, value3);
        store<U32>(arg1, 4, load<U32>(frame, 4));
        value5 = indirect1685(word0, arg1);
        value3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, 0u);
        if (value3) {
            word0 = value3;
            word1 = load<U32>(arg1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U32>(arg2, 0, (load<U32>(value5, 0) + (value8 - value7)));
        store<U32>(arg3, 0, (load<U32>(value5, 0) + (value6 & 4294967292u)));
        clientmem::popframe(frame, 16);
        return;
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 929
U32 indirect929(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word2;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    if ((U32(load<U8>(arg1, 49)) & 64u)) goto done3;
    value6 = load<U32>(6568176u, 0);
    if (!value6) {
        sdlerror(399562u, 0u);
        goto done4;
    }
    if (load<U32>(arg1, 0) != (value6 + 388u)) {
        sdlerror(365336u, 0u);
        goto done4;
    }
    if (S32((arg2 | arg3)) < 0) goto done4;
    if (S32(load<U32>(arg1, 24)) <= S32(arg2)) goto done4;
    if (S32(load<U32>(arg1, 28)) > S32(arg3)) goto done3;
done4:;
    value6 = 0u;
    if (load<U32>(6567768u, 0) != arg1) goto done2;
    if (arg4) {
        indirect693(arg1, load<U32>(6567764u, 0), 0u, arg2, arg3);
        arg1 = load<U32>(6567768u, 0);
        if (!arg1) goto done2;
    }
    arg2 = load<U32>(arg1, 48);
    if (!(arg2 & 1024u)) goto done8;
    store<U32>(arg1, 48, (arg2 & 4294966271u));
    arg2 = load<U32>(6563512u, 0);
    if (arg2) {
        if ((U32(load<U8>(arg2, 0)) & 1u)) goto done8;
    }
    store<U64>(value4, 24, 0ull);
    store<U8>(value4, 20, 11u);
    store<U32>(value4, 8, 512u);
    store<U32>(value4, 16, load<U32>(arg1, 4));
    word0 = pushevent((value4 + 8u));
done8:;
    store<U32>(6567804u, 0, 0u);
    store<U32>(6567768u, 0, 0u);
    arg1 = load<U32>(6567732u, 0);
    arg2 = load<U32>(6567884u, 0);
    if (!arg2) goto done10;
    if (!load<U32>(6567892u, 0)) goto done10;
    if (load<U32>(6567808u, 0)) goto done10;
    if (!arg1) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(arg1)(arg2);
    goto done2;
done10:;
    if (!arg1) goto done2;
    word0 = reinterpret_cast<U32(*)(U32)>(arg1)(0u);
    goto done2;
done3:;
    value6 = 1u;
    value5 = load<U32>(6567768u, 0);
    if (value5 == arg1) goto done2;
    if (!value5) goto done11;
    value7 = load<U32>(value5, 48);
    if (!(value7 & 1024u)) goto done11;
    store<U32>(value5, 48, (value7 & 4294966271u));
    value7 = load<U32>(6563512u, 0);
    if (value7) {
        if ((U32(load<U8>(value7, 0)) & 1u)) goto done11;
    }
    store<U64>(value4, 24, 0ull);
    store<U8>(value4, 20, 11u);
    store<U32>(value4, 8, 512u);
    store<U32>(value4, 16, load<U32>(value5, 4));
    word0 = pushevent((value4 + 8u));
done11:;
    store<U32>(6567768u, 0, arg1);
    store<U32>(6567804u, 0, 0u);
    value5 = load<U32>(arg1, 48);
    if ((value5 & 1024u)) goto done13;
    store<U32>(arg1, 48, (value5 | 1024u));
    value5 = load<U32>(6568176u, 0);
    value7 = load<U32>(value5, 168);
    if (value7) {
        reinterpret_cast<void(*)(U32, U32)>(value7)(value5, arg1);
    }
    value5 = load<U32>(6563512u, 0);
    if (value5) {
        if ((U32(load<U8>(value5, 0)) & 1u)) goto done13;
    }
    store<U64>(value4, 24, 0ull);
    store<U8>(value4, 20, 10u);
    store<U32>(value4, 8, 512u);
    store<U32>(value4, 16, load<U32>(arg1, 4));
    word0 = pushevent((value4 + 8u));
done13:;
    value5 = load<U32>(6567732u, 0);
    word2 = load<U32>(6567768u, 0);
    value7 = load<U32>((word2 ? 6567888u : 6567884u), 0u);
    if (!value7) goto done17;
    if (!load<U32>(6567892u, 0)) goto done17;
    if (load<U32>(6567808u, 0)) goto done17;
    if (!value5) goto done16;
    word0 = reinterpret_cast<U32(*)(U32)>(value5)(value7);
    goto done16;
done17:;
    if (!value5) goto done16;
    word0 = reinterpret_cast<U32(*)(U32)>(value5)(0u);
done16:;
    if (!arg4) goto done2;
    indirect693(arg1, load<U32>(6567764u, 0), 0u, arg2, arg3);
done2:;
    clientmem::popframe(value4, 64);
    return value6;
}

// 原函式 936
F64 indirect936(U32 arg1, U32 arg2, U32 arg3, F64 arg4, F64 arg5) {
    F64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0, decimal1;
    U32 value15 = 0, value16 = 0, frame = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, word0, word1, word2, word3;
    F32 value23 = 0, value24 = 0, value25 = 0;
    U64 value26 = 0;
    frame = clientmem::pushframe(496);
    value15 = 1u;
    value16 = S32((arg2 + 1u)) >> (2 & 31);
    value20 = arg2 - value16;
    value18 = value20 & 3u;
    value8 = load<F64>(arg1, 0);
    value21 = (value16 ^ 4294967295u) + arg2;
    if (value21 < 3u) {
        value9 = value8;
        goto done2;
    }
    value22 = value20 & 4294967292u;
    value15 = 0u;
    value16 = 1u;
    value9 = value8;
    do {
        value19 = arg1 + (value16 << 4);
        value5 = load<F64>(value19, 48);
        value6 = load<F64>(value19, 32);
        value12 = load<F64>(value19, 16);
        value7 = load<F64>(value19, 0);
        value9 = U32(value7 > value9) ? value7 : value9;
        value9 = U32(value9 < value12) ? value12 : value9;
        value9 = U32(value6 > value9) ? value6 : value9;
        value9 = U32(value5 > value9) ? value5 : value9;
        value8 = U32(value7 < value8) ? value7 : value8;
        value8 = U32(value8 > value12) ? value12 : value8;
        value8 = U32(value6 < value8) ? value6 : value8;
        value8 = U32(value5 < value8) ? value5 : value8;
        value16 = value16 + 4u;
        value15 = value15 + 4u;
        word0 = value15;
    } while (word0 != value22);
    value15 = value22 | 1u;
done2:;
    if (value18) {
        value16 = 0u;
        do {
            value5 = load<F64>((arg1 + (value15 << 4)), 0u);
            value9 = U32(value5 > value9) ? value5 : value9;
            value8 = U32(value5 < value8) ? value5 : value8;
            ++value15;
            ++value16;
            word0 = value16;
        } while (word0 != value18);
    }
    value12 = -1.0;
    value14 = load<F64>(arg3, 0);
    if (!values1143(F32(value8), F32(value14), F32(value9))) goto done7;
    value5 = load<F64>(arg1, 8);
    if (value21 < 3u) {
        value6 = value5;
        word0 = 1u;
        goto done8;
    }
    value20 = value20 & 4294967292u;
    value15 = 0u;
    value16 = 1u;
    value6 = value5;
    do {
        value19 = arg1 + (value16 << 4);
        value7 = load<F64>(value19, 56);
        value10 = load<F64>(value19, 40);
        value11 = load<F64>(value19, 24);
        value13 = load<F64>(value19, 8);
        value5 = U32(value5 < value13) ? value13 : value5;
        value5 = U32(value5 < value11) ? value11 : value5;
        value5 = U32(value5 < value10) ? value10 : value5;
        value5 = U32(value5 < value7) ? value7 : value5;
        value6 = U32(value6 > value13) ? value13 : value6;
        value6 = U32(value6 > value11) ? value11 : value6;
        value6 = U32(value6 > value10) ? value10 : value6;
        value6 = U32(value6 > value7) ? value7 : value6;
        value16 = value16 + 4u;
        value15 = value15 + 4u;
        word0 = value15;
    } while (word0 != value20);
    word0 = value20 | 1u;
done8:;
    value15 = word0;
    if (value18) {
        value16 = 0u;
        do {
            value7 = load<F64>((arg1 + (value15 << 4)), 8u);
            value5 = U32(value5 < value7) ? value7 : value5;
            value6 = U32(value6 > value7) ? value7 : value6;
            ++value15;
            ++value16;
            word0 = value16;
        } while (word0 != value18);
    }
    value7 = load<F64>(arg3, 8);
    decimal1 = value7;
    if (!values1143(F32(value6), F32(decimal1), F32(value5))) goto done7;
    value16 = 0u;
    store<U16>(frame, 484, 0u);
    store<U8>(frame, 489, 0u);
    value21 = frame + 32u;
    word0 = fillmemory(value21, 0u, 448u);
    store<U8>(frame, 486, 0u);
    store<U16>(frame, 487, 256u);
    store<U32>(frame, 480, 0u);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    value26 = load<U64>(arg3, 0);
    store<F64>(frame, 24, ((value14 + value7) - arg4));
    store<U64>(frame, 0, value26);
    store<F64>(frame, 16, ((value14 + arg5) - value7));
    word0 = arg1;
    word1 = frame;
    word2 = value21;
    word3 = load<U32>(((arg2 << 2) + 4560560u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg1 = load<U8>(frame, 486);
    word0 = arg1;
    if (!word0) goto done7;
    arg2 = arg1 & 1u;
    arg5 = load<F64>(arg3, 8);
    value7 = load<F64>(arg3, 0);
    if (arg1 == 1u) {
        arg1 = 4294967295u;
        arg4 = 3.4028234663852886e+38;
        goto done13;
    }
    value16 = arg1 & 254u;
    arg1 = 4294967295u;
    arg4 = 3.4028234663852886e+38;
    value15 = 0u;
    do {
        value21 = frame + 32u;
        arg3 = value15 | 1u;
        value18 = value21 + (arg3 << 4);
        value10 = value7 - load<F64>(value18, 0);
        decimal0 = value10 * value10;
        value10 = arg5 - load<F64>(value18, 8);
        value10 = __builtin_sqrt((decimal0 + (value10 * value10)));
        value18 = (value15 << 4) + value21;
        value11 = value7 - load<F64>(value18, 0);
        decimal1 = value11 * value11;
        value11 = arg5 - load<F64>(value18, 8);
        value11 = __builtin_sqrt((decimal1 + (value11 * value11)));
        value18 = arg4 > value11;
        arg4 = value18 ? value11 : arg4;
        value19 = arg4 > value10;
        arg4 = value19 ? value10 : arg4;
        arg1 = value19 ? arg3 : (value18 ? value15 : arg1);
        value15 = value15 + 2u;
        word0 = value15;
    } while (word0 != value16);
done13:;
    if (arg2) {
        arg2 = (frame + 32u) + (value16 << 4);
        value7 = value7 - load<F64>(arg2, 0);
        arg5 = arg5 - load<F64>(arg2, 8);
        arg5 = __builtin_sqrt(((value7 * value7) + (arg5 * arg5)));
        arg2 = arg4 > arg5;
        arg4 = arg2 ? arg5 : arg4;
        arg1 = arg2 ? value16 : arg1;
    }
    if (S32(arg1) < 0) goto done7;
    arg5 = -(U32(value6 < value8) ? value6 : value8);
    value8 = U32(value5 > value9) ? value5 : value9;
    arg5 = U32(arg5 > value8) ? arg5 : value8;
    value23 = F32(arg5);
    value24 = F32((arg5 + arg4));
    value25 = (value23 - value23) * value24;
    if (value25 != value25) goto done7;
    word0 = __builtin_fabsf(value23) <= 9.5367431640625e-07f;
    if (!U32(word0 & U32(__builtin_fabsf(value24) <= 9.5367431640625e-07f))) {
        arg2 = __builtin_bit_cast(U32, value23);
        arg3 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        word0 = arg3;
        arg2 = __builtin_bit_cast(U32, value24);
        arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
        if (S32(word0) >= S32((arg2 + 16u))) goto done7;
        if (S32(arg2) >= S32((arg3 + 16u))) goto done7;
    }
    arg4 = load<F64>(((arg1 << 3) + frame), 272u);
    word2 = arg4 < 8.881784197001252e-16;
    value12 = word2 ? 0.0 : (U32(arg4 > 0.9999999999999991) ? 1.0 : arg4);
done7:;
    clientmem::popframe(frame, 496);
    return value12;
}

// 原函式 945
void indirect945(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1, word2;
    U64 value11 = 0;
    frame = clientmem::pushframe(384);
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done3;
    }
done4:;
    word0 = load<U32>(arg1, 4);
    arg2 = arg2 - 384u;
    word0 = word0 < load<U32>(arg2, 4);
    arg3 = load<U8>(arg2, 376);
    arg3 = U32(arg3 == 255u) ? 4294967295u : arg3;
    arg4 = load<U8>(arg1, 376);
    arg4 = U32(arg4 == 255u) ? 4294967295u : arg4;
    word1 = arg3 < arg4;
    if (U32(U32(arg3 == arg4) ? word0 : word1) != 1u) goto done2;
    indirect1178(arg1, arg2);
    goto done2;
done3:;
    if (!(S32(arg3) <= 0)) goto branch5;
    if (arg1 == arg2) goto done2;
    value5 = arg1 + 384u;
    word0 = value5;
    if (word0 == arg2) goto done2;
    value8 = frame + 40u;
    value9 = frame + 8u;
    arg5 = arg1;
repeat6:;
    store<U64>(frame, 0, load<U64>(arg5, 384));
    store<U32>(value9, 24, load<U32>(arg5, 416));
    store<U64>(value9, 16, load<U64>(arg5, 408));
    store<U64>(value9, 8, load<U64>(arg5, 400));
    store<U64>(value9, 0, load<U64>(arg5, 392));
    store<U8>(frame, 36, U32(load<U8>(arg5, 420)));
    value10 = arg5 + 424u;
    value7 = load<U32>(value10, 0);
    store<U32>(frame, 40, value7);
    arg3 = load<U32>(arg5, 432);
    store<U32>(frame, 48, arg3);
    arg4 = load<U32>(arg5, 428);
    store<U32>(frame, 44, arg4);
    if (arg3) {
        store<U32>(arg3, 4, value8);
        arg4 = load<U32>(frame, 44);
    }
    if (arg4) {
        store<U32>(arg4, 8, value8);
    }
    arg3 = value5;
    if (!value7) goto done9;
    if (value10 == load<U32>(value7, 4)) {
        store<U32>(value7, 4, value8);
    }
    if (load<U32>(value7, 8) != value10) goto done9;
    store<U32>(value7, 8, value8);
done9:;
    store<U32>(arg5, 432, 0u);
    store<U64>(arg5, 424, 0ull);
    store<U8>(frame, 68, U32(load<U8>(arg5, 452)));
    store<U64>(frame, 60, load<U64>(arg5, 444));
    store<U64>(frame, 52, load<U64>(arg5, 436));
    store<U32>(frame, 80, (load<U32>((arg5 + 464u), 0u)));
    store<U64>(frame, 72, (load<U64>((arg5 + 456u), 0u)));
    store<U64>(arg5, 456, 0ull);
    store<U32>(arg5, 464, 0u);
    store<U64>(frame, 92, load<U64>(arg5, 476));
    store<U64>(frame, 84, load<U64>(arg5, 468));
    store<U32>(frame, 108, load<U32>(arg5, 492));
    store<U64>(frame, 100, load<U64>(arg5, 484));
    store<U8>(frame, 128, U32(load<U8>(arg5, 512)));
    store<U64>(frame, 120, load<U64>(arg5, 504));
    store<U64>(frame, 112, load<U64>(arg5, 496));
    store<U32>(frame, 140, (load<U32>((arg5 + 524u), 0u)));
    store<U64>(frame, 132, (load<U64>((arg5 + 516u), 0u)));
    store<U64>(arg5, 516, 0ull);
    store<U32>(arg5, 524, 0u);
    store<U64>(frame, 152, load<U64>(arg5, 536));
    store<U64>(frame, 144, load<U64>(arg5, 528));
    store<F32>(frame, 160, load<F32>(arg5, 544));
    store<U8>(frame, 180, U32(load<U8>(arg5, 564)));
    store<U64>(frame, 172, load<U64>(arg5, 556));
    store<U64>(frame, 164, load<U64>(arg5, 548));
    store<U32>(frame, 192, (load<U32>((arg5 + 576u), 0u)));
    store<U64>(frame, 184, (load<U64>((arg5 + 568u), 0u)));
    store<U64>(arg5, 568, 0ull);
    store<U32>(arg5, 576, 0u);
    store<U64>(frame, 204, load<U64>(arg5, 588));
    store<U64>(frame, 196, load<U64>(arg5, 580));
    store<F32>(frame, 212, load<F32>(arg5, 596));
    arg4 = load<U32>((arg5 + 600u), 0u);
    store<U32>(arg5, 600, 0u);
    store<U32>(frame, 216, arg4);
    store<U64>(frame, 241, load<U64>(arg5, 625));
    store<U64>(frame, 236, load<U64>(arg5, 620));
    store<U64>(frame, 228, load<U64>(arg5, 612));
    store<U64>(frame, 220, load<U64>(arg5, 604));
    store<U32>(frame, 252, (load<U32>((arg5 + 636u), 0u)));
    store<U32>(frame, 256, load<U32>(arg5, 640));
    store<U32>(frame, 260, (load<U32>((arg5 + 644u), 0u)));
    store<U32>(arg5, 644, 0u);
    store<U64>(arg5, 636, 0ull);
    store<U16>(frame, 280, U32(load<U16>(arg5, 664)));
    store<U64>(frame, 272, load<U64>(arg5, 656));
    store<U64>(frame, 264, load<U64>(arg5, 648));
    store<U32>(frame, 308, load<U32>(arg5, 692));
    store<U64>(frame, 300, load<U64>(arg5, 684));
    store<U64>(frame, 292, load<U64>(arg5, 676));
    store<U64>(frame, 284, load<U64>(arg5, 668));
    arg4 = load<U32>((arg5 + 696u), 0u);
    store<U32>(arg5, 696, 0u);
    store<U32>(frame, 312, arg4);
    store<U64>(frame, 376, load<U64>(arg5, 760));
    store<U64>(frame, 368, load<U64>(arg5, 752));
    store<U64>(frame, 360, load<U64>(arg5, 744));
    store<U64>(frame, 352, load<U64>(arg5, 736));
    store<U64>(frame, 344, load<U64>(arg5, 728));
    store<U64>(frame, 336, load<U64>(arg5, 720));
    store<U64>(frame, 328, load<U64>(arg5, 712));
    store<U64>(frame, 320, load<U64>(arg5, 704));
    word0 = arg1;
    arg5 = arg3;
    word1 = arg5;
    if (word1 == arg1) goto done11;
    do {
        word0 = arg5;
        arg4 = arg5 - 384u;
        word1 = load<U32>(arg4, 4);
        word1 = word1 < load<U32>(frame, 4);
        value5 = load<U8>(frame, 376);
        value5 = U32(value5 == 255u) ? 4294967295u : value5;
        value7 = load<U8>(arg4, 376);
        value7 = U32(value7 == 255u) ? 4294967295u : value7;
        word2 = value5 < value7;
        if (!U32(U32(value5 == value7) ? word1 : word2)) goto done11;
        store<U64>(arg5, 0, load<U64>(arg4, 0));
        word0 = indirect518((arg5 + 8u), (arg5 - 376u));
        store<U64>(arg5, 300, load<U64>(arg4, 300));
        store<U64>(arg5, 292, load<U64>(arg4, 292));
        store<U64>(arg5, 284, load<U64>(arg4, 284));
        value11 = load<U64>(arg4, 308);
        store<U32>(arg4, 312, 0u);
        value5 = load<U32>(arg5, 312);
        store<U64>(arg5, 308, value11);
        if (value5) {
            word0 = value5;
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U64>(arg5, 376, load<U64>(arg4, 376));
        store<U64>(arg5, 368, load<U64>(arg4, 368));
        store<U64>(arg5, 360, load<U64>(arg4, 360));
        store<U64>(arg5, 352, load<U64>(arg4, 352));
        store<U64>(arg5, 344, load<U64>(arg4, 344));
        store<U64>(arg5, 336, load<U64>(arg4, 336));
        store<U64>(arg5, 328, load<U64>(arg4, 328));
        store<U64>(arg5, 320, load<U64>(arg4, 320));
        arg5 = arg4;
        word0 = arg5;
    } while (word0 != arg1);
    word0 = arg1;
done11:;
    value5 = word0;
    store<U64>(word0, 0, load<U64>(frame, 0));
    word0 = indirect518((value5 + 8u), value9);
    store<U32>(value5, 308, load<U32>(frame, 308));
    store<U64>(value5, 300, load<U64>(frame, 300));
    store<U64>(value5, 292, load<U64>(frame, 292));
    store<U64>(value5, 284, load<U64>(frame, 284));
    arg5 = load<U32>(frame, 312);
    store<U32>(frame, 312, 0u);
    arg4 = load<U32>(value5, 312);
    store<U32>(value5, 312, arg5);
    if (arg4) {
        word0 = arg4;
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(value5, 320, load<U64>(frame, 320));
    store<U64>(value5, 376, load<U64>(frame, 376));
    store<U64>(value5, 368, load<U64>(frame, 368));
    store<U64>(value5, 360, load<U64>(frame, 360));
    store<U64>(value5, 352, load<U64>(frame, 352));
    store<U64>(value5, 344, load<U64>(frame, 344));
    store<U64>(value5, 336, load<U64>(frame, 336));
    store<U64>(value5, 328, load<U64>(frame, 328));
    word0 = indirect908(frame);
    arg5 = arg3;
    value5 = arg5 + 384u;
    word1 = value5;
    if (arg2 != word1) goto repeat6;
    goto done2;
branch5:;
    value5 = arg3 >> 1;
    value8 = value5 * 384u;
    value7 = arg1 + value8;
    if (S32(arg3) <= S32(arg5)) {
        indirect1956(arg1, value7, value5, arg4);
        word1 = arg2;
        arg2 = arg4 + value8;
        indirect1956(value7, word1, (arg3 - value5), arg2);
        value7 = arg4 + (arg3 * 384u);
        arg5 = arg4;
        value5 = arg2;
        do {
            if (value5 == value7) {
                if (arg2 == arg5) goto done15;
                do {
                    store<U64>(arg1, 0, load<U64>(arg5, 0));
                    word0 = indirect518((arg1 + 8u), (arg5 + 8u));
                    store<U32>(arg1, 308, load<U32>(arg5, 308));
                    store<U64>(arg1, 300, load<U64>(arg5, 300));
                    store<U64>(arg1, 292, load<U64>(arg5, 292));
                    store<U64>(arg1, 284, load<U64>(arg5, 284));
                    value7 = load<U32>(arg5, 312);
                    store<U32>(arg5, 312, 0u);
                    value5 = load<U32>(arg1, 312);
                    store<U32>(arg1, 312, value7);
                    if (value5) {
                        word0 = value5;
                        word1 = load<U32>(value5, 0);
                        word1 = load<U32>(word1, 4);
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                    }
                    store<U64>(arg1, 320, load<U64>(arg5, 320));
                    store<U64>(arg1, 376, load<U64>(arg5, 376));
                    store<U64>(arg1, 368, load<U64>(arg5, 368));
                    store<U64>(arg1, 360, load<U64>(arg5, 360));
                    store<U64>(arg1, 352, load<U64>(arg5, 352));
                    store<U64>(arg1, 344, load<U64>(arg5, 344));
                    store<U64>(arg1, 336, load<U64>(arg5, 336));
                    store<U64>(arg1, 328, load<U64>(arg5, 328));
                    arg1 = arg1 + 384u;
                    arg5 = arg5 + 384u;
                    word0 = arg5;
                } while (word0 != arg2);
                goto done15;
            }
            word0 = load<U32>(arg5, 4);
            word0 = word0 < load<U32>(value5, 4);
            value8 = load<U8>((value5 + 376u), 0u);
            value8 = U32(value8 == 255u) ? 4294967295u : value8;
            value9 = load<U8>((arg5 + 376u), 0u);
            value9 = U32(value9 == 255u) ? 4294967295u : value9;
            word1 = value8 < value9;
            if (U32(U32(value8 == value9) ? word0 : word1) == 1u) {
                store<U64>(arg1, 0, load<U64>(value5, 0));
                word0 = indirect518((arg1 + 8u), (value5 + 8u));
                store<U32>(arg1, 308, load<U32>(value5, 308));
                store<U64>(arg1, 300, load<U64>(value5, 300));
                store<U64>(arg1, 292, load<U64>(value5, 292));
                store<U64>(arg1, 284, load<U64>(value5, 284));
                value9 = load<U32>(value5, 312);
                store<U32>(value5, 312, 0u);
                value8 = load<U32>(arg1, 312);
                store<U32>(arg1, 312, value9);
                if (value8) {
                    word0 = value8;
                    word1 = load<U32>(value8, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                store<U64>(arg1, 320, load<U64>(value5, 320));
                store<U64>(arg1, 376, load<U64>(value5, 376));
                store<U64>(arg1, 368, load<U64>(value5, 368));
                store<U64>(arg1, 360, load<U64>(value5, 360));
                store<U64>(arg1, 352, load<U64>(value5, 352));
                store<U64>(arg1, 344, load<U64>(value5, 344));
                store<U64>(arg1, 336, load<U64>(value5, 336));
                store<U64>(arg1, 328, load<U64>(value5, 328));
                value5 = value5 + 384u;
                goto done22;
            }
            store<U64>(arg1, 0, load<U64>(arg5, 0));
            word0 = indirect518((arg1 + 8u), (arg5 + 8u));
            store<U32>(arg1, 308, load<U32>(arg5, 308));
            store<U64>(arg1, 300, load<U64>(arg5, 300));
            store<U64>(arg1, 292, load<U64>(arg5, 292));
            store<U64>(arg1, 284, load<U64>(arg5, 284));
            value9 = load<U32>(arg5, 312);
            store<U32>(arg5, 312, 0u);
            value8 = load<U32>(arg1, 312);
            store<U32>(arg1, 312, value9);
            if (value8) {
                word0 = value8;
                word1 = load<U32>(value8, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U64>(arg1, 320, load<U64>(arg5, 320));
            store<U64>(arg1, 376, load<U64>(arg5, 376));
            store<U64>(arg1, 368, load<U64>(arg5, 368));
            store<U64>(arg1, 360, load<U64>(arg5, 360));
            store<U64>(arg1, 352, load<U64>(arg5, 352));
            store<U64>(arg1, 344, load<U64>(arg5, 344));
            store<U64>(arg1, 336, load<U64>(arg5, 336));
            store<U64>(arg1, 328, load<U64>(arg5, 328));
            arg5 = arg5 + 384u;
        done22:;
            arg1 = arg1 + 384u;
        } while (arg2 != arg5);
        goto done16;
    }
    indirect945(arg1, value7, value5, arg4, arg5);
    arg3 = arg3 - value5;
    indirect945(value7, arg2, arg3, arg4, arg5);
    indirect1423(arg1, value7, arg2, value5, arg3, arg4, arg5);
    goto done2;
done16:;
    if (value5 == value7) goto done15;
    do {
        store<U64>(arg1, 0, load<U64>(value5, 0));
        word0 = indirect518((arg1 + 8u), (value5 + 8u));
        store<U32>(arg1, 308, load<U32>(value5, 308));
        store<U64>(arg1, 300, load<U64>(value5, 300));
        store<U64>(arg1, 292, load<U64>(value5, 292));
        store<U64>(arg1, 284, load<U64>(value5, 284));
        arg5 = load<U32>(value5, 312);
        store<U32>(value5, 312, 0u);
        arg2 = load<U32>(arg1, 312);
        store<U32>(arg1, 312, arg5);
        if (arg2) {
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U64>(arg1, 320, load<U64>(value5, 320));
        store<U64>(arg1, 376, load<U64>(value5, 376));
        store<U64>(arg1, 368, load<U64>(value5, 368));
        store<U64>(arg1, 360, load<U64>(value5, 360));
        store<U64>(arg1, 352, load<U64>(value5, 352));
        store<U64>(arg1, 344, load<U64>(value5, 344));
        store<U64>(arg1, 336, load<U64>(value5, 336));
        store<U64>(arg1, 328, load<U64>(value5, 328));
        arg1 = arg1 + 384u;
        value5 = value5 + 384u;
        word0 = value5;
    } while (word0 != value7);
done15:;
    if (!arg4) goto done2;
    arg1 = U32(U32(arg3 > 1u) ? arg3 : 1u);
    arg5 = 0u;
    do {
        arg4 = indirect908(arg4) + 384u;
        ++arg5;
        word0 = arg5;
    } while (word0 != arg1);
done2:;
    clientmem::popframe(frame, 384);
}

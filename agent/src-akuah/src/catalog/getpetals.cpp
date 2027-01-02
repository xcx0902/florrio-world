#include "functions.hpp"

// 原函式 7000
U32 utilgetpetals() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 allocatedblock5;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 allocatedblock;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    U32 value30 = 0, value31 = 0, word0, word1, word2, word3;
    F64 value32 = 0, decimal0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    U64 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, wide0;
    F32 value38 = 0;
    if (!(!load<U8>(5310080u, 0))) goto branch2;
    frame = clientmem::pushframe(336);
    store<U32>(frame, 224, 4598368u);
    store<U32>(frame, 160, 4598348u);
    store<U32>(frame, 168, 4598308u);
    store<U32>(frame, 164, 0u);
    value23 = frame + 224u;
    value1 = frame + 172u;
    buffers735(value23, value1);
    store<U32>(frame, 224, 4598328u);
    store<U32>(frame, 160, 4598288u);
    store<U64>(frame, 296, 18446744069414584320ull);
    store<U32>(frame, 168, 4598308u);
    value18 = recordwriters734(value1);
    store<U32>(value18, 0, 4597800u);
    store<U64>(frame, 212, 0ull);
    store<U64>(frame, 204, 0ull);
    store<U32>(frame, 220, 24u);
    value21 = (frame + 80u) | 2u;
    value24 = frame + 168u;
    value37 = load<U64>(4429136u, 0);
    value36 = 1ull;
    value19 = 1u;
repeat5:;
    initpetals();
    initpetals();
    store<U32>(frame, 156, 0u);
    store<U32>(frame, 148, 0u);
    store<U64>(frame, 140, 0ull);
    store<U32>(frame, 136, 4428592u);
    store<U32>(frame, 112, 6u);
    store<U64>(frame, 120, value36);
    value4 = U32(value36) * 40u;
    value3 = value4 + 5716256u;
    buffers904((frame + 80u), (frame + 136u));
    value1 = load<U32>(frame, 84);
    word0 = value1;
    if (word0 != (frame + 96u)) {
        value2 = browserhooks450((frame + 80u), (frame + 112u));
        value8 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value8);
        value32 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 88));
        store<F64>(frame, 88, value32);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 112u));
    value8 = load<U32>(value3, 0);
    store<U32>(frame, 112, 3u);
    value1 = newblock(12u);
    value3 = textlength(value8);
    word0 = value3;
    if (word0 >= 4294967280u) goto done4;
    if (value3 >= 11u) {
        value10 = (value3 + 16u) & 4294967280u;
        value2 = newblock(value10);
        store<U32>(value1, 8, (value10 | 2147483648u));
        store<U32>(value1, 0, value2);
        store<U32>(value1, 4, value3);
        goto done8;
    }
    store<U8>(value1, 11, value3);
    value2 = value1;
    if (value3) {
    done8:;
        word0 = copymemory(value2, value8, value3);
    }
    store<U8>((value2 + value3), 0u, 0u);
    store<U32>(frame, 120, value1);
    strings579((frame + 80u), (frame + 136u), 399299u);
    value1 = load<U32>(frame, 84);
    word0 = value1;
    if (word0 != (frame + 96u)) {
        value2 = browserhooks450((frame + 80u), (frame + 112u));
        value3 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value3);
        value32 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 88));
        store<F64>(frame, 88, value32);
        word0 = owners420(value2);
    }
    word0 = owners420((frame + 112u));
    value25 = value4 + 5716260u;
    word0 = value25;
    if (load<U8>(word0, 0)) {
        store<U8>(frame, 120, 1u);
        store<U32>(frame, 112, 1u);
        strings579((frame + 80u), (frame + 136u), 393566u);
        value1 = load<U32>(frame, 84);
        word0 = value1;
        if (word0 != (frame + 96u)) {
            value2 = browserhooks450((frame + 80u), (frame + 112u));
            value3 = load<U32>(value1, 16);
            store<U32>(value1, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value3);
            value32 = load<F64>(value1, 24);
            store<U64>(value1, 24, load<U64>(frame, 88));
            store<F64>(frame, 88, value32);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 112u));
    }
    if (U32(load<U8>((value4 + 5716261u), 0u)) != 1u) {
        value9 = 0u;
        store<U8>(frame, 120, 0u);
        store<U32>(frame, 112, 1u);
        value1 = 4047457u;
        value3 = load<U32>(frame, 140);
        value5 = load<U32>(frame, 136);
        value8 = load<U32>(frame, 148);
    repeat16:;
        value10 = value1 & value8;
        value34 = load<U64>((value5 + value10), 0u);
        value35 = value34 ^ 18446744073709551615ull;
        value33 = (value35 & ((value34 ^ 3038287259199220266ull) - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value33)) {
            do {
                value2 = ((U32(U64(__builtin_ctzg(value33, 64))) >> 3) + value10) & value8;
                value1 = value3 + (value2 << 5);
                word0 = load<U32>(value1, 4);
                value6 = load<U8>(value1, 11);
                word1 = value6;
                value6 = S32(S8(value6)) < 0;
                word2 = value6;
                if ((word2 ? word0 : word1) == 11u) {
                    word0 = load<U32>(value1, 0);
                    if (!(comparebytes((value6 ? word0 : value1), 396828u, 11u))) goto done17;
                }
                value33 = (value33 - 1ull) & value33;
                wide0 = value33;
            } while (wide0 != 0ull);
        }
        if (!(((value34 & (value35 << (6ull & 63))) & 9259542123273814144ull) != 0ull)) {
            value9 = value9 + 8u;
            value1 = value9 + value10;
            goto repeat16;
        done17:;
            if (value2 != 4294967295u) goto done14;
        }
        value2 = claimtextvalueslot((frame + 136u), 518074538u);
        value3 = load<U32>(frame, 140);
        value8 = value3 + (value2 << 5);
        value1 = newblock(16u);
        store<U32>(value8, 0, value1);
        store<U64>(value8, 4, 9223372105574252555ull);
        store<U32>(value1, 7, load<U32>(396835u, 0));
        store<U64>(value1, 0, load<U64>(396828u, 0));
        store<U8>(value1, 11, 0u);
        store<U32>(value8, 16, 0u);
        value1 = load<U32>(frame, 136);
        store<U8>((value2 + value1), 0u, 42u);
        value8 = load<U32>(frame, 148);
        store<U8>((value1 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, 42u);
    done14:;
        value1 = value3 + (value2 << 5);
        word0 = value1;
        if (word0 != (frame + 96u)) {
            value2 = browserhooks450((frame + 80u), (frame + 112u));
            value3 = load<U32>(value1, 16);
            store<U32>(value1, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value3);
            value32 = load<F64>(value1, 24);
            store<U64>(value1, 24, load<U64>(frame, 88));
            store<F64>(frame, 88, value32);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 112u));
    }
    if (load<U8>((value4 + 5716279u), 0u)) {
        store<U8>(frame, 120, 1u);
        store<U32>(frame, 112, 1u);
        strings579((frame + 80u), (frame + 136u), 385896u);
        value1 = load<U32>(frame, 84);
        word0 = value1;
        if (word0 != (frame + 96u)) {
            value2 = browserhooks450((frame + 80u), (frame + 112u));
            value3 = load<U32>(value1, 16);
            store<U32>(value1, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value3);
            value32 = load<F64>(value1, 24);
            store<U64>(value1, 24, load<U64>(frame, 88));
            store<F64>(frame, 88, value32);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 112u));
    }
    value33 = load<U8>((value4 + 5716285u), 0u);
    if (!U32(!value33)) {
        store<U64>(frame, 120, value33);
        store<U32>(frame, 112, 6u);
        strings579((frame + 80u), (frame + 136u), 383416u);
        value1 = load<U32>(frame, 84);
        word0 = value1;
        if (word0 != (frame + 96u)) {
            value2 = browserhooks450((frame + 80u), (frame + 112u));
            value3 = load<U32>(value1, 16);
            store<U32>(value1, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value3);
            value32 = load<F64>(value1, 24);
            store<U64>(value1, 24, load<U64>(frame, 88));
            store<F64>(frame, 88, value32);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 112u));
    }
    value38 = load<F32>((value4 + 5716272u), 0u);
    if (value38 != 0.0f) {
        store<U32>(frame, 112, 2u);
        if (value38 != value38) goto done4;
        value32 = F64(value38);
        magnitude = __builtin_fabs(value32);
        if (magnitude == __builtin_inf()) goto done4;
        store<F64>(frame, 120, value32);
        strings579((frame + 80u), (frame + 136u), 398238u);
        value1 = load<U32>(frame, 84);
        word0 = value1;
        if (word0 != (frame + 96u)) {
            value2 = browserhooks450((frame + 80u), (frame + 112u));
            value3 = load<U32>(value1, 16);
            store<U32>(value1, 16, load<U32>(value2, 0));
            store<U32>(value2, 0, value3);
            value32 = load<F64>(value1, 24);
            store<U64>(value1, 24, load<U64>(frame, 88));
            store<F64>(frame, 88, value32);
            word0 = owners420(value2);
        }
        word0 = owners420((frame + 112u));
    }
    value16 = 0u;
    store<U32>(frame, 132, 0u);
    store<U32>(frame, 124, 0u);
    store<U64>(frame, 116, 0ull);
    store<U32>(frame, 112, 4428592u);
    value26 = value19 & 255u;
    value27 = value4 + 5716264u;
    value28 = value4 + 5716262u;
    value29 = value4 + 5716288u;
    value20 = 0u;
    value10 = 0u;
    value8 = 0u;
repeat29:;
    value1 = load<U32>(value29, 0);
    store<U8>(frame, 104, 0u);
    store<U32>(frame, 100, 0u);
    store<U16>(frame, 80, ((value16 << 8) | value26));
    store<U64>(value21, 7, 0ull);
    store<U64>(value21, 0, 0ull);
    value2 = frame + 80u;
    value11 = reinterpret_cast<U32(*)(U32)>(value1)(value2);
    store<U32>(frame, 100, 0u);
    store<U32>(frame, 92, 0u);
    store<U64>(frame, 84, 0ull);
    store<U32>(frame, 80, 4428592u);
    value6 = value16 >> 3;
    value1 = U32(load<U8>((value28 + value6), 0u));
    store<U32>(frame, 64, 1u);
    value7 = 1u << ((value16 & 7u) & 31);
    store<U8>(frame, 72, U32((value1 & value7) != 0u));
    strings579((frame + 304u), value2, 396671u);
    value4 = load<U32>(frame, 308);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch30;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done35;
        case 1: goto done34;
        case 2: goto done33;
        default: goto done32;
    }
done35:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done31;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done31;
done34:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done31;
done33:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done31;
done32:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done31:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch30:;
    word0 = owners420((frame + 64u));
    value1 = U32(load<U8>((value6 + value27), 0u));
    store<U32>(frame, 64, 1u);
    store<U8>(frame, 72, U32((value1 & value7) != 0u));
    strings579((frame + 304u), (frame + 80u), 396681u);
    value4 = load<U32>(frame, 308);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch40;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done45;
        case 1: goto done44;
        case 2: goto done43;
        default: goto done42;
    }
done45:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done41;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done41;
done44:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done41;
done43:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done41;
done42:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done41:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch40:;
    word0 = owners420((frame + 64u));
    value1 = load<U8>(value11, 10);
    value32 = (value1 & 1u) ? 0.9 : 1.0;
    value32 = (value1 & 2u) ? (value32 * 0.9) : value32;
    value32 = (value1 & 4u) ? (value32 * 0.9) : value32;
    value32 = (value1 & 8u) ? (value32 * 0.9) : value32;
    value32 = (value1 & 16u) ? (value32 * 0.8) : value32;
    value32 = (value1 & 32u) ? (value32 * 0.8) : value32;
    value32 = (value1 & 64u) ? (value32 * 0.8) : value32;
    word2 = U32(load<U8>(value11, 15)) & 1u;
    value32 = word2 ? (value32 * 0.8) : value32;
    word2 = U32(load<U8>(value11, 17)) & 32u;
    decimal0 = word2 ? (value32 * 0.7) : value32;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 56);
    value38 = F32((decimal0 * F64(reinterpret_cast<F32(*)(U32)>(word2)(value11))));
    word1 = load<U8>(value25, 0);
    if (!(!U32(U32(value38 > 0.0f) ? 0u : word1))) goto branch50;
    store<U32>(frame, 64, 2u);
    if (value38 != value38) goto done4;
    value32 = F64(value38);
    magnitude2 = __builtin_fabs(value32);
    if (magnitude2 == __builtin_inf()) goto done4;
    store<F64>(frame, 72, value32);
    strings579((frame + 304u), (frame + 80u), 395263u);
    value4 = load<U32>(frame, 308);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch51;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done56;
        case 1: goto done55;
        case 2: goto done54;
        default: goto done53;
    }
done56:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done52;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done52;
done55:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done52;
done54:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done52;
done53:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done52:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch51:;
    word0 = owners420((frame + 64u));
branch50:;
    word1 = load<U32>(value11, 0);
    word1 = load<U32>(word1, 60);
    value38 = reinterpret_cast<F32(*)(U32)>(word1)(value11);
    if (!(value38 > 0.0f)) goto branch61;
    store<U32>(frame, 64, 2u);
    if (value38 != value38) goto done4;
    value32 = F64(value38);
    magnitude3 = __builtin_fabs(value32);
    if (magnitude3 == __builtin_inf()) goto done4;
    store<F64>(frame, 72, value32);
    value5 = 0u;
    value1 = 32255591u;
    value2 = load<U32>(frame, 84);
    value7 = load<U32>(frame, 80);
    value3 = load<U32>(frame, 92);
repeat64:;
    value6 = value1 & value3;
    value34 = load<U64>((value7 + value6), 0u);
    value35 = value34 ^ 18446744073709551615ull;
    value33 = (value35 & ((value34 ^ 2242545357980376863ull) - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value33)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value33, 64))) >> 3) + value6) & value3;
            value1 = value2 + (value4 << 5);
            word0 = load<U32>(value1, 4);
            value9 = load<U8>(value1, 11);
            word1 = value9;
            value9 = S32(S8(value9)) < 0;
            word2 = value9;
            if ((word2 ? word0 : word1) == 14u) {
                word0 = load<U32>(value1, 0);
                if (!(comparebytes((value9 ? word0 : value1), 395248u, 14u))) goto done65;
            }
            value33 = (value33 - 1ull) & value33;
            wide0 = value33;
        } while (wide0 != 0ull);
    }
    if (!(((value34 & (value35 << (6ull & 63))) & 9259542123273814144ull) != 0ull)) {
        value5 = value5 + 8u;
        value1 = value5 + value6;
        goto repeat64;
    done65:;
        if (value4 != 4294967295u) goto done62;
    }
    value4 = claimtextvalueslot((frame + 80u), 4128715679u);
    value2 = load<U32>(frame, 84);
    value3 = value2 + (value4 << 5);
    value1 = newblock(16u);
    store<U32>(value3, 0, value1);
    store<U64>(value3, 4, 9223372105574252558ull);
    store<U64>(value1, 6, load<U64>(395254u, 0));
    store<U64>(value1, 0, load<U64>(395248u, 0));
    store<U8>(value1, 14, 0u);
    store<U32>(value3, 16, 0u);
    value1 = load<U32>(frame, 80);
    store<U8>((value4 + value1), 0u, 31u);
    value3 = load<U32>(frame, 92);
    store<U8>((value1 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, 31u);
done62:;
    value4 = value2 + (value4 << 5);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch69;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done74;
        case 1: goto done73;
        case 2: goto done72;
        default: goto done71;
    }
done74:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done70;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done70;
done73:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done70;
done72:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done70;
done71:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done70:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch69:;
    word0 = owners420((frame + 64u));
branch61:;
    word1 = load<U32>(value11, 0);
    word1 = load<U32>(word1, 20);
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(value11);
    word0 = value1;
    if (!(word0 >= 2u)) goto branch79;
    store<U32>(frame, 64, 6u);
    store<U64>(frame, 72, U64(value1));
    strings579((frame + 304u), (frame + 80u), 375801u);
    value4 = load<U32>(frame, 308);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch80;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done85;
        case 1: goto done84;
        case 2: goto done83;
        default: goto done82;
    }
done85:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done81;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done81;
done84:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done81;
done83:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done81;
done82:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done81:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch80:;
    word0 = owners420((frame + 64u));
branch79:;
    word1 = load<U32>(value11, 0);
    word1 = load<U32>(word1, 72);
    value38 = reinterpret_cast<F32(*)(U32)>(word1)(value11);
    if (!(value38 > 0.0f)) goto branch90;
    store<U32>(frame, 64, 2u);
    if (value38 != value38) goto done4;
    value32 = F64(value38);
    magnitude4 = __builtin_fabs(value32);
    if (magnitude4 == __builtin_inf()) goto done4;
    store<F64>(frame, 72, value32);
    value5 = 0u;
    value1 = 18627085u;
    value2 = load<U32>(frame, 84);
    value7 = load<U32>(frame, 80);
    value3 = load<U32>(frame, 92);
repeat93:;
    value6 = value1 & value3;
    value34 = load<U64>((value7 + value6), 0u);
    value35 = value34 ^ 18446744073709551615ull;
    value33 = (value35 & ((value34 ^ 8825501086245354106ull) - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value33)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value33, 64))) >> 3) + value6) & value3;
            value1 = value2 + (value4 << 5);
            word0 = load<U32>(value1, 4);
            value9 = load<U8>(value1, 11);
            word1 = value9;
            value9 = S32(S8(value9)) < 0;
            word2 = value9;
            if ((word2 ? word0 : word1) == 13u) {
                word0 = load<U32>(value1, 0);
                if (!(comparebytes((value9 ? word0 : value1), 369818u, 13u))) goto done94;
            }
            value33 = (value33 - 1ull) & value33;
            wide0 = value33;
        } while (wide0 != 0ull);
    }
    if (!(((value34 & (value35 << (6ull & 63))) & 9259542123273814144ull) != 0ull)) {
        value5 = value5 + 8u;
        value1 = value5 + value6;
        goto repeat93;
    done94:;
        if (value4 != 4294967295u) goto done91;
    }
    value4 = claimtextvalueslot((frame + 80u), 2384267002u);
    value2 = load<U32>(frame, 84);
    value3 = value2 + (value4 << 5);
    value1 = newblock(16u);
    store<U32>(value3, 0, value1);
    store<U64>(value3, 4, 9223372105574252557ull);
    store<U64>(value1, 5, load<U64>(369823u, 0));
    store<U64>(value1, 0, load<U64>(369818u, 0));
    store<U8>(value1, 13, 0u);
    store<U32>(value3, 16, 0u);
    value1 = load<U32>(frame, 80);
    store<U8>((value4 + value1), 0u, 122u);
    value3 = load<U32>(frame, 92);
    store<U8>((value1 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, 122u);
done91:;
    value4 = value2 + (value4 << 5);
    word0 = value4;
    if (!(word0 != (frame + 48u))) goto branch98;
    value1 = load<U32>(frame, 64);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done103;
        case 1: goto done102;
        case 2: goto done101;
        default: goto done100;
    }
done103:;
    value1 = newblock(12u);
    value2 = load<U32>(frame, 72);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value2, 0));
        store<U32>(value1, 8, load<U32>(value2, 8));
        store<U32>(frame, 312, value1);
        goto done99;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value1, word1, load<U32>(value2, 4));
    store<U32>(frame, 312, value1);
    goto done99;
done102:;
    value2 = newblock(12u);
    value5 = load<U32>(frame, 72);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value1 = load<U32>(value5, 4);
    word0 = value1;
    value3 = load<U32>(value5, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value5, 0);
        word0 = value1;
        value5 = load<U32>(value5, 4);
        word1 = value5;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value5);
        }
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    goto done99;
done101:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 72);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done99;
done100:;
    store<U64>(frame, 312, load<U64>(frame, 72));
done99:;
    value1 = load<U32>(value4, 16);
    store<U32>(value4, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value4, 24);
    store<U64>(value4, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch98:;
    word0 = owners420((frame + 64u));
branch90:;
    value2 = 0u;
    store<U32>(frame, 56, 0u);
    store<U64>(frame, 48, 0ull);
    store<U32>(5716248u, 0, (frame + 48u));
    word0 = frame + 64u;
    word1 = value11;
    word2 = load<U32>(value11, 0);
    word2 = load<U32>(word2, 8);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(5716248u, 0, 0u);
    store<U32>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    value3 = 0u;
    value1 = load<U32>(frame, 48);
    if (!value1) goto branch109;
    value17 = load<U32>(frame, 56);
    value30 = value17 + (value1 << 4);
repeat111:;
    value1 = load<U32>(value17, 0);
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value33 = U64(value1) * 3432918353ull;
    value33 = (value33 >> (32ull & 63)) ^ value33;
    value35 = (value33 & 127ull) * 72340172838076673ull;
    value4 = U32(value33) >> 7;
    value5 = 0u;
    value6 = load<U32>(4655544u, 0);
    value7 = load<U32>(4655540u, 0);
    value2 = load<U32>(4655552u, 0);
repeat116:;
    value4 = value2 & value4;
    value34 = load<U64>((value7 + value4), 0u);
    value33 = value34 ^ value35;
    value33 = ((value33 ^ 18446744073709551615ull) & (value33 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value33)) {
        do {
            value9 = ((U32(U64(__builtin_ctzg(value33, 64))) >> 3) + value4) & value2;
            value3 = value6 + (value9 * 12u);
            word0 = value3;
            if (load<U32>(word0, 0) == value1) goto done117;
            value33 = (value33 - 1ull) & value33;
            wide0 = value33;
        } while (wide0 != 0ull);
    }
    word0 = ((value34 & ((value34 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value5 = value5 + 8u;
        value4 = value5 + value4;
        goto repeat116;
    done117:;
        if (value2 != value9) goto done114;
    }
    store<U32>(frame, 0, value1);
    recordwriters381(366908u, frame);
    value22 = 4601969u;
    word0 = 0u;
    goto done113;
done114:;
    value22 = load<U32>(value3, 4);
    word0 = load<U32>(value3, 8);
done113:;
    value14 = word0;
    value9 = load<U32>(value17, 12);
    value2 = load<U32>(value17, 4);
    value1 = 0u;
    store<U32>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    if (!value2) goto branch121;
    value31 = value9 + (value2 << 4);
    value5 = 0u;
repeat122:;
    value2 = load<U8>(value9, 8);
    word0 = value2;
    if (word0 == 255u) goto done120;
    store<U32>(frame, 328, (frame + 320u));
    word0 = frame + 304u;
    word1 = frame + 328u;
    word2 = value9;
    word3 = load<U32>(((value2 << 2) + 4428512u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value4 = load<U32>(frame, 24);
    word0 = value4;
    if (!(word0 > value1)) goto branch124;
    value2 = load<U32>(frame, 304);
    store<U32>(value1, 0, value2);
    switch ((value2 - 3u)) {
        case 0: goto done129;
        case 1: goto done128;
        case 2: goto done127;
        default: goto done126;
    }
done129:;
    value2 = newblock(12u);
    value4 = load<U32>(frame, 312);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value2, 0, load<U64>(value4, 0));
        store<U32>(value2, 8, load<U32>(value4, 8));
        store<U32>(value1, 8, value2);
        goto done125;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value2, word1, load<U32>(value4, 4));
    store<U32>(value1, 8, value2);
    goto done125;
done128:;
    value2 = newblock(12u);
    value6 = load<U32>(frame, 312);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value4 = load<U32>(value6, 4);
    word0 = value4;
    value3 = load<U32>(value6, 0);
    word1 = value3;
    if (word0 != word1) {
        value3 = value4 - value3;
        word0 = value3;
        if (S32(word0) < 0) goto done4;
        value4 = newblock(value3);
        store<U32>(value2, 0, value4);
        store<U32>(value2, 4, value4);
        store<U32>(value2, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
        value3 = load<U32>(value6, 0);
        word0 = value3;
        value6 = load<U32>(value6, 4);
        word1 = value6;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value6);
        }
        store<U32>(value2, 4, value4);
    }
    store<U32>(value1, 8, value2);
    goto done125;
done127:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 312);
    store<U32>(value1, 8, browserhooks495(word1, word2));
    goto done125;
done126:;
    store<U64>(value1, 8, load<U64>(frame, 312));
done125:;
    value1 = value1 + 16u;
    store<U32>(frame, 20, value1);
    goto done123;
branch124:;
    value3 = S32((value1 - value5)) >> (4 & 31);
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 >= 268435456u) goto done4;
    value4 = value4 - value5;
    value6 = S32(value4) >> (3 & 31);
    value15 = U32(value4 < 2147483632u) ? U32(U32(value2 < value6) ? value6 : value2) : 268435455u;
    if (value15) {
        if (value15 >= 268435456u) goto done108;
        word0 = newblock((value15 << 4));
        goto done134;
    }
    word0 = 0u;
done134:;
    value7 = word0;
    value12 = value3 << 4;
    value2 = value7 + value12;
    value4 = load<U32>(frame, 304);
    store<U32>(value2, 0, value4);
    switch ((value4 - 3u)) {
        case 0: goto done139;
        case 1: goto done138;
        case 2: goto done137;
        default: goto done136;
    }
done139:;
    value4 = newblock(12u);
    value3 = load<U32>(frame, 312);
    word0 = value3;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value4, 0, load<U64>(value3, 0));
        store<U32>(value4, 8, load<U32>(value3, 8));
        goto done140;
    }
    word1 = load<U32>(value3, 0);
    initterminatedtext(value4, word1, load<U32>(value3, 4));
done140:;
    store<U32>((value7 + value12), 8u, value4);
    goto done135;
done138:;
    value6 = newblock(12u);
    value13 = load<U32>(frame, 312);
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value4 = load<U32>(value13, 4);
    word0 = value4;
    value3 = load<U32>(value13, 0);
    word1 = value3;
    if (word0 != word1) {
        value3 = value4 - value3;
        word0 = value3;
        if (S32(word0) < 0) goto done4;
        value4 = newblock(value3);
        store<U32>(value6, 0, value4);
        store<U32>(value6, 4, value4);
        store<U32>(value6, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
        value3 = load<U32>(value13, 0);
        word0 = value3;
        value13 = load<U32>(value13, 4);
        word1 = value13;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value13);
        }
        store<U32>(value6, 4, value4);
    }
    store<U32>((value7 + value12), 8u, value6);
    goto done135;
done137:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 312);
    store<U32>((value7 + value12), 8u, browserhooks495(word1, word2));
    goto done135;
done136:;
    store<U64>((value7 + value12), 8u, load<U64>(frame, 312));
done135:;
    value15 = value7 + (value15 << 4);
    value4 = value2 + 16u;
    if (value1 == value5) {
        store<U32>(frame, 24, value15);
        store<U32>(frame, 20, value4);
        store<U32>(frame, 16, value2);
        goto done145;
    }
repeat147:;
    value6 = value2 - 16u;
    value7 = value1 - 16u;
    value3 = load<U32>(value7, 0);
    store<U32>(value6, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done152;
        case 1: goto done151;
        case 2: goto done150;
        default: goto done149;
    }
done152:;
    value3 = newblock(12u);
    value1 = load<U32>((value1 - 8u), 0u);
    word0 = value1;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value1, 0));
        store<U32>(value3, 8, load<U32>(value1, 8));
        goto done153;
    }
    word1 = load<U32>(value1, 0);
    initterminatedtext(value3, word1, load<U32>(value1, 4));
done153:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done148;
done151:;
    allocatedblock = newblock(12u);
    value13 = load<U32>((value1 - 8u), 0u);
    store<U32>(allocatedblock, 8, 0u);
    store<U64>(allocatedblock, 0, 0ull);
    value1 = load<U32>(value13, 4);
    word0 = value1;
    value3 = load<U32>(value13, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(allocatedblock, 0, value3);
        store<U32>(allocatedblock, 4, value3);
        store<U32>(allocatedblock, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value13, 0);
        word0 = value1;
        value13 = load<U32>(value13, 4);
        word1 = value13;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value13);
        }
        store<U32>(allocatedblock, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock);
    goto done148;
done150:;
    word1 = newblock(24u);
    word2 = load<U32>((value1 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done148;
done149:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value1 - 8u), 0u)));
done148:;
    value2 = value6;
    value1 = value7;
    word0 = value1;
    if (word0 != value5) goto repeat147;
    store<U32>(frame, 24, value15);
    value3 = load<U32>(frame, 20);
    store<U32>(frame, 20, value4);
    value1 = load<U32>(frame, 16);
    store<U32>(frame, 16, value2);
    if (value1 != value3) {
        do {
            value3 = owners420((value3 - 16u));
            word0 = value3;
        } while (word0 != value1);
    }
done145:;
    if (value1) {
        freeblock(value1);
    }
    value1 = value4;
    value5 = value2;
done123:;
    word0 = owners420((frame + 304u));
    value9 = value9 + 16u;
    word0 = value9;
    if (word0 != value31) goto repeat122;
    value1 = load<U32>(frame, 16);
branch121:;
    store<U32>(frame, 304, 3u);
    value2 = newblock(12u);
    if (value14 >= 4294967280u) goto done4;
    if (value14 >= 11u) {
        value3 = (value14 + 16u) & 4294967280u;
        value4 = newblock(value3);
        store<U32>(value2, 8, (value3 | 2147483648u));
        store<U32>(value2, 0, value4);
        store<U32>(value2, 4, value14);
        goto done162;
    }
    store<U8>(value2, 11, value14);
    value4 = value2;
    if (value14) {
    done162:;
        word0 = copymemory(value4, value22, value14);
    }
    store<U8>((value4 + value14), 0u, 0u);
    store<U32>(frame, 312, value2);
    word1 = value1;
    value1 = frame + 304u;
    browserhooks2436((frame + 16u), word1, value1);
    word0 = owners420(value1);
    value6 = load<U32>(frame, 36);
    word0 = value6;
    if (word0 < load<U32>(frame, 40)) {
        store<U32>(value6, 0, 4u);
        allocatedblock2 = newblock(12u);
        store<U32>(allocatedblock2, 8, 0u);
        store<U64>(allocatedblock2, 0, 0ull);
        value1 = load<U32>(frame, 20);
        word0 = value1;
        value2 = load<U32>(frame, 16);
        word1 = value2;
        if (word0 != word1) {
            value3 = value1 - value2;
            word0 = value3;
            if (S32(word0) < 0) goto done4;
            value4 = newblock(value3);
            store<U32>(allocatedblock2, 0, value4);
            store<U32>(allocatedblock2, 8, (value4 + (U32(S32(value3) >> (4 & 31)) << 4)));
            value3 = value2;
            do {
                value4 = browserhooks450(value4, value3) + 16u;
                value3 = value3 + 16u;
                word0 = value3;
            } while (word0 != value1);
            store<U32>(allocatedblock2, 4, value4);
        }
        store<U32>(value6, 8, allocatedblock2);
        store<U32>(frame, 36, (value6 + 16u));
        goto done164;
    }
    value2 = load<U32>(frame, 16);
    value1 = load<U32>(frame, 20);
    browserhooks2435((frame + 32u), value2, value1);
done164:;
    if (value2) {
        if (value1 != value2) {
            do {
                value1 = owners420((value1 - 16u));
                word0 = value1;
            } while (word0 != value2);
        }
        freeblock(value2);
    }
    value17 = value17 + 16u;
    word0 = value17;
    if (!(word0 == value30)) {
        goto repeat111;
    done120:;
        browserhooks413();
        __builtin_trap();
    }
    value3 = load<U32>(frame, 36);
    value2 = load<U32>(frame, 32);
branch109:;
    store<U32>(frame, 16, 4u);
    allocatedblock3 = newblock(12u);
    store<U32>(allocatedblock3, 8, 0u);
    store<U64>(allocatedblock3, 0, 0ull);
    value9 = value2 == value3;
    word0 = value9;
    if (!word0) {
        value1 = value3 - value2;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value4 = newblock(value1);
        store<U32>(allocatedblock3, 0, value4);
        store<U32>(allocatedblock3, 8, (value4 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = value2;
        do {
            value4 = browserhooks450(value4, value1) + 16u;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value3);
        store<U32>(allocatedblock3, 4, value4);
    }
    store<U32>(frame, 24, allocatedblock3);
    buffers1571((frame + 304u), (frame + 80u));
    value6 = load<U32>(frame, 308);
    word1 = value6;
    if (!(frame != word1)) goto branch173;
    value1 = load<U32>(frame, 16);
    store<U32>(frame, 304, value1);
    switch ((value1 - 3u)) {
        case 0: goto done178;
        case 1: goto done177;
        case 2: goto done176;
        default: goto done175;
    }
done178:;
    value1 = newblock(12u);
    value4 = load<U32>(frame, 24);
    word0 = value4;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value1, 0, load<U64>(value4, 0));
        store<U32>(value1, 8, load<U32>(value4, 8));
        store<U32>(frame, 312, value1);
        goto done174;
    }
    word1 = load<U32>(value4, 0);
    initterminatedtext(value1, word1, load<U32>(value4, 4));
    store<U32>(frame, 312, value1);
    goto done174;
done177:;
    allocatedblock4 = newblock(12u);
    value7 = load<U32>(frame, 24);
    store<U32>(allocatedblock4, 8, 0u);
    store<U64>(allocatedblock4, 0, 0ull);
    value1 = load<U32>(value7, 4);
    word0 = value1;
    value4 = load<U32>(value7, 0);
    word1 = value4;
    if (word0 != word1) {
        value1 = value1 - value4;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value4 = newblock(value1);
        store<U32>(allocatedblock4, 0, value4);
        store<U32>(allocatedblock4, 4, value4);
        store<U32>(allocatedblock4, 8, (value4 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value7, 0);
        word0 = value1;
        value7 = load<U32>(value7, 4);
        word1 = value7;
        if (word0 != word1) {
            do {
                value4 = browserhooks450(value4, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value7);
        }
        store<U32>(allocatedblock4, 4, value4);
    }
    store<U32>(frame, 312, allocatedblock4);
    goto done174;
done176:;
    word1 = newblock(24u);
    word2 = load<U32>(frame, 24);
    store<U32>(frame, 312, browserhooks495(word1, word2));
    goto done174;
done175:;
    store<U64>(frame, 312, load<U64>(frame, 24));
done174:;
    value1 = load<U32>(value6, 16);
    store<U32>(value6, 16, load<U32>(frame, 304));
    store<U32>(frame, 304, value1);
    value32 = load<F64>(value6, 24);
    store<U64>(value6, 24, load<U64>(frame, 312));
    store<F64>(frame, 312, value32);
    word0 = owners420((frame + 304u));
branch173:;
    word0 = owners420((frame + 16u));
    if (value2) {
        if (!value9) {
            do {
                value3 = owners420((value3 - 16u));
                word0 = value3;
            } while (word0 != value2);
        }
        freeblock(value2);
    }
    value2 = load<U32>(frame, 76);
    value1 = load<U32>(frame, 68);
    if (value1) {
        value5 = value2 + (value1 << 5);
        do {
            value3 = load<U32>(value2, 8);
            value4 = load<U32>(value2, 0);
            if (value4) {
                value1 = value3;
                if (value4 & 1u) {
                    value1 = load<U8>(value3, 52);
                    word0 = value1;
                    if (word0 != 255u) {
                        store<U64>(frame, 304, value37);
                        word0 = frame + 16u;
                        word1 = value3 + 4u;
                        word2 = load<U32>(((frame + 304u) + (value1 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value3, 52, 255u);
                    value1 = value3 + 56u;
                }
                if ((value4 - 1u) & 536870911u) {
                    value4 = value3 + (value4 * 56u);
                    do {
                        value3 = load<U8>(value1, 52);
                        word0 = value3;
                        if (word0 != 255u) {
                            store<U64>(frame, 304, value37);
                            word0 = frame + 16u;
                            word1 = value1 + 4u;
                            word2 = load<U32>(((frame + 304u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 52, 255u);
                        value3 = load<U8>(value1, 108);
                        word0 = value3;
                        if (word0 != 255u) {
                            store<U64>(frame, 304, value37);
                            word0 = frame + 16u;
                            word1 = value1 + 60u;
                            word2 = load<U32>(((frame + 304u) + (value3 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value1, 108, 255u);
                        value1 = value1 + 112u;
                        word0 = value1;
                    } while (word0 != value4);
                }
                value3 = load<U32>(value2, 8);
            }
            store<U32>(value2, 0, 0u);
            freeblock(value3);
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value5);
        value2 = load<U32>(frame, 76);
    }
    store<U32>(frame, 68, 0u);
    freeblock(value2);
    value2 = load<U32>(frame, 56);
    value4 = load<U32>(frame, 48);
    if (value4) {
        value3 = 0u;
        value1 = value2;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 4, 0u);
                freeblock(load<U32>(value1, 12));
                value1 = value1 + 16u;
                ++value3;
                word0 = value3;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 268435455u) >= 3u) {
            value2 = value2 + (value4 << 4);
            do {
                store<U32>(value1, 4, 0u);
                freeblock(load<U32>(value1, 12));
                store<U32>(value1, 20, 0u);
                freeblock(load<U32>(value1, 28));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                store<U32>(value1, 52, 0u);
                freeblock(load<U32>(value1, 60));
                value1 = value1 + 64u;
                word0 = value1;
            } while (word0 != value2);
        }
        value2 = load<U32>(frame, 56);
    }
    store<U32>(frame, 48, 0u);
    freeblock(value2);
    owners2434((frame + 112u), (frame + 80u));
    if (value10 < value20) {
        store<U32>(value10, 0, 5u);
        word1 = newblock(24u);
        store<U32>(value10, 8, (browserhooks495(word1, (frame + 80u))));
        value10 = value10 + 16u;
        goto done200;
    }
    value2 = S32((value10 - value8)) >> (4 & 31);
    value1 = value2 + 1u;
    word0 = value1;
    if (word0 >= 268435456u) goto done4;
    value4 = value20 - value8;
    value3 = S32(value4) >> (3 & 31);
    value14 = U32(value4 < 2147483632u) ? U32(U32(value1 < value3) ? value3 : value1) : 268435455u;
    if (value14) {
        if (value14 >= 268435456u) goto done108;
        word0 = newblock((value14 << 4));
        goto done202;
    }
    word0 = 0u;
done202:;
    value12 = word0;
    value5 = word0 + (value2 << 4);
    store<U32>(value5, 0, 5u);
    word1 = newblock(24u);
    store<U32>(value5, 8, (browserhooks495(word1, (frame + 80u))));
    value2 = value5;
    value4 = value2;
    word0 = value4;
    value1 = value10;
    word1 = value1;
    if (!(value8 != word1)) goto branch203;
repeat204:;
    value4 = value2 - 16u;
    value6 = value1 - 16u;
    value3 = load<U32>(value6, 0);
    store<U32>(value4, 0, value3);
    switch ((value3 - 3u)) {
        case 0: goto done209;
        case 1: goto done208;
        case 2: goto done207;
        default: goto done206;
    }
done209:;
    value3 = newblock(12u);
    value1 = load<U32>((value1 - 8u), 0u);
    word0 = value1;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value1, 0));
        store<U32>(value3, 8, load<U32>(value1, 8));
        goto done210;
    }
    word1 = load<U32>(value1, 0);
    initterminatedtext(value3, word1, load<U32>(value1, 4));
done210:;
    store<U32>((value2 - 8u), 0u, value3);
    goto done205;
done208:;
    allocatedblock5 = newblock(12u);
    value9 = load<U32>((value1 - 8u), 0u);
    store<U32>(allocatedblock5, 8, 0u);
    store<U64>(allocatedblock5, 0, 0ull);
    value1 = load<U32>(value9, 4);
    word0 = value1;
    value3 = load<U32>(value9, 0);
    word1 = value3;
    if (word0 != word1) {
        value1 = value1 - value3;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(allocatedblock5, 0, value3);
        store<U32>(allocatedblock5, 4, value3);
        store<U32>(allocatedblock5, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = load<U32>(value9, 0);
        word0 = value1;
        value9 = load<U32>(value9, 4);
        word1 = value9;
        if (word0 != word1) {
            do {
                value3 = browserhooks450(value3, value1) + 16u;
                value1 = value1 + 16u;
                word0 = value1;
            } while (word0 != value9);
        }
        store<U32>(allocatedblock5, 4, value3);
    }
    store<U32>((value2 - 8u), 0u, allocatedblock5);
    goto done205;
done207:;
    word1 = newblock(24u);
    word2 = load<U32>((value1 - 8u), 0u);
    store<U32>((value2 - 8u), 0u, browserhooks495(word1, word2));
    goto done205;
done206:;
    store<U64>((value2 - 8u), 0u, (load<U64>((value1 - 8u), 0u)));
done205:;
    value2 = value4;
    value1 = value6;
    word0 = value1;
    if (word0 != value8) goto repeat204;
    do {
        value10 = owners420((value10 - 16u));
        word0 = value10;
    } while (word0 != value8);
branch203:;
    value20 = value12 + (value14 << 4);
    value10 = value5 + 16u;
    if (value8) {
        freeblock(value8);
    }
    value8 = value4;
done200:;
    value3 = load<U32>(frame, 92);
    if (value3) {
        value1 = 0u;
        value5 = load<U32>(frame, 84);
        value2 = load<U32>(frame, 80);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done219;
            value4 = value5 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done219:;
            ++value1;
            word0 = value1;
        } while (word0 != value3);
        freeblock(value2);
    }
    word0 = value11;
    word1 = load<U32>(value11, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    ++value16;
    word0 = value16;
    if (!(word0 == 10u)) {
        goto repeat29;
    done108:;
        browserhooks413();
        __builtin_trap();
    }
    store<U32>(frame, 304, 4u);
    value2 = newblock(12u);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    value5 = value8 == value10;
    word0 = value5;
    if (!word0) {
        value1 = value10 - value8;
        word0 = value1;
        if (S32(word0) < 0) goto done4;
        value3 = newblock(value1);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(value1) >> (4 & 31)) << 4)));
        value1 = value8;
        do {
            value3 = browserhooks450(value3, value1) + 16u;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value10);
        store<U32>(value2, 4, value3);
    }
    store<U32>(frame, 312, value2);
    buffers2433((frame + 80u), (frame + 136u));
    value1 = load<U32>(frame, 84);
    word0 = value1;
    if (word0 != (frame + 288u)) {
        value2 = browserhooks450((frame + 80u), (frame + 304u));
        value4 = load<U32>(value1, 16);
        store<U32>(value1, 16, load<U32>(value2, 0));
        store<U32>(value2, 0, value4);
        value32 = load<F64>(value1, 24);
        store<U64>(value1, 24, load<U64>(frame, 88));
        store<F64>(frame, 88, value32);
        word0 = owners420(value2);
    }
    value1 = frame + 304u;
    word0 = owners420(value1);
    store<U32>(frame, 80, 5u);
    word0 = newblock(24u);
    value2 = browserhooks495(word0, (frame + 136u));
    store<U32>(frame, 312, 0u);
    store<U64>(frame, 304, 0ull);
    store<U32>(frame, 88, value2);
    owners844((frame + 80u), value1);
    word1 = load<U32>(frame, 304);
    word2 = value1;
    value1 = load<U8>(frame, 315);
    value2 = S32(S8(value1)) < 0;
    word1 = value2 ? word1 : word2;
    word2 = load<U32>(frame, 308);
    word0 = indirect412(value24, word1, (value2 ? word2 : value1));
    value3 = indirect412(word0, 428143u, 1u);
    textview{frame, 304}.release();
    word0 = owners420((frame + 80u));
    value6 = load<U32>(frame, 124);
    if (value6) {
        value1 = 0u;
        value7 = load<U32>(frame, 116);
        value2 = load<U32>(frame, 112);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done226;
            value4 = value7 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done226:;
            ++value1;
            word0 = value1;
        } while (word0 != value6);
        freeblock(value2);
    }
    if (value8) {
        if (!value5) {
            do {
                value10 = owners420((value10 - 16u));
                word0 = value10;
            } while (word0 != value8);
        }
        freeblock(value8);
    }
    value8 = load<U32>(frame, 148);
    if (value8) {
        value1 = 0u;
        value10 = load<U32>(frame, 140);
        value2 = load<U32>(frame, 136);
        do {
            if (S32(U32(load<S8>((value1 + value2), 0u))) < 0) goto done232;
            value4 = value10 + (value1 << 5);
            word0 = owners420((value4 + 16u));
            textview{value4}.release();
        done232:;
            ++value1;
            word0 = value1;
        } while (word0 != value8);
        freeblock(value2);
    }
    ++value19;
    value36 = value36 + 1ull;
    if (value36 != 119ull) goto repeat5;
    textfromstreambuffer(5310068u, value18);
    store<U32>(frame, 224, 4598328u);
    store<U32>(frame, 160, 4598288u);
    store<U32>(value3, 0, 4598308u);
    store<U32>(value18, 0, 4597800u);
    textview{frame, 204}.release();
    word0 = indirect669(value18);
    actions685(value23);
    clientmem::popframe(frame, 336);
    goto done3;
done4:;
    abortapp();
    __builtin_trap();
done3:;
    store<U8>(5310080u, 0, 1u);
branch2:;
    word0 = load<U32>(5310068u, 0);
    word2 = S32(load<S8>(5310079u, 0)) < 0;
    return (word2 ? word0 : 5310068u);
}

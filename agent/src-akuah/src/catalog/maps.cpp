#include "functions.hpp"

// 原函式 464
U32 mapproperties(U32 input) {
    U32 value1 = 0, scratch2 = 0, scratch3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, scratch9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, scratch16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 frame = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    U32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    U32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    U32 value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0;
    U32 value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0, value54 = 0;
    U32 value55 = 0, value56 = 0, value57 = 0, value58 = 0, value59 = 0, value60 = 0;
    U32 value61 = 0, value62 = 0, value63 = 0, value64 = 0, value65 = 0, value66 = 0;
    U32 value67 = 0, word0, word1, word2, word3, word4;
    F32 value68 = 0, value69 = 0, value70 = 0, value71 = 0, value72 = 0, value73 = 0;
    F32 value74 = 0, value75 = 0, value76 = 0, value77 = 0, value78 = 0, value79 = 0;
    F32 value80 = 0, value81 = 0, value82 = 0, value83 = 0, value84 = 0, value85 = 0;
    F32 value86 = 0, value87 = 0, real1, real0, real2, real3;
    F32 minimum;
    U64 value88 = 0, value89 = 0, value90 = 0, value91 = 0, value92 = 0, value93 = 0;
    U64 value94 = 0, value95 = 0, value96 = 0, value97 = 0, value98 = 0, value99 = 0;
    U64 value100 = 0, value101 = 0, wide1, wide0, wide2;
    F64 value102 = 0, value103 = 0, value104 = 0, value105 = 0, value106 = 0, value107 = 0;
    F64 decimal0, decimal1;
    F64 magnitude;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(input, 8);
    if (value1) goto done2;
    value36 = load<U16>(input, 0);
    word0 = value36;
    if (word0 == 65535u) goto done2;
    value39 = load<U32>(input, 4);
    scratch9 = clientmem::pushframe(5648);
    value5 = value36 * 12u;
    value53 = value5 + 5328016u;
    word0 = value53;
    if (load<U32>(word0, 0) != value39) goto done4;
    value1 = load<U32>((value5 + 5328024u), 0u);
    if (value1) {
        scratch3 = clientmem::pushframe(16);
        value4 = load<U32>((value1 + 4u), 0u);
        store<U32>(scratch3, 12, value4);
    repeat7:;
        if (value4 == 4294967295u) {
            value1 = 0u;
            goto done8;
        }
        word1 = value4 + 1u;
        value4 = load<U32>(value1, 4);
        value7 = value4 == load<U32>(scratch3, 12);
        store<U32>(value1, 4, (value7 ? word1 : value4));
        if (!value7) {
            store<U32>(scratch3, 12, value4);
        }
        if (value7) goto done8;
        value4 = load<U32>(scratch3, 12);
        goto repeat7;
    done8:;
        clientmem::popframe(scratch3, 16);
        value27 = value1;
        if (value27) goto done5;
    }
    value27 = 0u;
    store<U32>(frame, 8, 0u);
    goto done4;
done5:;
    value1 = load<U32>((value5 + 5328020u), 0u);
    store<U32>(frame, 12, value27);
    store<U32>(frame, 8, value1);
    if (value1) goto done3;
done4:;
    if (!load<U8>(5328378u, 0)) {
        store<U32>(scratch9, 156, 7u);
        store<U32>(scratch9, 152, 399327u);
        store<U64>(scratch9, 128, load<U64>(scratch9, 152));
        value1 = recordwriters802((scratch9 + 128u));
        store<U8>(5328378u, 0, 1u);
        store<U16>(5328376u, 0, value1);
    }
    if (!load<U8>(5328382u, 0)) {
        store<U32>(scratch9, 148, 10u);
        store<U32>(scratch9, 144, 399324u);
        store<U64>(scratch9, 120, load<U64>(scratch9, 144));
        value1 = recordwriters802((scratch9 + 120u));
        store<U8>(5328382u, 0, 1u);
        store<U16>(5328380u, 0, value1);
    }
    if (value36 == U32(load<U16>(5328376u, 0))) {
        value15 = newblock(460u);
        store<U32>(value15, 0, 4556536u);
        store<U64>(value15, 4, 0ull);
        value19 = browserhooks1630((value15 + 12u), 30065170399ull);
        store<U8>(value15, 157, 0u);
        store<U16>(value15, 155, 3346u);
        store<U8>(value15, 151, 1u);
        store<U8>(value15, 145, 0u);
        store<U64>(value15, 136, 2199023256064ull);
        store<U64>(value15, 128, 270582939711ull);
        if (!load<U8>(5634064u, 0)) {
            indirect1629();
            store<U8>(5634064u, 0, 1u);
        }
        store<U32>(scratch9, 164, 5634052u);
        store<U32>(scratch9, 160, 1u);
        scratch3 = load<U32>(value15, 124);
        value5 = value15 + 116u;
        value1 = load<U32>(value5, 0);
        word0 = value1;
        if (!word0) {
            scratch3 = scratch3 + (value1 << 3);
            goto done21;
        }
        do {
            word0 = scratch3;
            value4 = value1 >> 1;
            scratch3 = scratch3 + (value4 << 3);
            value7 = load<U32>(scratch3, 0);
            scratch3 = value7 ? word0 : (scratch3 + 8u);
            value1 = value7 ? value4 : (value1 + (value4 ^ 4294967295u));
        } while (value1);
    done21:;
        owners1628(value5, scratch3, (scratch9 + 160u));
        value5 = load<U32>(value15, 132);
        value1 = load<U32>(value15, 128);
        scratch3 = value5 * value1;
        value4 = scratch3 << 2;
        scratch3 = U32((scratch3 & 1073741823u) != scratch3) ? 4294967295u : value4;
        word0 = newblock(scratch3);
        word0 = fillmemory(word0, 0u, scratch3);
        value4 = fillmemory(word0, 0u, value4);
        value90 = U64(value1) | (U64(value5) << (32ull & 63));
        value88 = U64(value39);
        if (!value5) goto done24;
        if (!value1) goto done24;
        value12 = value1 & 4294967294u;
        value11 = value1 & 1u;
        value7 = 0u;
        do {
            value8 = value1 * value7;
            scratch3 = 0u;
            if (value1 != 1u) {
                do {
                    word0 = value4 + ((scratch3 + value8) << 2);
                    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                    store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
                    word0 = value4 + (((scratch3 | 1u) + value8) << 2);
                    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                    store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
                    scratch3 = scratch3 + 2u;
                    word0 = scratch3;
                } while (word0 != value12);
            }
            if (value11) {
                word0 = value4 + ((scratch3 + value8) << 2);
                value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
            }
            ++value7;
            word0 = value7;
        } while (word0 != value5);
    done24:;
        value1 = scratch9 + 5600u;
        store<U32>(value1, 0, value4);
        scratch3 = scratch9 + 5608u;
        store<U16>(scratch3, 0, 1u);
        store<U32>(scratch9, 5604, 0u);
        store<U64>(scratch9, 40, load<U64>(value1, 0));
        store<U32>(scratch9, 48, load<U32>(scratch3, 0));
        store<U64>(scratch9, 5592, value90);
        store<U64>(scratch9, 32, value90);
        indirect1098(value19, (scratch9 + 32u));
        word0 = fillmemory((scratch9 + 5296u), 0u, 225u);
        store<U8>((scratch9 + 5415u), 0u, 1u);
        word0 = fillmemory((scratch9 + 5056u), 0u, 225u);
        scratch3 = (scratch9 + 4600u) | 1u;
    repeat29:;
        value1 = scratch3 + (value6 << 1);
        value4 = udiv((value6 & 255u), 15u);
        store<U8>(value1, 1, value4);
        store<U8>(value1, 0, ((value4 * 4294967281u) + value6));
        value1 = value6 | 1u;
        word0 = value1;
        if (word0 != 225u) {
            value4 = scratch3 + (value1 << 1);
            value5 = udiv((value1 & 255u), 15u);
            store<U8>(value4, 1, value5);
            store<U8>(value4, 0, ((value5 * 4294967281u) + value1));
            value6 = value6 + 2u;
            goto repeat29;
        }
        value4 = 225u;
        store<U8>(scratch9, 4600, 225u);
        do {
            value1 = value4 - 1u;
            value5 = scratch3 + (value1 << 1);
            value6 = U32(load<U8>(value5, 0));
            value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
            value4 = scratch3 + ((urem((U32((value88 >> (32ull & 63)))), value4)) << 1);
            store<U8>(value5, 0, U32(load<U8>(value4, 0)));
            store<U8>(value4, 0, value6);
            value6 = U32(load<U8>(value5, 1));
            store<U8>(value5, 1, U32(load<U8>(value4, 1)));
            store<U8>(value4, 1, value6);
            value4 = value1;
        } while (value4);
        goto done18;
    }
    if (value36 == U32(load<U16>(5328380u, 0))) {
        value15 = newblock(460u);
        store<U32>(value15, 0, 4556656u);
        store<U64>(value15, 4, 0ull);
        value19 = browserhooks1630((value15 + 12u), 42950072284ull);
        store<U8>(value15, 157, 0u);
        store<U16>(value15, 155, 3346u);
        store<U8>(value15, 151, 1u);
        store<U8>(value15, 145, 0u);
        store<U64>(value15, 136, 2199023256064ull);
        store<U64>(value15, 128, 98784247831ull);
        if (!load<U8>(5634064u, 0)) {
            indirect1629();
            store<U8>(5634064u, 0, 1u);
        }
        store<U32>(scratch9, 164, 5634052u);
        store<U32>(scratch9, 160, 1u);
        scratch3 = load<U32>(value15, 124);
        value5 = value15 + 116u;
        value1 = load<U32>(value5, 0);
        word0 = value1;
        if (!word0) {
            scratch3 = scratch3 + (value1 << 3);
            goto done35;
        }
        do {
            word0 = scratch3;
            value4 = value1 >> 1;
            scratch3 = scratch3 + (value4 << 3);
            value7 = load<U32>(scratch3, 0);
            scratch3 = value7 ? word0 : (scratch3 + 8u);
            value1 = value7 ? value4 : (value1 + (value4 ^ 4294967295u));
        } while (value1);
    done35:;
        owners1628(value5, scratch3, (scratch9 + 160u));
        value5 = load<U32>(value15, 132);
        value1 = load<U32>(value15, 128);
        scratch3 = value5 * value1;
        value4 = scratch3 << 2;
        scratch3 = U32((scratch3 & 1073741823u) != scratch3) ? 4294967295u : value4;
        word0 = newblock(scratch3);
        word0 = fillmemory(word0, 0u, scratch3);
        value4 = fillmemory(word0, 0u, value4);
        value90 = U64(value1) | (U64(value5) << (32ull & 63));
        value88 = U64(value39);
        if (!value5) goto done38;
        if (!value1) goto done38;
        value12 = value1 & 4294967294u;
        value11 = value1 & 1u;
        value7 = 0u;
        do {
            value8 = value1 * value7;
            scratch3 = 0u;
            if (value1 != 1u) {
                do {
                    word0 = value4 + ((scratch3 + value8) << 2);
                    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                    store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
                    word0 = value4 + (((scratch3 | 1u) + value8) << 2);
                    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                    store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
                    scratch3 = scratch3 + 2u;
                    word0 = scratch3;
                } while (word0 != value12);
            }
            if (value11) {
                word0 = value4 + ((scratch3 + value8) << 2);
                value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
                store<U32>(word0, 0, (load<U32>(((((U32((value88 >> (32ull & 63)))) & 3u) << 2) + 4556688u), 0u)));
            }
            ++value7;
            word0 = value7;
        } while (word0 != value5);
    done38:;
        value1 = scratch9 + 5600u;
        store<U32>(value1, 0, value4);
        scratch3 = scratch9 + 5608u;
        store<U16>(scratch3, 0, 1u);
        store<U32>(scratch9, 5604, 0u);
        store<U64>(scratch9, 96, load<U64>(value1, 0));
        store<U32>(scratch9, 104, load<U32>(scratch3, 0));
        store<U64>(scratch9, 5592, value90);
        store<U64>(scratch9, 88, value90);
        indirect1098(value19, (scratch9 + 88u));
        store<U8>((scratch9 + 5320u), 0u, 0u);
        store<U64>((scratch9 + 5312u), 0u, 0ull);
        store<U64>(scratch9, 5304, 0ull);
        store<U64>(scratch9, 5296, 0ull);
        store<U8>(scratch9, 5310, 1u);
        store<U8>((scratch9 + 5080u), 0u, 0u);
        store<U64>((scratch9 + 5072u), 0u, 0ull);
        store<U64>(scratch9, 5064, 0ull);
        store<U64>(scratch9, 5056, 0ull);
        scratch3 = (scratch9 + 4600u) | 1u;
    repeat43:;
        value1 = scratch3 + (value6 << 1);
        value4 = udiv((value6 & 255u), 5u);
        store<U8>(value1, 1, value4);
        store<U8>(value1, 0, ((value4 * 4294967291u) + value6));
        value1 = value6 | 1u;
        word0 = value1;
        if (word0 != 25u) {
            value4 = scratch3 + (value1 << 1);
            value5 = udiv((value1 & 255u), 5u);
            store<U8>(value4, 1, value5);
            store<U8>(value4, 0, ((value5 * 4294967291u) + value1));
            value6 = value6 + 2u;
            goto repeat43;
        }
        value4 = 25u;
        store<U8>(scratch9, 4600, 25u);
        do {
            value1 = value4 - 1u;
            value5 = scratch3 + (value1 << 1);
            value6 = U32(load<U8>(value5, 0));
            value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
            value4 = scratch3 + ((urem((U32((value88 >> (32ull & 63)))), value4)) << 1);
            store<U8>(value5, 0, U32(load<U8>(value4, 0)));
            store<U8>(value4, 0, value6);
            value6 = U32(load<U8>(value5, 1));
            store<U8>(value5, 1, U32(load<U8>(value4, 1)));
            store<U8>(value4, 1, value6);
            value4 = value1;
        } while (value4);
        goto done32;
    }
    value1 = load<U32>(((value36 << 2) + 4611024u), 0u);
    store<U32>(scratch9, 136, value1);
    store<U32>(scratch9, 140, textlength(value1));
    store<U64>(scratch9, 112, load<U64>(scratch9, 136));
    scratch2 = clientmem::pushframe(496);
    value1 = load<U32>(scratch9, 116);
    store<U32>(scratch2, 400, 0u);
    store<U64>(scratch2, 392, 0ull);
    scratch3 = scratch2 + 392u;
    reservetext(scratch3, (value1 + 9u));
    word0 = appendcstring(scratch3, 423546u);
    word1 = load<U32>(scratch9, 112);
    word0 = appendtextbytes(word0, word1, value1);
    value1 = appendcstring(word0, 387639u);
    scratch3 = load<U32>(value1, 0);
    word1 = value1;
    value1 = load<S8>(value1, 11);
    value5 = U32(S32(value1) < 0) ? scratch3 : word1;
    strings788(value5, (scratch2 + 360u), (scratch2 + 328u));
    value4 = load<U32>(scratch2, 360);
    if (!value4) goto branch49;
    value5 = load<U32>(scratch2, 328) - value4;
    if (S32(value1) < 0) {
        freeblock(scratch3);
    }
    store<U32>(scratch2, 288, 0u);
    store<U32>(scratch2, 280, 0u);
    store<U64>(scratch2, 272, 0ull);
    value1 = scratch2 + 288u;
    store<U32>(scratch2, 392, value1);
    scratch3 = scratch2 + 392u;
    recordwriters1625(scratch3, value4, (value4 + value5), (scratch2 + 272u));
    word1 = newblock(448u);
    wide2 = load<U64>(scratch9, 112);
    store<U32>(scratch2, 304, browserhooks1630(word1, wide2));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 388414u);
    value4 = scratch2 + 360u;
    indirect801(scratch3, value1, value4);
    word0 = load<U32>(scratch2, 304);
    store<U32>(word0, 116, load<U64>(scratch2, 392));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 6u);
    store<U32>(scratch2, 360, 370732u);
    indirect801(scratch3, value1, value4);
    word0 = load<U32>(scratch2, 304);
    store<U32>(word0, 120, load<U64>(scratch2, 392));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 9u);
    store<U32>(scratch2, 360, 388386u);
    indirect801(scratch3, value1, value4);
    word0 = load<U32>(scratch2, 304);
    store<U32>(word0, 124, load<U64>(scratch2, 392));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 10u);
    store<U32>(scratch2, 360, 370716u);
    indirect801(scratch3, value1, value4);
    word0 = load<U32>(scratch2, 304);
    store<U32>(word0, 128, load<U64>(scratch2, 392));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 10u);
    store<U32>(scratch2, 360, 375730u);
    store<U32>(scratch2, 256, value1);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    value5 = scratch2 + 256u;
    store<U32>(scratch2, 400, value5);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value5);
    store<U32>(scratch2, 328, scratch3);
    word0 = scratch2 + 328u;
    word1 = value4;
    value42 = load<U32>(4556768u, 0);
    word2 = value42;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done51;
    value1 = load<U32>(scratch2, 256);
    word0 = value1;
    if (!word0) goto done51;
    if (load<U32>(value1, 0) != 4u) goto done51;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done51;
    value7 = load<U32>(value1, 0);
    word0 = value7;
    scratch16 = load<U32>(value1, 4);
    word1 = scratch16;
    if (word0 == word1) goto done51;
    value88 = (U64((scratch2 + 392u))) | 4294967296ull;
    value8 = load<U32>(4557344u, 0);
    value11 = load<U32>(4432240u, 0);
repeat52:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 256, value7);
    if (!value7) goto done53;
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value11;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    value1 = load<U32>(scratch2, 256);
    word0 = value1;
    if (!word0) goto done53;
    if (load<U32>(value1, 0) != 3u) goto done53;
    scratch3 = load<U32>(value1, 8);
    word0 = scratch3;
    if (!word0) goto done53;
    value10 = load<U32>(scratch3, 4);
    word0 = value10;
    value1 = load<U8>(scratch3, 11);
    word1 = value1;
    value5 = S32((value1 << 24)) >> (24 & 31);
    word2 = value5;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 13u) {
        if (!comparetextbytes(scratch3, 380250u, 13u)) goto done56;
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
    }
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) == 7u;
    if (word0) goto done55;
    goto done54;
done56:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done58;
        case 1: goto done59;
        case 2: goto done63;
        case 3: goto done61;
        case 4: goto done60;
        case 5: goto done60;
        case 6: goto done62;
        default: goto done60;
    }
done63:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done58;
done62:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done58;
done61:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done58;
done60:;
    value1 = 1u;
    goto done58;
done59:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done58:;
    store<U8>(load<U32>(scratch2, 304), 132u, value1);
    goto done53;
done55:;
    if (!(!comparetextbytes(scratch3, 364666u, 7u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done54;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value11;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    value1 = load<U32>(scratch2, 256);
    word0 = value1;
    if (!word0) goto done53;
    if (load<U32>(value1, 0) != 3u) goto done53;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done53;
    value10 = 0u;
    word0 = load<U32>(value1, 4);
    scratch3 = load<U8>(value1, 11);
    word1 = scratch3;
    scratch3 = S32(S8(scratch3)) < 0;
    wide0 = (U64((scratch3 ? word0 : word1))) << (32ull & 63);
    word1 = load<U32>(value1, 0);
    value90 = wide0 | (U64((scratch3 ? word1 : value1)));
    value1 = U32(value90);
    scratch3 = load<U32>(scratch2, 304);
    switch (((U32((value90 >> (32ull & 63)))) - 3u)) {
        case 0: goto done68;
        case 1: goto done66;
        case 2: goto done69;
        case 3: goto done67;
        default: goto done65;
    }
done69:;
    store<U32>(scratch3, 84, (U32(!comparebytes(value1, 384368u, 5u)) << 1));
    goto done53;
done68:;
    word3 = comparebytes(value1, 385407u, 3u);
    store<U32>(scratch3, 84, (word3 ? 0u : 3u));
    goto done53;
done67:;
    store<U32>(scratch3, 84, (U32(!comparebytes(value1, 370138u, 6u)) << 2));
    goto done53;
done66:;
    if (!comparebytes(value1, 395079u, 4u)) goto done65;
    word2 = comparebytes(value1, 384462u, 4u);
    value10 = word2 ? 0u : 5u;
done65:;
    store<U32>(scratch3, 84, value10);
    goto done53;
done54:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 7u;
    if (word0) goto done70;
    if (!(!comparetextbytes(scratch3, 381223u, 7u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done70;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done72;
        case 1: goto done73;
        case 2: goto done77;
        case 3: goto done75;
        case 4: goto done74;
        case 5: goto done74;
        case 6: goto done76;
        default: goto done74;
    }
done77:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done72;
done76:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done72;
done75:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done72;
done74:;
    value1 = 1u;
    goto done72;
done73:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done72:;
    store<U8>(load<U32>(scratch2, 304), 133u, value1);
    goto done53;
done70:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 6u;
    if (word0) goto done78;
    if (!(!comparetextbytes(scratch3, 372458u, 6u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done78;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done80;
        case 1: goto done81;
        case 2: goto done85;
        case 3: goto done83;
        case 4: goto done82;
        case 5: goto done82;
        case 6: goto done84;
        default: goto done82;
    }
done85:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done80;
done84:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done80;
done83:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done80;
done82:;
    value1 = 1u;
    goto done80;
done81:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done80:;
    store<U8>(load<U32>(scratch2, 304), 140u, value1);
    goto done53;
done78:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 23u;
    if (word0) goto done86;
    if (!(!comparetextbytes(scratch3, 374384u, 23u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done86;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done88;
        case 1: goto done89;
        case 2: goto done93;
        case 3: goto done91;
        case 4: goto done90;
        case 5: goto done90;
        case 6: goto done92;
        default: goto done90;
    }
done93:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done88;
done92:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done88;
done91:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done88;
done90:;
    value1 = 1u;
    goto done88;
done89:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done88:;
    store<U8>(load<U32>(scratch2, 304), 141u, value1);
    goto done53;
done86:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 9u;
    if (word0) goto done94;
    if (!(!comparetextbytes(scratch3, 400666u, 9u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done94;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done96;
        case 1: goto done97;
        case 2: goto done101;
        case 3: goto done99;
        case 4: goto done98;
        case 5: goto done98;
        case 6: goto done100;
        default: goto done98;
    }
done101:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done96;
done100:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done96;
done99:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done96;
done98:;
    value1 = 1u;
    goto done96;
done97:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done96:;
    store<U8>(load<U32>(scratch2, 304), 142u, value1);
    goto done53;
done94:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 3u;
    if (word0) goto done102;
    if (!(!comparetextbytes(scratch3, 380630u, 3u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done102;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done104;
        case 1: goto done105;
        case 2: goto done109;
        case 3: goto done107;
        case 4: goto done106;
        case 5: goto done106;
        case 6: goto done108;
        default: goto done106;
    }
done109:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done104;
done108:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done104;
done107:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done104;
done106:;
    value1 = 1u;
    goto done104;
done105:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done104:;
    store<U8>(load<U32>(scratch2, 304), 135u, value1);
    goto done53;
done102:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 12u;
    if (word0) goto done110;
    if (!(!comparetextbytes(scratch3, 369593u, 12u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done110;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    scratch3 = load<U32>(scratch2, 256);
    word0 = scratch3;
    if (!word0) goto done53;
    value1 = 0u;
    switch (load<U32>(scratch3, 0)) {
        case 0: goto done112;
        case 1: goto done113;
        case 2: goto done117;
        case 3: goto done115;
        case 4: goto done114;
        case 5: goto done114;
        case 6: goto done116;
        default: goto done114;
    }
done117:;
    value1 = U32(load<F64>(scratch3, 8) != 0.0);
    goto done112;
done116:;
    value1 = U32(load<U64>(scratch3, 8) != 0ull);
    goto done112;
done115:;
    value1 = load<U32>(scratch3, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value1 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done112;
done114:;
    value1 = 1u;
    goto done112;
done113:;
    value1 = U32(U32(load<U8>(scratch3, 8)) != 0u);
done112:;
    store<U8>(load<U32>(scratch2, 304), 134u, value1);
    goto done53;
done110:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 13u;
    if (word0) goto done118;
    if (!(!comparetextbytes(scratch3, 369606u, 13u))) {
        value10 = load<U32>(scratch3, 4);
        value1 = load<U8>(scratch3, 11);
        value5 = value1;
        word0 = value5;
        goto done118;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 256, value7);
    store<U8>(scratch2, 312, 0u);
    value1 = scratch2 + 312u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 256u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value11;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 312)) goto done53;
    value1 = load<U32>(scratch2, 256);
    word0 = value1;
    if (!word0) goto done53;
    if (load<U32>(value1, 0) != 3u) goto done53;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done53;
    scratch3 = U32(load<U8>(value1, 11));
    value4 = load<U32>(value1, 4);
    value5 = load<U32>(value1, 0);
    store<U32>(scratch2, 392, (scratch2 + 304u));
    word1 = value1;
    value1 = S32(S8(scratch3)) < 0;
    value5 = value1 ? value5 : word1;
    value6 = stackptr + 4294967232u;
    stackptr = value6;
    scratch3 = value1 ? value4 : scratch3;
    word0 = scratch3;
    if (!word0) goto done120;
    do {
        if (S32(scratch3) <= 0) goto done123;
        value12 = scratch3 + value5;
        value10 = U32(load<U8>(425353u, 0));
        value1 = scratch3;
        value4 = value5;
        do {
            if (!value1) goto done123;
            value1 = recordreaders492(value4, value10, value1);
            word0 = value1;
            if (!word0) goto done123;
            if (!comparebytes(value1, 425353u, 1u)) goto branch125;
            value4 = value1 + 1u;
            value1 = value12 - value4;
            word0 = value1;
        } while (S32(word0) > 0);
        goto done123;
    branch125:;
        if (value1 == value12) goto done123;
        value10 = value1 - value5;
        word0 = value10;
        if (!(word0 != 4294967295u)) {
        done123:;
            store<U32>(value6, 16, scratch3);
            store<U32>(value6, 20, value5);
            value1 = value6 + 32u;
            word0 = recordwriters440(value1, 32u, 377599u, (value6 + 16u));
            browserhooks2573((value6 + 24u), value1, textlength(value1));
            if (!load<U8>(value6, 24)) goto done120;
            word0 = load<U32>(scratch2, 392);
            value4 = load<U32>(word0, 0);
            value1 = load<U32>(value4, 156);
            word0 = value1;
            value5 = load<U32>(value4, 152);
            value12 = value5 + 1u;
            word1 = value12;
            if (word0 >= word1) {
                scratch3 = load<U32>(value4, 160);
                goto done126;
            }
            scratch3 = value1 ? (value1 << 1) : 32u;
            do {
                value1 = scratch3;
                scratch3 = value1 << 1;
            } while (value1 < value12);
            value10 = load<U32>(value4, 160);
            scratch3 = allocblock(scratch3);
            value17 = copymemory(scratch3, value10, (value5 << 1));
            freeblock(value10);
            store<U32>(value4, 160, value17);
            store<U32>(value4, 156, value1);
        done126:;
            store<U16>((scratch3 + (value5 << 1)), 0u, U32(load<U16>(value6, 24)));
            store<U32>(value4, 152, value12);
            goto done120;
        }
        store<U32>(value6, 4, value5);
        store<U32>(value6, 0, U32(U32(scratch3 < value10) ? scratch3 : value10));
        value1 = value6 + 32u;
        word0 = recordwriters440(value1, 32u, 377599u, value6);
        browserhooks2573((value6 + 24u), value1, textlength(value1));
        if (load<U8>(value6, 24)) {
            word0 = load<U32>(scratch2, 392);
            value12 = load<U32>(word0, 0);
            value1 = load<U32>(value12, 156);
            word0 = value1;
            value17 = load<U32>(value12, 152);
            value14 = value17 + 1u;
            word1 = value14;
            if (word0 >= word1) {
                value1 = load<U32>(value12, 160);
                goto done130;
            }
            value1 = value1 ? (value1 << 1) : 32u;
            do {
                value4 = value1;
                value1 = value4 << 1;
            } while (value4 < value14);
            value19 = load<U32>(value12, 160);
            value1 = allocblock(value1);
            value21 = copymemory(value1, value19, (value17 << 1));
            freeblock(value19);
            store<U32>(value12, 160, value21);
            store<U32>(value12, 156, value4);
        done130:;
            store<U16>((value1 + (value17 << 1)), 0u, U32(load<U16>(value6, 24)));
            store<U32>(value12, 152, value14);
        }
        value1 = value10 + 1u;
        value5 = value5 + value1;
        scratch3 = scratch3 - value1;
    } while (scratch3);
done120:;
    clientmem::popframe(value6, 64);
    goto done53;
done118:;
    word0 = U32(U32(S32(S8(value5)) < 0) ? value10 : value1) != 15u;
    if (word0) goto done133;
    if (comparetextbytes(scratch3, 372753u, 15u)) goto done133;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    indirect1097((scratch2 + 360u), value7, value88);
    if (!load<U8>(scratch2, 361)) goto done53;
    word0 = load<U32>(scratch2, 304);
    store<U8>(word0, 136, U32(load<U8>(scratch2, 360)));
    goto done53;
done133:;
    if (!(!textequalscstring(scratch3, 374622u))) {
        store<U8>(scratch2, 400, 0u);
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        indirect1097((scratch2 + 360u), value7, value88);
        if (!load<U8>(scratch2, 361)) goto done53;
        word0 = load<U32>(scratch2, 304);
        store<U8>(word0, 137, U32(load<U8>(scratch2, 360)));
        goto done53;
    }
    if (!(!textequalscstring(scratch3, 374675u))) {
        store<U8>(scratch2, 400, 0u);
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        indirect1097((scratch2 + 360u), value7, value88);
        if (!load<U8>(scratch2, 361)) goto done53;
        word0 = load<U32>(scratch2, 304);
        store<U8>(word0, 138, U32(load<U8>(scratch2, 360)));
        goto done53;
    }
    if (!textequalscstring(scratch3, 374328u)) goto done53;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    indirect1623((scratch2 + 360u), value7, (scratch2 + 392u));
    if (!load<U8>(scratch2, 364)) goto done53;
    word0 = load<U32>(scratch2, 304);
    value1 = load<U32>(scratch2, 360);
    store<U32>(word0, 148, U32(U32(S32(value1) > 1) ? value1 : 1u));
done53:;
    value7 = value7 + 16u;
    word0 = value7;
    if (word0 != scratch16) goto repeat52;
done51:;
    value1 = load<U32>(scratch2, 304);
    if (!load<U8>(5634064u, 0)) {
        indirect1629();
        store<U8>(5634064u, 0, 1u);
    }
    store<U32>(scratch2, 396, 5634052u);
    store<U32>(scratch2, 392, 1u);
    value7 = load<U32>(value1, 112);
    scratch3 = value1 + 104u;
    value8 = load<U32>(value1, 104);
    word0 = value8;
    if (!word0) {
        value7 = value7 + (value8 << 3);
        goto done137;
    }
    do {
        value1 = value8 >> 1;
        value4 = value7 + (value1 << 3);
        word1 = value4;
        value4 = load<U32>(value4, 0);
        value7 = value4 ? value7 : (word1 + 8u);
        value8 = value4 ? value1 : (value8 + (value1 ^ 4294967295u));
    } while (value8);
done137:;
    value1 = scratch2 + 392u;
    owners1628(scratch3, value7, value1);
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 6u);
    store<U32>(scratch2, 360, 373189u);
    store<U32>(scratch2, 256, (scratch2 + 288u));
    store<U8>(scratch2, 312, 0u);
    scratch3 = scratch2 + 312u;
    store<U32>(scratch2, 404, scratch3);
    value4 = scratch2 + 256u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, scratch3);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 328, value1);
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value42;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(scratch2, 256);
    value1 = load<U32>(word0, 8);
    value28 = load<U32>(value1, 0);
    word0 = value28;
    value54 = load<U32>(value1, 4);
    word1 = value54;
    if (word0 == word1) goto done48;
    value88 = (U64((scratch2 + 392u))) | 4294967296ull;
    value91 = (U64((scratch2 + 360u))) | 4294967296ull;
    value96 = (U64((scratch2 + 200u))) | 4294967296ull;
    value97 = load<U64>(4557376u, 0);
    value98 = load<U64>(4553832u, 0);
    value99 = load<U64>(4519616u, 0);
    value100 = load<U64>(4519600u, 0);
    value43 = load<U32>(4557344u, 0);
    value44 = load<U32>(4557352u, 0);
    value55 = load<U32>(4557384u, 0);
    value56 = load<U32>(4557336u, 0);
    value94 = load<U64>(4432240u, 0);
    value23 = U32(value94);
    value95 = load<U64>(4556768u, 0);
    value35 = U32(value95);
    value90 = load<U64>(4557392u, 0);
    value26 = U32(value90);
repeat140:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 394846u);
    store<U32>(scratch2, 256, value28);
    if (value28) {
        value7 = 0u;
        store<U8>(scratch2, 312, 0u);
        value1 = scratch2 + 312u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 256u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 328, (scratch2 + 392u));
        word0 = scratch2 + 328u;
        word1 = scratch2 + 360u;
        word2 = value23;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 312)) goto done144;
        value1 = load<U32>(scratch2, 256);
        word0 = value1;
        if (!word0) goto done144;
        if (load<U32>(value1, 0) != 3u) goto done144;
        value7 = load<U32>(value1, 8);
    done144:;
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 4u);
        store<U32>(scratch2, 360, 395326u);
        store<U32>(scratch2, 256, value28);
        store<U8>(scratch2, 312, 0u);
        value1 = scratch2 + 312u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 256u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 328, (scratch2 + 392u));
        word0 = scratch2 + 328u;
        word1 = scratch2 + 360u;
        word2 = value23;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 312)) goto done142;
        value1 = load<U32>(scratch2, 256);
        word0 = value1;
        if (!word0) goto done142;
        if (load<U32>(value1, 0) != 3u) goto done142;
        value1 = load<U32>(value1, 8);
        word0 = value1;
        if (!word0) goto done142;
        word0 = load<U32>(value1, 4);
        scratch3 = load<U8>(value1, 11);
        word0 = U32(U32(S32(S8(scratch3)) < 0) ? word0 : scratch3) != 9u;
        if (word0) goto done142;
        if (comparetextbytes(value1, 375741u, 9u)) goto done142;
        value1 = load<U32>(scratch2, 304);
        store<U32>(value1, 100, load<U32>(value1, 88));
        goto done141;
    }
    value7 = 0u;
done142:;
    value6 = load<U32>(value7, 4);
    word0 = value6;
    value8 = load<U8>(value7, 11);
    word1 = value8;
    value4 = S32((value8 << 24)) >> (24 & 31);
    word2 = value4;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) != 9u) goto done145;
    if (!(!comparetextbytes(value7, 378548u, 9u))) {
        value6 = load<U32>(value7, 4);
        value8 = load<U8>(value7, 11);
        value4 = value8;
        word0 = value4;
        goto done145;
    }
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 388414u);
    value1 = scratch2 + 392u;
    indirect801((scratch2 + 360u), value28, value1);
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 6u);
    store<U32>(scratch2, 392, 370732u);
    indirect801((scratch2 + 328u), value28, value1);
    value89 = load<U64>(scratch2, 328);
    value92 = load<U64>(scratch2, 360);
    value31 = U32(value89) * U32(value92);
    value45 = value31 << 2;
    scratch3 = U32((value31 & 1073741823u) != value31) ? 4294967295u : value45;
    word0 = newblock(scratch3);
    word0 = fillmemory(word0, 0u, scratch3);
    value33 = fillmemory(word0, 0u, value45);
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 10u);
    store<U32>(scratch2, 256, 375730u);
    store<U32>(scratch2, 240, value28);
    store<U8>(scratch2, 200, 0u);
    scratch3 = scratch2 + 200u;
    store<U32>(scratch2, 404, scratch3);
    value4 = scratch2 + 240u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, scratch3);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 312, value1);
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value35;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done149;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done149;
    if (!(load<U32>(value1, 0) == 4u)) {
    done149:;
        value34 = 1u;
        goto done147;
    }
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) {
        value34 = 1u;
        goto done147;
    }
    value34 = 1u;
    value8 = load<U32>(value1, 0);
    word0 = value8;
    scratch3 = load<U32>(value1, 4);
    word1 = scratch3;
    if (word0 == word1) goto done147;
repeat151:;
    value7 = 0u;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 4u);
    store<U32>(scratch2, 256, 395326u);
    store<U32>(scratch2, 240, value8);
    if (!value8) goto done152;
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 240u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done152;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done152;
    if (load<U32>(value1, 0) != 3u) goto done152;
    value7 = load<U32>(value1, 8);
done152:;
    value4 = load<U32>(value7, 4);
    word0 = value4;
    value6 = load<U8>(value7, 11);
    word1 = value6;
    value1 = S32((value6 << 24)) >> (24 & 31);
    word2 = value1;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 10u) {
        if (!comparetextbytes(value7, 374422u, 10u)) goto done161;
        value4 = load<U32>(value7, 4);
        value6 = load<U8>(value7, 11);
        value1 = value6;
        word0 = value1;
    }
    word0 = U32(U32(S32(S8(value1)) < 0) ? value4 : value6) != 24u;
    if (word0) goto done153;
    if (comparetextbytes(value7, 374408u, 24u)) goto done153;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 5u);
    store<U32>(scratch2, 256, 393970u);
    store<U32>(scratch2, 240, value8);
    if (!value8) goto done155;
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 240u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value43;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done155;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done155;
    value7 = 0u;
    switch (load<U32>(value1, 0)) {
        case 0: goto done154;
        case 1: goto done160;
        case 2: goto done159;
        case 3: goto done157;
        case 4: goto done156;
        case 5: goto done156;
        case 6: goto done158;
        default: goto done156;
    }
done161:;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 5u);
    store<U32>(scratch2, 256, 393970u);
    store<U32>(scratch2, 240, value8);
    if (!value8) goto done164;
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 240u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value43;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done164;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done164;
    value7 = 0u;
    switch (load<U32>(value1, 0)) {
        case 0: goto done163;
        case 1: goto done168;
        case 2: goto done167;
        case 3: goto done165;
        case 4: goto done164;
        case 5: goto done164;
        case 6: goto done166;
        default: goto done164;
    }
done168:;
    value7 = U32(U32(load<U8>(value1, 8)) != 0u);
    goto done163;
done167:;
    value7 = U32(load<F64>(value1, 8) != 0.0);
    goto done163;
done166:;
    value7 = U32(load<U64>(value1, 8) != 0ull);
    goto done163;
done165:;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value7 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done163;
done164:;
    value7 = 1u;
done163:;
    value34 = (value34 & 4294967040u) | value7;
    goto done153;
done160:;
    value7 = U32(U32(load<U8>(value1, 8)) != 0u);
    goto done154;
done159:;
    value7 = U32(load<F64>(value1, 8) != 0.0);
    goto done154;
done158:;
    value7 = U32(load<U64>(value1, 8) != 0ull);
    goto done154;
done157:;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    value7 = U32(U32(U32(S32(S8(value1)) < 0) ? word0 : value1) != 0u);
    goto done154;
done156:;
    value7 = 1u;
    goto done154;
done155:;
    value7 = 0u;
done154:;
    value34 = (value34 & 255u) | (value7 << 8);
done153:;
    value8 = value8 + 16u;
    word0 = value8;
    if (word0 != scratch3) goto repeat151;
done147:;
    value7 = 0u;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 11u);
    store<U32>(scratch2, 256, 383369u);
    store<U32>(scratch2, 240, value28);
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 240u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done169;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done169;
    if (load<U32>(value1, 0) != 3u) goto done169;
    value7 = load<U32>(value1, 8);
done169:;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 8u);
    store<U32>(scratch2, 256, 392508u);
    store<U32>(scratch2, 240, value28);
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 240u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done179;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done179;
    if (load<U32>(value1, 0) != 3u) goto done179;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done179;
    word0 = load<U32>(value1, 4);
    scratch3 = load<U8>(value1, 11);
    word0 = U32(U32(S32(S8(scratch3)) < 0) ? word0 : scratch3) != 3u;
    if (word0) goto done178;
    if (comparetextbytes(value1, 365547u, 3u)) goto done178;
done179:;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 4u);
    store<U32>(scratch2, 256, 402015u);
    store<U32>(scratch2, 240, value28);
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 240u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value35;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done174;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done174;
    if (load<U32>(value1, 0) != 4u) goto done174;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done174;
    value7 = load<U32>(value1, 0);
    word0 = value7;
    value1 = load<U32>(value1, 4);
    word1 = value1;
    if (word0 == word1) goto done172;
    value8 = 0u;
    if (!value31) goto done172;
    do {
        if (load<U32>(value7, 0) != 6u) goto done177;
        store<U32>((value33 + (value8 << 2)), 0u, load<U64>(value7, 8));
        value7 = value7 + 16u;
        word0 = value7;
        if (word0 == value1) goto done172;
        ++value8;
        word0 = value8;
    } while (word0 < value31);
    goto done172;
done178:;
    store<U8>(scratch2, 264, 0u);
    store<U32>(scratch2, 260, 4u);
    store<U32>(scratch2, 256, 402015u);
    store<U32>(scratch2, 240, value28);
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 240u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 312, (scratch2 + 392u));
    word0 = scratch2 + 312u;
    word1 = scratch2 + 256u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 200)) goto done175;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done175;
    if (load<U32>(value1, 0) != 3u) goto done175;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done175;
    scratch3 = 0u;
    word1 = load<U32>(value1, 0);
    value4 = load<U8>(value1, 11);
    value5 = S32(S8(value4)) < 0;
    word2 = load<U32>(value1, 4);
    owners1083((scratch2 + 392u), (value5 ? word1 : value1), (value5 ? word2 : value4));
    value21 = load<U32>(scratch2, 404);
    value6 = load<U32>(scratch2, 396);
    store<U8>(scratch2, 268, 0u);
    store<U8>(scratch2, 256, 0u);
    if (!value7) {
        value8 = value21;
        goto done173;
    }
    value1 = load<U32>(value7, 4);
    word0 = value1;
    value8 = load<U8>(value7, 11);
    word1 = value8;
    value4 = S32((value8 << 24)) >> (24 & 31);
    word2 = value4;
    if (U32(S32(word2) < 0) ? word0 : word1) {
        word0 = value1;
        goto done183;
    }
    if (!comparetextbytes(value7, 4601969u, 0u)) {
        value8 = value21;
        goto done173;
    }
    value8 = load<U8>(value7, 11);
    value4 = value8;
    word0 = value4;
    word0 = load<U32>(value7, 4);
done183:;
    word0 = U32(U32(S32(S8(value4)) < 0) ? word0 : value8) == 4u;
    if (!(!word0)) {
        if (!comparetextbytes(value7, 381121u, 4u)) goto done182;
        value4 = U32(load<U8>(value7, 11));
    }
    word1 = load<U32>(value7, 0);
    store<U32>(scratch2, 48, U32(U32(S32(S8(value4)) < 0) ? word1 : value7));
    browserhooks436(377838u, (scratch2 + 48u));
    __builtin_trap();
done182:;
    store<U32>(scratch2, 248, 0u);
    store<U64>(scratch2, 240, 0ull);
    store<U32>(scratch2, 428, 619u);
    store<U32>(scratch2, 432, 0u);
    store<U32>(scratch2, 424, 620u);
    store<U32>(scratch2, 416, 0u);
    store<U64>(scratch2, 392, 0ull);
    value1 = owners2585(0u, 1u, 7120u);
    word0 = value1;
    if (!word0) goto done177;
    store<U32>(scratch2, 420, value1);
    store<U32>(value1, 56, 0u);
    store<U32>(value1, 4, 16180u);
    store<U32>(value1, 0, (scratch2 + 392u));
    if (!(load<U32>(scratch2, 424))) {
        word0 = load<U32>(scratch2, 432);
        word1 = value1;
        word2 = load<U32>(scratch2, 428);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U32>(scratch2, 420, 0u);
    done177:;
        abortapp();
        __builtin_trap();
    }
    store<U64>(value1, 48, 0ull);
    store<U64>(value1, 40, 15ull);
    store<U32>(value1, 12, 7u);
    store<U32>(value1, 32, 0u);
    store<U32>(scratch2, 440, 1u);
    store<U32>(scratch2, 400, 0u);
    store<U64>(scratch2, 412, 0ull);
    scratch3 = value1 + 1332u;
    store<U32>(value1, 112, scratch3);
    store<U64>(value1, 60, 0ull);
    store<U32>(value1, 36, 0u);
    store<U32>(value1, 24, 32768u);
    store<U32>(value1, 16, 0u);
    store<U64>(value1, 4, 16180ull);
    store<U32>(value1, 84, scratch3);
    store<U64>(value1, 7108, 18446744069414584321ull);
    store<U32>(value1, 80, scratch3);
    store<U32>(scratch2, 392, value21);
    if (value6 > 1000000000u) goto done186;
    value29 = value6 << 1;
    word0 = value29;
    if (word0 >= 1000000001u) goto done186;
    store<U32>(scratch2, 396, value6);
    value37 = 0u;
repeat187:;
    value1 = value29 + value37;
    word0 = value1;
    if (!(word0 < 1000000001u)) goto branch188;
    scratch3 = scratch2 + 240u;
    resizetextzeroed(scratch3, value1);
    store<U32>(scratch2, 408, value29);
    word1 = load<U32>(scratch2, 240);
    word3 = S32(load<S8>(scratch2, 251)) < 0;
    value1 = word3 ? word1 : scratch3;
    value8 = value1 + value37;
    store<U32>(scratch2, 404, value8);
    if (!load<U32>(scratch2, 424)) goto done170;
    if (!load<U32>(scratch2, 428)) goto done170;
    value13 = load<U32>(scratch2, 420);
    word0 = value13;
    if (!word0) goto done170;
    if (load<U32>(value13, 0) != (scratch2 + 392u)) goto done170;
    value6 = load<U32>(value13, 4);
    word0 = value6;
    if ((word0 - 16212u) < 4294967264u) goto done170;
    if (!value1) goto done170;
    value1 = load<U32>(scratch2, 392);
    word0 = value1;
    if (!word0) {
        if (load<U32>(scratch2, 396)) goto done170;
    }
    value18 = value13 + 4u;
    if (value6 == 16191u) {
        store<U32>(value18, 0, 16192u);
        value6 = 16192u;
    }
    value57 = value13 + 92u;
    value46 = value13 + 756u;
    value47 = value13 + 116u;
    value49 = value13 + 88u;
    value48 = value13 + 112u;
    value40 = value13 + 1332u;
    value22 = value13 + 64u;
    scratch3 = load<U32>(value13, 64);
    value10 = load<U32>(value13, 60);
    value7 = 0u;
    value58 = load<U32>(scratch2, 396);
    value4 = value58;
    word0 = value4;
    value17 = value29;
    value19 = value17;
    word0 = value19;
repeat191:;
    value12 = 4294967293u;
    value5 = 1u;
    switch ((value6 - 16180u)) {
        case 0: goto done258;
        case 1: goto done259;
        case 2: goto done255;
        case 3: goto done252;
        case 4: goto done249;
        case 5: goto done266;
        case 6: goto done267;
        case 7: goto done268;
        case 8: goto done269;
        case 9: goto done260;
        case 10: goto done237;
        case 11: goto done236;
        case 12: goto done236;
        case 13: goto done235;
        case 14: goto done234;
        case 15: goto done233;
        case 16: goto done261;
        case 17: goto done230;
        case 18: goto done263;
        case 19: goto done219;
        case 20: goto done218;
        case 21: goto done264;
        case 22: goto done212;
        case 23: goto done265;
        case 24: goto done210;
        case 25: goto done228;
        case 26: goto done227;
        case 27: goto done262;
        case 28: goto done195;
        case 29: goto done196;
        default: goto done170;
    }
done269:;
    value12 = load<U32>(value13, 20);
    goto done240;
done268:;
    value12 = load<U32>(value13, 20);
    goto done241;
done267:;
    value12 = load<U32>(value13, 20);
    goto done242;
done266:;
    value12 = load<U32>(value13, 20);
    goto done243;
done265:;
    value12 = load<U32>(value13, 76);
    goto done211;
done264:;
    value12 = load<U32>(value13, 76);
    goto done213;
done263:;
    value12 = load<U32>(value13, 108);
    goto done220;
done262:;
    value6 = load<U32>(value13, 12);
    goto done222;
done261:;
    if (scratch3 >= 14u) goto done231;
    if (!value4) goto done198;
    value5 = scratch3 + 8u;
    value6 = value1 + 1u;
    value12 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 <= 5u) goto done232;
    value1 = value6;
    value4 = value12;
    scratch3 = value5;
    goto done231;
done260:;
    if (scratch3 >= 32u) goto done238;
    if (!value4) goto done198;
    value5 = value1 + 1u;
    value6 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 <= 23u) goto done239;
    value1 = value5;
    value4 = value6;
    goto done238;
done259:;
    if (scratch3 >= 16u) goto done256;
    if (!value4) goto done198;
    value5 = scratch3 + 8u;
    value6 = value1 + 1u;
    value12 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (!(scratch3 <= 7u)) {
        value1 = value6;
        value4 = value12;
        scratch3 = value5;
        goto done256;
    done258:;
        value11 = load<U32>(value13, 12);
        word0 = value11;
        if (!word0) goto done226;
        if (scratch3 >= 16u) goto done270;
        if (!value4) goto done198;
        value5 = scratch3 + 8u;
        value6 = value1 + 1u;
        value12 = value4 - 1u;
        value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
        if (scratch3 > 7u) {
            value1 = value6;
            value4 = value12;
            scratch3 = value5;
            goto done270;
        }
        if (!value12) {
            value1 = value6;
            scratch3 = value5;
            word0 = 0u;
            goto done197;
        }
        scratch3 = scratch3 + 16u;
        value4 = value4 - 2u;
        value10 = (U32(load<U8>(value1, 1)) << (value5 & 31)) + value10;
        value1 = value1 + 2u;
    done270:;
        if (!(value11 & 2u)) goto done273;
        if (value10 != 35615u) goto done273;
        if (!load<U32>(value13, 40)) {
            store<U32>(value13, 40, 15u);
        }
        value10 = 0u;
        store<U32>(value13, 28, 0u);
        store<U16>(scratch2, 312, 35615u);
        store<U32>(value13, 28, (recordreaders767(0u, (scratch2 + 312u), 2u)));
        store<U32>(value18, 0, 16181u);
        scratch3 = 0u;
        value6 = load<U32>(value18, 0);
        goto repeat191;
    done273:;
        store<U32>(value13, 20, 0u);
        value5 = load<U32>(value13, 36);
        if (value5) {
            store<U32>(value5, 48, 4294967295u);
        }
        if (value11 & 1u) {
            if (!(urem((((value10 << 8) & 65280u) + (value10 >> 8)), 31u))) goto done276;
        }
        store<U32>(scratch2, 416, 386535u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    done276:;
        if ((value10 & 15u) != 8u) {
            store<U32>(scratch2, 416, 398780u);
            store<U32>(value18, 0, 16209u);
            value6 = load<U32>(value18, 0);
            goto repeat191;
        }
        value5 = value10 >> 4;
        value12 = value5 & 15u;
        value6 = value12 + 8u;
        word0 = value12 <= 7u;
        value11 = load<U32>(value13, 40);
        if (value11) {
            word1 = value11;
            goto done279;
        }
        store<U32>(value13, 40, value6);
        word1 = value6;
    done279:;
        if (!U32(word0 & U32(word1 >= value6))) {
            scratch3 = scratch3 - 4u;
            store<U32>(scratch2, 416, 393373u);
            store<U32>(value18, 0, 16209u);
            value10 = value5;
            value6 = load<U32>(value18, 0);
            goto repeat191;
        }
        store<U32>(value13, 28, 1u);
        store<U32>(value13, 24, (256u << (value12 & 31)));
        store<U32>(scratch2, 440, 1u);
        store<U32>(value13, 4, ((value10 & 8192u) ? 16189u : 16191u));
        value10 = 0u;
        scratch3 = 0u;
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    if (!value12) {
        value1 = value6;
        scratch3 = value5;
        word0 = 0u;
        goto done197;
    }
    scratch3 = scratch3 + 16u;
    value4 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value5 & 31)) + value10;
    value1 = value1 + 2u;
done256:;
    store<U32>(value13, 20, value10);
    if ((value10 & 255u) != 8u) {
        store<U32>(scratch2, 416, 398780u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    if (value10 & 57344u) {
        store<U32>(scratch2, 416, 371080u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    scratch3 = load<U32>(value13, 36);
    if (scratch3) {
        store<U32>(scratch3, 0, ((value10 >> 8) & 1u));
    }
    if (!(value10 & 512u)) goto done285;
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done285;
    store<U16>(scratch2, 312, value10);
    word1 = load<U32>(value13, 28);
    store<U32>(value13, 28, (recordreaders767(word1, (scratch2 + 312u), 2u)));
done285:;
    store<U32>(value18, 0, 16182u);
    scratch3 = 0u;
    value10 = 0u;
    goto done254;
done255:;
    if (scratch3 > 31u) goto done253;
done254:;
    if (!value4) goto done198;
    value5 = value1 + 1u;
    value6 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 23u) {
        value1 = value5;
        value4 = value6;
        goto done253;
    }
    value12 = scratch3 + 8u;
    if (!value6) {
        value1 = value5;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value5 = value1 + 2u;
    value6 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value12 & 31)) + value10;
    if (scratch3 > 15u) {
        value1 = value5;
        value4 = value6;
        goto done253;
    }
    value12 = scratch3 + 16u;
    if (!value6) {
        value1 = value5;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value5 = value1 + 3u;
    value6 = value4 - 3u;
    value10 = (U32(load<U8>(value1, 2)) << (value12 & 31)) + value10;
    if (scratch3 > 7u) {
        value1 = value5;
        value4 = value6;
        goto done253;
    }
    scratch3 = scratch3 + 24u;
    if (!value6) {
        value1 = value5;
        goto done198;
    }
    value4 = value4 - 4u;
    value10 = (U32(load<U8>(value1, 3)) << (scratch3 & 31)) + value10;
    value1 = value1 + 4u;
done253:;
    scratch3 = load<U32>(value13, 36);
    if (scratch3) {
        store<U32>(scratch3, 4, value10);
    }
    if (!(U32(load<U8>(value13, 21)) & 2u)) goto done293;
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done293;
    store<U32>(scratch2, 312, value10);
    word1 = load<U32>(value13, 28);
    store<U32>(value13, 28, (recordreaders767(word1, (scratch2 + 312u), 4u)));
done293:;
    store<U32>(value18, 0, 16183u);
    scratch3 = 0u;
    value10 = 0u;
    goto done251;
done252:;
    if (scratch3 > 15u) goto done250;
done251:;
    if (!value4) goto done198;
    value5 = value1 + 1u;
    value6 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 7u) {
        value1 = value5;
        value4 = value6;
        goto done250;
    }
    scratch3 = scratch3 + 8u;
    if (!value6) {
        value1 = value5;
        goto done198;
    }
    value4 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (scratch3 & 31)) + value10;
    value1 = value1 + 2u;
done250:;
    value6 = load<U32>(value13, 36);
    if (value6) {
        store<U32>(value6, 12, (value10 >> 8));
        store<U32>(value6, 8, (value10 & 255u));
    }
    value12 = load<U32>(value13, 20);
    word0 = value12;
    if (!(word0 & 512u)) goto done297;
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done297;
    store<U16>(scratch2, 312, value10);
    word1 = load<U32>(value13, 28);
    store<U32>(value13, 28, (recordreaders767(word1, (scratch2 + 312u), 2u)));
done297:;
    store<U32>(value18, 0, 16184u);
    scratch3 = 0u;
    value10 = 0u;
    value5 = 0u;
    word0 = value5;
    if (value12 & 1024u) {
        goto done246;
    done249:;
        value12 = load<U32>(value13, 20);
        word0 = value12;
        if ((word0 & 1024u)) goto done247;
        value6 = load<U32>(value13, 36);
        word0 = scratch3;
    }
    scratch3 = word0;
    if (value6) {
        store<U32>(value6, 16, 0u);
    }
    goto done244;
done247:;
    value5 = value10;
    if (scratch3 > 15u) goto done245;
done246:;
    if (!value4) {
        value10 = value5;
        word0 = 0u;
        goto done197;
    }
    value6 = value1 + 1u;
    value11 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value5;
    if (scratch3 > 7u) {
        value1 = value6;
        value4 = value11;
        goto done245;
    }
    scratch3 = scratch3 + 8u;
    if (!value11) {
        value1 = value6;
        goto done198;
    }
    value4 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (scratch3 & 31)) + value10;
    value1 = value1 + 2u;
done245:;
    store<U32>(value13, 68, value10);
    scratch3 = load<U32>(value13, 36);
    if (scratch3) {
        store<U32>(scratch3, 20, value10);
    }
    scratch3 = 0u;
    if (!(value12 & 512u)) goto done303;
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done303;
    store<U16>(scratch2, 312, value10);
    word1 = load<U32>(value13, 28);
    store<U32>(value13, 28, (recordreaders767(word1, (scratch2 + 312u), 2u)));
done303:;
    value10 = 0u;
done244:;
    store<U32>(value18, 0, 16185u);
done243:;
    if (!(value12 & 1024u)) goto done304;
    value6 = load<U32>(value13, 68);
    value5 = U32(value4 > value6) ? value6 : value4;
    if (value5) {
        value11 = load<U32>(value13, 36);
        word0 = value11;
        if (!word0) goto done306;
        value14 = load<U32>(value11, 16);
        word0 = value14;
        if (!word0) goto done306;
        value6 = load<U32>(value11, 20) - value6;
        value12 = load<U32>(value11, 24);
        word0 = copymemory((value14 + value6), value1, U32(U32((value5 + value6) > value12) ? (value12 - value6) : value5));
        value12 = load<U32>(value13, 20);
    done306:;
        if (!(value12 & 512u)) goto done307;
        if (!(U32(load<U8>(value13, 12)) & 4u)) goto done307;
        word1 = load<U32>(value13, 28);
        store<U32>(value13, 28, recordreaders767(word1, value1, value5));
    done307:;
        value6 = load<U32>(value13, 68) - value5;
        store<U32>(value13, 68, value6);
        value4 = value4 - value5;
        value1 = value1 + value5;
    }
    if (!value6) goto done304;
    value5 = value7;
    goto done195;
done304:;
    store<U32>(value13, 4, 16186u);
    store<U32>(value13, 68, 0u);
done242:;
    if (value12 & 2048u) {
        value6 = 0u;
        if (!value4) goto done199;
        do {
            value5 = U32(load<U8>((value1 + value6), 0u));
            value12 = load<U32>(value13, 36);
            word0 = value12;
            if (!word0) goto done311;
            value14 = load<U32>(value12, 28);
            word0 = value14;
            if (!word0) goto done311;
            value11 = load<U32>(value13, 68);
            word0 = value11;
            if (word0 >= load<U32>(value12, 32)) goto done311;
            store<U32>(value13, 68, (value11 + 1u));
            store<U8>((value11 + value14), 0u, value5);
        done311:;
            ++value6;
            word3 = value6;
        } while (U32(value4 > word3) ? value5 : 0u);
        value12 = load<U32>(value13, 20);
        word0 = value12;
        if (!(word0 & 512u)) goto done312;
        if (!(U32(load<U8>(value13, 12)) & 4u)) goto done312;
        word1 = load<U32>(value13, 28);
        store<U32>(value13, 28, recordreaders767(word1, value1, value6));
    done312:;
        value1 = value1 + value6;
        value4 = value4 - value6;
        if (!value5) goto done308;
        value5 = value7;
        goto done195;
    }
    value5 = load<U32>(value13, 36);
    word0 = value5;
    if (!word0) goto done308;
    store<U32>(value5, 28, 0u);
done308:;
    store<U32>(value13, 4, 16187u);
    store<U32>(value13, 68, 0u);
done241:;
    if (value12 & 4096u) {
        value6 = 0u;
        if (!value4) goto done199;
        do {
            value5 = U32(load<U8>((value1 + value6), 0u));
            value12 = load<U32>(value13, 36);
            word0 = value12;
            if (!word0) goto done316;
            value14 = load<U32>(value12, 36);
            word0 = value14;
            if (!word0) goto done316;
            value11 = load<U32>(value13, 68);
            word0 = value11;
            if (word0 >= load<U32>(value12, 40)) goto done316;
            store<U32>(value13, 68, (value11 + 1u));
            store<U8>((value11 + value14), 0u, value5);
        done316:;
            ++value6;
            word3 = value6;
        } while (U32(value4 > word3) ? value5 : 0u);
        value12 = load<U32>(value13, 20);
        word0 = value12;
        if (!(word0 & 512u)) goto done317;
        if (!(U32(load<U8>(value13, 12)) & 4u)) goto done317;
        word1 = load<U32>(value13, 28);
        store<U32>(value13, 28, recordreaders767(word1, value1, value6));
    done317:;
        value1 = value1 + value6;
        value4 = value4 - value6;
        if (!value5) goto done313;
        value5 = value7;
        goto done195;
    }
    value5 = load<U32>(value13, 36);
    word0 = value5;
    if (!word0) goto done313;
    store<U32>(value5, 36, 0u);
done313:;
    store<U32>(value18, 0, 16188u);
done240:;
    if (!(value12 & 512u)) goto done192;
    if (scratch3 > 15u) {
        value6 = value1;
        goto done318;
    }
    if (!value4) goto done198;
    value5 = scratch3 + 8u;
    value6 = value1 + 1u;
    value11 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 7u) {
        value4 = value11;
        scratch3 = value5;
        goto done318;
    }
    if (!value11) {
        value1 = value6;
        scratch3 = value5;
        word0 = 0u;
        goto done197;
    }
    scratch3 = scratch3 + 16u;
    value6 = value1 + 2u;
    value4 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value5 & 31)) + value10;
done318:;
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done193;
    if (value10 == U32(load<U16>(value13, 28))) goto done193;
    store<U32>(scratch2, 416, 388720u);
    store<U32>(value18, 0, 16209u);
    value1 = value6;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done239:;
    value12 = scratch3 + 8u;
    if (!value6) {
        value1 = value5;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value5 = value1 + 2u;
    value6 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value12 & 31)) + value10;
    if (scratch3 > 15u) {
        value1 = value5;
        value4 = value6;
        goto done238;
    }
    value12 = scratch3 + 16u;
    if (!value6) {
        value1 = value5;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value5 = value1 + 3u;
    value6 = value4 - 3u;
    value10 = (U32(load<U8>(value1, 2)) << (value12 & 31)) + value10;
    if (scratch3 > 7u) {
        value1 = value5;
        value4 = value6;
        goto done238;
    }
    scratch3 = scratch3 + 24u;
    if (!value6) {
        value1 = value5;
        goto done198;
    }
    value4 = value4 - 4u;
    value10 = (U32(load<U8>(value1, 3)) << (scratch3 & 31)) + value10;
    value1 = value1 + 4u;
done238:;
    word1 = ((value10 << 8) & 16711680u) | (value10 << 24);
    scratch3 = word1 | (((value10 >> 8) & 65280u) | (value10 >> 24));
    store<U32>(value13, 28, scratch3);
    store<U32>(scratch2, 440, scratch3);
    store<U32>(value18, 0, 16190u);
    value10 = 0u;
    scratch3 = 0u;
done237:;
    if (!load<U32>(value13, 16)) {
        store<U32>(scratch2, 408, value17);
        store<U32>(scratch2, 404, value8);
        store<U32>(scratch2, 396, value4);
        store<U32>(scratch2, 392, value1);
        store<U32>(value13, 60, value10);
        goto done194;
    }
    store<U32>(value13, 28, 1u);
    store<U32>(scratch2, 440, 1u);
    store<U32>(value18, 0, 16191u);
done236:;
    if (!load<U32>(value13, 8)) {
        if (scratch3 < 3u) goto done329;
        word0 = scratch3;
        goto done328;
    }
    store<U32>(value18, 0, 16206u);
    value10 = value10 >> ((scratch3 & 7u) & 31);
    scratch3 = scratch3 & 4294967288u;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done329:;
    if (!value4) goto done198;
    --value4;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    ++value1;
    word0 = scratch3 + 8u;
done328:;
    scratch3 = word0;
    store<U32>(value13, 8, (value10 & 1u));
    value6 = 16193u;
    switch ((((value10 >> 1) & 3u) - 1u)) {
        case 0: goto done334;
        case 1: goto done333;
        case 2: goto done332;
        default: goto done331;
    }
done334:;
    store<U32>(value13, 80, 4591008u);
    store<U64>(value13, 88, 21474836489ull);
    store<U32>(value13, 84, 4593056u);
    value6 = 16199u;
    goto done331;
done333:;
    value6 = 16196u;
    goto done331;
done332:;
    store<U32>(scratch2, 416, 394754u);
    value6 = 16209u;
done331:;
    store<U32>(value18, 0, value6);
    scratch3 = scratch3 - 3u;
    value10 = value10 >> 3;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done235:;
    value10 = value10 >> ((scratch3 & 7u) & 31);
    scratch3 = scratch3 & 4294967288u;
    word0 = scratch3;
    if (word0 > 31u) {
        value6 = value1;
        goto done335;
    }
    if (!value4) goto done198;
    value5 = scratch3 + 8u;
    value6 = value1 + 1u;
    value12 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 23u) {
        value4 = value12;
        scratch3 = value5;
        goto done335;
    }
    if (!value12) {
        value1 = value6;
        scratch3 = value5;
        word0 = 0u;
        goto done197;
    }
    value12 = scratch3 + 16u;
    value6 = value1 + 2u;
    value11 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value5 & 31)) + value10;
    if (scratch3 > 15u) {
        value4 = value11;
        scratch3 = value12;
        goto done335;
    }
    if (!value11) {
        value1 = value6;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value5 = scratch3 + 24u;
    value6 = value1 + 3u;
    value11 = value4 - 3u;
    value10 = (U32(load<U8>(value1, 2)) << (value12 & 31)) + value10;
    if (scratch3) {
        value4 = value11;
        scratch3 = value5;
        goto done335;
    }
    if (!value11) {
        value1 = value6;
        scratch3 = value5;
        word0 = 0u;
        goto done197;
    }
    value6 = value1 + 4u;
    value4 = value4 - 4u;
    value10 = (U32(load<U8>(value1, 3)) << (value5 & 31)) + value10;
    scratch3 = 32u;
done335:;
    value1 = value10 & 65535u;
    word0 = value1;
    if (word0 != ((value10 ^ 4294967295u) >> 16)) {
        store<U32>(scratch2, 416, 374955u);
        store<U32>(value18, 0, 16209u);
        value1 = value6;
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 68, value1);
    value10 = 0u;
    value1 = value6;
    scratch3 = 0u;
done234:;
    store<U32>(value18, 0, 16195u);
done233:;
    value5 = load<U32>(value13, 68);
    if (value5) {
        value5 = U32(value4 > value5) ? value5 : value4;
        value5 = U32(value5 < value17) ? value5 : value17;
        word0 = value5;
        if (!word0) {
            value5 = value7;
            goto done195;
        }
        value6 = copymemory(value8, value1, value5);
        store<U32>(value13, 68, (load<U32>(value13, 68) - value5));
        value8 = value5 + value6;
        value17 = value17 - value5;
        value1 = value1 + value5;
        value4 = value4 - value5;
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value18, 0, 16191u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
done232:;
    if (!value12) {
        value1 = value6;
        scratch3 = value5;
        word0 = 0u;
        goto done197;
    }
    scratch3 = scratch3 + 16u;
    value4 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value5 & 31)) + value10;
    value1 = value1 + 2u;
done231:;
    value5 = value10 & 31u;
    store<U32>(value13, 100, (value5 + 257u));
    value6 = (value10 >> 5) & 31u;
    store<U32>(value13, 104, (value6 + 1u));
    value11 = ((value10 >> 10) & 15u) + 4u;
    store<U32>(value13, 96, value11);
    scratch3 = scratch3 - 14u;
    value10 = value10 >> 14;
    if (!U32(U32(value6 < 30u) & U32(value5 <= 29u))) {
        store<U32>(scratch2, 416, 374573u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 4, 16197u);
    value6 = 0u;
    store<U32>(value13, 108, 0u);
    goto done229;
done230:;
    value6 = load<U32>(value13, 108);
    word0 = value6;
    value11 = load<U32>(value13, 96);
    word1 = value11;
    if (word0 >= word1) goto done221;
done229:;
    value5 = value6;
    do {
        if (scratch3 <= 2u) {
            if (!value4) goto done199;
            --value4;
            value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
            scratch3 = scratch3 + 8u;
            ++value1;
        }
        value6 = value5 + 1u;
        store<U32>(value13, 108, value6);
        store<U16>((value13 + (U32(load<U16>(((value5 << 1) + 4590960u), 0u)) << 1)), 116u, (value10 & 7u));
        scratch3 = scratch3 - 3u;
        value10 = value10 >> 3;
        value5 = value6;
        word1 = value5;
    } while (value11 > word1);
    goto done221;
done228:;
    if (!value17) goto done209;
    store<U8>(value8, 0, load<U32>(value13, 68));
    store<U32>(value13, 4, 16200u);
    --value17;
    ++value8;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done227:;
    value6 = load<U32>(value13, 12);
    word0 = value6;
    if (!word0) {
        value6 = 0u;
        goto done223;
    }
    if (scratch3 > 31u) {
        value12 = value1;
        goto done351;
    }
    if (!value4) goto done198;
    value11 = scratch3 + 8u;
    value12 = value1 + 1u;
    value14 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 23u) {
        value4 = value14;
        scratch3 = value11;
        goto done351;
    }
    if (!value14) {
        value1 = value12;
        scratch3 = value11;
        word0 = 0u;
        goto done197;
    }
    value14 = scratch3 + 16u;
    value12 = value1 + 2u;
    scratch16 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value11 & 31)) + value10;
    if (scratch3 > 15u) {
        value4 = scratch16;
        scratch3 = value14;
        goto done351;
    }
    if (!scratch16) {
        value1 = value12;
        scratch3 = value14;
        word0 = 0u;
        goto done197;
    }
    value11 = scratch3 + 24u;
    value12 = value1 + 3u;
    scratch16 = value4 - 3u;
    value10 = (U32(load<U8>(value1, 2)) << (value14 & 31)) + value10;
    if (scratch3 > 7u) {
        value4 = scratch16;
        scratch3 = value11;
        goto done351;
    }
    if (!scratch16) {
        value1 = value12;
        scratch3 = value11;
        word0 = 0u;
        goto done197;
    }
    scratch3 = scratch3 + 32u;
    value12 = value1 + 4u;
    value4 = value4 - 4u;
    value10 = (U32(load<U8>(value1, 3)) << (value11 & 31)) + value10;
done351:;
    value1 = value19 - value17;
    store<U32>(scratch2, 412, (value1 + load<U32>(scratch2, 412)));
    store<U32>(value13, 32, (load<U32>(value13, 32) + value1));
    value11 = value6 & 4u;
    word0 = value11;
    if (!word0) goto done359;
    if (value17 == value19) goto done359;
    value11 = value8 - value1;
    value14 = load<U32>(value13, 28);
    word0 = value13;
    if (load<U32>(value13, 20)) {
        word1 = recordreaders767(value14, value11, value1);
        goto done360;
    }
    word1 = recordreaders2584(value14, value11, value1);
done360:;
    value1 = word1;
    store<U32>(word0, 28, word1);
    store<U32>(scratch2, 440, value1);
    goto done225;
done359:;
    if (value11) goto done225;
    goto done224;
done226:;
    store<U32>(value18, 0, 16192u);
    goto done207;
done225:;
    word0 = load<U32>(value13, 28);
    word2 = ((value10 << 8) & 16711680u) | (value10 << 24);
    word3 = load<U32>(value13, 20);
    word0 = word0 == (word3 ? value10 : (word2 | (((value10 >> 8) & 65280u) | (value10 >> 24))));
    if (word0) goto done224;
    store<U32>(scratch2, 416, 386581u);
    store<U32>(value18, 0, 16209u);
    value1 = value12;
    value19 = value17;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done224:;
    value1 = value12;
    value10 = 0u;
    scratch3 = 0u;
    value19 = value17;
done223:;
    store<U32>(value18, 0, 16207u);
done222:;
    if (!value6) goto done363;
    if (!load<U32>(value13, 20)) goto done363;
    if (scratch3 > 31u) {
        value6 = value1;
        goto done364;
    }
    if (!value4) goto done198;
    value12 = scratch3 + 8u;
    value6 = value1 + 1u;
    value11 = value4 - 1u;
    value10 = (U32(load<U8>(value1, 0)) << (scratch3 & 31)) + value10;
    if (scratch3 > 23u) {
        value4 = value11;
        scratch3 = value12;
        goto done364;
    }
    if (!value11) {
        value1 = value6;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    value11 = scratch3 + 16u;
    value6 = value1 + 2u;
    value14 = value4 - 2u;
    value10 = (U32(load<U8>(value1, 1)) << (value12 & 31)) + value10;
    if (scratch3 > 15u) {
        value4 = value14;
        scratch3 = value11;
        goto done364;
    }
    if (!value14) {
        value1 = value6;
        scratch3 = value11;
        word0 = 0u;
        goto done197;
    }
    value12 = scratch3 + 24u;
    value6 = value1 + 3u;
    value14 = value4 - 3u;
    value10 = (U32(load<U8>(value1, 2)) << (value11 & 31)) + value10;
    if (scratch3 > 7u) {
        value4 = value14;
        scratch3 = value12;
        goto done364;
    }
    if (!value14) {
        value1 = value6;
        scratch3 = value12;
        word0 = 0u;
        goto done197;
    }
    scratch3 = scratch3 + 32u;
    value6 = value1 + 4u;
    value4 = value4 - 4u;
    value10 = (U32(load<U8>(value1, 3)) << (value12 & 31)) + value10;
done364:;
    if (!(value10 != load<U32>(value13, 32))) {
        value10 = 0u;
        value1 = value6;
        scratch3 = 0u;
    done363:;
        store<U32>(value18, 0, 16208u);
        goto done195;
    }
    store<U32>(scratch2, 416, 386558u);
    store<U32>(value18, 0, 16209u);
    value1 = value6;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done221:;
    if (value6 <= 18u) {
        value12 = 0u;
        value5 = value6;
        value7 = (3u - value5) & 3u;
        if (value7) {
            do {
                store<U16>((value13 + (U32(load<U16>(((value5 << 1) + 4590960u), 0u)) << 1)), 116u, 0u);
                ++value5;
                ++value12;
                word0 = value12;
            } while (word0 != value7);
        }
        if ((value6 - 16u) >= 3u) {
            do {
                value6 = value13 + 116u;
                value7 = value5 << 1;
                store<U16>((value6 + (U32(load<U16>((value7 + 4590960u), 0u)) << 1)), 0u, 0u);
                store<U16>((value6 + (U32(load<U16>((value7 + 4590962u), 0u)) << 1)), 0u, 0u);
                store<U16>((value6 + (U32(load<U16>((value7 + 4590964u), 0u)) << 1)), 0u, 0u);
                store<U16>((value6 + (U32(load<U16>((value7 + 4590966u), 0u)) << 1)), 0u, 0u);
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != 19u);
        }
        store<U32>(value13, 108, 19u);
    }
    store<U32>(value13, 88, 7u);
    store<U32>(value13, 80, value40);
    store<U32>(value13, 112, value40);
    value12 = 0u;
    value7 = recordwriters1622(0u, value47, 19u, value48, value49, value46);
    if (value7) {
        store<U32>(scratch2, 416, 371055u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 4, 16198u);
    store<U32>(value13, 108, 0u);
    value7 = 0u;
done220:;
    value41 = load<U32>(value13, 100);
    value30 = value41 + load<U32>(value13, 104);
    word0 = value30;
    if (!(word0 > value12)) goto branch378;
    value32 = (4294967295u << (load<U32>(value13, 88) & 31)) ^ 4294967295u;
    scratch16 = load<U32>(value13, 80);
repeat379:;
    value14 = scratch3;
    value6 = value4;
    value5 = value1;
    value24 = value10 & value32;
    value20 = load<U8>((scratch16 + (value24 << 2)), 1u);
    word0 = value20;
    if (word0 <= scratch3) {
        value11 = scratch3;
        goto done380;
    }
    do {
        if (!value6) goto done215;
        value20 = U32(load<U8>(value5, 0)) << (value14 & 31);
        ++value5;
        --value6;
        value11 = value14 + 8u;
        value14 = value11;
        word0 = value14;
        value10 = value10 + value20;
        value24 = value10 & value32;
        value20 = load<U8>((scratch16 + (value24 << 2)), 1u);
        word1 = value20;
    } while (value11 < word1);
done380:;
    scratch3 = load<U16>((scratch16 + (value24 << 2)), 2u);
    word0 = scratch3;
    if (word0 <= 15u) {
        value1 = value12 + 1u;
        store<U32>(value13, 108, value1);
        store<U16>((value13 + (value12 << 1)), 116u, scratch3);
        scratch3 = value11 - value20;
        value10 = value10 >> (value20 & 31);
        value12 = value1;
        value1 = value5;
        value4 = value6;
        goto done383;
    }
    switch ((scratch3 - 16u)) {
        case 0: goto done389;
        case 1: goto done388;
        default: goto done387;
    }
done389:;
    value1 = value20 + 2u;
    word0 = value1;
    if (word0 > value11) {
        do {
            if (!value6) goto done200;
            --value6;
            value10 = (U32(load<U8>(value5, 0)) << (value11 & 31)) + value10;
            ++value5;
            value11 = value11 + 8u;
            word0 = value11;
        } while (word0 < value1);
    }
    scratch3 = value11 - value20;
    value11 = value10 >> (value20 & 31);
    if (!value12) {
        store<U32>(scratch2, 416, 371998u);
        store<U32>(value18, 0, 16209u);
        value1 = value5;
        value4 = value6;
        value10 = value11;
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    scratch3 = scratch3 - 2u;
    value10 = value11 >> 2;
    value14 = (value11 & 3u) + 3u;
    word0 = load<U16>(((value12 << 1) + value13), 114u);
    goto done385;
done388:;
    value1 = value20 + 3u;
    word0 = value1;
    if (word0 > value11) {
        do {
            if (!value6) goto done200;
            --value6;
            value10 = (U32(load<U8>(value5, 0)) << (value11 & 31)) + value10;
            ++value5;
            value11 = value11 + 8u;
            word0 = value11;
        } while (word0 < value1);
    }
    value1 = value10 >> (value20 & 31);
    value10 = value1 >> 3;
    value14 = (value1 & 7u) + 3u;
    word0 = (value11 - value20) - 3u;
    goto done386;
done387:;
    value1 = value20 + 7u;
    word0 = value1;
    if (word0 > value11) {
        do {
            if (!value6) goto done200;
            --value6;
            value10 = (U32(load<U8>(value5, 0)) << (value11 & 31)) + value10;
            ++value5;
            value11 = value11 + 8u;
            word0 = value11;
        } while (word0 < value1);
    }
    value1 = value10 >> (value20 & 31);
    value10 = value1 >> 7;
    value14 = (value1 & 127u) + 11u;
    word0 = (value11 - value20) - 7u;
done386:;
    scratch3 = word0;
    word0 = 0u;
done385:;
    value11 = word0;
    value1 = value5;
    value4 = value6;
    if ((value12 + value14) > value30) goto done216;
    value5 = value14 - 1u;
    value20 = value14 & 3u;
    if (value20) {
        value14 = value14 & 252u;
        value6 = 0u;
        do {
            store<U16>((value13 + (value12 << 1)), 116u, value11);
            ++value12;
            ++value6;
            word0 = value6;
        } while (word0 != value20);
    }
    if (value5 < 3u) goto done399;
    value5 = value14 - 4u;
    word0 = value5;
    if (!(word0 & 4u)) {
        value6 = value13 + (value12 << 1);
        store<U16>(value6, 118, value11);
        store<U16>(value6, 116, value11);
        store<U16>(value6, 120, value11);
        store<U16>(value6, 122, value11);
        value14 = value5;
        value12 = value12 + 4u;
    }
    if (value5 < 4u) goto done399;
    do {
        value5 = value13 + (value12 << 1);
        store<U16>(value5, 118, value11);
        store<U16>(value5, 116, value11);
        store<U16>(value5, 120, value11);
        store<U16>(value5, 122, value11);
        store<U16>(value5, 124, value11);
        store<U16>(value5, 126, value11);
        store<U16>(value5, 128, value11);
        store<U16>(value5, 130, value11);
        value12 = value12 + 8u;
        value14 = value14 - 8u;
    } while (value14);
done399:;
    store<U32>(value13, 108, value12);
done383:;
    if (value12 < value30) goto repeat379;
branch378:;
    if (!load<U16>(value13, 628)) {
        store<U32>(scratch2, 416, 386261u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 88, 9u);
    store<U32>(value13, 80, value40);
    store<U32>(value13, 112, value40);
    value7 = recordwriters1622(1u, value47, value41, value48, value49, value46);
    if (value7) {
        store<U32>(scratch2, 416, 371027u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 92, 6u);
    store<U32>(value13, 84, load<U32>(value13, 112));
    word1 = value47 + (load<U32>(value13, 100) << 1);
    word2 = load<U32>(value13, 104);
    value7 = recordwriters1622(2u, word1, word2, value48, value57, value46);
    if (value7) goto done217;
    value7 = 0u;
done219:;
    store<U32>(value18, 0, 16200u);
done218:;
    if (value4 < 6u) goto done214;
    if (value17 < 258u) goto done214;
    store<U32>(scratch2, 396, value4);
    store<U32>(scratch2, 392, value1);
    store<U32>(scratch2, 408, value17);
    store<U32>(scratch2, 404, value8);
    store<U32>(value13, 64, scratch3);
    store<U32>(value13, 60, value10);
    scratch3 = value8 + value17;
    value30 = scratch3 + (value19 ^ 4294967295u);
    value14 = load<U32>(scratch2, 420);
    scratch16 = load<U32>(value14, 52);
    value59 = (scratch3 + (scratch16 ^ 4294967295u)) - value19;
    value32 = scratch3 - 257u;
    value60 = value8 + (value17 - value19);
    value41 = (value1 + value4) - 5u;
    value61 = scratch16 & 4294967288u;
    value50 = scratch16 & 7u;
    value62 = scratch16 - 1u;
    value63 = load<U32>(value14, 44);
    value64 = scratch16 + value63;
    value65 = (4294967295u << (load<U32>(value14, 92) & 31)) ^ 4294967295u;
    value66 = (4294967295u << (load<U32>(value14, 88) & 31)) ^ 4294967295u;
    value51 = load<U32>(value14, 84);
    value52 = load<U32>(value14, 80);
    value10 = load<U32>(value14, 64);
    value6 = load<U32>(value14, 60);
    value17 = load<U32>(value14, 56);
    value67 = load<U32>(value14, 48);
repeat404:;
    if (value10 <= 14u) {
        word0 = (U32(load<U8>(value1, 0)) << (value10 & 31)) + value6;
        value6 = word0 + (U32(load<U8>(value1, 1)) << ((value10 + 8u) & 31));
        value10 = value10 + 16u;
        value1 = value1 + 2u;
    }
    scratch3 = value52 + ((value6 & value66) << 2);
    value4 = load<U8>(scratch3, 1);
    value10 = value10 - value4;
    value6 = value6 >> (value4 & 31);
    value5 = U32(load<U16>(scratch3, 2));
    value4 = load<U8>(scratch3, 0);
    word0 = value4;
    if (!word0) goto done408;
    word0 = value14;
repeat420:;
    if (value4 & 16u) {
        scratch3 = value5 & 65535u;
        value4 = value4 & 15u;
        word1 = value4;
        if (!word1) {
            value5 = value1;
            word1 = value6;
            goto done422;
        }
        if (value4 <= value10) {
            value5 = value1;
            word1 = value10;
            goto done424;
        }
        value5 = value1 + 1u;
        value6 = (U32(load<U8>(value1, 0)) << (value10 & 31)) + value6;
        word1 = value10 + 8u;
    done424:;
        value10 = word1 - value4;
        scratch3 = (value6 & ((4294967295u << (value4 & 31)) ^ 4294967295u)) + scratch3;
        word1 = value6 >> (value4 & 31);
    done422:;
        value4 = word1;
        if (value10 <= 14u) {
            word1 = (U32(load<U8>(value5, 0)) << (value10 & 31)) + value4;
            value4 = word1 + (U32(load<U8>(value5, 1)) << ((value10 + 8u) & 31));
            value10 = value10 + 16u;
            value5 = value5 + 2u;
        }
        value12 = value51 + ((value4 & value65) << 2);
        value1 = load<U8>(value12, 1);
        value10 = value10 - value1;
        value6 = value4 >> (value1 & 31);
        value1 = U32(load<U16>(value12, 2));
        value4 = load<U8>(value12, 0);
        word1 = value4;
        if ((word1 & 16u)) goto done419;
        do {
            if (!(!(value4 & 64u))) goto branch428;
            value4 = value51 + (((value6 & ((4294967295u << (value4 & 31)) ^ 4294967295u)) + (value1 & 65535u)) << 2);
            value1 = load<U8>(value4, 1);
            value10 = value10 - value1;
            value6 = value6 >> (value1 & 31);
            value1 = U32(load<U16>(value4, 2));
            value4 = load<U8>(value4, 0);
            word1 = value4;
        } while (!(word1 & 16u));
        goto done419;
    branch428:;
        scratch3 = 397808u;
        value1 = value5;
        goto done418;
    }
    scratch3 = value4 & 255u;
    word1 = scratch3;
    if (!(word1 & 64u)) {
        scratch3 = value52 + (((value6 & ((4294967295u << (scratch3 & 31)) ^ 4294967295u)) + (value5 & 65535u)) << 2);
        value4 = load<U8>(scratch3, 1);
        value10 = value10 - value4;
        value6 = value6 >> (value4 & 31);
        value5 = U32(load<U16>(scratch3, 2));
        value4 = load<U8>(scratch3, 0);
        word1 = value4;
        if (!word1) goto done408;
        goto repeat420;
    }
    scratch3 = 397780u;
    word1 = 16191u;
    if (!((value4 & 32u))) {
        goto done418;
    done419:;
        value20 = value1 & 65535u;
        value4 = value4 & 15u;
        word1 = value4;
        if (word1 <= value10) {
            value11 = value10;
            word1 = value5;
            goto done430;
        }
        value6 = (U32(load<U8>(value5, 0)) << (value10 & 31)) + value6;
        word1 = value5 + 1u;
        value11 = value10 + 8u;
        word3 = value11;
        if (value4 <= word3) goto done430;
        value6 = (U32(load<U8>(value5, 1)) << (value11 & 31)) + value6;
        value11 = value10 + 16u;
        word1 = value5 + 2u;
    done430:;
        value1 = word1;
        value5 = value6 & ((4294967295u << (value4 & 31)) ^ 4294967295u);
        value10 = value11 - value4;
        value6 = value6 >> (value4 & 31);
        value24 = value5 + value20;
        word1 = value24;
        value4 = value8 - value60;
        word2 = value4;
        if (word1 > word2) {
            value12 = value24 - value4;
            word1 = value12;
            if (word1 <= value67) goto done433;
            if (!load<U32>(value14, 7108)) goto done433;
            scratch3 = 387064u;
            goto done418;
        done433:;
            if (!scratch16) {
                value4 = value17 + (value63 - value12);
                if (scratch3 <= value12) goto done409;
                value20 = ((value5 + value30) + value20) - value8;
                value11 = 0u;
                value38 = value12 & 7u;
                word1 = value38;
                if (!word1) goto done416;
                value5 = value12;
                do {
                    store<U8>(value8, 0, U32(load<U8>(value4, 0)));
                    --value5;
                    ++value8;
                    ++value4;
                    ++value11;
                    word1 = value11;
                } while (word1 != value38);
                goto done411;
            }
            if (value12 > scratch16) {
                value4 = value17 + (value64 - value12);
                value12 = value12 - scratch16;
                word2 = value12;
                if (scratch3 <= word2) goto done409;
                value20 = ((value5 + value59) + value20) - value8;
                value11 = 0u;
                value38 = value12 & 7u;
                word1 = value38;
                if (!word1) goto done415;
                value5 = value12;
                do {
                    store<U8>(value8, 0, U32(load<U8>(value4, 0)));
                    --value5;
                    ++value8;
                    ++value4;
                    ++value11;
                    word1 = value11;
                } while (word1 != value38);
                goto done412;
            }
            value4 = value17 + (scratch16 - value12);
            if (scratch3 <= value12) goto done409;
            value20 = ((value5 + value30) + value20) - value8;
            value11 = 0u;
            value38 = value12 & 7u;
            word1 = value38;
            if (!word1) goto done414;
            value5 = value12;
            do {
                store<U8>(value8, 0, U32(load<U8>(value4, 0)));
                --value5;
                ++value8;
                ++value4;
                ++value11;
                word1 = value11;
            } while (word1 != value38);
            goto done413;
        }
        value11 = value8 - value24;
        do {
            value4 = value8;
            value5 = value11;
            store<U8>(value4, 0, U32(load<U8>(value5, 0)));
            store<U8>(value4, 1, U32(load<U8>(value5, 1)));
            store<U8>(value4, 2, U32(load<U8>(value5, 2)));
            value8 = value4 + 3u;
            value11 = value5 + 3u;
            scratch3 = scratch3 - 3u;
            word1 = scratch3;
        } while (word1 > 2u);
        if (!scratch3) goto done407;
        store<U8>(value4, 3, U32(load<U8>(value11, 0)));
        if (scratch3 == 1u) {
            value8 = value4 + 4u;
            goto done407;
        }
        store<U8>(value4, 4, U32(load<U8>(value5, 4)));
        value8 = value4 + 5u;
        goto done407;
    done418:;
        store<U32>(scratch2, 416, scratch3);
        word1 = 16209u;
    }
    store<U32>(word0, 4, word1);
    goto done406;
done416:;
    value5 = value12;
    goto done411;
done415:;
    value5 = value12;
    goto done412;
done414:;
    value5 = value12;
done413:;
    if (value20 < 7u) goto done410;
    do {
        store<U8>(value8, 0, U32(load<U8>(value4, 0)));
        store<U8>(value8, 1, U32(load<U8>(value4, 1)));
        store<U8>(value8, 2, U32(load<U8>(value4, 2)));
        store<U8>(value8, 3, U32(load<U8>(value4, 3)));
        store<U8>(value8, 4, U32(load<U8>(value4, 4)));
        store<U8>(value8, 5, U32(load<U8>(value4, 5)));
        store<U8>(value8, 6, U32(load<U8>(value4, 6)));
        store<U8>(value8, 7, U32(load<U8>(value4, 7)));
        value8 = value8 + 8u;
        value4 = value4 + 8u;
        value5 = value5 - 8u;
    } while (value5);
    goto done410;
done412:;
    if (value20 >= 7u) {
        do {
            store<U8>(value8, 0, U32(load<U8>(value4, 0)));
            store<U8>(value8, 1, U32(load<U8>(value4, 1)));
            store<U8>(value8, 2, U32(load<U8>(value4, 2)));
            store<U8>(value8, 3, U32(load<U8>(value4, 3)));
            store<U8>(value8, 4, U32(load<U8>(value4, 4)));
            store<U8>(value8, 5, U32(load<U8>(value4, 5)));
            store<U8>(value8, 6, U32(load<U8>(value4, 6)));
            store<U8>(value8, 7, U32(load<U8>(value4, 7)));
            value8 = value8 + 8u;
            value4 = value4 + 8u;
            value5 = value5 - 8u;
        } while (value5);
    }
    scratch3 = scratch3 - value12;
    word1 = scratch3;
    if (scratch16 >= word1) {
        value4 = value17;
        goto done409;
    }
    value5 = 0u;
    if (value50) {
        value4 = value17;
        do {
            store<U8>(value8, 0, U32(load<U8>(value4, 0)));
            ++value8;
            ++value4;
            ++value5;
            word0 = value5;
        } while (word0 != value50);
        word0 = value61;
        goto done445;
    }
    value4 = value17;
    word0 = scratch16;
done445:;
    value5 = word0;
    if (value62 >= 7u) {
        do {
            store<U8>(value8, 0, U32(load<U8>(value4, 0)));
            store<U8>(value8, 1, U32(load<U8>(value4, 1)));
            store<U8>(value8, 2, U32(load<U8>(value4, 2)));
            store<U8>(value8, 3, U32(load<U8>(value4, 3)));
            store<U8>(value8, 4, U32(load<U8>(value4, 4)));
            store<U8>(value8, 5, U32(load<U8>(value4, 5)));
            store<U8>(value8, 6, U32(load<U8>(value4, 6)));
            store<U8>(value8, 7, U32(load<U8>(value4, 7)));
            value8 = value8 + 8u;
            value4 = value4 + 8u;
            value5 = value5 - 8u;
        } while (value5);
    }
    value4 = value8 - value24;
    scratch3 = scratch3 - scratch16;
    goto done409;
done411:;
    if (value20 < 7u) goto done410;
    do {
        store<U8>(value8, 0, U32(load<U8>(value4, 0)));
        store<U8>(value8, 1, U32(load<U8>(value4, 1)));
        store<U8>(value8, 2, U32(load<U8>(value4, 2)));
        store<U8>(value8, 3, U32(load<U8>(value4, 3)));
        store<U8>(value8, 4, U32(load<U8>(value4, 4)));
        store<U8>(value8, 5, U32(load<U8>(value4, 5)));
        store<U8>(value8, 6, U32(load<U8>(value4, 6)));
        store<U8>(value8, 7, U32(load<U8>(value4, 7)));
        value8 = value8 + 8u;
        value4 = value4 + 8u;
        value5 = value5 - 8u;
    } while (value5);
done410:;
    value4 = value8 - value24;
    scratch3 = scratch3 - value12;
done409:;
    if (scratch3 < 3u) goto done451;
    value11 = scratch3 - 3u;
    value12 = (udiv(value11, 3u) + 1u) & 3u;
    if (value12) {
        value20 = value12 * 4294967293u;
        value5 = 0u;
        do {
            store<U8>(value8, 0, U32(load<U8>(value4, 0)));
            store<U8>(value8, 1, U32(load<U8>(value4, 1)));
            store<U8>(value8, 2, U32(load<U8>(value4, 2)));
            value8 = value8 + 3u;
            value4 = value4 + 3u;
            ++value5;
            word0 = value5;
        } while (word0 != value12);
        scratch3 = scratch3 + value20;
    }
    if (value11 < 9u) goto done451;
    do {
        store<U8>(value8, 0, U32(load<U8>(value4, 0)));
        store<U8>(value8, 1, U32(load<U8>(value4, 1)));
        store<U8>(value8, 2, U32(load<U8>(value4, 2)));
        store<U8>(value8, 3, U32(load<U8>(value4, 3)));
        store<U8>(value8, 4, U32(load<U8>(value4, 4)));
        store<U8>(value8, 5, U32(load<U8>(value4, 5)));
        store<U8>(value8, 6, U32(load<U8>(value4, 6)));
        store<U8>(value8, 7, U32(load<U8>(value4, 7)));
        store<U8>(value8, 8, U32(load<U8>(value4, 8)));
        store<U8>(value8, 9, U32(load<U8>(value4, 9)));
        store<U8>(value8, 10, U32(load<U8>(value4, 10)));
        store<U8>(value8, 11, U32(load<U8>(value4, 11)));
        value8 = value8 + 12u;
        value4 = value4 + 12u;
        scratch3 = scratch3 - 12u;
        word0 = scratch3;
    } while (word0 > 2u);
done451:;
    if (!scratch3) goto done407;
    store<U8>(value8, 0, U32(load<U8>(value4, 0)));
    if (scratch3 == 1u) {
        ++value8;
        goto done407;
    }
    store<U8>(value8, 1, U32(load<U8>(value4, 1)));
    value8 = value8 + 2u;
    goto done407;
done408:;
    store<U8>(value8, 0, value5);
    ++value8;
done407:;
    if (value1 >= value41) goto done406;
    if (value8 < value32) goto repeat404;
done406:;
    value1 = value1 - (value10 >> 3);
    store<U32>(scratch2, 392, value1);
    store<U32>(scratch2, 404, value8);
    value17 = (value32 - value8) + 257u;
    store<U32>(scratch2, 408, value17);
    value4 = (value41 - value1) + 5u;
    store<U32>(scratch2, 396, value4);
    scratch3 = value10 & 7u;
    store<U32>(value14, 64, scratch3);
    store<U32>(value14, 60, (value6 & ((4294967295u << (scratch3 & 31)) ^ 4294967295u)));
    scratch3 = load<U32>(value13, 64);
    value10 = load<U32>(value13, 60);
    if (load<U32>(value13, 4) != 16191u) goto done207;
    store<U32>(value13, 7112, 4294967295u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
done217:;
    store<U32>(scratch2, 416, 371105u);
    store<U32>(value18, 0, 16209u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
done216:;
    store<U32>(scratch2, 416, 371998u);
    store<U32>(value18, 0, 16209u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
done215:;
    value1 = value1 + value4;
    scratch3 = scratch3 + (value4 << 3);
    goto done199;
done214:;
    store<U32>(value13, 7112, 0u);
    value12 = scratch3;
    value6 = value4;
    value5 = value1;
    value30 = load<U32>(value13, 80);
    value20 = (4294967295u << (load<U32>(value13, 88) & 31)) ^ 4294967295u;
    scratch16 = value30 + ((value10 & value20) << 2);
    value14 = load<U8>(scratch16, 1);
    word0 = value14;
    if (word0 <= scratch3) {
        value11 = scratch3;
        goto done456;
    }
    do {
        if (!value6) goto done201;
        value14 = U32(load<U8>(value5, 0)) << (value12 & 31);
        ++value5;
        --value6;
        value11 = value12 + 8u;
        value12 = value11;
        word0 = value12;
        value10 = value10 + value14;
        scratch16 = value30 + ((value10 & value20) << 2);
        value14 = load<U8>(scratch16, 1);
        word1 = value14;
    } while (value11 < word1);
done456:;
    value24 = U32(load<U16>(scratch16, 2));
    value12 = load<U8>(scratch16, 0);
    word0 = value12;
    if (((word0 - 1u) & 255u) > 14u) {
        scratch16 = value14;
        value14 = 0u;
        value1 = value5;
        value4 = value6;
        goto done459;
    }
    value4 = value6;
    value1 = value5;
    scratch3 = value11;
    word0 = scratch3;
    value32 = (4294967295u << ((value12 + value14) & 31)) ^ 4294967295u;
    value20 = value30 + ((((value10 & value32) >> (value14 & 31)) + value24) << 2);
    scratch16 = load<U8>(value20, 1);
    word2 = scratch16;
    if (word0 >= (value14 + word2)) {
        value12 = value11;
        goto done461;
    }
    do {
        if (!value4) goto done202;
        scratch16 = U32(load<U8>(value1, 0)) << (scratch3 & 31);
        ++value1;
        --value4;
        value12 = scratch3 + 8u;
        scratch3 = value12;
        word0 = scratch3;
        value10 = value10 + scratch16;
        value20 = value30 + ((((value10 & value32) >> (value14 & 31)) + value24) << 2);
        scratch16 = load<U8>(value20, 1);
        word1 = scratch16;
    } while ((value14 + word1) > value12);
done461:;
    value11 = value12 - value14;
    value10 = value10 >> (value14 & 31);
    value12 = U32(load<U8>(value20, 0));
    value24 = U32(load<U16>(value20, 2));
done459:;
    store<U32>(value13, 68, (value24 & 65535u));
    store<U32>(value13, 7112, (value14 + scratch16));
    scratch3 = value11 - scratch16;
    value10 = value10 >> (scratch16 & 31);
    value5 = value12 & 255u;
    word0 = value5;
    if (!word0) {
        store<U32>(value18, 0, 16205u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    if (value5 & 32u) {
        store<U32>(value13, 4, 16191u);
        store<U32>(value13, 7112, 4294967295u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    if (value5 & 64u) {
        store<U32>(scratch2, 416, 397780u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 4, 16201u);
    value12 = value5 & 15u;
    store<U32>(value13, 76, value12);
done213:;
    value14 = value1;
    value11 = value4;
    if (!value12) {
        value5 = load<U32>(value13, 68);
        goto done467;
    }
    value6 = scratch3;
    value5 = value1;
    if (scratch3 < value12) {
        do {
            if (!value4) goto done203;
            --value4;
            value10 = (U32(load<U8>(value5, 0)) << (value6 & 31)) + value10;
            value1 = value5 + 1u;
            value5 = value1;
            word0 = value5;
            value6 = value6 + 8u;
            word0 = value6;
        } while (word0 < value12);
    }
    store<U32>(value13, 7112, (load<U32>(value13, 7112) + value12));
    value5 = load<U32>(value13, 68) + (value10 & ((4294967295u << (value12 & 31)) ^ 4294967295u));
    store<U32>(value13, 68, value5);
    scratch3 = value6 - value12;
    value10 = value10 >> (value12 & 31);
done467:;
    store<U32>(value13, 4, 16202u);
    store<U32>(value13, 7116, value5);
done212:;
    value12 = scratch3;
    value6 = value4;
    value5 = value1;
    value30 = load<U32>(value13, 84);
    value20 = (4294967295u << (load<U32>(value13, 92) & 31)) ^ 4294967295u;
    scratch16 = value30 + ((value10 & value20) << 2);
    value14 = load<U8>(scratch16, 1);
    word0 = value14;
    if (word0 <= scratch3) {
        value11 = scratch3;
        goto done471;
    }
    do {
        if (!value6) goto done204;
        value14 = U32(load<U8>(value5, 0)) << (value12 & 31);
        ++value5;
        --value6;
        value11 = value12 + 8u;
        value12 = value11;
        word0 = value12;
        value10 = value10 + value14;
        scratch16 = value30 + ((value10 & value20) << 2);
        value14 = load<U8>(scratch16, 1);
        word1 = value14;
    } while (value11 < word1);
done471:;
    value24 = U32(load<U16>(scratch16, 2));
    word0 = value13;
    value12 = load<U8>(scratch16, 0);
    word1 = value12;
    if (word1 >= 16u) {
        scratch16 = value14;
        value1 = value5;
        value4 = value6;
        word1 = load<U32>(value13, 7112);
        goto done474;
    }
    value4 = value6;
    value1 = value5;
    scratch3 = value11;
    word1 = scratch3;
    value32 = (4294967295u << ((value12 + value14) & 31)) ^ 4294967295u;
    value20 = value30 + ((((value10 & value32) >> (value14 & 31)) + value24) << 2);
    scratch16 = load<U8>(value20, 1);
    word3 = scratch16;
    if (word1 >= (value14 + word3)) {
        value12 = value11;
        goto done476;
    }
    do {
        if (!value4) goto done205;
        scratch16 = U32(load<U8>(value1, 0)) << (scratch3 & 31);
        ++value1;
        --value4;
        value12 = scratch3 + 8u;
        scratch3 = value12;
        word1 = scratch3;
        value10 = value10 + scratch16;
        value20 = value30 + ((((value10 & value32) >> (value14 & 31)) + value24) << 2);
        scratch16 = load<U8>(value20, 1);
        word2 = scratch16;
    } while ((value14 + word2) > value12);
done476:;
    value11 = value12 - value14;
    value10 = value10 >> (value14 & 31);
    value12 = U32(load<U8>(value20, 0));
    value24 = U32(load<U16>(value20, 2));
    word1 = load<U32>(value13, 7112) + value14;
done474:;
    store<U32>(word0, 7112, (word1 + scratch16));
    scratch3 = value11 - scratch16;
    value10 = value10 >> (scratch16 & 31);
    if (value12 & 64u) {
        store<U32>(scratch2, 416, 397808u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    }
    store<U32>(value13, 4, 16203u);
    value12 = value12 & 15u;
    store<U32>(value13, 76, value12);
    store<U32>(value13, 72, (value24 & 65535u));
done211:;
    value14 = value1;
    value11 = value4;
    if (value12) {
        value6 = scratch3;
        value5 = value1;
        if (scratch3 < value12) {
            do {
                if (!value4) goto done206;
                --value4;
                value10 = (U32(load<U8>(value5, 0)) << (value6 & 31)) + value10;
                value1 = value5 + 1u;
                value5 = value1;
                word0 = value5;
                value6 = value6 + 8u;
                word0 = value6;
            } while (word0 < value12);
        }
        store<U32>(value13, 7112, (load<U32>(value13, 7112) + value12));
        store<U32>(value13, 72, (load<U32>(value13, 72) + (value10 & ((4294967295u << (value12 & 31)) ^ 4294967295u))));
        value10 = value10 >> (value12 & 31);
        scratch3 = value6 - value12;
    }
    store<U32>(value18, 0, 16204u);
done210:;
    if (!value17) {
    done209:;
        value17 = 0u;
        value5 = value7;
        goto done195;
    }
    value5 = load<U32>(value13, 72);
    word0 = value5;
    value6 = value19 - value17;
    word1 = value6;
    if (word0 > word1) {
        value5 = value5 - value6;
        word0 = value5;
        if (word0 <= load<U32>(value13, 48)) goto done485;
        if (!load<U32>(value13, 7108)) goto done485;
        store<U32>(scratch2, 416, 387064u);
        store<U32>(value18, 0, 16209u);
        value6 = load<U32>(value18, 0);
        goto repeat191;
    done485:;
        value6 = load<U32>(value13, 52);
        word0 = value6;
        if (word0 < value5) {
            word0 = load<U32>(value13, 56);
            value5 = value5 - value6;
            word0 = word0 + (load<U32>(value13, 44) - value5);
            goto done486;
        }
        word0 = load<U32>(value13, 56) + (value6 - value5);
    done486:;
        value6 = word0;
        value12 = load<U32>(value13, 68);
        word0 = U32(value5 < value12) ? value5 : value12;
        goto done483;
    }
    value6 = value8 - value5;
    value12 = load<U32>(value13, 68);
    word0 = value12;
done483:;
    value5 = word0;
    value11 = U32(value5 < value17) ? value5 : value17;
    store<U32>(value13, 68, (value12 - value11));
    value14 = value11 - 1u;
    scratch16 = value11 & 7u;
    word0 = scratch16;
    if (!word0) {
        value12 = value11;
        goto done488;
    }
    value12 = value11 & 4294967288u;
    value5 = 0u;
    do {
        store<U8>(value8, 0, U32(load<U8>(value6, 0)));
        ++value8;
        ++value6;
        ++value5;
        word0 = value5;
    } while (word0 != scratch16);
done488:;
    if (value14 >= 7u) {
        do {
            store<U8>(value8, 0, U32(load<U8>(value6, 0)));
            store<U8>(value8, 1, U32(load<U8>(value6, 1)));
            store<U8>(value8, 2, U32(load<U8>(value6, 2)));
            store<U8>(value8, 3, U32(load<U8>(value6, 3)));
            store<U8>(value8, 4, U32(load<U8>(value6, 4)));
            store<U8>(value8, 5, U32(load<U8>(value6, 5)));
            store<U8>(value8, 6, U32(load<U8>(value6, 6)));
            store<U8>(value8, 7, U32(load<U8>(value6, 7)));
            value8 = value8 + 8u;
            value6 = value6 + 8u;
            value12 = value12 - 8u;
        } while (value12);
    }
    value17 = value17 - value11;
    if (load<U32>(value13, 68)) goto done207;
    store<U32>(value18, 0, 16200u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
done207:;
    value6 = load<U32>(value18, 0);
    goto repeat191;
done206:;
    value1 = value11 + value14;
    scratch3 = scratch3 + (value11 << 3);
    goto done199;
done205:;
    value1 = value5 + value6;
    scratch3 = value11 + (value6 << 3);
    goto done199;
done204:;
    value1 = value1 + value4;
    scratch3 = scratch3 + (value4 << 3);
    goto done199;
done203:;
    value1 = value11 + value14;
    scratch3 = scratch3 + (value11 << 3);
    goto done199;
done202:;
    value1 = value5 + value6;
    scratch3 = value11 + (value6 << 3);
    goto done199;
done201:;
    value1 = value1 + value4;
    scratch3 = scratch3 + (value4 << 3);
    goto done199;
done200:;
    value4 = 0u;
    value1 = value5;
    scratch3 = value11;
    value5 = value7;
    goto done195;
done199:;
    value4 = 0u;
    value5 = value7;
    goto done195;
done198:;
    word0 = 0u;
done197:;
    value4 = word0;
    value12 = value7;
done196:;
    value5 = value12;
done195:;
    store<U32>(scratch2, 408, value17);
    store<U32>(scratch2, 404, value8);
    store<U32>(scratch2, 396, value4);
    store<U32>(scratch2, 392, value1);
    store<U32>(value13, 64, scratch3);
    store<U32>(value13, 60, value10);
    if (load<U32>(value13, 44)) goto done494;
    word0 = value4;
    if (value17 == value19) goto done493;
    if (load<U32>(value18, 0) <= 16205u) goto done494;
    word0 = value4;
    goto done493;
done494:;
    scratch3 = load<U32>(scratch2, 420);
    value10 = load<U32>(scratch3, 56);
    if (value10) goto done495;
    word1 = load<U32>(scratch2, 432);
    word2 = 1u << (load<U32>(scratch3, 40) & 31);
    word4 = load<U32>(scratch2, 424);
    value10 = reinterpret_cast<U32(*)(U32, U32, U32)>(word4)(word1, word2, 1u);
    store<U32>(scratch3, 56, value10);
    if (value10) goto done495;
    scratch3 = 16210u;
    value22 = value18;
    goto done194;
done495:;
    value1 = load<U32>(scratch3, 44);
    word0 = value1;
    if (!word0) {
        store<U64>(scratch3, 48, 0ull);
        value1 = 1u << (load<U32>(scratch3, 40) & 31);
        store<U32>(scratch3, 44, value1);
    }
    value4 = value19 - value17;
    word0 = value4;
    if (word0 >= value1) {
        word0 = copymemory(value10, (value8 - value1), value1);
        store<U32>(scratch3, 52, 0u);
        store<U32>(scratch3, 48, load<U32>(scratch3, 44));
        goto done497;
    }
    value6 = load<U32>(scratch3, 52);
    word1 = value6;
    value1 = value1 - value6;
    value6 = value1 < value4;
    value1 = value6 ? value1 : value4;
    word0 = copymemory((value10 + word1), (value8 - value4), value1);
    if (value6) {
        word0 = load<U32>(scratch3, 56);
        value1 = value4 - value1;
        word0 = copymemory(word0, (value8 - value1), value1);
        store<U32>(scratch3, 52, value1);
        store<U32>(scratch3, 48, load<U32>(scratch3, 44));
        goto done497;
    }
    value4 = load<U32>(scratch3, 52) + value1;
    value6 = load<U32>(scratch3, 44);
    store<U32>(scratch3, 52, U32(U32(value4 == value6) ? 0u : value4));
    value4 = load<U32>(scratch3, 48);
    word1 = value4;
    if (value6 <= word1) goto done497;
    store<U32>(scratch3, 48, (value1 + value4));
done497:;
    value17 = load<U32>(scratch2, 408);
    word0 = load<U32>(scratch2, 396);
done493:;
    value1 = word0;
    store<U32>(scratch2, 400, (load<U32>(scratch2, 400) + (value58 - value1)));
    value1 = value19 - value17;
    store<U32>(scratch2, 412, (value1 + load<U32>(scratch2, 412)));
    store<U32>(value13, 32, (load<U32>(value13, 32) + value1));
    if (!(U32(load<U8>(value13, 12)) & 4u)) goto done500;
    if (value17 == value19) goto done500;
    scratch3 = load<U32>(scratch2, 404) - value1;
    value4 = load<U32>(value13, 28);
    word0 = value13;
    if (load<U32>(value13, 20)) {
        word1 = recordreaders767(value4, scratch3, value1);
        goto done501;
    }
    word1 = recordreaders2584(value4, scratch3, value1);
done501:;
    value1 = word1;
    store<U32>(word0, 28, word1);
    store<U32>(scratch2, 440, value1);
done500:;
    word1 = load<U32>(value13, 64);
    word1 = word1 + U32(U32(load<U32>(value13, 8) != 0u) << 6);
    value1 = load<U32>(value13, 4);
    word1 = word1 + U32(U32(value1 == 16191u) << 7);
    store<U32>(scratch2, 436, U32(word1 + U32(U32(value1 == 16199u) ? 256u : U32(U32(value1 == 16194u) << 8))));
    if (U32(value5 != 4294967291u) & U32(value5 >= 2u)) goto done170;
    value37 = (value29 - value17) + value37;
    if (!value17) goto repeat187;
    if (!load<U32>(scratch2, 424)) goto done503;
    value8 = load<U32>(scratch2, 428);
    word0 = value8;
    if (!word0) goto done503;
    value7 = load<U32>(scratch2, 420);
    word0 = value7;
    if (!word0) goto done503;
    if (load<U32>(value7, 0) != (scratch2 + 392u)) goto done503;
    if ((load<U32>(value7, 4) - 16180u) > 31u) goto done503;
    value1 = load<U32>(value7, 56);
    if (value1) {
        word0 = load<U32>(scratch2, 432);
        word1 = value1;
        word2 = value8;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value8 = load<U32>(scratch2, 428);
        value7 = load<U32>(scratch2, 420);
    }
    word0 = load<U32>(scratch2, 432);
    word1 = value7;
    word2 = value8;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U32>(scratch2, 420, 0u);
done503:;
    resizetextzeroed((scratch2 + 240u), value37);
    store<U32>(scratch2, 264, load<U32>(scratch2, 248));
    scratch3 = 1u;
    store<U8>(scratch2, 268, 1u);
    value93 = load<U64>(scratch2, 240);
    store<U64>(scratch2, 256, value93);
    value4 = load<U32>(scratch2, 260);
    value1 = U32(load<S8>(scratch2, 267));
    freeblock(value21);
    word1 = value1 & 255u;
    value1 = S32(value1) < 0;
    value6 = value1 ? value4 : word1;
    value8 = value1 ? U32(value93) : (scratch2 + 256u);
    goto done173;
done194:;
    store<U32>(value22, 0, scratch3);
    goto done170;
done193:;
    value1 = value6;
    value10 = 0u;
    scratch3 = 0u;
done192:;
    value5 = load<U32>(value13, 36);
    if (value5) {
        store<U32>(value5, 48, 1u);
        store<U32>(value5, 44, ((value12 >> 9) & 1u));
    }
    store<U32>(value13, 28, 0u);
    store<U32>(scratch2, 440, 0u);
    store<U32>(value18, 0, 16191u);
    value6 = load<U32>(value18, 0);
    goto repeat191;
branch188:;
    goto done47;
done186:;
    goto done47;
done175:;
    browserhooks436(423785u, 0u);
    __builtin_trap();
done174:;
    browserhooks436(423785u, 0u);
    __builtin_trap();
done173:;
    if (!(value6 != value45)) {
        if (!value31) goto done506;
        value4 = 0u;
        value7 = 0u;
        if ((value31 - 1u) >= 3u) {
            value5 = value31 & 4294967292u;
            do {
                value1 = value7 << 2;
                store<U32>((value33 + value1), 0u, (load<U32>((value1 + value8), 0u)));
                value6 = value1 | 4u;
                store<U32>((value33 + value6), 0u, (load<U32>((value6 + value8), 0u)));
                value6 = value1 | 8u;
                store<U32>((value33 + value6), 0u, (load<U32>((value6 + value8), 0u)));
                value1 = value1 | 12u;
                store<U32>((value33 + value1), 0u, (load<U32>((value1 + value8), 0u)));
                value7 = value7 + 4u;
                word0 = value7;
            } while (word0 != value5);
        }
        value1 = value31 & 3u;
        word0 = value1;
        if (!word0) goto done506;
        do {
            value5 = value7 << 2;
            store<U32>((value33 + value5), 0u, (load<U32>((value5 + value8), 0u)));
            ++value7;
            ++value4;
            word0 = value4;
        } while (word0 != value1);
    done506:;
        if (U32(S32(load<S8>(scratch2, 267)) < 0) & scratch3) {
            freeblock(load<U32>(scratch2, 256));
        }
        if (scratch3) goto done172;
        freeblock(value21);
    done172:;
        store<U32>(scratch2, 224, value33);
        store<U16>(scratch2, 232, value34);
        store<U32>(scratch2, 228, 0u);
        store<U64>(scratch2, 16, load<U64>(scratch2, 224));
        store<U32>(scratch2, 24, load<U32>(scratch2, 232));
        value89 = (value92 & 4294967295ull) | (value89 << (32ull & 63));
        store<U64>(scratch2, 216, value89);
        store<U64>(scratch2, 8, value89);
        indirect1098(load<U32>(scratch2, 304), (scratch2 + 8u));
        goto done141;
    }
    store<U32>(scratch2, 36, value45);
    store<U32>(scratch2, 32, value6);
    browserhooks436(366847u, (scratch2 + 32u));
    __builtin_trap();
done170:;
    strings858((scratch2 + 312u), load<U32>(scratch2, 416));
    goto done47;
done145:;
    word0 = U32(U32(S32(S8(value4)) < 0) ? value6 : value8) != 11u;
    if (word0) goto done141;
    if (comparetextbytes(value7, 380639u, 11u)) goto done141;
    value1 = load<U32>(scratch2, 304);
    value4 = load<U32>(value1, 116);
    value5 = load<U32>(value1, 124);
    value6 = load<U32>(value1, 120);
    value7 = load<U32>(value1, 128);
    store<U32>(scratch2, 264, 0u);
    store<U64>(scratch2, 256, 0ull);
    value1 = newblock(48u);
    scratch3 = allocblock(56u);
    store<U32>(value1, 44, 0u);
    store<U64>(value1, 36, 0ull);
    store<U64>(value1, 28, 0ull);
    store<U64>(value1, 20, 0ull);
    store<U64>(value1, 12, 0ull);
    store<U32>(value1, 8, scratch3);
    store<U64>(value1, 0, 8589934593ull);
    store<U64>(scratch3, 8, 9205357640488583168ull);
    store<U64>(scratch3, 0, 9205357640488583168ull);
    store<U32>(scratch3, 24, 4294967295u);
    store<U64>(scratch3, 16, 18446744073709551615ull);
    store<U32>(scratch2, 268, value1);
    owners999(scratch3, value1);
    value1 = load<U32>(value1, 8);
    store<U32>(value1, 24, 4294967295u);
    store<U64>(value1, 16, 18446744073709551615ull);
    store<F32>(value1, 12, (F32((value6 * value7))));
    store<F32>(value1, 8, (F32((value4 * value5))));
    store<U64>(value1, 0, 0ull);
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 7u);
    store<U32>(scratch2, 360, 372956u);
    store<U32>(scratch2, 312, value28);
    if (!value28) goto done515;
    store<U8>(scratch2, 240, 0u);
    value1 = scratch2 + 240u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 312u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value42;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 240)) goto done515;
    value1 = load<U32>(scratch2, 312);
    word0 = value1;
    if (!word0) goto done515;
    if (load<U32>(value1, 0) != 4u) goto done515;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done515;
    value12 = load<U32>(value1, 0);
    word0 = value12;
    value29 = load<U32>(value1, 4);
    word1 = value29;
    if (word0 == word1) goto done515;
repeat517:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 373075u);
    store<U32>(scratch2, 312, value12);
    if (value12) {
        value8 = 0u;
        store<U8>(scratch2, 240, 0u);
        value1 = scratch2 + 240u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 312u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 328, (scratch2 + 392u));
        word0 = scratch2 + 328u;
        word1 = scratch2 + 360u;
        word2 = value23;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        word0 = 0u;
        if (load<U8>(scratch2, 240)) goto done520;
        word0 = 0u;
        value1 = load<U32>(scratch2, 312);
        word1 = value1;
        if (!word1) goto done520;
        word0 = 0u;
        if (load<U32>(value1, 0) != 3u) goto done520;
        word0 = load<U32>(value1, 8);
    done520:;
        value7 = word0;
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 4u);
        store<U32>(scratch2, 360, 394846u);
        store<U32>(scratch2, 312, value12);
        store<U8>(scratch2, 240, 0u);
        value1 = scratch2 + 240u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 312u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 328, (scratch2 + 392u));
        word0 = scratch2 + 328u;
        word1 = scratch2 + 360u;
        word2 = value23;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 240)) goto done518;
        value1 = load<U32>(scratch2, 312);
        word0 = value1;
        if (!word0) goto done518;
        if (load<U32>(value1, 0) != 3u) goto done518;
        value8 = load<U32>(value1, 8);
        goto done518;
    }
    value7 = 0u;
    value8 = 0u;
done518:;
    value11 = value7 ? value7 : value8;
    word0 = value11;
    if (!word0) goto done521;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 312, value12);
    if (!value12) goto branch525;
    scratch3 = 0u;
    store<U8>(scratch2, 240, 0u);
    value1 = scratch2 + 240u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 312u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 240)) goto done526;
    value1 = load<U32>(scratch2, 312);
    word0 = value1;
    if (!word0) goto done526;
    if (load<U32>(value1, 0) != 3u) goto done526;
    scratch3 = load<U32>(value1, 8);
done526:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 365053u);
    store<U32>(scratch2, 312, value12);
    store<U8>(scratch2, 240, 0u);
    value1 = scratch2 + 240u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 312u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 240)) goto done528;
    value1 = load<U32>(scratch2, 312);
    word0 = value1;
    if (!word0) goto done528;
    value4 = load<U32>(value1, 0);
    word0 = value4;
    if ((word0 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done529;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        goto done529;
    }
    if (value4 != 3u) goto done528;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value102 = values460((word2 ? word0 : value1));
done529:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 364939u);
    real0 = F32(value102);
    goto done527;
done528:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 364939u);
    real0 = 0.0f;
done527:;
    value69 = real0;
    store<U32>(scratch2, 312, value12);
    store<U8>(scratch2, 240, 0u);
    value1 = scratch2 + 240u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 312u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 240)) goto done533;
    value1 = load<U32>(scratch2, 312);
    word0 = value1;
    if (!word0) goto done533;
    value4 = load<U32>(value1, 0);
    word0 = value4;
    if ((word0 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done534;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        goto done534;
    }
    if (value4 != 3u) goto done533;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value102 = values460((word2 ? word0 : value1));
done534:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 3u);
    store<U32>(scratch2, 360, 399411u);
    real0 = F32(value102);
    goto done532;
done533:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 3u);
    store<U32>(scratch2, 360, 399411u);
    real0 = 0.0f;
done532:;
    value68 = real0;
    store<U32>(scratch2, 312, value12);
    store<U8>(scratch2, 240, 0u);
    value1 = scratch2 + 240u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 312u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value56;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 240)) goto done524;
    value1 = load<U32>(scratch2, 312);
    word0 = value1;
    if (!word0) goto done524;
    switch ((load<U32>(value1, 0) - 3u)) {
        case 0: goto done539;
        case 1: goto done524;
        case 2: goto done524;
        case 3: goto done540;
        default: goto done524;
    }
done540:;
    wide0 = load<U64>(value1, 8);
    goto done538;
done539:;
    value1 = load<U32>(value1, 8);
    word1 = load<U32>(value1, 0);
    value4 = load<U8>(value1, 11);
    value5 = S32(S8(value4)) < 0;
    value6 = value5 ? word1 : value1;
    word3 = load<U32>(value1, 4);
    recordwriters2583((scratch2 + 328u), value6, (value6 + (value5 ? word3 : value4)), (scratch2 + 392u));
    value1 = load<U32>(scratch2, 332);
    word0 = value1;
    if (word0 == 68u) goto done524;
    if (value1 == 28u) goto done524;
    wide0 = load<U64>(scratch2, 392);
done538:;
    value1 = U32(wide0);
    if (value1) {
        scratch3 = value1 & 268435455u;
        value4 = load<U32>(scratch2, 304);
        value5 = load<U32>(value4, 104);
        word0 = value5;
        if (!word0) goto done542;
        value7 = load<U32>(value4, 112);
        value4 = value7 + (value5 << 3);
        value5 = value1 >> 31;
        value6 = (value1 >> 28) & 1u;
        value8 = (value1 >> 29) & 1u;
        value11 = (value1 >> 30) & 1u;
        do {
            value10 = load<U32>(value7, 0);
            word1 = value10;
            if (scratch3 < word1) goto done544;
            value10 = scratch3 - value10;
            word0 = value10;
            value17 = load<U32>(value7, 4);
            word1 = value17;
            if (word0 >= load<U32>(word1, 0)) goto done544;
            value4 = load<U32>(value17, 8) + (value10 * 920u);
            word0 = value4;
            if (!load<U8>(word0, 912)) goto done542;
            store<U8>(scratch2, 320, 1u);
            store<U8>(scratch2, 319, value6);
            store<U8>(scratch2, 318, value8);
            store<U8>(scratch2, 317, value11);
            store<U8>(scratch2, 316, value5);
            store<U32>(scratch2, 312, value4);
            store<U8>(scratch2, 368, 0u);
            store<U32>(scratch2, 364, 5u);
            store<U32>(scratch2, 360, 388414u);
            store<U32>(scratch2, 240, value12);
            store<U8>(scratch2, 200, 0u);
            value1 = scratch2 + 200u;
            store<U32>(scratch2, 404, value1);
            scratch3 = scratch2 + 240u;
            store<U32>(scratch2, 400, scratch3);
            store<U32>(scratch2, 396, value1);
            store<U32>(scratch2, 392, scratch3);
            store<U32>(scratch2, 328, (scratch2 + 392u));
            word0 = scratch2 + 328u;
            word1 = scratch2 + 360u;
            word2 = value26;
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(scratch2, 200)) goto done523;
            value1 = load<U32>(scratch2, 240);
            if (value1) goto done537;
            goto done523;
        done544:;
            value7 = value7 + 8u;
            word0 = value7;
        } while (word0 != value4);
    done542:;
        store<U32>(scratch2, 112, scratch3);
        recordwriters381(366817u, (scratch2 + 112u));
    }
    store<U8>(scratch2, 320, 0u);
    store<U8>(scratch2, 312, 0u);
    store<U32>(scratch2, 96, value1);
    browserhooks436(366794u, (scratch2 + 96u));
    __builtin_trap();
done537:;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            real0 = F32(load<F64>(value1, 8));
            goto done522;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        real0 = F32(value102);
        goto done522;
    }
    if (scratch3 != 3u) goto done523;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    real0 = F32((values460((word2 ? word0 : value1))));
    goto done522;
branch525:;
    scratch3 = 0u;
    value68 = 0.0f;
    value69 = 0.0f;
done524:;
    store<U32>(scratch2, 336, 0u);
    store<U64>(scratch2, 328, 0ull);
    store<U32>(scratch2, 320, 0u);
    store<U64>(scratch2, 312, 0ull);
    store<U32>(scratch2, 248, 0u);
    store<U64>(scratch2, 240, 0ull);
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 7u);
    store<U32>(scratch2, 360, 383566u);
    store<U32>(scratch2, 184, value12);
    real0 = value68;
    if (!value12) goto branch553;
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 184u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word1 = scratch2 + 200u;
    word2 = scratch2 + 360u;
    word3 = value42;
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    if (load<U8>(scratch2, 488)) goto done554;
    value1 = load<U32>(scratch2, 184);
    word1 = value1;
    if (!word1) goto done554;
    if (load<U32>(value1, 0) != 4u) goto done554;
    value1 = load<U32>(value1, 8);
    word1 = value1;
    if (!word1) goto done554;
    value4 = load<U32>(value1, 0);
    word1 = value4;
    value10 = load<U32>(value1, 4);
    word2 = value10;
    if (word1 == word2) {
        value8 = load<U32>(scratch2, 320);
        value7 = load<U32>(scratch2, 316);
        value6 = load<U32>(scratch2, 312);
        goto done548;
    }
    value70 = value69 + 0.0f;
    do {
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 1u);
        store<U32>(scratch2, 360, 365053u);
        store<U32>(scratch2, 184, value4);
        real1 = value68;
        if (value4) {
            store<U8>(scratch2, 488, 0u);
            value1 = scratch2 + 488u;
            store<U32>(scratch2, 404, value1);
            value5 = scratch2 + 184u;
            store<U32>(scratch2, 400, value5);
            store<U32>(scratch2, 396, value1);
            store<U32>(scratch2, 392, value5);
            store<U32>(scratch2, 200, (scratch2 + 392u));
            word2 = scratch2 + 200u;
            word3 = scratch2 + 360u;
            reinterpret_cast<void(*)(U32, U32)>(value26)(word2, word3);
            if (load<U8>(scratch2, 488)) goto done561;
            value1 = load<U32>(scratch2, 184);
            word2 = value1;
            if (!word2) goto done561;
            value5 = load<U32>(value1, 0);
            word2 = value5;
            if ((word2 & 4294967291u) == 2u) {
                if (value5 != 6u) {
                    value102 = load<F64>(value1, 8);
                    goto done562;
                }
                store<U32>(value1, 0, 2u);
                value102 = F64(S64(load<U64>(value1, 8)));
                store<F64>(value1, 8, value102);
                goto done562;
            }
            if (value5 != 3u) goto done561;
            value1 = load<U32>(value1, 8);
            word2 = load<U32>(value1, 0);
            word4 = S32(load<S8>(value1, 11)) < 0;
            value102 = values460((word4 ? word2 : value1));
        done562:;
            store<U8>(scratch2, 208, 0u);
            store<U32>(scratch2, 204, 1u);
            store<U32>(scratch2, 200, 364939u);
            real2 = value69 + F32(value102);
            goto done560;
        done561:;
            store<U8>(scratch2, 208, 0u);
            store<U32>(scratch2, 204, 1u);
            store<U32>(scratch2, 200, 364939u);
            real2 = value70;
        done560:;
            value74 = real2;
            store<U32>(scratch2, 488, value4);
            store<U8>(scratch2, 136, 0u);
            value1 = scratch2 + 136u;
            store<U32>(scratch2, 404, value1);
            value5 = scratch2 + 488u;
            store<U32>(scratch2, 400, value5);
            store<U32>(scratch2, 396, value1);
            store<U32>(scratch2, 392, value5);
            store<U32>(scratch2, 184, (scratch2 + 392u));
            word2 = scratch2 + 184u;
            word3 = scratch2 + 200u;
            reinterpret_cast<void(*)(U32, U32)>(value26)(word2, word3);
            if (load<U8>(scratch2, 136)) goto done558;
            value1 = load<U32>(scratch2, 488);
            word2 = value1;
            if (!word2) goto done558;
            value5 = load<U32>(value1, 0);
            word2 = value5;
            if ((word2 & 4294967291u) == 2u) {
                if (value5 != 6u) {
                    real2 = F32(load<F64>(value1, 8));
                    goto done557;
                }
                store<U32>(value1, 0, 2u);
                value102 = F64(S64(load<U64>(value1, 8)));
                store<F64>(value1, 8, value102);
                real2 = F32(value102);
                goto done557;
            }
            if (value5 != 3u) goto done558;
            value1 = load<U32>(value1, 8);
            word2 = load<U32>(value1, 0);
            word4 = S32(load<S8>(value1, 11)) < 0;
            real2 = F32((values460((word4 ? word2 : value1))));
            goto done557;
        }
        store<U8>(scratch2, 208, 0u);
        store<U32>(scratch2, 204, 1u);
        store<U32>(scratch2, 200, 364939u);
        value74 = value70;
    done558:;
        real2 = 0.0f;
    done557:;
        value73 = real1 + real2;
        value7 = load<U32>(scratch2, 316);
        word1 = value7;
        value1 = load<U32>(scratch2, 312);
        value6 = value1 + 1u;
        word2 = value6;
        if (word1 >= word2) {
            value8 = load<U32>(scratch2, 320);
            goto done567;
        }
        value8 = value7 ? (value7 << 1) : 8u;
        do {
            value7 = value8;
            value8 = value7 << 1;
        } while (value6 > value7);
        value5 = load<U32>(scratch2, 320);
        value8 = allocblock((value7 << 3));
        value17 = copymemory(value8, value5, (value1 << 3));
        freeblock(value5);
        store<U32>(scratch2, 320, value17);
        store<U32>(scratch2, 316, value7);
    done567:;
        value1 = value8 + (value1 << 3);
        store<F32>(value1, 4, value73);
        store<F32>(value1, 0, value74);
        store<U32>(scratch2, 312, value6);
        value4 = value4 + 16u;
        word2 = value4;
    } while (value10 != word2);
    goto done548;
done554:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 370330u);
    store<U32>(scratch2, 184, value12);
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 184u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word1 = scratch2 + 200u;
    word2 = scratch2 + 360u;
    word3 = value43;
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    if (load<U8>(scratch2, 488)) goto done570;
    value1 = load<U32>(scratch2, 184);
    word1 = value1;
    if (!word1) goto done570;
    switch (load<U32>(value1, 0)) {
        case 0: goto done570;
        case 1: goto done572;
        case 2: goto done571;
        case 3: goto done573;
        case 4: goto done550;
        case 5: goto done550;
        case 6: goto done574;
        default: goto done550;
    }
done574:;
    if (!U32(!load<U64>(value1, 8))) goto done550;
    goto done570;
done573:;
    value1 = load<U32>(value1, 8);
    word1 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    if (U32(S32(S8(value1)) < 0) ? word1 : value1) goto done550;
    goto done570;
done572:;
    if (!load<U8>(value1, 8)) goto done570;
    goto done550;
done571:;
    if (load<F64>(value1, 8) != 0.0) goto done550;
done570:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 388414u);
    store<U32>(scratch2, 184, value12);
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 184u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word1 = scratch2 + 200u;
    word2 = scratch2 + 360u;
    word3 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    if (load<U8>(scratch2, 488)) goto done576;
    value1 = load<U32>(scratch2, 184);
    word1 = value1;
    if (!word1) goto done576;
    value4 = load<U32>(value1, 0);
    word1 = value4;
    if ((word1 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done577;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        goto done577;
    }
    if (value4 != 3u) goto done576;
    value1 = load<U32>(value1, 8);
    word1 = load<U32>(value1, 0);
    word3 = S32(load<S8>(value1, 11)) < 0;
    value102 = values460((word3 ? word1 : value1));
done577:;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 6u);
    store<U32>(scratch2, 200, 370732u);
    real1 = F32(value102);
    goto done575;
done576:;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 6u);
    store<U32>(scratch2, 200, 370732u);
    real1 = 0.0f;
done575:;
    value80 = real1;
    store<U32>(scratch2, 488, value12);
    store<U8>(scratch2, 136, 0u);
    value1 = scratch2 + 136u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 488u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 184, (scratch2 + 392u));
    word1 = scratch2 + 184u;
    word2 = scratch2 + 200u;
    word3 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    if (load<U8>(scratch2, 136)) goto done552;
    value1 = load<U32>(scratch2, 488);
    word1 = value1;
    if (!word1) goto done552;
    value4 = load<U32>(value1, 0);
    word1 = value4;
    if ((word1 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            real1 = F32(load<F64>(value1, 8));
            goto done551;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        real1 = F32(value102);
        goto done551;
    }
    if (value4 != 3u) goto done552;
    value1 = load<U32>(value1, 8);
    word1 = load<U32>(value1, 0);
    word3 = S32(load<S8>(value1, 11)) < 0;
    real1 = F32((values460((word3 ? word1 : value1))));
    goto done551;
branch553:;
    value80 = 0.0f;
done552:;
    real1 = 0.0f;
done551:;
    value81 = real1;
    value71 = real0 + real1;
    value70 = value69 + value80;
    value1 = load<U32>(scratch2, 332);
    word0 = value1;
    value5 = load<U32>(scratch2, 328);
    value4 = value5 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value8 = load<U32>(scratch2, 336);
        goto done582;
    }
    value8 = value1 ? (value1 << 1) : 2u;
    do {
        value1 = value8;
        value8 = value1 << 1;
    } while (value1 < value4);
    value6 = load<U32>(scratch2, 336);
    value8 = allocblock((value1 * 24u));
    value7 = copymemory(value8, value6, (value5 * 24u));
    freeblock(value6);
    store<U32>(scratch2, 336, value7);
    store<U32>(scratch2, 332, value1);
done582:;
    value1 = value8 + (value5 * 24u);
    store<F32>(value1, 16, value69);
    store<F32>(value1, 8, value70);
    store<F32>(value1, 4, value68);
    store<F32>(value1, 0, value69);
    store<F32>(value1, 20, value71);
    store<F32>(value1, 12, value68);
    store<U32>(scratch2, 328, value4);
    value1 = load<U32>(scratch2, 332);
    word0 = value1;
    value5 = value5 + 2u;
    word1 = value5;
    if (word0 >= word1) {
        value8 = load<U32>(scratch2, 336);
        goto done585;
    }
    value8 = value1 ? (value1 << 1) : 2u;
    do {
        value1 = value8;
        value8 = value1 << 1;
    } while (value1 < value5);
    value6 = load<U32>(scratch2, 336);
    value8 = allocblock((value1 * 24u));
    value7 = copymemory(value8, value6, (value4 * 24u));
    freeblock(value6);
    store<U32>(scratch2, 336, value7);
    store<U32>(scratch2, 332, value1);
done585:;
    value1 = value8 + (value4 * 24u);
    store<F32>(value1, 16, value70);
    store<F32>(value1, 8, value69);
    store<F32>(value1, 4, value68);
    store<F32>(value1, 0, value70);
    store<F32>(value1, 20, value71);
    store<F32>(value1, 12, value71);
    store<U32>(scratch2, 328, value5);
    value71 = value68;
    word0 = 0u;
    goto done549;
done550:;
    value1 = load<U32>(scratch2, 332);
    word0 = value1;
    value4 = load<U32>(scratch2, 328);
    value5 = value4 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value8 = load<U32>(scratch2, 336);
        goto done588;
    }
    value8 = value1 ? (value1 << 1) : 2u;
    do {
        value1 = value8;
        value8 = value1 << 1;
    } while (value1 < value5);
    value6 = load<U32>(scratch2, 336);
    value8 = allocblock((value1 * 24u));
    value7 = copymemory(value8, value6, (value4 * 24u));
    freeblock(value6);
    store<U32>(scratch2, 336, value7);
    store<U32>(scratch2, 332, value1);
done588:;
    value1 = value8 + (value4 * 24u);
    store<F32>(value1, 16, value69);
    store<F32>(value1, 8, value69);
    store<F32>(value1, 4, value68);
    store<F32>(value1, 0, value69);
    store<F32>(value1, 20, value68);
    store<F32>(value1, 12, value68);
    store<U32>(scratch2, 328, value5);
    value80 = 0.0f;
    value71 = value68;
    value81 = 0.0f;
    word0 = 0u;
done549:;
    value4 = word0;
    value17 = 0u;
    real0 = value69;
    goto done547;
done548:;
    value14 = allocblock(60u);
    store<U32>(value14, 8, value8);
    store<U32>(value14, 4, value7);
    store<U32>(value14, 0, value6);
    store<U32>(scratch2, 320, 0u);
    store<U64>(scratch2, 312, 0ull);
    store<U64>(scratch2, 400, 0ull);
    store<U64>(scratch2, 448, 0ull);
    store<U64>(scratch2, 392, 0ull);
    store<U32>(scratch2, 476, 0u);
    store<U64>(scratch2, 468, 0ull);
    value1 = (value6 * 3u) >> 1;
    value1 = U32(value1 > 1u) ? value1 : 1u;
    store<U32>(scratch2, 464, value1);
    store<U32>(scratch2, 460, value1);
    store<U32>(scratch2, 456, 0u);
    store<U32>(scratch2, 404, 0u);
    value8 = 16u;
    value4 = value6 << 1;
    if (value4) {
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value4);
        value4 = allocblock((value1 << 2));
        freeblock(0u);
        store<U32>(scratch2, 400, value4);
        store<U32>(scratch2, 396, value1);
    }
    value1 = recordwriters2582((scratch2 + 392u), value14);
    word0 = value1;
    if (!word0) goto done594;
    value7 = load<U32>(value1, 28);
    word0 = value7;
    if (word0 == load<U32>(value1, 24)) goto done594;
    value4 = 80u - value6;
    store<U8>(scratch2, 408, (value4 >> 31));
    if (S32(value4) < 0) {
        value102 = load<F64>(value1, 16);
        value103 = value102;
        decimal0 = value103;
        value104 = load<F64>(value1, 8);
        value105 = value104;
        decimal0 = value105;
        do {
            value106 = load<F64>(value7, 16);
            value102 = U32(value102 < value106) ? value106 : value102;
            value107 = load<F64>(value7, 8);
            value104 = U32(value104 < value107) ? value107 : value104;
            value103 = U32(value103 > value106) ? value106 : value103;
            value105 = U32(value105 > value107) ? value107 : value105;
            value7 = load<U32>(value7, 28);
            word0 = value7;
        } while (word0 != value1);
        store<F64>(scratch2, 440, value102);
        store<F64>(scratch2, 432, value103);
        store<F64>(scratch2, 424, value104);
        store<F64>(scratch2, 416, value105);
        value102 = value102 - value103;
        value103 = value104 - value105;
        value102 = U32(value102 > value103) ? value102 : value103;
        store<F64>(scratch2, 448, (U32(value102 != 0.0) ? (32767.0 / value102) : 0.0));
    }
    owners1290((scratch2 + 392u), value1);
    value1 = load<U32>(scratch2, 468);
    if (value1) {
        value7 = load<U32>(scratch2, 476);
        value1 = value7 + (value1 << 2);
        do {
            freeblock(load<U32>(value7, 0));
            value7 = value7 + 4u;
            word0 = value7;
        } while (word0 != value1);
    }
    store<U32>(scratch2, 468, 0u);
    value6 = load<U32>(scratch2, 476);
    value5 = load<U32>(scratch2, 400);
    scratch16 = load<U32>(scratch2, 392);
    goto done593;
done594:;
    value6 = load<U32>(scratch2, 476);
    value5 = load<U32>(scratch2, 400);
    scratch16 = load<U32>(scratch2, 392);
    value1 = load<U32>(scratch2, 468);
    word0 = value1;
    if (!word0) goto done593;
    value1 = value6 + (value1 << 2);
    value7 = value6;
    do {
        freeblock(load<U32>(value7, 0));
        value7 = value7 + 4u;
        word0 = value7;
    } while (word0 != value1);
done593:;
    freeblock(value6);
    freeblock(0u);
    if (scratch16 >= 3u) {
        value4 = 0u;
        value7 = 2u;
        value10 = load<U32>(scratch2, 328);
        do {
            value1 = load<U32>(value14, 8);
            value17 = value1 + ((load<U32>((value5 + (value7 << 2)), 0u)) << 3);
            value6 = value5 + (value4 << 2);
            value19 = value1 + (load<U32>(value6, 0) << 3);
            value21 = value1 + (load<U32>(value6, 4) << 3);
            value6 = load<U32>(scratch2, 332);
            word0 = value6;
            value1 = value10 + 1u;
            word1 = value1;
            if (word0 >= word1) {
                value8 = load<U32>(scratch2, 336);
                goto done602;
            }
            value8 = value6 ? (value6 << 1) : 2u;
            do {
                value6 = value8;
                value8 = value6 << 1;
            } while (value1 > value6);
            value7 = load<U32>(scratch2, 336);
            value8 = allocblock((value6 * 24u));
            value18 = copymemory(value8, value7, (value10 * 24u));
            freeblock(value7);
            store<U32>(scratch2, 336, value18);
            store<U32>(scratch2, 332, value6);
        done602:;
            value6 = value8 + (value10 * 24u);
            store<U64>(value6, 0, 0ull);
            store<U64>(value6, 16, 0ull);
            store<U64>(value6, 8, 0ull);
            store<U64>(value6, 0, load<U64>(value19, 0));
            store<U64>(value6, 8, load<U64>(value21, 0));
            store<U64>(value6, 16, load<U64>(value17, 0));
            store<U32>(scratch2, 328, value1);
            value7 = value4 + 5u;
            value10 = value1;
            value4 = value4 + 3u;
        } while (value7 < scratch16);
    }
    value6 = 0u;
    if (!scratch16) {
        value17 = 0u;
        value7 = 0u;
        value8 = 0u;
        goto done605;
    }
    value10 = value5 + (scratch16 << 2);
    value4 = value5;
    value7 = 0u;
    value17 = 0u;
    do {
        value19 = load<U32>(value4, 0);
        if (value6 >= value7) {
            value8 = value7 ? (value7 << 1) : 16u;
            do {
                value7 = value8;
                value8 = value7 << 1;
            } while (value6 >= value7);
            word0 = allocblock((value7 << 2));
            value1 = copymemory(word0, value17, (value6 << 2));
            freeblock(value17);
            value17 = value1;
        }
        store<U32>((value17 + (value6 << 2)), 0u, value19);
        value8 = value6 + 1u;
        value6 = value8;
        word0 = value6;
        value4 = value4 + 4u;
        word0 = value4;
    } while (word0 != value10);
done605:;
    store<U32>(scratch2, 248, value17);
    store<U32>(scratch2, 244, value7);
    store<U32>(scratch2, 240, value8);
    if (value14 != (scratch2 + 312u)) {
        store<U32>(scratch2, 312, 0u);
        freeblock(load<U32>(scratch2, 320));
        store<U32>(scratch2, 312, load<U32>(value14, 0));
        store<U32>(scratch2, 316, load<U32>(value14, 4));
        store<U32>(scratch2, 320, load<U32>(value14, 8));
        store<U32>(value14, 8, 0u);
        store<U64>(value14, 0, 0ull);
    }
    freeblock(value5);
    store<U32>(value14, 0, 0u);
    freeblock(load<U32>(value14, 8));
    freeblock(value14);
    value4 = 1u;
    word0 = U32(__builtin_bit_cast(U32, value78)) & 4294967040u;
    real0 = __builtin_bit_cast(F32, word0);
done547:;
    value78 = real0;
    value6 = load<U32>(value11, 4);
    word0 = value6;
    value7 = load<U8>(value11, 11);
    word1 = value7;
    value8 = S32((value7 << 24)) >> (24 & 31);
    word2 = value8;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 9u) {
        if (!comparetextbytes(value11, 383433u, 9u)) goto done615;
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        value6 = load<U32>(value11, 4);
    }
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) == 13u;
    if (!(!word0)) {
        if (!comparetextbytes(value11, 383429u, 13u)) goto done615;
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        value6 = load<U32>(value11, 4);
    }
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) == 12u;
    if (!(word0)) {
        goto done613;
    done615:;
        value14 = 0u;
        value20 = 0u;
        value8 = load<U32>(value11, 4);
        word0 = value8;
        value7 = load<U8>(value11, 11);
        word1 = value7;
        value6 = S32((value7 << 24)) >> (24 & 31);
        word2 = value6;
        if (U32(U32(S32(word2) < 0) ? word0 : word1) == 9u) {
            value20 = U32(!comparetextbytes(value11, 383433u, 9u));
            value8 = load<U32>(value11, 4);
            value7 = load<U8>(value11, 11);
            value6 = value7;
            word0 = value6;
        }
        word0 = U32(U32(S32(S8(value6)) < 0) ? value8 : value7) == 13u;
        if (!(!word0)) {
            value14 = U32(!comparetextbytes(value11, 383429u, 13u));
        }
        if (!value4) {
            store<F64>(scratch2, 400, F64(value71));
            store<F64>(scratch2, 392, F64(value78));
            value68 = value71 + value81;
            store<F64>(scratch2, 416, F64(value68));
            value69 = value78 + value80;
            store<F64>(scratch2, 408, F64(value69));
            if (value20) {
                owners2581((load<U32>(scratch2, 304) + 236u), (scratch2 + 392u));
            }
            scratch3 = load<U32>(scratch2, 304);
            value1 = load<U32>(scratch3, 252);
            word0 = value1;
            value4 = load<U32>(scratch3, 248);
            value5 = value4 + 1u;
            word1 = value5;
            if (word0 >= word1) {
                value8 = load<U32>(scratch3, 256);
                goto done622;
            }
            value8 = value1 ? (value1 << 1) : 1u;
            do {
                value1 = value8;
                value8 = value1 << 1;
            } while (value1 < value5);
            value6 = load<U32>(scratch3, 256);
            value8 = allocblock((value1 * 296u));
            value7 = copymemory(value8, value6, (value4 * 296u));
            freeblock(value6);
            store<U32>(scratch3, 256, value7);
            store<U32>(scratch3, 252, value1);
        done622:;
            value89 = load<U64>(scratch2, 400);
            value92 = load<U64>(scratch2, 408);
            value93 = load<U64>(scratch2, 416);
            value101 = load<U64>(scratch2, 392);
            value1 = value8 + (value4 * 296u);
            store<U64>(value1, 272, 0ull);
            store<U64>(value1, 280, 0ull);
            store<U64>(value1, 0, value101);
            store<U8>(value1, 264, 0u);
            store<U8>(value1, 288, value14);
            store<U64>(value1, 24, value93);
            store<U64>(value1, 16, value92);
            store<U64>(value1, 8, value89);
            store<F32>(value1, 276, value71);
            store<F32>(value1, 272, value78);
            store<F32>(value1, 280, (value69 - value78));
            store<F32>(value1, 284, (value68 - value71));
            store<U32>(scratch3, 248, value5);
            goto done612;
        }
        owners2580((scratch2 + 392u), (scratch2 + 312u), (scratch2 + 240u));
        value1 = load<U32>(scratch2, 400);
        scratch3 = load<U32>(scratch2, 392);
        if (scratch3) {
            value10 = value1 + (scratch3 * 264u);
            value8 = value1;
            do {
                value4 = load<U32>(scratch2, 304);
                scratch3 = load<U32>(value4, 252);
                word0 = scratch3;
                value5 = load<U32>(value4, 248);
                value11 = value5 + 1u;
                word1 = value11;
                if (word0 >= word1) {
                    value6 = load<U32>(value4, 256);
                    goto done627;
                }
                value6 = scratch3 ? (scratch3 << 1) : 1u;
                do {
                    scratch3 = value6;
                    value6 = scratch3 << 1;
                } while (scratch3 < value11);
                value7 = load<U32>(value4, 256);
                value6 = allocblock((scratch3 * 296u));
                value19 = copymemory(value6, value7, (value5 * 296u));
                freeblock(value7);
                store<U32>(value4, 256, value19);
                store<U32>(value4, 252, scratch3);
            done627:;
                scratch3 = copymemory((value6 + (value5 * 296u)), value8, 264u);
                store<U64>(scratch3, 272, 0ull);
                value7 = 1u;
                store<U8>(scratch3, 264, 1u);
                store<U64>(scratch3, 280, 0ull);
                store<U8>(scratch3, 288, value14);
                value102 = load<F64>(value8, 16);
                value103 = load<F64>(value8, 8);
                store<U64>(scratch3, 280, 0ull);
                value68 = F32(value102);
                store<F32>(scratch3, 276, value68);
                value69 = F32(value103);
                store<F32>(scratch3, 272, value69);
                if (load<U32>(value8, 0) >= 2u) {
                    value70 = 0.0f;
                    value75 = 0.0f;
                    do {
                        value5 = value8 + (value7 << 4);
                        value102 = load<F64>(value5, 16);
                        value72 = F32(load<F64>(value5, 8));
                        value74 = U32(value69 > value72) ? value72 : value69;
                        store<F32>(scratch3, 272, value74);
                        value79 = F32(value102);
                        value73 = U32(value68 > value79) ? value79 : value68;
                        store<F32>(scratch3, 276, value73);
                        value72 = value72 + 0.0f;
                        value69 = value75 + value69;
                        value75 = (U32(value69 < value72) ? value72 : value69) - value74;
                        store<F32>(scratch3, 280, value75);
                        value69 = value79 + 0.0f;
                        value68 = value70 + value68;
                        value70 = (U32(value68 < value69) ? value69 : value68) - value73;
                        store<F32>(scratch3, 284, value70);
                        value68 = value73;
                        value69 = value74;
                        ++value7;
                        word0 = value7;
                    } while (word0 < load<U32>(value8, 0));
                }
                store<U32>(value4, 248, value11);
                value8 = value8 + 264u;
                word0 = value8;
            } while (word0 != value10);
        }
        freeblock(value1);
        if (!value20) goto done612;
        owners2579((load<U32>(scratch2, 304) + 236u), (scratch2 + 312u));
        goto done612;
    }
    if (!(!comparetextbytes(value11, 402384u, 12u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done613;
    }
    if (!value4) {
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 10u);
        store<U32>(scratch2, 360, 375730u);
        store<U32>(scratch2, 184, value12);
        if (!value12) goto done636;
        store<U8>(scratch2, 488, 0u);
        value1 = scratch2 + 488u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 184u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 200, (scratch2 + 392u));
        word0 = scratch2 + 200u;
        word1 = scratch2 + 360u;
        word2 = value35;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 488)) goto done636;
        value1 = load<U32>(scratch2, 184);
        word0 = value1;
        if (!word0) goto done636;
        if (!(load<U32>(value1, 0) == 4u)) {
        done636:;
            value10 = 0u;
            goto done634;
        }
        value1 = load<U32>(value1, 8);
        word0 = value1;
        if (!word0) {
            value10 = 0u;
            goto done634;
        }
        value10 = 0u;
        value7 = load<U32>(value1, 0);
        word0 = value7;
        value4 = load<U32>(value1, 4);
        word1 = value4;
        if (word0 == word1) goto done634;
        do {
            store<U8>(scratch2, 368, 0u);
            store<U32>(scratch2, 364, 4u);
            store<U32>(scratch2, 360, 395326u);
            store<U32>(scratch2, 184, value7);
            if (!value7) goto done639;
            store<U8>(scratch2, 488, 0u);
            value1 = scratch2 + 488u;
            store<U32>(scratch2, 404, value1);
            scratch3 = scratch2 + 184u;
            store<U32>(scratch2, 400, scratch3);
            store<U32>(scratch2, 396, value1);
            store<U32>(scratch2, 392, scratch3);
            store<U32>(scratch2, 200, (scratch2 + 392u));
            word0 = scratch2 + 200u;
            word1 = scratch2 + 360u;
            word2 = value23;
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(scratch2, 488)) goto done639;
            value1 = load<U32>(scratch2, 184);
            word0 = value1;
            if (!word0) goto done639;
            if (load<U32>(value1, 0) != 3u) goto done639;
            value1 = load<U32>(value1, 8);
            word0 = value1;
            if (!word0) goto done639;
            word0 = load<U32>(value1, 4);
            scratch3 = load<U8>(value1, 11);
            word0 = U32(U32(S32(S8(scratch3)) < 0) ? word0 : scratch3) != 7u;
            if (word0) goto done639;
            if (comparetextbytes(value1, 382945u, 7u)) goto done639;
            store<U8>(scratch2, 368, 0u);
            store<U32>(scratch2, 364, 5u);
            store<U32>(scratch2, 360, 393970u);
            store<U32>(scratch2, 184, value7);
            store<U8>(scratch2, 488, 0u);
            value1 = scratch2 + 488u;
            store<U32>(scratch2, 404, value1);
            scratch3 = scratch2 + 184u;
            store<U32>(scratch2, 400, scratch3);
            store<U32>(scratch2, 396, value1);
            store<U32>(scratch2, 392, scratch3);
            store<U32>(scratch2, 200, (scratch2 + 392u));
            word0 = scratch2 + 200u;
            word1 = scratch2 + 360u;
            word2 = value44;
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(scratch2, 488)) goto done641;
            value1 = load<U32>(scratch2, 184);
            word0 = value1;
            if (!word0) goto done641;
            scratch3 = load<U32>(value1, 0);
            word0 = scratch3;
            if ((word0 & 4294967291u) == 2u) {
                if (scratch3 != 6u) {
                    value102 = load<F64>(value1, 8);
                    goto done640;
                }
                store<U32>(value1, 0, 2u);
                value102 = F64(S64(load<U64>(value1, 8)));
                store<F64>(value1, 8, value102);
                goto done640;
            }
            if (scratch3 != 3u) goto done641;
            value1 = load<U32>(value1, 8);
            word0 = load<U32>(value1, 0);
            word2 = S32(load<S8>(value1, 11)) < 0;
            value102 = values460((word2 ? word0 : value1));
            goto done640;
        done641:;
            value102 = 0.0;
        done640:;
            if (U32(value102 < 4294967296.0) & U32(value102 >= 0.0)) {
                value10 = U32(__builtin_wasm_trunc_u_i32_f64(value102));
                goto done639;
            }
            value10 = 0u;
        done639:;
            value7 = value7 + 16u;
            word0 = value7;
        } while (word0 != value4);
    done634:;
        scratch3 = load<U32>(scratch2, 304);
        value1 = load<U32>(scratch3, 168);
        word0 = value1;
        value4 = load<U32>(scratch3, 164);
        value5 = value4 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            value8 = load<U32>(scratch3, 172);
            goto done645;
        }
        value8 = value1 ? (value1 << 1) : 3u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(scratch3, 172);
        value8 = allocblock((value1 * 20u));
        value7 = copymemory(value8, value6, (value4 * 20u));
        freeblock(value6);
        store<U32>(scratch3, 172, value7);
        store<U32>(scratch3, 168, value1);
    done645:;
        value1 = value8 + (value4 * 20u);
        store<U32>(value1, 16, value10);
        store<F32>(value1, 12, value81);
        store<F32>(value1, 8, value80);
        store<F32>(value1, 4, value71);
        store<F32>(value1, 0, value78);
        store<U32>(scratch3, 164, value5);
        goto done612;
    }
    browserhooks436(371508u, 0u);
    __builtin_trap();
done613:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 12u;
    if (word0) goto done648;
    if (!(!comparetextbytes(value11, 388639u, 12u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done648;
    }
    if (!value4) {
        scratch3 = load<U32>(scratch2, 304);
        value1 = load<U32>(scratch3, 192);
        word0 = value1;
        value4 = load<U32>(scratch3, 188);
        value5 = value4 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            value8 = load<U32>(scratch3, 196);
            goto done651;
        }
        value8 = value1 ? (value1 << 1) : 4u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(scratch3, 196);
        value8 = allocblock((value1 << 4));
        value7 = copymemory(value8, value6, (value4 << 4));
        freeblock(value6);
        store<U32>(scratch3, 196, value7);
        store<U32>(scratch3, 192, value1);
    done651:;
        value1 = value8 + (value4 << 4);
        store<F32>(value1, 12, value81);
        store<F32>(value1, 8, value80);
        store<F32>(value1, 4, value71);
        store<F32>(value1, 0, value78);
        store<U32>(scratch3, 188, value5);
        goto done612;
    }
    browserhooks436(371536u, 0u);
    __builtin_trap();
done648:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 14u;
    if (word0) goto done654;
    if (!(!comparetextbytes(value11, 374697u, 14u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done654;
    }
    if (!value4) {
        scratch3 = load<U32>(scratch2, 304);
        value1 = load<U32>(scratch3, 320);
        word0 = value1;
        value4 = load<U32>(scratch3, 316);
        value5 = value4 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            value8 = load<U32>(scratch3, 324);
            goto done657;
        }
        value8 = value1 ? (value1 << 1) : 4u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(scratch3, 324);
        value8 = allocblock((value1 << 4));
        value7 = copymemory(value8, value6, (value4 << 4));
        freeblock(value6);
        store<U32>(scratch3, 324, value7);
        store<U32>(scratch3, 320, value1);
    done657:;
        value1 = value8 + (value4 << 4);
        store<F32>(value1, 12, value81);
        store<F32>(value1, 8, value80);
        store<F32>(value1, 4, value71);
        store<F32>(value1, 0, value78);
        store<U32>(scratch3, 316, value5);
        goto done612;
    }
    browserhooks436(371473u, 0u);
    __builtin_trap();
done654:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 8u;
    if (word0) goto done660;
    if (!(!comparetextbytes(value11, 369708u, 8u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done660;
    }
    if (!value4) {
        scratch3 = load<U32>(scratch2, 304);
        value1 = load<U32>(scratch3, 320);
        word0 = value1;
        value4 = load<U32>(scratch3, 316);
        value5 = value4 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            value8 = load<U32>(scratch3, 324);
            word0 = scratch3;
            goto done663;
        }
        value8 = value1 ? (value1 << 1) : 4u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(scratch3, 324);
        value8 = allocblock((value1 << 4));
        value7 = copymemory(value8, value6, (value4 << 4));
        freeblock(value6);
        store<U32>(scratch3, 324, value7);
        store<U32>(scratch3, 320, value1);
        word0 = load<U32>(scratch2, 304);
    done663:;
        value6 = word0;
        value1 = value8 + (value4 << 4);
        store<F32>(value1, 12, value81);
        store<F32>(value1, 8, value80);
        store<F32>(value1, 4, value71);
        store<F32>(value1, 0, value78);
        store<U32>(scratch3, 316, value5);
        store<F64>(scratch2, 416, (F64((value71 + value81))));
        store<F64>(scratch2, 408, (F64((value78 + value80))));
        store<F64>(scratch2, 400, F64(value71));
        store<F64>(scratch2, 392, F64(value78));
        owners2581((value6 + 236u), (scratch2 + 392u));
        scratch3 = load<U32>(scratch2, 304);
        value1 = load<U32>(scratch3, 252);
        word0 = value1;
        value4 = load<U32>(scratch3, 248);
        value5 = value4 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            value8 = load<U32>(scratch3, 256);
            goto done666;
        }
        value8 = value1 ? (value1 << 1) : 1u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(scratch3, 256);
        value8 = allocblock((value1 * 296u));
        value7 = copymemory(value8, value6, (value4 * 296u));
        freeblock(value6);
        store<U32>(scratch3, 256, value7);
        store<U32>(scratch3, 252, value1);
    done666:;
        value1 = value8 + (value4 * 296u);
        store<U64>(value1, 0, load<U64>(scratch2, 392));
        value89 = load<U64>(scratch2, 400);
        value92 = load<U64>(scratch2, 408);
        value93 = load<U64>(scratch2, 416);
        store<U64>(value1, 272, 0ull);
        store<U8>(value1, 264, 0u);
        store<U8>(value1, 288, 1u);
        store<U64>(value1, 24, value93);
        store<U64>(value1, 16, value92);
        store<U64>(value1, 8, value89);
        store<U64>(value1, 280, 0ull);
        value103 = load<F64>(scratch2, 408);
        value104 = load<F64>(scratch2, 416);
        value102 = load<F64>(scratch2, 392);
        value105 = load<F64>(scratch2, 400);
        store<F32>(value1, 276, F32(value105));
        store<F32>(value1, 272, F32(value102));
        store<F32>(value1, 284, (F32((value104 - value105))));
        store<F32>(value1, 280, (F32((value103 - value102))));
        store<U32>(scratch3, 248, value5);
        goto done612;
    }
    browserhooks436(371444u, 0u);
    __builtin_trap();
done660:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 16u;
    if (word0) goto done669;
    if (!(!comparetextbytes(value11, 364657u, 16u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done669;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 10u);
    store<U32>(scratch2, 360, 375730u);
    store<U32>(scratch2, 184, value12);
    if (!value12) goto done673;
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 184u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word0 = scratch2 + 200u;
    word1 = scratch2 + 360u;
    word2 = value35;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 488)) goto done673;
    value1 = load<U32>(scratch2, 184);
    word0 = value1;
    if (!word0) goto done673;
    if (!(load<U32>(value1, 0) == 4u)) {
    done673:;
        scratch3 = 0u;
        goto done671;
    }
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) {
        scratch3 = 0u;
        goto done671;
    }
    scratch3 = 0u;
    value7 = load<U32>(value1, 0);
    word0 = value7;
    value4 = load<U32>(value1, 4);
    word1 = value4;
    if (word0 == word1) goto done671;
repeat675:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 184, value7);
    if (!value7) goto done676;
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value5 = scratch2 + 184u;
    store<U32>(scratch2, 400, value5);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value5);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word0 = scratch2 + 200u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 488)) goto done676;
    value1 = load<U32>(scratch2, 184);
    word0 = value1;
    if (!word0) goto done676;
    if (load<U32>(value1, 0) != 3u) goto done676;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done676;
    word0 = load<U32>(value1, 4);
    value5 = load<U8>(value1, 11);
    word0 = U32(U32(S32(S8(value5)) < 0) ? word0 : value5) != 7u;
    if (word0) goto done676;
    if (comparetextbytes(value1, 364666u, 7u)) goto done676;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 184, value7);
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value5 = scratch2 + 184u;
    store<U32>(scratch2, 400, value5);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value5);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word0 = scratch2 + 200u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 488)) goto done676;
    value1 = load<U32>(scratch2, 184);
    word0 = value1;
    if (!word0) goto done676;
    if (load<U32>(value1, 0) != 3u) goto done676;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done676;
    scratch3 = 0u;
    word0 = load<U32>(value1, 4);
    value5 = load<U8>(value1, 11);
    word1 = value5;
    value5 = S32(S8(value5)) < 0;
    wide0 = (U64((value5 ? word0 : word1))) << (32ull & 63);
    word1 = load<U32>(value1, 0);
    value89 = wide0 | (U64((value5 ? word1 : value1)));
    value1 = U32(value89);
    switch (((U32((value89 >> (32ull & 63)))) - 3u)) {
        case 0: goto done679;
        case 1: goto done677;
        case 2: goto done680;
        case 3: goto done678;
        default: goto done676;
    }
done680:;
    scratch3 = U32(!comparebytes(value1, 384368u, 5u)) << 1;
    goto done676;
done679:;
    word2 = comparebytes(value1, 385407u, 3u);
    scratch3 = word2 ? 0u : 3u;
    goto done676;
done678:;
    scratch3 = U32(!comparebytes(value1, 370138u, 6u)) << 2;
    goto done676;
done677:;
    if (!comparebytes(value1, 395079u, 4u)) goto done676;
    word2 = comparebytes(value1, 384462u, 4u);
    scratch3 = word2 ? 0u : 5u;
done676:;
    value7 = value7 + 16u;
    word0 = value7;
    if (word0 != value4) goto repeat675;
done671:;
    value1 = load<U32>(scratch2, 328);
    word0 = value1;
    if (!word0) goto done612;
    value4 = load<U32>(scratch2, 336);
    value10 = value4 + (value1 * 24u);
    do {
        value5 = load<U32>(scratch2, 304);
        value1 = load<U32>(value5, 392);
        word0 = value1;
        value6 = load<U32>(value5, 388);
        value7 = value6 + 1u;
        word1 = value7;
        if (word0 >= word1) {
            value8 = load<U32>(value5, 396);
            goto done682;
        }
        value8 = value1 ? (value1 << 1) : 1u;
        do {
            value1 = value8;
            value8 = value1 << 1;
        } while (value1 < value7);
        value11 = load<U32>(value5, 396);
        value8 = allocblock((value1 * 44u));
        value14 = copymemory(value8, value11, (value6 * 44u));
        freeblock(value11);
        store<U32>(value5, 396, value14);
        store<U32>(value5, 392, value1);
    done682:;
        value1 = value8 + (value6 * 44u);
        store<U64>(value1, 0, 0ull);
        store<U64>(value1, 8, 0ull);
        store<U64>(value1, 16, load<U64>(value4, 0));
        store<U64>(value1, 24, load<U64>(value4, 8));
        store<U64>(value1, 32, load<U64>(value4, 16));
        store<U32>(value1, 40, scratch3);
        value68 = load<F32>(value4, 16);
        value69 = load<F32>(value4, 8);
        value70 = load<F32>(value4, 0);
        value74 = load<F32>(value4, 20);
        value73 = load<F32>(value4, 12);
        value79 = load<F32>(value4, 4);
        value72 = U32(value73 < value79) ? value73 : value79;
        value82 = U32(value72 > value74) ? value74 : value72;
        store<F32>(value1, 4, value82);
        value75 = U32(value69 < value70) ? value69 : value70;
        value76 = U32(value68 < value75) ? value68 : value75;
        store<F32>(value1, 0, value76);
        value79 = value79 + 0.0f;
        value73 = value72 + ((U32(value73 > value79) ? value73 : value79) - value72);
        store<F32>(value1, 12, ((U32(value73 < value74) ? value74 : value73) - value82));
        value70 = value70 + 0.0f;
        value69 = value75 + ((U32(value69 > value70) ? value69 : value70) - value75);
        store<F32>(value1, 8, ((U32(value68 > value69) ? value68 : value69) - value76));
        store<U32>(value5, 388, value7);
        value4 = value4 + 24u;
        word0 = value4;
    } while (word0 != value10);
    goto done612;
done669:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 4u;
    if (word0) goto done685;
    if (!(!comparetextbytes(value11, 371564u, 4u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done685;
    }
    if (!value4) {
        if (scratch3) {
            value1 = load<U32>(scratch2, 304);
            value7 = value1 + 216u;
            value5 = newblock(44u);
            value8 = value5 + 16u;
            if (S32(load<S8>(scratch3, 11)) >= 0) {
                store<U64>(value8, 0, load<U64>(scratch3, 0));
                store<U32>(value8, 8, load<U32>(scratch3, 8));
                goto done689;
            }
            word1 = load<U32>(scratch3, 0);
            initterminatedtext(value8, word1, load<U32>(scratch3, 4));
        done689:;
            store<F32>(value5, 40, value81);
            store<F32>(value5, 36, value80);
            store<F32>(value5, 32, value71);
            store<F32>(value5, 28, value78);
            value4 = value7;
            value6 = load<U32>(value4, 0);
            word0 = value6;
            if (!word0) goto done691;
            word0 = load<U32>(value5, 20);
            scratch3 = load<U8>(value5, 27);
            value4 = S32(S8(scratch3)) < 0;
            scratch3 = value4 ? word0 : scratch3;
            word0 = load<U32>(value5, 16);
            value8 = value4 ? word0 : value8;
        repeat692:;
            value7 = value6;
            word0 = load<U32>(value7, 20);
            value4 = load<U8>(value6, 27);
            value6 = S32(S8(value4)) < 0;
            value4 = value6 ? word0 : value4;
            value11 = U32(scratch3 > value4) ? value4 : scratch3;
            if (value11) {
                word1 = load<U32>(value7, 16);
                value6 = comparebytes(value8, (value6 ? word1 : (value7 + 16u)), value11);
                if (value6) goto done695;
            }
            if (!(scratch3 < value4)) {
                goto done693;
            done695:;
                if (S32(value6) >= 0) goto done693;
            }
            value4 = value7;
            value6 = load<U32>(value4, 0);
            if (value6) goto repeat692;
            goto done691;
        done693:;
            value6 = load<U32>(value7, 4);
            if (value6) goto repeat692;
            value4 = value7 + 4u;
        done691:;
            store<U32>(value5, 8, value7);
            store<U64>(value5, 0, 0ull);
            store<U32>(value4, 0, value5);
            word0 = load<U32>(value1, 212);
            scratch3 = load<U32>(word0, 0);
            if (scratch3) {
                store<U32>(value1, 212, scratch3);
                value5 = load<U32>(value4, 0);
            }
            recordwriters1526(load<U32>(value1, 216), value5);
            store<U32>(value1, 220, (load<U32>(value1, 220) + 1u));
            goto done612;
        }
        browserhooks436(395309u, 0u);
        __builtin_trap();
    }
    browserhooks436(371424u, 0u);
    __builtin_trap();
done685:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 5u;
    if (word0) goto done698;
    if (!(!comparetextbytes(value11, 370330u, 5u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done698;
    }
    if (scratch3) {
        value1 = load<U32>(scratch2, 304);
        value7 = value1 + 228u;
        value5 = newblock(36u);
        value8 = value5 + 16u;
        if (S32(load<S8>(scratch3, 11)) >= 0) {
            store<U64>(value8, 0, load<U64>(scratch3, 0));
            store<U32>(value8, 8, load<U32>(scratch3, 8));
            goto done701;
        }
        word1 = load<U32>(scratch3, 0);
        initterminatedtext(value8, word1, load<U32>(scratch3, 4));
    done701:;
        store<F32>(value5, 32, value68);
        store<F32>(value5, 28, value69);
        value4 = value7;
        value6 = load<U32>(value4, 0);
        word0 = value6;
        if (!word0) goto done703;
        word0 = load<U32>(value5, 20);
        scratch3 = load<U8>(value5, 27);
        value4 = S32(S8(scratch3)) < 0;
        scratch3 = value4 ? word0 : scratch3;
        word0 = load<U32>(value5, 16);
        value8 = value4 ? word0 : value8;
    repeat704:;
        value7 = value6;
        word0 = load<U32>(value7, 20);
        value4 = load<U8>(value6, 27);
        value6 = S32(S8(value4)) < 0;
        value4 = value6 ? word0 : value4;
        value11 = U32(scratch3 > value4) ? value4 : scratch3;
        if (value11) {
            word1 = load<U32>(value7, 16);
            value6 = comparebytes(value8, (value6 ? word1 : (value7 + 16u)), value11);
            if (value6) goto done707;
        }
        if (!(scratch3 < value4)) {
            goto done705;
        done707:;
            if (S32(value6) >= 0) goto done705;
        }
        value4 = value7;
        value6 = load<U32>(value4, 0);
        if (value6) goto repeat704;
        goto done703;
    done705:;
        value6 = load<U32>(value7, 4);
        if (value6) goto repeat704;
        value4 = value7 + 4u;
    done703:;
        store<U32>(value5, 8, value7);
        store<U64>(value5, 0, 0ull);
        store<U32>(value4, 0, value5);
        word0 = load<U32>(value1, 224);
        scratch3 = load<U32>(word0, 0);
        if (scratch3) {
            store<U32>(value1, 224, scratch3);
            value5 = load<U32>(value4, 0);
        }
        recordwriters1526(load<U32>(value1, 228), value5);
        store<U32>(value1, 232, (load<U32>(value1, 232) + 1u));
        goto done612;
    }
    browserhooks436(395286u, 0u);
    __builtin_trap();
done698:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 13u;
    if (word0) goto done710;
    if (!(!comparetextbytes(value11, 383234u, 13u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done710;
    }
    scratch3 = load<U32>(scratch2, 304);
    value1 = load<U32>(scratch3, 204);
    word0 = value1;
    value4 = load<U32>(scratch3, 200);
    value5 = value4 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value8 = load<U32>(scratch3, 208);
        goto done712;
    }
    value8 = value1 ? (value1 << 1) : 8u;
    do {
        value1 = value8;
        value8 = value1 << 1;
    } while (value1 < value5);
    value6 = load<U32>(scratch3, 208);
    value8 = allocblock((value1 << 3));
    value7 = copymemory(value8, value6, (value4 << 3));
    freeblock(value6);
    store<U32>(scratch3, 208, value7);
    store<U32>(scratch3, 204, value1);
done712:;
    value1 = value8 + (value4 << 3);
    store<F32>(value1, 4, value68);
    store<F32>(value1, 0, value69);
    store<U32>(scratch3, 200, value5);
    goto done612;
done710:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 10u;
    if (word0) goto done715;
    if (!(!comparetextbytes(value11, 376146u, 10u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done715;
    }
    store<U32>(scratch2, 208, 0u);
    store<U64>(scratch2, 200, 0ull);
    store<U32>(scratch2, 192, 0u);
    store<U64>(scratch2, 184, 0ull);
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 10u);
    store<U32>(scratch2, 360, 375730u);
    store<U32>(scratch2, 136, value12);
    if (!value12) goto done718;
    store<U8>(scratch2, 128, 0u);
    value1 = scratch2 + 128u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 136u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 488, (scratch2 + 392u));
    word0 = scratch2 + 488u;
    word1 = scratch2 + 360u;
    word2 = value35;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 128)) goto done718;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done718;
    if (load<U32>(value1, 0) != 4u) goto done718;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done718;
    value22 = 10u;
    value70 = 0.0f;
    value68 = 1.0f;
    value20 = 1u;
    scratch16 = 4294967295u;
    value72 = 0.0f;
    value7 = load<U32>(value1, 0);
    word0 = value7;
    value11 = load<U32>(value1, 4);
    word1 = value11;
    if (word0 == word1) goto done717;
repeat719:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 136, value7);
    if (!value7) goto done720;
    store<U8>(scratch2, 128, 0u);
    value1 = scratch2 + 128u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 136u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 488, (scratch2 + 392u));
    word0 = scratch2 + 488u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 128)) goto done720;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done720;
    if (load<U32>(value1, 0) != 3u) goto done720;
    scratch3 = load<U32>(value1, 8);
    word0 = scratch3;
    if (!word0) goto done720;
    value1 = load<U32>(scratch3, 4);
    word0 = value1;
    value4 = load<U8>(scratch3, 11);
    word1 = value4;
    value10 = S32((value4 << 24)) >> (24 & 31);
    word2 = value10;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 7u) {
        if (!comparetextbytes(scratch3, 363312u, 7u)) goto done723;
        value4 = load<U8>(scratch3, 11);
        value10 = value4;
        word0 = value10;
        value1 = load<U32>(scratch3, 4);
    }
    word0 = U32(U32(S32(S8(value10)) < 0) ? value1 : value4) == 10u;
    if (!(word0)) {
        goto done721;
    done723:;
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 5u);
        store<U32>(scratch2, 360, 393970u);
        store<U32>(scratch2, 136, value7);
        store<U8>(scratch2, 128, 0u);
        value1 = scratch2 + 128u;
        store<U32>(scratch2, 404, value1);
        scratch3 = scratch2 + 136u;
        store<U32>(scratch2, 400, scratch3);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, scratch3);
        store<U32>(scratch2, 488, (scratch2 + 392u));
        word0 = scratch2 + 488u;
        word1 = scratch2 + 360u;
        word2 = value44;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 128)) goto done725;
        value1 = load<U32>(scratch2, 136);
        word0 = value1;
        if (!word0) goto done725;
        scratch3 = load<U32>(value1, 0);
        word0 = scratch3;
        if ((word0 & 4294967291u) == 2u) {
            if (scratch3 != 6u) {
                value68 = F32(load<F64>(value1, 8));
                goto done720;
            }
            store<U32>(value1, 0, 2u);
            value102 = F64(S64(load<U64>(value1, 8)));
            store<F64>(value1, 8, value102);
            value68 = F32(value102);
            goto done720;
        }
        if (scratch3 != 3u) goto done725;
        value1 = load<U32>(value1, 8);
        word0 = load<U32>(value1, 0);
        word2 = S32(load<S8>(value1, 11)) < 0;
        value68 = F32((values460((word2 ? word0 : value1))));
        goto done720;
    done725:;
        value68 = F32(F64(value68));
        goto done720;
    }
    if (!(!comparetextbytes(scratch3, 363301u, 10u))) {
        value1 = load<U32>(scratch3, 4);
        value4 = load<U8>(scratch3, 11);
        value10 = value4;
        word0 = value10;
        goto done721;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 136, value7);
    store<U8>(scratch2, 128, 0u);
    value1 = scratch2 + 128u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 136u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 488, (scratch2 + 392u));
    word0 = scratch2 + 488u;
    word1 = scratch2 + 360u;
    word2 = value44;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 128)) goto done729;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done729;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            value70 = F32(load<F64>(value1, 8));
            goto done720;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        value70 = F32(value102);
        goto done720;
    }
    if (scratch3 != 3u) goto done729;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value70 = F32((values460((word2 ? word0 : value1))));
    goto done720;
done729:;
    value70 = F32(F64(value70));
    goto done720;
done721:;
    word0 = U32(U32(S32(S8(value10)) < 0) ? value1 : value4) != 12u;
    if (word0) goto done732;
    if (!(!comparetextbytes(scratch3, 363331u, 12u))) {
        value1 = load<U32>(scratch3, 4);
        value4 = load<U8>(scratch3, 11);
        value10 = value4;
        word0 = value10;
        goto done732;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 136, value7);
    store<U8>(scratch2, 128, 0u);
    value1 = scratch2 + 128u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 136u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 488, (scratch2 + 392u));
    word0 = scratch2 + 488u;
    word1 = scratch2 + 360u;
    word2 = value55;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 128)) goto done720;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done720;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done734;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        goto done734;
    }
    if (scratch3 != 3u) goto done720;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value102 = values460((word2 ? word0 : value1));
done734:;
    if (__builtin_fabs(value102) < 2147483648.0) {
        scratch16 = U32(__builtin_wasm_trunc_s_i32_f64(value102));
        goto done720;
    }
    scratch16 = 2147483648u;
    goto done720;
done732:;
    word0 = U32(U32(S32(S8(value10)) < 0) ? value1 : value4) != 10u;
    if (word0) goto done738;
    if (comparetextbytes(scratch3, 363320u, 10u)) goto done738;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    value1 = indirect1096(value7, value88);
    word0 = value1;
    if (!word0) goto done720;
    scratch3 = load<U32>(value1, 0);
    word1 = load<U32>(value1, 4);
    value4 = load<U8>(value1, 11);
    word2 = value4;
    value4 = S32(S8(value4)) < 0;
    store<U32>(scratch2, 180, (value4 ? word1 : word2));
    store<U32>(scratch2, 176, (value4 ? scratch3 : value1));
    store<U64>(scratch2, 64, load<U64>(scratch2, 176));
    buffers2578((scratch2 + 392u), (scratch2 + 64u));
    word0 = load<U8>(scratch2, 392);
    word2 = load<U8>(scratch2, 393);
    value22 = word2 ? word0 : value22;
    goto done720;
done738:;
    if (!(!textequalscstring(scratch3, 364714u))) {
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 5u);
        store<U32>(scratch2, 360, 393970u);
        indirect1289((scratch2 + 392u), value7, value91);
        real0 = F32(load<F64>(scratch2, 392));
        word2 = load<U8>(scratch2, 400);
        value72 = word2 ? real0 : value72;
        goto done720;
    }
    if (!(!textequalscstring(scratch3, 376162u))) {
        store<U8>(scratch2, 400, 0u);
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        value1 = indirect1096(value7, value88);
        word0 = value1;
        if (!word0) goto done720;
        scratch3 = load<U32>(value1, 0);
        word1 = load<U32>(value1, 4);
        value4 = load<U8>(value1, 11);
        word2 = value4;
        value4 = S32(S8(value4)) < 0;
        store<U32>(scratch2, 172, (value4 ? word1 : word2));
        store<U32>(scratch2, 168, (value4 ? scratch3 : value1));
        store<U64>(scratch2, 72, load<U64>(scratch2, 168));
        store<U32>(scratch2, 396, (scratch2 + 200u));
        store<U32>(scratch2, 392, (scratch2 + 184u));
        value6 = scratch2 + 392u;
        value5 = load<U32>(scratch2, 72);
        value4 = load<U32>(scratch2, 76);
        if (value4) {
            do {
                if (S32(value4) <= 0) goto done745;
                value8 = value4 + value5;
                value10 = U32(load<U8>(418433u, 0));
                scratch3 = value4;
                value1 = value5;
                do {
                    if (!scratch3) goto done745;
                    value1 = recordreaders492(value1, value10, scratch3);
                    word0 = value1;
                    if (!word0) goto done745;
                    if (!comparebytes(value1, 418433u, 1u)) goto branch747;
                    ++value1;
                    scratch3 = value8 - value1;
                    word0 = scratch3;
                } while (S32(word0) > 0);
                goto done745;
            branch747:;
                if (value1 == value8) goto done745;
                value1 = value1 - value5;
                word0 = value1;
                if (!(word0 != 4294967295u)) {
                done745:;
                    store<U32>(scratch2, 72, value5);
                    store<U32>(scratch2, 76, value4);
                    browserhooks2568(value6, load<U64>(scratch2, 72));
                    goto done741;
                }
                browserhooks2568(value6, U64(U64(value5) | U64(U64(U64(U32(U32(value1 > value4) ? value4 : value1))) << (32ull & 63))));
                ++value1;
                value5 = value5 + value1;
                value4 = value4 - value1;
            } while (value4);
        }
        store<U32>(scratch2, 72, value5);
        store<U32>(scratch2, 76, 0u);
    done741:;
        goto done720;
    }
    if (!textequalscstring(scratch3, 384871u)) goto done720;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    indirect1289((scratch2 + 392u), value7, value91);
    decimal0 = load<F64>(scratch2, 392);
    word2 = load<U8>(scratch2, 400);
    value102 = word2 ? decimal0 : F64(value20);
    decimal0 = value102;
    if (U32(decimal0 < 4294967296.0) & U32(value102 >= 0.0)) {
        value20 = U32(__builtin_wasm_trunc_u_i32_f64(value102));
        goto done720;
    }
    value20 = 0u;
done720:;
    value7 = value7 + 16u;
    word0 = value7;
    if (word0 != value11) goto repeat719;
    goto done717;
done718:;
    value22 = 10u;
    value72 = 0.0f;
    value68 = 1.0f;
    value20 = 1u;
    scratch16 = 4294967295u;
    value70 = 0.0f;
done717:;
    value69 = F32((((F64((value70 + -40.0f))) / 10.0) + 1.0));
    value11 = U32(value69 < 1.0f);
    value7 = 4u;
    value10 = 0u;
    value19 = 0u;
    value8 = load<U32>(scratch2, 200);
    if (value8) {
        do {
            value1 = value7;
            value7 = value1 << 1;
        } while (value1 < value8);
        value19 = allocblock((value1 << 4));
        word1 = load<U32>(scratch2, 208);
        word0 = copymemory(value19, word1, (value8 << 4));
    }
    value7 = 4u;
    value1 = load<U32>(scratch2, 184);
    if (value1) {
        do {
            scratch3 = value7;
            value7 = scratch3 << 1;
        } while (value1 > scratch3);
        value4 = 0u;
        value10 = allocblock((scratch3 << 4));
        value7 = load<U32>(scratch2, 192);
        value5 = value1;
        do {
            scratch3 = value4 << 4;
            value6 = value10 + scratch3;
            scratch3 = scratch3 + value7;
            word0 = scratch3;
            if (S32(load<S8>(word0, 11)) >= 0) {
                store<U64>(value6, 0, load<U64>(scratch3, 0));
                store<U32>(value6, 8, load<U32>(scratch3, 8));
                goto done754;
            }
            word1 = load<U32>(scratch3, 0);
            initterminatedtext(value6, word1, load<U32>(scratch3, 4));
            value5 = load<U32>(scratch2, 184);
        done754:;
            store<F32>(value6, 12, load<F32>(scratch3, 12));
            ++value4;
            word0 = value4;
        } while (word0 < value5);
    }
    value4 = load<U32>(scratch2, 336);
    value102 = 0.0;
    value14 = load<U32>(scratch2, 328);
    if (value14) {
        scratch3 = value4 + (value14 * 24u);
        value7 = value4;
        do {
            real1 = load<F32>(value7, 16);
            value74 = load<F32>(value7, 4);
            value73 = load<F32>(value7, 12);
            real1 = real1 * (value74 - value73);
            real2 = load<F32>(value7, 0);
            real3 = value73;
            value73 = load<F32>(value7, 20);
            real1 = (real1 + ((real2 * (real3 - value73)) + (load<F32>(value7, 8) * (value73 - value74)))) * 0.5f;
            value102 = value102 + F64(__builtin_fabsf(real1));
            value7 = value7 + 24u;
            word0 = value7;
        } while (word0 != scratch3);
    }
    minimum = __builtin_wasm_min_f32(value69, 10.0f);
    value68 = value68 * (value11 ? 1.0f : minimum);
    value6 = U32(value68 <= 0.0f);
    value68 = F32(((value102 * F64(value68)) / 700000.0));
    value7 = 4u;
    value5 = 0u;
    value18 = newblock(112u);
    if (!value8) {
        scratch3 = 0u;
        value21 = 0u;
        goto done758;
    }
    do {
        scratch3 = value7;
        value7 = scratch3 << 1;
    } while (scratch3 < value8);
    value21 = allocblock((scratch3 << 4));
    word0 = copymemory(value21, value19, (value8 << 4));
done758:;
    value68 = value6 ? 1.0f : value68;
    value7 = 4u;
    if (!value1) {
        value11 = 0u;
        goto done761;
    }
    do {
        value5 = value7;
        value7 = value5 << 1;
    } while (value1 > value5);
    value4 = 0u;
    value11 = allocblock((value5 << 4));
    do {
        value6 = value4 << 4;
        value7 = value11 + value6;
        value6 = value6 + value10;
        word0 = value6;
        if (S32(load<S8>(word0, 11)) >= 0) {
            store<U64>(value7, 0, load<U64>(value6, 0));
            store<U32>(value7, 8, load<U32>(value6, 8));
            goto done765;
        }
        word1 = load<U32>(value6, 0);
        initterminatedtext(value7, word1, load<U32>(value6, 4));
    done765:;
        store<F32>(value7, 12, load<F32>(value6, 12));
        ++value4;
        word0 = value4;
    } while (word0 != value1);
    value4 = load<U32>(scratch2, 336);
    value14 = load<U32>(scratch2, 328);
done761:;
    value6 = newblock(28u);
    store<U32>(value6, 4, value8);
    store<U32>(value6, 0, 4557432u);
    store<U32>(value6, 24, value11);
    store<U32>(value6, 20, value5);
    store<U32>(value6, 16, value1);
    store<U32>(value6, 12, value21);
    store<U32>(value6, 8, scratch3);
    store<U32>(scratch2, 360, value14);
    store<U32>(scratch2, 408, value6);
    store<U32>(scratch2, 368, value4);
    store<U32>(scratch2, 336, 0u);
    store<U32>(scratch2, 364, load<U32>(scratch2, 332));
    store<U64>(scratch2, 328, 0ull);
    scratch3 = scratch2 + 392u;
    value6 = indirect1292(value18, value70, scratch3, (scratch2 + 360u), value68);
    store<U32>(scratch2, 360, 0u);
    freeblock(load<U32>(scratch2, 368));
    value7 = load<U32>(scratch2, 408);
    word1 = value7;
    if (scratch3 == word1) {
        value7 = scratch2 + 392u;
        word0 = load<U32>(scratch2, 392) + 16u;
        goto done768;
    }
    if (value7) {
        word0 = load<U32>(value7, 0) + 20u;
    done768:;
        scratch3 = word0;
        word0 = value7;
        word1 = load<U32>(scratch3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value6, 105, value22);
    store<U8>(value6, 104, scratch16);
    store<U32>(value6, 32, value20);
    store<F32>(value6, 48, value72);
    value5 = load<U32>(scratch2, 304);
    scratch3 = load<U32>(value5, 380);
    word0 = scratch3;
    value4 = load<U32>(value5, 376);
    value7 = value4 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value14 = load<U32>(value5, 384);
        goto done770;
    }
    value8 = scratch3 ? (scratch3 << 1) : 16u;
    do {
        scratch3 = value8;
        value8 = scratch3 << 1;
    } while (scratch3 < value7);
    scratch16 = load<U32>(value5, 384);
    value8 = 0u;
    value14 = allocblock((scratch3 << 2));
    value11 = value4;
    if (value11) {
        do {
            value18 = value8 << 2;
            value21 = scratch16 + value18;
            value22 = load<U32>(value21, 0);
            store<U32>(value21, 0, 0u);
            store<U32>((value14 + value18), 0u, value22);
            value21 = load<U32>(value21, 0);
            if (value21) {
                word0 = value21;
                word1 = load<U32>(value21, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value11 = load<U32>(value5, 376);
            }
            ++value8;
            word0 = value8;
        } while (word0 < value11);
    }
    freeblock(scratch16);
    store<U32>(value5, 384, value14);
    store<U32>(value5, 380, scratch3);
done770:;
    store<U32>((value14 + (value4 << 2)), 0u, value6);
    store<U32>(value5, 376, value7);
    value4 = load<U32>(scratch2, 304);
    scratch3 = load<U32>(value4, 16);
    word0 = scratch3;
    value5 = load<U32>(value4, 12);
    value7 = value5 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value8 = load<U32>(value4, 20);
        goto done776;
    }
    value8 = scratch3 ? (scratch3 << 1) : 16u;
    do {
        scratch3 = value8;
        value8 = scratch3 << 1;
    } while (scratch3 < value7);
    value11 = load<U32>(value4, 20);
    value8 = allocblock((scratch3 << 2));
    value14 = copymemory(value8, value11, (value5 << 2));
    freeblock(value11);
    store<U32>(value4, 20, value14);
    store<U32>(value4, 16, scratch3);
done776:;
    store<U32>((value8 + (value5 << 2)), 0u, value6);
    store<U32>(value4, 12, value7);
    if (value1) {
        value1 = value10 + (value1 << 4);
        value7 = value10;
        do {
            textview{value7}.release();
            value7 = value7 + 16u;
            word0 = value7;
        } while (word0 != value1);
    }
    freeblock(value10);
    freeblock(value19);
    value7 = load<U32>(scratch2, 192);
    value1 = load<U32>(scratch2, 184);
    if (value1) {
        value1 = value7 + (value1 << 4);
        do {
            textview{value7}.release();
            value7 = value7 + 16u;
            word0 = value7;
        } while (word0 != value1);
        value7 = load<U32>(scratch2, 192);
    }
    store<U32>(scratch2, 184, 0u);
    freeblock(value7);
    store<U32>(scratch2, 200, 0u);
    freeblock(load<U32>(scratch2, 208));
    goto done612;
done715:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 11u;
    if (word0) goto done785;
    if (!(!comparetextbytes(value11, 373604u, 11u))) {
        value6 = load<U32>(value11, 4);
        value8 = U32(load<U8>(value11, 11));
        goto done785;
    }
    value8 = load<U32>(scratch2, 304);
    value1 = load<U32>(value8, 28);
    word0 = value1;
    value11 = load<U32>(value8, 24);
    value10 = value11 + 1u;
    word1 = value10;
    if (word0 >= word1) {
        value5 = load<U32>(value8, 32);
        goto done787;
    }
    value7 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = value7;
        value7 = value1 << 1;
    } while (value1 < value10);
    value7 = load<U32>(value8, 32);
    value4 = 0u;
    value5 = allocblock((value1 << 6));
    if (value11) {
        do {
            scratch3 = value4 << 6;
            value6 = value5 + scratch3;
            scratch3 = scratch3 + value7;
            store<U32>(value6, 0, load<U32>(scratch3, 0));
            store<U32>(value6, 4, load<U32>(scratch3, 4));
            store<U32>(value6, 8, load<U32>(scratch3, 8));
            store<U64>(scratch3, 4, 0ull);
            store<U64>(value6, 52, load<U64>(scratch3, 52));
            store<U64>(value6, 44, load<U64>(scratch3, 44));
            store<U64>(value6, 36, load<U64>(scratch3, 36));
            store<U64>(value6, 28, load<U64>(scratch3, 28));
            store<U64>(value6, 20, load<U64>(scratch3, 20));
            store<U64>(value6, 12, load<U64>(scratch3, 12));
            store<U32>(scratch3, 0, 0u);
            freeblock(load<U32>(scratch3, 8));
            ++value4;
            word0 = value4;
        } while (word0 < load<U32>(value8, 24));
    }
    freeblock(value7);
    store<U32>(value8, 32, value5);
    store<U32>(value8, 28, value1);
done787:;
    scratch3 = value5 + (value11 << 6);
    store<U64>(scratch3, 0, 0ull);
    value4 = scratch3 + 56u;
    store<U64>(value4, 0, 0ull);
    store<U64>(scratch3, 48, 0ull);
    store<U64>(scratch3, 40, 0ull);
    store<U64>(scratch3, 32, 0ull);
    store<U64>(scratch3, 24, 0ull);
    store<U64>(scratch3, 16, 0ull);
    store<U64>(scratch3, 8, 0ull);
    store<U32>(value8, 24, value10);
    store<U64>(scratch3, 48, 0ull);
    if ((scratch2 + 328u) == scratch3) {
        value1 = 0u;
        value10 = 0u;
        goto done792;
    }
    store<U32>(scratch3, 0, 0u);
    freeblock(0u);
    store<U32>(scratch3, 8, 0u);
    store<U64>(scratch3, 0, 0ull);
    store<U32>(scratch3, 0, load<U32>(scratch2, 328));
    store<U32>(scratch3, 4, load<U32>(scratch2, 332));
    store<U32>(scratch3, 8, load<U32>(scratch2, 336));
    store<U32>(scratch2, 336, 0u);
    store<U64>(scratch2, 328, 0ull);
    value1 = load<U32>(scratch3, 8);
    value10 = load<U32>(scratch3, 0);
    word0 = value10;
    if (!word0) goto done792;
    value5 = value1 + (value10 * 24u);
    value102 = load<F64>(scratch3, 48);
    value7 = value1;
    do {
        real1 = load<F32>(value7, 16);
        value68 = load<F32>(value7, 4);
        value69 = load<F32>(value7, 12);
        real1 = real1 * (value68 - value69);
        real2 = load<F32>(value7, 0);
        real3 = value69;
        value69 = load<F32>(value7, 20);
        real1 = (real1 + ((real2 * (real3 - value69)) + (load<F32>(value7, 8) * (value69 - value68)))) * 0.5f;
        value102 = value102 + F64(__builtin_fabsf(real1));
        value7 = value7 + 24u;
        word0 = value7;
    } while (word0 != value5);
    store<F64>(scratch3, 48, value102);
done792:;
    recordwriters2577((scratch2 + 392u), value1, value10);
    store<U64>(scratch3, 12, load<U64>(scratch2, 392));
    store<U64>(scratch3, 20, load<U64>(scratch2, 400));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 10u);
    store<U32>(scratch2, 360, 375730u);
    store<U32>(scratch2, 488, value12);
    if (!value12) goto done799;
    store<U8>(scratch2, 136, 0u);
    value1 = U32(load<U8>(scratch2, 368));
    value5 = scratch2 + 136u;
    store<U32>(scratch2, 404, value5);
    value6 = scratch2 + 488u;
    store<U32>(scratch2, 400, value6);
    store<U32>(scratch2, 396, value5);
    store<U32>(scratch2, 392, value6);
    if (value1 == 255u) goto done516;
    store<U32>(scratch2, 184, (scratch2 + 392u));
    store<U64>(scratch2, 200, value95);
    word0 = scratch2 + 184u;
    word1 = scratch2 + 360u;
    word2 = load<U32>(((scratch2 + 200u) + (value1 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 136)) goto done799;
    value1 = load<U32>(scratch2, 488);
    word0 = value1;
    if (!word0) goto done799;
    if (!(load<U32>(value1, 0) == 4u)) {
    done799:;
        value68 = 1.0f;
        goto done797;
    }
    value68 = 1.0f;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done797;
    value7 = load<U32>(value1, 0);
    word0 = value7;
    value6 = load<U32>(value1, 4);
    word1 = value6;
    if (word0 == word1) goto done797;
repeat800:;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 184, value7);
    if (!value7) goto done801;
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value5 = scratch2 + 184u;
    store<U32>(scratch2, 400, value5);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value5);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word0 = scratch2 + 200u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 488)) goto done801;
    value1 = load<U32>(scratch2, 184);
    word0 = value1;
    if (!word0) goto done801;
    if (load<U32>(value1, 0) != 3u) goto done801;
    value1 = load<U32>(value1, 8);
    word0 = value1;
    if (!word0) goto done801;
    value11 = load<U32>(value1, 4);
    word0 = value11;
    value10 = load<U8>(value1, 11);
    word1 = value10;
    value14 = S32((value10 << 24)) >> (24 & 31);
    word2 = value14;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 12u) {
        if (!comparetextbytes(value1, 385651u, 12u)) goto done804;
        value10 = load<U8>(value1, 11);
        value14 = value10;
        word0 = value14;
        value11 = load<U32>(value1, 4);
    }
    word0 = U32(U32(S32(S8(value14)) < 0) ? value11 : value10) == 12u;
    if (!(word0)) {
        goto done802;
    done804:;
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 5u);
        store<U32>(scratch2, 360, 393970u);
        store<U32>(scratch2, 184, value7);
        store<U8>(scratch2, 488, 0u);
        value1 = scratch2 + 488u;
        store<U32>(scratch2, 404, value1);
        value5 = scratch2 + 184u;
        store<U32>(scratch2, 400, value5);
        store<U32>(scratch2, 396, value1);
        store<U32>(scratch2, 392, value5);
        store<U32>(scratch2, 200, (scratch2 + 392u));
        word0 = scratch2 + 200u;
        word1 = scratch2 + 360u;
        word2 = value26;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 488)) goto done806;
        value1 = load<U32>(scratch2, 184);
        word0 = value1;
        if (!word0) goto done806;
        value5 = load<U32>(value1, 0);
        word0 = value5;
        if ((word0 & 4294967291u) == 2u) {
            if (value5 != 6u) {
                store<F32>(scratch3, 32, F32(load<F64>(value1, 8)));
                goto done801;
            }
            store<U32>(value1, 0, 2u);
            value102 = F64(S64(load<U64>(value1, 8)));
            store<F64>(value1, 8, value102);
            store<F32>(scratch3, 32, F32(value102));
            goto done801;
        }
        if (value5 != 3u) goto done806;
        value1 = load<U32>(value1, 8);
        word1 = load<U32>(value1, 0);
        word3 = S32(load<S8>(value1, 11)) < 0;
        store<F32>(scratch3, 32, (F32((values460((word3 ? word1 : value1))))));
        goto done801;
    done806:;
        store<F32>(scratch3, 32, load<F32>(scratch3, 32));
        goto done801;
    }
    if (!(!comparetextbytes(value1, 385638u, 12u))) {
        value11 = load<U32>(value1, 4);
        value10 = load<U8>(value1, 11);
        value14 = value10;
        word0 = value14;
        goto done802;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    store<U32>(scratch2, 184, value7);
    store<U8>(scratch2, 488, 0u);
    value1 = scratch2 + 488u;
    store<U32>(scratch2, 404, value1);
    value5 = scratch2 + 184u;
    store<U32>(scratch2, 400, value5);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value5);
    store<U32>(scratch2, 200, (scratch2 + 392u));
    word0 = scratch2 + 200u;
    word1 = scratch2 + 360u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 488)) goto done810;
    value1 = load<U32>(scratch2, 184);
    word0 = value1;
    if (!word0) goto done810;
    value5 = load<U32>(value1, 0);
    word0 = value5;
    if ((word0 & 4294967291u) == 2u) {
        if (value5 != 6u) {
            store<F32>(scratch3, 36, F32(load<F64>(value1, 8)));
            goto done801;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        store<F32>(scratch3, 36, F32(value102));
        goto done801;
    }
    if (value5 != 3u) goto done810;
    value1 = load<U32>(value1, 8);
    word1 = load<U32>(value1, 0);
    word3 = S32(load<S8>(value1, 11)) < 0;
    store<F32>(scratch3, 36, (F32((values460((word3 ? word1 : value1))))));
    goto done801;
done810:;
    store<F32>(scratch3, 36, load<F32>(scratch3, 36));
    goto done801;
done802:;
    word0 = U32(U32(S32(S8(value14)) < 0) ? value11 : value10) != 7u;
    if (word0) goto done813;
    if (comparetextbytes(value1, 363312u, 7u)) goto done813;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 5u);
    store<U32>(scratch2, 360, 393970u);
    indirect1289((scratch2 + 392u), value7, value91);
    real0 = F32(load<F64>(scratch2, 392));
    word2 = load<U8>(scratch2, 400);
    value68 = word2 ? real0 : value68;
    goto done801;
done813:;
    if (!(!textequalscstring(value1, 397952u))) {
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        store<U8>(scratch2, 400, 0u);
        value1 = scratch2 + 360u;
        indirect1097(value1, value7, value88);
        word3 = load<U8>(scratch2, 361);
        store<U8>(value4, 0, U32(U32(load<U8>((word3 ? value1 : value4), 0u)) != 0u));
        goto done801;
    }
    if (!textequalscstring(value1, 394846u)) goto done801;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    value1 = indirect1096(value7, value88);
    word0 = value1;
    if (!(!word0)) {
        if (!(!textequalscstring(value1, 381310u))) {
            value1 = U32(load<U8>(scratch3, 59));
            store<U8>(scratch3, 57, 0u);
            if (value1 == 1u) goto done801;
            store<U8>(scratch3, 59, 1u);
            goto done801;
        }
        word1 = load<U32>(value1, 0);
        value5 = load<U8>(value1, 11);
        value8 = S32(S8(value5)) < 0;
        word2 = load<U32>(value1, 4);
        strings1621((scratch2 + 392u), (value8 ? word1 : value1), (value8 ? word2 : value5));
        if (!load<U8>(scratch2, 392)) goto done795;
        value1 = U32(load<U8>(scratch3, 59));
        store<U16>(scratch3, 57, U32(load<U16>(scratch2, 392)));
        if (!value1) goto done801;
        store<U8>(scratch3, 59, 0u);
    done801:;
        value7 = value7 + 16u;
        word0 = value7;
        if (word0 != value6) goto repeat800;
    done797:;
        word0 = scratch3;
        value102 = (load<F64>(scratch3, 48) / 700000.0) * F64(value68);
        magnitude = __builtin_fabs(value102);
        if (magnitude < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value102);
            goto done816;
        }
        wide1 = 9223372036854775808ull;
    done816:;
        store<U32>(word0, 28, U64(U32(S64(wide1) > S64(1ull)) ? wide1 : 1ull));
        goto done612;
    }
    browserhooks436(393945u, 0u);
    __builtin_trap();
done795:;
    word1 = load<U32>(value1, 0);
    word3 = S32(load<S8>(value1, 11)) < 0;
    store<U32>(scratch2, 80, (word3 ? word1 : value1));
    browserhooks436(377754u, (scratch2 + 80u));
    __builtin_trap();
done785:;
    value7 = value8 & 255u;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 4u;
    if (word0) goto done818;
    if (!(!comparetextbytes(value11, 380688u, 4u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done818;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 488, value12);
    store<U8>(scratch2, 136, 0u);
    value1 = scratch2 + 136u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 488u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    value6 = scratch2 + 392u;
    store<U32>(scratch2, 184, value6);
    store<U64>(scratch2, 200, value94);
    word0 = scratch2 + 184u;
    word1 = scratch2 + 360u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(scratch2, 488);
    scratch3 = load<U32>(word0, 8);
    value7 = load<U32>(scratch3, 0);
    value8 = load<U32>(scratch3, 4);
    value5 = U32(load<U8>(scratch3, 11));
    store<U32>(scratch2, 368, 0u);
    store<U64>(scratch2, 360, 0ull);
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 1u);
    store<U32>(scratch2, 200, 365053u);
    store<U32>(scratch2, 136, value12);
    store<U8>(scratch2, 128, 0u);
    value11 = scratch2 + 128u;
    store<U32>(scratch2, 404, value11);
    store<U32>(scratch2, 400, value1);
    store<U32>(scratch2, 396, value11);
    store<U32>(scratch2, 392, value1);
    store<U32>(scratch2, 488, value6);
    store<U64>(scratch2, 184, value90);
    word0 = value4;
    word1 = scratch2 + 200u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value68 = 0.0f;
    if (load<U8>(scratch2, 128)) goto done820;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done820;
    value4 = load<U32>(value1, 0);
    word0 = value4;
    if ((word0 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value68 = F32(load<F64>(value1, 8));
            goto done820;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        value68 = F32(value102);
        goto done820;
    }
    if (value4 != 3u) goto done820;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value68 = F32((values460((word2 ? word0 : value1))));
done820:;
    store<U8>(scratch2, 192, 0u);
    store<U32>(scratch2, 188, 1u);
    store<U32>(scratch2, 184, 364939u);
    store<U32>(scratch2, 128, value12);
    store<U8>(scratch2, 120, 0u);
    value1 = scratch2 + 120u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 128u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    store<U32>(scratch2, 136, (scratch2 + 392u));
    store<U64>(scratch2, 488, value90);
    word0 = scratch2 + 136u;
    word1 = scratch2 + 184u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value69 = 0.0f;
    if (load<U8>(scratch2, 120)) goto done823;
    value1 = load<U32>(scratch2, 128);
    word0 = value1;
    if (!word0) goto done823;
    value4 = load<U32>(value1, 0);
    word0 = value4;
    if ((word0 & 4294967291u) == 2u) {
        if (value4 != 6u) {
            value69 = F32(load<F64>(value1, 8));
            goto done823;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        value69 = F32(value102);
        goto done823;
    }
    if (value4 != 3u) goto done823;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value69 = F32((values460((word2 ? word0 : value1))));
done823:;
    store<F32>(scratch2, 492, value69);
    store<F32>(scratch2, 488, value68);
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 10u);
    store<U32>(scratch2, 200, 375730u);
    store<U32>(scratch2, 128, value12);
    store<U8>(scratch2, 120, 0u);
    value1 = scratch2 + 120u;
    store<U32>(scratch2, 404, value1);
    value4 = scratch2 + 128u;
    store<U32>(scratch2, 400, value4);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, value4);
    value1 = S32(S8(value5)) < 0;
    value22 = value1 ? value8 : value5;
    value13 = value1 ? value7 : scratch3;
    store<U32>(scratch2, 136, (scratch2 + 392u));
    store<U64>(scratch2, 184, value95);
    word0 = scratch2 + 136u;
    word1 = scratch2 + 200u;
    word2 = value35;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 120)) goto done827;
    value1 = load<U32>(scratch2, 128);
    word0 = value1;
    if (!word0) goto done827;
    if (load<U32>(value1, 0) != 4u) goto done827;
    scratch3 = load<U32>(value1, 8);
    word0 = scratch3;
    if (!word0) goto done827;
    value68 = 100.0f;
    value4 = 255u;
    value5 = 0u;
    value10 = 255u;
    value1 = 255u;
    value6 = 0u;
    value8 = 0u;
    value7 = load<U32>(scratch3, 0);
    word0 = value7;
    value24 = load<U32>(scratch3, 4);
    word1 = value24;
    if (word0 == word1) goto done826;
repeat828:;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 4u);
    store<U32>(scratch2, 200, 395326u);
    store<U32>(scratch2, 136, value7);
    if (!value7) goto done829;
    store<U8>(scratch2, 128, 0u);
    scratch3 = scratch2 + 128u;
    store<U32>(scratch2, 404, scratch3);
    value11 = scratch2 + 136u;
    store<U32>(scratch2, 400, value11);
    store<U32>(scratch2, 396, scratch3);
    store<U32>(scratch2, 392, value11);
    store<U32>(scratch2, 184, (scratch2 + 392u));
    word0 = scratch2 + 184u;
    word1 = scratch2 + 200u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 128)) goto done829;
    scratch3 = load<U32>(scratch2, 136);
    word0 = scratch3;
    if (!word0) goto done829;
    if (load<U32>(scratch3, 0) != 3u) goto done829;
    scratch3 = load<U32>(scratch3, 8);
    word0 = scratch3;
    if (!word0) goto done829;
    value19 = load<U32>(scratch3, 4);
    word0 = value19;
    scratch16 = load<U8>(scratch3, 11);
    word1 = scratch16;
    value20 = S32((scratch16 << 24)) >> (24 & 31);
    word2 = value20;
    if (U32(U32(S32(word2) < 0) ? word0 : word1) == 3u) {
        if (!comparetextbytes(scratch3, 381310u, 3u)) goto done831;
        scratch16 = load<U8>(scratch3, 11);
        value20 = scratch16;
        word0 = value20;
        value19 = load<U32>(scratch3, 4);
    }
    word0 = U32(U32(S32(S8(value20)) < 0) ? value19 : scratch16) == 10u;
    if (!(!word0)) {
        if (!comparetextbytes(scratch3, 370325u, 10u)) goto done830;
        value20 = U32(load<U8>(scratch3, 11));
        word0 = load<U32>(scratch3, 4);
        goto done834;
    }
    word0 = value19;
done834:;
    word0 = U32(U32(S32(S8(value20)) < 0) ? word0 : (value20 & 255u)) != 8u;
    if (word0) goto done833;
    if (comparetextbytes(scratch3, 402397u, 8u)) goto done833;
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    store<U8>(scratch2, 400, 0u);
    indirect1097((scratch2 + 200u), value7, value88);
    word0 = load<U8>(scratch2, 200);
    word2 = load<U8>(scratch2, 201);
    value5 = U32(((word2 ? word0 : value5) & 255u) != 0u);
    goto done829;
done833:;
    if (!(!textequalscstring(scratch3, 378448u))) {
        store<U8>(scratch2, 400, 0u);
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        scratch3 = indirect1096(value7, value88);
        word0 = scratch3;
        if (!word0) goto done829;
        word0 = load<U32>(scratch3, 0);
        value14 = load<U8>(scratch3, 11);
        value19 = S32(S8(value14)) < 0;
        value11 = value19 ? word0 : scratch3;
        word0 = load<U32>(scratch3, 4);
        value14 = value19 ? word0 : value14;
        scratch3 = clientmem::pushframe(32);
        if (value14 == 9u) {
            if (U32(load<U8>(value11, 0)) == 35u) goto done837;
        }
        store<U8>(scratch2, 396, 0u);
        store<U8>(scratch2, 392, 0u);
        goto done836;
    done837:;
        recordwriters1287((scratch3 + 24u), (value11 + 1u));
        recordwriters1287((scratch3 + 16u), (value11 + 3u));
        recordwriters1287((scratch3 + 8u), (value11 + 5u));
        recordwriters1287(scratch3, (value11 + 7u));
        word0 = scratch2;
        if (!load<U8>(scratch3, 25)) goto done841;
        if (!load<U8>(scratch3, 17)) goto done841;
        if (!load<U8>(scratch3, 9)) goto done841;
        if (!(load<U8>(scratch3, 1))) {
        done841:;
            store<U8>(scratch2, 392, 0u);
            word1 = 0u;
            goto done839;
        }
        word2 = load<U8>(scratch3, 16);
        word2 = word2 | (U32(load<U8>(scratch3, 24)) << 24);
        word2 = word2 | (U32(load<U8>(scratch3, 8)) << 8);
        store<U32>(scratch2, 392, (word2 | (U32(load<U8>(scratch3, 0)) << 16)));
        word1 = 1u;
    done839:;
        store<U8>(word0, 396, word1);
    done836:;
        clientmem::popframe(scratch3, 32);
        word0 = load<U32>(scratch2, 392);
        word2 = load<U8>(scratch2, 396);
        value4 = word2 ? word0 : (((value4 & 255u) | (((value10 & 255u) << 8) | (value1 << 16))) | 4278190080u);
        value1 = value4 >> 16;
        value10 = value4 >> 8;
        goto done829;
    }
    if (!textequalscstring(scratch3, 372363u)) goto done829;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 5u);
    store<U32>(scratch2, 200, 393970u);
    indirect1289((scratch2 + 392u), value7, value96);
    real0 = F32(load<F64>(scratch2, 392));
    word2 = load<U8>(scratch2, 400);
    value68 = word2 ? real0 : value68;
    goto done829;
done831:;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 5u);
    store<U32>(scratch2, 200, 393970u);
    store<U32>(scratch2, 136, value7);
    store<U8>(scratch2, 128, 0u);
    scratch3 = scratch2 + 128u;
    store<U32>(scratch2, 404, scratch3);
    value6 = scratch2 + 136u;
    store<U32>(scratch2, 400, value6);
    store<U32>(scratch2, 396, scratch3);
    store<U32>(scratch2, 392, value6);
    store<U32>(scratch2, 184, (scratch2 + 392u));
    word0 = scratch2 + 184u;
    word1 = scratch2 + 200u;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(scratch2, 136);
    scratch3 = load<U32>(word0, 8);
    word0 = load<U32>(scratch3, 4);
    value6 = load<U8>(scratch3, 11);
    word1 = value6;
    value6 = S32(S8(value6)) < 0;
    value8 = value6 ? word0 : word1;
    word0 = load<U32>(scratch3, 0);
    value6 = value6 ? word0 : scratch3;
    goto done829;
done830:;
    store<U32>(scratch2, 396, 5u);
    store<U32>(scratch2, 392, 393970u);
    store<U8>(scratch2, 400, 0u);
    scratch3 = indirect1096(value7, value88);
    value11 = load<U32>(scratch3, 0);
    word1 = load<U32>(scratch3, 4);
    value14 = load<U8>(scratch3, 11);
    word2 = value14;
    value14 = S32(S8(value14)) < 0;
    store<U32>(scratch2, 164, (value14 ? word1 : word2));
    store<U32>(scratch2, 160, (value14 ? value11 : scratch3));
    store<U64>(scratch2, 88, load<U64>(scratch2, 160));
    store<U32>(scratch2, 200, (scratch2 + 360u));
    scratch16 = clientmem::pushframe(16);
    value21 = load<U32>(scratch2, 88);
    value19 = load<U32>(scratch2, 92);
    if (value19) {
        do {
            if (S32(value19) <= 0) goto done846;
            value14 = value19 + value21;
            value18 = U32(load<U8>(425353u, 0));
            value11 = value19;
            scratch3 = value21;
            do {
                if (!value11) goto done846;
                scratch3 = recordreaders492(scratch3, value18, value11);
                word0 = scratch3;
                if (!word0) goto done846;
                if (!comparebytes(scratch3, 425353u, 1u)) goto branch848;
                ++scratch3;
                value11 = value14 - scratch3;
                word0 = value11;
            } while (S32(word0) > 0);
            goto done846;
        branch848:;
            if (scratch3 == value14) goto done846;
            value18 = scratch3 - value21;
            word0 = value18;
            if (!(word0 != 4294967295u)) {
            done846:;
                store<U32>(scratch2, 88, value21);
                store<U32>(scratch2, 92, value19);
                value89 = load<U64>(scratch2, 88);
                value11 = U32((value89 >> (32ull & 63)));
                word0 = value11;
                if (!word0) goto done842;
                value19 = load<U32>(scratch2, 200);
                scratch3 = U32(value89);
                do {
                    value14 = U32(load<U8>(scratch3, 0)) - 9u;
                    word0 = value14;
                    if (word0 > 23u) goto done850;
                    if (!((1u << (value14 & 31)) & 8388635u)) goto done850;
                    ++scratch3;
                    --value11;
                } while (value11);
                goto done842;
            done850:;
                do {
                    value14 = value11 - 1u;
                    value21 = U32(load<U8>((scratch3 + value14), 0u)) - 9u;
                    word0 = value21;
                    if (word0 > 23u) goto done852;
                    if (!((1u << (value21 & 31)) & 8388635u)) goto done852;
                    value11 = value14;
                } while (value11);
                goto done842;
            done852:;
                store<U64>(scratch16, 8, (U64(scratch3) | (U64(value11) << (32ull & 63))));
                browserhooks2567(value19, (scratch16 + 8u));
                goto done842;
            }
            value20 = load<U32>(scratch2, 200);
            store<U32>(scratch16, 12, U32(U32(value18 > value19) ? value19 : value18));
            store<U32>(scratch16, 8, value21);
            value89 = load<U64>(scratch16, 8);
            scratch3 = U32((value89 >> (32ull & 63)));
            word0 = scratch3;
            if (!word0) goto done853;
            value11 = U32(value89);
            do {
                value14 = U32(load<U8>(value11, 0)) - 9u;
                word0 = value14;
                if (word0 > 23u) goto done855;
                if (!((1u << (value14 & 31)) & 8388635u)) goto done855;
                ++value11;
                --scratch3;
            } while (scratch3);
            goto done853;
        done855:;
            do {
                value14 = scratch3 - 1u;
                value31 = U32(load<U8>((value11 + value14), 0u)) - 9u;
                word0 = value31;
                if (word0 > 23u) goto done857;
                if (!((1u << (value31 & 31)) & 8388635u)) goto done857;
                scratch3 = value14;
            } while (scratch3);
            goto done853;
        done857:;
            store<U64>(scratch16, 8, (U64(value11) | (U64(scratch3) << (32ull & 63))));
            browserhooks2567(value20, (scratch16 + 8u));
        done853:;
            scratch3 = value18 + 1u;
            value21 = value21 + scratch3;
            value19 = value19 - scratch3;
        } while (value19);
    }
    store<U32>(scratch2, 88, value21);
    store<U32>(scratch2, 92, 0u);
done842:;
    clientmem::popframe(scratch16, 16);
done829:;
    value7 = value7 + 16u;
    word0 = value7;
    if (word0 != value24) goto repeat828;
    goto done826;
done827:;
    value68 = 100.0f;
    value1 = 255u;
    value8 = 0u;
    value6 = 0u;
    value5 = 0u;
    value10 = 255u;
    value4 = 255u;
done826:;
    store<U32>(scratch2, 144, load<U32>(scratch2, 360));
    value89 = load<U64>(scratch2, 364);
    store<U32>(scratch2, 368, 0u);
    store<U64>(scratch2, 148, value89);
    store<U64>(scratch2, 360, 0ull);
    word0 = load<U32>(scratch2, 304);
    wide1 = U64(value13) | (U64(value22) << (32ull & 63));
    scratch3 = owners1626(word0, wide1, (scratch2 + 488u), (U64(value6) | (U64(value8) << (32ull & 63))), (scratch2 + 144u));
    value7 = load<U32>(scratch2, 152);
    value6 = load<U32>(scratch2, 144);
    if (value6) {
        value6 = value7 + (value6 * 12u);
        do {
            textview{value7}.release();
            value7 = value7 + 12u;
            word0 = value7;
        } while (word0 != value6);
        value7 = load<U32>(scratch2, 152);
    }
    store<U32>(scratch2, 144, 0u);
    freeblock(value7);
    store<F32>(scratch3, 4, value68);
    store<U8>(scratch3, 3, value1);
    store<U8>(scratch3, 2, value10);
    store<U8>(scratch3, 1, value4);
    store<U8>(scratch3, 0, value5);
    value7 = load<U32>(scratch2, 368);
    value1 = load<U32>(scratch2, 360);
    if (value1) {
        value1 = value7 + (value1 * 12u);
        do {
            textview{value7}.release();
            value7 = value7 + 12u;
            word0 = value7;
        } while (word0 != value1);
        value7 = load<U32>(scratch2, 368);
    }
    store<U32>(scratch2, 360, 0u);
    freeblock(value7);
    goto done612;
done818:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) != 16u;
    if (word0) goto done864;
    if (!(!comparetextbytes(value11, 383217u, 16u))) {
        value6 = load<U32>(value11, 4);
        value7 = load<U8>(value11, 11);
        value8 = value7;
        word0 = value8;
        goto done864;
    }
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 4u);
    store<U32>(scratch2, 360, 395326u);
    store<U32>(scratch2, 488, value12);
    store<U8>(scratch2, 136, 0u);
    value1 = scratch2 + 136u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 488u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    value6 = scratch2 + 392u;
    store<U32>(scratch2, 184, value6);
    store<U64>(scratch2, 200, value94);
    value7 = scratch2 + 184u;
    word0 = value7;
    value8 = scratch2 + 360u;
    word1 = value8;
    word2 = value23;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = load<U32>(scratch2, 488);
    value4 = load<U32>(word0, 8);
    value11 = load<U32>(value4, 0);
    value10 = load<U32>(value4, 4);
    value5 = U32(load<U8>(value4, 11));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 365053u);
    store<U32>(scratch2, 488, value12);
    store<U8>(scratch2, 136, 0u);
    store<U32>(scratch2, 404, value1);
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 184, value6);
    store<U64>(scratch2, 200, value90);
    word0 = value7;
    word1 = value8;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value68 = 0.0f;
    value6 = 1u;
    if (load<U8>(scratch2, 136)) goto done866;
    value1 = load<U32>(scratch2, 488);
    word0 = value1;
    if (!word0) goto done866;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done868;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
    done868:;
        value68 = F32(value102);
        value6 = 0u;
        goto done866;
    }
    if (scratch3 != 3u) goto done866;
    value6 = 0u;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value68 = F32((values460((word2 ? word0 : value1))));
done866:;
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 1u);
    store<U32>(scratch2, 200, 364939u);
    store<U32>(scratch2, 136, value12);
    store<U8>(scratch2, 128, 0u);
    value1 = scratch2 + 128u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 136u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    value1 = S32(S8(value5)) < 0;
    value5 = value1 ? value10 : value5;
    value4 = value1 ? value11 : value4;
    value8 = U32(__builtin_bit_cast(U32, value68));
    store<U32>(scratch2, 488, (scratch2 + 392u));
    store<U64>(scratch2, 184, value90);
    word0 = scratch2 + 488u;
    word1 = scratch2 + 200u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value68 = 0.0f;
    value7 = 1u;
    if (load<U8>(scratch2, 128)) goto done870;
    value1 = load<U32>(scratch2, 136);
    word0 = value1;
    if (!word0) goto done870;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            value102 = load<F64>(value1, 8);
            goto done872;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
    done872:;
        value68 = F32(value102);
        value7 = 0u;
        goto done870;
    }
    if (scratch3 != 3u) goto done870;
    value7 = 0u;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    value68 = F32((values460((word2 ? word0 : value1))));
done870:;
    value1 = load<U32>(scratch2, 304);
    store<U64>(scratch2, 360, (U64(value4) | (U64(value5) << (32ull & 63))));
    browserhooks2576((scratch2 + 392u), (value1 + 48u), (scratch2 + 360u));
    value1 = load<U32>(scratch2, 396);
    word2 = __builtin_bit_cast(U32, value68);
    store<U32>(value1, 16, (value7 ? 0u : word2));
    store<U32>(value1, 12, (value6 ? 0u : value8));
    goto done612;
done864:;
    word0 = U32(U32(S32(S8(value8)) < 0) ? value6 : value7) == 10u;
    if (!(!word0)) {
        if (!comparetextbytes(value11, 370314u, 10u)) goto done874;
    }
    if (!textequalscstring(value11, 378584u)) goto done612;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 1u);
    store<U32>(scratch2, 392, 365053u);
    indirect914((scratch2 + 200u), value12, (scratch2 + 392u));
    value69 = load<F32>(scratch2, 200);
    scratch3 = U32(load<U8>(scratch2, 204));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 364939u);
    indirect914((scratch2 + 184u), value12, (scratch2 + 360u));
    value68 = load<F32>(scratch2, 184);
    value4 = U32(load<U8>(scratch2, 188));
    value1 = load<U32>(scratch2, 304);
    store<U8>(value1, 184, 1u);
    value68 = value4 ? value68 : 0.0f;
    store<F32>(value1, 180, value68);
    value69 = scratch3 ? value69 : 0.0f;
    store<F32>(value1, 176, value69);
    value6 = newblock(28u);
    store<F32>(value6, 4, (value69 + -30.0f));
    store<F32>(value6, 20, value69);
    store<U32>(value6, 0, 4557468u);
    store<U64>(value6, 12, 4787326405009473536ull);
    store<F32>(value6, 8, (value68 + -30.0f));
    store<F32>(value6, 24, value68);
    value1 = load<U32>(scratch2, 268);
    word0 = load<U32>(value1, 8);
    word0 = owners1620(word0, value1, value6);
    value1 = load<U32>(scratch2, 260);
    word0 = value1;
    scratch3 = load<U32>(scratch2, 256);
    value7 = scratch3 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value19 = load<U32>(scratch2, 264);
        goto done876;
    }
    value5 = value1 ? (value1 << 1) : 16u;
    do {
        value4 = value5;
        value5 = value4 << 1;
    } while (value4 < value7);
    value8 = load<U32>(scratch2, 264);
    value19 = allocblock((value4 << 2));
    if (scratch3) {
        value5 = 0u;
        value1 = scratch3;
        do {
            value10 = value5 << 2;
            value11 = value8 + value10;
            value14 = load<U32>(value11, 0);
            store<U32>(value11, 0, 0u);
            store<U32>((value10 + value19), 0u, value14);
            value11 = load<U32>(value11, 0);
            if (value11) {
                word0 = value11;
                word1 = load<U32>(value11, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value1 = load<U32>(scratch2, 256);
            }
            ++value5;
            word0 = value5;
        } while (word0 < value1);
    }
    freeblock(value8);
    store<U32>(scratch2, 264, value19);
    store<U32>(scratch2, 260, value4);
done876:;
    store<U32>((value19 + (scratch3 << 2)), 0u, value6);
    store<U32>(scratch2, 256, value7);
    goto done612;
done874:;
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 8u);
    store<U32>(scratch2, 392, 382983u);
    indirect914((scratch2 + 360u), value12, (scratch2 + 392u));
    real0 = load<F32>(scratch2, 360);
    word2 = load<U8>(scratch2, 364);
    if ((word2 ? real0 : 0.0f) != 0.0f) goto done611;
    value4 = load<U32>(scratch2, 304);
    value1 = load<U32>(value4, 76);
    word0 = value1;
    value5 = load<U32>(value4, 72);
    value6 = value5 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value4, 80);
        goto done882;
    }
    value1 = value1 ? (value1 << 1) : 2u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value6);
    value7 = load<U32>(value4, 80);
    value1 = allocblock((scratch3 * 24u));
    value8 = copymemory(value1, value7, (value5 * 24u));
    freeblock(value7);
    store<U32>(value4, 80, value8);
    store<U32>(value4, 76, scratch3);
done882:;
    value1 = value1 + (value5 * 24u);
    store<U64>(value1, 0, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    store<U32>(value4, 72, value6);
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 1u);
    store<U32>(scratch2, 392, 365053u);
    indirect914((scratch2 + 488u), value12, (scratch2 + 392u));
    value68 = load<F32>(scratch2, 488);
    scratch3 = U32(load<U8>(scratch2, 492));
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 1u);
    store<U32>(scratch2, 360, 364939u);
    indirect914((scratch2 + 136u), value12, (scratch2 + 360u));
    value69 = load<F32>(scratch2, 136);
    value4 = U32(load<U8>(scratch2, 140));
    store<U8>(scratch2, 208, 0u);
    store<U32>(scratch2, 204, 5u);
    store<U32>(scratch2, 200, 388414u);
    indirect914((scratch2 + 128u), value12, (scratch2 + 200u));
    value70 = load<F32>(scratch2, 128);
    value5 = U32(load<U8>(scratch2, 132));
    store<U8>(scratch2, 192, 0u);
    store<U32>(scratch2, 188, 6u);
    store<U32>(scratch2, 184, 370732u);
    indirect914((scratch2 + 120u), value12, (scratch2 + 184u));
    value74 = load<F32>(scratch2, 120);
    value6 = U32(load<U8>(scratch2, 124));
    store<F32>(value1, 16, (value5 ? value70 : 0.0f));
    store<F32>(value1, 12, (value4 ? value69 : 0.0f));
    store<F32>(value1, 8, (scratch3 ? value68 : 0.0f));
    store<F32>(value1, 20, (value6 ? value74 : 0.0f));
    store<U8>(scratch2, 400, 0u);
    store<U32>(scratch2, 396, 10u);
    store<U32>(scratch2, 392, 375730u);
    scratch3 = clientmem::pushframe(48);
    value7 = value12;
    store<U32>(scratch3, 28, value7);
    value4 = U32((value88 >> (32ull & 63)));
    if (value4) {
        value7 = U32(value88);
        value4 = value7 + (value4 * 12u);
        value5 = 0u;
        value89 = load<U64>(4556768u, 0);
        do {
            if (!load<U32>(scratch3, 28)) goto done887;
            store<U8>(scratch3, 27, 0u);
            value6 = scratch3 + 27u;
            store<U32>(scratch3, 20, value6);
            value8 = scratch3 + 28u;
            store<U32>(scratch3, 16, value8);
            store<U32>(scratch3, 12, value6);
            store<U32>(scratch3, 8, value8);
            value6 = load<U8>(value7, 8);
            word0 = value6 == 255u;
            if (word0) goto done886;
            store<U32>(scratch3, 32, (scratch3 + 8u));
            store<U64>(scratch3, 40, value89);
            word0 = scratch3 + 32u;
            word1 = value7;
            word2 = load<U32>(((scratch3 + 40u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            if (load<U8>(scratch3, 27)) goto done887;
            value7 = value7 + 12u;
            word0 = value7;
        } while (word0 != value4);
        value7 = load<U32>(scratch3, 28);
        word0 = value7;
        if (!word0) goto done887;
    }
    value5 = 0u;
    if (load<U32>(value7, 0) != 4u) goto done887;
    value5 = load<U32>(value7, 8);
done887:;
    clientmem::popframe(scratch3, 48);
    word0 = value5;
    goto done885;
done886:;
    browserhooks413();
    __builtin_trap();
done885:;
    scratch3 = word0;
    if (!word0) goto done612;
    value7 = load<U32>(scratch3, 0);
    word0 = value7;
    value4 = load<U32>(scratch3, 4);
    word1 = value4;
    if (word0 == word1) goto done612;
    do {
        store<U8>(scratch2, 368, 0u);
        store<U32>(scratch2, 364, 4u);
        store<U32>(scratch2, 360, 395326u);
        store<U32>(scratch2, 184, value7);
        if (!value7) goto done891;
        store<U8>(scratch2, 488, 0u);
        scratch3 = scratch2 + 488u;
        store<U32>(scratch2, 404, scratch3);
        value5 = scratch2 + 184u;
        store<U32>(scratch2, 400, value5);
        store<U32>(scratch2, 396, scratch3);
        store<U32>(scratch2, 392, value5);
        store<U32>(scratch2, 200, (scratch2 + 392u));
        word0 = scratch2 + 200u;
        word1 = scratch2 + 360u;
        word2 = value23;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        if (load<U8>(scratch2, 488)) goto done891;
        scratch3 = load<U32>(scratch2, 184);
        word0 = scratch3;
        if (!word0) goto done891;
        if (load<U32>(scratch3, 0) != 3u) goto done891;
        scratch3 = load<U32>(scratch3, 8);
        word0 = scratch3;
        if (!word0) goto done891;
        if (!(!textequalscstring(scratch3, 385278u))) {
            store<U8>(scratch2, 400, 0u);
            store<U32>(scratch2, 396, 5u);
            store<U32>(scratch2, 392, 393970u);
            indirect1623((scratch2 + 360u), value7, (scratch2 + 392u));
            scratch3 = load<U32>(scratch2, 360);
            store<U32>(value1, 0, scratch3);
            if (scratch3 < 101u) goto done891;
            browserhooks436(388652u, 0u);
            __builtin_trap();
        }
        if (!textequalscstring(scratch3, 382945u)) goto done891;
        store<U32>(scratch2, 396, 5u);
        store<U32>(scratch2, 392, 393970u);
        store<U8>(scratch2, 400, 0u);
        indirect1623((scratch2 + 360u), value7, (scratch2 + 392u));
        scratch3 = load<U32>(scratch2, 360);
        store<U32>(value1, 4, U32(U32(S32(scratch3) > 0) ? scratch3 : 0u));
    done891:;
        value7 = value7 + 16u;
        word0 = value7;
    } while (word0 != value4);
done612:;
    freeblock(value17);
    store<U32>(scratch2, 312, 0u);
    freeblock(load<U32>(scratch2, 320));
    store<U32>(scratch2, 328, 0u);
    freeblock(load<U32>(scratch2, 336));
    goto done521;
done611:;
    browserhooks436(364053u, 0u);
    __builtin_trap();
done523:;
    real0 = 0.0f;
done522:;
    value79 = real0;
    store<U8>(scratch2, 336, 0u);
    store<U32>(scratch2, 332, 6u);
    store<U32>(scratch2, 328, 370732u);
    store<U32>(scratch2, 200, value12);
    store<U8>(scratch2, 184, 0u);
    value1 = scratch2 + 184u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 200u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 240, (scratch2 + 392u));
    word0 = scratch2 + 240u;
    word1 = scratch2 + 328u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    if (load<U8>(scratch2, 184)) goto done894;
    value1 = load<U32>(scratch2, 200);
    word0 = value1;
    if (!word0) goto done894;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            real0 = F32(load<F64>(value1, 8));
            goto done893;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        real0 = F32(value102);
        goto done893;
    }
    if (scratch3 != 3u) goto done894;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    real0 = F32((values460((word2 ? word0 : value1))));
    goto done893;
done894:;
    real0 = 0.0f;
done893:;
    value74 = real0;
    store<U8>(scratch2, 368, 0u);
    store<U32>(scratch2, 364, 8u);
    store<U32>(scratch2, 360, 382983u);
    store<U32>(scratch2, 240, value12);
    store<U8>(scratch2, 200, 0u);
    value1 = scratch2 + 200u;
    store<U32>(scratch2, 404, value1);
    scratch3 = scratch2 + 240u;
    store<U32>(scratch2, 400, scratch3);
    store<U32>(scratch2, 396, value1);
    store<U32>(scratch2, 392, scratch3);
    store<U32>(scratch2, 328, (scratch2 + 392u));
    word0 = scratch2 + 328u;
    word1 = scratch2 + 360u;
    word2 = value26;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value73 = value68 - value74;
    if (load<U8>(scratch2, 200)) goto done898;
    value1 = load<U32>(scratch2, 240);
    word0 = value1;
    if (!word0) goto done898;
    scratch3 = load<U32>(value1, 0);
    word0 = scratch3;
    if ((word0 & 4294967291u) == 2u) {
        if (scratch3 != 6u) {
            real0 = F32(load<F64>(value1, 8));
            goto done897;
        }
        store<U32>(value1, 0, 2u);
        value102 = F64(S64(load<U64>(value1, 8)));
        store<F64>(value1, 8, value102);
        real0 = F32(value102);
        goto done897;
    }
    if (scratch3 != 3u) goto done898;
    value1 = load<U32>(value1, 8);
    word0 = load<U32>(value1, 0);
    word2 = S32(load<S8>(value1, 11)) < 0;
    real0 = F32((values460((word2 ? word0 : value1))));
    goto done897;
done898:;
    real0 = 0.0f;
done897:;
    value68 = real0;
    value1 = load<U32>(scratch2, 304);
    scratch3 = load<U32>(value1, 128);
    value4 = load<U32>(value1, 124);
    store<F32>(scratch2, 184, value69);
    store<F32>(scratch2, 488, value73);
    value82 = F32((F64(value68) * 0.017453292519943295));
    store<F32>(scratch2, 120, value82);
    value68 = F32(value4);
    value8 = load<U32>(scratch2, 312);
    store<F32>(scratch2, 136, ((value68 / F32(U32(load<U16>(value8, 560)))) * (value79 / value68)));
    value68 = F32(scratch3);
    store<F32>(scratch2, 128, ((value68 / F32(U32(load<U16>(value8, 562)))) * (value74 / value68)));
    store<U32>(scratch2, 408, value1);
    scratch3 = scratch2 + 488u;
    store<U32>(scratch2, 416, scratch3);
    value4 = scratch2 + 184u;
    store<U32>(scratch2, 412, value4);
    value5 = scratch2 + 312u;
    store<U32>(scratch2, 404, value5);
    value6 = scratch2 + 128u;
    store<U32>(scratch2, 400, value6);
    value7 = scratch2 + 136u;
    store<U32>(scratch2, 396, value7);
    value11 = scratch2 + 120u;
    store<U32>(scratch2, 392, value11);
    store<U32>(scratch2, 376, value1);
    store<U32>(scratch2, 384, scratch3);
    store<U32>(scratch2, 380, value4);
    store<U32>(scratch2, 372, value5);
    store<U32>(scratch2, 368, value6);
    store<U32>(scratch2, 364, value7);
    store<U32>(scratch2, 360, value11);
    store<U32>(scratch2, 352, (scratch2 + 392u));
    scratch3 = load<U8>(value8, 568);
    if (scratch3) {
        value8 = value8 + 576u;
        scratch3 = value8 + (scratch3 * 40u);
        do {
            store<U32>(scratch2, 340, value1);
            store<U32>(scratch2, 332, value1);
            store<U32>(scratch2, 336, (scratch2 + 392u));
            store<U32>(scratch2, 328, (scratch2 + 352u));
            value4 = load<U8>(value8, 32);
            word0 = value4;
            if (word0 == 255u) goto done516;
            store<U32>(scratch2, 200, (scratch2 + 328u));
            store<U64>(scratch2, 240, value100);
            word0 = scratch2 + 200u;
            word1 = value8;
            word2 = load<U32>(((scratch2 + 240u) + (value4 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value8 = value8 + 40u;
            word0 = value8;
        } while (word0 != scratch3);
        value8 = load<U32>(scratch2, 312);
    }
    scratch3 = load<U32>(value8, 0);
    if (scratch3) {
        value4 = load<U32>(value8, 8);
        value8 = value4 ? value4 : (value8 + 16u);
        scratch3 = value8 + (scratch3 * 272u);
        do {
            store<U32>(scratch2, 348, value1);
            store<U32>(scratch2, 336, value1);
            value4 = scratch2 + 360u;
            store<U32>(scratch2, 344, value4);
            store<U32>(scratch2, 340, value4);
            store<U32>(scratch2, 332, (scratch2 + 352u));
            store<U32>(scratch2, 328, (scratch2 + 120u));
            value4 = load<U8>(value8, 264);
            word0 = value4;
            if (word0 == 255u) goto done516;
            store<U32>(scratch2, 200, (scratch2 + 328u));
            store<U64>(scratch2, 240, value99);
            word0 = scratch2 + 200u;
            word1 = value8;
            word2 = load<U32>(((scratch2 + 240u) + (value4 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            value8 = value8 + 272u;
            word0 = value8;
        } while (word0 != scratch3);
    }
    value72 = value79;
    value70 = value73;
    value75 = value69;
    value68 = value74;
    if (value82 != 0.0f) {
        value83 = (value69 + value79) - value69;
        value72 = sinef(value82);
        value76 = value83 * value72;
        value75 = cosinef(value82);
        value84 = ((value74 + value73) - value73) - value74;
        value70 = value75 * value84;
        value68 = value73 + (value74 + (value76 + value70));
        value86 = value69 - value69;
        value77 = value72 * value86;
        value70 = value73 + (value74 + (value77 + value70));
        value87 = (value73 - value73) - value74;
        value85 = value75 * value87;
        value76 = value73 + (value74 + (value76 + value85));
        value77 = value73 + (value74 + (value77 + value85));
        value85 = value77 + 0.0f;
        real2 = U32(value76 > value85) ? value76 : value85;
        value76 = U32(value76 < value77) ? value76 : value77;
        value77 = (real2 - value76) + value76;
        real1 = U32(value70 > value77) ? value70 : value77;
        value70 = U32(value70 < value76) ? value70 : value76;
        value76 = (real1 - value70) + value70;
        value70 = U32(value68 < value70) ? value68 : value70;
        value68 = (U32(value68 > value76) ? value68 : value76) - value70;
        value77 = value83 * value75;
        value83 = value72 * (-value84);
        value76 = value69 + (value77 + value83);
        value84 = value86 * value75;
        value75 = value69 + (value84 + value83);
        real3 = value77;
        value77 = value72 * (-value87);
        value72 = value69 + (real3 + value77);
        value77 = value69 + (value84 + value77);
        value83 = value77 + 0.0f;
        real2 = U32(value72 > value83) ? value72 : value83;
        value72 = U32(value72 < value77) ? value72 : value77;
        value77 = (real2 - value72) + value72;
        value72 = U32(value72 > value75) ? value75 : value72;
        value75 = ((U32(value75 > value77) ? value75 : value77) - value72) + value72;
        real0 = U32(value75 < value76) ? value76 : value75;
        value75 = U32(value72 > value76) ? value76 : value72;
        value72 = real0 - value75;
    }
    scratch3 = newblock(48u);
    store<F32>(scratch3, 4, value75);
    store<F32>(scratch3, 44, value82);
    store<F32>(scratch3, 20, value69);
    store<U32>(scratch3, 0, 4423996u);
    store<F32>(scratch3, 16, value68);
    store<F32>(scratch3, 12, value72);
    store<F32>(scratch3, 8, value70);
    store<F32>(scratch3, 32, value74);
    store<F32>(scratch3, 28, value79);
    store<F32>(scratch3, 24, value73);
    store<U64>(scratch3, 36, load<U64>(scratch2, 312));
    value1 = load<U32>(scratch2, 268);
    word0 = load<U32>(value1, 8);
    word0 = owners1620(word0, value1, scratch3);
    value1 = load<U32>(scratch2, 260);
    word0 = value1;
    value4 = load<U32>(scratch2, 256);
    value5 = value4 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value11 = load<U32>(scratch2, 264);
        goto done906;
    }
    value8 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value8;
        value8 = value1 << 1;
    } while (value1 < value5);
    value8 = 0u;
    value6 = load<U32>(scratch2, 264);
    value11 = allocblock((value1 << 2));
    if (value4) {
        do {
            value10 = value8 << 2;
            value7 = value6 + value10;
            value17 = load<U32>(value7, 0);
            store<U32>(value7, 0, 0u);
            store<U32>((value10 + value11), 0u, value17);
            value7 = load<U32>(value7, 0);
            if (value7) {
                word0 = value7;
                word1 = load<U32>(value7, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            ++value8;
            word0 = value8;
        } while (word0 < value4);
    }
    freeblock(value6);
    store<U32>(scratch2, 264, value11);
    store<U32>(scratch2, 260, value1);
done906:;
    store<U32>((value11 + (value4 << 2)), 0u, scratch3);
    store<U32>(scratch2, 256, value5);
done521:;
    value12 = value12 + 16u;
    word0 = value12;
    if (word0 != value29) goto repeat517;
    value11 = load<U32>(scratch2, 268);
    value17 = load<U32>(scratch2, 256);
    if (!value17) {
        goto done514;
    done516:;
        browserhooks413();
        __builtin_trap();
    done515:;
        value17 = 0u;
        value11 = load<U32>(scratch2, 268);
    done514:;
        value1 = load<U32>(value11, 8);
        word0 = load<U32>(value1, 16);
        word1 = load<U32>(value1, 24);
        if (!recordreaders1095(word0, word1, value11)) goto done512;
    }
    value14 = load<U32>(scratch2, 264);
    store<U64>(scratch2, 264, 0ull);
    value19 = load<U32>(scratch2, 260);
    store<U64>(scratch2, 256, 0ull);
    value5 = load<U32>(scratch2, 304);
    value1 = load<U32>(value5, 92);
    word0 = value1;
    value8 = load<U32>(value5, 88);
    value12 = value8 + 1u;
    word1 = value12;
    if (word0 >= word1) {
        scratch3 = load<U32>(value5, 96);
        goto done912;
    }
    value7 = value1 ? (value1 << 1) : 2u;
    do {
        value1 = value7;
        value7 = value1 << 1;
    } while (value1 < value12);
    value10 = load<U32>(value5, 96);
    value4 = 0u;
    scratch3 = allocblock((value1 * 24u));
    if (value8) {
        do {
            value6 = value4 * 24u;
            value7 = scratch3 + value6;
            store<U8>(value7, 20, 255u);
            store<U8>(value7, 0, 0u);
            value6 = value6 + value10;
            scratch16 = load<U8>(value6, 20);
            word0 = scratch16;
            if (word0 == 255u) goto done917;
            store<U64>(scratch2, 392, value97);
            word0 = scratch2 + 360u;
            word1 = value7;
            word2 = value6;
            word3 = load<U32>(((scratch2 + 392u) + (scratch16 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            store<U8>(value7, 20, U32(load<U8>(value6, 20)));
            value7 = load<U8>(value6, 20);
            word0 = value7;
            if (word0 == 255u) goto done917;
            store<U64>(scratch2, 392, value98);
            word0 = scratch2 + 360u;
            word1 = value6;
            word2 = load<U32>(((scratch2 + 392u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        done917:;
            store<U8>(value6, 20, 255u);
            ++value4;
            word0 = value4;
        } while (word0 < load<U32>(value5, 88));
    }
    freeblock(value10);
    store<U32>(value5, 96, scratch3);
    store<U32>(value5, 92, value1);
done912:;
    value1 = scratch3 + (value8 * 24u);
    store<U8>(value1, 20, 1u);
    store<U32>(value1, 12, value11);
    store<U32>(value1, 8, value14);
    store<U32>(value1, 4, value19);
    store<U32>(value1, 0, value17);
    store<U32>(value5, 88, value12);
    freeblock(0u);
    goto done511;
done512:;
    freeblock(owners2575(value11));
done511:;
    freeblock(load<U32>(scratch2, 264));
done141:;
    value28 = value28 + 16u;
    word0 = value28;
    if (word0 != value54) goto repeat140;
    goto done48;
branch49:;
    store<U32>(scratch2, 0, value5);
    browserhooks436(377788u, scratch2);
    __builtin_trap();
done48:;
    indirect1627(load<U32>(scratch2, 304));
    textview{scratch2, 272}.release();
    word0 = owners420((scratch2 + 288u));
    value1 = load<U32>(scratch2, 304);
    clientmem::popframe(scratch2, 496);
    word0 = value1;
    goto done46;
done47:;
    input = scratch2 + 392u;
    word0 = !input;
    if (word0) goto done919;
    word0 = !load<U32>(input, 32);
    if (word0) goto done919;
    value1 = load<U32>(input, 36);
    word0 = !value1;
    if (word0) goto done919;
    scratch3 = load<U32>(input, 28);
    word0 = !scratch3;
    if (word0) goto done919;
    word0 = load<U32>(scratch3, 0) != input;
    if (word0) goto done919;
    word0 = (load<U32>(scratch3, 4) - 16180u) > 31u;
    if (word0) goto done919;
    value4 = load<U32>(scratch3, 56);
    if (value4) {
        word0 = load<U32>(input, 40);
        word1 = value4;
        word2 = value1;
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        scratch3 = load<U32>(input, 28);
        value1 = load<U32>(input, 36);
    }
    word0 = load<U32>(input, 40);
    word1 = scratch3;
    word2 = value1;
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = input;
    store<U32>(word0, 28, 0u);
done919:;
    abortapp();
    __builtin_trap();
done46:;
    value19 = word0;
    if (!(!word0)) {
        value15 = newblock(16u);
        store<U32>(value15, 12, value19);
        store<U32>(value15, 0, 4556748u);
        store<U64>(value15, 4, 0ull);
    }
    store<U32>(frame, 12, value15);
    store<U32>(frame, 8, value19);
    if (!value27) goto done15;
    value1 = load<U32>(value27, 4);
    store<U32>(value27, 4, (value1 - 1u));
    if (value1) goto done16;
    goto done17;
done32:;
    value14 = load<U8>(scratch9, 4600);
    if (!value14) goto branch922;
    value17 = scratch9 + 4599u;
    value12 = (scratch9 + 160u) | 1u;
repeat923:;
    value7 = U32(load<U16>((value17 + (value14 << 1)), 0u));
    --value14;
    store<U8>(scratch9, 4600, value14);
    value5 = value7 >> 8;
    word0 = value5;
    value1 = value7 & 255u;
    word2 = value1;
    if (load<U8>((word0 + ((scratch9 + 5296u) + (word2 * 5u))), 0u)) goto done924;
    value1 = (value5 * 5u) + value1;
    store<U8>(scratch9, 4145, value1);
    store<U8>(((value1 + scratch9) + 4170u), 0u, 0u);
    store<U16>(scratch9, 161, value7);
    value8 = 1u;
    store<U8>(scratch9, 160, 1u);
    value4 = 1u;
repeat925:;
    scratch3 = value7;
repeat928:;
    value1 = value5;
repeat929:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done933;
        case 1: goto done932;
        case 2: goto done931;
        default: goto done930;
    }
done933:;
    value7 = 0u;
    value5 = value1;
    if (!(scratch3 & 255u)) goto repeat925;
    word0 = scratch3 - 1u;
    goto done926;
done932:;
    if ((scratch3 & 255u) > 3u) goto repeat929;
    value5 = value1;
    word0 = scratch3 + 1u;
    goto done926;
done931:;
    value5 = 0u;
    if (!(value1 & 255u)) goto repeat928;
    word0 = value1 - 1u;
    goto done927;
done930:;
    if ((value1 & 255u) > 3u) goto repeat929;
    word0 = value1 + 1u;
done927:;
    value5 = word0;
    word0 = scratch3;
done926:;
    value7 = word0;
    value11 = word0 & 255u;
    value6 = value11 | (value5 << 8);
    word0 = value12;
    value10 = value5 & 255u;
    scratch3 = (value10 * 5u) + value11;
    scratch16 = (scratch9 + scratch3) + 4170u;
    value21 = load<U8>(scratch16, 0);
    word1 = value21;
    value18 = value4 & 255u;
    word2 = value18;
    if (word1 < word2) {
        value1 = value8 & 255u;
        word1 = value1;
        if (scratch3 != U32(load<U8>(((scratch9 + value21) + 4145u), 0u))) goto done936;
        if (!(value8 & 255u)) goto done935;
        scratch3 = 0u;
        value4 = 1u;
        value5 = 1u;
        do {
            value6 = scratch3 + 1u;
            value7 = scratch3 << 1;
            scratch16 = value12 + value7;
            word1 = scratch16;
            if (U32(load<U8>(word1, 0)) != value11) goto done940;
            if (U32(load<U8>(scratch16, 1)) != value10) goto done940;
            if (value1 > scratch3) {
                value4 = value1;
                goto done941;
            }
            value1 = value1 << 1;
            word1 = fillmemory((value12 + value1), 0u, ((value7 - value1) + 2u));
            store<U8>(scratch9, 160, value5);
            value8 = value5;
        done941:;
            if (value4 <= value6) goto done939;
            value1 = value5 & 255u;
            scratch3 = (value8 - 1u) & 255u;
            value8 = U32(value1 < scratch3) ? value1 : scratch3;
            store<U8>(scratch9, 160, value8);
            goto done939;
        done940:;
            ++value4;
            ++value5;
            scratch3 = value6;
            word1 = scratch3;
        } while (word1 != value1);
    done939:;
        value1 = value8 & 255u;
        value6 = value12 + (value1 << 1);
        value4 = 0u;
        if (value1) {
            scratch3 = value12;
            do {
                value1 = load<U16>(scratch3, 0);
                value1 = ((value1 >> 8) * 5u) + (value1 & 255u);
                value5 = (scratch9 + value1) + 4170u;
                value7 = load<U8>(value5, 0);
                word1 = value7;
                value11 = value4 & 255u;
                word2 = value11;
                if (word1 < word2) {
                    if (value1 == U32(load<U8>(((value7 + scratch9) + 4145u), 0u))) goto done945;
                }
                store<U8>(((scratch9 + value11) + 4145u), 0u, value1);
                store<U8>(value5, 0, value4);
                ++value4;
                store<U8>(scratch9, 4144, value4);
            done945:;
                scratch3 = scratch3 + 2u;
                word1 = scratch3;
            } while (word1 != value6);
            goto done934;
        }
        value8 = 0u;
        goto done934;
    }
    word1 = value8 & 255u;
done936:;
    store<U16>((word0 + (word1 << 1)), 0u, value6);
    store<U8>(((scratch9 + value18) + 4145u), 0u, scratch3);
    ++value8;
    store<U8>(scratch9, 160, value8);
    store<U8>(scratch16, 0, value4);
    ++value4;
    if (!U32(load<U8>((((scratch9 + 5296u) + (value11 * 5u)) + value10), 0u))) goto repeat925;
    scratch3 = 0u;
    value5 = value8 & 255u;
    word0 = value5;
    if (!word0) goto done924;
    do {
        value1 = value12 + (scratch3 << 1);
        value6 = load<U8>(value1, 0);
        value4 = value6 * 5u;
        value1 = load<U8>(value1, 1);
        store<U8>(((value4 + (scratch9 + 5296u)) + value1), 0u, 1u);
        ++scratch3;
        word1 = scratch3;
        if (value5 > word1) {
            value8 = value12 + (scratch3 << 1);
            value7 = U32(load<U8>(value8, 1));
            value8 = load<U8>(value8, 0);
            word1 = value8;
            if (value6 > word1) {
                value1 = ((scratch9 + 5056u) + value4) + value1;
                store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | 1u));
                word0 = 2u;
                goto done949;
            }
            if (value6 < value8) {
                value1 = ((scratch9 + 5056u) + value4) + value1;
                store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | 2u));
                word0 = 1u;
                goto done949;
            }
            value4 = ((scratch9 + 5056u) + value4) + value1;
            value6 = U32(load<U8>(value4, 0));
            if (value1 > value7) {
                store<U8>(value4, 0, (value6 | 4u));
                word0 = 8u;
                goto done949;
            }
            store<U8>(value4, 0, (value6 | 8u));
            word0 = 4u;
        done949:;
            value1 = word0;
            value4 = ((scratch9 + 5056u) + (value8 * 5u)) + value7;
            store<U8>(value4, 0, (U32(load<U8>(value4, 0)) | value1));
        }
    } while (scratch3 != value5);
    goto done924;
done935:;
    value8 = 0u;
    store<U8>(scratch9, 4144, 0u);
    value6 = value12;
    value4 = 0u;
done934:;
    value1 = value6 - 2u;
    value7 = U32(load<U8>(value1, 0));
    value5 = U32(load<U8>(value1, 1));
    goto repeat925;
done924:;
    if ((value14 & 255u)) goto repeat923;
branch922:;
repeat954:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value6 = urem((U32((value88 >> (32ull & 63)))), 5u);
    value4 = value6;
    word0 = value4;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value7 = urem((U32((value88 >> (32ull & 63)))), 5u);
    value1 = value7;
    word0 = value1;
repeat956:;
    value5 = value4;
repeat957:;
    scratch3 = value1;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done959;
        case 1: goto done961;
        case 2: goto done958;
        default: goto done960;
    }
done961:;
    value8 = value5 & 255u;
    value4 = U32(value5 + U32(value8 < 4u));
    if (value8 > 3u) goto repeat956;
    goto done955;
done960:;
    value4 = scratch3 & 255u;
    value1 = U32(scratch3 + U32(value4 < 4u));
    if (value4 > 3u) goto repeat957;
    value4 = value5;
    scratch3 = value1;
    goto done955;
done959:;
    value4 = 0u;
    if (!(value5 & 255u)) goto repeat956;
    value4 = value5 - 1u;
    goto done955;
done958:;
    value1 = 0u;
    if (!(scratch3 & 255u)) goto repeat957;
    --scratch3;
    value4 = value5;
done955:;
    value1 = value4 & 255u;
    word1 = value1;
    if (value6 > word1) {
        value5 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
        value6 = load<U8>(value5, 0);
        word0 = value6;
        if ((word0 & 1u)) goto repeat954;
        value4 = 2u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 2u)) goto repeat954;
        store<U8>(value5, 0, (value6 | 1u));
        goto done953;
    }
    if (value1 > value6) {
        value5 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
        value6 = load<U8>(value5, 0);
        word0 = value6;
        if ((word0 & 2u)) goto repeat954;
        value4 = 1u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 1u)) goto repeat954;
        store<U8>(value5, 0, (value6 | 2u));
        goto done953;
    }
    value6 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
    value5 = U32(load<U8>(value6, 0));
    scratch3 = scratch3 & 255u;
    word1 = scratch3;
    if (value7 > word1) {
        if ((value5 & 4u)) goto repeat954;
        value4 = 8u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + scratch3;
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 8u)) goto repeat954;
        store<U8>(value6, 0, (value5 | 4u));
        goto done953;
    }
    if ((value5 & 8u)) goto repeat954;
    value4 = 4u;
    scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + scratch3;
    word0 = scratch3;
    if ((U32(load<U8>(word0, 0)) & 4u)) goto repeat954;
    store<U8>(value6, 0, (value5 | 8u));
done953:;
    store<U8>(scratch3, 0, (U32(load<U8>(scratch3, 0)) | value4));
repeat966:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value6 = urem((U32((value88 >> (32ull & 63)))), 5u);
    value4 = value6;
    word0 = value4;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value7 = urem((U32((value88 >> (32ull & 63)))), 5u);
    value1 = value7;
    word0 = value1;
repeat968:;
    value5 = value4;
repeat969:;
    scratch3 = value1;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done971;
        case 1: goto done973;
        case 2: goto done970;
        default: goto done972;
    }
done973:;
    value8 = value5 & 255u;
    value4 = U32(value5 + U32(value8 < 4u));
    if (value8 > 3u) goto repeat968;
    goto done967;
done972:;
    value4 = scratch3 & 255u;
    value1 = U32(scratch3 + U32(value4 < 4u));
    if (value4 > 3u) goto repeat969;
    value4 = value5;
    scratch3 = value1;
    goto done967;
done971:;
    value4 = 0u;
    if (!(value5 & 255u)) goto repeat968;
    value4 = value5 - 1u;
    goto done967;
done970:;
    value1 = 0u;
    if (!(scratch3 & 255u)) goto repeat969;
    --scratch3;
    value4 = value5;
done967:;
    value1 = value4 & 255u;
    word1 = value1;
    if (value6 <= word1) {
        if (value1 <= value6) {
            value5 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
            value4 = U32(load<U8>(value5, 0));
            scratch3 = scratch3 & 255u;
            word1 = scratch3;
            if (value7 <= word1) {
                if ((value4 & 8u)) goto repeat966;
                scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + scratch3;
                word0 = scratch3;
                if ((U32(load<U8>(word0, 0)) & 4u)) goto repeat966;
                store<U8>(value5, 0, (value4 | 8u));
                word0 = 4u;
                goto done965;
            }
            if ((value4 & 4u)) goto repeat966;
            scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + scratch3;
            word0 = scratch3;
            if ((U32(load<U8>(word0, 0)) & 8u)) goto repeat966;
            store<U8>(value5, 0, (value4 | 4u));
            word0 = 8u;
            goto done965;
        }
        value4 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
        value5 = load<U8>(value4, 0);
        word0 = value5;
        if ((word0 & 2u)) goto repeat966;
        scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 1u)) goto repeat966;
        store<U8>(value4, 0, (value5 | 2u));
        word0 = 1u;
        goto done965;
    }
    value4 = ((scratch9 + 5056u) + (value6 * 5u)) + value7;
    value5 = load<U8>(value4, 0);
    word0 = value5;
    if ((word0 & 1u)) goto repeat966;
    scratch3 = ((scratch9 + 5056u) + (value1 * 5u)) + (scratch3 & 255u);
    word0 = scratch3;
    if ((U32(load<U8>(word0, 0)) & 2u)) goto repeat966;
    store<U8>(value4, 0, (value5 | 1u));
    word0 = 2u;
done965:;
    value1 = word0;
    store<U8>(scratch3, 0, (U32(load<U8>(scratch3, 0)) | value1));
    store<U16>((scratch9 + 4192u), 0u, 0u);
    store<U64>((scratch9 + 4184u), 0u, 0ull);
    store<U64>((scratch9 + 4176u), 0u, 0ull);
    store<U64>((scratch9 + 4168u), 0u, 0ull);
    store<U64>((scratch9 + 4160u), 0u, 0ull);
    store<U64>(scratch9, 4152, 0ull);
    store<U64>(scratch9, 4144, 0ull);
    store<U32>(scratch9, 5528, 2u);
    value1 = allocblock(64u);
    store<U32>(scratch9, 5560, value1);
    store<U32>(scratch9, 5556, 8u);
    store<U32>(value1, 4, 1u);
    store<U16>(value1, 0, 1026u);
    store<U16>((scratch9 + 4172u), 0u, 1u);
    store<U32>(scratch9, 5552, 1u);
    value1 = 1u;
    do {
        value6 = load<U32>(scratch9, 5560);
        value88 = load<U64>(value6, 0);
        store<U16>(scratch9, 5576, value88);
        word0 = scratch9;
        word1 = value1 - 1u;
        if (S32(value1) <= 1) goto done978;
        scratch3 = (value6 + (value1 << 3)) - 8u;
        store<U8>(value6, 0, U32(load<U8>(scratch3, 0)));
        store<U8>(value6, 1, U32(load<U8>(scratch3, 1)));
        store<U32>(value6, 4, load<U32>(scratch3, 4));
        store<U32>(scratch3, 4, (value88 >> (32ull & 63)));
        store<U8>(scratch3, 1, (value88 >> (8ull & 63)));
        store<U8>(scratch3, 0, value88);
        word1 = 1u;
        value8 = value1 - 1u;
        word2 = value8;
        if (word2 < 2u) goto done978;
        scratch3 = value6 + 8u;
        if (value8 == 2u) {
            value4 = 1u;
            goto done979;
        }
        word3 = load<U32>(value6, 20);
        value5 = word3 < load<U32>(value6, 12);
        value4 = value5 ? 2u : 1u;
        scratch3 = value5 ? (value6 + 16u) : scratch3;
    done979:;
        value7 = load<U32>(scratch3, 4);
        word1 = value7;
        if (word1 <= load<U32>(value6, 4)) {
            value11 = (value1 - 3u) >> 1;
            value88 = load<U64>(value6, 0);
            value12 = U32((value88 >> (32ull & 63)));
            value10 = U32((value88 >> (8ull & 63)));
            value17 = U32(value88);
            value1 = value6;
            do {
                value5 = scratch3;
                store<U8>(value1, 0, U32(load<U8>(value5, 0)));
                scratch3 = U32(load<U8>(scratch3, 1));
                store<U32>(value1, 4, value7);
                store<U8>(value1, 1, scratch3);
                if (S32(value4) > S32(value11)) goto done983;
                value1 = value4 << 1;
                value4 = value1 | 1u;
                scratch3 = value6 + (value4 << 3);
                value1 = value1 + 2u;
                word2 = value1;
                if (S32(value8) > S32(word2)) {
                    word1 = value1;
                    word3 = load<U32>(scratch3, 12);
                    value1 = word3 < load<U32>(scratch3, 4);
                    value4 = value1 ? word1 : value4;
                    scratch3 = value1 ? (scratch3 + 8u) : scratch3;
                }
                value1 = value5;
                value7 = load<U32>(scratch3, 4);
                word1 = value7;
            } while (word1 <= value12);
        done983:;
            store<U32>(value5, 4, value12);
            store<U8>(value5, 1, value10);
            store<U8>(value5, 0, value17);
        }
        word1 = value8;
    done978:;
        store<U32>(word0, 5552, word1);
        scratch3 = load<U16>(scratch9, 5576);
        value1 = scratch3 >> 8;
        store<U32>(scratch9, 176, (scratch9 + 5584u));
        store<U32>(scratch9, 172, (scratch9 + 5528u));
        store<U32>(scratch9, 168, (scratch9 + 5552u));
        store<U32>(scratch9, 164, (scratch9 + 5576u));
        store<U32>(scratch9, 160, (scratch9 + 4144u));
        value4 = scratch3 & 255u;
        word0 = value4;
        if (!word0) {
            value5 = U32(load<U8>(((scratch9 + 5056u) + value1), 0u));
            goto done986;
        }
        value5 = load<U8>((((scratch9 + 5056u) + (value4 * 5u)) + value1), 0u);
        word0 = value5;
        if (word0 & 1u) {
            store<U8>(scratch9, 5641, value1);
            store<U8>(scratch9, 5640, (scratch3 - 1u));
            store<U16>(scratch9, 86, U32(load<U16>(scratch9, 5640)));
            owners1293((scratch9 + 160u), (scratch9 + 86u));
        }
        if (value4 > 3u) goto done985;
    done986:;
        if (!(value5 & 2u)) goto done985;
        store<U8>(scratch9, 5633, value1);
        store<U8>(scratch9, 5632, (scratch3 + 1u));
        store<U16>(scratch9, 84, U32(load<U16>(scratch9, 5632)));
        owners1293((scratch9 + 160u), (scratch9 + 84u));
    done985:;
        if (!value1) {
            value4 = U32(load<U8>(((scratch9 + 5056u) + (value4 * 5u)), 0u));
            goto done990;
        }
        value4 = load<U8>((((scratch9 + 5056u) + (value4 * 5u)) + value1), 0u);
        word0 = value4;
        if (word0 & 4u) {
            store<U8>(scratch9, 5624, scratch3);
            store<U8>(scratch9, 5625, (value1 - 1u));
            store<U16>(scratch9, 82, U32(load<U16>(scratch9, 5624)));
            owners1293((scratch9 + 160u), (scratch9 + 82u));
        }
        if (value1 > 3u) goto done989;
    done990:;
        if (!(value4 & 8u)) goto done989;
        store<U8>(scratch9, 5616, scratch3);
        store<U8>(scratch9, 5617, (value1 + 1u));
        store<U16>(scratch9, 80, U32(load<U16>(scratch9, 5616)));
        owners1293((scratch9 + 160u), (scratch9 + 80u));
    done989:;
        value1 = load<U32>(scratch9, 5552);
    } while (value1);
    store<U32>(scratch9, 5552, 0u);
    freeblock(load<U32>(scratch9, 5560));
    store<U32>(scratch9, 5572, 0u);
    store<U32>(scratch9, 5564, 0u);
    store<U64>(scratch9, 5556, 0ull);
    value12 = 4556560u;
    store<U32>(scratch9, 5552, 4556560u);
    value10 = 0u;
    value14 = 0u;
    value17 = 0u;
    do {
        value8 = 0u;
        do {
            scratch3 = 0u;
            value4 = 0u;
        repeat997:;
            value1 = scratch3 & value14;
            value90 = load<U64>((value12 + value1), 0u);
            value91 = value90 & 9259542123273814144ull;
            value88 = (value91 ^ 9259542123273814144ull) & (value90 - 72340172838076673ull);
            if (!U32(!value88)) {
                do {
                    scratch3 = ((U32(U64(__builtin_ctzg(value88, 64))) >> 3) + value1) & value14;
                    value5 = value10 + (scratch3 << 4);
                    word0 = value5;
                    if (load<F32>(word0, 0) == 0.0f) goto done998;
                    value88 = (value88 - 1ull) & value88;
                    wide0 = value88;
                } while (wide0 != 0ull);
            }
            if (!((value91 & ((value90 ^ 18446744073709551615ull) << (6ull & 63))) != 0ull)) {
                value4 = value4 + 8u;
                scratch3 = value4 + value1;
                goto repeat997;
            done998:;
                if (scratch3 != 4294967295u) goto done995;
            }
            value1 = recordwriters2587((scratch9 + 5552u), 0u);
            value10 = load<U32>(scratch9, 5556);
            value5 = value10 + (value1 << 4);
            store<U64>(value5, 0, 0ull);
            store<U64>(value5, 8, 0ull);
            value12 = load<U32>(scratch9, 5552);
            store<U8>((value1 + value12), 0u, 0u);
            value14 = load<U32>(scratch9, 5564);
            store<U8>((value12 + ((value14 & (value1 - 8u)) + (value14 & 7u))), 1u, 0u);
        done995:;
            value1 = load<U32>(value5, 8);
            word0 = value1;
            value7 = load<U32>(value5, 4);
            value21 = value7 + 1u;
            word1 = value21;
            if (word0 >= word1) {
                value4 = load<U32>(value5, 12);
                goto done1001;
            }
            scratch3 = value1 ? (value1 << 1) : 32u;
            do {
                value1 = scratch3;
                scratch3 = value1 << 1;
            } while (value1 < value21);
            value6 = load<U32>(value5, 12);
            value4 = allocblock(scratch3);
            if (!value7) goto done1004;
            value11 = 0u;
            scratch3 = 0u;
            if ((value7 - 1u) >= 3u) {
                value18 = value7 & 4294967292u;
                do {
                    scratch16 = scratch3 << 1;
                    store<U16>((value4 + scratch16), 0u, U32(load<U16>((value6 + scratch16), 0u)));
                    value22 = scratch16 | 2u;
                    store<U16>((value4 + value22), 0u, U32(load<U16>((value6 + value22), 0u)));
                    value22 = scratch16 | 4u;
                    store<U16>((value4 + value22), 0u, U32(load<U16>((value6 + value22), 0u)));
                    scratch16 = scratch16 | 6u;
                    store<U16>((value4 + scratch16), 0u, U32(load<U16>((value6 + scratch16), 0u)));
                    scratch3 = scratch3 + 4u;
                    word0 = scratch3;
                } while (word0 != value18);
            }
            scratch16 = value7 & 3u;
            word0 = scratch16;
            if (!word0) goto done1004;
            do {
                value18 = scratch3 << 1;
                store<U16>((value4 + value18), 0u, U32(load<U16>((value6 + value18), 0u)));
                ++scratch3;
                ++value11;
                word0 = value11;
            } while (word0 != scratch16);
        done1004:;
            freeblock(value6);
            store<U32>(value5, 12, value4);
            store<U32>(value5, 8, value1);
        done1001:;
            value1 = value4 + (value7 << 1);
            store<U8>(value1, 1, value17);
            store<U8>(value1, 0, value8);
            store<U32>(value5, 4, value21);
            ++value8;
            word0 = value8;
        } while (word0 != 5u);
        ++value17;
        word0 = value17;
    } while (word0 != 5u);
    if (S32(load<S8>(value12, 0)) > (-2)) {
        value5 = value12;
        goto done1008;
    }
    value5 = value12;
    do {
        value88 = load<U64>(value5, 0);
        wide1 = (((value88 >> (7ull & 63)) & (value88 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value10 = value10 + (value1 << 4);
        value5 = value1 + value5;
        word0 = value5;
    } while (S32(load<S8>(word0, 0)) < (-1));
done1008:;
    scratch16 = value12 + value14;
    word0 = scratch16;
    if (!(word0 != value5)) goto branch1011;
    value8 = 0u;
repeat1012:;
    if (value8) {
        real0 = load<F32>(value10, 0);
        if (!U32(real0 > load<F32>(value8, 0))) goto done1013;
    }
    value8 = value10;
done1013:;
    value6 = 0u;
    value1 = load<U32>(value10, 4);
    word0 = value1;
    if (!word0) {
        value4 = 0u;
        scratch3 = 0u;
        goto done1015;
    }
    value11 = load<U32>(value10, 12);
    value17 = value11 + (value1 << 1);
    scratch3 = 0u;
    value4 = 0u;
    do {
        value1 = load<U32>(value15, 140);
        value7 = load<U16>(value11, 0);
        value68 = (F32((value1 * ((value7 >> 6) | 3u)))) + -512.0f;
        value69 = (F32(value1) + 1024.0f) + value68;
        value1 = load<U32>(value15, 136);
        value71 = (F32((value1 * (((value7 << 2) & 1020u) | 3u)))) + -512.0f;
        value70 = (F32(value1) + 1024.0f) + value71;
        value12 = value4 | 1u;
        word0 = value12;
        if (word0 <= scratch3) {
            value7 = value6;
            goto done1018;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value12);
        value7 = allocblock((scratch3 * 24u));
        word0 = copymemory(value7, value6, (value4 * 24u));
        freeblock(value6);
    done1018:;
        value1 = value7 + (value4 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value71);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value68);
        value4 = value4 + 2u;
        word0 = value4;
        if (word0 <= scratch3) {
            value6 = value7;
            goto done1021;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value4);
        value6 = allocblock((scratch3 * 24u));
        word0 = copymemory(value6, value7, (value12 * 24u));
        freeblock(value7);
    done1021:;
        value1 = value6 + (value12 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value70);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value69);
        value11 = value11 + 2u;
        word0 = value11;
    } while (word0 != value17);
done1015:;
    value68 = F32((((F64((load<F32>(value10, 0) + -40.0f))) / 10.0) + 1.0));
    real1 = __builtin_wasm_min_f32(value68, 10.0f) * 1.2999999523162842f;
    value68 = U32(value68 < 1.0f) ? 1.2999999523162842f : real1;
    value102 = 0.0;
    if (value4) {
        value7 = value6 + (value4 * 24u);
        value1 = value6;
        do {
            real1 = load<F32>(value1, 16);
            value69 = load<F32>(value1, 4);
            value71 = load<F32>(value1, 12);
            real1 = real1 * (value69 - value71);
            real2 = load<F32>(value1, 0);
            real3 = value71;
            value71 = load<F32>(value1, 20);
            real1 = (real1 + ((real2 * (real3 - value71)) + (load<F32>(value1, 8) * (value71 - value69)))) * 0.5f;
            value102 = value102 + F64(__builtin_fabsf(real1));
            value1 = value1 + 24u;
            word0 = value1;
        } while (word0 != value7);
    }
    value7 = newblock(112u);
    value69 = load<F32>(value10, 0);
    store<U32>(scratch9, 160, 4556712u);
    store<U32>(scratch9, 5536, value6);
    store<U32>(scratch9, 5532, scratch3);
    store<U32>(scratch9, 5528, value4);
    value1 = scratch9 + 160u;
    store<U32>(scratch9, 176, value1);
    value7 = U32(indirect1292(value7, value69, value1, (scratch9 + 5528u), (U32(value68 <= 0.0f) ? 1.0f : (F32(((value102 * F64(value68)) / 700000.0))))));
    freeblock(load<U32>(scratch9, 5536));
    scratch3 = load<U32>(scratch9, 176);
    word1 = scratch3;
    if (value1 == word1) {
        scratch3 = scratch9 + 160u;
        word0 = load<U32>(scratch9, 160) + 16u;
        goto done1027;
    }
    if (scratch3) {
        word0 = load<U32>(scratch3, 0) + 20u;
    done1027:;
        value1 = word0;
        word0 = scratch3;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(value15, 392);
    word0 = value1;
    value4 = load<U32>(value15, 388);
    value12 = value4 + 1u;
    word1 = value12;
    if (word0 >= word1) {
        value6 = load<U32>(value15, 396);
        goto done1029;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value12);
    value17 = load<U32>(value15, 396);
    value1 = 0u;
    value6 = allocblock((scratch3 << 2));
    value11 = value4;
    if (value11) {
        do {
            value21 = value1 << 2;
            value14 = value17 + value21;
            value18 = load<U32>(value14, 0);
            store<U32>(value14, 0, 0u);
            store<U32>((value6 + value21), 0u, value18);
            value14 = load<U32>(value14, 0);
            if (value14) {
                word0 = value14;
                word1 = load<U32>(value14, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value11 = load<U32>(value15, 388);
            }
            ++value1;
            word0 = value1;
        } while (word0 < value11);
    }
    freeblock(value17);
    store<U32>(value15, 396, value6);
    store<U32>(value15, 392, scratch3);
done1029:;
    store<U32>((value6 + (value4 << 2)), 0u, value7);
    store<U32>(value15, 388, value12);
    value1 = load<U32>(value15, 28);
    word0 = value1;
    value4 = load<U32>(value15, 24);
    value6 = value4 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value15, 32);
        goto done1035;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value6);
    value12 = load<U32>(value15, 32);
    value1 = allocblock((scratch3 << 2));
    value11 = copymemory(value1, value12, (value4 << 2));
    freeblock(value12);
    store<U32>(value15, 32, value11);
    store<U32>(value15, 28, scratch3);
done1035:;
    store<U32>((value1 + (value4 << 2)), 0u, value7);
    store<U32>(value15, 24, value6);
    value10 = value10 + 16u;
    scratch3 = value5 + 1u;
    if (S32(load<S8>(value5, 1)) <= (-2)) {
        do {
            value88 = load<U64>(scratch3, 0);
            wide1 = (((value88 >> (7ull & 63)) & (value88 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value10 = value10 + (value1 << 4);
            scratch3 = value1 + scratch3;
            word0 = scratch3;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value5 = scratch3;
    word1 = value5;
    if (scratch16 != word1) goto repeat1012;
branch1011:;
    word0 = fillmemory((scratch9 + 160u), 0u, 529u);
    value1 = 0u;
    do {
        if ((value1 - 20u) > 4294967278u) {
            scratch3 = value1 - 3u;
            value4 = scratch3 >> 2;
            value7 = scratch3 & 3u;
            value5 = U32(value7 != 0u);
            scratch3 = 0u;
            do {
                if ((scratch3 - 20u) <= 4294967278u) {
                    store<U8>((((scratch9 + 160u) + (value1 * 23u)) + scratch3), 0u, 1u);
                    goto done1044;
                }
                value6 = scratch3 - 3u;
                value8 = value6 & 3u;
                value12 = value8 != 0u;
                word1 = value12;
                if (!(value5 | word1)) {
                    store<U8>((((scratch9 + 160u) + (value1 * 23u)) + scratch3), 0u, 0u);
                    goto done1044;
                }
                value6 = value6 >> 2;
                if (!(value5 | U32(!value8))) {
                    word1 = ((U32(load<U8>((((scratch9 + 5056u) + (value4 * 5u)) + value6), 0u)) ^ 4294967295u) >> 3) & 1u;
                    store<U8>((((scratch9 + 160u) + (value1 * 23u)) + scratch3), 0u, word1);
                    goto done1044;
                }
                if (!(U32(!value7) | value12)) {
                    word1 = ((U32(load<U8>((((scratch9 + 5056u) + (value4 * 5u)) + value6), 0u)) ^ 4294967295u) >> 1) & 1u;
                    store<U8>((((scratch9 + 160u) + (value1 * 23u)) + scratch3), 0u, word1);
                    goto done1044;
                }
                store<U8>((((scratch9 + 160u) + (value1 * 23u)) + scratch3), 0u, 1u);
            done1044:;
                ++scratch3;
                word0 = scratch3;
            } while (word0 != 23u);
            goto done1041;
        }
        scratch3 = (scratch9 + 160u) + (value1 * 23u);
        store<U64>(scratch3, 0, 72340172838076673ull);
        store<U64>(scratch3, 15, 72340172838076673ull);
        store<U64>(scratch3, 8, 72340172838076673ull);
    done1041:;
        ++value1;
        word0 = value1;
    } while (word0 != 23u);
    value18 = load<U32>(value15, 132);
    value17 = load<U32>(value15, 128);
    value1 = value18 * value17;
    scratch3 = value1 << 2;
    value1 = U32((value1 & 1073741823u) != value1) ? 4294967295u : scratch3;
    word0 = newblock(value1);
    word0 = fillmemory(word0, 0u, value1);
    scratch16 = fillmemory(word0, 0u, scratch3);
    value88 = U64(value17) | (U64(value18) << (32ull & 63));
    if (!value18) goto done1049;
    if (!value17) goto done1049;
    value29 = value18 - 1u;
    value21 = value17 - 1u;
    value1 = 0u;
repeat1050:;
    value20 = value1 * value17;
    value8 = value1 + 1u;
    value14 = value1 - 1u;
    value5 = (scratch9 + 160u) + value1;
    word0 = value5;
    if (!load<U8>(word0, 0)) goto done1051;
    scratch3 = 1u;
    value4 = 1u;
    if (value21) {
        value4 = U32(U32(load<U8>(value5, 23)) != 0u);
    }
    if (value1) {
        scratch3 = U32(U32(load<U8>(((scratch9 + 160u) + value14), 0u)) != 0u);
    }
    value6 = 1u;
    value5 = 1u;
    value12 = value1 == value29;
    word0 = value12;
    if (!word0) {
        value5 = U32(U32(load<U8>(((scratch9 + 160u) + value8), 0u)) != 0u);
    }
    if (!value21) goto done1055;
    if (!value1) goto done1055;
    value6 = U32(U32(load<U8>((scratch9 + value14), 183u)) != 0u);
done1055:;
    value7 = 1u;
    if (!value21) goto done1056;
    if (value12) goto done1056;
    value7 = U32(U32(load<U8>((value8 + scratch9), 183u)) != 0u);
done1056:;
    word0 = scratch16 + (value20 << 2);
    word1 = value6 ? (value7 ? 122u : 121u) : 1073741945u;
    if (((scratch3 & value4) & value5) == 1u) goto done1057;
    switch (((((value4 ? 2u : 1u) + scratch3) + value5) - 2u)) {
        case 0: goto done1059;
        case 1: goto done1058;
        default: goto done1051;
    }
done1059:;
    if (!(scratch3 | value5)) goto done1051;
    word1 = value5 ? 1073741948u : 124u;
    goto done1057;
done1058:;
    word1 = scratch3 ? (value4 ? 536871035u : 123u) : 1610612859u;
done1057:;
    store<U32>(word0, 0, word1);
done1051:;
    scratch3 = 1u;
    if (!(value17 != 1u)) goto branch1060;
repeat1061:;
    value11 = scratch3 * 23u;
    value6 = value11 + (scratch9 + 160u);
    word0 = value6;
    if (!U32(load<U8>((word0 + value1), 0u))) goto done1062;
    value5 = ((scratch3 * 23u) + scratch9) + 137u;
    value7 = value5 + value1;
    value4 = 1u;
    scratch2 = scratch3 == value21;
    word0 = scratch2;
    if (!word0) {
        value4 = U32(U32(load<U8>(((scratch9 + value11) + value1), 183u)) != 0u);
    }
    value22 = U32(load<U8>(value7, 0));
    if (!value1) {
        value7 = 1u;
        if (value1 != value29) goto done1067;
        value6 = 1u;
        value5 = 1u;
        value12 = 1u;
        goto done1065;
    }
    value7 = U32(U32(load<U8>((value6 + value14), 0u)) != 0u);
    if (value1 == value29) {
        value12 = U32(U32(load<U8>((value5 + value14), 0u)) != 0u);
        value6 = 1u;
        if (!scratch2) goto done1070;
        value5 = 1u;
        goto done1065;
    }
    value12 = U32(U32(load<U8>((value5 + value14), 0u)) != 0u);
    value6 = U32(U32(load<U8>((value6 + value8), 0u)) != 0u);
    if (!(scratch3 != value21)) {
        value10 = U32(U32(load<U8>((((value17 * 23u) + scratch9) + value8), 114u)) != 0u);
        value5 = 1u;
        word0 = 1u;
        goto done1064;
    done1070:;
        value5 = U32(U32(load<U8>(((scratch9 + value11) + value14), 183u)) != 0u);
        goto done1065;
    }
    value10 = U32(U32(load<U8>((value5 + value8), 0u)) != 0u);
    value11 = scratch3 + 1u;
    word0 = U32(load<U8>((((scratch9 + 160u) + (value11 * 23u)) + value14), 0u)) != 0u;
    goto done1066;
done1067:;
    value10 = U32(U32(load<U8>((value5 + value8), 0u)) != 0u);
    value6 = U32(U32(load<U8>((value6 + value8), 0u)) != 0u);
    if (scratch2) {
        value5 = 1u;
        value12 = 1u;
        word0 = 1u;
        goto done1064;
    }
    value11 = scratch3 + 1u;
    value12 = 1u;
    word0 = 1u;
done1066:;
    value5 = word0;
    word0 = U32(load<U8>((((scratch9 + 160u) + (value11 * 23u)) + value8), 0u)) != 0u;
    goto done1064;
done1065:;
    value10 = 1u;
    word0 = 1u;
done1064:;
    value23 = word0;
    value11 = value6 ^ 1u;
    scratch2 = value7 ^ 1u;
    value13 = value4 ^ 1u;
    word0 = scratch16 + ((scratch3 + value20) << 2);
    if (!value22) goto done1074;
    if (value13) goto done1074;
    if (scratch2) goto done1074;
    if (value11) goto done1074;
    word1 = value5 ? 3221225593u : 1073741945u;
    if (!(value5 & value12)) goto done1073;
    word1 = value23 ? (value10 ? 122u : 2147483769u) : 121u;
    goto done1073;
done1074:;
    switch (((((value4 + value22) + value7) + value6) - 2u)) {
        case 0: goto done1076;
        case 1: goto done1075;
        default: goto done1062;
    }
done1076:;
    word1 = 1073741948u;
    value4 = !value22;
    word2 = value4;
    if ((word2 | value11) != 1u) goto done1073;
    word1 = 124u;
    if ((scratch2 | value4) != 1u) goto done1073;
    word1 = 3221225596u;
    if ((value11 | value13) != 1u) goto done1073;
    word1 = 2147483772u;
    if (!(scratch2 | value13)) goto done1073;
    goto done1062;
done1075:;
    word1 = 2147483771u;
    if (!value22) goto done1073;
    word1 = value7 ? (value4 ? 536871035u : 123u) : 1610612859u;
done1073:;
    store<U32>(word0, 0, word1);
done1062:;
    ++scratch3;
    word0 = scratch3;
    if (word0 != value17) goto repeat1061;
branch1060:;
    value1 = value8;
    word0 = value1;
    if (word0 != value18) goto repeat1050;
done1049:;
    value1 = (value17 * 80u) + scratch16;
    word3 = load<U8>(scratch9, 432);
    store<U32>(value1, 44, (word3 ? 123u : 1073741948u));
    word3 = load<U8>(scratch9, 455);
    store<U32>(value1, 48, (word3 ? 2147483771u : 3221225596u));
    store<U64>(((value17 * 84u) + scratch16), 44u, 9223372565135753339ull);
    store<U64>(((value17 * 88u) + scratch16), 44u, 9223372565135753339ull);
    value1 = scratch9 + 5536u;
    store<U32>(value1, 0, scratch16);
    scratch3 = scratch9 + 5544u;
    store<U16>(scratch3, 0, 1u);
    store<U32>(scratch9, 5540, 0u);
    store<U64>((scratch9 + 64u), 0u, load<U64>(value1, 0));
    store<U32>(scratch9, 72, load<U32>(scratch3, 0));
    store<U64>(scratch9, 5528, value88);
    store<U64>(scratch9, 56, value88);
    indirect1098(value19, (scratch9 + 56u));
    value1 = load<U32>(value15, 40);
    word0 = value1;
    value6 = load<U32>(value15, 36);
    value8 = value6 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value7 = load<U32>(value15, 44);
        goto done1077;
    }
    scratch3 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = scratch3;
        scratch3 = value1 << 1;
    } while (value1 < value8);
    value12 = load<U32>(value15, 44);
    value7 = allocblock((value1 << 6));
    if (value6) {
        value5 = 0u;
        do {
            scratch3 = value5 << 6;
            value4 = value7 + scratch3;
            scratch3 = scratch3 + value12;
            store<U32>(value4, 0, load<U32>(scratch3, 0));
            store<U32>(value4, 4, load<U32>(scratch3, 4));
            store<U32>(value4, 8, load<U32>(scratch3, 8));
            store<U64>(scratch3, 4, 0ull);
            store<U64>(value4, 52, load<U64>(scratch3, 52));
            store<U64>(value4, 44, load<U64>(scratch3, 44));
            store<U64>(value4, 36, load<U64>(scratch3, 36));
            store<U64>(value4, 28, load<U64>(scratch3, 28));
            store<U64>(value4, 20, load<U64>(scratch3, 20));
            store<U64>(value4, 12, load<U64>(scratch3, 12));
            store<U32>(scratch3, 0, 0u);
            freeblock(load<U32>(scratch3, 8));
            ++value5;
            word0 = value5;
        } while (word0 < load<U32>(value15, 36));
    }
    freeblock(value12);
    store<U32>(value15, 44, value7);
    store<U32>(value15, 40, value1);
done1077:;
    value4 = value7 + (value6 << 6);
    store<U64>(value4, 0, 0ull);
    store<U64>(value4, 56, 0ull);
    store<U64>(value4, 48, 0ull);
    store<U64>(value4, 40, 0ull);
    store<U64>(value4, 32, 0ull);
    store<U64>(value4, 24, 0ull);
    store<U64>(value4, 16, 0ull);
    store<U64>(value4, 8, 0ull);
    store<U32>(value15, 36, value8);
    store<U32>(value4, 40, 1133903872u);
    store<U64>(value4, 32, 4870080047047770112ull);
    store<U32>(value4, 28, 1u);
    value1 = load<U32>(value15, 128);
    scratch3 = load<U32>(value15, 136);
    value5 = load<U32>(value15, 132);
    value8 = load<U32>(value15, 140);
    store<U64>(value4, 12, 0ull);
    value68 = F32((value5 * value8));
    store<F32>(value4, 24, value68);
    value69 = F32((value1 * scratch3));
    store<F32>(value4, 20, value69);
    value1 = allocblock(48u);
    freeblock(0u);
    store<U32>(value4, 8, value1);
    store<U32>(value4, 4, 2u);
    store<F32>(value1, 20, value68);
    store<U64>(value1, 12, 0ull);
    store<F32>(value1, 8, value69);
    store<U64>(value1, 0, 0ull);
    store<U32>(value4, 0, 1u);
    value71 = load<F32>(value4, 16);
    value68 = value71 + load<F32>(value4, 24);
    value70 = load<F32>(value4, 12);
    value69 = value70 + load<F32>(value4, 20);
    value1 = load<U32>(value4, 4);
    word0 = value1;
    if (word0 >= 2u) {
        value1 = load<U32>(value4, 8);
        goto done1082;
    }
    value1 = value1 ? (value1 << 1) : 2u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (!scratch3);
    value5 = load<U32>(value4, 8);
    value1 = allocblock((scratch3 * 24u));
    store<U64>(value1, 16, load<U64>(value5, 16));
    store<U64>(value1, 8, load<U64>(value5, 8));
    store<U64>(value1, 0, load<U64>(value5, 0));
    freeblock(value5);
    store<U32>(value4, 8, value1);
    store<U32>(value4, 4, scratch3);
done1082:;
    store<F32>(value1, 24, value69);
    store<F32>(value1, 44, value68);
    store<F32>(value1, 40, value70);
    store<F32>(value1, 36, value71);
    store<F32>(value1, 32, value69);
    store<F32>(value1, 28, value68);
    store<U32>(value4, 0, 2u);
    value68 = load<F32>(value4, 24);
    value69 = load<F32>(value4, 20);
    value1 = value7 + (value6 << 6);
    store<U8>(value1, 57, 0u);
    store<F64>(value1, 48, (F64((value69 * value68))));
    if (U32(load<U8>(value1, 59)) != 1u) {
        store<U8>(value1, 59, 1u);
    }
    indirect1627(value19);
    value4 = load<U32>(scratch9, 5564);
    if (value4) {
        value5 = load<U32>(scratch9, 5556);
        value1 = load<U32>(scratch9, 5552);
        scratch3 = 0u;
        do {
            if (S32(U32(load<S8>((value1 + scratch3), 0u))) >= 0) {
                value6 = value5 + (scratch3 << 4);
                store<U32>(value6, 4, 0u);
                freeblock(load<U32>(value6, 12));
            }
            ++scratch3;
            word0 = scratch3;
        } while (word0 != value4);
        freeblock(value1);
    }
    value1 = load<U32>(value15, 140);
    store<F32>(scratch9, 4600, (F32((load<U32>(value15, 136) * 12u))));
    store<F32>(scratch9, 4604, (F32(((F64((value1 * 23u))) + -128.0))));
    value1 = newblock(16u);
    store<U8>(value1, 13, 0u);
    store<U64>(value1, 5, load<U64>(399315u, 0));
    store<U64>(value1, 0, load<U64>(399310u, 0));
    scratch3 = allocblock(60u);
    store<U32>(scratch9, 168, scratch3);
    store<U64>(scratch9, 160, 21474836481ull);
    initterminatedtext(scratch3, value1, 13u);
    store<U8>((owners1626(value19, 42950056636ull, (scratch9 + 4600u), 30065154759ull, (scratch9 + 160u))), 0u, 1u);
    scratch3 = load<U32>(scratch9, 168);
    value4 = load<U32>(scratch9, 160);
    if (value4) {
        value4 = scratch3 + (value4 * 12u);
        do {
            textview{scratch3}.release();
            scratch3 = scratch3 + 12u;
            word0 = scratch3;
        } while (word0 != value4);
        scratch3 = load<U32>(scratch9, 168);
    }
    store<U32>(scratch9, 160, 0u);
    freeblock(scratch3);
    freeblock(value1);
    store<U32>(value15, 146, 16843009u);
    store<U32>(frame, 12, value15);
    store<U32>(frame, 8, value19);
    if (!value27) goto done14;
    value1 = load<U32>(value27, 4);
    store<U32>(value27, 4, (value1 - 1u));
    if (!value1) goto done17;
    goto done16;
done18:;
    value14 = load<U8>(scratch9, 4600);
    if (!value14) goto branch1092;
    value17 = scratch9 + 4599u;
    value12 = (scratch9 + 160u) | 1u;
repeat1093:;
    value7 = U32(load<U16>((value17 + (value14 << 1)), 0u));
    --value14;
    store<U8>(scratch9, 4600, value14);
    value5 = value7 >> 8;
    word0 = value5;
    value1 = value7 & 255u;
    word2 = value1;
    if (load<U8>((word0 + ((scratch9 + 5296u) + (word2 * 15u))), 0u)) goto done1094;
    value1 = (value5 * 15u) + value1;
    store<U8>(scratch9, 4145, value1);
    store<U8>(((value1 + scratch9) + 4370u), 0u, 0u);
    store<U16>(scratch9, 161, value7);
    value8 = 1u;
    store<U8>(scratch9, 160, 1u);
    value4 = 1u;
repeat1095:;
    scratch3 = value7;
repeat1098:;
    value1 = value5;
repeat1099:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done1103;
        case 1: goto done1102;
        case 2: goto done1101;
        default: goto done1100;
    }
done1103:;
    value7 = 0u;
    value5 = value1;
    if (!(scratch3 & 255u)) goto repeat1095;
    word0 = scratch3 - 1u;
    goto done1096;
done1102:;
    if ((scratch3 & 255u) > 13u) goto repeat1099;
    value5 = value1;
    word0 = scratch3 + 1u;
    goto done1096;
done1101:;
    value5 = 0u;
    if (!(value1 & 255u)) goto repeat1098;
    word0 = value1 - 1u;
    goto done1097;
done1100:;
    if ((value1 & 255u) > 13u) goto repeat1099;
    word0 = value1 + 1u;
done1097:;
    value5 = word0;
    word0 = scratch3;
done1096:;
    value7 = word0;
    value11 = word0 & 255u;
    value6 = value11 | (value5 << 8);
    word0 = value12;
    value10 = value5 & 255u;
    scratch3 = (value10 * 15u) + value11;
    scratch16 = (scratch9 + scratch3) + 4370u;
    value21 = load<U8>(scratch16, 0);
    word1 = value21;
    value18 = value4 & 255u;
    word2 = value18;
    if (word1 < word2) {
        value1 = value8 & 255u;
        word1 = value1;
        if (scratch3 != U32(load<U8>(((scratch9 + value21) + 4145u), 0u))) goto done1106;
        if (!(value8 & 255u)) goto done1105;
        scratch3 = 0u;
        value4 = 1u;
        value5 = 1u;
        do {
            value6 = scratch3 + 1u;
            value7 = scratch3 << 1;
            scratch16 = value12 + value7;
            word1 = scratch16;
            if (U32(load<U8>(word1, 0)) != value11) goto done1110;
            if (U32(load<U8>(scratch16, 1)) != value10) goto done1110;
            if (value1 > scratch3) {
                value4 = value1;
                goto done1111;
            }
            value1 = value1 << 1;
            word1 = fillmemory((value12 + value1), 0u, ((value7 - value1) + 2u));
            store<U8>(scratch9, 160, value5);
            value8 = value5;
        done1111:;
            if (value4 <= value6) goto done1109;
            value1 = value5 & 255u;
            scratch3 = (value8 - 1u) & 255u;
            value8 = U32(value1 < scratch3) ? value1 : scratch3;
            store<U8>(scratch9, 160, value8);
            goto done1109;
        done1110:;
            ++value4;
            ++value5;
            scratch3 = value6;
            word1 = scratch3;
        } while (word1 != value1);
    done1109:;
        value1 = value8 & 255u;
        value6 = value12 + (value1 << 1);
        value4 = 0u;
        if (value1) {
            scratch3 = value12;
            do {
                value1 = load<U16>(scratch3, 0);
                value1 = ((value1 >> 8) * 15u) + (value1 & 255u);
                value5 = (scratch9 + value1) + 4370u;
                value7 = load<U8>(value5, 0);
                word1 = value7;
                value11 = value4 & 255u;
                word2 = value11;
                if (word1 < word2) {
                    if (value1 == U32(load<U8>(((value7 + scratch9) + 4145u), 0u))) goto done1115;
                }
                store<U8>(((scratch9 + value11) + 4145u), 0u, value1);
                store<U8>(value5, 0, value4);
                ++value4;
                store<U8>(scratch9, 4144, value4);
            done1115:;
                scratch3 = scratch3 + 2u;
                word1 = scratch3;
            } while (word1 != value6);
            goto done1104;
        }
        value8 = 0u;
        goto done1104;
    }
    word1 = value8 & 255u;
done1106:;
    store<U16>((word0 + (word1 << 1)), 0u, value6);
    store<U8>(((scratch9 + value18) + 4145u), 0u, scratch3);
    ++value8;
    store<U8>(scratch9, 160, value8);
    store<U8>(scratch16, 0, value4);
    ++value4;
    if (!U32(load<U8>((((scratch9 + 5296u) + (value11 * 15u)) + value10), 0u))) goto repeat1095;
    scratch3 = 0u;
    value5 = value8 & 255u;
    word0 = value5;
    if (!word0) goto done1094;
    do {
        value1 = value12 + (scratch3 << 1);
        value6 = load<U8>(value1, 0);
        value4 = value6 * 15u;
        value1 = load<U8>(value1, 1);
        store<U8>(((value4 + (scratch9 + 5296u)) + value1), 0u, 1u);
        ++scratch3;
        word1 = scratch3;
        if (value5 > word1) {
            value8 = value12 + (scratch3 << 1);
            value7 = U32(load<U8>(value8, 1));
            value8 = load<U8>(value8, 0);
            word1 = value8;
            if (value6 > word1) {
                value1 = ((scratch9 + 5056u) + value4) + value1;
                store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | 1u));
                word0 = 2u;
                goto done1119;
            }
            if (value6 < value8) {
                value1 = ((scratch9 + 5056u) + value4) + value1;
                store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | 2u));
                word0 = 1u;
                goto done1119;
            }
            value4 = ((scratch9 + 5056u) + value4) + value1;
            value6 = U32(load<U8>(value4, 0));
            if (value1 > value7) {
                store<U8>(value4, 0, (value6 | 4u));
                word0 = 8u;
                goto done1119;
            }
            store<U8>(value4, 0, (value6 | 8u));
            word0 = 4u;
        done1119:;
            value1 = word0;
            value4 = ((scratch9 + 5056u) + (value8 * 15u)) + value7;
            store<U8>(value4, 0, (U32(load<U8>(value4, 0)) | value1));
        }
    } while (scratch3 != value5);
    goto done1094;
done1105:;
    value8 = 0u;
    store<U8>(scratch9, 4144, 0u);
    value6 = value12;
    value4 = 0u;
done1104:;
    value1 = value6 - 2u;
    value7 = U32(load<U8>(value1, 0));
    value5 = U32(load<U8>(value1, 1));
    goto repeat1095;
done1094:;
    if ((value14 & 255u)) goto repeat1093;
branch1092:;
repeat1124:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value6 = urem((U32((value88 >> (32ull & 63)))), 15u);
    value4 = value6;
    word0 = value4;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value7 = urem((U32((value88 >> (32ull & 63)))), 15u);
    value1 = value7;
    word0 = value1;
repeat1126:;
    value5 = value4;
repeat1127:;
    scratch3 = value1;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done1129;
        case 1: goto done1131;
        case 2: goto done1128;
        default: goto done1130;
    }
done1131:;
    value8 = value5 & 255u;
    value4 = U32(value5 + U32(value8 < 14u));
    if (value8 > 13u) goto repeat1126;
    goto done1125;
done1130:;
    value4 = scratch3 & 255u;
    value1 = U32(scratch3 + U32(value4 < 14u));
    if (value4 > 13u) goto repeat1127;
    value4 = value5;
    scratch3 = value1;
    goto done1125;
done1129:;
    value4 = 0u;
    if (!(value5 & 255u)) goto repeat1126;
    value4 = value5 - 1u;
    goto done1125;
done1128:;
    value1 = 0u;
    if (!(scratch3 & 255u)) goto repeat1127;
    --scratch3;
    value4 = value5;
done1125:;
    value1 = value4 & 255u;
    word1 = value1;
    if (value6 > word1) {
        value5 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
        value6 = load<U8>(value5, 0);
        word0 = value6;
        if ((word0 & 1u)) goto repeat1124;
        value4 = 2u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 2u)) goto repeat1124;
        store<U8>(value5, 0, (value6 | 1u));
        goto done1123;
    }
    if (value1 > value6) {
        value5 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
        value6 = load<U8>(value5, 0);
        word0 = value6;
        if ((word0 & 2u)) goto repeat1124;
        value4 = 1u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 1u)) goto repeat1124;
        store<U8>(value5, 0, (value6 | 2u));
        goto done1123;
    }
    value6 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
    value5 = U32(load<U8>(value6, 0));
    scratch3 = scratch3 & 255u;
    word1 = scratch3;
    if (value7 > word1) {
        if ((value5 & 4u)) goto repeat1124;
        value4 = 8u;
        scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + scratch3;
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 8u)) goto repeat1124;
        store<U8>(value6, 0, (value5 | 4u));
        goto done1123;
    }
    if ((value5 & 8u)) goto repeat1124;
    value4 = 4u;
    scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + scratch3;
    word0 = scratch3;
    if ((U32(load<U8>(word0, 0)) & 4u)) goto repeat1124;
    store<U8>(value6, 0, (value5 | 8u));
done1123:;
    store<U8>(scratch3, 0, (U32(load<U8>(scratch3, 0)) | value4));
repeat1136:;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value6 = urem((U32((value88 >> (32ull & 63)))), 15u);
    value4 = value6;
    word0 = value4;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    value7 = urem((U32((value88 >> (32ull & 63)))), 15u);
    value1 = value7;
    word0 = value1;
repeat1138:;
    value5 = value4;
repeat1139:;
    scratch3 = value1;
    value88 = (value88 * 6967375561658067861ull) + 3285789864881318194ull;
    switch (((U32((value88 >> (32ull & 63)))) & 3u)) {
        case 0: goto done1141;
        case 1: goto done1143;
        case 2: goto done1140;
        default: goto done1142;
    }
done1143:;
    value8 = value5 & 255u;
    value4 = U32(value5 + U32(value8 < 14u));
    if (value8 > 13u) goto repeat1138;
    goto done1137;
done1142:;
    value4 = scratch3 & 255u;
    value1 = U32(scratch3 + U32(value4 < 14u));
    if (value4 > 13u) goto repeat1139;
    value4 = value5;
    scratch3 = value1;
    goto done1137;
done1141:;
    value4 = 0u;
    if (!(value5 & 255u)) goto repeat1138;
    value4 = value5 - 1u;
    goto done1137;
done1140:;
    value1 = 0u;
    if (!(scratch3 & 255u)) goto repeat1139;
    --scratch3;
    value4 = value5;
done1137:;
    value1 = value4 & 255u;
    word1 = value1;
    if (value6 <= word1) {
        if (value1 <= value6) {
            value5 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
            value4 = U32(load<U8>(value5, 0));
            scratch3 = scratch3 & 255u;
            word1 = scratch3;
            if (value7 <= word1) {
                if ((value4 & 8u)) goto repeat1136;
                scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + scratch3;
                word0 = scratch3;
                if ((U32(load<U8>(word0, 0)) & 4u)) goto repeat1136;
                store<U8>(value5, 0, (value4 | 8u));
                word0 = 4u;
                goto done1135;
            }
            if ((value4 & 4u)) goto repeat1136;
            scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + scratch3;
            word0 = scratch3;
            if ((U32(load<U8>(word0, 0)) & 8u)) goto repeat1136;
            store<U8>(value5, 0, (value4 | 4u));
            word0 = 8u;
            goto done1135;
        }
        value4 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
        value5 = load<U8>(value4, 0);
        word0 = value5;
        if ((word0 & 2u)) goto repeat1136;
        scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + (scratch3 & 255u);
        word0 = scratch3;
        if ((U32(load<U8>(word0, 0)) & 1u)) goto repeat1136;
        store<U8>(value4, 0, (value5 | 2u));
        word0 = 1u;
        goto done1135;
    }
    value4 = ((scratch9 + 5056u) + (value6 * 15u)) + value7;
    value5 = load<U8>(value4, 0);
    word0 = value5;
    if ((word0 & 1u)) goto repeat1136;
    scratch3 = ((scratch9 + 5056u) + (value1 * 15u)) + (scratch3 & 255u);
    word0 = scratch3;
    if ((U32(load<U8>(word0, 0)) & 2u)) goto repeat1136;
    store<U8>(value4, 0, (value5 | 1u));
    word0 = 2u;
done1135:;
    value1 = word0;
    store<U8>(scratch3, 0, (U32(load<U8>(scratch3, 0)) | value1));
    word0 = fillmemory((scratch9 + 4144u), 0u, 450u);
    store<U32>(scratch9, 5528, 2u);
    value1 = allocblock(64u);
    store<U32>(scratch9, 5560, value1);
    store<U32>(scratch9, 5556, 8u);
    store<U32>(value1, 4, 1u);
    store<U16>(value1, 0, 3591u);
    store<U16>((scratch9 + 4382u), 0u, 1u);
    store<U32>(scratch9, 5552, 1u);
    value1 = 1u;
    do {
        value6 = load<U32>(scratch9, 5560);
        value88 = load<U64>(value6, 0);
        store<U16>(scratch9, 5576, value88);
        word0 = scratch9;
        word1 = value1 - 1u;
        if (S32(value1) <= 1) goto done1148;
        scratch3 = (value6 + (value1 << 3)) - 8u;
        store<U8>(value6, 0, U32(load<U8>(scratch3, 0)));
        store<U8>(value6, 1, U32(load<U8>(scratch3, 1)));
        store<U32>(value6, 4, load<U32>(scratch3, 4));
        store<U32>(scratch3, 4, (value88 >> (32ull & 63)));
        store<U8>(scratch3, 1, (value88 >> (8ull & 63)));
        store<U8>(scratch3, 0, value88);
        word1 = 1u;
        value8 = value1 - 1u;
        word2 = value8;
        if (word2 < 2u) goto done1148;
        scratch3 = value6 + 8u;
        if (value8 == 2u) {
            value4 = 1u;
            goto done1149;
        }
        word3 = load<U32>(value6, 20);
        value5 = word3 < load<U32>(value6, 12);
        value4 = value5 ? 2u : 1u;
        scratch3 = value5 ? (value6 + 16u) : scratch3;
    done1149:;
        value7 = load<U32>(scratch3, 4);
        word1 = value7;
        if (word1 <= load<U32>(value6, 4)) {
            value11 = (value1 - 3u) >> 1;
            value88 = load<U64>(value6, 0);
            value12 = U32((value88 >> (32ull & 63)));
            value10 = U32((value88 >> (8ull & 63)));
            value17 = U32(value88);
            value1 = value6;
            do {
                value5 = scratch3;
                store<U8>(value1, 0, U32(load<U8>(value5, 0)));
                scratch3 = U32(load<U8>(scratch3, 1));
                store<U32>(value1, 4, value7);
                store<U8>(value1, 1, scratch3);
                if (S32(value4) > S32(value11)) goto done1153;
                value1 = value4 << 1;
                value4 = value1 | 1u;
                scratch3 = value6 + (value4 << 3);
                value1 = value1 + 2u;
                word2 = value1;
                if (S32(value8) > S32(word2)) {
                    word1 = value1;
                    word3 = load<U32>(scratch3, 12);
                    value1 = word3 < load<U32>(scratch3, 4);
                    value4 = value1 ? word1 : value4;
                    scratch3 = value1 ? (scratch3 + 8u) : scratch3;
                }
                value1 = value5;
                value7 = load<U32>(scratch3, 4);
                word1 = value7;
            } while (word1 <= value12);
        done1153:;
            store<U32>(value5, 4, value12);
            store<U8>(value5, 1, value10);
            store<U8>(value5, 0, value17);
        }
        word1 = value8;
    done1148:;
        store<U32>(word0, 5552, word1);
        scratch3 = load<U16>(scratch9, 5576);
        value1 = scratch3 >> 8;
        store<U32>(scratch9, 176, (scratch9 + 5584u));
        store<U32>(scratch9, 172, (scratch9 + 5528u));
        store<U32>(scratch9, 168, (scratch9 + 5552u));
        store<U32>(scratch9, 164, (scratch9 + 5576u));
        store<U32>(scratch9, 160, (scratch9 + 4144u));
        value4 = scratch3 & 255u;
        word0 = value4;
        if (!word0) {
            value5 = U32(load<U8>(((scratch9 + 5056u) + value1), 0u));
            goto done1156;
        }
        value5 = load<U8>((((scratch9 + 5056u) + (value4 * 15u)) + value1), 0u);
        word0 = value5;
        if (word0 & 1u) {
            store<U8>(scratch9, 5641, value1);
            store<U8>(scratch9, 5640, (scratch3 - 1u));
            store<U16>(scratch9, 30, U32(load<U16>(scratch9, 5640)));
            owners1291((scratch9 + 160u), (scratch9 + 30u));
        }
        if (value4 > 13u) goto done1155;
    done1156:;
        if (!(value5 & 2u)) goto done1155;
        store<U8>(scratch9, 5633, value1);
        store<U8>(scratch9, 5632, (scratch3 + 1u));
        store<U16>(scratch9, 28, U32(load<U16>(scratch9, 5632)));
        owners1291((scratch9 + 160u), (scratch9 + 28u));
    done1155:;
        if (!value1) {
            value4 = U32(load<U8>(((scratch9 + 5056u) + (value4 * 15u)), 0u));
            goto done1160;
        }
        value4 = load<U8>((((scratch9 + 5056u) + (value4 * 15u)) + value1), 0u);
        word0 = value4;
        if (word0 & 4u) {
            store<U8>(scratch9, 5624, scratch3);
            store<U8>(scratch9, 5625, (value1 - 1u));
            store<U16>(scratch9, 26, U32(load<U16>(scratch9, 5624)));
            owners1291((scratch9 + 160u), (scratch9 + 26u));
        }
        if (value1 > 13u) goto done1159;
    done1160:;
        if (!(value4 & 8u)) goto done1159;
        store<U8>(scratch9, 5616, scratch3);
        store<U8>(scratch9, 5617, (value1 + 1u));
        store<U16>(scratch9, 24, U32(load<U16>(scratch9, 5616)));
        owners1291((scratch9 + 160u), (scratch9 + 24u));
    done1159:;
        value1 = load<U32>(scratch9, 5552);
    } while (value1);
    store<U32>(scratch9, 5552, 0u);
    freeblock(load<U32>(scratch9, 5560));
    store<U32>(scratch9, 5572, 0u);
    store<U32>(scratch9, 5564, 0u);
    store<U64>(scratch9, 5556, 0ull);
    value12 = 4556560u;
    store<U32>(scratch9, 5552, 4556560u);
    value17 = 0u;
    value14 = 0u;
    value10 = 0u;
    do {
        value6 = 0u;
        do {
            decimal1 = ((F64(U32(load<U16>((((scratch9 + 4144u) + (value6 * 30u)) + (value10 << 1)), 0u)))) * 1.3) / 5.0;
            value68 = F32((__builtin_floor(decimal1) * 5.0));
            wide1 = U64(U32(__builtin_bit_cast(U32, value68))) * 3432918353ull;
            value88 = U32(value68 == 0.0f) ? 0ull : wide1;
            value88 = (value88 >> (32ull & 63)) ^ value88;
            value91 = (value88 & 127ull) * 72340172838076673ull;
            value4 = U32(value88);
            scratch3 = value4 >> 7;
            value5 = 0u;
        repeat1167:;
            value1 = scratch3 & value14;
            value90 = load<U64>((value12 + value1), 0u);
            value88 = value90 ^ value91;
            value88 = ((value88 ^ 18446744073709551615ull) & (value88 - 72340172838076673ull)) & 9259542123273814144ull;
            if (!U32(!value88)) {
                do {
                    scratch3 = ((U32(U64(__builtin_ctzg(value88, 64))) >> 3) + value1) & value14;
                    value8 = value17 + (scratch3 << 4);
                    word0 = value8;
                    if (load<F32>(word0, 0) == value68) goto done1168;
                    value88 = (value88 - 1ull) & value88;
                    wide0 = value88;
                } while (wide0 != 0ull);
            }
            word0 = ((value90 & ((value90 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
            if (!(word0)) {
                value5 = value5 + 8u;
                scratch3 = value5 + value1;
                goto repeat1167;
            done1168:;
                if (scratch3 != 4294967295u) goto done1165;
            }
            value1 = recordwriters2587((scratch9 + 5552u), value4);
            value17 = load<U32>(scratch9, 5556);
            value8 = value17 + (value1 << 4);
            store<U64>(value8, 4, 0ull);
            store<F32>(value8, 0, value68);
            store<U32>(value8, 12, 0u);
            value12 = load<U32>(scratch9, 5552);
            scratch3 = value4 & 127u;
            store<U8>((value1 + value12), 0u, scratch3);
            value14 = load<U32>(scratch9, 5564);
            store<U8>((value12 + ((value14 & (value1 - 8u)) + (value14 & 7u))), 1u, scratch3);
        done1165:;
            value1 = load<U32>(value8, 8);
            word0 = value1;
            value7 = load<U32>(value8, 4);
            value21 = value7 + 1u;
            word1 = value21;
            if (word0 >= word1) {
                value4 = load<U32>(value8, 12);
                goto done1171;
            }
            scratch3 = value1 ? (value1 << 1) : 32u;
            do {
                value1 = scratch3;
                scratch3 = value1 << 1;
            } while (value1 < value21);
            value5 = load<U32>(value8, 12);
            value4 = allocblock(scratch3);
            if (!value7) goto done1174;
            value11 = 0u;
            scratch3 = 0u;
            if ((value7 - 1u) >= 3u) {
                value18 = value7 & 4294967292u;
                do {
                    scratch16 = scratch3 << 1;
                    store<U16>((value4 + scratch16), 0u, U32(load<U16>((value5 + scratch16), 0u)));
                    value22 = scratch16 | 2u;
                    store<U16>((value4 + value22), 0u, U32(load<U16>((value5 + value22), 0u)));
                    value22 = scratch16 | 4u;
                    store<U16>((value4 + value22), 0u, U32(load<U16>((value5 + value22), 0u)));
                    scratch16 = scratch16 | 6u;
                    store<U16>((value4 + scratch16), 0u, U32(load<U16>((value5 + scratch16), 0u)));
                    scratch3 = scratch3 + 4u;
                    word0 = scratch3;
                } while (word0 != value18);
            }
            scratch16 = value7 & 3u;
            word0 = scratch16;
            if (!word0) goto done1174;
            do {
                value18 = scratch3 << 1;
                store<U16>((value4 + value18), 0u, U32(load<U16>((value5 + value18), 0u)));
                ++scratch3;
                ++value11;
                word0 = value11;
            } while (word0 != scratch16);
        done1174:;
            freeblock(value5);
            store<U32>(value8, 12, value4);
            store<U32>(value8, 8, value1);
        done1171:;
            value1 = value4 + (value7 << 1);
            store<U8>(value1, 1, value10);
            store<U8>(value1, 0, value6);
            store<U32>(value8, 4, value21);
            ++value6;
            word0 = value6;
        } while (word0 != 15u);
        ++value10;
        word0 = value10;
    } while (word0 != 15u);
    if (S32(load<S8>(value12, 0)) > (-2)) {
        value5 = value12;
        goto done1178;
    }
    value5 = value12;
    do {
        value88 = load<U64>(value5, 0);
        wide1 = (((value88 >> (7ull & 63)) & (value88 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value17 = value17 + (value1 << 4);
        value5 = value1 + value5;
        word0 = value5;
    } while (S32(load<S8>(word0, 0)) < (-1));
done1178:;
    scratch16 = value12 + value14;
    word1 = scratch16;
    if (value5 == word1) goto done1181;
    value8 = 0u;
repeat1182:;
    if (value8) {
        real0 = load<F32>(value17, 0);
        if (!U32(real0 > load<F32>(value8, 0))) goto done1183;
    }
    value8 = value17;
done1183:;
    value6 = 0u;
    value1 = load<U32>(value17, 4);
    word0 = value1;
    if (!word0) {
        value4 = 0u;
        scratch3 = 0u;
        goto done1185;
    }
    value11 = load<U32>(value17, 12);
    value10 = value11 + (value1 << 1);
    scratch3 = 0u;
    value4 = 0u;
    do {
        value1 = load<U32>(value15, 140);
        value7 = load<U16>(value11, 0);
        value68 = (F32((value1 * ((value7 >> 6) | 3u)))) + -512.0f;
        value69 = (F32(value1) + 1024.0f) + value68;
        value1 = load<U32>(value15, 136);
        value71 = (F32((value1 * (((value7 << 2) & 1020u) | 3u)))) + -512.0f;
        value70 = (F32(value1) + 1024.0f) + value71;
        value12 = value4 | 1u;
        word0 = value12;
        if (word0 <= scratch3) {
            value7 = value6;
            goto done1188;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value12);
        value7 = allocblock((scratch3 * 24u));
        word0 = copymemory(value7, value6, (value4 * 24u));
        freeblock(value6);
    done1188:;
        value1 = value7 + (value4 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value71);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value68);
        value4 = value4 + 2u;
        word0 = value4;
        if (word0 <= scratch3) {
            value6 = value7;
            goto done1191;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value4);
        value6 = allocblock((scratch3 * 24u));
        word0 = copymemory(value6, value7, (value12 * 24u));
        freeblock(value7);
    done1191:;
        value1 = value6 + (value12 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value70);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value69);
        value11 = value11 + 2u;
        word0 = value11;
    } while (word0 != value10);
done1185:;
    value68 = F32((((F64((load<F32>(value17, 0) + -40.0f))) / 10.0) + 1.0));
    real1 = __builtin_wasm_min_f32(value68, 10.0f) * 1.2999999523162842f;
    value68 = U32(value68 < 1.0f) ? 1.2999999523162842f : real1;
    value102 = 0.0;
    if (value4) {
        value7 = value6 + (value4 * 24u);
        value1 = value6;
        do {
            real1 = load<F32>(value1, 16);
            value69 = load<F32>(value1, 4);
            value71 = load<F32>(value1, 12);
            real1 = real1 * (value69 - value71);
            real2 = load<F32>(value1, 0);
            real3 = value71;
            value71 = load<F32>(value1, 20);
            real1 = (real1 + ((real2 * (real3 - value71)) + (load<F32>(value1, 8) * (value71 - value69)))) * 0.5f;
            value102 = value102 + F64(__builtin_fabsf(real1));
            value1 = value1 + 24u;
            word0 = value1;
        } while (word0 != value7);
    }
    value7 = newblock(112u);
    value69 = load<F32>(value17, 0);
    store<U32>(scratch9, 160, 4556584u);
    store<U32>(scratch9, 5536, value6);
    store<U32>(scratch9, 5532, scratch3);
    store<U32>(scratch9, 5528, value4);
    value1 = scratch9 + 160u;
    store<U32>(scratch9, 176, value1);
    value7 = U32(indirect1292(value7, value69, value1, (scratch9 + 5528u), (U32(value68 <= 0.0f) ? 1.0f : (F32(((value102 * F64(value68)) / 700000.0))))));
    freeblock(load<U32>(scratch9, 5536));
    scratch3 = load<U32>(scratch9, 176);
    word1 = scratch3;
    if (value1 == word1) {
        scratch3 = scratch9 + 160u;
        word0 = load<U32>(scratch9, 160) + 16u;
        goto done1197;
    }
    if (scratch3) {
        word0 = load<U32>(scratch3, 0) + 20u;
    done1197:;
        value1 = word0;
        word0 = scratch3;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(value15, 392);
    word0 = value1;
    value4 = load<U32>(value15, 388);
    value12 = value4 + 1u;
    word1 = value12;
    if (word0 >= word1) {
        value6 = load<U32>(value15, 396);
        goto done1199;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value12);
    value10 = load<U32>(value15, 396);
    value1 = 0u;
    value6 = allocblock((scratch3 << 2));
    value11 = value4;
    if (value11) {
        do {
            value21 = value1 << 2;
            value14 = value10 + value21;
            value18 = load<U32>(value14, 0);
            store<U32>(value14, 0, 0u);
            store<U32>((value6 + value21), 0u, value18);
            value14 = load<U32>(value14, 0);
            if (value14) {
                word0 = value14;
                word1 = load<U32>(value14, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value11 = load<U32>(value15, 388);
            }
            ++value1;
            word0 = value1;
        } while (word0 < value11);
    }
    freeblock(value10);
    store<U32>(value15, 396, value6);
    store<U32>(value15, 392, scratch3);
done1199:;
    store<U32>((value6 + (value4 << 2)), 0u, value7);
    store<U32>(value15, 388, value12);
    value1 = load<U32>(value15, 28);
    word0 = value1;
    value4 = load<U32>(value15, 24);
    value6 = value4 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value15, 32);
        goto done1205;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value6);
    value12 = load<U32>(value15, 32);
    value1 = allocblock((scratch3 << 2));
    value11 = copymemory(value1, value12, (value4 << 2));
    freeblock(value12);
    store<U32>(value15, 32, value11);
    store<U32>(value15, 28, scratch3);
done1205:;
    store<U32>((value1 + (value4 << 2)), 0u, value7);
    store<U32>(value15, 24, value6);
    value17 = value17 + 16u;
    scratch3 = value5 + 1u;
    if (S32(load<S8>(value5, 1)) <= (-2)) {
        do {
            value88 = load<U64>(scratch3, 0);
            wide1 = (((value88 >> (7ull & 63)) & (value88 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value17 = value17 + (value1 << 4);
            scratch3 = value1 + scratch3;
            word0 = scratch3;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value5 = scratch3;
    word1 = value5;
    if (scratch16 != word1) goto repeat1182;
    if (!value8) goto done1181;
    value1 = load<U32>(value8, 4);
    word0 = value1;
    if (!word0) {
        value4 = 0u;
        scratch3 = 0u;
        value6 = 0u;
        goto done1210;
    }
    value11 = load<U32>(value8, 12);
    value12 = value11 + (value1 << 1);
    value6 = 0u;
    scratch3 = 0u;
    value4 = 0u;
    do {
        value1 = load<U32>(value15, 140);
        value5 = load<U16>(value11, 0);
        value68 = F32((value1 * ((value5 >> 6) | 3u)));
        value69 = F32(value1) + value68;
        value1 = load<U32>(value15, 136);
        value71 = F32((value1 * (((value5 << 2) & 1020u) | 3u)));
        value70 = F32(value1) + value71;
        value5 = value4 | 1u;
        word0 = value5;
        if (word0 <= scratch3) {
            value7 = value6;
            goto done1213;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value5);
        value7 = allocblock((scratch3 * 24u));
        word0 = copymemory(value7, value6, (value4 * 24u));
        freeblock(value6);
    done1213:;
        value1 = value7 + (value4 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value71);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value68);
        value4 = value4 + 2u;
        word0 = value4;
        if (word0 <= scratch3) {
            value6 = value7;
            goto done1216;
        }
        value1 = scratch3 ? (scratch3 << 1) : 2u;
        do {
            scratch3 = value1;
            value1 = scratch3 << 1;
        } while (scratch3 < value4);
        value6 = allocblock((scratch3 * 24u));
        word0 = copymemory(value6, value7, (value5 * 24u));
        freeblock(value7);
    done1216:;
        value1 = value6 + (value5 * 24u);
        store<F32>(value1, 16, value71);
        store<F32>(value1, 8, value70);
        store<F32>(value1, 4, value68);
        store<F32>(value1, 0, value70);
        store<F32>(value1, 20, value69);
        store<F32>(value1, 12, value69);
        value11 = value11 + 2u;
        word0 = value11;
    } while (word0 != value12);
done1210:;
    value5 = newblock(112u);
    value68 = load<F32>(value8, 0);
    store<U32>(scratch9, 160, 4556620u);
    store<U32>(scratch9, 5536, value6);
    store<U32>(scratch9, 5532, scratch3);
    store<U32>(scratch9, 5528, value4);
    value1 = scratch9 + 160u;
    store<U32>(scratch9, 176, value1);
    value5 = indirect1292(value5, value68, value1, (scratch9 + 5528u), 1.0f);
    store<U32>(scratch9, 5528, 0u);
    freeblock(load<U32>(scratch9, 5536));
    scratch3 = load<U32>(scratch9, 176);
    word1 = scratch3;
    if (value1 == word1) {
        scratch3 = scratch9 + 160u;
        word0 = load<U32>(scratch9, 160) + 16u;
        goto done1220;
    }
    if (scratch3) {
        word0 = load<U32>(scratch3, 0) + 20u;
    done1220:;
        value1 = word0;
        word0 = scratch3;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value5, 104, 7u);
    store<U8>(value5, 52, 0u);
    value1 = load<U32>(value15, 392);
    word0 = value1;
    scratch3 = load<U32>(value15, 388);
    value7 = scratch3 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        value6 = load<U32>(value15, 396);
        goto done1222;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        value4 = value1;
        value1 = value4 << 1;
    } while (value4 < value7);
    value8 = load<U32>(value15, 396);
    value6 = allocblock((value4 << 2));
    if (scratch3) {
        value1 = 0u;
        value11 = scratch3;
        do {
            value10 = value1 << 2;
            value12 = value8 + value10;
            value17 = load<U32>(value12, 0);
            store<U32>(value12, 0, 0u);
            store<U32>((value6 + value10), 0u, value17);
            value12 = load<U32>(value12, 0);
            if (value12) {
                word0 = value12;
                word1 = load<U32>(value12, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value11 = load<U32>(value15, 388);
            }
            ++value1;
            word0 = value1;
        } while (word0 < value11);
    }
    freeblock(value8);
    store<U32>(value15, 396, value6);
    store<U32>(value15, 392, value4);
done1222:;
    store<U32>((value6 + (scratch3 << 2)), 0u, value5);
    store<U32>(value15, 388, value7);
    value1 = load<U32>(value15, 28);
    word0 = value1;
    value4 = load<U32>(value15, 24);
    value6 = value4 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value1 = load<U32>(value15, 32);
        goto done1228;
    }
    value1 = value1 ? (value1 << 1) : 16u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value6);
    value7 = load<U32>(value15, 32);
    value1 = allocblock((scratch3 << 2));
    value8 = copymemory(value1, value7, (value4 << 2));
    freeblock(value7);
    store<U32>(value15, 32, value8);
    store<U32>(value15, 28, scratch3);
done1228:;
    store<U32>((value1 + (value4 << 2)), 0u, value5);
    store<U32>(value15, 24, value6);
done1181:;
    word0 = fillmemory((scratch9 + 160u), 0u, 3969u);
    value1 = 0u;
    do {
        if ((value1 - 60u) > 4294967238u) {
            scratch3 = value1 - 3u;
            value4 = scratch3 >> 2;
            value7 = scratch3 & 3u;
            value5 = U32(value7 != 0u);
            scratch3 = 0u;
            do {
                if ((scratch3 - 60u) <= 4294967238u) {
                    store<U8>((((scratch9 + 160u) + (value1 * 63u)) + scratch3), 0u, 1u);
                    goto done1235;
                }
                value6 = scratch3 - 3u;
                value8 = value6 & 3u;
                value12 = value8 != 0u;
                word1 = value12;
                if (!(value5 | word1)) {
                    store<U8>((((scratch9 + 160u) + (value1 * 63u)) + scratch3), 0u, 0u);
                    goto done1235;
                }
                value6 = value6 >> 2;
                if (!(value5 | U32(!value8))) {
                    word1 = ((U32(load<U8>((((scratch9 + 5056u) + (value4 * 15u)) + value6), 0u)) ^ 4294967295u) >> 3) & 1u;
                    store<U8>((((scratch9 + 160u) + (value1 * 63u)) + scratch3), 0u, word1);
                    goto done1235;
                }
                if (!(U32(!value7) | value12)) {
                    word1 = ((U32(load<U8>((((scratch9 + 5056u) + (value4 * 15u)) + value6), 0u)) ^ 4294967295u) >> 1) & 1u;
                    store<U8>((((scratch9 + 160u) + (value1 * 63u)) + scratch3), 0u, word1);
                    goto done1235;
                }
                store<U8>((((scratch9 + 160u) + (value1 * 63u)) + scratch3), 0u, 1u);
            done1235:;
                ++scratch3;
                word0 = scratch3;
            } while (word0 != 63u);
            goto done1232;
        }
        scratch3 = (scratch9 + 160u) + (value1 * 63u);
        store<U64>(scratch3, 0, 72340172838076673ull);
        store<U64>(scratch3, 55, 72340172838076673ull);
        store<U64>(scratch3, 48, 72340172838076673ull);
        store<U64>(scratch3, 40, 72340172838076673ull);
        store<U64>(scratch3, 32, 72340172838076673ull);
        store<U64>(scratch3, 24, 72340172838076673ull);
        store<U64>(scratch3, 16, 72340172838076673ull);
        store<U64>(scratch3, 8, 72340172838076673ull);
    done1232:;
        ++value1;
        word0 = value1;
    } while (word0 != 63u);
    value18 = load<U32>(value15, 132);
    value17 = load<U32>(value15, 128);
    value1 = value18 * value17;
    scratch3 = value1 << 2;
    value1 = U32((value1 & 1073741823u) != value1) ? 4294967295u : scratch3;
    word0 = newblock(value1);
    word0 = fillmemory(word0, 0u, value1);
    scratch16 = fillmemory(word0, 0u, scratch3);
    value88 = U64(value17) | (U64(value18) << (32ull & 63));
    if (!value18) goto done1240;
    if (!value17) goto done1240;
    value29 = value18 - 1u;
    value21 = value17 - 1u;
    value1 = 0u;
repeat1241:;
    value20 = value1 * value17;
    value8 = value1 + 1u;
    value14 = value1 - 1u;
    value5 = (scratch9 + 160u) + value1;
    word0 = value5;
    if (!load<U8>(word0, 0)) goto done1242;
    scratch3 = 1u;
    value4 = 1u;
    if (value21) {
        value4 = U32(U32(load<U8>(value5, 63)) != 0u);
    }
    if (value1) {
        scratch3 = U32(U32(load<U8>(((scratch9 + 160u) + value14), 0u)) != 0u);
    }
    value6 = 1u;
    value5 = 1u;
    value12 = value1 == value29;
    word0 = value12;
    if (!word0) {
        value5 = U32(U32(load<U8>(((scratch9 + 160u) + value8), 0u)) != 0u);
    }
    if (!value21) goto done1246;
    if (!value1) goto done1246;
    value6 = U32(U32(load<U8>((scratch9 + value14), 223u)) != 0u);
done1246:;
    value7 = 1u;
    if (!value21) goto done1247;
    if (value12) goto done1247;
    value7 = U32(U32(load<U8>((value8 + scratch9), 223u)) != 0u);
done1247:;
    word0 = scratch16 + (value20 << 2);
    word1 = value6 ? (value7 ? 122u : 121u) : 1073741945u;
    if (((scratch3 & value4) & value5) == 1u) goto done1248;
    switch (((((value4 ? 2u : 1u) + scratch3) + value5) - 2u)) {
        case 0: goto done1250;
        case 1: goto done1249;
        default: goto done1242;
    }
done1250:;
    if (!(scratch3 | value5)) goto done1242;
    word1 = value5 ? 1073741948u : 124u;
    goto done1248;
done1249:;
    word1 = scratch3 ? (value4 ? 536871035u : 123u) : 1610612859u;
done1248:;
    store<U32>(word0, 0, word1);
done1242:;
    scratch3 = 1u;
    if (!(value17 != 1u)) goto branch1251;
repeat1252:;
    value11 = scratch3 * 63u;
    value6 = value11 + (scratch9 + 160u);
    word0 = value6;
    if (!U32(load<U8>((word0 + value1), 0u))) goto done1253;
    value5 = ((scratch3 * 63u) + scratch9) + 97u;
    value7 = value5 + value1;
    value4 = 1u;
    scratch2 = scratch3 == value21;
    word0 = scratch2;
    if (!word0) {
        value4 = U32(U32(load<U8>(((scratch9 + value11) + value1), 223u)) != 0u);
    }
    value22 = U32(load<U8>(value7, 0));
    if (!value1) {
        value7 = 1u;
        if (value1 != value29) goto done1258;
        value6 = 1u;
        value5 = 1u;
        value12 = 1u;
        goto done1256;
    }
    value7 = U32(U32(load<U8>((value6 + value14), 0u)) != 0u);
    if (value1 == value29) {
        value12 = U32(U32(load<U8>((value5 + value14), 0u)) != 0u);
        value6 = 1u;
        if (!scratch2) goto done1261;
        value5 = 1u;
        goto done1256;
    }
    value12 = U32(U32(load<U8>((value5 + value14), 0u)) != 0u);
    value6 = U32(U32(load<U8>((value6 + value8), 0u)) != 0u);
    if (!(scratch3 != value21)) {
        value10 = U32(U32(load<U8>((((value17 * 63u) + scratch9) + value8), 34u)) != 0u);
        value5 = 1u;
        word0 = 1u;
        goto done1255;
    done1261:;
        value5 = U32(U32(load<U8>(((scratch9 + value11) + value14), 223u)) != 0u);
        goto done1256;
    }
    value10 = U32(U32(load<U8>((value5 + value8), 0u)) != 0u);
    value11 = scratch3 + 1u;
    word0 = U32(load<U8>((((scratch9 + 160u) + (value11 * 63u)) + value14), 0u)) != 0u;
    goto done1257;
done1258:;
    value10 = U32(U32(load<U8>((value5 + value8), 0u)) != 0u);
    value6 = U32(U32(load<U8>((value6 + value8), 0u)) != 0u);
    if (scratch2) {
        value5 = 1u;
        value12 = 1u;
        word0 = 1u;
        goto done1255;
    }
    value11 = scratch3 + 1u;
    value12 = 1u;
    word0 = 1u;
done1257:;
    value5 = word0;
    word0 = U32(load<U8>((((scratch9 + 160u) + (value11 * 63u)) + value8), 0u)) != 0u;
    goto done1255;
done1256:;
    value10 = 1u;
    word0 = 1u;
done1255:;
    value23 = word0;
    value11 = value6 ^ 1u;
    scratch2 = value7 ^ 1u;
    value13 = value4 ^ 1u;
    word0 = scratch16 + ((scratch3 + value20) << 2);
    if (!value22) goto done1265;
    if (value13) goto done1265;
    if (scratch2) goto done1265;
    if (value11) goto done1265;
    word1 = value5 ? 3221225593u : 1073741945u;
    if (!(value5 & value12)) goto done1264;
    word1 = value23 ? (value10 ? 122u : 2147483769u) : 121u;
    goto done1264;
done1265:;
    switch (((((value4 + value22) + value7) + value6) - 2u)) {
        case 0: goto done1267;
        case 1: goto done1266;
        default: goto done1253;
    }
done1267:;
    word1 = 1073741948u;
    value4 = !value22;
    word2 = value4;
    if ((word2 | value11) != 1u) goto done1264;
    word1 = 124u;
    if ((scratch2 | value4) != 1u) goto done1264;
    word1 = 3221225596u;
    if ((value11 | value13) != 1u) goto done1264;
    word1 = 2147483772u;
    if (!(scratch2 | value13)) goto done1264;
    goto done1253;
done1266:;
    word1 = 2147483771u;
    if (!value22) goto done1264;
    word1 = value7 ? (value4 ? 536871035u : 123u) : 1610612859u;
done1264:;
    store<U32>(word0, 0, word1);
done1253:;
    ++scratch3;
    word0 = scratch3;
    if (word0 != value17) goto repeat1252;
branch1251:;
    value1 = value8;
    word0 = value1;
    if (word0 != value18) goto repeat1241;
done1240:;
    value1 = (value17 * 240u) + scratch16;
    word3 = load<U8>((scratch9 + 2172u), 0u);
    store<U32>(value1, 124, (word3 ? 123u : 1073741948u));
    word3 = load<U8>((scratch9 + 2235u), 0u);
    store<U32>(value1, 128, (word3 ? 2147483771u : 3221225596u));
    store<U64>(((value17 * 244u) + scratch16), 124u, 9223372565135753339ull);
    store<U64>(((value17 * 248u) + scratch16), 124u, 9223372565135753339ull);
    value1 = scratch9 + 5536u;
    store<U32>(value1, 0, scratch16);
    scratch3 = scratch9 + 5544u;
    store<U16>(scratch3, 0, 1u);
    store<U32>(scratch9, 5540, 0u);
    store<U64>(scratch9, 8, load<U64>(value1, 0));
    store<U32>(scratch9, 16, load<U32>(scratch3, 0));
    store<U64>(scratch9, 5528, value88);
    store<U64>(scratch9, 0, value88);
    indirect1098(value19, scratch9);
    value1 = load<U32>(value15, 40);
    word0 = value1;
    value6 = load<U32>(value15, 36);
    value8 = value6 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        value7 = load<U32>(value15, 44);
        goto done1268;
    }
    scratch3 = value1 ? (value1 << 1) : 1u;
    do {
        value1 = scratch3;
        scratch3 = value1 << 1;
    } while (value1 < value8);
    value12 = load<U32>(value15, 44);
    value7 = allocblock((value1 << 6));
    if (value6) {
        value5 = 0u;
        do {
            scratch3 = value5 << 6;
            value4 = value7 + scratch3;
            scratch3 = scratch3 + value12;
            store<U32>(value4, 0, load<U32>(scratch3, 0));
            store<U32>(value4, 4, load<U32>(scratch3, 4));
            store<U32>(value4, 8, load<U32>(scratch3, 8));
            store<U64>(scratch3, 4, 0ull);
            store<U64>(value4, 52, load<U64>(scratch3, 52));
            store<U64>(value4, 44, load<U64>(scratch3, 44));
            store<U64>(value4, 36, load<U64>(scratch3, 36));
            store<U64>(value4, 28, load<U64>(scratch3, 28));
            store<U64>(value4, 20, load<U64>(scratch3, 20));
            store<U64>(value4, 12, load<U64>(scratch3, 12));
            store<U32>(scratch3, 0, 0u);
            freeblock(load<U32>(scratch3, 8));
            ++value5;
            word0 = value5;
        } while (word0 < load<U32>(value15, 36));
    }
    freeblock(value12);
    store<U32>(value15, 44, value7);
    store<U32>(value15, 40, value1);
done1268:;
    value4 = value7 + (value6 << 6);
    store<U64>(value4, 0, 0ull);
    store<U64>(value4, 56, 0ull);
    store<U64>(value4, 48, 0ull);
    store<U64>(value4, 40, 0ull);
    store<U64>(value4, 32, 0ull);
    store<U64>(value4, 24, 0ull);
    store<U64>(value4, 16, 0ull);
    store<U64>(value4, 8, 0ull);
    store<U32>(value15, 36, value8);
    store<U32>(value4, 40, 1133903872u);
    store<U64>(value4, 32, 4870080047047770112ull);
    store<U32>(value4, 28, 5u);
    value1 = load<U32>(value15, 128);
    scratch3 = load<U32>(value15, 136);
    value5 = load<U32>(value15, 132);
    value8 = load<U32>(value15, 140);
    store<U64>(value4, 12, 0ull);
    value68 = F32((value5 * value8));
    store<F32>(value4, 24, value68);
    value69 = F32((value1 * scratch3));
    store<F32>(value4, 20, value69);
    value1 = allocblock(48u);
    freeblock(0u);
    store<U32>(value4, 8, value1);
    store<U32>(value4, 4, 2u);
    store<F32>(value1, 20, value68);
    store<U64>(value1, 12, 0ull);
    store<F32>(value1, 8, value69);
    store<U64>(value1, 0, 0ull);
    store<U32>(value4, 0, 1u);
    value71 = load<F32>(value4, 16);
    value68 = value71 + load<F32>(value4, 24);
    value70 = load<F32>(value4, 12);
    value69 = value70 + load<F32>(value4, 20);
    value1 = load<U32>(value4, 4);
    word0 = value1;
    if (word0 >= 2u) {
        value1 = load<U32>(value4, 8);
        goto done1273;
    }
    value1 = value1 ? (value1 << 1) : 2u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (!scratch3);
    value5 = load<U32>(value4, 8);
    value1 = allocblock((scratch3 * 24u));
    store<U64>(value1, 16, load<U64>(value5, 16));
    store<U64>(value1, 8, load<U64>(value5, 8));
    store<U64>(value1, 0, load<U64>(value5, 0));
    freeblock(value5);
    store<U32>(value4, 8, value1);
    store<U32>(value4, 4, scratch3);
done1273:;
    store<F32>(value1, 24, value69);
    store<F32>(value1, 44, value68);
    store<F32>(value1, 40, value70);
    store<F32>(value1, 36, value71);
    store<F32>(value1, 32, value69);
    store<F32>(value1, 28, value68);
    store<U32>(value4, 0, 2u);
    value68 = load<F32>(value4, 24);
    value69 = load<F32>(value4, 20);
    value1 = value7 + (value6 << 6);
    store<U8>(value1, 57, 0u);
    store<F64>(value1, 48, (F64((value69 * value68))));
    if (U32(load<U8>(value1, 59)) != 1u) {
        store<U8>(value1, 59, 1u);
    }
    indirect1627(value19);
    value4 = load<U32>(scratch9, 5564);
    if (value4) {
        value5 = load<U32>(scratch9, 5556);
        value1 = load<U32>(scratch9, 5552);
        scratch3 = 0u;
        do {
            if (S32(U32(load<S8>((value1 + scratch3), 0u))) >= 0) {
                value6 = value5 + (scratch3 << 4);
                store<U32>(value6, 4, 0u);
                freeblock(load<U32>(value6, 12));
            }
            ++scratch3;
            word0 = scratch3;
        } while (word0 != value4);
        freeblock(value1);
    }
    value1 = load<U32>(value15, 140);
    store<F32>(scratch9, 4600, (F32((load<U32>(value15, 136) << 5))));
    store<F32>(scratch9, 4604, (F32(((F64((value1 * 63u))) + -128.0))));
    value1 = allocblock(60u);
    store<U32>(scratch9, 168, value1);
    store<U64>(scratch9, 160, 21474836481ull);
    store<U32>(value1, 8, 167797865u);
    store<U64>(value1, 0, 7881706688776990580ull);
    word0 = owners1626(value19, 38655075782ull, (scratch9 + 4600u), 25770173914ull, (scratch9 + 160u));
    scratch3 = load<U32>(scratch9, 168);
    value1 = load<U32>(scratch9, 160);
    if (value1) {
        value1 = scratch3 + (value1 * 12u);
        do {
            textview{scratch3}.release();
            scratch3 = scratch3 + 12u;
            word0 = scratch3;
        } while (word0 != value1);
        scratch3 = load<U32>(scratch9, 168);
    }
    store<U32>(scratch9, 160, 0u);
    freeblock(scratch3);
    value1 = load<U32>(value15, 88);
    word0 = value1;
    value4 = load<U32>(value15, 84);
    value5 = value4 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(value15, 92);
        goto done1283;
    }
    value1 = value1 ? (value1 << 1) : 2u;
    do {
        scratch3 = value1;
        value1 = scratch3 << 1;
    } while (scratch3 < value5);
    value6 = load<U32>(value15, 92);
    value1 = allocblock((scratch3 * 24u));
    value7 = copymemory(value1, value6, (value4 * 24u));
    freeblock(value6);
    store<U32>(value15, 92, value7);
    store<U32>(value15, 88, scratch3);
done1283:;
    value1 = value1 + (value4 * 24u);
    store<U64>(value1, 0, 0ull);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 0ull);
    store<U32>(value15, 84, value5);
    scratch3 = load<U32>(value15, 140);
    value4 = load<U32>(value15, 136);
    value68 = F32(value4);
    value69 = (value68 + value68) + 0.0f;
    store<F32>(value1, 20, value69);
    store<F32>(value1, 16, value69);
    store<F32>(value1, 8, ((F32((value4 << 5))) - value68));
    store<F32>(value1, 12, ((F32(((F64((scratch3 * 63u))) + -128.0))) - value68));
    store<U32>(frame, 12, value15);
    store<U32>(frame, 8, value19);
    if (!value27) goto done14;
    value1 = load<U32>(value27, 4);
    store<U32>(value27, 4, (value1 - 1u));
    if (value1) goto done16;
done17:;
    word0 = value27;
    word1 = load<U32>(value27, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value27);
done16:;
    value19 = load<U32>(frame, 8);
    value15 = load<U32>(frame, 12);
done15:;
    if (value15) goto done14;
    value15 = 0u;
    goto done13;
done14:;
    store<U32>(value15, 8, (load<U32>(value15, 8) + 1u));
done13:;
    store<U32>(value53, 0, value39);
    value1 = value36 * 12u;
    store<U32>((value1 + 5328020u), 0u, value19);
    scratch3 = value1 + 5328024u;
    value1 = load<U32>(scratch3, 0);
    store<U32>(scratch3, 0, value15);
    if (!value1) goto done3;
    indirect419(value1);
done3:;
    clientmem::popframe(scratch9, 5648);
    value88 = load<U64>(frame, 8);
    store<U64>(frame, 8, 0ull);
    value1 = load<U32>(input, 12);
    store<U64>(input, 8, value88);
    if (!value1) goto done1286;
    scratch3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (scratch3 - 1u));
    if (scratch3) goto done1286;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done1286:;
    value1 = load<U32>(frame, 12);
    word0 = value1;
    if (!word0) goto done1287;
    scratch3 = load<U32>(value1, 4);
    store<U32>(value1, 4, (scratch3 - 1u));
    if (scratch3) goto done1287;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done1287:;
    value1 = load<U32>(input, 8);
done2:;
    clientmem::popframe(frame, 16);
    return value1;
}
